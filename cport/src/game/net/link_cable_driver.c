/*
 * net/link_cable_driver.c
 * The serial port driver of the link cable and the e-Reader.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── link_resetHardwareAndClearLinkBuffers_81440D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* link_resetHardwareAndClearLinkBuffers_81440D8 - shut down the link-communication hardware (run before the
 * game hands control over to different hardware/mode): back up and mask the
 * interrupt state, stop SIO and Timer 3, then BIOS-zero the timer-enable
 * block and the SIO buffer at 0x200F44C. */
#define LINK_BUFFER_CLEAR_MODE 0x1000002u /* CpuSet: fill two halfwords */

enum {
    LINK_IRQ_TIMER3_link_resetHardwareAndClearLinkBuffers_81440D8 = 1 << 6,
    LINK_IRQ_SERIAL_link_resetHardwareAndClearLinkBuffers_81440D8 = 1 << 7,
    LINK_SIOCNT_MULTIPLAYER = 1 << 13,
    TIMER_BLOCK_CLEAR_MODE = 0x5000266 /* CpuSet: fill 0x266 words */
};

void reset_comm_hardware(void) {
    const u32 zero = 0;
    u16 ime = REG_IME;

    /* Save IME, disable interrupts, turn off the Timer 3 and serial
     * interrupts, then restore IME. */
    word_2006DFC = ime;
    REG_IME = 0;
    REG_IE &= ~(LINK_IRQ_TIMER3_link_resetHardwareAndClearLinkBuffers_81440D8 |
                LINK_IRQ_SERIAL_link_resetHardwareAndClearLinkBuffers_81440D8);
    REG_IME = ime;

    /* Reset the serial control, stop Timer 3 and acknowledge any pending
     * Timer 3 and serial interrupts. */
    REG_SIOCNT = LINK_SIOCNT_MULTIPLAYER;
    REG_TM3CNT_H = 0;
    REG_IF = LINK_IRQ_TIMER3_link_resetHardwareAndClearLinkBuffers_81440D8 |
             LINK_IRQ_SERIAL_link_resetHardwareAndClearLinkBuffers_81440D8;

    /* BIOS-fill with zeros: the timer-enable block and the SIO buffer. */
    bios_cpu_set(&zero, A_eTimerEnable200F460, TIMER_BLOCK_CLEAR_MODE);
    bios_cpu_set(&zero, A_unk_200F44C, LINK_BUFFER_CLEAR_MODE);

    /* Clear the second byte of the SIO buffer header (no header type names
     * this memory). */
    link_receive_buffer_header->unk_01 = 0;
}

/* Entry: thin adapter. The original preserves r4/r5 (push/pop around the
 * body) and leaves lr alone, so the adapter does not touch them. Its last
 * flag-setting instruction is "mov r1, r4" (= adds r1, r4, #0) with
 * r4 = 0x200F44C, i.e. C = 0, V = 0 (and N = 0, Z = 0). */
Next link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    reset_comm_hardware();
    R1 = A_unk_200F44C; /* as the last CpuSet leaves them */
    R2 = LINK_BUFFER_CLEAR_MODE;
    R3 = BIOS_CPU_SET_RETURN;
    SET_FLAGS_ADD(A_unk_200F44C, 0);
    RETURN_TO_CALLER();
}

/* ── link_initAndClear_8144158 ── */
enum {
    /* interrupt enable bits */
    LINK_IRQ_TIMER3 = 0x40,
    LINK_IRQ_SERIAL = 0x80,

    /* serial control bits */
    LINK_SIO_BAUD_115200 = 0x0003,
    LINK_SIO_MULTIPLAYER_MODE = 0x2000,
    LINK_SIO_IRQ_ENABLE = 0x4000,

    /* the 32-bit serial data words lie directly below the serial control register */
    SIO_DATA_WORDS = 2,

    /* CpuSet control words: both fill from a fixed source */
    TIMER_TABLE_FILL_CONTROL = 0x5000266, /* 32-bit units */
    COMM_BUFFER_FILL_CONTROL = 0x1000002  /* 16-bit units */
};

/* Reset the GBA link-cable (SIO) hardware and clear all multiplayer communication
 * state.  Turns IME off around the IE writes, resets the serial port into
 * multiplayer mode with its interrupt requested, re-enables the serial interrupt,
 * and zeroes the data registers and software communication buffers. */
void init_sio_and_clear_link_state(void) {
    /* Disable the serial and timer 3 interrupts with IME off */
    u16 saved_ime = REG_IME;
    REG_IME = 0;
    REG_IE &= ~(LINK_IRQ_TIMER3 | LINK_IRQ_SERIAL);
    REG_IME = saved_ime;

    /* Let the serial control register select the transfer mode */
    REG_RCNT = 0;

    /* Select multiplayer mode, then set the baud rate and request serial interrupts */
    REG_SIOCNT = LINK_SIO_MULTIPLAYER_MODE;
    REG_SIOCNT |= LINK_SIO_IRQ_ENABLE | LINK_SIO_BAUD_115200;

    /* Stash IME in RAM and re-enable the serial interrupt with IME off */
    saved_ime = REG_IME;
    word_2006DFC = saved_ime;
    REG_IME = 0;
    REG_IE |= LINK_IRQ_SERIAL;
    REG_IME = saved_ime;

    /* Clear the serial data registers (the second word holds the other two players) */
    REG_SIOMLT_SEND = 0;
    volatile u32 *sio_data = (volatile u32 *)&REG_SIOCNT - SIO_DATA_WORDS;
    sio_data[0] = 0;
    sio_data[1] = 0;

    /* Zero-fill the timer-enable table and the two-halfword comm buffer */
    const u32 zero = 0;
    bios_cpu_set(&zero, A_eTimerEnable200F460, TIMER_TABLE_FILL_CONTROL);
    bios_cpu_set(&zero, A_unk_200F44C, COMM_BUFFER_FILL_CONTROL);

    /* Clear per-link software state */
    byte_200F450 = 0;
    byte_2006DFE = 0;
    byte_2006E00.unk_00 = 0;
    byte_200F440 = 0;
    byte_200F448 = 0;
    byte_2006E00.unk_01 = 0; /* byte_2006E01 */
    word_2006E02 = 0;
    word_2006E04 = 0;
}

/* link_initAndClear_8144158() -> () */
Next link_initAndClear_8144158(void) {
    init_sio_and_clear_link_state();
    RETURN_TO_CALLER();
}

/* ── link_initAndReset_8144240 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_sio_and_clear_link_state(void);
/* generated wrapper: link_initAndClear_8144158 calls its typed function init_sio_and_clear_link_state directly (C values, no guest registers) */
static inline void call_link_initAndClear_8144158(void) {
    init_sio_and_clear_link_state();
}

