/*
 * net/wireless/rfu_serial.c
 * The adapter library: serial protocol, timers and the adapter check.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── STWI_init_all ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_init_callback_m(void);
/* generated wrapper: STWI_init_Callback_M calls its typed function stwi_init_callback_m directly (C values, no guest registers) */
static inline void call_STWI_init_Callback_M(void) {
    stwi_init_callback_m();
}

void stwi_clear_callback(void);
/* generated wrapper: STWI_init_Callback_S calls its typed function stwi_clear_callback directly (C values, no guest registers) */
static inline void call_STWI_init_Callback_S(void) {
    stwi_clear_callback();
}

enum {
    STWI_COPY_INTR_TO_RAM = 1,    /* mode: run the SIO32 interrupt handler from RAM */
    STWI_TX_PACKET_OFFSET = 0x74, /* send packet, after the receive packet */
    STWI_INTR_CODE_OFFSET = 0xE8, /* RAM copy of the handler, or the work area if not copied */
    STWI_WORK_AFTER_CODE_OFFSET = 0xA48,
    STWI_MS_MODE_MASTER = 1,
    STWI_RCNT_SIO_MODE = 0x100,
    STWI_SIOCNT_32BIT_IRQ = 0x5003, /* 32-bit transfer, fast clock, interrupt enabled */
    STWI_IE_SERIAL_STWI_init_all = 0x80
};

/* DMA3 control: enable, copy 0x4B0 halfwords of handler code. */
#define STWI_INTR_COPY_DMA_CONTROL 0x800004B0

/* The DMA3 register block, as this function uses it. */
typedef struct {
    u32 source;
    u32 destination;
    u32 control;
} StwiDmaRegisters;

/* STWI_init_all: points the SIO work area into the owner's buffer, resets its
 * state, sets the SIO mode registers, then enables the SIO bit in IE with the
 * master switch off. Returns nothing. */
void stwi_init(u32 owner, u32 *link_slot, u32 mode) {
    Rec_stwi_init_work *work;
    u32 work_address;

    if ((u8)mode == STWI_COPY_INTR_TO_RAM) {
        /* Copy the SIO32 interrupt handler into the owner's buffer with DMA3. */
        volatile StwiDmaRegisters *dma3 = (volatile StwiDmaRegisters *)&REG_DMA3SAD;
        u32 intr_code = owner + STWI_INTR_CODE_OFFSET;
        *link_slot = intr_code;
        dma3->source = A_IntrSIO32;
        dma3->destination = intr_code;
        dma3->control = STWI_INTR_COPY_DMA_CONTROL;
        (void)dma3->control;
        work_address = owner + STWI_WORK_AFTER_CODE_OFFSET;
    } else {
        *link_slot = A_IntrSIO32;
        work_address = owner + STWI_INTR_CODE_OFFSET;
    }
    /* The caller hands the buffer over as a number. */
    work = G(Rec_stwi_init_work, work_address);
    pSTWIWork = (STWIWork *)work;

    /* Set the packet pointers and clear the work area's state fields. */
    work->unk_28 = owner;
    work->unk_24 = owner + STWI_TX_PACKET_OFFSET;
    work->unk_14 = STWI_MS_MODE_MASTER;
    work->unk_00 = 0;
    work->unk_04 = 0;
    work->unk_05 = 0;
    work->unk_07 = 0;
    work->unk_08 = 0;
    work->unk_09 = 0;
    work->unk_0C = 0;
    work->unk_10 = 0;
    work->unk_12 = 0;
    work->unk_15 = 0;
    work->unk_2C = 0;

    /* Set the SIO mode registers. */
    REG_RCNT = STWI_RCNT_SIO_MODE;
    REG_SIOCNT = STWI_SIOCNT_32BIT_IRQ;

    call_STWI_init_Callback_M();
    call_STWI_init_Callback_S();

    /* Enable the SIO bit in IE with the master switch off, then restore it. */
    {
        u16 ime_saved = REG_IME;
        u16 ie;
        REG_IME = 0;
        ie = REG_IE;
        REG_IE = ie | STWI_IE_SERIAL_STWI_init_all;
        REG_IME = ime_saved;
    }
}

/* The original restores its one saved value on exit, so there is no result. */
Next STWI_init_all(void) {
    stwi_init(R0, G(u32, R1), R2);
    RETURN_TO_CALLER();
}

/* ── STWI_init_timer ── */
/* STWI_init_timer (0814C1E4): install the timer interrupt handler, record the
 * timer index in the STWI work struct, and enable that timer's IRQ in IE while
 * IME is masked.
 */

enum {
    STWI_TIMER_IRQ_BASE = 8, /* IE bit for timer 0; timer n is bit 3 + n */
    IRQ_BIT_SHIFT_LIMIT = 32 /* shifting by the word width or more gives 0 */
};

/* IE enable bit for a timer. */
static u32 timer_irq_bit(u8 timer_index) {
    if (timer_index >= IRQ_BIT_SHIFT_LIMIT) {
        return 0;
    }
    return STWI_TIMER_IRQ_BASE << timer_index;
}

/* Installs the handler, records the timer index, enables the IRQ with IME
 * masked, and returns the IME value from before the update. */
u32 stwi_init_timer(u32 *handler_slot, u8 timer_index) {
    Rec_stwi_init_timer_work *work;
    u16 old_ime;
    u16 ie;

    /* Install the timer interrupt handler (Thumb address, so +1). */
    *handler_slot = A_STWI_intr_timer + 1;

    /* Record which timer this work struct uses. */
    work = (Rec_stwi_init_timer_work *)pSTWIWork;
    work->unk_0A = timer_index;

    /* Mask IME while enabling the timer's IRQ in IE, then restore IME. */
    old_ime = REG_IME;
    REG_IME = 0;

    ie = REG_IE;
    REG_IE = ie | timer_irq_bit(timer_index);

    REG_IME = old_ime;

    return old_ime;
}

/* STWI_init_timer(r0 = handler slot, r1 = timer index) -> r2 (old IME), r3 (IME address) */
Next STWI_init_timer(void) {
    R2 = stwi_init_timer(G(u32, R0), (u8)R1);
    R3 = A_InterruptMasterEnableRegister;
    RETURN_TO_CALLER();
}

/* ── AgbRFU_SoftReset ── */
/* Wireless adapter (RFU) link registers' values */
#define RCNT_GPIO        0x8000
#define RCNT_RESET_IDLE  0x80A0
#define RCNT_RESET_PULSE 0x80A2
#define SIOCNT_RFU_32BIT 0x5003 /* 32-bit serial, IRQ on */

#define TIMER_STOPPED_1024 0x0003
#define TIMER_RUNNING_1024 0x0083
#define RESET_PULSE_TICKS  0x11

/* STWI driver work area, layout as this function uses it. */
typedef struct {
    u32 state;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 timerSelect; /* hardware timer assigned to the driver */
    u8 pad_0B[1];
    u32 unk_0C;
    u8 unk_10;
    u8 pad_11[1];
    u16 unk_12;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[0x16];
    u8 unk_2C;
} RfuStwiWork;

/* Counter/reload and control registers of one hardware timer. */
typedef struct {
    u16 count;
    u16 control;
} RfuTimerRegs;

/* Hardware-reset the wireless adapter, then clear the STWI driver state. */
void rfu_soft_reset(void) {
    REG_RCNT = RCNT_GPIO;
    REG_RCNT = RCNT_RESET_IDLE;

    /* Time the reset pulse with the timer the driver was assigned. */
    volatile RfuTimerRegs *timer = (volatile RfuTimerRegs *)&REG_TM0CNT_L + ((RfuStwiWork *)pSTWIWork)->timerSelect;

    timer->control = 0;
    timer->count = 0;
    timer->control = TIMER_RUNNING_1024;
    while (timer->count <= RESET_PULSE_TICKS) {
        REG_RCNT = RCNT_RESET_PULSE;
    }
    timer->control = TIMER_STOPPED_1024;

    REG_RCNT = RCNT_RESET_IDLE;
    REG_SIOCNT = SIOCNT_RFU_32BIT;

    /* Reset the driver's transfer state (the work pointer is re-read as the original does). */
    RfuStwiWork *work = (RfuStwiWork *)pSTWIWork;
    work->state = 0;
    work->unk_04 = 0;
    ((RfuStwiWork *)pSTWIWork)->unk_05 = 0;
    (pSTWIWork)->unk_06 = 0;
    (pSTWIWork)->unk_07 = 0;
    (pSTWIWork)->unk_08 = 0;
    (pSTWIWork)->unk_09 = 0;

    work = (RfuStwiWork *)pSTWIWork;
    work->unk_0C = 0;
    work->unk_10 = 0;

    work = (RfuStwiWork *)pSTWIWork;
    work->unk_12 = 0;
    work->unk_14 = 1;
    (pSTWIWork)->unk_15 = 0;
    (pSTWIWork)->unk_2C = 0;
}

/* AgbRFU_SoftReset(): resets the wireless adapter and its driver state. */
Next AgbRFU_SoftReset(void) {
    rfu_soft_reset();
    RETURN_TO_CALLER();
}

/* ── STWI_set_MS_mode ── */
/* Store the MS mode in the STWI work block. */
static void set_ms_mode(u8 mode) {

    STWIWork *stwi_work = pSTWIWork;
    stwi_work->unk_14 = mode;
}

/* STWI_set_MS_mode(r0 = mode) -> no outputs */
Next STWI_set_MS_mode(void) {
    set_ms_mode((u8)R0);
    RETURN_TO_CALLER();
}

/* ── STWI_read_status ── */
/* Status query indices accepted by STWI_read_status. */
enum {
    STWI_STATUS_HALF_AT_12 = 0, /* 16-bit field at work+0x12 */
    STWI_STATUS_BYTE_AT_14 = 1, /* 8-bit field at work+0x14 */
    STWI_STATUS_WORD_LOW = 2,   /* low 16 bits of the word at work+0 */
    STWI_STATUS_BYTE_AT_06 = 3, /* 8-bit field at work+0x06 */
};

/* Returned for a status index that is not one of the above. */
enum { STWI_STATUS_UNKNOWN = 0xFFFF };

/* Reads one status value from the STWI work block.
 * The index is the low byte of the argument. Unknown indices return STWI_STATUS_UNKNOWN. */
u32 stwi_read_status_field(u32 raw_index) {
    u8 index = raw_index;

    STWIWork *work = pSTWIWork;

    if (index == STWI_STATUS_HALF_AT_12) {
        return work->Result;
    }
    if (index == STWI_STATUS_BYTE_AT_14) {
        return work->unk_14;
    }
    if (index == STWI_STATUS_WORD_LOW) {
        return work->state & 0xFFFF;
    }
    if (index == STWI_STATUS_BYTE_AT_06) {
        return work->unk_06;
    }
    return STWI_STATUS_UNKNOWN;
}

/* STWI_read_status: 0814C2E8-0814C348 THUMB, bn6f libs.s:18330
 * inputs: r0 (status index); outputs: r0 (status value) */
Next STWI_read_status(void) {
    R0 = stwi_read_status_field(R0);
    RETURN_TO_CALLER();
}

/* ── STWI_init_Callback_M ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M(u32 callback) {
    stwi_set_callback(callback);
}

/* STWI_init_Callback_M: reset the STWI callback to none (0), then return to the caller.
 * The original saves lr, passes 0 in r0 to STWI_set_Callback_M, and restores lr on exit. */
void stwi_init_callback_m(void) {
    call_STWI_set_Callback_M(0);
}

/* Thin adapter: no arguments, no outputs, no flags. */
Next STWI_init_Callback_M(void) {
    stwi_init_callback_m();
    RETURN_TO_CALLER();
}

/* ── STWI_init_Callback_S ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_stwi_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_S calls its typed function set_stwi_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_S(u32 callback) {
    set_stwi_callback(callback);
}

/* STWI_init_Callback_S: clears the STWI callback by calling STWI_set_Callback_S(0),
 * then returns to the caller. */
void stwi_clear_callback(void) {
    call_STWI_set_Callback_S(0);
}

/* STWI_init_Callback_S: the return address is read from LR on entry and restored
 * before returning, since the call above overwrites LR. */