void reset_comm_hardware(void);
/* generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 calls its typed function reset_comm_hardware directly (C values, no guest registers) */
static inline void call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    reset_comm_hardware();
}

/* link_initAndReset_8144240: clear the link state, then reset the link hardware and buffers.
 * Takes no arguments and returns nothing. The callees leave r4-r7 in the registers the
 * original does, so the adapter writes no outputs. */
void link_init_and_reset(void) {
    call_link_initAndClear_8144158();
    call_link_resetHardwareAndClearLinkBuffers_81440D8();
}

/* link_initAndReset_8144240: - */
Next link_initAndReset_8144240(void) {
    link_init_and_reset();
    RETURN_TO_CALLER();
}

/* ── link_stateMachineRunStep_8144250 ── */
void reset_comm_hardware(void);
void drain_timer_buffer(u16 *src);

void init_sio_and_clear_link_state(void);
/* generated wrapper: link_initAndClear_8144158 calls its typed function init_sio_and_clear_link_state directly (C values, no guest registers) */
static inline void call_link_initAndClear_8144158_link_stateMachineRunStep_8144250(void) {
    init_sio_and_clear_link_state();
}

void update_timer_enable(void);
/* generated wrapper: ereader_updateTimerEnable_8144380 calls its typed function update_timer_enable directly (C values, no guest registers) */
static inline void call_ereader_updateTimerEnable_8144380(void) {
    update_timer_enable();
}

void arm_timer3_irq(void);
/* generated wrapper: link_setupTimer3Irq_81443AC calls its typed function arm_timer3_irq directly (C values, no guest registers) */
static inline void call_sub_81443AC(void) {
    arm_timer3_irq();
}

void refresh_timer_rows(u16 *rows);
/* generated wrapper: link_popRingColumnToRows_81444E4 calls its typed function refresh_timer_rows directly (C values, no guest registers) */
static inline void call_sub_81444E4(u16 *rows) {
    refresh_timer_rows(rows);
}

enum {
    LINK_STEP_RESET = 0,
    LINK_STEP_WAIT_FOR_START = 1,
    LINK_STEP_HANDSHAKE = 2,
    LINK_STEP_BEGIN_TRANSFER = 3,
    LINK_STEP_TRANSFER = 4,
    LINK_STEP_FAIL = 5
};

enum { LINK_REQUEST_START = 1, LINK_REQUEST_CANCEL = 2 };

enum {
    TIMER_ENABLE_ACTIVE = 8, /* timer-enable byte when the timer is in use */
    LINK_ERROR_STEP_FAILED = 2,
    STATUS_SLOT_MAX = 3, /* largest value that fits the low status field */
    STATUS_TIMER_ACTIVE = 0x20,
    STATUS_TRANSFERRING = 0x40,
    STATUS_SLOT_OUT_OF_RANGE = 0x400000
};

/* Pack the link driver's state bytes into the status word reported to the caller. */
static LinkStepResult_link_stateMachineRunStep_8144250 link_packStatus(void) {
    u32 status, flag46CBits, flag471Bits, flag472Bits, flag473Bits, flag474Bits, errorBits;

    status = byte_200F462 | (byte_200F463 << 2);
    if (eTimerEnable200F460.unk_00 == TIMER_ENABLE_ACTIVE) {
        status |= STATUS_TIMER_ACTIVE;
    }

    flag46CBits = byte_200F46C << 8;
    flag471Bits = byte_200F471 << 9;
    flag472Bits = byte_200F472 << 16;
    flag473Bits = byte_200F473 << 17;
    flag474Bits = byte_200F474 << 18;
    errorBits = byte_200F475 << 20;

    if (byte_200F461 == LINK_STEP_TRANSFER) {
        status |= STATUS_TRANSFERRING;
    }
    status |= flag46CBits | flag471Bits | flag472Bits | flag473Bits | flag474Bits | errorBits;

    if (byte_200F462 > STATUS_SLOT_MAX) {
        status |= STATUS_SLOT_OUT_OF_RANGE;
    }

    /* the caller also receives two of the packed fields on their own */
    return (LinkStepResult_link_stateMachineRunStep_8144250){status, flag46CBits, errorBits};
}

/* Run one step of the link cable state machine, clear the caller's request byte,
 * and return the packed link status. */
LinkStepResult_link_stateMachineRunStep_8144250 link_runStateMachineStep(u8 *requestByte, u16 *sendColumn,
                                                                         u16 *receiveRows) {
    switch (byte_200F461) {
    case LINK_STEP_RESET:
        reset_comm_hardware();
        byte_200F461 = LINK_STEP_WAIT_FOR_START;
        break;

    case LINK_STEP_WAIT_FOR_START:
        if (*requestByte == LINK_REQUEST_START) {
            call_link_initAndClear_8144158_link_stateMachineRunStep_8144250();
            byte_200F461 = LINK_STEP_HANDSHAKE;
        }
        break;

    case LINK_STEP_HANDSHAKE: {
        u32 request = *requestByte;

        if (request == LINK_REQUEST_START) {
            if (eTimerEnable200F460.unk_00 != 0 && byte_200F463 > 1) {
                byte_200F470 = request;
            }
        } else if (request == LINK_REQUEST_CANCEL) {
            byte_200F461 = LINK_STEP_RESET;
            /* clear the SIO send data register, the halfword after SIOCNT */
            (&REG_SIOCNT)[1] = 0;
        } else {
            call_ereader_updateTimerEnable_8144380();
        }
        break;
    }

    case LINK_STEP_BEGIN_TRANSFER:
        call_sub_81443AC();
        byte_200F461 = LINK_STEP_TRANSFER;
        /* fallthrough */
    case LINK_STEP_TRANSFER:
        drain_timer_buffer(sendColumn);
        call_sub_81444E4(receiveRows);
        break;

    case LINK_STEP_FAIL:
        byte_200F475 = LINK_ERROR_STEP_FAILED;
        break;
    }

    *requestByte = 0;
    return link_packStatus();
}

/* link_stateMachineRunStep_8144250(r0 = request byte address, r1, r2) -> r0 = link status */
Next link_stateMachineRunStep_8144250(void) {
    const u32 saved[5] = {R4, R5, R6, R7, LR};
    LinkStepResult_link_stateMachineRunStep_8144250 step = link_runStateMachineStep(G(u8, R0), G(u16, R1), G(u16, R2));
    R4 = saved[0], R5 = saved[1], R6 = saved[2], R7 = saved[3];
    R0 = R2 = step.status;
    R1 = saved[4]; /* the original pops its return address into r1 */
    R3 = step.r3, R12 = step.r12;
    SET_FLAGS_ADD(step.status, 0);
    RETURN_TO_CALLER();
}

/* ── ereader_updateTimerEnable_8144380 ── */
/* SIO control mode check: bits 2-3 of the SIO control register must read 8. */
#define SIO_MODE_MASK     0xC
#define SIO_MODE_EXPECTED 8

/* Timer-enable value stored when the SIO mode and the companion flag allow it. */
#define TIMER_ENABLE_ON 8

/* eTimerEnable200F460 is set to TIMER_ENABLE_ON when the SIO mode bits read
 * SIO_MODE_EXPECTED and the companion byte at +2 is zero. Otherwise it is cleared. */
void update_timer_enable(void) {
    u32 sio_mode = REG_SIOCNT & SIO_MODE_MASK;
    Rec_eTimerEnable200F460 *timer_enable = &eTimerEnable200F460;

    if (sio_mode == SIO_MODE_EXPECTED && timer_enable->unk_02 == 0) {
        timer_enable->unk_00 = TIMER_ENABLE_ON;
    } else {
        timer_enable->unk_00 = 0;
    }
}

/* ereader_updateTimerEnable_8144380(lr) -> none (returns via lr) */
Next ereader_updateTimerEnable_8144380(void) {
    update_timer_enable();
    RETURN_TO_CALLER();
}

/* ── link_setupTimer3Irq_81443AC ── */
enum {
    LINK_TIMER3_RELOAD = 0xFF7C,
    LINK_TIMER3_PRESCALE_64 = 0x01,
    LINK_TIMER3_IRQ_ON_OVERFLOW = 0x40,
    LINK_TIMER3_IE_BIT = 0x40,
};

void arm_timer3_irq(void) {
    if (eTimerEnable200F460.unk_00 == 0) {
        return;
    }

    /* Configure Timer 3 for the link battle tick without starting it. */
    REG_TM3CNT_L = LINK_TIMER3_RELOAD;
    REG_TM3CNT_H = LINK_TIMER3_PRESCALE_64 | LINK_TIMER3_IRQ_ON_OVERFLOW;

    /* Mask interrupts while enabling the Timer 3 interrupt. */
    u16 saved_ime = REG_IME;
    word_2006DFC = saved_ime;
    REG_IME = 0;
    REG_IE |= LINK_TIMER3_IE_BIT;
    REG_IME = saved_ime;
}

Next link_setupTimer3Irq_81443AC(void) {
    arm_timer3_irq();
    RETURN_TO_CALLER();
}

/* ── link_pushRingColumn_81443FC ── */
/* Link ring push. With interrupts off, moves eight halfwords from src into one
 * column of the 8x30 ring table and clears the source. The column is the entry
 * count plus a start bias, wrapping after 30. The entry is counted only if one
 * of the pending halfwords was nonzero. When the ring is already full, only the
 * overflow flag is set and the source is left alone. */

enum {
    RING_ROWS = 8,         /* halfwords per entry */
    RING_SLOTS = 30,       /* entries the ring holds */
    RING_OVERFLOW_FLAG = 1 /* bit set when a push finds the ring full */
};

/* The ring table inside eTimerEnable200F460, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x30];
    u16 entries[RING_ROWS][RING_SLOTS];
} LinkRingRecord;

void drain_timer_buffer(u16 *src) {
    LinkRingRecord *ring = (LinkRingRecord *)&eTimerEnable200F460;

    /* Save IME and disable interrupts while the ring is touched. */
    word_2006DFC = REG_IME;
    REG_IME = 0;

    u8 count = eTimerEnable200F460.unk_211;

    if (count >= RING_SLOTS) {
        eTimerEnable200F460.unk_14 |= RING_OVERFLOW_FLAG;
    } else {
        u8 slot = count + eTimerEnable200F460.unk_210;
        if (slot >= RING_SLOTS) {
            slot -= RING_SLOTS;
        }

        for (u32 row = 0; row < RING_ROWS; row++) {
            u16 value = *src;
            /* Mark these bits as pending, store the halfword, clear the source. */
            word_2006E02 |= value;
            ring->entries[row][slot] = value;
            *src = 0;
            src++;
        }
    }

    /* If anything was pending, count the entry and clear the pending mask. */
    if (word_2006E02 != 0) {
        eTimerEnable200F460.unk_211++;
        word_2006E02 = 0;
    }

    /* Restore IME and publish the entry count. */
    REG_IME = word_2006DFC;
    byte_200F440 = eTimerEnable200F460.unk_211;
}