Next STWI_init_Callback_S(void) {
    u32 return_address = LR;
    stwi_clear_callback();
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_M ── */
/* STWI_set_Callback_M: register the function the wireless (STWI) library calls when a message or event arrives. */
void stwi_set_callback(u32 callback) {

    STWIWork *work = pSTWIWork;
    work->unk_18 = callback; /* the callback slot */
}

/* STWI_set_Callback_M(callback) -> no outputs */
Next STWI_set_Callback_M(void) {
    stwi_set_callback(R0);
    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_S ── */
enum {
    WORD_ALIGN_MASK = 3 /* low address bits that a word store ignores */
};

/* Register the callback the wireless (STWI) driver invokes when a send completes. */
void set_stwi_callback(u32 callback) {
    u8 *base = (u8 *)pSTWIWork; /* pSTWIWork holds a pointer to the driver's work struct */
    Rec_set_stwi_callback_work *work;

    /* the callback is stored as a whole word, so the work address is rounded down to a word boundary */
    base -= (uintptr_t)base & WORD_ALIGN_MASK;
    work = (Rec_set_stwi_callback_work *)base;
    work->unk_1C = callback; /* S-side callback slot */
}

/* STWI_set_Callback_S(r0 = callback) */
Next STWI_set_Callback_S(void) {
    set_stwi_callback(R0);
    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_ID ── */
/* STWI_set_Callback_ID: 0814C378-0814C384 THUMB, bn6f libs.s:18136
 * Stores the callback ID into the STWI work struct. */

/* Store callback_id in the callback-ID field of the struct that pSTWIWork points to. */
void set_STWI_callback_id(u32 callback_id) {
    STWIWork *stwi_work = pSTWIWork;
    stwi_work->unk_20 = callback_id; /* callback ID */
}

/* STWI_set_Callback_ID(callback id) -> nothing */
Next STWI_set_Callback_ID(void) {
    set_STWI_callback_id(R0);
    RETURN_TO_CALLER();
}

/* ── STWI_poll_CommandEnd ── */
/* STWI work struct: command-state byte at +0x2C, command result halfword at +0x12. */
#define STWI_WORK_CMD_STATE_OFS 0x2C
#define STWI_WORK_RESULT_OFS    0x12

/* Results of polling the STWI command state. */

/* Wait while the STWI command state is 1 (busy), re-reading it each pass.
 * Then return the state byte, its address and the result halfword. */
CommandEndPoll poll_command_end(void) {
    CommandEndPoll poll;
    u32 work = (u32)(uintptr_t)pSTWIWork;
    u32 state_addr = work + STWI_WORK_CMD_STATE_OFS;
    u32 state = LD8(state_addr);

    if (state == 1) {
        do {
            state = LD8(state_addr);
        } while (state == 1);
    }

    /* The original reloads the work pointer before reading the result. */
    poll.state_value = state;
    poll.state_addr = state_addr;
    poll.result = LD16((u32)(uintptr_t)pSTWIWork + STWI_WORK_RESULT_OFS);
    return poll;
}

/* STWI_poll_CommandEnd: r0 = result halfword, r1 = return address (popped lr),
 * r2 = command-state address, r3 = &pSTWIWork. Flags come from cmp state, #1. */
Next STWI_poll_CommandEnd(void) {
    CommandEndPoll poll = poll_command_end();
    R0 = poll.result;
    R1 = LR;
    R2 = poll.state_addr;
    R3 = A_pSTWIWork;
    SET_FLAGS_CMP(poll.state_value, 1);
    RETURN_TO_CALLER();
}

/* ── STWI_send_ResetREQ ── */
StwiStartResult stwi_start_command(void);
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

enum {
    STWI_REQUEST_RESET = 0x10 /* wireless adapter command: reset */
};

/* Start of the link library's work block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 requestLength; /* length of the queued command's data; a reset sends none */
} StwiResetWork;

/* STWI_send_ResetREQ (0814C3AC): prepares the link for a reset request. If it is
 * not refused, queues the command with no data and starts sending it.
 * The pass-through values go on to the initialisation unchanged. */
void stwi_send_reset_request(u32 passthrough_a, u32 passthrough_b, u32 passthrough_c, u32 passthrough_d,
                             u32 passthrough_e) {
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_RESET, 0, passthrough_a, passthrough_b, passthrough_c,
                                              passthrough_d, passthrough_e);
    if (init.failed != 0) {
        return;
    }
    ((StwiResetWork *)pSTWIWork)->requestLength = 0;
    stwi_start_command();
}

/* STWI_send_ResetREQ: inputs r7 r8 r9 r11 r12 (r10 is the fixed toolkit). */
Next STWI_send_ResetREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    stwi_send_reset_request(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_LinkStatusREQ ── */
StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_LinkStatusREQ(void) {
    stwi_start_command();
}

StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* Request passed to STWI_init for a link status request. */
#define STWI_INIT_LINK_STATUS_REQ 0x11

/* Send a link status request if STWI_init accepts it.
 * The low 16 bits of STWI_init's result are zero on success; then the
 * byte at +4 of the STWI work area is cleared and the command is started.
 * The caller_value arguments are handed on to STWI_init unchanged. */
void send_link_status_req(u32 caller_value_a, u32 caller_value_b, u32 caller_value_c, u32 caller_value_d,
                          u32 caller_value_e, u32 caller_value_f) {
    u16 init_status = stwi_init_STWI_init(STWI_INIT_LINK_STATUS_REQ, caller_value_a, caller_value_b, caller_value_c,
                                          caller_value_d, caller_value_e, caller_value_f)
                          .failed;

    if (init_status != 0) {
        return;
    }

    Rec_send_link_status_req_stwi_work *stwi_work = (Rec_send_link_status_req_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_LinkStatusREQ();
}

/* STWI_send_LinkStatusREQ: 0814C3D0-0814C3F4 THUMB, bn6f libs.s:18509 */
Next STWI_send_LinkStatusREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_link_status_req(R3, R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_VersionStatusREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_VersionStatusREQ(void) {
    stwi_start_command();
}

/* Command code for the version/status request passed to STWI_init. */
enum { STWI_CMD_VERSION_STATUS_REQ = 0x12 };

/* Send a version/status request: if STWI_init accepts it, start the command
 * with no parameters. The other arguments are only handed on to STWI_init. */
static void send_version_status_req(u32 init_arg3, u32 init_arg7, u32 init_arg8, u32 init_arg9, u32 init_arg11,
                                    u32 init_arg12) {
    StwiInitResult init = stwi_init_STWI_init(STWI_CMD_VERSION_STATUS_REQ, init_arg3, init_arg7, init_arg8, init_arg9,
                                              init_arg11, init_arg12);

    if (init.failed != 0) {
        return;
    }

    pSTWIWork->reqLength = 0;
    call_STWI_start_Command_STWI_send_VersionStatusREQ();
}

/* STWI_send_VersionStatusREQ: no register outputs. */
Next STWI_send_VersionStatusREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_version_status_req(R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SystemStatusREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_SYSTEM_STATUS = 0x13,
};

/* Start of the link library's work block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 RequestLength;
} StwiRequestRecord_STWI_send_SystemStatusREQ;

/* STWI_send_SystemStatusREQ: send the system-status request to the link layer.
 * The command is started only if STWI_init accepts the request (low halfword zero);
 * it carries no data, so the request length is cleared first.
 * The forwarded values are handed on to STWI_init unchanged. */
void send_system_status_req(u32 forwarded_a, u32 forwarded_b, u32 forwarded_c, u32 forwarded_d, u32 forwarded_e) {
    /* STWI_init's second argument is not set by this function */
    u16 init_status = stwi_init_STWI_init(STWI_REQUEST_SYSTEM_STATUS, 0, forwarded_a, forwarded_b, forwarded_c,
                                          forwarded_d, forwarded_e)
                          .failed;
    if (init_status != 0) {
        return;
    }
    ((StwiRequestRecord_STWI_send_SystemStatusREQ *)pSTWIWork)->RequestLength = 0;
    stwi_start_command();
}

Next STWI_send_SystemStatusREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_system_status_req(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SlotStatusREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SlotStatusREQ(void) {
    stwi_start_command();
}

enum {
    STWI_REQUEST_SLOT_STATUS = 0x14 /* wireless link request type: slot status */
};

/* Send a slot status request over the wireless link: if STWI_init accepts the
 * request, clear the byte at offset 4 of the STWI work block and start the command.
 * The carried values are only handed on to STWI_init. */
void send_slot_status_req(u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d, u32 carried_e, u32 carried_f) {
    StwiInitResult init =
        stwi_init_STWI_init(STWI_REQUEST_SLOT_STATUS, carried_a, carried_b, carried_c, carried_d, carried_e, carried_f);
    if (init.failed != 0) {
        return;
    }

    Rec_send_slot_status_req_stwi_work *stwi_work = (Rec_send_slot_status_req_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SlotStatusREQ();
}

/* STWI_send_SlotStatusREQ: r3 and r7-r12 pass through to STWI_init; r4-r6 are kept across the call. */
Next STWI_send_SlotStatusREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_slot_status_req(R3, R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_ConfigStatusREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_ConfigStatusREQ(void) {
    stwi_start_command();
}

enum {
    STWI_REQUEST_CONFIG_STATUS = 0x15 /* link request code for the config status */
};

/* STWI_send_ConfigStatusREQ: 0814C460-0814C484 THUMB, bn6f libs.s:18601.
 * Sets up a config status request with STWI_init. If it is not refused
 * (low 16 bits of the result are zero), clears the status byte at offset 4 of
 * the STWI work struct and starts sending the command.
 * The callback values are only handed on to STWI_init, which may run a
 * registered callback. */
static void stwi_send_config_status_req(u32 callback_value_1, u32 callback_value_2, u32 callback_value_3,
                                        u32 callback_value_4, u32 callback_value_5, u32 callback_value_6) {
    u16 init_failed = stwi_init_STWI_init(STWI_REQUEST_CONFIG_STATUS, callback_value_1, callback_value_2,
                                          callback_value_3, callback_value_4, callback_value_5, callback_value_6)
                          .failed;
    if (init_failed != 0) {
        return;
    }

    Rec_stwi_send_config_status_req_stwi_work *stwi_work = (Rec_stwi_send_config_status_req_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0; /* status byte cleared before sending */
    call_STWI_start_Command_STWI_send_ConfigStatusREQ();
}

Next STWI_send_ConfigStatusREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    stwi_send_config_status_req(R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_GameConfigREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_GAME_CONFIG = 0x16, /* link command: set the advertised game data */
    GAME_CONFIG_REQUEST_WORDS = 6,   /* payload length of that command in 32-bit words */
    GAME_NAME_LENGTH = 14,
    USER_NAME_LENGTH = 8
};

/* Outgoing GameConfigREQ packet: layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 SerialNumber;
    u8 GameName[GAME_NAME_LENGTH];
    u8 UserName[USER_NAME_LENGTH];
} GameConfigPacket;

/* Wireless link work block: layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 RequestWords;
    u8 pad_05[0x1F];
    GameConfigPacket *TxPacket;
} StwiRequestWork;

/* Copy `count` bytes from `src` to `dst`, one byte at a time. */
static void copy_bytes(u8 *dst, u8 *src, u32 count) {
    for (u32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* Send a GameConfigREQ packet: the serial number and 14-byte game name,
 * then the 8-byte user name. Does nothing if STWI_init refuses the request.
 * The callback values are the caller's context, passed on to STWI_init. */
void send_game_config_req(GameNameBlock *game, u8 *userName, u32 callbackContextA, u32 callbackContextB,
                          u32 callbackContextC, u32 callbackContextD, u32 callbackContextE, u32 callback) {
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_GAME_CONFIG, callbackContextA, callbackContextB,
                                              callbackContextC, callbackContextD, callbackContextE, callback);
    if (init.failed != 0) {
        return;
    }

    ((StwiRequestWork *)pSTWIWork)->RequestWords = GAME_CONFIG_REQUEST_WORDS;

    GameConfigPacket *packet = ((StwiRequestWork *)pSTWIWork)->TxPacket;
    packet->SerialNumber = game->SerialNumber;
    copy_bytes(packet->GameName, game->GameName, GAME_NAME_LENGTH);
    copy_bytes(packet->UserName, userName, USER_NAME_LENGTH);

    stwi_start_command();
}

/* STWI_send_GameConfigREQ(r0 = name block, r1 = config block) */
Next STWI_send_GameConfigREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    /* STWI_init's callback sees the live registers: the request id first, the two sources held in r4/r5 */
    R4 = R0, R5 = R1, R0 = STWI_REQUEST_GAME_CONFIG;
    send_game_config_req(G(GameNameBlock, R4), G(u8, R5), R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SystemConfigREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SystemConfigREQ(void) {
    stwi_start_command();
}

enum { STWI_REQUEST_SYSTEM_CONFIG = 0x17 };

/* STWI_send_SystemConfigREQ (0814C4DC): initialise the STWI layer for a SystemConfig request,
 * and if that succeeds, write the 4 bytes of parameters into the command packet and send it.
 * The pass-through values are only handed on to STWI_init. */
void send_system_config_req(u16 config_word, u8 config_byte1, u8 config_byte2, u32 pass_a, u32 pass_b, u32 pass_c,
                            u32 pass_d, u32 pass_e, u32 pass_f) {
    StwiInitResult init =
        stwi_init_STWI_init(STWI_REQUEST_SYSTEM_CONFIG, pass_a, pass_b, pass_c, pass_d, pass_e, pass_f);
    if ((u16)init.failed != 0) {
        return;
    }

    /* Mark the STWI work area as having a request pending. */
    pSTWIWork->reqLength = 1;

    /* Fill the packet's parameters: byte, byte, then halfword. */
    Rec_send_system_config_req_command_buf *command_buf = &pSTWIWork->CommandPacket->params;
    command_buf->unk_00 = config_byte2;
    command_buf->unk_01 = config_byte1;
    command_buf->unk_02 = config_word;

    call_STWI_start_Command_STWI_send_SystemConfigREQ();
}

/* STWI_send_SystemConfigREQ: r0 = config word, r1 = byte, r2 = byte. */
Next STWI_send_SystemConfigREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_system_config_req((u16)R0, (u8)R1, (u8)R2, R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SC_StartREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    ID_SC_START_REQ = 0x19 /* wireless command: start the search child mode */
};

/* STWI_send_SC_StartREQ: if STWI_init accepts the start request (low halfword of its
 * result is 0), set the request length to 0 and send the command.
 * The callback arguments are only handed on to STWI_init. */
void send_start_request(u32 callback_arg_a, u32 callback_arg_b, u32 callback_arg_c, u32 callback_arg_d,
                        u32 callback_arg_e, u32 callback_arg_f) {
    u16 init_status = stwi_init_STWI_init(ID_SC_START_REQ, callback_arg_a, callback_arg_b, callback_arg_c,
                                          callback_arg_d, callback_arg_e, callback_arg_f)
                          .failed;

    if (init_status != 0) {
        return;
    }

    pSTWIWork->reqLength = 0;
    stwi_start_command();
}

/* STWI_send_SC_StartREQ: 0814C51C-0814C540 THUMB */
Next STWI_send_SC_StartREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_start_request(R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SC_PollingREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_POLL_SEARCH_CHILD = 0x1A, /* wireless command: poll while searching for a child */
    STWI_INIT_UNUSED_ARGUMENT = 0          /* this request gives STWI_init no second value */
};

/* Send the search-child polling request: prepare the link for the command and,
 * unless the request is refused, clear the byte at +4 of the STWI work block and
 * start sending the command. */
void send_sc_polling_req(u32 reg7, u32 reg8, u32 reg9, u32 reg11, u32 reg12) {
    StwiInitResult init =
        stwi_init_STWI_init(STWI_REQUEST_POLL_SEARCH_CHILD, STWI_INIT_UNUSED_ARGUMENT, reg7, reg8, reg9, reg11, reg12);
    u16 init_status = init.failed;
    if (init_status != 0) {
        return;
    }
    Rec_send_sc_polling_req_stwi_work *stwi_work = (Rec_send_sc_polling_req_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    stwi_start_command();
}

/* STWI_send_SC_PollingREQ: 0814C540 */
Next STWI_send_SC_PollingREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_sc_polling_req(R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SC_EndREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_END_SEARCH_CHILD = 0x1B /* link command code: stop searching for children */
};

/* STWI_send_SC_EndREQ (0814C564): set up the link layer for the end-search-child
 * request, and if it was not refused, clear a byte of the STWI work block and
 * send the command. The carried values are only handed on to STWI_init. */
void send_SC_EndREQ(u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d, u32 carried_e) {
    /* The second argument of STWI_init is not an input of this request. */
    StwiInitResult init =
        stwi_init_STWI_init(STWI_REQUEST_END_SEARCH_CHILD, 0, carried_a, carried_b, carried_c, carried_d, carried_e);

    if (init.failed != 0) {
        return;
    }

    /* Clear the end-request byte in the STWI work block. */
    Rec_send_SC_EndREQ_stwi_work *stwi_work = (Rec_send_SC_EndREQ_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;

    stwi_start_command();
}

/* STWI_send_SC_EndREQ: thin adapter. */
Next STWI_send_SC_EndREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_SC_EndREQ(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SP_StartREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

/* STWI_send_SP_StartREQ: 0814C588-0814C5AC THUMB, bn6f libs.s:18782 */

enum {
    REQUEST_START_SEARCH_PARENT = 0x1C /* link layer request code */
};

/* Prepares the link layer for the start-search-parent request. If it is accepted,
 * clears a byte in the STWI work block and starts sending the command.
 * The carried values are only handed on to STWI_init. */
void send_SP_StartREQ(u32 carried_first, u32 carried_second, u32 carried_third, u32 carried_fourth, u32 carried_fifth) {
    /* The second argument of STWI_init is not an input of this request. */
    StwiInitResult init = stwi_init_STWI_init(REQUEST_START_SEARCH_PARENT, 0, carried_first, carried_second,
                                              carried_third, carried_fourth, carried_fifth);
    u16 status = init.failed; /* only the low halfword is tested */
    if (status != 0) {
        return;
    }
    Rec_send_SP_StartREQ_stwi_work *stwi_work = (Rec_send_SP_StartREQ_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    stwi_start_command();
}

/* STWI_send_SP_StartREQ: no results of its own; the callees' register state is kept. */
Next STWI_send_SP_StartREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_SP_StartREQ(R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SP_PollingREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SP_PollingREQ(void) {
    stwi_start_command();
}

#define STWI_CMD_SP_POLLING_REQ 0x1D /* command issued to STWI_init */

/* Sends the polling request for the parent search. Issues command 0x1D; if the
 * command was accepted, clears the request flag in the STWI work block and
 * starts the command. The carried values are handed through to STWI_init. */
void send_sp_polling_request(u32 carried_first, u32 carried_second, u32 carried_third, u32 carried_fourth,
                             u32 carried_fifth) {
    /* STWI_init's second argument reaches only a refusal callback, and none of those registered reads it. */
    StwiInitResult init = stwi_init_STWI_init(STWI_CMD_SP_POLLING_REQ, 0, carried_first, carried_second, carried_third,
                                              carried_fourth, carried_fifth);
    if (init.failed != 0) {
        return;
    }

    Rec_send_sp_polling_request_stwi_work *stwi_work = (Rec_send_sp_polling_request_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SP_PollingREQ();
}

Next STWI_send_SP_PollingREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_sp_polling_request(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_SP_EndREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SP_EndREQ(void) {
    stwi_start_command();
}

/* STWI_send_SP_EndREQ (0814C5D0): sends the end request for the parent search.
 * Issues command 0x1E through STWI_init. If that succeeds (low halfword of the
 * status is 0), clears the request flag in the STWI work block and starts the
 * command. The caller's values are handed to STWI_init unchanged. */
#define STWI_SP_END_REQ_INIT_MODE 0x1E

void send_sp_end_request(u32 caller_value_a, u32 caller_value_b, u32 caller_value_c, u32 caller_value_d,
                         u32 caller_value_e) {
    /* STWI_init's second argument reaches only a refusal callback, and none of those registered reads it. */
    StwiInitResult init = stwi_init_STWI_init(STWI_SP_END_REQ_INIT_MODE, 0, caller_value_a, caller_value_b,
                                              caller_value_c, caller_value_d, caller_value_e);
    u16 status = init.failed;
    if (status != 0) {
        return;
    }
    Rec_send_sp_end_request_stwi_work *stwi_work = (Rec_send_sp_end_request_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SP_EndREQ();
}

/* STWI_send_SP_EndREQ: no results; the flags are not an output. */
Next STWI_send_SP_EndREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_sp_end_request(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_CP_StartREQ ── */
StwiStartResult stwi_start_command(void);
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CP_StartREQ(void) {
    stwi_start_command();
}

enum {
    STWI_REQUEST_START_CONNECT = 0x1F /* wireless command: start a connection to a parent */
};

/* STWI work block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 Active;
    u8 pad_05[0x1F];
    Rec_send_cp_start_request_command_block *CommandBlock;
} StwiStartConnectWork;

/* STWI_send_CP_StartREQ: if STWI_init accepts the request, mark the STWI work block
 * active, store the 16-bit start request in its command block, then start the
 * command. The passthrough values are the caller's, handed on to STWI_init. */
void send_cp_start_request(u16 request, u32 passthrough_a, u32 passthrough_b, u32 passthrough_c, u32 passthrough_d,
                           u32 passthrough_e) {
    /* this function has no value of its own for STWI_init's second argument */
    u16 init_status = stwi_init_STWI_init(STWI_REQUEST_START_CONNECT, 0, passthrough_a, passthrough_b, passthrough_c,
                                          passthrough_d, passthrough_e)
                          .failed;
    if (init_status != 0) {
        return;
    }

    ((StwiStartConnectWork *)pSTWIWork)->Active = 1; /* mark the work block active */

    Rec_send_cp_start_request_command_block *command_block = ((StwiStartConnectWork *)pSTWIWork)->CommandBlock;
    command_block->unk_04 = request; /* request value for the command */
    call_STWI_start_Command_STWI_send_CP_StartREQ();
}

/* Thin adapter: r0 = request value (low 16 bits used). Returns with the caller's registers. */
Next STWI_send_CP_StartREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_cp_start_request((u16)R0, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_CP_PollingREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CP_PollingREQ(void) {
    stwi_start_command();
}

enum {
    STWI_REQUEST_CP_POLLING = 0x20, /* link command: poll the connection to the parent */
};

/* Ask STWI_init to set up the polling request. If the low halfword of its
 * status is 0 (accepted), clear the request flag in the STWI work block and
 * start the command. The forwarded values are only handed on to STWI_init. */
void send_cp_polling_req(u32 forwarded_a, u32 forwarded_b, u32 forwarded_c, u32 forwarded_d, u32 forwarded_e) {
    /* the second argument of STWI_init is not an input of this request */
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_CP_POLLING, 0, forwarded_a, forwarded_b, forwarded_c,
                                              forwarded_d, forwarded_e);

    if ((u16)init.failed == 0) {
        Rec_send_cp_polling_req_stwi_work *stwi_work = (Rec_send_cp_polling_req_stwi_work *)pSTWIWork;
        stwi_work->unk_04 = 0;
        call_STWI_start_Command_STWI_send_CP_PollingREQ();
    }
}

/* STWI_send_CP_PollingREQ: no register results; r4..r6 are kept across the call. */
Next STWI_send_CP_PollingREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_cp_polling_req(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_CP_EndREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_COMMAND_END_CONNECT_PARENT = 0x21,
    STWI_INIT_UNUSED_ARGUMENT_STWI_send_CP_EndREQ = 0 /* not an input of the end-connect-parent request */
};

/* Send the CP end request: initialise STWI with the end-connect-parent command,
 * and if that succeeds (low 16 bits of the result are zero), clear the command's
 * parameter byte in the STWI work struct and start the command. The other
 * arguments are carried through to STWI_init unchanged. */
void send_CP_EndREQ(u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d, u32 carried_e) {
    u16 init_status =
        stwi_init_STWI_init(STWI_COMMAND_END_CONNECT_PARENT, STWI_INIT_UNUSED_ARGUMENT_STWI_send_CP_EndREQ, carried_a,
                            carried_b, carried_c, carried_d, carried_e)
            .failed;

    if (init_status == 0) {
        Rec_send_CP_EndREQ_stwi_work *stwi_work = (Rec_send_CP_EndREQ_stwi_work *)pSTWIWork;
        stwi_work->unk_04 = 0;
        stwi_start_command();
    }
}

/* STWI_send_CP_EndREQ: the adapter reads the callee-visible registers,
 * calls the typed routine, and returns to the caller. */
Next STWI_send_CP_EndREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_CP_EndREQ(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataTxREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    ID_DATA_TX_REQ = 0x24, /* wireless adapter command: send data */
    BYTES_PER_WORD_STWI_send_DataTxREQ = 4,
    TX_PACKET_DATA = 4,       /* payload follows the 32-bit command header */
    SEND_SIO_CONTROL = 0x5083 /* serial control word that starting the command leaves */
};

/* Code addresses just past each of the two calls. */
#define AFTER_STWI_INIT          0x0814C67B
#define AFTER_STWI_START_COMMAND 0x0814C6AB

/* Send `size` bytes (low 8 bits) from `data` over the wireless adapter. */
DataTxRequest send_data_tx_request(const u8 *data, u32 size, u32 callbackParam, u32 callbackState, u32 callbackMode,
                                   u32 callbackContext, u32 callbackTable, u32 callbackExtra) {
    DataTxRequest result;
    u8 bytes = size;
    StwiInitResult init = stwi_init_STWI_init(ID_DATA_TX_REQ, callbackParam, callbackState, callbackMode,
                                              callbackContext, callbackTable, callbackExtra);
    u32 status = init.failed << 16;

    /* The adapter can't take a request right now: flags as for comparing the status with 0. */
    if (status != 0) {
        result.returnAddress = AFTER_STWI_INIT;
        result.callbackOrSioControl = init.callback_or_sio_control;
        result.sendingOrOldIme = init.sending_or_callback;
        result.flagLhs = status + 1;
        result.flagRhs = -1;
        return result;
    }

    /* Payload length in words, rounded up. */
    u32 words = bytes / BYTES_PER_WORD_STWI_send_DataTxREQ;
    if (bytes % BYTES_PER_WORD_STWI_send_DataTxREQ) {
        words++;
    }
    Rec_send_data_tx_request_work *work = (Rec_send_data_tx_request_work *)pSTWIWork;
    work->unk_04 = words;

    u32 dest = work->unk_24 + TX_PACKET_DATA;
    bios_cpu_set(data, dest, work->unk_04 | BIOS_WORDS);

    /* The flags on return are the ones starting the command leaves. */
    StwiStartResult started = stwi_start_command();
    result.returnAddress = AFTER_STWI_START_COMMAND;
    result.callbackOrSioControl = SEND_SIO_CONTROL;
    result.sendingOrOldIme = started.old_ime;
    result.flagLhs = 0u - started.carry;
    result.flagRhs = started.carry;
    return result;
}

/* STWI_send_DataTxREQ(r0 = source data, r1 = size in bytes) -> r1, r2, r3, nz, c, v */
Next STWI_send_DataTxREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    DataTxRequest result = send_data_tx_request(G(u8, R0), R1, R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    R1 = result.returnAddress, R2 = result.callbackOrSioControl, R3 = result.sendingOrOldIme;
    SET_FLAGS_ADD(result.flagLhs, result.flagRhs);
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataTxAndChangeREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_CMD_DATA_TX_AND_CHANGE = 0x25,
    BYTES_PER_WORD = 4,
    STWI_PACKET_HEADER_BYTES = 4,      /* the payload follows the one-word packet header */
    STWI_SIO_CONTROL_STARTED = 0x5083, /* SIO control value that starting a command leaves */
};

/* Thumb return addresses of the two calls; this function hands back the one of the last call made. */
#define RETURN_AFTER_STWI_INIT          0x0814C6C3
#define RETURN_AFTER_STWI_START_COMMAND 0x0814C6F3

/* Wireless adapter request 0x25 (send data, then change clock master/slave):
 * copy the payload into the transmit packet and start the command.
 * The callback_context values are handed on to STWI_init. */
StwiSendChangeResult stwi_send_data_tx_and_change(const u32 *data, u32 size, u32 callback_context_a,
                                                  u32 callback_context_b, u32 callback_context_c,
                                                  u32 callback_context_d, u32 callback_context_e,
                                                  u32 callback_context_f) {
    StwiSendChangeResult result;
    u8 byte_count = size;
    StwiInitResult init =
        stwi_init_STWI_init(STWI_CMD_DATA_TX_AND_CHANGE, callback_context_a, callback_context_b, callback_context_c,
                            callback_context_d, callback_context_e, callback_context_f);
    u32 init_status = init.failed << 16;

    if (init_status != 0) {
        /* The adapter is busy or unavailable: flags of comparing the status with 0. */
        result.return_address = RETURN_AFTER_STWI_INIT;
        result.sio_control_or_callback = init.callback_or_sio_control;
        result.old_ime_or_sending = init.sending_or_callback;
        result.flag_value = init_status;
        result.carry = true;
        return result;
    }

    /* Payload length in words, rounded up */
    u32 word_count = byte_count >> 2;
    if (byte_count & (BYTES_PER_WORD - 1)) {
        word_count++;
    }

    ((Rec_send_data_tx_and_change_work *)pSTWIWork)->unk_04 = word_count;

    Rec_send_data_tx_and_change_work *work = (Rec_send_data_tx_and_change_work *)pSTWIWork;
    bios_cpu_set(data, work->unk_24 + STWI_PACKET_HEADER_BYTES, work->unk_04 | BIOS_WORDS);

    StwiStartResult started = stwi_start_command();
    result.return_address = RETURN_AFTER_STWI_START_COMMAND;
    result.sio_control_or_callback = STWI_SIO_CONTROL_STARTED;
    result.old_ime_or_sending = started.old_ime;
    result.flag_value = 0;
    result.carry = started.carry;
    return result;
}

/* STWI_send_DataTxAndChangeREQ(r0 = data, r1 = size in bytes) -> r1, r2, r3, flags */
Next STWI_send_DataTxAndChangeREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    StwiSendChangeResult result = stwi_send_data_tx_and_change(G(u32, R0), R1, R3, R7, R8, R9, R11, R12);
    R1 = result.return_address, R2 = result.sio_control_or_callback, R3 = result.old_ime_or_sending;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    SET_FLAGS_NZ(result.flag_value);
    cpu.c = result.carry;
    cpu.v = false;
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataRxREQ ── */
/* RFU request code for "data receive" */
#define STWI_CMD_DATA_RX_REQ 0x26
/* STWI_start_Command hands back its return address: the Thumb address just
 * after the call in this function */
#define STWI_DATA_RX_START_RETURN 0x0814C717u
/* serial control value that STWI_start_Command leaves behind: interrupt on,
 * 32-bit transfer, transfer started */
#define STWI_DATA_RX_SIO_CONTROL 0x5083

StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

/* STWI work block, layout as this function uses it */
typedef struct {
    u8 pad_00[4];
    u8 reqLength; /* length of the request's parameters */
} StwiRequestRecord;

/* Ask the wireless adapter to hand over the data it has received.
 * The command is only started if STWI_init accepts the request.
 * The arguments after the request code are only handed on to STWI_init. */
StwiDataRxResult stwi_send_data_rx_req(u32 hookArgA, u32 hookArgB, u32 hookArgC, u32 hookArgD, u32 hookArgE,
                                       u32 hookArgF) {
    StwiInitResult init =
        stwi_init_STWI_init(STWI_CMD_DATA_RX_REQ, hookArgA, hookArgB, hookArgC, hookArgD, hookArgE, hookArgF);
    u16 error = init.failed;
    StwiDataRxResult result;

    if (error != 0) {
        /* flags of comparing the nonzero error halfword with zero */
        result.errorOrReturnAddress = error;
        result.sioControlOrCallback = init.callback_or_sio_control;
        result.callbackOrOldIme = init.sending_or_callback;
        result.flagValue = error;
        result.carry = true;
        return result;
    }

    /* this request has no parameters */
    (pSTWIWork)->reqLength = 0;

    StwiStartResult start = stwi_start_command();
    result.errorOrReturnAddress = STWI_DATA_RX_START_RETURN;
    result.sioControlOrCallback = STWI_DATA_RX_SIO_CONTROL;
    result.callbackOrOldIme = start.old_ime;
    result.flagValue = 0;
    result.carry = start.carry;
    return result;
}

Next STWI_send_DataRxREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    StwiDataRxResult result = stwi_send_data_rx_req(R3, R7, R8, R9, R11, R12);
    R1 = result.errorOrReturnAddress, R2 = result.sioControlOrCallback, R3 = result.callbackOrOldIme;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    SET_FLAGS_NZ(result.flagValue);
    cpu.c = result.carry;
    cpu.v = 0;
    RETURN_TO_CALLER();
}

/* ── STWI_send_MS_ChangeREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

/* STWI_send_MS_ChangeREQ: 0814C720-0814C744 THUMB, bn6f libs.s:19033
 *
 * Sends the master/slave change request to the wireless adapter. STWI_init
 * prepares the link for the request. If it accepts it, the request is given no
 * parameter words and the command is started. */

enum {
    REQUEST_MS_CHANGE = 0x27,                  /* wireless adapter command: swap master and slave */
    START_COMMAND_RETURN_ADDRESS = 0x0814C73B, /* left behind by STWI_start_Command */
    START_COMMAND_SIO_CONTROL = 0x5083         /* serial control value STWI_start_Command wrote last */
};

/* The context words are handed on to STWI_init unchanged. */
ChangeRequestResult send_ms_change_request(u32 context_a, u32 context_b, u32 context_c, u32 context_d, u32 context_e,
                                           u32 context_f) {
    StwiInitResult init =
        stwi_init_STWI_init(REQUEST_MS_CHANGE, context_a, context_b, context_c, context_d, context_e, context_f);
    u32 status = init.failed & 0xFFFF;

    ChangeRequestResult result;
    if (status != 0) {
        /* Refused: report the status (compared with 0, so carry is set). */
        result.handoff = status;
        result.left = init;
        result.status = status;
        result.carry = true;
        return result;
    }

    pSTWIWork->reqLength = 0;
    StwiStartResult start = stwi_start_command();

    result.handoff = START_COMMAND_RETURN_ADDRESS;
    result.left = (StwiInitResult){status, START_COMMAND_SIO_CONTROL, start.old_ime};
    result.status = status;
    result.carry = start.carry;
    return result;
}

/* STWI_send_MS_ChangeREQ: r3 r7 r8 r9 r11 r12 in; r1 r2 r3 and nz/c/v out. */
Next STWI_send_MS_ChangeREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    ChangeRequestResult result = send_ms_change_request(R3, R7, R8, R9, R11, R12);
    R1 = result.handoff, R2 = result.left.callback_or_sio_control, R3 = result.left.sending_or_callback;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    SET_FLAGS_NZ(result.status);
    cpu.c = result.carry, cpu.v = false;
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataReadyAndChangeREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_DATA_READY_AND_CHANGE = 0x28,
};

/* Outgoing packet buffer, layout as this function uses it: a four byte payload after a four byte head. */
typedef struct {
    u8 pad_00[4];
    u8 Flag;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
} StwiPacketBuffer;

/* STWI link work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 RequestPending;
    u8 pad_05[31];
    StwiPacketBuffer *PacketBuffer;
} StwiLinkWork;

/* Send a DataReady + ChangeREQ command on the STWI link.
 * Initializes the request first and does nothing else if that is refused.
 * flag == 0: clears the pending-request byte only.
 * flag != 0: sets the pending-request byte and writes the flag into the packet buffer,
 *            followed by three zero bytes. Then starts the command.
 * The other parameters are only handed on to STWI_init. */
static void send_data_ready_and_change_req(u8 flag, u32 init_arg_a, u32 init_arg_b, u32 init_arg_c, u32 init_arg_d,
                                           u32 init_arg_e) {
    /* The second argument of STWI_init is not an input of this function. */
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_DATA_READY_AND_CHANGE, 0, init_arg_a, init_arg_b, init_arg_c,
                                              init_arg_d, init_arg_e);
    if (init.failed != 0) {
        return;
    }

    StwiLinkWork *work = (StwiLinkWork *)pSTWIWork;
    if (flag == 0) {
        work->RequestPending = 0;
    } else {
        work->RequestPending = 1;
        StwiPacketBuffer *packet = work->PacketBuffer;
        packet->Flag = flag;
        packet->unk_05 = 0;
        packet->unk_06 = 0;
        packet->unk_07 = 0;
    }
    stwi_start_command();
}

/* STWI_send_DataReadyAndChangeREQ: r0 = flag byte; r7..r12 are passed on to STWI_init. */
Next STWI_send_DataReadyAndChangeREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_data_ready_and_change_req((u8)R0, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_DisconnectedAndChangeREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_DisconnectedAndChangeREQ(void) {
    stwi_start_command();
}

enum { STWI_REQUEST_DISCONNECTED_AND_CHANGE = 0x29 };

/* Outgoing command packet, layout as this function uses it: the payload follows a 4-byte header. */
typedef struct {
    u8 pad_00[4];
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
} StwiCommandPacket;

/* Wireless link work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 requestPending;
    u8 pad_05[0x1F];
    StwiCommandPacket *commandPacket;
} StwiWork;

/* Send a Disconnected-and-change request: initialise the link for that command.
 * If that succeeds, write the 4-byte payload (first, second, 0, 0) into the
 * command packet of the link work area, then start the command.
 * The carried values are only handed on to the link initialisation. */
static void send_disconnected_and_change_req(u8 first, u8 second, u32 carried_a, u32 carried_b, u32 carried_c,
                                             u32 carried_d, u32 carried_e) {
    /* The second argument of the initialisation is not an input of this request.
     * Only the low halfword of the initialisation result is tested. */
    u16 failed = stwi_init_STWI_init(STWI_REQUEST_DISCONNECTED_AND_CHANGE, 0, carried_a, carried_b, carried_c,
                                     carried_d, carried_e)
                     .failed;
    if (failed != 0) {
        return;
    }

    /* Flag the work area as having a pending request. */
    ((StwiWork *)pSTWIWork)->requestPending = 1;

    /* Re-read the work pointer, as the original does. */
    StwiCommandPacket *packet = ((StwiWork *)pSTWIWork)->commandPacket;
    packet->unk_04 = first;
    packet->unk_05 = second;
    packet->unk_06 = 0;
    packet->unk_07 = 0;

    call_STWI_start_Command_STWI_send_DisconnectedAndChangeREQ();
}

/* STWI_send_DisconnectedAndChangeREQ(r0 = first payload byte, r1 = second; r7-r9, r11, r12 passed through) */
Next STWI_send_DisconnectedAndChangeREQ(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    send_disconnected_and_change_req((u8)R0, (u8)R1, R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_ResumeRetransmitAndChangeREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_RESUME_RETRANSMIT_AND_CHANGE = 0x37,
};

/* Ask the wireless adapter to resume retransmission and apply a change: if STWI_init
 * accepts the request, clear the byte at +4 of the STWI work block and start sending.
 * The arguments after the request are handed on to STWI_init.
 * Returns STWI_init's sending flag or callback if refused, else the interrupt master
 * enable value saved by the command start. */
u32 request_resume_retransmit_and_change(u32 sending_flag, u32 callback_value_a, u32 callback_value_b,
                                         u32 callback_value_c, u32 callback_value_d, u32 callback_value_e) {
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_RESUME_RETRANSMIT_AND_CHANGE, sending_flag, callback_value_a,
                                              callback_value_b, callback_value_c, callback_value_d, callback_value_e);
    if (init.failed != 0) {
        return init.sending_or_callback;
    }

    Rec_send_resume_retransmit_and_change_req_stwi_work *stwi_work =
        (Rec_send_resume_retransmit_and_change_req_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    return stwi_start_command().old_ime;
}

/* STWI_send_ResumeRetransmitAndChangeREQ, 0x0814C7D4 (bn6f), for C callers, which
 * have no values to hand on to STWI_init beyond the request. */
void send_resume_retransmit_and_change_req(void) {
    request_resume_retransmit_and_change(0, 0, 0, 0, 0, 0);
}

/* STWI_send_ResumeRetransmitAndChangeREQ() -> r3 */
Next STWI_send_ResumeRetransmitAndChangeREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    R3 = request_resume_retransmit_and_change(R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_DisconnectREQ ── */
/* Wireless link work area and its outgoing packet; layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u32 SlotMask; /* the disconnect request's one parameter word */
} DisconnectRequestPacket;

typedef struct {
    u8 pad_00[4];
    u8 RequestLength; /* number of parameter words in the request */
    u8 pad_05[0x1F];
    DisconnectRequestPacket *TxPacket;
} DisconnectRequestWork;

enum { STWI_COMMAND_DISCONNECT = 0x30 };

StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

/* Ask the wireless adapter to disconnect the slots named in the low byte of
 * packed_slot_mask. Nothing is sent if STWI_init refuses the request.
 * The carried values are handed through to STWI_init. */
void send_disconnect_request(u32 packed_slot_mask, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d,
                             u32 carried_e) {
    u8 slot_mask = packed_slot_mask;

    /* This function has no incoming value for STWI_init's second argument.
     * Only the low 16 bits of the refusal result are tested. */
    StwiInitResult init =
        stwi_init_STWI_init(STWI_COMMAND_DISCONNECT, 0, carried_a, carried_b, carried_c, carried_d, carried_e);
    if ((u16)init.failed != 0) {
        return;
    }

    ((DisconnectRequestWork *)pSTWIWork)->RequestLength = 1;
    ((DisconnectRequestWork *)pSTWIWork)->TxPacket->SlotMask = slot_mask;

    stwi_start_command();
}

/* STWI_send_DisconnectREQ: thin adapter. r0 carries the packed slot mask. */
Next STWI_send_DisconnectREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_disconnect_request(R0, R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_TestModeREQ ── */
StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_TestModeREQ(void) {
    stwi_start_command();
}

StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

enum {
    STWI_INIT_TEST_MODE = 0x31,  /* STWI command id of the test-mode request */
    TEST_MODE_ARGUMENT_SHIFT = 8 /* the argument byte sits above the mode byte */
};

/* STWI work block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 requestPending;
    u8 pad_05[0x1F];
    Rec_send_test_mode_request_command_buffer *commandBuffer;
} StwiTestModeWork;

/* Sends a test-mode request if STWI init succeeds.
 * The request is written into the command buffer as (argument << 8) | mode,
 * and the command is then started.
 * The init_value parameters are only handed on to STWI init. */
void send_test_mode_request(u8 mode, u8 argument, u32 init_value_a, u32 init_value_b, u32 init_value_c,
                            u32 init_value_d, u32 init_value_e) {
    /* The second argument of STWI init is not an input of this request. */
    StwiInitResult init = stwi_init_STWI_init(STWI_INIT_TEST_MODE, 0, init_value_a, init_value_b, init_value_c,
                                              init_value_d, init_value_e);

    if (init.failed != 0) {
        return;
    }

    ((StwiTestModeWork *)pSTWIWork)->requestPending = 1;

    Rec_send_test_mode_request_command_buffer *command_buffer = ((StwiTestModeWork *)pSTWIWork)->commandBuffer;
    command_buffer->unk_04 = (argument << TEST_MODE_ARGUMENT_SHIFT) | mode;

    call_STWI_start_Command_STWI_send_TestModeREQ();
}

/* STWI_send_TestModeREQ(r0 = mode, r1 = argument) -> no outputs */
Next STWI_send_TestModeREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_test_mode_request((u8)R0, (u8)R1, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_CPR_StartREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    CPR_START_REQUEST = 0x32, /* wireless adapter command: start connect recovery */
    CPR_START_PARAM_WORDS = 2 /* parameter words sent with that command */
};

/* Outgoing command packet, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u32 PeerIds; /* peer ID in the high halfword, own ID in the low one */
    u32 SlotMask;
} StwiCprStartPacket;

/* Wireless link work block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 RequestLength; /* parameter words in the packet */
    u8 pad_05[0x1F];
    StwiCprStartPacket *TxPacket;
} StwiCprWork;

/* Sends a CPR start (connect recovery) request. Initialises STWI for the command.
 * If that succeeds, fills the parameter words of the outgoing packet with the two
 * IDs and the slot mask, then starts the command.
 *
 * The passThrough values are only handed on to STWI_init. */
void send_cpr_start_req(u32 peerId, u32 ownId, u32 slotMask, u32 passThrough7, u32 passThrough8, u32 passThrough9,
                        u32 passThrough11, u32 passThrough12) {
    /* STWI_init's second argument reaches only a refusal callback, and none of those registered reads it. */
    StwiInitResult init = stwi_init_STWI_init(CPR_START_REQUEST, 0, passThrough7, passThrough8, passThrough9,
                                              passThrough11, passThrough12);

    if (init.failed != 0) {
        return;
    }

    ((StwiCprWork *)pSTWIWork)->RequestLength = CPR_START_PARAM_WORDS;

    /* The work pointer is read again to reach the packet. */
    StwiCprStartPacket *packet = ((StwiCprWork *)pSTWIWork)->TxPacket;
    packet->PeerIds = (peerId << 16) | (u16)ownId;
    packet->SlotMask = (u8)slotMask;

    stwi_start_command();
}

/* STWI_send_CPR_StartREQ (0814C860): thin adapter. */
Next STWI_send_CPR_StartREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_cpr_start_req(R0, R1, R2, R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_CPR_PollingREQ ── */
enum {
    STWI_REQUEST_CPR_POLLING = 0x33 /* command: connect-recovery polling */
};

StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

/* STWI_send_CPR_PollingREQ: send the connect-recovery polling request to the wireless link chip.
 * Initializes the link state for the request; if that is accepted (low 16 bits of the
 * status are zero), clears byte 4 of the STWI work struct and starts the command.
 * The carried values are handed through to the initialization. */
void stwi_send_cpr_polling_req(u32 carried_first, u32 carried_second, u32 carried_third, u32 carried_fourth,
                               u32 carried_fifth) {
    /* The second argument of the initialization only feeds a result that is not read here. */
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_CPR_POLLING, 0, carried_first, carried_second, carried_third,
                                              carried_fourth, carried_fifth);
    u16 init_status = init.failed;

    if (init_status != 0) {
        return;
    }

    Rec_stwi_send_cpr_polling_req_stwi_work *stwi_work = (Rec_stwi_send_cpr_polling_req_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    stwi_start_command();
}

/* STWI_send_CPR_PollingREQ (0814C89C): thin adapter. */
Next STWI_send_CPR_PollingREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    stwi_send_cpr_polling_req(R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_CPR_EndREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_CPR_END = 0x34 /* wireless command that ends a connection recovery */
};

/* STWI_send_CPR_EndREQ: queue the CPR end-request.
 * Initialises the STWI command for the request. Unless init refuses it,
 * clears the byte at offset 4 of the STWI work struct and starts the command. */
void send_CPR_EndREQ(u32 arg7, u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_CPR_END, 0, arg7, arg8, arg9, arg11, arg12);
    if (init.failed != 0) {
        return;
    }

    Rec_send_CPR_EndREQ_stwi_work *stwi_work =
        (Rec_send_CPR_EndREQ_stwi_work *)pSTWIWork; /* pointer stored in pSTWIWork */
    stwi_work->unk_04 = 0;
    stwi_start_command();
}

/* STWI_send_CPR_EndREQ: no results; the saved registers are kept as they were at entry. */
Next STWI_send_CPR_EndREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    send_CPR_EndREQ(R7, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_send_StopModeREQ ── */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
StwiStartResult stwi_start_command(void);

enum {
    STWI_REQUEST_STOP_MODE = 0x3D,          /* wireless adapter command ID: stop mode */
    STOP_MODE_STARTED_SIO_CONTROL = 0x5083, /* serial control value left behind once the command is started */
};

/* Send the wireless adapter's StopMode request: set up the link for the command and,
 * unless the setup refuses it, clear the work area's flag byte and start sending.
 * Returns the value left over by the last step, which the caller receives. */
u32 send_stop_mode_request(u32 init_arg, u32 in_r7, u32 in_r8, u32 in_r9, u32 in_r11, u32 in_r12) {
    StwiInitResult init = stwi_init_STWI_init(STWI_REQUEST_STOP_MODE, init_arg, in_r7, in_r8, in_r9, in_r11, in_r12);
    u16 init_status = init.failed;
    if (init_status != 0) {
        return init.callback_or_sio_control;
    }

    Rec_send_stop_mode_request_stwi_work *stwi_work = (Rec_send_stop_mode_request_stwi_work *)pSTWIWork;
    stwi_work->unk_04 = 0;
    stwi_start_command();
    return STOP_MODE_STARTED_SIO_CONTROL;
}

Next STWI_send_StopModeREQ(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    R2 = send_stop_mode_request(R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_intr_timer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r5, r6, r7;
    bool z, n, c, v;
} call_STWI_set_timer_result;
/* register form: generated wrapper: STWI_set_timer has no typed C interface yet */
static inline call_STWI_set_timer_result call_STWI_set_timer(u32 r0) {
    R0 = r0;
    GUEST_CALL(STWI_set_timer);
    return (call_STWI_set_timer_result){
        R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

void stop_stwi_timer(void);
/* generated wrapper: STWI_stop_timer calls its typed function stop_stwi_timer directly (C values, no guest registers) */
static inline void call_STWI_stop_timer(void) {
    stop_stwi_timer();
}

typedef struct {
    u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_STWI_restart_Command_result;
/* register form: generated wrapper: STWI_restart_Command has no typed C interface yet */
static inline call_STWI_restart_Command_result call_STWI_restart_Command(void) {
    GUEST_CALL(STWI_restart_Command);
    return (call_STWI_restart_Command_result){
        R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r3;
} call_STWI_reset_ClockCounter_result;
/* register form: generated wrapper: STWI_reset_ClockCounter has no typed C interface yet */
static inline call_STWI_reset_ClockCounter_result call_STWI_reset_ClockCounter(void) {
    GUEST_CALL(STWI_reset_ClockCounter);
    return (call_STWI_reset_ClockCounter_result){R1, R3};
}

typedef struct {
    u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer call_rfu_callFuncByPtr_814DA68_STWI_intr_timer(
    u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer){
        R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Offsets in the wireless-adapter driver's work area (*pSTWIWork) */
#define STWI_TIMER_STATE    0x0C
#define STWI_TIMER_FIRED    0x10
#define STWI_ERROR_CALLBACK 0x18

/* STWI_restart_Command returns through r1, so it leaves the original's
 * return address (Thumb) there. */
#define STWI_RESTART_RETURN_ADDRESS 0x0814C945

enum {
    STWI_TIMER_RESTART = 1, /* stop the timer and resend the command */
    STWI_TIMER_WAIT = 2,    /* first wait elapsed: arm a 0x32 timer */
    STWI_TIMER_TIMEOUT = 3, /* no clock from the adapter: give up */
    STWI_TIMER_RETRY = 4    /* same handling as RESTART */
};

/* What the interrupt handler leaves behind in r0-r2 and the flags */
typedef struct {
    u32 r0, r1, r2;
    u32 flag_value; /* value whose N/Z the flags reflect */
    bool carry, overflow;
} StwiTimerResult_STWI_intr_timer;

/* A value that produces the given N and Z flags */
static u32 value_with_flags_STWI_intr_timer(bool z, bool n) {
    if (z) {
        return 0;
    }
    return n ? 0x80000000u : 1;
}

/* register form: the library's error callback takes the request id in r0, which the
 * generated wrapper of rfu_callFuncByPtr_814DA68 cannot pass; r4 is kept across the
 * callback, and the flags on entry are those of the original's "no error" argument. */
static call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer report_stwi_error(u32 request, u32 error, u32 callback) {
    u32 saved_r4 = R4;
    call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer result;

    R0 = request;
    SET_FLAGS_CMP(error, 0);
    result = call_rfu_callFuncByPtr_814DA68_STWI_intr_timer(error, callback);
    R4 = saved_r4;
    return result;
}

/* Timer interrupt of the wireless adapter driver: act on the timer state.
 * r0 ends up holding the return address; r2 is unchanged if there is nothing to do. */
static StwiTimerResult_STWI_intr_timer handle_stwi_timer(u32 r2, u32 return_address) {
    u32 work = LD32(A_pSTWIWork);
    u32 state = LD32(work + STWI_TIMER_STATE);
    StwiTimerResult_STWI_intr_timer result;

    result.r0 = return_address;
    result.r1 = work;
    result.r2 = r2;

    switch (state) {
    case STWI_TIMER_WAIT: {
        call_STWI_set_timer_result timer;

        ST8(work + STWI_TIMER_FIRED, 1);
        timer = call_STWI_set_timer(0x32);
        result.r1 = timer.r1;
        result.r2 = timer.r2;
        result.flag_value = value_with_flags_STWI_intr_timer(timer.z, timer.n);
        result.carry = timer.c;
        result.overflow = timer.v;
        break;
    }

    case STWI_TIMER_RESTART:
    case STWI_TIMER_RETRY: {
        call_STWI_restart_Command_result restart;

        call_STWI_stop_timer();
        restart = call_STWI_restart_Command();
        result.r1 = STWI_RESTART_RETURN_ADDRESS;
        result.r2 = restart.r2;
        result.flag_value = value_with_flags_STWI_intr_timer(restart.z, restart.n);
        result.carry = restart.c;
        result.overflow = restart.v;
        break;
    }

    case STWI_TIMER_TIMEOUT: {
        call_STWI_reset_ClockCounter_result counter;
        u32 callback;

        ST8(work + STWI_TIMER_FIRED, 1);
        call_STWI_stop_timer();
        counter = call_STWI_reset_ClockCounter();

        /* report the failure to the library's callback, if one is installed */
        callback = LD32(LD32(A_pSTWIWork) + STWI_ERROR_CALLBACK);
        if (callback != 0) {
            call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer report = report_stwi_error(0xFF, 0, callback);

            result.r1 = report.r1;
            result.r2 = report.r2;
            result.flag_value = value_with_flags_STWI_intr_timer(report.z, report.n);
            result.carry = report.c;
            result.overflow = report.v;
        } else {
            result.r1 = counter.r1;
            result.r2 = callback;
            result.flag_value = 0;
            result.carry = true;
            result.overflow = false;
        }
        break;
    }

    default: {
        /* nothing to do; only the flags of the last dispatch compare remain */
        u32 compared = state == 0 ? STWI_TIMER_RESTART : STWI_TIMER_RETRY;
        u32 difference = state - compared;

        result.flag_value = difference;
        result.carry = state >= compared;
        result.overflow = (((state ^ compared) & (state ^ difference)) >> 31) != 0;
        break;
    }
    }

    return result;
}

/* STWI_intr_timer() */
Next STWI_intr_timer(void) {
    StwiTimerResult_STWI_intr_timer result = handle_stwi_timer(R2, LR);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_NZ(result.flag_value);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── STWI_set_timer ── */
/* The STWI timeouts this routine knows, in milliseconds: each has its own timer reload value
 * and state code. */
enum {
    STWI_TIMEOUT_50_MS = 50,
    STWI_TIMEOUT_80_MS = 80,
    STWI_TIMEOUT_100_MS = 100,
    STWI_TIMEOUT_130_MS = 130,

    STWI_RELOAD_50_MS = 0xFCCB,
    STWI_RELOAD_80_MS = 0xFAE0,
    STWI_RELOAD_100_MS = 0xF996,
    STWI_RELOAD_130_MS = 0xF7AD,

    STWI_TIMER_STATE_NONE = 0,
    STWI_TIMER_STATE_50_MS = 1,
    STWI_TIMER_STATE_80_MS = 2,
    STWI_TIMER_STATE_100_MS = 3,
    STWI_TIMER_STATE_130_MS = 4,

    TIMER_REGS_PER_TIMER = 2, /* halfword registers of one timer: reload, then control */
    TIMER_CONTROL_INDEX = 1,
    TIMER_CONTROL_START = 0xC3, /* enable, IRQ on overflow, slowest prescaler */

    TIMER0_IRQ_FLAG = 8, /* interrupt flag of timer 0; each later timer is one bit higher */
    WORD_BITS_STWI_set_timer = 32
};

/* Start the STWI timer for a timeout. The timer slot comes from the STWI work struct. The known
 * timeouts also load their reload value and note their state code in the work struct.
 * Returns the carry left by the last compare or shift. */
bool reprogram_stwi_timer(u32 timeout_ms) {

    STWIWork *work = pSTWIWork;
    u32 slot = work->unk_0A; /* timer index */
    volatile u16 *timer = &REG_TM0CNT_L + slot * TIMER_REGS_PER_TIMER;
    u16 reload_value = 0;
    u32 state = STWI_TIMER_STATE_NONE;
    u32 irq_bits;
    bool carry;

    REG_IME = 0; /* stop interrupts while reprogramming */

    /* Choose the reload value for this timeout; the compare chain also decides the carry. */
    if (timeout_ms == STWI_TIMEOUT_80_MS) {
        carry = true;
        reload_value = STWI_RELOAD_80_MS;
        state = STWI_TIMER_STATE_80_MS;
    } else if (timeout_ms > STWI_TIMEOUT_80_MS) {
        carry = timeout_ms >= STWI_TIMEOUT_100_MS;
        if (timeout_ms == STWI_TIMEOUT_100_MS) {
            reload_value = STWI_RELOAD_100_MS;
            state = STWI_TIMER_STATE_100_MS;
        } else {
            carry = timeout_ms >= STWI_TIMEOUT_130_MS;
            if (timeout_ms == STWI_TIMEOUT_130_MS) {
                reload_value = STWI_RELOAD_130_MS;
                state = STWI_TIMER_STATE_130_MS;
            }
        }
    } else {
        carry = timeout_ms >= STWI_TIMEOUT_50_MS;
        if (timeout_ms == STWI_TIMEOUT_50_MS) {
            reload_value = STWI_RELOAD_50_MS;
            state = STWI_TIMER_STATE_50_MS;
        }
    }

    if (state != STWI_TIMER_STATE_NONE) {
        timer[0] = reload_value;
        work->unk_0C = state;
    }

    timer[TIMER_CONTROL_INDEX] = TIMER_CONTROL_START;

    /* IRQ acknowledge bit for this timer. A shift of a whole word or more gives 0. */
    irq_bits = 0;
    if (slot < WORD_BITS_STWI_set_timer) {
        irq_bits = TIMER0_IRQ_FLAG << slot;
    }

    /* Carry out of that shift: unchanged for a shift of 0, clear beyond a whole word. */
    if (slot > WORD_BITS_STWI_set_timer) {
        carry = false;
    } else if (slot != 0) {
        carry = ((TIMER0_IRQ_FLAG >> (WORD_BITS_STWI_set_timer - slot)) & 1) != 0;
    }

    REG_IF = irq_bits;
    REG_IME = 1; /* re-enable interrupts */

    return carry;
}

Next STWI_set_timer(void) {
    R3 = R0 & 0xFF;
    bool carry = reprogram_stwi_timer(R3);
    R1 = A_InterruptMasterEnableRegister;
    R2 = A_InterruptRequestFlags_IRQAcknowledge;
    SET_FLAGS_NZ(1);
    cpu.c = carry;
    cpu.v = false;
    RETURN_TO_CALLER();
}

/* ── STWI_stop_timer ── */
/* Stop the STWI timer: zero its work-struct counter field, then clear the
 * reload value and control register of the hardware timer channel it uses. */
void stop_stwi_timer(void) {
    enum { HALFWORDS_PER_TIMER = 2 }; /* each timer has a reload and a control halfword */

    u8 *work_bytes = (u8 *)pSTWIWork;
    u32 misalignment = (uintptr_t)work_bytes & (sizeof(u32) - 1);
    Rec_stop_stwi_timer_work *work = (Rec_stop_stwi_timer_work *)work_bytes;

    /* clear the whole aligned word holding the counter: a GBA word store ignores the low address bits */
    u8 *counter_bytes = (u8 *)&work->unk_0C;
    *(u32 *)(counter_bytes - misalignment) = 0;

    u32 channel = work->unk_0A; /* hardware timer index used by STWI */
    u32 register_index = channel * HALFWORDS_PER_TIMER;
    (&REG_TM0CNT_L)[register_index] = 0;
    (&REG_TM0CNT_H)[register_index] = 0;
}

/* STWI_stop_timer: no inputs, no outputs; returns to the caller. */
Next STWI_stop_timer(void) {
    stop_stwi_timer();
    RETURN_TO_CALLER();
}

/* ── STWI_init ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r7, r8, r9, r10, r11, r12;
} call_rfu_callFuncByPtr_814DA68_result_STWI_init;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_STWI_init call_rfu_callFuncByPtr_814DA68_STWI_init(u32 r0, u32 r1,
                                                                                                       u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_STWI_init){R2, R3, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r7, r8, r9, r10, r11, r12;
} call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init;
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init
call_rfu_dispatchCallFromCallback_814DA6C_STWI_init(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    R0 = r0;
    R1 = r1;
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
    GUEST_CALL(rfu_dispatchCallFromCallback_814DA6C);
    call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init left = {R2, R3, R7, R8, R9, R10, R11, R12};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    return left;
}

/* Fields of the STWI work area (the wireless adapter's command state) */
#define STWI_WORK_STATE       0x00
#define STWI_WORK_REQ_LENGTH  0x04
#define STWI_WORK_REQ_NEXT    0x05
#define STWI_WORK_REQ_COMMAND 0x06
#define STWI_WORK_ACK_LENGTH  0x07
#define STWI_WORK_ACK_NEXT    0x08
#define STWI_WORK_ACK_COMMAND 0x09
#define STWI_WORK_DATA_COUNT  0x0C
#define STWI_WORK_TIMER_STATE 0x10
#define STWI_WORK_ERROR       0x12
#define STWI_WORK_MS_MODE     0x14
#define STWI_WORK_RECOVERY    0x15
#define STWI_WORK_CALLBACK    0x18
#define STWI_WORK_SENDING     0x2C

enum {
    STWI_ERROR_REQUEST_PENDING = 2, /* a request is already being sent */
    STWI_ERROR_CLOCK_SLAVE = 4,     /* the adapter is driving the clock */
    STWI_ERROR_INTERRUPTS_OFF = 6
};

#define SIO_MODE_GENERAL_TO_NORMAL 0x100
#define SIO_CONTROL_FROM_MODE      0xC /* SIO control register sits this far below the mode register */
#define SIO_CONTROL_WIRELESS       0x5003

/* Prepare the wireless adapter link to send command `request`.
 * On refusal, records the error and reports it to the registered callback. */
StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    StwiInitResult result;
    u32 command = (u8)request;
    u32 work, sending, callback;

    result.failed = 1;

    if (REG_IME == 0) {
        work = (u32)(uintptr_t)pSTWIWork;
        ST16(work + STWI_WORK_ERROR, STWI_ERROR_INTERRUPTS_OFF);
        callback = LD32(work + STWI_WORK_CALLBACK);
        result.callback_or_sio_control = callback;
        result.sending_or_callback = r3;
        if (callback != 0) {
            call_rfu_callFuncByPtr_814DA68_result_STWI_init called =
                call_rfu_callFuncByPtr_814DA68_STWI_init(command, LD16(work + STWI_WORK_ERROR), callback, r3);
            result.callback_or_sio_control = called.r2;
            result.sending_or_callback = called.r3;
        }
        return result;
    }

    work = (u32)(uintptr_t)pSTWIWork;
    sending = work + STWI_WORK_SENDING;

    if (LD8(sending) == 1) {
        ST16(work + STWI_WORK_ERROR, STWI_ERROR_REQUEST_PENDING);
        ST8(sending, 0);
        work = (u32)(uintptr_t)pSTWIWork;
        callback = LD32(work + STWI_WORK_CALLBACK);
        result.callback_or_sio_control = callback;
        result.sending_or_callback = sending;
        if (callback != 0) {
            call_rfu_callFuncByPtr_814DA68_result_STWI_init called =
                call_rfu_callFuncByPtr_814DA68_STWI_init(command, LD16(work + STWI_WORK_ERROR), callback, sending);
            result.callback_or_sio_control = called.r2;
            result.sending_or_callback = called.r3;
        }
        return result;
    }

    if (LD8(work + STWI_WORK_MS_MODE) == 0) {
        ST16(work + STWI_WORK_ERROR, STWI_ERROR_CLOCK_SLAVE);
        callback = LD32(work + STWI_WORK_CALLBACK);
        result.callback_or_sio_control = work;
        result.sending_or_callback = callback;
        if (callback != 0) {
            call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init called =
                call_rfu_dispatchCallFromCallback_814DA6C_STWI_init(command, LD16(work + STWI_WORK_ERROR), work,
                                                                    callback, A_pSTWIWork, command, command, r7, r8, r9,
                                                                    r11, r12);
            result.callback_or_sio_control = called.r2;
            result.sending_or_callback = called.r3;
        }
        return result;
    }

    /* Accept the request: clear the transfer state */
    ST8(sending, 1);
    ST8((u32)(uintptr_t)pSTWIWork + STWI_WORK_REQ_COMMAND, command);
    work = (u32)(uintptr_t)pSTWIWork;
    ST32(work + STWI_WORK_STATE, 0);
    ST8(work + STWI_WORK_REQ_LENGTH, 0);
    ST8((u32)(uintptr_t)pSTWIWork + STWI_WORK_REQ_NEXT, 0);
    ST8((u32)(uintptr_t)pSTWIWork + STWI_WORK_ACK_LENGTH, 0);
    ST8((u32)(uintptr_t)pSTWIWork + STWI_WORK_ACK_NEXT, 0);
    ST8((u32)(uintptr_t)pSTWIWork + STWI_WORK_ACK_COMMAND, 0);
    work = (u32)(uintptr_t)pSTWIWork;
    ST32(work + STWI_WORK_DATA_COUNT, 0);
    ST8(work + STWI_WORK_TIMER_STATE, 0);
    work = (u32)(uintptr_t)pSTWIWork;
    ST16(work + STWI_WORK_ERROR, 0);
    ST8(work + STWI_WORK_RECOVERY, 0);

    /* Reconfigure the serial port for the adapter */
    REG_RCNT = SIO_MODE_GENERAL_TO_NORMAL;
    ST16(A_SIOModeSelect_GeneralPurposeData - SIO_CONTROL_FROM_MODE, SIO_CONTROL_WIRELESS);

    result.failed = 0;
    result.callback_or_sio_control = SIO_CONTROL_WIRELESS;
    result.sending_or_callback = sending;
    return result;
}

/* STWI_init(r0 = request command) -> r0 = 1 if refused, 0 if ready.
 * r4-r6 are saved and restored; r1 is left holding the return address. */
Next STWI_init(void) {
    u32 returnAddress = LR, savedR4 = R4, savedR5 = R5, savedR6 = R6;
    StwiInitResult result = stwi_init_STWI_init(R0, R3, R7, R8, R9, R11, R12);
    R0 = result.failed;
    R1 = returnAddress;
    R2 = result.callback_or_sio_control;
    R3 = result.sending_or_callback;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_start_Command ── */
/* STWI serial command start (STWI_start_Command, 0814CB1C).
 * Builds the command word from the STWI work block, starts the transfer,
 * and reconfigures the serial interrupt. */

#define STWI_CMD_MAGIC 0x99660000u /* upper half of every command word */
#define STWI_IE_TIMER0 8u          /* IE bit of timer 0; shifted to pick the timer */

enum {
    STWI_SIO_CONTROL_VALUE = 0x5083, /* multi-player serial mode, started, IRQ on */
    STWI_IE_SERIAL = 0x0080,         /* IE bit of the serial interrupt */
    IE_SHIFT_LIMIT = 32,             /* shifts this large leave no bit */
    IE_CARRY_SHIFT = 29              /* shift that pushes the timer 0 bit out into carry */
};

StwiStartResult stwi_start_command(void) {
    StwiStartResult result;
    Rec_stwi_start_command_work *work = (Rec_stwi_start_command_work *)pSTWIWork;
    u32 *command_buffer = pSTWIWork->CommandWords;

    /* Build the command word and store it in the command buffer. */
    *command_buffer = STWI_CMD_MAGIC | (work->unk_04 << 8) | work->unk_06;

    /* Both SIO data halves get the buffer's first word, read back after the store. */
    *(volatile u32 *)&REG_SIOMULTI0 = *pSTWIWork->CommandWords;

    /* Mark the transfer as started. */
    work->unk_00 = 0;
    work->unk_05 = 1;

    /* Disable interrupts while the serial IRQ settings change. */
    result.old_ime = REG_IME;
    REG_IME = 0;

    /* Enable the selected timer interrupt and the serial interrupt.
     * The carry is the bit shifted out while selecting the timer. */
    {
        u32 timer_shift = work->unk_0A;
        u32 timer_irq_bit_STWI_start_Command = (timer_shift < IE_SHIFT_LIMIT) ? (STWI_IE_TIMER0 << timer_shift) : 0;

        result.carry = timer_shift == IE_CARRY_SHIFT;

        REG_IE |= timer_irq_bit_STWI_start_Command;
        REG_IE |= STWI_IE_SERIAL;
    }

    /* Restore the saved IME value and set the SIO control register. */
    REG_IME = result.old_ime;
    REG_SIOCNT = STWI_SIO_CONTROL_VALUE;

    return result;
}

/* Note: the original leaves V as it was on entry. The adapter sets V through
 * SET_FLAGS_ADD, which clears it, so V matches only when it was 0 on entry. */
Next STWI_start_Command(void) {
    StwiStartResult result = stwi_start_command();
    R1 = LR; /* the original pops its saved return address into r1 */
    R2 = STWI_SIO_CONTROL_VALUE;
    R3 = result.old_ime;
    /* 0 + 0 gives Z=1, C=0; 0xFFFFFFFF + 1 gives Z=1, C=1. */
    SET_FLAGS_ADD(0u - result.carry, result.carry);
    RETURN_TO_CALLER();
}

/* ── STWI_restart_Command ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StwiStartResult stwi_start_command(void);
typedef struct {
    u32 value;
    u32 old_ime;
    bool c;
    bool v;
} call_STWI_start_Command_result;
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline call_STWI_start_Command_result call_STWI_start_Command(void) {
    StwiStartResult result = stwi_start_command();
    return (call_STWI_start_Command_result){
        0x5083, result.old_ime, (u32)(0u - result.carry) + (u32)result.carry < (u32)(0u - result.carry),
        ((~((u32)(0u - result.carry) ^ (u32)result.carry) &
          ((u32)(0u - result.carry) ^ ((u32)(0u - result.carry) + (u32)result.carry))) >>
         31) != 0};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command
call_rfu_callFuncByPtr_814DA68_STWI_restart_Command(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

enum {

    STWI_MAX_RETRIES = 2,
    STWI_ERR_REQ_FAILED = 1,
    STWI_STATE_FINISHED = 4
};

/* register form: the callback reached through rfu_callFuncByPtr takes the command id in r0
 * (and may leave r3, the work pointer's address, untouched); the wrapper only sets r1 and r2. */
static call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command notify_request_end(u32 command, u32 error,
                                                                                     u32 callback) {
    R0 = command;
    R3 = A_pSTWIWork;
    return call_rfu_callFuncByPtr_814DA68_STWI_restart_Command(error, callback);
}

static RestartResult restart_result(u32 r2, u32 r3, bool c, bool v) {
    RestartResult result;

    result.r2 = r2;
    result.r3 = r3;
    if (c) {
        result.flagA = v ? 0x80000000u : 0xFFFFFFFFu;
        result.flagB = v ? 0x80000000u : 1;
    } else {
        result.flagA = v ? 0x7FFFFFFFu : 0;
        result.flagB = v ? 1 : 0;
    }
    return result;
}

/* Mark the current wireless request as failed, stop sending, and tell the request-end
 * callback if there is one. */
static RestartResult fail_request(void) {
    Rec_fail_request_work *work = (Rec_fail_request_work *)pSTWIWork;
    u32 callback;

    work->unk_12 = STWI_ERR_REQ_FAILED;
    work->unk_2C = 0;

    work = (Rec_fail_request_work *)pSTWIWork;
    callback = work->unk_18;
    if (callback != 0) {
        u32 command = work->unk_06;
        u32 error = work->unk_12;
        call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command called =
            notify_request_end(command, error, callback);
        return restart_result(called.r2, called.r3, called.c, called.v);
    }
    /* flags of the null-callback compare: C set, V clear */
    return restart_result(callback, A_pSTWIWork, true, false);
}

/* Retry the current wireless adapter command, giving up after two retries. */
RestartResult restart_command(void) {
    Rec_restart_command_work *work = (Rec_restart_command_work *)pSTWIWork;
    u32 retries = work->unk_15;
    u32 command;
    RestartResult result;

    if (retries < STWI_MAX_RETRIES) {
        work->unk_15 = retries + 1;
        call_STWI_start_Command_result started = call_STWI_start_Command();
        return restart_result(started.value, started.old_ime, started.c, started.v);
    }

    command = work->unk_06;
    if (command == 0x27 || command == 0x25 || command == 0x35 || command == 0x37) {
        return fail_request();
    }

    /* every other command also marks the library state as finished */
    result = fail_request();
    ST32((u32)(uintptr_t)pSTWIWork, STWI_STATE_FINISHED);
    return result;
}

/* STWI_restart_Command() -> r1 = return address, r2, r3, flags */
Next STWI_restart_Command(void) {
    u32 returnAddress = LR;
    RestartResult result = restart_command();
    R1 = returnAddress;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flagA, result.flagB);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── STWI_reset_ClockCounter ── */

enum {
    CLOCK_RESET_STATE = 5,                /* waiting state set by the reset */
    SIOCNT_32BIT_IRQ = 0x5003,            /* 32-bit mode, interrupt on, internal fast clock */
    SIOCNT_32BIT_IRQ_START = 0x5082,      /* second mode value, with the transfer enable bit set */
    SIODATA32_HALFWORDS_BELOW_SIOCNT = 4, /* from the SIO data register to SIO control */
    SIOCNT_FROM_SIODATA32 = SIODATA32_HALFWORDS_BELOW_SIOCNT * sizeof(u16) /* the same in bytes */
};

#define SIODATA32_RESET_WORD 0x80000000u

/* Reset the STWI clock counter and set up the SIO registers. */
void reset_clock_counter(void) {
    /* Set the clock counter state and clear the request length and next request. */
    STWIWork *work = pSTWIWork;
    work->state = CLOCK_RESET_STATE;
    work->reqLength = 0;
    work = pSTWIWork;
    work->reqNext = 0;

    /* Load the SIO data word, then write the SIO control settings in sequence. */
    volatile u32 *sio_data = (volatile u32 *)(&REG_SIOCNT - SIODATA32_HALFWORDS_BELOW_SIOCNT);
    *sio_data = SIODATA32_RESET_WORD;
    REG_SIOCNT = 0;
    REG_SIOCNT = SIOCNT_32BIT_IRQ;
    REG_SIOCNT = SIOCNT_32BIT_IRQ_START;
}

/* STWI_reset_ClockCounter(): outputs r1 (SIO control address), r3 (address of pSTWIWork). */
Next STWI_reset_ClockCounter(void) {
    reset_clock_counter();
    R1 = A_SIOData0_Parent__Multi_PlayerMode_ + SIOCNT_FROM_SIODATA32;
    R3 = A_pSTWIWork;
    RETURN_TO_CALLER();
}

/* ── AgbRFU_checkID ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_STWI_callback_id(u32 callback_id);
/* generated wrapper: STWI_set_Callback_ID calls its typed function set_STWI_callback_id directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_ID(u32 callback_id) {
    set_STWI_callback_id(callback_id);
}

void sio32_id_init(void);
/* generated wrapper: Sio32IDInit calls its typed function sio32_id_init directly (C values, no guest registers) */
static inline void call_Sio32IDInit(void) {
    sio32_id_init();
}

typedef struct {
    u32 r0, r4, r5, r7, r12;
} call_Sio32IDMain_result;
/* register form: generated wrapper: Sio32IDMain has no typed C interface yet */
static inline call_Sio32IDMain_result call_Sio32IDMain(void) {
    GUEST_CALL(Sio32IDMain);
    return (call_Sio32IDMain_result){R0, R4, R5, R7, R12};
}

/* Verification note: the previous attempt's 3 captured calls were all out of the test's domain,
 * so no behaviour was compared and no difference was reported. The logic below was rechecked
 * by reading it against the assembly; it still needs a test run that compares it. */

enum {
    CHECK_ID_WAIT_TICKS = 0x1F,  /* timer count to exceed between two ID-exchange attempts */
    CHECK_ID_TIMER_START = 0x83, /* timer control: enable, 1/1024 prescale */
    CHECK_ID_STWI_STATE = 0xA,   /* STWI work state during the ID check */
    CHECK_ID_STWI_TIMER = 0xA    /* offset of the timer number in the STWI work area */
};

/* Run the STWI timer until it passes CHECK_ID_WAIT_TICKS, then stop and clear it. */
static void wait_between_id_attempts(u32 timer) {
    u32 counter = timer;
    u32 control = timer + 2;

    ST16(control, 0);
    ST16(counter, 0);
    ST16(control, CHECK_ID_TIMER_START);
    while (LD16(counter) <= CHECK_ID_WAIT_TICKS) {
    }
    ST16(control, 0);
    ST16(counter, 0);
}

/* Check whether a Wireless Adapter is connected, by running the serial ID
 * exchange for up to (u8)(max_msec * 8) attempts.
 * Returns the adapter ID (0 if none answered), or -1 if interrupts are disabled.
 * With zero attempts, the result is `id` as passed in (the original's leftover r6). */
u32 check_wireless_adapter_id(u8 max_msec, u32 id) {
    u16 saved_interrupts;
    u32 timer;
    u8 attempts;

    if (REG_IME == 0) {
        return -1;
    }

    saved_interrupts = REG_IE;

    /* Hand the serial interrupt to the ID exchange. */
    ST32((u32)(uintptr_t)pSTWIWork, CHECK_ID_STWI_STATE);
    call_STWI_set_Callback_ID(A_Sio32IDIntr + 1);
    call_Sio32IDInit();

    /* The hardware timer selected by the STWI work area. */
    timer = A_Timer0Counter_Reload + LD8((u32)(uintptr_t)pSTWIWork + CHECK_ID_STWI_TIMER) * 4;

    for (attempts = max_msec << 3; attempts != 0; attempts--) {
        id = call_Sio32IDMain().r0;
        if (id != 0) {
            break;
        }
        wait_between_id_attempts(timer);
    }

    /* Restore the interrupt setup and detach the callback. */
    REG_IME = 0;
    REG_IE = saved_interrupts;
    REG_IME = 1;

    ST32((u32)(uintptr_t)pSTWIWork, 0);
    call_STWI_set_Callback_ID(0);

    return id;
}

/* AgbRFU_checkID(r0 = max wait in ms, r6 = result if no attempt is made) -> r0 = adapter ID.
 * r3 is left holding r8, from the original's restore of that register. */
Next AgbRFU_checkID(void) {
    R0 = check_wireless_adapter_id((u8)R0, R6);
    R3 = R8;
    RETURN_TO_CALLER();
}

/* ── Sio32IDInit ── */
/* Typed implementation of Sio32IDInit. The GBA serial I/O has to be put into a known state
 * before the link cable handshake, which is what this routine does. */
enum {
    SIO32ID_IRQ_TIMER0 = 1 << 3,      /* IE bit of timer 0; timer n is n bits higher */
    SIO32ID_IRQ_SERIAL = 1 << 7,      /* IE/IF bit of the serial interrupt */
    SIO32ID_MASK_BITS = 32,           /* width of the IRQ mask */
    SIO32ID_CNT_START = 1 << 7,       /* SIOCNT: start / busy */
    SIO32ID_CNT_32BIT_MODE = 1 << 12, /* SIOCNT: 32-bit transfer */
    SIO32ID_CNT_IRQ_ENABLE = 1 << 14, /* SIOCNT: interrupt on completion */
    SIO32ID_LINK_ID_WORDS = 3         /* words in the link ID buffer */
};

void sio32_id_init(void) {
    /* Disable IRQs at the master enable while we reconfigure IE. */
    REG_IME = 0;

    /* Disable the link timer's IRQ (the timer number is read from the STWI work area)
     * and the serial IRQ. A timer number that shifts the bit out of the mask
     * clears no timer bit. */
    {
        Rec_sio32_id_init_save_ptr *stwi_work = (Rec_sio32_id_init_save_ptr *)pSTWIWork;
        u32 timer = stwi_work->unk_0A;
        u32 mask = (timer < SIO32ID_MASK_BITS ? SIO32ID_IRQ_TIMER0 << timer : 0u) | SIO32ID_IRQ_SERIAL;
        REG_IE = REG_IE & ~mask;
    }

    /* Re-enable IRQs at the master enable. */
    REG_IME = 1;

    /* Clear the SIO mode select register so that SIOCNT chooses the serial mode. */
    REG_RCNT = 0;

    /* Select 32-bit transfers, then enable the serial IRQ and set the start bit. */
    REG_SIOCNT = SIO32ID_CNT_32BIT_MODE;
    REG_SIOCNT |= SIO32ID_CNT_IRQ_ENABLE | SIO32ID_CNT_START;

    /* Zero the link ID buffer. */
    for (u32 word = 0; word < SIO32ID_LINK_ID_WORDS; word++) {
        byte_2010CD0[word] = 0;
    }

    /* Acknowledge the SIO interrupt. */
    REG_IF = SIO32ID_IRQ_SERIAL;
}

Next Sio32IDInit(void) {
    sio32_id_init();
    RETURN_TO_CALLER();
}

/* ── Sio32IDMain ── */
/* Sio32IDMain (0x0814CD70): the 32-bit multiplayer ID handshake state machine.
 *
 * byte_2010CD0 starts a small RAM control block; byte_2010CD1 holds the current
 * stage. The stage is read on entry and returned to the caller alongside the
 * handshake result.
 *
 *   stage 0 -> activate: set the active byte, raise the SIO start bit, bracket
 *              the IE SIO-enable with IME 0 then IME 1, advance the stage byte
 *              to 1, and finally set bit 7 of SIOCNT's low byte. Returns 0.
 *   stage 1 -> if word_2010CDA (partner ID) is non-zero, mark the stage byte 2
 *              and return that partner ID. Otherwise if the active byte is 1
 *              and no send is pending, set SIOCNT bit 7 inside an IME bracket.
 *              If the active byte is not 1, and the session is not already full
 *              and no send is pending: clear the SIO IRQ enable, drive SIOCNT
 *              0 -> 0x1000 (32-bit mode), ack the SIO IRQ, raise SIOCNT with
 *              0x4080, then re-enable the SIO IRQ inside a fresh IME bracket.
 *              Either way returns 0.
 *   any other stage -> just return the partner ID word.
 *
 * The flags are clobbered and callers do not read them. */

enum {
    SIO32_ID_STAGE_START = 0,
    SIO32_ID_STAGE_WAIT = 1,
    SIO32_ID_STAGE_GOT_ID = 2,

    SIO32_ID_MODE_FULL = 0x8001, /* "already in the full session" sentinel */
    SIO32_ID_START = 0x0001,     /* SIOCNT start bit                  */
    SIO32_ID_ENABLE = 0x0080,    /* IE SIO-IRQ enable / SIOCNT bit 7  */
    SIO32_ID_CLR = 0xFF7F,       /* mask to clear IE bit 7            */
    SIO32_ID_PARENT32 = 0x1000,  /* 32-bit multiplayer mode           */
    SIO32_ID_MULT32 = 0x4080     /* multiplayer control bits          */
};

/* The handshake on the byte_2010CD0 control block. `base` is that block's
 * address; its fields are reached by their global names. */
Sio32Result sio32_id_run(void) {
    u8 *active = (u8 *)byte_2010CD0; /* first byte of the control block */
    u32 state = byte_2010CD1;        /* captured before any write */
    u32 result;

    if (state == SIO32_ID_STAGE_START) {
        /* First entry: bring the SIO link up and advance the stage byte. */
        *active = 1;
        REG_SIOCNT = REG_SIOCNT | SIO32_ID_START;
        REG_IME = state; /* mask IME (0) */
        REG_IE = REG_IE | SIO32_ID_ENABLE;
        REG_IME = 1; /* unmask IME (1) */
        byte_2010CD1 = SIO32_ID_STAGE_WAIT;
        *(volatile u8 *)&REG_SIOCNT |= SIO32_ID_ENABLE; /* low byte only */
        result = 0;
    } else if (state == SIO32_ID_STAGE_WAIT) {
        u32 partner = word_2010CDA;
        if (partner != 0) {
            /* Partner slot filled: commit and surface it. */
            byte_2010CD1 = SIO32_ID_STAGE_GOT_ID;
            result = partner;
        } else if (*active == 1) {
            /* Active: set SIOCNT bit 7 under an IME bracket. */
            result = 0;
            if (word_2010CD2 == 0) {
                REG_IME = 0;
                REG_SIOCNT = REG_SIOCNT | SIO32_ID_ENABLE;
                REG_IME = state;
            }
        } else {
            /* Full session finalisation: tear SIO down, restart it in 32-bit
             * mode, ack the IRQ, then re-enable the SIO IRQ under IME. */
            result = 0;
            if (word_2010CD4 != SIO32_ID_MODE_FULL && word_2010CD2 == 0) {
                REG_IME = 0;
                REG_IE = REG_IE & SIO32_ID_CLR;
                REG_IME = state;
                REG_SIOCNT = 0;
                REG_SIOCNT = SIO32_ID_PARENT32;
                REG_IF = SIO32_ID_ENABLE;
                REG_SIOCNT = REG_SIOCNT | SIO32_ID_MULT32;
                REG_IME = 0;
                REG_IE = REG_IE | SIO32_ID_ENABLE;
                REG_IME = state;
            }
        }
    } else {
        /* Idle stage: just report the partner slot. */
        result = word_2010CDA;
    }

    Sio32Result out;
    out.result = result;
    out.stage = state;
    return out;
}

/* Entry point: the handshake result goes to the first output register and the
 * stage byte seen on entry goes to the second. */
Next Sio32IDMain(void) {
    Sio32Result out = sio32_id_run();
    R0 = out.result;
    R12 = out.stage;
    RETURN_TO_CALLER();
}

/* ── Sio32IDIntr ── */
/* Sio32IDIntr: SIO ID handshake interrupt (0814CE64-0814CF54, THUMB).
 * Returns the operands of the final CMP: the flags come from CMP(lhs, rhs). */

#define SIO32_SLOT   A_byte_2010CD0 /* u8: this unit's slot, 0 or 1 */
#define SIO32_PHASE  word_2010CD2   /* u16: handshake phase counter */
#define SIO32_STATUS word_2010CD4   /* u16: status text index or code for the game */
#define SIO32_ECHO   word_2010CD6   /* u16: inverted peer id, echoed back */
#define SIO32_LOCKED word_2010CDA   /* u16: peer id once the handshake locks, else 0 */

typedef struct {
    u32 lhs;
    u32 rhs;
} SioIdFlags;

/* ARM register-specified LSL: only the low byte of amount counts; 32 or more gives 0. */
static u32 lsl_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount == 0) {
        return value;
    }
    if (amount >= 32) {
        return 0;
    }
    return value << amount;
}

static SioIdFlags sio32_id_handshake(void) {
    SioIdFlags flags;
    u32 packed = LD32(A_SIOData0_Parent__Multi_PlayerMode_);
    u32 slot = LD8(SIO32_SLOT);
    u32 my_id, peer_id, phase, echo, status;

    /* Units outside slot 1 turn on bit 7 of the SIO control register. */
    if (slot != 1) {
        REG_SIOCNT = REG_SIOCNT | 0x80;
    }

    /* Split the packed SIO word: our id and the peer's id. */
    my_id = lsl_by_reg(packed, slot * 16) >> 16;
    peer_id = lsl_by_reg(packed, (1 - slot) * 16) >> 16;

    /* Until the handshake locks, advance the phase on matching exchanges. */
    if (SIO32_LOCKED == 0) {
        echo = SIO32_ECHO;
        if (my_id != echo) {
            SIO32_PHASE = 0; /* out of step: restart */
        } else {
            phase = SIO32_PHASE;
            if (phase > 3) {
                SIO32_LOCKED = peer_id; /* handshake done: lock on peer id */
            } else {
                status = SIO32_STATUS;
                if (my_id == (~status & 0xFFFF) && peer_id == (~echo & 0xFFFF)) {
                    SIO32_PHASE = phase + 1;
                }
            }
        }
    }

    /* Publish the status for the game and the inverted peer id for the next exchange. */
    phase = SIO32_PHASE;
    if (phase > 3) {
        status = 0x8001;
    } else {
        status = LibInfoText_aNintendosio32i[phase];
    }
    SIO32_STATUS = status;
    SIO32_ECHO = ~peer_id & 0xFFFF;

    /* Repack the outgoing SIO word from the status and echo halfwords. */
    ST32(A_SIOData0_Parent__Multi_PlayerMode_,
         lsl_by_reg(status, (1 - slot) * 16) + lsl_by_reg(~peer_id & 0xFFFF, slot * 16));

    /* Exit flags depend on the path taken; each case returns the operands of its last CMP. */
    if (slot != 1) {
        flags.lhs = slot; /* CMP slot, 1 */
        flags.rhs = 1;
        return flags;
    }

    phase = SIO32_PHASE;
    if (phase == 0 && peer_id != 0x494E) {
        flags.lhs = peer_id; /* CMP peer_id, 0x494E */
        flags.rhs = 0x494E;
        return flags;
    }

    /* Short busy-wait with no effect beyond timing. */
    for (u32 spin = 0; spin < 0x258; spin++) {
    }

    /* Lock the control bit for slot 1 if the handshake has not locked yet. */
    if (SIO32_LOCKED == 0) {
        REG_SIOCNT = REG_SIOCNT | 0x80;
    }

    /* The last compare was against zero with a nonzero result: N=0 Z=0 C=1 V=0. */
    flags.lhs = 1; /* CMP 1, 0 */
    flags.rhs = 0;
    return flags;
}

/* Sio32IDIntr: thin adapter. Registers r4/r5 are restored by the original, so they are not written here. */
Next Sio32IDIntr(void) {
    SioIdFlags f = sio32_id_handshake();
    SET_FLAGS_CMP(f.lhs, f.rhs);
    RETURN_TO_CALLER();
}