/* link_pushRingColumn_81443FC(r0 = source buffer) */
Next link_pushRingColumn_81443FC(void) {
    drain_timer_buffer(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── link_popRingColumnToRows_81444E4 ── */
enum {
    RING_PLANE_COUNT = 4, /* source planes; one halfword of each goes into a row */
    RING_ROW_COUNT = 8,
    RING_COLUMN_COUNT = 30,
    RING_LAST_COLUMN = RING_COLUMN_COUNT - 1,
    ROW_STRIDE = 4 /* halfwords from one output row to the next */
};

/* The ring of source halfwords inside the timer block, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 cells[RING_PLANE_COUNT][RING_ROW_COUNT][RING_COLUMN_COUNT];
} RingTable;

/* Idle state: zero every row of the output buffer (the entries are halfwords). */
static void zero_timer_rows(u16 *rows) {
    for (u32 row = 0; row < RING_ROW_COUNT; row++) {
        u32 entries = eTimerEnable200F460.unk_03;
        u16 *dst = &rows[row * ROW_STRIDE];
        for (u32 j = 0; j < entries; j++) {
            dst[j] = 0;
        }
    }
}

/* Active state: copy the current ring column of each row, one halfword from each
 * source plane. */
static void copy_timer_rows(u16 *rows) {
    const RingTable *ring = (const RingTable *)eTimerEnable200F460.pad_212;

    for (u32 row = 0; row < RING_ROW_COUNT; row++) {
        u32 entries = eTimerEnable200F460.unk_03;
        u32 column = eTimerEnable200F460.unk_994;
        u16 *dst = &rows[row * ROW_STRIDE];
        for (u32 j = 0; j < entries; j++) {
            dst[j] = ring->cells[j][row][column];
        }
    }
}

/* Rebuild the timer rows into the buffer, with the interrupt master enable
 * switched off for the duration and restored afterwards. */
void refresh_timer_rows(u16 *rows) {
    Rec_eTimerEnable200F460 *timer = &eTimerEnable200F460;

    u16 saved_ime = REG_IME;
    word_2006DFC = saved_ime;
    REG_IME = 0;

    if (timer->unk_995 == 0) {
        zero_timer_rows(rows);
        timer->unk_0C = 1;
    } else {
        copy_timer_rows(rows);

        --timer->unk_995;

        /* advance the ring column, wrapping after the last one */
        if (++timer->unk_994 > RING_LAST_COLUMN) {
            timer->unk_994 = 0;
        }

        timer->unk_0C = 0;
    }

    REG_IME = word_2006DFC;
}

/* link_popRingColumnToRows_81444E4(r0 = row buffer) */
Next link_popRingColumnToRows_81444E4(void) {
    refresh_timer_rows(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── libSIOControlPoll_81445F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sio_control_set_start_bit(void);
/* generated wrapper: libSIOControlStart calls its typed function sio_control_set_start_bit directly (C values, no guest registers) */
static inline void call_libSIOControlStart(void) {
    sio_control_set_start_bit();
}

enum {
    SIO_MODE_DIRECT_START = 2,  /* link mode: an armed timer starts the transfer at once */
    SIO_MODE_DELAYED_START = 4, /* link mode: an armed timer may wait before starting */
    SIO_LINK_STATE_READY = 2,   /* link state that lets ticks count towards the latch */
    SIO_TICK_LIMIT = 6,         /* the tick count must be above this to act */
    SIO_WAIT_COUNT_LIMIT = 8,   /* up to this count, the start depends on the ready flag */
    SIO_PHASE_WAITING = 1,      /* armed, but the ready flag is not set yet */
    SIO_PHASE_TICKS_PASSED = 2  /* enough ticks passed with the timer not armed */
};

/* Bytes of the SIO timer block that the header record leaves unnamed; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x11];
    u8 unk_11; /* cleared together with the other status bytes */
    u8 Ready;  /* nonzero lets a delayed start go ahead */
    u8 pad_13[2];
    u8 Phase;
} SioTimerStatus;

/* Bump the shared 8-bit tick counter.
 * Returns true once the new count is above the limit. */
static bool sio_tick_passed_limit(void) {
    return ++byte_200F450 > SIO_TICK_LIMIT;
}

/* Start the link, then once the link state is ready and enough ticks have
 * passed, latch the phase and clear the timer's status bytes. */
static void sio_start_and_latch(void) {
    SioTimerStatus *status = (SioTimerStatus *)&eTimerEnable200F460;
    u8 linkState;

    call_libSIOControlStart();
    linkState = byte_200F454;
    if (linkState != SIO_LINK_STATE_READY) {
        return;
    }
    if (!sio_tick_passed_limit()) {
        return;
    }

    status->Phase = linkState;
    eTimerEnable200F460.unk_02 = 0;
    eTimerEnable200F460.unk_03 = 0;
    status->unk_11 = 0;
}

/* Link-cable SIO control tick, driven by the timer-armed flag and the link mode. */
void poll_sio_control(void) {
    SioTimerStatus *status = (SioTimerStatus *)&eTimerEnable200F460;
    u8 timerEnabled = eTimerEnable200F460.unk_00;
    u8 mode = eTimerEnable200F460.unk_01;

    if (timerEnabled != 0) {
        /* Armed timer: the direct mode starts the link right away. */
        if (mode == SIO_MODE_DIRECT_START) {
            sio_start_and_latch();
            return;
        }
        if (mode != SIO_MODE_DELAYED_START) {
            return;
        }

        if (eTimerEnable200F460.unk_0D <= SIO_WAIT_COUNT_LIMIT) {
            if (status->Ready == 0) {
                /* Not ready yet: mark the phase and wait. */
                status->Phase = SIO_PHASE_WAITING;
                return;
            }
            sio_start_and_latch();
            return;
        }

        /* Count above the limit: unless the phase is still set, clear the count and start. */
        if (status->Phase != 0) {
            return;
        }
        eTimerEnable200F460.unk_0D = 0;
        sio_start_and_latch();
        return;
    }

    /* Timer not armed: only the two link modes count ticks. */
    if (mode != SIO_MODE_DELAYED_START && mode != SIO_MODE_DIRECT_START) {
        return;
    }
    if (!sio_tick_passed_limit()) {
        return;
    }

    if (mode == SIO_MODE_DELAYED_START) {
        status->Phase = SIO_PHASE_TICKS_PASSED;
    } else {
        /* Direct mode clears the status bytes. */
        eTimerEnable200F460.unk_02 = 0;
        eTimerEnable200F460.unk_03 = 0;
        status->unk_11 = 0;
    }
}

/* libSIOControlPoll_81445F8: no arguments and no result. */
Next libSIOControlPoll_81445F8(void) {
    poll_sio_control();
    RETURN_TO_CALLER();
}

/* ── libSIO814469C ── */
bool stop_and_reload_timer3(void);
u32 sio_control_set_start_bit(void);

typedef struct {
    bool carry;
    bool overflow;
} StopTimerStartSioResult;

/* libSIO814469C: stop and reload timer 3, then start the link-cable SIO transfer.
 * Returns the SIO control value from the start routine; carry is set when the
 * timer was not enabled, and overflow is always clear. */
static StopTimerStartSioResult stop_timer3_start_sio(void) {
    StopTimerStartSioResult result;
    bool timer_was_enabled = stop_and_reload_timer3();

    sio_control_set_start_bit();
    result.carry = !timer_was_enabled;
    result.overflow = false;
    return result;
}

/* libSIO814469C: 0814469C-081446AC THUMB, bn6f libs.s:835 */
Next libSIO814469C(void) {
    StopTimerStartSioResult result = stop_timer3_start_sio();
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── sio_linkStateUpdate ── */
void sio_process_multi_payloads(const SioSavedWords *saved, const u16 *payload_stack);
u32 update_timer_link_state(void);
ProbeResult probe_multiplayer_start(void);

void timer3_enable_update(void);
/* generated wrapper: sio_timer3EnableUpdate calls its typed function timer3_enable_update directly (C values, no guest registers) */
static inline void call_sio_timer3EnableUpdate(void) {
    timer3_enable_update();
}

enum {
    LINK_STATE_PROBE = 2, /* looking for the other players */
    LINK_STATE_WAIT = 3,
    LINK_STATE_TRANSFER = 4, /* exchanging payloads */
    SIOCNT_PLAYER_ID_SHIFT = 4,
    SIOCNT_PLAYER_ID_MASK = 3,
    LINK_PLAYER_COUNT = 4,
    ALL_PLAYER_BITS = 0xFF,
    STATUS_REFRESH_FRAME = 8 /* frame count at which the status byte is copied out */
};

/* Start of the link block, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x2A];
    u8 unk_2A[LINK_PLAYER_COUNT];
} LinkStatePlayerBytes;

/* sio_linkStateUpdate: 081446AC-0814474C
 * Samples the multiplayer ID from the SIO control register, runs the handling
 * for the current link state (start probe or payload exchange), then advances
 * the link frame counter.
 * link_id is the value the link handlers hand on; it is returned unchanged in
 * states that run neither of them. */
static u32 link_state_update(const SioSavedWords *saved, const u16 *payload_stack, u32 link_id) {
    eTimerEnable200F460.unk_02 = (REG_SIOCNT >> SIOCNT_PLAYER_ID_SHIFT) & SIOCNT_PLAYER_ID_MASK;

    u8 link_state = eTimerEnable200F460.unk_01;
    if (link_state == LINK_STATE_PROBE) {
        ProbeResult probe = probe_multiplayer_start();
        link_id = probe.lowest_id;
        if ((u8)probe.result != 0) {
            if (eTimerEnable200F460.unk_00 == 0) {
                eTimerEnable200F460.unk_01 = LINK_STATE_TRANSFER;
            } else {
                eTimerEnable200F460.unk_01 = LINK_STATE_WAIT;
                eTimerEnable200F460.unk_0D = STATUS_REFRESH_FRAME;
            }
        } else {
            /* No start yet: set every bit of the four per-player bytes. */
            LinkStatePlayerBytes *players = (LinkStatePlayerBytes *)&eTimerEnable200F460;
            for (u32 i = 0; i < LINK_PLAYER_COUNT; i++) {
                players->unk_2A[i] |= ALL_PLAYER_BITS;
            }
        }
    } else if (link_state == LINK_STATE_TRANSFER) {
        sio_process_multi_payloads(saved, payload_stack);
        link_id = update_timer_link_state();
        call_sio_timer3EnableUpdate();
    }

    /* Advance the frame counter and refresh the cached status byte when due. */
    u8 frame = ++eTimerEnable200F460.unk_0D;
    byte_200F450 = 0;

    if (frame == STATUS_REFRESH_FRAME) {
        byte_200F448 = eTimerEnable200F460.unk_995;
    }
    return link_id;
}

/* Thin adapter: passes on the words and stack position the payload handler is entered with. */
Next sio_linkStateUpdate(void) {
    /* 0x081446C9: return address of the payload call */
    const SioSavedWords saved = {{R8, R9, A_eTimerEnable200F460, R5, R6, R7, 0x081446C9}};
    SP -= 8; /* stack depth during the calls: this function's two pushed words */
    R12 = link_state_update(&saved, G(u16, SP), R12);
    SP += 8;
    RETURN_TO_CALLER();
}

/* ── libSIOControlStart ── */
/* SIOControlRegister bit that libSIOControlStart sets (start bit, 0x80). */
#define SIO_CONTROL_START_BIT 0x80

/* Set the start bit in the SIO control register, leaving the other bits unchanged.
 * Returns the register value that was written. */
u32 sio_control_set_start_bit(void) {
    u32 control = REG_SIOCNT;
    control |= SIO_CONTROL_START_BIT;
    REG_SIOCNT = control;
    return control;
}

Next libSIOControlStart(void) {
    sio_control_set_start_bit();
    RETURN_TO_CALLER();
}

/* ── rfu_multiStartProbe ── */
/* rfu_multiStartProbe: 0814475C-08144920 THUMB, bn6f libs.s:953
 * Probes the four SIOMULTI slots after a multiplayer start. Records which slots
 * hold a player, counts them, and tracks the lowest nonzero slot value.
 * Returns 1 when the count matches the previous probe and slot 0 reads 0x8FFF,
 * otherwise 0. Outputs: r0 = result, r12 = lowest nonzero slot value (or 0xFFFF). */

/* Link block at A_eTimerEnable200F460, field by field. */
#define LINK_OWN_SLOT_ADDR     byte_200F462                   /* this unit's slot number */
#define LINK_PLAYER_COUNT_ADDR byte_200F463                   /* players counted by this probe */
#define LINK_SLOT_VALUES_ADDR  A_dword_200F464                /* copy of SIOMULTI0..3, 4 halfwords */
#define LINK_SLOT_STATUS_ADDR  (A_eTimerEnable200F460 + 0x2A) /* 4 status bytes, one per slot */
#define LINK_REQUEST_ADDR      byte_200F470                   /* 1 = alternate SIO mode; cleared on use */
#define LINK_ASSIGNED_ID_ADDR  byte_200F471                   /* (lowest slot id & 3) + 1, or 0 */
#define LINK_LAST_COUNT_ADDR   byte_2006E00                   /* player count of the previous probe */

#define SIO_CNT_REQUESTED 0x8FFF /* SIOCNT when the request flag is set */
#define SIO_CNT_DEFAULT   0xA6C0 /* SIOCNT otherwise */
#define SLOT_EMPTY        0xFFFF /* slot value of an unused slot */
#define SLOT_TAGGED       0xFF00 /* slot value that marks the slot as "tagged" */
#define SLOT_READY        0xA6C0 /* slot value; low two bits are ignored when matching */
#define SLOT_ALTERNATE    0x8FFF /* slot value accepted as a player */
#define STATUS_NONE       0xFF
#define STATUS_PLAYER     1
#define STATUS_TAGGED     2
#define PROBE_SLOTS       4

/* Choose the SIOCNT mode from the request flag, then clear the flag. */
static void select_sio_mode(void) {
    u32 mode = (LINK_REQUEST_ADDR == 1) ? SIO_CNT_REQUESTED : SIO_CNT_DEFAULT;
    REG_SIOMLT_SEND = mode;
    LINK_REQUEST_ADDR = 0;
}

/* Copy SIOMULTI0/1 and SIOMULTI2/3 into the link block. */
static void copy_slot_values(void) {
    u32 high_pair = LD32(A_SIOData2_2ndChild__Multi_PlayerMode_);
    u32 low_pair = LD32(A_SIOData0_Parent__Multi_PlayerMode_);
    ST32(LINK_SLOT_VALUES_ADDR, low_pair);
    dword_200F468 = high_pair;
}

/* Read slot N's value from the copy in the link block. */
static u32 read_slot_value(u32 slot) {
    return LD16(LINK_SLOT_VALUES_ADDR + slot * 2);
}

/* A slot holds a player if it matches one of the known values. */
static bool slot_is_player(u32 value) {
    return (value & ~3u) == SLOT_READY || value == SLOT_ALTERNATE || value == SLOT_TAGGED;
}

/* Classify the four slots, count the players and find the lowest id. */
static ProbeResult scan_slots(void) {
    u32 lowest_id = SLOT_EMPTY;
    u32 count = 0;
    u32 slot;

    select_sio_mode();
    for (slot = 0; slot < PROBE_SLOTS; slot++) {
        ST8(LINK_SLOT_STATUS_ADDR + slot, STATUS_NONE);
    }
    copy_slot_values();

    for (slot = 0; slot < PROBE_SLOTS; slot++) {
        u32 value = read_slot_value(slot);
        if (slot_is_player(value)) {
            ST8(LINK_SLOT_STATUS_ADDR + slot, value == SLOT_TAGGED ? STATUS_TAGGED : STATUS_PLAYER);
            count++;
            if (value != 0 && value < lowest_id) {
                lowest_id = value;
            }
        } else if (value != SLOT_EMPTY) {
            /* Unknown occupant: mark its slot and stop scanning. */
            ST8(LINK_SLOT_STATUS_ADDR + slot, STATUS_NONE);
            count = 0;
            break;
        } else if (slot == LINK_OWN_SLOT_ADDR) {
            /* Our own empty slot resets the count. */
            count = 0;
        }
    }

    LINK_PLAYER_COUNT_ADDR = count;
    if (count <= 1) {
        LINK_ASSIGNED_ID_ADDR = 0;
        LINK_LAST_COUNT_ADDR.unk_00 = count;
        return (ProbeResult){0, lowest_id};
    }
    /* Same player count as last time and slot 0 reads 0x8FFF: report 1, store nothing more. */
    if (count == LINK_LAST_COUNT_ADDR.unk_00 && LD16(LINK_SLOT_VALUES_ADDR) == SLOT_ALTERNATE) {
        return (ProbeResult){1, lowest_id};
    }

    lowest_id &= 3;
    LINK_ASSIGNED_ID_ADDR = lowest_id + 1;
    LINK_LAST_COUNT_ADDR.unk_00 = count;
    return (ProbeResult){0, lowest_id};
}

ProbeResult probe_multiplayer_start(void) {
    u32 link_state = byte_200F454;
    if (link_state == 0 || link_state == 2) {
        return scan_slots();
    }

    /* Other link states only re-arm the SIO mode and copy the slot values. */
    select_sio_mode();
    copy_slot_values();
    return (ProbeResult){0, SLOT_EMPTY};
}

Next rfu_multiStartProbe(void) {
    ProbeResult probe = probe_multiplayer_start();
    R0 = probe.result;
    R12 = probe.lowest_id;
    RETURN_TO_CALLER();
}

/* ── sio_processMultiPayloads ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_halfword_record(u32 value, u32 index, u32 stride_count);
/* generated wrapper: copy_storeHalfwordRecord calls its typed function store_halfword_record directly (C values, no guest registers) */
static inline void call_copy_storeHalfwordRecord(u32 value, u32 index, u32 stride_count) {
    store_halfword_record(value, index, stride_count);
}

enum {
    SIO_PLAYER_SLOTS = 4,
    SIO_RECEIVED_WORDS = 2, /* the four halfwords as two words */
    SIO_SAVED_WORDS = 7,    /* words the caller leaves above the received ones */
    SIO_HALFWORDS_PER_WORD = 2,
    SIO_FRAME_WORDS = SIO_RECEIVED_WORDS + SIO_SAVED_WORDS,
    SIO_FRAME_HALFWORDS = SIO_FRAME_WORDS * SIO_HALFWORDS_PER_WORD,

    SIO_RING_FRAMES = 30,      /* length of the receive ring */
    SIO_PACKETS_PER_CYCLE = 8, /* halfwords collected per ring entry */
    SIO_IDLE_PAYLOAD = 0xFF00,

    SIO_PLAYER_TYPE_STREAM = 1, /* halfwords go into the receive ring */
    SIO_PLAYER_TYPE_WORD = 2,   /* halfwords update one value per player */

    SIO_MODE_HANDSHAKE = 0,
    SIO_MODE_COUNT_AND_SUM = 3,
    SIO_MODE_LATEST = 4,
    SIO_MODE_SUM = 5,

    SIO_ERROR_RING_FULL = 2
};

/* The link state block at eTimerEnable200F460, layout as this function uses it */
typedef struct {
    u8 pad_00[0x18];
    u16 LatestWords[SIO_PLAYER_SLOTS];
    u16 WordSums[SIO_PLAYER_SLOTS];
    u8 Mode;
    u8 PacketIndex;
    u8 PlayerTypes[SIO_PLAYER_SLOTS];
    u8 pad_2E[0x1E6];
    u16 ReceiveRing[SIO_PLAYER_SLOTS][SIO_PACKETS_PER_CYCLE][SIO_RING_FRAMES];
    u8 ReadPos;
    u8 PendingCount;
} SioLinkState;

/* One transfer's halfwords. A player count above the four slots reads on into
 * the saved words and then into the caller's stack. */
typedef struct {
    union {
        u32 words[SIO_FRAME_WORDS];
        u16 halfwords[SIO_FRAME_HALFWORDS];
    } stack_view;
    const u16 *caller_stack;
} SioPayloads;

/* The halfword received for `player`. */
static u16 sio_payload(const SioPayloads *payloads, u8 player) {
    if (player < SIO_FRAME_HALFWORDS) {
        return payloads->stack_view.halfwords[player];
    }
    return payloads->caller_stack[player - SIO_FRAME_HALFWORDS];
}

/* Mode 0: check each player's echoed checksum and reset idle counters. */
static void sio_check_handshake(const SioPayloads *payloads) {
    SioLinkState *link = (SioLinkState *)&eTimerEnable200F460;
    u8 player;

    for (player = 0; player < byte_200F463; player++) {
        u8 type = link->PlayerTypes[player];

        if (type == SIO_PLAYER_TYPE_STREAM) {
            if (word_200F476 != sio_payload(payloads, player) && byte_2006E01 != 0) {
                byte_200F473 = type; /* checksum mismatch */
            }
        } else if (type == SIO_PLAYER_TYPE_WORD) {
            if (sio_payload(payloads, player) == SIO_IDLE_PAYLOAD) {
                link->WordSums[player] = 0;
            }
        }
    }

    word_200F476 = 0;
    byte_2006E01 = 1;
}

/* Store each player's halfword for the current packet at ring position `slot`. */
static void sio_store_payloads(const SioPayloads *payloads, u8 slot) {
    SioLinkState *link = (SioLinkState *)&eTimerEnable200F460;
    u8 player;

    for (player = 0; player < byte_200F463; player++) {
        u8 type = link->PlayerTypes[player];

        if (type == SIO_PLAYER_TYPE_STREAM) {
            u16 value = sio_payload(payloads, player);

            word_200F476 += value;
            word_2006E04 |= value;
            link->ReceiveRing[player][link->PacketIndex][slot] = value;
        } else if (type == SIO_PLAYER_TYPE_WORD) {
            u8 mode = link->Mode;

            if (mode == SIO_MODE_LATEST) {
                link->LatestWords[player] = sio_payload(payloads, player);
            } else if (mode == SIO_MODE_COUNT_AND_SUM) {
                link->WordSums[player] += sio_payload(payloads, player) + 1;
            } else if (mode == SIO_MODE_SUM) {
                link->WordSums[player] += sio_payload(payloads, player);
            }
        }
    }
}

/* Forward the four received halfwords, then check or record them by link mode. */
static void sio_handle_payloads(const SioPayloads *payloads) {
    SioLinkState *link = (SioLinkState *)&eTimerEnable200F460;
    u8 player, pending, slot, packet;

    for (player = 0; player < SIO_PLAYER_SLOTS; player++) {
        call_copy_storeHalfwordRecord(sio_payload(payloads, player), player, eSioMultiPayloadFlags);
    }

    if (link->Mode == SIO_MODE_HANDSHAKE) {
        sio_check_handshake(payloads);
        return;
    }

    pending = link->PendingCount;
    slot = pending + link->ReadPos;
    if (slot >= SIO_RING_FRAMES) {
        slot -= SIO_RING_FRAMES;
    }

    if (pending < SIO_RING_FRAMES) {
        sio_store_payloads(payloads, slot);
    } else {
        byte_200F474 |= SIO_ERROR_RING_FULL;
    }

    packet = ++link->PacketIndex;

    /* a full set of packets with any non-zero data adds one pending entry */
    if (packet == SIO_PACKETS_PER_CYCLE && word_2006E04 != 0) {
        link->PendingCount++;
        word_2006E04 = 0;
    }
}

/* Handle one multiplayer SIO transfer. */
void sio_process_multi_payloads(const SioSavedWords *saved, const u16 *caller_stack) {
    const volatile u32 *received = (const volatile u32 *)&REG_SIOMULTI0;
    SioPayloads payloads;
    u32 upper_players, lower_players;
    u8 i;

    /* snapshot the four SIO receive registers */
    upper_players = received[1];
    lower_players = received[0];
    payloads.stack_view.words[0] = lower_players;
    payloads.stack_view.words[1] = upper_players;

    for (i = 0; i < SIO_SAVED_WORDS; i++) {
        payloads.stack_view.words[SIO_RECEIVED_WORDS + i] = saved->words[i];
    }
    payloads.caller_stack = caller_stack;

    sio_handle_payloads(&payloads);
}

/* sio_processMultiPayloads() */
Next sio_processMultiPayloads(void) {
    const SioSavedWords saved = {{R8, R9, R4, R5, R6, R7, LR}};
    sio_process_multi_payloads(&saved, G(u16, SP));
    RETURN_TO_CALLER();
}

/* ── sio_sendNextWord_8144AFC ── */
/* Serial link send sequence kept in the eTimerEnable200F460 block. */
enum {
    WORDS_PER_PHASE = 30,                  /* halfwords in one phase's row of the send table */
    LAST_WORD_INDEX = WORDS_PER_PHASE - 1, /* the word index wraps to 0 after this one */
    PHASE_INPUT = 8                        /* phase that sends the input word */
};

/* The eTimerEnable200F460 block, layout as this function uses it: one row of halfwords to send per phase. */
typedef struct {
    u8 pad_00[0x30];
    u16 Words[][WORDS_PER_PHASE];
} SioSendTableRecord;

/* Writes the next halfword to the serial send register, steps the link state and
 * returns the address of the timer block. */
u32 update_timer_link_state(void) {
    u8 phase = eTimerEnable200F460.unk_28;

    if (phase == PHASE_INPUT) {
        /* Mirror the input word to the serial data register. */
        REG_SIOMLT_SEND = word_200F476;

        if (byte_2006DFE != 0) {
            /* Sync flag is set: just clear it. */
            byte_2006DFE = 0;
        } else {
            /* Count down, then advance the word index and wrap it. */
            eTimerEnable200F460.unk_211--;
            if (++eTimerEnable200F460.unk_210 > LAST_WORD_INDEX) {
                eTimerEnable200F460.unk_210 = 0;
            }
        }
        return A_eTimerEnable200F460;
    }

    /* Phase 0 with an expired countdown raises the sync flag. */
    if (phase == 0 && eTimerEnable200F460.unk_211 == 0) {
        byte_2006DFE = 1;
    }

    if (byte_2006DFE != 0) {
        REG_SIOMLT_SEND = 0;
    } else {
        /* Send the table word for the current phase and word index. */
        SioSendTableRecord *table = (SioSendTableRecord *)&eTimerEnable200F460;
        REG_SIOMLT_SEND = table->Words[phase][eTimerEnable200F460.unk_210];
    }

    eTimerEnable200F460.unk_28 = phase + 1;
    return A_eTimerEnable200F460;
}

/* sio_sendNextWord_8144AFC: no inputs, r12 = timer block base */
Next sio_sendNextWord_8144AFC(void) {
    R12 = update_timer_link_state();
    RETURN_TO_CALLER();
}

/* ── libStopAndReloadTimer3If_eTimerEnable200F460 ── */
#define TIMER_ENABLE_BIT 0x0080
#define TIMER3_RELOAD    0xFF7C

/* If the game's Timer3 flag is set, stop Timer3 and put its reload value back.
 * The timer is left stopped. Returns whether the flag was set. */
bool stop_and_reload_timer3(void) {
    if (!eTimerEnable200F460.unk_00) {
        return false;
    }

    u16 control = REG_TM3CNT_H;
    REG_TM3CNT_H = control & ~TIMER_ENABLE_BIT;
    REG_TM3CNT_L = TIMER3_RELOAD;
    return true;
}

/* libStopAndReloadTimer3If_eTimerEnable200F460() */
Next libStopAndReloadTimer3If_eTimerEnable200F460(void) {
    u32 was_enabled = stop_and_reload_timer3();
    /* C is set only when the timer flag was off; V is always clear. */
    RETURN_TO_CALLER();
}

/* ── sio_timer3EnableUpdate ── */
/* sio_timer3EnableUpdate: once the link-state byte reaches the stop state,
 * clear the enable flag and the state byte. Otherwise, if the enable flag is
 * set, turn on the enable bit of timer 3 (the multiplayer clock timer). */
enum { LINK_STATE_STOP_TIMER = 8, TIMER3_CONTROL_ENABLE = 0x80 };

void timer3_enable_update(void) {
    if (eTimerEnable200F460.unk_29 == LINK_STATE_STOP_TIMER) {
        eTimerEnable200F460.unk_28 = 0;
        eTimerEnable200F460.unk_29 = 0;
        return;
    }

    if (eTimerEnable200F460.unk_00 != 0) {
        REG_TM3CNT_H |= TIMER3_CONTROL_ENABLE;
    }
}

/* sio_timer3EnableUpdate(lr) -> nothing */
Next sio_timer3EnableUpdate(void) {
    timer3_enable_update();
    RETURN_TO_CALLER();
}

/* ── clearBytesAndFillHalfwordTable_200F460_8144C24 ── */
/* Timer table: TIMER_TABLE_ROWS rows of TIMER_TABLE_COLS halfwords inside the timer block,
 * ending where the block's two status bytes begin. */
enum {
    TIMER_TABLE_ROWS = 8,
    TIMER_TABLE_COLS = 30,
    /* Halfword written to every table slot. */
    TIMER_SLOT_EMPTY = 0xEFFF
};

/* Layout of the table within the timer block, as this function uses it. */
typedef struct {
    u8 pad_00[0x30];
    u16 Slots[TIMER_TABLE_ROWS][TIMER_TABLE_COLS];
} TimerTableLayout;

/* Clear both status bytes and mark every table slot as empty. */
static void reset_timer_table(void) {
    eTimerEnable200F460.unk_211 = 0;
    eTimerEnable200F460.unk_210 = 0;

    TimerTableLayout *table = (TimerTableLayout *)&eTimerEnable200F460;
    for (u32 row = 0; row < TIMER_TABLE_ROWS; row++) {
        for (u32 col = 0; col < TIMER_TABLE_COLS; col++) {
            table->Slots[row][col] = TIMER_SLOT_EMPTY;
        }
    }
}

/* clearBytesAndFillHalfwordTable_200F460_8144C24(lr) -> (no outputs) */
Next clearBytesAndFillHalfwordTable_200F460_8144C24(void) {
    reset_timer_table();
    RETURN_TO_CALLER();
}

/* ── timer_IsEnabled_8144CE0 ── */
/* Returns the timer-enable byte: the byte at offset 1 of eTimerEnable200F460
 * (byte_200F461). Non-zero means timers are enabled. */
u32 timer_is_enabled(void) {
    return eTimerEnable200F460.unk_01;
}

/* timer_IsEnabled_8144CE0(void) -> r0 */
Next timer_IsEnabled_8144CE0(void) {
    R0 = timer_is_enabled();
    RETURN_TO_CALLER();
}

/* ── getByte200F489_8144CEC ── */
/* Read the timer-enable byte at eTimerEnable200F460 + 0x29.
 * Returns the byte; the original leaves it in r0. */
static u32 read_timer_enable_flag_sub_8144CEC(void) {
    return eTimerEnable200F460.unk_29;
}

/* getByte200F489_8144CEC(void) -> r0 = timer enable flag byte */
Next getByte200F489_8144CEC(void) {
    R0 = read_timer_enable_flag_sub_8144CEC();
    RETURN_TO_CALLER();
}

/* ── setByte200F454_8144CF8 ── */
/* Store the low byte of the argument at byte_200F454 (the original's strb r0, [r1]). */
static void store_byte_200F454(u8 value) {
    byte_200F454 = value;
}

/* setByte200F454_8144CF8(r0 = value) -> no results; r1 is scratch and left as the address. */
Next setByte200F454_8144CF8(void) {
    store_byte_200F454((u8)R0);
    RETURN_TO_CALLER();
}

/* ── battle_getTimerEnableFlag ── */
/* Layout of eTimerEnable200F460 as this function uses it: one enable byte per slot. */
typedef struct {
    u8 pad_00[0x2A];
    u8 SlotEnabled[];
} TimerEnableLayout;

/* battle_getTimerEnableFlag: reads one slot's byte of the timer-enable table inside
 * eTimerEnable200F460. Besides the flag, the original also hands back the address of
 * the table (before the index is added). */
TimerEnableRead read_timer_enable_flag(u8 index) {
    const TimerEnableLayout *timers = (const TimerEnableLayout *)&eTimerEnable200F460;
    TimerEnableRead result;
    result.table_address = A_eTimerEnable200F460 + offsetof(TimerEnableLayout, SlotEnabled);
    result.flag_value = timers->SlotEnabled[index];
    return result;
}

Next battle_getTimerEnableFlag(void) {
    TimerEnableRead read = read_timer_enable_flag((u8)R0);
    R0 = read.flag_value;
    RETURN_TO_CALLER();
}

/* ── link_getByte200F440_8144D18 ── */
/* Return the link state byte kept at byte_200F440 (zero-extended to 32 bits). */
u32 read_link_state_byte(void) {
    return byte_200F440;
}

/* Link sync status accessor: returns the link state byte. */
Next link_getByte200F440_8144D18(void) {
    R0 = read_link_state_byte();
    RETURN_TO_CALLER();
}

/* ── link_getByte200F448_8144D24 ── */
/* Returns the link state byte kept at byte_200F448. */
u32 read_link_state_byte_sub_8144D24(void) {
    return byte_200F448;
}

/* link_getByte200F448_8144D24(lr) -> r0 */
Next link_getByte200F448_8144D24(void) {
    R0 = read_link_state_byte_sub_8144D24();
    RETURN_TO_CALLER();
}

/* ── eEnableTimer5 ── */
enum {
    ENABLED_TIMER_CHANNEL = 5 /* the timer channel switched on here */
};

/* Enable timer channel 5 in the timer-enable block. Returns the block's address. */
u32 enable_timer5(void) {
    Rec_eTimerEnable200F460 *timer_enable = &eTimerEnable200F460;
    timer_enable->unk_01 = ENABLED_TIMER_CHANNEL;
    return (uintptr_t)timer_enable;
}

Next eEnableTimer5(void) {
    enable_timer5();
    RETURN_TO_CALLER();
}

/* ── isByte200F440Or200F448Above5_8144D3C ── */
enum {
    STATE_BYTE_MAX = 5 /* highest value of either battle-state byte that does not count as "above" */
};

/* Returns 1 if either battle-state byte (byte_200F440 or byte_200F448) is above STATE_BYTE_MAX, else 0.
 * The original loads the second byte only when the first is in range. */
static u32 is_either_state_byte_above_five(void) {
    if (byte_200F440 > STATE_BYTE_MAX) {
        return 1;
    }
    if (byte_200F448 > STATE_BYTE_MAX) {
        return 1;
    }
    return 0;
}

/* isByte200F440Or200F448Above5_8144D3C: returns 1 if either state byte is above STATE_BYTE_MAX, else 0. */
Next isByte200F440Or200F448Above5_8144D3C(void) {
    R0 = is_either_state_byte_above_five();
    RETURN_TO_CALLER();
}
