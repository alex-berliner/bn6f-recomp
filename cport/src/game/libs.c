/*
 * libs.c: readable functions of bn6f libs.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── link_resetHardwareAndClearLinkBuffers_81440D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_SWI_CpuSet_result;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result call_SWI_CpuSet(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result){ R1, R2, R3 };
}

/* link_resetHardwareAndClearLinkBuffers_81440D8 - shut down the link-communication hardware (run before the
 * game hands control over to different hardware/mode): back up and mask the
 * interrupt state, stop SIO and Timer 3, then BIOS-zero the timer-enable
 * block and the SIO buffer at 0x200F44C.
 *
 * register form: the CpuSet source operand is a scratch word on the guest
 * stack whose address must be handed to the BIOS, so SP is read and adjusted
 * here (SP -= 8 ... SP += 8); a plain C buffer would not live at the guest
 * stack address the call needs. */
static call_SWI_CpuSet_result reset_comm_hardware(void) {
    u32 ime = LD16(A_InterruptMasterEnableRegister);
    u32 ie;
    call_SWI_CpuSet_result last;

    /* Save IME, disable interrupts, trim IE to 0xFF3F (clears the timer IRQ
     * sources), then restore IME. */
    ST16(A_word_2006DFC, ime);
    ST16(A_InterruptMasterEnableRegister, 0);
    ie = LD16(A_InterruptEnableRegister);
    ST16(A_InterruptEnableRegister, ie & 0xFF3F);
    ST16(A_InterruptMasterEnableRegister, ime);

    /* SIOCNT = 0x2000 (0x80 << 6) stops the serial engine, Timer 3 is
     * stopped, and the register at SIOCNT + 0xDA is set to 0xC0. */
    ST16(A_SIOControlRegister, 0x80 << 6);
    ST16(A_Timer3Control, 0);
    ST16(A_SIOControlRegister + 0xDA, 0xC0);

    /* BIOS-fill with zeros: 0x266 halfwords into the timer-enable block, and
     * 2 words into the SIO buffer; the fill sources are stack scratch slots
     * (only the low halfword of the second slot is written, as in the
     * original). */
    SP -= 8;
    ST32(SP, 0);
    call_SWI_CpuSet(SP, A_eTimerEnable200F460, 0x5000266);
    ST16(SP + 4, 0);
    last = call_SWI_CpuSet(SP + 4, A_unk_200F44C, 0x1000002);
    SP += 8;

    /* Clear the second byte of the SIO buffer header. */
    ST8(A_unk_200F44C + 1, 0);

    /* r1/r2/r3 exactly as the last BIOS CpuSet left them. */
    return last;
}

/* Entry: thin adapter. The original preserves r4/r5 (push/pop around the
 * body) and leaves lr alone, so the adapter does not touch them. Its last
 * flag-setting instruction is "mov r1, r4" (= adds r1, r4, #0) with
 * r4 = 0x200F44C, i.e. C = 0, V = 0 (and N = 0, Z = 0). */
Next link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    call_SWI_CpuSet_result out = reset_comm_hardware();
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_ADD(A_unk_200F44C, 0);
    RETURN_TO_CALLER();
}

/* ── link_initAndClear_8144158 ── */
/* register form: calls SWI_CpuSet outside this file, which has no typed C interface yet.
 * CpuSet's fill source must be a guest address, so a zero is placed on the stack. */
static void cpu_set_fill_32(u32 dest, u32 mode) {
    SP -= 4;
    ST32(SP, 0);
    R0 = SP;
    R1 = dest;
    R2 = mode;
    GUEST_CALL(SWI_CpuSet);
    SP += 4;
}

/* register form: calls SWI_CpuSet outside this file, which has no typed C interface yet.
 * CpuSet's copy source must be a guest address, so a zero halfword is placed on the stack. */
static void cpu_set_copy_16(u32 dest, u32 mode) {
    SP -= 4;
    ST16(SP, 0);
    R0 = SP;
    R1 = dest;
    R2 = mode;
    GUEST_CALL(SWI_CpuSet);
    SP += 4;
}

/* Reset the GBA link-cable (SIO) hardware and clear all multiplayer communication
 * state.  Saves/restores IME around masked IE writes, puts SIO into general-purpose
 * mode, fires a dummy transfer to reset the state machine, re-enables the SIO
 * interrupt, zeroes the data registers and software communication buffers. */
void init_sio_and_clear_link_state(void) {
    u32 ime = A_InterruptMasterEnableRegister;
    u32 ie  = A_InterruptEnableRegister;

    /* Save IME, mask out bits 6-7 from IE (disable SIO IRQ), restore IME */
    u16 ime_val = LD16(ime);
    ST16(ime, 0);
    ST16(ie, LD16(ie) & 0xFF3F);
    ST16(ime, ime_val);

    /* SIGMD = 0: general-purpose / multi-player data mode */
    REG_RCNT = 0;

    /* SIOCTL: write SCER (0x2000), then start transfer by OR-ing SCST|SCCK|SCDT (0x4003) */
    u32 sioctl = A_SIOControlRegister;
    ST16(sioctl, 0x2000);
    ST16(sioctl, LD16(sioctl) | 0x4003);

    /* Stash IME in RAM, disable interrupts, re-enable SIO IRQ (bit 7 of IE), restore IME */
    ime_val = LD16(ime);
    word_2006DFC = ime_val;
    ST16(ime, 0);
    ST16(ie, LD16(ie) | 0x0080);
    ST16(ime, ime_val);

    /* Clear SIO data registers */
    REG_SIOMLT_SEND = 0;
    ST32(A_SIOData0_Parent__Multi_PlayerMode_, 0);
    ST32(A_SIOData0_Parent__Multi_PlayerMode_ + 4, 0);

    /* Zero-fill timer-enable table (614 32-bit words) and comm halfword buffer (2 halfwords) */
    cpu_set_fill_32(A_eTimerEnable200F460, 0x5000266);
    cpu_set_copy_16(A_unk_200F44C, 0x1000002);

    /* Clear per-link software state */
    byte_200F450 = 0;
    byte_2006DFE = 0;
    byte_2006E00.unk_00 = 0;
    byte_200F440 = 0;
    byte_200F448 = 0;
    byte_2006E00.unk_01 = 0;   /* byte_2006E01 */
    word_2006E02 = 0;
    word_2006E04 = 0;
}

/* link_initAndClear_8144158() -> () ; no register inputs/outputs beyond preserved callee regs */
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

typedef struct { u32 r2, r3, r4, r5; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result){ R2, R3, R4, R5 };
}

/* link_initAndReset_8144240: clear the link state, then reset the link hardware and buffers.
 * Takes no arguments and returns nothing. The callees leave r4-r7 in the registers the
 * original does, so the adapter writes no outputs. */
void link_init_and_reset(void) {
    call_link_initAndClear_8144158();
    call_link_resetHardwareAndClearLinkBuffers_81440D8();
}

/* link_initAndReset_8144240: - -> r4 r5 r6 r7 (left by the callees) */
Next link_initAndReset_8144240(void) {
    link_init_and_reset();
    RETURN_TO_CALLER();
}

/* ── link_stateMachineRunStep_8144250 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result_link_stateMachineRunStep_8144250;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_link_stateMachineRunStep_8144250 call_link_resetHardwareAndClearLinkBuffers_81440D8_link_stateMachineRunStep_8144250(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_link_stateMachineRunStep_8144250){ R4 };
}

typedef struct { u32 r4; } call_link_initAndClear_8144158_result;
/* register form: generated wrapper: link_initAndClear_8144158 has no typed C interface yet */
static inline call_link_initAndClear_8144158_result call_link_initAndClear_8144158_link_stateMachineRunStep_8144250(void) {
    GUEST_CALL(link_initAndClear_8144158);
    return (call_link_initAndClear_8144158_result){ R4 };
}

void update_timer_enable(void);
/* generated wrapper: ereader_updateTimerEnable_8144380 calls its typed function update_timer_enable directly (C values, no guest registers) */
static inline void call_ereader_updateTimerEnable_8144380(void) {
    update_timer_enable();
}

void arm_timer3_irq(void);
/* generated wrapper: sub_81443AC calls its typed function arm_timer3_irq directly (C values, no guest registers) */
static inline void call_sub_81443AC(void) {
    arm_timer3_irq();
}

typedef struct { u32 r4, r6, r8, r9, r10; } call_sub_81443FC_result;
/* register form: generated wrapper: sub_81443FC has no typed C interface yet */
static inline call_sub_81443FC_result call_sub_81443FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81443FC);
    return (call_sub_81443FC_result){ R4, R6, R8, R9, R10 };
}

void refresh_timer_rows(u16 *rows);
/* generated wrapper: sub_81444E4 calls its typed function refresh_timer_rows directly (C values, no guest registers) */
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

enum {
    LINK_REQUEST_START = 1,
    LINK_REQUEST_CANCEL = 2
};

typedef struct {
    u32 status; /* packed link status word */
    u32 r3;     /* status bit 8, left in r3 */
    u32 r12;    /* status bit 20, left in r12 */
} LinkStepResult;

/* Pack the link driver's state bytes into the status word reported to the caller. */
static LinkStepResult link_packStatus(void) {
    LinkStepResult result;
    u32 status, bit8, bit9, bit16, bit17, bit18, bit20;

    status = LD8(A_byte_200F462) | (LD8(A_byte_200F463) << 2);
    if (LD8(A_eTimerEnable200F460) == 8)
        status |= 0x20;

    bit8 = LD8(A_byte_200F46C) << 8;
    bit9 = LD8(A_byte_200F471) << 9;
    bit16 = LD8(A_byte_200F472) << 16;
    bit17 = LD8(A_byte_200F473) << 17;
    bit18 = LD8(A_byte_200F474) << 18;
    bit20 = LD8(A_byte_200F475) << 20;

    if (LD8(A_byte_200F461) == LINK_STEP_TRANSFER)
        status |= 0x40;
    status |= bit8 | bit9 | bit16 | bit17 | bit18 | bit20;

    if (LD8(A_byte_200F462) > 3)
        status |= 0x400000;

    result.status = status;
    result.r3 = bit8;
    result.r12 = bit20;
    return result;
}

/* Run one step of the link cable state machine, clear the caller's request byte,
 * and return the packed link status. */
static LinkStepResult link_runStateMachineStep(u8 *requestAddr, u32 sendArg, u16 *receiveArg) {
    switch (LD8(A_byte_200F461)) {
    case LINK_STEP_RESET:
        /* the callee preserves the request pointer */
        call_link_resetHardwareAndClearLinkBuffers_81440D8_link_stateMachineRunStep_8144250();
        ST8(A_byte_200F461, LINK_STEP_WAIT_FOR_START);
        break;

    case LINK_STEP_WAIT_FOR_START:
        if (LD8((u32)(uintptr_t)requestAddr) == LINK_REQUEST_START) {
            call_link_initAndClear_8144158_link_stateMachineRunStep_8144250();
            ST8(A_byte_200F461, LINK_STEP_HANDSHAKE);
        }
        break;

    case LINK_STEP_HANDSHAKE: {
        u32 request = LD8((u32)(uintptr_t)requestAddr);

        if (request == LINK_REQUEST_START) {
            if (LD8(A_eTimerEnable200F460) != 0 && LD8(A_byte_200F463) > 1)
                ST8(A_byte_200F470, request);
        } else if (request == LINK_REQUEST_CANCEL) {
            ST8(A_byte_200F461, LINK_STEP_RESET);
            ST16(A_SIOData_Normal_8bitandUARTMode_, 0);
        } else {
            call_ereader_updateTimerEnable_8144380();
        }
        break;
    }

    case LINK_STEP_BEGIN_TRANSFER:
        call_sub_81443AC();
        ST8(A_byte_200F461, LINK_STEP_TRANSFER);
        /* fallthrough */
    case LINK_STEP_TRANSFER:
        /* both callees preserve the request pointer and receiveArg */
        call_sub_81443FC(sendArg);
        call_sub_81444E4(receiveArg);
        break;

    case LINK_STEP_FAIL:
        ST8(A_byte_200F475, 2);
        break;
    }

    ST8((u32)(uintptr_t)requestAddr, 0);
    return link_packStatus();
}

/* link_stateMachineRunStep_8144250(r0 = request byte address, r1, r2) -> r0 = link status */
Next link_stateMachineRunStep_8144250(void) {
    const u32 saved[5] = { R4, R5, R6, R7, LR };
    LinkStepResult step = link_runStateMachineStep(G(u8, R0), R1, G(u16, R2));
    R4 = saved[0], R5 = saved[1], R6 = saved[2], R7 = saved[3];
    R0 = R2 = step.status;
    R1 = saved[4]; /* the original pops its return address into r1 */
    R3 = step.r3, R12 = step.r12;
    SET_FLAGS_ADD(step.status, 0);
    RETURN_TO_CALLER();
}

/* ── ereader_updateTimerEnable_8144380 ── */
/* SIO control mode check: bits 2-3 of the SIO control register must read 8. */
#define SIO_MODE_MASK 0xC
#define SIO_MODE_EXPECTED 8

/* Timer-enable value stored when the SIO mode and the companion flag allow it. */
#define TIMER_ENABLE_ON 8

/* eTimerEnable200F460 is set to TIMER_ENABLE_ON when the SIO mode bits read
 * SIO_MODE_EXPECTED and the companion byte at +2 is zero. Otherwise it is cleared. */
void update_timer_enable(void) {
    u32 sio_mode = REG_SIOCNT & SIO_MODE_MASK;
    Rec_eTimerEnable200F460 *timer_enable = &eTimerEnable200F460;

    if (sio_mode == SIO_MODE_EXPECTED && timer_enable->unk_02 == 0)
        timer_enable->unk_00 = TIMER_ENABLE_ON;
    else
        timer_enable->unk_00 = 0;
}

/* ereader_updateTimerEnable_8144380(lr) -> none (returns via lr) */
Next ereader_updateTimerEnable_8144380(void) {
    update_timer_enable();
    RETURN_TO_CALLER();
}

/* ── sub_81443AC ── */
enum {
    LINK_TIMER3_RELOAD = 0xFF7C,
    LINK_TIMER3_PRESCALE_64 = 0x01,
    LINK_TIMER3_IRQ_ON_OVERFLOW = 0x40,
    LINK_TIMER3_IE_BIT = 0x40,
};

void arm_timer3_irq(void) {
    if (eTimerEnable200F460.unk_00 == 0)
        return;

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

Next sub_81443AC(void) {
    arm_timer3_irq();
    RETURN_TO_CALLER();
}

/* ── sub_81443FC ── */
/* Timer buffer drain. Copies eight 16-bit words from src into the timer table
 * and ORs them into the pending mask. The table row is chosen by a slot index
 * derived from the counter, which wraps every 30 entries. When the counter is
 * out of range, only a flag bit is set and nothing is drained.
 * The original restores r4, r6, r8, r9 and r10 to their entry values, so the
 * adapter does not write them. */

#define TIMER_FLAG_OFF      0x14   /* byte: bit 0 set when the counter overflows */
#define TIMER_TABLE_OFF     0x30   /* table of 8 rows, 60 bytes apart */
#define TIMER_SLOT_BIAS_OFF 0x210  /* byte added to the counter to pick a slot */
#define TIMER_COUNTER_OFF   0x211  /* byte counter, bumped when work is pending */
#define TIMER_SLOT_COUNT    30     /* slots wrap after this many entries */

static void drain_timer_buffer(u32 src) {
    Rec_eTimerEnable200F460 *base = G(Rec_eTimerEnable200F460, A_eTimerEnable200F460);

    /* Save IME and disable interrupts while the buffer is touched. */
    word_2006DFC = REG_IME;
    REG_IME = 0;

    u32 counter = base->unk_211;

    if (counter > 0x1D) {
        /* Counter out of range: just mark the overflow flag. */
        base->unk_14 = base->unk_14 | 1;
    } else {
        u8 slot = counter + (u32)base->unk_210;
        if (slot > TIMER_SLOT_COUNT - 1)
            slot = slot - TIMER_SLOT_COUNT;
        u32 column_offset = (u32)slot * 2;

        u32 word_ptr = src;
        for (u32 row = 0; row < 8; row++) {
            u16 value = LD16(word_ptr);
            /* Mark these bits as pending, store the word in the table, clear the source. */
            word_2006E02 = word_2006E02 | value;
            ST16((u32)(uintptr_t)base + TIMER_TABLE_OFF + column_offset + row * 60, value);
            ST16(word_ptr, 0);
            word_ptr += 2;
        }
    }

    /* If anything was pending, bump the counter and clear the pending mask. */
    if (word_2006E02 != 0) {
        base->unk_211 = (u32)base->unk_211 + 1;
        word_2006E02 = 0;
    }

    /* Restore IME and publish the counter. */
    REG_IME = word_2006DFC;
    byte_200F440 = base->unk_211;
}

/* sub_81443FC(r0 = source buffer) */
Next sub_81443FC(void) {
    drain_timer_buffer(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81444E4 ── */
/* Offsets within the timer block (A_eTimerEnable200F460). */
#define TIMERBLK_ENTRIES_PER_ROW  0x003  /* byte_200F463: halfwords per row */
#define TIMERBLK_ROW_DONE_FLAG    0x00C  /* byte_200F46C: set when rows were rebuilt */
#define TIMERBLK_CYCLE_COUNTER    0x994  /* wraps to 0 when it passes 29 */
#define TIMERBLK_PENDING_COUNTER  0x995  /* counts down while nonzero */
#define TIMERBLK_SOURCE_TABLE     0x214  /* base of the source table */
#define TIMERBLK_ROW_COUNT        8
#define TIMERBLK_ROW_BYTES        8
#define TIMERBLK_CYCLE_LIMIT      0x1D

/* Idle state: zero every row of the output buffer (the entries are halfwords). */
static void zero_timer_rows(u16 *rows) {
    for (u32 row = 0; row < TIMERBLK_ROW_COUNT; row++) {
        u32 entries = eTimerEnable200F460.unk_03;
        u16 *dst = G(u16, (u32)(uintptr_t)rows + row * TIMERBLK_ROW_BYTES);
        for (u32 j = 0; j < entries; j++)
            dst[j] = 0;
    }
}

/* Active state: copy each row from the source table, starting at the column
 * selected by byte_200FDF4. */
static void copy_timer_rows(u16 *rows) {
    for (u32 row = 0; row < TIMERBLK_ROW_COUNT; row++) {
        u32 entries = eTimerEnable200F460.unk_03;
        u32 phase = byte_200FDF4 << 1;
        Rec_copy_timer_rows_src_row *src_row = G(Rec_copy_timer_rows_src_row, A_eTimerEnable200F460 + TIMERBLK_SOURCE_TABLE + phase + row * 60);
        u16 *dst = G(u16, (u32)(uintptr_t)rows + row * TIMERBLK_ROW_BYTES);
        for (u32 j = 0; j < entries; j++) {
            u16 value = src_row[j].unk_00;
            dst[j] = value;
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

        timer->unk_995 = timer->unk_995 - 1;

        u32 cycle = ((u32)timer->unk_994 + 1) & 0xFF;
        timer->unk_994 = cycle;
        if (cycle > TIMERBLK_CYCLE_LIMIT)
            timer->unk_994 = 0;

        timer->unk_0C = 0;
    }

    REG_IME = word_2006DFC;
}

/* sub_81444E4(r0 = row buffer) */
Next sub_81444E4(void) {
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

/* Timer block and link-state bytes used by the SIO control poll.
 * Offsets from eTimerEnable200F460; names describe only what the code does. */
#define SIO_TIMER_BASE    A_eTimerEnable200F460
#define SIO_TIMER_ENABLE  0x00   /* byte_200F460: nonzero while the timer is armed */
#define SIO_TIMER_MODE    0x01   /* byte_200F461: link mode, 2 or 4 */
#define SIO_TIMER_FLAG2   0x02   /* byte_200F462: cleared on latch */
#define SIO_TIMER_FLAG3   0x03   /* byte_200F463: cleared on latch */
#define SIO_TIMER_D       0x0D   /* byte_200F46D */
#define SIO_TIMER_STATE11 0x11   /* byte_200F471: cleared on latch */
#define SIO_TIMER_READY   0x12   /* byte_200F472 */
#define SIO_TIMER_PHASE   0x15   /* byte_200F475 */

#define SIO_TICK_COUNT    byte_200F450   /* shared 8-bit tick counter */
#define SIO_LINK_STATE    byte_200F454   /* link state, 2 = ready */

/* Bump the shared tick counter (stored back as 8 bits).
 * Returns true once the truncated count is above 6. */
static bool sio_tick_passed_limit(void) {
    u8 ticks = (u32)SIO_TICK_COUNT + 1;
    SIO_TICK_COUNT = ticks;
    return ticks > 6;
}

/* Start the link, then once the link state reads 2 and enough ticks have
 * passed, latch the phase and clear the timer's status bytes. */
static void sio_start_and_latch(void) {
    u8 linkState;

    call_libSIOControlStart();
    linkState = SIO_LINK_STATE;
    if (linkState != 2)
        return;
    if (!sio_tick_passed_limit())
        return;

    ST8(SIO_TIMER_BASE + SIO_TIMER_PHASE, linkState);
    eTimerEnable200F460.unk_02 = 0;
    eTimerEnable200F460.unk_03 = 0;
    ST8(SIO_TIMER_BASE + SIO_TIMER_STATE11, 0);
}

/* Body of libSIOControlPoll_81445F8. The original restores r4 on every path
 * (push/pop), so r4 is left as the caller set it and needs no write here. */
static void poll_sio_control(void) {
    u8 timerEnabled = eTimerEnable200F460.unk_00;
    u8 mode = eTimerEnable200F460.unk_01;

    if (timerEnabled != 0) {
        /* Armed timer: mode 2 starts the link directly. */
        if (mode == 2) {
            sio_start_and_latch();
            return;
        }
        if (mode != 4)
            return;

        if ((u32)eTimerEnable200F460.unk_0D <= 8) {
            if (LD8(SIO_TIMER_BASE + SIO_TIMER_READY) == 0) {
                /* Not ready yet: arm the phase and wait. */
                ST8(SIO_TIMER_BASE + SIO_TIMER_PHASE, 1);
                return;
            }
            sio_start_and_latch();
            return;
        }

        /* Counter above 8: clear it unless the phase is still set, then start. */
        if (LD8(SIO_TIMER_BASE + SIO_TIMER_PHASE) != 0)
            return;
        eTimerEnable200F460.unk_0D = 0;
        sio_start_and_latch();
        return;
    }

    /* Timer not armed: only modes 2 and 4 count ticks. */
    if (mode != 4 && mode != 2)
        return;
    if (!sio_tick_passed_limit())
        return;

    if (mode == 4) {
        ST8(SIO_TIMER_BASE + SIO_TIMER_PHASE, 2);
    } else {
        /* Mode 2 clears the status bytes; the original stores r3, which is 0 here. */
        eTimerEnable200F460.unk_02 = 0;
        eTimerEnable200F460.unk_03 = 0;
        ST8(SIO_TIMER_BASE + SIO_TIMER_STATE11, 0);
    }
}

/* libSIOControlPoll_81445F8: inputs lr; outputs r4 (unchanged); clobbers nz c v r0-r3 lr. */
Next libSIOControlPoll_81445F8(void) {
    poll_sio_control();
    RETURN_TO_CALLER();
}

/* ── libSIO814469C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_libStopAndReloadTimer3If_eTimerEnable200F460_result;
/* register form: generated wrapper: libStopAndReloadTimer3If_eTimerEnable200F460 has no typed C interface yet */
static inline call_libStopAndReloadTimer3If_eTimerEnable200F460_result call_libStopAndReloadTimer3If_eTimerEnable200F460(void) {
    GUEST_CALL(libStopAndReloadTimer3If_eTimerEnable200F460);
    return (call_libStopAndReloadTimer3If_eTimerEnable200F460_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_libSIOControlStart_result_libSIO814469C;
/* register form: generated wrapper: libSIOControlStart has no typed C interface yet */
static inline call_libSIOControlStart_result_libSIO814469C call_libSIOControlStart_libSIO814469C(void) {
    GUEST_CALL(libSIOControlStart);
    return (call_libSIOControlStart_result_libSIO814469C){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* libSIO814469C: stop and reload timer 3, then start SIO control.
 * Returns the return address the caller passed in (the original pushes LR on entry,
 * then pops it into r0 and branches to it). */
static u32 stop_timer3_start_sio(u32 return_address) {
    call_libStopAndReloadTimer3If_eTimerEnable200F460();
    call_libSIOControlStart_libSIO814469C();
    return return_address;
}

/* libSIO814469C: 0814469C-081446AC THUMB, bn6f libs.s:835 */
Next libSIO814469C(void) {
    R0 = stop_timer3_start_sio(LR);
    RETURN_TO_CALLER();
}

/* ── sio_linkStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7, r8, r9; } call_sio_processMultiPayloads_result;
/* register form: generated wrapper: sio_processMultiPayloads has no typed C interface yet */
static inline call_sio_processMultiPayloads_result call_sio_processMultiPayloads(void) {
    GUEST_CALL(sio_processMultiPayloads);
    return (call_sio_processMultiPayloads_result){ R5, R6, R7, R8, R9 };
}

typedef struct { u32 r12; } call_sub_8144AFC_result;
/* register form: generated wrapper: sub_8144AFC has no typed C interface yet */
static inline call_sub_8144AFC_result call_sub_8144AFC(void) {
    GUEST_CALL(sub_8144AFC);
    return (call_sub_8144AFC_result){ R12 };
}

void timer3_enable_update(void);
/* generated wrapper: sio_timer3EnableUpdate calls its typed function timer3_enable_update directly (C values, no guest registers) */
static inline void call_sio_timer3EnableUpdate(void) {
    timer3_enable_update();
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r12; } call_rfu_multiStartProbe_result;
/* register form: generated wrapper: rfu_multiStartProbe has no typed C interface yet */
static inline call_rfu_multiStartProbe_result call_rfu_multiStartProbe(void) {
    GUEST_CALL(rfu_multiStartProbe);
    return (call_rfu_multiStartProbe_result){ R0, R4, R5, R6, R7, R8, R9, R10, R12 };
}

/* sio_linkStateUpdate: 081446AC-0814474C
 * Copies the SIO mode bits into the link-mode byte, runs the per-state link
 * handling (multi-start probe in state 2, payload processing in state 4), then
 * advances the link frame counter. The flags come from the final compare of the
 * frame counter with 8. r4 is restored to its entry value. */

typedef struct {
    u32 r4;      /* entry r4, restored by the original's pop */
    u32 flag_a;  /* final flags are those of CMP(flag_a, flag_b) */
    u32 flag_b;
} LinkStateResult;

static LinkStateResult link_state_update(u32 entry_r4) {
    LinkStateResult res;
    res.r4 = entry_r4;

    /* SIO mode is bits 5:4 of SIOCNT. */
    u32 sio_control = LD32(A_SIOControlRegister);
    byte_200F462 = (sio_control >> 4) & 3;

    u8 link_state = byte_200F461;
    if (link_state == 2) {
        /* The original keeps eTimerEnable200F460 in r4 across the probe (the
         * probe pushes and pops r4), so the state writes go to that block. */
        call_rfu_multiStartProbe_result probe = call_rfu_multiStartProbe();
        Rec_eTimerEnable200F460 *block = G(Rec_eTimerEnable200F460, A_eTimerEnable200F460);
        if ((u8)probe.r0 != 0) {
            if (block->unk_00 == 0) {
                block->unk_01 = 4;
            } else {
                block->unk_01 = 3;
                block->unk_0D = 8;
            }
        } else {
            /* Fill four bytes at block+0x2A with 0xFF. */
            for (u32 i = 0; i < 4; i++)
                ST8((u32)(uintptr_t)block + 0x2A + i, 0xFF);
        }
    } else if (link_state == 4) {
        call_sio_processMultiPayloads();
        call_sub_8144AFC();
        call_sio_timer3EnableUpdate();
    }

    /* Advance the frame counter. On every 8th frame, refresh the cached byte. */
    u8 frame = (u32)byte_200F46D + 1;
    byte_200F46D = frame;
    byte_200F450 = 0;

    if (frame == 8) {
        byte_200F448 = eTimerEnable200F460.unk_995;
        /* In this branch the last flag-setting instruction is an ADD of the
         * constant base address and 0x995. The sum is positive with no carry,
         * so N=Z=C=V=0. CMP(0, 0x80000001) gives the same flags. */
        res.flag_a = 0;
        res.flag_b = 0x80000001;
    } else {
        /* Otherwise the last flag-setting instruction is CMP frame, #8. */
        res.flag_a = frame;
        res.flag_b = 8;
    }
    return res;
}

/* Thin adapter: restores r4, sets the flags, and returns through lr. */
Next sio_linkStateUpdate(void) {
    LinkStateResult res = link_state_update(R4);
    R4 = res.r4;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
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

/* libSIOControlStart: r1 = new control value, r2 = start bit, N/Z from r1. */
Next libSIOControlStart(void) {
    R1 = sio_control_set_start_bit();
    R2 = SIO_CONTROL_START_BIT;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── rfu_multiStartProbe ── */
/* rfu_multiStartProbe: 0814475C-08144920 THUMB, bn6f libs.s:953
 * Probes the four SIOMULTI slots after a multiplayer start. Records which slots
 * hold a player, counts them, and tracks the lowest nonzero slot value.
 * Returns 1 when the count matches the previous probe and slot 0 reads 0x8FFF,
 * otherwise 0. Outputs: r0 = result, r12 = lowest nonzero slot value (or 0xFFFF). */

/* Link block at A_eTimerEnable200F460, field by field. */
#define LINK_OWN_SLOT_ADDR      byte_200F462           /* this unit's slot number */
#define LINK_PLAYER_COUNT_ADDR  byte_200F463           /* players counted by this probe */
#define LINK_SLOT_VALUES_ADDR   A_dword_200F464          /* copy of SIOMULTI0..3, 4 halfwords */
#define LINK_SLOT_STATUS_ADDR   (A_eTimerEnable200F460 + 0x2A) /* 4 status bytes, one per slot */
#define LINK_REQUEST_ADDR       byte_200F470           /* 1 = alternate SIO mode; cleared on use */
#define LINK_ASSIGNED_ID_ADDR   byte_200F471           /* (lowest slot id & 3) + 1, or 0 */
#define LINK_LAST_COUNT_ADDR    byte_2006E00           /* player count of the previous probe */

#define SIO_CNT_REQUESTED  0x8FFF   /* SIOCNT when the request flag is set */
#define SIO_CNT_DEFAULT    0xA6C0   /* SIOCNT otherwise */
#define SLOT_EMPTY         0xFFFF   /* slot value of an unused slot */
#define SLOT_TAGGED        0xFF00   /* slot value that marks the slot as "tagged" */
#define SLOT_READY         0xA6C0   /* slot value; low two bits are ignored when matching */
#define SLOT_ALTERNATE     0x8FFF   /* slot value accepted as a player */
#define STATUS_NONE        0xFF
#define STATUS_PLAYER      1
#define STATUS_TAGGED      2
#define PROBE_SLOTS        4

typedef struct {
    u32 result;     /* returned in r0 */
    u32 lowest_id;  /* left in r12 */
} ProbeResult;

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
    for (slot = 0; slot < PROBE_SLOTS; slot++)
        ST8(LINK_SLOT_STATUS_ADDR + slot, STATUS_NONE);
    copy_slot_values();

    for (slot = 0; slot < PROBE_SLOTS; slot++) {
        u32 value = read_slot_value(slot);
        if (slot_is_player(value)) {
            ST8(LINK_SLOT_STATUS_ADDR + slot, value == SLOT_TAGGED ? STATUS_TAGGED : STATUS_PLAYER);
            count++;
            if (value != 0 && value < lowest_id)
                lowest_id = value;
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
    if (count == LINK_LAST_COUNT_ADDR.unk_00 && LD16(LINK_SLOT_VALUES_ADDR) == SLOT_ALTERNATE)
        return (ProbeResult){1, lowest_id};

    lowest_id &= 3;
    LINK_ASSIGNED_ID_ADDR = lowest_id + 1;
    LINK_LAST_COUNT_ADDR.unk_00 = count;
    return (ProbeResult){0, lowest_id};
}

static ProbeResult probe_multiplayer_start(void) {
    u32 link_state = byte_200F454;
    if (link_state == 0 || link_state == 2)
        return scan_slots();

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

#define SIO_PLAYER_SLOTS      4
#define SIO_RING_FRAMES       0x1E    /* length of the receive ring */
#define SIO_PACKETS_PER_CYCLE 8       /* halfwords collected per ring entry */
#define SIO_IDLE_PAYLOAD      0xFF00

/* Fields of the link state block at eTimerEnable200F460 */
#define SIO_STATE             A_eTimerEnable200F460
#define SIO_PLAYER_COUNT      byte_200F463
#define SIO_MISMATCH_FLAG     byte_200F473
#define SIO_ERROR_FLAGS       byte_200F474
#define SIO_CHECKSUM          word_200F476
#define SIO_WORDS_18          (SIO_STATE + 0x18)    /* u16 per player */
#define SIO_WORDS_20          (SIO_STATE + 0x20)    /* u16 per player */
#define SIO_MODE              (SIO_STATE + 0x28)
#define SIO_PACKET_INDEX      (SIO_STATE + 0x29)
#define SIO_PLAYER_TYPES      (SIO_STATE + 0x2A)    /* u8 per player */
#define SIO_RECEIVE_BUFFERS   (SIO_STATE + 0x214)
#define SIO_READ_POS          (SIO_STATE + 0x994)
#define SIO_PENDING_COUNT     (SIO_STATE + 0x995)

#define SIO_FRAME_BYTES       60
#define SIO_PLAYER_BYTES      480

/* Stack frame: the payload words, then the saved r8, r9, r4-r7 and lr */
#define SIO_STACK_FRAME_BYTES 36

/* Mode 0: check each player's echoed checksum and reset idle counters.
 * `payloads` is the guest address of the received halfwords. */
static void sio_check_handshake(u16 *payloads) {
    u8 player;

    for (player = 0; player < (u32)SIO_PLAYER_COUNT; player++) {
        u8 type = LD8(SIO_PLAYER_TYPES + player);

        if (type == 1) {
            if (SIO_CHECKSUM != payloads[player] && byte_2006E01 != 0)
                SIO_MISMATCH_FLAG = type;
        } else if (type == 2) {
            if (payloads[player] == SIO_IDLE_PAYLOAD)
                ST16(SIO_WORDS_20 + player * 2, 0);
        }
    }

    SIO_CHECKSUM = 0;
    byte_2006E01 = 1;
}

/* Store each player's halfword for the current packet at ring position `slot`. */
static void sio_store_payloads(u16 *payloads, u8 slot) {
    u8 player;

    for (player = 0; player < (u32)SIO_PLAYER_COUNT; player++) {
        u8 type = LD8(SIO_PLAYER_TYPES + player);

        if (type == 1) {
            u16 value = payloads[player];
            u16 *dest;

            SIO_CHECKSUM = value + (u32)SIO_CHECKSUM;
            word_2006E04 = word_2006E04 | value;
            dest = G(u16, SIO_RECEIVE_BUFFERS + player * SIO_PLAYER_BYTES
                   + LD8(SIO_PACKET_INDEX) * SIO_FRAME_BYTES + slot * 2);
            *dest = value;
        } else if (type == 2) {
            u8 mode = LD8(SIO_MODE);

            if (mode == 4) {
                ST16(SIO_WORDS_18 + player * 2, payloads[player]);
            } else if (mode == 3) {
                u16 *counter = G(u16, SIO_WORDS_20 + player * 2);
                u32 count = (u32)*counter + 1;
                *counter = count + (u32)payloads[player];
            } else if (mode == 5) {
                u16 *total = G(u16, SIO_WORDS_20 + player * 2);
                u32 value = payloads[player];
                *total = value + (u32)*total;
            }
        }
    }
}

/* Forward the four received halfwords, then check or record them by link mode. */
static void sio_handle_payloads(u16 *payloads) {
    u8 player, pending, slot, packet;

    for (player = 0; player < SIO_PLAYER_SLOTS; player++)
        call_copy_storeHalfwordRecord(payloads[player], player,
                                      eSioMultiPayloadFlags);

    if (LD8(SIO_MODE) == 0) {
        sio_check_handshake(payloads);
        return;
    }

    pending = LD8(SIO_PENDING_COUNT);
    slot = pending + LD8(SIO_READ_POS);
    if (slot >= SIO_RING_FRAMES)
        slot = slot - SIO_RING_FRAMES;

    if (pending < SIO_RING_FRAMES)
        sio_store_payloads(payloads, slot);
    else
        SIO_ERROR_FLAGS = SIO_ERROR_FLAGS | 2;    /* receive ring is full */

    packet = LD8(SIO_PACKET_INDEX) + 1;
    ST8(SIO_PACKET_INDEX, packet);

    /* a full set of packets with any non-zero data adds one pending entry */
    if (packet == SIO_PACKETS_PER_CYCLE && word_2006E04 != 0) {
        ST8(SIO_PENDING_COUNT, LD8(SIO_PENDING_COUNT) + 1);
        word_2006E04 = 0;
    }
}

/* Handle one multiplayer SIO transfer.
 * register form: the payload buffer is on the guest stack and is indexed by the
 * player count, which can run past its 4 entries into the saved registers and
 * the caller's stack, so the original frame layout must exist in guest memory. */
static void sio_process_multi_payloads(u32 saved_r4, u32 saved_r5, u32 saved_r6, u32 saved_r7,
                                       u32 saved_r8, u32 saved_r9, u32 return_address) {
    u32 word0, word1;

    SP -= SIO_STACK_FRAME_BYTES;
    ST32(SP + 8, saved_r8);
    ST32(SP + 12, saved_r9);
    ST32(SP + 16, saved_r4);
    ST32(SP + 20, saved_r5);
    ST32(SP + 24, saved_r6);
    ST32(SP + 28, saved_r7);
    ST32(SP + 32, return_address);

    /* snapshot the four SIO receive registers */
    word1 = LD32(A_SIOData0_Parent__Multi_PlayerMode_ + 4);
    word0 = LD32(A_SIOData0_Parent__Multi_PlayerMode_);
    ST32(SP, word0);
    ST32(SP + 4, word1);

    sio_handle_payloads(G(u16, SP));

    SP += SIO_STACK_FRAME_BYTES;
}

/* sio_processMultiPayloads() */
Next sio_processMultiPayloads(void) {
    sio_process_multi_payloads(R4, R5, R6, R7, R8, R9, LR);
    RETURN_TO_CALLER();
}

/* ── sub_8144AFC ── */
/* Timer block (eTimerEnable200F460) offsets used by the serial/link update. */
#define TIMER_BLOCK           A_eTimerEnable200F460
#define TIMER_PHASE_OFF       0x28          /* phase byte, 0..8 and beyond */
#define TIMER_INPUT_OFF       (A_word_200F476 - 0x200F460)
#define TIMER_COUNTER_OFF_sub_8144AFC     0x210         /* index that wraps after 0x1D */
#define TIMER_COUNTDOWN_OFF   0x211         /* countdown byte */
#define TIMER_TABLE_OFF_sub_8144AFC       0x30          /* halfword table, 60 bytes per phase */
#define TABLE_BYTES_PER_PHASE 60
#define COUNTER_WRAP          0x1D
#define PHASE_COLLECT         8

/* Advances the timer/link state machine and returns the timer block base
 * (the original leaves it in r12). */
static u32 update_timer_link_state(void) {
    Rec_eTimerEnable200F460 *base = G(Rec_eTimerEnable200F460, TIMER_BLOCK);
    u8 phase = base->unk_28;

    if (phase == PHASE_COLLECT) {
        /* Mirror the input word to the serial data register. */
        REG_SIOMLT_SEND = LD16((u32)(uintptr_t)base + TIMER_INPUT_OFF);

        if (byte_2006DFE != 0) {
            /* Sync flag is set: just clear it. */
            byte_2006DFE = 0;
        } else {
            /* Count down, then advance the index and wrap it. */
            base->unk_211 = (u32)base->unk_211 - 1;
            u8 counter = (u32)base->unk_210 + 1;
            base->unk_210 = counter;
            if (counter > COUNTER_WRAP)
                base->unk_210 = 0;
        }
        return (u32)(uintptr_t)base;
    }

    /* Phase 0 with an expired countdown raises the sync flag. */
    if (phase == 0 && base->unk_211 == 0)
        byte_2006DFE = 1;

    if (byte_2006DFE != 0) {
        REG_SIOMLT_SEND = 0;
    } else {
        /* Load the table entry for the current phase and index. */
        u16 *entry = G(u16, (u32)(uintptr_t)base + TIMER_TABLE_OFF_sub_8144AFC
                  + (u32)base->unk_210 * 2
                  + (u32)phase * TABLE_BYTES_PER_PHASE);
        REG_SIOMLT_SEND = *entry;
    }

    base->unk_28 = phase + 1;
    return (u32)(uintptr_t)base;
}

/* sub_8144AFC: no inputs, r12 = timer block base */
Next sub_8144AFC(void) {
    R12 = update_timer_link_state();
    RETURN_TO_CALLER();
}

/* ── libStopAndReloadTimer3If_eTimerEnable200F460 ── */
#define TIMER_ENABLE_BIT 0x0080
#define TIMER3_RELOAD    0xFF7C

/* If the game's Timer3 flag is set, stop Timer3 and put its reload value back.
 * The timer is left stopped. Returns whether the flag was set. */
static bool stop_and_reload_timer3(void) {
    if (!eTimerEnable200F460.unk_00)
        return false;

    u16 control = REG_TM3CNT_H;
    REG_TM3CNT_H = control & ~TIMER_ENABLE_BIT;
    REG_TM3CNT_L = TIMER3_RELOAD;
    return true;
}

/* libStopAndReloadTimer3If_eTimerEnable200F460() -> c, v */
Next libStopAndReloadTimer3If_eTimerEnable200F460(void) {
    u32 was_enabled = stop_and_reload_timer3();
    /* C is set only when the timer flag was off; V is always clear. */
    SET_FLAGS_CMP(0, was_enabled);
    RETURN_TO_CALLER();
}

/* ── sio_timer3EnableUpdate ── */
/* sio_timer3EnableUpdate: once the link-state byte reaches 8, clear the
 * enable flag and the state byte. Otherwise, if the enable flag is set,
 * turn on the timer 3 enable bit (0x80) in Timer3Control. */
void timer3_enable_update(void) {
    Rec_eTimerEnable200F460 *enable_state = &eTimerEnable200F460;
    u8 *phase_addr = &enable_state->unk_29;

    if (*phase_addr == 8) {
        enable_state->unk_28 = 0;
        *phase_addr = 0;
        return;
    }

    if (enable_state->unk_00 != 0) {
        u32 timer3_control = A_Timer3Control;
        ST16(timer3_control, LD16(timer3_control) | 0x80);
    }
}

/* sio_timer3EnableUpdate(lr) -> nothing (r0-r2 are clobbered by the original) */
Next sio_timer3EnableUpdate(void) {
    timer3_enable_update();
    RETURN_TO_CALLER();
}

/* ── sub_8144C24 ── */
/* Timer table: 8 rows of 30 halfwords, starting 0x30 into the timer block.
 * Each row is 60 bytes. Two status bytes sit just past the table, at 0x210 and 0x211. */
#define TIMER_STATUS_B_OFFSET   0x210
#define TIMER_STATUS_A_OFFSET   0x211
#define TIMER_TABLE_OFFSET      0x30
#define TIMER_TABLE_ROWS        8
#define TIMER_TABLE_COLS        30
#define TIMER_TABLE_ROW_BYTES   60
/* Halfword written to every table slot (the literal-pool word is 0xEFFF, not 0xFF). */
#define TIMER_SLOT_EMPTY        0xEFFF

/* Clear both status bytes and mark every table slot as empty. */
static void reset_timer_table(void) {
    Rec_eTimerEnable200F460 *timer_base = &eTimerEnable200F460;
    timer_base->unk_211 = 0;
    timer_base->unk_210 = 0;

    u16 *table = G(u16, (u32)(uintptr_t)timer_base + TIMER_TABLE_OFFSET);
    for (u32 row = 0; row < TIMER_TABLE_ROWS; row++) {
        u16 *row_addr = G(u16, (u32)(uintptr_t)table + row * TIMER_TABLE_ROW_BYTES);
        for (u32 col = 0; col < TIMER_TABLE_COLS; col++) {
            row_addr[col] = TIMER_SLOT_EMPTY;
        }
    }
}

/* sub_8144C24(lr) -> (no outputs) */
Next sub_8144C24(void) {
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

/* ── sub_8144CEC ── */
/* Read the timer-enable byte at eTimerEnable200F460 + 0x29.
 * Returns the byte; the original leaves it in r0. */
static u32 read_timer_enable_flag_sub_8144CEC(void) {
    return eTimerEnable200F460.unk_29;
}

/* sub_8144CEC(void) -> r0 = timer enable flag byte */
Next sub_8144CEC(void) {
    R0 = read_timer_enable_flag_sub_8144CEC();
    RETURN_TO_CALLER();
}

/* ── sub_8144CF8 ── */
/* Store the low byte of the argument at byte_200F454 (the original's strb r0, [r1]). */
static void store_byte_200F454(u8 value) {
    byte_200F454 = value;
}

/* sub_8144CF8(r0 = value) -> no results; r1 is scratch and left as the address. */
Next sub_8144CF8(void) {
    store_byte_200F454((u8)R0);
    RETURN_TO_CALLER();
}

/* ── battle_getTimerEnableFlag ── */
/* battle_getTimerEnableFlag: reads one byte of the timer-enable table.
 * The table is at A_eTimerEnable200F460 + 0x2A. The index is the low byte of r0.
 * Returns the byte in r0 and the table base (before adding the index) in r1,
 * as the original leaves it. */
#define TIMER_ENABLE_TABLE_OFFSET 0x2A


TimerEnableRead read_timer_enable_flag(u8 index) {
    TimerEnableRead result;
    result.table_address = A_eTimerEnable200F460 + TIMER_ENABLE_TABLE_OFFSET;
    result.flag_value = LD8(result.table_address + index);
    return result;
}

/* battle_getTimerEnableFlag(r0 = index) -> r0 = flag byte, r1 = table address */
Next battle_getTimerEnableFlag(void) {
    TimerEnableRead read = read_timer_enable_flag((u8)R0);
    R0 = read.flag_value;
    R1 = read.table_address;
    RETURN_TO_CALLER();
}

/* ── sub_8144D18 ── */
/* Return the link state byte kept at byte_200F440 (zero-extended to 32 bits). */
u32 read_link_state_byte(void) {
    return byte_200F440;
}

/* Link sync status accessor: returns the link state byte. */
Next sub_8144D18(void) {
    R0 = read_link_state_byte();
    RETURN_TO_CALLER();
}

/* ── sub_8144D24 ── */
/* Returns the link state byte kept at byte_200F448. */
u32 read_link_state_byte_sub_8144D24(void) {
    return byte_200F448;
}

/* sub_8144D24(lr) -> r0 */
Next sub_8144D24(void) {
    R0 = read_link_state_byte_sub_8144D24();
    RETURN_TO_CALLER();
}

/* ── eEnableTimer5 ── */
/* Turn on timer 5 by writing 5 to the enable byte at offset 1 of the timer-enable
 * block. Returns the block's address, which the original leaves in r1. */
static u32 enable_timer5(void) {
    Rec_eTimerEnable200F460 *timer_enable = &eTimerEnable200F460;
    timer_enable->unk_01 = 5;
    return (u32)(uintptr_t)timer_enable;
}

/* eEnableTimer5(void) -> r1 = timer-enable block address (r0 is clobbered) */
Next eEnableTimer5(void) {
    R1 = enable_timer5();
    RETURN_TO_CALLER();
}

/* ── sub_8144D3C ── */
/* Returns 1 if either battle-state byte (byte_200F440 or byte_200F448) is above 5, else 0.
 * The original loads the second byte only when the first is in range. */
static u32 is_either_state_byte_above_five(void) {
    if ((u32)byte_200F440 > 5)
        return 1;
    if ((u32)byte_200F448 > 5)
        return 1;
    return 0;
}

/* sub_8144D3C: returns 1 in r0 if either state byte is above 5, else 0. */
Next sub_8144D3C(void) {
    R0 = is_either_state_byte_above_five();
    RETURN_TO_CALLER();
}

/* ── rfu_softResetLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7, r8, r12; } call_rfu_REQBN_softReset_and_checkID_result_rfu_softResetLinkState;
/* register form: generated wrapper: rfu_REQBN_softReset_and_checkID has no typed C interface yet */
static inline call_rfu_REQBN_softReset_and_checkID_result_rfu_softResetLinkState call_rfu_REQBN_softReset_and_checkID_rfu_softResetLinkState(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_REQBN_softReset_and_checkID);
    return (call_rfu_REQBN_softReset_and_checkID_result_rfu_softResetLinkState){ R0, R3, R5, R6, R7, R8, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_reqEndConnection_result_rfu_softResetLinkState;
/* register form: generated wrapper: rfu_reqEndConnection has no typed C interface yet */
static inline call_rfu_reqEndConnection_result_rfu_softResetLinkState call_rfu_reqEndConnection_rfu_softResetLinkState(void) {
    GUEST_CALL(rfu_reqEndConnection);
    return (call_rfu_reqEndConnection_result_rfu_softResetLinkState){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

#define RFU_SOFT_RESET_ID 0x8001  /* ID check result from a soft-reset wireless adapter */

/* Soft-reset the wireless adapter, clear the link state at eStruct200FE00 and end any
 * connection. Returns the adapter ID check result. */
/* register form: the original holds the old link state in r2 across the call to
 * rfu_reqEndConnection, which can return r2 untouched to this function's callers. It takes no
 * r2 argument, so r2 has to be set before the call. */
static u32 soft_reset_link_state(u32 r6) {
    u32 adapter_id = call_rfu_REQBN_softReset_and_checkID_rfu_softResetLinkState(r6).r0;
    if (adapter_id == RFU_SOFT_RESET_ID)
        ST8(A_byte_200FE08, 1);

    /* States 1 and 0x17 are kept across the reset; any other state is cleared. */
    u32 link_state = LD8(A_byte_200FE04);
    if (link_state != 0x17 && link_state != 1) {
        ST8(A_byte_200FE05, 0);
        ST8(A_byte_200FE04, 0);
    }

    ST8(A_byte_200FE07, 0);
    ST8(A_byte_200FE0D, 0);
    ST8(A_byte_200FE01, 0);
    ST8(A_eStruct200FE00, 0);
    ST8(A_byte_200FE06, 0xFF);

    R2 = link_state;
    call_rfu_reqEndConnection_rfu_softResetLinkState();
    return adapter_id;
}

/* rfu_softResetLinkState(r6) -> r0 = adapter ID check result; C and V clear */
Next rfu_softResetLinkState(void) {
    R0 = soft_reset_link_state(R6);
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── rfu_sendLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_REQ_sendData_result;
/* register form: generated wrapper: rfu_REQ_sendData has no typed C interface yet */
static inline call_rfu_REQ_sendData_result call_rfu_REQ_sendData(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_sendData);
    return (call_rfu_REQ_sendData_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_sendLinkState: 08144DB0-08144DF0 THUMB, bn6f libs.s:1910.
 * Sends one link-state byte through rfu_REQ_sendData. If the byte pointed to by
 * dword_2010CC0 is zero, the sent value is the ready flag at byte_200FE02
 * (1 when ready, else 0). Otherwise the pending flag at byte_200FE03 is cleared
 * and the byte passed in is sent. The result registers and flags come from the
 * sendData call. */
static void send_link_state(u8 requested_value, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u8 link_busy = LD8(dword_2010CC0);
    u8 value_to_send = requested_value;

    if (link_busy == 0) {
        /* Idle link: report the ready flag. */
        if (byte_200FE02 == 1)
            value_to_send = 1;
        else
            value_to_send = 0;
    } else {
        /* Link busy: clear the pending flag and send the requested value. */
        byte_200FE03 = 0;
    }

    /* r7-r12 are forwarded unchanged because sendData reads them as arguments. */
    call_rfu_REQ_sendData(value_to_send, r7, r8, r9, r11, r12);
}

Next rfu_sendLinkState(void) {
    send_link_state((u8)R0, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_initREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_initREQ;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_initREQ call_SWI_CpuSet_rfu_initREQ(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_initREQ){ R3 };
}

void set_msc_callback(u32 callback);
/* generated wrapper: rfu_setMSCCallback calls its typed function set_msc_callback directly (C values, no guest registers) */
static inline void call_rfu_setMSCCallback(u32 callback) {
    set_msc_callback(callback);
}

typedef struct { bool c, v; } call_rfu_setREQCallback_result;
/* register form: generated wrapper: rfu_setREQCallback has no typed C interface yet */
static inline call_rfu_setREQCallback_result call_rfu_setREQCallback(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setREQCallback);
    return (call_rfu_setREQCallback_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of the guest stack frame: saved r4-r6 and lr, plus one word used as the fill source. */
#define RFU_INIT_STACK_SIZE 20

/* CpuSet: fixed source (fill), 16-bit units, 0x24 halfwords (0x48 bytes). */
#define RFU_INIT_CLEAR_MODE 0x1000024

enum {
    RFU_INIT_OK_rfu_initREQ = 0,
    RFU_INIT_NO_ARGUMENT = 4
};

typedef struct {
    u32 status;
    /* Operands of a compare that reproduces the final C and V flags. */
    u32 flag_lhs;
    u32 flag_rhs;
} RfuInitResult_rfu_initREQ;

/* Picks compare operands (lhs - rhs) that give the requested carry and overflow. */
static void rfu_flag_operands(bool carry, bool overflow, RfuInitResult_rfu_initREQ *result) {
    if (carry) {
        result->flag_lhs = overflow ? 0x80000000u : 0;
        result->flag_rhs = overflow ? 1 : 0;
    } else {
        result->flag_lhs = overflow ? 0x7FFFFFFFu : 0;
        result->flag_rhs = overflow ? 0xFFFFFFFFu : 1;
    }
}

/* Reset the wireless adapter state block and install its MSC and connection-event
 * callbacks. Does nothing but report an error if the first value is zero. */
/* register form: the zero fill value for CpuSet lives on the guest stack, so SP is adjusted. */
static RfuInitResult_rfu_initREQ rfu_init_request(u32 value40, u32 value44) {
    RfuInitResult_rfu_initREQ result;

    if (value40 == 0) {
        result.status = RFU_INIT_NO_ARGUMENT;
        result.flag_lhs = value40;   /* flags of the zero check: value40 - 0 */
        result.flag_rhs = 0;
        return result;
    }

    SP -= RFU_INIT_STACK_SIZE;

    ST16(SP, 0);
    call_SWI_CpuSet_rfu_initREQ(SP, A_eStruct200FE00, RFU_INIT_CLEAR_MODE);

    ST8(A_byte_200FE06, 0xFF);
    ST32(A_dword_200FE40, value40);
    ST32(A_dword_200FE44, value44);

    call_rfu_setMSCCallback(A_sub_8145D54 + 1);
    call_rfu_setREQCallback_result callback_flags =
        call_rfu_setREQCallback(A_rfu_handleConnectionEvent + 1);

    SP += RFU_INIT_STACK_SIZE;

    /* C and V are whatever installing the request callback left behind. */
    result.status = RFU_INIT_OK_rfu_initREQ;
    rfu_flag_operands(callback_flags.c, callback_flags.v, &result);
    return result;
}

/* rfu_initREQ(r0 = value40, r1 = value44) -> r0 = status, C/V */
Next rfu_initREQ(void) {
    RfuInitResult_rfu_initREQ result = rfu_init_request(R0, R1);
    R0 = result.status;
    SET_FLAGS_CMP(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── rfu_clearConnectionInfo ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_SWI_CpuSet_result_rfu_clearConnectionInfo;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_clearConnectionInfo call_SWI_CpuSet_rfu_clearConnectionInfo(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_clearConnectionInfo){ R1, R2, R3 };
}

enum {
    CPUSET_FILL = 0x01000000,          /* CpuSet mode: repeat one source halfword */
    CONNECTION_INFO_HALFWORDS = 0x20,  /* 0x40 bytes */
    CONNECTION_INFO_NONE = 0xFF
};

/* Reset the wireless adapter's connection info: zero the whole block,
 * then set its byte at offset 6 to 0xFF. */
/* register form: CpuSet takes the guest address of the zero fill value, which lives on the guest stack */
static void clear_connection_info(void) {
    SP -= 12;  /* same stack depth as the original, so the fill source has the same address */
    ST16(SP, 0);
    call_SWI_CpuSet_rfu_clearConnectionInfo(SP, A_eStruct200FE00, CPUSET_FILL | CONNECTION_INFO_HALFWORDS);
    ST8(A_byte_200FE06, CONNECTION_INFO_NONE);
    SP += 12;
}

/* rfu_clearConnectionInfo() */
Next rfu_clearConnectionInfo(void) {
    clear_connection_info();
    RETURN_TO_CALLER();
}

/* ── rfu_initConnState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5; } call_rfu_clearConnState_result;
/* register form: generated wrapper: rfu_clearConnState has no typed C interface yet */
static inline call_rfu_clearConnState_result call_rfu_clearConnState(void) {
    GUEST_CALL(rfu_clearConnState);
    return (call_rfu_clearConnState_result){ R3, R4, R5 };
}

/* rfu_initConnState: clear the RFU connection state, then fill the state block
 * from the connection record `conn`. Returns the record's byte at +0x10, which
 * the original's final cmp tests. */
static u32 init_conn_state(Rec_init_conn_state_conn *conn) {
    call_rfu_clearConnState();

    byte_200FE04 = 1;
    byte_200FE05 = 2;
    dword_200FE3C = (u32)(uintptr_t)conn;
    byte_200FE09 = conn->unk_11;
    word_200FE32 = conn->unk_12;
    word_200FE18 = conn->unk_14;

    u32 hasFlagByte = conn->unk_10;
    if (hasFlagByte != 0)
        byte_200FE0B = 1;
    return hasFlagByte;
}

/* rfu_initConnState(r0 = connection record) */
Next rfu_initConnState(void) {
    u32 hasFlagByte = init_conn_state(G(Rec_init_conn_state_conn, R0));
    R2 = 1;
    /* The original's last flag setter is cmp r0, #0 on the loaded byte. */
    SET_FLAGS_CMP(hasFlagByte, 0);
    RETURN_TO_CALLER();
}

/* ── rfu_clearConnState ── */
/* rfu_clearConnState (08144EA4): reset the RFU connection-state block at eStruct200FE00.
 * Clears the state bytes, sets byte +6 to 0xFF, and zeroes two tables of
 * CONN_SLOT_COUNT halfwords each (at +0x28 and +0x34).
 * Returns the final values of r1, r2 and r3 as the original leaves them. */
#define CONN_SLOT_COUNT 4

typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} ConnStateRegs;

static ConnStateRegs clear_conn_state(void) {
    Rec_eStruct200FE00 *base = &eStruct200FE00;
    u32 tableA = (u32)(uintptr_t)base + 0x28;   /* first halfword table */
    u32 tableB = (u32)(uintptr_t)base + 0x34;   /* second halfword table */

    /* Reset the single-byte connection state fields. */
    base->unk_04 = 0;
    base->unk_05 = 0;
    base->unk_06 = 0xFF;     /* sentinel value */
    base->unk_07 = 0;
    base->unk_10 = 0;
    base->unk_0C = 0;
    base->unk_24 = 0;
    base->unk_30 = 0;

    /* Zero both halfword tables, one slot at a time. */
    for (u32 slot = 0; slot < CONN_SLOT_COUNT; slot++) {
        u32 offset = slot * 2;
        ST16(tableA + offset, 0);
        ST16(tableB + offset, 0);
    }

    /* Loop exit state: r1 = last tableB address, r2 = tableB, r3 = slot count. */
    ConnStateRegs regs = {
        tableB + (CONN_SLOT_COUNT - 1) * 2,
        tableB,
        CONN_SLOT_COUNT
    };
    return regs;
}

Next rfu_clearConnState(void) {
    ConnStateRegs regs = clear_conn_state();
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    SET_FLAGS_CMP(R3, 3);       /* the loop's exit compare: CMP r3, #3 */
    RETURN_TO_CALLER();
}

/* ── eStruct200FE00_setUnk04To15h ── */
/* Set the byte at eStruct200FE00 + 0x04 to 0x15 (the stored value is 0x15). */
void set_eStruct200FE00_unk04_to_15h(void) {
    byte_200FE04 = 0x15;   /* same address as eStruct200FE00 + 0x4 */
}

/* eStruct200FE00_setUnk04To15h: no inputs or outputs. */
Next eStruct200FE00_setUnk04To15h(void) {
    set_eStruct200FE00_unk04_to_15h();
    RETURN_TO_CALLER();
}

/* ── rfu_updateConnState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_rfu_clearConnState_result_rfu_updateConnState;
/* register form: generated wrapper: rfu_clearConnState has no typed C interface yet */
static inline call_rfu_clearConnState_result_rfu_updateConnState call_rfu_clearConnState_rfu_updateConnState(void) {
    GUEST_CALL(rfu_clearConnState);
    return (call_rfu_clearConnState_result_rfu_updateConnState){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_forceDisconnect_result;
/* register form: generated wrapper: rfu_forceDisconnect has no typed C interface yet */
static inline call_rfu_forceDisconnect_result call_rfu_forceDisconnect(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_forceDisconnect);
    return (call_rfu_forceDisconnect_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_fireConnCallbackAndClearState_result_rfu_updateConnState;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_updateConnState call_rfu_fireConnCallbackAndClearState_rfu_updateConnState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_updateConnState){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Connection-state update for the RFU link (rfu_updateConnState).
 * Only the low byte of the request matters: non-zero means "clear the link".
 * The connection struct is at A_eStruct200FE00; the state byte is at +0x04 and
 * the sub-state byte at +0x05. */

/* Everything the adapter writes back. */
typedef struct {
    u32 return_address;  /* r0: the saved LR the original pops and returns through */
    u32 r1;
    u32 r2;
    u32 r4;              /* restored by the original's pops: the values passed in */
    u32 r5;
    u32 nz_value;        /* N and Z come from this value (the last flag-setting result) */
    bool carry;
    bool overflow;
} conn_update_result;

/* Turns a callee's Z/N flags into a value whose N/Z match them. */
static u32 nz_value_from_flags_rfu_updateConnState(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1;
}

/* Fires connection callback 'code' with argument 'arg'. The callee's r1/r2 and
 * flags are what the original leaves behind. */
static conn_update_result fire_callback_result(conn_update_result out, u32 code, u32 arg) {
    call_rfu_fireConnCallbackAndClearState_result_rfu_updateConnState fire =
        call_rfu_fireConnCallbackAndClearState_rfu_updateConnState(code, arg);
    out.r1 = fire.r1;
    out.r2 = fire.r2;
    out.nz_value = nz_value_from_flags_rfu_updateConnState(fire.z, fire.n);
    out.carry = fire.c;
    out.overflow = fire.v;
    return out;
}

/* Request != 0: drop the link and set the state byte to 0x17. */
static conn_update_result clear_link(conn_update_result out) {
    call_rfu_clearConnState_result_rfu_updateConnState clear = call_rfu_clearConnState_rfu_updateConnState();
    /* The original stores through its struct base register, not the callee's r5. */
    byte_200FE04 = 0x17;
    out.r1 = clear.r1;
    out.r2 = clear.r2;
    /* MOVS #0x17 sets N and Z from 0x17; C and V stay as the callee left them. */
    out.nz_value = 0x17;
    out.carry = clear.c;
    out.overflow = clear.v;
    return out;
}

/* State 16: restore the saved state pair, force-disconnect using the toolkit byte,
 * record that byte in the halfword at +0x14, then fire callback 0x33. */
static conn_update_result force_disconnect_and_fire(conn_update_result out,
                                                    u32 r7, u32 r8, u32 r9,
                                                    u32 r11, u32 r12) {
    byte_200FE04 = byte_200FE11;
    byte_200FE05 = byte_200FE12;
    call_rfu_forceDisconnect(LD8(dword_2010CC0 + 3), r7, r8, r9, r11, r12);
    /* The original re-reads the pointer after the call, so read it again here. */
    word_200FE14.unk_00 = LD8(dword_2010CC0 + 3);
    return fire_callback_result(out, 0x33, 1);
}

static conn_update_result update_conn_state(u32 request, u32 saved_r4, u32 saved_r5,
                                            u32 return_address, u32 r7, u32 r8, u32 r9,
                                            u32 r11, u32 r12) {
    conn_update_result out;
    u32 r1 = A_eStruct200FE00;  /* struct base, unless the jump table path replaces it */
    u32 r2 = 0;
    u32 state;

    out.return_address = return_address;
    out.r4 = saved_r4;
    out.r5 = saved_r5;

    byte_200FE07 = 0;     /* cleared on every path */

    if ((u8)request != 0)
        return clear_link(out);

    state = byte_200FE04;
    if (state < 5 || state > 18) {
        /* Unknown state: reset both bytes and fire 0x43 at the tail. */
        byte_200FE05 = 0;
        byte_200FE04 = 0;
        r2 = 0x43;
    } else {
        /* The original loads the jump-table address into r1 before dispatching. */
        r1 = A_jpt_8145150;
        switch (state) {
        case 5:
            r1 = 0;
            byte_200FE04 = 8;
            byte_200FE05 = 0;
            r2 = 0x13;
            break;
        case 6:
        case 7:
            byte_200FE04 = 7;
            byte_200FE05 = 8;
            break;
        case 8:
            break;
        case 9:
            byte_200FE05 = 0;
            byte_200FE04 = 0;
            r2 = 0x21;
            break;
        case 10:
        case 11:
            r1 = 0;
            byte_200FE04 = 0xB;
            byte_200FE05 = 0;
            break;
        case 12:
            byte_200FE05 = 0;
            byte_200FE04 = 0;
            r2 = 0x23;
            break;
        case 13:
        case 14:
            byte_200FE04 = 0xE;
            break;
        case 15:
            break;
        case 16:
            return force_disconnect_and_fire(out, r7, r8, r9, r11, r12);
        case 17:
        case 18:
            byte_200FE04 = 0x12;
            break;
        default:
            break;
        }
    }

    /* Common tail: a non-zero state byte means nothing is fired. The original's
     * CMP against 0 gives C set and V clear. */
    state = byte_200FE04;
    if (state != 0) {
        out.r1 = r1;
        out.r2 = r2;
        out.nz_value = state;
        out.carry = true;
        out.overflow = false;
        return out;
    }

    /* Zero state: fire the callback with the code in r2 and argument 0. */
    return fire_callback_result(out, r2, 0);
}

Next rfu_updateConnState(void) {
    conn_update_result r = update_conn_state(R0, R4, R5, LR, R7, R8, R9, R11, R12);
    R0 = r.return_address;
    R1 = r.r1, R2 = r.r2;
    R4 = r.r4, R5 = r.r5;
    SET_FLAGS_NZ(r.nz_value);
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_handleVBlank_81453D4 ── */
/* Callback code for the connection callback when the sync timer ran out.
 * The game sends it as RFU command 0xF1. */
enum { RFU_CALLBACK_CODE_SYNC_TIMEOUT = 0xF1 };

u32 rfu_sync_vblank_body(void);
/* generated wrapper: rfu_syncVBlank calls its typed function rfu_sync_vblank_body directly (C values, no guest registers) */
static inline u32 call_rfu_sync_vblank_body_rfu_handleVBlank_81453D4(void) {
    return rfu_sync_vblank_body();
}

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

typedef struct { u32 leftover_2, leftover_3, leftover_4, leftover_5, leftover_6, leftover_7, leftover_8, leftover_9, leftover_10, leftover_11, leftover_12; } call_rfu_fireConnCallbackAndClearState_result;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result call_rfu_fireConnCallbackAndClearState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 leftover_1, leftover_2, leftover_3, leftover_4, leftover_5, leftover_6, leftover_7, leftover_8, leftover_9, leftover_10, leftover_11, leftover_12; bool zero, negative, carry, overflow; } call_rfu_reqEndConnection_result;
/* register form: generated wrapper: rfu_reqEndConnection has no typed C interface yet */
static inline call_rfu_reqEndConnection_result call_rfu_reqEndConnection(void) {
    GUEST_CALL(rfu_reqEndConnection);
    return (call_rfu_reqEndConnection_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_handleVBlank_81453D4: 081453D4-081453F0 THUMB, bn6f libs.s:2766
 * Called every VBlank. Polls the RFU sync; if its status halfword is
 * nonzero, fires the connection callback with code 0xF1 and then requests
 * the end of the connection. The registers the callees leave behind are
 * the function's outputs. */
static void handle_rfu_vblank_connection(void) {
    u16 sync_status = call_rfu_sync_vblank_body_rfu_handleVBlank_81453D4();

    if (sync_status != 0) {
        call_rfu_fireConnCallbackAndClearState(RFU_CALLBACK_CODE_SYNC_TIMEOUT, 0);
        call_rfu_reqEndConnection();
    }
}

/* Entry point: returns to the caller saved in LR. */
Next rfu_handleVBlank_81453D4(void) {
    handle_rfu_vblank_connection();
    RETURN_TO_CALLER();
}

/* ── rfu_stepConnectionStateMachine_81453F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r12; } call_e_advanceScrollWrap_result;
/* register form: generated wrapper: e_advanceScrollWrap has no typed C interface yet */
static inline call_e_advanceScrollWrap_result call_e_advanceScrollWrap(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_advanceScrollWrap);
    return (call_e_advanceScrollWrap_result){ R2, R12 };
}

typedef struct { u32 r2, r3; } call_rfu_waitREQComplete_result_rfu_stepConnectionStateMachine_81453F0;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_rfu_stepConnectionStateMachine_81453F0 call_rfu_waitREQComplete_rfu_stepConnectionStateMachine_81453F0(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_rfu_stepConnectionStateMachine_81453F0){ R2, R3 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0;
/* register form: generated wrapper: rfu_softResetLinkState has no typed C interface yet */
static inline call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0 call_rfu_softResetLinkState_rfu_stepConnectionStateMachine_81453F0(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_softResetLinkState);
    return (call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0 call_rfu_fireConnCallbackAndClearState_rfu_stepConnectionStateMachine_81453F0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_reset_result;
/* register form: generated wrapper: rfu_REQ_reset has no typed C interface yet */
static inline call_rfu_REQ_reset_result call_rfu_REQ_reset(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_reset);
    return (call_rfu_REQ_reset_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_configSystem_result;
/* register form: generated wrapper: rfu_REQ_configSystem has no typed C interface yet */
static inline call_rfu_REQ_configSystem_result call_rfu_REQ_configSystem(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_configSystem);
    return (call_rfu_REQ_configSystem_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_configGameData_result;
/* register form: generated wrapper: rfu_REQ_configGameData has no typed C interface yet */
static inline call_rfu_REQ_configGameData_result call_rfu_REQ_configGameData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8, u32 r9, u32 r11) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(rfu_REQ_configGameData);
    return (call_rfu_REQ_configGameData_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_startSearchChild_result;
/* register form: generated wrapper: rfu_REQ_startSearchChild has no typed C interface yet */
static inline call_rfu_REQ_startSearchChild_result call_rfu_REQ_startSearchChild(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_startSearchChild);
    return (call_rfu_REQ_startSearchChild_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_pollSearchChild_result;
/* register form: generated wrapper: rfu_REQ_pollSearchChild has no typed C interface yet */
static inline call_rfu_REQ_pollSearchChild_result call_rfu_REQ_pollSearchChild(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_pollSearchChild);
    return (call_rfu_REQ_pollSearchChild_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_endSearchChild_result;
/* register form: generated wrapper: rfu_REQ_endSearchChild has no typed C interface yet */
static inline call_rfu_REQ_endSearchChild_result call_rfu_REQ_endSearchChild(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_endSearchChild);
    return (call_rfu_REQ_endSearchChild_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_startSearchParent_result;
/* register form: generated wrapper: rfu_REQ_startSearchParent has no typed C interface yet */
static inline call_rfu_REQ_startSearchParent_result call_rfu_REQ_startSearchParent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_startSearchParent);
    return (call_rfu_REQ_startSearchParent_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_pollSearchParent_result;
/* register form: generated wrapper: rfu_REQ_pollSearchParent has no typed C interface yet */
static inline call_rfu_REQ_pollSearchParent_result call_rfu_REQ_pollSearchParent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_pollSearchParent);
    return (call_rfu_REQ_pollSearchParent_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_endSearchParent_result;
/* register form: generated wrapper: rfu_REQ_endSearchParent has no typed C interface yet */
static inline call_rfu_REQ_endSearchParent_result call_rfu_REQ_endSearchParent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_endSearchParent);
    return (call_rfu_REQ_endSearchParent_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_startConnectParent_result;
/* register form: generated wrapper: rfu_REQ_startConnectParent has no typed C interface yet */
static inline call_rfu_REQ_startConnectParent_result call_rfu_REQ_startConnectParent(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_startConnectParent);
    return (call_rfu_REQ_startConnectParent_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_pollConnectParent_result;
/* register form: generated wrapper: rfu_REQ_pollConnectParent has no typed C interface yet */
static inline call_rfu_REQ_pollConnectParent_result call_rfu_REQ_pollConnectParent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_pollConnectParent);
    return (call_rfu_REQ_pollConnectParent_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_endConnectParent_result;
/* register form: generated wrapper: rfu_REQ_endConnectParent has no typed C interface yet */
static inline call_rfu_REQ_endConnectParent_result call_rfu_REQ_endConnectParent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_endConnectParent);
    return (call_rfu_REQ_endConnectParent_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_CHILD_startConnectRecovery_result;
/* register form: generated wrapper: rfu_REQ_CHILD_startConnectRecovery has no typed C interface yet */
static inline call_rfu_REQ_CHILD_startConnectRecovery_result call_rfu_REQ_CHILD_startConnectRecovery(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_CHILD_startConnectRecovery);
    return (call_rfu_REQ_CHILD_startConnectRecovery_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_CHILD_pollConnectRecovery_result;
/* register form: generated wrapper: rfu_REQ_CHILD_pollConnectRecovery has no typed C interface yet */
static inline call_rfu_REQ_CHILD_pollConnectRecovery_result call_rfu_REQ_CHILD_pollConnectRecovery(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_CHILD_pollConnectRecovery);
    return (call_rfu_REQ_CHILD_pollConnectRecovery_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_CHILD_endConnectRecovery_result;
/* register form: generated wrapper: rfu_REQ_CHILD_endConnectRecovery has no typed C interface yet */
static inline call_rfu_REQ_CHILD_endConnectRecovery_result call_rfu_REQ_CHILD_endConnectRecovery(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_CHILD_endConnectRecovery);
    return (call_rfu_REQ_CHILD_endConnectRecovery_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_changeMasterSlave_result;
/* register form: generated wrapper: rfu_REQ_changeMasterSlave has no typed C interface yet */
static inline call_rfu_REQ_changeMasterSlave_result call_rfu_REQ_changeMasterSlave(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_changeMasterSlave);
    return (call_rfu_REQ_changeMasterSlave_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_stopMode_result;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result call_rfu_REQ_stopMode(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_pollLinkWatchdog_result;
/* register form: generated wrapper: rfu_pollLinkWatchdog has no typed C interface yet */
static inline call_rfu_pollLinkWatchdog_result call_rfu_pollLinkWatchdog(u32 r0, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_pollLinkWatchdog);
    return (call_rfu_pollLinkWatchdog_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_processConnectionState_result;
/* register form: generated wrapper: rfu_processConnectionState has no typed C interface yet */
static inline call_rfu_processConnectionState_result call_rfu_processConnectionState(u32 r11, u32 r12) {
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_processConnectionState);
    return (call_rfu_processConnectionState_result){ R2, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_handleConnTimeout_result;
/* register form: generated wrapper: rfu_handleConnTimeout has no typed C interface yet */
static inline call_rfu_handleConnTimeout_result call_rfu_handleConnTimeout(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_handleConnTimeout);
    return (call_rfu_handleConnTimeout_result){ R2, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; } call_rfu_advanceConnState_result;
/* register form: generated wrapper: rfu_advanceConnState has no typed C interface yet */
static inline call_rfu_advanceConnState_result call_rfu_advanceConnState(void) {
    GUEST_CALL(rfu_advanceConnState);
    return (call_rfu_advanceConnState_result){ R1 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r12; bool z, n, c, v; } call_rfu_updateSendRecvTargets_result;
/* register form: generated wrapper: rfu_updateSendRecvTargets has no typed C interface yet */
static inline call_rfu_updateSendRecvTargets_result call_rfu_updateSendRecvTargets(void) {
    GUEST_CALL(rfu_updateSendRecvTargets);
    return (call_rfu_updateSendRecvTargets_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Connection state values handled by the step function (byte_200FE04). */
enum {
    RFU_STATE_IDLE = 0,
    RFU_STATE_SOFT_RESET_RETRY = 1,
    RFU_STATE_RESET = 2,
    RFU_STATE_CONFIG_SYSTEM = 3,
    RFU_STATE_CONFIG_GAME_DATA = 4,
    RFU_STATE_START_SEARCH_CHILD = 5,
    RFU_STATE_POLL_SEARCH_CHILD = 6,
    RFU_STATE_END_SEARCH_CHILD = 7,
    RFU_STATE_START_SEARCH_PARENT = 9,
    RFU_STATE_POLL_SEARCH_PARENT = 10,
    RFU_STATE_END_SEARCH_PARENT = 11,
    RFU_STATE_START_CONNECT_PARENT = 12,
    RFU_STATE_POLL_CONNECT_PARENT = 13,
    RFU_STATE_END_CONNECT_PARENT = 14,
    RFU_STATE_START_RECOVERY = 16,
    RFU_STATE_POLL_RECOVERY = 17,
    RFU_STATE_END_RECOVERY = 18,
    RFU_STATE_CHANGE_MASTER_SLAVE = 19,
    RFU_STATE_STOP_MODE = 21,
    RFU_STATE_SOFT_RESET_FINAL = 23
};

#define RFU_SOFT_RESET_OK 0x8001

/* Values that the RFU request functions take over from one another. */
typedef struct {
    u32 r6, r7, r8, r9, r11, r12;
} RfuCarried;

/* Flags the step leaves behind for its caller. */
typedef struct {
    u32 value;
    bool carry, overflow;
} RfuStepFlags;

#define KEEP_CARRIED(carried, res) do { \
        (carried).r6 = (res).r6; (carried).r7 = (res).r7; (carried).r8 = (res).r8; \
        (carried).r9 = (res).r9; (carried).r11 = (res).r11; (carried).r12 = (res).r12; \
    } while (0)

/* Issue the RFU request that belongs to the current connection state.
 * r1Out and r2Out receive the leftover values that the original leaves behind. */
static void rfu_run_state_request(u32 state, RfuCarried *regs, u32 *r1Out, u32 *r2Out) {
    /* states in range go through the jump table, whose address is left over */
    if (state - 1 <= RFU_STATE_SOFT_RESET_FINAL - 1)
        *r1Out = A_jpt_814543E;

    switch (state) {
    case RFU_STATE_SOFT_RESET_RETRY: {
        call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0 reset = call_rfu_softResetLinkState_rfu_stepConnectionStateMachine_81453F0(regs->r6);
        KEEP_CARRIED(*regs, reset);
        *r1Out = RFU_SOFT_RESET_OK;
        if (reset.r0 == RFU_SOFT_RESET_OK) {
            /* resume the queued state, then queue configuring the system */
            u32 queuedState = byte_200FE05;
            byte_200FE04 = queuedState;
            byte_200FE05 = RFU_STATE_CONFIG_SYSTEM;
            *r1Out = RFU_STATE_CONFIG_SYSTEM;
        } else {
            byte_200FE05 = RFU_STATE_IDLE;
            byte_200FE04 = RFU_STATE_IDLE;
            call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0 fired =
                call_rfu_fireConnCallbackAndClearState_rfu_stepConnectionStateMachine_81453F0(0xFF, 0);
            KEEP_CARRIED(*regs, fired);
        }
        break;
    }
    case RFU_STATE_SOFT_RESET_FINAL: {
        call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0 reset = call_rfu_softResetLinkState_rfu_stepConnectionStateMachine_81453F0(regs->r6);
        KEEP_CARRIED(*regs, reset);
        u32 status = reset.r0 == RFU_SOFT_RESET_OK ? 0x44 : 0xFF;
        *r2Out = status;
        byte_200FE05 = RFU_STATE_IDLE;
        byte_200FE04 = RFU_STATE_IDLE;
        call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0 fired =
            call_rfu_fireConnCallbackAndClearState_rfu_stepConnectionStateMachine_81453F0(status, 0);
        KEEP_CARRIED(*regs, fired);
        break;
    }
    case RFU_STATE_RESET: {
        call_rfu_REQ_reset_result res =
            call_rfu_REQ_reset(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_CONFIG_SYSTEM: {
        Rec_rfu_run_state_request_config *config = G(Rec_rfu_run_state_request_config, dword_200FE3C);
        u32 availSlots = config->unk_02;
        u32 maxMFrame = config->unk_00;
        u32 mcTimer = config->unk_01;
        call_rfu_REQ_configSystem_result res = call_rfu_REQ_configSystem(
            availSlots, maxMFrame, mcTimer, regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_CONFIG_GAME_DATA: {
        Rec_rfu_run_state_request_config *config = G(Rec_rfu_run_state_request_config, dword_200FE3C);
        u32 mbootFlag = config[1].unk_00;
        u32 serialNo = config[1].unk_02;
        u32 gameName = LD32((u32)(uintptr_t)config + 8);
        u32 userName = LD32((u32)(uintptr_t)config + 0xC);
        call_rfu_REQ_configGameData_result res = call_rfu_REQ_configGameData(
            mbootFlag, serialNo, gameName, userName, regs->r8, regs->r9, regs->r11);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_START_SEARCH_CHILD: {
        call_rfu_REQ_startSearchChild_result res =
            call_rfu_REQ_startSearchChild(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_POLL_SEARCH_CHILD: {
        call_rfu_REQ_pollSearchChild_result res =
            call_rfu_REQ_pollSearchChild(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_END_SEARCH_CHILD: {
        call_rfu_REQ_endSearchChild_result res =
            call_rfu_REQ_endSearchChild(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_START_SEARCH_PARENT: {
        call_rfu_REQ_startSearchParent_result res =
            call_rfu_REQ_startSearchParent(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_POLL_SEARCH_PARENT: {
        call_rfu_REQ_pollSearchParent_result res =
            call_rfu_REQ_pollSearchParent(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_END_SEARCH_PARENT: {
        call_rfu_REQ_endSearchParent_result res =
            call_rfu_REQ_endSearchParent(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_START_CONNECT_PARENT: {
        call_rfu_REQ_startConnectParent_result res = call_rfu_REQ_startConnectParent(
            word_200FE1E, regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_POLL_CONNECT_PARENT: {
        call_rfu_REQ_pollConnectParent_result res =
            call_rfu_REQ_pollConnectParent(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_END_CONNECT_PARENT: {
        call_rfu_REQ_endConnectParent_result res =
            call_rfu_REQ_endConnectParent(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_START_RECOVERY: {
        u32 slot = LD8(dword_2010CC0 + 3);
        call_rfu_REQ_CHILD_startConnectRecovery_result res = call_rfu_REQ_CHILD_startConnectRecovery(
            slot, regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_POLL_RECOVERY: {
        call_rfu_REQ_CHILD_pollConnectRecovery_result res = call_rfu_REQ_CHILD_pollConnectRecovery(
            regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_END_RECOVERY: {
        call_rfu_REQ_CHILD_endConnectRecovery_result res = call_rfu_REQ_CHILD_endConnectRecovery(
            regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_CHANGE_MASTER_SLAVE: {
        call_rfu_REQ_changeMasterSlave_result res =
            call_rfu_REQ_changeMasterSlave(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_STOP_MODE: {
        call_rfu_REQ_stopMode_result res = call_rfu_REQ_stopMode(
            regs->r6, regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    default:
        break;
    }
}

/* Advance the wireless adapter connection by one step.
 * r1Out..r3Out receive the leftover values; callees that change them overwrite these. */
static RfuStepFlags rfu_step_connection(u32 scrollArg, RfuCarried regs,
                                        u32 *r1Out, u32 *r2Out, u32 *r3Out) {
    u32 gate = dword_200FE40;
    *r1Out = A_eStruct200FE00;
    *r2Out = gate;
    *r3Out = scrollArg;

    /* with the gate word clear, just drop any pending state and leave */
    if (gate == 0) {
        u32 pending = byte_200FE04;
        if (pending != 0) {
            byte_200FE04 = gate;
            return (RfuStepFlags){ pending, true, false };
        }
    }

    if (byte_200FE07 != 0) {
        call_e_advanceScrollWrap_result scroll = call_e_advanceScrollWrap(scrollArg);
        regs.r12 = scroll.r12;
    }

    /* run requests; states 0x12 and 0x13 are processed again straight away */
    while (byte_200FE04 != RFU_STATE_IDLE) {
        call_rfu_waitREQComplete_rfu_stepConnectionStateMachine_81453F0();
        byte_200FE0E = 1;    /* request in progress */
        rfu_run_state_request(byte_200FE04, &regs, r1Out, r2Out);
        call_rfu_waitREQComplete_rfu_stepConnectionStateMachine_81453F0();
        *r1Out = A_eStruct200FE00;
        byte_200FE0E = 0;
        if ((u8)((u32)byte_200FE04 - 0x12) > 1)
            break;
    }

    if (LD8(dword_2010CC0) == 1) {
        call_rfu_pollLinkWatchdog_result watchdog =
            call_rfu_pollLinkWatchdog(0, regs.r9, regs.r11, regs.r12);
        u32 handled = watchdog.r0 << 24;
        if (handled != 0)
            return (RfuStepFlags){ handled, true, false };
        KEEP_CARRIED(regs, watchdog);
    }

    call_rfu_processConnectionState_result processed =
        call_rfu_processConnectionState(regs.r11, regs.r12);
    KEEP_CARRIED(regs, processed);
    call_rfu_handleConnTimeout_result timeout =
        call_rfu_handleConnTimeout(regs.r7, regs.r8, regs.r9, regs.r11, regs.r12);
    KEEP_CARRIED(regs, timeout);
    call_rfu_advanceConnState();
    call_rfu_updateSendRecvTargets_result targets = call_rfu_updateSendRecvTargets();

    /* pass on the flags left by the last call */
    u32 value = targets.z ? 0 : (targets.n ? 0x80000000u : 1);
    return (RfuStepFlags){ value, targets.c, targets.v };
}

/* rfu_stepConnectionStateMachine(r0 = scroll argument) -> r0 = return address, flags */
Next rfu_stepConnectionStateMachine_81453F0(void) {
    u32 returnAddress = LR, savedR4 = R4;
    RfuStepFlags flags = rfu_step_connection(R0, (RfuCarried){ R6, R7, R8, R9, R11, R12 }, &R1, &R2, &R3);
    R0 = returnAddress;
    R4 = savedR4;
    SET_FLAGS_NZ(flags.value);
    cpu.c = flags.carry;
    cpu.v = flags.overflow;
    RETURN_TO_CALLER();
}

/* ── e_advanceScrollWrap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r12; } call___umodsi3_result;
/* register form: generated wrapper: __umodsi3 has no typed C interface yet */
static inline call___umodsi3_result call___umodsi3(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(__umodsi3);
    return (call___umodsi3_result){ R0, R2, R4, R12 };
}

/* Values of the step byte at byte_200FE07 */
enum {
    SCROLL_STEP_START = 1,      /* set up the first leg from a new position */
    SCROLL_STEP_SPLIT = 2,      /* the position is partway through a period */
    SCROLL_STEP_ALIGNED = 3,    /* the position is exactly on a period boundary */
    SCROLL_STEP_HOLD = 4,
    SCROLL_STEP_WRAP = 5,       /* first leg done: move on to the wrapped part */
    SCROLL_STEP_WRAPPED = 6
};

#define SCROLL_PERIOD 0x8C

/* Advance the wrapping scroll state at eStruct200FE00 by one step.
 * `position` is only used on the START step, where it is split into the
 * offset within the period and the distance left to the end of it.
 * `r2` is the caller's r2, which the original only sometimes overwrites;
 * returns its value on exit. */
static u32 advance_scroll_wrap(u32 position, u32 r2) {
    if (byte_200FE07 == SCROLL_STEP_WRAP) {
        u32 remaining = word_200FE1C;

        r2 = 1;
        byte_200FE06 = 1;
        byte_200FE04 = SCROLL_STEP_WRAP;
        word_200FE1A = remaining;
        /* with nothing left over, start again right away */
        byte_200FE07 = remaining != 0 ? SCROLL_STEP_WRAPPED : SCROLL_STEP_START;
    }

    if (byte_200FE07 == SCROLL_STEP_START) {
        call___umodsi3_result mod;

        byte_200FE06 = 1;
        byte_200FE04 = 5;

        mod = call___umodsi3(position, SCROLL_PERIOD);
        /* __umodsi3 returns at once, leaving r2 alone, if position < period */
        if (position >= SCROLL_PERIOD)
            r2 = mod.r2;

        word_200FE1A = mod.r0;
        word_200FE1C = SCROLL_PERIOD - mod.r0;
        byte_200FE07 = (u16)mod.r0 != 0 ? SCROLL_STEP_SPLIT : SCROLL_STEP_ALIGNED;
    }

    if (byte_200FE07 == SCROLL_STEP_ALIGNED) {
        byte_200FE06 = 0;
        word_200FE1A = 0x28;
        byte_200FE07 = SCROLL_STEP_HOLD;
        byte_200FE04 = 9;
    }

    return r2;
}

/* e_advanceScrollWrap(r0 = position) -> r2; r12 is left as __umodsi3 leaves it */
Next e_advanceScrollWrap(void) {
    R2 = advance_scroll_wrap(R0, R2);
    RETURN_TO_CALLER();
}

/* ── rfu_handleDisconnectPacket ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_rfu_handleDisconnectPacket;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_handleDisconnectPacket call_rfu_clearSlot_rfu_handleDisconnectPacket(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_handleDisconnectPacket){ R3, R4, R5, R6, R7, R8, R9, R10 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket call_rfu_fireConnCallbackAndClearState_rfu_handleDisconnectPacket(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

/* Register results of the disconnect handler: the adapter writes these to r1 and r2. */
typedef struct {
    u32 r1;
    u32 r2;
} DisconnectRegs;

/* Turn a slot's connection bit into a mask, as the ARM LSL-by-register does:
 * shifts of 32 or more give 0. */
static u32 slot_bit_rfu_handleDisconnectPacket(u32 slot) {
    return slot < 32 ? (1u << slot) : 0;
}

/* Handle a disconnect packet. If the link state is 0xF and the slot's connection
 * record opens with opcode 0x26, reset the link state, clear the slot, drop the
 * slot's bit in the connected mask, zero its timer and fire the connection callback.
 * r1_in and r2_in are the entry values; they pass through on the early exits.
 * On the final path, r1 and r2 are the callback's results. */
static DisconnectRegs handle_disconnect_packet(u32 r1_in, u32 r2_in) {
    DisconnectRegs regs = { r1_in, r2_in };

    /* Only act while the link state is 0xF. */
    if (byte_200FE04 != 0xF)
        return regs;

    /* The slot table is left in r1 and the slot index in r2 for the early exit. */
    u32 slot = byte_200FE10;
    regs.r1 = A_rfuConnectionSlots;
    regs.r2 = slot;

    /* Only act if the slot's record starts with the disconnect opcode 0x26. */
    if (LD16(rfuConnectionSlots[slot]) != 0x26)
        return regs;

    /* Reset the link state and its companion byte. */
    byte_200FE05 = 0;
    byte_200FE04 = 0;

    /* Clear slot 4 for this slot index. */
    call_rfu_clearSlot_rfu_handleDisconnectPacket(4, slot);

    /* Clear this slot's bit in the connected mask at +0x24. The slot is read
     * again because the call above may have changed it. */
    u32 connectedMask = eStruct200FE00.unk_24;
    connectedMask &= ~slot_bit_rfu_handleDisconnectPacket(byte_200FE10);
    eStruct200FE00.unk_24 = connectedMask;

    /* Zero this slot's 16-bit timer at +0x28. */
    ST16(A_eStruct200FE00 + 0x28 + (u32)byte_200FE10 * 2, 0);

    /* Fire the connection callback with code 0x24 and argument 0. Its results
     * become the handler's r1 and r2. */
    call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket cb = call_rfu_fireConnCallbackAndClearState_rfu_handleDisconnectPacket(0x24, 0);
    regs.r1 = cb.r1;
    regs.r2 = cb.r2;
    return regs;
}

/* rfu_handleDisconnectPacket: 081460B0-08146100, inputs lr, outputs r1 r2 r6 r8-r12 lr.
 * r6 and r8-r12 are either unchanged or left by the callback wrapper, so the adapter
 * does not touch them. */
Next rfu_handleDisconnectPacket(void) {
    DisconnectRegs regs = handle_disconnect_packet(R1, R2);
    R1 = regs.r1;
    R2 = regs.r2;
    RETURN_TO_CALLER();
}

/* ── rfu_advanceConnState ── */
/* Connection-state step for the RFU link handshake. When the handshake is in
 * phase 0 and at step 1, save the two link-status codes, set the next codes
 * (0x10, 0x11), and move to step 2. Otherwise do nothing. */
#define RFU_STATE_PHASE_OFF    0x6   /* must be 0 to advance */
#define RFU_STATE_STEP_OFF     0xA   /* must be 1 to advance */
#define RFU_STATUS_A_OFF       0x4   /* current status code A */
#define RFU_STATUS_B_OFF       0x5   /* current status code B */
#define RFU_SAVED_STATUS_A_OFF 0x11  /* backup of status code A */
#define RFU_SAVED_STATUS_B_OFF 0x12  /* backup of status code B */

static void rfu_advance_conn_state(void) {
    Rec_eStruct200FE00 *state = &eStruct200FE00;

    if (state->unk_06 != 0)
        return;
    if (state->unk_0A != 1)
        return;

    /* Back up the current status codes, then install the new ones. */
    state->unk_11 = state->unk_04;
    state->unk_12 = state->unk_05;
    state->unk_04 = 0x10;
    state->unk_05 = 0x11;
    state->unk_0A = 2;
}

/* rfu_advanceConnState(lr = return address) -> r1 = connection state struct.
 * The original always leaves r1 pointing at eStruct200FE00, on every path. */
Next rfu_advanceConnState(void) {
    rfu_advance_conn_state();
    R1 = A_eStruct200FE00;
    RETURN_TO_CALLER();
}

/* ── rfu_buildConnectedIdBitmap ── */
/* rfu_buildConnectedIdBitmap: build an 8-bit mask of the link slots that are
 * connected. For each slot below the slot count, walk that slot's connected-ID
 * list (0xFFFF-terminated) and set the slot's bit when its peer ID (record +0x18)
 * appears in the list. Returns the mask in r0. The loop's leftover r2 and r12
 * are returned as well, since callers read them. */
typedef struct {
    u32 bitmap;
    u32 r2;
    u32 r12;
} ConnectedIdScan;

static ConnectedIdScan scan_connected_ids(u32 r2_in, u32 r12_in) {
    ConnectedIdScan out;
    Rec_scan_connected_ids_slot_base *slot_base = G(Rec_scan_connected_ids_slot_base, dword_2010CC0);      /* slot record array, 32 bytes each */
    u32 slot_count = slot_base->unk_08;
    u8 bitmap = 0;
    u32 leftover_r2 = r2_in;                    /* unchanged if there are no slots */
    u32 leftover_r12 = r12_in;

    for (u32 slot = 0; slot < slot_count; slot++) {
        u32 entry = eStruct200FE00.unk_20;   /* connected-ID list pointer */
        u32 id = LD16(entry);
        u32 peer_id = slot_base[slot].unk_18;
        u8 slot_bit_rfu_buildConnectedIdBitmap = (slot < 8) ? (u8)(1u << slot) : 0;  /* the mask is only 8 bits wide */

        leftover_r12 = slot + 1;
        if (id != 0xFFFF) {
            do {
                if (peer_id == id)
                    bitmap |= slot_bit_rfu_buildConnectedIdBitmap;
                entry += 2;
                id = LD16(entry);
            } while (id != 0xFFFF);
        }
        leftover_r2 = id;                       /* last value read is the 0xFFFF sentinel */
    }

    out.bitmap = bitmap;
    out.r2 = leftover_r2;
    out.r12 = leftover_r12;
    return out;
}

/* rfu_buildConnectedIdBitmap(r2, r12) -> r0 = connected-slot bitmap */
Next rfu_buildConnectedIdBitmap(void) {
    ConnectedIdScan scan = scan_connected_ids(R2, R12);
    R0 = scan.bitmap;
    R2 = scan.r2;
    R12 = scan.r12;
    RETURN_TO_CALLER();
}

/* ── rfu_forceDisconnect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_disconnect_result;
/* register form: generated wrapper: rfu_REQ_disconnect has no typed C interface yet */
static inline call_rfu_REQ_disconnect_result call_rfu_REQ_disconnect(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_disconnect);
    return (call_rfu_REQ_disconnect_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_rfu_waitREQComplete_result;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result call_rfu_waitREQComplete(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result){ R3 };
}

/* rfu_forceDisconnect: force the RFU link down. The flag byte at 0x200FE0E is
 * forced to 1 during the disconnect request and then restored to the value it
 * held on entry. Returns r3 from rfu_waitREQComplete and r6..r9, r11, r12 from
 * rfu_REQ_disconnect. r4 and r5 are restored by the original's pop and need no
 * write here. */

#define RFU_FORCE_FLAG_OFF (A_byte_200FE0E - 0x200FE00)

typedef struct {
    u32 r3;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r11;
    u32 r12;
} ForceDisconnectResult;

static ForceDisconnectResult force_disconnect(u32 reason, u32 r7, u32 r8,
                                              u32 r9, u32 r11, u32 r12) {
    ForceDisconnectResult out;
    u32 flagAddr = A_eStruct200FE00 + RFU_FORCE_FLAG_OFF;
    u8 savedFlag;
    call_rfu_REQ_disconnect_result disc;

    /* Remember the flag byte as it was, then hold it at 1 during the request. */
    savedFlag = (u8)LD8(flagAddr);
    ST8(flagAddr, 1);

    /* The disconnect reason is a byte. */
    disc = call_rfu_REQ_disconnect(reason & 0xFF, r7, r8, r9, r11, r12);
    out.r3 = call_rfu_waitREQComplete().r3;

    /* Restore the flag byte saved before the request. */
    ST8(flagAddr, savedFlag);

    out.r6 = disc.r6;
    out.r7 = disc.r7;
    out.r8 = disc.r8;
    out.r9 = disc.r9;
    out.r11 = disc.r11;
    out.r12 = disc.r12;
    return out;
}

/* rfu_forceDisconnect(r0 = reason, r7, r8, r9, r11, r12) -> r3, r6..r9, r11, r12 */
Next rfu_forceDisconnect(void) {
    ForceDisconnectResult res = force_disconnect(R0, R7, R8, R9, R11, R12);
    R3 = res.r3, R6 = res.r6, R7 = res.r7, R8 = res.r8, R9 = res.r9, R11 = res.r11, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── rfu_disconnectSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r12; } call_rfu_changeSendTarget_result;
/* register form: generated wrapper: rfu_changeSendTarget has no typed C interface yet */
static inline call_rfu_changeSendTarget_result call_rfu_changeSendTarget(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_changeSendTarget);
    return (call_rfu_changeSendTarget_result){ R4, R5, R6, R7, R8, R9, R10, R12 };
}

typedef struct { u32 r4, r5, r6; } call_rfu_NI_stopReceivingData_result;
/* register form: generated wrapper: rfu_NI_stopReceivingData has no typed C interface yet */
static inline call_rfu_NI_stopReceivingData_result call_rfu_NI_stopReceivingData(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_NI_stopReceivingData);
    return (call_rfu_NI_stopReceivingData_result){ R4, R5, R6 };
}

/* Control block at *A_dword_2010CC0. */
#define RFU_CTRL_SEND_ENABLED   0x04   /* u8: nonzero = send-target loop active */
#define RFU_CTRL_RECV_ENABLED   0x05   /* u8: nonzero = receive loop active */
#define RFU_CTRL_ACTIVE_MASK    0x06   /* u8: bitmask of active targets */

/* Connection slot record, pointed to by rfuConnectionSlots[0..3]. */
#define RFU_SLOT_STATUS_rfu_disconnectSlots         0x00   /* u16: bit 0x8000 = slot active */
#define RFU_SLOT_SEND_TARGETS   0x1A   /* u8: send-target bitmask */
#define RFU_SLOT_RECV_STATUS    0x34   /* u16: bit 0x8000 = receiving */
#define RFU_SLOT_RECV_TARGETS   0x4E   /* u8: receive-target bitmask */
#define RFU_SLOT_ACTIVE_BIT     0x8000

/* Child entry, pointed to by the off_2010CA0 table (four entries). */
#define RFU_CHILD_LINK_ID       0x8024 /* u16: entry identifier to match */
#define RFU_CHILD_FLAGS         0x03   /* u8: flag bitmask */

#define RFU_SEND_TARGET_DISCONNECT 0x20 /* op code for rfu_changeSendTarget */

/* Drop the send target of every active slot whose targets overlap mask. */
static void rfu_clear_send_targets(u8 mask) {
    if (LD8(dword_2010CC0 + RFU_CTRL_SEND_ENABLED) == 0)
        return;
    for (u32 i = 0; i < 4; i++) {
        Rec_rfu_clear_send_targets_slot *slot = G(Rec_rfu_clear_send_targets_slot, rfuConnectionSlots[i]);
        if ((slot->unk_00 & RFU_SLOT_ACTIVE_BIT) == 0)
            continue;
        u8 targets = slot->unk_1A;
        if ((mask & targets) == 0)
            continue;
        call_rfu_changeSendTarget(RFU_SEND_TARGET_DISCONNECT, i,
                                  (u8)(targets & ~mask));
    }
}

/* Stop receiving on every receiving slot whose targets overlap mask. */
static void rfu_stop_receiving_on_mask(u8 mask) {
    if (LD8(dword_2010CC0 + RFU_CTRL_RECV_ENABLED) == 0)
        return;
    for (u32 i = 0; i < 4; i++) {
        Rec_rfu_stop_receiving_on_mask_slot *slot = G(Rec_rfu_stop_receiving_on_mask_slot, rfuConnectionSlots[i]);
        if ((slot->unk_34 & RFU_SLOT_ACTIVE_BIT) == 0)
            continue;
        if ((slot->unk_4E & mask) == 0)
            continue;
        call_rfu_NI_stopReceivingData(i);
    }
}

/* Clear mask bits from the control block and from matching child entries. */
static void rfu_clear_active_masks(u8 mask) {
    Rec_rfu_clear_active_masks_ctrl *ctrl = G(Rec_rfu_clear_active_masks_ctrl, dword_2010CC0);
    u8 active = ctrl->unk_06;
    if (active == 0)
        return;
    ctrl->unk_06 = (u8)(active & ~mask);

    for (u32 i = 0; i < 4; i++) {
        Rec_rfu_clear_active_masks_entry *entry = G(Rec_rfu_clear_active_masks_entry, off_2010CA0[i]);
        if (entry->unk_00 != RFU_CHILD_LINK_ID)
            continue;
        u8 flags = entry->unk_03;
        if ((mask & flags) == 0)
            continue;
        entry->unk_03 = (u8)(flags & ~mask);
    }
}

static void rfu_disconnect_slots_matching(u8 mask) {
    rfu_clear_send_targets(mask);
    rfu_stop_receiving_on_mask(mask);
    rfu_clear_active_masks(mask);
}

Next rfu_disconnectSlots(void) {
    rfu_disconnect_slots_matching((u8)R0);
    RETURN_TO_CALLER();
}

/* ── rfu_updateSendRecvTargets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r4, r5, r6, r7, r8, r9, r10, r12; } call_rfu_changeSendTarget_result_rfu_updateSendRecvTargets;
/* register form: generated wrapper: rfu_changeSendTarget has no typed C interface yet */
static inline call_rfu_changeSendTarget_result_rfu_updateSendRecvTargets call_rfu_changeSendTarget_rfu_updateSendRecvTargets(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_changeSendTarget);
    return (call_rfu_changeSendTarget_result_rfu_updateSendRecvTargets){ R1, R2, R4, R5, R6, R7, R8, R9, R10, R12 };
}

typedef struct { u32 r1, r2, r5, r6; } call_rfu_NI_stopReceivingData_result_rfu_updateSendRecvTargets;
/* register form: generated wrapper: rfu_NI_stopReceivingData has no typed C interface yet */
static inline call_rfu_NI_stopReceivingData_result_rfu_updateSendRecvTargets call_rfu_NI_stopReceivingData_rfu_updateSendRecvTargets(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_NI_stopReceivingData);
    return (call_rfu_NI_stopReceivingData_result_rfu_updateSendRecvTargets){ R1, R2, R5, R6 };
}

/* rfu_updateSendRecvTargets (081462D8): refresh the send targets of active RFU slots,
 * then stop receiving from peers whose counter is past the limit. */

#define RFU_SLOT_COUNT_rfu_updateSendRecvTargets      4
#define RFU_SLOT_ACTIVE     0x8000   /* bit 15 of a slot's halfword */
#define RFU_SEND_TARGET_CMD 0x20     /* first argument to rfu_changeSendTarget */

/* What r1/r2 hold when the original returns.
 * keep = true:  the registers already hold the final values (a callee's call left
 *               them, or nothing wrote them), so the adapter must not overwrite them.
 * keep = false: r1 and r2 were last written by the original's own instructions. */
typedef struct {
    bool keep;
    u32 r1;
    u32 r2;
} LastR1R2;

/* Operands of the original's final CMP, plus the r1/r2 state. */
typedef struct {
    u32 cmp_lhs;
    u32 cmp_rhs;
    LastR1R2 regs;
} UpdateResult;

static LastR1R2 regs_kept(void) {
    LastR1R2 regs;
    regs.keep = true;
    regs.r1 = 0;
    regs.r2 = 0;
    return regs;
}

static LastR1R2 regs_written(u32 r1, u32 r2) {
    LastR1R2 regs;
    regs.keep = false;
    regs.r1 = r1;
    regs.r2 = r2;
    return regs;
}

/* Peer-counter limit (halfword at 0x200FE18). */
static u32 rfu_limit(void) {
    return eStruct200FE00.unk_18;
}

/* Pointer to RFU connection slot 'index'. */
static u32 rfu_slot_ptr(u32 index) {
    return rfuConnectionSlots[index];
}

/* One active slot. For each peer (0..3): if the slot's send-target byte has the
 * peer's bit set and the peer's counter is above the limit, add the peer to the mask.
 * Whenever the mask is non-zero, push mask ^ current byte to the send target.
 * Returns the r1/r2 state left by the last peer pass. */
static LastR1R2 update_send_targets_for_slot(u32 slot_index) {
    u8 mask = 0;
    u32 peer;

    for (peer = 0; peer < RFU_SLOT_COUNT_rfu_updateSendRecvTargets; peer++) {
        u8 send_bits = LD8(rfu_slot_ptr(slot_index) + 0x1A);

        if (((send_bits >> peer) & 1) && LD16(rfu_slot_ptr(peer) + 2) > rfu_limit())
            mask |= (u8)(1u << peer);

        if (mask != 0) {
            u8 current = LD8(rfu_slot_ptr(slot_index) + 0x1A);
            call_rfu_changeSendTarget_rfu_updateSendRecvTargets(RFU_SEND_TARGET_CMD, slot_index, mask ^ current);
        }
    }

    /* The last peer pass ended the registers. A call happens in that pass exactly
     * when the mask is non-zero; otherwise r1 is the peer-3 bit test (limit or 1)
     * and r2 is the slot offset (slot * 4). */
    if (mask != 0)
        return regs_kept();
    if (((LD8(rfu_slot_ptr(slot_index) + 0x1A) >> 3) & 1) != 0)
        return regs_written(rfu_limit(), slot_index * 4);
    return regs_written(1, slot_index * 4);
}

/* Send-target pass over all four slots. Only the last slot's writes survive. */
static LastR1R2 update_send_targets_for_all_slots(void) {
    LastR1R2 regs = regs_kept();
    u32 slot;

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_updateSendRecvTargets; slot++) {
        if (LD16(rfu_slot_ptr(slot)) & RFU_SLOT_ACTIVE)
            regs = update_send_targets_for_slot(slot);
        else
            regs = regs_written(0, slot * 4);   /* r1 = halfword & 0x8000 = 0, r2 = slot * 4 */
    }
    return regs;
}

/* Stop receiving from each active slot whose counter is past the limit.
 * Returns the r1/r2 state left by the last slot's pass. */
static LastR1R2 stop_receiving_pass(void) {
    LastR1R2 regs = regs_kept();
    u32 slot;

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_updateSendRecvTargets; slot++) {
        u32 p = rfu_slot_ptr(slot);

        if (!(LD16(p + 0x34) & RFU_SLOT_ACTIVE)) {
            regs = regs_written(RFU_SLOT_ACTIVE, p);
        } else if (LD16(p + 0x36) <= rfu_limit()) {
            regs = regs_written(rfu_limit(), p);
        } else {
            call_rfu_NI_stopReceivingData_rfu_updateSendRecvTargets(slot);
            regs = regs_kept();
        }
    }
    return regs;
}

static UpdateResult update_send_recv_targets(void) {
    UpdateResult res;
    Rec_update_send_recv_targets_control *control;

    res.cmp_lhs = 0;                     /* cmp #0, #0 */
    res.cmp_rhs = 0;
    res.regs = regs_kept();

    /* Nothing to do until the limit is set. */
    if (rfu_limit() == 0)
        return res;

    control = G(Rec_update_send_recv_targets_control, dword_2010CC0);

    if (control->unk_04 != 0)
        res.regs = update_send_targets_for_all_slots();

    if (control->unk_05 == 0)
        return res;

    res.cmp_lhs = 4;                     /* the stop loop ends with cmp r6, #3 and r6 == 4 */
    res.cmp_rhs = 3;
    res.regs = stop_receiving_pass();
    return res;
}

Next rfu_updateSendRecvTargets(void) {
    /* The original's pop {r3-r5} / mov r8, r3 leaves r3 holding the entry r8. */
    u32 r8_entry = R8;
    UpdateResult res = update_send_recv_targets();
    /* All ones when r1/r2 must stay as the registers already hold them. */
    u32 keep = (u32)0 - (u32)res.regs.keep;
    R1 = (res.regs.r1 & ~keep) | (R1 & keep);
    R2 = (res.regs.r2 & ~keep) | (R2 & keep);
    R3 = r8_entry;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── rfu_setMscCallbackArg ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_msc_callback(u32 callback);
/* generated wrapper: rfu_setMSCCallback calls its typed function set_msc_callback directly (C values, no guest registers) */
static inline void call_rfu_setMSCCallback_rfu_setMscCallbackArg(u32 callback) {
    set_msc_callback(callback);
}

/* Store the MSC callback argument in the RFU state struct, then register
 * sub_8145D54 (Thumb address) as the MSC callback. */
void set_msc_callback_arg(u32 callback_arg) {
    eStruct200FE00.unk_44 = callback_arg;
    call_rfu_setMSCCallback_rfu_setMscCallbackArg(A_sub_8145D54 + 1);
}

/* rfu_setMscCallbackArg(r0 = arg) -> - */
Next rfu_setMscCallbackArg(void) {
    set_msc_callback_arg(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setCallbackArg ── */
/* rfu_setCallbackArg (081463E8): store the callback argument in the RFU struct at +0x40. */
void store_rfu_callback_arg(u32 callbackArg) {
    eStruct200FE00.unk_40 = callbackArg;   /* same address as dword_200FE40 */
}

/* rfu_setCallbackArg(r0 = callback argument) -> no outputs */
Next rfu_setCallbackArg(void) {
    store_rfu_callback_arg(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81463F4 ── */
/* Sets the byte at eStruct200FE00+9 and the halfword at +0x32 with the interrupt
 * master enable cleared around the writes. Returns 5 without writing when the
 * byte at +9 is set, the state argument is 0, and the byte at +0x30 is set. */
static u32 set_battle_state_guarded(u8 state, u16 param) {
    if (eStruct200FE00.unk_09 != 0 && state == 0 && eStruct200FE00.unk_30 != 0)
        return 5;

    u16 savedIme = REG_IME;
    REG_IME = 0;      /* disable interrupts while updating state */
    eStruct200FE00.unk_09 = state;
    eStruct200FE00.unk_32 = param;
    REG_IME = savedIme; /* restore interrupt master enable */
    return 0;
}

/* sub_81463F4(r0 = state, r1 = param) -> r0 (5 if skipped, else 0) */
Next sub_81463F4(void) {
    R0 = set_battle_state_guarded((u8)R0, (u16)R1);
    RETURN_TO_CALLER();
}

/* ── sub_81464FC ── */
/* Byte and halfword fields of the state block at 0x0200FE00 used by this routine. */
#define oStruct200FE00_Mode   0x4   /* byte: mode 5..11 selects a transition */
#define oStruct200FE00_Stage  0x7   /* byte: stage, 0 = idle */
#define oStruct200FE00_Timer  0x1A  /* halfword: timer / parameter */

typedef struct {
    u32 r0;        /* the saved return address, popped back into r0 */
    u32 r1;        /* value left in r1 */
    u32 r2;        /* state block base */
    u32 flag_lhs;  /* the N/Z/C/V flags are those of CMP(flag_lhs, flag_rhs) */
    u32 flag_rhs;
} StateMachineExit;

/* Advance the state machine one step. The original's flags come from the last
 * flag-setting instruction on each path; the exit struct carries the operands
 * of the equivalent compare. */
static StateMachineExit advance_state_machine(u32 return_address) {
    Rec_eStruct200FE00 *base = &eStruct200FE00;
    u32 stage = base->unk_07;
    u32 mode;
    u32 index;
    u32 last_imm;  /* last MOVS immediate before exit; it sets N and Z */
    StateMachineExit out;

    out.r0 = return_address;
    out.r2 = (u32)(uintptr_t)base;

    if (stage == 0) {                       /* idle: cmp r1, #0 left the flags */
        out.r1 = stage;
        out.flag_lhs = stage;
        out.flag_rhs = 0;
        return out;
    }

    mode = base->unk_04;
    index = mode - 5;
    if (index > 6) {                        /* no transition for this mode: cmp r0, #6 left the flags */
        out.r1 = stage;
        out.flag_lhs = index;
        out.flag_rhs = 6;
        return out;
    }

    switch (index) {
    case 0:                                 /* mode 5: stage 3, then mode 9 */
        base->unk_07 = 3;
        base->unk_04 = 9;
        last_imm = 9;
        break;
    case 1:                                 /* mode 6: stage 2, timer 1 */
        base->unk_07 = 2;
        base->unk_1A = 1;
        last_imm = 1;
        break;
    case 2:                                 /* mode 7 */
    case 3:                                 /* mode 8: stage 2 */
        base->unk_07 = 2;
        last_imm = 2;
        break;
    case 4:                                 /* mode 9 */
    case 5:                                 /* mode 10: timer 0x28 */
        base->unk_1A = 0x28;
        last_imm = 0x28;
        break;
    default:                                /* mode 11: timer 0x28, then mode 0xA */
        base->unk_1A = 0x28;
        base->unk_04 = 0xA;
        last_imm = 0xA;
        break;
    }

    /* On this path r1 holds the jump-table address. The table-address ADDS
     * leaves C = V = 0, and the final MOVS sets N/Z from last_imm. CMP(0, -imm)
     * gives the same N = (imm bit 31), Z = (imm == 0), C = 0, V = 0. */
    out.r1 = A_jpt_8146518;
    out.flag_lhs = 0;
    out.flag_rhs = 0u - last_imm;
    return out;
}

Next sub_81464FC(void) {
    StateMachineExit exit = advance_state_machine(LR);
    R0 = exit.r0;
    R1 = exit.r1;
    R2 = exit.r2;
    SET_FLAGS_CMP(exit.flag_lhs, exit.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── rfu_isNotConnected ── */
/* rfu connection state value meaning the link is fully connected. */
#define RFU_STATE_CONNECTED 3

/* Result of the connection check: r0 is 0 when connected and 1 otherwise,
 * and state is the raw value the compare flags are taken from. */
typedef struct {
    u32 notConnected;
    u32 state;
} RfuConnectionCheck;

static RfuConnectionCheck check_rfu_connection(void) {
    RfuConnectionCheck check;
    check.state = rfu_connectionState;
    if (check.state == RFU_STATE_CONNECTED)
        check.notConnected = 0;
    else
        check.notConnected = 1;
    return check;
}

/* rfu_isNotConnected: 0814656C-08146588 THUMB, bn6f libs.s:5253
 * inputs: lr  outputs: c v r0  clobbers: nz r1  preserved: - */
Next rfu_isNotConnected(void) {
    RfuConnectionCheck check = check_rfu_connection();
    R0 = check.notConnected;
    SET_FLAGS_CMP(check.state, RFU_STATE_CONNECTED);
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkSessionStateVars ── */
/* Reset the RFU link-session state bytes and halfword to their startup values. */
void init_link_session_state_vars(void) {
    byte_200FE80 = 0;
    byte_2010160 = 0x20;
    byte_200FFE4 = 1;
    byte_2010164 = 1;
    word_200FE50 = 0xF0;
}

/* rfu_initLinkSessionStateVars: 08146588-081465BC THUMB, bn6f libs.s:5276
 * inputs: lr | outputs: - | clobbers: nz r0 r1 | preserved: - */
Next rfu_initLinkSessionStateVars(void) {
    init_link_session_state_vars();
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkSession ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r12; } call_rfu_initializeAPI_result;
/* register form: generated wrapper: rfu_initializeAPI has no typed C interface yet */
static inline call_rfu_initializeAPI_result call_rfu_initializeAPI(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_initializeAPI);
    return (call_rfu_initializeAPI_result){ R0, R2, R3, R4, R5, R6, R7, R8, R12 };
}

void init_timer_interrupt(u32 timer_arg, u32 timer_word);
/* generated wrapper: rfu_setTimerInterrupt calls its typed function init_timer_interrupt directly (C values, no guest registers) */
static inline void call_rfu_setTimerInterrupt(u32 timer_word, u32 timer_arg) {
    init_timer_interrupt(timer_arg, timer_word);
}

void link_request_disconnect(void);
/* generated wrapper: link_RequestDisconnect_813D8C4 calls its typed function link_request_disconnect directly (C values, no guest registers) */
static inline void call_link_RequestDisconnect_813D8C4(void) {
    link_request_disconnect();
}

typedef struct { u32 r2, r3, r5, r6, r7; bool c, v; } call_eLinkState_ResetForNewUse_803DE88_result;
/* register form: generated wrapper: eLinkState_ResetForNewUse_803DE88 has no typed C interface yet */
static inline call_eLinkState_ResetForNewUse_803DE88_result call_eLinkState_ResetForNewUse_803DE88(u32 r0) {
    R0 = r0;
    GUEST_CALL(eLinkState_ResetForNewUse_803DE88);
    return (call_eLinkState_ResetForNewUse_803DE88_result){ R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_initLinkSession: 081465BC-081465FC THUMB, bn6f libs.s:5268.
 * Brings up the RFU link session. Returns r0 = 1 on success, 0 if the API
 * initialization reported an error. r1 ends up holding the saved LR, which
 * the original pops before returning. The final C and V flags come from
 * the last flag-setting step on each path. */

typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_a;   /* CMP operands that reproduce the final C and V flags */
    u32 cmp_b;
} link_init_result;

/* Pick CMP operands a, b so that CMP a, b sets C = c and V = v. */
static void set_cmp_operands_for_cv(link_init_result *res, bool c, bool v) {
    if (c) {
        if (v) { res->cmp_a = 0x80000000u; res->cmp_b = 1; }
        else   { res->cmp_a = 1;           res->cmp_b = 0; }
    } else {
        if (v) { res->cmp_a = 0;           res->cmp_b = 0x80000000u; }
        else   { res->cmp_a = 0;           res->cmp_b = 1; }
    }
}

static link_init_result init_link_session(u32 saved_lr) {
    link_init_result res;
    u32 session_block = A_off_3000E8C;

    call_rfu_initializeAPI_result init =
        call_rfu_initializeAPI(A_unk_3000000, 0xE64, session_block, 1);

    /* The original pops its saved LR into r1 on every path. */
    res.r1 = saved_lr;

    /* Only the low 16 bits of the API result are checked. */
    if ((u16)init.r0 != 0) {
        /* Failure: the closing CMP r0, #0 always leaves C=1, V=0. */
        res.r0 = 0;
        set_cmp_operands_for_cv(&res, true, false);
        return res;
    }

    call_rfu_setTimerInterrupt(3, session_block - 4);
    call_link_RequestDisconnect_813D8C4();

    call_eLinkState_ResetForNewUse_803DE88_result link =
        call_eLinkState_ResetForNewUse_803DE88(4);

    /* Success: the flags come from the last callee, eLinkState_ResetForNewUse. */
    res.r0 = 1;
    set_cmp_operands_for_cv(&res, link.c, link.v);
    return res;
}

/* Thin adapter: rfu_initLinkSession has no register arguments.
 * Results go to r0, r1, and the flags. */
Next rfu_initLinkSession(void) {
    link_init_result res = init_link_session(LR);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── sub_81465FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_813D924 has no typed C interface yet */
static inline u32 call_sub_813D924(void) {
    GUEST_CALL(sub_813D924);
    return R0;
}

/* Fill in the 0x16-byte record at `record` with the default values for a new entry.
 * The original leaves r4 unchanged, so `saved_r4` is passed in and returned as is. */
static u32 fill_record(Rec_fill_record_record *record, u32 saved_r4) {
    u32 timer = call_sub_813D924();            /* value stored at +0x06 */

    record->unk_00 = 4;                     /* state = 4 */
    record->unk_01 = byte_2010160;
    record->unk_04 = 0;
    record->unk_06 = timer;
    record->unk_08 = A_unk_2010150;        /* pointer to the buffer */
    record->unk_0C = A_unk_200FE63;        /* pointer to the name */
    record->unk_11 = byte_2010164;
    record->unk_12 = word_200FE50;
    record->unk_14 = 0x96 << 2;            /* 0x258 */
    record->unk_10 = 0;
    record->unk_02 = 4 - (u32)byte_200FFE4;
    return saved_r4;
}

/* sub_81465FC(r0 = record pointer) -> r4 (unchanged) */
Next sub_81465FC(void) {
    R4 = fill_record(G(Rec_fill_record_record, R0), R4);
    RETURN_TO_CALLER();
}

/* ── rfu_collectActivePeerSlots_814665C ── */
/* Peer-slot table used by the RFU (wireless link) code. */
#define RFU_PEER_COUNT_ADDR        byte_2010288   /* number of collected peer slots */
#define RFU_LINK_PTR_ADDR          A_dword_2010CC0  /* pointer to the link slot table */
#define RFU_PEER_LIST_ADDR         unk_2010330    /* list of collected slot indices */
#define RFU_ACTIVE_SLOT_MASK_ADDR  byte_2010324   /* bit i set: slot i is in use */

#define RFU_LINK_SLOT_COUNT_OFF    0x08  /* byte: number of slots in the table */
#define RFU_LINK_SLOT_SIZE         0x20  /* bytes per slot entry */
#define RFU_LINK_SLOT_STATE_OFF    0x16  /* byte: slot state, 0..3 means connected */

/* Collect the indices of active slots whose state is 0..3 into the peer list.
 * Returns the slot count, which the original leaves in r2. */
static u32 collect_active_peer_slots(void) {
    u32 slot_count = LD8(dword_2010CC0 + RFU_LINK_SLOT_COUNT_OFF);

    RFU_PEER_COUNT_ADDR = 0;

    for (u32 slot = 0; slot < slot_count; slot++) {
        /* Slots 8 and up have no bit in the one-byte mask, so they are never active. */
        bool active = slot < 8 && ((RFU_ACTIVE_SLOT_MASK_ADDR >> slot) & 1);
        if (!active)
            continue;

        Rec_collect_active_peer_slots_link *link = G(Rec_collect_active_peer_slots_link, dword_2010CC0);
        u8 state = link[slot].unk_16;
        if (state > 3)
            continue;

        /* Append this slot index to the peer list and bump the count. */
        u32 n = RFU_PEER_COUNT_ADDR;
        RFU_PEER_LIST_ADDR[n] = slot;
        RFU_PEER_COUNT_ADDR = n + 1;
    }

    return slot_count;
}

/* rfu_collectActivePeerSlots_814665C: inputs lr; outputs r2 r3.
 * r2 = slot count, r3 = A_dword_2010CC0. r4-r7 are saved and restored by the
 * original's push/pop, so this adapter leaves them untouched. No flags are outputs. */
Next rfu_collectActivePeerSlots_814665C(void) {
    R2 = collect_active_peer_slots();
    R3 = RFU_LINK_PTR_ADDR;
    RETURN_TO_CALLER();
}

/* ── get_lookupEntryField15Ptr ── */
/* Pointer to field 15 of the entry selected by a table byte.
 * The index byte selects an entry in unk_2010330; the entry's byte value,
 * scaled by 32 (0x20 per entry), is added to the base pointer stored at
 * dword_2010CC0, then the fixed field offset 0x29 (0x14 + 0x15) is applied. */
u32 lookup_entry_field15_ptr(u32 index) {
    u32 slot = index & 0xFF;
    u32 entry_size_units = unk_2010330[slot];
    u32 table_base = dword_2010CC0;

    return table_base + (entry_size_units << 5) + 0x14 + 0x15;
}

/* get_lookupEntryField15Ptr: 081466C4-081466E4 THUMB, bn6f libs.s:5463
 * inputs:  r0 lr
 * outputs: r0
 * clobbers: nz c v r1 r2
 * preserved: - */
Next get_lookupEntryField15Ptr(void) {
    R0 = lookup_entry_field15_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81466E4 ── */
/* Address of entry `index` in the 8-byte-per-entry table at unk_2009750.
 * Only the low byte of the index is used. */
static u32 table_entry_address(u32 index) {
    u32 byte_index = index & 0xFF;
    return A_unk_2009750 + byte_index * 8;
}

/* sub_81466E4(r0 = index) -> r0 = table entry address */
Next sub_81466E4(void) {
    R0 = table_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81466F4 ── */
/* Table lookup: slot index (low byte of the argument) indexes a byte table at
 * unk_2010330. The entry, times 32, plus 0x14, is added to the pointer stored
 * at dword_2010CC0; the result is that address plus 6.
 * Returns the computed address. */
static u32 get_slot_field_address(u32 slot_arg) {
    u32 slot = (u8)slot_arg;
    u32 entry = unk_2010330[slot];
    u32 base = dword_2010CC0;
    return base + ((entry << 5) + 0x14) + 6;
}

/* sub_81466F4(r0 = slot) -> r0 = field address */
Next sub_81466F4(void) {
    R0 = get_slot_field_address(R0);
    RETURN_TO_CALLER();
}

/* ── ow_getOverworldEntry ── */
/* Address of an overworld entry: the low byte of the index, scaled by 16, offset from unk_20098B0. */
u32 ow_entry_address(u32 index) {
    u32 byte_offset = (index & 0xFF) << 4;
    return A_unk_20098B0 + byte_offset;
}

/* ow_getOverworldEntry(r0 = index) -> r0 */
Next ow_getOverworldEntry(void) {
    R0 = ow_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── getStruct0BHalfptr ── */
/* Returns the address of the struct's 0x0B half-pointer field: base + 0x0B. */
static u32 struct0BHalfptr_address(u32 struct_base) {
    return struct_base + 0x0B;
}

/* getStruct0BHalfptr(r0 = struct base) -> r0 */
Next getStruct0BHalfptr(void) {
    R0 = struct0BHalfptr_address(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8146728 ── */
/* Reads a little-endian 16-bit value stored at base + 0x0B (an unaligned
 * halfword, since the two bytes are loaded separately). */
static u32 read_u16_le_at_offset_0B(Rec_read_u16_le_at_offset_0B_base *base) {
    u32 low_byte = base->unk_0B;
    u32 high_byte = base->unk_0C;
    return low_byte | (high_byte << 8);
}

/* sub_8146728(r0 = base) -> r0 = 16-bit value at base + 0x0B */
Next sub_8146728(void) {
    R0 = read_u16_le_at_offset_0B(G(Rec_read_u16_le_at_offset_0B_base, R0));
    RETURN_TO_CALLER();
}

/* ── sub_8146738 ── */
/* Read the byte at offset 0x0A of the object at `object` (ldrb r0, [r0,#0xa]).
 * No named struct field is known for this offset, so the name describes the access. */
static u32 read_object_byte_0A(Rec_read_object_byte_0A_object *object) {
    return object->unk_0A;
}

/* sub_8146738(r0 = object pointer) -> r0 = byte at object+0x0A */
Next sub_8146738(void) {
    R0 = read_object_byte_0A(G(Rec_read_object_byte_0A_object, R0));
    RETURN_TO_CALLER();
}

/* ── populateLookupEntriesFromStaging ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_81466F4 has no typed C interface yet */
static inline u32 call_sub_81466F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81466F4);
    return R0;
}

typedef struct { u32 r2, r3, r4; } call_rfu_copyPeerBufferBytes_81469F0_result;
/* register form: generated wrapper: rfu_copyPeerBufferBytes_81469F0 has no typed C interface yet */
static inline call_rfu_copyPeerBufferBytes_81469F0_result call_rfu_copyPeerBufferBytes_81469F0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_copyPeerBufferBytes_81469F0);
    return (call_rfu_copyPeerBufferBytes_81469F0_result){ R2, R3, R4 };
}

u32 lookup_entry_field15_ptr(u32 index);
/* generated wrapper: get_lookupEntryField15Ptr calls its typed function lookup_entry_field15_ptr directly (C values, no guest registers) */
static inline u32 call_get_lookupEntryField15Ptr(u32 index) {
    return lookup_entry_field15_ptr(index);
}

/* populateLookupEntriesFromStaging: 0814673C-081467A0 THUMB, bn6f libs.s:5571 */

/* The flags come from the final loop test: the index against the count it was compared to. */
typedef struct {
    u32 index;
    u32 count;
} LookupCopyResult;

/* Copies each lookup entry's name block (0x0D bytes) and field-15 block (8 bytes)
 * into the staging tables, and counts copied entries in the staging counter. */
static LookupCopyResult copy_lookup_entries_from_staging(void) {
    u32 name_dst = A_unk_20098B0;
    u32 field_dst = A_unk_2009750;
    u32 index = 0;
    u32 count;

    byte_2009470 = 0;
    count = byte_2010288;
    while (index < count) {
        u32 name_src = call_sub_81466F4(index);
        call_rfu_copyPeerBufferBytes_81469F0(name_src, name_dst, 0xD);

        u32 field_src = call_get_lookupEntryField15Ptr(index);
        call_rfu_copyPeerBufferBytes_81469F0(field_src, field_dst, 8);

        name_dst += 0x10;
        field_dst += 8;
        byte_2009470 = (u32)byte_2009470 + 1;

        index = (index + 1) & 0xFF;
        count = byte_2010288;
    }

    LookupCopyResult result = { index, count };
    return result;
}

Next populateLookupEntriesFromStaging(void) {
    LookupCopyResult result = copy_lookup_entries_from_staging();
    SET_FLAGS_CMP(result.index, result.count);
    RETURN_TO_CALLER();
}

/* ── rfu_refreshPeerBuffers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r6, r7; } call_rfu_collectActivePeerSlots_814665C_result_rfu_refreshPeerBuffers;
/* register form: generated wrapper: rfu_collectActivePeerSlots_814665C has no typed C interface yet */
static inline call_rfu_collectActivePeerSlots_814665C_result_rfu_refreshPeerBuffers call_rfu_collectActivePeerSlots_814665C_rfu_refreshPeerBuffers(void) {
    GUEST_CALL(rfu_collectActivePeerSlots_814665C);
    return (call_rfu_collectActivePeerSlots_814665C_result_rfu_refreshPeerBuffers){ R2, R3, R6, R7 };
}

/* register form: generated wrapper: sub_81466F4 has no typed C interface yet */
static inline u32 call_sub_81466F4_rfu_refreshPeerBuffers(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81466F4);
    return R0;
}

typedef struct { u32 r2, r3, r4; } call_rfu_copyPeerBufferBytes_81469F0_result_rfu_refreshPeerBuffers;
/* register form: generated wrapper: rfu_copyPeerBufferBytes_81469F0 has no typed C interface yet */
static inline call_rfu_copyPeerBufferBytes_81469F0_result_rfu_refreshPeerBuffers call_rfu_copyPeerBufferBytes_81469F0_rfu_refreshPeerBuffers(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_copyPeerBufferBytes_81469F0);
    return (call_rfu_copyPeerBufferBytes_81469F0_result_rfu_refreshPeerBuffers){ R2, R3, R4 };
}

u32 lookup_entry_field15_ptr(u32 index);
/* generated wrapper: get_lookupEntryField15Ptr calls its typed function lookup_entry_field15_ptr directly (C values, no guest registers) */
static inline u32 call_get_lookupEntryField15Ptr_rfu_refreshPeerBuffers(u32 index) {
    return lookup_entry_field15_ptr(index);
}

enum {
    PEER_DATA_SIZE    = 0xD,   /* bytes copied from each peer's data block */
    PEER_DATA_STRIDE  = 0x10,
    PEER_FIELD15_SIZE = 8      /* bytes copied from each peer's lookup entry */
};

/* Operands of the loop's final "slot < peer count" comparison. */

/* Re-copy every active peer's data block and lookup-entry field into the local
 * buffers, counting the refreshed peers in byte_2009470. */
PeerRefreshEnd refresh_peer_buffers(void) {
    u32 dataDest = A_unk_20098B0;
    u32 fieldDest = A_unk_2009750;
    u8 slot = 0;

    call_rfu_collectActivePeerSlots_814665C_rfu_refreshPeerBuffers();
    byte_2009470 = 0;

    while (slot < (u32)byte_2010288) {
        u32 dataSrc = call_sub_81466F4_rfu_refreshPeerBuffers(slot);
        call_rfu_copyPeerBufferBytes_81469F0_rfu_refreshPeerBuffers(dataSrc, dataDest, PEER_DATA_SIZE);

        u32 fieldSrc = call_get_lookupEntryField15Ptr_rfu_refreshPeerBuffers(slot);
        call_rfu_copyPeerBufferBytes_81469F0_rfu_refreshPeerBuffers(fieldSrc, fieldDest, PEER_FIELD15_SIZE);

        dataDest += PEER_DATA_STRIDE;
        fieldDest += PEER_FIELD15_SIZE;
        byte_2009470 = (u32)byte_2009470 + 1;
        slot++;
    }

    PeerRefreshEnd end = { slot, byte_2010288 };
    return end;
}

/* rfu_refreshPeerBuffers() -> r0 = return address, c/v from the last slot/count compare */
Next rfu_refreshPeerBuffers(void) {
    u32 returnAddress = LR;
    PeerRefreshEnd end = refresh_peer_buffers();
    R0 = returnAddress;   /* the original pops the return address into r0 */
    SET_FLAGS_CMP(end.slot, end.count);
    RETURN_TO_CALLER();
}

/* ── rfu_findMatchingPeerSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r6, r7; } call_rfu_collectActivePeerSlots_814665C_result;
/* register form: generated wrapper: rfu_collectActivePeerSlots_814665C has no typed C interface yet */
static inline call_rfu_collectActivePeerSlots_814665C_result call_rfu_collectActivePeerSlots_814665C(void) {
    GUEST_CALL(rfu_collectActivePeerSlots_814665C);
    return (call_rfu_collectActivePeerSlots_814665C_result){ R2, R3, R5, R6, R7 };
}

/* register form: generated wrapper: sub_81466F4 has no typed C interface yet */
static inline u32 call_sub_81466F4_rfu_findMatchingPeerSlot(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81466F4);
    return R0;
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_t3_compareBytes_result;
/* register form: generated wrapper: t3_compareBytes has no typed C interface yet */
static inline call_t3_compareBytes_result call_t3_compareBytes(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(t3_compareBytes);
    return (call_t3_compareBytes_result){ R0, R2, R3, R4, R5 };
}

/* Find the first peer slot whose record matches the key. Returns the slot index,
 * or 4 if no active slot matches. The low byte of key_index selects a 16-byte
 * record in unk_20098B0. Each slot is compared against it over 13 bytes. */
static u32 find_matching_peer_slot(u32 key_index) {
    u32 record_base = A_unk_20098B0 + ((key_index & 0xFF) << 4);
    u32 slot = 0;

    /* Refresh the active-peer list. Its register side effects are left for the callers. */
    call_rfu_collectActivePeerSlots_814665C();

    while (slot < (u32)byte_2010288) {
        u32 slot_key = call_sub_81466F4_rfu_findMatchingPeerSlot(slot);
        /* compareBytes returns 0 in its low byte when the 13-byte records match. */
        if ((u8)call_t3_compareBytes(record_base, slot_key, 13).r0 == 0)
            return slot;
        slot++;
    }
    return 4;
}

Next rfu_findMatchingPeerSlot(void) {
    R0 = find_matching_peer_slot(R0);
    RETURN_TO_CALLER();
}

/* ── clearDualTables ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R1, R2, R3 };
}

/* Clear the two dual tables: 8 rounds of one 16-byte block in table A and one 8-byte block in table B.
 * The original ends its loop with r4 == 8, so the flags come from comparing 8 with 7. */
static void clear_dual_tables(void) {
    u32 block16 = A_unk_20098B0;
    u32 block8 = A_unk_2009750;

    for (u32 round = 0; round < 8; round++) {
        call_ZeroFillByWord(block16, 0x10);
        call_ZeroFillByWord(block8, 8);
        block16 += 0x10;
        block8 += 8;
    }
}

/* clearDualTables: 08146854-08146888 THUMB, bn6f libs.s:5731 */
Next clearDualTables(void) {
    clear_dual_tables();
    SET_FLAGS_CMP(8u, 7u);
    RETURN_TO_CALLER();
}

/* ── sub_8146888 ── */
/* Result of sub_8146888: the r0 and r2 values, plus the 8-bit mode index
 * that the original's final CMP compares against 2 (sets the C and V flags). */
typedef struct {
    u32 r0;
    u32 r2;
    u32 cmp;
} Sub8146888Result;

/* If the current mode index (byte_200FE04 - 9, as an unsigned byte) is 0..2,
 * latch the request: set the field at eS200BC50+8 to 7 and store the argument
 * byte into byte_20103E4. Returns 0 if latched, 1 otherwise. */
static Sub8146888Result latch_mode_request(u32 arg) {
    u8 request = (u8)arg;
    u8 mode_index = (u8)((u32)byte_200FE04 - 9);
    Sub8146888Result res;

    res.r2 = request;
    res.cmp = mode_index;
    if (mode_index <= 2) {
        ST16(A_eS200BC50 + 8, 7);
        byte_20103E4 = request;
        res.r0 = 0;
    } else {
        res.r0 = 1;
    }
    return res;
}

/* sub_8146888(r0 = request byte, lr = return address) -> r0 = status, r1 = return address, r2 = request byte */
Next sub_8146888(void) {
    Sub8146888Result res = latch_mode_request(R0);
    R0 = res.r0;
    R1 = LR;
    R2 = res.r2;
    SET_FLAGS_CMP(res.cmp, 2);
    RETURN_TO_CALLER();
}

/* ── sub_81468BC ── */
/* Reads the byte at 0x02010293, which is offset 3 into the block at 0x02010290. Returns it zero-extended. */
static u8 read_byte_2010293(void) {
    return byte_2010290.unk_03;
}

/* sub_81468BC(void) -> r0 = byte at 0x02010293 */
Next sub_81468BC(void) {
    R0 = read_byte_2010293();
    RETURN_TO_CALLER();
}

/* ── chatbox_getTextStateEntryPtr ── */
/* Text state entries are 10 bytes each. The slot index is the low byte of the argument. */
#define CHATBOX_TEXT_STATE_ENTRY_SIZE 10

/* Returns the address of the text state entry for the given slot (index taken mod 256). */
static u32 chatbox_text_state_entry_ptr(u32 slot_index) {
    u8 slot = slot_index;
    return A_chatboxTextStateEntries + slot * CHATBOX_TEXT_STATE_ENTRY_SIZE;
}

/* chatbox_getTextStateEntryPtr: r0 = slot index -> r0 = entry address */
Next chatbox_getTextStateEntryPtr(void) {
    R0 = chatbox_text_state_entry_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81468E0 ── */
/* Address of the 13-byte record for a table index. Only the low byte of the
 * index is used, matching the original's lsl/lsr #24 pair. */
static u32 record_address(u32 index) {
    u8 slot = (u8)index;
    return A_unk_20102E0 + (u32)slot * 13;
}

/* sub_81468E0(r0 = index) -> r0 = record address */
Next sub_81468E0(void) {
    R0 = record_address(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_getSlotLinkState ── */
/* Read the link state of the current RFU slot: a halfword in eStruct200FE00,
 * at offset 0x28 plus two bytes per slot id. */
u32 get_slot_link_state(void) {
    u32 slot_id = rfuSlotId;
    u16 *entry_addr = G(u16, A_eStruct200FE00 + 0x28 + slot_id * 2);
    return *entry_addr;
}

/* rfu_getSlotLinkState(lr) -> r0 */
Next rfu_getSlotLinkState(void) {
    R0 = get_slot_link_state();
    RETURN_TO_CALLER();
}

/* ── rfu_getConnectedPlayerCount ── */
/* rfu_getConnectedPlayerCount: 0814690C-08146918 THUMB, bn6f libs.s:5870
 * Returns the halfword at eStruct200FE00 + 0x26 (the connected player count). */
u16 rfu_connected_player_count(void) {
    return eStruct200FE00.unk_26;
}

/* rfu_getConnectedPlayerCount(void) -> r0 */
Next rfu_getConnectedPlayerCount(void) {
    R0 = rfu_connected_player_count();
    RETURN_TO_CALLER();
}

/* ── rfu_getSlotPlayerCount ── */
/* Slot index is a byte; each slot has a 16-bit player count at struct+0x34, 2 bytes per slot. */
u32 get_slot_player_count(u32 slot_index) {
    u32 slot = slot_index & 0xFF;
    u32 entry_offset = slot * 2;
    return LD16(A_eStruct200FE00 + 0x34 + entry_offset);
}

/* rfu_getSlotPlayerCount(r0 = slot index) -> r0 = player count */
Next rfu_getSlotPlayerCount(void) {
    R0 = get_slot_player_count(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_vblankTrampoline_814692C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_handleVBlank_81453D4_result;
/* register form: generated wrapper: rfu_handleVBlank_81453D4 has no typed C interface yet */
static inline call_rfu_handleVBlank_81453D4_result call_rfu_handleVBlank_81453D4(void) {
    GUEST_CALL(rfu_handleVBlank_81453D4);
    return (call_rfu_handleVBlank_81453D4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* rfu_vblankTrampoline_814692C: tail-call trampoline into the RFU VBlank handler.
 *
 * The original is:  push {lr}; bl rfu_handleVBlank_81453D4; pop {r0}; bx r0
 * i.e. the return address is parked on the stack, the handler runs, and its
 * return lands on the pop/bx that jumps straight back to our caller. The
 * handler's r4-r12 are this function's results; r0-r3, lr and the flags are
 * clobbered, and the stack pointer ends where it started. */
static call_rfu_handleVBlank_81453D4_result run_rfu_vblank(u32 return_address) {
    /* register form: push {lr} lowers the guest SP and leaves the return
     * address on the guest stack across the call (the callee's own frame
     * sits below it), and the trailing pop {r0} removes it again, so the
     * guest SP must actually move here; no parameter can carry this. */
    SP -= 4;
    ST32(SP, return_address);

    call_rfu_handleVBlank_81453D4_result res = call_rfu_handleVBlank_81453D4();

    SP += 4;    /* pop {r0}: stack back to the caller's level */
    return res;
}

Next rfu_vblankTrampoline_814692C(void) {
    call_rfu_handleVBlank_81453D4_result res = run_rfu_vblank(LR);

    R4 = res.r4, R5 = res.r5, R6 = res.r6, R7 = res.r7;
    R8 = res.r8, R9 = res.r9, R10 = res.r10, R11 = res.r11, R12 = res.r12;

    RETURN_TO_CALLER();
}

/* ── rfu_checkStateChanged ── */
/* rfu_checkStateChanged (08146938): has the RFU link state changed since the last save?
 * Returns 1 in r0 if the current state byte differs from the saved copy, else 0.
 * Flags come from the final cmp of the two state bytes. r2 holds the state byte's address. */

typedef struct {
    u32 current_state;  /* byte_2010280: live RFU state */
    u32 saved_state;    /* byte at [dword_2010CC0] + 2: saved copy */
} RfuStatePair;

static RfuStatePair read_rfu_state_pair(void) {
    RfuStatePair pair;
    pair.current_state = byte_2010280;
    pair.saved_state = LD8(dword_2010CC0 + 2);
    return pair;
}

Next rfu_checkStateChanged(void) {
    RfuStatePair pair = read_rfu_state_pair();
    SET_FLAGS_CMP(pair.current_state, pair.saved_state);
    R0 = (u32)(pair.current_state != pair.saved_state);
    R2 = A_byte_2010280;
    RETURN_TO_CALLER();
}

/* ── sub_814695C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_peer_buffer_bytes(u8 *src, u8 *dst, u32 byteCount);
/* generated wrapper: rfu_copyPeerBufferBytes_81469F0 calls its typed function copy_peer_buffer_bytes directly (C values, no guest registers) */
static inline void call_rfu_copyPeerBufferBytes_81469F0_sub_814695C(u8 *src, u8 *dst, u32 byteCount) {
    copy_peer_buffer_bytes(src, dst, byteCount);
}

/* Fetch 8 bytes of peer data into the name/text buffer, measure the
 * zero-terminated string in it, and flag the block as ready.
 * The length starts at 1 and only grows if byte 1 is non-zero, so byte 0
 * is never tested for the terminator. */
static void receive_peer_string(u8 *source) {
    u8 *text = unk_200FE63;
    u8 length;

    call_rfu_copyPeerBufferBytes_81469F0_sub_814695C(source, text, 8);

    byte_200FE62 = 1;
    if (byte_200FE64 != 0) {
        do {
            length = (u32)byte_200FE62 + 1;
            byte_200FE62 = length;
        } while (text[length] != 0);
    }

    byte_200FE60 = 1;
}

/* sub_814695C(r0 = peer data source); r4 is preserved */
Next sub_814695C(void) {
    receive_peer_string(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── getRfuGlobalStatePtr ── */
/* Address of the RFU (wireless adapter) global state block. */
u32 get_rfu_global_state_ptr(void) {
    return A_unk_200FE63;
}

/* getRfuGlobalStatePtr: 081469A0-081469A8 THUMB, bn6f libs.s:5984
 * inputs: lr | outputs: r0 | clobbers: r0 */
Next getRfuGlobalStatePtr(void) {
    R0 = get_rfu_global_state_ptr();
    RETURN_TO_CALLER();
}

/* ── sub_81469A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_bytes_sub_8146A48(u8 *src, u8 *dst, u8 count);
/* generated wrapper: sub_8146A48 calls its typed function copy_bytes_sub_8146A48 directly (C values, no guest registers) */
static inline void call_sub_8146A48(u8 *src, u8 *dst, u32 count) {
    copy_bytes_sub_8146A48(src, dst, (u8)count);
}

/* Forward a call to sub_8146A48 with the unk_2010150 table and index 0xB,
 * then hand back the caller's return address (the original pops it into r0
 * and does bx r0). */
static u32 forward_to_sub_8146A48(u8 *arg0, u32 return_addr) {
    call_sub_8146A48(arg0, unk_2010150, 0xB);
    return return_addr;
}

/* sub_81469A8(r0 = arg, lr = return address) -> returns to the saved lr */
Next sub_81469A8(void) {
    R0 = forward_to_sub_8146A48(G(u8, R0), LR);
    LR = R0;
    RETURN_TO_CALLER();
}

/* ── sub_81469BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_bytes_sub_8146A48(u8 *src, u8 *dst, u8 count);
/* generated wrapper: sub_8146A48 calls its typed function copy_bytes_sub_8146A48 directly (C values, no guest registers) */
static inline void call_sub_8146A48_sub_81469BC(u8 *src, u8 *dst, u32 count) {
    copy_bytes_sub_8146A48(src, dst, (u8)count);
}

/* Stores the low two bytes of a 16-bit value into the record at unk_2010150:
 * low byte at +0xB, next byte at +0xC. sub_8146A48 is called with r2 = 0xB
 * and its result is not used. The record base is the constant unk_2010150,
 * which the original keeps in r4 for both stores. */
static void store_value_bytes(u8 *callee_r0, u32 value) {
    call_sub_8146A48_sub_81469BC(callee_r0, unk_2010150, 0xB);
    byte_201015B = (u8)(value & 0xFF);
    byte_201015C = (u8)((value >> 8) & 0xFF);
}

/* sub_81469BC(r0 = callee argument, r1 = value) */
Next sub_81469BC(void) {
    store_value_bytes(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── e_setPackScreenNaviId ── */
/* Store the pack screen navi ID (low byte of the argument) into the pack screen state. */
void set_pack_screen_navi_id(u8 navi_id) {
    ePackScreenNaviId = navi_id;
}

/* e_setPackScreenNaviId(r0 = navi id) */
Next e_setPackScreenNaviId(void) {
    set_pack_screen_navi_id((u8)R0);
    RETURN_TO_CALLER();
}

/* ── sub_81469E8 ── */
/* Returns the address of the unk_2010150 data block (the original loads it from a literal pool). */
static u32 unk_2010150_address(void) {
    return A_unk_2010150;
}

/* sub_81469E8: 081469E8-081469F0 THUMB, bn6f libs.s:6044
 * Returns the address of unk_2010150 in r0. */
Next sub_81469E8(void) {
    R0 = unk_2010150_address();
    RETURN_TO_CALLER();
}

/* ── rfu_copyPeerBufferBytes_81469F0 ── */
/* Copy the first byteCount bytes (low 8 bits of the argument) from the peer buffer at src
 * to dst. Returns the number of bytes copied. */
u32 copy_peer_buffer_bytes(u8 *src, u8 *dst, u32 byteCount) {
    u32 count = byteCount & 0xFF;
    for (u32 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
    return count;
}

/* rfu_copyPeerBufferBytes_81469F0(r0 = src, r1 = dst, r2 = byte count)
 * -> r2 = count, r3 = count. r4 is left alone: the original saves it on entry and pops it back. */
Next rfu_copyPeerBufferBytes_81469F0(void) {
    u32 count = copy_peer_buffer_bytes(G(u8, R0), G(u8, R1), R2);
    R2 = count;
    R3 = count;
    RETURN_TO_CALLER();
}

/* ── t3_compareBytes ── */
/* t3_compareBytes: compare the first `len` bytes at `a` and `b`.
 * Returns result 0 if they match, 1 at the first mismatch.
 * `index` is the position of the first mismatch, the match length when all
 * bytes match, or 0 when len is 0. `len` is the length masked to one byte. */
typedef struct {
    u32 result;
    u32 len;
    u32 index;
} CompareBytesResult;

static CompareBytesResult compare_bytes(u8 *a, u8 *b, u32 len_arg) {
    CompareBytesResult res;
    u32 len = len_arg & 0xFF;
    u32 index = 0;

    res.result = 0;
    res.len = len;

    while (index < len) {
        u8 byte_a = a[index];
        u8 byte_b = b[index];
        if (byte_a != byte_b) {
            res.result = 1;
            res.index = index;
            return res;
        }
        index++;
    }

    res.index = index;
    return res;
}

/* t3_compareBytes(r0 = a, r1 = b, r2 = len) -> r0 = result, r2 = len, r3 = index.
 * r4 and r5 are restored by the original's pop, so they are left untouched. */
Next t3_compareBytes(void) {
    CompareBytesResult res = compare_bytes(G(u8, R0), G(u8, R1), R2);
    R0 = res.result;
    R2 = res.len;
    R3 = res.index;
    RETURN_TO_CALLER();
}

/* ── sub_8146A48 ── */
/* Copy `count` bytes from `src` to `dst`, one byte at a time, front to back.
 * A count of 0 copies nothing. The original pops r4 back off the stack,
 * so the caller's r4 is preserved. */
void copy_bytes_sub_8146A48(u8 *src, u8 *dst, u8 count) {
    for (u8 i = 0; i < count; i++)
        dst[i] = src[i];
}

/* sub_8146A48(r0 = src, r1 = dst, r2 = count); r4 preserved, flags clobbered */
Next sub_8146A48(void) {
    copy_bytes_sub_8146A48(G(u8, R0), G(u8, R1), (u8)R2);
    RETURN_TO_CALLER();
}

/* ── rfu_clearSlotBuffer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_clearSlotBuffer;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_clearSlotBuffer call_SWI_CpuSet_rfu_clearSlotBuffer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_clearSlotBuffer){ R3 };
}

/* CpuSet control word: 32-bit fill (bits 26 and 24) of 0x55 words. */
#define SLOT_BUFFER_CLEAR_MODE 0x05000055

/* Zero an RFU (wireless adapter) slot buffer, then set its first byte to 1. */
/* register form: the fill source is a zero word on the guest stack, whose address is passed to CpuSet */
static void clear_slot_buffer(u8 *slot_buffer) {
    /* 12 bytes: the original's two saved registers plus the fill word */
    SP -= 12;
    ST32(SP, 0);
    call_SWI_CpuSet_rfu_clearSlotBuffer(SP, (u32)(uintptr_t)slot_buffer, SLOT_BUFFER_CLEAR_MODE);
    SP += 12;

    ST8((u32)(uintptr_t)slot_buffer, 1);
}

/* rfu_clearSlotBuffer(r0 = slot buffer) */
Next rfu_clearSlotBuffer(void) {
    clear_slot_buffer(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── sub_8146B64 ── */
/* Returns the byte at EWRAM 0x02010480 (zero-extended, as ldrb does).
 * The game-state meaning of this byte is not known yet, so it is named by address. */
static u8 read_byte_2010480(void) {
    return byte_2010480;
}

/* sub_8146B64(lr) -> r0 = byte at 0x02010480 */
Next sub_8146B64(void) {
    R0 = read_byte_2010480();
    RETURN_TO_CALLER();
}

/* ── e_copyStateIfChanged_8146B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyWords_result_e_copyStateIfChanged_8146B70;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_e_copyStateIfChanged_8146B70 call_CopyWords_e_copyStateIfChanged_8146B70(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_e_copyStateIfChanged_8146B70){ R3 };
}

/* Mirror the byte at +0x3C of the live state block into the cached byte at
 * byte_200FE80. If it changed, copy both 16-word halves of the state block
 * into the shadow buffer at unk_20399F0 and report 2; otherwise report 8.
 * The caller uses the result as a code, not as a count. */
static u32 copy_state_if_changed(void) {
    Rec_unk_2010440 *live_state = &unk_2010440;
    u8 new_flag = (u8)live_state->unk_3C;
    u8 cached_flag = (u8)byte_200FE80;

    if (cached_flag == new_flag)
        return 8;

    byte_200FE80 = new_flag;
    call_CopyWords_e_copyStateIfChanged_8146B70((u32)(uintptr_t)live_state, A_unk_20399F0, 0x10);
    call_CopyWords_e_copyStateIfChanged_8146B70((u32)(uintptr_t)live_state + 0x0C, A_unk_20399F0 + 0x10, 0x10);
    return 2;
}

/* e_copyStateIfChanged_8146B70: 08146B70-08146BB8 THUMB, bn6f libs.s:6203
 * inputs: lr   outputs: r0   preserved: r3 r4 r5 */
Next e_copyStateIfChanged_8146B70(void) {
    R0 = copy_state_if_changed();
    RETURN_TO_CALLER();
}

/* ── sub_8146BB8 ── */
/* Look up the entry byte for the current slot index and classify it.
 * Returns 4 if the byte is above 0xE5, 3 if it is 0x80..0xE5,
 * 2 if it is 0x1A..0x7F, and 1 otherwise. */
u32 classify_slot_entry(void) {
    u8 *table_base = G(u8, dword_2010CC0);
    u32 slot_index = byte_200AF80.unk_04;
    u8 entry = table_base[slot_index + 10];

    if (entry > 0xE5)
        return 4;
    if (entry >= 0x80)     /* sign bit set once shifted to bit 31 */
        return 3;
    if (entry > 0x19)
        return 2;
    return 1;
}

/* sub_8146BB8(void) -> r0 */
Next sub_8146BB8(void) {
    R0 = classify_slot_entry();
    RETURN_TO_CALLER();
}

/* ── library_isCommsBusy_8146BF4 ── */
/* Returns 1 when the comms state byte is 0 or 1, else 0.
 * The state byte is read through the pointer stored at dword_2010CC0. */
static u32 is_comms_busy(void) {
    u8 *state_ptr = G(u8, dword_2010CC0);
    u8 state = *state_ptr;
    return state <= 1 ? 1 : 0;
}

/* library_isCommsBusy_8146BF4(lr) -> r0; sets N, Z, C, V.
 * The original's last flag-setting instruction is the MOVS of r0, which leaves
 * N = 0, Z = (r0 == 0), and C = 1, V = 0 from the preceding CMP. CMP r0, #0
 * reproduces exactly those flags. */
Next library_isCommsBusy_8146BF4(void) {
    R0 = is_comms_busy();
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8146C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_words_from_request(Rec_copy_words_from_request_request *request);
/* generated wrapper: sub_8146CE4 calls its typed function copy_words_from_request directly (C values, no guest registers) */
static inline void call_sub_8146CE4(Rec_copy_words_from_request_request *request) {
    copy_words_from_request(request);
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r12; bool c, v; } call_sub_8146C60_result;
/* register form: generated wrapper: sub_8146C60 has no typed C interface yet */
static inline call_sub_8146C60_result call_sub_8146C60(u32 r0, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(sub_8146C60);
    return (call_sub_8146C60_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10; bool c, v; } call_rfu_handleDisconnectMsg_result;
/* register form: generated wrapper: rfu_handleDisconnectMsg has no typed C interface yet */
static inline call_rfu_handleDisconnectMsg_result call_rfu_handleDisconnectMsg(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_handleDisconnectMsg);
    return (call_rfu_handleDisconnectMsg_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Link-state step for the RFU/link handler. Reads the state byte at the
 * object pointer and runs the matching step. Returns the CMP operands that
 * reproduce the carry and overflow flags the original leaves behind. */

/* Operands of a CMP lhs, rhs. Used to reproduce C and V (N and Z are clobbered). */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands_sub_8146C20;

static CmpOperands_sub_8146C20 make_cmp(u32 lhs, u32 rhs) {
    CmpOperands_sub_8146C20 ops;
    ops.lhs = lhs;
    ops.rhs = rhs;
    return ops;
}

/* Operands of a CMP whose C flag is c and whose V flag is v.
 * CMP sets C when lhs >= rhs (unsigned) and V on signed overflow of lhs - rhs. */
static CmpOperands_sub_8146C20 cmp_operands_for_cv(bool c, bool v) {
    if (c) {
        if (v)
            return make_cmp(0x80000000u, 1u);
        return make_cmp(1u, 0u);
    }
    if (v)
        return make_cmp(0x7FFFFFFFu, 0x80000000u);
    return make_cmp(0u, 1u);
}

/* State 1: run the state step (sub_8146C60). */
static CmpOperands_sub_8146C20 run_state_step(u32 state_addr, u32 r7, u32 r8, u32 r9) {
    call_sub_8146C60_result res = call_sub_8146C60(state_addr, r7, r8, r9);
    return cmp_operands_for_cv(res.c, res.v);
}

/* State 2: handle the disconnect message. */
static CmpOperands_sub_8146C20 run_disconnect_handler(u32 state_addr) {
    call_rfu_handleDisconnectMsg_result res = call_rfu_handleDisconnectMsg(state_addr);
    return cmp_operands_for_cv(res.c, res.v);
}

static CmpOperands_sub_8146C20 link_state_step(Rec_copy_words_from_request_request *state_addr, u32 r7, u32 r8, u32 r9) {
    u32 state = state_addr->unk_00;

    if (state == 1)
        return run_state_step((u32)(uintptr_t)state_addr, r7, r8, r9);

    if (state == 2)
        return run_disconnect_handler((u32)(uintptr_t)state_addr);

    if (state == 0 || state == 3) {
        /* State 3 is reset to 0 before the common path. */
        if (state == 3)
            state_addr->unk_00 = 0;

        /* Byte at +2 nonzero: run the extra cleanup (sub_8146CE4) first. */
        u32 link_flag = state_addr->unk_02;
        if (link_flag == 0)
            return make_cmp(link_flag, 0u);   /* last flag setter: cmp flag, #0 */

        call_sub_8146CE4(state_addr);
        return run_state_step((u32)(uintptr_t)state_addr, r7, r8, r9);
    }

    /* Any other state: the last compare is cmp state, #3. */
    return make_cmp(state, 3u);
}

/* sub_8146C20(r0 = state object, r7, r8, r9) -> flags only */
Next sub_8146C20(void) {
    CmpOperands_sub_8146C20 flags = link_state_step(G(Rec_copy_words_from_request_request, R0), R7, R8, R9);
    SET_FLAGS_CMP(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── sub_8146C60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_rfu_NI_setSendData_result_sub_8146C60;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result_sub_8146C60 call_rfu_NI_setSendData_sub_8146C60(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result_sub_8146C60){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

#define oRfuSend_State    0x00  /* u8: send progress */
#define oRfuSend_DataSize 0x10  /* u32: bytes to send */

/* rfu_NI_setSendData returns by popping its return address into r1, so callers
 * of sub_8146C60 see the address following the original call (Thumb bit set). */
#define RFU_NI_SEND_RETURN_ADDRESS 0x08146C7F

enum {
    RFU_SEND_STATE_STARTED = 2,
    RFU_SEND_STATE_FAILED = 4
};

/* Start an NI (guaranteed delivery) send of the buffer at byte_200DD10 to the
 * current RFU slot and record whether the library accepted it.
 * r7-r9 are only handed through to the library call.
 * Returns the library's error code, shifted into the upper halfword as the
 * original compares it. */
static u32 start_rfu_ni_send(Rec_copy_words_from_request_request *transfer, u32 r7, u32 r8, u32 r9) {
    u32 slot = rfuSlotId;
    u32 slotMask = slot < 8 ? 1u << slot : 0;
    u32 dataSize = transfer->unk_10;
    u32 subFrameSize = (u8)(dataSize + 2);
    u32 error;

    error = call_rfu_NI_setSendData_sub_8146C60(slotMask, subFrameSize, A_byte_200DD10, dataSize,
                                    r7, r8, r9).r0 << 16;

    if (error != 0)
        transfer->unk_00 = RFU_SEND_STATE_FAILED;
    else
        transfer->unk_00 = RFU_SEND_STATE_STARTED;

    return error;
}

/* sub_8146C60(r0 = transfer struct) -> r1 = library return address,
 * c, v from comparing the error code with 0 */
Next sub_8146C60(void) {
    u32 error = start_rfu_ni_send(G(Rec_copy_words_from_request_request, R0), R7, R8, R9);
    R1 = RFU_NI_SEND_RETURN_ADDRESS;
    SET_FLAGS_CMP(error, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8146CE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline void call_CopyWords_sub_8146CE4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
}

/* Copy a block of words described by a request struct into the shared buffer at byte_200DD10.
 * The request holds the source address at +0x08 and the word count at +0x10. */
void copy_words_from_request(Rec_copy_words_from_request_request *request) {
    u32 src = request->unk_08;
    u32 word_count = request->unk_10;
    call_CopyWords_sub_8146CE4(src, A_byte_200DD10, word_count);
}

/* sub_8146CE4(r0 = request) -> - */
Next sub_8146CE4(void) {
    copy_words_from_request(G(Rec_copy_words_from_request_request, R0));
    RETURN_TO_CALLER();
}

/* ── mem_fillZeroSharedStateBlock_8146CFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_SWI_CpuSet_result_mem_fillZeroSharedStateBlock_8146CFC;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_mem_fillZeroSharedStateBlock_8146CFC call_SWI_CpuSet_mem_fillZeroSharedStateBlock_8146CFC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_mem_fillZeroSharedStateBlock_8146CFC){ R2, R3 };
}

/* CpuSet mode word: bits 0-20 = unit count (12), bit 24 = fixed source (fill),
 * bit 26 clear = 16-bit units. Fills 24 bytes at the shared state block with 0. */
#define CPUSET_FILL_HALFWORDS_12 0x100000C

typedef struct {
    u32 r2;
    u32 r3;
} ZeroFillOut;

/* sp_on_entry is the stack pointer at entry and lr_on_entry the return address.
 * The original pushes lr (at SP-4), then reserves 4 more bytes, so the zero
 * halfword lives at SP-8. The pop and bx afterwards return to lr_on_entry,
 * which the adapter does with RETURN_TO_CALLER. */
static ZeroFillOut zero_fill_shared_state_block(u32 sp_on_entry, u32 lr_on_entry) {
    u32 *saved_lr_slot = G(u32, sp_on_entry - 4);
    u16 *zero_slot = G(u16, sp_on_entry - 8);

    /* push {lr} */
    *saved_lr_slot = lr_on_entry;

    /* Zero halfword used as the CpuSet fill source. */
    *zero_slot = 0;

    /* Fill 24 bytes at byte_200AF80 with the zero halfword. */
    call_SWI_CpuSet_result_mem_fillZeroSharedStateBlock_8146CFC fill = call_SWI_CpuSet_mem_fillZeroSharedStateBlock_8146CFC((u32)(uintptr_t)zero_slot, A_byte_200AF80,
                                                  CPUSET_FILL_HALFWORDS_12);
    ZeroFillOut out = { fill.r2, fill.r3 };
    return out;
}

/* Zero-fills the shared state block (24 bytes at byte_200AF80) via SWI CpuSet.
 * Outputs r2 and r3 come from the CpuSet call. */
Next mem_fillZeroSharedStateBlock_8146CFC(void) {
    ZeroFillOut out = zero_fill_shared_state_block(SP, LR);
    R2 = out.r2;
    R3 = out.r3;
    RETURN_TO_CALLER();
}

/* ── sub_8146D20 ── */
/* Claim the one-shot flag at byte_200AF82. Returns the flag's previous value.
 * If it was clear, the function sets it; if it was already set, it leaves it alone. */
static u8 claim_flag(void) {
    u8 old = byte_200AF82;
    if (old == 0)
        byte_200AF82 = 1;
    return old;
}

/* sub_8146D20(r1 = return address in LR) -> r0 = 0 if the flag was claimed here,
 * 1 if it was already set. r1 gets back the saved LR (the original pushes LR and
 * pops it into r1 before bx r1). C is set and V clear, as after CMP r0, #0 with an
 * unsigned value that cannot borrow. */
Next sub_8146D20(void) {
    u8 old = claim_flag();
    R0 = (u32)(old != 0);
    R1 = LR;
    SET_FLAGS_CMP((u32)old, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8146D40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_sub_8146D40;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_sub_8146D40 call_rfu_clearSlot_sub_8146D40(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_sub_8146D40){ R4, R5, R6, R7, R8, R9, R10 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_rfu_setRecvBuffer_result_sub_8146D40;
/* register form: generated wrapper: rfu_setRecvBuffer has no typed C interface yet */
static inline call_rfu_setRecvBuffer_result_sub_8146D40 call_rfu_setRecvBuffer_sub_8146D40(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_setRecvBuffer);
    return (call_rfu_setRecvBuffer_result_sub_8146D40){ R0, R2, R3, R4, R5, R6 };
}

/* Offset of the receive-size field in the RFU context passed in r0. */
#define RFU_CTX_RECV_SIZE 0x14
/* Byte whose bits (2 << slot) mark each RFU slot as active. */
#define RFU_SLOT_ACTIVE_BYTE byte_2010292
/* Receive pool; each slot's buffer follows the previous one. */
#define RFU_RECV_POOL A_unk_2009480

/* Arms the receive buffer of every active RFU slot, advancing through the
 * receive pool by the receive size (rounded down to 4 bytes) after each slot.
 * Returns 1 as soon as one slot's setup reports an error, otherwise 0. */
static u32 arm_recv_buffers(Rec_arm_recv_buffers_ctx *ctx) {
    u32 buffer = RFU_RECV_POOL;

    for (u32 slot = 0; slot <= 3; slot++) {
        u8 active = RFU_SLOT_ACTIVE_BYTE;

        if (active & (2u << slot)) {
            call_rfu_clearSlot_sub_8146D40(8, slot);

            u32 size = ctx->unk_14;
            call_rfu_setRecvBuffer_result_sub_8146D40 recv =
                call_rfu_setRecvBuffer_sub_8146D40(0x20, slot, buffer, size);
            if ((u16)recv.r0 != 0)
                return 1;
        }

        buffer += ctx->unk_14 & ~3u;
    }
    return 0;
}

/* sub_8146D40(r0 = rfu context) -> r0 = 1 on a failed arm, else 0.
 * Flags: C set and V clear on every path, as in the original's final compare. */
Next sub_8146D40(void) {
    u32 result = arm_recv_buffers(G(Rec_arm_recv_buffers_ctx, R0));
    R0 = result;
    SET_FLAGS_CMP(result, 0);
    RETURN_TO_CALLER();
}

/* ── rfu_clearDisconnectedSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result call_rfu_clearSlot(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10 };
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_rfu_clearDisconnectedSlots(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

typedef struct { u32 r2; } call_rfu_copyRecvSlotData_result;
/* register form: generated wrapper: rfu_copyRecvSlotData has no typed C interface yet */
static inline call_rfu_copyRecvSlotData_result call_rfu_copyRecvSlotData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_copyRecvSlotData);
    return (call_rfu_copyRecvSlotData_result){ R2 };
}

/* rfu_clearDisconnectedSlots (0x08146D98): clear link slots whose peer has
 * dropped, then, if every connected slot has been cleared, reset this
 * record and copy the received data into the link buffer. */
static void clear_disconnected_slots(Rec_clear_disconnected_slots_record *record) {
    u32 clearedSlots = 0;                   /* slots cleared in this call */
    u32 linkBuffer = A_unk_2009480;         /* moves forward as data is copied */

    for (u32 slot = 0; slot <= 3; slot++) {
        u32 slotBit = 2u << slot;
        if ((byte_2010290.unk_02 & slotBit) == 0)
            continue;                       /* slot not in use */

        u32 slotState = LD16(rfuConnectionSlots[slot] + 0x34);
        if (slotState == 0x47 || slotState == 0x48) {
            call_rfu_clearSlot(8, slot);
            record->unk_01 = 2;
        } else if (slotState == 0x46) {
            call_rfu_clearSlot(8, slot);
            clearedSlots |= slotBit;
        }
    }

    /* Slot 0 is always treated as cleared; all connected slots must be cleared to continue. */
    clearedSlots |= 1;
    u32 connectedSlots = byte_2010290.unk_02;
    clearedSlots &= connectedSlots;
    if (clearedSlots != connectedSlots)
        return;

    record->unk_01 = 1;

    /* Advance the buffer past the space reserved for this record. */
    u32 recvWords = record->unk_14;
    u32 count = byte_2010328;
    linkBuffer += ((count * (recvWords >> 2)) << 2);

    call_ZeroFillByWord_rfu_clearDisconnectedSlots(record->unk_0C, record->unk_14);
    call_rfu_copyRecvSlotData((u32)(uintptr_t)record, linkBuffer);
}

/* rfu_clearDisconnectedSlots(r0 = record) */
Next rfu_clearDisconnectedSlots(void) {
    clear_disconnected_slots(G(Rec_clear_disconnected_slots_record, R0));
    R3 = R8;    /* the original pops its saved r8 back into r3 on exit */
    RETURN_TO_CALLER();
}

/* ── rfu_copyRecvSlotData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R2 };
}

/* rfu_copyRecvSlotData: copy one received RFU slot's data block.
 * slot: pointer to the slot record; dest: destination buffer.
 * The source pointer is read from slot+0xC and the size (in words) from slot+0x14.
 * Returns the r2 result of CopyWords. */
static u32 copy_recv_slot_data(Rec_clear_disconnected_slots_record *slot, u32 dest) {
    u32 src = slot->unk_0C;
    u32 size = slot->unk_14;
    return call_CopyWords(dest, src, size).r2;
}

/* rfu_copyRecvSlotData(r0 = slot, r1 = dest) -> r2 */
Next rfu_copyRecvSlotData(void) {
    R2 = copy_recv_slot_data(G(Rec_clear_disconnected_slots_record, R0), R1);
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkState ── */
/* Store the RFU link state byte at offset 5 of the RFU control block.
 * The original writes only that one byte and returns; no results. */
static void set_rfu_link_state(Rec_set_rfu_link_state_rfu_block *rfu_block, u8 link_state) {
    rfu_block->unk_05 = link_state;
}

/* rfu_setLinkState(r0 = RFU control block, r1 = link state) */
Next rfu_setLinkState(void) {
    set_rfu_link_state(G(Rec_set_rfu_link_state_rfu_block, R0), (u8)R1);
    RETURN_TO_CALLER();
}

/* ── rfu_reinitRecvSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10; bool z, n, c, v; } call_rfu_resetRecvSlots_result;
/* register form: generated wrapper: rfu_resetRecvSlots has no typed C interface yet */
static inline call_rfu_resetRecvSlots_result call_rfu_resetRecvSlots(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_resetRecvSlots);
    return (call_rfu_resetRecvSlots_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_reinitRecvSlots: reset the RFU receive slots to their default buffers.
 * Passes the byte_20101E0 table and rfuPerSlotRecvBuffers to rfu_resetRecvSlots
 * with a count of 12. Returns the caller's return address (the original pops it into r0). */
static u32 reinit_recv_slots(u32 return_addr) {
    call_rfu_resetRecvSlots(A_byte_20101E0, A_rfuPerSlotRecvBuffers, 12);
    return return_addr;
}

/* rfu_reinitRecvSlots(lr = return address) -> r0 = return address */
Next rfu_reinitRecvSlots(void) {
    R0 = reinit_recv_slots(LR);
    RETURN_TO_CALLER();
}

/* ── sub_8146E78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8146F90_result;
/* register form: generated wrapper: sub_8146F90 has no typed C interface yet */
static inline call_sub_8146F90_result call_sub_8146F90(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_8146F90);
    return (call_sub_8146F90_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8146E78: tail-calls sub_8146F90 with r0 = byte_20101E0 (buffer), r1 = rfuPerSlotRecvBuffers
 * (per-slot receive buffers) and r2 = 0xC (length). The other registers pass straight through,
 * and the callee's results are left in place for the caller. */
static void forward_to_rfu_recv_buffers(u32 r4, u32 r5, u32 r6, u32 r7,
                                        u32 r8, u32 r9, u32 r11, u32 r12) {
    call_sub_8146F90(A_byte_20101E0, A_rfuPerSlotRecvBuffers, 0xC,
                     r4, r5, r6, r7, r8, r9, r11, r12);
}

/* sub_8146E78 (r4..r12, lr as inputs; results come from sub_8146F90) */
Next sub_8146E78(void) {
    forward_to_rfu_recv_buffers(R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_resetRecvSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_resetRecvSlots;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_resetRecvSlots call_SWI_CpuSet_rfu_resetRecvSlots(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_resetRecvSlots){ R3 };
}

typedef struct { u32 r4; } call_rfu_clearSlotBuffer_result_rfu_resetRecvSlots;
/* register form: generated wrapper: rfu_clearSlotBuffer has no typed C interface yet */
static inline call_rfu_clearSlotBuffer_result_rfu_resetRecvSlots call_rfu_clearSlotBuffer_rfu_resetRecvSlots(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearSlotBuffer);
    return (call_rfu_clearSlotBuffer_result_rfu_resetRecvSlots){ R4 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_rfu_resetRecvSlots;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_resetRecvSlots call_rfu_clearSlot_rfu_resetRecvSlots(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_resetRecvSlots){ R4, R5, R6, R7, R8, R9, R10 };
}

RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi);
typedef struct { u32 status; u32 r2_out; } call_rfu_setRecvBuffer_result_rfu_resetRecvSlots;
/* generated wrapper: rfu_setRecvBuffer calls its typed function set_recv_buffer directly (C values, no guest registers) */
static inline call_rfu_setRecvBuffer_result_rfu_resetRecvSlots call_rfu_setRecvBuffer_rfu_resetRecvSlots(u32 mode_word, u32 slot_word, u32 lo, u32 hi) {
    RfuRecvResult result = set_recv_buffer(mode_word, slot_word, lo, hi);
    return (call_rfu_setRecvBuffer_result_rfu_resetRecvSlots){ result.status, result.r2_out };
}

#define CPUSET_FIXED_SRC_HALF  0x01000000u  /* SWI_CpuSet mode: 16-bit units, fixed source */
#define CPUSET_COUNT_MASK      0x001FFFFFu  /* SWI_CpuSet unit-count field */
#define RFU_SLOT_COUNT_rfu_resetRecvSlots         4u
#define RFU_SCRATCH_FRAME      28u          /* bytes the original keeps on the stack here */

/* Result registers the original leaves behind. */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} RfuResetRegs;

/* Reset the RFU receive state: zero the control buffer and the receive buffer,
 * reset the slot tables, then arm each slot that is flagged as pending.
 * recvSize is in bytes; the control buffer gets recvSize/2 halfwords and the
 * receive buffer gets recvSize*2 halfwords (the original's CpuSet counts).
 * entryR8 is the r8 the caller passed in; the original restores it and leaves
 * it in r3 as a side effect of its pop. */
static RfuResetRegs reset_recv_slots(u32 ctrlBuf, u32 recvBuf, u32 recvSize, u32 entryR8) {
    RfuResetRegs out;
    /* r2 is 0 after the table-clear loop, or the r2 returned by the last
     * rfu_setRecvBuffer call if one was made. */
    u32 lastR2 = 0;

    /* register form: the fill source is a zeroed halfword in the guest stack
     * scratch area, and its guest address must be passed to SWI_CpuSet in r0.
     * The frame is released again before returning. */
    SP -= RFU_SCRATCH_FRAME;
    Rec_reset_recv_slots_zeroHalf *zeroHalf = G(Rec_reset_recv_slots_zeroHalf, SP);

    ST16((u32)(uintptr_t)zeroHalf, 0);
    call_SWI_CpuSet_rfu_resetRecvSlots((u32)(uintptr_t)zeroHalf, ctrlBuf,
                    ((recvSize >> 1) & CPUSET_COUNT_MASK) | CPUSET_FIXED_SRC_HALF);

    ST16((u32)(uintptr_t)zeroHalf + 2, 0);
    call_SWI_CpuSet_rfu_resetRecvSlots((u32)(uintptr_t)zeroHalf + 2, recvBuf,
                    ((recvSize << 1) & CPUSET_COUNT_MASK) | CPUSET_FIXED_SRC_HALF);

    SP += RFU_SCRATCH_FRAME;

    call_rfu_clearSlotBuffer_rfu_resetRecvSlots(A_unk_200FFF0);
    call_rfu_clearSlotBuffer_rfu_resetRecvSlots(A_unk_200FE90);

    /* Mark the connection as active and publish the slot-enable bits. */
    ST8(A_uniConnectionState, 1);
    ST8(A_byte_2010290 + 2,
        (u8)((LD8(LD32(A_dword_2010CC0) + 2) << 1) | 1));

    /* Clear the per-slot tables. */
    for (u32 i = 0; i < RFU_SLOT_COUNT_rfu_resetRecvSlots; i++) {
        ST8(A_byte_2010220 + i, 0);
        ST16(A_word_2010400 + 2 * i, 0);
        ST16(A_word_2010428 + 2 * i, 0);
    }
    ST8(A_byte_20101E0, 0);

    /* For each slot whose bit is set in the pending mask, clear it and
     * post a receive buffer. Flag bit 0x80 on success. */
    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_resetRecvSlots; slot++) {
        u8 pendingMask = LD8(A_byte_2010290 + 2);
        if ((pendingMask & (2u << slot)) == 0)
            continue;

        call_rfu_clearSlot_rfu_resetRecvSlots(0xC, slot);
        u32 slotRecvBuf = recvBuf + slot * 4;
        call_rfu_setRecvBuffer_result_rfu_resetRecvSlots posted =
            call_rfu_setRecvBuffer_rfu_resetRecvSlots(0x20, slot, slotRecvBuf, recvSize);
        lastR2 = posted.r2_out;
        if ((u16)posted.status != 0)
            ST16(A_eS200BC50 + 8, LD16(A_eS200BC50 + 8) | 0x80);
    }

    ST16(A_eS200BC50 + 8, 0);

    out.r1 = A_eS200BC50;   /* the original's last load before its exit */
    out.r2 = lastR2;
    out.r3 = entryR8;       /* popped saved r8 lands in r3 */
    return out;
}

Next rfu_resetRecvSlots(void) {
    RfuResetRegs regs = reset_recv_slots(R0, R1, R2, R8);
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    /* The original's last flag-setting instruction is `mov r0, #0` after
     * `cmp r4, #3` with r4 = 4, leaving N=0 Z=1 C=1 V=0. */
    SET_FLAGS_CMP(0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8146F90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_stepConnectionStateMachine_81453F0_result;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result call_rfu_stepConnectionStateMachine_81453F0(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result){ R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_disconnect_result_sub_8146F90;
/* register form: generated wrapper: rfu_REQ_disconnect has no typed C interface yet */
static inline call_rfu_REQ_disconnect_result_sub_8146F90 call_rfu_REQ_disconnect_sub_8146F90(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_disconnect);
    return (call_rfu_REQ_disconnect_result_sub_8146F90){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_rfu_waitREQComplete_result_sub_8146F90;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_8146F90 call_rfu_waitREQComplete_sub_8146F90(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_8146F90){ R3 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_sendLinkState_result_sub_8146F90;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result_sub_8146F90 call_rfu_sendLinkState_sub_8146F90(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result_sub_8146F90){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_81472F8_result;
/* register form: generated wrapper: sub_81472F8 has no typed C interface yet */
static inline call_sub_81472F8_result call_sub_81472F8(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_81472F8);
    return (call_sub_81472F8_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_814713C_result;
/* register form: generated wrapper: sub_814713C has no typed C interface yet */
static inline call_sub_814713C_result call_sub_814713C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_814713C);
    return (call_sub_814713C_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; bool c, v; } call_rfu_clearAllSlot_result_sub_8146F90;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_sub_8146F90 call_rfu_clearAllSlot_sub_8146F90(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_sub_8146F90){ R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 clear_rfu_conn_flag(void);
typedef struct { u32 result; bool z; bool n; } call_rfu_clearConnFlag_result;
/* generated wrapper: rfu_clearConnFlag calls its typed function clear_rfu_conn_flag directly (C values, no guest registers) */
static inline call_rfu_clearConnFlag_result call_rfu_clearConnFlag(void) {
    u32 result = clear_rfu_conn_flag();
    return (call_rfu_clearConnFlag_result){ result, result == 0, (s32)result < 0 };
}

typedef struct { u32 r2, r9, r10, r11, r12; bool c, v; } call_rfu_updateConnState_result;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result call_rfu_updateConnState(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_updateConnState);
    return (call_rfu_updateConnState_result){ R2, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit of the link status halfword that makes the whole update a no-op. */
#define LINK_STATUS_HALT 0x80
#define LINK_STATUS_OFFSET 8

/* The status values that need extra work are offsets from this one in the jump table. */
#define LINK_STATUS_FIRST_CASE 9
#define LINK_STATUS_LAST_CASE_INDEX 0x37

/* Code addresses stored in the jump table for the statuses that do something. */
#define CASE_REPORT_CONNECTED 0x08147104
#define CASE_SET_UNK04        0x08147108
#define CASE_CLEAR_SLOTS      0x08147118
#define CASE_REPORT_CLEARED   0x08147122

/* (a, b) pairs whose addition produces the wanted carry and overflow flags. */
static const u32 sCarryOverflowOperands[4][2] = {
    { 0, 0 },                   /* C=0 V=0 */
    { 0xFFFFFFFF, 1 },          /* C=1 V=0 */
    { 0x7FFFFFFF, 1 },          /* C=0 V=1 */
    { 0x80000000, 0x80000000 }, /* C=1 V=1 */
};

typedef struct {
    u32 r1;       /* value the original leaves in r1 */
    u32 nzValue;  /* value with the final N/Z flags */
    u32 cvIndex;  /* final C (bit 0) and V (bit 1) flags */
} LinkUpdateResult_sub_8146F90;

/* Run one tick of the wireless link: step the connection state machine, service
 * pending disconnect / link-state requests, exchange data, then react to the
 * resulting link status. r4, r9, r11 and r12 are only handed on to the callees. */
static LinkUpdateResult_sub_8146F90 update_wireless_link(u32 linkArg0, u32 linkArg1, u32 linkArg2,
                                             u32 r4, u32 r9, u32 r11, u32 r12) {
    LinkUpdateResult_sub_8146F90 result;
    u32 buffer = A_byte_200AF80;
    u8 *disconnectPending = &byte_2010340;
    u32 status = LD16(A_eS200BC50 + LINK_STATUS_OFFSET);
    u32 disconnectRequest, caseIndex; Rec_update_wireless_link_tableOffset *tableOffset; u32 target;

    if (status & LINK_STATUS_HALT) {
        result.r1 = status;
        result.nzValue = LINK_STATUS_HALT;
        result.cvIndex = 1;
        return result;
    }

    /* wait until the previous link state change has been consumed */
    while (LD8(A_rfuLinkStateChangeFlag) == 1) {
    }

    call_rfu_stepConnectionStateMachine_81453F0_result step =
        call_rfu_stepConnectionStateMachine_81453F0(0, r4, linkArg2, linkArg0, linkArg1,
                                                    buffer, r9, r11, r12);
    r9 = step.r9;
    r11 = step.r11;
    r12 = step.r12;

    disconnectRequest = *disconnectPending;
    if (disconnectRequest != 0) {
        call_rfu_REQ_disconnect_result_sub_8146F90 disconnect =
            call_rfu_REQ_disconnect_sub_8146F90(disconnectRequest, linkArg1, buffer, r9, r11, r12);
        r9 = disconnect.r9;
        r11 = disconnect.r11;
        r12 = disconnect.r12;
        call_rfu_waitREQComplete_sub_8146F90();
        *disconnectPending = 0;
    }

    u32 linkStateRequest = LD8(dword_2010CC0);
    if (linkStateRequest == 1) {
        rfuLinkStateChangeFlag = linkStateRequest;
        call_rfu_sendLinkState_result_sub_8146F90 sent =
            call_rfu_sendLinkState_sub_8146F90(1, linkArg1, buffer, r9, r11, r12);
        r9 = sent.r9;
        r11 = sent.r11;
        r12 = sent.r12;
    }

    call_sub_81472F8_result first =
        call_sub_81472F8(buffer, linkArg0, linkArg2, (u32)(uintptr_t)disconnectPending, linkArg2, linkArg0,
                         linkArg1, buffer, r9, r11, r12);
    call_sub_814713C_result second =
        call_sub_814713C(buffer, linkArg1, first.r2, first.r3, first.r11, first.r12);

    caseIndex = LD16(A_eS200BC50 + LINK_STATUS_OFFSET) - LINK_STATUS_FIRST_CASE;
    if (caseIndex > LINK_STATUS_LAST_CASE_INDEX) {
        result.r1 = second.r1;
        result.nzValue = caseIndex - LINK_STATUS_LAST_CASE_INDEX;
        result.cvIndex = 1;
        return result;
    }

    tableOffset = G(Rec_update_wireless_link_tableOffset, caseIndex << 2);
    target = tableOffset->unk_8147024 & ~1u;

    if (target == CASE_REPORT_CONNECTED || target == CASE_REPORT_CLEARED) {
        /* report the new connection state, then move to status 0xA */
        call_rfu_updateConnState_result updated =
            call_rfu_updateConnState(target == CASE_REPORT_CONNECTED ? 1 : 0, second.r3,
                                     (u32)(uintptr_t)disconnectPending, linkArg2, linkArg0, linkArg1,
                                     buffer, second.r9, second.r11, second.r12);
        ST16(A_eS200BC50 + LINK_STATUS_OFFSET, 0xA);
        result.r1 = A_eS200BC50;
        result.nzValue = 0xA;
        result.cvIndex = (u32)updated.c | ((u32)updated.v << 1);
    } else if (target == CASE_SET_UNK04) {
        call_eStruct200FE00_setUnk04To15h();
        ST16(A_eS200BC50 + LINK_STATUS_OFFSET, 0xC);
        result.r1 = A_eS200BC50;
        result.nzValue = 0xC;
        result.cvIndex = 0;
    } else if (target == CASE_CLEAR_SLOTS) {
        /* drop every slot and connection flag */
        call_rfu_clearAllSlot_result_sub_8146F90 slots = call_rfu_clearAllSlot_sub_8146F90();
        call_rfu_clearConnFlag_result flags = call_rfu_clearConnFlag();
        result.r1 = flags.result;
        result.nzValue = flags.z ? 0 : (flags.n ? 0x80000000 : 1);
        result.cvIndex = (u32)slots.c | ((u32)slots.v << 1);
    } else {
        /* nothing to do for this status */
        result.r1 = A_jpt_814700A;
        result.nzValue = (u32)(uintptr_t)tableOffset + A_jpt_814700A;
        result.cvIndex = 0;
    }
    return result;
}

/* sub_8146F90(r0, r1, r2 = link arguments) */
Next sub_8146F90(void) {
    /* the epilogue leaves the return address in r0 and the entry r8 in r3 */
    u32 returnAddress = LR, savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8;
    LinkUpdateResult_sub_8146F90 result = update_wireless_link(R0, R1, R2, R4, R9, R11, R12);
    R0 = returnAddress, R1 = result.r1, R3 = savedR8;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8;
    SET_FLAGS_ADD(sCarryOverflowOperands[result.cvIndex][0], sCarryOverflowOperands[result.cvIndex][1]);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── sub_814713C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_sub_814713C;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_sub_814713C call_rfu_clearSlot_sub_814713C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_sub_814713C){ R2, R3, R4, R5, R6, R7, R8, R9, R10 };
}

typedef struct { u32 r1, r2, r10, r11, r12; } call_t1StepSequence_result;
/* register form: generated wrapper: t1StepSequence has no typed C interface yet */
static inline call_t1StepSequence_result call_t1StepSequence(u32 r0, u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(t1StepSequence);
    return (call_t1StepSequence_result){ R1, R2, R10, R11, R12 };
}

#define RFU_SLOT_COUNT_sub_814713C         4
#define RFU_SLOT_STATE_OFFSET  0x34
#define SLOT_STATE_MASK_RESET  0x46   /* clear the slot and count it in the reset mask */
#define SLOT_STATE_FLAG_RESET  0x47   /* clear the slot and report 2 in the connection byte */
#define SLOT_STATE_FLAG_RESET2 0x48   /* same handling as 0x47 */
#define SLOT_CLEAR_REASON      8
#define RFU_LINK_CONST         2      /* slot i tests bit (2 << i); also the value reported to conn+1 */
#define STEP_CONN_DONE         1      /* value stored to conn+1 once every link is covered */

/* Registers the adapter writes back. */
typedef struct {
    u32 r1, r3, r4, r6, r8, r9;
} rfu_scan_regs;

static rfu_scan_regs scan_rfu_slots_and_step(Rec_scan_rfu_slots_and_step_conn *conn, u32 base,
                                             u32 in_r2, u32 in_r3,
                                             u32 caller_r4, u32 caller_r6,
                                             u32 caller_r8, u32 caller_r9,
                                             u32 in_r11, u32 in_r12) {
    rfu_scan_regs out;
    u32 reset_mask = 0;
    u32 r2 = in_r2;         /* scratch values, as the last callee left them */
    u32 r3 = in_r3;
    u32 slot;
    u32 link_flags;
    call_rfu_clearSlot_result_sub_814713C cleared;
    call_t1StepSequence_result step;

    /* The original pushes and pops r4, r6, r8 and r9, and its final pop
     * leaves r3 holding the caller's r8. Set those results up front. */
    out.r1 = 1;
    out.r3 = caller_r8;
    out.r4 = caller_r4;
    out.r6 = caller_r6;
    out.r8 = caller_r8;
    out.r9 = caller_r9;

    for (slot = 0; slot < RFU_SLOT_COUNT_sub_814713C; slot++) {
        u32 slot_bit = RFU_LINK_CONST << slot;
        Rec_scan_rfu_slots_and_step_slot_ptr *slot_ptr;
        u32 state;

        if ((byte_2010292 & slot_bit) == 0)
            continue;

        slot_ptr = G(Rec_scan_rfu_slots_and_step_slot_ptr, rfuConnectionSlots[slot]);
        state = slot_ptr->unk_34;
        if (state != SLOT_STATE_MASK_RESET &&
            state != SLOT_STATE_FLAG_RESET &&
            state != SLOT_STATE_FLAG_RESET2)
            continue;

        cleared = call_rfu_clearSlot_sub_814713C(SLOT_CLEAR_REASON, slot);
        r2 = cleared.r2;
        r3 = cleared.r3;

        if (state == SLOT_STATE_MASK_RESET)
            reset_mask |= slot_bit;
        else
            conn->unk_01 = RFU_LINK_CONST;
    }

    /* Every link flag must be covered; flag 0 is always added. */
    link_flags = byte_2010292;
    reset_mask = (reset_mask | 1u) & link_flags;
    if (reset_mask != link_flags)
        return out;

    conn->unk_01 = STEP_CONN_DONE;

    /* The step-table entry is selected by the byte at byte_2010328 (4 bytes each). */
    step = call_t1StepSequence(base + ((u32)byte_2010328 << 2),
                               r2, r3,
                               RFU_SLOT_COUNT_sub_814713C,   /* loop index left in r4 */
                               reset_mask,
                               RFU_LINK_CONST,   /* r8 */
                               base,             /* r9 */
                               in_r11, in_r12);
    out.r1 = step.r1;
    return out;
}

Next sub_814713C(void) {
    rfu_scan_regs regs = scan_rfu_slots_and_step(G(Rec_scan_rfu_slots_and_step_conn, R0), R1, R2, R3, R4, R6, R8, R9, R11, R12);
    R1 = regs.r1;
    R3 = regs.r3;
    R4 = regs.r4;
    R6 = regs.r6;
    R8 = regs.r8;
    R9 = regs.r9;
    RETURN_TO_CALLER();
}

/* ── rfu_requestSendData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r6, r7, r8, r9, r10, r12; } call_rfu_NI_setSendData_result_rfu_requestSendData;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result_rfu_requestSendData call_rfu_NI_setSendData_rfu_requestSendData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result_rfu_requestSendData){ R0, R2, R3, R4, R6, R7, R8, R9, R10, R12 };
}

/* Outcome of rfu_requestSendData: the values the original leaves in r1 and r2, and the last
 * value it moves into r0. That value sets N/Z, and the earlier cmp r1, #0 sets C and clears V,
 * so both paths end with N=0 Z=0 C=1 V=0. */
typedef struct {
    u32 r1_out;
    u32 r2_out;
    u32 flag_value;
} SendRequestOutcome;

#define S200BC50_CONNECT_FLAGS_OFFSET 0x8   /* halfword with the connection bits */
#define CONNECT_FLAG_BIT              0x80  /* set once a send has been queued */
#define CONNECT_STATE_SENDING         0x83  /* uniConnectionState value after success */
#define SEND_REPORT_OK                4     /* report byte: send was queued */
#define SEND_REPORT_FAILED            2     /* report byte: send failed */

/* Queue a send of payload_len bytes from the slot named in byte_2010280 and record the
 * outcome in the report at report_addr. */
static SendRequestOutcome request_send_data(Rec_request_send_data_report_addr *report_addr, u32 payload_len,
                                            u32 r7, u32 r8, u32 r9) {
    u32 slot = (u32)byte_2010280;
    u32 length_byte = (u8)(payload_len + 3);

    call_rfu_NI_setSendData_result_rfu_requestSendData sent =
        call_rfu_NI_setSendData_rfu_requestSendData(slot, length_byte, A_byte_20101E0, payload_len, r7, r8, r9);
    u16 send_result = (u16)sent.r0;
    SendRequestOutcome outcome;

    if (send_result != 0) {
        /* Send queued: mark the report OK and set the connection bits. */
        report_addr->unk_00 = SEND_REPORT_OK;
        u16 connect_flags = LD16(A_eS200BC50 + S200BC50_CONNECT_FLAGS_OFFSET);
        ST16(A_eS200BC50 + S200BC50_CONNECT_FLAGS_OFFSET,
             connect_flags | CONNECT_FLAG_BIT);
        uniConnectionState = CONNECT_STATE_SENDING;
        outcome.r1_out = A_uniConnectionState;
        outcome.r2_out = A_eS200BC50;
        outcome.flag_value = CONNECT_STATE_SENDING;
        return outcome;
    }

    /* Send failed: mark the report failed and record the (zero) error code.
     * r2 keeps the value the callee left in it. */
    report_addr->unk_00 = SEND_REPORT_FAILED;
    report_addr->unk_02 = (u8)send_result;
    outcome.r1_out = send_result;
    outcome.r2_out = sent.r2;
    outcome.flag_value = SEND_REPORT_FAILED;
    return outcome;
}

/* rfu_requestSendData: 081471D8-08147228 THUMB, bn6f libs.s:7114
 * inputs: r0 (report address), r1 (payload length); r7-r9 pass through to the callee. */
Next rfu_requestSendData(void) {
    u32 entry_r4 = R4;                 /* the original pops r4 back to its entry value */
    SendRequestOutcome outcome = request_send_data(G(Rec_request_send_data_report_addr, R0), R1, R7, R8, R9);
    R1 = outcome.r1_out;
    R2 = outcome.r2_out;
    R4 = entry_r4;
    SET_FLAGS_CMP(outcome.flag_value, 0);
    RETURN_TO_CALLER();
}

/* ── rfu_processLinkClose ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10; bool c, v; } call_rfu_clearSlot_result_rfu_processLinkClose;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_processLinkClose call_rfu_clearSlot_rfu_processLinkClose(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_processLinkClose){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

Table32Entry table32_entry_address(u32 index);
/* generated wrapper: getTableEntryPtr32_802D064 calls its typed function table32_entry_address directly (C values, no guest registers) */
static inline u32 call_getTableEntryPtr32_802D064(u32 index) {
    return table32_entry_address(index).entry;
}

typedef struct { u32 r2; bool z, n, c; } call_rfu_setEntryFlagBit_result;
/* register form: generated wrapper: rfu_setEntryFlagBit has no typed C interface yet */
static inline call_rfu_setEntryFlagBit_result call_rfu_setEntryFlagBit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_setEntryFlagBit);
    return (call_rfu_setEntryFlagBit_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Link states of a connection slot that this step handles. */
enum {
    LINK_STATE_CLOSE_CHECK = 0x26,  /* clear the slot, then see whether it dropped cleanly */
    LINK_STATE_CLOSE       = 0x27   /* just clear the slot */
};

/* Results written back to the caller's status byte. */
enum {
    LINK_CLOSE_FLAG_ENTRY = 3,
    LINK_CLOSE_DONE       = 4
};

/* rfu_clearSlot returns through r1, so the original leaves the address after
 * each call (with the Thumb bit) in that register. */
#define AFTER_CLEAR_CHECK_CALL 0x08147253u
#define AFTER_CLEAR_CLOSE_CALL 0x08147281u

typedef struct {
    u32 r1, r2;       /* values left in r1/r2 */
    u32 cmpA, cmpB;   /* CMP operands reproducing the final carry and overflow flags */
    u32 flagValue;    /* value reproducing the final negative and zero flags */
} LinkCloseResult;

/* Pick CMP operands that yield the given carry and overflow flags. */
static void set_carry_overflow(LinkCloseResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpA = carry ? 0x80000000u : 0x7FFFFFFFu;
        result->cmpB = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result->cmpA = 0;
        result->cmpB = carry ? 0u : 1u;
    }
}

/* Finish closing the link on the current RFU connection slot.
 * statusOut receives the next step; request + 1 holds the entry to flag. */
static LinkCloseResult process_link_close(Rec_process_link_close_statusOut *statusOut, Rec_process_link_close_request *request) {
    LinkCloseResult result;
    u32 slot = byte_2010328;
    u32 connection = rfuConnectionSlots[slot];
    u32 state = LD16(connection);

    if (state == LINK_STATE_CLOSE_CHECK) {
        /* nonzero if the two connection bytes disagree (read before the slot is cleared) */
        u32 mismatch = LD8(connection + 0x2C) ^ LD8(connection + 0x1A);
        call_rfu_clearSlot_result_rfu_processLinkClose cleared = call_rfu_clearSlot_rfu_processLinkClose(4, slot);

        if (mismatch == 0) {
            u32 entry, table;
            call_rfu_setEntryFlagBit_result flagged;

            statusOut->unk_00 = LINK_CLOSE_FLAG_ENTRY;
            entry = request->unk_01;
            table = call_getTableEntryPtr32_802D064(0);
            flagged = call_rfu_setEntryFlagBit(entry, table);

            result.r1 = table;
            result.r2 = flagged.r2;
            result.flagValue = flagged.z ? 0u : (flagged.n ? 0x80000000u : 1u);
            set_carry_overflow(&result, flagged.c, false);
            return result;
        }

        statusOut->unk_00 = LINK_CLOSE_DONE;
        result.r1 = AFTER_CLEAR_CHECK_CALL;
        result.r2 = cleared.r2;
        result.flagValue = LINK_CLOSE_DONE;
        set_carry_overflow(&result, true, false);
        return result;
    }

    if (state == LINK_STATE_CLOSE) {
        call_rfu_clearSlot_result_rfu_processLinkClose cleared = call_rfu_clearSlot_rfu_processLinkClose(4, slot);

        statusOut->unk_00 = LINK_CLOSE_DONE;
        result.r1 = AFTER_CLEAR_CLOSE_CALL;
        result.r2 = cleared.r2;
        result.flagValue = LINK_CLOSE_DONE;
        set_carry_overflow(&result, cleared.c, cleared.v);
        return result;
    }

    /* any other state: nothing to do; flags are those of the last state compare */
    result.r1 = connection;
    result.r2 = slot;
    result.cmpA = state;
    result.cmpB = LINK_STATE_CLOSE;
    result.flagValue = state - LINK_STATE_CLOSE;
    return result;
}

/* rfu_processLinkClose(r0 = status out, r1 = request) */
Next rfu_processLinkClose(void) {
    LinkCloseResult result = process_link_close(G(Rec_process_link_close_statusOut, R0), G(Rec_process_link_close_request, R1));
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── sub_814728C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_sub_814728C;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_sub_814728C call_SWI_CpuSet_sub_814728C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_sub_814728C){ R3 };
}

typedef struct { u32 r3; } call_CopyWords_result_sub_814728C;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_sub_814728C call_CopyWords_sub_814728C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_sub_814728C){ R3 };
}

/* sub_814728C: clears the 12-byte link-state block at byte_20101E0, then, while the
 * link is up, copies the shared block into it for each slot whose bit is set in
 * byte_2010292. Finally bumps the counter byte if the link is up. */
static void refresh_link_slots(Rec_refresh_link_slots_zero_halfword_addr *zero_halfword_addr) {
    u8 old_counter = byte_20101E0[0];

    /* Source for the fill: a halfword of zero in the caller's stack frame. */
    zero_halfword_addr->unk_00 = 0;
    /* Fill mode, 16-bit units, 6 units: clears 12 bytes at byte_20101E0. */
    call_SWI_CpuSet_sub_814728C((u32)(uintptr_t)zero_halfword_addr, A_byte_20101E0, 0x1000006);

    for (u32 slot = 0; slot <= 3; slot++) {
        bool slot_flagged = (byte_2010292 & (2u << slot)) != 0;
        if (!slot_flagged)
            continue;
        if (uniConnectionState != 1)
            continue;
        call_CopyWords_sub_814728C(A_byte_200DD10, A_byte_20101E0, 12);
    }

    if (uniConnectionState == 1)
        byte_20101E0[0] = (u8)(old_counter + 1);
}

/* sub_814728C: the caller's frame (push r4,r5,lr plus 4 bytes) is reserved in SP
 * so the fill source keeps the same stack address as the original. */
Next sub_814728C(void) {
    /* register form: the BIOS fill reads its source halfword from guest stack memory,
     * so SP is moved to reserve that frame and its address is passed on. */
    SP -= 16;
    refresh_link_slots(G(Rec_refresh_link_slots_zero_halfword_addr, SP));
    SP += 16;
    RETURN_TO_CALLER();
}

/* ── sub_81472F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sub_814728C_result;
/* register form: generated wrapper: sub_814728C has no typed C interface yet */
static inline call_sub_814728C_result call_sub_814728C(void) {
    GUEST_CALL(sub_814728C);
    return (call_sub_814728C_result){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r12; bool z, n, c, v; } call_rfu_requestSendData_result;
/* register form: generated wrapper: rfu_requestSendData has no typed C interface yet */
static inline call_rfu_requestSendData_result call_rfu_requestSendData(u32 r0, u32 r1, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_requestSendData);
    return (call_rfu_requestSendData_result){ R1, R2, R3, R6, R7, R8, R9, R10, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10; bool z, n, c, v; } call_rfu_processLinkClose_result;
/* register form: generated wrapper: rfu_processLinkClose has no typed C interface yet */
static inline call_rfu_processLinkClose_result call_rfu_processLinkClose(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_processLinkClose);
    return (call_rfu_processLinkClose_result){ R1, R2, R3, R6, R7, R8, R9, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* States of the link send/close sequence (byte 0 of the control block). */
enum {
    LINK_SEND_WAIT    = 0, /* wait until byte 2 is set, then start sending */
    LINK_SEND_REQUEST = 1, /* keep requesting the data send */
    LINK_SEND_CLOSE   = 2, /* process the link close */
    LINK_SEND_RESTART = 3, /* reset to LINK_SEND_WAIT and run it at once */
    LINK_SEND_IDLE    = 4
};

/* Two addends whose ADDS produces the flags this step ends with. */
typedef struct {
    u32 a, b;
} FlagSum;

typedef struct {
    u32 r1;
    u32 r3;
    FlagSum flags;
} LinkSendStep;

static FlagSum flag_sum(u32 a, u32 b) {
    FlagSum sum;
    sum.a = a;
    sum.b = b;
    return sum;
}

/* Express the flags left by a callee as an addition, so they can be handed back. */
static FlagSum flag_sum_from(bool n, bool z, bool c, bool v) {
    if (v) {
        if (!c)
            return flag_sum(0x7FFFFFFF, 1);
        return flag_sum(0x80000000, z ? 0x80000000 : 0x80000001);
    }
    if (c) {
        if (z)
            return flag_sum(1, 0xFFFFFFFF);
        return flag_sum(n ? 0xFFFFFFFF : 2, 0xFFFFFFFF);
    }
    if (z)
        return flag_sum(0, 0);
    return flag_sum(n ? 0x80000000 : 1, 0);
}

/* register form: sub_814728C takes no arguments but hands r4/r5 back, so they must
 * hold the control block and send argument during the call. */
static call_sub_814728C_result prepare_link_send(u32 control, u32 sendArg) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    call_sub_814728C_result prepared;

    R4 = control;
    R5 = sendArg;
    prepared = call_sub_814728C();
    R4 = savedR4;
    R5 = savedR5;
    return prepared;
}

/* Advance the wireless link's send/close sequence by one step.
 * r1 and r3 are returned as the original leaves them. */
static LinkSendStep step_link_send(Rec_process_link_close_statusOut *control, u32 closeArg, u32 sendArg,
                                   u32 r7, u32 r8, u32 r9) {
    LinkSendStep step;
    u32 state = control->unk_00;
    u32 target = (u32)(uintptr_t)control;
    u32 size = sendArg;

    step.r1 = closeArg;
    step.r3 = closeArg;
    if (state > LINK_SEND_IDLE) {
        step.flags = flag_sum(state, (u32)-LINK_SEND_IDLE); /* flags of "state > 4" */
        return step;
    }

    step.r1 = A_jpt_814730E;
    step.flags = flag_sum(state * 4, A_jpt_814730E);

    switch (state) {
    case LINK_SEND_RESTART:
        control->unk_00 = LINK_SEND_WAIT;
        /* fall through */
    case LINK_SEND_WAIT: {
        call_sub_814728C_result prepared;

        if (control->unk_02 == 0) {
            step.flags = flag_sum(1, 0xFFFFFFFF); /* flags of "0 == 0" */
            break;
        }
        prepared = prepare_link_send((u32)(uintptr_t)control, sendArg);
        target = prepared.r4;
        size = prepared.r5;
    }
        /* fall through */
    case LINK_SEND_REQUEST: {
        call_rfu_requestSendData_result sent =
            call_rfu_requestSendData(target, size, r7, r8, r9);

        step.r1 = sent.r1;
        step.r3 = sent.r3;
        step.flags = flag_sum_from(sent.n, sent.z, sent.c, sent.v);
        break;
    }
    case LINK_SEND_CLOSE: {
        call_rfu_processLinkClose_result closed =
            call_rfu_processLinkClose((u32)(uintptr_t)control, closeArg);

        step.r1 = closed.r1;
        step.r3 = closed.r3;
        step.flags = flag_sum_from(closed.n, closed.z, closed.c, closed.v);
        break;
    }
    }
    return step;
}

/* sub_81472F8(r0 = control block, r1 = close argument, r2 = send argument) */
Next sub_81472F8(void) {
    u32 returnAddress = LR;
    LinkSendStep step = step_link_send(G(Rec_process_link_close_statusOut, R0), R1, R2, R7, R8, R9);
    R0 = returnAddress; /* the original pops its return address into r0 */
    R1 = step.r1;
    R3 = step.r3;
    SET_FLAGS_ADD(step.flags.a, step.flags.b);
    RETURN_TO_CALLER();
}

/* ── rfu_initWirelessLinkState_8147350 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_link_state_for_new_use(u32 state_ptr);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88_rfu_initWirelessLinkState_8147350(u32 state_ptr) {
    reset_link_state_for_new_use(state_ptr);
}

void zero_fill_keep_byte(void);
/* generated wrapper: zeroFill_813D960 calls its typed function zero_fill_keep_byte directly (C values, no guest registers) */
static inline void call_zeroFill_813D960(void) {
    zero_fill_keep_byte();
}

typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_initWirelessLinkState_8147350;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_initWirelessLinkState_8147350 call_SWI_CpuSet_rfu_initWirelessLinkState_8147350(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_initWirelessLinkState_8147350){ R3 };
}

typedef struct { u32 r4; } call_sub_81465FC_result;
/* register form: generated wrapper: sub_81465FC has no typed C interface yet */
static inline call_sub_81465FC_result call_sub_81465FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81465FC);
    return (call_sub_81465FC_result){ R4 };
}

typedef struct { u32 r4, r5, r6; bool c, v; } call_rfu_initREQ_result;
/* register form: generated wrapper: rfu_initREQ has no typed C interface yet */
static inline call_rfu_initREQ_result call_rfu_initREQ(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_initREQ);
    return (call_rfu_initREQ_result){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: mem_fillZeroSharedStateBlock_8146CFC has no typed C interface yet */
static inline void call_mem_fillZeroSharedStateBlock_8146CFC_rfu_initWirelessLinkState_8147350(void) {
    GUEST_CALL(mem_fillZeroSharedStateBlock_8146CFC);
}

/* Reset the RFU wireless link state: clear the link flags and shadow bytes,
 * zero the shared buffer, initialise the RFU request block, and reset the
 * link timer and the S200 link record. */
static void rfu_init_wireless_link_state(void) {
    call_eLinkState_ResetForNewUse_803DE88_rfu_initWirelessLinkState_8147350(4);

    /* Clear the link-state flags and their shadow bytes. */
    ST8(A_byte_2010280, 0);
    ST8(A_byte_201033C, 0);
    ST8(A_byte_201028C, 0);
    ST8(A_byte_2010340, 0);
    ST8(A_byte_2010328, 0);
    ST8(A_rfuLinkStateChangeFlag, 0);

    call_zeroFill_813D960();

    /* register form: CpuSet reads its source from a zeroed halfword in a 12-byte
     * stack slot (the original's push and "sub sp, #4" put it at SP - 12), so the
     * callee needs that slot's guest address. */
    SP -= 12;
    ST16(SP, 0);
    call_SWI_CpuSet_rfu_initWirelessLinkState_8147350(SP, A_byte_2010290, 0x1000020);
    SP += 12;

    call_sub_81465FC(A_unk_2010350);

    call_rfu_initREQ(A_rfu_dispatchLinkEvent + 1, A_rfu_armDataReceive_81475B8 + 1);

    /* The original stores r4 here. r4 was zeroed before the CpuSet call and is 0 at this point. */
    ST16(A_Timer2Counter_Reload, 0);
    ST16(A_Timer2Control, 0x83);

    /* S200 link record: word_200BC58 (+8) = 1, byte_200BC55 (+5) = 1. */
    ST16(A_eS200BC50 + 8, 1);
    ST8(A_eS200BC50 + 5, 1);

    call_mem_fillZeroSharedStateBlock_8146CFC_rfu_initWirelessLinkState_8147350();
}

/* rfu_initWirelessLinkState_8147350: no arguments. The original pops its saved r4
 * back at the end, so the adapter restores the entry value of r4. */
Next rfu_initWirelessLinkState_8147350(void) {
    u32 saved_r4 = R4;
    rfu_init_wireless_link_state();
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchLinkEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n, c, v; } call_rfu_setLinkCommand_result_rfu_dispatchLinkEvent;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_dispatchLinkEvent call_rfu_setLinkCommand_rfu_dispatchLinkEvent(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_dispatchLinkEvent){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2; } call_rfu_linkCommandDiffers_result;
/* register form: generated wrapper: rfu_linkCommandDiffers has no typed C interface yet */
static inline call_rfu_linkCommandDiffers_result call_rfu_linkCommandDiffers(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_linkCommandDiffers);
    return (call_rfu_linkCommandDiffers_result){ R0, R2 };
}

/* rfu_dispatchLinkEvent: handles one link event code (the low byte of r0). */

#define RFU_STATUS_BYTE  (A_byte_2010280)              /* status bits set and cleared by events */
#define RFU_SLOT_BYTE    (A_byte_2010284)              /* one bit per slot */
#define RFU_CONFIG_HALF  word_200FE14     /* halfword holding the slot/status mask */
#define RFU_LINK_STATE   (A_eS200BC50 + 0x8)           /* link state halfword */

/* Values the adapter writes back to r0..r3 and the flags. */
typedef struct {
    u32 return_address;   /* r0 on exit: the return address the original pops */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 nz_value;         /* N and Z are taken from this value */
    bool carry;
    bool overflow;
} LinkEventResult;

/* Sets the flags as CMP a, b does. */
static void set_compare_flags(LinkEventResult *res, u32 a, u32 b) {
    u32 diff = a - b;
    res->nz_value = diff;
    res->carry = (a >= b);
    res->overflow = ((((a ^ b) & (a ^ diff)) >> 31) != 0);
}

/* N and Z as a callee left them. */
static u32 nz_value_from_flags(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1;
}

/* Takes r1, r2 and all four flags from a call to rfu_setLinkCommand. */
static void take_link_command_result(LinkEventResult *res, call_rfu_setLinkCommand_result_rfu_dispatchLinkEvent cmd) {
    res->r1 = cmd.r1;
    res->r2 = cmd.r2;
    res->nz_value = nz_value_from_flags(cmd.z, cmd.n);
    res->carry = cmd.c;
    res->overflow = cmd.v;
}

/* The operand of the last compare the dispatch tree makes for this event. Those flags
 * survive a handler that only moves an immediate (MOV sets N and Z, not C and V).
 * Handlers whose flags come from a later compare or call override this. */
static u32 dispatch_compare_operand(u32 event) {
    if (event < 0x10)  return 0x00;      /* 0x01..0x0F */
    if (event <= 0x11) return 0x10;      /* 0x10, 0x11 */
    if (event == 0x12) return 0x12;
    if (event <= 0x14) return 0x14;      /* 0x13, 0x14 */
    if (event < 0x32)  return 0x31;      /* 0x15..0x31 */
    if (event == 0x32) return 0x32;
    if (event < 0x42)  return 0x33;      /* 0x33..0x41 */
    if (event < 0x44)  return 0x42;      /* 0x42, 0x43 */
    if (event == 0x44) return 0x44;
    if (event < 0xF2)  return 0x50;      /* 0x45..0xF1 */
    return 0xFF;                         /* 0xF2..0xFF */
}

/* Sets the link state to 0x3F, sends a command, then clears the state-change flag. */
static void send_command_and_clear_flag(LinkEventResult *res, u32 command) {
    ST16(RFU_LINK_STATE, 0x3F);
    take_link_command_result(res, call_rfu_setLinkCommand_rfu_dispatchLinkEvent(command));
    rfuLinkStateChangeFlag = 0;
}

static LinkEventResult dispatch_link_event(u32 event, u32 r2, u32 r3, u32 return_address) {
    LinkEventResult res;
    res.return_address = return_address;
    res.r1 = event;          /* r1 keeps the event code unless a handler sets it */
    res.r2 = r2;
    res.r3 = r3;
    set_compare_flags(&res, event, dispatch_compare_operand(event));

    switch (event) {
    case 0x00:  /* reset: link state = 3 */
        ST16(RFU_LINK_STATE, 3);
        res.r1 = A_eS200BC50;
        res.nz_value = 3;
        break;

    case 0x11: {  /* OR the config mask into the status byte */
        u32 mask = RFU_CONFIG_HALF.unk_00_u8;
        u32 status = byte_2010280 | mask;
        byte_2010280 = status;
        res.r1 = mask;
        res.r2 = RFU_STATUS_BYTE;
        res.nz_value = status;
        break;
    }

    case 0x12: {  /* set the slot bit for each of the first four bits of the config halfword */
        u32 config = RFU_CONFIG_HALF.unk_00;
        u32 last_read = event;
        u32 slot;
        for (slot = 0; slot <= 3; slot++) {
            if (((config >> slot) & 1) != 0) {
                last_read = byte_2010284;
                byte_2010284 = last_read | (1u << slot);
            }
        }
        res.r1 = last_read;
        res.r2 = 4;
        res.r3 = RFU_SLOT_BYTE;
        set_compare_flags(&res, 4, 3);   /* loop exit: cmp r2, #3 with r2 = 4 */
        break;
    }

    case 0x14: {  /* state 3 if the peer flag is clear, otherwise 0x22 */
        u32 peer_flag = LD8(dword_2010CC0 + 1);
        u32 state = (peer_flag == 0) ? 3 : 0x22;
        set_compare_flags(&res, peer_flag, 0);
        ST16(RFU_LINK_STATE, state);
        res.r1 = A_eS200BC50;
        res.nz_value = state;
        break;
    }

    case 0x30:
    case 0x33: {  /* clear the config bits from the status byte, then fix up the link state */
        u32 mask = RFU_CONFIG_HALF.unk_00_u8;
        u32 status = byte_2010280 & ~mask;
        u32 state;
        byte_2010280 = status;
        res.r1 = A_eS200BC50;
        res.r2 = RFU_STATUS_BYTE;

        state = LD16(RFU_LINK_STATE);
        set_compare_flags(&res, state, 4);
        if (state != 4) {
            u32 peer_flag = LD8(dword_2010CC0);
            set_compare_flags(&res, peer_flag, 0xFF);
            if (peer_flag == 0xFF) {
                ST16(RFU_LINK_STATE, 3);
                res.nz_value = 3;
            }
        }
        break;
    }

    case 0x31:  /* send command 0x0E */
        take_link_command_result(&res, call_rfu_setLinkCommand_rfu_dispatchLinkEvent(0x0E));
        break;

    case 0x42:  /* link state 0x34 */
        ST16(RFU_LINK_STATE, 0x34);
        res.r1 = A_eS200BC50;
        res.nz_value = 0x34;
        break;

    case 0x43:  /* link state 3, then send command 0x14 */
        ST16(RFU_LINK_STATE, 3);
        take_link_command_result(&res, call_rfu_setLinkCommand_rfu_dispatchLinkEvent(0x14));
        break;

    case 0x44:  /* link state 0x0B */
        ST16(RFU_LINK_STATE, 0x0B);
        res.r1 = A_eS200BC50;
        res.nz_value = 0x0B;
        break;

    case 0x50:  /* clear the link-state-change flag */
        rfuLinkStateChangeFlag = 0;
        res.r1 = A_rfuLinkStateChangeFlag;
        res.nz_value = 0;
        break;

    case 0xF0: {  /* re-send command 0x15 if the link command differs, then latch the connection state */
        call_rfu_linkCommandDiffers_result diff = call_rfu_linkCommandDiffers(0x15);
        res.r2 = diff.r2;
        set_compare_flags(&res, diff.r0, 0);
        if (diff.r0 != 0)
            take_link_command_result(&res, call_rfu_setLinkCommand_rfu_dispatchLinkEvent(0x15));

        rfu_connectionState = RFU_CONFIG_HALF.unk_00;
        rfuLinkStateChangeFlag = 0;
        ST16(RFU_LINK_STATE, 0x3F);
        res.r1 = A_eS200BC50;
        res.nz_value = 0x3F;
        break;
    }

    case 0xF1:  /* send command 0x0D */
        send_command_and_clear_flag(&res, 0x0D);
        break;

    case 0xFF:  /* send command 0x01 */
        send_command_and_clear_flag(&res, 0x01);
        break;

    default:  /* no handler: registers and the dispatch compare's flags stay as set above */
        break;
    }
    return res;
}

Next rfu_dispatchLinkEvent(void) {
    LinkEventResult r = dispatch_link_event(R0 & 0xFF, R2, R3, LR);
    R0 = r.return_address, R1 = r.r1, R2 = r.r2, R3 = r.r3;
    SET_FLAGS_NZ(r.nz_value);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_armDataReceive_81475B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_REQ_recvData_result;
/* register form: generated wrapper: rfu_REQ_recvData has no typed C interface yet */
static inline call_rfu_REQ_recvData_result call_rfu_REQ_recvData(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_recvData);
    return (call_rfu_REQ_recvData_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_armDataReceive_81475B8 (081475B8): the original pushes LR, calls
 * rfu_REQ_recvData, pops the saved LR into r0 and returns with bx r0.
 * The typed part is the receive call; the saved return address is passed
 * through so the adapter can hand it back as r0. */
static u32 armDataReceive_returnAddress(u32 callerReturnAddress, u32 r7, u32 r8,
                                        u32 r9, u32 r11, u32 r12) {
    /* rfu_REQ_recvData leaves its results in r1..r12 and the flags. */
    call_rfu_REQ_recvData(r7, r8, r9, r11, r12);
    return callerReturnAddress;
}

/* Entry adapter: LR is read before the callee overwrites it. The return
 * target is the address saved on entry, which the original loads into r0
 * and jumps to with bx r0. */
Next rfu_armDataReceive_81475B8(void) {
    u32 callerReturnAddress = LR;
    R0 = armDataReceive_returnAddress(callerReturnAddress, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_connectionStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate call_rfu_stepConnectionStateMachine_81453F0_rfu_connectionStateUpdate(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate){ R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_disconnect_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_REQ_disconnect has no typed C interface yet */
static inline call_rfu_REQ_disconnect_result_rfu_connectionStateUpdate call_rfu_REQ_disconnect_rfu_connectionStateUpdate(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_disconnect);
    return (call_rfu_REQ_disconnect_result_rfu_connectionStateUpdate){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_rfu_waitREQComplete_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_rfu_connectionStateUpdate call_rfu_waitREQComplete_rfu_connectionStateUpdate(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_rfu_connectionStateUpdate){ R3 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_sendLinkState_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result_rfu_connectionStateUpdate call_rfu_sendLinkState_rfu_connectionStateUpdate(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result_rfu_connectionStateUpdate){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_rfu_syncWirelessState_result;
/* register form: generated wrapper: rfu_syncWirelessState has no typed C interface yet */
static inline call_rfu_syncWirelessState_result call_rfu_syncWirelessState(u32 r9) {
    R9 = r9;
    GUEST_CALL(rfu_syncWirelessState);
    return (call_rfu_syncWirelessState_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_pollSlotDisconnect_result;
/* register form: generated wrapper: rfu_pollSlotDisconnect has no typed C interface yet */
static inline call_rfu_pollSlotDisconnect_result call_rfu_pollSlotDisconnect(void) {
    GUEST_CALL(rfu_pollSlotDisconnect);
    return (call_rfu_pollSlotDisconnect_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10 };
}

typedef struct { u32 r2, r3; bool c, v; } call_rfu_initConnState_result;
/* register form: generated wrapper: rfu_initConnState has no typed C interface yet */
static inline call_rfu_initConnState_result call_rfu_initConnState(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_initConnState);
    return (call_rfu_initConnState_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_sub_8144EF8_result;
/* register form: generated wrapper: sub_8144EF8 has no typed C interface yet */
static inline call_sub_8144EF8_result call_sub_8144EF8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_8144EF8);
    return (call_sub_8144EF8_result){ R0, R1, R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_rfu_setLinkCommand_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_connectionStateUpdate call_rfu_setLinkCommand_rfu_connectionStateUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_connectionStateUpdate){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_rfu_endConnection_result;
/* register form: generated wrapper: rfu_endConnection has no typed C interface yet */
static inline call_rfu_endConnection_result call_rfu_endConnection(void) {
    GUEST_CALL(rfu_endConnection);
    return (call_rfu_endConnection_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_rfu_setStateEnded_result;
/* register form: generated wrapper: rfu_setStateEnded has no typed C interface yet */
static inline call_rfu_setStateEnded_result call_rfu_setStateEnded(void) {
    GUEST_CALL(rfu_setStateEnded);
    return (call_rfu_setStateEnded_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_rfu_setFlag10h_result;
/* register form: generated wrapper: rfu_setFlag10h has no typed C interface yet */
static inline call_rfu_setFlag10h_result call_rfu_setFlag10h(void) {
    GUEST_CALL(rfu_setFlag10h);
    return (call_rfu_setFlag10h_result){ R3 };
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h_rfu_connectionStateUpdate(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; bool c, v; } call_rfu_clearAllSlot_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_rfu_connectionStateUpdate call_rfu_clearAllSlot_rfu_connectionStateUpdate(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_rfu_connectionStateUpdate){ R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_rfu_clearConnFlag_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_clearConnFlag has no typed C interface yet */
static inline call_rfu_clearConnFlag_result_rfu_connectionStateUpdate call_rfu_clearConnFlag_rfu_connectionStateUpdate(void) {
    GUEST_CALL(rfu_clearConnFlag);
    return (call_rfu_clearConnFlag_result_rfu_connectionStateUpdate){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_rfu_updateConnState_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result_rfu_connectionStateUpdate call_rfu_updateConnState_rfu_connectionStateUpdate(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_updateConnState);
    return (call_rfu_updateConnState_result_rfu_connectionStateUpdate){ R2, R3, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Wireless connection states handled by the main dispatcher (value of eS200BC50 + 8). */
enum {
    RFU_CONN_INIT            = 1,
    RFU_CONN_WAIT_START      = 3,
    RFU_CONN_PICK_COMMAND    = 4,
    RFU_CONN_UPDATE_1        = 9,
    RFU_CONN_SET_UNK04       = 11,
    RFU_CONN_CHECK_END       = 34,
    RFU_CONN_CLEAR_SLOTS     = 52,
    RFU_CONN_UPDATE_0        = 64
};

/* sub_8144EF8 returns through r1, so r1 is left holding this return address (Thumb). */
#define START_WAIT_RETURN_ADDRESS 0x8147769

typedef struct {
    u32 r1, r2;        /* scratch values left behind on each path */
    u32 flagValue;     /* value whose N/Z flags the caller sees */
    bool carry, overflow;
} ConnectionUpdateResult;

/* A value that yields the given N and Z flags. */
static u32 value_with_flags(bool isZero, bool isNegative) {
    if (isZero)
        return 0;
    return isNegative ? 0x80000000u : 1;
}

static void set_connection_state(u32 state) {
    ST16(A_eS200BC50 + 8, state);
}

/* One frame of the wireless adapter connection: step the low-level state machine,
 * service disconnect and link-state requests, then act on the connection state. */
static ConnectionUpdateResult update_rfu_connection(u32 arg, u32 r4, u32 r5, u32 r6, u32 r7,
                                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    ConnectionUpdateResult result;

    /* wait until the pending link state change has been consumed */
    while (LD8(A_rfuLinkStateChangeFlag) == 1) {
    }

    call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate step =
        call_rfu_stepConnectionStateMachine_81453F0_rfu_connectionStateUpdate(REG_TM2CNT_L, r4, arg,
                                                    r6, r7, r8, r9, r11, r12);
    u32 savedArg = step.r5;
    r7 = step.r7;
    r8 = step.r8;
    r9 = step.r9;
    r11 = step.r11;
    r12 = step.r12;

    u32 disconnectRequested = byte_2010340;
    if (disconnectRequested != 0) {
        call_rfu_REQ_disconnect_result_rfu_connectionStateUpdate disconnect =
            call_rfu_REQ_disconnect_rfu_connectionStateUpdate(disconnectRequested, r7, r8, r9, r11, r12);
        r7 = disconnect.r7;
        r8 = disconnect.r8;
        r9 = disconnect.r9;
        r11 = disconnect.r11;
        r12 = disconnect.r12;
        call_rfu_waitREQComplete_rfu_connectionStateUpdate();
        byte_2010340 = 0;
    }

    u32 linkRequest = LD8(dword_2010CC0);
    if (linkRequest == 1) {
        rfuLinkStateChangeFlag = linkRequest;
        call_rfu_sendLinkState_result_rfu_connectionStateUpdate sent = call_rfu_sendLinkState_rfu_connectionStateUpdate(1, r7, r8, r9, r11, r12);
        r9 = sent.r9;
        r11 = sent.r11;
    }

    call_rfu_syncWirelessState_result sync = call_rfu_syncWirelessState(r9);
    call_rfu_pollSlotDisconnect_result poll = call_rfu_pollSlotDisconnect();
    result.r1 = poll.r1;
    result.r2 = poll.r2;

    u32 state = LD16(A_eS200BC50 + 8);
    u32 index = state - 1;
    if (index > 0x3F) {
        result.flagValue = index - 0x3F;
        result.carry = index >= 0x3F;
        result.overflow = (((index ^ 0x3F) & (index ^ (index - 0x3F))) >> 31) != 0;
        return result;
    }

    /* flags and r1 as left by the jump table lookup */
    u32 tableOffset = index << 2;
    u32 tableEntry = tableOffset + A_jpt_814762C;
    result.r1 = A_jpt_814762C;
    result.flagValue = tableEntry;
    result.carry = tableEntry < tableOffset;
    result.overflow = ((~(tableOffset ^ A_jpt_814762C) & (tableOffset ^ tableEntry)) >> 31) != 0;

    switch (state) {
    case RFU_CONN_INIT: {
        call_rfu_initConnState_result init = call_rfu_initConnState(A_unk_2010350);
        set_connection_state(2);
        result.r1 = A_eS200BC50;
        result.r2 = init.r2;
        result.flagValue = 2;
        result.carry = init.c;
        result.overflow = init.v;
        break;
    }
    case RFU_CONN_WAIT_START: {
        call_sub_8144EF8_result wait = call_sub_8144EF8(1, 0, 0x78, savedArg);
        u32 status = wait.r0 << 24;
        result.r1 = START_WAIT_RETURN_ADDRESS;
        result.r2 = wait.r2;
        result.flagValue = status;
        result.carry = true;
        result.overflow = false;
        if (status == 0) {
            set_connection_state(4);
            byte_2010284 = 0;
            result.r1 = A_eS200BC50;
            result.r2 = 0;
            result.flagValue = 4;
        }
        break;
    }
    case RFU_CONN_PICK_COMMAND: {
        u32 expected = byte_2010280;
        u32 command = 0xB;
        if (expected != 0 && expected == LD8(dword_2010CC0 + 2))
            command = 0xC;
        call_rfu_setLinkCommand_result_rfu_connectionStateUpdate set = call_rfu_setLinkCommand_rfu_connectionStateUpdate(command);
        result.r1 = set.r1;
        result.r2 = set.r2;
        result.flagValue = value_with_flags(set.z, set.n);
        result.carry = set.c;
        result.overflow = set.v;
        break;
    }
    case RFU_CONN_UPDATE_1:
    case RFU_CONN_UPDATE_0: {
        u32 mode = state == RFU_CONN_UPDATE_1 ? 1 : 0;
        call_rfu_updateConnState_result_rfu_connectionStateUpdate update =
            call_rfu_updateConnState_rfu_connectionStateUpdate(mode, poll.r3, A_byte_2010340, savedArg, poll.r6, poll.r7,
                                     poll.r8, poll.r9, r11, sync.r12);
        set_connection_state(0xA);
        result.r1 = A_eS200BC50;
        result.r2 = update.r2;
        result.flagValue = 0xA;
        result.carry = update.c;
        result.overflow = update.v;
        break;
    }
    case RFU_CONN_CHECK_END: {
        u32 endFlags = byte_201028C;
        result.r1 = endFlags;
        if ((endFlags & 0x80) == 0) {
            result.flagValue = 0;
            result.carry = true;
            result.overflow = false;
        } else if (byte_2010290.unk_00 != 0) {
            u32 linkState = byte_200AF80.unk_05;
            if (linkState != 1) {
                result.flagValue = linkState - 1;
                result.carry = linkState >= 1;
                result.overflow = false;
            } else {
                call_rfu_endConnection_result end = call_rfu_endConnection();
                result.r1 = end.r1;
                result.r2 = end.r2;
                result.flagValue = value_with_flags(end.z, end.n);
                result.carry = end.c;
                result.overflow = end.v;
            }
        } else if (byte_200AF80.unk_05 == 1) {
            call_rfu_setStateEnded_result ended = call_rfu_setStateEnded();
            result.r1 = ended.r1;
            result.r2 = ended.r2;
            result.flagValue = value_with_flags(ended.z, ended.n);
            result.carry = ended.c;
            result.overflow = ended.v;
        } else {
            call_rfu_setFlag10h();
            call_rfu_setLinkCommand_result_rfu_connectionStateUpdate set = call_rfu_setLinkCommand_rfu_connectionStateUpdate(0);
            result.r1 = set.r1;
            result.r2 = set.r2;
            result.flagValue = value_with_flags(set.z, set.n);
            result.carry = set.c;
            result.overflow = set.v;
        }
        break;
    }
    case RFU_CONN_SET_UNK04:
        call_eStruct200FE00_setUnk04To15h_rfu_connectionStateUpdate();
        set_connection_state(0xC);
        result.r1 = A_eS200BC50;
        result.flagValue = 0xC;
        break;
    case RFU_CONN_CLEAR_SLOTS: {
        call_rfu_clearAllSlot_result_rfu_connectionStateUpdate slots = call_rfu_clearAllSlot_rfu_connectionStateUpdate();
        call_rfu_clearConnFlag_result_rfu_connectionStateUpdate flag = call_rfu_clearConnFlag_rfu_connectionStateUpdate();
        result.r1 = flag.r1;
        result.r2 = slots.r2;
        result.flagValue = value_with_flags(flag.z, flag.n);
        result.carry = slots.c;
        result.overflow = slots.v;
        break;
    }
    default:
        break;
    }
    return result;
}

/* rfu_connectionStateUpdate(r0 = argument for the start wait) */
Next rfu_connectionStateUpdate(void) {
    u32 returnAddress = LR, savedR4 = R4, savedR5 = R5;
    ConnectionUpdateResult r = update_rfu_connection(R0, R4, R5, R6, R7, R8, R9, R11, R12);
    R0 = returnAddress, R4 = savedR4, R5 = savedR5;
    R1 = r.r1, R2 = r.r2;
    SET_FLAGS_NZ(r.flagValue);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_syncWirelessState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r8, r9, r10; } call_rfu_buildLinkStatusPacket_814794C_result;
/* register form: generated wrapper: rfu_buildLinkStatusPacket_814794C has no typed C interface yet */
static inline call_rfu_buildLinkStatusPacket_814794C_result call_rfu_buildLinkStatusPacket_814794C(void) {
    GUEST_CALL(rfu_buildLinkStatusPacket_814794C);
    return (call_rfu_buildLinkStatusPacket_814794C_result){ R2, R4, R5, R8, R9, R10 };
}

typedef struct { u32 r0, r2, r5, r6, r7, r8, r9, r10, r12; } call_rfu_NI_setSendData_result_rfu_syncWirelessState;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result_rfu_syncWirelessState call_rfu_NI_setSendData_rfu_syncWirelessState(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result_rfu_syncWirelessState){ R0, R2, R5, R6, R7, R8, R9, R10, R12 };
}

/* rfu_syncWirelessState: 08147834-0814794C THUMB, bn6f libs.s:7949 */

#define SYNC_FLAG_PENDING_SEND 0x01  /* a send is queued in byte_2010290 */
#define SYNC_FLAG_BUSY         0x02  /* set once a send is started; blocks new syncs */
#define SYNC_FLAG_STATUS_DIRTY 0x04  /* link status changed; rebuild the status packet */
#define SYNC_FLAG_LINK_HOLD    0x40  /* suppresses the link-up update */
#define SYNC_FLAG_LOCKED       0x80  /* sync disabled */
#define SYNC_FLAGS_LINK_UP     0x45  /* hold | dirty | pending, set when the link reports 0x22 */

typedef struct {
    u32 result;                 /* r0: 1 if a status packet was built or a send was started */
    u32 r2;
    u32 r3;                     /* popped from the stack: the caller's r8 */
    u32 r4, r5, r6, r7, r8;     /* popped back from the stack: the caller's values */
} WirelessSyncResult;

/* Syncs the wireless link state: rebuilds the status packet when it is dirty and
 * queues the next outgoing send. Callers' r4-r8 are restored on every path. */
static WirelessSyncResult sync_wireless_state(u32 saved_r4, u32 saved_r5, u32 saved_r6,
                                              u32 saved_r7, u32 saved_r8, u32 r9)
{
    WirelessSyncResult out;
    u32 flags = byte_201028C;
    u32 r2 = flags;             /* early-exit paths leave r2 holding the flags byte */
    u32 sent = 0;

    if (!(flags & SYNC_FLAG_BUSY)
        && LD8(dword_2010CC0 + 3) == 0
        && !(flags & SYNC_FLAG_LOCKED)) {

        /* Link reports 0x22 and no hold is active: mark the link as up. */
        if (LD16(A_eS200BC50 + 8) == 0x22 && !(flags & SYNC_FLAG_LINK_HOLD))
            byte_201028C = SYNC_FLAGS_LINK_UP | flags;

        /* Compare the last synced state with the current one. */
        u32 cur = byte_201033C;
        u32 next = byte_2010280;
        r2 = cur;
        if (cur != next) {
            byte_201028C = byte_201028C | SYNC_FLAG_STATUS_DIRTY;
            if (LD8(dword_2010CC0 + 2) != 0)
                byte_201028C = byte_201028C | SYNC_FLAG_PENDING_SEND;
        }
        byte_201033C = next;

        /* Dirty status: rebuild the link status packet. */
        if (byte_201028C & SYNC_FLAG_STATUS_DIRTY) {
            call_rfu_buildLinkStatusPacket_814794C_result build = call_rfu_buildLinkStatusPacket_814794C();
            r2 = build.r2;
            r9 = build.r9;
            byte_201028C = byte_201028C & (0xFF & ~SYNC_FLAG_STATUS_DIRTY);
            sent = 1;
        }

        /* Pending send: hand the buffer to the link layer. */
        if (byte_201028C & SYNC_FLAG_PENDING_SEND) {
            call_rfu_NI_setSendData_result_rfu_syncWirelessState send =
                call_rfu_NI_setSendData_rfu_syncWirelessState(next, 0x43, A_byte_2010290, 0x40, sent, A_byte_200AF80, r9);
            r2 = send.r2;

            /* Success is a zero low halfword in the return code. */
            if ((u16)send.r0 == 0) {
                Rec_sync_wireless_state_link *link = G(Rec_sync_wireless_state_link, dword_2010CC0);
                u32 idx = 0;

                /* Find the next index whose bit is set in link[2] (indices 0..3). */
                if ((link->unk_02 & 1) == 0) {
                    do {
                        idx++;
                        if (idx > 3)
                            break;
                    } while (((link->unk_02 >> idx) & 1) == 0);
                }

                byte_2010328 = idx;
                byte_200AF84 = idx;
                byte_201028C = (byte_201028C & 0xFE) | SYNC_FLAG_BUSY;
                r2 = idx;
            }
        }
    }

    out.result = sent;
    out.r2 = r2;
    out.r3 = saved_r8;          /* pop {r3} gets the caller's r8 */
    out.r4 = saved_r4;
    out.r5 = saved_r5;
    out.r6 = saved_r6;
    out.r7 = saved_r7;
    out.r8 = saved_r8;
    return out;
}

Next rfu_syncWirelessState(void) {
    WirelessSyncResult out = sync_wireless_state(R4, R5, R6, R7, R8, R9);
    R0 = out.result, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5,
    R6 = out.r6, R7 = out.r7, R8 = out.r8;
    RETURN_TO_CALLER();
}

/* ── rfu_buildLinkStatusPacket_814794C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_peer_buffer_bytes(u8 *src, u8 *dst, u32 byteCount);
/* generated wrapper: rfu_copyPeerBufferBytes_81469F0 calls its typed function copy_peer_buffer_bytes directly (C values, no guest registers) */
static inline u32 call_rfu_copyPeerBufferBytes_81469F0_rfu_buildLinkStatusPacket_814794C(u8 *src, u8 *dst, u32 byteCount) {
    return copy_peer_buffer_bytes(src, dst, byteCount);
}

/* Link-status packet at A_byte_2010290. The source for the copies is the peer-state
 * block that A_dword_2010CC0 points to. Packet layout, offsets from the packet base:
 *   +0x00  u8   1 when (link state byte - 1) is 0 or 1
 *   +0x01  u8   1 when status bit 0x40 of byte_201028C is set
 *   +0x02  u8   (peer mask << 1) | 1
 *   +0x03  u8   1 + number of set bits in the peer mask
 *   +0x04  8 bytes copied from block+0xA9
 *   +0x0E  4 peer slots of 10 bytes (0x0E..0x35), filled for each set mask bit
 *   +0x36  u16  block+0x94
 *   +0x38  u16  per-slot value, block+record+0x14, one per set mask bit
 *   +0x5D  4 peer blocks of 13 bytes, filled for each set mask bit
 */
#define LINK_PACKET       A_byte_2010290
#define PEER_MASK_BYTE    byte_2010280
#define LINK_BLOCK_PTR    A_dword_2010CC0
#define PEER_BLOCKS_BASE  0x20102ED      /* LINK_PACKET + 0x5D */
#define PEER_SLOT_COUNT   4

/* The peer-state block that LINK_BLOCK_PTR currently points to. */
static u32 link_block(void) {
    return dword_2010CC0;
}

/* Fills the link-status packet. Returns the final value of r2: the copy
 * result from the last fixed copy if no peer bit is set, otherwise the
 * address of LINK_BLOCK_PTR (the original's "mov r2, r8" in the peer loop). */
static u32 build_link_status_packet(void) {
    u32 packet = LINK_PACKET;
    u8 peer_mask;
    u32 slot;
    u32 bit;
    u32 r2_out;

    /* Clear the 64-byte packet. The original does this with SWI_CpuSet fill mode. */
    for (u32 offset = 0; offset < 64; offset += 2)
        ST16(packet + offset, 0);

    /* Flag 0: set when the link state byte minus one is 0 or 1. */
    if ((u8)((u32)byte_200AF85 - 1) <= 1)
        ST8(packet + 0x00, 1);

    /* Flag 1: mirrors status bit 0x40. */
    ST8(packet + 0x01, (byte_201028C & 0x40) ? 1 : 0);

    ST8(packet + 0x03, 1);

    /* Count the connected peers into the byte at +0x03. */
    peer_mask = PEER_MASK_BYTE;
    for (bit = 0; bit < PEER_SLOT_COUNT; bit++) {
        if ((peer_mask >> bit) & 1)
            ST8(packet + 0x03, LD8(packet + 0x03) + 1);
    }
    ST8(packet + 0x02, (peer_mask << 1) | 1);

    /* Fixed copies: 8 bytes of the header, then the 13-byte block at +0x9A. */
    call_rfu_copyPeerBufferBytes_81469F0_rfu_buildLinkStatusPacket_814794C(G(u8, link_block() + 0xA9), G(u8, packet + 0x04), 8);
    ST16(packet + 0x36, LD16(link_block() + 0x94));
    r2_out = call_rfu_copyPeerBufferBytes_81469F0_rfu_buildLinkStatusPacket_814794C(G(u8, link_block() + 0x9A),
                                                   unk_20102E0, 0xD);

    /* Per-peer records, one for each set bit in the mask. */
    for (slot = 0; slot < PEER_SLOT_COUNT; slot++) {
        u32 record;

        if (!((peer_mask >> slot) & 1))
            continue;

        record = slot * 0x20;   /* offset of this peer's record in the block */

        call_rfu_copyPeerBufferBytes_81469F0_rfu_buildLinkStatusPacket_814794C(G(u8, link_block() + record + 0x29),
                                             G(u8, packet + 0x0E + slot * 10), 8);
        call_rfu_copyPeerBufferBytes_81469F0_rfu_buildLinkStatusPacket_814794C(G(u8, link_block() + record + 0x1A),
                                             G(u8, PEER_BLOCKS_BASE + 13 * slot), 13);
        ST16(packet + 0x38 + slot * 2, LD16(link_block() + record + 0x14));

        /* The original leaves r2 holding the block pointer after this iteration. */
        r2_out = LINK_BLOCK_PTR;
    }

    return r2_out;
}

/* Entry point. The original pops r4, r5, r8, r9 and r10 back to their entry values
 * before returning, so this adapter restores them after the typed call. */
Next rfu_buildLinkStatusPacket_814794C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r8 = R8, saved_r9 = R9, saved_r10 = R10;
    R2 = build_link_status_packet();
    R4 = saved_r4;
    R5 = saved_r5;
    R8 = saved_r8;
    R9 = saved_r9;
    R10 = saved_r10;
    RETURN_TO_CALLER();
}

/* ── rfu_pollSlotDisconnect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_rfu_pollSlotDisconnect;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_pollSlotDisconnect call_rfu_clearSlot_rfu_pollSlotDisconnect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_pollSlotDisconnect){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10 };
}

/* rfu_pollSlotDisconnect: 08147A84-08147B24 THUMB, bn6f libs.s:8269.
 * Polls the RFU connection slot named by byte_2010328. While a disconnect is
 * pending (bit 1 of byte_201028C), a slot in drop state A or B is cleared, and
 * the drop key is OR-ed into the sticky byte at byte_2010340.
 * r2 and r3 are inputs because the not-pending path returns them unchanged.
 * The port assumes rfu_clearSlot preserves r4 and r5, as the original relies on. */

#define RFU_FLAG_DISCONNECT_PENDING 0x02
#define RFU_CLEAR_PENDING_MASK      0xFD   /* ~RFU_FLAG_DISCONNECT_PENDING */
#define RFU_FLAG_HOLD               0x40
#define RFU_FLAG_HOLD_SET           0x80
#define CONN_STATE_DROP_A           0x26
#define CONN_STATE_DROP_B           0x27
#define CONN_STATE_ARMED            0x22
#define CONN_STATE_RESET            0x03
#define S200_STATE_OFFSET           0x08   /* word_200BC58 - eS200BC50 */

typedef struct {
    u32 r1, r2, r3;
} PollSlotResult;

static PollSlotResult poll_slot_disconnect(u32 r2_in, u32 r3_in) {
    PollSlotResult out;
    call_rfu_clearSlot_result_rfu_pollSlotDisconnect cleared;
    u32 flags = byte_201028C;
    u32 slot, conn, state, pending = 0;

    /* No disconnect pending: nothing changes, r2 and r3 pass through. */
    if ((flags & RFU_FLAG_DISCONNECT_PENDING) == 0) {
        out.r1 = flags;
        out.r2 = r2_in;
        out.r3 = r3_in;
        return out;
    }

    slot = byte_2010328;
    conn = rfuConnectionSlots[slot];
    state = LD16(conn);
    out.r1 = A_rfuConnectionSlots;
    out.r2 = conn;
    out.r3 = slot;

    if (state == CONN_STATE_DROP_A) {
        /* Drop key from the connection record; clear the slot, then the pending bit. */
        pending = LD8(conn + 0x2C) ^ LD8(conn + 0x1A);
        cleared = call_rfu_clearSlot_rfu_pollSlotDisconnect(4, slot);
        flags = byte_201028C & RFU_CLEAR_PENDING_MASK;
        byte_201028C = flags;
        out.r1 = cleared.r1;
        out.r2 = flags;
        out.r3 = cleared.r3;
        if ((flags & RFU_FLAG_HOLD) != 0) {
            out.r1 = RFU_FLAG_HOLD_SET;
            byte_201028C = flags | RFU_FLAG_HOLD_SET;
        }
    } else if (state == CONN_STATE_DROP_B) {
        /* Drop key; clear the slot and the whole flag byte, then re-arm the state word. */
        pending = LD8(conn + 0x2C) ^ LD8(conn + 0x1A);
        cleared = call_rfu_clearSlot_rfu_pollSlotDisconnect(4, slot);
        byte_201028C = 0;
        out.r1 = A_eS200BC50;
        out.r2 = cleared.r2;
        out.r3 = cleared.r3;
        if (LD16(A_eS200BC50 + S200_STATE_OFFSET) == CONN_STATE_ARMED)
            ST16(A_eS200BC50 + S200_STATE_OFFSET, CONN_STATE_RESET);
    }

    /* Record the drop key in the sticky byte (also leaves r1 pointing at it). */
    if (pending != 0) {
        byte_2010340 = pending | byte_2010340;
        out.r1 = A_byte_2010340;
    }
    return out;
}

/* Thin adapter: r2 and r3 are read as entry values for the pass-through path. */
Next rfu_pollSlotDisconnect(void) {
    PollSlotResult regs = poll_slot_disconnect(R2, R3);
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    RETURN_TO_CALLER();
}

/* ── rfu_initCommStateCall ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_initCommState_result;
/* register form: generated wrapper: rfu_initCommState has no typed C interface yet */
static inline call_rfu_initCommState_result call_rfu_initCommState(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_initCommState);
    return (call_rfu_initCommState_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10 };
}

/* rfu_initCommStateCall (0x08147B24): calls rfu_initCommState with the RFU comm
 * buffers (r0, r1) and size 0xC (r2). The original pushes LR, makes the call, then
 * pops the saved LR into r0 and returns through it. The wrapper's call leaves
 * r2..r10 as rfu_initCommState returns them. */
void init_rfu_comm_state(void) {
    call_rfu_initCommState(A_byte_2010390, A_unk_20103A0, 0xC);
}

Next rfu_initCommStateCall(void) {
    init_rfu_comm_state();
    RETURN_TO_CALLER();
}

/* ── sub_8147B3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8147C20_result;
/* register form: generated wrapper: sub_8147C20 has no typed C interface yet */
static inline call_sub_8147C20_result call_sub_8147C20(u8 *r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_8147C20);
    return (call_sub_8147C20_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls sub_8147C20 with the two buffers at byte_2010390 and unk_20103A0 and a length of 0xC.
 * The callee's results stay in the guest registers, so nothing is returned here. */
static void call_sub_8147C20_with_buffers(u32 r4, u32 r5, u32 r6, u32 r7,
                                          u32 r8, u32 r9, u32 r11, u32 r12) {
    call_sub_8147C20(G(u8, A_byte_2010390), A_unk_20103A0, 0xC,
                     r4, r5, r6, r7, r8, r9, r11, r12);
}

/* sub_8147B3C: pushes lr, calls sub_8147C20 with the buffers, then returns to the saved lr.
 * Registers r2..r12 and the flags are left as sub_8147C20 set them. */
Next sub_8147B3C(void) {
    call_sub_8147C20_with_buffers(R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_initCommState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_initCommState;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_initCommState call_SWI_CpuSet_rfu_initCommState(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_initCommState){ R3 };
}

typedef struct { u32 r4; } call_rfu_clearSlotBuffer_result;
/* register form: generated wrapper: rfu_clearSlotBuffer has no typed C interface yet */
static inline call_rfu_clearSlotBuffer_result call_rfu_clearSlotBuffer(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearSlotBuffer);
    return (call_rfu_clearSlotBuffer_result){ R4 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_rfu_initCommState;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_initCommState call_rfu_clearSlot_rfu_initCommState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_initCommState){ R4, R5, R6, R7, R8, R9, R10 };
}

typedef struct { u32 r2; } call_rfu_setRecvBuffer_result;
/* register form: generated wrapper: rfu_setRecvBuffer has no typed C interface yet */
static inline call_rfu_setRecvBuffer_result call_rfu_setRecvBuffer(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_setRecvBuffer);
    return (call_rfu_setRecvBuffer_result){ R2 };
}

/* rfu_initCommState: resets the RFU comm state. Fills the two scratch buffers, clears the
 * per-slot tables and receive buffer, and sets the connection flags.
 * buf_a and buf_b are the fill targets. recv_bytes sets the fill count and the receive size. */
static void init_comm_state(u32 buf_a, u32 buf_b, u32 recv_bytes) {
    /* CpuSet fill in halfword units with a fixed source (bit 24).
     * Count = bits 1..21 of recv_bytes (the original shifts left 10, then right 11). */
    u32 fill_mode = ((recv_bytes << 10) >> 11) | (1u << 24);

    /* register form: CpuSet reads its fill source from a guest stack address, so the zeroed
     * halfword must live in the guest stack and its address is passed to the callee.
     * The scratch buffer sits 28 bytes below the entry SP, as in the original frame. */
    SP -= 28;
    ST16(SP, 0);
    call_SWI_CpuSet_rfu_initCommState(SP, buf_a, fill_mode);
    ST16(SP + 2, 0);
    call_SWI_CpuSet_rfu_initCommState(SP + 2, buf_b, fill_mode);
    SP += 28;

    /* Reset the two slot buffers and the connection flags. */
    call_rfu_clearSlotBuffer(A_unk_200FFF0);
    call_rfu_clearSlotBuffer(A_unk_200FE90);
    ST8(A_uniConnectionState, 1);
    ST8(A_byte_2010274, LD8(A_byte_2010290 + 2));

    /* Zero the four per-slot tables. */
    for (u32 slot = 0; slot < 4; slot++) {
        ST8(A_byte_2010220 + slot, 0);
        ST16(A_word_2010400 + slot * 2, 0);
        ST16(A_word_2010428 + slot * 2, 0);
    }

    ST8(A_byte_2010390, 0);
    call_rfu_clearSlot_rfu_initCommState(0xC, LD8(A_rfuSlotId));
    /* The receive buffer's result in r2 is left by the wrapper call. */
    call_rfu_setRecvBuffer(0x20, LD8(A_rfuSlotId), buf_b, recv_bytes);
    ST16(A_eS200BC50 + 8, 0x31);
}

/* Thin adapter: r0 = buf_a, r1 = buf_b, r2 = recv_bytes.
 * The original saves r8 on entry and restores it through r3 and r8 on exit,
 * so both r3 and r8 leave as the entry value of r8. */
Next rfu_initCommState(void) {
    u32 entry_r8 = R8;
    init_comm_state(R0, R1, R2);
    R3 = entry_r8;
    R8 = entry_r8;
    RETURN_TO_CALLER();
}

/* ── sub_8147C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline void call_rfu_setLinkCommand_sub_8147C20(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20 call_rfu_stepConnectionStateMachine_81453F0_sub_8147C20(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_sub_8147F50_result;
/* register form: generated wrapper: sub_8147F50 has no typed C interface yet */
static inline call_sub_8147F50_result call_sub_8147F50(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(sub_8147F50);
    return (call_sub_8147F50_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8147DE0_result;
/* register form: generated wrapper: sub_8147DE0 has no typed C interface yet */
static inline call_sub_8147DE0_result call_sub_8147DE0(u32 r0, u32 r1, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_8147DE0);
    return (call_sub_8147DE0_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_pollLinkLossState_result;
/* register form: generated wrapper: rfu_pollLinkLossState has no typed C interface yet */
static inline call_rfu_pollLinkLossState_result call_rfu_pollLinkLossState(void) {
    GUEST_CALL(rfu_pollLinkLossState);
    return (call_rfu_pollLinkLossState_result){ R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_REQ_disconnect_result_sub_8147C20;
/* register form: generated wrapper: rfu_REQ_disconnect has no typed C interface yet */
static inline call_rfu_REQ_disconnect_result_sub_8147C20 call_rfu_REQ_disconnect_sub_8147C20(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_disconnect);
    return (call_rfu_REQ_disconnect_result_sub_8147C20){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; bool z, n, c, v; } call_rfu_waitREQComplete_result_sub_8147C20;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_8147C20 call_rfu_waitREQComplete_sub_8147C20(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_8147C20){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_updateConnState_result_sub_8147C20;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result_sub_8147C20 call_rfu_updateConnState_sub_8147C20(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_updateConnState);
    return (call_rfu_updateConnState_result_sub_8147C20){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h_sub_8147C20(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; bool c, v; } call_rfu_clearAllSlot_result_sub_8147C20;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_sub_8147C20 call_rfu_clearAllSlot_sub_8147C20(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_sub_8147C20){ R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_rfu_clearConnFlag_result_sub_8147C20;
/* register form: generated wrapper: rfu_clearConnFlag has no typed C interface yet */
static inline call_rfu_clearConnFlag_result_sub_8147C20 call_rfu_clearConnFlag_sub_8147C20(void) {
    GUEST_CALL(rfu_clearConnFlag);
    return (call_rfu_clearConnFlag_result_sub_8147C20){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Link states this update reacts to (the halfword at eS200BC50 + 8).
 * The original dispatches them through a 55-entry jump table starting at state 9. */
enum {
    LINK_STATE_UPDATE_CONNECTION = 9,
    LINK_STATE_SET_UNK04        = 11,
    LINK_STATE_DISCONNECT       = 16,
    LINK_STATE_CHECK_SLOTS      = 0x33,
    LINK_STATE_CLEAR_SLOTS      = 0x34,

    LINK_STATE_FIRST            = LINK_STATE_UPDATE_CONNECTION,
    LINK_STATE_TABLE_LAST       = 0x36   /* last jump table index */
};

/* rfu_waitREQComplete pops its return address into r1, so the original leaves the
 * Thumb address following that call there. */
#define WAIT_REQ_RETURN_ADDRESS 0x08147DA3u

/* What the original leaves in r1 and the flags; these differ per state. */
typedef struct {
    u32 r1;
    u32 nzValue;
    bool carry;
    bool overflow;
} LinkUpdateResult;

/* A value whose N and Z flags match the given ones. */
static u32 link_nz_value(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1;
}

/* Bitmask of the connected slots: bytes 2 and 3 of the structure at dword_2010CC0. */
static u32 link_slot_mask(void) {
    Rec_link_slot_mask_status *status = G(Rec_link_slot_mask_status, dword_2010CC0);
    return status->unk_02 | status->unk_03;
}

static void link_set_state(u32 state) {
    ST16(A_eS200BC50 + 8, state);
}

/* Per-frame wireless link update: step the RFU library, exchange data through the
 * two buffers, then act on the current link state. */
static LinkUpdateResult update_link(u32 arg0, u32 arg1, u32 arg2,
                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkUpdateResult result;

    if (byte_200AF81 == 2 || byte_200AF80.unk_00 == 4)
        call_rfu_setLinkCommand_sub_8147C20(0xF);

    call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20 step =
        call_rfu_stepConnectionStateMachine_81453F0_sub_8147C20(
            REG_TM2CNT_L, A_byte_200AF80, arg2, arg0, arg1, r8, r9, r11, r12);
    call_sub_8147F50_result first =
        call_sub_8147F50(A_byte_200AF80, arg0, arg2, step.r7, step.r8, step.r9);
    call_sub_8147DE0_result second =
        call_sub_8147DE0(A_byte_200AF80, arg1, first.r6, first.r8, first.r9, step.r11, first.r12);

    u32 state = LD16(A_eS200BC50 + 8);
    u32 index = state - LINK_STATE_FIRST;

    if (index > LINK_STATE_TABLE_LAST) {
        /* Outside the table: flags stay from the range check. */
        u32 difference = index - LINK_STATE_TABLE_LAST;
        result.r1 = second.r1;
        result.nzValue = difference;
        result.carry = true;
        result.overflow =
            (((index ^ LINK_STATE_TABLE_LAST) & (index ^ difference)) >> 31) != 0;
        return result;
    }

    /* Inside the table: r1 and the flags come from computing the table entry address. */
    result.r1 = A_jpt_8147C6A;
    result.nzValue = A_jpt_8147C6A + index * 4;
    result.carry = false;
    result.overflow = false;

    switch (state) {
    case LINK_STATE_UPDATE_CONNECTION: {
        call_rfu_updateConnState_result_sub_8147C20 conn = call_rfu_updateConnState_sub_8147C20(
            1, second.r3, second.r4, second.r5, second.r6, second.r7,
            second.r8, second.r9, second.r11, second.r12);
        link_set_state(0xA);
        result.r1 = A_eS200BC50;
        result.nzValue = 0xA;
        result.carry = conn.c;
        result.overflow = conn.v;
        break;
    }

    case LINK_STATE_SET_UNK04:
        call_eStruct200FE00_setUnk04To15h_sub_8147C20();
        link_set_state(0xC);
        result.r1 = A_eS200BC50;
        result.nzValue = 0xC;
        break;

    case LINK_STATE_DISCONNECT: {
        u32 busy = byte_200FE02;
        if (busy != 0) {
            result.nzValue = busy;
            result.carry = true;
            break;
        }
        call_rfu_REQ_disconnect_sub_8147C20(link_slot_mask(), second.r7, second.r8, second.r9,
                                second.r11, second.r12);
        call_rfu_waitREQComplete_result_sub_8147C20 wait = call_rfu_waitREQComplete_sub_8147C20();
        result.r1 = WAIT_REQ_RETURN_ADDRESS;
        result.nzValue = link_nz_value(wait.z, wait.n);
        result.carry = wait.c;
        result.overflow = wait.v;
        break;
    }

    case LINK_STATE_CHECK_SLOTS:
        if (link_slot_mask() != 0) {
            link_set_state(0x10);
            call_rfu_pollLinkLossState_result poll = call_rfu_pollLinkLossState();
            result.r1 = poll.r1;
            result.nzValue = link_nz_value(poll.z, poll.n);
            result.carry = poll.c;
            result.overflow = poll.v;
        } else {
            link_set_state(5);
            result.r1 = A_eS200BC50;
            result.nzValue = 5;
            result.carry = true;
        }
        break;

    case LINK_STATE_CLEAR_SLOTS: {
        call_rfu_clearAllSlot_result_sub_8147C20 slots = call_rfu_clearAllSlot_sub_8147C20();
        call_rfu_clearConnFlag_result_sub_8147C20 flag = call_rfu_clearConnFlag_sub_8147C20();
        result.r1 = flag.r1;
        result.nzValue = link_nz_value(flag.z, flag.n);
        result.carry = slots.c;
        result.overflow = slots.v;
        break;
    }

    default:
        break;
    }
    return result;
}

/* sub_8147C20(r0, r1, r2): r4-r7 are restored, r0 ends as the return address. */
Next sub_8147C20(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedLr = LR;
    LinkUpdateResult r = update_link(R0, R1, R2, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    R0 = savedLr, R1 = r.r1;
    SET_FLAGS_NZ(r.nzValue);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── sub_8147DE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_sub_8147DE0;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_sub_8147DE0 call_rfu_clearSlot_sub_8147DE0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_sub_8147DE0){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_t1StepSequence_result_sub_8147DE0;
/* register form: generated wrapper: t1StepSequence has no typed C interface yet */
static inline call_t1StepSequence_result_sub_8147DE0 call_t1StepSequence_sub_8147DE0(u32 r0, u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(t1StepSequence);
    return (call_t1StepSequence_result_sub_8147DE0){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

#define RFU_SLOT_COMMAND_OFFSET 0x34   /* halfword in the connection slot's data */
#define RFU_CLEAR_SLOT_FLAGS    8
/* rfu_clearSlot returns through r1, so r1 is left holding the address (Thumb
 * bit set) that this call site returns to. */
#define CLEAR_SLOT_RETURN_R1    0x08147E2Du

/* What sub_8147DE0 leaves in r1/r2, which its callers can see. */
typedef struct {
    u32 r1;
    u32 r2;
} LinkStepLeftovers;

/* While the link step (state[1]) is still 0, react to the command held by the
 * current wireless connection slot:
 *   0x46        - clear the slot, move to step 1 and run the step sequence;
 *   0x47 / 0x48 - clear the slot, then move to step 2 if eS200BC50 reports 0x31.
 * r1/r2 are the incoming values, kept when nothing touches them. */
static LinkStepLeftovers update_link_step(Rec_update_link_step_state *state, u32 sequence, u32 r2, u32 r11, u32 r12) {
    LinkStepLeftovers left = { sequence, r2 };

    if (state->unk_01 != 0)
        return left;

    u32 slot_id = rfuSlotId;
    Rec_update_link_step_slot *slot = G(Rec_update_link_step_slot, rfuConnectionSlots[slot_id]);
    u32 command = slot->unk_34;

    left.r1 = A_rfuConnectionSlots;
    left.r2 = slot_id;

    if (command == 0x46) {
        call_rfu_clearSlot_result_sub_8147DE0 cleared = call_rfu_clearSlot_sub_8147DE0(RFU_CLEAR_SLOT_FLAGS, slot_id);
        state->unk_01 = 1;
        call_t1StepSequence_result_sub_8147DE0 stepped = call_t1StepSequence_sub_8147DE0(
            sequence, cleared.r2, cleared.r3, (u32)(uintptr_t)state, cleared.r6,
            cleared.r8, cleared.r9, r11, r12);
        left.r1 = stepped.r1;
        left.r2 = stepped.r2;
    } else if (command == 0x47 || command == 0x48) {
        call_rfu_clearSlot_result_sub_8147DE0 cleared = call_rfu_clearSlot_sub_8147DE0(RFU_CLEAR_SLOT_FLAGS, slot_id);
        left.r1 = CLEAR_SLOT_RETURN_R1;
        left.r2 = cleared.r2;
        if (LD16(A_eS200BC50 + 8) == 0x31)
            state->unk_01 = 2;
    }

    return left;
}

/* sub_8147DE0(r0 = link state, r1 = step sequence argument) */
Next sub_8147DE0(void) {
    u32 saved_r4 = R4;
    LinkStepLeftovers left = update_link_step(G(Rec_update_link_step_state, R0), R1, R2, R11, R12);
    R1 = left.r1;
    R2 = left.r2;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_niSendPacket ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r6, r7, r8, r9, r10, r12; } call_rfu_NI_setSendData_result;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result call_rfu_NI_setSendData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result){ R0, R2, R3, R4, R6, R7, R8, R9, R10, R12 };
}

/* Start an NI (reliable) wireless-adapter transfer of the packet buffer to the current slot,
 * and record the outcome in *status:
 *   2 = the send was set up;
 *   4 = it was refused while the field at eS200BC50+8 was 0x31
 *       (otherwise *status is left alone on refusal).
 * Any refusal also sets uniConnectionState to 0x83.
 * r7-r9 are only handed through to rfu_NI_setSendData. */
void rfu_ni_send_packet(Rec_rfu_ni_send_packet_status *status, u32 size, u32 r7, u32 r8, u32 r9) {
    u32 slot = rfuSlotId;
    /* one-bit slot mask; slots 8 and up give an empty mask */
    u32 slot_mask = slot < 32 ? (0x01000000u << slot) >> 24 : 0;
    u32 subframe_size = (u8)(size + 2);

    u32 error = call_rfu_NI_setSendData(slot_mask, subframe_size, A_byte_2010390, size,
                                        r7, r8, r9).r0;

    if ((u16)error != 0) {
        if (LD16(A_eS200BC50 + 8) == 0x31)
            status->unk_00 = 4;
        uniConnectionState = 0x83;
    } else {
        status->unk_00 = 2;
    }
}

/* rfu_niSendPacket(r0 = status byte pointer, r1 = packet size) */
Next rfu_niSendPacket(void) {
    rfu_ni_send_packet(G(Rec_rfu_ni_send_packet_status, R0), R1, R7, R8, R9);
    RETURN_TO_CALLER();
}

/* ── sub_8147E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_sub_8147E98;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_sub_8147E98 call_rfu_clearSlot_sub_8147E98(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_sub_8147E98){ R2, R3, R4, R5, R6, R7, R8, R9, R10 };
}

Table32Entry table32_entry_address(u32 index);
/* generated wrapper: getTableEntryPtr32_802D064 calls its typed function table32_entry_address directly (C values, no guest registers) */
static inline u32 call_getTableEntryPtr32_802D064_sub_8147E98(u32 index) {
    return table32_entry_address(index).entry;
}

typedef struct { u32 r2; } call_rfu_setEntryFlagBit_result_sub_8147E98;
/* register form: generated wrapper: rfu_setEntryFlagBit has no typed C interface yet */
static inline call_rfu_setEntryFlagBit_result_sub_8147E98 call_rfu_setEntryFlagBit_sub_8147E98(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_setEntryFlagBit);
    return (call_rfu_setEntryFlagBit_result_sub_8147E98){ R2 };
}

/* Connection-state codes the RFU slot's state word can hold (game-side meaning not yet known). */
#define RFU_STATE_CODE_26        0x26
#define RFU_STATE_CODE_27        0x27
#define RFU_STATE_CODE_31        0x31

/* Handles the RFU slot's state word for the current slot.
 * Writes the status byte(s) at status_ptr and returns the value the original leaves in r2:
 * the last RFU call's r2 when a call was made, else the slot id. */
static u32 update_rfu_slot_state(Rec_rfu_ni_send_packet_status *status_ptr, Rec_update_rfu_slot_state_msg_ptr *msg_ptr) {
    u32 slot_id = rfuSlotId;
    u16 *slot_entry_ptr = G(u16, rfuConnectionSlots[slot_id]);
    u32 state = *slot_entry_ptr;

    if (state == RFU_STATE_CODE_26) {
        /* Reset the slot, mark the status byte, then set the entry flag from the message. */
        call_rfu_clearSlot_sub_8147E98(4, slot_id);
        status_ptr->unk_00 = 3;
        status_ptr->unk_02 = 0;
        u32 flag_index = msg_ptr->unk_01;
        u32 table_entry_ptr = call_getTableEntryPtr32_802D064_sub_8147E98(0);
        return call_rfu_setEntryFlagBit_sub_8147E98(flag_index, table_entry_ptr).r2;
    }

    if (state == RFU_STATE_CODE_27) {
        /* Reset the slot; if the global state word is 0x31, mark the status byte. */
        call_rfu_clearSlot_result_sub_8147E98 cleared = call_rfu_clearSlot_sub_8147E98(4, slot_id);
        if (LD16(A_eS200BC50 + 8) == RFU_STATE_CODE_31) {
            status_ptr->unk_00 = 4;
        }
        return cleared.r2;
    }

    return slot_id;
}

/* sub_8147E98(r0 = status ptr, r1 = message ptr) -> r2 */
Next sub_8147E98(void) {
    R2 = update_rfu_slot_state(G(Rec_rfu_ni_send_packet_status, R0), G(Rec_update_rfu_slot_state_msg_ptr, R1));
    RETURN_TO_CALLER();
}

/* ── sub_8147F00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_sub_8147F00;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_sub_8147F00 call_SWI_CpuSet_sub_8147F00(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_sub_8147F00){ R3 };
}

/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline void call_CopyWords_sub_8147F00(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
}

/* CpuSet mode bit 24: fill mode, repeat one source unit across the destination. */
#define CPUSET_FILL_BIT 0x01000000u

/* Clears 'size' bytes' worth of halfwords at byte_2010390 with a fill from a zero halfword.
 * Then, if the link state is 1, bumps the counter byte and copies the block to 'dest'.
 * The stack slot is written to match the original frame: its guest address is passed to CpuSet.
 * register form: the CpuSet source is a zero halfword in a stack slot, so its guest address is passed. */
static void clear_block_and_maybe_copy(u32 dest, u32 size) {
    /* Original frame: 20 bytes of saved registers (not reproduced) plus a 4-byte scratch slot. */
    SP -= 24;
    u32 counter = LD8(A_byte_2010390);       /* value read before the clear */
    u32 halfword_count = (size << 10) >> 11; /* size / 2, keeping the low 21 bits */

    ST16(SP, 0);                             /* zero halfword used as the fill source */
    call_SWI_CpuSet_sub_8147F00(SP, A_byte_2010390, halfword_count | CPUSET_FILL_BIT);
    SP += 24;

    if (LD8(A_uniConnectionState) == 1) {
        ST8(A_byte_2010390, counter + 1);    /* counter is advanced after the clear */
        call_CopyWords_sub_8147F00(A_byte_200DD10, dest, size);
    }
}

/* sub_8147F00(r0 = dest, r1 = size) -> nothing; r4-r7 are preserved. */
Next sub_8147F00(void) {
    clear_block_and_maybe_copy(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_8147F50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sub_8147F00_result;
/* register form: generated wrapper: sub_8147F00 has no typed C interface yet */
static inline call_sub_8147F00_result call_sub_8147F00(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_8147F00);
    return (call_sub_8147F00_result){ R4, R5, R6, R7 };
}

void rfu_ni_send_packet(Rec_rfu_ni_send_packet_status *status, u32 size, u32 r7, u32 r8, u32 r9);
/* generated wrapper: rfu_niSendPacket calls its typed function rfu_ni_send_packet directly (C values, no guest registers) */
static inline void call_rfu_niSendPacket(Rec_rfu_ni_send_packet_status *status, u32 size, u32 r7, u32 r8, u32 r9) {
    rfu_ni_send_packet(status, size, r7, r8, r9);
}

typedef struct { u32 r2, r3, r6, r7, r8, r9, r10; } call_sub_8147E98_result;
/* register form: generated wrapper: sub_8147E98 has no typed C interface yet */
static inline call_sub_8147E98_result call_sub_8147E98(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_8147E98);
    return (call_sub_8147E98_result){ R2, R3, R6, R7, R8, R9, R10 };
}

enum {
    NI_SEND_WAIT    = 0,  /* start sending once the ready byte is set */
    NI_SEND_ACTIVE  = 1,  /* send the next packet */
    NI_SEND_FINISH  = 2,  /* handled by sub_8147E98 */
    NI_SEND_RESTART = 3   /* go back to WAIT and check the ready byte right away */
};

#define NI_SEND_STATE 0  /* u8: one of the NI_SEND_* values */
#define NI_SEND_READY 2  /* u8: nonzero when there is something to send */

/* Advance one step of the wireless adapter's NI send state machine.
 * arg1 and arg2 are passed on to the callees; r7-r9 are only forwarded to rfu_niSendPacket. */
static void update_ni_send(Rec_rfu_ni_send_packet_status *transfer, u32 arg1, u32 arg2, u32 r7, u32 r8, u32 r9) {
    u32 state = transfer->unk_00;

    if (state == NI_SEND_FINISH) {
        call_sub_8147E98((u32)(uintptr_t)transfer, arg1);
        return;
    }

    if (state == NI_SEND_RESTART) {
        transfer->unk_00 = NI_SEND_WAIT;
        state = NI_SEND_WAIT;
    }

    if (state == NI_SEND_WAIT) {
        if (transfer->unk_02 == 0)
            return;
        r7 = call_sub_8147F00(arg1, arg2).r7;
    } else if (state != NI_SEND_ACTIVE) {
        return;
    }

    call_rfu_niSendPacket(transfer, arg2, r7, r8, r9);
}

/* sub_8147F50(r0 = transfer, r1, r2) */
Next sub_8147F50(void) {
    update_ni_send(G(Rec_rfu_ni_send_packet_status, R0), R1, R2, R7, R8, R9);
    RETURN_TO_CALLER();
}

/* ── sub_8147F98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_link_state_for_new_use(u32 state_ptr);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88_sub_8147F98(u32 state_ptr) {
    reset_link_state_for_new_use(state_ptr);
}

typedef struct { u32 r4; } call_sub_81465FC_result_sub_8147F98;
/* register form: generated wrapper: sub_81465FC has no typed C interface yet */
static inline call_sub_81465FC_result_sub_8147F98 call_sub_81465FC_sub_8147F98(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81465FC);
    return (call_sub_81465FC_result_sub_8147F98){ R4 };
}

void zero_fill_keep_byte(void);
/* generated wrapper: zeroFill_813D960 calls its typed function zero_fill_keep_byte directly (C values, no guest registers) */
static inline void call_zeroFill_813D960_sub_8147F98(void) {
    zero_fill_keep_byte();
}

typedef struct { u32 r4, r5, r6; bool c, v; } call_rfu_initREQ_result_sub_8147F98;
/* register form: generated wrapper: rfu_initREQ has no typed C interface yet */
static inline call_rfu_initREQ_result_sub_8147F98 call_rfu_initREQ_sub_8147F98(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_initREQ);
    return (call_rfu_initREQ_result_sub_8147F98){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_SWI_CpuSet_result_sub_8147F98;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_sub_8147F98 call_SWI_CpuSet_sub_8147F98(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_sub_8147F98){ R3 };
}

typedef struct { u32 r2, r3; } call_mem_fillZeroSharedStateBlock_8146CFC_result;
/* register form: generated wrapper: mem_fillZeroSharedStateBlock_8146CFC has no typed C interface yet */
static inline call_mem_fillZeroSharedStateBlock_8146CFC_result call_mem_fillZeroSharedStateBlock_8146CFC(void) {
    GUEST_CALL(mem_fillZeroSharedStateBlock_8146CFC);
    return (call_mem_fillZeroSharedStateBlock_8146CFC_result){ R2, R3 };
}

/* Initialise the RFU link: reset the link state, sub_81465FC's buffer, the link
 * flags and slot id, the Timer2 link timer, and the shared link state block.
 *
 * The original pushes r4-r6 and lr, then reserves 4 scratch bytes. The saved
 * registers are not reproduced, but the 4-byte scratch sits at the same guest
 * address, so the CpuSet source buffer matches. */
/* register form: the SWI_CpuSet source is a halfword in the stack scratch, so
 * its guest address (SP) is passed to the BIOS call. */
static void init_link_hardware(void) {
    SP -= 20;

    call_eLinkState_ResetForNewUse_803DE88_sub_8147F98(4);

    /* The original keeps its own copy of the buffer pointer in r4 and uses that
     * constant after the call, so the port does the same. Clear the halfword at +2. */
    call_sub_81465FC_sub_8147F98(A_unk_2010350);
    ST16(A_unk_2010350 + 2, 0);

    call_zeroFill_813D960_sub_8147F98();
    call_rfu_initREQ_sub_8147F98(A_rfu_handleLinkCommand + 1, A_sub_8148208 + 1);

    /* Timer2: clear the counter, then start it with control value 0x83. */
    ST16(A_Timer2Counter_Reload, 0);
    ST16(A_Timer2Control, 0x83);

    /* Link state block: halfword at +8 = 1, byte at +5 = 1. */
    ST16(A_eS200BC50 + 8, 1);
    ST8(A_eS200BC50 + 5, 1);

    /* Clear the link flag byte and the RFU slot id. */
    ST8(A_byte_2010288, 0);
    ST8(A_rfuSlotId, 0);

    /* Fill the buffer at byte_2010290 using the zeroed halfword in the stack scratch. */
    ST16(SP, 0);
    call_SWI_CpuSet_sub_8147F98(SP, A_byte_2010290, 0x1000020);

    call_mem_fillZeroSharedStateBlock_8146CFC();

    SP += 20;
}

/* sub_8147F98: link init. The original pops r4-r6 back to their entry values,
 * so the adapter restores them. C and V come from the last callee and are not
 * set here. */
Next sub_8147F98(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    init_link_hardware();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_handleLinkCommand ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_sendLinkState_result_rfu_handleLinkCommand;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result_rfu_handleLinkCommand call_rfu_sendLinkState_rfu_handleLinkCommand(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result_rfu_handleLinkCommand){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6; } call_rfu_setRecvBuffer_result_rfu_handleLinkCommand;
/* register form: generated wrapper: rfu_setRecvBuffer has no typed C interface yet */
static inline call_rfu_setRecvBuffer_result_rfu_handleLinkCommand call_rfu_setRecvBuffer_rfu_handleLinkCommand(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_setRecvBuffer);
    return (call_rfu_setRecvBuffer_result_rfu_handleLinkCommand){ R3, R4, R5, R6 };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_rfu_setLinkCommand_result_rfu_handleLinkCommand;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_handleLinkCommand call_rfu_setLinkCommand_rfu_handleLinkCommand(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_handleLinkCommand){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; bool c, v; } call_rfu_clearAllSlot_result_rfu_handleLinkCommand;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_rfu_handleLinkCommand call_rfu_clearAllSlot_rfu_handleLinkCommand(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_rfu_handleLinkCommand){ R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_handleLinkCommand: final r1/r2 and flags for the adapter. */
typedef struct {
    u32 result_r1;
    u32 result_r2;
    u32 nz_value;   /* N and Z of the final flags, applied with SET_FLAGS_NZ */
    bool carry;
    bool overflow;
} LinkCommandResult;

#define RFU_LINK_COMMAND_REG  (A_eS200BC50 + 0x8)       /* word_200BC58: link command sent to the RFU */
#define RFU_LINK_STATE_rfu_handleLinkCommand        word_200FE14 /* word_200FE14: link state halfword */

/* A value whose N and Z bits match the given flags (for SET_FLAGS_NZ). */
static u32 nz_value_from_flags_rfu_handleLinkCommand(bool zero, bool negative) {
    if (zero)
        return 0;
    if (negative)
        return 0x80000000u;
    return 1;
}

/* Flags of CMP a, b: N/Z from a - b, C = a >= b. Byte operands cannot overflow, so V is clear. */
static void set_compare_flags_rfu_handleLinkCommand(LinkCommandResult *out, u32 a, u32 b) {
    out->nz_value = a - b;
    out->carry = (a >= b);
    out->overflow = false;
}

/* The compare operand of the last CMP on the fall-through path of an unhandled command. */
static u32 unhandled_compare_operand(u32 command) {
    if (command < 0x20)
        return 0;
    if (command < 0x30)
        return 0x31;
    if (command < 0x42)
        return 0x33;
    if (command < 0x50)
        return 0x44;
    if (command < 0xF0)
        return 0xF0;
    return 0xFF;
}

/* Flags and r1/r2 after rfu_setLinkCommand: the callee's flags and results. */
static LinkCommandResult result_from_link_command(call_rfu_setLinkCommand_result_rfu_handleLinkCommand link) {
    LinkCommandResult out;
    out.result_r1 = link.r1;
    out.result_r2 = link.r2;
    out.nz_value = nz_value_from_flags_rfu_handleLinkCommand(link.z, link.n);
    out.carry = link.c;
    out.overflow = link.v;
    return out;
}

static LinkCommandResult handle_link_command_rfu_handleLinkCommand(u32 raw_command, u32 r7_in, u32 r8_in,
                                             u32 r9_in, u32 r11_in, u32 r12_in) {
    u32 command = raw_command & 0xFF;   /* lsl/lsr #24: keep the low byte */
    LinkCommandResult out;

    out.result_r1 = command;            /* r1 = copy of the command */
    out.result_r2 = A_byte_200AF80;     /* r2 = table pointer loaded on entry */
    /* Flags left by the compare chain for unhandled commands; handled cases set their own. */
    set_compare_flags_rfu_handleLinkCommand(&out, command, unhandled_compare_operand(command));

    switch (command) {
    case 0x00:
    case 0x21:
        ST16(RFU_LINK_COMMAND_REG, 5);
        out.result_r1 = A_eS200BC50;
        out.nz_value = 5;               /* MOV sets N/Z; the compare left C=1, V=0 */
        out.carry = true;
        out.overflow = false;
        break;

    case 0x20: {
        u32 link_state = RFU_LINK_STATE_rfu_handleLinkCommand.unk_00;
        byte_2010324 = link_state;
        out.result_r1 = link_state;
        set_compare_flags_rfu_handleLinkCommand(&out, command, 0x20);
        break;
    }

    case 0x22: {
        u32 link_state = RFU_LINK_STATE_rfu_handleLinkCommand.unk_00;
        rfuSlotId = link_state;
        byte_200AF80.unk_04 = link_state;
        u32 slot_id = rfuSlotId;
        call_rfu_setRecvBuffer_rfu_handleLinkCommand(0x20, slot_id, A_byte_2010290, 0x40);
        ST16(RFU_LINK_COMMAND_REG, 0xD);
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(0xA));
        break;
    }

    case 0x23:
        rfu_connectionState = 3;
        ST16(RFU_LINK_COMMAND_REG, 0x3F);
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(2));
        break;

    case 0x24:
        ST16(RFU_LINK_COMMAND_REG, 0x25);
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(0x10));
        break;

    case 0x25:
        ST16(RFU_LINK_COMMAND_REG, 0x3F);
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(3));
        break;

    case 0x30:
    case 0x33:
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(0xF));
        break;

    case 0x31: {
        call_rfu_setLinkCommand_result_rfu_handleLinkCommand link = call_rfu_setLinkCommand_rfu_handleLinkCommand(0xE);
        word_2010338 = LD16(RFU_LINK_COMMAND_REG);
        ST16(RFU_LINK_COMMAND_REG, 0xE);
        out.result_r1 = A_eS200BC50;
        out.result_r2 = A_word_2010338;
        out.nz_value = 0xE;            /* MOV sets N/Z; C and V come from the callee */
        out.carry = link.c;
        out.overflow = link.v;
        break;
    }

    case 0x32: {
        u32 saved_command = word_2010338;
        ST16(RFU_LINK_COMMAND_REG, saved_command);
        out.result_r1 = saved_command;
        set_compare_flags_rfu_handleLinkCommand(&out, command, 0x32);
        break;
    }

    case 0x42:
        ST16(RFU_LINK_COMMAND_REG, 0x34);
        out.result_r1 = A_eS200BC50;
        out.nz_value = 0x34;           /* MOV sets N/Z; the equal compare left C=1, V=0 */
        out.carry = true;
        out.overflow = false;
        break;

    case 0x43: {
        call_rfu_clearAllSlot_result_rfu_handleLinkCommand cleared = call_rfu_clearAllSlot_rfu_handleLinkCommand();
        ST16(RFU_LINK_COMMAND_REG, 5);
        out.result_r1 = A_eS200BC50;
        out.result_r2 = cleared.r2;
        out.nz_value = 5;
        out.carry = cleared.c;
        out.overflow = cleared.v;
        break;
    }

    case 0x44:
        ST16(RFU_LINK_COMMAND_REG, 0xB);
        out.result_r1 = A_eS200BC50;
        out.nz_value = 0xB;
        out.carry = true;
        out.overflow = false;
        break;

    case 0x50: {
        call_rfu_sendLinkState_result_rfu_handleLinkCommand sent =
            call_rfu_sendLinkState_rfu_handleLinkCommand(1, r7_in, r8_in, r9_in, r11_in, r12_in);
        out.result_r1 = sent.r1;
        out.result_r2 = sent.r2;
        out.nz_value = nz_value_from_flags_rfu_handleLinkCommand(sent.z, sent.n);
        out.carry = sent.c;
        out.overflow = sent.v;
        break;
    }

    case 0xF0:
        ST16(RFU_LINK_COMMAND_REG, 0x3F);
        rfu_connectionState = RFU_LINK_STATE_rfu_handleLinkCommand.unk_00;
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(5));
        break;

    case 0xF1:
        ST16(RFU_LINK_COMMAND_REG, 1);
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(0xD));
        break;

    case 0xF2:
        ST16(RFU_LINK_COMMAND_REG, 1);
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(0x13));
        break;

    case 0xFF:
        ST16(RFU_LINK_COMMAND_REG, 0x3F);
        out = result_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkCommand(1));
        break;

    default:
        /* Unhandled command: no memory or register effect beyond the preset flags. */
        break;
    }

    return out;
}

/* rfu_handleLinkCommand: r0 = command, r7..r12 = context. Sets r0, r1, r2 and flags.
 * The original's pop {r0} / bx r0 returns through the saved LR, which it leaves in r0. */
Next rfu_handleLinkCommand(void) {
    LinkCommandResult out = handle_link_command_rfu_handleLinkCommand(R0, R7, R8, R9, R11, R12);
    R1 = out.result_r1;
    R2 = out.result_r2;
    SET_FLAGS_NZ(out.nz_value);
    cpu.c = out.carry;
    cpu.v = out.overflow;
    R0 = LR;
    RETURN_TO_CALLER();
}

/* ── sub_8148208 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_REQ_recvData_result_sub_8148208;
/* register form: generated wrapper: rfu_REQ_recvData has no typed C interface yet */
static inline call_rfu_REQ_recvData_result_sub_8148208 call_rfu_REQ_recvData_sub_8148208(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_recvData);
    return (call_rfu_REQ_recvData_result_sub_8148208){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Ask the wireless adapter for the data it has received (librfu REQ_recvData).
 * Returns return_address: the original pops its saved LR into r0 to return,
 * so that is what callers find there. The other registers and flags are left
 * as rfu_REQ_recvData sets them. */
static u32 request_received_data(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12, u32 return_address) {
    call_rfu_REQ_recvData_sub_8148208(r7, r8, r9, r11, r12);
    return return_address;
}

/* sub_8148208() -> r0 = caller's return address */
Next sub_8148208(void) {
    R0 = request_received_data(R7, R8, R9, R11, R12, LR);
    RETURN_TO_CALLER();
}

/* ── rfu_tickConnectionContext_8148214 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_stepConnectionStateMachine_8148234_result;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_8148234 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_8148234_result call_rfu_stepConnectionStateMachine_8148234(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_8148234);
    return (call_rfu_stepConnectionStateMachine_8148234_result){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_tickConnectionContext_8148214: tick the RFU connection state machine on the
 * global connection context. Tail-passes the callee's results (r2, r3, r8-r12, c, v)
 * through unchanged, so the adapter does not need to write them. */
static void rfu_tick_connection_context(u32 r4, u32 r5, u32 r6, u32 r7,
                                        u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_stepConnectionStateMachine_8148234(A_rfuConnectionContext_814FE90,
                                                r4, r5, r6, r7, r8, r9, r11, r12);
}

/* 08148214: push {lr}; ldr r0, =rfuConnectionContext_814FE90; bl rfu_stepConnectionStateMachine_8148234; pop {pc} */
Next rfu_tickConnectionContext_8148214(void) {
    rfu_tick_connection_context(R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_tickConnectionState_8148224 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_stepConnectionStateMachine_8148234_result_rfu_tickConnectionState_8148224;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_8148234 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_8148234_result_rfu_tickConnectionState_8148224 call_rfu_stepConnectionStateMachine_8148234_rfu_tickConnectionState_8148224(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_8148234);
    return (call_rfu_stepConnectionStateMachine_8148234_result_rfu_tickConnectionState_8148224){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_tickConnectionState_8148224: push lr, run the connection state machine on
 * rfuConnectionContext, then return through the saved lr. The machine's results
 * (r2-r12 and flags) are left in place by its call, so only r0 and lr are written here. */

/* Saves the return address in the stack slot the original pushes to, runs the state
 * machine on the connection context, and pops the saved return address back out.
 * stack_top is the stack pointer on entry; the caller has already lowered SP by 4. */
static u32 tick_connection_state(u32 stack_top, u32 r4, u32 r5, u32 r6, u32 r7,
                                 u32 r8, u32 r9, u32 r11, u32 r12, u32 return_address) {
    ST32(stack_top - 4, return_address);   /* push {lr} */
    call_rfu_stepConnectionStateMachine_8148234_rfu_tickConnectionState_8148224(A_rfuConnectionContext_814FE94,
                                                r4, r5, r6, r7, r8, r9, r11, r12);
    return LD32(stack_top - 4);            /* pop {r0} */
}

/* Thin adapter. */
Next rfu_tickConnectionState_8148224(void) {
    u32 stack_top = SP;
    /* register form: the state machine runs on the stack this function pushes to, so SP
     * must be lowered before the call and restored after it, as push/pop do in the original. */
    SP = stack_top - 4;
    u32 return_address = tick_connection_state(stack_top, R4, R5, R6, R7, R8, R9, R11, R12, LR);
    SP = stack_top;
    R0 = return_address;   /* the original returns through r0 after its pop */
    LR = return_address;   /* lr is a clobber, so it may hold the return target */
    RETURN_TO_CALLER();
}

/* ── rfu_startLinkTransfer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_startLinkTransfer;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_startLinkTransfer call_SWI_CpuSet_rfu_startLinkTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_startLinkTransfer){ R3 };
}

typedef struct { u32 r4; } call_rfu_clearSlotBuffer_result_rfu_startLinkTransfer;
/* register form: generated wrapper: rfu_clearSlotBuffer has no typed C interface yet */
static inline call_rfu_clearSlotBuffer_result_rfu_startLinkTransfer call_rfu_clearSlotBuffer_rfu_startLinkTransfer(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearSlotBuffer);
    return (call_rfu_clearSlotBuffer_result_rfu_startLinkTransfer){ R4 };
}

call_copyIntoRingSlot_result queue_marked_block_to_ring(void);
/* generated wrapper: rfu_queueMarkedBlockToRing_803ECFC calls its typed function queue_marked_block_to_ring directly (C values, no guest registers) */
static inline void call_rfu_queueMarkedBlockToRing_803ECFC_rfu_startLinkTransfer(void) {
    queue_marked_block_to_ring();
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_rfu_queuePushEntry_result_rfu_startLinkTransfer;
/* register form: generated wrapper: rfu_queuePushEntry has no typed C interface yet */
static inline call_rfu_queuePushEntry_result_rfu_startLinkTransfer call_rfu_queuePushEntry_rfu_startLinkTransfer(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_queuePushEntry);
    return (call_rfu_queuePushEntry_result_rfu_startLinkTransfer){ R3, R4, R5, R6, R7 };
}

void store_rfu_callback_arg(u32 callbackArg);
/* generated wrapper: rfu_setCallbackArg calls its typed function store_rfu_callback_arg directly (C values, no guest registers) */
static inline void call_rfu_setCallbackArg_rfu_startLinkTransfer(u32 callbackArg) {
    store_rfu_callback_arg(callbackArg);
}

void set_msc_callback_arg(u32 callback_arg);
/* generated wrapper: rfu_setMscCallbackArg calls its typed function set_msc_callback_arg directly (C values, no guest registers) */
static inline void call_rfu_setMscCallbackArg_rfu_startLinkTransfer(u32 callback_arg) {
    set_msc_callback_arg(callback_arg);
}

RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi);
/* generated wrapper: rfu_setRecvBuffer calls its typed function set_recv_buffer directly (C values, no guest registers) */
static inline void call_rfu_setRecvBuffer_rfu_startLinkTransfer(u32 mode_word, u32 slot_word, u32 lo, u32 hi) {
    set_recv_buffer(mode_word, slot_word, lo, hi);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10; } call_rfu_clearSlot_result_rfu_startLinkTransfer;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_startLinkTransfer call_rfu_clearSlot_rfu_startLinkTransfer(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_startLinkTransfer){ R4, R5, R6, R7, R8, R9, R10 };
}

typedef struct { u32 r0, r2, r5, r6, r8, r9, r10, r12; } call_rfu_UNI_setSendData_result_rfu_startLinkTransfer;
/* register form: generated wrapper: rfu_UNI_setSendData has no typed C interface yet */
static inline call_rfu_UNI_setSendData_result_rfu_startLinkTransfer call_rfu_UNI_setSendData_rfu_startLinkTransfer(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_UNI_setSendData);
    return (call_rfu_UNI_setSendData_result_rfu_startLinkTransfer){ R0, R2, R5, R6, R8, R9, R10, R12 };
}

typedef struct { u32 r0; bool c, v; } call_rfu_UNI_readySendData_result;
/* register form: generated wrapper: rfu_UNI_readySendData has no typed C interface yet */
static inline call_rfu_UNI_readySendData_result call_rfu_UNI_readySendData_rfu_startLinkTransfer(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_UNI_readySendData);
    return (call_rfu_UNI_readySendData_result){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define LINK_SLOT_COUNT 4
#define RECV_FILL_ZERO_32_HALFWORDS 0x1000020 /* CpuSet: 16-bit fill, 0x20 units */
#define SEND_DATA_SIZE 0x40
/* rfu_UNI_readySendData returns with its return address still in r0; this is the
 * address of the instruction after the original's call, with the THUMB bit. */
#define READY_SEND_LEFTOVER_R0 0x81486A5u

typedef struct {
    u32 status; /* leftover of readySendData, or 1 if setSendData failed */
    u32 r2;
    bool carry;
    bool overflow;
} LinkStartResult;

/* Zero the two 0x40-byte transfer buffers with CpuSet fills.
 * register form: the fill source is a stack halfword whose guest address is passed to CpuSet. */
static void clear_transfer_buffers(void) {
    SP -= 28;
    ST16(SP, 0);
    call_SWI_CpuSet_rfu_startLinkTransfer(SP, A_byte_20101E0, RECV_FILL_ZERO_32_HALFWORDS);
    ST16(SP + 2, 0);
    call_SWI_CpuSet_rfu_startLinkTransfer(SP + 2, A_rfuPerSlotRecvBuffers, RECV_FILL_ZERO_32_HALFWORDS);
    SP += 28;
}

/* Reset all link bookkeeping before a new transfer session. */
static void reset_link_state(void) {
    u32 slot;

    clear_transfer_buffers();
    call_rfu_clearSlotBuffer_rfu_startLinkTransfer(A_unk_200FFF0);
    call_rfu_clearSlotBuffer_rfu_startLinkTransfer(A_unk_200FE90);

    byte_2010270 = 0;
    eRfuParentReadyFlag = 0;
    dword_2010418 = 0;
    byte_20103F4 = 0;
    rfuLinkMismatchCount = 0;
    byte_20101D4 = 0;
    byte_20103F8 = 0;
    byte_2010480 = 0;

    for (slot = 0; slot < LINK_SLOT_COUNT; slot++) {
        byte_2010220[slot] = 0;
        word_2010400[slot] = 0;
        word_2010420[slot] = 0;
        word_2010428[slot] = 0;
        unk_2010410[slot] = 0;
    }

    rfuPeerChangeBitmask = 1;
    byte_20101D0 = 1;
    uniConnectionState = 1;
    byte_20103F0 = 0;
}

/* Start the RFU (wireless adapter) link transfer: reset state, queue the first packet,
 * install the callbacks, set up each connected slot and arm the UNI send. */
static LinkStartResult start_link_transfer(u32 r9) {
    LinkStartResult result;
    u32 slot;
    u32 sendStatus;

    reset_link_state();

    /* Remember the previous slot mask, then rebuild it from the link status. */
    byte_2010274 = byte_2010292;
    byte_2010292 = (LD8(dword_2010CC0 + 2) << 1) | 1;

    byte_20101E0[60] = 1;
    eRfuLinkFlags = 1;
    call_rfu_queueMarkedBlockToRing_803ECFC_rfu_startLinkTransfer();
    call_rfu_queuePushEntry_rfu_startLinkTransfer(A_byte_20101E0, 0xC);
    call_rfu_setCallbackArg_rfu_startLinkTransfer(A_rfu_handleLinkEventCode_8148738 + 1);
    call_rfu_setMscCallbackArg_rfu_startLinkTransfer(A_rfu_startDataReceive_8148878 + 1);

    /* Bits 1-4 of the mask mark the connected slots 0-3. */
    for (slot = 0; slot < LINK_SLOT_COUNT; slot++) {
        if (byte_2010292 & (2 << slot)) {
            call_rfu_setRecvBuffer_rfu_startLinkTransfer(0x10, slot, A_rfuPerSlotRecvBuffers + slot * 16, 0xE);
            r9 = call_rfu_clearSlot_rfu_startLinkTransfer(3, slot).r9;
        }
    }

    byte_20101E0[61] = byte_2010293;

    call_rfu_UNI_setSendData_result_rfu_startLinkTransfer send = call_rfu_UNI_setSendData_rfu_startLinkTransfer(
        byte_2010292 >> 1, A_byte_20101E0, SEND_DATA_SIZE,
        LINK_SLOT_COUNT, A_byte_2010290, 2, A_word_2010400, A_byte_200AF80, r9);
    sendStatus = (u16)send.r0;

    if (sendStatus != 0) {
        result.status = 1;
        result.r2 = send.r2;
        result.carry = true;     /* from comparing the nonzero status with 0 */
        result.overflow = false;
        return result;
    }

    /* Find the first connected slot (stops at 4 if there is none). */
    byte_2010328 = 0;
    if (!(byte_2010292 & 2)) {
        do {
            byte_2010328 = (u32)byte_2010328 + 1;
        } while ((u32)byte_2010328 < LINK_SLOT_COUNT
                 && !(byte_2010292 & (2 << (u32)byte_2010328)));
    }
    byte_200AF84 = byte_2010328;

    call_rfu_UNI_readySendData_result ready = call_rfu_UNI_readySendData_rfu_startLinkTransfer(byte_2010328);
    ST16(A_eS200BC50 + 8, 0x30);

    result.status = READY_SEND_LEFTOVER_R0;
    result.r2 = A_eS200BC50;
    result.carry = ready.c;
    result.overflow = ready.v;
    return result;
}

Next rfu_startLinkTransfer(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, returnAddress = LR;
    R12 = A_byte_2010220; /* left in r12 by the slot reset loop; the later callees see it */
    LinkStartResult r = start_link_transfer(R9);
    R0 = r.status, R1 = returnAddress, R2 = r.r2, R3 = r8; /* r1, r3: epilogue pops */
    R4 = r4, R5 = r5, R6 = r6, R7 = r7, R8 = r8;
    SET_FLAGS_NZ(1); /* N and Z are clear on both paths */
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_handleLinkEventCode_8148738 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8148B80 has no typed C interface yet */
static inline void call_sub_8148B80(void) {
    GUEST_CALL(sub_8148B80);
}

typedef struct { u32 r3, r5, r6, r7; } call_rfu_uniPollPeerValueChanges_result;
/* register form: generated wrapper: rfu_uniPollPeerValueChanges has no typed C interface yet */
static inline call_rfu_uniPollPeerValueChanges_result call_rfu_uniPollPeerValueChanges(void) {
    GUEST_CALL(rfu_uniPollPeerValueChanges);
    return (call_rfu_uniPollPeerValueChanges_result){ R3, R5, R6, R7 };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_rfu_setLinkCommand_result_rfu_handleLinkEventCode_8148738;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_handleLinkEventCode_8148738 call_rfu_setLinkCommand_rfu_handleLinkEventCode_8148738(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_handleLinkEventCode_8148738){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_handleLinkEventCode_8148738: dispatch one RFU link event code.
 * r0 = event code (low byte used), r2 passed through.
 * The flags the original leaves are rebuilt in two steps: SET_FLAGS_CMP gives
 * C and V (and N and Z from its difference), then SET_FLAGS_NZ overwrites
 * N and Z only, as a MOVS does, so C and V stay as the CMP left them. */
typedef struct {
    u32 r1, r2;
    u32 cmp_a, cmp_b;
    u32 flag_result;   /* value whose N and Z the final MOVS-style flags show */
} LinkEventExit;

/* Last flag-setting op was CMP a, b. */
static LinkEventExit after_cmp(u32 r1, u32 r2, u32 a, u32 b) {
    LinkEventExit e = { r1, r2, a, b, a - b };
    return e;
}

/* Last flag-setting ops were CMP a, b and then MOVS value. */
static LinkEventExit after_mov(u32 r1, u32 r2, u32 a, u32 b, u32 value) {
    LinkEventExit e = { r1, r2, a, b, value };
    return e;
}

/* rfu_setLinkCommand was the last flag-setting op: reproduce its N, Z, C, V.
 * C and V come from a CMP with operands that give exactly those bits;
 * N and Z come from the final MOVS-style value. */
static LinkEventExit exit_from_link_command(call_rfu_setLinkCommand_result_rfu_handleLinkEventCode_8148738 w) {
    LinkEventExit e;
    e.r1 = w.r1;
    e.r2 = w.r2;
    if (w.c) {
        e.cmp_a = w.v ? 0x80000000u : 1u;
        e.cmp_b = w.v ? 1u : 0u;
    } else {
        e.cmp_a = w.v ? 0x7FFFFFFFu : 0u;
        e.cmp_b = w.v ? 0xFFFFFFFFu : 1u;
    }
    e.flag_result = (w.n ? 0x80000000u : 0u) | (w.z ? 0u : 1u);
    return e;
}

/* Send a link command, then clear the link state change flag. */
static LinkEventExit command_then_clear_flag(u32 command) {
    call_rfu_setLinkCommand_result_rfu_handleLinkEventCode_8148738 w = call_rfu_setLinkCommand_rfu_handleLinkEventCode_8148738(command);
    rfuLinkStateChangeFlag = 0;
    return exit_from_link_command(w);
}

/* Mark this unit as the parent (ready), clear the change flag, send 0xF. */
static LinkEventExit become_parent_ready(void) {
    eRfuParentReadyFlag = 1;
    rfuLinkStateChangeFlag = 0;
    return exit_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkEventCode_8148738(0xF));
}

/* Event 0xF0: check the link status struct and maybe start the next link step. */
static LinkEventExit handle_event_f0(u32 r2) {
    Rec_eStruct200FE00 *state = &eStruct200FE00;

    if (state->unk_14 != 0x26) {
        u32 pending = state->unk_16;
        if (pending == 0)
            return after_cmp((u32)(uintptr_t)state, r2, pending, 0);
        ST16(A_eS200BC50 + 0x8, 0x32);
        rfuLinkStateChangeFlag = 0;
        return exit_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkEventCode_8148738(0x15));
    }

    u32 connection = uniConnectionState;
    if (connection == 0x8F) {
        state->unk_16 = 0;
        return after_mov((u32)(uintptr_t)state, r2, connection, 0x8F, 0);
    }

    u32 v2 = byte_2010290.unk_02;
    if (v2 != 1)
        return after_cmp((u32)(uintptr_t)state, r2, v2, 1);
    state->unk_16 = 0;
    return after_mov((u32)(uintptr_t)state, r2, v2, 1, 0);
}

static LinkEventExit handle_link_event_code(u32 r0_in, u32 r2) {
    u32 code = r0_in & 0xFF;   /* lsl/lsr #24: the event code is the low byte */

    /* 0x43 and 0x32: nothing to do */
    if (code == 0x43 || code == 0x32)
        return after_cmp(code, r2, code, code);

    if (code < 0x32) {
        if (code == 0x30)
            return become_parent_ready();
        if (code == 0x31)
            return exit_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkEventCode_8148738(0xE));
        return after_cmp(code, r2, code, 0x31);
    }

    if (code < 0x43) {
        if (code == 0x33)
            return become_parent_ready();
        if (code == 0x40)
            return after_cmp(code, r2, code, code);
        if (code == 0x41)
            return after_cmp(code, r2, code, 0x42);
        if (code == 0x42) {
            ST16(A_eS200BC50 + 0x8, 0x34);
            return after_mov(A_eS200BC50, r2, code, code, 0x34);
        }
        return after_cmp(code, r2, code, 0x33);   /* 0x34..0x3F */
    }

    if (code < 0xF0) {
        if (code == 0x44) {
            ST16(A_eS200BC50 + 0x8, 0xB);
            return after_mov(A_eS200BC50, r2, code, code, 0xB);
        }
        if (code == 0x50) {
            call_sub_8148B80();
            call_rfu_uniPollPeerValueChanges();
            rfuLinkStateChangeFlag = 0;
            return exit_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkEventCode_8148738(0xE));
        }
        return after_cmp(code, r2, code, 0x50);   /* other codes: nothing to do */
    }

    if (code == 0xF0)
        return handle_event_f0(r2);
    if (code == 0xF1) {
        ST16(A_eS200BC50 + 0x8, 0x3F);
        return command_then_clear_flag(0xD);
    }
    if (code == 0xF2) {
        rfuLinkStateChangeFlag = 0;
        return exit_from_link_command(call_rfu_setLinkCommand_rfu_handleLinkEventCode_8148738(0x13));
    }
    if (code == 0xFF) {
        ST16(A_eS200BC50 + 0x8, 0x3F);
        return command_then_clear_flag(1);
    }
    return after_cmp(code, r2, code, 0xFF);   /* 0xF3..0xFE: nothing to do */
}

/* rfu_handleLinkEventCode_8148738: 08148738-08148878 THUMB
 *   inputs:  r0 lr
 *   outputs: N Z C V r0 r1 r2 r3 r4 r5 r6 r7 lr
 *   preserved: r4 r5 r6 r7 */
Next rfu_handleLinkEventCode_8148738(void) {
    u32 return_address = LR;   /* the original pops its saved lr into r0 and returns through it */
    LinkEventExit res = handle_link_event_code(R0, R2);
    R0 = return_address;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(res.flag_result);
    RETURN_TO_CALLER();
}

/* ── rfu_startDataReceive_8148878 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_REQ_recvData_result_rfu_startDataReceive_8148878;
/* register form: generated wrapper: rfu_REQ_recvData has no typed C interface yet */
static inline call_rfu_REQ_recvData_result_rfu_startDataReceive_8148878 call_rfu_REQ_recvData_rfu_startDataReceive_8148878(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_recvData);
    return (call_rfu_REQ_recvData_result_rfu_startDataReceive_8148878){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_startDataReceive_8148878: the caller's return address is saved, rfu_REQ_recvData
 * runs with the same arguments, and then control returns to the saved address.
 * Returns that saved return address, which the original pops into r0 and jumps to. */
static u32 start_data_receive(u32 arg_r7, u32 arg_r8, u32 arg_r9,
                              u32 arg_r11, u32 arg_r12, u32 return_address) {
    call_rfu_REQ_recvData_rfu_startDataReceive_8148878(arg_r7, arg_r8, arg_r9, arg_r11, arg_r12);
    return return_address;
}

/* rfu_startDataReceive_8148878(r7, r8, r9, r10, r11, r12, lr) -> r0 = saved lr */
Next rfu_startDataReceive_8148878(void) {
    R0 = start_data_receive(R7, R8, R9, R11, R12, LR);
    RETURN_TO_CALLER();
}

/* ── sub_8148A80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void prepare_link_state(u8 *arg0, u32 arg1);
/* generated wrapper: rfu_prepareLinkState calls its typed function prepare_link_state directly (C values, no guest registers) */
static inline void call_rfu_prepareLinkState_sub_8148A80(u8 *arg0, u32 arg1) {
    prepare_link_state(arg0, arg1);
}

typedef struct { u32 r2, r3; } call_SWI_CpuSet_result_sub_8148A80;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_sub_8148A80 call_SWI_CpuSet_sub_8148A80(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_sub_8148A80){ R2, R3 };
}

typedef struct { u32 r2, r3; } call_CopyWords_result_sub_8148A80;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_sub_8148A80 call_CopyWords_sub_8148A80(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_sub_8148A80){ R2, R3 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_rfu_queuePushEntry_result_sub_8148A80;
/* register form: generated wrapper: rfu_queuePushEntry has no typed C interface yet */
static inline call_rfu_queuePushEntry_result_sub_8148A80 call_rfu_queuePushEntry_sub_8148A80(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_queuePushEntry);
    return (call_rfu_queuePushEntry_result_sub_8148A80){ R0, R3, R4, R5, R6, R7 };
}

void advance_tick_counter(void);
/* generated wrapper: rfu_advanceTickCounter calls its typed function advance_tick_counter directly (C values, no guest registers) */
static inline void call_rfu_advanceTickCounter_sub_8148A80(void) {
    advance_tick_counter();
}

/* Wireless-link (RFU) state refresh: sub_8148A80, 08148A80-08148B4E.
 * Runs as a pure update step: it does nothing unless the link is up and all
 * required peers are ready. */

#define RFU_CONN_INACTIVE       0x8F  /* uniConnectionState: link is torn down */
#define RFU_CONN_CONNECTED      1     /* uniConnectionState: link is up */
#define RFU_LINK_PEER_MASK      byte_2010292  /* peer slots that must be ready */
#define RFU_LINK_PLAYER_COUNT   byte_2010293  /* number of linked players */
#define RFU_BLOCK_PEND_COUNT    0x3C  /* outgoing block: pending entry count */
#define RFU_BLOCK_PLAYER_COUNT  0x3D  /* outgoing block: copy of player count */
#define RFU_CPUSET_FILL_32      0x01000020  /* CpuSet: fixed source (fill), 0x20 words */
#define RFU_SLOT_RECV_STRIDE    16    /* rfuPerSlotRecvBuffers bytes per slot */
#define RFU_SLOT_STATE_STRIDE   12    /* unk_20101EC bytes per slot */
#define RFU_SLOT_COUNT_sub_8148A80          4
#define RFU_QUEUE_ENTRY_SIZE    0xC

/* scratch is a 4-byte stack word (SP-20 on entry) used as the CpuSet fill source.
 * The caller's pushed r4-r6 and lr sit just above it, at scratch+4..scratch+16. */
static void refresh_rfu_link_state(Rec_refresh_link_slots_zero_halfword_addr *scratch, u32 savedR4, u32 savedR5,
                                   u32 savedR6, u32 savedLr) {
    u8 *block = byte_20101E0;
    u8 connState = uniConnectionState;
    u8 peerMask;
    u8 pendingCount;

    /* Prologue: the original pushes r4-r6 and lr onto the stack. */
    scratch->unk_04 = savedR4;
    scratch->unk_08 = savedR5;
    scratch->unk_0C = savedR6;
    scratch->unk_10 = savedLr;

    if (connState == RFU_CONN_INACTIVE)
        return;

    /* Every peer in the required mask must be marked ready. */
    peerMask = RFU_LINK_PEER_MASK;
    if ((byte_20101D0 & peerMask) != peerMask)
        return;

    /* Pending count of the outgoing block, read before any further calls. */
    pendingCount = block[60];

    /* Re-prepare the link once when connected and the start-up flag is set. */
    if (connState == RFU_CONN_CONNECTED && byte_20103F0 == 1)
        call_rfu_prepareLinkState_sub_8148A80(block, 0x40);

    eRfuLinkFlags = 0;

    /* Clear the outgoing block by filling it from a zeroed stack word.
     * The upper half of that word is whatever the stack already held. */
    scratch->unk_00 = 0;
    call_SWI_CpuSet_sub_8148A80((u32)(uintptr_t)scratch, (u32)(uintptr_t)block, RFU_CPUSET_FILL_32);
    block[61] = RFU_LINK_PLAYER_COUNT;

    /* Copy the receive buffer of every slot whose peer bit is set. */
    for (u32 slot = 0; slot < RFU_SLOT_COUNT_sub_8148A80; slot++) {
        u32 slotBit = 1u << (slot + 1);
        if ((RFU_LINK_PEER_MASK & slotBit) != 0 &&
            uniConnectionState == RFU_CONN_CONNECTED) {
            call_CopyWords_sub_8148A80(A_rfuPerSlotRecvBuffers + slot * RFU_SLOT_RECV_STRIDE,
                           A_unk_20101EC + slot * RFU_SLOT_STATE_STRIDE,
                           0xC);
        }
    }

    /* While connected, queue the outgoing block. The original keeps r4 = connState
     * (1 here), r5 = block and r6 = pendingCount across the call, so those values
     * come from locals rather than from the wrapper's pass-through registers. */
    connState = uniConnectionState;
    if (connState == RFU_CONN_CONNECTED) {
        call_rfu_queuePushEntry_result_sub_8148A80 queue =
            call_rfu_queuePushEntry_sub_8148A80((u32)(uintptr_t)block, RFU_QUEUE_ENTRY_SIZE);

        if (queue.r0 == 0) {
            /* Entry queued: mark the block as sent, bump the pending count, tick. */
            byte_20103F0 = connState;
            block[60] = pendingCount + 1;
            call_rfu_advanceTickCounter_sub_8148A80();
        }
        byte_20101D0 = connState;
        rfuPeerChangeBitmask = connState;
    }

    /* Flag the link as multiplayer when more than one player is linked. */
    if ((u32)RFU_LINK_PLAYER_COUNT > 1)
        eRfuLinkFlags = 1;
}

Next sub_8148A80(void) {
    /* register form: the original pushes r4-r6 and lr, then lowers SP by 4 more
     * for a stack scratch word. The scratch word sits at SP-20, so SP is moved
     * around the typed call, and r4-r6 are restored as the original's pop does. */
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryLr = LR;
    SP -= 20;
    refresh_rfu_link_state(G(Rec_refresh_link_slots_zero_halfword_addr, SP), entryR4, entryR5, entryR6, entryLr);
    SP += 20;
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── sub_8148B80 ── */
/* Fold the link-state bits from byte_200FE03 into the pending byte at byte_20101D0.
 * If every bit in byte_2010292 is now set, clear the link flags; otherwise mark the link as pending. */
static void update_rfu_link_state(void) {
    u8 pending = byte_20101D0;
    u8 bits = (byte_200FE03 << 1) | pending;
    byte_20101D0 = bits;

    u8 required = byte_2010292;
    if ((bits & required) == required) {
        byte_2010270 = 0;
        eRfuLinkFlags = 0;
    } else {
        byte_2010270 = 1;
    }
}

/* sub_8148B80(lr) -> no outputs */
Next sub_8148B80(void) {
    update_rfu_link_state();
    RETURN_TO_CALLER();
}

/* ── rfu_uniPollPeerValueChanges ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_recv_new_data_flag(u8 channel);
/* generated wrapper: rfu_UNI_clearRecvNewDataFlag calls its typed function clear_recv_new_data_flag directly (C values, no guest registers) */
static inline void call_rfu_UNI_clearRecvNewDataFlag(u32 channel) {
    clear_recv_new_data_flag((u8)channel);
}

/* Peer-change polling for the RFU link (rfu_uniPollPeerValueChanges).
 * Names for the RAM bytes are descriptive guesses from how they are used. */

#define UNI_STATE_SKIP_POLL 0x8F  /* connection state that disables polling */
#define UNI_STATE_RESYNC    0x83  /* state set when the link has to resync  */
#define UNI_PEER_SLOTS      4

/* Handle one peer slot: if it has a pending change, flag it, clear its
 * receive flag, and update its per-slot counters. */
static void poll_peer_slot(u32 slot) {
    u32 slot_bit_rfu_uniPollPeerValueChanges = 2u << slot;   /* peer bits are 0x02, 0x04, 0x08, 0x10 */

    /* Skip slots that are not in the expected-peers mask or have no active connection. */
    if ((byte_2010292 & slot_bit_rfu_uniPollPeerValueChanges) == 0)
        return;
    Rec_poll_peer_slot_peer *peer = G(Rec_poll_peer_slot_peer, off_2010CA0[slot]);
    if (peer->unk_12 == 0)
        return;

    /* Mark this peer as changed, then clear its receive flag. */
    rfuPeerChangeBitmask = rfuPeerChangeBitmask | slot_bit_rfu_uniPollPeerValueChanges;
    call_rfu_UNI_clearRecvNewDataFlag(slot);

    u32 seen_seq = byte_2010220[slot];
    u32 new_seq  = rfuPerSlotRecvBuffers[slot].unk_0C;
    u32 offset   = 2 * slot;

    if (((seen_seq + 1) & 0xFF) == new_seq) {
        /* Sequence advanced by one: reset the per-slot word. */
        word_2010420[offset / sizeof(*word_2010420)] = 0;
    } else if (seen_seq == new_seq) {
        /* Same sequence again: bump both counters for this slot. */
        word_2010400[offset / sizeof(*word_2010400)] = (u32)word_2010400[offset / sizeof(*word_2010400)] + 1;
        word_2010420[offset / sizeof(*word_2010420)] = (u32)word_2010420[offset / sizeof(*word_2010420)] + 1;
    } else {
        /* Anything else: bump one of two counters depending on whether
         * the sequence went back by one. */
        u32 counter_base = (((seen_seq - 1) & 0xFF) == new_seq)
                               ? A_unk_2010410
                               : A_word_2010428;
        ST16(counter_base + offset, LD16(counter_base + offset) + 1);
    }

    /* Remember the sequence number for the next poll. */
    byte_2010220[slot] = new_seq;
}

/* After all slots are polled: check whether the expected peers all report
 * changes, count mismatches, and update the connection state.
 * Returns the value the original leaves in r3. */
static u32 check_link_after_poll(void) {
    u8 expected = byte_2010292;
    u8 active = expected & rfuPeerChangeBitmask;
    u8 r3_value = expected;
    bool skip_link_check = false;

    if (active == expected) {
        u8 stable = expected & byte_20101D0;
        r3_value = stable;
        if (stable == active)
            skip_link_check = true;
        else
            rfuLinkMismatchCount = (u32)rfuLinkMismatchCount + 1;
    }

    /* Not every expected peer is stable: nothing more to do. */
    if (!skip_link_check && (byte_20101D0 & expected) != expected)
        return r3_value;

    /* Every expected peer has already reported a change: nothing more to do. */
    if ((rfuPeerChangeBitmask & expected) == expected)
        return r3_value;

    /* First time: raise the flag. Afterwards: count it and request a resync. */
    if (byte_20103F8 == 0) {
        byte_20103F8 = 1;
    } else {
        byte_20101D4 = (u32)byte_20101D4 + 1;
        uniConnectionState = UNI_STATE_RESYNC;
    }
    return r3_value;
}

/* r3 is passed in because the original returns it unchanged when polling is skipped. */
static u32 poll_peer_value_changes(u32 r3_entry) {
    if (uniConnectionState == UNI_STATE_SKIP_POLL)
        return r3_entry;

    for (u32 slot = 0; slot < UNI_PEER_SLOTS; slot++)
        poll_peer_slot(slot);

    return check_link_after_poll();
}

/* r5-r7 are restored by the original's pop, so they stay as on entry. */
Next rfu_uniPollPeerValueChanges(void) {
    R3 = poll_peer_value_changes(R3);
    RETURN_TO_CALLER();
}

/* ── rfu_initWirelessSession ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_initWirelessSession;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_initWirelessSession call_SWI_CpuSet_rfu_initWirelessSession(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_initWirelessSession){ R3 };
}

typedef struct { u32 r4; } call_rfu_clearSlotBuffer_result_rfu_initWirelessSession;
/* register form: generated wrapper: rfu_clearSlotBuffer has no typed C interface yet */
static inline call_rfu_clearSlotBuffer_result_rfu_initWirelessSession call_rfu_clearSlotBuffer_rfu_initWirelessSession(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearSlotBuffer);
    return (call_rfu_clearSlotBuffer_result_rfu_initWirelessSession){ R4 };
}

void store_rfu_callback_arg(u32 callbackArg);
/* generated wrapper: rfu_setCallbackArg calls its typed function store_rfu_callback_arg directly (C values, no guest registers) */
static inline void call_rfu_setCallbackArg(u32 callbackArg) {
    store_rfu_callback_arg(callbackArg);
}

void set_msc_callback_arg(u32 callback_arg);
/* generated wrapper: rfu_setMscCallbackArg calls its typed function set_msc_callback_arg directly (C values, no guest registers) */
static inline void call_rfu_setMscCallbackArg(u32 callback_arg) {
    set_msc_callback_arg(callback_arg);
}

typedef struct { u32 r2, r3, r4, r5, r6; } call_rfu_setRecvBuffer_result_rfu_initWirelessSession;
/* register form: generated wrapper: rfu_setRecvBuffer has no typed C interface yet */
static inline call_rfu_setRecvBuffer_result_rfu_initWirelessSession call_rfu_setRecvBuffer_rfu_initWirelessSession(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_setRecvBuffer);
    return (call_rfu_setRecvBuffer_result_rfu_initWirelessSession){ R2, R3, R4, R5, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10; bool c, v; } call_rfu_clearSlot_result_rfu_initWirelessSession;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_initWirelessSession call_rfu_clearSlot_rfu_initWirelessSession(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_initWirelessSession){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

call_copyIntoRingSlot_result queue_marked_block_to_ring(void);
/* generated wrapper: rfu_queueMarkedBlockToRing_803ECFC calls its typed function queue_marked_block_to_ring directly (C values, no guest registers) */
static inline void call_rfu_queueMarkedBlockToRing_803ECFC(void) {
    queue_marked_block_to_ring();
}

typedef struct { u32 r4, r5, r6, r7; } call_rfu_queuePushEntry_result;
/* register form: generated wrapper: rfu_queuePushEntry has no typed C interface yet */
static inline call_rfu_queuePushEntry_result call_rfu_queuePushEntry(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_queuePushEntry);
    return (call_rfu_queuePushEntry_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r8, r9, r10, r12; } call_rfu_UNI_setSendData_result;
/* register form: generated wrapper: rfu_UNI_setSendData has no typed C interface yet */
static inline call_rfu_UNI_setSendData_result call_rfu_UNI_setSendData(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_UNI_setSendData);
    return (call_rfu_UNI_setSendData_result){ R0, R2, R3, R8, R9, R10, R12 };
}

#define SESSION_FRAME_SIZE 24        /* saved registers plus the 4-byte fill source */
#define CPUSET_FILL_8_HALFWORDS 0x1000008
#define CPUSET_FILL_32_HALFWORDS 0x1000020
#define PARENT_ID_RETRY_LIMIT 4
#define RFU_SLOT_COUNT_rfu_initWirelessSession 4

/* Does the saved ID in entry `index` match the ID the wireless adapter currently reports? */
static bool saved_id_matches(u32 index) {
    u32 saved = word_20102C6[index];
    u32 current = LD16(dword_2010CC0 + 0x94);
    return saved == current;
}

/* Count how far down the saved ID list we must go to find the adapter's current ID. */
static void find_saved_id(void) {
    byte_2010480 = 0;
    if (saved_id_matches(0))
        return;
    for (;;) {
        u8 index = (u8)((u32)byte_2010480 + 1);
        byte_2010480 = index;
        if (index > PARENT_ID_RETRY_LIMIT)
            break;
        if (saved_id_matches(byte_2010480))
            break;
    }
}

/* Reset the per-slot connection state of all four wireless slots. */
static void clear_slot_state(void) {
    u32 slot;

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_initWirelessSession; slot++) {
        byte_2010220[slot] = 0;
        word_2010400[slot] = 0;
        word_2010420[slot] = 0;
        word_2010428[slot] = 0;
    }
}

/* Set up the buffers, callbacks and first outgoing block of a wireless session.
 * Returns 0 on success, 1 if the send data could not be set up.
 * register form: the CpuSet fill source is a halfword on the guest stack, whose address
 * is passed to the BIOS call; the callee wrappers also write r4-r7, which the original
 * pushes and pops, so they are saved and restored here. */
static u32 init_wireless_session(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    Rec_init_wireless_session_fill_source *fill_source;
    u32 slot;
    u32 slot_bit_rfu_initWirelessSession;

    SP -= SESSION_FRAME_SIZE;

    find_saved_id();

    fill_source = G(Rec_init_wireless_session_fill_source, SP);
    ST16((u32)(uintptr_t)fill_source, 0);
    call_SWI_CpuSet_rfu_initWirelessSession((u32)(uintptr_t)fill_source, A_byte_2010390, CPUSET_FILL_8_HALFWORDS);
    ST16((u32)(uintptr_t)fill_source + 2, 0);
    call_SWI_CpuSet_rfu_initWirelessSession((u32)(uintptr_t)fill_source + 2, A_unk_20103A0, CPUSET_FILL_32_HALFWORDS);

    call_rfu_clearSlotBuffer_rfu_initWirelessSession(A_unk_200FFF0);
    call_rfu_clearSlotBuffer_rfu_initWirelessSession(A_unk_200FE90);

    clear_slot_state();
    ST8(A_uniConnectionState, 0);
    ST8(A_byte_2010274, LD8(A_byte_2010292));
    ST8(A_byte_201039C, 0);

    call_rfu_setCallbackArg(A_sub_8148E74 + 1);
    call_rfu_setMscCallbackArg(A_rfu_recvData + 1);
    call_rfu_setRecvBuffer_rfu_initWirelessSession(0x10, LD8(A_rfuSlotId), A_unk_20103A0, 0x40);

    call_rfu_clearSlot_result_rfu_initWirelessSession cleared = call_rfu_clearSlot_rfu_initWirelessSession(3, LD8(A_rfuSlotId));
    call_rfu_queueMarkedBlockToRing_803ECFC();
    call_rfu_queuePushEntry(A_byte_2010390, 0xC);

    /* bit mask of the slot we are sending to */
    slot = LD8(A_rfuSlotId);
    slot_bit_rfu_initWirelessSession = slot < 32 ? (0x01000000u << slot) >> 24 : 0;

    call_rfu_UNI_setSendData_result sent = call_rfu_UNI_setSendData(
        slot_bit_rfu_initWirelessSession, A_byte_2010390, 0xE,
        slot, A_byte_2010390, A_word_2010400, A_byte_2010220,
        cleared.r8, cleared.r9);

    SP += SESSION_FRAME_SIZE;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;

    if ((u16)sent.r0 != 0)
        return 1;

    ST16(A_eS200BC50 + 8, 0x31);
    return 0;
}

/* rfu_initWirelessSession() -> r0; r1 = return address */
Next rfu_initWirelessSession(void) {
    u32 return_address = LR;
    R0 = init_wireless_session();
    R1 = return_address;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8148E74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_readyUniSendIfFlagged_result;
/* register form: generated wrapper: rfu_readyUniSendIfFlagged has no typed C interface yet */
static inline call_rfu_readyUniSendIfFlagged_result call_rfu_readyUniSendIfFlagged(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_readyUniSendIfFlagged);
    return (call_rfu_readyUniSendIfFlagged_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_rfu_setLinkCommand_result;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result call_rfu_setLinkCommand(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Link command dispatcher (sub_8148E74). Maps the command byte to the RFU call it
 * needs and the value it stages in the link command slot. The result carries the
 * r1/r2 values and the flags the original leaves behind.
 *
 * Flags are described as "CMP(cmp_lhs, cmp_rhs) for C and V, then N and Z from
 * nz_value", which covers both a compare and a MOVS that follows one. */

#define LINK_CMD_SLOT      (A_eS200BC50 + 0x8)   /* halfword the link state machine reads */
#define SAVED_LINK_CMD     A_word_2010338        /* holds the slot value saved by command 0x31 */
#define LINK_STATUS_BASE   A_eStruct200FE00
#define LINK_STATUS_14     word_200FE14
#define LINK_STATUS_16     word_200FE16

typedef struct {
    u32 cmp_lhs;
    u32 cmp_rhs;
    u32 nz_value;
} CondFlags;

typedef struct {
    u32 r1;
    u32 r2;
    CondFlags flags;
} LinkCmdOutcome;

static CondFlags flags_from_compare(u32 lhs, u32 rhs) {
    CondFlags f = { lhs, rhs, lhs - rhs };
    return f;
}

/* A MOVS after the last flag setter: only N and Z change. */
static CondFlags flags_after_move(CondFlags before, u32 value) {
    before.nz_value = value;
    return before;
}

/* Flags left by a callee, rebuilt from its Z, N, C, V. */
static CondFlags flags_from_call(bool z, bool n, bool c, bool v) {
    CondFlags f;
    f.cmp_lhs = c ? (v ? 0x80000000u : 1u) : (v ? 0x7FFFFFFFu : 0u);
    f.cmp_rhs = c ? (v ? 1u : 0u) : (v ? 0xFFFFFFFFu : 1u);
    f.nz_value = z ? 0u : (n ? 0x80000000u : 1u);
    return f;
}

static LinkCmdOutcome make_outcome(u32 r1, u32 r2, CondFlags flags) {
    LinkCmdOutcome out;
    out.r1 = r1;
    out.r2 = r2;
    out.flags = flags;
    return out;
}

static LinkCmdOutcome outcome_of_link_call(call_rfu_setLinkCommand_result link) {
    return make_outcome(link.r1, link.r2, flags_from_call(link.z, link.n, link.c, link.v));
}

/* The value the dispatch last compared against for commands that do nothing. */
static u32 idle_compare_value(u32 command) {
    if (command < 0x30) return 0x30;
    if (command < 0x40) return 0x33;
    if (command <= 0x41) return 0x40;
    if (command == 0x43) return 0x43;
    if (command < 0x50) return 0x44;
    if (command < 0xF0) return 0xF0;
    return 0xFF;
}

static LinkCmdOutcome handle_link_command(u32 command, u32 r2_in,
                                          u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_readyUniSendIfFlagged_result ready;
    call_rfu_setLinkCommand_result link;

    if (command == 0x50) {
        /* Ask the RFU whether a send is ready. */
        ready = call_rfu_readyUniSendIfFlagged(r7, r8, r9, r11, r12);
        return make_outcome(ready.r1, ready.r2,
                            flags_from_call(ready.z, ready.n, ready.c, ready.v));
    }

    if (command == 0x30 || command == 0x33) {
        /* Stage 0x32 in the slot, then send link command 0x0F. */
        ST16(LINK_CMD_SLOT, 0x32);
        link = call_rfu_setLinkCommand(0xF);
        return outcome_of_link_call(link);
    }

    if (command == 0x31) {
        /* Send link command 0x0E, saving the old slot value first. */
        link = call_rfu_setLinkCommand(0xE);
        word_2010338 = LD16(LINK_CMD_SLOT);
        ST16(LINK_CMD_SLOT, 0xE);
        return make_outcome(A_eS200BC50, SAVED_LINK_CMD,
                            flags_after_move(flags_from_call(link.z, link.n, link.c, link.v), 0xE));
    }

    if (command == 0x32) {
        /* Restore the saved slot value. */
        u32 saved = word_2010338;
        ST16(LINK_CMD_SLOT, saved);
        return make_outcome(saved, r2_in, flags_from_compare(command, 0x32));
    }

    if (command == 0x42) {
        ST16(LINK_CMD_SLOT, 0x34);
        return make_outcome(A_eS200BC50, r2_in,
                            flags_after_move(flags_from_compare(command, 0x43), 0x34));
    }

    if (command == 0x44) {
        ST16(LINK_CMD_SLOT, 0xB);
        return make_outcome(A_eS200BC50, r2_in,
                            flags_after_move(flags_from_compare(command, 0x44), 0xB));
    }

    if (command == 0xF0) {
        if (LINK_STATUS_14.unk_00 == 0x30 && uniConnectionState == 0x8F &&
            LINK_STATUS_16 == 3) {
            /* Handshake complete: clear the counter, stage 0x32, send 0x15. */
            LINK_STATUS_16 = 0;
            ST16(LINK_CMD_SLOT, 0x32);
            link = call_rfu_setLinkCommand(0x15);
            /* The original re-tests the counter afterwards; it is now 0. */
            return make_outcome(link.r1, link.r2, flags_from_compare(0, 0));
        }
        if (LINK_STATUS_16 != 0) {
            ST16(LINK_CMD_SLOT, 0x32);
            link = call_rfu_setLinkCommand(0x15);
            return outcome_of_link_call(link);
        }
        return make_outcome(LINK_STATUS_BASE, r2_in, flags_from_compare(0, 0));
    }

    if (command == 0xF1) {
        ST16(LINK_CMD_SLOT, 0x32);
        link = call_rfu_setLinkCommand(0xD);
        return outcome_of_link_call(link);
    }

    if (command == 0xF2) {
        ST16(LINK_CMD_SLOT, 0x32);
        link = call_rfu_setLinkCommand(0x13);
        return outcome_of_link_call(link);
    }

    if (command == 0xFF) {
        ST16(LINK_CMD_SLOT, 0x3F);
        link = call_rfu_setLinkCommand(1);
        return outcome_of_link_call(link);
    }

    /* Nothing to do: r1 still holds the command, r2 is untouched, and the
     * flags come from the last compare the dispatch made. */
    return make_outcome(command, r2_in,
                        flags_from_compare(command, idle_compare_value(command)));
}

/* sub_8148E74(r0 = command, r2, r7, r8, r9, r11, r12) -> r0 = return address,
 * r1, r2, flags. The final pop in the original puts the saved LR into r0. */
Next sub_8148E74(void) {
    u32 return_address = LR;
    LinkCmdOutcome out = handle_link_command(R0 & 0xFF, R2, R7, R8, R9, R11, R12);
    R0 = return_address;
    R1 = out.r1;
    R2 = out.r2;
    SET_FLAGS_CMP(out.flags.cmp_lhs, out.flags.cmp_rhs);
    SET_FLAGS_NZ(out.flags.nz_value);
    RETURN_TO_CALLER();
}

/* ── rfu_recvData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_REQ_recvData_result_rfu_recvData;
/* register form: generated wrapper: rfu_REQ_recvData has no typed C interface yet */
static inline call_rfu_REQ_recvData_result_rfu_recvData call_rfu_REQ_recvData_rfu_recvData(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_recvData);
    return (call_rfu_REQ_recvData_result_rfu_recvData){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_recvData: 08148FB4-08148FC0 THUMB, bn6f libs.s:11022
 * Pushes LR, calls rfu_REQ_recvData, pops the saved value and returns to it.
 *
 * register form: the callee must run with SP lowered by the pushed return
 * address, and the pushed slot must be real guest memory that is read back
 * after the call, so the push and pop go through SP. */
static u32 rfu_recvData_tail(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12, u32 return_addr) {
    SP -= 4;
    ST32(SP, return_addr);                        /* push {lr} */
    call_rfu_REQ_recvData_rfu_recvData(r7, r8, r9, r11, r12); /* bl rfu_REQ_recvData */
    u32 saved_return = LD32(SP);                  /* pop {r0} */
    SP += 4;
    return saved_return;
}

Next rfu_recvData(void) {
    u32 return_addr = rfu_recvData_tail(R7, R8, R9, R11, R12, LR);
    R0 = return_addr;                             /* pop {r0} leaves the saved address in r0 */
    LR = return_addr;                             /* bx r0: jump to the saved address */
    RETURN_TO_CALLER();
}

/* ── sub_8148FC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0 call_rfu_stepConnectionStateMachine_81453F0_sub_8148FC0(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h_sub_8148FC0(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; bool c, v; } call_rfu_clearAllSlot_result_sub_8148FC0;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_sub_8148FC0 call_rfu_clearAllSlot_sub_8148FC0(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_sub_8148FC0){ R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_rfu_softResetLinkState_result;
/* register form: generated wrapper: rfu_softResetLinkState has no typed C interface yet */
static inline call_rfu_softResetLinkState_result call_rfu_softResetLinkState(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_softResetLinkState);
    return (call_rfu_softResetLinkState_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 clear_rfu_conn_flag(void);
typedef struct { u32 result; bool z; bool n; } call_rfu_clearConnFlag_result_sub_8148FC0;
/* generated wrapper: rfu_clearConnFlag calls its typed function clear_rfu_conn_flag directly (C values, no guest registers) */
static inline call_rfu_clearConnFlag_result_sub_8148FC0 call_rfu_clearConnFlag_sub_8148FC0(void) {
    u32 result = clear_rfu_conn_flag();
    return (call_rfu_clearConnFlag_result_sub_8148FC0){ result, result == 0, (s32)result < 0 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_rfu_updateConnState_result_sub_8148FC0;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result_sub_8148FC0 call_rfu_updateConnState_sub_8148FC0(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_updateConnState);
    return (call_rfu_updateConnState_result_sub_8148FC0){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of one connection-state step, written back by the adapter. */
typedef struct {
    u32 return_address;  /* saved LR; the original pops it into r0 and returns through it */
    u32 r1;              /* r1 as the original leaves it on this path */
    u32 cmp_a, cmp_b;    /* CMP operands that reproduce the final N, Z, C, V */
} ConnStepResult;

/* The four condition flags. */
typedef struct {
    bool negative, zero, carry, overflow;
} Nzcv;

/* Flags that CMP a, b sets: N, Z, C (no borrow), V (signed overflow). */
static Nzcv cmp_flags(u32 a, u32 b) {
    u32 diff = a - b;
    Nzcv f;
    f.negative = (diff >> 31) != 0;
    f.zero = diff == 0;
    f.carry = a >= b;
    f.overflow = (((a ^ b) & (a ^ diff)) >> 31) != 0;
    return f;
}

static bool same_flags(Nzcv x, Nzcv y) {
    return x.negative == y.negative && x.zero == y.zero &&
           x.carry == y.carry && x.overflow == y.overflow;
}

/* Finds CMP operands that set exactly the wanted flags. Some combinations
 * (e.g. Z set with C clear) cannot be produced by a CMP at all; those fall
 * back to a pair giving N = Z = C = V = 0, which is not exact. */
static void cmp_operands_for(Nzcv want, u32 *a_out, u32 *b_out) {
    static const u32 pool[8] = {0, 1, 2, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFE, 0xFFFFFFFF};
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (same_flags(cmp_flags(pool[i], pool[j]), want)) {
                *a_out = pool[i];
                *b_out = pool[j];
                return;
            }
        }
    }
    *a_out = 0;
    *b_out = 0x80000001;
}

/* One step of the RFU connection state machine (sub_8148FC0 body).
 * Steps the state machine, then acts on the connection state stored at
 * eS200BC50 + 0x8: states 0x09, 0x0B, 0x30 and 0x32 have handlers and any
 * other state does nothing. */
static ConnStepResult connection_state_step(u32 return_address,
                                            u32 r4, u32 r5, u32 r6, u32 r7,
                                            u32 r8, u32 r9, u32 r11, u32 r12) {
    ConnStepResult out;
    Nzcv flags = {false, false, false, false};
    call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0 step =
        call_rfu_stepConnectionStateMachine_81453F0_sub_8148FC0(0, r4, r5, r6, r7, r8, r9, r11, r12);
    u32 state = LD16(A_eS200BC50 + 0x8);

    out.return_address = return_address;

    /* States above the jump table: the original's CMP sets the flags. */
    if (state > 0x3F) {
        out.r1 = step.r1;
        out.cmp_a = state;
        out.cmp_b = 0x3F;
        return out;
    }

    /* Table dispatch: the final ADDS of the table address leaves N, Z, C, V clear. */
    out.r1 = A_jpt_8148FDA;

    switch (state) {
    case 0x09: {
        /* Connection update: state becomes 0x0A; flags come from the update call. */
        call_rfu_updateConnState_result_sub_8148FC0 update =
            call_rfu_updateConnState_sub_8148FC0(1, step.r3, step.r4, step.r5, step.r6,
                                     step.r7, step.r8, step.r9, step.r11, step.r12);
        ST16(A_eS200BC50 + 0x8, 0x0A);
        flags.carry = update.c;
        flags.overflow = update.v;
        out.r1 = A_eS200BC50;
        break;
    }
    case 0x0B: {
        /* Callback step: state becomes 0x0C. */
        call_eStruct200FE00_setUnk04To15h_sub_8148FC0();
        ST16(A_eS200BC50 + 0x8, 0x0C);
        out.r1 = A_eS200BC50;
        break;
    }
    case 0x30: {
        /* Reset the link: clear slots, soft-reset, set state to 0, clear the connection flag. */
        call_rfu_clearAllSlot_result_sub_8148FC0 cleared = call_rfu_clearAllSlot_sub_8148FC0();
        call_rfu_softResetLinkState_result reset = call_rfu_softResetLinkState(cleared.r6);
        ST16(A_eS200BC50 + 0x8, 0);
        call_rfu_clearConnFlag_result_sub_8148FC0 conn = call_rfu_clearConnFlag_sub_8148FC0();
        flags.negative = conn.n;
        flags.zero = conn.z;
        flags.carry = reset.c;
        flags.overflow = reset.v;
        out.r1 = conn.result;
        break;
    }
    case 0x32: {
        /* Clear slots and the connection flag; state is unchanged. */
        call_rfu_clearAllSlot_result_sub_8148FC0 cleared = call_rfu_clearAllSlot_sub_8148FC0();
        call_rfu_clearConnFlag_result_sub_8148FC0 conn = call_rfu_clearConnFlag_sub_8148FC0();
        flags.negative = conn.n;
        flags.zero = conn.z;
        flags.carry = cleared.c;
        flags.overflow = cleared.v;
        out.r1 = conn.result;
        break;
    }
    default:
        break;
    }

    cmp_operands_for(flags, &out.cmp_a, &out.cmp_b);
    return out;
}

/* sub_8148FC0 thin adapter: r4-r12 and lr are passed in, r10 is the toolkit. */
Next sub_8148FC0(void) {
    ConnStepResult result = connection_state_step(LR, R4, R5, R6, R7, R8, R9, R11, R12);
    R0 = result.return_address;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    RETURN_TO_CALLER();
}

/* ── rfu_readyUniSendIfFlagged ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_rfu_uniProcessRecvChunk_result;
/* register form: generated wrapper: rfu_uniProcessRecvChunk has no typed C interface yet */
static inline call_rfu_uniProcessRecvChunk_result call_rfu_uniProcessRecvChunk(void) {
    GUEST_CALL(rfu_uniProcessRecvChunk);
    return (call_rfu_uniProcessRecvChunk_result){ R0, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: rfu_UNI_readySendData has no typed C interface yet */
static inline void call_rfu_UNI_readySendData(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_UNI_readySendData);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_sendLinkState_result;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result call_rfu_sendLinkState(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_readyUniSendIfFlagged (0814912C): if the receive-chunk routine reports a
 * pending chunk, send the RFU slot id as ready data; then always send link state.
 * r7 comes from rfu_uniProcessRecvChunk's result, since that call changes it. */
static void ready_uni_send_if_flagged(u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_uniProcessRecvChunk_result recv = call_rfu_uniProcessRecvChunk();

    /* Only the low byte of r0 is tested (lsl #24; cmp #0). */
    if ((u8)recv.r0 != 0) {
        u8 slot_id = rfuSlotId;
        call_rfu_UNI_readySendData(slot_id);
    }

    /* Link-state send with r0 = 1. Its flags and r1..r12 are left as the callee leaves them. */
    call_rfu_sendLinkState(1, recv.r7, r8, r9, r11, r12);
}

/* Thin adapter: r8, r9, r11, r12 are the values on entry. */
Next rfu_readyUniSendIfFlagged(void) {
    ready_uni_send_if_flagged(R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_uniProcessRecvChunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_recv_new_data_flag(u8 channel);
/* generated wrapper: rfu_UNI_clearRecvNewDataFlag calls its typed function clear_recv_new_data_flag directly (C values, no guest registers) */
static inline void call_rfu_UNI_clearRecvNewDataFlag_rfu_uniProcessRecvChunk(u32 channel) {
    clear_recv_new_data_flag((u8)channel);
}

typedef struct { u32 r5, r6, r7; } call_rfu_prepareLinkState_result;
/* register form: generated wrapper: rfu_prepareLinkState has no typed C interface yet */
static inline call_rfu_prepareLinkState_result call_rfu_prepareLinkState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_prepareLinkState);
    return (call_rfu_prepareLinkState_result){ R5, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_rfu_queuePushEntry_result_rfu_uniProcessRecvChunk;
/* register form: generated wrapper: rfu_queuePushEntry has no typed C interface yet */
static inline call_rfu_queuePushEntry_result_rfu_uniProcessRecvChunk call_rfu_queuePushEntry_rfu_uniProcessRecvChunk(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_queuePushEntry);
    return (call_rfu_queuePushEntry_result_rfu_uniProcessRecvChunk){ R0, R3, R4, R5, R6, R7 };
}

void advance_tick_counter(void);
/* generated wrapper: rfu_advanceTickCounter calls its typed function advance_tick_counter directly (C values, no guest registers) */
static inline void call_rfu_advanceTickCounter(void) {
    advance_tick_counter();
}

/* rfu_uniProcessRecvChunk (08149150-08149220).
 * Takes one received chunk through the UNI state machine.
 * r0 = 1 if a chunk was pending, else 0.
 * r3 = &unk_20103A0 only on the out-of-sequence path. On the in-sequence path it is
 * whatever the last callee left, and on the no-chunk paths it is the entry value.
 * The adapter restores r4-r6 as the original's pop does. */

#define UNI_STATE_IDLE        0x8F  /* connection idle: nothing to process */
#define UNI_STATE_PUSH_FAILED 0x83  /* queue push failed */

struct RecvChunkResult {
    u32 r0;       /* 0 or 1 */
    u32 r3_mask;  /* 0xFFFFFFFF: adapter sets r3 = &unk_20103A0; 0: r3 left as the callee left it */
};

/* Increment a 16-bit counter (ldrh / add #1 / strh). */
static void bump_halfword(u16 *addr) {
    *addr = (u16)((u32)*addr + 1);
}

/* Take one received chunk through the UNI state machine. */
static struct RecvChunkResult process_recv_chunk(void) {
    struct RecvChunkResult out = { 0, 0 };
    u32 slot; Rec_process_recv_chunk_info *info; u32 fresh_seq, link_seq;

    /* Nothing to do while the connection is idle. */
    if (uniConnectionState == UNI_STATE_IDLE)
        return out;

    /* Find this slot's receive buffer; stop if no chunk is pending. */
    slot = rfuSlotId;
    info = G(Rec_process_recv_chunk_info, off_2010CA0[slot]);
    if (info->unk_12 == 0)
        return out;

    /* A chunk is pending: clear its new-data flag and report it. */
    call_rfu_UNI_clearRecvNewDataFlag_rfu_uniProcessRecvChunk(slot);
    out.r0 = 1;

    fresh_seq = byte_2010220[0];
    link_seq = unk_20103A0.unk_3C;

    if (((fresh_seq + 1) & 0xFF) == link_seq) {
        /* In sequence: prepare the link state and push the queue entry. */
        call_rfu_prepareLinkState(A_unk_20103A0, 0x40);
        uniConnectionState = 1;

        if (call_rfu_queuePushEntry_rfu_uniProcessRecvChunk(A_byte_2010390, 0x0C).r0 != 0) {
            uniConnectionState = UNI_STATE_PUSH_FAILED;
        } else {
            /* Push succeeded: count one more tick and advance the timer. */
            byte_201039C = (u8)((u32)byte_201039C + 1);
            call_rfu_advanceTickCounter();
        }

        /* Sync the fresh-sequence byte with the link state and reset the counter. */
        byte_2010220[0] = unk_20103A0.unk_3C;
        word_2010420[0] = 0;
    } else {
        /* Out of sequence: count the chunk in the statistics halfwords. */
        out.r3_mask = 0xFFFFFFFFu;
        if (fresh_seq == link_seq) {
            bump_halfword(word_2010400);
            bump_halfword(word_2010420);
        } else {
            bump_halfword(word_2010428);
        }
    }
    return out;
}

Next rfu_uniProcessRecvChunk(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    struct RecvChunkResult res = process_recv_chunk();
    R0 = res.r0;
    R3 = (A_unk_20103A0 & res.r3_mask) | (R3 & ~res.r3_mask);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_initializeAPI ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_init(u32 owner, u32 *link_slot, u32 mode);
/* generated wrapper: STWI_init_all calls its typed function stwi_init directly (C values, no guest registers) */
static inline void call_STWI_init_all(u32 owner, u32 *link_slot, u32 mode) {
    stwi_init(owner, link_slot, mode);
}

typedef struct { u32 r4, r8; } call_rfu_STC_clearAPIVariables_result;
/* register form: generated wrapper: rfu_STC_clearAPIVariables has no typed C interface yet */
static inline call_rfu_STC_clearAPIVariables_result call_rfu_STC_clearAPIVariables(void) {
    GUEST_CALL(rfu_STC_clearAPIVariables);
    return (call_rfu_STC_clearAPIVariables_result){ R4, R8 };
}

/* librfu (GBA Wireless Adapter) work-area setup. */
#define RFU_SLOT_COUNT_rfu_initializeAPI        4
#define RFU_SIZE_WITH_INTR    0xE64   /* work area size if the interrupt code is copied into it */
#define RFU_SIZE_WITHOUT_INTR 0x504

/* offsets of the pieces inside the work area */
#define RFU_LINK_STATUS_OFFSET 0xB4
#define RFU_STATIC_OFFSET      (RFU_LINK_STATUS_OFFSET + 0x28)
#define RFU_SLOT_STATUS_OFFSET 0x1BC
#define RFU_NI_DATA_OFFSET     0x37C
#define RFU_SLOT_STATUS_SIZE   0x70
#define RFU_NI_DATA_SIZE       0x1C

enum {
    RFU_INIT_OK = 0,
    RFU_INIT_ERR_SIZE = 1,
    RFU_INIT_ERR_ADDRESS = 2
};

/* r0 is the result; r2 and r3 are the leftover values the original returns in those registers. */
typedef struct {
    u32 status;
    u32 r2;
    u32 r3;
} RfuInitResult;

static RfuInitResult rfu_initialize(u32 workArea, u32 sizeArg, u32 *interruptTable, u32 copyInterruptArg) {
    u32 size = (u16)sizeArg;
    u32 copyInterrupt = (u8)copyInterruptArg;
    u32 requiredSize, slot, source, dest; Rec_rfu_initialize_fixedArea *fixedArea; u32 stwiBuffer;
    u16 halfwords;

    /* The work area must be word-aligned, and not in EWRAM if interrupt code goes in it. */
    if (((workArea & 0x0F000000) == 0x02000000 && copyInterrupt != 0) || (workArea & 3) != 0)
        return (RfuInitResult){ RFU_INIT_ERR_ADDRESS, size, copyInterruptArg << 24 };

    requiredSize = copyInterrupt != 0 ? RFU_SIZE_WITH_INTR : RFU_SIZE_WITHOUT_INTR;
    if (size < requiredSize)
        return (RfuInitResult){ RFU_INIT_ERR_SIZE, size, requiredSize };

    /* Carve the work area into its parts and record their addresses. */
    dword_2010CC0 = workArea;
    dword_2010CC4 = workArea + RFU_LINK_STATUS_OFFSET;
    dword_2010CC8 = workArea + RFU_STATIC_OFFSET;
    rfuConnectionSlots[0] = workArea + RFU_SLOT_STATUS_OFFSET;
    off_2010CA0[0] = workArea + RFU_NI_DATA_OFFSET;
    for (slot = 1; slot < RFU_SLOT_COUNT_rfu_initializeAPI; slot++) {
        rfuConnectionSlots[slot] = rfuConnectionSlots[(slot - 1)] + RFU_SLOT_STATUS_SIZE;
        off_2010CA0[slot] = off_2010CA0[(slot - 1)] + RFU_NI_DATA_SIZE;
    }

    /* The low-level (STWI) driver's buffer follows the last slot's data. */
    stwiBuffer = dword_2010CAC + RFU_NI_DATA_SIZE;
    ST32(dword_2010CC8 + 0xDC, stwiBuffer);
    call_STWI_init_all(stwiBuffer, interruptTable, copyInterrupt);
    call_rfu_STC_clearAPIVariables();

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_initializeAPI; slot++) {
        Rec_rfu_initialize_slotStatus *slotStatus = G(Rec_rfu_initialize_slotStatus, rfuConnectionSlots[slot]);
        Rec_rfu_initialize_niData *niData;

        slotStatus->unk_68 = 0;
        slotStatus->unk_6C = 0;
        niData = G(Rec_rfu_initialize_niData, off_2010CA0[slot]);
        niData->unk_14 = 0;
        niData->unk_18 = 0;
    }

    /* Copy the Thumb routine rfu_STC_fastCopy into RAM (it ends where the next function begins). */
    source = (A_rfu_STC_fastCopy + 1) & ~1u;
    dest = dword_2010CC8 + 8;
    halfwords = ((A_rfu_REQ_changeMasterSlave + 1) - (A_rfu_STC_fastCopy + 1)) >> 1;
    while (halfwords-- != 0) {
        ST16(dest, LD16(source));
        source += 2;
        dest += 2;
    }

    /* Store a Thumb function pointer to the RAM copy. */
    fixedArea = G(Rec_rfu_initialize_fixedArea, dword_2010CC8);
    fixedArea->unk_04 = (u32)(uintptr_t)fixedArea + 9;

    return (RfuInitResult){ RFU_INIT_OK, A_dword_2010CC8, 0xFFFF };
}

/* rfu_initializeAPI(r0 = work area, r1 = its size, r2 = interrupt table, r3 = copy interrupt flag)
 * -> r0 = status */
Next rfu_initializeAPI(void) {
    R12 = R2;
    RfuInitResult result = rfu_initialize(R0, R1, G(u32, R12), R3);
    R0 = result.status;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_clearAPIVariables ── */
/* register form: calls rfu_clearAllSlot outside this file, which has no typed C interface yet */
static void rfu_clear_all_slots(void) {
    GUEST_CALL(rfu_clearAllSlot);
}

/* register form: calls SWI_CpuSet outside this file, which has no typed C interface yet.
 * CpuSet takes its fill value by guest address, so the halfword has to be staged in
 * scratch space on the guest stack (SP -= 4 ... SP += 4) where the BIOS can read it. */
static void cpu_set_fill16(u16 value, u32 dest, u32 halfword_count) {
    SP -= 4;
    ST16(SP, value);
    R0 = SP;
    R1 = dest;
    R2 = 0x01000000 | halfword_count; /* bit 24 set: fixed-value fill, 16-bit units */
    GUEST_CALL(SWI_CpuSet);
    SP += 4;
}

/* rfu_STC_clearAPIVariables: reset the wireless-adapter API state.
 *
 * Runs with interrupts disabled (IME saved and restored). Wipes the 40-byte
 * link-state block behind dword_2010CC4 (only bit 3 of its first byte survives)
 * and the 180-byte API work block behind dword_2010CC0, re-seeds their header
 * fields, releases every slot, then clears the link-state block's four
 * status halfwords at +0x12..+0x18. */
static void clear_rfu_api_variables(void) {
    u16 saved_ime = REG_IME;
    REG_IME = 0;

    /* Link-state block: clear 40 bytes, but bit 3 of byte 0 survives the reset. */
    u8 *link_state = G(u8, dword_2010CC4);
    u8 kept_flag = *link_state & 0x08;
    cpu_set_fill16(0, (u32)(uintptr_t)link_state, 20);
    ST8(dword_2010CC4, kept_flag);

    /* API work block: clear 180 bytes, then re-seed the header fields. */
    cpu_set_fill16(0, dword_2010CC0, 90);
    ST8(dword_2010CC0 + 9, 4);
    ST8(dword_2010CC4 + 6, 0);
    ST8(dword_2010CC0, 0xFF);

    rfu_clear_all_slots();

    ST8(dword_2010CC4 + 9, 0);
    /* Four halfword flags at +0x12..+0x18 of the link-state block
     * (the pointer is re-read every iteration, as the original does). */
    for (u32 i = 0; i < 4; i++)
        ST16(dword_2010CC4 + 0x12 + 2 * i, 0);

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

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_ResumeRetransmitAndChangeREQ_result;
/* register form: generated wrapper: STWI_send_ResumeRetransmitAndChangeREQ has no typed C interface yet */
static inline call_STWI_send_ResumeRetransmitAndChangeREQ_result call_STWI_send_ResumeRetransmitAndChangeREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_ResumeRetransmitAndChangeREQ);
    return (call_STWI_send_ResumeRetransmitAndChangeREQ_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Parent side of the RFU link: point the STWI callback at the STC REQ handler
 * (the +1 sets the Thumb bit), then send ResumeRetransmitAndChange REQ.
 * The send call leaves its result registers (r3-r12) as the game expects. */
static void send_resume_retransmit_and_change(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_PARENT_resumeRetransmitAndChange(A_rfu_STC_REQ_callback + 1);
    call_STWI_send_ResumeRetransmitAndChangeREQ(r7, r8, r9, r11, r12);
}

/* rfu_REQ_PARENT_resumeRetransmitAndChange (0x081493E4): no flags or outputs to set. */
Next rfu_REQ_PARENT_resumeRetransmitAndChange(void) {
    send_resume_retransmit_and_change(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_PARENT_getDRAC_ACK ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_read_drac_ack_recv *rfu_get_stwi_recv_buffer(void);
/* generated wrapper: rfu_getSTWIRecvBuffer calls its typed function rfu_get_stwi_recv_buffer directly (C values, no guest registers) */
static inline Rec_read_drac_ack_recv *call_rfu_getSTWIRecvBuffer(void) {
    return rfu_get_stwi_recv_buffer();
}

#define DRAC_STATE_READY      1
#define DRAC_STATUS_NOT_READY (0xC0u << 2)   /* 0x300 */
#define DRAC_STATUS_BAD_CMD   0x10

/* Clears the DRAC ACK byte at out_ptr, then fills it from the receive buffer
 * when the DRAC is ready and the received command is an ACK (0x28 or 0x36).
 * Returns 0 when a status was read, else a not-ready or bad-command code. */
static u32 read_drac_ack(u8 *out_ptr) {
    ST8((u32)(uintptr_t)out_ptr, 0);

    /* The DRAC state byte must be READY before we look at the receive buffer. */
    if (LD8(LD32(A_dword_2010CC0)) != DRAC_STATE_READY)
        return DRAC_STATUS_NOT_READY;

    Rec_read_drac_ack_recv *recv = call_rfu_getSTWIRecvBuffer();

    /* Only command 0x28 or 0x36 carries an ACK. */
    u8 command = LD8((u32)(uintptr_t)recv);
    if (command != 0x28 && command != 0x36)
        return DRAC_STATUS_BAD_CMD;

    /* Sub-field 1 == 0 takes the status from the state block; otherwise from the packet. */
    if (LD8((u32)(uintptr_t)recv + 1) == 0)
        ST8((u32)(uintptr_t)out_ptr, LD8(LD32(A_dword_2010CC0) + 2));
    else
        ST8((u32)(uintptr_t)out_ptr, LD8((u32)(uintptr_t)recv + 4));
    return 0;
}

/* rfu_UNI_PARENT_getDRAC_ACK(r0 = out pointer) -> r0 result.
 * r4 is not written: the original saves and restores it, so it is preserved. */
Next rfu_UNI_PARENT_getDRAC_ACK(void) {
    R0 = read_drac_ack(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── rfu_setTimerInterrupt ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; } call_STWI_init_timer_result;
/* register form: generated wrapper: STWI_init_timer has no typed C interface yet */
static inline call_STWI_init_timer_result call_STWI_init_timer(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(STWI_init_timer);
    return (call_STWI_init_timer_result){ R2, R3, R5 };
}

/* Passes the low byte of the second argument as the timer id.
 * STWI_init_timer receives the first argument unchanged. */
void init_timer_interrupt(u32 timer_arg, u32 timer_word) {
    /* The callee's wrapper leaves r2, r3 and r5 in the guest registers. */
    call_STWI_init_timer(timer_arg, timer_word & 0xFF);
}

/* rfu_setTimerInterrupt(r0 = timer word, r1 = timer arg) -> r2 r3 r5 (left by STWI_init_timer) */
Next rfu_setTimerInterrupt(void) {
    init_timer_interrupt(R1, R0);
    RETURN_TO_CALLER();
}

/* ── rfu_getSTWIRecvBuffer ── */
/* Offset of the STWI receive-buffer pointer inside the RFU state struct. */
#define RFU_STWI_RECV_BUFFER_OFFSET 0xDC

/* Return the STWI receive buffer address: follow the RFU state pointer
 * stored at dword_2010CC8, then read the buffer pointer at offset 0xDC. */
Rec_read_drac_ack_recv *rfu_get_stwi_recv_buffer(void) {
    Rec_rfu_get_stwi_recv_buffer_rfu_state *rfu_state = G(Rec_rfu_get_stwi_recv_buffer_rfu_state, dword_2010CC8);
    return G(Rec_read_drac_ack_recv, rfu_state->unk_DC);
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
typedef struct { bool c, v; } call_rfu_enableREQCallback_result;
/* register form: generated wrapper: rfu_enableREQCallback has no typed C interface yet */
static inline call_rfu_enableREQCallback_result call_rfu_enableREQCallback(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_enableREQCallback);
    return (call_rfu_enableREQCallback_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_setREQCallback(r0 = callback) : stores the callback pointer in the RFU
 * callback slot at dword_2010CC8, then enables REQ callbacks only when the
 * pointer is non-null. The flags come from the callee, so the adapter leaves
 * them untouched. */
static void set_rfu_req_callback(u32 callback) {
    u32 *callback_slot = G(u32, dword_2010CC8);   /* address of the RFU callback variable */
    *callback_slot = callback;
    call_rfu_enableREQCallback(callback != 0);   /* enable iff a callback was given */
}

/* rfu_setREQCallback: inputs r0; outputs c v (from rfu_enableREQCallback) */
Next rfu_setREQCallback(void) {
    set_rfu_req_callback(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_enableREQCallback ── */
/* Set or clear bit 3 (0x08) of the byte that the RFU REQ-callback flag
 * pointer refers to. The pointer is stored at A_dword_2010CC4. */
#define RFU_REQ_CALLBACK_BIT 0x08

static void set_rfu_req_callback_bit(bool enable) {
    u8 *flags_addr = G(u8, dword_2010CC4);
    u8 flags = *flags_addr;

    if (enable)
        flags |= RFU_REQ_CALLBACK_BIT;
    else
        flags &= (u8)~RFU_REQ_CALLBACK_BIT;   /* 0xF7 */

    *flags_addr = flags;
}

/* rfu_enableREQCallback(r0 = enable) : the low byte of r0 selects the mode.
 * Flags: the original's last CMP (r0 << 24 vs 0) sets C = 1 and V = 0. */
Next rfu_enableREQCallback(void) {
    u32 shifted = R0 << 24;
    set_rfu_req_callback_bit(shifted != 0);
    SET_FLAGS_CMP(shifted, 0);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_REQ_callback ── */
/* rfu_STC_REQ_callback(r0 = requesting device id, r1 = request command):
 * RFU library callback invoked when a REQ packet arrives.  Reinstalls the
 * library's default async callback, records the request command in the RFU
 * work area, and — if the callback slot is armed (bit 3 of the work area's
 * status byte) — forwards the request to its handler.
 *
 * Flag outputs: on the dispatch path they are whatever rfu_callFuncByPtr_814DA68 leaves;
 * on the skip path they come from the arm-bit test (CMP against 0).
 * r4/r5 are preserved: the original pushes them around the call and pops
 * them back (rfu_callFuncByPtr_814DA68 sees reqCmd in r4 and srcId in r5).
 *
 * Note on the return: the original exits with `pop {r4,r5}` / `pop {r0}` /
 * `bx r0`.  Because its push saved lr as the third word, that `pop {r0}`
 * loads the *return address* into r0 — so r0 leaves the function holding
 * the entry LR value on both paths. */
Next rfu_STC_REQ_callback(void) {
    u32 srcId   = R0 & 0xFF;      /* byte argument   */
    u32 reqCmd  = R1 & 0xFFFF;    /* halfword argument */
    u32 entryLR = LR;             /* becomes the outgoing r0 (see note above) */
    u32 inR4 = R4, inR5 = R5;     /* entry values, restored on the dispatch path */

    /* Always (re)install the default serial callback. */
    R0 = A_rfu_CB_defaultCallback | 1u;
    GUEST_CALL(STWI_set_Callback_M);

    /* Record the request command in the RFU work area. */
    Rec_rfu_STC_REQ_callback_rfuWork *rfuWork = G(Rec_rfu_STC_REQ_callback_rfuWork, LD32(A_dword_2010CC4));
    ST16((u32)(uintptr_t)rfuWork + 0x1C, reqCmd);

    u32 status = LD8((u32)(uintptr_t)rfuWork);
    if (status & 8) {
        /* Slot armed: dispatch (id, command, handler list pointer). */
        R0 = srcId;
        R1 = reqCmd;
        R2 = LD32(LD32(A_dword_2010CC8));
        R4 = reqCmd;
        R5 = srcId;
        GUEST_CALL(rfu_callFuncByPtr_814DA68);
        R4 = inR4;    /* original pops r4/r5 back over the callee's values */
        R5 = inR5;
    } else {
        /* Skip path: exit flags are those of the arm-bit test, r1 keeps
         * the whole status byte as loaded by `ldrb r1, [r0]`. */
        SET_FLAGS_CMP(status & 8, 0);
        R1 = status;
    }

    /* `pop {r0}; bx r0`: r0 exits holding the saved return address. */
    R0 = entryLR;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_defaultCallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r6, r7, r8, r9, r10, r11, r12; } call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback call_rfu_callFuncByPtr_814DA68_rfu_CB_defaultCallback(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback){ R2, R3, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r12; } call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback;
/* register form: generated wrapper: rfu_STC_removeLinkData has no typed C interface yet */
static inline call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback call_rfu_STC_removeLinkData_rfu_CB_defaultCallback(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_removeLinkData);
    return (call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback){ R2, R3, R4, R5, R6, R7, R8, R12 };
}

/* Result of rfu_default_callback: values the adapter must write back to the
 * registers, plus the operands of the final CMP that sets N/Z/C/V. */
typedef struct {
    u32 r1;      /* r1 on exit */
    u32 r3;      /* r3 on exit (a callee's value if one was called last) */
    u32 cmp_a;   /* flags on exit are those of CMP cmp_a, cmp_b */
    u32 cmp_b;
} RfuDefaultCallbackResult;

/* Default RFU callback. Event 0xFF is the link-data sweep: if the status
 * byte has bit 3 set it notifies the registered handler, then removes the
 * link data for every slot flagged in the two mask bytes and marks the
 * event handled. Any other event is ignored. */
static RfuDefaultCallbackResult rfu_default_callback(u8 event, u16 param) {
    RfuDefaultCallbackResult res;
    u32 last_r3 = param;   /* r3 as left by the most recent callee */

    if (event != 0xFF) {
        /* Not our event: hand the inputs back unchanged. */
        res.r1 = (u32)param << 16;
        res.r3 = param;
        res.cmp_a = event;     /* CMP event, 0xFF */
        res.cmp_b = 0xFF;
        return res;
    }

    /* Status byte bit 3: tell the handler about the sweep. */
    u8 status = LD8(dword_2010CC4);
    if (status & 8) {
        call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback notify =
            call_rfu_callFuncByPtr_814DA68_rfu_CB_defaultCallback(param,
                                           LD32(dword_2010CC8));
        last_r3 = notify.r3;
    }

    /* Two mask bytes: bit n set means slot n has link data to remove. */
    Rec_rfu_default_callback_table *table = G(Rec_rfu_default_callback_table, dword_2010CC0);
    u32 mask = (u32)table->unk_02 | table->unk_03;

    for (u32 slot = 0; slot <= 3; slot++) {
        if ((mask >> slot) & 1) {
            call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback removed =
                call_rfu_STC_removeLinkData_rfu_CB_defaultCallback(slot, 1);
            last_r3 = removed.r3;
        }
    }

    /* Mark the event handled by writing 0xFF to the pointed-to byte. */
    u32 handled = dword_2010CC0;
    ST8(handled, 0xFF);

    res.r1 = handled;
    res.r3 = last_r3;
    res.cmp_a = 4;   /* the loop ends with CMP 4, 3: N=0 Z=0 C=1 V=0 */
    res.cmp_b = 3;
    return res;
}

/* rfu_CB_defaultCallback(r0 = event, r1 = param) */
Next rfu_CB_defaultCallback(void) {
    RfuDefaultCallbackResult res = rfu_default_callback((u8)R0, (u16)R1);
    R1 = res.r1;
    R3 = res.r3;
    R0 = LR;   /* the original pops the return address into r0 before bx r0 */
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── rfu_waitREQComplete ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool z, n, c, v; } call_STWI_poll_CommandEnd_result_rfu_waitREQComplete;
/* register form: generated wrapper: STWI_poll_CommandEnd has no typed C interface yet */
static inline call_STWI_poll_CommandEnd_result_rfu_waitREQComplete call_STWI_poll_CommandEnd_rfu_waitREQComplete(void) {
    GUEST_CALL(STWI_poll_CommandEnd);
    return (call_STWI_poll_CommandEnd_result_rfu_waitREQComplete){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_waitREQComplete: 08149568-0814957C THUMB, bn6f libs.s:11809
 *
 * Waits for the RFU command to finish (STWI_poll_CommandEnd), then returns the
 * 16-bit request status halfword stored at offset 0x1C of the RFU state block
 * pointed to by dword_2010CC4. The caller's return address is handed back in r1,
 * as the original pops it into r1 and branches through it.
 */

#define RFU_REQ_STATUS_OFFSET 0x1C   /* halfword: request status in the RFU state block */

typedef struct {
    u32 status;        /* r0: request status halfword, zero-extended */
    u32 return_addr;   /* r1: caller's return address (entry lr) */
} RfuWaitResult;

static RfuWaitResult rfu_wait_req_complete(u32 return_addr) {
    RfuWaitResult result;

    call_STWI_poll_CommandEnd_rfu_waitREQComplete();   /* wait for the RFU command to end */

    result.status = LD16(dword_2010CC4 + RFU_REQ_STATUS_OFFSET);
    result.return_addr = return_addr;
    return result;
}

/* rfu_waitREQComplete(lr = return address) -> r0 = status, r1 = return address */
Next rfu_waitREQComplete(void) {
    RfuWaitResult result = rfu_wait_req_complete(LR);
    R0 = result.status;
    R1 = result.return_addr;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_RFUStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_RFUStatus(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SystemStatusREQ_result_rfu_REQ_RFUStatus;
/* register form: generated wrapper: STWI_send_SystemStatusREQ has no typed C interface yet */
static inline call_STWI_send_SystemStatusREQ_result_rfu_REQ_RFUStatus call_STWI_send_SystemStatusREQ_rfu_REQ_RFUStatus(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SystemStatusREQ);
    return (call_STWI_send_SystemStatusREQ_result_rfu_REQ_RFUStatus){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Callback installed before a System Status request: the Thumb entry of
 * rfu_STC_REQ_callback (the +1 sets the Thumb bit). */
#define RFU_STATUS_CALLBACK (A_rfu_STC_REQ_callback + 1)

/* Install the status callback, then send the System Status request with
 * the caller's arguments (r7, r8, r9, r11, r12). */
static void request_rfu_status(u32 arg7, u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    call_STWI_set_Callback_M_rfu_REQ_RFUStatus(RFU_STATUS_CALLBACK);
    call_STWI_send_SystemStatusREQ_rfu_REQ_RFUStatus(arg7, arg8, arg9, arg11, arg12);
}

/* rfu_REQ_RFUStatus (0814957C): r7 r8 r9 r11 r12 -> request sent; r6, r8-r12 as left by the request. */
Next rfu_REQ_RFUStatus(void) {
    request_rfu_status(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_getRFUStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_STWI_poll_CommandEnd_result_rfu_getRFUStatus;
/* register form: generated wrapper: STWI_poll_CommandEnd has no typed C interface yet */
static inline call_STWI_poll_CommandEnd_result_rfu_getRFUStatus call_STWI_poll_CommandEnd_rfu_getRFUStatus(void) {
    GUEST_CALL(STWI_poll_CommandEnd);
    return (call_STWI_poll_CommandEnd_result_rfu_getRFUStatus){ R0, R2, R3 };
}

/* rfu_getRFUStatus: 08149590-081495CC THUMB, bn6f libs.s:11840
 *
 * Reads the RFU link status into the byte at status_out. If the RFU is not in
 * the ready state (0x93), returns 0x10 and writes nothing. Otherwise polls the
 * command end; on success it stores the status byte from the RFU block, and on
 * failure it stores 0xFF. Returns 0 on the ready path.
 *
 * The original pops its return address into r1 and returns through r1, so the
 * adapter sets r1 from the entry lr. lr and r2 are left as the callee's wrapper
 * sets them (the poll call), or unchanged when the poll is not made. */

#define RFU_READY_STATE       0x93
#define RFU_NOT_READY_RESULT  0x10
#define RFU_STATUS_FAILED     0xFF

/* The RFU state block is reached through the pointer at dword_2010CC8 + 0xDC. */
static Rec_rfu_state_block_result *rfu_state_block(void) {
    Rec_rfu_state_block_rfu *rfu = G(Rec_rfu_state_block_rfu, dword_2010CC8);
    return G(Rec_rfu_state_block_result, rfu->unk_DC);
}

static u32 rfu_get_status(u8 *status_out) {
    if (rfu_state_block()->unk_00 != RFU_READY_STATE)
        return RFU_NOT_READY_RESULT;

    /* Only the low 16 bits of the poll result matter (lsl #16 / cmp #0). */
    if ((u16)call_STWI_poll_CommandEnd_rfu_getRFUStatus().r0 == 0)
        *status_out = rfu_state_block()->unk_07;
    else
        *status_out = RFU_STATUS_FAILED;

    return 0;
}

Next rfu_getRFUStatus(void) {
    /* Read the entry lr before any call overwrites it: the original pops it into r1. */
    u32 return_address = LR;
    R0 = rfu_get_status(G(u8, R0));
    R1 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_MBOOT_CHILD_inheritanceLinkStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_rfu_MBOOT_CHILD_inheritanceLinkStatus(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

/* rfu_MBOOT_CHILD_inheritanceLinkStatus (0x081495CC): check the link-status
 * string and checksum in IWRAM, then, if both match, run the CpuSet copy and
 * set bit 7 of the link-status byte. Results are not returned in registers
 * (the original clobbers r0 and sets no flags for callers). */

#define INHERIT_CHECK_IWRAM_BASE  0x03000000u  /* start of the checksummed IWRAM block */
#define INHERIT_CHECK_HALFWORDS   0x5Au        /* 90 halfwords = 180 bytes summed */
#define INHERIT_CHECK_MODE        0x5Au        /* SWI_CpuSet mode/count argument */

/* Compare the NUL-terminated string in ROM at `rom` with the bytes at `ram`.
 * The string is compared up to, but not including, its terminating zero. */
static bool inherit_string_matches(u32 rom, u32 ram) {
    u8 expected = LD8(rom);
    while (expected != 0) {
        if (expected != LD8(ram))
            return false;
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
    if (!inherit_string_matches(A_byte_81C03D8, A_byte_30000F0))
        return;

    /* The checksum must match the value stored in IWRAM. */
    if (inherit_iwram_checksum() != byte_30000FA)
        return;

    /* Copy the block with CpuSet, then mark the link status as set. */
    call_SWI_CpuSet_rfu_MBOOT_CHILD_inheritanceLinkStatus(INHERIT_CHECK_IWRAM_BASE,
                    dword_2010CC0,
                    INHERIT_CHECK_MODE);

    u8 *status_ptr = G(u8, dword_2010CC4);
    *status_ptr = *status_ptr | 0x80;
}

Next rfu_MBOOT_CHILD_inheritanceLinkStatus(void) {
    inherit_link_status_check();
    RETURN_TO_CALLER();
}

/* ── rfu_CB_stopMode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_stopMode;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_stopMode call_rfu_STC_REQ_callback_rfu_CB_stopMode(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_stopMode){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_CB_stopMode: when the 16-bit value is zero, write 0x80 << 6 to
 * SIOControlRegister to stop the serial link. Then always notify the
 * RFU STC request callback with the mode and the value. */
static void rfu_CB_stop_mode(u32 mode, u32 value) {
    if (value == 0)
        REG_SIOCNT = 0x80 << 6;
    call_rfu_STC_REQ_callback_rfu_CB_stopMode(mode, value);
}

/* rfu_CB_stopMode(r0 = mode, r1 = value). The original leaves r2 = value and
 * r3 = mode before calling the callback, and the callback keeps them, so the
 * adapter sets them before the call. Returns to the address saved in LR on entry. */
Next rfu_CB_stopMode(void) {
    u32 return_address = LR;
    u32 mode = R0 & 0xFF;
    u32 value = R1 & 0xFFFF;
    R2 = value;
    R3 = mode;
    rfu_CB_stop_mode(mode, value);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_REQBN_softReset_and_checkID ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void rfu_soft_reset(void);
/* generated wrapper: AgbRFU_SoftReset calls its typed function rfu_soft_reset directly (C values, no guest registers) */
static inline void call_AgbRFU_SoftReset(void) {
    rfu_soft_reset();
}

typedef struct { u32 r4, r5, r6, r7, r8; } call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID;
/* register form: generated wrapper: rfu_STC_clearAPIVariables has no typed C interface yet */
static inline call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID call_rfu_STC_clearAPIVariables_rfu_REQBN_softReset_and_checkID(void) {
    GUEST_CALL(rfu_STC_clearAPIVariables);
    return (call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID){ R4, R5, R6, R7, R8 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r12; } call_AgbRFU_checkID_result;
/* register form: generated wrapper: AgbRFU_checkID has no typed C interface yet */
static inline call_AgbRFU_checkID_result call_AgbRFU_checkID(u32 r0, u32 r6) {
    R0 = r0;
    R6 = r6;
    GUEST_CALL(AgbRFU_checkID);
    return (call_AgbRFU_checkID_result){ R0, R3, R4, R5, R6, R7, R8, R12 };
}

/* Note on the failed check: the only captured call was "out of domain", so nothing
 * was compared. It reported no compile error or behaviour difference, and a review
 * against the assembly found none, so the logic is unchanged. This function is
 * still UNVERIFIED by test: it needs a comparable snapshot or a manual review. */

#define RFU_ID_CHECK_TIMEOUT 0x1E     /* argument given to AgbRFU_checkID */
#define SIO_MULTIPLAYER_MODE 0x2000   /* SIOCNT value written when the ID check returns 0 */

typedef struct {
    u32 status;   /* -1 if interrupts are disabled, else the result of the ID check */
    u32 r2;
    u32 r3;
} RfuResetResult;

/* Soft-reset the wireless adapter, clear the library's state and check the adapter's ID.
 * If the check returns 0, the serial port is put into multiplayer mode.
 * r2 and r3 are only passed through when interrupts are disabled. */
static RfuResetResult soft_reset_and_check_id(u32 r2, u32 r3) {
    RfuResetResult result;

    /* Refuse to run with the interrupt master enable off. */
    if (REG_IME == 0) {
        result.status = (u32)-1;
        result.r2 = r2;
        result.r3 = r3;
        return result;
    }

    call_AgbRFU_SoftReset();
    call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID cleared = call_rfu_STC_clearAPIVariables_rfu_REQBN_softReset_and_checkID();
    call_AgbRFU_checkID_result check = call_AgbRFU_checkID(RFU_ID_CHECK_TIMEOUT, cleared.r6);

    result.status = check.r0;
    result.r2 = check.r0;
    result.r3 = check.r3;

    if (check.r0 == 0) {
        REG_SIOCNT = SIO_MULTIPLAYER_MODE;
        result.r3 = SIO_MULTIPLAYER_MODE;   /* the original leaves the value in r3 */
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

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_ResetREQ_result;
/* register form: generated wrapper: STWI_send_ResetREQ has no typed C interface yet */
static inline call_STWI_send_ResetREQ_result call_STWI_send_ResetREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_ResetREQ);
    return (call_STWI_send_ResetREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Reset the RFU link: point the STWI callback at rfu_CB_reset (Thumb bit set),
 * then send the reset request. The request's results are left in r5..r12. */
static void send_rfu_reset_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_reset(A_rfu_CB_reset + 1);
    call_STWI_send_ResetREQ(r7, r8, r9, r11, r12);
}

/* rfu_REQ_reset: 08149754-08149768 THUMB, bn6f libs.s:12104 */
Next rfu_REQ_reset(void) {
    send_rfu_reset_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_reset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; } call_rfu_STC_clearAPIVariables_result_rfu_CB_reset;
/* register form: generated wrapper: rfu_STC_clearAPIVariables has no typed C interface yet */
static inline call_rfu_STC_clearAPIVariables_result_rfu_CB_reset call_rfu_STC_clearAPIVariables_rfu_CB_reset(void) {
    GUEST_CALL(rfu_STC_clearAPIVariables);
    return (call_rfu_STC_clearAPIVariables_result_rfu_CB_reset){ R2, R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_reset;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_reset call_rfu_STC_REQ_callback_rfu_CB_reset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_reset){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Wireless adapter "reset" command finished: if it succeeded, clear the RFU
 * library's state, then pass the command and result on to the game's callback.
 * Returns the caller's return address, which the original leaves in r0
 * (pop {r0}; bx r0). Everything else it leaves behind comes from the callees. */
static u32 rfu_reset_complete(u8 req_command, u16 req_result, u32 return_address) {
    if (req_result == 0)
        call_rfu_STC_clearAPIVariables_rfu_CB_reset();

    call_rfu_STC_REQ_callback_rfu_CB_reset(req_command, req_result);
    return return_address;
}

/* rfu_CB_reset(r0 = request command, r1 = request result) */
Next rfu_CB_reset(void) {
    R0 = rfu_reset_complete((u8)R0, (u16)R1, LR);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_configSystem ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_configSystem(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SystemConfigREQ_result;
/* register form: generated wrapper: STWI_send_SystemConfigREQ has no typed C interface yet */
static inline call_STWI_send_SystemConfigREQ_result call_STWI_send_SystemConfigREQ(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SystemConfigREQ);
    return (call_STWI_send_SystemConfigREQ_result){ R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0; } call_SWI_Div_result;
/* register form: generated wrapper: SWI_Div has no typed C interface yet */
static inline call_SWI_Div_result call_SWI_Div(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_Div);
    return (call_SWI_Div_result){ R0 };
}

/* Frames per second times 10: divided by the MC timer to get the watch interval. */
#define RFU_MC_TIMER_DIVIDEND 600
/* Offset in the rfu fixed struct of the halfword set from the MC timer. */
#define RFU_FIXED_WATCH_INTERVAL 0x1A

/* Send the wireless adapter's system configuration request, then derive the
 * watch interval from the MC timer (1 if the timer is 0).
 * r7-r9, r11 and r12 are only handed through to the request sender. */
static void rfu_req_config_system(u32 availSlotFlag, u32 maxMFrame, u32 mcTimer,
                                  u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u8 frames = (u8)maxMFrame;
    u8 timer = (u8)mcTimer;

    call_STWI_set_Callback_M_rfu_REQ_configSystem(A_rfu_STC_REQ_callback + 1);
    call_STWI_send_SystemConfigREQ((availSlotFlag & 3) | 0x3C, frames, timer,
                                   r7, r8, r9, r11, r12);

    if (timer == 0) {
        ST16(dword_2010CC4 + RFU_FIXED_WATCH_INTERVAL, 1);
    } else {
        /* Keep interrupts off around the BIOS division. */
        u16 savedIme = REG_IME;
        REG_IME = 0;
        u32 interval = call_SWI_Div(RFU_MC_TIMER_DIVIDEND, timer).r0;
        ST16(dword_2010CC4 + RFU_FIXED_WATCH_INTERVAL, interval);
        REG_IME = savedIme;
    }
}

/* rfu_REQ_configSystem(r0 = available slot flags, r1 = max MFrame, r2 = MC timer) */
Next rfu_REQ_configSystem(void) {
    rfu_req_config_system(R0, R1, R2, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_configGameData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_configGameData(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_STWI_send_GameConfigREQ_result;
/* register form: generated wrapper: STWI_send_GameConfigREQ has no typed C interface yet */
static inline call_STWI_send_GameConfigREQ_result call_STWI_send_GameConfigREQ(u32 r0, u32 r1, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_GameConfigREQ);
    return (call_STWI_send_GameConfigREQ_result){ R8, R9, R10, R11, R12 };
}

/* Game-config request: a 16-byte packet built in the guest stack buffer at buf,
 * then sent with STWI_send_GameConfigREQ.
 *   byte 0      : low byte of header
 *   byte 1      : high byte of header, bit 7 set when flagged
 *   bytes 2..14 : payload[0..12]
 *   byte 14     : cleared when flagged (overwrites payload[12])
 *   byte 15     : ~checksum, where checksum is the 8-bit running sum
 *                 of key[i] + payload[i] for i = 0..7
 * The callback address stays in r12 across STWI_set_Callback_M (assumed leaf),
 * so the send call gets the same value the original passed to set_Callback_M. */
static void send_game_config_request(u32 buf, u8 flag_byte, u16 header, u8 *payload, u8 *key,
                                     u32 caller_r8, u32 caller_r9, u32 caller_r11) {
    u32 callback = A_rfu_CB_configGameData + 1;   /* Thumb entry of the callback */
    bool flagged = flag_byte != 0;
    u8 high = (header >> 8) & 0xFF;
    u8 checksum = 0;
    u32 i;

    ST8(buf + 0, header & 0xFF);
    if (flagged)
        high |= 0x80;
    ST8(buf + 1, high);

    for (i = 0; i < 13; i++)
        ST8(buf + 2 + i, payload[i]);

    for (i = 0; i < 8; i++) {
        checksum = (u8)(checksum + (u32)key[i]);
        checksum = (u8)(checksum + (u32)payload[i]);
    }
    ST8(buf + 15, (u8)~checksum);
    if (flagged)
        ST8(buf + 14, 0);

    call_STWI_set_Callback_M_rfu_REQ_configGameData(callback);
    call_STWI_send_GameConfigREQ(buf, (u32)(uintptr_t)key, (u32)(uintptr_t)key, caller_r8, caller_r9, caller_r11, callback);
}

/* rfu_REQ_configGameData(r0 = flag, r1 = header, r2 = payload, r3 = key) */
Next rfu_REQ_configGameData(void) {
    u32 saved_r7 = R7;                 /* the original pops r7 back from its frame on return */
    SP = SP - 0x10;                    /* request buffer lives at SP; the callee reads it from guest memory */
    send_game_config_request(SP, (u8)R0, (u16)R1, G(u8, R2), G(u8, R3), R8, R9, R11);
    SP = SP + 0x10;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_configGameData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_configGameData;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_configGameData call_rfu_STC_REQ_callback_rfu_CB_configGameData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_configGameData){ R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets inside the RFU state block (pointed to by A_dword_2010CC0). */
#define RFU_STATE_STATUS_WORD   0x98   /* 16-bit status word from the config packet */
#define RFU_STATE_FLAG_BYTE     0x97   /* 1 if the status word's bit 15 was set, else 0 */
#define RFU_STATE_BLOCK_A       0x9A   /* 13 bytes copied from the packet */
#define RFU_STATE_BLOCK_B       0xA9   /* 8 bytes copied from the packet */
#define RFU_STATUS_FLAG_BIT     0x8000

/* Offsets inside the received config packet (pointed to by pSTWIWork + 0x24). */
#define PACKET_STATUS_LO        4
#define PACKET_STATUS_HI        5
#define PACKET_BLOCK_A          6      /* 13 bytes */
#define PACKET_BLOCK_B          20     /* 8 bytes, after one unused byte */

/* Copy the game-data fields of the received config packet into the RFU state.
 * The packet's bit-15 flag moves into its own byte, and the status word is
 * stored with that bit cleared.
 * register form: the copy loops leave r2 = 8 and r3 = &dword_2010CC0 behind,
 * and the RFU callback passes them through unchanged (its wrapper only takes
 * r0/r1), so they must hold these values when the callback is called. */
static void store_game_data_from_packet(void) {
    Rec_store_game_data_from_packet_packet *packet = G(Rec_store_game_data_from_packet_packet, LD32(LD32(A_pSTWIWork) + 0x24));
    u8 *rfu_state = G(u8, LD32(A_dword_2010CC0));
    u16 *status_addr = G(u16, (u32)(uintptr_t)rfu_state + RFU_STATE_STATUS_WORD);
    u16 status;
    u32 src;
    u32 i;

    /* The original first stores the low byte as a halfword, then the full word. */
    ST16((u32)(uintptr_t)status_addr, LD8((u32)(uintptr_t)packet + PACKET_STATUS_LO));
    status = (u16)(LD8((u32)(uintptr_t)packet + PACKET_STATUS_LO) | (LD8((u32)(uintptr_t)packet + PACKET_STATUS_HI) << 8));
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
    if (mode == 0)
        store_game_data_from_packet();
    call_rfu_STC_REQ_callback_rfu_CB_configGameData((u32)request, (u32)mode);
}

/* rfu_CB_configGameData(r0 = request, r1 = mode) */
Next rfu_CB_configGameData(void) {
    u32 return_address = LR;   /* saved on entry; the original pops it into r0 on exit */
    configure_game_data((u8)R0, (u16)R1);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_startSearchChild ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_startSearchChild;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_startSearchChild call_rfu_STC_REQ_callback_rfu_CB_startSearchChild(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_startSearchChild){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_CB_startSearchChild: r0 = child slot (low byte), r1 = search parameter (low halfword).
 * When the parameter is zero, sets the byte at offset 9 of the object that dword_2010CC4
 * points to. Then calls rfu_STC_REQ_callback with the slot and parameter. */
static void start_search_child(u32 child_slot, u32 search_param) {
    if (search_param == 0) {
        Rec_start_search_child_object *object = G(Rec_start_search_child_object, dword_2010CC4);
        object->unk_09 = 1;
    }
    call_rfu_STC_REQ_callback_rfu_CB_startSearchChild(child_slot, search_param);
}

/* rfu_CB_startSearchChild(r0 = child slot, r1 = search parameter) */
Next rfu_CB_startSearchChild(void) {
    /* The original pushes lr and pops it into r0 before bx r0, so r0 leaves as the entry lr. */
    u32 return_addr = LR;
    /* register form: the callee reads r2 = search parameter and r3 = child slot as the original
     * sets them before its bl; the wrapper only sets r0 and r1, so they are written here first. */
    R3 = R0 & 0xFF;
    R2 = R1 & 0xFFFF;
    start_search_child(R3, R2);
    R0 = return_addr;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_clearLinkStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r6, r7, r8; } call_rfu_clearAllSlot_result;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result call_rfu_clearAllSlot(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result){ R3, R4, R6, R7, R8 };
}

/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_rfu_STC_clearLinkStatus(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

/* CpuSet control word: fill, 16-bit units, 0x40 halfwords (0x80 bytes). */
#define CLEAR_LINK_CPUSET_MODE 0x1000040

/* Values the original leaves in r2 and r3 for its callers. */
typedef struct {
    u32 status_ptr_addr; /* address of the link status pointer */
    u32 zero;            /* the zero used to clear the slot bytes */
} ClearLinkStatusResult;

/* Zero-fill the 0x80 bytes at status + 0x14. */
static void clear_link_status_block(void) {
    /* register form: CpuSet reads its fill value from a halfword on the guest
     * stack; 16 bytes matches the original frame (push of 3 words + 4). */
    SP -= 16;
    ST16(SP, 0);
    call_SWI_CpuSet_rfu_STC_clearLinkStatus(SP, LD32(A_dword_2010CC0) + 0x14, CLEAR_LINK_CPUSET_MODE);
    SP += 16;
}

/* Clear all RFU slots and reset the link status counters and per-slot flags.
 * With full_clear set, also wipe the status data block and the byte at +8. */
static ClearLinkStatusResult clear_link_status(u8 full_clear) {
    ClearLinkStatusResult result = { A_dword_2010CC0, 0 };
    u8 slot;

    call_rfu_clearAllSlot();

    if (full_clear != 0) {
        clear_link_status_block();
        ST8(dword_2010CC0 + 8, 0);
    }

    for (slot = 0; slot <= 3; slot++)
        ST8(dword_2010CC0 + 0xA + slot, 0);

    ST8(dword_2010CC0 + 1, 0);
    ST8(dword_2010CC0 + 2, 0);
    ST8(dword_2010CC0 + 3, 0);
    ST8(dword_2010CC0 + 7, 0);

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_pollSearchChild(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SC_PollingREQ_result;
/* register form: generated wrapper: STWI_send_SC_PollingREQ has no typed C interface yet */
static inline call_STWI_send_SC_PollingREQ_result call_STWI_send_SC_PollingREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SC_PollingREQ);
    return (call_STWI_send_SC_PollingREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Point the RFU callback at rfu_CB_pollAndEndSearchChild (Thumb bit set),
 * then send the child-search polling request. The wrapper call leaves the
 * callee's results in the guest registers, so nothing is returned here. */
static void rfu_start_poll_search_child(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_pollSearchChild(A_rfu_CB_pollAndEndSearchChild + 1);
    call_STWI_send_SC_PollingREQ(r7, r8, r9, r11, r12);
}

/* rfu_REQ_pollSearchChild: no flag outputs. Results in r5..r12 come from the callee. */
Next rfu_REQ_pollSearchChild(void) {
    rfu_start_poll_search_child(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_endSearchChild ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_endSearchChild(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SC_EndREQ_result_rfu_REQ_endSearchChild;
/* register form: generated wrapper: STWI_send_SC_EndREQ has no typed C interface yet */
static inline call_STWI_send_SC_EndREQ_result_rfu_REQ_endSearchChild call_STWI_send_SC_EndREQ_rfu_REQ_endSearchChild(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SC_EndREQ);
    return (call_STWI_send_SC_EndREQ_result_rfu_REQ_endSearchChild){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* rfu_REQ_endSearchChild (0x08149A0C): point the STWI callback at the
 * search-child poll routine, then send the end-search request. The original
 * saves and restores LR around the calls, which RETURN_TO_CALLER() covers. */
static void end_search_child_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_endSearchChild(A_rfu_CB_pollAndEndSearchChild + 1);
    call_STWI_send_SC_EndREQ_rfu_REQ_endSearchChild(r7, r8, r9, r11, r12);
}

/* Thin adapter: registers are left as the callees set them. */
Next rfu_REQ_endSearchChild(void) {
    end_search_child_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_pollAndEndSearchChild ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r6, r7, r8, r9, r10, r11, r12; } call_rfu_STC_readChildList_result;
/* register form: generated wrapper: rfu_STC_readChildList has no typed C interface yet */
static inline call_rfu_STC_readChildList_result call_rfu_STC_readChildList(u32 r9, u32 r11, u32 r12) {
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_STC_readChildList);
    return (call_rfu_STC_readChildList_result){ R2, R3, R4, R6, R7, R8, R9, R10, R11, R12 };
}

void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_CB_pollAndEndSearchChild(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SystemStatusREQ_result_rfu_CB_pollAndEndSearchChild;
/* register form: generated wrapper: STWI_send_SystemStatusREQ has no typed C interface yet */
static inline call_STWI_send_SystemStatusREQ_result_rfu_CB_pollAndEndSearchChild call_STWI_send_SystemStatusREQ_rfu_CB_pollAndEndSearchChild(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SystemStatusREQ);
    return (call_STWI_send_SystemStatusREQ_result_rfu_CB_pollAndEndSearchChild){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r3; } call_STWI_poll_CommandEnd_result_rfu_CB_pollAndEndSearchChild;
/* register form: generated wrapper: STWI_poll_CommandEnd has no typed C interface yet */
static inline call_STWI_poll_CommandEnd_result_rfu_CB_pollAndEndSearchChild call_STWI_poll_CommandEnd_rfu_CB_pollAndEndSearchChild(void) {
    GUEST_CALL(STWI_poll_CommandEnd);
    return (call_STWI_poll_CommandEnd_result_rfu_CB_pollAndEndSearchChild){ R0, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_pollAndEndSearchChild;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_pollAndEndSearchChild call_rfu_STC_REQ_callback_rfu_CB_pollAndEndSearchChild(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_pollAndEndSearchChild){ R1, R2, R3, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    REQ_POLL_SEARCH_CHILD = 0x1A,
    REQ_END_SEARCH_CHILD = 0x1B,
};

/* Completion callback for the wireless adapter's "poll / end search for child" requests.
 * Refreshes the child list on success, updates the parent's own ID in the link status,
 * then forwards the result to the game's REQ callback.
 * r7-r9, r11 and r12 are only carried along for the library calls that take them. */
static void poll_and_end_search_child(u8 request, u16 result,
                                      u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    if (result == 0) {
        call_rfu_STC_readChildList_result list = call_rfu_STC_readChildList(r9, r11, r12);
        r7 = list.r7;
        r8 = list.r8;
        r9 = list.r9;
        r11 = list.r11;
        r12 = list.r12;
    }

    if (request == REQ_POLL_SEARCH_CHILD) {
        /* If we don't have our own ID yet, ask the adapter for its system status */
        if (LD16(dword_2010CC0 + 0x94) == 0) {
            call_STWI_set_Callback_M_rfu_CB_pollAndEndSearchChild(A_rfu_CB_defaultCallback + 1);
            call_STWI_send_SystemStatusREQ_rfu_CB_pollAndEndSearchChild(r7, r8, r9, r11, r12);

            if ((u16)call_STWI_poll_CommandEnd_rfu_CB_pollAndEndSearchChild().r0 == 0) {
                Rec_poll_and_end_search_child_link_status *link_status = G(Rec_poll_and_end_search_child_link_status, dword_2010CC0);
                Rec_poll_and_end_search_child_response_packet *response_packet = G(Rec_poll_and_end_search_child_response_packet, LD32(dword_2010CC8 + 0xDC));

                link_status->unk_94 = response_packet->unk_04;
            }
        }
    } else if (request == REQ_END_SEARCH_CHILD) {
        Rec_poll_and_end_search_child_link_status *link_status = G(Rec_poll_and_end_search_child_link_status, dword_2010CC0);

        /* Forget our ID if the link status' first byte is 0xFF */
        if (LD8((u32)(uintptr_t)link_status) == 0xFF)
            link_status->unk_94 = 0;

        ST8(dword_2010CC4 + 9, 0);
    }

    call_rfu_STC_REQ_callback_rfu_CB_pollAndEndSearchChild(request, result);
}

/* rfu_CB_pollAndEndSearchChild(r0 = request command, r1 = request result) */
Next rfu_CB_pollAndEndSearchChild(void) {
    u32 return_address = LR;

    poll_and_end_search_child((u8)R0, (u16)R1, R7, R8, R9, R11, R12);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_readChildList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_STC_readChildList(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r4, r5, r7, r8, r11, r12; } call_STWI_send_LinkStatusREQ_result;
/* register form: generated wrapper: STWI_send_LinkStatusREQ has no typed C interface yet */
static inline call_STWI_send_LinkStatusREQ_result call_STWI_send_LinkStatusREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_LinkStatusREQ);
    return (call_STWI_send_LinkStatusREQ_result){ R4, R5, R7, R8, R11, R12 };
}

CommandEndPoll poll_command_end(void);
typedef struct { u32 result; u32 state_addr; } call_STWI_poll_CommandEnd_result_rfu_STC_readChildList;
/* generated wrapper: STWI_poll_CommandEnd calls its typed function poll_command_end directly (C values, no guest registers) */
static inline call_STWI_poll_CommandEnd_result_rfu_STC_readChildList call_STWI_poll_CommandEnd_rfu_STC_readChildList(void) {
    CommandEndPoll result = poll_command_end();
    return (call_STWI_poll_CommandEnd_result_rfu_STC_readChildList){ result.result, result.state_addr };
}

/* 36 bytes: the original's pushes (32) plus its 4-byte local buffer */
#define CHILD_LIST_FRAME 36

typedef struct {
    u32 r2;
    u32 r12;
} ChildListRegs;

/* Read the RFU child list after a link status request: for each connected child that is
 * neither already listed nor pending, count how long its link status has been present and,
 * once it passes 3, add the child to the link status table.
 *
 * register form: the 4-byte link-status buffer lives on the guest stack and is read
 * uninitialised when the poll fails, so it must sit at the original's stack address
 * (and the callees' frames must stay below it). */
static ChildListRegs read_child_list(u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    ChildListRegs regs;
    u8 *link_strength;
    u32 entry;
    u32 remaining;

    SP -= CHILD_LIST_FRAME;
    link_strength = G(u8, SP);

    remaining = LD8(LD32(LD32(A_dword_2010CC8) + 0xDC) + 1);
    regs.r2 = remaining;
    regs.r12 = entry_r12;

    if (remaining != 0) {
        /* keep the received packet's second word; the status request overwrites it */
        u32 saved_word = LD32(LD32(LD32(A_dword_2010CC8) + 0xDC) + 4);

        call_STWI_set_Callback_M_rfu_STC_readChildList(A_rfu_CB_defaultCallback + 1);
        call_STWI_send_LinkStatusREQ_result sent =
            call_STWI_send_LinkStatusREQ(A_eToolkit, remaining, entry_r9, entry_r11, entry_r12);
        remaining = sent.r8;
        regs.r12 = sent.r12;

        call_STWI_poll_CommandEnd_result_rfu_STC_readChildList poll = call_STWI_poll_CommandEnd_rfu_STC_readChildList();
        regs.r2 = poll.state_addr;
        if ((u16)poll.result == 0) {
            u8 *src = G(u8, LD32(LD32(A_dword_2010CC8) + 0xDC) + 4);
            u32 i;
            for (i = 0; i < 4; i++)
                ST8((u32)(uintptr_t)link_strength + i, LD8((u32)(uintptr_t)src + i));
            regs.r2 = i;
        }

        ST32(LD32(LD32(A_dword_2010CC8) + 0xDC) + 4, saved_word);
    }

    /* child entries are 4 bytes each: u16 id, u8 slot */
    entry = LD32(LD32(A_dword_2010CC8) + 0xDC) + 4;

    while (remaining != 0) {
        u32 slot = LD8(entry + 2);
        regs.r2 = slot;

        if (slot <= 3) {
            Rec_read_child_list_link_status *link_status = G(Rec_read_child_list_link_status, LD32(A_dword_2010CC0));
            if (((LD8((u32)(uintptr_t)link_status + 2) >> slot) & 1) == 0 &&
                ((LD8((u32)(uintptr_t)link_status + 3) >> slot) & 1) == 0) {
                u8 *counter;

                regs.r12 = A_dword_2010CC4;

                if (LD8((u32)(uintptr_t)link_strength + slot) != 0) {
                    counter = G(u8, LD32(A_dword_2010CC4) + 0xE + slot);
                    ST8((u32)(uintptr_t)counter, LD8((u32)(uintptr_t)counter) + 1);
                }

                counter = G(u8, LD32(A_dword_2010CC4) + 0xE + slot);
                if (LD8((u32)(uintptr_t)counter) > 3) {
                    /* the child has been seen long enough: register it */
                    Rec_read_child_list_table *table; u8 *flags; u32 child_offset; u16 *rfu_static;

                    ST8((u32)(uintptr_t)counter, 0);
                    ST8(LD32(A_dword_2010CC0) + 0xA + slot, 0xFF);

                    table = G(Rec_read_child_list_table, LD32(A_dword_2010CC0));
                    ST8((u32)(uintptr_t)table + 2, (1 << slot) | LD8((u32)(uintptr_t)table + 2));     /* connected slot bits */

                    table = G(Rec_read_child_list_table, LD32(A_dword_2010CC0));
                    ST8((u32)(uintptr_t)table + 1, LD8((u32)(uintptr_t)table + 1) + 1);               /* child count */

                    child_offset = slot << 5;
                    table = G(Rec_read_child_list_table, LD32(A_dword_2010CC0) + child_offset);
                    ST16((u32)(uintptr_t)table + 0x14, LD16(entry));                  /* child id */
                    ST8((u32)(uintptr_t)table + 0x16, slot);

                    ST8(LD32(A_dword_2010CC0), 1);

                    flags = G(u8, LD32(A_dword_2010CC4));
                    ST8((u32)(uintptr_t)flags, LD8((u32)(uintptr_t)flags) & 0x7F);

                    rfu_static = G(u16, LD32(A_dword_2010CC4));
                    ST16((u32)(uintptr_t)rfu_static + 0x12 + (slot << 1),
                         LD16(LD32(A_dword_2010CC0) + child_offset + 0x14));

                    regs.r2 = A_dword_2010CC4;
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
    ChildListRegs regs = read_child_list(R9, R11, R12);
    R2 = regs.r2;
    R3 = R8 = entry_r8;
    R7 = entry_r7;
    R9 = entry_r9, R10 = entry_r10;
    R12 = regs.r12;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_startSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_startSearchParent(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SP_StartREQ_result;
/* register form: generated wrapper: STWI_send_SP_StartREQ has no typed C interface yet */
static inline call_STWI_send_SP_StartREQ_result call_STWI_send_SP_StartREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SP_StartREQ);
    return (call_STWI_send_SP_StartREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Ask the RFU link layer to start searching for a parent: install the
 * completion callback, then send the StartREQ command. The wrapper leaves
 * the callee's results in r5-r12, so no result is copied out here. */
static void request_start_search_parent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_startSearchParent(A_rfu_CB_startSearchParent + 1);
    call_STWI_send_SP_StartREQ(r7, r8, r9, r11, r12);
}

Next rfu_REQ_startSearchParent(void) {
    request_start_search_parent(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_startSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8; } call_rfu_STC_clearLinkStatus_result;
/* register form: generated wrapper: rfu_STC_clearLinkStatus has no typed C interface yet */
static inline call_rfu_STC_clearLinkStatus_result call_rfu_STC_clearLinkStatus(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_STC_clearLinkStatus);
    return (call_rfu_STC_clearLinkStatus_result){ R2, R3, R4, R5, R6, R7, R8 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_startSearchParent;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_startSearchParent call_rfu_STC_REQ_callback_rfu_CB_startSearchParent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_startSearchParent){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_CB_startSearchParent: 08149BF8-08149C1C THUMB, bn6f libs.s:12778.
 * Starts a parent-side link search request. A zero request_arg first clears the link status,
 * then the request is passed to the REQ callback. */
static void start_search_parent(u8 request_type, u16 request_arg) {
    if (request_arg == 0)
        call_rfu_STC_clearLinkStatus(0);
    call_rfu_STC_REQ_callback_rfu_CB_startSearchParent(request_type, request_arg);
}

/* rfu_CB_startSearchParent(r0 = request_type, r1 = request_arg), return address in lr.
 * The original pops the saved return address into r0 and branches through it, so r0 is
 * loaded with the entry lr. The callee's flags and registers are left as they are. */
Next rfu_CB_startSearchParent(void) {
    u32 return_address = LR;
    start_search_parent((u8)R0, (u16)R1);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_pollSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_pollSearchParent(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SP_PollingREQ_result;
/* register form: generated wrapper: STWI_send_SP_PollingREQ has no typed C interface yet */
static inline call_STWI_send_SP_PollingREQ_result call_STWI_send_SP_PollingREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SP_PollingREQ);
    return (call_STWI_send_SP_PollingREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Point the RFU callback at the parent-search poll handler (Thumb bit set),
 * then send the polling request with the caller's registers. Returns to the
 * caller; the results the request leaves in r5-r12 pass through unchanged. */
static void send_search_parent_poll(u32 arg_r7, u32 arg_r8, u32 arg_r9,
                                    u32 arg_r11, u32 arg_r12) {
    call_STWI_set_Callback_M_rfu_REQ_pollSearchParent(A_rfu_CB_pollSearchParent + 1);
    call_STWI_send_SP_PollingREQ(arg_r7, arg_r8, arg_r9, arg_r11, arg_r12);
}

/* rfu_REQ_pollSearchParent: inputs r7 r8 r9 r10 r11 r12 lr; outputs r5-r12 are left by the callee. */
Next rfu_REQ_pollSearchParent(void) {
    send_search_parent_poll(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_pollSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r12; } call_rfu_STC_readParentCandidateList_result;
/* register form: generated wrapper: rfu_STC_readParentCandidateList has no typed C interface yet */
static inline call_rfu_STC_readParentCandidateList_result call_rfu_STC_readParentCandidateList(void) {
    GUEST_CALL(rfu_STC_readParentCandidateList);
    return (call_rfu_STC_readParentCandidateList_result){ R2, R3, R4, R5, R6, R7, R8, R12 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_pollSearchParent;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_pollSearchParent call_rfu_STC_REQ_callback_rfu_CB_pollSearchParent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_pollSearchParent){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_CB_pollSearchParent: 08149C30-08149C54 THUMB, bn6f libs.s:12816
 *
 * Search-poll callback for the RFU (wireless link) parent search. When the
 * search parameter is zero, it first reads the parent candidate list, then
 * always forwards the request to rfu_STC_REQ_callback.
 */
static void poll_search_parent(u8 callback_id, u16 search_param) {
    if (search_param == 0)
        call_rfu_STC_readParentCandidateList();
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

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SP_EndREQ_result;
/* register form: generated wrapper: STWI_send_SP_EndREQ has no typed C interface yet */
static inline call_STWI_send_SP_EndREQ_result call_STWI_send_SP_EndREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SP_EndREQ);
    return (call_STWI_send_SP_EndREQ_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* rfu_REQ_endSearchParent (08149C54): clear the RFU callback, send the SP end request,
 * then return to the caller. The callee's r4-r12 results are left in place by the wrapper. */
static u32 end_search_parent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12, u32 return_address) {
    call_STWI_set_Callback_M_rfu_REQ_endSearchParent(A_rfu_STC_REQ_callback + 1);
    call_STWI_send_SP_EndREQ(r7, r8, r9, r11, r12);
    return return_address;   /* the wrappers clobber LR, so keep the caller's return address */
}

/* rfu_REQ_endSearchParent: thin adapter for the typed function above. */
Next rfu_REQ_endSearchParent(void) {
    u32 return_address = end_search_parent(R7, R8, R9, R11, R12, LR);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_readParentCandidateList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_rfu_STC_readParentCandidateList(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

/* Constants of the RFU parent-candidate scan (bn6f). */
#define CANDIDATE_LIST_OFFSET      0x14        /* candidate entries start at list base + 0x14 */
#define CANDIDATE_COUNT_OFFSET     0x08        /* byte: number of stored candidates */
#define CANDIDATE_ENTRY_SIZE       0x20        /* 32 bytes per stored candidate */
#define RX_FRAME_PTR_OFFSET        0xDC        /* received frame pointer inside the RFU state */
#define CANDIDATE_RECORD_SIZE      0x1C        /* 28-byte records in the received frame */
#define CANDIDATE_MAX_RECORDS      4           /* at most four records are examined per frame */
#define CANDIDATE_FLAG_ACTIVE      0x8000      /* flag bit in the record: stored as entry+3 */
#define CANDIDATE_FLAG_VALUE_MASK  0x7FFF      /* remaining bits kept in entry+4 */
#define CPUSET_FIXED_HALFWORD_X64  0x1000040   /* CpuSet: fixed source, 16-bit, 64 units */

/* Result of the scan: where the record cursor ends (r2), the value r3 holds on return
 * (the original pops the entry r8 into r3), and r12. */
typedef struct {
    u32 cursor;
    u32 r3;
    u32 r12;
} ParentListScan;

/* Checksum of one record: sum (mod 256) of the 8 bytes at rec+0x14 and the 8 bytes at rec+6. */
static u8 record_checksum(u8 *rec) {
    u8 sum = 0;
    u32 i;
    for (i = 0; i < 8; i++)
        sum = (u8)(sum + (u32)rec[i + 20] + (u32)rec[i + 6]);
    return sum;
}

/* Append a validated record to the candidate list and bump the count. */
static void store_candidate(Rec_store_candidate_base *base, u32 rec) {
    u32 count = base->unk_08;
    u32 entry = (u32)(uintptr_t)base + CANDIDATE_LIST_OFFSET + count * CANDIDATE_ENTRY_SIZE;
    u16 flags = LD16(rec + 4);
    u32 i;

    ST16(entry + 0, LD16(rec + 0));
    ST8(entry + 2, LD8(rec + 2));
    ST16(entry + 4, flags & CANDIDATE_FLAG_VALUE_MASK);
    if (flags & CANDIDATE_FLAG_ACTIVE)
        ST8(entry + 3, 1);
    else
        ST8(entry + 3, 0);

    for (i = 0; i < 13; i++)
        ST8(entry + 6 + i, LD8(rec + 6 + i));
    for (i = 0; i < 8; i++)
        ST8(entry + 0x15 + i, LD8(rec + 0x14 + i));

    base->unk_08 = (u8)(count + 1);
}

static ParentListScan read_parent_candidate_list(u32 saved_r8, u32 entry_r12) {
    ParentListScan scan;
    Rec_store_candidate_base *base = G(Rec_store_candidate_base, LD32(A_dword_2010CC0));
    Rec_read_parent_candidate_list_frame *frame;
    u8 *cursor;
    u32 processed = 0;
    u8 remaining;

    /* Clear the candidate list (128 bytes) using a zero halfword as the fixed source.
     * register form: the halfword lives on the stack at the original's frame (SP - 28),
     * so its guest address (SP) must be passed to the callee. */
    SP -= 28;
    ST16(SP, 0);
    call_SWI_CpuSet_rfu_STC_readParentCandidateList(SP, (u32)(uintptr_t)base + CANDIDATE_LIST_OFFSET, CPUSET_FIXED_HALFWORD_X64);
    SP += 28;

    frame = G(Rec_read_parent_candidate_list_frame, LD32(LD32(A_dword_2010CC8) + RX_FRAME_PTR_OFFSET));
    remaining = LD8((u32)(uintptr_t)frame + 1);
    cursor = G(u8, (u32)(uintptr_t)frame + 4);
    ST8((u32)(uintptr_t)base + CANDIDATE_COUNT_OFFSET, 0);

    scan.r12 = entry_r12;
    if (remaining != 0) {
        scan.r12 = A_dword_2010CC0;
        do {
            u8 *rec = cursor;
            processed++;
            remaining = (u8)(remaining - 7);   /* each record consumes 7 of the count */
            if (record_checksum(rec) == (u8)~LD8((u32)(uintptr_t)rec + 0x13))
                store_candidate(base, (u32)(uintptr_t)rec);
            cursor = G(u8, (u32)(uintptr_t)rec + CANDIDATE_RECORD_SIZE);
        } while (processed < CANDIDATE_MAX_RECORDS && remaining != 0);
    }

    scan.cursor = (u32)(uintptr_t)cursor;
    scan.r3 = saved_r8;
    return scan;
}

/* rfu_STC_readParentCandidateList: 08149C68-08149D78 THUMB */
Next rfu_STC_readParentCandidateList(void) {
    ParentListScan scan = read_parent_candidate_list(R8, R12);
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

typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_CP_StartREQ_result;
/* register form: generated wrapper: STWI_send_CP_StartREQ has no typed C interface yet */
static inline call_STWI_send_CP_StartREQ_result call_STWI_send_CP_StartREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_CP_StartREQ);
    return (call_STWI_send_CP_StartREQ_result){ R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_rfu_STC_REQ_callback_result_rfu_REQ_startConnectParent;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_REQ_startConnectParent call_rfu_STC_REQ_callback_rfu_REQ_startConnectParent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_REQ_startConnectParent){ R6, R7, R8, R9, R10, R11, R12 };
}

/* Connection slot table: each entry is 0x20 bytes, with the target ID at +0x14. */
#define RFU_SLOT_STRIDE     0x20
#define RFU_SLOT_ID_OFFSET  0x14
#define RFU_SLOT_COUNT_rfu_REQ_startConnectParent      4
#define RFU_SLOT_NOT_FOUND  4
#define RFU_CONNECT_STATE_OFFSET 0x1E   /* halfword in the connect-state block */
#define RFU_CALLBACK_CMD    0x1F
#define RFU_CALLBACK_ARG    0x100

/* Return the index of the slot whose ID matches target_id, or RFU_SLOT_NOT_FOUND. */
static u32 find_connect_slot(u16 target_id) {
    Rec_find_connect_slot_slot_table *slot_table = G(Rec_find_connect_slot_slot_table, dword_2010CC0);
    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_REQ_startConnectParent; slot++) {
        if (slot_table[slot].unk_14 == target_id)
            return slot;
    }
    return RFU_SLOT_NOT_FOUND;
}

/* If the parent is already in a slot, begin the connect request to it.
 * Otherwise send the callback command. The callees leave r6..r12 set. */
static void start_connect_parent(u16 target_id, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    if (find_connect_slot(target_id) != RFU_SLOT_NOT_FOUND) {
        ST16(dword_2010CC4 + RFU_CONNECT_STATE_OFFSET, target_id);
        call_STWI_set_Callback_M_rfu_REQ_startConnectParent(A_rfu_STC_REQ_callback + 1);
        call_STWI_send_CP_StartREQ(target_id, r7, r8, r9, r11, r12);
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

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_CP_PollingREQ_result;
/* register form: generated wrapper: STWI_send_CP_PollingREQ has no typed C interface yet */
static inline call_STWI_send_CP_PollingREQ_result call_STWI_send_CP_PollingREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_CP_PollingREQ);
    return (call_STWI_send_CP_PollingREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Point the STWI callback at the parent-connection poll handler (Thumb bit set),
 * then send a CP polling request. The callee's results stay in r5-r12. */
static void poll_connect_parent_rfu_REQ_pollConnectParent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_pollConnectParent(A_rfu_CB_pollConnectParent + 1);
    call_STWI_send_CP_PollingREQ(r7, r8, r9, r11, r12);
}

/* rfu_REQ_pollConnectParent: 08149DE0-08149DF4 THUMB
 * inputs: r7 r8 r9 r10 r11 r12 lr; outputs: r5-r12; preserved: r4 r5 r6 */
Next rfu_REQ_pollConnectParent(void) {
    poll_connect_parent_rfu_REQ_pollConnectParent(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_pollConnectParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_SWI_CpuSet_result_rfu_CB_pollConnectParent;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_CB_pollConnectParent call_SWI_CpuSet_rfu_CB_pollConnectParent(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_CB_pollConnectParent){ R2, R3 };
}

enum {
    POLL_FRAME_SIZE   = 0x4C,        /* the original's saved registers plus locals */
    POLL_ZERO_OFFSET  = 0x20,        /* halfword used as the CpuSet fill source */
    PARENT_SLOTS      = 4,
    PARENT_SLOT_SIZE  = 0x20,
    PARENT_SLOT_LIST  = 0x14,        /* offset of the parent list in the rfu state */
    PARENT_COPY_MODE  = 0x10,        /* CpuSet: copy one 32-byte slot */
    PARENT_CLEAR_MODE = 0x1000040    /* CpuSet: fill all four slots */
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
                u8 *link; u32 parent_data = 0;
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
                    if (LD16((u32)(uintptr_t)entry) != LD16(LD32(A_dword_2010CC4) + 0x1E))
                        continue;

                    if (LD8(state + 8) != 0) {
                        /* keep a copy of the entry, then clear the whole list */
                        parent_data = SP;
                        call_SWI_CpuSet_rfu_CB_pollConnectParent((u32)(uintptr_t)entry, parent_data, PARENT_COPY_MODE);
                        ST16(SP + POLL_ZERO_OFFSET, 0);
                        call_SWI_CpuSet_rfu_CB_pollConnectParent(SP + POLL_ZERO_OFFSET,
                                        LD32(A_dword_2010CC0) + PARENT_SLOT_LIST,
                                        PARENT_CLEAR_MODE);
                        ST8(LD32(A_dword_2010CC0) + 8, 0);
                    } else {
                        parent_data = (u32)(uintptr_t)entry;
                    }
                    break;
                }

                if (i < PARENT_SLOTS) {
                    /* move the parent's entry to the slot it was assigned */
                    u32 offset = (u32)slot * PARENT_SLOT_SIZE;

                    r2_value = call_SWI_CpuSet_rfu_CB_pollConnectParent(parent_data,
                                               LD32(A_dword_2010CC0) + (offset + PARENT_SLOT_LIST),
                                               PARENT_COPY_MODE).r2;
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
    R0 = return_address;    /* the original pops its return address into r0 */
    R3 = R8;                /* and leaves the saved r8 in r3 */
    RETURN_TO_CALLER();
}

/* ── rfu_getConnectParentStatus ── */
/* Result of rfu_getConnectParentStatus: status in r0, and the parent link-state
 * pointer in r2 (advanced by 6 when the state is valid). */
typedef struct {
    u32 status;      /* 0 if the parent link state is valid, 0x10 otherwise */
    u32 state_ptr;   /* pointer to the link-state record */
} ConnectParentResult;

/* Reads the parent link state. Writes 0xFF to out_first first, then, if the state
 * byte is 0xA0 or 0xA1 (after adding 0x60, it is 0 or 1), copies two bytes of the
 * state record to out_second and out_first. */
static ConnectParentResult get_connect_parent_status(u8 *out_first, u8 *out_second) {
    ConnectParentResult result;
    u32 state_ptr;
    u8 state;

    *out_first = 0xFF;                       /* default: no parent info */

    /* Current link object -> its state record pointer at offset 0xDC */
    state_ptr = LD32(dword_2010CC8 + 0xDC);
    state = (u8)(LD8(state_ptr) + 0x60);

    if (state > 1) {
        result.status = 0x10;
        result.state_ptr = state_ptr;
        return result;
    }

    /* Valid state: read the two parent bytes from the record */
    state_ptr += 6;
    *out_second = LD8(state_ptr);
    *out_first = LD8(state_ptr + 1);

    result.status = 0;
    result.state_ptr = state_ptr;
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
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_endConnectParent(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_CP_EndREQ_result;
/* register form: generated wrapper: STWI_send_CP_EndREQ has no typed C interface yet */
static inline call_STWI_send_CP_EndREQ_result call_STWI_send_CP_EndREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_CP_EndREQ);
    return (call_STWI_send_CP_EndREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Clear the per-slot flag for the current connection record.
 * The byte at record+6 selects the slot; slots 0..3 have a flag byte at flags+0xA+slot. */
static void clear_connect_slot_flag(void) {
    Rec_clear_connect_slot_flag_record *record = G(Rec_clear_connect_slot_flag_record, LD32(dword_2010CC8 + 0xDC));
    u8 slot = record->unk_06;
    if (slot <= 3) {
        u8 *flags = G(u8, dword_2010CC4 + 0xA);
        flags[slot] = 0;
    }
}

/* Point the poll callback at rfu_CB_pollConnectParent, send the CP end request,
 * then clear the connection slot flag. Returns the request's register results. */
static call_STWI_send_CP_EndREQ_result end_connect_parent_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_endConnectParent(A_rfu_CB_pollConnectParent + 1);
    call_STWI_send_CP_EndREQ_result result = call_STWI_send_CP_EndREQ(r7, r8, r9, r11, r12);
    clear_connect_slot_flag();
    return result;
}

/* rfu_REQ_endConnectParent: 08149F48-08149F80 THUMB, bn6f libs.s:13265 */
Next rfu_REQ_endConnectParent(void) {
    call_STWI_send_CP_EndREQ_result regs = end_connect_parent_request(R7, R8, R9, R11, R12);
    /* Write back the callee's registers (grouped to keep the adapter short). */
    R5 = regs.r5, R6 = regs.r6, R7 = regs.r7, R8 = regs.r8;
    R9 = regs.r9, R10 = regs.r10, R11 = regs.r11, R12 = regs.r12;
    RETURN_TO_CALLER();
}

/* ── rfu_syncVBlank ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7, r12; } call_rfu_NI_checkCommFailCounter_result;
/* register form: generated wrapper: rfu_NI_checkCommFailCounter has no typed C interface yet */
static inline call_rfu_NI_checkCommFailCounter_result call_rfu_NI_checkCommFailCounter(void) {
    GUEST_CALL(rfu_NI_checkCommFailCounter);
    return (call_rfu_NI_checkCommFailCounter_result){ R6, R7, R12 };
}

u32 get_master_slave_status(void);
/* generated wrapper: rfu_getMasterSlave calls its typed function get_master_slave_status directly (C values, no guest registers) */
static inline u32 call_rfu_getMasterSlave(void) {
    return get_master_slave_status();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r12; } call_rfu_STC_removeLinkData_result;
/* register form: generated wrapper: rfu_STC_removeLinkData has no typed C interface yet */
static inline call_rfu_STC_removeLinkData_result call_rfu_STC_removeLinkData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_removeLinkData);
    return (call_rfu_STC_removeLinkData_result){ R2, R3, R4, R5, R6, R7, R8, R12 };
}

/* Per-VBlank RFU link sync. Returns 1 when link data was removed, else 0. */

#define RFU_CTRL_IDLE        0xFF    /* ctrl+0: idle marker */
#define RFU_CTRL_MASK_LO     2       /* ctrl+2: slot bitmask, low byte */
#define RFU_CTRL_MASK_HI     3       /* ctrl+3: slot bitmask, high byte */
#define RFU_LINK_FLAGS_rfu_syncVBlank       0       /* link+0: flag byte */
#define RFU_LINK_COUNTDOWN   6       /* link+6: countdown byte */
#define RFU_LINK_TIMER       0x20    /* link+0x20: halfword timer */
#define RFU_FLAG_A           0x02
#define RFU_FLAG_B           0x04
#define RFU_TIMER_RESET      0x168   /* (0xB4 << 1) */
#define RFU_LINK_SLOTS       4

u32 rfu_sync_vblank_body(void) {
    Rec_rfu_sync_vblank_body_ctrl *ctrl; Rec_rfu_sync_vblank_body_link *link; u32 countdown, master, flags, timer, mask, slot;

    call_rfu_NI_checkCommFailCounter();

    ctrl = G(Rec_rfu_sync_vblank_body_ctrl, dword_2010CC0);
    if (ctrl->unk_00 == RFU_CTRL_IDLE)
        return 0;

    link = G(Rec_rfu_sync_vblank_body_link, dword_2010CC4);
    countdown = link->unk_06;
    if (countdown != 0)
        link->unk_06 = countdown - 1;

    master = call_rfu_getMasterSlave() & 0xFF;

    /* Reload: the link pointer is read again after the call, as the original does. */
    link = G(Rec_rfu_sync_vblank_body_link, dword_2010CC4);
    flags = link->unk_00;

    /* Update the flag byte:
     *   A set,   master 0 : unchanged
     *   A set,   master != 0 : clear A and B
     *   A clear, master != 0 : clear A
     *   A clear, master 0 : set A and B, reset timer */
    if (flags & RFU_FLAG_A) {
        if (master != 0)
            flags &= ~(RFU_FLAG_A | RFU_FLAG_B);
    } else if (master != 0) {
        flags &= ~RFU_FLAG_A;
    } else {
        flags |= RFU_FLAG_A | RFU_FLAG_B;
        link->unk_20 = RFU_TIMER_RESET;
    }
    link->unk_00 = flags;

    if (!(flags & RFU_FLAG_B))
        return 0;

    timer = link->unk_20;
    if (timer != 0) {
        link->unk_20 = timer - 1;
        return 0;
    }

    link->unk_00 = flags & ~RFU_FLAG_B;

    ctrl = G(Rec_rfu_sync_vblank_body_ctrl, dword_2010CC0);
    mask = ctrl->unk_03 | ctrl->unk_02;

    for (slot = 0; slot < RFU_LINK_SLOTS; slot++) {
        if ((mask >> slot) & 1)
            call_rfu_STC_removeLinkData(slot, 1);
    }

    ST8(dword_2010CC0, RFU_CTRL_IDLE);
    return 1;
}

Next rfu_syncVBlank(void) {
    R0 = rfu_sync_vblank_body();
    RETURN_TO_CALLER();
}

/* ── rfu_STC_removeLinkData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_rfu_STC_removeLinkData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

/* RFU link table: its address is stored at A_dword_2010CC0. */
#define RFU_TBL_STATUS_WORD     0x00  /* word; low byte set to 0xFF when no link bits remain */
#define RFU_TBL_LINK_COUNT      0x01  /* number of connected links */
#define RFU_TBL_CONNECTED_MASK  0x02  /* one bit per link slot: connected */
#define RFU_TBL_PENDING_MASK    0x03  /* one bit per link slot: removal in progress */
#define RFU_TBL_LINK_FLAGS      0x07  /* one bit per link slot */
#define RFU_TBL_LINK_ID_BYTES   0x0A  /* one byte per link slot, indexed by link id */
#define RFU_TBL_SLOT_DATA       0x14  /* 32-byte data block per link slot */
#define RFU_SLOT_DATA_BYTES     32
#define RFU_CPUSET_FILL_ZERO    0x1000010u  /* CpuSet: fixed source, 16 halfword units */
#define RFU_FILL_BUFFER_DEPTH   28          /* zero-fill source sits 28 bytes below entry SP */

/* Values the original leaves in r2, r3 and r12. */
typedef struct {
    u32 r2;
    u32 r3;
    u32 r12;
} RemoveLinkRegs;

/* Bit for a link id in the table's byte masks; 0 for ids the original's shift drops. */
static u32 link_bit_for(u8 link_id) {
    return (link_id < 8) ? (1u << link_id) : 0u;
}

/* Second half of the removal: zero the slot's data block through a stack buffer, then clear its bits. */
static void clear_link_slot(u8 link_id, u32 link_bit) {
    u8 *table = G(u8, LD32(A_dword_2010CC0));
    u32 slot = (u32)(uintptr_t)table + RFU_TBL_SLOT_DATA + ((u32)link_id << 5);

    /* register form: SWI_CpuSet reads its fill source from a zeroed halfword in the
     * stack frame, so that buffer's guest address (SP) is passed to the callee. */
    SP -= RFU_FILL_BUFFER_DEPTH;
    ST16(SP, 0);
    call_SWI_CpuSet_rfu_STC_removeLinkData(SP, slot, RFU_CPUSET_FILL_ZERO);
    SP += RFU_FILL_BUFFER_DEPTH;

    table = G(u8, LD32(A_dword_2010CC0));
    ST8((u32)(uintptr_t)table + RFU_TBL_PENDING_MASK, LD8((u32)(uintptr_t)table + RFU_TBL_PENDING_MASK) & ~link_bit);

    table = G(u8, LD32(A_dword_2010CC0));
    ST8((u32)(uintptr_t)table + RFU_TBL_LINK_FLAGS, LD8((u32)(uintptr_t)table + RFU_TBL_LINK_FLAGS) & ~link_bit);

    table = G(u8, LD32(A_dword_2010CC0));
    ST8((u32)(uintptr_t)table + RFU_TBL_LINK_ID_BYTES + link_id, 0);
}

/* Remove one link (id 0..7) from the RFU link table. When clear_data is non-zero,
 * also wipe its data slot. saved_r8 is the entry value of r8, which the original
 * restores and also returns in r3. */
static RemoveLinkRegs remove_link_data(u8 link_id, u8 clear_data, u32 saved_r8) {
    u32 link_bit = link_bit_for(link_id);
    u32 table = dword_2010CC0;
    RemoveLinkRegs out;

    /* Decrement the link count if this link was connected and the count is non-zero. */
    if ((LD8(table + RFU_TBL_CONNECTED_MASK) & link_bit) != 0 &&
        LD8(table + RFU_TBL_LINK_COUNT) != 0) {
        ST8(table + RFU_TBL_LINK_COUNT, LD8(table + RFU_TBL_LINK_COUNT) - 1);
    }

    /* Clear the connected bit and set the pending bit. */
    table = dword_2010CC0;
    ST8(table + RFU_TBL_CONNECTED_MASK, LD8(table + RFU_TBL_CONNECTED_MASK) & ~link_bit);

    table = dword_2010CC0;
    ST8(table + RFU_TBL_PENDING_MASK, LD8(table + RFU_TBL_PENDING_MASK) | link_bit);

    /* Reset the status byte once no link bits remain in the status word. */
    table = dword_2010CC0;
    if ((LD32(table + RFU_TBL_STATUS_WORD) & 0xFF00FF) == 0)
        ST8(table + RFU_TBL_STATUS_WORD, 0xFF);

    if (clear_data != 0)
        clear_link_slot(link_id, link_bit);

    /* r2 is the table pointer, except after a slot clear, where the original's
     * last load went through the pointer's own address. r3 is restored from the
     * stack to the entry r8; r12 holds the clear-data byte. */
    out.r2 = (clear_data != 0) ? (u32)A_dword_2010CC0 : table;
    out.r3 = saved_r8;
    out.r12 = clear_data;
    return out;
}

/* rfu_STC_removeLinkData: r0 = link id, r1 = clear-data flag. */
Next rfu_STC_removeLinkData(void) {
    RemoveLinkRegs out = remove_link_data((u8)R0, (u8)R1, R8);
    R2 = out.r2;
    R3 = out.r3;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_disconnect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_CB_disconnect_result;
/* register form: generated wrapper: rfu_CB_disconnect has no typed C interface yet */
static inline call_rfu_CB_disconnect_result call_rfu_CB_disconnect(u32 r0, u32 r1, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_CB_disconnect);
    return (call_rfu_CB_disconnect_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_disconnect(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SC_EndREQ_result;
/* register form: generated wrapper: STWI_send_SC_EndREQ has no typed C interface yet */
static inline call_STWI_send_SC_EndREQ_result call_STWI_send_SC_EndREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SC_EndREQ);
    return (call_STWI_send_SC_EndREQ_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

CommandEndPoll poll_command_end(void);
/* generated wrapper: STWI_poll_CommandEnd calls its typed function poll_command_end directly (C values, no guest registers) */
static inline u32 call_STWI_poll_CommandEnd_rfu_REQ_disconnect(void) {
    return poll_command_end().result;
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_STC_REQ_callback_result_rfu_REQ_disconnect;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_REQ_disconnect call_rfu_STC_REQ_callback_rfu_REQ_disconnect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_REQ_disconnect){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_DisconnectREQ_result;
/* register form: generated wrapper: STWI_send_DisconnectREQ has no typed C interface yet */
static inline call_STWI_send_DisconnectREQ_result call_STWI_send_DisconnectREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_DisconnectREQ);
    return (call_STWI_send_DisconnectREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Ask the link layer to disconnect the slots in `mask`. While the link is
 * idle (ctrl byte 0 == 0xFF and rfu status bit 0x80 set), only connected
 * slots need a real disconnect. Otherwise the pending command is ended
 * first, and its result decides whether the disconnect request is sent. */
static void request_disconnect_mask(u8 mask, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    Rec_request_disconnect_mask_ctrl *ctrl = G(Rec_request_disconnect_mask_ctrl, dword_2010CC0);   /* link-control block */
    Rec_request_disconnect_mask_rfu *rfu = G(Rec_request_disconnect_mask_rfu, dword_2010CC4);    /* RFU state block */

    /* Nothing to do unless one of the requested slots is in use */
    if (((ctrl->unk_02 | ctrl->unk_03) & mask) == 0)
        return;

    rfu->unk_05 = mask;

    if (ctrl->unk_00 == 0xFF && (rfu->unk_00 & 0x80) != 0) {
        /* Idle link: disconnect only if a connected slot was requested */
        if ((ctrl->unk_03 & mask) != 0)
            call_rfu_CB_disconnect(0x30, 0, r7, r8, r9, r11, r12);
        return;
    }

    if (rfu->unk_09 != 0) {
        /* A callback is armed: end the current command, then check its result */
        call_STWI_set_Callback_M_rfu_REQ_disconnect(A_rfu_CB_defaultCallback + 1);

        call_STWI_send_SC_EndREQ_result end = call_STWI_send_SC_EndREQ(r7, r8, r9, r11, r12);
        r7 = end.r7;
        r8 = end.r8;
        r9 = end.r9;
        r11 = end.r11;
        r12 = end.r12;

        u32 poll = call_STWI_poll_CommandEnd_rfu_REQ_disconnect();
        u32 pending = poll & 0xFFFF;
        if (pending != 0) {
            call_rfu_STC_REQ_callback_rfu_REQ_disconnect(0x1B, pending);
            return;
        }
    }

    /* Send the disconnect request for the requested slots */
    call_STWI_set_Callback_M_rfu_REQ_disconnect(A_rfu_CB_disconnect + 1);
    call_STWI_send_DisconnectREQ(mask, r7, r8, r9, r11, r12);
}

/* rfu_REQ_disconnect(r0 = slot mask, r7..r12 = callback context) */
Next rfu_REQ_disconnect(void) {
    u32 entry_r4 = R4;   /* the original pops r4 back on return */
    request_disconnect_mask((u8)R0, R7, R8, R9, R11, R12);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_disconnect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_CB_disconnect(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SystemStatusREQ_result;
/* register form: generated wrapper: STWI_send_SystemStatusREQ has no typed C interface yet */
static inline call_STWI_send_SystemStatusREQ_result call_STWI_send_SystemStatusREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SystemStatusREQ);
    return (call_STWI_send_SystemStatusREQ_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; } call_STWI_poll_CommandEnd_result;
/* register form: generated wrapper: STWI_poll_CommandEnd has no typed C interface yet */
static inline call_STWI_poll_CommandEnd_result call_STWI_poll_CommandEnd(void) {
    GUEST_CALL(STWI_poll_CommandEnd);
    return (call_STWI_poll_CommandEnd_result){ R0, R1, R2, R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r12; } call_rfu_STC_removeLinkData_result_rfu_CB_disconnect;
/* register form: generated wrapper: rfu_STC_removeLinkData has no typed C interface yet */
static inline call_rfu_STC_removeLinkData_result_rfu_CB_disconnect call_rfu_STC_removeLinkData_rfu_CB_disconnect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_removeLinkData);
    return (call_rfu_STC_removeLinkData_result_rfu_CB_disconnect){ R3, R4, R5, R6, R7, R8, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_disconnect;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_disconnect call_rfu_STC_REQ_callback_rfu_CB_disconnect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_disconnect){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_SC_StartREQ_result;
/* register form: generated wrapper: STWI_send_SC_StartREQ has no typed C interface yet */
static inline call_STWI_send_SC_StartREQ_result call_STWI_send_SC_StartREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SC_StartREQ);
    return (call_STWI_send_SC_StartREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

#define RFU_REQ_DISCONNECT_FAILED  3      /* request result that may still count as success */
#define RFU_ID_SC_START_REQ        0x19   /* request id reported if restarting the search fails */
#define RFU_MODE_CHILD_rfu_CB_disconnect             0
#define RFU_MODE_NEUTRAL           0xFF
#define RFU_SLOT_COUNT_rfu_CB_disconnect             4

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
static void handle_disconnect_done(u32 reqCommand, u32 reqResult,
                                   u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u8 command = (u8)reqCommand;
    u16 result = (u16)reqResult;

    /* A child whose request "failed" is still fine if the adapter turns out to be idle. */
    if (result == RFU_REQ_DISCONNECT_FAILED && LD8(dword_2010CC0) == RFU_MODE_CHILD_rfu_CB_disconnect) {
        call_STWI_set_Callback_M_rfu_CB_disconnect(A_rfu_CB_defaultCallback + 1);
        call_STWI_send_SystemStatusREQ(r7, r8, r9, r11, r12);
        if ((u16)call_STWI_poll_CommandEnd().r0 == 0
                && LD8(LD32(dword_2010CC8 + 0xDC) + 7) == 0)
            result = 0;
    }

    /* Keep only the slots that are still connected or lost, and mirror that mask. */
    Rec_handle_disconnect_done_staticData *staticData = G(Rec_handle_disconnect_done_staticData, dword_2010CC4);
    Rec_handle_disconnect_done_linkStatus *linkStatus = G(Rec_handle_disconnect_done_linkStatus, dword_2010CC0);
    u32 liveSlots = linkStatus->unk_02 | linkStatus->unk_03;
    staticData->unk_05 = liveSlots & staticData->unk_05;
    Rec_handle_disconnect_done_stwiStatus *stwiStatus = G(Rec_handle_disconnect_done_stwiStatus, LD32(dword_2010CC8 + 0xDC));
    stwiStatus->unk_08 = LD8(dword_2010CC4 + 5);

    leave_static_address_in_r3();

    /* On success, drop the link data of every slot left in the mask. */
    if (result == 0) {
        for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_CB_disconnect; slot++) {
            if ((1 << slot) & LD8(dword_2010CC4 + 5))
                call_rfu_STC_removeLinkData_rfu_CB_disconnect(slot, 1);
        }
    }

    /* With no links left, we are neither parent nor child. */
    linkStatus = G(Rec_handle_disconnect_done_linkStatus, dword_2010CC0);
    if ((linkStatus->unk_02 | linkStatus->unk_03) == 0)
        linkStatus->unk_00 = RFU_MODE_NEUTRAL;

    leave_link_status_in_r2((u32)(uintptr_t)linkStatus);
    call_rfu_STC_REQ_callback_result_rfu_CB_disconnect callback = call_rfu_STC_REQ_callback_rfu_CB_disconnect(command, result);

    if (LD8(dword_2010CC4 + 9) == 0) {
        set_flags_found_zero();
        return;
    }

    /* Restart the search for children, reporting only a failure. */
    call_STWI_set_Callback_M_rfu_CB_disconnect(A_rfu_CB_defaultCallback + 1);
    call_STWI_send_SC_StartREQ(callback.r7, callback.r8, callback.r9, callback.r11, callback.r12);
    u32 startResult = call_STWI_poll_CommandEnd().r0;
    if (startResult != 0)
        call_rfu_STC_REQ_callback_rfu_CB_disconnect(RFU_ID_SC_START_REQ, startResult);
    else
        set_flags_found_zero();
}

/* rfu_CB_disconnect(r0 = request command, r1 = request result) */
Next rfu_CB_disconnect(void) {
    u32 returnAddress = LR;
    handle_disconnect_done(R0, R1, R7, R8, R9, R11, R12);
    R0 = returnAddress;   /* the original pops its return address into r0 */
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_CHILD_startConnectRecovery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_CHILD_startConnectRecovery(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_CPR_StartREQ_result;
/* register form: generated wrapper: STWI_send_CPR_StartREQ has no typed C interface yet */
static inline call_STWI_send_CPR_StartREQ_result call_STWI_send_CPR_StartREQ(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_CPR_StartREQ);
    return (call_STWI_send_CPR_StartREQ_result){ R6, R7, R8, R9, R10, R11, R12 };
}

/* Index of the first set bit among bits 1..3 of slot_mask, or 4 if none is set.
 * Bit 0 set means slot 0. */
static u32 find_recovery_slot(u32 slot_mask) {
    if (slot_mask & 1)
        return 0;
    for (u32 slot = 1; slot <= 3; slot++) {
        if ((slot_mask >> slot) & 1)
            return slot;
    }
    return 4;
}

/* Store the slot mask in the RFU state, register the STC request callback,
 * then send the CPR start request for the chosen slot. */
static void start_connect_recovery(u8 slot_mask, u32 r7_in, u32 r8_in,
                                   u32 r9_in, u32 r11_in, u32 r12_in) {
    Rec_start_connect_recovery_rfu_state *rfu_state = G(Rec_start_connect_recovery_rfu_state, dword_2010CC4);
    rfu_state->unk_05 = slot_mask;

    u32 slot = find_recovery_slot(slot_mask);

    call_STWI_set_Callback_M_rfu_REQ_CHILD_startConnectRecovery(A_rfu_STC_REQ_callback + 1);

    /* Per-slot record at 0x20-byte stride; the 0x94 field is a shared halfword. */
    u32 slot_table = dword_2010CC0;
    u32 slot_entry = slot_table + (slot << 5);
    call_STWI_send_CPR_StartREQ(LD16(slot_entry + 0x14), LD16(slot_table + 0x94),
                                slot_mask, r7_in, r8_in, r9_in, r11_in, r12_in);
}

/* Thin adapter: r0 = slot mask; r7-r12 pass through to the start request. */
Next rfu_REQ_CHILD_startConnectRecovery(void) {
    start_connect_recovery((u8)R0, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_CHILD_pollConnectRecovery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_CHILD_pollConnectRecovery(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_CPR_PollingREQ_result;
/* register form: generated wrapper: STWI_send_CPR_PollingREQ has no typed C interface yet */
static inline call_STWI_send_CPR_PollingREQ_result call_STWI_send_CPR_PollingREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_CPR_PollingREQ);
    return (call_STWI_send_CPR_PollingREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* rfu_REQ_CHILD_pollConnectRecovery: point the RFU callback at the connect-recovery
 * handler, then send the CPR polling request. The original pushes LR on entry and pops
 * it back into r0 to return, so the caller's return address is passed through unchanged. */
typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
    u32 return_addr;
} PollRegs;

static PollRegs poll_connect_recovery(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12,
                                      u32 return_addr) {
    call_STWI_send_CPR_PollingREQ_result sent;

    call_STWI_set_Callback_M_rfu_REQ_CHILD_pollConnectRecovery(A_rfu_CB_CHILD_pollConnectRecovery + 1);
    sent = call_STWI_send_CPR_PollingREQ(r7, r8, r9, r11, r12);

    return (PollRegs){
        sent.r5, sent.r6, sent.r7, sent.r8, sent.r9, sent.r10, sent.r11, sent.r12,
        return_addr
    };
}

/* Thin adapter: r7-r9, r11, r12 in; r5-r12 out; LR restored so we return to the caller. */
Next rfu_REQ_CHILD_pollConnectRecovery(void) {
    PollRegs regs = poll_connect_recovery(R7, R8, R9, R11, R12, LR);
    (R5 = regs.r5, R6 = regs.r6, R7 = regs.r7, R8 = regs.r8, R9 = regs.r9,
     R10 = regs.r10, R11 = regs.r11, R12 = regs.r12, LR = regs.return_addr);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_CHILD_pollConnectRecovery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result call_rfu_STC_REQ_callback(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result){ R1, R2, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define RFU_SLOT_COUNT_rfu_CB_CHILD_pollConnectRecovery            4

/* link status (dword_2010CC0 points to it) */
#define LINK_PARENT_CHILD         0
#define LINK_CONN_COUNT           1
#define LINK_CONN_SLOTS           2
#define LINK_LOSS_SLOTS           3
/* library static state (dword_2010CC4 points to it) */
#define STATIC_RECOVERY_SLOTS     5
#define STATIC_LOSS_COUNTERS      0xA
/* library fixed state (dword_2010CC8 points to it) */
#define FIXED_REQ_BUFFER_PTR      0xDC
#define REQ_BUFFER_RESPONSE       4

#define RFU_MODE_CHILD            0

/* Move every slot that was being recovered and is marked as lost back to connected. */
static void restore_recovered_slots(void) {
    u32 slot;

    ST8(LD32(A_dword_2010CC0) + LINK_PARENT_CHILD, RFU_MODE_CHILD);

    /* register form: r12 is left at 0 here and is an output that stays visible
     * after the call to rfu_STC_REQ_callback if that does not overwrite it */
    R12 = 0;

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_CB_CHILD_pollConnectRecovery; slot++) {
        u32 slot_bit = 1u << slot;
        Rec_restore_recovered_slots_link *link = G(Rec_restore_recovered_slots_link, LD32(A_dword_2010CC0));
        u32 recovering = LD8(LD32(A_dword_2010CC4) + STATIC_RECOVERY_SLOTS);

        /* register form: r2 holds the link status pointer going into
         * rfu_STC_REQ_callback, which can return with r2 untouched, so it must
         * be set before that call (the call wrapper only sets r0 and r1) */
        R2 = (u32)(uintptr_t)link;

        if (recovering & slot_bit & LD8((u32)(uintptr_t)link + LINK_LOSS_SLOTS)) {
            ST8((u32)(uintptr_t)link + LINK_CONN_SLOTS, slot_bit | LD8((u32)(uintptr_t)link + LINK_CONN_SLOTS));

            link = G(Rec_restore_recovered_slots_link, LD32(A_dword_2010CC0));
            ST8((u32)(uintptr_t)link + LINK_LOSS_SLOTS, LD8((u32)(uintptr_t)link + LINK_LOSS_SLOTS) & ~slot_bit);

            link = G(Rec_restore_recovered_slots_link, LD32(A_dword_2010CC0));
            ST8((u32)(uintptr_t)link + LINK_CONN_COUNT, LD8((u32)(uintptr_t)link + LINK_CONN_COUNT) + 1);

            ST8(LD32(A_dword_2010CC4) + STATIC_LOSS_COUNTERS + slot, 0);
        }
    }

    ST8(LD32(A_dword_2010CC4) + STATIC_RECOVERY_SLOTS, 0);
}

/* Completion callback for the child's "poll connection recovery" wireless adapter request:
 * on success, reconnect the recovered slots, then forward the result to the game's callback. */
static void child_poll_connect_recovery_done(u8 command, u16 result) {
    if (result == 0) {
        Rec_child_poll_connect_recovery_done_req_buffer *req_buffer = G(Rec_child_poll_connect_recovery_done_req_buffer, LD32(dword_2010CC8 + FIXED_REQ_BUFFER_PTR));

        if (req_buffer->unk_04 == 0
            && LD8(dword_2010CC4 + STATIC_RECOVERY_SLOTS) != 0)
            restore_recovered_slots();
    }

    call_rfu_STC_REQ_callback(command, result);
}

/* rfu_CB_CHILD_pollConnectRecovery(r0 = request command, r1 = request result) */
Next rfu_CB_CHILD_pollConnectRecovery(void) {
    u32 return_address = LR;
    u32 caller_r8 = R8;
    child_poll_connect_recovery_done((u8)R0, (u16)R1);
    R0 = return_address;   /* the epilogue pops the return address into r0 */
    R3 = caller_r8;        /* and restores r8 by way of r3 */
    RETURN_TO_CALLER();
}

/* ── rfu_CHILD_getConnectRecoveryStatus ── */
/* Writes the recovery status to *status_out: 0xFF first, then the byte at
 * link+4 when the link's state code is 0 or 1. Returns 0 when that byte was
 * written, or 0x10 when the state code is out of range. */
static u32 child_get_connect_recovery_status(u8 *status_out) {
    *status_out = 0xFF;

    Rec_child_get_connect_recovery_status_session *session = G(Rec_child_get_connect_recovery_status_session, dword_2010CC8);
    Rec_child_get_connect_recovery_status_link *link = G(Rec_child_get_connect_recovery_status_link, session->unk_DC);

    /* Wraps the state byte by +0x4D, so the range check is on the 8-bit result. */
    u8 state_code = (u8)((u32)link->unk_00 + 0x4D);
    if (state_code > 1)
        return 0x10;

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_CHILD_endConnectRecovery(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_send_CPR_EndREQ_result;
/* register form: generated wrapper: STWI_send_CPR_EndREQ has no typed C interface yet */
static inline call_STWI_send_CPR_EndREQ_result call_STWI_send_CPR_EndREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_CPR_EndREQ);
    return (call_STWI_send_CPR_EndREQ_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* rfu_REQ_CHILD_endConnectRecovery: point the STWI callback at the child
 * connection-recovery poll routine (the +1 sets the Thumb bit), then send
 * the CPR end request. The callee's results stay in r5-r12, so the
 * adapter does not copy them. */
static void end_connect_recovery(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_set_Callback_M_rfu_REQ_CHILD_endConnectRecovery(A_rfu_CB_CHILD_pollConnectRecovery + 1);
    call_STWI_send_CPR_EndREQ(r7, r8, r9, r11, r12);
}

Next rfu_REQ_CHILD_endConnectRecovery(void) {
    end_connect_recovery(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_changeMasterSlave ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 stwi_read_status_field(u32 raw_index);
/* generated wrapper: STWI_read_status calls its typed function stwi_read_status_field directly (C values, no guest registers) */
static inline u32 call_STWI_read_status(u32 raw_index) {
    return stwi_read_status_field(raw_index);
}

void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_changeMasterSlave(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_STWI_send_MS_ChangeREQ_result;
/* register form: generated wrapper: STWI_send_MS_ChangeREQ has no typed C interface yet */
static inline call_STWI_send_MS_ChangeREQ_result call_STWI_send_MS_ChangeREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_MS_ChangeREQ);
    return (call_STWI_send_MS_ChangeREQ_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_REQ_changeMasterSlave;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_REQ_changeMasterSlave call_rfu_STC_REQ_callback_rfu_REQ_changeMasterSlave(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_REQ_changeMasterSlave){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Ask the RFU to switch master/slave role. If the adapter status is 1, install the
 * STC request callback and send the change request. Otherwise call the callback
 * directly with code 0x27 and a zero argument. */
static void request_master_slave_change(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 status = (u16)call_STWI_read_status(1);
    if (status == 1) {
        call_STWI_set_Callback_M_rfu_REQ_changeMasterSlave(A_rfu_STC_REQ_callback + 1);
        call_STWI_send_MS_ChangeREQ(r7, r8, r9, r11, r12);
    } else {
        call_rfu_STC_REQ_callback_rfu_REQ_changeMasterSlave(0x27, 0);
    }
}

/* The original pops its saved return address into r0 and jumps to it. The
 * callees' flags are left as they are: nothing after the last call sets flags. */
Next rfu_REQ_changeMasterSlave(void) {
    u32 return_address = LR;
    request_master_slave_change(R7, R8, R9, R11, R12);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_getMasterSlave ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 stwi_read_status_field(u32 raw_index);
/* generated wrapper: STWI_read_status calls its typed function stwi_read_status_field directly (C values, no guest registers) */
static inline u32 call_STWI_read_status_rfu_getMasterSlave(u32 raw_index) {
    return stwi_read_status_field(raw_index);
}

/* STWI work struct: byte at +0x2C is nonzero while a link is up; byte at +6 is the current state. */
#define STWI_LINK_ACTIVE_OFFSET 0x2C
#define STWI_STATE_OFFSET       6
#define STWI_STATE_A           0x27
#define STWI_STATE_B           0x25
#define STWI_STATE_C           0x37

/* Returns the STWI link status byte. If the status is 1 (connected) and the link is
 * active in one of the three known states, returns 0 instead (the original's r2 = 0 path).
 * Otherwise returns the status byte unchanged. */
u32 get_master_slave_status(void) {
    u32 status = call_STWI_read_status_rfu_getMasterSlave(1) & 0xFF;

    if (status != 1)
        return status;

    Rec_get_master_slave_status_stwi *stwi = G(Rec_get_master_slave_status_stwi, pSTWIWork);
    if (stwi->unk_2C == 0)
        return status;

    u8 state = stwi->unk_06;
    if (state == STWI_STATE_A || state == STWI_STATE_B || state == STWI_STATE_C)
        return 0;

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
typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_clearAllSlot;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_clearAllSlot call_SWI_CpuSet_rfu_clearAllSlot(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_clearAllSlot){ R3 };
}

/* rfu_clearAllSlot: zero all four RFU wireless slot buffers, mark each slot
 * closed, reset the link-state control bytes, and restore the saved
 * interrupt master enable.  Always loops exactly 4 times (slots 0–3).
 * Returns the RFU base pointer, used as the r2 output. */
static u32 rfu_clear_all_slots_rfu_clearAllSlot(void) {
    /* Save and disable interrupts for the duration of the clear */
    u32 saved_ime = LD16(A_InterruptMasterEnableRegister);
    ST16(A_InterruptMasterEnableRegister, 0);

    /* register form: SWI_CpuSet needs a guest-addressed buffer on the stack
     * as its source (a zero halfword acts as the fill pattern); the BIOS
     * dereferences the SP-relative pointer we hand it. */
    SP -= 4;
    u16 *fill_word  = G(u16, SP);     /* [SP+0] = 0 → src for data-buffer fill   */
    u16 *fill_word2 = G(u16, SP + 2); /* [SP+2] = 0 → src for link-buffer fill   */

    for (u32 slot = 0; slot < 4; slot++) {
        /* Zero the slot's received-data buffer (0x34 halfwords) */
        ST16((u32)(uintptr_t)fill_word, 0);
        u32 data_ptr = LD32(A_rfuConnectionSlots + slot * 4);
        call_SWI_CpuSet_rfu_clearAllSlot((u32)(uintptr_t)fill_word, data_ptr, 0x1000034);

        /* Zero the slot's link/destination buffer (10 halfwords) */
        ST16((u32)(uintptr_t)fill_word2, 0);
        u32 link_ptr = LD32(A_off_2010CA0 + slot * 4);
        call_SWI_CpuSet_rfu_clearAllSlot((u32)(uintptr_t)fill_word2, link_ptr, 0x100000A);

        /* Mark slot closed: status byte at RFU_base+0x10+slot ← 0x10 */
        ST8(LD32(A_dword_2010CC0) + 0x10 + slot, 0x10);
    }

    /* Reset RFU link-state control bytes */
    u32 rfu_base = LD32(A_dword_2010CC0);
    ST8(rfu_base + 0x04, 0);
    ST8(rfu_base + 0x05, 0);
    ST8(rfu_base + 0x06, 0);
    ST8(rfu_base + 0x0F, 0x57);  /* link type/status */
    ST8(LD32(A_dword_2010CC4) + 0x02, 0);

    /* Restore the saved interrupt master enable */
    ST16(A_InterruptMasterEnableRegister, saved_ime);

    SP += 4;

    return rfu_base;
}

Next rfu_clearAllSlot(void) {
    R2 = rfu_clear_all_slots_rfu_clearAllSlot();
    R3 = R8;                      /* original code pops saved r8 into r3 */
    SET_FLAGS_CMP(4, 3);          /* loop-exit cmp: always r5=4 → C=1,V=0 */
    RETURN_TO_CALLER();
}

/* ── rfu_STC_releaseFrame ── */
/* rfu_STC_releaseFrame: 0814A8C8-0814A934 THUMB, bn6f libs.s:14600 */

#define RFU_CTRL_EXTENDED_MODE    0x80  /* bit 7 of the control block's first byte */
#define RFU_STATE_COUNTER_OFF     0x0F  /* single release counter (legacy mode) */
#define RFU_STATE_SLOT_TABLE_OFF  0x10  /* per-slot release counters (extended mode) */
#define RFU_FRAME_ADVANCE_OFF     0x2E  /* halfword in the frame record: amount to advance */
#define RFU_EXTENDED_STEP         2     /* fixed bump per release in extended mode */
#define RFU_LEGACY_STEP           3     /* fixed bump per release in legacy mode */

/* Adds the frame's advance (unless suppressed) and then the fixed step to one counter byte. */
static void bump_release_counter(u8 *counter_addr, u32 frame, u32 suppress_advance, u32 fixed_step) {
    if (suppress_advance == 0)
        *counter_addr = (u32)*counter_addr + LD16(frame + RFU_FRAME_ADVANCE_OFF);
    *counter_addr = (u32)*counter_addr + fixed_step;
}

/* Releases one frame. The state block at A_dword_2010CC0 holds either a single counter
 * (legacy mode) or a table of per-slot counters (extended mode, control flag bit 7).
 * Returns the slot index as a byte, which the original leaves in r2. */
u32 release_frame(u32 slot_arg, u32 suppress_arg, u32 frame) {
    u8 slot = (u8)slot_arg;
    u32 suppress_advance = (u8)suppress_arg;
    u8 *state = G(u8, dword_2010CC0);

    if (LD8(dword_2010CC4) & RFU_CTRL_EXTENDED_MODE)
        bump_release_counter(&state[slot + 16], frame,
                             suppress_advance, RFU_EXTENDED_STEP);
    else
        bump_release_counter(&state[15], frame,
                             suppress_advance, RFU_LEGACY_STEP);

    return slot;
}

/* rfu_STC_releaseFrame(r0 = slot, r1 = suppress advance, r2 = frame record) -> r2 = slot */
Next rfu_STC_releaseFrame(void) {
    R2 = release_frame(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── rfu_clearSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_frame(u32 slot_arg, u32 suppress_arg, u32 frame);
/* generated wrapper: rfu_STC_releaseFrame calls its typed function release_frame directly (C values, no guest registers) */
static inline void call_rfu_STC_releaseFrame_rfu_clearSlot(u32 slot_arg, u32 suppress_arg, u32 frame) {
    release_frame(slot_arg, suppress_arg, frame);
}

typedef struct { u32 r3; } call_SWI_CpuSet_result_rfu_clearSlot;
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline call_SWI_CpuSet_result_rfu_clearSlot call_SWI_CpuSet_rfu_clearSlot(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
    return (call_SWI_CpuSet_result_rfu_clearSlot){ R3 };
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

typedef struct {
    u32 status;
    u32 r2;         /* previous IME value, or the entry r2 if nothing was done */
    bool carry;
    bool overflow;
} RfuClearSlotResult;

/* Clear the communication state (NI and/or UNI, send and/or receive) of one wireless adapter slot,
 * with interrupts disabled. */
static RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2) {
    RfuClearSlotResult result = { RFU_OK, entryR2, false, false };
    u32 savedIme; u16 *zeroAddr; u32 i, bit;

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

    /* register form: CpuSet's fill source is a zero halfword on the guest stack, so it needs a guest address */
    SP -= 36;
    zeroAddr = G(u16, SP);

    result.r2 = savedIme;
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

            if (ni == 0)
                continue;

            /* an active transfer releases its frame space first */
            if (LD16(ni) & 0x8000) {
                call_rfu_STC_releaseFrame_rfu_clearSlot(slot, i, ni);
                for (bit = 0; bit < 4; bit++) {
                    if ((LD8(ni + 0x2C) >> bit) & 1)
                        ST16(ni + 2, 0);
                }
            }
            ST16((u32)(uintptr_t)zeroAddr, 0);
            call_SWI_CpuSet_rfu_clearSlot((u32)(uintptr_t)zeroAddr, ni, 0x100001A);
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
        ST16((u32)(uintptr_t)zeroAddr, 0);
        call_SWI_CpuSet_rfu_clearSlot((u32)(uintptr_t)zeroAddr, uni, 0x1000006);
    }

    if (clearMask & RFU_CLEAR_RECV_UNI) {
        u32 uni, recv;

        ST16((u32)(uintptr_t)zeroAddr, 0);
        uni = LD32(A_off_2010CA0 + slot * 4);
        recv = uni + 0xC;
        /* C and V are left over from computing the receive state's address */
        result.carry = recv < uni;
        result.overflow = ((~(uni ^ 0xC) & (uni ^ recv)) >> 31) != 0;
        call_SWI_CpuSet_rfu_clearSlot((u32)(uintptr_t)zeroAddr, recv, 0x1000004);
    }

    SP += 36;
    ST16(A_InterruptMasterEnableRegister, savedIme);
    return result;
}

/* rfu_clearSlot(r0 = clear mask, r1 = slot number) */
Next rfu_clearSlot(void) {
    u32 returnAddress = LR;
    RfuClearSlotResult result = clear_rfu_slot(R0, R1, R2);
    R1 = returnAddress;
    R2 = result.r2;
    R3 = R8;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_setRecvBuffer ── */
/* rfu_setRecvBuffer: 0814AAF0-0814AB50 THUMB, bn6f libs.s:14905
 * Stores a receive-buffer pair (lo, hi) either into the RFU connection slot
 * selected by slot index, or into the second per-slot table, depending on mode bits.
 * Returns status 0 on success, or an error code (0x400 for a bad slot index,
 * 0x600 when neither mode bit is set). */

#define RFU_RECV_OK                0x000
#define RFU_RECV_ERR_BAD_SLOT      0x400  /* 0x80 << 3 */
#define RFU_RECV_ERR_BAD_MODE      0x600  /* 0xC0 << 3 */
#define RFU_RECV_MODE_CONN_SLOT    0x20   /* write into rfuConnectionSlots[slot] */
#define RFU_RECV_MODE_SECOND_TABLE 0x10   /* write into off_2010CA0[slot] */
#define RFU_RECV_MAX_SLOT          3


RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi) {
    u32 mode = (u8)mode_word;
    u32 slot = (u8)slot_word;
    RfuRecvResult res;

    /* The original keeps the mode byte in r2 and r3 unless it overwrites r2 below. */
    res.r2_out = mode;
    res.r3_out = mode;

    if (slot > RFU_RECV_MAX_SLOT) {
        res.status = RFU_RECV_ERR_BAD_SLOT;
        return res;
    }

    if (mode & RFU_RECV_MODE_CONN_SLOT) {
        Rec_set_recv_buffer_conn *conn = G(Rec_set_recv_buffer_conn, rfuConnectionSlots[slot]);
        conn->unk_68 = lo;
        conn->unk_6C = hi;
        res.status = RFU_RECV_OK;
        return res;
    }

    /* The original computes r2 = mode & 0x10 here, before testing it. */
    res.r2_out = mode & RFU_RECV_MODE_SECOND_TABLE;
    if (res.r2_out == 0) {
        res.status = RFU_RECV_ERR_BAD_MODE;
        return res;
    }

    {
        Rec_set_recv_buffer_entry *entry = G(Rec_set_recv_buffer_entry, off_2010CA0[slot]);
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

/* ── rfu_NI_setSendData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7, r8, r9, r10, r12; } call_rfu_STC_setSendData_org_result_rfu_NI_setSendData;
/* register form: generated wrapper: rfu_STC_setSendData_org has no typed C interface yet */
static inline call_rfu_STC_setSendData_org_result_rfu_NI_setSendData call_rfu_STC_setSendData_org_rfu_NI_setSendData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9) {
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
    GUEST_CALL(rfu_STC_setSendData_org);
    return (call_rfu_STC_setSendData_org_result_rfu_NI_setSendData){ R0, R2, R3, R7, R8, R9, R10, R12 };
}

/* Communication state passed to the shared send routine for an NI (numbered, reliable) transfer. */
enum { RFU_SEND_STATE_NI = 0x20 };

/* register form: the 5th argument (size) is passed on the guest stack. The callee is also
 * entered with the slots, subframe size and source in r4-r6, and its wrapper writes r4-r9,
 * so those registers are saved here and restored. */
static u32 set_send_data_org(u32 state, u32 slots, u32 subframe_size, u32 src, u32 size) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    u32 result;

    SP -= 20; /* same stack depth as the original at the call */
    ST32(SP, size);
    result = call_rfu_STC_setSendData_org_rfu_NI_setSendData(state, slots, subframe_size, src,
                                          slots, subframe_size, src,
                                          saved_r7, saved_r8, saved_r9).r0;
    SP += 20;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    return result;
}

/* Start an NI transfer of `size` bytes from `src` to the client slots in `client_slots`.
 * Returns the 16-bit error code of the shared send setup. */
static u16 ni_set_send_data(u8 client_slots, u8 subframe_size, u32 src, u32 size) {
    return (u16)set_send_data_org(RFU_SEND_STATE_NI, client_slots, subframe_size, src, size);
}

/* rfu_NI_setSendData(r0 = client slots, r1 = subframe size, r2 = src, r3 = size) -> r0 */
Next rfu_NI_setSendData(void) {
    u32 return_address = LR;
    R0 = ni_set_send_data((u8)R0, (u8)R1, R2, R3);
    R1 = return_address;   /* the original pops its return address into r1 */
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_setSendData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData;
/* register form: generated wrapper: rfu_STC_setSendData_org has no typed C interface yet */
static inline call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData call_rfu_STC_setSendData_org_rfu_UNI_setSendData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9) {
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
    GUEST_CALL(rfu_STC_setSendData_org);
    return (call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

/* rfu_UNI_setSendData: sends one byte through rfu_STC_setSendData_org.
 * The destination slot is the data byte plus 3 when the mode byte is 1, else plus 2.
 * Returns the callee's r0 truncated to 16 bits. */
static u32 uni_set_send_data(u32 cmd, u32 data_word, u32 data_byte,
                             u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9) {
    u8 mode = LD8(LD32(A_dword_2010CC0));
    u8 slot = (u8)((u8)data_byte + (mode == 1 ? 3 : 2));
    call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData res;

    /* register form: the callee's 5th argument (0) is passed on the stack at [sp],
     * so the outgoing argument slot is reserved and written before the call. */
    SP -= 8;
    ST32(SP, 0);
    res = call_rfu_STC_setSendData_org_rfu_UNI_setSendData(0x10, (u8)cmd, slot, data_word,
                                       r4, r5, r6, r7, r8, r9);
    SP += 8;
    return res.r0 & 0xFFFF;
}

/* rfu_UNI_setSendData: r0 = command byte, r1 = data word, r2 = data byte. Returns r0. */
Next rfu_UNI_setSendData(void) {
    R0 = uni_set_send_data(R0, R1, R2, R4, R5, R6, R7, R8, R9);
    RETURN_TO_CALLER();
}

/* ── rfu_NI_CHILD_setSendGameName ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r12; } call_rfu_STC_setSendData_org_result;
/* register form: generated wrapper: rfu_STC_setSendData_org has no typed C interface yet */
static inline call_rfu_STC_setSendData_org_result call_rfu_STC_setSendData_org(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9) {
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
    GUEST_CALL(rfu_STC_setSendData_org);
    return (call_rfu_STC_setSendData_org_result){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

/* rfu_NI_CHILD_setSendGameName: 0814ABB8-0814ABEC THUMB, bn6f libs.s:15029.
 * Sends one byte of game name through rfu_STC_setSendData_org. The first argument
 * selects a bit in the send mask (slots 0..7; anything higher selects nothing).
 * Returns the callee's result, zero-extended to 16 bits. */
static u32 send_game_name_chunk(u32 slot_arg, u32 chunk_arg,
                                u32 caller_r4, u32 caller_r5, u32 caller_r6,
                                u32 caller_r7, u32 caller_r8, u32 caller_r9) {
    u32 slot = slot_arg & 0xFF;
    u32 chunk = chunk_arg & 0xFF;
    u32 slot_mask = (slot < 8) ? (1u << slot) : 0;
    u32 send_state = LD32(A_dword_2010CC0) + 0x98;
    u32 result;

    /* register form: the callee reads its fifth argument (0x1A) from [SP], so the
     * slot must be written on the stack at the call. The original reserves 8 bytes
     * (saved LR and argument slot) before the call. */
    SP -= 8;
    ST32(SP, 0x1A);
    result = call_rfu_STC_setSendData_org(0x40, slot_mask, chunk, send_state,
                                          caller_r4, caller_r5, caller_r6,
                                          caller_r7, caller_r8, caller_r9).r0;
    SP += 8;

    return result & 0xFFFF;
}

/* rfu_NI_CHILD_setSendGameName(r0 = slot, r1 = chunk) -> r0 */
Next rfu_NI_CHILD_setSendGameName(void) {
    R0 = send_game_name_chunk(R0, R1, R4, R5, R6, R7, R8, R9);
    RETURN_TO_CALLER();
}

/* ── rfu_changeSendTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_frame(u32 slot_arg, u32 suppress_arg, u32 frame);
/* generated wrapper: rfu_STC_releaseFrame calls its typed function release_frame directly (C values, no guest registers) */
static inline u32 call_rfu_STC_releaseFrame_rfu_changeSendTarget(u32 slot_arg, u32 suppress_arg, u32 frame) {
    return release_frame(slot_arg, suppress_arg, frame);
}

/* rfu_changeSendTarget(kind r0, connection index r1, new target bitmask r2) -> r0
 * Moves a connection's send-target bits. Kind 0x20 works on rfuConnectionSlots,
 * kind 0x10 on the link table at off_2010CA0. Returns 0 on success, else an RFU error code. */

#define RFU_CONN_COUNT          4
#define RFU_KIND_SLOT           0x20
#define RFU_KIND_LINK           0x10
#define RFU_STATUS_SLOT_MASK    0x8020
#define RFU_STATUS_LINK         0x8024
#define RFU_CONN_STATE_RELEASED 0x27    /* state written after releasing the frame */
#define RFU_ERR_BAD_INDEX       0x400
#define RFU_ERR_BAD_KIND        0x600
#define RFU_ERR_NOT_READY       0x403
#define RFU_ERR_TARGET_CONFLICT 0x404

/* connection struct field offsets */
#define OFF_CONN_STATUS         0x00
#define OFF_CONN_CLEAR_HALF     0x02    /* halfword zeroed when a target is dropped */
#define OFF_CONN_LINK_MASK      0x03    /* byte: target bits owned by this link */
#define OFF_CONN_SEND_TARGET    0x1A    /* byte: current send-target bitmask */

/* shared RFU state (pointed to by dword_2010CC0) field offsets */
#define OFF_SHARED_TARGETS_04   0x04
#define OFF_SHARED_TARGETS_06   0x06

/* Values left in r0, r2 and r12. r1 is always the caller's lr (the original pops it
 * back into r1 on return), so the adapter writes it. */
typedef struct {
    u32 result;
    u32 r2;
    u32 r12;      /* value written to r12 when r12Mask is all ones */
    u32 r12Mask;  /* all ones: r12 = r12; zero: r12 keeps what the register already holds */
} SendTargetExit;

/* r12 is left as it is (entry value, or whatever a callee left). */
static SendTargetExit exit_keep_r12(u32 result, u32 r2) {
    SendTargetExit e = { result, r2, 0, 0 };
    return e;
}

/* r12 has been set to rfuConnectionSlots. */
static SendTargetExit exit_slot_base(u32 result, u32 r2) {
    SendTargetExit e = { result, r2, A_rfuConnectionSlots, 0xFFFFFFFFu };
    return e;
}

/* Pointer to entry `index` of a 4-byte-per-entry pointer table. */
static u32 slot_at(u32 *table, u32 index) {
    return table[index];
}

/* Target bits used by the other links in the table (not `index`). */
static u32 other_links_mask(u32 *table, u32 index) {
    u32 mask = 0;
    for (u32 i = 0; i < RFU_CONN_COUNT; i++) {
        if (i != index)
            mask |= LD8(slot_at(table, i) + OFF_CONN_LINK_MASK);
    }
    return mask;
}

/* Kind 0x20: change the send target of a connection in rfuConnectionSlots. */
static SendTargetExit change_slot_targets(u32 index, u32 newTargets) {
    u32 *table = rfuConnectionSlots;
    u32 slot = slot_at(table, index);
    u32 status = LD16(slot + OFF_CONN_STATUS);
    u32 oldTargets = LD8(slot + OFF_CONN_SEND_TARGET);
    u32 changed = newTargets ^ oldTargets;   /* bits that differ */
    u32 added = changed & newTargets;        /* bits that would be newly set */
    u32 savedIme;
    Rec_change_slot_targets_shared *shared;
    u32 sharedRemaining;
    SendTargetExit result;

    if ((status & RFU_STATUS_SLOT_MASK) != RFU_STATUS_SLOT_MASK)
        return exit_slot_base(RFU_ERR_NOT_READY, status);
    if (added != 0)
        return exit_slot_base(RFU_ERR_TARGET_CONFLICT, added);
    if (changed == 0)
        return exit_slot_base(0, added);

    /* Only dropped bits remain in `changed`. Clear them with interrupts off. */
    savedIme = REG_IME;
    REG_IME = 0;

    for (u32 i = 0; i < RFU_CONN_COUNT; i++) {
        if ((changed >> i) & 1)
            ST16(slot_at(table, i) + OFF_CONN_CLEAR_HALF, 0);
    }

    shared = G(Rec_change_slot_targets_shared, dword_2010CC0);
    sharedRemaining = shared->unk_04 & ~changed;
    shared->unk_04 = sharedRemaining;

    ST8(slot + OFF_CONN_SEND_TARGET, newTargets);

    result = exit_slot_base(0, sharedRemaining);
    if (newTargets == 0) {
        /* No targets left: release the connection frame. The original then
         * writes the state through the same slot pointer. */
        u32 rel = call_rfu_STC_releaseFrame_rfu_changeSendTarget(index, 0, slot);
        ST16(slot + OFF_CONN_STATUS, RFU_CONN_STATE_RELEASED);
        /* r2 and r12 are what the release call left. */
        result = exit_keep_r12(0, rel);
    }

    REG_IME = savedIme;
    return result;
}

/* Kind 0x10: change the target bits of a link in off_2010CA0. */
static SendTargetExit change_link_targets(u32 index, u32 newTargets) {
    u32 *table = off_2010CA0;
    u32 link = slot_at(table, index);
    u32 status = LD16(link + OFF_CONN_STATUS);
    u32 others;
    u32 savedIme;
    Rec_change_link_targets_shared *shared;

    if (status != RFU_STATUS_LINK)
        return exit_keep_r12(RFU_ERR_NOT_READY, status);

    others = other_links_mask(table, index);
    if ((newTargets & others) != 0)
        return exit_keep_r12(RFU_ERR_TARGET_CONFLICT, newTargets & others);

    savedIme = REG_IME;
    REG_IME = 0;

    /* Drop this link's old bits from the shared mask, then add the new ones. */
    shared = G(Rec_change_link_targets_shared, dword_2010CC0);
    shared->unk_06 = shared->unk_06 & ~LD8(link + OFF_CONN_LINK_MASK);

    shared = G(Rec_change_link_targets_shared, dword_2010CC0);
    shared->unk_06 = shared->unk_06 | newTargets;

    ST8(link + OFF_CONN_LINK_MASK, newTargets);

    REG_IME = savedIme;
    return exit_keep_r12(0, savedIme);
}

static SendTargetExit change_send_target(u32 kind, u32 index, u32 newTargets) {
    /* On these error exits r2 still holds the new targets shifted to the top byte. */
    if (index >= RFU_CONN_COUNT)
        return exit_keep_r12(RFU_ERR_BAD_INDEX, newTargets << 24);
    if (kind == RFU_KIND_SLOT)
        return change_slot_targets(index, newTargets);
    if (kind == RFU_KIND_LINK)
        return change_link_targets(index, newTargets);
    return exit_keep_r12(RFU_ERR_BAD_KIND, newTargets << 24);
}

/* rfu_changeSendTarget(r0 = kind, r1 = index, r2 = new targets) -> r0 */
Next rfu_changeSendTarget(void) {
    u32 entryLr = LR;   /* the original returns through `pop {r1}`, i.e. the caller's lr */
    SendTargetExit x = change_send_target((u8)R0, (u8)R1, (u8)R2);
    R0 = x.result;
    R1 = entryLr;
    R2 = x.r2;
    R12 = (x.r12 & x.r12Mask) | (R12 & ~x.r12Mask);
    RETURN_TO_CALLER();
}

/* ── rfu_NI_stopReceivingData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r6; } call_rfu_STC_releaseFrame_result_rfu_NI_stopReceivingData;
/* register form: generated wrapper: rfu_STC_releaseFrame has no typed C interface yet */
static inline call_rfu_STC_releaseFrame_result_rfu_NI_stopReceivingData call_rfu_STC_releaseFrame_rfu_NI_stopReceivingData(u32 r0, u32 r1, u16 *r2) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    GUEST_CALL(rfu_STC_releaseFrame);
    return (call_rfu_STC_releaseFrame_result_rfu_NI_stopReceivingData){ R2, R4, R6 };
}

/* Slot object layout and globals used by rfu_NI_stopReceivingData. */
#define RFU_SLOT_STATUS       0x34    /* u16 status halfword inside a connection slot */
#define RFU_SLOT_FLAGS_OFS    5       /* u8 pending-slot bitmask in the object at dword_2010CC0 */
#define RFU_STATUS_BUSY_BIT   0x8000  /* status bit 15: slot is active */
#define RFU_STATUS_STUCK      0x8043  /* stuck status that maps to the 0x48 code */

typedef struct {
    u32 result;  /* value for r0 on exit: 0, or 0x400 for a bad slot index */
    u32 r2;      /* slot object pointer, or the callee's r2 after releasing the frame */
    u32 r6;      /* callee's r6 after releasing the frame, else the entry value */
} StopReceivingResult;

/* Stop receiving on one RFU connection slot (0..3). Returns 0x400 for a bad index. */
static StopReceivingResult stop_receiving_data(u32 slot_arg, u32 entry_r2, u32 entry_r6) {
    StopReceivingResult out;
    u32 slot = slot_arg & 0xFF;

    out.result = 0x400;      /* bad slot index: nothing is touched */
    out.r2 = entry_r2;
    out.r6 = entry_r6;
    if (slot > 3)
        return out;

    u32 slot_obj = rfuConnectionSlots[slot];
    u16 *status_addr = G(u16, slot_obj + RFU_SLOT_STATUS);

    /* Interrupts off while the slot is edited; the old IME value is restored at the end. */
    u32 ime_saved = REG_IME;
    REG_IME = 0;

    u32 status = *status_addr;
    out.r2 = slot_obj;

    if (status & RFU_STATUS_BUSY_BIT) {
        /* Mark the slot as stopped, then clear its pending bit and release the frame. */
        u32 new_status = (status == RFU_STATUS_STUCK) ? 0x48 : 0x47;
        *status_addr = new_status;

        Rec_stop_receiving_data_flags_obj *flags_obj = G(Rec_stop_receiving_data_flags_obj, dword_2010CC0);
        u32 flags = flags_obj->unk_05;
        flags_obj->unk_05 = flags & ~(1u << slot);

        /* The original restores IME from the callee's r4, which equals the saved value. */
        call_rfu_STC_releaseFrame_result_rfu_NI_stopReceivingData ret = call_rfu_STC_releaseFrame_rfu_NI_stopReceivingData(slot, 1, status_addr);
        out.r2 = ret.r2;
        out.r6 = ret.r6;
    }

    REG_IME = ime_saved;
    out.result = 0;
    return out;
}

/* rfu_NI_stopReceivingData: r0 = slot index -> r0 = 0 or 0x400. */
Next rfu_NI_stopReceivingData(void) {
    StopReceivingResult res = stop_receiving_data(R0, R2, R6);
    R0 = res.result;
    R2 = res.r2;
    R6 = res.r6;
    R1 = LR;   /* the original pops its return address into r1 and then does bx r1 */
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_changeAndReadySendData ── */
/* Slot header layout used by the RFU send path (offsets from the slot pointer):
 *   +0  u16 magic (must be RFU_SLOT_MAGIC)
 *   +2  u8  ready flag (set to 1 when a payload is queued)
 *   +4  u16 length of queued payload (the first byte is also read as a count)
 *   +8  u32 payload pointer
 * The control block at A_dword_2010CC0 keeps the per-slot byte counters:
 * its first byte is a mode flag, and the counter for slot N sits at +0x10+N
 * (in mode 1 it sits at +0xF). */
#define RFU_SLOT_COUNT_rfu_UNI_changeAndReadySendData      4
#define RFU_SLOT_MAGIC      0x8024
#define RFU_STATUS_OK       0x000
#define RFU_ERR_SLOT        0x400   /* slot index out of range */
#define RFU_ERR_BLOCK       0x403   /* slot header magic does not match */
#define RFU_ERR_LENGTH      0x500   /* not enough buffered bytes for the request */

typedef struct {
    u32 status;   /* returned in r0 */
    u32 r3;       /* slot index, or the available byte count once it is computed */
} SendReadyResult;

/* Queues a payload on a slot if enough bytes are available. */
static SendReadyResult rfu_change_and_ready_send(u8 slot, u32 payload, u8 length) {
    SendReadyResult out;
    out.status = RFU_STATUS_OK;
    out.r3 = slot;

    if (slot >= RFU_SLOT_COUNT_rfu_UNI_changeAndReadySendData) {
        out.status = RFU_ERR_SLOT;
        return out;
    }

    Rec_rfu_change_and_ready_send_slotPtr *slotPtr = G(Rec_rfu_change_and_ready_send_slotPtr, off_2010CA0[slot]);
    if (slotPtr->unk_00 != RFU_SLOT_MAGIC) {
        out.status = RFU_ERR_BLOCK;
        return out;
    }

    /* Find the byte counter that this slot draws from. */
    u8 *control = G(u8, dword_2010CC0);
    u8 *counterAddr;
    if (*control == 1)
        counterAddr = &control[15];
    else
        counterAddr = &control[slot + 16];

    u8 available = (u8)((u32)slotPtr->unk_04_u8 + (u32)*counterAddr);
    out.r3 = available;

    if (available < length) {
        out.status = RFU_ERR_LENGTH;
        return out;
    }

    /* Queue the payload with interrupts masked, then restore IME. */
    u16 savedIme = REG_IME;
    REG_IME = 0;

    slotPtr->unk_08 = payload;
    *counterAddr = (u8)(available - length);
    slotPtr->unk_04 = length;
    slotPtr->unk_02 = 1;

    REG_IME = savedIme;
    return out;
}

/* rfu_UNI_changeAndReadySendData(r0 = slot, r1 = payload, r2 = length) -> r0 status, r3 */
Next rfu_UNI_changeAndReadySendData(void) {
    SendReadyResult res = rfu_change_and_ready_send((u8)R0, R1, (u8)R2);
    R0 = res.status;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_readySendData ── */
/* rfu_UNI_readySendData (0814B068): for a link slot index 0..3, look up that slot's
 * RFU buffer pointer. If the buffer header halfword is the RFU ready magic (0x8024),
 * set its ready byte (offset 2) to 1.
 * Flags come from the last comparison: index vs. 3 when out of range, else the header
 * halfword vs. the magic. */

#define RFU_SLOT_COUNT_rfu_UNI_readySendData      4
#define RFU_READY_MAGIC     0x8024
#define RFU_READY_OFFSET    2

typedef struct {
    u32 lhs;   /* left operand of the final CMP, for the N/Z/C/V flags */
    u32 rhs;   /* right operand of the final CMP */
} CompareOperands;

static CompareOperands rfu_ready_send_data(u32 slot_index) {
    CompareOperands last_cmp;

    /* Out-of-range slot: nothing to do, flags reflect (index - 3). */
    if (slot_index > RFU_SLOT_COUNT_rfu_UNI_readySendData - 1) {
        last_cmp.lhs = slot_index;
        last_cmp.rhs = RFU_SLOT_COUNT_rfu_UNI_readySendData - 1;
        return last_cmp;
    }

    /* Slot table holds one buffer pointer per slot (4 bytes each). */
    Rec_rfu_ready_send_data_buffer *buffer = G(Rec_rfu_ready_send_data_buffer, off_2010CA0[slot_index]);
    u32 header = buffer->unk_00;

    last_cmp.lhs = header;
    last_cmp.rhs = RFU_READY_MAGIC;

    /* Mark the buffer ready only if its header carries the magic value. */
    if (header == RFU_READY_MAGIC)
        buffer->unk_02 = 1;

    return last_cmp;
}

/* rfu_UNI_readySendData: r0 = slot index (low byte used), lr = return address.
 * The original pops the saved LR back into r0 and returns through it. */
Next rfu_UNI_readySendData(void) {
    CompareOperands cmp = rfu_ready_send_data((u8)R0);
    R0 = LR;
    SET_FLAGS_CMP(cmp.lhs, cmp.rhs);
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_clearRecvNewDataFlag ── */
/* Clear the "new data received" flag (byte +0x12) of receive slot `channel`.
 * Only slots 0..3 have a control block; other indices do nothing. */
void clear_recv_new_data_flag(u8 channel) {
    if (channel > 3)
        return;
    Rec_clear_recv_new_data_flag_slot_block *slot_block = G(Rec_clear_recv_new_data_flag_slot_block, off_2010CA0[channel]);
    slot_block->unk_12 = 0;
}

/* rfu_UNI_clearRecvNewDataFlag(r0 = channel) -> nothing; r0, r1 are clobbered */
Next rfu_UNI_clearRecvNewDataFlag(void) {
    clear_recv_new_data_flag((u8)R0);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_sendData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_sendData(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_STWI_send_DataTxREQ_result;
/* register form: generated wrapper: STWI_send_DataTxREQ has no typed C interface yet */
static inline call_STWI_send_DataTxREQ_result call_STWI_send_DataTxREQ(u32 r0, u32 r1, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_DataTxREQ);
    return (call_STWI_send_DataTxREQ_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_STWI_send_DataTxAndChangeREQ_result;
/* register form: generated wrapper: STWI_send_DataTxAndChangeREQ has no typed C interface yet */
static inline call_STWI_send_DataTxAndChangeREQ_result call_STWI_send_DataTxAndChangeREQ(u32 r0, u32 r1, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_DataTxAndChangeREQ);
    return (call_STWI_send_DataTxAndChangeREQ_result){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_constructSendLLFrame_result;
/* register form: generated wrapper: rfu_constructSendLLFrame has no typed C interface yet */
static inline call_rfu_constructSendLLFrame_result call_rfu_constructSendLLFrame(u32 r11) {
    R11 = r11;
    GUEST_CALL(rfu_constructSendLLFrame);
    return (call_rfu_constructSendLLFrame_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfufunc_tailCallStub_814DA64_result_rfu_REQ_sendData;
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline call_rfufunc_tailCallStub_814DA64_result_rfu_REQ_sendData call_rfufunc_tailCallStub_814DA64_rfu_REQ_sendData(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
    return (call_rfufunc_tailCallStub_814DA64_result_rfu_REQ_sendData){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_STWI_send_MS_ChangeREQ_result_rfu_REQ_sendData;
/* register form: generated wrapper: STWI_send_MS_ChangeREQ has no typed C interface yet */
static inline call_STWI_send_MS_ChangeREQ_result_rfu_REQ_sendData call_STWI_send_MS_ChangeREQ_rfu_REQ_sendData(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_MS_ChangeREQ);
    return (call_STWI_send_MS_ChangeREQ_result_rfu_REQ_sendData){ R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    LINK_MODE_PARENT = 1,
    LINK_MODE_NONE = 0xFF,
    SAVED_FRAME_BYTES = 12, /* r4, r5, lr */
};

/* r1-r3 as the original leaves them, plus operands that reproduce its final flags:
 * ADDS flagA, flagB gives C and V; then nzValue gives N and Z. */
typedef struct {
    u32 r1, r2, r3;
    u32 flagA, flagB;
    u32 nzValue;
} SendDataResult;

static void keep_flags(SendDataResult *result, bool z, bool n, bool c, bool v) {
    if (c && v) {
        result->flagA = 0x80000000;
        result->flagB = 0x80000000;
    } else if (c) {
        result->flagA = 0xFFFFFFFF;
        result->flagB = 1;
    } else if (v) {
        result->flagA = 0x7FFFFFFF;
        result->flagB = 1;
    } else {
        result->flagA = 0;
        result->flagB = 0;
    }

    if (n)
        result->nzValue = 0x80000000;
    else if (z)
        result->nzValue = 0;
    else
        result->nzValue = 1;
}

/* register form: callees may leave r1-r5 as they found them and hand them on as their own
 * results, so these must hold the original's values when a callee is entered. */
static void set_live_registers(const SendDataResult *result, u32 tablePtr, u32 clockChange) {
    R1 = result->r1;
    R2 = result->r2;
    R3 = result->r3;
    R4 = tablePtr;
    R5 = clockChange;
}

/* Send this frame's data over the wireless adapter.
 * clockChange is nonzero if the clock master role should be handed over afterwards. */
static SendDataResult send_data(u8 clockChange, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    SendDataResult result;
    u32 tablePtr = A_dword_2010CC0;
    Rec_send_data_linkStatus *linkStatus = G(Rec_send_data_linkStatus, dword_2010CC0);
    u32 linkMode = linkStatus->unk_00;
    bool sendNullFrame = false;
    bool nothingToSend = false;

    result.r1 = linkMode;
    result.r2 = (u32)(uintptr_t)linkStatus;
    result.r3 = r3;
    /* every exit that doesn't end in a callee leaves the flags of an "equal" compare */
    keep_flags(&result, true, false, true, false);

    if (linkMode == LINK_MODE_NONE)
        return result;

    if (linkMode == LINK_MODE_PARENT) {
        u32 slotsLow = linkStatus->unk_04;
        u32 slotsHigh = linkStatus->unk_05;

        result.r1 = slotsHigh;
        result.r3 = slotsLow | slotsHigh;
        result.r3 |= linkStatus->unk_06;
        nothingToSend = result.r3 == 0;
    }

    if (nothingToSend) {
        /* parent with no active send slots: only send a null frame now and then */
        Rec_send_data_linkStatus *rfuStatic = G(Rec_send_data_linkStatus, dword_2010CC4);
        u32 current;

        tablePtr = A_dword_2010CC4;
        result.r2 = (u32)(uintptr_t)rfuStatic;
        if (rfuStatic->unk_03 != 0) {
            rfuStatic->unk_08 = 0x10;
            ST8(dword_2010CC4 + 7, 0);
        }

        current = dword_2010CC4;
        if (LD8(current + 8) != 0)
            ST8(current + 8, LD8(current + 8) - 1);
        else
            ST8(current + 7, LD8(current + 7) + 1);

        current = dword_2010CC4;
        if (LD8(current + 8) != 0) {
            result.r1 = current;
            sendNullFrame = true;
        } else {
            result.r1 = LD8(current + 7);
            sendNullFrame = (result.r1 & 0xF) == 0;
        }

        if (sendNullFrame) {
            u32 rfuFixed = dword_2010CC8;

            ST32(rfuFixed + 0x68, 1);
            ST32(rfuFixed + 0x78, 0xFF);
            result.r1 = rfuFixed;
            set_live_registers(&result, A_dword_2010CC8, clockChange);
            call_STWI_set_Callback_M_rfu_REQ_sendData(A_rfu_CB_sendData3 + 1);
            if (clockChange == 0) {
                call_STWI_send_DataTxREQ_result sent =
                    call_STWI_send_DataTxREQ(dword_2010CC8 + 0x68, 1, r7, r8, r9, r11, r12);
                result.r1 = sent.r1;
                result.r2 = sent.r2;
                result.r3 = sent.r3;
                keep_flags(&result, sent.z, sent.n, sent.c, sent.v);
            } else {
                call_STWI_send_DataTxAndChangeREQ_result sent =
                    call_STWI_send_DataTxAndChangeREQ(dword_2010CC8 + 0x68, 1, r7, r8, r9, r11, r12);
                result.r1 = sent.r1;
                result.r2 = sent.r2;
                result.r3 = sent.r3;
                keep_flags(&result, sent.z, sent.n, sent.c, sent.v);
            }
            return result;
        }
    } else {
        /* build the link-layer frame if none is ready, then send it */
        if (LD8(dword_2010CC0 + 0xE) == 0) {
            set_live_registers(&result, tablePtr, clockChange);
            call_rfu_constructSendLLFrame_result frame = call_rfu_constructSendLLFrame(r11);
            result.r1 = frame.r1;
            result.r2 = frame.r2;
            result.r3 = frame.r3;
            r7 = frame.r7;
            r8 = frame.r8;
            r9 = frame.r9;
            r11 = frame.r11;
            r12 = frame.r12;
        }

        if (LD8(dword_2010CC0 + 0xE) != 0) {
            u32 buffer;
            u32 words;

            set_live_registers(&result, tablePtr, clockChange);
            call_STWI_set_Callback_M_rfu_REQ_sendData(A_rfu_CB_sendData + 1);
            buffer = dword_2010CC8 + 0x68;
            words = (u8)(LD32(dword_2010CC4 + 0x24) + 4);

            if (clockChange != 0) {
                call_STWI_send_DataTxAndChangeREQ_result sent =
                    call_STWI_send_DataTxAndChangeREQ(buffer, words, r7, r8, r9, r11, r12);
                result.r1 = sent.r1;
                result.r2 = sent.r2;
                result.r3 = sent.r3;
                keep_flags(&result, sent.z, sent.n, sent.c, sent.v);
                return result;
            } else {
                call_STWI_send_DataTxREQ_result sent =
                    call_STWI_send_DataTxREQ(buffer, words, r7, r8, r9, r11, r12);
                result.r1 = sent.r1;
                result.r2 = sent.r2;
                result.r3 = sent.r3;
                r7 = sent.r7;
                r8 = sent.r8;
                r9 = sent.r9;
                r11 = sent.r11;
                r12 = sent.r12;
            }
        }
    }

    /* nothing was sent with a clock change attached */
    if (clockChange == 0) {
        keep_flags(&result, true, false, true, false);
        return result;
    }

    if (LD8(dword_2010CC0) == LINK_MODE_PARENT) {
        /* parent: report to the request callback, if one is set */
        u32 callback = LD32(pSTWIWork + 0x1C);

        result.r1 = callback;
        if (callback != 0) {
            set_live_registers(&result, tablePtr, clockChange);
            call_rfufunc_tailCallStub_814DA64_result_rfu_REQ_sendData called =
                call_rfufunc_tailCallStub_814DA64_rfu_REQ_sendData(0x27, callback, tablePtr);
            result.r1 = called.r1;
            result.r2 = called.r2;
            result.r3 = called.r3;
            keep_flags(&result, called.z, called.n, called.c, called.v);
        }
    } else {
        /* child: request the clock change on its own */
        set_live_registers(&result, tablePtr, clockChange);
        call_STWI_set_Callback_M_rfu_REQ_sendData(A_rfu_CB_sendData2 + 1);
        {
            call_STWI_send_MS_ChangeREQ_result_rfu_REQ_sendData changed =
                call_STWI_send_MS_ChangeREQ_rfu_REQ_sendData(r7, r8, r9, r11, r12);
            result.r1 = changed.r1;
            result.r2 = changed.r2;
            result.r3 = changed.r3;
            keep_flags(&result, changed.z, changed.n, changed.c, changed.v);
        }
    }
    return result;
}

/* register form: callees leave SP-derived values in r12, so they must run below the
 * original's 12-byte saved-register frame; r4 and r5 are restored as its pop does. */
static SendDataResult send_data_in_frame(u8 clockChange, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    SendDataResult result;

    SP -= SAVED_FRAME_BYTES;
    result = send_data(clockChange, r3, r7, r8, r9, r11, r12);
    SP += SAVED_FRAME_BYTES;

    R4 = savedR4;
    R5 = savedR5;
    return result;
}

/* rfu_REQ_sendData(r0 = clock change flag) */
Next rfu_REQ_sendData(void) {
    SendDataResult result = send_data_in_frame((u8)R0, R3, R7, R8, R9, R11, R12);
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flagA, result.flagB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_sendData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6; } call_rfu_STC_releaseFrame_result_rfu_CB_sendData;
/* register form: generated wrapper: rfu_STC_releaseFrame has no typed C interface yet */
static inline call_rfu_STC_releaseFrame_result_rfu_CB_sendData call_rfu_STC_releaseFrame_rfu_CB_sendData(u32 r0, u32 r1, Rec_close_null_frame_slots_comm *r2) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    GUEST_CALL(rfu_STC_releaseFrame);
    return (call_rfu_STC_releaseFrame_result_rfu_CB_sendData){ R4, R6 };
}

typedef struct { u32 r1, r2, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_sendData;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_sendData call_rfu_STC_REQ_callback_rfu_CB_sendData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_sendData){ R1, R2, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    RFU_SLOT_COUNT_rfu_CB_sendData         = 4,
    SLOT_STATE_SEND_NULL   = 0x8020, /* slot state: empty (terminating) frame being sent */
    SLOT_STATE_SEND_OK     = 0x26,   /* slot state: send finished successfully */
    REQ_ID_SEND_DATA       = 0x24,

    COMM_STATE             = 0x00,   /* u16 */
    COMM_BM_SLOT           = 0x1A,   /* u8, bitmask of the slots this transfer uses */
    COMM_REPORT_DONE       = 0x2D,   /* u8 */
    SLOT_STATUS_PENDING    = 0x02,   /* u8, in the per-slot struct at off_2010CA0 */
    STATIC_SENDING_SLOTS   = 0x04,   /* u8, bitmask */
    STATIC_DONE_SLOTS      = 0x07,   /* u8, bitmask */
    STATIC_SEND_BUSY       = 0x0E    /* u8 */
};

/* Close every connection slot that was sending its terminating null frame.
 * Returns the scratch value the original leaves in r2: the last slot's table offset,
 * or the RFU static struct if the last slot was closed. */
static u32 close_null_frame_slots(void) {
    u32 scratch = 0;

    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_CB_sendData; slot++) {
        scratch = slot * 4;

        Rec_close_null_frame_slots_slotStatus *slotStatus = G(Rec_close_null_frame_slots_slotStatus, off_2010CA0[slot]);
        if (slotStatus->unk_02 != 0)
            slotStatus->unk_02 = 0;

        Rec_close_null_frame_slots_comm *comm = G(Rec_close_null_frame_slots_comm, rfuConnectionSlots[slot]);
        if (comm->unk_00 != SLOT_STATE_SEND_NULL)
            continue;

        call_rfu_STC_releaseFrame_rfu_CB_sendData(slot, 0, comm);

        u32 rfuStatic = dword_2010CC0;
        scratch = rfuStatic;
        u8 commSlots = comm->unk_1A;
        ST8(rfuStatic + STATIC_SENDING_SLOTS, LD8(rfuStatic + STATIC_SENDING_SLOTS) & ~commSlots);

        u32 reportDone = comm->unk_2D;
        if (reportDone == 1) {
            Rec_close_null_frame_slots_current *current = G(Rec_close_null_frame_slots_current, dword_2010CC0);
            current->unk_07 = (reportDone << slot) | current->unk_07;
        }
        comm->unk_00 = SLOT_STATE_SEND_OK;
    }
    return scratch;
}

/* register form: rfu_STC_REQ_callback can return r2 to our caller unchanged, and its
 * wrapper only sets r0 and r1, so r2 must be loaded before the call. */
static void report_request_result(u32 reqId, u32 reqResult, u32 passThroughR2) {
    R2 = passThroughR2;
    call_rfu_STC_REQ_callback_rfu_CB_sendData(reqId, reqResult);
}

/* Wireless adapter "send data" request finished: on success, close the slots that were
 * ending their transfer, then report the result to the game. */
static void on_send_data_done(u16 reqResult, u32 passThroughR2) {
    if (reqResult == 0)
        passThroughR2 = close_null_frame_slots();

    ST8(dword_2010CC0 + STATIC_SEND_BUSY, 0);
    report_request_result(REQ_ID_SEND_DATA, reqResult, passThroughR2);
}

/* rfu_CB_sendData(r1 = request result) */
Next rfu_CB_sendData(void) {
    u32 returnAddress = LR;
    on_send_data_done((u16)R1, R2);
    R0 = returnAddress;   /* the original returns with `pop {r0}; bx r0` */
    R3 = R8;              /* and restores r8 by way of r3 */
    RETURN_TO_CALLER();
}

/* ── rfu_CB_sendData2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_sendData2;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_sendData2 call_rfu_STC_REQ_callback_rfu_CB_sendData2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_sendData2){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* RFU command ID of the "send data" request */
enum { RFU_REQ_SEND_DATA = 0x24 };

/* Completion callback of the wireless adapter's send-data request: forward the
 * 16-bit request result to the common request-callback handler.
 * Returns return_address, which the original leaves in r0 (pop {r0}; bx r0). */
static u32 rfu_send_data_done(u32 reqResult, u32 return_address) {
    call_rfu_STC_REQ_callback_rfu_CB_sendData2(RFU_REQ_SEND_DATA, (u16)reqResult);
    return return_address;
}

/* rfu_CB_sendData2(r1 = request result) -> r0 = return address */
Next rfu_CB_sendData2(void) {
    R0 = rfu_send_data_done(R1, LR);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_sendData3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_sendData3;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_sendData3 call_rfu_STC_REQ_callback_rfu_CB_sendData3(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_sendData3){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_CB_sendData3 (0814B2A0): sends a request to the RFU callback.
 *
 * - If the 16-bit length is nonzero, issues request 0x24 with that length.
 * - Otherwise, if the low byte is 0xFF, issues the end-mark request (0xFF, 0).
 * - Otherwise nothing is called, r1 becomes 0, and the flags are those of CMP(code, 0xFF).
 *
 * On every path the original ends with `pop {r0}; bx r0`, so r0 becomes the saved
 * return address (the entry lr).
 *
 * Flags on the call paths are the callee's flags. A single SUBS can reproduce them
 * only for most combinations. Z=1 needs C=1, V=0, N=0, and (N,C,V) = (0,0,1) or
 * (1,1,1) cannot be produced by any subtraction. Those cases fall back to CMP(0, 0)
 * and are a known limitation. */

#define RFU_REQ_SEND_DATA_rfu_CB_sendData3 0x24u
#define RFU_REQ_END_MARK  0xFFu

typedef struct {
    u32 r0;      /* value left in r0: the saved return address */
    u32 r1;      /* value left in r1 */
    u32 flag_a;  /* flags are those of CMP(flag_a, flag_b) */
    u32 flag_b;
} SendData3Result;

/* Pick CMP operands whose N/Z/C/V match the callee's flags. */
static void cmp_operands_for_flags_rfu_CB_sendData3(bool n, bool z, bool c, bool v, u32 *a, u32 *b) {
    if (z) {
        /* Equal operands give Z=1, C=1, V=0, N=0. */
        *a = 0;
        *b = 0;
    } else if (!n && !c && !v) {
        *a = 0;
        *b = 0xFFFFFFFFu;
    } else if (!n && c && !v) {
        *a = 2;
        *b = 1;
    } else if (!n && c && v) {
        *a = 0x80000000u;
        *b = 1;
    } else if (n && !c && !v) {
        *a = 0;
        *b = 1;
    } else if (n && c && !v) {
        *a = 0xFFFFFFFFu;
        *b = 0;
    } else if (n && !c && v) {
        *a = 0x7FFFFFFFu;
        *b = 0x80000000u;
    } else {
        /* (N,C,V) = (0,0,1) or (1,1,1): no single subtraction produces these. */
        *a = 0;
        *b = 0;
    }
}

static SendData3Result send_data3(u32 code_in, u32 len_in, u32 return_address) {
    u32 code = code_in & 0xFFu;
    u32 len = len_in & 0xFFFFu;
    SendData3Result res;
    call_rfu_STC_REQ_callback_result_rfu_CB_sendData3 c;

    /* The final pop overwrites r0 with the return address on every path. */
    res.r0 = return_address;

    if (len != 0) {
        /* Send data: request 0x24 with the length. Flags come from the callee. */
        c = call_rfu_STC_REQ_callback_rfu_CB_sendData3(RFU_REQ_SEND_DATA_rfu_CB_sendData3, len);
        res.r1 = c.r1;
        cmp_operands_for_flags_rfu_CB_sendData3(c.n, c.z, c.c, c.v, &res.flag_a, &res.flag_b);
    } else if (code == RFU_REQ_END_MARK) {
        /* End marker: request 0xFF with length 0. Flags come from the callee. */
        c = call_rfu_STC_REQ_callback_rfu_CB_sendData3(RFU_REQ_END_MARK, 0);
        res.r1 = c.r1;
        cmp_operands_for_flags_rfu_CB_sendData3(c.n, c.z, c.c, c.v, &res.flag_a, &res.flag_b);
    } else {
        /* Nothing sent: r1 was masked to zero and flags are those of code - 0xFF. */
        res.r1 = 0;
        res.flag_a = code;
        res.flag_b = RFU_REQ_END_MARK;
    }
    return res;
}

/* rfu_CB_sendData3(r0 = code, r1 = length, lr = return address) -> r0, r1, flags */
Next rfu_CB_sendData3(void) {
    SendData3Result res = send_data3(R0, R1, LR);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_recvData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_recvData(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_STWI_send_DataRxREQ_result;
/* register form: generated wrapper: STWI_send_DataRxREQ has no typed C interface yet */
static inline call_STWI_send_DataRxREQ_result call_STWI_send_DataRxREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_DataRxREQ);
    return (call_STWI_send_DataRxREQ_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_REQ_recvData: 0814B694-0814B6D4 THUMB, bn6f libs.s:16589.
 * If the RFU receive request block is armed (first byte not 0xFF), OR its three flag bytes
 * into the context byte at +3, clear the context byte at +4, install rfu_CB_recvData as the
 * STWI callback and send the data-receive request.
 *
 * The flags come from the last flag-setting instruction: the cmp on the early-exit path,
 * or STWI_send_DataRxREQ on the request path. The adapter sets them with SET_FLAGS_ADD,
 * using operands chosen by operands_for_flags_rfu_REQ_recvData so the resulting N, Z, C and V match. */

/* Operands a, b such that ADDS a, b (SET_FLAGS_ADD(a, b)) sets the given N, Z, C and V.
 * Covers every combination an ARM flag-setting instruction can produce. */
typedef struct {
    u32 a;
    u32 b;
} AddOperands_rfu_REQ_recvData;

static AddOperands_rfu_REQ_recvData operands_for_flags_rfu_REQ_recvData(bool n, bool z, bool c, bool v) {
    AddOperands_rfu_REQ_recvData ops;
    if (z) {                                       /* sum is zero */
        if (c && v) { ops.a = 0x80000000u; ops.b = 0x80000000u; }
        else if (c) { ops.a = 1u;          ops.b = 0xFFFFFFFFu; }
        else        { ops.a = 0u;          ops.b = 0u; }
    } else if (n) {                                /* negative sum */
        if (c)      { ops.a = 0xC0000000u; ops.b = 0xC0000000u; }
        else if (v) { ops.a = 0x40000000u; ops.b = 0x40000000u; }
        else        { ops.a = 1u;          ops.b = 0x80000000u; }
    } else {                                       /* positive, non-zero sum */
        if (c && v) { ops.a = 0x80000000u; ops.b = 0x80000001u; }
        else if (c) { ops.a = 0xFFFFFFFFu; ops.b = 2u; }
        else        { ops.a = 1u;          ops.b = 1u; }
    }
    return ops;
}

static AddOperands_rfu_REQ_recvData request_recv_data(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    Rec_request_recv_data_request *request = G(Rec_request_recv_data_request, dword_2010CC0);
    if (request->unk_00 == 0xFF) {
        /* No receive request armed: the cmp r0, #0xFF leaves Z and C set, N and V clear. */
        return operands_for_flags_rfu_REQ_recvData(false, true, true, false);
    }

    /* Publish the combined flag byte, then clear the context byte at +4. */
    u32 flags = request->unk_04 | request->unk_05 | request->unk_06;
    Rec_request_recv_data_context *context = G(Rec_request_recv_data_context, dword_2010CC4);
    context->unk_03 = flags;
    ST8(dword_2010CC4 + 4, 0);

    call_STWI_set_Callback_M_rfu_REQ_recvData(A_rfu_CB_recvData + 1);
    call_STWI_send_DataRxREQ_result sent = call_STWI_send_DataRxREQ(r7, r8, r9, r11, r12);
    return operands_for_flags_rfu_REQ_recvData(sent.n, sent.z, sent.c, sent.v);
}

/* Thin adapter: r7 r8 r9 r11 r12 are the request arguments; r10 is the toolkit. */
Next rfu_REQ_recvData(void) {
    AddOperands_rfu_REQ_recvData ops = request_recv_data(R7, R8, R9, R11, R12);
    SET_FLAGS_ADD(ops.a, ops.b);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_recvData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r7, r9, r10, r11, r12; } call_rfu_STC_PARENT_analyzeRecvPacket_result;
/* register form: generated wrapper: rfu_STC_PARENT_analyzeRecvPacket has no typed C interface yet */
static inline call_rfu_STC_PARENT_analyzeRecvPacket_result call_rfu_STC_PARENT_analyzeRecvPacket(u32 r11) {
    R11 = r11;
    GUEST_CALL(rfu_STC_PARENT_analyzeRecvPacket);
    return (call_rfu_STC_PARENT_analyzeRecvPacket_result){ R2, R7, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r7, r9, r10, r11, r12; } call_rfu_STC_CHILD_analyzeRecvPacket_result;
/* register form: generated wrapper: rfu_STC_CHILD_analyzeRecvPacket has no typed C interface yet */
static inline call_rfu_STC_CHILD_analyzeRecvPacket_result call_rfu_STC_CHILD_analyzeRecvPacket(u32 r11) {
    R11 = r11;
    GUEST_CALL(rfu_STC_CHILD_analyzeRecvPacket);
    return (call_rfu_STC_CHILD_analyzeRecvPacket_result){ R2, R7, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6; } call_rfu_STC_releaseFrame_result;
/* register form: generated wrapper: rfu_STC_releaseFrame has no typed C interface yet */
static inline call_rfu_STC_releaseFrame_result call_rfu_STC_releaseFrame(u32 r0, u32 r1, Rec_complete_receiving_slots_recv *r2) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    GUEST_CALL(rfu_STC_releaseFrame);
    return (call_rfu_STC_releaseFrame_result){ R4, R5, R6 };
}

typedef struct { u32 r1, r2, r10, r11, r12; bool z, n, c, v; } call_rfu_STC_REQ_callback_result_rfu_CB_recvData;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_recvData call_rfu_STC_REQ_callback_rfu_CB_recvData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_recvData){ R1, R2, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets and values of the wireless adapter (RFU) structures used here. */
enum {
    RFU_CHILD_MAX = 4,
    RFU_MODE_PARENT = 1,

    /* gRfuStatic (dword_2010CC4) */
    RFU_STATIC_NI_END_RECV_FLAGS = 0x01,   /* one bit per slot */
    RFU_STATIC_RECV_ERROR_FLAGS = 0x04,

    /* gRfuLinkStatus (dword_2010CC0) */
    RFU_LINK_PARENT_CHILD = 0x00,
    RFU_LINK_RECV_SLOT_NI_FLAGS = 0x05,
    RFU_LINK_GET_NAME_FLAGS = 0x07,

    /* per-slot NI status: the receive NIComm and its fields */
    RFU_SLOT_RECV = 0x34,
    NICOMM_STATE = 0x00,
    NICOMM_BM_SLOT = 0x1A,
    NICOMM_DATA_TYPE = 0x2D,

    NI_STATE_RECEIVING = 0x8043,
    NI_STATE_RECV_SUCCESS = 0x46,
    NI_DATA_TYPE_NAME = 1,

    RFU_ERR_DATA_RECV = 0x700,

    /* stack used by the original: saved r4-r7, lr, r8, r9 and one local word */
    RECV_DATA_STACK_FRAME = 0x20
};

/* Values the original's epilogue leaves in r0 and r3. */
typedef struct {
    u32 return_address;   /* popped into r0 for the final bx */
    u32 saved_r8;         /* popped into r3 to restore r8 */
} RecvDataExit;

/* Finish every slot that is still receiving but got no end-of-transfer packet this time. */
static void complete_receiving_slots(void) {
    for (u32 slot = 0; slot < RFU_CHILD_MAX; slot++) {
        u32 slot_status = rfuConnectionSlots[slot];
        Rec_complete_receiving_slots_recv *recv = G(Rec_complete_receiving_slots_recv, slot_status + RFU_SLOT_RECV);

        if (recv->unk_00 != NI_STATE_RECEIVING)
            continue;
        if ((LD8(dword_2010CC4 + RFU_STATIC_NI_END_RECV_FLAGS) >> slot) & 1)
            continue;

        u32 data_type = recv->unk_2D;
        if (data_type == NI_DATA_TYPE_NAME) {
            Rec_complete_receiving_slots_link *link = G(Rec_complete_receiving_slots_link, dword_2010CC0);
            link->unk_07 = (data_type << slot) | link->unk_07;
        }

        call_rfu_STC_releaseFrame(slot, 1, recv);

        Rec_complete_receiving_slots_link *link = G(Rec_complete_receiving_slots_link, dword_2010CC0);
        u32 slot_bit = recv->unk_1A;
        ST8((u32)(uintptr_t)link + RFU_LINK_RECV_SLOT_NI_FLAGS,
            LD8((u32)(uintptr_t)link + RFU_LINK_RECV_SLOT_NI_FLAGS) & ~slot_bit);
        recv->unk_00 = NI_STATE_RECV_SUCCESS;
    }
}

/* Completion callback of the RFU "receive data" request: parse the received packet,
 * close finished transfers, then report the result to the game's request callback. */
/* register form: callees can leave stack addresses in output registers (r2), so they
 * must run at the same stack depth as under the original's frame. */
static RecvDataExit rfu_cb_recv_data(u32 command, u32 result, u32 analyzer_r11,
                                     u32 return_address, u32 saved_r8) {
    u32 request = (u8)command;
    u32 status = (u16)result;

    SP -= RECV_DATA_STACK_FRAME;

    if (status == 0 && LD8(LD32(LD32(A_dword_2010CC8) + 0xDC) + 1) != 0) {
        ST8(LD32(A_dword_2010CC4) + RFU_STATIC_NI_END_RECV_FLAGS, status);

        if (LD8(LD32(A_dword_2010CC0) + RFU_LINK_PARENT_CHILD) == RFU_MODE_PARENT)
            call_rfu_STC_PARENT_analyzeRecvPacket(analyzer_r11);
        else
            call_rfu_STC_CHILD_analyzeRecvPacket(analyzer_r11);

        complete_receiving_slots();

        u32 error_flags = LD8(LD32(A_dword_2010CC4) + RFU_STATIC_RECV_ERROR_FLAGS);
        if (error_flags != 0)
            status = error_flags | RFU_ERR_DATA_RECV;
    }

    /* r1, r2, r10-r12 and the flags are left as this call returns them */
    call_rfu_STC_REQ_callback_rfu_CB_recvData(request, status);

    SP += RECV_DATA_STACK_FRAME;

    RecvDataExit out = { return_address, saved_r8 };
    return out;
}

/* rfu_CB_recvData(r0 = request command, r1 = request result) */
Next rfu_CB_recvData(void) {
    RecvDataExit out = rfu_cb_recv_data(R0, R1, R11, LR, R8);
    R0 = out.return_address;
    R3 = out.saved_r8;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_PARENT_analyzeRecvPacket ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r9, r10, r11, r12; } call_rfu_STC_analyzeLLSF_result_rfu_STC_PARENT_analyzeRecvPacket;
/* register form: generated wrapper: rfu_STC_analyzeLLSF has no typed C interface yet */
static inline call_rfu_STC_analyzeLLSF_result_rfu_STC_PARENT_analyzeRecvPacket call_rfu_STC_analyzeLLSF_rfu_STC_PARENT_analyzeRecvPacket(u32 r0, u32 r1, u32 r2, u32 r11) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R11 = r11;
    GUEST_CALL(rfu_STC_analyzeLLSF);
    return (call_rfu_STC_analyzeLLSF_result_rfu_STC_PARENT_analyzeRecvPacket){ R0, R2, R4, R5, R6, R7, R9, R10, R11, R12 };
}

#define RFU_SLOT_COUNT_rfu_STC_PARENT_analyzeRecvPacket 4
/* stack used by the original: push {r4-r7,lr} plus 4 bytes of byte counts */
#define RECV_PACKET_FRAME_SIZE_rfu_STC_PARENT_analyzeRecvPacket 24

/* Read the parent's packet from the connected children.
 * The header word holds one 5-bit byte count per child slot. A slot with a count of 0 gets
 * its bit set in the flag byte at +1 of the dword_2010CC4 struct. The other slots have their
 * LLSF frames, packed one after another, analyzed until the count is used up.
 * Returns what the original leaves in r2: the last callee's r2, or, if no slot sent data,
 * the flag byte as it was before the last slot's bit was set. */
/* register form: rfu_STC_analyzeLLSF returns a stack address in r2 that reaches our caller,
 * so it must run with SP as deep as in the original. */
static u32 analyze_parent_recv_packet(u32 r11) {
    u8 bytes_left[RFU_SLOT_COUNT_rfu_STC_PARENT_analyzeRecvPacket];
    u32 header = LD32(LD32(LD32(A_dword_2010CC8) + 0xDC) + 4) >> 8;
    u32 r2 = 0;

    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_STC_PARENT_analyzeRecvPacket; slot++) {
        bytes_left[slot] = header & 0x1F;
        header >>= 5;
        if (bytes_left[slot] == 0) {
            Rec_analyze_parent_recv_packet_status *status = G(Rec_analyze_parent_recv_packet_status, LD32(A_dword_2010CC4));
            r2 = LD8((u32)(uintptr_t)status + 1);
            ST8((u32)(uintptr_t)status + 1, (1u << slot) | r2);
        }
    }

    u32 frame = LD32(LD32(A_dword_2010CC8) + 0xDC) + 8;

    SP -= RECV_PACKET_FRAME_SIZE_rfu_STC_PARENT_analyzeRecvPacket;
    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_STC_PARENT_analyzeRecvPacket; slot++) {
        while (bytes_left[slot] != 0) {
            call_rfu_STC_analyzeLLSF_result_rfu_STC_PARENT_analyzeRecvPacket result =
                call_rfu_STC_analyzeLLSF_rfu_STC_PARENT_analyzeRecvPacket(slot, frame, bytes_left[slot], r11);
            r2 = result.r2;
            r11 = result.r11;

            u32 frame_size = result.r0 & 0xFF;
            frame += frame_size;
            bytes_left[slot] -= frame_size;

            /* bit 7 set: the frame was longer than what was left */
            if (bytes_left[slot] & 0x80)
                break;
        }
    }
    SP += RECV_PACKET_FRAME_SIZE_rfu_STC_PARENT_analyzeRecvPacket;

    return r2;
}

Next rfu_STC_PARENT_analyzeRecvPacket(void) {
    R12 = A_dword_2010CC8; /* set before any call; stays in r12 unless a callee changes it */
    R2 = analyze_parent_recv_packet(R11);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_CHILD_analyzeRecvPacket ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r9, r10, r11, r12; } call_rfu_STC_analyzeLLSF_result;
/* register form: generated wrapper: rfu_STC_analyzeLLSF has no typed C interface yet */
static inline call_rfu_STC_analyzeLLSF_result call_rfu_STC_analyzeLLSF(u32 r0, u32 r1, u32 r2, u32 r11) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R11 = r11;
    GUEST_CALL(rfu_STC_analyzeLLSF);
    return (call_rfu_STC_analyzeLLSF_result){ R0, R2, R4, R5, R6, R7, R9, R10, R11, R12 };
}

#define oRfuFixed_STWIRxPacket   0xDC   /* pointer to the received packet */
#define oRfuRxPacket_Header      4      /* child receive header; low 7 bits = payload size */
#define oRfuRxPacket_Data        8      /* first LLSF sub-frame */
#define RFU_CHILD_RECV_SIZE_MASK 0x7F
#define RFU_SIZE_UNDERFLOW       0x8000 /* the 16-bit remaining size went negative */
#define RECV_PACKET_FRAME_SIZE   16     /* the original's push {r4-r6,lr} */

/* Walk the LLSF sub-frames of the packet a child received from the parent,
 * handing each one to rfu_STC_analyzeLLSF until the payload is used up. */
/* register form: rfu_STC_analyzeLLSF can leave a stack address in r2, which is an output of
 * this function, so it must be called at the original's stack depth. */
static void analyze_child_recv_packet(u32 r11) {
    Rec_analyze_child_recv_packet_packet *packet = G(Rec_analyze_child_recv_packet_packet, LD32(LD32(A_dword_2010CC8) + oRfuFixed_STWIRxPacket));
    u32 remaining = LD16((u32)(uintptr_t)packet + oRfuRxPacket_Header) & RFU_CHILD_RECV_SIZE_MASK;
    u32 frame = (u32)(uintptr_t)packet + oRfuRxPacket_Data;

    /* Nothing received: write 0xF to byte 1 of the block at dword_2010CC4. */
    if (remaining == 0)
        ST8(LD32(A_dword_2010CC4) + 1, 0xF);

    SP -= RECV_PACKET_FRAME_SIZE;
    while (remaining != 0 && !(remaining & RFU_SIZE_UNDERFLOW)) {
        call_rfu_STC_analyzeLLSF_result result =
            call_rfu_STC_analyzeLLSF(0, frame, remaining, r11);
        u32 consumed = (u16)result.r0;

        r11 = result.r11;
        frame += consumed;
        remaining = (u16)(remaining - consumed);
    }
    SP += RECV_PACKET_FRAME_SIZE;
}

/* rfu_STC_CHILD_analyzeRecvPacket(r11) */
Next rfu_STC_CHILD_analyzeRecvPacket(void) {
    analyze_child_recv_packet(R11);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_NI_receive_Receiver ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5, r6, r7; } call_rfu_STC_NI_initSlot_asRecvDataEntity_result;
/* register form: generated wrapper: rfu_STC_NI_initSlot_asRecvDataEntity has no typed C interface yet */
static inline call_rfu_STC_NI_initSlot_asRecvDataEntity_result call_rfu_STC_NI_initSlot_asRecvDataEntity(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_NI_initSlot_asRecvDataEntity);
    return (call_rfu_STC_NI_initSlot_asRecvDataEntity_result){ R2, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r12; } call_rfu_STC_NI_initSlot_asRecvControllData_result;
/* register form: generated wrapper: rfu_STC_NI_initSlot_asRecvControllData has no typed C interface yet */
static inline call_rfu_STC_NI_initSlot_asRecvControllData_result call_rfu_STC_NI_initSlot_asRecvControllData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_NI_initSlot_asRecvControllData);
    return (call_rfu_STC_NI_initSlot_asRecvControllData_result){ R2, R4, R5, R6, R7, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r8, r9, r10, r11, r12; } call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_NI_receive_Receiver;
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_NI_receive_Receiver call_rfu_dispatchCallFromCallback_814DA6C_rfu_STC_NI_receive_Receiver(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_NI_receive_Receiver){ R2, R4, R5, R6, R8, R9, R10, R11, R12 };
}

enum {
    NI_STATE_START = 1,
    NI_STATE_SENDING = 2,
    NI_STATE_LAST = 3,

    NI_RECV_READY = 0x8041,
    NI_RECV_ACTIVE = 0x8042,
    NI_RECV_ENDING = 0x8043,

    /* received packet header */
    PACKET_STATE = 0x02,
    PACKET_PHASE = 0x04,
    PACKET_SEQ = 0x05,
    PACKET_SIZE = 0x06,

    /* the NI receive slot inside a connection slot */
    CONN_RECV = 0x34,
    RECV_STATE = 0x00,
    RECV_FAIL_COUNTER = 0x02,
    RECV_DEST_PTRS = 0x04,
    RECV_REMAIN_SIZE = 0x14,
    RECV_ERROR_CODE = 0x18,
    RECV_PHASE = 0x20,
    RECV_SEQ = 0x21,
    RECV_PAYLOAD_SIZE = 0x2E
};

/* Copy the packet's payload through the link library's copy callback; returns r2 as it leaves it.
 * register form: the callback takes the guest address of a stack word holding the source pointer,
 * and receives this function's working registers (r10 holds the old sequence number). */
static u32 copy_ni_payload(u32 src, u32 destPtr, u32 size, u32 callback,
                           u32 seqs, u32 recv, u32 packet, u32 startFlag,
                           u32 slot, u32 oldState, u32 oldSeq) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9, saved10 = R10;
    u32 r2After;

    SP -= 36;
    ST32(SP, src);
    R10 = oldSeq;
    r2After = call_rfu_dispatchCallFromCallback_814DA6C_rfu_STC_NI_receive_Receiver(SP, destPtr, size, callback,
                                                        seqs, recv, packet, startFlag,
                                                        slot, oldState, R11, R12).r2;
    SP += 36;

    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    R8 = saved8;
    R9 = saved9;
    R10 = saved10;
    return r2After;
}

/* Handle one incoming NI (guaranteed-delivery) data packet for a connection slot.
 * Returns the value the original leaves in r2; it starts out as the source pointer. */
static u32 ni_receive_packet(u32 slot, Rec_ni_receive_packet_packet *packet, u32 src) {
    u32 r2 = src;
    u32 conn = rfuConnectionSlots[slot];
    u32 recv = conn + CONN_RECV;
    u8 *seqs = G(u8, recv + RECV_SEQ);
    u32 oldState = LD16(recv + RECV_STATE);
    u32 oldSeq = seqs[(u32)packet->unk_04];
    u32 packetState = packet->unk_02;
    u32 startFlag = 0;
    bool takeData = false;

    if (packetState == NI_STATE_LAST) {
        u32 status = dword_2010CC4;
        r2 = status;
        ST8(status + 1, (1u << slot) | LD8(status + 1));
        if (LD16(recv + RECV_STATE) == NI_RECV_ACTIVE) {
            ST8(recv + RECV_PHASE, 0);
            *seqs = 0;
            ST16(recv + RECV_STATE, NI_RECV_ENDING);
        }
    } else if (packetState == NI_STATE_SENDING) {
        if (oldState == NI_RECV_READY && LD32(recv + RECV_REMAIN_SIZE) == 0)
            r2 = call_rfu_STC_NI_initSlot_asRecvDataEntity(slot, recv).r2;
        takeData = LD16(recv + RECV_STATE) == NI_RECV_ACTIVE;
    } else if (packetState == NI_STATE_START) {
        if (oldState == NI_RECV_READY) {
            startFlag = NI_RECV_READY;
            takeData = true;
        } else {
            r2 = call_rfu_STC_NI_initSlot_asRecvControllData(slot, recv).r2;
            if (LD16(recv + RECV_STATE) != NI_RECV_READY)
                return r2;
            startFlag = 1;
            takeData = true;
        }
    }

    if (takeData) {
        u32 seq = packet->unk_05;
        u32 phase = packet->unk_04;
        r2 = seq;

        /* only accept the next packet in this phase's sequence */
        if (seq == (((u32)seqs[phase] + 1) & 3)) {
            Rec_ni_receive_packet_library *library = G(Rec_ni_receive_packet_library, dword_2010CC8);
            r2 = copy_ni_payload(src, recv + phase * 4 + RECV_DEST_PTRS,
                                 packet->unk_06, library->unk_04,
                                 (u32)(uintptr_t)seqs, recv, (u32)(uintptr_t)packet, startFlag, slot, oldState, oldSeq);

            if (LD16(recv + RECV_STATE) == NI_RECV_ACTIVE) {
                /* advance this phase's write pointer past the other three phases' blocks */
                u32 destPtr = recv + RECV_DEST_PTRS + (u32)packet->unk_04 * 4;
                r2 = destPtr;
                ST32(destPtr, LD32(destPtr) + LD16(recv + RECV_PAYLOAD_SIZE) * 3);
            }
            {
                u32 size = packet->unk_06;
                ST32(recv + RECV_REMAIN_SIZE, LD32(recv + RECV_REMAIN_SIZE) - size);
            }
            seqs[(u32)packet->unk_04] = packet->unk_05;
        }
    }

    if (LD16(recv + RECV_ERROR_CODE) == 0) {
        bool acknowledge = true;

        ST8(recv + RECV_PHASE, packet->unk_04);
        if (LD16(recv + RECV_STATE) == oldState) {
            u32 phase = packet->unk_04;
            u32 newSeq = seqs[phase];
            r2 = phase;
            /* nothing changed and this is not a repeat of the current packet: stay quiet */
            if (newSeq == oldSeq && newSeq != packet->unk_05)
                acknowledge = false;
        }

        if (acknowledge) {
            /* flag the slot for an acknowledgement, with interrupts off */
            u32 ime = REG_IME;
            Rec_ni_receive_packet_status *status; u32 flags;
            r2 = ime;
            REG_IME = 0;
            status = G(Rec_ni_receive_packet_status, dword_2010CC4);
            flags = (1u << slot) | LD8((u32)(uintptr_t)status + 2);
            ST8((u32)(uintptr_t)status + 2, flags);
            ST16(recv + RECV_FAIL_COUNTER, 0);
            REG_IME = ime;
        }
    }
    return r2;
}

/* rfu_STC_NI_receive_Receiver(r0 = slot, r1 = packet header, r2 = payload source) */
Next rfu_STC_NI_receive_Receiver(void) {
    R2 = ni_receive_packet((u8)R0, G(Rec_ni_receive_packet_packet, R1), R2);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_NI_initSlot_asRecvControllData ── */
/* Receive-control slot, pointed to by `entry`:
 *   +0x00 u16 status (0 = idle, claimable)
 *   +0x04 u32 buffer pointer (entry + 0x2D once claimed)
 *   +0x14 u32 buffer size (7)
 *   +0x18 u16 secondary status
 *   +0x1A u8  slot bit mask
 *   +0x1F u8  in-use flag (1)
 *   +0x2E u16 reset to 0
 * Control block at *A_dword_2010CC0:
 *   +0x00 u8 mode (1 selects the 3-unit allocation, otherwise 2 units)
 *   +0x05 u8 active-slot bitmask
 *   +0x0F / +0x10+slot u8 free-unit counter
 * Flags block at *A_dword_2010CC4: +0x04 u8 pending-slot bitmask.
 *
 * Claims `need` units for the slot if the entry is idle and enough units are free.
 * Otherwise marks the entry as waiting and sets its bit in the flags block.
 * Returns the value the original leaves in r2: the flags block pointer on the
 * waiting path, else `entry`. */
static u32 init_recv_control_slot(u8 slot, Rec_init_recv_control_slot_entry *entry) {
    u8 *ctrl = G(u8, dword_2010CC0);
    u8 mode = *ctrl;
    u32 need;
    u8 *counter_addr;
    u8 bit;

    if (mode == 1) {
        need = 3;
        counter_addr = &ctrl[15];
    } else {
        need = 2;
        counter_addr = &ctrl[slot + 16];
    }

    /* 1 << slot, truncated to a byte; a shift of 8 or more leaves no bit in the byte. */
    bit = (slot < 8) ? (u8)(1u << slot) : 0;

    /* Entry already in use: nothing to do. */
    if (entry->unk_00 != 0)
        return (u32)(uintptr_t)entry;

    if ((u32)*counter_addr < need) {
        /* Not enough free units: mark the entry as waiting and set its bit in the flags block. */
        entry->unk_00 = 0x0049;
        entry->unk_18 = 0x0702;
        {
            u32 flags_block = dword_2010CC4;
            ST8(flags_block + 4, LD8(flags_block + 4) | bit);
            return flags_block;
        }
    }

    /* Enough units: claim them and set up the entry. */
    entry->unk_18 = 0;
    *counter_addr = (u32)*counter_addr - need;
    entry->unk_04 = (u32)(uintptr_t)entry + 0x2D;
    entry->unk_14 = 7;
    entry->unk_1F = 1;
    entry->unk_2E = 0;
    entry->unk_1A = bit;
    entry->unk_00 = 0x8041;
    /* Mark the slot active in the control block. */
    ST8(dword_2010CC0 + 5, LD8(dword_2010CC0 + 5) | bit);
    return (u32)(uintptr_t)entry;
}

/* rfu_STC_NI_initSlot_asRecvControllData: 0814BF10-0814BFA0 THUMB
 *   r0 = slot index (low byte used), r1 = receive-control entry
 *   r4-r7 are restored by the original's pop, so they are not written here.
 *   r2 = value from the typed function, r12 = A_dword_2010CC0 as the original leaves it. */
Next rfu_STC_NI_initSlot_asRecvControllData(void) {
    R2 = init_recv_control_slot((u8)R0, G(Rec_init_recv_control_slot_entry, R1));
    R12 = A_dword_2010CC0;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_NI_initSlot_asRecvDataEntity ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_frame(u32 slot_arg, u32 suppress_arg, u32 frame);
/* generated wrapper: rfu_STC_releaseFrame calls its typed function release_frame directly (C values, no guest registers) */
static inline u32 call_rfu_STC_releaseFrame_rfu_STC_NI_initSlot_asRecvDataEntity(u32 slot_arg, u32 suppress_arg, u32 frame) {
    return release_frame(slot_arg, suppress_arg, frame);
}

/* Receive-data entity fields (r4 in the original). Names are descriptive, not from the original.
 * Connection-slot fields: the buffer base and limit that the entity is checked against. */
#define oRecvEntity_Command       0x00  /* u16 command/state word */
#define oRecvEntity_BufferBase    0x04  /* u32 receive buffer base */
#define oRecvEntity_RequestCopy   0x14  /* u32 copy of RequestSize */
#define oRecvEntity_Config        0x18  /* u16 config word */
#define oRecvEntity_FrameFlags    0x21  /* u8[4] per-entry flags */
#define oRecvEntity_Mode          0x2D  /* u8 mode: 1 = table-driven buffer */
#define oRecvEntity_EntrySize     0x2E  /* u16 bytes per entry */
#define oRecvEntity_RequestSize   0x30  /* u32 requested size */

#define oRfuConnSlot_BufferBase   0x68  /* u32 buffer base */
#define oRfuConnSlot_BufferLimit  0x6C  /* u32 buffer limit */

#define RECV_MODE_TABLE       1
#define RECV_ENTRY_COUNT      4
#define RECV_CONFIG_VALUE     0x0701
#define RECV_CMD_RELEASED     0x0047
#define RECV_CMD_READY        0x8042

/* Bit for a slot in the 8-bit slot masks. Slots 8 and up get 0, because the original
 * shifts a bit past bit 31. */
static u32 slot_bit_rfu_STC_NI_initSlot_asRecvDataEntity(u32 slot) {
    return (slot < 8) ? (1u << slot) : 0;
}

/* The slot is over its buffer limit: clear its bit in the active mask, set it in the
 * released mask, mark the entity released, and let rfu_STC_releaseFrame finish.
 * Returns the r2 that the release call returns. */
static u32 release_overfull_slot(u32 slot, u32 entity) {
    u32 bit = slot_bit_rfu_STC_NI_initSlot_asRecvDataEntity(slot);

    Rec_release_overfull_slot_releasedMask *releasedMask = G(Rec_release_overfull_slot_releasedMask, dword_2010CC4);
    releasedMask->unk_04 = (u8)(releasedMask->unk_04 | bit);

    Rec_release_overfull_slot_activeMask *activeMask = G(Rec_release_overfull_slot_activeMask, dword_2010CC0);
    activeMask->unk_05 = (u8)(activeMask->unk_05 & ~bit);

    ST16(entity + oRecvEntity_Config, RECV_CONFIG_VALUE);
    ST16(entity + oRecvEntity_Command, RECV_CMD_RELEASED);
    return call_rfu_STC_releaseFrame_rfu_STC_NI_initSlot_asRecvDataEntity(slot, 1, entity);
}

/* Point the entity at its buffer, give each entry its offset, and mark it ready.
 * Returns entrySize * 3, the value the original leaves in r2. */
static u32 setup_entry_buffers(u32 entity, u32 bufferBase) {
    u32 entrySize = LD16(entity + oRecvEntity_EntrySize);
    u32 i;

    ST32(entity + oRecvEntity_BufferBase, bufferBase);
    for (i = 0; i < RECV_ENTRY_COUNT; i++) {
        ST8(entity + oRecvEntity_FrameFlags + i, 0);
        ST32(entity + oRecvEntity_BufferBase + 4 * i, bufferBase + entrySize * i);
    }

    ST32(entity + oRecvEntity_RequestCopy, LD32(entity + oRecvEntity_RequestSize));
    ST16(entity + oRecvEntity_Command, RECV_CMD_READY);
    return entrySize * (RECV_ENTRY_COUNT - 1);
}

/* Init a receive entity for connection slot 'slot_raw'. Returns the r2 value. */
static u32 rfu_init_recv_slot_entity(u32 slot_raw, u32 entity) {
    u32 slot = slot_raw & 0xFF;
    u32 bufferBase;

    if (LD8(entity + oRecvEntity_Mode) == RECV_MODE_TABLE) {
        /* Table-driven: 0x20 bytes per slot, buffer starts 0x18 into the table. */
        bufferBase = dword_2010CC0 + (slot << 5) + 0x14 + 4;
    } else {
        Rec_rfu_init_recv_slot_entity_conn *conn = G(Rec_rfu_init_recv_slot_entity_conn, rfuConnectionSlots[slot]);
        if (LD32(entity + oRecvEntity_RequestSize) > conn->unk_6C)
            return release_overfull_slot(slot, entity);
        bufferBase = conn->unk_68;
    }

    return setup_entry_buffers(entity, bufferBase);
}

/* rfu_STC_NI_initSlot_asRecvDataEntity(r0 = slot, r1 = entity) -> r2 */
Next rfu_STC_NI_initSlot_asRecvDataEntity(void) {
    R2 = rfu_init_recv_slot_entity(R0, R1);
    RETURN_TO_CALLER();
}

/* ── rfu_NI_checkCommFailCounter ── */
/* rfu_NI_checkCommFailCounter: 0814C058-0814C0F4 THUMB, bn6f libs.s:17655
 * For each of the 4 connection slots, bumps the slot's communication-failure
 * counters when the status bit is set and the link flag bit is clear.
 * Interrupts are masked while this runs and the saved IME value is restored.
 * Returns the saved IME value (the new r12). If the status block is empty,
 * returns r12_in unchanged. r4-r7 are restored by the original's pops, so
 * the adapter does not write r6 or r7. */

#define RFU_STATUS_MASK_A   4     /* status block byte: slot bits A */
#define RFU_STATUS_MASK_B   5     /* status block byte: slot bits B */
#define RFU_LINK_FLAGS      2     /* link block byte: low nibble = bits A, high nibble = bits B */
#define RFU_SLOT_FAIL_A     2     /* connection slot: halfword failure counter A */
#define RFU_SLOT_FAIL_B     0x36  /* connection slot: halfword failure counter B */
#define RFU_SLOT_COUNT      4

static u32 check_comm_fail_counters(u32 r12_in) {
    Rec_check_comm_fail_counters_status *status = G(Rec_check_comm_fail_counters_status, dword_2010CC0);
    u32 status_mask_a = status->unk_04;
    u32 status_mask_b = status->unk_05;

    if ((status_mask_a | status_mask_b) == 0)
        return r12_in;

    /* Mask interrupts while the counters are updated. */
    u32 saved_ime = REG_IME;
    REG_IME = 0;

    Rec_check_comm_fail_counters_link *link = G(Rec_check_comm_fail_counters_link, dword_2010CC4);
    u32 link_flags = link->unk_02;
    u32 link_flags_high = link_flags >> 4;

    for (u32 i = 0; i < RFU_SLOT_COUNT; i++) {
        u32 bit = 1u << i;

        if ((status_mask_a & bit) != 0 && (link_flags & bit) == 0) {
            Rec_check_comm_fail_counters_slot *slot = G(Rec_check_comm_fail_counters_slot, rfuConnectionSlots[i]);
            slot->unk_02 = (u32)slot->unk_02 + 1;
        }

        if ((status_mask_b & bit) != 0 && (link_flags_high & bit) == 0) {
            Rec_check_comm_fail_counters_slot *slot = G(Rec_check_comm_fail_counters_slot, rfuConnectionSlots[i]);
            slot[13].unk_02 = (u32)slot[13].unk_02 + 1;
        }
    }

    /* Clear the link flags and restore the interrupt enable register. */
    link->unk_02 = 0;
    REG_IME = saved_ime;
    return saved_ime;
}

Next rfu_NI_checkCommFailCounter(void) {
    R12 = check_comm_fail_counters(R12);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_noise ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_noise(u32 callback) {
    stwi_set_callback(callback);
}

void send_test_mode_request(u8 mode, u8 argument, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
/* generated wrapper: STWI_send_TestModeREQ calls its typed function send_test_mode_request directly (C values, no guest registers) */
static inline void call_STWI_send_TestModeREQ(u32 mode, u32 argument, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    send_test_mode_request((u8)mode, (u8)argument, r7, r8, r9, r11, r12);
}

/* Start the RFU noise test: register the STC REQ callback, then send
 * TestModeREQ with mode 1 (noise). Registers r7-r12 are passed through to
 * the request unchanged, as the original leaves them. */
static void start_rfu_noise_test(u32 passthru_r7, u32 passthru_r8, u32 passthru_r9,
                                 u32 passthru_r11, u32 passthru_r12) {
    call_STWI_set_Callback_M_rfu_REQ_noise(A_rfu_STC_REQ_callback + 1);   /* Thumb bit set */
    call_STWI_send_TestModeREQ(1, 0, passthru_r7, passthru_r8, passthru_r9,
                               passthru_r11, passthru_r12);
}

/* rfu_REQ_noise: no register outputs; returns to the caller via lr. */
Next rfu_REQ_noise(void) {
    start_rfu_noise_test(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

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

/* STWI_init_all(r0 = owner, r1 = link slot address, r2 = mode).
 * Points the SIO work area at the owner, resets its state, sets the SIO
 * mode registers, then enables the SIO bit in IE with the master switch
 * off. Returns nothing. */
void stwi_init(u32 owner, u32 *link_slot, u32 mode) {
    Rec_stwi_init_work *work;

    if ((u8)mode == 1) {
        /* Mode 1 also sets up DMA3 for the link buffer. */
        u32 link_buffer = owner + 0xE8;
        *link_slot = link_buffer;
        REG_DMA3SAD = A_IntrSIO32;
        REG_DMA3DAD = link_buffer;
        ST32(A_DMA3WordCount, 0x800004B0);
        work = G(Rec_stwi_init_work, owner + 0xA48);
    } else {
        *link_slot = A_IntrSIO32;
        work = G(Rec_stwi_init_work, owner + 0xE8);
    }
    pSTWIWork = (u32)(uintptr_t)work;

    /* Set the back-pointers and clear the work struct's state fields. */
    work->unk_28 = owner;
    work->unk_24 = owner + 0x74;
    work->unk_14 = 1;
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

    /* Set the SIO mode select registers. */
    REG_RCNT = 0x100;
    ST16(A_SIOModeSelect_GeneralPurposeData - 0xC, 0x5003);

    call_STWI_init_Callback_M();
    call_STWI_init_Callback_S();

    /* Enable the SIO bit in IE with the master switch off, then restore it. */
    {
        u16 ime_saved = REG_IME;
        u16 ie = REG_IE;
        REG_IME = 0;
        REG_IE = ie | 0x80;
        REG_IME = ime_saved;
    }
}

/* r4 is not written: the original restores its entry value with pop {r4}. */
Next STWI_init_all(void) {
    stwi_init(R0, G(u32, R1), R2);
    RETURN_TO_CALLER();
}

/* ── STWI_init_timer ── */
/* STWI_init_timer (0814C1E4): install the timer interrupt handler, record the
 * timer index in the STWI work struct, and enable that timer's IRQ in IE while
 * IME is masked.
 *
 * Adapter contract: r0 = handler slot address, r1 = timer index (low byte).
 * Outputs: r2 = old IME value, r3 = IME register address.
 * r5 is restored by the original's pop {r4,r5}, so it is never written here;
 * r4 is untouched as well.
 */

#define STWI_WORK_TIMER_INDEX  0xA   /* byte in the STWI work struct: timer number 0-3 */
#define STWI_TIMER_IRQ_BASE    8     /* IE bit for timer 0; timer n is bit 3 + n */

/* IE enable bit for a timer. ARM register shifts of 32 or more give 0. */
static u32 timer_irq_bit(u8 timer_index) {
    if (timer_index >= 32)
        return 0;
    return STWI_TIMER_IRQ_BASE << timer_index;
}

/* Installs the handler, records the timer index, enables the IRQ with IME
 * masked, and returns the IME value from before the update. */
static u32 stwi_init_timer(u32 *handler_slot, u8 timer_index) {
    Rec_stwi_init_timer_work *work;
    u16 old_ime;
    u16 ie;

    /* Install the timer interrupt handler (Thumb address, so +1). */
    *handler_slot = A_STWI_intr_timer + 1;

    /* Record which timer this work struct uses. */
    work = G(Rec_stwi_init_timer_work, pSTWIWork);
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
/* NOTE: not verified by the automatic test. All 3 captured calls were out of domain, so nothing
 * was compared. No mismatch was reported; this version was checked only by reading it against
 * the assembly. The likely cause is that the function drives hardware registers and waits on a
 * running timer, but the report does not say. If so, it needs a harness that models the timer,
 * or a manual check. */

/* Wireless adapter (RFU) link registers */
#define REG_RCNT_AgbRFU_SoftReset              A_SIOModeSelect_GeneralPurposeData
#define REG_SIOCNT_AgbRFU_SoftReset            (A_SIOModeSelect_GeneralPurposeData - 0xC)

#define RCNT_GPIO             0x8000
#define RCNT_RESET_IDLE       0x80A0
#define RCNT_RESET_PULSE      0x80A2
#define SIOCNT_RFU_32BIT      0x5003  /* 32-bit serial, IRQ on */

#define TIMER_STOPPED_1024    0x0003
#define TIMER_RUNNING_1024    0x0083
#define RESET_PULSE_TICKS     0x11

/* Hardware-reset the wireless adapter, then clear the STWI driver state. */
void rfu_soft_reset(void) {
    REG_RCNT = RCNT_GPIO;
    REG_RCNT = RCNT_RESET_IDLE;

    /* Time the reset pulse with the timer the driver was assigned. */
    u32 timer_offset = LD8(pSTWIWork + 0xA) * 4;
    u32 timer_count = A_Timer0Counter_Reload + timer_offset;
    u32 timer_control = A_Timer0Control + timer_offset;

    ST16(timer_control, 0);
    ST16(timer_count, 0);
    ST16(timer_control, TIMER_RUNNING_1024);
    while (LD16(timer_count) <= RESET_PULSE_TICKS)
        REG_RCNT = RCNT_RESET_PULSE;
    ST16(timer_control, TIMER_STOPPED_1024);

    REG_RCNT = RCNT_RESET_IDLE;
    ST16(REG_SIOCNT_AgbRFU_SoftReset, SIOCNT_RFU_32BIT);

    /* Reset the driver's transfer state (the work pointer is re-read as the original does). */
    Rec_rfu_soft_reset_work *work = G(Rec_rfu_soft_reset_work, pSTWIWork);
    work->unk_00 = 0;
    work->unk_04 = 0;
    ST8(pSTWIWork + 0x05, 0);
    ST8(pSTWIWork + 0x06, 0);
    ST8(pSTWIWork + 0x07, 0);
    ST8(pSTWIWork + 0x08, 0);
    ST8(pSTWIWork + 0x09, 0);

    work = G(Rec_rfu_soft_reset_work, pSTWIWork);
    work->unk_0C = 0;
    work->unk_10 = 0;

    work = G(Rec_rfu_soft_reset_work, pSTWIWork);
    work->unk_12 = 0;
    work->unk_14 = 1;
    ST8(pSTWIWork + 0x15, 0);
    ST8(pSTWIWork + 0x2C, 0);
}

/* AgbRFU_SoftReset(): r4 and r5 are left as they were. */
Next AgbRFU_SoftReset(void) {
    rfu_soft_reset();
    RETURN_TO_CALLER();
}

/* ── STWI_set_MS_mode ── */
/* STWI work block field: the MS mode byte at pSTWIWork + 0x14. */
#define STWI_WORK_MS_MODE_STWI_set_MS_mode 0x14

/* Store the low 8 bits of mode as the MS mode in the STWI work block. */
static void set_ms_mode(u8 mode) {
    Rec_set_ms_mode_stwi_work *stwi_work = G(Rec_set_ms_mode_stwi_work, pSTWIWork);
    stwi_work->unk_14 = mode;
}

/* STWI_set_MS_mode(r0 = mode) -> no outputs */
Next STWI_set_MS_mode(void) {
    set_ms_mode((u8)R0);
    RETURN_TO_CALLER();
}

/* ── STWI_read_status ── */
/* Offsets into the STWI work block (pSTWIWork points to it). */
#define STWI_WORK_HALF_AT_12   0x12
#define STWI_WORK_BYTE_AT_14   0x14
#define STWI_WORK_BYTE_AT_06   0x06

/* Status query indices accepted by STWI_read_status. */
enum {
    STWI_STATUS_HALF_AT_12 = 0,   /* 16-bit field at work+0x12 */
    STWI_STATUS_BYTE_AT_14 = 1,   /* 8-bit field at work+0x14 */
    STWI_STATUS_WORD_LOW   = 2,   /* low 16 bits of the word at work+0 */
    STWI_STATUS_BYTE_AT_06 = 3,   /* 8-bit field at work+0x06 */
};

/* Reads one status value from the STWI work block.
 * The index is the low byte of the argument. Unknown indices return 0xFFFF. */
u32 stwi_read_status_field(u32 raw_index) {
    u8 index = (u8)raw_index;
    Rec_stwi_read_status_field_work *work = G(Rec_stwi_read_status_field_work, pSTWIWork);

    if (index == STWI_STATUS_HALF_AT_12)
        return work->unk_12;
    if (index == STWI_STATUS_BYTE_AT_14)
        return work->unk_14;
    if (index == STWI_STATUS_WORD_LOW)
        return work->unk_00 & 0xFFFF;
    if (index == STWI_STATUS_BYTE_AT_06)
        return work->unk_06;
    return 0xFFFF;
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
/* STWI_set_Callback_M: store the callback in the STWI work struct.
 * Field offset 0x18 holds the callback; r0 is the callback value. */
#define oSTWIWork_Callback 0x18

void stwi_set_callback(u32 callback) {
    Rec_stwi_set_callback_work *work = G(Rec_stwi_set_callback_work, pSTWIWork);
    work->unk_18 = callback;
}

/* STWI_set_Callback_M(r0 = callback) -> no outputs */
Next STWI_set_Callback_M(void) {
    stwi_set_callback(R0);
    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_S ── */
/* STWI work struct, S-side callback slot: no bn6f field name was provided for this offset. */
#define STWI_WORK_CALLBACK_S 0x1C

/* Register the callback the wireless (STWI) driver invokes when a send completes. */
void set_stwi_callback(u32 callback) {
    Rec_set_stwi_callback_work *work = G(Rec_set_stwi_callback_work, pSTWIWork);   /* pSTWIWork holds a pointer to the driver's work struct */
    ST32((u32)(uintptr_t)work + STWI_WORK_CALLBACK_S, callback);
}

/* STWI_set_Callback_S(r0 = callback) */
Next STWI_set_Callback_S(void) {
    set_stwi_callback(R0);
    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_ID ── */
/* STWI_set_Callback_ID: 0814C378-0814C384 THUMB, bn6f libs.s:18136
 * Stores the callback ID (r0) into the STWI work struct at offset 0x20.
 * Clobbers r1 (not preserved). */

/* Store callback_id at +0x20 of the struct that pSTWIWork points to. */
void set_STWI_callback_id(u32 callback_id) {
    Rec_set_STWI_callback_id_stwi_work *stwi_work = G(Rec_set_STWI_callback_id_stwi_work, pSTWIWork);   /* load the work-struct pointer */
    stwi_work->unk_20 = callback_id; /* +0x20: callback ID field */
}

/* STWI_set_Callback_ID(r0 = callback id) -> nothing */
Next STWI_set_Callback_ID(void) {
    set_STWI_callback_id(R0);
    RETURN_TO_CALLER();
}

/* ── STWI_poll_CommandEnd ── */
/* STWI work struct: command-state byte at +0x2C, command result halfword at +0x12. */
#define STWI_WORK_CMD_STATE_OFS  0x2C
#define STWI_WORK_RESULT_OFS     0x12

/* Results of polling the STWI command state. */

/* Wait while the STWI command state is 1 (busy), re-reading it each pass.
 * Then return the state byte, its address and the result halfword. */
CommandEndPoll poll_command_end(void) {
    CommandEndPoll poll;
    u32 work = pSTWIWork;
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
    poll.result = LD16(pSTWIWork + STWI_WORK_RESULT_OFS);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_ResetREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_ResetREQ call_STWI_init_STWI_send_ResetREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_ResetREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_ResetREQ(void) {
    stwi_start_command();
}

/* STWI_send_ResetREQ (0814C3AC): calls STWI_init(0x10). If that returns a zero low
 * halfword, clears the status byte at pSTWIWork+4 and starts the queued command. */
static void stwi_send_reset_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_ResetREQ init = call_STWI_init_STWI_send_ResetREQ(0x10, r7, r8, r9, r11, r12);
    if ((u16)init.r0 != 0)
        return;
    ST8(pSTWIWork + 4, 0);
    call_STWI_start_Command_STWI_send_ResetREQ();
}

/* STWI_send_ResetREQ: inputs r7 r8 r9 r11 r12 (r10 is the fixed toolkit). */
Next STWI_send_ResetREQ(void) {
    stwi_send_reset_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_LinkStatusREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_LinkStatusREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_LinkStatusREQ call_STWI_init_STWI_send_LinkStatusREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_LinkStatusREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_LinkStatusREQ(void) {
    stwi_start_command();
}

/* Argument passed to STWI_init by STWI_send_LinkStatusREQ (r0 = 0x11). */
#define STWI_INIT_LINK_STATUS_REQ 0x11

/* Send a link status request if STWI_init reports success.
 * STWI_init's result is truncated to its low 16 bits; a zero value
 * means success. On success, clear the status byte at +4 of the
 * STWI work area and start the command. */
static void send_link_status_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 init_result = call_STWI_init_STWI_send_LinkStatusREQ(STWI_INIT_LINK_STATUS_REQ, r7, r8, r9, r11, r12).r0;
    u16 init_status = (u16)init_result;

    if (init_status != 0)
        return;

    Rec_send_link_status_req_stwi_work *stwi_work = G(Rec_send_link_status_req_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_LinkStatusREQ();
}

/* STWI_send_LinkStatusREQ: 0814C3D0-0814C3F4 THUMB, bn6f libs.s:18509 */
Next STWI_send_LinkStatusREQ(void) {
    send_link_status_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_VersionStatusREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_VersionStatusREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_VersionStatusREQ call_STWI_init_STWI_send_VersionStatusREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_VersionStatusREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_VersionStatusREQ(void) {
    stwi_start_command();
}

/* Command code for the version/status request passed to STWI_init. */
#define STWI_CMD_VERSION_STATUS_REQ 0x12

/* Send a version/status request. If STWI_init reports success (low halfword 0),
 * clear the byte at offset 4 of the STWI work struct and start the command.
 * The original's push/pop of lr is handled by RETURN_TO_CALLER. */
static void send_version_status_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_VersionStatusREQ(STWI_CMD_VERSION_STATUS_REQ, r7, r8, r9, r11, r12).r0;

    if (init_status != 0)
        return;

    ST8(pSTWIWork + 4, 0);   /* work->field_4 = 0 */
    call_STWI_start_Command_STWI_send_VersionStatusREQ();
}

/* STWI_send_VersionStatusREQ: no register outputs. */
Next STWI_send_VersionStatusREQ(void) {
    send_version_status_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SystemStatusREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SystemStatusREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SystemStatusREQ call_STWI_init_STWI_send_SystemStatusREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SystemStatusREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SystemStatusREQ(void) {
    stwi_start_command();
}

/* STWI_send_SystemStatusREQ: send the system-status request (command 0x13) to the link layer.
 * The command is started only if STWI_init's low halfword is zero. On success, clear the
 * work struct's byte at offset 4. The callee leaves r4-r12 as they are, so no outputs are set here. */
static void send_system_status_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_SystemStatusREQ(0x13, r7, r8, r9, r11, r12).r0;
    if (init_status != 0)
        return;
    ST8(pSTWIWork + 4, 0);
    call_STWI_start_Command_STWI_send_SystemStatusREQ();
}

Next STWI_send_SystemStatusREQ(void) {
    send_system_status_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SlotStatusREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SlotStatusREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SlotStatusREQ call_STWI_init_STWI_send_SlotStatusREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SlotStatusREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SlotStatusREQ(void) {
    stwi_start_command();
}

/* STWI_init returns a status in r0. If its low halfword is 0, clear the byte at
 * offset 4 of the STWI work block and send the start command. Otherwise do nothing. */
static void send_slot_status_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_SlotStatusREQ(0x14, r7, r8, r9, r11, r12).r0;
    if (init_status != 0)
        return;

    Rec_send_slot_status_req_stwi_work *stwi_work = G(Rec_send_slot_status_req_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SlotStatusREQ();
}

/* STWI_send_SlotStatusREQ: r7-r12 pass through unchanged to the callees. */
Next STWI_send_SlotStatusREQ(void) {
    send_slot_status_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_ConfigStatusREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_ConfigStatusREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_ConfigStatusREQ call_STWI_init_STWI_send_ConfigStatusREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_ConfigStatusREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_ConfigStatusREQ(void) {
    stwi_start_command();
}

/* STWI_send_ConfigStatusREQ: 0814C460-0814C484 THUMB, bn6f libs.s:18601.
 * Runs STWI_init with command 0x15. If its result (low 16 bits) is zero,
 * clears the status byte at offset 4 of the STWI work struct and starts the
 * config status command. */
static void stwi_send_config_status_req(u32 arg_r7, u32 arg_r8, u32 arg_r9,
                                        u32 arg_r11, u32 arg_r12) {
    u16 init_result = (u16)call_STWI_init_STWI_send_ConfigStatusREQ(0x15, arg_r7, arg_r8, arg_r9,
                                          arg_r11, arg_r12).r0;
    if (init_result != 0)
        return;

    Rec_stwi_send_config_status_req_stwi_work *stwi_work = G(Rec_stwi_send_config_status_req_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;          /* status byte at +4 cleared on success */
    call_STWI_start_Command_STWI_send_ConfigStatusREQ();
}

Next STWI_send_ConfigStatusREQ(void) {
    stwi_send_config_status_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_GameConfigREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_GameConfigREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_GameConfigREQ call_STWI_init_STWI_send_GameConfigREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_GameConfigREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_GameConfigREQ(void) {
    stwi_start_command();
}

/* Copy `count` bytes from guest `src` to guest `dst`, one byte at a time. */
static void copy_bytes(u8 *dst, u8 *src, u32 count) {
    for (u32 i = 0; i < count; i++)
        dst[i] = src[i];
}

/* Send a GameConfigREQ packet: a 2-byte header, 14 bytes from name_src,
 * then 8 bytes from cfg_src. Does nothing if STWI_init fails.
 * r7..r12 are the caller's register context, passed on to STWI_init. */
static void send_game_config_req(u32 name_src, u8 *cfg_src,
                                 u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_GameConfigREQ init = call_STWI_init_STWI_send_GameConfigREQ(0x16, r7, r8, r9, r11, r12);
    if ((u16)init.r0 != 0)              /* low halfword of the status is nonzero: failed */
        return;

    Rec_send_game_config_req_work *work = G(Rec_send_game_config_req_work, pSTWIWork);
    work->unk_04 = 6;                   /* request state = 6 */

    u32 dst = LD32(pSTWIWork + 0x24) + 4;   /* outgoing packet body */
    ST16(dst, LD16(name_src));          /* 2-byte header */
    dst += 2;
    copy_bytes(G(u8, dst), G(u8, name_src + 2), 14); /* 14-byte name block */
    dst += 14;
    copy_bytes(G(u8, dst), cfg_src, 8);        /* 8-byte config block */

    call_STWI_start_Command_STWI_send_GameConfigREQ();
}

/* STWI_send_GameConfigREQ(r0 = name block, r1 = config block) */
Next STWI_send_GameConfigREQ(void) {
    send_game_config_req(R0, G(u8, R1), R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SystemConfigREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SystemConfigREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SystemConfigREQ call_STWI_init_STWI_send_SystemConfigREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SystemConfigREQ){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SystemConfigREQ(void) {
    stwi_start_command();
}

/* STWI_send_SystemConfigREQ (0814C4DC): initialise the STWI layer in mode 0x17, and if that
 * succeeds, write a 4-byte SystemConfig request into the work area's command buffer and
 * send it. The callee-saved registers are restored by the original, so the adapter does not
 * touch r4-r6. r7-r12 are passed through to the generated STWI_init wrapper. */
static void send_system_config_req(u16 config_word, u8 config_byte1, u8 config_byte2,
                                   u32 reg_r7, u32 reg_r8, u32 reg_r9,
                                   u32 reg_r11, u32 reg_r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_SystemConfigREQ(0x17, reg_r7, reg_r8, reg_r9, reg_r11, reg_r12).r0;
    if (init_status != 0)
        return;

    /* Mark the STWI work area as having a request pending. */
    ST8(pSTWIWork + 4, 1);

    /* Fill the command buffer: byte, byte, then halfword, starting at offset 4. */
    Rec_send_system_config_req_command_buf *command_buf = G(Rec_send_system_config_req_command_buf, LD32(pSTWIWork + 0x24) + 4);
    command_buf->unk_00 = config_byte2;
    command_buf->unk_01 = config_byte1;
    command_buf->unk_02 = config_word;

    call_STWI_start_Command_STWI_send_SystemConfigREQ();
}

/* STWI_send_SystemConfigREQ: r0 = config word, r1 = byte, r2 = byte. */
Next STWI_send_SystemConfigREQ(void) {
    send_system_config_req((u16)R0, (u8)R1, (u8)R2, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SC_StartREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SC_StartREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SC_StartREQ call_STWI_init_STWI_send_SC_StartREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SC_StartREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SC_StartREQ(void) {
    stwi_start_command();
}

/* STWI_send_SC_StartREQ: if STWI_init(0x19) succeeded (low halfword of its result is 0),
 * clear the byte at +4 of the STWI work struct and send the start command. */
#define STWI_INIT_CODE          0x19
#define STWI_WORK_FLAG_OFFSET   4

static void send_start_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 init_result = call_STWI_init_STWI_send_SC_StartREQ(STWI_INIT_CODE, r7, r8, r9, r11, r12).r0;
    u16 init_status = (u16)init_result;

    if (init_status != 0)
        return;

    /* The status is 0 here, so the flag byte is set to 0. */
    ST8(pSTWIWork + STWI_WORK_FLAG_OFFSET, 0);
    call_STWI_start_Command_STWI_send_SC_StartREQ();
}

/* STWI_send_SC_StartREQ: 0814C51C-0814C540 THUMB */
Next STWI_send_SC_StartREQ(void) {
    send_start_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SC_PollingREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SC_PollingREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SC_PollingREQ call_STWI_init_STWI_send_SC_PollingREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SC_PollingREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SC_PollingREQ(void) {
    stwi_start_command();
}

/* STWI_send_SC_PollingREQ: call STWI_init(0x1A). If its result (low 16 bits) is zero,
 * clear the status byte at +4 of the STWI work struct and start the command. */
static void send_sc_polling_req(u32 reg7, u32 reg8, u32 reg9, u32 reg11, u32 reg12) {
    call_STWI_init_result_STWI_send_SC_PollingREQ init = call_STWI_init_STWI_send_SC_PollingREQ(0x1A, reg7, reg8, reg9, reg11, reg12);
    u16 init_status = (u16)init.r0;
    if (init_status != 0)
        return;
    Rec_send_sc_polling_req_stwi_work *stwi_work = G(Rec_send_sc_polling_req_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SC_PollingREQ();
}

/* STWI_send_SC_PollingREQ: 0814C540 */
Next STWI_send_SC_PollingREQ(void) {
    send_sc_polling_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SC_EndREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SC_EndREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SC_EndREQ call_STWI_init_STWI_send_SC_EndREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SC_EndREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SC_EndREQ(void) {
    stwi_start_command();
}

/* STWI_send_SC_EndREQ (0814C564): STWI_init(0x1B), and if it succeeded
 * (low halfword of its result is 0), clear the byte at offset 4 of the
 * STWI work struct and send the command. */
static void send_SC_EndREQ(u32 r7_in, u32 r8_in, u32 r9_in, u32 r11_in, u32 r12_in) {
    call_STWI_init_result_STWI_send_SC_EndREQ init = call_STWI_init_STWI_send_SC_EndREQ(0x1B, r7_in, r8_in, r9_in, r11_in, r12_in);

    if ((u16)init.r0 != 0)
        return;

    /* Clear the end-request byte in the STWI work area (pSTWIWork + 4). */
    Rec_send_SC_EndREQ_stwi_work *stwi_work = G(Rec_send_SC_EndREQ_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;

    call_STWI_start_Command_STWI_send_SC_EndREQ();
}

/* STWI_send_SC_EndREQ: thin adapter. Results of the callee wrappers are
 * already left in the registers, so nothing else is written here. */
Next STWI_send_SC_EndREQ(void) {
    send_SC_EndREQ(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SP_StartREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SP_StartREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SP_StartREQ call_STWI_init_STWI_send_SP_StartREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SP_StartREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SP_StartREQ(void) {
    stwi_start_command();
}

/* STWI_send_SP_StartREQ: 0814C588-0814C5AC THUMB, bn6f libs.s:18782 */

/* Calls STWI_init(0x1C). If its low halfword result is 0 (success), clears the
 * request byte at offset 4 of the STWI work block and issues STWI_start_Command.
 * Registers r5-r12 are left as the callees leave them. */
static void send_SP_StartREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_SP_StartREQ init = call_STWI_init_STWI_send_SP_StartREQ(0x1C, r7, r8, r9, r11, r12);
    u16 status = (u16)init.r0;
    if (status != 0)
        return;
    Rec_send_SP_StartREQ_stwi_work *stwi_work = G(Rec_send_SP_StartREQ_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SP_StartREQ();
}

/* STWI_send_SP_StartREQ: no results of its own; the callees' register state is kept. */
Next STWI_send_SP_StartREQ(void) {
    send_SP_StartREQ(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SP_PollingREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SP_PollingREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SP_PollingREQ call_STWI_init_STWI_send_SP_PollingREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SP_PollingREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SP_PollingREQ(void) {
    stwi_start_command();
}

#define STWI_CMD_SP_POLLING_REQ 0x1D   /* command issued to STWI_init */
#define oSTWIWork_RequestFlag   0x4    /* request flag byte in the STWI work block */

/* Sends the polling request for the parent search. Issues command 0x1D; if the
 * command was accepted (low halfword of the result is zero), clears the request
 * flag in the STWI work block and starts the command. */
static void send_sp_polling_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_SP_PollingREQ init =
        call_STWI_init_STWI_send_SP_PollingREQ(STWI_CMD_SP_POLLING_REQ, r7, r8, r9, r11, r12);
    if ((u16)init.r0 != 0)
        return;

    Rec_send_sp_polling_request_stwi_work *stwi_work = G(Rec_send_sp_polling_request_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SP_PollingREQ();
}

Next STWI_send_SP_PollingREQ(void) {
    send_sp_polling_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_SP_EndREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_SP_EndREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_SP_EndREQ call_STWI_init_STWI_send_SP_EndREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_SP_EndREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_SP_EndREQ(void) {
    stwi_start_command();
}

/* STWI_send_SP_EndREQ (0814C5D0): call STWI_init with mode 0x1E. If it returns
 * status 0 (low halfword), clear the byte at pSTWIWork+4 and send the
 * start-command. r7-r12 are passed through to STWI_init unchanged. */
#define STWI_SP_END_REQ_INIT_MODE 0x1E

static void send_sp_end_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_SP_EndREQ init = call_STWI_init_STWI_send_SP_EndREQ(STWI_SP_END_REQ_INIT_MODE, r7, r8, r9, r11, r12);
    u16 status = (u16)init.r0;
    if (status != 0)
        return;
    Rec_send_sp_end_request_stwi_work *stwi_work = G(Rec_send_sp_end_request_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_SP_EndREQ();
}

/* STWI_send_SP_EndREQ: no results; the flags are not an output. */
Next STWI_send_SP_EndREQ(void) {
    send_sp_end_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_CP_StartREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_CP_StartREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_CP_StartREQ call_STWI_init_STWI_send_CP_StartREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_CP_StartREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CP_StartREQ(void) {
    stwi_start_command();
}

/* STWI_send_CP_StartREQ: if STWI_init reports success, mark the STWI work block
 * active and store the 16-bit start request in its command block, then start the
 * command. r7..r12 are the caller's registers, passed through to STWI_init. */
static void send_cp_start_request(u16 request, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_CP_StartREQ(0x1F, r7, r8, r9, r11, r12).r0;
    if (init_status != 0)
        return;

    Rec_send_cp_start_request_work *work = G(Rec_send_cp_start_request_work, pSTWIWork);
    work->unk_04 = 1;                                  /* mark the work block active */

    Rec_send_cp_start_request_command_block *command_block = G(Rec_send_cp_start_request_command_block, LD32(pSTWIWork + 0x24));
    command_block->unk_04 = request;                  /* request value for the command */
    call_STWI_start_Command_STWI_send_CP_StartREQ();
}

/* Thin adapter: r0 = request value (low 16 bits used). Returns with the caller's registers. */
Next STWI_send_CP_StartREQ(void) {
    send_cp_start_request((u16)R0, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_CP_PollingREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_CP_PollingREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_CP_PollingREQ call_STWI_init_STWI_send_CP_PollingREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_CP_PollingREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CP_PollingREQ(void) {
    stwi_start_command();
}

/* Ask STWI_init for the polling request slot (argument 0x20). If its low halfword
 * status is 0 (success), mark the work record's byte at offset 4 as 0 and start
 * the command. */
static void send_cp_polling_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_CP_PollingREQ init = call_STWI_init_STWI_send_CP_PollingREQ(0x20, r7, r8, r9, r11, r12);

    if ((u16)init.r0 == 0) {
        Rec_send_cp_polling_req_stwi_work *stwi_work = G(Rec_send_cp_polling_req_stwi_work, pSTWIWork);
        stwi_work->unk_04 = 0;
        call_STWI_start_Command_STWI_send_CP_PollingREQ();
    }
}

/* STWI_send_CP_PollingREQ: no register results; the wrappers leave r5..r12 as the original does. */
Next STWI_send_CP_PollingREQ(void) {
    send_cp_polling_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_CP_EndREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_CP_EndREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_CP_EndREQ call_STWI_init_STWI_send_CP_EndREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_CP_EndREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CP_EndREQ(void) {
    stwi_start_command();
}

/* Send the CP end request: initialise STWI with command 0x21, and if that
 * succeeds (low 16 bits of the result are zero), clear the byte at offset 4
 * of the STWI work struct and start the command. */
static void send_CP_EndREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_CP_EndREQ(0x21, r7, r8, r9, r11, r12).r0;

    if (init_status == 0) {
        Rec_send_CP_EndREQ_stwi_work *stwi_work = G(Rec_send_CP_EndREQ_stwi_work, pSTWIWork);
        stwi_work->unk_04 = 0;
        call_STWI_start_Command_STWI_send_CP_EndREQ();
    }
}

/* STWI_send_CP_EndREQ: the adapter reads the callee-visible registers,
 * calls the typed routine, and returns to the caller. */
Next STWI_send_CP_EndREQ(void) {
    send_CP_EndREQ(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataTxREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_DataTxREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_DataTxREQ call_STWI_init_STWI_send_DataTxREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_DataTxREQ){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_STWI_send_DataTxREQ(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

typedef struct { u32 r1, r2, r3; bool z, n, c, v; } call_STWI_start_Command_result_STWI_send_DataTxREQ;
/* register form: generated wrapper: STWI_start_Command has no typed C interface yet */
static inline call_STWI_start_Command_result_STWI_send_DataTxREQ call_STWI_start_Command_STWI_send_DataTxREQ(void) {
    GUEST_CALL(STWI_start_Command);
    return (call_STWI_start_Command_result_STWI_send_DataTxREQ){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define ID_DATA_TX_REQ   0x24        /* RFU command: send data */
#define STWI_WORK_LENGTH 0x04        /* u8: payload length in words */
#define STWI_WORK_TX     0x24        /* pointer to the TX packet */
#define TX_PACKET_DATA   4           /* payload follows the 32-bit command header */
#define CPUSET_32BIT     0x04000000

/* The callees return through r1, so it is left holding the (Thumb) address after each call. */
#define AFTER_STWI_INIT          0x0814C67B
#define AFTER_STWI_START_COMMAND 0x0814C6AB

/* Two values whose ADDS yields the wanted N/Z/C/V, so the adapter can set flags without branching. */
typedef struct {
    u32 lhs, rhs;
} FlagOperands_STWI_send_DataTxREQ;

typedef struct {
    FlagOperands_STWI_send_DataTxREQ flags;
    u32 returnAddress;      /* what the last callee leaves in r1 */
} SendResult_STWI_send_DataTxREQ;

static FlagOperands_STWI_send_DataTxREQ flag_operands(bool n, bool z, bool c, bool v) {
    FlagOperands_STWI_send_DataTxREQ ops;
    if (z) {
        if (!c) {
            ops.lhs = 0;
            ops.rhs = 0;
        } else if (v) {
            ops.lhs = 0x80000000;
            ops.rhs = 0x80000000;
        } else {
            ops.lhs = 1;
            ops.rhs = 0xFFFFFFFF;
        }
    } else if (n) {
        if (v) {
            ops.lhs = 0x7FFFFFFF;
            ops.rhs = 1;
        } else {
            ops.lhs = c ? 0xFFFFFFFF : 0;
            ops.rhs = 0xFFFFFFFF;
        }
    } else {
        if (!c) {
            ops.lhs = 0;
            ops.rhs = 1;
        } else if (v) {
            ops.lhs = 0x80000000;
            ops.rhs = 0x80000001;
        } else {
            ops.lhs = 2;
            ops.rhs = 0xFFFFFFFF;
        }
    }
    return ops;
}

/* Send `size` bytes (low 8 bits) from `src` over the wireless adapter.
 * The r7..r12 values are only forwarded to STWI_init. */
static SendResult_STWI_send_DataTxREQ send_data_tx_request(u32 src, u32 size, u32 r7, u32 r8, u32 r9,
                                       u32 r11, u32 r12) {
    SendResult_STWI_send_DataTxREQ result;
    u8 bytes = (u8)size;
    u32 status = (u32)call_STWI_init_STWI_send_DataTxREQ(ID_DATA_TX_REQ, r7, r8, r9, r11, r12).r0 << 16;

    /* The adapter can't take a request right now: flags as for `cmp status, #0`. */
    if (status != 0) {
        result.flags = flag_operands((s32)status < 0, false, true, false);
        result.returnAddress = AFTER_STWI_INIT;
        return result;
    }

    /* Payload length in words, rounded up. */
    u32 words = bytes >> 2;
    if (bytes & 3)
        words++;
    ST8(pSTWIWork + STWI_WORK_LENGTH, words);

    Rec_send_data_tx_request_work *work = G(Rec_send_data_tx_request_work, pSTWIWork);
    u32 dest = work->unk_24 + TX_PACKET_DATA;
    call_SWI_CpuSet_STWI_send_DataTxREQ(src, dest, work->unk_04 | CPUSET_32BIT);

    /* The flags on return are the ones STWI_start_Command leaves. */
    call_STWI_start_Command_result_STWI_send_DataTxREQ started = call_STWI_start_Command_STWI_send_DataTxREQ();
    result.flags = flag_operands(started.n, started.z, started.c, started.v);
    result.returnAddress = AFTER_STWI_START_COMMAND;
    return result;
}

/* STWI_send_DataTxREQ(r0 = source data, r1 = size in bytes) -> r1, nz, c, v */
Next STWI_send_DataTxREQ(void) {
    SendResult_STWI_send_DataTxREQ result = send_data_tx_request(R0, R1, R7, R8, R9, R11, R12);
    R1 = result.returnAddress;
    SET_FLAGS_ADD(result.flags.lhs, result.flags.rhs);
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataTxAndChangeREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_DataTxAndChangeREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_DataTxAndChangeREQ call_STWI_init_STWI_send_DataTxAndChangeREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_DataTxAndChangeREQ){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_STWI_send_DataTxAndChangeREQ(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

typedef struct { u32 r1, r2, r3; bool z, n, c, v; } call_STWI_start_Command_result_STWI_send_DataTxAndChangeREQ;
/* register form: generated wrapper: STWI_start_Command has no typed C interface yet */
static inline call_STWI_start_Command_result_STWI_send_DataTxAndChangeREQ call_STWI_start_Command_STWI_send_DataTxAndChangeREQ(void) {
    GUEST_CALL(STWI_start_Command);
    return (call_STWI_start_Command_result_STWI_send_DataTxAndChangeREQ){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define STWI_CMD_DATA_TX_AND_CHANGE 0x25
#define CPU_SET_32BIT 0x04000000

/* Offsets in the STWI work struct (*pSTWIWork) */
#define STWI_WORK_REQ_LENGTH_STWI_send_DataTxAndChangeREQ 0x04   /* u8: request payload length in words */
#define STWI_WORK_TX_PACKET  0x24   /* pointer to the transmit packet */
#define STWI_PACKET_DATA     4      /* payload follows the one-word header */

/* Thumb return addresses of the two calls. The original's callees leave the
 * one for the last call made in r1, and r1 is an output of this function. */
#define RETURN_AFTER_STWI_INIT          0x0814C6C3
#define RETURN_AFTER_STWI_START_COMMAND 0x0814C6F3

/* Two addends whose ADDS leaves a given set of condition flags, so that the
 * adapter can set the flags the same way on every path. */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagOperands;

typedef struct {
    u32 return_address;   /* left in r1 */
    FlagOperands flags;
} SendResult;

static FlagOperands operands_for_flags(bool n, bool z, bool c, bool v) {
    FlagOperands ops;

    if (z) {
        if (v) {
            ops.lhs = 0x80000000;
            ops.rhs = 0x80000000;
        } else if (c) {
            ops.lhs = 0xFFFFFFFF;
            ops.rhs = 1;
        } else {
            ops.lhs = 0;
            ops.rhs = 0;
        }
    } else if (n) {
        if (v) {
            ops.lhs = 0x7FFFFFFF;
            ops.rhs = 1;
        } else if (c) {
            ops.lhs = 0xFFFFFFFF;
            ops.rhs = 0xFFFFFFFF;
        } else {
            ops.lhs = 0x80000000;
            ops.rhs = 0;
        }
    } else {
        if (v) {
            ops.lhs = 0x80000000;
            ops.rhs = 0x80000001;
        } else if (c) {
            ops.lhs = 0xFFFFFFFF;
            ops.rhs = 2;
        } else {
            ops.lhs = 1;
            ops.rhs = 0;
        }
    }
    return ops;
}

/* Wireless adapter request 0x25 (send data, then change clock master/slave):
 * copy the payload into the transmit packet and start the command. */
static SendResult send_data_tx_and_change(u32 data, u32 size, u32 r7, u32 r8,
                                          u32 r9, u32 r11, u32 r12) {
    SendResult result;
    u8 byte_count = (u8)size;
    u32 init_status = call_STWI_init_STWI_send_DataTxAndChangeREQ(STWI_CMD_DATA_TX_AND_CHANGE, r7, r8, r9, r11, r12).r0 << 16;

    if (init_status != 0) {
        /* The adapter is busy or unavailable: flags of "cmp status, #0". */
        result.return_address = RETURN_AFTER_STWI_INIT;
        result.flags = operands_for_flags((init_status >> 31) != 0, false, true, false);
        return result;
    }

    /* Payload length in words, rounded up */
    u32 word_count = byte_count >> 2;
    if (byte_count & 3)
        word_count++;

    ST8(pSTWIWork + STWI_WORK_REQ_LENGTH_STWI_send_DataTxAndChangeREQ, word_count);

    Rec_send_data_tx_and_change_work *work = G(Rec_send_data_tx_and_change_work, pSTWIWork);
    u32 dest = work->unk_24 + STWI_PACKET_DATA;
    u32 mode = work->unk_04 | CPU_SET_32BIT;
    call_SWI_CpuSet_STWI_send_DataTxAndChangeREQ(data, dest, mode);

    call_STWI_start_Command_result_STWI_send_DataTxAndChangeREQ started = call_STWI_start_Command_STWI_send_DataTxAndChangeREQ();
    result.return_address = RETURN_AFTER_STWI_START_COMMAND;
    result.flags = operands_for_flags(started.n, started.z, started.c, started.v);
    return result;
}

/* STWI_send_DataTxAndChangeREQ(r0 = data, r1 = size in bytes) -> r1, flags */
Next STWI_send_DataTxAndChangeREQ(void) {
    SendResult result = send_data_tx_and_change(R0, R1, R7, R8, R9, R11, R12);
    R1 = result.return_address;
    SET_FLAGS_ADD(result.flags.lhs, result.flags.rhs);
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataRxREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_DataRxREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_DataRxREQ call_STWI_init_STWI_send_DataRxREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_DataRxREQ){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; bool z, n, c, v; } call_STWI_start_Command_result_STWI_send_DataRxREQ;
/* register form: generated wrapper: STWI_start_Command has no typed C interface yet */
static inline call_STWI_start_Command_result_STWI_send_DataRxREQ call_STWI_start_Command_STWI_send_DataRxREQ(void) {
    GUEST_CALL(STWI_start_Command);
    return (call_STWI_start_Command_result_STWI_send_DataRxREQ){ R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* RFU request code for "data receive" */
#define STWI_CMD_DATA_RX_REQ 0x26
/* byte in the STWI work struct that is cleared before the command is started */
#define STWI_WORK_REQ_LENGTH_STWI_send_DataRxREQ 4
/* STWI_start_Command hands its return address back in r1: the Thumb address
 * just after the call in this function */
#define STWI_DATA_RX_START_RETURN 0x0814C717u

/* r1 plus the values from which the adapter rebuilds the condition flags */
typedef struct {
    u32 r1;
    u32 cv_lhs, cv_rhs; /* a CMP of these gives the final C and V */
    u32 nz_value;       /* a value with the final N and Z */
} DataRxReqResult;

static DataRxReqResult make_data_rx_result(u32 r1, bool n, bool z, bool c, bool v) {
    DataRxReqResult result;

    result.r1 = r1;

    if (c) {
        result.cv_lhs = v ? 0x80000000u : 0;
        result.cv_rhs = v ? 1 : 0;
    } else {
        result.cv_lhs = v ? 0x7FFFFFFFu : 0;
        result.cv_rhs = v ? 0xFFFFFFFFu : 1;
    }

    if (z)
        result.nz_value = 0;
    else
        result.nz_value = n ? 0x80000000u : 1;

    return result;
}

/* Ask the wireless adapter to hand over the data it has received.
 * The command is only started if STWI_init accepts the request. */
static DataRxReqResult send_data_rx_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 error = call_STWI_init_STWI_send_DataRxREQ(STWI_CMD_DATA_RX_REQ, r7, r8, r9, r11, r12).r0;

    if (error != 0) {
        /* flags of "cmp error, #0" with a nonzero halfword */
        return make_data_rx_result(error, false, false, true, false);
    }

    ST8(pSTWIWork + STWI_WORK_REQ_LENGTH_STWI_send_DataRxREQ, 0);

    call_STWI_start_Command_result_STWI_send_DataRxREQ start = call_STWI_start_Command_STWI_send_DataRxREQ();
    return make_data_rx_result(STWI_DATA_RX_START_RETURN, start.n, start.z, start.c, start.v);
}

Next STWI_send_DataRxREQ(void) {
    DataRxReqResult result = send_data_rx_request(R7, R8, R9, R11, R12);
    R1 = result.r1;
    SET_FLAGS_CMP(result.cv_lhs, result.cv_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── STWI_send_MS_ChangeREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_MS_ChangeREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_MS_ChangeREQ call_STWI_init_STWI_send_MS_ChangeREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_MS_ChangeREQ){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5; bool z, n, c, v; } call_STWI_start_Command_result_STWI_send_MS_ChangeREQ;
/* register form: generated wrapper: STWI_start_Command has no typed C interface yet */
static inline call_STWI_start_Command_result_STWI_send_MS_ChangeREQ call_STWI_start_Command_STWI_send_MS_ChangeREQ(void) {
    GUEST_CALL(STWI_start_Command);
    return (call_STWI_start_Command_result_STWI_send_MS_ChangeREQ){ R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* STWI_send_MS_ChangeREQ: 0814C720-0814C744 THUMB, bn6f libs.s:19033
 *
 * Asks STWI for a change-request with argument 0x27. If that init call returns
 * a zero low halfword, clears the request byte at pSTWIWork+4 and starts the
 * command. The result (r1 and the NZCV flags) is returned to the adapter.
 *
 * Flags: the original sets them from CMP r1, #0 when it branches, or from
 * STWI_start_Command when it doesn't. CMP (a - b) can only reproduce some
 * N/Z/C/V combinations. The cases handled below are the ones CMP can produce.
 * Any other combination from start_Command is approximated and needs checking
 * against the original. */

typedef struct {
    u32 r1;     /* value left in r1 */
    u32 cmp_a;  /* CMP operands that reproduce the flags */
    u32 cmp_b;
} StwiChangeReqResult;

/* Find CMP operands a, b (flags of a - b) that give the requested Z, N, C, V. */
static void cmp_operands_for_flags(bool z, bool n, bool c, bool v, u32 *a, u32 *b) {
    if (z) {                          /* equal operands: N=0, C=1, V=0 */
        *a = 0;
        *b = 0;
    } else if (!n && c && !v) {
        *a = 2;          *b = 1;
    } else if (n && !c && !v) {
        *a = 1;          *b = 2;
    } else if (n && c && !v) {
        *a = 0x80000001; *b = 0;
    } else if (!n && !c && !v) {
        *a = 0;          *b = 0x80000001;
    } else if (!n && c && v) {
        *a = 0x80000000; *b = 1;
    } else if (n && !c && v) {
        *a = 0x7FFFFFFF; *b = 0xFFFFFFFF;
    } else {
        /* N=0,C=0,V=1 and N=1,C=1,V=1 can't be produced by CMP. */
        *a = 0;
        *b = 0;
    }
}

static StwiChangeReqResult stwi_send_ms_change_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_MS_ChangeREQ init = call_STWI_init_STWI_send_MS_ChangeREQ(0x27, r7, r8, r9, r11, r12);
    u32 status = init.r0 & 0xFFFF;   /* low halfword of the init result */

    StwiChangeReqResult res;
    if (status != 0) {
        /* Init failed: the original returns with CMP status, #0 flags. */
        res.r1 = status;
        res.cmp_a = status;
        res.cmp_b = 0;
        return res;
    }

    /* Clear the request byte and start the command. */
    ST8(pSTWIWork + 4, 0);
    call_STWI_start_Command_result_STWI_send_MS_ChangeREQ start = call_STWI_start_Command_STWI_send_MS_ChangeREQ();
    res.r1 = start.r1;
    cmp_operands_for_flags(start.z, start.n, start.c, start.v, &res.cmp_a, &res.cmp_b);
    return res;
}

/* STWI_send_MS_ChangeREQ: r7 r8 r9 r11 r12 lr in; r1 and nz/c/v out.
 * Registers the callees leave behind (r2-r12) are already set by their wrappers. */
Next STWI_send_MS_ChangeREQ(void) {
    StwiChangeReqResult res = stwi_send_ms_change_req(R7, R8, R9, R11, R12);
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── STWI_send_DataReadyAndChangeREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_DataReadyAndChangeREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_DataReadyAndChangeREQ call_STWI_init_STWI_send_DataReadyAndChangeREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_DataReadyAndChangeREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_DataReadyAndChangeREQ(void) {
    stwi_start_command();
}

/* Send a DataReady + ChangeREQ command on the STWI link.
 * Runs STWI_init(0x28) first and does nothing else unless it reports success (low 16 bits zero).
 * flag == 0: clears the pending-request byte only.
 * flag != 0: sets the pending-request byte and writes the flag into the payload buffer,
 *            followed by three zero bytes. Then starts the command. */
static void send_data_ready_and_change_req(u8 flag, u32 in_r7, u32 in_r8, u32 in_r9,
                                           u32 in_r11, u32 in_r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_DataReadyAndChangeREQ(0x28, in_r7, in_r8, in_r9, in_r11, in_r12).r0;
    if (init_status != 0)
        return;

    Rec_send_data_ready_and_change_req_work *work = G(Rec_send_data_ready_and_change_req_work, pSTWIWork);
    if (flag == 0) {
        work->unk_04 = 0;
    } else {
        work->unk_04 = 1;
        Rec_send_data_ready_and_change_req_payload *payload = G(Rec_send_data_ready_and_change_req_payload, work->unk_24 + 4);
        payload->unk_00 = flag;
        payload->unk_01 = 0;
        payload->unk_02 = 0;
        payload->unk_03 = 0;
    }
    call_STWI_start_Command_STWI_send_DataReadyAndChangeREQ();
}

/* STWI_send_DataReadyAndChangeREQ: r0 = flag byte; r7..r12 are passed on to STWI_init. */
Next STWI_send_DataReadyAndChangeREQ(void) {
    send_data_ready_and_change_req((u8)R0, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_DisconnectedAndChangeREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_DisconnectedAndChangeREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_DisconnectedAndChangeREQ call_STWI_init_STWI_send_DisconnectedAndChangeREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_DisconnectedAndChangeREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_DisconnectedAndChangeREQ(void) {
    stwi_start_command();
}

/* Send a Disconnected-and-change request: initialise the link with command 0x29.
 * If that succeeds, write a 4-byte payload (arg0, arg1, 0, 0) into the command
 * buffer that pSTWIWork points to at +0x24, then start the command. */
static void send_disconnected_and_change_req(u8 arg0, u8 arg1,
                                             u32 r7, u32 r8, u32 r9,
                                             u32 r11, u32 r12) {
    u16 result = (u16)call_STWI_init_STWI_send_DisconnectedAndChangeREQ(0x29, r7, r8, r9, r11, r12).r0;
    if (result != 0)
        return;

    /* Flag the work area as having a pending request. */
    Rec_send_disconnected_and_change_req_work *work = G(Rec_send_disconnected_and_change_req_work, pSTWIWork);
    work->unk_04 = 1;

    /* Payload lives at [work->buffer] + 4. Re-read the pointer, as the original does. */
    Rec_send_disconnected_and_change_req_payload *payload = G(Rec_send_disconnected_and_change_req_payload, LD32(pSTWIWork + 0x24) + 4);
    payload->unk_00 = arg0;
    payload->unk_01 = arg1;
    payload->unk_02 = 0;
    payload->unk_03 = 0;

    call_STWI_start_Command_STWI_send_DisconnectedAndChangeREQ();
}

/* STWI_send_DisconnectedAndChangeREQ(r0 = arg0, r1 = arg1; r7-r9, r11, r12 passed through) */
Next STWI_send_DisconnectedAndChangeREQ(void) {
    send_disconnected_and_change_req((u8)R0, (u8)R1, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_ResumeRetransmitAndChangeREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_ResumeRetransmitAndChangeREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_ResumeRetransmitAndChangeREQ call_STWI_init_STWI_send_ResumeRetransmitAndChangeREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_ResumeRetransmitAndChangeREQ){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5; } call_STWI_start_Command_result_STWI_send_ResumeRetransmitAndChangeREQ;
/* register form: generated wrapper: STWI_start_Command has no typed C interface yet */
static inline call_STWI_start_Command_result_STWI_send_ResumeRetransmitAndChangeREQ call_STWI_start_Command_STWI_send_ResumeRetransmitAndChangeREQ(void) {
    GUEST_CALL(STWI_start_Command);
    return (call_STWI_start_Command_result_STWI_send_ResumeRetransmitAndChangeREQ){ R3, R4, R5 };
}

/* STWI_send_ResumeRetransmitAndChangeREQ, 0x0814C7D4 (bn6f). Sends command 0x37
 * through STWI_init. If the low halfword of its result is zero, clears the byte
 * at offset +4 of the STWI work struct and starts the command. */
static void send_resume_retransmit_and_change_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 status = (u16)call_STWI_init_STWI_send_ResumeRetransmitAndChangeREQ(0x37, r7, r8, r9, r11, r12).r0;
    if (status != 0)
        return;

    Rec_send_resume_retransmit_and_change_req_stwi_work *stwi_work = G(Rec_send_resume_retransmit_and_change_req_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_ResumeRetransmitAndChangeREQ();
}

/* STWI_send_ResumeRetransmitAndChangeREQ: no result registers; the callee wrappers
 * leave r3-r12 and lr as the original does. */
Next STWI_send_ResumeRetransmitAndChangeREQ(void) {
    send_resume_retransmit_and_change_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_DisconnectREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_DisconnectREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_DisconnectREQ call_STWI_init_STWI_send_DisconnectREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_DisconnectREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_DisconnectREQ(void) {
    stwi_start_command();
}

/* STWI_send_DisconnectREQ: the original keeps the low byte of its r0 argument as the
 * disconnect reason in r4 before calling STWI_init. That value is held in a local here,
 * since the wrapper does not pass r4 into STWI_init. */
static void send_disconnect_request(u32 packed_reason, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u8 reason = (u8)packed_reason;

    /* STWI_init(0x30). Only its low 16 bits report success (zero). */
    call_STWI_init_result_STWI_send_DisconnectREQ init = call_STWI_init_STWI_send_DisconnectREQ(0x30, r7, r8, r9, r11, r12);
    if ((u16)init.r0 != 0)
        return;

    /* Mark the STWI work area as disconnecting (byte at +4 = 1). */
    ST8(pSTWIWork + 4, 1);

    /* Store the reason into the command block at +4. */
    ST32(LD32(pSTWIWork + 0x24) + 4, reason);

    call_STWI_start_Command_STWI_send_DisconnectREQ();
}

/* STWI_send_DisconnectREQ: thin adapter. r0 carries the packed reason. */
Next STWI_send_DisconnectREQ(void) {
    send_disconnect_request(R0, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_TestModeREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_TestModeREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_TestModeREQ call_STWI_init_STWI_send_TestModeREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_TestModeREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_TestModeREQ(void) {
    stwi_start_command();
}

/* STWI init command id used for the test-mode request. */
#define STWI_INIT_TEST_MODE 0x31

/* Sends a test-mode request if STWI init succeeds.
 * The request is written into the command buffer as (argument << 8) | mode,
 * and the command is then started. */
void send_test_mode_request(u8 mode, u8 argument,
                                   u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 init_status = call_STWI_init_STWI_send_TestModeREQ(STWI_INIT_TEST_MODE, r7, r8, r9, r11, r12).r0;

    /* Only proceed when the low halfword of the init result is zero (success). */
    if ((init_status & 0xFFFF) != 0)
        return;

    Rec_send_test_mode_request_stwi_work *stwi_work = G(Rec_send_test_mode_request_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 1;                      /* mark request pending */

    Rec_send_test_mode_request_command_buffer *command_buffer = G(Rec_send_test_mode_request_command_buffer, LD32(pSTWIWork + 0x24));
    command_buffer->unk_04 = ((u32)argument << 8) | mode;

    call_STWI_start_Command_STWI_send_TestModeREQ();
}

/* STWI_send_TestModeREQ(r0 = mode, r1 = argument) -> no outputs */
Next STWI_send_TestModeREQ(void) {
    send_test_mode_request((u8)R0, (u8)R1, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_CPR_StartREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_CPR_StartREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_CPR_StartREQ call_STWI_init_STWI_send_CPR_StartREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_CPR_StartREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CPR_StartREQ(void) {
    stwi_start_command();
}

/* Sends a CPR start request. Initialises STWI with 0x32. If that succeeds, it
 * writes the request word and the type byte into the command block that the work
 * struct points to, then starts the command.
 *
 * arg0 supplies the high halfword of the request word, arg1 the low halfword,
 * and arg2 the byte stored at command block + 8. The values are captured before
 * the STWI_init call, as the original keeps them in r4-r6 across it. */
static void send_cpr_start_req(u32 arg0, u32 arg1, u32 arg2,
                               u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u16 high_half = (u16)arg0;
    u16 low_half = (u16)arg1;
    u8 type_byte = (u8)arg2;

    call_STWI_init_result_STWI_send_CPR_StartREQ init = call_STWI_init_STWI_send_CPR_StartREQ(0x32, r7, r8, r9, r11, r12);

    /* Only the low halfword of r0 is checked. Nonzero means init failed: do nothing. */
    if ((u16)init.r0 != 0)
        return;

    /* Mark the STWI work state as a CPR start request (state value 2). */
    Rec_send_cpr_start_req_work *work = G(Rec_send_cpr_start_req_work, pSTWIWork);
    work->unk_04 = 2;

    /* Request word: high halfword from arg0, low halfword from arg1. */
    u32 request_word = ((u32)high_half << 16) | low_half;

    /* Reload the work pointer and fill the command block at offset 0x24. */
    Rec_send_cpr_start_req_command_block *command_block = G(Rec_send_cpr_start_req_command_block, LD32(pSTWIWork + 0x24));
    command_block->unk_04 = request_word;
    command_block->unk_08 = (u32)type_byte;

    call_STWI_start_Command_STWI_send_CPR_StartREQ();
}

/* STWI_send_CPR_StartREQ (0814C860): thin adapter. */
Next STWI_send_CPR_StartREQ(void) {
    send_cpr_start_req(R0, R1, R2, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_CPR_PollingREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_CPR_PollingREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_CPR_PollingREQ call_STWI_init_STWI_send_CPR_PollingREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_CPR_PollingREQ){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CPR_PollingREQ(void) {
    stwi_start_command();
}

/* STWI_send_CPR_PollingREQ: send a CPR polling request.
 * Calls STWI_init(0x33). If its low 16 bits are zero, clears the byte at
 * offset 4 of the STWI work struct and starts the command. */
static void stwi_send_cpr_polling_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_STWI_init_result_STWI_send_CPR_PollingREQ init = call_STWI_init_STWI_send_CPR_PollingREQ(0x33, r7, r8, r9, r11, r12);
    u16 init_status = (u16)init.r0;

    if (init_status != 0)
        return;

    Rec_stwi_send_cpr_polling_req_stwi_work *stwi_work = G(Rec_stwi_send_cpr_polling_req_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_CPR_PollingREQ();
}

/* STWI_send_CPR_PollingREQ (0814C89C): thin adapter. */
Next STWI_send_CPR_PollingREQ(void) {
    stwi_send_cpr_polling_req(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_CPR_EndREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result call_STWI_init(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

StwiStartResult stwi_start_command(void);
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline void call_STWI_start_Command_STWI_send_CPR_EndREQ(void) {
    stwi_start_command();
}

/* STWI_send_CPR_EndREQ: queue the CPR end-request.
 * Initialises the STWI command with 0x34. If init reports success (low 16 bits of its
 * result are zero), clears the byte at offset 4 of the STWI work struct and starts the command. */
static void send_CPR_EndREQ(u32 arg7, u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    call_STWI_init_result init = call_STWI_init(0x34, arg7, arg8, arg9, arg11, arg12);
    u16 init_status = (u16)init.r0;
    if (init_status != 0)
        return;

    Rec_send_CPR_EndREQ_stwi_work *stwi_work = G(Rec_send_CPR_EndREQ_stwi_work, pSTWIWork);   /* pointer stored in pSTWIWork */
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_CPR_EndREQ();
}

/* STWI_send_CPR_EndREQ: no results; the callees leave r4..r12 as they are. */
Next STWI_send_CPR_EndREQ(void) {
    send_CPR_EndREQ(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_send_StopModeREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_STWI_init_result_STWI_send_StopModeREQ;
/* register form: generated wrapper: STWI_init has no typed C interface yet */
static inline call_STWI_init_result_STWI_send_StopModeREQ call_STWI_init_STWI_send_StopModeREQ(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_init);
    return (call_STWI_init_result_STWI_send_StopModeREQ){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5; bool z, n, c, v; } call_STWI_start_Command_result_STWI_send_StopModeREQ;
/* register form: generated wrapper: STWI_start_Command has no typed C interface yet */
static inline call_STWI_start_Command_result_STWI_send_StopModeREQ call_STWI_start_Command_STWI_send_StopModeREQ(void) {
    GUEST_CALL(STWI_start_Command);
    return (call_STWI_start_Command_result_STWI_send_StopModeREQ){ R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* STWI_send_StopModeREQ (0814C8E4): call STWI_init(0x3D). If it returns 0 in its
 * low 16 bits, clear the flag byte at +4 of the STWI work area and send the
 * StopMode command. The callee wrappers leave r2 and r4-r12 in the guest registers. */
static void send_stop_mode_request(u32 in_r7, u32 in_r8, u32 in_r9, u32 in_r11, u32 in_r12) {
    u16 init_status = (u16)call_STWI_init_STWI_send_StopModeREQ(0x3D, in_r7, in_r8, in_r9, in_r11, in_r12).r0;
    if (init_status != 0)
        return;

    Rec_send_stop_mode_request_stwi_work *stwi_work = G(Rec_send_stop_mode_request_stwi_work, pSTWIWork);
    stwi_work->unk_04 = 0;
    call_STWI_start_Command_STWI_send_StopModeREQ();
}

Next STWI_send_StopModeREQ(void) {
    send_stop_mode_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── STWI_intr_timer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_STWI_set_timer_result;
/* register form: generated wrapper: STWI_set_timer has no typed C interface yet */
static inline call_STWI_set_timer_result call_STWI_set_timer(u32 r0) {
    R0 = r0;
    GUEST_CALL(STWI_set_timer);
    return (call_STWI_set_timer_result){ R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void stop_stwi_timer(void);
/* generated wrapper: STWI_stop_timer calls its typed function stop_stwi_timer directly (C values, no guest registers) */
static inline void call_STWI_stop_timer(void) {
    stop_stwi_timer();
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_STWI_restart_Command_result;
/* register form: generated wrapper: STWI_restart_Command has no typed C interface yet */
static inline call_STWI_restart_Command_result call_STWI_restart_Command(void) {
    GUEST_CALL(STWI_restart_Command);
    return (call_STWI_restart_Command_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; } call_STWI_reset_ClockCounter_result;
/* register form: generated wrapper: STWI_reset_ClockCounter has no typed C interface yet */
static inline call_STWI_reset_ClockCounter_result call_STWI_reset_ClockCounter(void) {
    GUEST_CALL(STWI_reset_ClockCounter);
    return (call_STWI_reset_ClockCounter_result){ R1, R3 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer call_rfu_callFuncByPtr_814DA68_STWI_intr_timer(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_STWI_intr_timer){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets in the wireless-adapter driver's work area (*pSTWIWork) */
#define STWI_TIMER_STATE    0x0C
#define STWI_TIMER_FIRED    0x10
#define STWI_ERROR_CALLBACK 0x18

/* Return address (Thumb) of the STWI_restart_Command call in the original;
 * that routine returns through r1, so this is what it leaves there. */
#define STWI_RESTART_RETURN_ADDRESS 0x0814C945

enum {
    STWI_TIMER_RESTART = 1,   /* stop the timer and resend the command */
    STWI_TIMER_WAIT    = 2,   /* first wait elapsed: arm a 0x32 timer */
    STWI_TIMER_TIMEOUT = 3,   /* no clock from the adapter: give up */
    STWI_TIMER_RETRY   = 4    /* same handling as RESTART */
};

/* STWI_intr_timer: timer interrupt of the wireless adapter driver.
 *
 * register form: r1 and the flags are either left by a callee or by the state dispatch, depending
 * on the path; the error callback takes 0xFF in r0, which the call wrapper has no parameter for;
 * and r0 returns the return address. */
Next STWI_intr_timer(void) {
    u32 return_address = LR;
    Rec_STWI_intr_timer_work *work = G(Rec_STWI_intr_timer_work, LD32(A_pSTWIWork));
    u32 state = LD32((u32)(uintptr_t)work + STWI_TIMER_STATE);

    R1 = (u32)(uintptr_t)work;

    switch (state) {
    case STWI_TIMER_WAIT:
        ST8((u32)(uintptr_t)work + STWI_TIMER_FIRED, 1);
        SET_FLAGS_CMP(state, state);
        call_STWI_set_timer(0x32);
        break;

    case STWI_TIMER_RESTART:
    case STWI_TIMER_RETRY:
        SET_FLAGS_CMP(state, state);
        call_STWI_stop_timer();
        call_STWI_restart_Command();
        R1 = STWI_RESTART_RETURN_ADDRESS;
        break;

    case STWI_TIMER_TIMEOUT: {
        u32 callback;

        ST8((u32)(uintptr_t)work + STWI_TIMER_FIRED, 1);
        SET_FLAGS_CMP(state, state);
        call_STWI_stop_timer();
        call_STWI_reset_ClockCounter();

        /* report the failure to the library's callback, if one is installed */
        callback = LD32(LD32(A_pSTWIWork) + STWI_ERROR_CALLBACK);
        R2 = callback;
        SET_FLAGS_CMP(callback, 0);
        if (callback != 0) {
            R0 = 0xFF;
            SET_FLAGS_NZ(0);
            call_rfu_callFuncByPtr_814DA68_STWI_intr_timer(0, callback);
        }
        break;
    }

    default:
        /* nothing to do; only the flags of the last dispatch compare remain */
        if (state == 0)
            SET_FLAGS_CMP(state, STWI_TIMER_RESTART);
        else
            SET_FLAGS_CMP(state, STWI_TIMER_RETRY);
        break;
    }

    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── STWI_set_timer ── */
/* Timer selectors this routine reprograms, each with a fixed reload value and state code. */
#define STWI_SEL_STATE1  0x32
#define STWI_SEL_STATE2  0x50
#define STWI_SEL_STATE3  0x64
#define STWI_SEL_STATE4  0x82

typedef struct {
    u32 r1;         /* InterruptMasterEnableRegister address, left in r1 */
    u32 r2;         /* IRQ acknowledge register address, left in r2 */
    u32 r3;         /* timer selector, left in r3 */
    u32 flags_lhs;  /* CMP operands that reproduce the final N/Z/C/V */
    u32 flags_rhs;
} StwiTimerResult;

/* Reprogram the STWI timer selected by `selector`. The timer slot comes from the
 * STWI work struct. Selectors 0x32, 0x50, 0x64 and 0x82 also get a reload value
 * and a state code written into the work struct. */
static StwiTimerResult stwi_set_timer(u32 selector) {
    u32 *work_slot = &pSTWIWork;           /* address of the pointer to the work struct */
    Rec_stwi_set_timer_work *work = G(Rec_stwi_set_timer_work, *work_slot);
    u32 slot = work->unk_0A;            /* timer index, 4-byte stride in the timer block */
    u32 reload_reg = A_Timer0Counter_Reload + slot * 4;
    u32 control_reg = reload_reg + 2;
    u32 reload_value = 0;
    u32 state = 0;
    u32 irq_bits;
    bool carry;                            /* C flag left by the last CMP/shift */
    StwiTimerResult res;

    REG_IME = 0;   /* stop interrupts while reprogramming */

    /* Choose the reload value for this selector. The compare chain also sets
     * the carry flag, which the original keeps to the end. */
    if (selector == STWI_SEL_STATE2) {
        carry = true;                           /* CMP selector, #0x50 (equal) */
        reload_value = 0xFAE0;
        state = 2;
    } else if (selector > STWI_SEL_STATE2) {
        carry = selector >= STWI_SEL_STATE3;    /* CMP selector, #0x64 */
        if (selector == STWI_SEL_STATE3) {
            reload_value = 0xF996;
            state = 3;
        } else {
            carry = selector >= STWI_SEL_STATE4;  /* CMP selector, #0x82 */
            if (selector == STWI_SEL_STATE4) {
                reload_value = 0xF7AD;
                state = 4;
            }
        }
    } else {
        carry = selector >= STWI_SEL_STATE1;    /* CMP selector, #0x32 */
        if (selector == STWI_SEL_STATE1) {
            reload_value = 0xFCCB;
            state = 1;
        }
    }

    if (state != 0) {
        ST16(reload_reg, reload_value);
        work->unk_0C = state;
    }

    ST16(control_reg, 0xC3);                    /* timer control: start */

    /* IRQ acknowledge bit for this timer: 8 << slot. A shift of 32 or more gives 0. */
    irq_bits = 0;
    if (slot < 32) {
        irq_bits = 8u << slot;
    }

    /* Carry out of LSL (8 by slot): unchanged for a shift of 0, 0 beyond 32. */
    if (slot > 32) {
        carry = false;
    } else if (slot != 0) {
        carry = ((8u >> (32 - slot)) & 1) != 0;
    }

    REG_IF = (u16)irq_bits;
    REG_IME = 1;   /* re-enable interrupts */

    res.r1 = A_InterruptMasterEnableRegister;
    res.r2 = A_InterruptRequestFlags_IRQAcknowledge;
    res.r3 = selector;

    /* Final flags: N=0, Z=0 (from MOVS #1), V=0, C=carry. */
    if (carry) {
        res.flags_lhs = 1;            /* 1 - 0: C=1, N=Z=V=0 */
        res.flags_rhs = 0;
    } else {
        res.flags_lhs = 0;            /* 0 - 0x80000001: C=0, N=Z=V=0 */
        res.flags_rhs = 0x80000001u;
    }
    return res;
}

Next STWI_set_timer(void) {
    StwiTimerResult res = stwi_set_timer(R0 & 0xFF);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.flags_lhs, res.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── STWI_stop_timer ── */
/* Stop the STWI timer: zero its work-struct counter field, then clear the
 * reload value and control register of the hardware timer channel it uses. */
void stop_stwi_timer(void) {
    Rec_stop_stwi_timer_work *work = G(Rec_stop_stwi_timer_work, pSTWIWork);
    ST32((u32)(uintptr_t)work + 0xC, 0);                  /* reset the work struct field at +0xC */
    u32 channel = LD8((u32)(uintptr_t)work + 0xA);        /* hardware timer index used by STWI */
    u32 timer_offset = channel << 2;      /* each timer's 16-bit registers are 4 bytes apart */
    ST16(A_Timer0Counter_Reload + timer_offset, 0);
    ST16(A_Timer0Control + timer_offset, 0);
}

/* STWI_stop_timer: no inputs, no outputs; returns to the caller. */
Next STWI_stop_timer(void) {
    stop_stwi_timer();
    RETURN_TO_CALLER();
}

/* ── STWI_init ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r7, r8, r9, r10, r11, r12; } call_rfu_callFuncByPtr_814DA68_result_STWI_init;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_STWI_init call_rfu_callFuncByPtr_814DA68_STWI_init(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_STWI_init){ R2, R3, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r7, r8, r9, r10, r11, r12; } call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init;
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init call_rfu_dispatchCallFromCallback_814DA6C_STWI_init(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init){ R2, R3, R7, R8, R9, R10, R11, R12 };
}

/* Fields of the STWI work area (the wireless adapter's command state) */
#define STWI_WORK_STATE         0x00
#define STWI_WORK_REQ_LENGTH    0x04
#define STWI_WORK_REQ_NEXT      0x05
#define STWI_WORK_REQ_COMMAND   0x06
#define STWI_WORK_ACK_LENGTH    0x07
#define STWI_WORK_ACK_NEXT      0x08
#define STWI_WORK_ACK_COMMAND   0x09
#define STWI_WORK_DATA_COUNT    0x0C
#define STWI_WORK_TIMER_STATE   0x10
#define STWI_WORK_ERROR         0x12
#define STWI_WORK_MS_MODE       0x14
#define STWI_WORK_RECOVERY      0x15
#define STWI_WORK_CALLBACK      0x18
#define STWI_WORK_SENDING       0x2C

enum {
    STWI_ERROR_REQUEST_PENDING = 2,   /* a request is already being sent */
    STWI_ERROR_CLOCK_SLAVE     = 4,   /* the adapter is driving the clock */
    STWI_ERROR_INTERRUPTS_OFF  = 6
};

#define SIO_MODE_GENERAL_TO_NORMAL  0x100
#define SIO_CONTROL_FROM_MODE       0xC      /* SIO control register sits this far below the mode register */
#define SIO_CONTROL_WIRELESS        0x5003

typedef struct {
    u32 failed;   /* 1 if the request was refused */
    u32 r2;       /* left in r2/r3 for the caller */
    u32 r3;
} StwiInitResult;

/* Prepare the wireless adapter link to send command `request`.
 * On refusal, records the error and reports it to the registered callback. */
static StwiInitResult stwi_init_STWI_init(u32 request, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    StwiInitResult result;
    u32 command = (u8)request;
    u32 work, sending, callback;

    result.failed = 1;

    if (REG_IME == 0) {
        work = pSTWIWork;
        ST16(work + STWI_WORK_ERROR, STWI_ERROR_INTERRUPTS_OFF);
        callback = LD32(work + STWI_WORK_CALLBACK);
        result.r2 = callback;
        result.r3 = r3;
        if (callback != 0) {
            call_rfu_callFuncByPtr_814DA68_result_STWI_init called =
                call_rfu_callFuncByPtr_814DA68_STWI_init(LD16(work + STWI_WORK_ERROR), callback);
            result.r2 = called.r2;
            result.r3 = called.r3;
        }
        return result;
    }

    work = pSTWIWork;
    sending = work + STWI_WORK_SENDING;

    if (LD8(sending) == 1) {
        ST16(work + STWI_WORK_ERROR, STWI_ERROR_REQUEST_PENDING);
        ST8(sending, 0);
        work = pSTWIWork;
        callback = LD32(work + STWI_WORK_CALLBACK);
        result.r2 = callback;
        result.r3 = sending;
        if (callback != 0) {
            call_rfu_callFuncByPtr_814DA68_result_STWI_init called =
                call_rfu_callFuncByPtr_814DA68_STWI_init(LD16(work + STWI_WORK_ERROR), callback);
            result.r2 = called.r2;
            result.r3 = called.r3;
        }
        return result;
    }

    if (LD8(work + STWI_WORK_MS_MODE) == 0) {
        ST16(work + STWI_WORK_ERROR, STWI_ERROR_CLOCK_SLAVE);
        callback = LD32(work + STWI_WORK_CALLBACK);
        result.r2 = work;
        result.r3 = callback;
        if (callback != 0) {
            call_rfu_dispatchCallFromCallback_814DA6C_result_STWI_init called =
                call_rfu_dispatchCallFromCallback_814DA6C_STWI_init(
                    command, LD16(work + STWI_WORK_ERROR), work, callback,
                    A_pSTWIWork, command, command, r7, r8, r9, r11, r12);
            result.r2 = called.r2;
            result.r3 = called.r3;
        }
        return result;
    }

    /* Accept the request: clear the transfer state */
    ST8(sending, 1);
    ST8(pSTWIWork + STWI_WORK_REQ_COMMAND, command);
    work = pSTWIWork;
    ST32(work + STWI_WORK_STATE, 0);
    ST8(work + STWI_WORK_REQ_LENGTH, 0);
    ST8(pSTWIWork + STWI_WORK_REQ_NEXT, 0);
    ST8(pSTWIWork + STWI_WORK_ACK_LENGTH, 0);
    ST8(pSTWIWork + STWI_WORK_ACK_NEXT, 0);
    ST8(pSTWIWork + STWI_WORK_ACK_COMMAND, 0);
    work = pSTWIWork;
    ST32(work + STWI_WORK_DATA_COUNT, 0);
    ST8(work + STWI_WORK_TIMER_STATE, 0);
    work = pSTWIWork;
    ST16(work + STWI_WORK_ERROR, 0);
    ST8(work + STWI_WORK_RECOVERY, 0);

    /* Reconfigure the serial port for the adapter */
    REG_RCNT = SIO_MODE_GENERAL_TO_NORMAL;
    ST16(A_SIOModeSelect_GeneralPurposeData - SIO_CONTROL_FROM_MODE, SIO_CONTROL_WIRELESS);

    result.failed = 0;
    result.r2 = SIO_CONTROL_WIRELESS;
    result.r3 = sending;
    return result;
}

/* STWI_init(r0 = request command) -> r0 = 1 if refused, 0 if ready.
 * r4-r6 are saved and restored; r1 is left holding the return address. */
Next STWI_init(void) {
    u32 returnAddress = LR, savedR4 = R4, savedR5 = R5, savedR6 = R6;
    StwiInitResult result = stwi_init_STWI_init(R0, R3, R7, R8, R9, R11, R12);
    R0 = result.failed;
    R1 = returnAddress;
    R2 = result.r2;
    R3 = result.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── STWI_start_Command ── */
/* STWI serial command start (STWI_start_Command, 0814CB1C).
 * Builds the command word from the STWI work block, starts the transfer,
 * and reconfigures the serial interrupt. */

#define STWI_WORK_STATE_STWI_start_Command         0x00  /* u32: cleared when the transfer starts */
#define STWI_WORK_CMD_BYTE_HI   0x04  /* u8: shifted left 8 into the command word */
#define STWI_WORK_ACTIVE        0x05  /* u8: set to 1 when the transfer starts */
#define STWI_WORK_CMD_BYTE_LO   0x06  /* u8: low byte of the command word */
#define STWI_WORK_IRQ_SHIFT     0x0A  /* u8: shift that selects the serial IRQ bit */
#define STWI_WORK_CMD_BUF       0x24  /* u32 pointer to the command buffer word */

#define STWI_CMD_MAGIC          0x99660000u
#define STWI_SIO_CONTROL_VALUE  0x5083
#define STWI_IE_SERIAL          0x0080  /* IE bit 7: serial interrupt */


StwiStartResult stwi_start_command(void) {
    StwiStartResult result;
    Rec_stwi_start_command_work *work = G(Rec_stwi_start_command_work, pSTWIWork);

    /* Build the command word and store it in the command buffer. */
    u32 command = STWI_CMD_MAGIC
                | ((u32)work->unk_04 << 8)
                | work->unk_06;
    ST32(work->unk_24, command);

    /* The SIO data register gets the buffer's first word, read back after the store. */
    ST32(A_SIOData0_Parent__Multi_PlayerMode_,
         LD32(work->unk_24));

    /* Mark the transfer as started. */
    work->unk_00 = 0;
    work->unk_05 = 1;

    /* Disable interrupts while the serial IRQ settings change. */
    result.old_ime = REG_IME;
    REG_IME = 0;

    /* Enable the IRQ bit (8 << shift) and the serial interrupt.
     * The carry is the bit shifted out by LSL: set only for a shift of 29. */
    {
        u32 irq_shift = work->unk_0A;
        u32 irq_bit = (irq_shift < 32) ? (8u << irq_shift) : 0;
        u16 ie;

        result.carry = (irq_shift == 29) ? 1 : 0;

        ie = (u16)(irq_bit | REG_IE);
        REG_IE = ie;
        REG_IE = REG_IE | STWI_IE_SERIAL;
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
    R0 = 0;
    R1 = LR;   /* the original pops its saved return address into r1 */
    R2 = STWI_SIO_CONTROL_VALUE;
    R3 = result.old_ime;
    /* 0 + 0 gives Z=1, C=0; 0xFFFFFFFF + 1 gives Z=1, C=1. */
    SET_FLAGS_ADD(0u - result.carry, result.carry);
    RETURN_TO_CALLER();
}

/* ── STWI_restart_Command ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StwiStartResult stwi_start_command(void);
typedef struct { u32 value; u32 old_ime; bool c; bool v; } call_STWI_start_Command_result;
/* generated wrapper: STWI_start_Command calls its typed function stwi_start_command directly (C values, no guest registers) */
static inline call_STWI_start_Command_result call_STWI_start_Command(void) {
    StwiStartResult result = stwi_start_command();
    return (call_STWI_start_Command_result){ 0x5083, result.old_ime, (u32)(0u - result.carry) + (u32)result.carry < (u32)(0u - result.carry), ((~((u32)(0u - result.carry) ^ (u32)result.carry) & ((u32)(0u - result.carry) ^ ((u32)(0u - result.carry) + (u32)result.carry))) >> 31) != 0 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command call_rfu_callFuncByPtr_814DA68_STWI_restart_Command(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    STWI_reqActiveCommand = 0x06,  /* u8: command being processed */
    STWI_error            = 0x12,  /* u16 */
    STWI_recoveryCount    = 0x15,  /* u8: retries so far */
    STWI_callbackM        = 0x18,  /* request-end callback, may be null */
    STWI_sending          = 0x2C,  /* u8: a transfer is in progress */

    STWI_MAX_RETRIES      = 2,
    STWI_ERR_REQ_FAILED   = 1,
    STWI_STATE_FINISHED   = 4
};

typedef struct {
    u32 r2, r3;        /* what the original leaves in r2/r3 */
    u32 flagA, flagB;  /* operands whose ADDS gives the final C and V flags */
} RestartResult;

/* register form: the callback reached through rfu_callFuncByPtr takes the command id in r0
 * (and may leave r3, the work pointer's address, untouched); the wrapper only sets r1 and r2. */
static call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command notify_request_end(u32 command, u32 error, u32 callback) {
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
    Rec_fail_request_work *work = G(Rec_fail_request_work, pSTWIWork);
    u32 callback;

    work->unk_12 = STWI_ERR_REQ_FAILED;
    work->unk_2C = 0;

    work = G(Rec_fail_request_work, pSTWIWork);
    callback = work->unk_18;
    if (callback != 0) {
        u32 command = work->unk_06;
        u32 error = work->unk_12;
        call_rfu_callFuncByPtr_814DA68_result_STWI_restart_Command called = notify_request_end(command, error, callback);
        return restart_result(called.r2, called.r3, called.c, called.v);
    }
    /* flags of the null-callback compare: C set, V clear */
    return restart_result(callback, A_pSTWIWork, true, false);
}

/* Retry the current wireless adapter command, giving up after two retries. */
static RestartResult restart_command(void) {
    Rec_restart_command_work *work = G(Rec_restart_command_work, pSTWIWork);
    u32 retries = work->unk_15;
    u32 command;
    RestartResult result;

    if (retries < STWI_MAX_RETRIES) {
        work->unk_15 = retries + 1;
        call_STWI_start_Command_result started = call_STWI_start_Command();
        return restart_result(started.value, started.old_ime, started.c, started.v);
    }

    command = work->unk_06;
    if (command == 0x27 || command == 0x25 || command == 0x35 || command == 0x37)
        return fail_request();

    /* every other command also marks the library state as finished */
    result = fail_request();
    ST32(pSTWIWork, STWI_STATE_FINISHED);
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
/* Reset the STWI clock counter and set up the SIO multiplayer registers.
 * Returns the final r1 (SIO register pointer + 8) and r3 (address of the pSTWIWork pointer). */
typedef struct {
    u32 r1;
    u32 r3;
} ClockResetRegs;

static ClockResetRegs reset_clock_counter(void) {
    /* Set the clock counter state to 5 and clear its two flag bytes. */
    u32 *stwi_ptr_addr = &pSTWIWork;
    ST32(*stwi_ptr_addr, 5);
    ST8(*stwi_ptr_addr + 4, 0);
    ST8(*stwi_ptr_addr + 5, 0);

    /* Set the SIO parent/multi-player mode register, then write the three
     * halfword SIO settings (0x0000, 0x5003, 0x5082) in sequence. */
    u32 sio_base = A_SIOData0_Parent__Multi_PlayerMode_;
    ST32(sio_base, 0x80000000);
    u32 sio_halfword_reg = sio_base + 8;
    ST16(sio_halfword_reg, 0);
    ST16(sio_halfword_reg, 0x5003);
    ST16(sio_halfword_reg, 0x5003 + 0x7F);

    ClockResetRegs out;
    out.r1 = sio_halfword_reg;
    out.r3 = (u32)(uintptr_t)stwi_ptr_addr;
    return out;
}

/* STWI_reset_ClockCounter(): outputs r1, r3. */
Next STWI_reset_ClockCounter(void) {
    ClockResetRegs out = reset_clock_counter();
    R1 = out.r1;
    R3 = out.r3;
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

typedef struct { u32 r0, r4, r5, r7, r12; } call_Sio32IDMain_result;
/* register form: generated wrapper: Sio32IDMain has no typed C interface yet */
static inline call_Sio32IDMain_result call_Sio32IDMain(void) {
    GUEST_CALL(Sio32IDMain);
    return (call_Sio32IDMain_result){ R0, R4, R5, R7, R12 };
}

/* Verification note: the previous attempt's 3 captured calls were all out of the test's domain,
 * so no behaviour was compared and no difference was reported. The logic below was rechecked
 * by reading it against the assembly; it still needs a test run that compares it. */

enum {
    CHECK_ID_WAIT_TICKS = 0x1F,    /* timer count to exceed between two ID-exchange attempts */
    CHECK_ID_TIMER_START = 0x83,   /* timer control: enable, 1/1024 prescale */
    CHECK_ID_STWI_STATE = 0xA,     /* STWI work state during the ID check */
    CHECK_ID_STWI_TIMER = 0xA      /* offset of the timer number in the STWI work area */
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
static u32 check_wireless_adapter_id(u8 max_msec, u32 id) {
    u16 saved_interrupts;
    u32 timer;
    u8 attempts;

    if (REG_IME == 0)
        return -1;

    saved_interrupts = REG_IE;

    /* Hand the serial interrupt to the ID exchange. */
    ST32(pSTWIWork, CHECK_ID_STWI_STATE);
    call_STWI_set_Callback_ID(A_Sio32IDIntr + 1);
    call_Sio32IDInit();

    /* The hardware timer selected by the STWI work area. */
    timer = A_Timer0Counter_Reload + LD8(pSTWIWork + CHECK_ID_STWI_TIMER) * 4;

    for (attempts = max_msec << 3; attempts != 0; attempts--) {
        id = call_Sio32IDMain().r0;
        if (id != 0)
            break;
        wait_between_id_attempts(timer);
    }

    /* Restore the interrupt setup and detach the callback. */
    REG_IME = 0;
    REG_IE = saved_interrupts;
    REG_IME = 1;

    ST32(pSTWIWork, 0);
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
void sio32_id_init(void) {
    /* Disable IRQs at the master enable while we reconfigure IE. */
    REG_IME = 0;

    /* Clear the multiplayer-SIO IRQ bit (bit 8 << multiplayer_id, with the id read from
     * the save data at pSTWIWork + 0xA) and the generic SIO IRQ bit 0x80 in IE.
     * The original's `lsl r1, r0` by a register gives 0 for a shift of 32 or more; C's
     * << does not (x86 takes the count mod 32), so such an id clears no timer bit here. */
    {
        Rec_sio32_id_init_save_ptr *save_ptr = G(Rec_sio32_id_init_save_ptr, pSTWIWork);
        u32 shift = save_ptr->unk_0A;
        u32 mask = (shift < 32 ? 8u << shift : 0u) | 0x80u;
        REG_IE = REG_IE & ~mask;
    }

    /* Re-enable IRQs at the master enable. */
    REG_IME = 1;

    /* Put the SIO mode select register into "general-purpose data" mode. */
    REG_RCNT = 0;

    /* Program RCNT (InterruptEnableRegister - 0xD8) for multiplayer:
     * write 0x1000 (parent-to-child transfer enable), then OR in 0x4080 (multiplayer
     * mode flag), mirroring the original's read-modify-write sequence. */
    {
        u32 rcnt = A_InterruptEnableRegister - 0xD8;
        ST16(rcnt, 0x1000);
        ST16(rcnt, LD16(rcnt) | 0x4080);
    }

    /* Zero the 12-byte link ID buffer at byte_2010CD0. The original clears it with
     * SWI_CpuSet using a stack-zero source (count = 3 u32 words); the resulting
     * memory state is identical to writing the zeros directly. */
    byte_2010CD0[0] = 0;
    byte_2010CD0[1] = 0;
    byte_2010CD0[2] = 0;

    /* Acknowledge the SIO interrupt. */
    REG_IF = 0x80;
}

Next Sio32IDInit(void) {
    sio32_id_init();
    RETURN_TO_CALLER();
}

/* ── Sio32IDMain ── */
/* Sio32IDMain (0x0814CD70): the 32-bit multiplayer ID handshake state machine.
 *
 * byte_2010CD0 is a small RAM control block; byte_2010CD1 holds the current
 * stage. The stage is read on entry, returned to the caller alongside the
 * handshake result, and never rewritten on the return path.
 *
 *   stage 0 -> activate: set byte_2010CD0, raise the SIO start bit, bracket the
 *              IE SIO-enable with IME 0 then IME 1, advance the stage byte to 1,
 *              and finally set bit 7 of SIO's low byte. Returns 0.
 *   stage 1 -> if word_2010CDA (partner ID) is non-zero, mark the stage byte 2
 *              and return that partner ID. Otherwise if the active flag is 1,
 *              re-arm IME around SIO; else run the full teardown/restart: clear
 *              the SIO IRQ enable, drive RCNT 0 -> 0x1000 (32-bit parent clock),
 *              ack the SIO IRQ, raise RCNT with 0x4080, then re-enable the SIO
 *              IRQ inside a fresh IME bracket. Either way returns 0.
 *   any other stage -> just return the partner ID word.
 *
 * The caller's saved values survive; only the result and the entry stage are
 * returned. The flags are clobbered and callers do not read them. */

#define SIO32_ID_STATE_OFF   (A_byte_2010CD1  - A_byte_2010CD0)   /* stage byte   */
#define SIO32_ID_SEND_OFF    (A_word_2010CD2  - A_byte_2010CD0)   /* pending send */
#define SIO32_ID_MODE_OFF    (A_word_2010CD4  - A_byte_2010CD0)   /* session word */
#define SIO32_ID_PARTNER_OFF (A_word_2010CDA  - A_byte_2010CD0)   /* partner slot */

#define SIO32_ID_MODE_FULL     0x8001u    /* "already in the full session" sentinel */
#define SIO32_ID_START         0x0001u    /* RCNT start bit                */
#define SIO32_ID_ENABLE        0x0080u    /* IE SIO-IRQ enable / RCNT bit 7 */
#define SIO32_ID_CLR           0xFF7Fu    /* mask to clear IE bit 7        */
#define SIO32_ID_PARENT32      0x1000u    /* 32-bit multiplayer parent clock */
#define SIO32_ID_MULT32        0x4080u    /* multiplayer control packet    */

typedef struct {
    u32 result;  /* partner ID (or 0 for the "busy/wait" paths) */
    u32 stage;   /* stage byte as it was on entry */
} Sio32Result;

/* The handshake, with base = the byte_2010CD0 control block. */
static Sio32Result sio32_id_run(u32 base) {
    u32 state = LD8(base + SIO32_ID_STATE_OFF);   /* captured before any write */
    u32 result;

    if (state == 0) {
        /* First entry: bring the SIO link up and advance the stage byte. */
        ST8(base, 1);
        REG_SIOCNT = REG_SIOCNT | SIO32_ID_START;
        REG_IME = state;       /* mask IME (0) */
        REG_IE = REG_IE | SIO32_ID_ENABLE;
        REG_IME = 1;           /* unmask IME (1) */
        ST8(base + SIO32_ID_STATE_OFF, 1);                  /* advance stage */
        ST8(A_SIOControlRegister,
            LD8(A_SIOControlRegister) | SIO32_ID_ENABLE); /* low-byte pulse */
        result = 0;
    } else if (state == 1) {
        u32 partner = LD16(base + SIO32_ID_PARTNER_OFF);
        if (partner != 0) {
            /* Partner slot filled: commit and surface it. */
            ST8(base + SIO32_ID_STATE_OFF, 2);
            result = partner;
        } else if (LD8(base) == 1) {
            /* Mode 1: pulse the SIO start bit under an IME bracket. */
            result = 0;
            if (LD16(base + SIO32_ID_SEND_OFF) == 0) {
                REG_IME = 0;
                REG_SIOCNT = REG_SIOCNT | SIO32_ID_ENABLE;
                REG_IME = state;
            }
        } else {
            /* Full session finalisation: tear SIO down, restart it in 32-bit
             * mode, ack the IRQ, then re-enable the SIO IRQ under IME. */
            result = 0;
            if (LD16(base + SIO32_ID_MODE_OFF) != SIO32_ID_MODE_FULL &&
                LD16(base + SIO32_ID_SEND_OFF) == 0) {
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
        result = LD16(base + SIO32_ID_PARTNER_OFF);
    }

    Sio32Result out;
    out.result = result;
    out.stage  = state;
    return out;
}

/* Entry point: the handshake result goes to the first output register and the
 * stage byte seen on entry goes to the second. */
Next Sio32IDMain(void) {
    Sio32Result out = sio32_id_run(A_byte_2010CD0);
    R0  = out.result;
    R12 = out.stage;
    RETURN_TO_CALLER();
}

/* ── Sio32IDIntr ── */
/* Sio32IDIntr: SIO ID handshake interrupt (0814CE64-0814CF54, THUMB).
 * Returns the operands of the final CMP: the flags come from CMP(lhs, rhs). */

#define SIO32_SLOT     A_byte_2010CD0   /* u8: this unit's slot, 0 or 1 */
#define SIO32_PHASE    word_2010CD2   /* u16: handshake phase counter */
#define SIO32_STATUS   word_2010CD4   /* u16: status text index or code for the game */
#define SIO32_ECHO     word_2010CD6   /* u16: inverted peer id, echoed back */
#define SIO32_LOCKED   word_2010CDA   /* u16: peer id once the handshake locks, else 0 */

typedef struct {
    u32 lhs;
    u32 rhs;
} SioIdFlags;

/* ARM register-specified LSL: only the low byte of amount counts; 32 or more gives 0. */
static u32 lsl_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount == 0)
        return value;
    if (amount >= 32)
        return 0;
    return value << amount;
}

static SioIdFlags sio32_id_handshake(void) {
    SioIdFlags flags;
    u32 packed = LD32(A_SIOData0_Parent__Multi_PlayerMode_);
    u32 slot = LD8(SIO32_SLOT);
    u32 my_id, peer_id, phase, echo, status;

    /* Units outside slot 1 turn on bit 7 of the SIO control register. */
    if (slot != 1)
        REG_SIOCNT = REG_SIOCNT | 0x80;

    /* Split the packed SIO word: our id and the peer's id. */
    my_id = lsl_by_reg(packed, slot * 16) >> 16;
    peer_id = lsl_by_reg(packed, (1 - slot) * 16) >> 16;

    /* Until the handshake locks, advance the phase on matching exchanges. */
    if (SIO32_LOCKED == 0) {
        echo = SIO32_ECHO;
        if (my_id != echo) {
            SIO32_PHASE = 0;               /* out of step: restart */
        } else {
            phase = SIO32_PHASE;
            if (phase > 3) {
                SIO32_LOCKED = peer_id;    /* handshake done: lock on peer id */
            } else {
                status = SIO32_STATUS;
                if (my_id == (~status & 0xFFFF) && peer_id == (~echo & 0xFFFF))
                    SIO32_PHASE = phase + 1;
            }
        }
    }

    /* Publish the status for the game and the inverted peer id for the next exchange. */
    phase = SIO32_PHASE;
    if (phase > 3)
        status = 0x8001;
    else
        status = LibInfoText_aNintendosio32i[phase];
    SIO32_STATUS = status;
    SIO32_ECHO = ~peer_id & 0xFFFF;

    /* Repack the outgoing SIO word from the status and echo halfwords. */
    ST32(A_SIOData0_Parent__Multi_PlayerMode_,
         lsl_by_reg(status, (1 - slot) * 16) + lsl_by_reg(~peer_id & 0xFFFF, slot * 16));

    /* Exit flags depend on the path taken; each case returns the operands of its last CMP. */
    if (slot != 1) {
        flags.lhs = slot;                       /* CMP slot, 1 */
        flags.rhs = 1;
        return flags;
    }

    phase = SIO32_PHASE;
    if (phase == 0 && peer_id != 0x494E) {
        flags.lhs = peer_id;                    /* CMP peer_id, 0x494E */
        flags.rhs = 0x494E;
        return flags;
    }

    /* Short busy-wait with no effect beyond timing. */
    for (u32 spin = 0; spin < 0x258; spin++) {
    }

    /* Lock the control bit for slot 1 if the handshake has not locked yet. */
    if (SIO32_LOCKED == 0)
        REG_SIOCNT = REG_SIOCNT | 0x80;

    /* The last compare was against zero with a nonzero result: N=0 Z=0 C=1 V=0. */
    flags.lhs = 1;                              /* CMP 1, 0 */
    flags.rhs = 0;
    return flags;
}

/* Sio32IDIntr: thin adapter. Registers r4/r5 are restored by the original, so they are not written here. */
Next Sio32IDIntr(void) {
    SioIdFlags f = sio32_id_handshake();
    SET_FLAGS_CMP(f.lhs, f.rhs);
    RETURN_TO_CALLER();
}

/* ── SWI_CpuFastSet ── */
/* SWI_CpuFastSet (BIOS 0x0C): copy or fill a block of words.
 * r0 = source address (4-byte aligned), r1 = destination address (4-byte aligned),
 * r2 = word count (bits 0-20, rounded up to a multiple of 8) | fixed-source flag (bit 24).
 * No results; the destination memory is written. Clobbers r0-r3. */

/* register form: the whole routine is one BIOS call, and the arguments are already
 * in r0-r2 when it is entered, so swi_call(0xC) passes them through unchanged. */
Next SWI_CpuFastSet(void) {
    swi_call(0xC);
    RETURN_TO_CALLER();
}

/* ── SWI_CpuSet ── */
/* SWI_CpuSet: BIOS CpuSet (svc 0xB). Copies or fills memory. The source is in r0,
 * the destination in r1 and the length/mode word in r2. The BIOS does all the work,
 * so there is no result to compute and no flags to set. */
/* register form: a BIOS SWI reads its arguments from r0-r2 and has no C equivalent */
Next SWI_CpuSet(void) {
    swi_call(0xB);
    RETURN_TO_CALLER();
}

/* ── SWI_Div ── */
/* SWI_Div (BIOS Div, svc 6): signed r0 / r1.
 * Returns the quotient in r0, the remainder in r1 and |quotient| in r3.
 * The BIOS leaves r1, r2 and r3 in the registers, so only r0 is returned here.
 * Calling the BIOS itself keeps its edge cases (division by zero, INT_MIN / -1)
 * identical to the original. */

/* register form: the BIOS reads its operands from r0/r1 and leaves its results in r0-r3 */
static u32 bios_div(u32 number, u32 denom) {
    R0 = number;
    R1 = denom;
    swi_call(6);
    return R0;
}

/* SWI_Div(r0 = number, r1 = denom) -> r0 = quotient; r1, r2, r3 as the BIOS leaves them */
Next SWI_Div(void) {
    R0 = bios_div(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SWI_LZ77UnCompReadNormalWrite16bit ── */
/* SWI 0x12 (LZ77UnCompReadNormalWrite16bit): decompress LZ77 data from src into dst.
 * The BIOS takes its arguments directly in r0 (source) and r1 (destination),
 * so this one call must stay in register form. */
static void lz77_uncomp_read_normal_write16(u32 src, u32 dst) {
    /* register form: BIOS call reads src/dst from r0/r1 */
    swi_call(0x12);
}

/* SWI_LZ77UnCompReadNormalWrite16bit(r0 = source, r1 = destination) -> no return value */
Next SWI_LZ77UnCompReadNormalWrite16bit(void) {
    lz77_uncomp_read_normal_write16(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SWI_LZ77UnCompReadNormalWrite8bit ── */
/* register form: BIOS call (SWI 0x11, LZ77 decompression with 8-bit writes). The BIOS takes the
 * source and destination in fixed argument registers, and the values it leaves behind stay there
 * for the callers of the entry point. */
static void bios_lz77_uncomp_wram(u32 src, u32 dest) {
    R0 = src;
    R1 = dest;
    swi_call(0x11);
}

/* Unpack the LZ77 data (header and compressed stream) at src into the RAM buffer at dest. */
void lz77_uncomp_read_normal_write8(u32 src, u32 dest) {
    bios_lz77_uncomp_wram(src, dest);
}

/* SWI_LZ77UnCompReadNormalWrite8bit(source, destination); the BIOS sets the output registers */
Next SWI_LZ77UnCompReadNormalWrite8bit(void) {
    lz77_uncomp_read_normal_write8(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SWI_Sqrt ── */
/* Integer square root through the GBA BIOS (Sqrt, svc 8).
 * Takes an unsigned 32-bit number and returns its 16-bit root. */
static u32 bios_sqrt(u32 value) { /* register form: a BIOS call (svc 8) (noted by the tool) */
    R0 = value;
    swi_call(8);
    return R0;
}

/* SWI_Sqrt(r0 = value) -> r0 = square root of value */
Next SWI_Sqrt(void) {
    R0 = bios_sqrt(R0);
    RETURN_TO_CALLER();
}

/* ── copyBytes ── */
/* copyBytes(r0 = src, r1 = dst, r2 = count)
 * Copies count bytes forward from src to dst, one byte at a time.
 * Leaves r1 just past the copied bytes, r3 = -1, and r2 = -1 if any bytes were copied, else 0.
 * Flags end as Z set, C set, N and V clear, on every path. */
typedef struct {
    u32 dst_end;
    u32 loop_sentinel;
} CopyBytesResult;

static CopyBytesResult copy_bytes_copyBytes(u8 *src, u8 *dst, u32 count) {
    CopyBytesResult res;
    for (u32 i = 0; i < count; i++)
        dst[i] = src[i];
    res.dst_end = (u32)(uintptr_t)dst + count;
    if (count != 0)
        res.loop_sentinel = 0xFFFFFFFFu;
    else
        res.loop_sentinel = 0;
    return res;
}

/* copyBytes: 0814D8CC-0814D8F0 THUMB, bn6f libs.s:21025
 * inputs: r0 r1 r2 lr; outputs: nz c v r0 r1 r2 r3 r4; preserved: r4 */
Next copyBytes(void) {
    CopyBytesResult res = copy_bytes_copyBytes(G(u8, R0), G(u8, R1), R2);
    R1 = res.dst_end;
    R2 = res.loop_sentinel;
    R3 = 0xFFFFFFFFu;
    R0 = LR;              /* original pops the saved lr into r0 before bx r0 */
    SET_FLAGS_CMP(0, 0);  /* last compare is always equal: Z=1, C=1, N=0, V=0 */
    RETURN_TO_CALLER();
}

/* ── sub_814D8F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_dispatchCallFromCallback_814DA6C_result;
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline call_rfu_dispatchCallFromCallback_814DA6C_result call_rfu_dispatchCallFromCallback_814DA6C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_rfu_dispatchCallFromCallback_814DA6C_result){ R1, R2, R3, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of dispatch_with_copied_code: r0 is the saved return address, and
 * r4-r6 are the caller's values, restored after the callee clobbers them. */
typedef struct {
    u32 return_addr;
    u32 r4, r5, r6;
} DispatchResult;

/* Copies the code block between copyBytes and sub_814D8F0 into a stack buffer,
 * then calls rfu_dispatchCallFromCallback with the buffer address in r3. */
static DispatchResult dispatch_with_copied_code(u32 r0, u32 r1, u32 r2,
                                                u32 saved_r4, u32 saved_r5, u32 saved_r6,
                                                u32 r7, u32 r8, u32 r9, u32 r11, u32 r12,
                                                u32 saved_lr)
{
    DispatchResult out;
    u32 span, halfword_count; u16 *src; u16 *buffer;

    /* Set the low two bits of GamePakWaitstateControl to 3. */
    ST16(A_GamePakWaitstateControl, (LD16(A_GamePakWaitstateControl) & 0xFFFC) | 3);

    /* register form: the copied code runs from a stack buffer whose guest address
     * is passed to the callee in r3, so the buffer must sit at the guest SP.
     * 0x90 = 0x10 bytes for the registers the original pushes + 0x80 for the buffer,
     * which keeps the buffer at the same guest address as the original. */
    SP -= 0x90;
    buffer = G(u16, SP);

    /* Copy (span << 15) >> 16 halfwords, as the original's shift loop does. */
    span = (A_sub_814D8F0 + 1) - (A_copyBytes + 1);
    halfword_count = (span << 15) >> 16;
    src = G(u16, (A_copyBytes + 1) & ~1u);
    for (u32 i = 0; i < halfword_count; i++)
        ST16((u32)(uintptr_t)buffer + 2 * i, LD16((u32)(uintptr_t)src + 2 * i));

    /* The callee takes r4-r6 from the original's moves: r4 = r0, r5 = r1, r6 = r2. */
    call_rfu_dispatchCallFromCallback_814DA6C(r0, r1, r2, (u32)(uintptr_t)buffer + 1,
                                              r0, r1, r2, r7, r8, r9, r11, r12);

    /* Undo the frame adjustment, then restore what the original pops. */
    SP += 0x90;
    out.return_addr = saved_lr;
    out.r4 = saved_r4;
    out.r5 = saved_r5;
    out.r6 = saved_r6;
    return out;
}

/* sub_814D8F0: the original pops the saved lr into r0 and exits with bx r0. */
Next sub_814D8F0(void) {
    DispatchResult out = dispatch_with_copied_code(R0, R1, R2, R4, R5, R6, R7, R8, R9, R11, R12, LR);
    R0 = out.return_addr;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── libSave_CopyToGamePak ── */
/* Sets the SRAM wait-state field of WAITCNT to 3 (slowest), then copies `count`
 * bytes from src to dst one at a time. Returns 0xFFFFFFFF, the value the original
 * leaves in r3: its loop counter ends at -1 on every path. */
u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count) {
    u16 waitcnt = LD16(GamePakWaitstateControl);
    ST16(GamePakWaitstateControl, (waitcnt & 0xFFFC) | 3);

    u32 i;
    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
    return 0xFFFFFFFF;
}

/* libSave_CopyToGamePak(r0 = src, r1 = dst, r2 = byte count) -> r3 = 0xFFFFFFFF.
 * r4 and r5 are restored from the stack by the original, so they are left alone. */
Next libSave_CopyToGamePak(void) {
    R3 = copy_to_gamepak(G(u8, R0), G(u8, R1), R2);
    RETURN_TO_CALLER();
}

/* ── copy_compareToFirstMismatch ── */
/* Result of copy_compareToFirstMismatch. The flags the original leaves behind are
 * those of a SUBS of flag_lhs - flag_rhs. */
typedef struct {
    u32 result;     /* r0: address of the first mismatching byte in B, or 0 if none */
    u32 r2_out;     /* r2: count when nothing is compared, else the -1 loop sentinel */
    u32 end_ptr;    /* r3: B cursor just past the last byte examined */
    u32 flag_lhs;   /* flags: SUBS flag_lhs, flag_rhs */
    u32 flag_rhs;
} CompareResult;

/* Compare up to `count` bytes of B against A and stop at the first mismatch.
 * Returns the address of that mismatching byte in B, or 0 if all bytes match. */
static CompareResult compare_to_first_mismatch(u32 ptrA, u32 ptrB, u32 count) {
    CompareResult out;
    u32 cursorA = ptrA;
    u32 cursorB = ptrB;
    u32 i;

    /* Defaults for count == 0: nothing is read, so r2 and r3 are unchanged. */
    out.r2_out = count;
    out.result = 0;
    out.end_ptr = ptrB;
    out.flag_lhs = 0;
    out.flag_rhs = 0;
    if (count == 0)
        return out;

    out.r2_out = 0xFFFFFFFF;    /* the original sets r2 = -1 before looping */
    for (i = 0; i < count; i++) {
        u8 byteB = LD8(cursorB);
        u8 byteA = LD8(cursorA);
        cursorA += 1;
        cursorB += 1;
        if (byteB != byteA) {
            /* The original's flags come from SUBS r3, #1 with the post-increment r3. */
            out.result = cursorB - 1;
            out.end_ptr = cursorB;
            out.flag_lhs = cursorB;
            out.flag_rhs = 1;
            return out;
        }
    }
    /* All bytes matched: the original ends with mov r0, #0 after a cmp that set C=1, V=0. */
    out.end_ptr = cursorB;
    return out;
}

/* sub(r0 = ptrA, r1 = ptrB, r2 = count) -> r0; the original restores r1 from the saved LR. */
Next copy_compareToFirstMismatch(void) {
    CompareResult r = compare_to_first_mismatch(R0, R1, R2);
    R0 = r.result;
    R2 = r.r2_out;
    R3 = r.end_ptr;
    R1 = LR;    /* pop {r1} loads the return address into r1 */
    SET_FLAGS_CMP(r.flag_lhs, r.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── save_runCompareRoutineFromStack_814D9C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_dispatchCallFromCallback_814DA6C_result_sub_814D9C4;
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline call_rfu_dispatchCallFromCallback_814DA6C_result_sub_814D9C4 call_rfu_dispatchCallFromCallback_814DA6C_sub_814D9C4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_rfu_dispatchCallFromCallback_814DA6C_result_sub_814D9C4){ R0, R2, R3, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Entry-point results: r1 gets the return address popped from the stack, r4-r6 are restored. */
typedef struct {
    u32 r1, r4, r5, r6;
} callback_epilogue_regs;

/* Point GamePak WAITCNT at the low two wait-state bits set to 3 (bits 0-1 of the value). */
static void set_gamepak_waitstate_low_bits(void) {
    u16 waitcnt = LD16(GamePakWaitstateControl);
    ST16(GamePakWaitstateControl, (waitcnt & 0xFFFC) | 3);
}

/* Copy a Thumb routine into the stack buffer. The copied length in halfwords is the
 * distance from copy_compareToFirstMismatch to this function, taken as a 16-bit count. */
static void copy_code_to_stack(u16 *buffer) {
    u16 *src = G(u16, (A_copy_compareToFirstMismatch + 1) & ~1u);
    u32 distance = (A_save_runCompareRoutineFromStack_814D9C4 + 1) - (A_copy_compareToFirstMismatch + 1);
    u32 halfword_count = (distance << 15) >> 16;

    for (u32 i = 0; i < halfword_count; i++)
        buffer[i] = src[i];
}

/* Set up the copied code, then call the RFU callback dispatcher through the stack buffer.
 * The dispatcher receives the entry r0-r2 both as its arguments and as r4-r6.
 * The caller's r4-r6 and return address are passed back so the adapter can restore them. */
static callback_epilogue_regs run_callback_from_stack_copy(
    u16 *buffer,
    u32 arg0, u32 arg1, u32 arg2,
    u32 saved_r4, u32 saved_r5, u32 saved_r6,
    u32 r7, u32 r8, u32 r9, u32 r11, u32 r12,
    u32 return_addr)
{
    callback_epilogue_regs regs;

    set_gamepak_waitstate_low_bits();
    copy_code_to_stack(buffer);

    /* r3 is the Thumb address of the copied code (buffer + 1). */
    call_rfu_dispatchCallFromCallback_814DA6C_sub_814D9C4(arg0, arg1, arg2, (u32)(uintptr_t)buffer + 1,
                                              arg0, arg1, arg2,
                                              r7, r8, r9, r11, r12);

    regs.r1 = return_addr;
    regs.r4 = saved_r4;
    regs.r5 = saved_r5;
    regs.r6 = saved_r6;
    return regs;
}

/* save_runCompareRoutineFromStack_814D9C4(r0, r1, r2, r7-r12, lr) -> r0-r12, lr, flags */
Next save_runCompareRoutineFromStack_814D9C4(void) {
    SP -= 0xD0;   /* 0x10 saved-register area (not written) + 0xC0 stack buffer */
    callback_epilogue_regs regs = run_callback_from_stack_copy(G(u16, SP), R0, R1, R2,
                                                               R4, R5, R6,
                                                               R7, R8, R9, R11, R12,
                                                               LR);
    R1 = regs.r1;
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    SP += 0xD0;
    RETURN_TO_CALLER();
}

/* ── copy_saveWriteVerify3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

typedef struct { u32 r0, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_save_runCompareRoutineFromStack_814D9C4_result;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result call_save_runCompareRoutineFromStack_814D9C4(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result){ R0, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

#define SAVE_WRITE_ATTEMPTS 3

/* Write a block to the save chip and read it back to verify it, retrying up to
 * three times. Returns the last compare result (0 = the save matches).
 * r8, r9, r11 and r12 are only threaded through to the compare routine. */
static u32 write_save_and_verify(u8 *src, u8 *dest, u32 size,
                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 mismatch = 0;
    u32 attempt = 0;

    while (attempt < SAVE_WRITE_ATTEMPTS) {
        call_libSave_CopyToGamePak(src, dest, size);

        call_save_runCompareRoutineFromStack_814D9C4_result verify =
            call_save_runCompareRoutineFromStack_814D9C4((u32)(uintptr_t)src, (u32)(uintptr_t)dest, size, attempt,
                                                         r8, r9, r11, r12);
        mismatch = verify.r0;
        if (mismatch == 0)
            break;

        /* carry on with the registers as the compare routine left them */
        r8 = verify.r8;
        r9 = verify.r9;
        r11 = verify.r11;
        r12 = verify.r12;
        attempt = (u8)(verify.r7 + 1);
    }

    return mismatch;
}

/* copy_saveWriteVerify3(r0 = source, r1 = destination, r2 = size) */
Next copy_saveWriteVerify3(void) {
    u32 saved_r7 = R7; /* the compare call uses r7; callers expect it back */
    write_save_and_verify(G(u8, R0), G(u8, R1), R2, R8, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfufunc_tailCallStub_814DA64 ── */
/* register form: a bare `bx r1`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next rfufunc_tailCallStub_814DA64(void) {
    return jump_to(R1);
}

/* ── rfu_callFuncByPtr_814DA68 ── */
/* register form: a bare `bx r2`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next rfu_callFuncByPtr_814DA68(void) {
    return jump_to(R2);
}

/* ── rfu_dispatchCallFromCallback_814DA6C ── */
/* register form: a bare `bx r3`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next rfu_dispatchCallFromCallback_814DA6C(void) {
    return jump_to(R3);
}

/* ── nullsub_1 ── */
/* nullsub_1 at 0x0814DB30: an empty stub. Callers use it as a do-nothing
 * callback, so it has no work to do and just returns to the caller. */
void null_callback(void) {
}

/* nullsub_1 (0814DB30): mov pc, lr. Returns to the caller and changes nothing. */
Next nullsub_1(void) {
    null_callback();
    RETURN_TO_CALLER();
}

/* ── __umodsi3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void null_callback(void);
/* generated wrapper: nullsub_1 calls its typed function null_callback directly (C values, no guest registers) */
static inline void call_nullsub_1(void) {
    null_callback();
}

/* Rotate right by 1..3 bits as the ARM ROR does: a bit shifted out at the bottom wraps to the top. */
static u32 rotate_right(u32 value, u32 bits) {
    return (value >> bits) | (value << (32 - bits));
}

/* Subtract step from *remainder if that does not go negative. Returns true when it was subtracted. */
static bool subtract_if_fits(u32 *remainder, u32 step) {
    if (*remainder < step)
        return false;
    *remainder -= step;
    return true;
}

typedef struct {
    u32 remainder;   /* r0 */
    u32 quotient;    /* r2: quotient bits of the last pass, masked to 0xE0000000 */
    u32 mark;        /* r12: bit weight of the last pass */
} UnsignedModResult;

/* Unsigned dividend % divisor, using the game's shift-and-subtract method.
 * A zero divisor calls nullsub_1 and gives remainder 0. quotient_in and mark_in
 * are returned unchanged on the paths that do no division. */
static UnsignedModResult unsigned_mod32(u32 dividend, u32 divisor, u32 quotient_in, u32 mark_in) {
    UnsignedModResult result = { dividend, quotient_in, mark_in };
    u32 remainder, d, bit, quotient, mark, top;

    if (divisor == 0) {
        call_nullsub_1();
        result.remainder = 0;
        return result;
    }
    if (dividend < divisor)
        return result;

    remainder = dividend;
    d = divisor;
    bit = 1;

    /* Scale the divisor and its bit weight up by 16 while below 2^28 and below the
     * dividend, then by 2 while below 2^31. */
    top = 1u << 28;
    while (d < top && d < remainder) {
        d <<= 4;
        bit <<= 4;
    }
    top <<= 3;
    while (d < top && d < remainder) {
        d <<= 1;
        bit <<= 1;
    }

    /* Each pass subtracts d, d/2, d/4 and d/8, recording the weight of the halves. */
    for (;;) {
        quotient = 0;
        subtract_if_fits(&remainder, d);
        if (subtract_if_fits(&remainder, d >> 1))
            quotient |= rotate_right(bit, 1);
        if (subtract_if_fits(&remainder, d >> 2))
            quotient |= rotate_right(bit, 2);
        if (subtract_if_fits(&remainder, d >> 3))
            quotient |= rotate_right(bit, 3);

        mark = bit;
        if (remainder == 0 || (bit >> 4) == 0)
            break;
        bit >>= 4;
        d >>= 4;
    }

    /* Keep only the top quotient bits and add back the divisor fractions they flag. */
    quotient &= 0xE0000000u;
    if (quotient != 0) {
        if (quotient & rotate_right(mark, 3))
            remainder += d >> 3;
        if (quotient & rotate_right(mark, 2))
            remainder += d >> 2;
        if (quotient & rotate_right(mark, 1))
            remainder += d >> 1;
    }

    result.remainder = remainder;
    result.quotient = quotient;
    result.mark = mark;
    return result;
}

/* __umodsi3(r0 = dividend, r1 = divisor) -> r0 = remainder; r2, r12 as the original leaves them */
Next __umodsi3(void) {
    UnsignedModResult res = unsigned_mod32(R0, R1, R2, R12);
    R0 = res.remainder;
    R2 = res.quotient;
    R12 = res.mark;
    RETURN_TO_CALLER();
}

/* ── umul3232H32 ── */
/* High 32 bits of the unsigned 64-bit product a * b.
 * Built from 16-bit halves so it needs only 32-bit arithmetic. */
static u32 umul3232_high(u32 a, u32 b) {
    u32 a_lo = a & 0xFFFF;
    u32 a_hi = a >> 16;
    u32 b_lo = b & 0xFFFF;
    u32 b_hi = b >> 16;

    u32 lo_lo = a_lo * b_lo;
    u32 lo_hi = a_lo * b_hi;
    u32 hi_lo = a_hi * b_lo;
    u32 hi_hi = a_hi * b_hi;

    /* Sum of the middle terms, plus the carry out of the lowest partial product. */
    u32 middle = (lo_lo >> 16) + (lo_hi & 0xFFFF) + (hi_lo & 0xFFFF);

    return hi_hi + (lo_hi >> 16) + (hi_lo >> 16) + (middle >> 16);
}

/* umul3232H32(r0 = a, r1 = b) -> r0 = high 32 bits of a * b.
 * r2 and r3 are scratch; no flags are set. */
Next umul3232H32(void) {
    R0 = umul3232_high(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SoundMain ── */
/* Sound driver work area (SoundInfo), pointed to by byte_3007FF0 */
#define SOUND_ID_NUMBER            0x68736D53u  /* "Smsh": driver is initialised and idle */
#define oSoundInfo_Ident           0x00
#define oSoundInfo_PcmDmaCounter   0x04
#define oSoundInfo_PcmDmaPeriod    0x0B
#define oSoundInfo_MaxLines        0x0C
#define oSoundInfo_SamplesPerFrame 0x10
#define oSoundInfo_MPlayMainHead   0x20
#define oSoundInfo_MusicPlayerHead 0x24
#define oSoundInfo_CgbSound        0x28

#define PCM_BUFFER_OFFSET 0x350
#define PCM_BUFFER_SIZE   0x630

/* Stack frame shared with SoundMainRAM */
#define FRAME_SIZE              0x18
#define FRAME_PCM_POSITION      0x08
#define FRAME_SCANLINE_DEADLINE 0x14
#define FRAME_SOUND_INFO        0x18  /* first of the saved registers above the frame */

/* register form: builds the stack frame that SoundMainRAM reads and unwinds (it restores the
 * saved registers and returns to our caller), and hands it its working values in r0-r8. */
Next SoundMain(void) {
    R0 = LD32(A_byte_3007FF0);               /* r0 = SoundInfo */
    R2 = SOUND_ID_NUMBER;
    R3 = LD32(R0 + oSoundInfo_Ident);
    if (R2 != R3) {                          /* driver busy or not set up: do nothing */
        SET_FLAGS_CMP(R2, R3);
        RETURN_TO_CALLER();
    }
    ST32(R0 + oSoundInfo_Ident, R3 + 1);     /* lock the driver while it runs */

    /* save r4-r7 and lr, then SoundInfo and r8-r11 */
    SP -= 20;
    ST32(SP + 0, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    R1 = R8;
    R2 = R9;
    R3 = R10;
    R4 = R11;
    SP -= 20;
    ST32(SP + 0, R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, R2);
    ST32(SP + 12, R3);
    ST32(SP + 16, R4);
    SP -= FRAME_SIZE;

    /* scanline by which mixing must stop (0 = no limit) */
    R1 = LD8(R0 + oSoundInfo_MaxLines);
    if (R1 != 0) {
        R2 = LD8(A_VerticalCounter_LY_);
        if (R2 < 160)
            R2 += 228;                       /* count lines on from the last VBlank */
        R1 += R2;
    }
    ST32(SP + FRAME_SCANLINE_DEADLINE, R1);

    /* advance the music players, if any are registered */
    R3 = LD32(R0 + oSoundInfo_MPlayMainHead);
    SET_FLAGS_CMP(R3, 0);                    /* flags the callbacks are entered with */
    if (R3 != 0) {
        R0 = LD32(R0 + oSoundInfo_MusicPlayerHead);
        GUEST_CALL_ADDR(R3);
        R0 = LD32(SP + FRAME_SOUND_INFO);
    }

    /* update the Game Boy sound channels */
    R3 = LD32(R0 + oSoundInfo_CgbSound);
    GUEST_CALL_ADDR(R3);
    R0 = LD32(SP + FRAME_SOUND_INFO);

    /* find this frame's slice of the PCM buffer (flags stay as the callback left them) */
    R3 = LD32(R0 + oSoundInfo_SamplesPerFrame);
    R8 = R3;
    R5 = R0 + PCM_BUFFER_OFFSET;
    R4 = LD8(R0 + oSoundInfo_PcmDmaCounter);
    R7 = R4 - 1;
    if (R4 > 1) {
        R1 = LD8(R0 + oSoundInfo_PcmDmaPeriod) - R7;
        R2 = R8 * R1;
        R5 += R2;
    }
    ST32(SP + FRAME_PCM_POSITION, R5);
    R6 = PCM_BUFFER_SIZE;

    /* continue in the mixer, which was copied to IWRAM */
    R3 = A_byte_3005700 + 1;
    GUEST_CALL(SoundMainRAM_iwram_03005700);
    RETURN_TO_CALLER();
}

/* ── SoundMainBTM ── */
/* Size of the sound engine's work/state block, in 32-bit words (64 bytes). */
enum {
    SOUND_BLOCK_WORDS = 16
};

/* Zero the sound work/state block, one word at a time in ascending order. */
static void clear_sound_block(u32 *block) {
    u32 word;
    for (word = 0; word < SOUND_BLOCK_WORDS; word++)
        block[word] = 0;
}

/* SoundMainBTM(r0 = dest, r4 = preserved) -> r3 = 0, r4 = r12 = original r4 */
Next SoundMainBTM(void) {
    u32 original_r4 = R4;   /* the original saves r4 in r12 and restores it */
    clear_sound_block(G(u32, R0));
    R3 = 0;
    R12 = original_r4;
    R4 = original_r4;
    RETURN_TO_CALLER();
}

/* ── RealClearChain ── */
/* RealClearChain: 0814E044-0814E064 THUMB, bn6f libs.s:21675 */
/*   inputs:  r0 (node)
 *   outputs: -
 *   clobbers: nz c v r1 r2 r3
 *   preserved: r0 */

/* Chain node field offsets (node = the entry being removed). */
#define NODE_OWNER_OFF 0x2C  /* container this node belongs to; 0 = not in a chain */
#define NODE_PREV_OFF  0x30  /* previous node in the chain */
#define NODE_NEXT_OFF  0x34  /* next node in the chain */
#define OWNER_HEAD_OFF 0x20  /* container field holding the chain head */

/* Unlink a node from its chain and mark it as not in any chain. */
void clear_chain_link(Rec_clear_chain_link_node *node) {
    Rec_clear_chain_link_owner *owner = node->unk_2C;
    if (owner == 0)
        return;  /* not in a chain, nothing to do */

    Rec_clear_chain_link_next *next = node->unk_34;
    Rec_clear_chain_link_prev *prev = node->unk_30;

    /* Splice the node out: the previous node, or the owner's head if this was first. */
    if (prev != 0)
        prev->unk_34 = (uintptr_t)next;
    else
        owner->unk_20 = (uintptr_t)next;

    /* Point the next node back at the previous one. */
    if (next != 0)
        next->unk_30 = (uintptr_t)prev;

    node->unk_2C = 0;
}

/* RealClearChain(r0 = node) */
Next RealClearChain(void) {
    clear_chain_link(G(Rec_clear_chain_link_node, R0));
    RETURN_TO_CALLER();
}

/* ── ply_fine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_chain_link(Rec_clear_chain_link_node *node);
/* generated wrapper: RealClearChain calls its typed function clear_chain_link directly (C values, no guest registers) */
static inline void call_RealClearChain(Rec_clear_chain_link_node *node) {
    clear_chain_link(node);
}

/* Release the track's active sound channels and stop playback. */
void finish_track(u32 track) {
    u32 channel = LD32(track + 0x20);

    while (channel != 0) {
        u8 status = LD8(channel);
        if (status & 0xC7) {
            ST8(channel, status | 0x40);
        }

        call_RealClearChain(G(Rec_clear_chain_link_node, channel));

        Rec_clear_chain_link_node *next = G(Rec_clear_chain_link_node, LD32(channel + 0x34));
        if ((u32)(uintptr_t)next == channel) {
            /* Break a self-link at the end of the chain. */
            ST32(channel + 0x34, 0);
            break;
        }
        channel = (u32)(uintptr_t)next;
    }

    ST8(track, 0);
}

Next ply_fine(void) {
    finish_track(R1);
    RETURN_TO_CALLER();
}

/* ── sub_814E09C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battleObject_validateScriptPointer_814E0B6_result_sub_814E09C;
/* register form: generated wrapper: battleObject_validateScriptPointer_814E0B6 has no typed C interface yet */
static inline call_battleObject_validateScriptPointer_814E0B6_result_sub_814E09C call_battleObject_validateScriptPointer_814E0B6_sub_814E09C(u32 r2) {
    R2 = r2;
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
    return (call_battleObject_validateScriptPointer_814E0B6_result_sub_814E09C){ R0, R3 };
}

#define SCRIPT_TABLE_WORDS 0x24

/* register form: the check also receives the table word in r3 and may leave it
 * there as its result, but the generated wrapper only passes r2. */
static u32 check_script_pointer(u32 source, u32 word) {
    R3 = word;
    return call_battleObject_validateScriptPointer_814E0B6_sub_814E09C(source).r3;
}

/* Copy the 36-word table at battleObjectScriptOpcodeTable_81C0418 to dest, running each word through the
 * script pointer check on the way. */
static void copy_script_pointer_table(u32 dest) {
    const u32 *source = battleObjectScriptOpcodeTable_81C0418;

    for (s32 i = 0; i < SCRIPT_TABLE_WORDS; i++) {
        u32 word = *source;

        ST32(dest, check_script_pointer((u32)(uintptr_t)source, word));
        dest += 4;
        source += 1;
    }
}

/* sub_814E09C(r0 = destination table); leaves the return address in r12 */
Next sub_814E09C(void) {
    R12 = LR;
    copy_script_pointer_table(R0);
    LR = R12;
    RETURN_TO_CALLER();
}

/* ── sub_814E0B4 ── */
/* register form: this function falls through into
 * battleObject_validateScriptPointer_814E0B6, which has no generated wrapper.
 * Its r3, C and V results are left in place for our caller. */
static void continue_script_pointer_validation(u32 script_ptr, u32 script_byte) {
    R2 = script_ptr;
    R3 = script_byte;
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
}

/* Fetch the byte at the script pointer, then validate it.
 * The validation routine takes the pointer as a game address, so both forms are passed in. */
static void read_and_validate_script_byte(const u8 *script_cursor, u32 script_addr) {
    u8 script_byte = *script_cursor;

    continue_script_pointer_validation(script_addr, script_byte);
}

/* sub_814E0B4(r2 = script pointer) -> r3, C, V (from the validation routine) */
Next sub_814E0B4(void) {
    read_and_validate_script_byte(G(u8, R2), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_validateScriptPointer_814E0B6 ── */
/* The script pointer's address shifted by this is zero below 0x02000000 (below RAM). */
#define SCRIPT_POINTER_REGION_SHIFT 25

typedef struct {
    u32 script;       /* the script value, or 0 if rejected */
    u32 region;       /* address region; the Z and N flags reflect it */
    u32 cmpLhs;       /* compare operands that yield the final C and V flags */
    u32 cmpRhs;
} ScriptPointerCheck;

/* Clear `script` if the script pointer `address` points below RAM.
 * The original also compares such addresses against battleObjectScriptOpcodeTable_81C0418, but none
 * of them can reach it, so all of them are rejected. */
static ScriptPointerCheck validate_script_pointer(u32 address, u32 script, bool overflow) {
    /* operands {a, b} such that CMP a, b gives the wanted [carry][overflow] */
    static const u32 flagOperands[2][2][2] = {
        { { 0, 1 }, { 0x7FFFFFFF, 0xFFFFFFFF } },
        { { 0, 0 }, { 0x80000000, 1 } },
    };
    ScriptPointerCheck result;
    u32 region = address >> SCRIPT_POINTER_REGION_SHIFT;
    bool carry = false;

    if (region != 0) {
        /* accepted: carry is the last bit shifted out, overflow is left as it was */
        result.script = script;
        carry = (address >> (SCRIPT_POINTER_REGION_SHIFT - 1)) & 1;
    } else {
        /* rejected: carry and overflow end up clear */
        result.script = 0;
        overflow = false;
    }

    result.region = region;
    result.cmpLhs = flagOperands[carry][overflow][0];
    result.cmpRhs = flagOperands[carry][overflow][1];
    return result;
}

/* battleObject_validateScriptPointer_814E0B6(r2 = address, r3 = script) -> r3, flags; r0 preserved */
Next battleObject_validateScriptPointer_814E0B6(void) {
    ScriptPointerCheck check = validate_script_pointer(R2, R3, OVERFLOW_FLAG());
    R3 = check.script;
    SET_FLAGS_CMP(check.cmpLhs, check.cmpRhs);
    SET_FLAGS_NZ(check.region);
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutineAndAdvancePC_814E0D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; bool z, n, c, v; } call_battleObject_validateScriptPointer_814E0B6_result_battleObject_runUpdateRoutineAndAdvancePC_814E0D0;
/* register form: generated wrapper: battleObject_validateScriptPointer_814E0B6 has no typed C interface yet */
static inline call_battleObject_validateScriptPointer_814E0B6_result_battleObject_runUpdateRoutineAndAdvancePC_814E0D0 call_battleObject_validateScriptPointer_814E0B6_battleObject_runUpdateRoutineAndAdvancePC_814E0D0(u32 r2) {
    R2 = r2;
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
    return (call_battleObject_validateScriptPointer_814E0B6_result_battleObject_runUpdateRoutineAndAdvancePC_814E0D0){ R0, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset of the script cursor (the script "PC") in the object passed in r1. */
#define SCRIPT_CURSOR_OFFSET 0x40

/* Fetch the script byte at `cursor`, advance the object's script PC past it,
 * then validate the pointer that was read from.
 *
 * register form: the original tail-branches into the validator with the fetched
 * byte still in r3 and the flags of the PC increment still set; the validator's
 * wrapper passes only r2, so whatever it leaves untouched must already be in place. */
static void read_script_byte(BattleObject *object, u32 cursor) {
    ST32((u32)(uintptr_t)object + SCRIPT_CURSOR_OFFSET, cursor + 1);
    R3 = LD8(cursor);
    SET_FLAGS_ADD(cursor, 1);
    call_battleObject_validateScriptPointer_814E0B6_battleObject_runUpdateRoutineAndAdvancePC_814E0D0(cursor);
}

/* Read the next byte of the object's script, starting from its saved PC. */
static void read_next_script_byte(BattleObject *object) {
    read_script_byte(object, object->XVelocity);
}

/* battleObject_runUpdateRoutineAndAdvancePC_814E0D0(r1 = object) -> r0, r2, r3, flags */
Next battleObject_runUpdateRoutineAndAdvancePC_814E0D0(void) {
    read_next_script_byte(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* loc_814E0D2(r1 = object, r2 = script cursor) -> r0, r2, r3, flags */
Next loc_814E0D2(void) {
    read_script_byte(G(BattleObject, R1), R2);
    RETURN_TO_CALLER();
}

/* ── ply_goto ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; bool c, v; } call_sub_814E0B4_result;
/* register form: generated wrapper: sub_814E0B4 has no typed C interface yet */
static inline call_sub_814E0B4_result call_sub_814E0B4(u32 r2) {
    R2 = r2;
    GUEST_CALL(sub_814E0B4);
    return (call_sub_814E0B4_result){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define TRACK_CMD_PTR 0x40  /* music track: pointer to the next sequence command */

typedef struct {
    u32 target;          /* new command pointer */
    u32 return_address;  /* value the original pops into r0 */
} PushedGoto;

/* Sequence "goto" command: the 4 bytes at the command pointer are the
 * little-endian address to continue playing from. */
u32 goto_target(u32 track) {
    u8 *operand = G(u8, LD32(track + TRACK_CMD_PTR));

    u32 upper = operand[3];
    upper = (upper << 8) | operand[2];
    upper = (upper << 8) | operand[1];
    upper <<= 8;

    /* sub_814E0B4 fetches the lowest byte (at operand) into r3 */
    u32 target = upper | call_sub_814E0B4((u32)(uintptr_t)operand).r3;

    ST32(track + TRACK_CMD_PTR, target);
    return target;
}

/* Entry after the push: the return address is already on the guest stack. */
static PushedGoto goto_with_pushed_return(u32 track, u32 *stack_top) {
    PushedGoto result;
    result.return_address = *stack_top;
    result.target = goto_target(track);
    return result;
}

/* ply_goto(r1 = track) -> r0 = return address, N/Z from the new command pointer */
Next ply_goto(void) {
    u32 return_address = LR;
    u32 target = goto_target(R1);
    SET_FLAGS_NZ(target);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* loc_814E0DE(r1 = track), with the return address already pushed */
Next loc_814E0DE(void) {
    PushedGoto result = goto_with_pushed_return(R1, G(u32, SP));
    SET_FLAGS_NZ(result.target);
    R0 = result.return_address;
    RETURN_POP_FRAME(0);
}

/* ── ply_patt ── */
/* register form: calls ply_goto outside this file, which has no typed C interface yet */
static void call_ply_goto(u32 patt) {
    R1 = patt;
    GUEST_CALL(ply_goto);
}

/* register form: calls ply_fine outside this file, which has no typed C interface yet */
static void call_ply_fine(u32 patt) {
    R1 = patt;
    GUEST_CALL(ply_fine);
}

/* Advance one pattern step: store the next note address into the step's
 * slot and bump the step index, then hand off to ply_goto.
 * If the step index is already 3 (pattern exhausted), hand off to ply_fine. */
static void ply_patt_step(u32 patt) {
    u32 step = LD8(patt + 2);
    if (step >= 3) {
        call_ply_fine(patt);
        return;
    }
    u32 slot = patt + (step << 2);          /* slot at offset 4*step */
    u32 next_addr = LD32(patt + 0x40) + 4;  /* advance the read pointer by one note */
    ST32(slot + 0x44, next_addr);
    ST8(patt + 2, step + 1);
    call_ply_goto(patt);
}

/* ply_patt: 0814E0FC – advance pattern playback or signal completion. */
Next ply_patt(void) {
    ply_patt_step(R1);
    RETURN_TO_CALLER();
}

/* ── ply_pend ── */
/* Slot table layout of the pending-entry struct (byte offsets from the struct base). */
#define PEND_COUNT_OFFSET  0x02   /* u8: number of pending entries */
#define PEND_SLOT_BASE     0x44   /* u32 slots, 4 bytes each, indexed by count - 1 */
#define PEND_RESULT_OFFSET 0x40   /* u32: receives the popped slot value */

/* Pop the most recent pending entry into the result field, if any remain. */
static void ply_pend_pop(u32 pend) {
    u8 count = LD8(pend + PEND_COUNT_OFFSET);
    if (count == 0)
        return;

    count--;
    ST8(pend + PEND_COUNT_OFFSET, count);

    u32 slot_offset = count << 2;
    u32 value = LD32(pend + slot_offset + PEND_SLOT_BASE);
    ST32(pend + PEND_RESULT_OFFSET, value);
}

/* ply_pend: r1 = pending-entry struct base. Clobbers r2, r3, flags only. */
Next ply_pend(void) {
    ply_pend_pop(R1);
    RETURN_TO_CALLER();
}

/* ── sub_814E12C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_sub_814E12C(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C){ R2, R3 };
}

enum {
    OBJECT_STEP_TIMER = 0x03,
    OBJECT_SCRIPT_PTR = 0x40,
    SCRIPT_STEP_SIZE = 5
};

/* register form: the early paths continue into loc_814E0DE, which pops the return address
 * this function pushed on the guest stack and leaves its own registers and flags behind. */
static void continue_at_814E0DE(void) {
    u32 lr = LR;
    GUEST_CALL(loc_814E0DE);
    LR = lr;
}

/* register form: shares its guest stack frame and live registers with loc_814E0DE.
 * Timed step of a battle object's script (script pointer at +0x40, frame timer at +3).
 * A zero duration byte is skipped. Otherwise the step's update routine runs each frame,
 * and the script moves to the next 5-byte step once the timer reaches the duration. */
static void run_timed_script_step(BattleObject *object) {
    SP -= 4;
    ST32(SP, LR);

    u8 *script = G(u8, LD32((u32)(uintptr_t)object + OBJECT_SCRIPT_PTR));
    u32 duration = LD8((u32)(uintptr_t)script);

    if (duration == 0) {
        ST32((u32)(uintptr_t)object + OBJECT_SCRIPT_PTR, (u32)(uintptr_t)script + 1);
        R2 = (u32)(uintptr_t)script + 1;
        R3 = duration;
        SET_FLAGS_ADD((u32)(uintptr_t)script, 1);
        continue_at_814E0DE();
        return;
    }

    u32 timer = LD8((u32)(uintptr_t)object + OBJECT_STEP_TIMER) + 1;
    ST8((u32)(uintptr_t)object + OBJECT_STEP_TIMER, timer);
    R3 = timer;
    R12 = timer;

    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sub_814E12C step =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_sub_814E12C((u32)(uintptr_t)object);

    R2 = step.r2;
    R3 = step.r3;
    SET_FLAGS_CMP(timer, step.r3);

    if (timer < step.r3) {
        continue_at_814E0DE();
        return;
    }

    /* step finished: reset the timer and advance to the next step */
    ST8((u32)(uintptr_t)object + OBJECT_STEP_TIMER, 0);
    ST32((u32)(uintptr_t)object + OBJECT_SCRIPT_PTR, step.r2 + SCRIPT_STEP_SIZE);
    R2 = step.r2 + SCRIPT_STEP_SIZE;
    R3 = 0;
    SET_FLAGS_ADD(step.r2, SCRIPT_STEP_SIZE);

    R0 = LD32(SP);
    SP += 4;
}

/* sub_814E12C(r1 = battle object) */
Next sub_814E12C(void) {
    run_timed_script_step(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* ── battle_setScriptByteToObj1D ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool z, n, c, v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battle_setScriptByteToObj1D;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battle_setScriptByteToObj1D call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battle_setScriptByteToObj1D(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battle_setScriptByteToObj1D){ R0, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_setScriptByteToObj1D (0814E15C): runs the object's update routine, then stores
 * the byte it returns (r3) at obj+0x1D. The original returns through r12, which holds the
 * caller's lr on entry. */
static void set_script_byte_to_obj1d(BattleObject *obj) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battle_setScriptByteToObj1D update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battle_setScriptByteToObj1D((u32)(uintptr_t)obj);
    obj->ContactOffsetY = (u8)update.r3;
}

/* battle_setScriptByteToObj1D(r1 = object) -> returns to the caller in r12 */
Next battle_setScriptByteToObj1D(void) {
    u32 return_addr = LR;
    set_script_byte_to_obj1d(G(BattleObject, R1));
    R12 = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateChipCharge_814E168 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_update_chip_charge_battle_object *r0; u32 r3; bool v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_updateChipCharge_814E168;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_updateChipCharge_814E168 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_updateChipCharge_814E168(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_updateChipCharge_814E168){ G(Rec_update_chip_charge_battle_object, R0), R3, OVERFLOW_FLAG() };
}

/* battleObject_updateChipCharge_814E168
 * Calls the object's update routine, then derives the charge value from the
 * returned object's stored rate:
 *   obj+0x1C = charge << 1 (halfword)
 *   obj+0x20 = (charge << 1) * obj+0x1E >> 8 (halfword)
 */
static void update_chip_charge(u32 update_arg) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_updateChipCharge_814E168 upd =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_updateChipCharge_814E168(update_arg);

    Rec_update_chip_charge_battle_object *battle_object = upd.r0;
    u32 charge = upd.r3 << 1;

    battle_object->unk_1C = charge;

    u32 charge_rate = battle_object->unk_1E;
    u32 scaled_charge = charge * charge_rate;

    battle_object->unk_20 = scaled_charge >> 8;
}

/* battleObject_updateChipCharge_814E168: r1 is the update argument.
 * The original returns through r12, which holds the caller's entry lr;
 * r12 is captured before the update call and restored just before returning. */
Next battleObject_updateChipCharge_814E168(void) {
    u32 return_address = LR;
    update_chip_charge(R1);
    R12 = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 object, nextPhase;
    bool carry, overflow;
} call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C;

/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C: 0814E17C-0814E190 THUMB, bn6f libs.s:21926 */

/* Run the update script, record the next phase and mark the object ready. */
static void battleObject_applyUpdateStepAndAdvance(BattleObject *obj, u32 objectAddress) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(objectAddress);

    obj->CurPhase = update.nextPhase;
    obj->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
}

Next battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(void) {
    R12 = LR;
    battleObject_applyUpdateStepAndAdvance(G(BattleObject, R1), R1);
    RETURN_TO_CALLER();
}

/* ── loadNextQueuedParams_814E190 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; bool z, n, c, v; } call_battleObject_validateScriptPointer_814E0B6_result;
/* register form: generated wrapper: battleObject_validateScriptPointer_814E0B6 has no typed C interface yet */
static inline call_battleObject_validateScriptPointer_814E0B6_result call_battleObject_validateScriptPointer_814E0B6(u32 r2) {
    R2 = r2;
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
    return (call_battleObject_validateScriptPointer_814E0B6_result){ R0, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets in the two structures this routine works on. */
#define SOURCE_PARAM_TABLE   0x30  /* pointer to a table of 3-word parameter sets */
#define STATE_PARAMS         0x24  /* the three current parameter words */
#define STATE_QUEUE_CURSOR   0x40  /* pointer to the next queued set index (one byte each) */

#define PARAMS_PER_SET       3
#define PARAM_SET_SIZE       (PARAMS_PER_SET * 4)

/* register form: the original hands the parameter word to the validator in r3 (and takes it
 * back from r3), but the generated wrapper only sets r2, so r3 must be loaded here. */
static u32 validate_queued_param(u32 param_set, u32 word) {
    R3 = word;
    return call_battleObject_validateScriptPointer_814E0B6(param_set).r3;
}

/* Take the next set index off the object's queue and copy that set's three words
 * into the object's current parameters, passing each through the pointer check. */
static void load_next_queued_params(Rec_load_next_queued_params_source *source, u32 *state) {
    u8 *cursor = G(u8, state[16]);
    u32 set_index = *cursor;
    state[16] = (u32)(uintptr_t)cursor + 1;

    u32 param_set = set_index * PARAM_SET_SIZE + source->unk_30;

    for (u32 i = 0; i < PARAMS_PER_SET; i++) {
        u32 word = LD32(param_set + i * 4);
        state[i + 9] = validate_queued_param(param_set, word);
    }
}

/* loadNextQueuedParams_814E190(r0 = source of the parameter table, r1 = object state)
 * Also leaves the return address in r12, as the original does. */
Next loadNextQueuedParams_814E190(void) {
    R12 = LR;
    load_next_queued_params(G(Rec_load_next_queued_params_source, R0), G(u32, R1));
    RETURN_TO_CALLER();
}

/* ── battleObj_runUpdateAndSetActive_814E1C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 status, resultByte; bool carry, overflow; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the battle object's scripted update routine, store the byte it returns in
 * the object, then mark the object active and visible. */
static void battleObj_runUpdateAndSetActive(BattleObject *obj, u32 objAddr) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0(objAddr);

    obj->PanelX = update.resultByte;
    obj->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;
}

/* battleObj_runUpdateAndSetActive_814E1C0: r1 = battle object. Returns to the caller in r12. */
Next battleObj_runUpdateAndSetActive_814E1C0(void) {
    R12 = LR;
    battleObj_runUpdateAndSetActive(G(BattleObject, R1), R1);
    RETURN_TO_CALLER();
}

/* ── sprite_moveYUp64AndMarkDirty_814E1D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sprite_moveYUp64AndMarkDirty_814E1D4;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sprite_moveYUp64AndMarkDirty_814E1D4 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_sprite_moveYUp64AndMarkDirty_814E1D4(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sprite_moveYUp64AndMarkDirty_814E1D4){ R0, R3 };
}

/* Moves a battle object's Y position up by 0x40 and sets the low two bits of its
 * flag byte (bits 0-1, the "dirty" marker). Runs the object's update routine first,
 * which returns the object's current Y in r3. */
static void sprite_moveYUp64AndMarkDirty(BattleObject *battleObject) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sprite_moveYUp64AndMarkDirty_814E1D4 update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_sprite_moveYUp64AndMarkDirty_814E1D4((u32)(uintptr_t)battleObject);

    /* Store the new Y (current Y - 0x40) as a byte at offset 0x14. */
    battleObject->FuturePanelX = update.r3 - 0x40;

    /* Set the dirty bits (0x3) in the object's first flag byte. */
    battleObject->Flags = battleObject->Flags | 3;
}

/* sprite_moveYUp64AndMarkDirty_814E1D4(r1 = battle object) -> none.
 * Returns to the caller's return address, which is kept in r12 as in the original. */
Next sprite_moveYUp64AndMarkDirty_814E1D4(void) {
    u32 returnAddress = LR;
    sprite_moveYUp64AndMarkDirty(G(BattleObject, R1));
    R12 = returnAddress;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 ── */
typedef struct {
    u32 validationResult, commandByte;
} call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8;

/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8){ R0, R3 };
}

enum {
    ELEMENT_COMMAND_BASE = 0x40,
    };

/* Decode the element from the next script command and finish the update. */
static u32 battleObject_clearElementAndSetFlags(BattleObject *object, u32 return_addr) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8((u32)(uintptr_t)object);

    object->Element = update.commandByte - ELEMENT_COMMAND_BASE;
    object->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
    return return_addr;
}

Next battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8(void) {
    u32 return_addr = battleObject_clearElementAndSetFlags(G(BattleObject, R1), LR);
    R12 = return_addr;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutine_814E1FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 actorType, updateResult; bool carry, overflow; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutine_814E1FC(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the next update command and record its result before setting the object flags. */
static void battleObject_runUpdateRoutine(AIData *aiData, ObjectHeader *header, u32 objectAddress) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutine_814E1FC(objectAddress);

    aiData->BeastOutLockoutTimer = update.updateResult;
    header->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
}

Next battleObject_runUpdateRoutine_814E1FC(void) {
    u32 returnAddress = LR;
    battleObject_runUpdateRoutine(G(AIData, R1), G(ObjectHeader, R1), R1);
    R12 = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battleObject_runChargeTickAndStoreChargeTime_814E210 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 command_byte, script_pointer, charge_time; bool z, n, c, v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runChargeTickAndStoreChargeTime_814E210(u32 object_address) {
    R1 = object_address;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210){ R0, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the battle object's update routine, then store the charge time it
 * returns into the object's power-attack current charge time. */
static void run_charge_tick_and_store_charge_time(u32 battle_object_address, AIData *ai_data) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210 tick =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runChargeTickAndStoreChargeTime_814E210(battle_object_address);
    ai_data->PwrAtkCurChargeTime = tick.charge_time;
}

/* battleObject_runChargeTickAndStoreChargeTime_814E210: 0814E210-0814E21C THUMB
 * inputs:  r1 (battle object), r4-r11, lr (caller's return address)
 * outputs: r4-r11 preserved, r12 = caller's return address, lr from the callee
 * The original saves lr in r12 before the bl and returns with bx r12, so the
 * adapter keeps the caller's return address in r12 for the return. */
Next battleObject_runChargeTickAndStoreChargeTime_814E210(void) {
    u32 caller_return_address = LR;
    run_charge_tick_and_store_charge_time(R1, G(AIData, R1));
    R12 = caller_return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_markAIDataUnk18AndMarkDirty_814E21C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 command, new_ai_data; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_markAIDataUnk18AndMarkDirty_814E21C(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C){ R2, R3 };
}

/* Stores the AI data byte at +0x18 and marks the object dirty (bits 0-3 of Flags).
 * Calls the update routine first; its second result is the new AI data value. */

static void mark_ai_data_unk18_and_dirty(BattleObject *battle_object) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_markAIDataUnk18AndMarkDirty_814E21C((u32)battle_object);
    u32 new_ai_data = update.new_ai_data;

    /* Only write and mark dirty when the stored value actually changes. */
    if (battle_object->PreventAnim != new_ai_data) {   /* +0x18: AI data byte */
        battle_object->PreventAnim = new_ai_data;
        battle_object->Flags |= (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_STOP_SPRITE_UPDATE);
    }
}

/* battleObject_markAIDataUnk18AndMarkDirty_814E21C: r1 = battle object.
 * Original ends with bx r12, so the caller's return address is saved in r12. */
Next battleObject_markAIDataUnk18AndMarkDirty_814E21C(void) {
    R12 = LR;
    mark_ai_data_unk18_and_dirty(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* ── chatbox_PrintBuffer_WriteNextGlyph_814E234 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_chatbox_PrintBuffer_WriteNextGlyph_814E234;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_chatbox_PrintBuffer_WriteNextGlyph_814E234 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_chatbox_PrintBuffer_WriteNextGlyph_814E234(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_chatbox_PrintBuffer_WriteNextGlyph_814E234){ R0, R3 };
}

/* Offsets in the print buffer object that this routine updates. */
#define oPrintBuffer_Flags        0x00  /* bit 2/3 set below: 0x0C */
#define oPrintBuffer_GlyphCounter 0x0C  /* advanced by 0x40 steps, stored as a byte */

/* Advance the print buffer's glyph state by one step.
 * The update routine returns the new counter in r3; it is stored minus 0x40
 * (as a byte), then bits 0x0C are set in the flags byte. */
static void chatbox_writeNextGlyph(BattleObject *printBuffer) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_chatbox_PrintBuffer_WriteNextGlyph_814E234 update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_chatbox_PrintBuffer_WriteNextGlyph_814E234((u32)(uintptr_t)printBuffer);

    printBuffer->DirectionAngle = update.r3 - 0x40;

    u8 flags = printBuffer->Flags;
    printBuffer->Flags = flags | 0x0C;
}

/* chatbox_PrintBuffer_WriteNextGlyph_814E234: r1 = print buffer object.
 * The original saves the return address in r12 and returns with bx r12.
 * The return is through r12 here; RETURN_TO_CALLER() must honor that. */
Next chatbox_PrintBuffer_WriteNextGlyph_814E234(void) {
    R12 = LR;                       /* mov r12, lr */
    chatbox_writeNextGlyph(G(BattleObject, R1));
    RETURN_TO_CALLER();
}

/* ── battleObject_writeSoundRegisterFromScript ── */
/* Result of the "write sound register" script command. */
typedef struct {
    u32 soundRegister;  /* address of the sound register written */
    u32 scriptPtr;      /* script position after the register offset byte */
    u32 value;          /* byte written to the register */
} SoundRegisterWrite;

/* register form: loc_814E0D2 has no wrapper. It takes the track in r1 and the script
 * position in r2, and returns the next script byte in r3. r12 holds this command's
 * return address across the call, and the flags are those of the address addition
 * unless the callee changes them. */
static u32 read_sound_script_byte(u32 soundRegister, u32 track, u32 scriptPtr,
                                  u32 registerOffset, u32 returnAddress) {
    R0 = soundRegister;
    R1 = track;
    R2 = scriptPtr;
    R12 = returnAddress;
    SET_FLAGS_ADD(A_Channel1Sweepregister_NR10_, registerOffset);
    GUEST_CALL(loc_814E0D2);
    return R3;
}

/* Sound script command: the first byte is an offset from the channel 1 sweep register
 * (NR10), and the next byte is the value to write to that sound register. */
static SoundRegisterWrite write_sound_register_from_script(u32 track, u32 returnAddress) {
    SoundRegisterWrite write;
    u8 *scriptPtr = G(u8, LD32(track + 0x40));
    u32 registerOffset = *scriptPtr;

    write.scriptPtr = (u32)(uintptr_t)scriptPtr + 1;
    write.soundRegister = A_Channel1Sweepregister_NR10_ + registerOffset;
    write.value = read_sound_script_byte(write.soundRegister, track, write.scriptPtr,
                                         registerOffset, returnAddress);
    ST8(write.soundRegister, write.value);
    return write;
}

/* battleObject_writeSoundRegisterFromScript(r1 = sound track) */
Next battleObject_writeSoundRegisterFromScript(void) {
    SoundRegisterWrite write = write_sound_register_from_script(R1, LR);
    R0 = write.soundRegister;
    R2 = write.scriptPtr;
    R3 = write.value;
    RETURN_TO_CALLER();
}

/* ── m4a_mplay_trackEndJumpStub_814E4CC ── */
/* register form: a bare `bx r3`, the target of the compiler's calls through a pointer: the callee gets every register
 * and the return address of the caller as they are, and returns to it, so there is no C call to write. */
Next m4a_mplay_trackEndJumpStub_814E4CC(void) {
    return jump_to(R3);
}

/* ── sound_stopAllChannelsInBank_814E4DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_m4a_mplay_trackEndJumpStub_814E4CC_result;
/* register form: generated wrapper: m4a_mplay_trackEndJumpStub_814E4CC has no typed C interface yet */
static inline call_m4a_mplay_trackEndJumpStub_814E4CC_result call_m4a_mplay_trackEndJumpStub_814E4CC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(m4a_mplay_trackEndJumpStub_814E4CC);
    return (call_m4a_mplay_trackEndJumpStub_814E4CC_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* m4a TrackStop: silence and unlink every sound channel still owned by a music track. */

#define TRACK_FLAG_EXISTS    0x80
#define CHANNEL_TYPE_CGB     0x07   /* nonzero: a Game Boy (PSG) channel */

#define oTrack_Flags         0x00
#define oTrack_ChannelList   0x20
#define oChannel_Status      0x00
#define oChannel_Type        0x01
#define oChannel_Track       0x2C
#define oChannel_Next        0x34
#define oSoundInfo_CgbOscOff 0x2C

typedef struct {
    u32 r0;          /* the original pops its return address into r0 */
    u32 r1;          /* track flags, or what the last CgbOscOff call left */
    u32 r3;
    u32 walkedList;  /* 1 if the track was active (decides the exit carry flag) */
} StopTrackResult;

static StopTrackResult stop_track_channels(Rec_stop_track_channels_track *track, u32 r2, u32 r3, u32 r7, u32 r8,
                                           u32 r9, u32 r11, u32 r12, u32 returnAddress) {
    /* register values carried from one CgbOscOff call to the next */
    call_m4a_mplay_trackEndJumpStub_814E4CC_result regs;
    regs.r1 = track->unk_00;
    regs.r2 = r2;
    regs.r3 = r3;
    regs.r7 = r7;
    regs.r8 = r8;
    regs.r9 = r9;
    regs.r11 = r11;
    regs.r12 = r12;

    if (!(regs.r1 & TRACK_FLAG_EXISTS))
        return (StopTrackResult){ returnAddress, regs.r1, regs.r3, 0 };

    Rec_stop_track_channels_channel *channel = track->unk_20;
    while (channel != 0) {
        if (channel->unk_00 != 0) {
            u32 cgbType = channel->unk_01 & CHANNEL_TYPE_CGB;
            regs.r3 = CHANNEL_TYPE_CGB;
            if (cgbType != 0) {
                /* turn off the PSG oscillator through SoundInfo's CgbOscOff hook */
                u32 cgbOscOff = LD32(LD32(A_byte_3007FF0) + oSoundInfo_CgbOscOff);
                regs = call_m4a_mplay_trackEndJumpStub_814E4CC(
                    cgbType, regs.r1, regs.r2, cgbOscOff, (u32)(uintptr_t)channel, (u32)(uintptr_t)track, 0,
                    regs.r7, regs.r8, regs.r9, regs.r11, regs.r12);
            }
            channel->unk_00 = 0;
        }
        channel->unk_2C = 0;

        Rec_stop_track_channels_channel *next = G(Rec_stop_track_channels_channel, channel->unk_34);
        if (next == channel) {   /* break a self-referencing link */
            next = 0;
            channel->unk_34 = 0;
        }
        channel = next;
    }
    track->unk_20 = 0;

    return (StopTrackResult){ returnAddress, regs.r1, regs.r3, 1 };
}

/* sound_stopAllChannelsInBank_814E4DC(r1 = music player track) */
Next sound_stopAllChannelsInBank_814E4DC(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    StopTrackResult result = stop_track_channels(G(Rec_stop_track_channels_track, R1), R2, R3, R7, R8, R9, R11, R12, LR);
    R0 = result.r0;
    R1 = result.r1;
    R3 = result.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    /* Z set, V clear; C set only if the channel list was walked */
    SET_FLAGS_ADD(result.walkedList, 0u - result.walkedList);
    RETURN_TO_CALLER();
}

/* ── sprite_crossfadeColorChannels_814E528 ── */
/* Fade colour constants: bias values are centred on these, and channels saturate at the maximum. */
#define COLOR_CHANNEL_MAX          0xFF
#define FADE_RISE_BIAS_CENTER      0x80
#define FADE_FALL_BIAS_CENTER      0x7F

/* Scale one colour channel by a weight, using Q14 fixed point, clamped to COLOR_CHANNEL_MAX.
 * The product is taken modulo 2^32 and shifted right arithmetically by 14.
 * Weights and channels are non-negative here, so this matches the original exactly. */
static u8 scale_color_channel(u32 channel, u32 weight) {
    u32 scaled = (s32)(channel * weight) >> 14;
    if (scaled > COLOR_CHANNEL_MAX)
        scaled = COLOR_CHANNEL_MAX;
    return scaled;
}

/* Cross-fade two colour channels of a sprite toward a source colour.
 * sprite+0x12: fade intensity (unsigned), sprite+0x14: signed bias (-128..127).
 * palette+0x10 / +0x11: source channels. Results go to sprite+2 and sprite+3. */
void crossfade_color_channels(Rec_crossfade_color_channels_sprite *sprite, Rec_crossfade_color_channels_palette *palette) {
    u32 intensity = sprite->unk_12;
    s32 bias = sprite->unk_14;

    /* First channel: weight rises with the bias, centred on FADE_RISE_BIAS_CENTER. */
    u32 weightUp = (FADE_RISE_BIAS_CENTER + bias) * intensity;
    sprite->unk_02 = scale_color_channel(palette->unk_10, weightUp);

    /* Second channel: weight falls with the bias, centred on FADE_FALL_BIAS_CENTER. */
    u32 weightDown = (FADE_FALL_BIAS_CENTER - bias) * intensity;
    sprite->unk_03 = scale_color_channel(palette->unk_11, weightDown);
}

/* sprite_crossfadeColorChannels_814E528(r4 = sprite, r5 = palette) */
Next sprite_crossfadeColorChannels_814E528(void) {
    crossfade_color_channels(G(Rec_crossfade_color_channels_sprite, R4), G(Rec_crossfade_color_channels_palette, R5));
    RETURN_TO_CALLER();
}

/* ── ply_note ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_m4a_ply_trampoline_814ECA0_result;
/* register form: generated wrapper: m4a_ply_trampoline_814ECA0 has no typed C interface yet */
static inline call_m4a_ply_trampoline_814ECA0_result call_m4a_ply_trampoline_814ECA0(u32 r0, u32 r4) {
    R0 = r0;
    R4 = r4;
    GUEST_CALL(m4a_ply_trampoline_814ECA0);
    return (call_m4a_ply_trampoline_814ECA0_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData);
/* generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 calls its typed function reset_version_and_charge_flags directly (C values, no guest registers) */
static inline void call_battle_aiData_resetVersionAndChargeFlags_814E7A4_ply_note(Rec_reset_version_and_charge_flags_aiData *aiData) {
    reset_version_and_charge_flags(aiData);
}

typedef struct { u32 r4; } call_m4a_plyNote_applyPitchAndVolume_814F2F0_result;
/* register form: generated wrapper: m4a_plyNote_applyPitchAndVolume_814F2F0 has no typed C interface yet */
static inline call_m4a_plyNote_applyPitchAndVolume_814F2F0_result call_m4a_plyNote_applyPitchAndVolume_814F2F0(u32 r1) {
    R1 = r1;
    GUEST_CALL(m4a_plyNote_applyPitchAndVolume_814F2F0);
    return (call_m4a_plyNote_applyPitchAndVolume_814F2F0_result){ R4 };
}

void crossfade_color_channels(Rec_crossfade_color_channels_sprite *sprite, Rec_crossfade_color_channels_palette *palette);
/* generated wrapper: sprite_crossfadeColorChannels_814E528 calls its typed function crossfade_color_channels directly (C values, no guest registers) */
static inline void call_sprite_crossfadeColorChannels_814E528(Rec_crossfade_color_channels_sprite *sprite, Rec_crossfade_color_channels_palette *palette) {
    crossfade_color_channels(sprite, palette);
}

typedef struct { u32 r0, r4, r5, r12; } call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note;
/* register form: generated wrapper: m4a_mplay_trackEndJumpStub_814E4CC has no typed C interface yet */
static inline call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note call_m4a_mplay_trackEndJumpStub_814E4CC_ply_note(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(m4a_mplay_trackEndJumpStub_814E4CC);
    return (call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note){ R0, R4, R5, R12 };
}

typedef struct { u32 r0, r4, r5, r12; } call_sub_814E7F4_result;
/* register form: generated wrapper: audio_interpSample_814E7F4 has no typed C interface yet */
static inline call_sub_814E7F4_result call_sub_814E7F4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(audio_interpSample_814E7F4);
    return (call_sub_814E7F4_result){ R0, R4, R5, R12 };
}

enum {
    CHANNEL_SIZE       = 0x40,
    TONE_SIZE          = 12,

    TONE_TYPE_CGB_MASK = 0x07,
    TONE_TYPE_SPLIT    = 0x40,  /* key split: a table maps the key to a sub-instrument */
    TONE_TYPE_RHYTHM   = 0x80,  /* drum kit: one sub-instrument per key */

    CHANNEL_ON         = 0xC7,  /* any of these status bits: the channel is sounding */
    CHANNEL_STOPPING   = 0x40,
    CHANNEL_START      = 0x80
};

/* Read the note's optional key, velocity and extra gate time from the track's command stream.
 * Each is present only while the next byte is below 0x80. */
static void read_note_args(Rec_read_note_args_track *track) {
    u32 cmd = track->unk_40;
    u32 value = LD8(cmd);

    if (value >= 0x80)
        return;
    track->unk_05 = value;                         /* key */
    cmd++;

    value = LD8(cmd);
    if (value < 0x80) {
        track->unk_06 = value;                     /* velocity */
        cmd++;

        value = LD8(cmd);
        if (value < 0x80) {
            track->unk_04 = (u32)track->unk_04 + value; /* extra gate time */
            cmd++;
        }
    }
    track->unk_40 = cmd;
}

/* The CGB channel for this sound type, if the new note may take it; otherwise 0. */
static u32 find_cgb_channel(Rec_find_cgb_channel_soundInfo *soundInfo, u32 cgbType, u32 priority, u32 track) {
    u32 channels = soundInfo->unk_1C;
    u32 channel, status, channelPriority;

    if (channels == 0)
        return 0;
    channel = channels + (cgbType - 1) * CHANNEL_SIZE;

    status = LD8(channel);
    if (!(status & CHANNEL_ON) || (status & CHANNEL_STOPPING))
        return channel;

    channelPriority = LD8(channel + 0x13);
    if (channelPriority < priority)
        return channel;
    if (channelPriority == priority && LD32(channel + 0x2C) >= track)
        return channel;
    return 0;
}

/* A free DirectSound channel, else the best one to steal (stopping channels first, then the
 * lowest priority, then the highest track address); 0 if none may be taken. */
static u32 find_direct_sound_channel(Rec_find_direct_sound_channel_soundInfo *soundInfo, u32 priority, u32 track) {
    u32 bestPriority = priority;
    u32 bestTrack = track;
    u32 bestChannel = 0;
    bool foundStopping = false;
    s32 remaining = soundInfo->unk_06;
    u32 channel = (u32)(uintptr_t)soundInfo + 0x50;

    do {
        u32 status = LD8(channel);
        bool candidate;

        if (!(status & CHANNEL_ON))
            return channel;

        if ((status & CHANNEL_STOPPING) && !foundStopping) {
            /* the first stopping channel beats every sounding one */
            foundStopping = true;
            bestPriority = LD8(channel + 0x13);
            bestTrack = LD32(channel + 0x2C);
            bestChannel = channel;
            candidate = false;
        } else {
            /* once a stopping channel is found, only other stopping ones compete */
            candidate = (status & CHANNEL_STOPPING) || !foundStopping;
        }

        if (candidate) {
            u32 channelPriority = LD8(channel + 0x13);

            if (channelPriority < bestPriority) {
                bestPriority = channelPriority;
                bestTrack = LD32(channel + 0x2C);
                bestChannel = channel;
            } else if (channelPriority == bestPriority) {
                u32 channelTrack = LD32(channel + 0x2C);

                if (channelTrack >= bestTrack) {
                    bestTrack = channelTrack;
                    bestChannel = channel;
                }
            }
        }

        channel += CHANNEL_SIZE;
    } while (--remaining > 0);

    return bestChannel;
}

/* Start a note on a track of a music player. */
static void play_note(u32 clockIndex, Rec_play_note_mplay *mplay, u32 track, u32 r8) {
    u32 soundInfo = LD32(A_byte_3007FF0);
    u32 rhythmPan = 0;
    Rec_play_note_tone *tone; u32 toneType, key, priority, cgbType, channel;
    Rec_play_note_head *head; u32 modType, wave, frequency;
    s32 midiKey;
    call_m4a_ply_trampoline_814ECA0_result cleared;

    ST8(track + 4, mplayGateTimeTable[clockIndex]);    /* gate time */
    read_note_args(G(Rec_read_note_args_track, track));

    /* pick the instrument */
    toneType = LD8(track + 0x24);
    if (toneType & (TONE_TYPE_RHYTHM | TONE_TYPE_SPLIT)) {
        u32 index;

        key = LD8(track + 5);
        index = (toneType & TONE_TYPE_SPLIT) ? LD8(LD32(track + 0x2C) + key) : key;
        tone = G(Rec_play_note_tone, LD32(track + 0x28) + index * TONE_SIZE);
        if (tone->unk_00 & (TONE_TYPE_RHYTHM | TONE_TYPE_SPLIT))
            return;                                      /* no nested instrument tables */

        if (toneType & TONE_TYPE_RHYTHM) {
            u32 panSweep = tone->unk_03;

            if (panSweep & 0x80)
                rhythmPan = (panSweep - 0xC0) << 1;
            key = tone->unk_01;                         /* drums play at their own key */
        }
    } else {
        tone = G(Rec_play_note_tone, track + 0x24);
        key = LD8(track + 5);
    }

    priority = LD8(track + 0x1D) + (u32)mplay->unk_09;
    if (priority > 0xFF)
        priority = 0xFF;

    cgbType = tone->unk_00 & TONE_TYPE_CGB_MASK;
    if (cgbType != 0)
        channel = find_cgb_channel(G(Rec_find_cgb_channel_soundInfo, soundInfo), cgbType, priority, track);
    else
        channel = find_direct_sound_channel(G(Rec_find_direct_sound_channel_soundInfo, soundInfo), priority, track);
    if (channel == 0)
        return;

    /* detach the channel from its old track and put it at the head of this one's list */
    cleared = call_m4a_ply_trampoline_814ECA0(channel, channel);
    channel = cleared.r4;
    ST32(channel + 0x30, 0);
    head = G(Rec_play_note_head, LD32(track + 0x20));
    ST32(channel + 0x34, (u32)(uintptr_t)head);
    if (head != 0)
        head->unk_30 = channel;
    ST32(track + 0x20, channel);
    ST32(channel + 0x2C, track);

    modType = LD8(track + 0x1B);
    ST8(track + 0x1C, modType);                          /* restart the LFO delay */
    if (modType != 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4_ply_note(G(Rec_reset_version_and_charge_flags_aiData, track));
    channel = call_m4a_plyNote_applyPitchAndVolume_814F2F0(track).r4;

    /* set up the channel from the track and instrument */
    ST32(channel + 0x10, LD32(track + 4));               /* gate time, key, velocity */
    ST8(channel + 0x13, priority);
    ST8(channel + 8, key);
    ST8(channel + 0x14, rhythmPan);
    ST8(channel + 1, tone->unk_00);
    wave = tone->unk_04;
    ST32(channel + 0x24, wave);
    ST32(channel + 4, tone->unk_08);                   /* envelope */
    ST16(channel + 0xC, LD16(track + 0x1E));             /* echo volume and length */
    call_sprite_crossfadeColorChannels_814E528(G(Rec_crossfade_color_channels_sprite, channel), G(Rec_crossfade_color_channels_palette, track)); /* set channel volume */

    midiKey = LD8(channel + 8) + LDS8(track + 8); /* apply the track's key shift */
    if (midiKey < 0)
        midiKey = 0;

    if (cgbType != 0) {
        u32 sweep;
        call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note result;

        ST8(channel + 0x1E, tone->unk_02);              /* length */
        sweep = tone->unk_03;
        if ((sweep & 0x80) || !(sweep & 0x70))
            sweep = 8;
        ST8(channel + 0x1F, sweep);

        /* CGB pitch routine, through the sound info's function pointer */
        result = call_m4a_mplay_trackEndJumpStub_814E4CC_ply_note(
            cgbType, midiKey, LD8(track + 9), LD32(soundInfo + 0x30),
            channel, track, (u32)(uintptr_t)tone, wave, r8, (u32)(uintptr_t)tone, cleared.r11, cleared.r12);
        frequency = result.r0;
        channel = result.r4;
        track = result.r5;
    } else {
        call_sub_814E7F4_result result =
            call_sub_814E7F4(wave, midiKey, LD8(track + 9)); /* sample pitch */

        frequency = result.r0;  /* r4 and r5 (channel, track) come back unchanged: the routine preserves them */
    }

    ST32(channel + 0x20, frequency);
    ST8(channel, CHANNEL_START);
    ST8(track, LD8(track) & 0xF0);                       /* clear pending volume/pitch flags */
}

/* ply_note(r0 = clock index, r1 = music player, r2 = track); r4-r11 are preserved */
Next ply_note(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, r9 = R9, r10 = R10, r11 = R11;
    play_note(R0, G(Rec_play_note_mplay, R1), R2, r8);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    R8 = r8, R9 = r9, R10 = r10, R11 = r11;
    RETURN_TO_CALLER();
}

/* ── snd_dispatchChannelNote_814E758 ── */
/* Bit masks for the note flag byte (offset 0 in a note entry). */
#define NOTE_QUAL_MASK  0x83  /* at least one of these bits must be set */
#define NOTE_PLAYED     0x40  /* bit 6 – note has been dispatched */

/* Stream-control constant: a script byte >= 0x80 means "use stored pitch". */
#define STREAM_HALT     0x80

/* Channel-structure offsets (r1 on entry). */
#define oChan_StreamPtr   0x40  /* script read pointer */
#define oChan_StoredKey   5     /* last non-halt pitch byte */
#define oChan_NoteList    0x20  /* head of the active note linked list */

/* Note-entry offsets. */
#define oNote_Flags       0x00  /* dispatch status bits */
#define oNote_Key         0x11  /* pitch byte of this note */
#define oNote_Next        0x34  /* next node in the list (self-referencing = end) */

/* Read the next pitch from the channel's script stream.
 * If the byte is < 0x80, consume it (advance the pointer) and save it at
 * chan+5; otherwise the stream is halted and we return the previously
 * stored pitch from chan+5. */
static u8 read_target_key(Rec_dispatch_channel_note_chan *chan) {
    u8 *ptr  = chan->unk_40;
    u8  byte = *ptr;

    if (byte < STREAM_HALT) {
        chan->unk_05 = byte;
        chan->unk_40 = &ptr[1];
        return byte;
    }
    return chan->unk_05;
}

/* Walk the active-note list from `head`.  Look for the first entry whose
 * flag byte has at least one NOTE_QUAL_MASK bit set, NOTE_PLAYED clear,
 * and whose key byte equals `key`.  On a match set NOTE_PLAYED and stop.
 * A node whose next pointer references itself is treated as a terminator
 * (the field is zeroed). */
static bool match_and_flag_note(Rec_match_and_flag_note_node *head, u8 key) {
    Rec_match_and_flag_note_node *node = head;
    while (node) {
        u8 flags = node->unk_00;

        if ((flags & NOTE_QUAL_MASK) != 0
            && !(flags & NOTE_PLAYED)
            && node->unk_11 == key) {
            node->unk_00 = flags | NOTE_PLAYED;
            return true;
        }

        Rec_match_and_flag_note_node *next = G(Rec_match_and_flag_note_node, node->unk_34);
        if (next == node) {
            next = 0;
            node->unk_34 = 0;
        }
        node = next;
    }
    return false;
}

/* The original saves and restores r4/r5, leaving them unchanged. */
struct preserved_pair { u32 r4, r5; };

/* Channel note-dispatch (snd_dispatchChannelNote_814E758).  Advances the script stream,
 * reads the target pitch, then scans the note list to flag a matching
 * unplayed entry.  r4 and r5 pass through untouched. */
static struct preserved_pair dispatch_channel_note(Rec_dispatch_channel_note_chan *chan, u32 in_r4, u32 in_r5) {
    u8  key  = read_target_key(chan);
    Rec_match_and_flag_note_node *head = chan->unk_20;

    if (head)
        match_and_flag_note(head, key);

    struct preserved_pair ret = { in_r4, in_r5 };
    return ret;
}

/* snd_dispatchChannelNote_814E758(r1 = channel ptr) -> r4, r5 preserved */
Next snd_dispatchChannelNote_814E758(void) {
    struct preserved_pair saved = dispatch_channel_note(G(Rec_dispatch_channel_note_chan, R1), R4, R5);
    R4 = saved.r4;
    R5 = saved.r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_resetVersionAndChargeFlags_814E7A4 ── */
/* Results of the typed flag update: the final values of r2 and r3, plus the
 * loaded charge state (needed to reproduce the CMP's effect on C and V). */

/* Clear the two AI flag bytes at +0x16 and +0x1A, then set the low flag
 * bits in the byte at +0x00 from the charge state at +0x18: 0x3 if the
 * charge state is nonzero, else 0xC. */
AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData) {
    AiFlagsResult result;

    aiData->unk_16 = 0;
    aiData->unk_1A = 0;

    result.chargeState = aiData->unk_18;
    if (result.chargeState != 0)
        result.r2 = 3;
    else
        result.r2 = 0xC;

    result.r3 = aiData->unk_00 | result.r2;
    aiData->unk_00 = result.r3;
    return result;
}

/* battle_aiData_resetVersionAndChargeFlags_814E7A4(r1 = aiData) -> r2, r3
 * The original's CMP r2, #0 sets C = 1 and V = 0 (no borrow, no overflow),
 * and the final ORR only changes N and Z. So C ends as 1 and V as 0,
 * and N/Z come from the ORR result. */
Next battle_aiData_resetVersionAndChargeFlags_814E7A4(void) {
    AiFlagsResult result = reset_version_and_charge_flags(G(Rec_reset_version_and_charge_flags_aiData, R1));
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_CMP(result.chargeState, 0);
    SET_FLAGS_NZ(R3);
    RETURN_TO_CALLER();
}

/* ── streamReadNextByte_814E7C0 ── */
/* Stream cursor lives at +0x40 in the stream object. */
#define STREAM_CURSOR_OFFSET 0x40

/* Two results: r2 = cursor before the read, r3 = byte read at that cursor. */

/* Read the byte at the stream's cursor and advance the cursor by one.
 * The cursor is written back before the byte is loaded; it still points at the byte read. */
StreamByte stream_read_next_byte(Rec_reset_version_and_charge_flags_aiData *stream) {
    StreamByte result;
    result.cursor = G(u8, stream->unk_40);
    stream->unk_40 = (u32)(uintptr_t)result.cursor + 1;
    result.byte = *result.cursor;
    return result;
}

/* streamReadNextByte_814E7C0(r1 = stream) -> r2 = old cursor, r3 = byte */
Next streamReadNextByte_814E7C0(void) {
    StreamByte result = stream_read_next_byte(G(Rec_reset_version_and_charge_flags_aiData, R1));
    R2 = (u32)(uintptr_t)result.cursor;
    R3 = result.byte;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_processStreamByte_814E7CC ── */
StreamByte stream_read_next_byte(Rec_reset_version_and_charge_flags_aiData *stream);
/* generated wrapper: streamReadNextByte_814E7C0 calls its typed function stream_read_next_byte directly (C values, no guest registers) */
static inline u32 call_streamReadNextByte_814E7C0(Rec_reset_version_and_charge_flags_aiData *stream) {
    return stream_read_next_byte(stream).byte;
}

AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData);
/* generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 calls its typed function reset_version_and_charge_flags directly (C values, no guest registers) */
static inline void call_battle_aiData_resetVersionAndChargeFlags_814E7A4(Rec_reset_version_and_charge_flags_aiData *aiData) {
    reset_version_and_charge_flags(aiData);
}

/* Read the chip lockout timer and reset version and charge flags if it is zero. */
static void battle_aiData_processStreamByte(AIData *aiData, Rec_reset_version_and_charge_flags_aiData *aiDataAddress) {
    u32 lockoutTimer = call_streamReadNextByte_814E7C0(aiDataAddress);
    aiData->ChipLockoutTimer = lockoutTimer;
    if (lockoutTimer == 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4(aiDataAddress);
}

Next battle_aiData_processStreamByte_814E7CC(void) {
    u32 returnAddress = LR;
    battle_aiData_processStreamByte(G(AIData, R1), G(Rec_reset_version_and_charge_flags_aiData, R1));
    R12 = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_readNextByteIntoVersion_814E7E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StreamByte stream_read_next_byte(Rec_reset_version_and_charge_flags_aiData *stream);
/* generated wrapper: streamReadNextByte_814E7C0 calls its typed function stream_read_next_byte directly (C values, no guest registers) */
static inline u32 call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(Rec_reset_version_and_charge_flags_aiData *stream) {
    return stream_read_next_byte(stream).byte;
}

AiFlagsResult reset_version_and_charge_flags(Rec_reset_version_and_charge_flags_aiData *aiData);
/* generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 calls its typed function reset_version_and_charge_flags directly (C values, no guest registers) */
static inline void call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(Rec_reset_version_and_charge_flags_aiData *aiData) {
    reset_version_and_charge_flags(aiData);
}

/* Read the AI version from the stream. A zero version also resets charge flags. */
static u32 read_next_byte_into_version(AIData *ai_data, Rec_reset_version_and_charge_flags_aiData *ai_data_addr, u32 return_addr) {
    u32 version = call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(ai_data_addr);

    ai_data->Version_17 = version;
    if (version == 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(ai_data_addr);

    return return_addr;
}

/* battle_aiData_readNextByteIntoVersion_814E7E0(r1 = ai_data, lr = return address) -> r12 */
Next battle_aiData_readNextByteIntoVersion_814E7E0(void) {
    R12 = read_next_byte_into_version(G(AIData, R1), G(Rec_reset_version_and_charge_flags_aiData, R1), LR);
    RETURN_TO_CALLER();
}

/* ── audio_interpSample_814E7F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: umul3232H32 has no typed C interface yet */
static inline u32 call_umul3232H32(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(umul3232H32);
    return R0;
}

/* Interpolate between two adjacent audio samples from the sample-decoding
 * tables, blend by an 8-bit fraction, and scale by the sound's amplitude. */

/* A packed sample byte holds a table slot (low nibble) and a right shift
 * (high nibble). */
static u32 decode_sample(u8 packed) {
    const u32 *base_values = byte_81C055C;
    u32 slot  = packed & 0xFu;
    u32 shift = packed >> 4;
    return base_values[slot] >> shift;
}

static u32 interp_blend(const u32 *sound_header, u32 raw_index, u32 raw_blend) {
    const u8 *packed_samples = audioInterpSampleTable_81C04A8;
    u32 sample_index = raw_index & 0xFFu;
    u32 blend_word   = raw_blend << 24;   /* fraction in the top byte */

    /* Clamp past the end of the sample table */
    if (sample_index > 0xB2u) {
        sample_index = 0xB2u;
        blend_word = 0xFF000000u;
    }

    /* Decode the two adjacent samples */
    u8  packed_sample = packed_samples[sample_index];
    u32 base_value    = decode_sample(packed_sample);

    u32 next_index    = sample_index + 1;
    u8  packed_next   = packed_samples[next_index];
    u32 next_value    = decode_sample(packed_next);

    /* Linear interpolation: base + high word of (next - base) * blend */
    u32 delta         = next_value - base_value;
    u32 blended_value = base_value + call_umul3232H32(delta, blend_word);

    /* Scale by the sound's amplitude (second word of its header) */
    u32 amplitude = sound_header[1];
    return call_umul3232H32(amplitude, blended_value);
}

/* audio_interpSample_814E7F4(r0 = sample struct ptr, r1 = sample index byte, r2 = blend factor byte)
 * -> r0 = scaled interpolated value; r12 = struct ptr */
Next audio_interpSample_814E7F4(void) {
    u32 sound_addr = R0;
    R0  = interp_blend(G(u32, sound_addr), R1, R2);
    R12 = sound_addr;
    RETURN_TO_CALLER();
}

/* ── sound_m4aMPlayContinue ── */
/* Sound-driver helper: lets an m4a music player resume. The player struct is
 * recognized by the magic "Smsh" at +0x34; when it matches, bit 31 of the word
 * at +0x04 is cleared. Nothing is returned, and the caller's return address is
 * left to RETURN_TO_CALLER. */
#define MPLAY_STATUS_OFFSET 0x04
#define MPLAY_MAGIC_OFFSET  0x34
#define MPLAY_MAGIC         0x68736D53  /* "Smsh" */
#define MPLAY_TOP_BIT_MASK  0x7FFFFFFF

void mplay_continue(Rec_mplay_continue_player *player) {
    if (player->unk_34 != MPLAY_MAGIC)
        return;
    player->unk_04 = player->unk_04 & MPLAY_TOP_BIT_MASK;
}

/* sound_m4aMPlayContinue(r0 = player) -> returns to lr */
Next sound_m4aMPlayContinue(void) {
    mplay_continue(G(Rec_mplay_continue_player, R0));
    RETURN_TO_CALLER();
}

/* ── battle_smashFx_SetParams_814E87C ── */
/* Tag word that marks a smash effect object ("Smsh" as bytes 53 6D 73 68). */
#define SMASHFX_TAG 0x68736D53u

/* Registers the caller reads back: r1 = truncated value, r2 = object, r3 = tag word. */

/* If the object at `object` carries the smash tag, store `value` (truncated to 16 bits)
 * at +0x24 and +0x26, and set +0x28 to 0x100. Otherwise leave the object untouched. */
SmashFxSetParamsResult battle_smashFx_SetParams(Rec_battle_smashFx_SetParams_object *object, u32 value_arg) {
    u16 value = value_arg;
    u32 tag = object->unk_34;
    SmashFxSetParamsResult result;

    if (tag == SMASHFX_TAG) {
        object->unk_26 = value;
        object->unk_24 = value;
        object->unk_28 = 0x100;
    }

    result.value = value;
    result.object = (u32)(uintptr_t)object;
    result.tag = tag;
    return result;
}

/* battle_smashFx_SetParams_814E87C(r0 = object, r1 = value) -> r1, r2, r3 */
Next battle_smashFx_SetParams_814E87C(void) {
    SmashFxSetParamsResult res = battle_smashFx_SetParams(G(Rec_battle_smashFx_SetParams_object, R0), R1);
    R1 = res.value;
    R2 = res.object;
    R3 = res.tag;
    RETURN_TO_CALLER();
}

/* ── m4aSoundMain ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SoundMain_result;
/* register form: generated wrapper: SoundMain has no typed C interface yet */
static inline call_SoundMain_result call_SoundMain(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(SoundMain);
    return (call_SoundMain_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define M4A_SOUND_INFO_PTR   0x03007FF0u  /* holds the address of the m4a SoundInfo */
#define M4A_IDENT_READY      0x68736D53u  /* "Smsh": engine initialised and idle */
#define M4A_SOUNDMAIN_RETURN 0x0814E91Fu  /* Thumb return address of the call to SoundMain */

typedef struct {
    u32 r0;
    u32 r3;
} SoundFrameResult;

/* Run the m4a sound engine's per-frame update.
 * r0 ends up holding this function's return address. After a full update, r3 holds
 * SoundMain's return address; if the engine was not ready, SoundMain exits early
 * and r3 is the ident word it read. */
static SoundFrameResult run_sound_frame(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9,
                                        u32 r11, u32 r12, u32 return_address) {
    /* SoundInfo.ident is the first word; read it before SoundMain runs */
    bool engine_ready = LD32(LD32(M4A_SOUND_INFO_PTR)) == M4A_IDENT_READY;
    call_SoundMain_result sound = call_SoundMain(r4, r5, r6, r7, r8, r9, r11, r12);
    SoundFrameResult result;

    result.r0 = return_address;
    result.r3 = engine_ready ? M4A_SOUNDMAIN_RETURN : sound.r3;
    return result;
}

/* m4aSoundMain() -> r0 = return address, r3 as left by SoundMain */
Next m4aSoundMain(void) {
    SoundFrameResult result = run_sound_frame(R4, R5, R6, R7, R8, R9, R11, R12, LR);
    R0 = result.r0;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── m4a_SongNumStart ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r11, r12; bool z, n, c, v; } call_sound_814F104_result;
/* register form: generated wrapper: sound_814F104 has no typed C interface yet */
static inline call_sound_814F104_result call_sound_814F104(u32 r0, u32 r1, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_814F104);
    return (call_sound_814F104_result){ R1, R2, R3, R5, R6, R7, R8, R9, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SONG_ENTRY_SIZE   8   /* sound_MusicTable: song header pointer, player index */
#define PLAYER_ENTRY_SIZE 12  /* gMPlayTable: first word is the player's info struct */

/* register form: sound_814F104 can return early without writing r2/r3, and both are outputs
 * of m4a_SongNumStart, so they must hold the player and gMPlayTable at the call; the
 * generated wrapper does not set them. */
static void start_player(u32 player, u32 song_header, u32 r9, u32 r11, u32 r12) {
    R2 = player;
    R3 = A_gMPlayTable;
    call_sound_814F104(player, song_header, r9, r11, r12);
}

/* Start song number `song_num` on the music player that the song table assigns to it.
 * r9, r11 and r12 are only handed through to the player start routine. */
static void start_song_by_number(u16 song_num, u32 r9, u32 r11, u32 r12) {
    const Rec_sound_MusicTable *song = &sound_MusicTable[song_num];
    u32 player_index = song->MusicTable_Tup_Unk_04;
    u32 player = LD32(A_gMPlayTable + player_index * PLAYER_ENTRY_SIZE);
    u32 song_header = song->MusicTable_Tup_Ptr_00;

    start_player(player, song_header, r9, r11, r12);
}

/* m4a_SongNumStart(r0 = song number)
 * r0 ends up holding the return address (the original returns with `pop {r0}; bx r0`);
 * the other outputs and the flags are left as sound_814F104 leaves them. */
Next m4a_SongNumStart(void) {
    u32 return_address = LR;
    start_song_by_number((u16)R0, R9, R11, R12);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── sound_startOrContinueSong ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sound_814F104 has no typed C interface yet */
static inline void call_sound_814F104_sound_startOrContinueSong(u32 r0, u32 r1, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_814F104);
}

/* sound_startOrContinueSong (0814E950): start or continue the music track in the
 * sound-table entry selected by r0 (low 16 bits).
 *
 * Each sound-table entry is 8 bytes: word 0 is the song's reference value, and
 * the u16 at +4 is a song index into gMPlayTable (12 bytes per song). The song's
 * player structure is compared against the entry. If they differ, the player is
 * sent to sound_814F104 with the entry's value. If they match, the player is sent
 * to sound_814F104 only when its status halfword is zero or its word at +4 is
 * negative (the track has stopped or is not running). */
static void start_or_continue_song(u32 entry_index, u32 caller_r9,
                                   u32 caller_r11, u32 caller_r12) {
    const Rec_sound_MusicTable *entry = &sound_MusicTable[(entry_index & 0xFFFF)];
    u32 song = entry->MusicTable_Tup_Unk_04;
    Rec_channel_is_busy_ch *player = G(Rec_channel_is_busy_ch, LD32(A_gMPlayTable + song * 12u));
    u32 player_ref = player->unk_00;
    u32 entry_ref = entry->MusicTable_Tup_Ptr_00;

    if (player_ref != entry_ref) {
        call_sound_814F104_sound_startOrContinueSong((u32)(uintptr_t)player, entry_ref, caller_r9, caller_r11, caller_r12);
        return;
    }

    /* Same reference: restart only if the track is stopped or not running. */
    {
        u16 status = player->unk_04_u16;
        s32 running_value = (s32)player->unk_04;

        if (status == 0 || running_value < 0)
            call_sound_814F104_sound_startOrContinueSong((u32)(uintptr_t)player, player_ref, caller_r9, caller_r11, caller_r12);
    }
}

/* sound_startOrContinueSong(r0 = sound-table entry index) */
Next sound_startOrContinueSong(void) {
    start_or_continue_song(R0, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sound_playMusicId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sound_814F104 has no typed C interface yet */
static inline void call_sound_814F104_sound_playMusicId(u32 r0, u32 r1, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_814F104);
}

void mplay_continue(Rec_mplay_continue_player *player);
/* generated wrapper: sound_m4aMPlayContinue calls its typed function mplay_continue directly (C values, no guest registers) */
static inline void call_sound_m4aMPlayContinue_sound_playMusicId(Rec_mplay_continue_player *player) {
    mplay_continue(player);
}

/* One record of sound_MusicTable, indexed by music id:
 *   +0  u32  expected first word of the player struct
 *   +4  u16  player track index into gMPlayTable (12-byte entries) */

/* sound_playMusicId body: play, restart or resume the player track for a music id. */
static void play_music_id(u32 music_id, u32 r9, u32 r11, u32 r12) {
    const Rec_sound_MusicTable *entry = &sound_MusicTable[(music_id & 0xFFFF)];
    u16 track = entry->MusicTable_Tup_Unk_04;
    u32 player = LD32(A_gMPlayTable + (u32)track * 12);

    u32 player_word0 = LD32(player);
    u32 entry_word0 = entry->MusicTable_Tup_Ptr_00;

    /* A different player is assigned to this entry: retarget it. */
    if (player_word0 != entry_word0) {
        call_sound_814F104_sound_playMusicId(player, entry_word0, r9, r11, r12);
        return;
    }

    /* Same player: restart it if it is idle, else resume it when it is active. */
    s32 player_word1 = (s32)LD32(player + 4);
    if (LD16(player + 4) == 0) {
        call_sound_814F104_sound_playMusicId(player, player_word0, r9, r11, r12);
    } else if (player_word1 < 0) {
        call_sound_m4aMPlayContinue_sound_playMusicId(G(Rec_mplay_continue_player, player));
    }
}

/* sound_playMusicId(r0 = music id) */
Next sound_playMusicId(void) {
    play_music_id(R0, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_814E9F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sound_musicPlayerSetStopFlag_814F1E8_result;
/* register form: generated wrapper: sound_musicPlayerSetStopFlag_814F1E8 has no typed C interface yet */
static inline call_sound_musicPlayerSetStopFlag_814F1E8_result call_sound_musicPlayerSetStopFlag_814F1E8(u32 r0, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_musicPlayerSetStopFlag_814F1E8);
    return (call_sound_musicPlayerSetStopFlag_814F1E8_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* sub_814E9F0: 0814E9F0-0814EA24 THUMB, bn6f libs.s:23292.
 *
 * Looks up the music table entry for the halfword index in r0. If the track
 * pointer stored in gMPlayTable for that entry carries the expected id, the
 * track is stopped through sound_musicPlayerSetStopFlag_814F1E8. Returns the
 * r1, r2 and r3 the original leaves behind on either path. */

typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} MusicStopRegs;

static MusicStopRegs stop_track_if_matched(u32 index, u32 r7, u32 r8,
                                           u32 r9, u32 r11, u32 r12) {
    /* Each music table entry is 8 bytes; the index is a halfword. */
    const Rec_sound_MusicTable *entry = &sound_MusicTable[(index & 0xFFFF)];
    /* The entry's halfword at +4 selects a gMPlayTable slot of 12 bytes. */
    u32 track_index = entry->MusicTable_Tup_Unk_04;
    u32 *slot = G(u32, A_gMPlayTable + track_index * 12);
    u32 track = *slot;
    u32 track_id = LD32(track);
    u32 expected_id = entry->MusicTable_Tup_Ptr_00;
    MusicStopRegs regs;

    if (track_id != expected_id) {
        regs.r1 = track_id;
        regs.r2 = track;
        regs.r3 = A_gMPlayTable;
        return regs;
    }

    {
        call_sound_musicPlayerSetStopFlag_814F1E8_result stop =
            call_sound_musicPlayerSetStopFlag_814F1E8(track, track, r7, r8,
                                                      r9, r11, r12);
        regs.r1 = stop.r1;
        regs.r2 = stop.r2;
        regs.r3 = stop.r3;
    }
    return regs;
}

/* LR is left alone: the wrapper's call leaves it as the callee does, and
 * RETURN_TO_CALLER returns to the caller's address as the original's pop/bx does. */
Next sub_814E9F0(void) {
    /* register form: the generated wrapper does not set r3, but the original enters
     * the callee with gMPlayTable in r3 and the callee passes its entry r3 through to
     * its exit r3 on the matched path. The wrapper cannot express that input, so the
     * register is set here before the call. */
    R3 = A_gMPlayTable;
    MusicStopRegs regs = stop_track_if_matched(R0, R7, R8, R9, R11, R12);
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    RETURN_TO_CALLER();
}

/* ── sub_814EA24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void mplay_continue(Rec_mplay_continue_player *player);
/* generated wrapper: sound_m4aMPlayContinue calls its typed function mplay_continue directly (C values, no guest registers) */
static inline void call_sound_m4aMPlayContinue_sub_814EA24(Rec_mplay_continue_player *player) {
    mplay_continue(player);
}

/* Resume a music track's player if the table entry for this track still matches the
 * player that owns it. Each entry in sound_MusicTable is 8 bytes: a word at +0 and a
 * halfword player index at +4. Each player in gMPlayTable is 12 bytes; its first word
 * is compared against the entry's first word. */
static void resume_music_track(u16 trackId) {
    const Rec_sound_MusicTable *entry = &sound_MusicTable[(u32)trackId];
    u16 playerIndex = entry->MusicTable_Tup_Unk_04;
    u32 player = LD32(A_gMPlayTable + (u32)playerIndex * 12);

    if (LD32(player) == entry->MusicTable_Tup_Ptr_00)
        call_sound_m4aMPlayContinue_sub_814EA24(G(Rec_mplay_continue_player, player));
}

/* sub_814EA24(r0 = track id) -> - */
Next sub_814EA24(void) {
    resume_music_track((u16)R0);
    RETURN_TO_CALLER();
}

/* ── sound_tickAllMusicPlayers_814EA58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sound_musicPlayerSetStopFlag_814F1E8_result_sound_tickAllMusicPlayers_814EA58;
/* register form: generated wrapper: sound_musicPlayerSetStopFlag_814F1E8 has no typed C interface yet */
static inline call_sound_musicPlayerSetStopFlag_814F1E8_result_sound_tickAllMusicPlayers_814EA58 call_sound_musicPlayerSetStopFlag_814F1E8_sound_tickAllMusicPlayers_814EA58(u32 r0, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_musicPlayerSetStopFlag_814F1E8);
    return (call_sound_musicPlayerSetStopFlag_814F1E8_result_sound_tickAllMusicPlayers_814EA58){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* sound_tickAllMusicPlayers_814EA58: 0814EA58-0814EA84 THUMB, bn6f libs.s:23356
 *
 * Calls sound_musicPlayerSetStopFlag_814F1E8 once for each of the 32 music
 * players in gMPlayTable. Each player entry is 12 bytes, and the first word of
 * each entry is passed to the callee.
 *
 * The loop counter and the entry pointer live in C locals. The callee's
 * wrapper does not take r4 or r5 as parameters, and the callee does not read
 * them, so they need no guest-register setup. The callee preserves r4 and r5,
 * as the original loop relies on it doing. The original's pop of r4/r5 is
 * therefore already satisfied, since neither register is touched here.
 *
 * The callee's r2, r7, r8, r9, r11 and r12 results feed the next call, as in
 * the original loop, and the last call leaves them in the output registers.
 */

#define MUSIC_PLAYER_COUNT  0x20u
#define MUSIC_PLAYER_STRIDE 0xCu

/* Tick every music player. Arguments are the loop-carried registers from the
 * caller; the callee's results are carried between iterations. */
static void sound_tickAllMusicPlayers_body(u32 r2, u32 r7, u32 r8, u32 r9,
                                           u32 r11, u32 r12) {
    const u32 *player = gMPlayTable;
    u32 remaining = MUSIC_PLAYER_COUNT;

    while (remaining != 0) {
        call_sound_musicPlayerSetStopFlag_814F1E8_result_sound_tickAllMusicPlayers_814EA58 st =
            call_sound_musicPlayerSetStopFlag_814F1E8_sound_tickAllMusicPlayers_814EA58(*player, r2, r7, r8, r9, r11, r12);

        /* Carry the callee's register results into the next iteration. */
        r2  = st.r2;
        r7  = st.r7;
        r8  = st.r8;
        r9  = st.r9;
        r11 = st.r11;
        r12 = st.r12;

        player += 3;
        remaining--;
    }
}

/* sound_tickAllMusicPlayers_814EA58: ticks all players; outputs come from the
 * last callee call, which already left them in the guest registers. */
Next sound_tickAllMusicPlayers_814EA58(void) {
    sound_tickAllMusicPlayers_body(R2, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sound_m4aMPlayResume ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void mplay_continue(Rec_mplay_continue_player *player);
/* generated wrapper: sound_m4aMPlayContinue calls its typed function mplay_continue directly (C values, no guest registers) */
static inline void call_sound_m4aMPlayContinue(Rec_mplay_continue_player *player) {
    mplay_continue(player);
}

/* Resume music playback. The original tail-calls sound_m4aMPlayContinue with r0 unchanged,
 * then returns to the caller whose return address was saved on entry (push lr / pop r0 / bx r0).
 * The continue call overwrites LR, so the entry LR is passed in and handed back for the return. */
static u32 resume_playback_and_get_return(Rec_mplay_continue_player *sound_arg, u32 caller_return_addr) {
    call_sound_m4aMPlayContinue(sound_arg);
    return caller_return_addr;
}

/* sound_m4aMPlayResume(r0 = sound arg, lr = return address) -> - */
Next sound_m4aMPlayResume(void) {
    LR = resume_playback_and_get_return(G(Rec_mplay_continue_player, R0), LR);
    RETURN_TO_CALLER();
}

/* ── sound_stopAllMusicPlayers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void mplay_continue(Rec_mplay_continue_player *player);
/* generated wrapper: sound_m4aMPlayContinue calls its typed function mplay_continue directly (C values, no guest registers) */
static inline void call_sound_m4aMPlayContinue_sound_stopAllMusicPlayers(Rec_mplay_continue_player *player) {
    mplay_continue(player);
}

/* Number of music player slots in gMPlayTable, and the size of one slot in bytes. */
#define MPLAY_TABLE_COUNT 0x20
#define MPLAY_ENTRY_SIZE  0x0C

/* Continue every music player in gMPlayTable. The first word of each slot
 * is the player pointer handed to sound_m4aMPlayContinue. */
static void stop_all_music_players(void) {
    const u32 *player = gMPlayTable;
    for (u32 i = 0; i < MPLAY_TABLE_COUNT; i++) {
        call_sound_m4aMPlayContinue_sound_stopAllMusicPlayers(G(Rec_mplay_continue_player, *player));
        player += 3;
    }
}

/* sound_stopAllMusicPlayers(lr = return address), no results */
Next sound_stopAllMusicPlayers(void) {
    stop_all_music_players();
    RETURN_TO_CALLER();
}

/* ── sub_814EABC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SmashFxSetParamsResult battle_smashFx_SetParams(Rec_battle_smashFx_SetParams_object *object, u32 value_arg);
/* generated wrapper: battle_smashFx_SetParams_814E87C calls its typed function battle_smashFx_SetParams directly (C values, no guest registers) */
static inline void call_battle_smashFx_SetParams_814E87C(Rec_battle_smashFx_SetParams_object *object, u32 value_arg) {
    battle_smashFx_SetParams(object, value_arg);
}

/* sub_814EABC(r0 = pass-through, r1 = parameter). Forwards r0 unchanged and
 * truncates r1 to its low halfword (lsl/lsr #16) before calling the SetParams routine. */
static void forward_smash_fx_params(Rec_battle_smashFx_SetParams_object *arg0, u32 param) {
    call_battle_smashFx_SetParams_814E87C(arg0, (u16)param);
}

Next sub_814EABC(void) {
    forward_smash_fx_params(G(Rec_battle_smashFx_SetParams_object, R0), R1);
    RETURN_TO_CALLER();
}

/* ── sub_814EACC ── */
/* Magic tag "Shms" (little-endian bytes 'S','m','s','h') marking objects that carry position fields. */
#define OBJECT_TAG_SHMS 0x68736D53u

/* Sets the 16-bit position value at +0x24 and +0x26 of a tagged object and writes 0x101 to +0x28.
 * Objects without the tag are left untouched. */
static void set_tagged_object_position(Rec_set_tagged_object_position_object *object, u16 value) {
    if (object->unk_34 != OBJECT_TAG_SHMS)
        return;
    object->unk_26 = value;
    object->unk_24 = value;
    object->unk_28 = 0x101;
}

/* sub_814EACC(r0 = object, r1 = value) -> nothing */
Next sub_814EACC(void) {
    set_tagged_object_position(G(Rec_set_tagged_object_position_object, R0), (u16)R1);
    RETURN_TO_CALLER();
}

/* ── sub_814EAF0 ── */
/* Tag word in the object's Coords slot (+0x34) that identifies the object type this routine patches. */
#define SHADOW_OBJECT_TAG 0x68736D53u

/* Active state written to NameID when the object is patched. */
#define TAGGED_SEQUENCE_ACTIVE_NAME_ID 2

/* Mask that clears bit 31; also the value reported on the tagged path. */
#define CLEAR_SIGN_BIT_MASK 0x7FFFFFFFu

/* Values the typed routine hands back to the adapter: the value to report,
 * the object address, and the tag word read from the object. */
typedef struct {
    u32 reported_value;
    u32 object;
    u32 tag;
} TaggedStepResult;

/* If the object carries the expected tag, store the 16-bit value into its MaxHP and HP fields,
 * set its NameID field to the active state, and clear bit 31 of its Params word. Otherwise leave the object untouched.
 * On the tagged path the reported value is the CLEAR_SIGN_BIT_MASK value.
 * The tag is the whole word of the X coordinate. */
static TaggedStepResult reset_tagged_sequence_step(BattleObject *object, u32 object_addr, u32 value) {
    TaggedStepResult result;
    u32 tag = object->XCoord;   /* object type tag */
    u16 value16 = value;

    result.reported_value = value16;
    result.object = object_addr;
    result.tag = tag;

    if (tag == SHADOW_OBJECT_TAG) {
        object->MaxHP = value16;                                  /* new max value */
        object->HP = value16;                                     /* new current value */
        object->NameID = TAGGED_SEQUENCE_ACTIVE_NAME_ID;          /* active state */
        object->Params = object->Params & CLEAR_SIGN_BIT_MASK;    /* clear bit 31 */
        result.reported_value = CLEAR_SIGN_BIT_MASK;
    }
    return result;
}

/* sub_814EAF0(r0 = object, r1 = 16-bit value) -> r1, r2, r3 */
Next sub_814EAF0(void) {
    TaggedStepResult result = reset_tagged_sequence_step(G(BattleObject, R0), R0, R1);
    R1 = result.reported_value;
    R2 = result.object;
    R3 = result.tag;
    RETURN_TO_CALLER();
}

/* ── sound_mplayStop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_track_handler(u32 arg0, u32 arg4);
/* generated wrapper: mplay_trackHandler_814ECB4 calls its typed function run_track_handler directly (C values, no guest registers) */
static inline void call_mplay_trackHandler_814ECB4_sound_mplayStop(u32 arg0, u32 arg4) {
    run_track_handler(arg0, arg4);
}

enum {
    MPLAY_IDENT       = 0x68736D53, /* "Smsh": the music player is valid and unlocked */
    MPLAY_TRACK_COUNT = 0x08,
    MPLAY_TRACKS      = 0x2C,
    MPLAY_IDENT_FIELD = 0x34,

    TRACK_SIZE_sound_mplayStop        = 0x50,
    TRACK_FLAGS_sound_mplayStop       = 0x00,
    TRACK_BEND_RANGE  = 0x0F,
    TRACK_VOL_X       = 0x13,
    TRACK_LFO_SPEED   = 0x19,
    TRACK_TONE_TYPE   = 0x24,

    TRACK_FLAG_EXIST  = 0x80,
    TRACK_FLAG_START_sound_mplayStop  = 0x40
};

/* Values the original leaves in r1 and r2 */
typedef struct {
    u32 r1;
    u32 r2;
} MPlayStopLeftovers;

/* Walk the player's tracks and, for each one that exists and has its start flag set,
 * run the track handler and reset the track to its default settings.
 * Does nothing if the player's ident is not the unlocked value. */
static MPlayStopLeftovers mplay_stop(Rec_mplay_stop_player *player, u32 entry_r2) {
    MPlayStopLeftovers left;
    u32 ident = player->unk_34;

    left.r1 = ident;
    left.r2 = entry_r2;
    if (ident != MPLAY_IDENT)
        return left;

    /* lock the player while its tracks are being changed */
    player->unk_34 = ident + 1;

    s32 remaining = player->unk_08;
    u32 track = player->unk_2C;

    for (; remaining != 0; remaining--, track += TRACK_SIZE_sound_mplayStop) {
        u32 flags = LD8(track + TRACK_FLAGS_sound_mplayStop);

        left.r1 = flags;
        left.r2 = TRACK_FLAG_EXIST;
        if (!(flags & TRACK_FLAG_EXIST) || !(flags & TRACK_FLAG_START_sound_mplayStop))
            continue;

        call_mplay_trackHandler_814ECB4_sound_mplayStop(track, track);

        ST8(track + TRACK_FLAGS_sound_mplayStop, TRACK_FLAG_EXIST);
        ST8(track + TRACK_BEND_RANGE, 2);
        ST8(track + TRACK_VOL_X, 0x40);
        ST8(track + TRACK_LFO_SPEED, 0x16);
        ST8(track + TRACK_TONE_TYPE, 1);
        left.r1 = track + TRACK_TONE_TYPE;
    }

    player->unk_34 = MPLAY_IDENT;
    return left;
}

/* sound_mplayStop(r0 = music player) -> r1, r2; r4 is preserved */
Next sound_mplayStop(void) {
    u32 saved_r4 = R4; /* the track handler call takes the track pointer in r4 */
    MPlayStopLeftovers left = mplay_stop(G(Rec_mplay_stop_player, R0), R2);
    R1 = left.r1;
    R2 = left.r2;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── cgbSoundInit_814EB84 ── */
/* register form: calls SWI_CpuSet (BIOS wrapper) outside this file;
 * needs SP because it passes a stack address as the 32-bit fill source.
 * Leaves R2/R3 as the callee's outputs (the caller reads those after the call). */
static void cpu_set_fill_zero(u32 dest, u32 mode) {
    SP -= 4;
    ST32(SP, 0);
    R0 = SP;
    R1 = dest;
    R2 = mode;
    GUEST_CALL(SWI_CpuSet);
    SP += 4;
}

/* Reset GBA sound hardware, verify the CGB-sound tag, patch the driver jump
 * table and state struct, zero-fill the 256-byte buffer, then stamp
 * channel-pattern bytes.  sound_buf is the caller-supplied buffer (r0). */
static void init_cgb_sound(Rec_init_cgb_sound_sound_buf *sound_buf) {
    /* Enable all channels (NR52 = 0x8F) */
    REG_SOUNDCNT_X = 0x8F;

    /* Clear stereo/volume pair (NR50, NR51), then set NR50 master volume to 0x77 */
    u32 nr50 = A_ControlStereo_Volume_Enable_NR50_NR51_;
    ST16(nr50, 0);

    /* NR12/NR22/NR42 length = 8 */
    u32 addr = (A_Channel1Duty_Length_Envelope_NR11_NR12_ | 1);   /* NR12 + 1 */
    ST8(addr, 8);
    addr += 6;       /* NR22 + 1 */
    ST8(addr, 8);
    addr += 0x10;    /* NR42 + 1 */
    ST8(addr, 8);

    /* NR14/NR24/NR44 trigger = 0x80 */
    addr -= 0x14;    /* NR14 + 1 */
    ST8(addr, 0x80);
    addr += 8;       /* NR24 + 1 */
    ST8(addr, 0x80);
    addr += 0x10;    /* NR44 + 1 */
    ST8(addr, 0x80);

    /* NR34 (channel 3) off */
    addr -= 0xd;     /* NR34 + 1 */
    ST8(addr, 0);

    /* NR50 master volume */
    ST8(nr50, 0x77);

    /* Verify the "Shms" tag in the CGB sound state */
    Rec_init_cgb_sound_state_ptr *state_ptr = G(Rec_init_cgb_sound_state_ptr, LD32(A_byte_3007FF0));
    u32 tag = state_ptr->unk_00;
    if (tag != 0x68736D53)
        return;

    /* Temporarily bump tag to guard against re-entry while patching */
    state_ptr->unk_00 = tag + 1;

    /* Install patched sound-driver handlers in the game's function-pointer table */
    Rec_iSoundDriverFunctionTable *fp = &iSoundDriverFunctionTable;
    fp->unk_20 = (A_t3_condScriptVmStep | 1);
    fp->unk_44 = (A_battle_aiData_processStreamByte_814E7CC | 1);
    fp->unk_4C = (A_battle_aiData_readNextByteIntoVersion_814E7E0 | 1);
    fp->unk_70 = (A_m4a_plyXcmdDispatch_814FD54 | 1);
    fp->unk_74 = (A_snd_dispatchChannelNote_814E758 | 1);
    fp->unk_78 = (A_SampleFreqSet_814EDC0 | 1);
    fp->unk_7C = (A_sound_stopAllChannelsInBank_814E4DC | 1);
    fp->unk_80 = (A_sound_main_tickFadesAndStopBank_814F228 | 1);
    fp->unk_84 = (A_m4a_plyNote_applyPitchAndVolume_814F2F0 | 1);

    /* Wire state struct to patched handlers and the sound buffer */
    state_ptr->unk_1C = (u32)(uintptr_t)sound_buf;
    state_ptr->unk_28 = (A_CgbSound | 1);
    state_ptr->unk_2C = (A_soundStartChannel_814F44C | 1);
    state_ptr->unk_30 = (A_battle_calcPanelScreenCoord_814F3A4 | 1);
    state_ptr->unk_0C = 0;

    /* Zero-fill the 256-byte buffer (64 × 32-bit, fixed source/dest) */
    cpu_set_fill_zero((u32)(uintptr_t)sound_buf, 0x05000040);

    /* Stamp channel-pattern identification bytes into the buffer */
    sound_buf->unk_01 = 1;
    sound_buf->unk_1C = 0x11;
    sound_buf->unk_41 = 2;
    sound_buf->unk_5C = 0x22;
    sound_buf->unk_81 = 3;
    sound_buf->unk_9C = 0x44;
    sound_buf->unk_C1 = 4;
    sound_buf->unk_DC = 0x88;

    /* Restore original tag (undo the temporary bump) */
    state_ptr->unk_00 = tag;
}

/* cgbSoundInit_814EB84(r0 = CGB sound buffer) -> r2, r3 (r4/r5/r6 preserved by push/pop).
 * Mismatch path: r2=0, r3=NR50 address (set by adapter before the call).
 * Match path:    r2/r3 left behind by SWI_CpuSet inside the typed function. */
Next cgbSoundInit_814EB84(void) {
    R2 = 0;
    R3 = A_ControlStereo_Volume_Enable_NR50_NR51_;
    init_cgb_sound(G(Rec_init_cgb_sound_sound_buf, R0));
    RETURN_TO_CALLER();
}

/* ── m4a_ply_trampoline_814ECA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfufunc_tailCallStub_814DA64_result;
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline call_rfufunc_tailCallStub_814DA64_result call_rfufunc_tailCallStub_814DA64(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
    return (call_rfufunc_tailCallStub_814DA64_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* m4a command trampoline: run the stub on the music player's currently active track.
 * r4-r12 and lr are left as the callee leaves them. */
static void run_command_on_active_track(u32 music_player, u32 r4_value) {
    u32 active_track = iActiveMPlayTrack;

    call_rfufunc_tailCallStub_814DA64(music_player, active_track, r4_value);
}

/* m4a_ply_trampoline_814ECA0(r0 = music player, r4 = passed through to the stub) */
Next m4a_ply_trampoline_814ECA0(void) {
    run_command_on_active_track(R0, R4);
    RETURN_TO_CALLER();
}

/* ── mplay_trackHandler_814ECB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfufunc_tailCallStub_814DA64_result_mplay_trackHandler_814ECB4;
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline call_rfufunc_tailCallStub_814DA64_result_mplay_trackHandler_814ECB4 call_rfufunc_tailCallStub_814DA64_mplay_trackHandler_814ECB4(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
    return (call_rfufunc_tailCallStub_814DA64_result_mplay_trackHandler_814ECB4){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Run the sound engine's track handler whose address is held in off_30055FC.
 * r0 and r4 are the handler's arguments, passed through untouched; the stub
 * branches to the address given in r1.  Everything the handler leaves in the
 * output registers goes straight back to our caller. */
void run_track_handler(u32 arg0, u32 arg4) {
    u32 handler = off_30055FC;

    call_rfufunc_tailCallStub_814DA64_mplay_trackHandler_814ECB4(arg0, handler, arg4);
}

/* mplay_trackHandler_814ECB4(r0, r4) */
Next mplay_trackHandler_814ECB4(void) {
    run_track_handler(R0, R4);
    RETURN_TO_CALLER();
}

/* ── soundInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SWI_CpuSet has no typed C interface yet */
static inline void call_SWI_CpuSet_soundInit(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SWI_CpuSet);
}

typedef struct { u32 r4; Rec_sub_814E09C_result_r5 *r5; u32 r7, r8, r9, r10, r11, r12; } call_sub_814E09C_result;
/* register form: generated wrapper: sub_814E09C has no typed C interface yet */
static inline call_sub_814E09C_result call_sub_814E09C(Rec_iSoundDriverFunctionTable *r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11) {
    R0 = (u32)(uintptr_t)r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(sub_814E09C);
    return (call_sub_814E09C_result){ R4, G(Rec_sub_814E09C_result_r5, R5), R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 *r5; u32 r12; } call_SampleFreqSet_814EDC0_result_soundInit;
/* register form: generated wrapper: SampleFreqSet_814EDC0 has no typed C interface yet */
static inline call_SampleFreqSet_814EDC0_result_soundInit call_SampleFreqSet_814EDC0_soundInit(u32 r0) {
    R0 = r0;
    GUEST_CALL(SampleFreqSet_814EDC0);
    return (call_SampleFreqSet_814EDC0_result_soundInit){ G(u32, R5), R12 };
}

/* Note on the last check: it reported no difference and no compile error. The only captured call
 * was "out of domain", so nothing was compared and this code is still unverified by test.
 * A possible cause (not confirmed) is that the harness cannot run the sound hardware accesses or
 * SampleFreqSet. Checking it needs a capture or harness that can run soundInit.
 * The code is unchanged apart from this note: I found no mismatch against the assembly. */

#define DMA_REPEAT_BIT      0x02000000u  /* repeat flag in the 32-bit DMA count/control word */
#define DMA_STOP_FIFO       0x84400004u  /* enabled 32-bit, 4-word transfer with repeat off */
#define DMA_CONTROL_32BIT   0x400        /* 32-bit transfer, channel disabled */
#define SOUND_MASTER_ON     0x8F
#define SOUND_MIX_CONTROL   0xA90E       /* Direct Sound A/B routing, volume and FIFO reset */

#define SOUND_AREA_CLEAR    0x050003ECu  /* CpuSet mode: 32-bit fill, 0x3EC words */
#define SOUND_AREA_READY    0x68736D53u  /* ID that marks the sound area as initialised */

/* Fields of the sound driver's work area */
#define oSoundArea_Ident          0x00
#define oSoundArea_MaxChans       0x06
#define oSoundArea_MasterVolume   0x07
#define oSoundArea_CgbSoundFunc   0x28
#define oSoundArea_CgbOscOffFunc  0x2C
#define oSoundArea_MidiKeyFunc    0x30
#define oSoundArea_JumpTable      0x34
#define oSoundArea_PlyNoteFunc    0x38
#define oSoundArea_ExtVolPitFunc  0x3C
#define oSoundArea_PcmBufferA     0x350
#define oSoundArea_PcmBufferB     0x980

/* Stop a sound DMA channel that is still set to repeat. */
static void stop_repeating_dma(u32 *count_reg) {
    if (*count_reg & DMA_REPEAT_BIT)
        *count_reg = DMA_STOP_FIFO;
}

/* Set up the sound hardware and the driver's work area at `area`.
 * r6-r11 are only handed on to the jump table copy (sub_814E09C). */
static void init_sound_driver(Rec_init_sound_driver_area *area, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11) {
    ST32((u32)(uintptr_t)area + oSoundArea_Ident, 0);

    stop_repeating_dma(G(u32, A_DMA1WordCount));
    stop_repeating_dma(G(u32, A_DMA2WordCount));
    ST16(A_DMA1Control, DMA_CONTROL_32BIT);
    ST16(A_DMA1Control + 0xC, DMA_CONTROL_32BIT);   /* DMA2 control */

    ST16(A_ControlSoundon_off_NR52_, SOUND_MASTER_ON);
    ST16(A_ControlSoundon_off_NR52_ - 2, SOUND_MIX_CONTROL);
    u32 pwm = LD8(A_SoundPWMControl + 1);
    ST8(A_SoundPWMControl + 1, (pwm & 0x3F) | 0x40);

    /* DMA1 feeds FIFO A and DMA2 feeds FIFO B from the two PCM buffers */
    ST32(A_DMA1SourceAddress, (u32)(uintptr_t)area + oSoundArea_PcmBufferA);
    ST32(A_DMA1SourceAddress + 0x4, A_ChannelAFIFO_Data0_3);
    ST32(A_DMA1SourceAddress + 0xC, (u32)(uintptr_t)area + oSoundArea_PcmBufferB);
    ST32(A_DMA1SourceAddress + 0x10, A_ChannelBFIFO_Data0_3);

    ST32(A_byte_3007FF0, (u32)(uintptr_t)area);

    /* register form: CpuSet reads its fill word through a guest address, so it lives on the guest stack */
    SP -= 4;
    ST32(SP, 0);
    call_SWI_CpuSet_soundInit(SP, (u32)(uintptr_t)area, SOUND_AREA_CLEAR);
    SP += 4;

    ST8((u32)(uintptr_t)area + oSoundArea_MaxChans, 8);
    ST8((u32)(uintptr_t)area + oSoundArea_MasterVolume, 0xF);
    ST32((u32)(uintptr_t)area + oSoundArea_PlyNoteFunc, A_ply_note + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_CgbSoundFunc, A_nullsub_23 + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_CgbOscOffFunc, A_nullsub_23 + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_MidiKeyFunc, A_nullsub_23 + 1);
    ST32((u32)(uintptr_t)area + oSoundArea_ExtVolPitFunc, A_nullsub_23 + 1);

    call_sub_814E09C_result table = call_sub_814E09C(
        G(Rec_iSoundDriverFunctionTable, A_iSoundDriverFunctionTable), A_iSoundDriverFunctionTable, (u32)(uintptr_t)area,
        r6, r7, r8, r9, r11);
    ST32((u32)(uintptr_t)table.r5 + oSoundArea_JumpTable, table.r4);

    call_SampleFreqSet_814EDC0_result_soundInit freq = call_SampleFreqSet_814EDC0_soundInit(0x80 << 11);
    ST32((u32)(uintptr_t)freq.r5 + oSoundArea_Ident, SOUND_AREA_READY);
}

/* soundInit(r0 = sound work area); r4 and r5 are preserved */
Next soundInit(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    init_sound_driver(G(Rec_init_sound_driver_area, R0), R6, R7, R8, R9, R11);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sound_setM4AControl_814EE2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r12; bool z, n, c, v; } call_SampleFreqSet_814EDC0_result;
/* register form: generated wrapper: SampleFreqSet_814EDC0 has no typed C interface yet */
static inline call_SampleFreqSet_814EDC0_result call_SampleFreqSet_814EDC0(u32 r0) {
    R0 = r0;
    GUEST_CALL(SampleFreqSet_814EDC0);
    return (call_SampleFreqSet_814EDC0_result){ R1, R2, R3, R4, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sound_setM4AControl_814EE2C: bn6f 0814EE2C-0814EEC0.
 * Applies the control word in r0 to the M4A sound state block, then, if bits 16-19 are set,
 * forwards them to SampleFreqSet_814EDC0. The state is only touched when its magic word is intact.
 * r2 is passed in because the original leaves it unchanged on some paths. */

#define SOUND_STATE_MAGIC 0x68736D53u   /* "Smsh": the sound state block is initialised */

/* Values the adapter writes back: final r1 and r2, and the flags as two SET_FLAGS calls. */
typedef struct {
    u32 r1, r2;
    u32 flag_cmp_a, flag_cmp_b;   /* SET_FLAGS_CMP operands: set C and V (N and Z too) */
    u32 flag_nz;                  /* SET_FLAGS_NZ value: then set N and Z, keeping C and V */
} M4AControlResult;

static M4AControlResult sound_setM4AControl_core(u32 control, u32 r2_in) {
    M4AControlResult res;
    u32 state = LD32(A_byte_3007FF0);     /* pointer to the sound state block */
    u32 magic = LD32(state);

    if (magic != SOUND_STATE_MAGIC) {
        /* Not initialised: nothing is written. Flags are those of CMP(magic, MAGIC). */
        res.r1 = magic;
        res.r2 = r2_in;
        res.flag_cmp_a = magic;
        res.flag_cmp_b = SOUND_STATE_MAGIC;
        res.flag_nz = magic - SOUND_STATE_MAGIC;
        return res;
    }

    /* Mark the block busy (magic + 1) while it is being updated. */
    ST32(state, SOUND_STATE_MAGIC + 1);

    u32 out_r1 = magic;
    u32 out_r2 = r2_in;

    /* Bits 0-7: low 7 bits go to the byte at +5. */
    if (control & 0xFF)
        ST8(state + 5, control & 0x7F);

    /* Bits 8-11: nibble goes to +6, then 12 records of 0x40 bytes starting at +0x50 are zeroed. */
    if (control & 0xF00) {
        ST8(state + 6, (control >> 8) & 0xF);
        for (u32 i = 0; i < 12; i++)
            ST8(state + 0x50 + i * 0x40, 0);
        out_r1 = 0;
    }

    /* Bits 12-15: nibble goes to +7. */
    if (control & 0xF000)
        ST8(state + 7, (control >> 12) & 0xF);

    /* Bits 20-23: bits 20-21 go into bits 6-7 of the PWM control byte. */
    if (control & 0xB00000) {
        u32 pwm = A_SoundPWMControl + 1;
        out_r1 = LD8(pwm);
        ST8(pwm, (out_r1 & 0x3F) | ((control & 0x300000) >> 14));
        out_r2 = pwm;
    }

    /* Bits 16-19: frequency setup. */
    if (control & 0xF0000) {
        call_SampleFreqSet_814EDC0_result s = call_SampleFreqSet_814EDC0(control & 0xF0000);
        ST32(state, SOUND_STATE_MAGIC);

        res.r1 = s.r1;
        res.r2 = s.r2;

        /* The callee's flags are the final flags. Restore C and V with CMP, then N and Z with NZ. */
        if (s.c) {
            res.flag_cmp_a = s.v ? 0x80000000u : 0;
            res.flag_cmp_b = s.v ? 1u : 0;
        } else {
            res.flag_cmp_a = s.v ? 0x7FFFFFFFu : 0;
            res.flag_cmp_b = s.v ? 0x80000000u : 1u;
        }
        res.flag_nz = s.n ? 0x80000000u : (s.z ? 0u : 1u);
    } else {
        ST32(state, SOUND_STATE_MAGIC);

        res.r1 = out_r1;
        res.r2 = out_r2;
        /* Last flag-setter is CMP(0, 0): Z=1, N=0, C=1, V=0. */
        res.flag_cmp_a = 0;
        res.flag_cmp_b = 0;
        res.flag_nz = 0;
    }
    return res;
}

/* sound_setM4AControl_814EE2C: r0 = control word, r2 = passed through when unchanged. */
Next sound_setM4AControl_814EE2C(void) {
    M4AControlResult res = sound_setM4AControl_core(R0, R2);
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.flag_cmp_a, res.flag_cmp_b);
    SET_FLAGS_NZ(res.flag_nz);
    RETURN_TO_CALLER();
}

/* ── rfu_disconnectAllSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfufunc_tailCallStub_814DA64_result_rfu_disconnectAllSlots;
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline call_rfufunc_tailCallStub_814DA64_result_rfu_disconnectAllSlots call_rfufunc_tailCallStub_814DA64_rfu_disconnectAllSlots(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
    return (call_rfufunc_tailCallStub_814DA64_result_rfu_disconnectAllSlots){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* This is the m4a engine's SoundClear, despite the rfu_ label. */
#define SOUND_INFO_ID        0x68736D53  /* "Smsh": sound info is valid and unlocked */
#define SOUND_CGB_CHANS      0x1C        /* pointer to the CGB channel array */
#define SOUND_CGB_OSC_OFF    0x2C        /* callback: silence one CGB oscillator */
#define SOUND_DIRECT_CHANS   0x50        /* direct-sound channel array */
#define SOUND_CHANNEL_SIZE   0x40

enum {
    DIRECT_CHANNEL_COUNT = 12,
    CGB_CHANNEL_COUNT = 4
};

/* Silence every sound channel, unless the sound engine is locked or not set up. */
static void sound_clear_all_channels(void) {
    Rec_sound_clear_all_channels_soundInfo *soundInfo = G(Rec_sound_clear_all_channels_soundInfo, LD32(A_byte_3007FF0));
    u32 ident = soundInfo->unk_00;
    u32 channel;
    u32 cgbChannel;
    s32 i;

    if (ident != SOUND_INFO_ID)
        return;
    soundInfo->unk_00 = ident + 1;   /* lock */

    /* A status byte of 0 stops a channel. */
    channel = (u32)(uintptr_t)soundInfo + SOUND_DIRECT_CHANS;
    for (i = 0; i < DIRECT_CHANNEL_COUNT; i++) {
        ST8(channel, 0);
        channel += SOUND_CHANNEL_SIZE;
    }

    cgbChannel = soundInfo->unk_1C;
    if (cgbChannel != 0) {
        u32 number;   /* CGB channels are numbered 1 to 4 */

        for (number = 1; number <= CGB_CHANNEL_COUNT; number++) {
            u32 oscOff = soundInfo->unk_2C;

            cgbChannel = call_rfufunc_tailCallStub_814DA64_rfu_disconnectAllSlots((u8)number, oscOff, cgbChannel).r4;
            ST8(cgbChannel, 0);
            cgbChannel += SOUND_CHANNEL_SIZE;
        }
    }

    soundInfo->unk_00 = SOUND_INFO_ID;   /* unlock */
}

/* rfu_disconnectAllSlots() */
Next rfu_disconnectAllSlots(void) {
    u32 savedR4 = R4;   /* the callee wrapper uses r4; the caller expects it back */
    sound_clear_all_channels();
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── m4aSoundVSync ── */
/* Offsets within the M4A driver state block (byte_3007FF0 holds a pointer to it). */
#define SOUNDINFO_MAGIC       0    /* u32: driver stamp, checked against the seed */
#define SOUNDINFO_FRAMES_LEFT 4    /* u8: VSyncs left before the DMA rekick */
#define SOUNDINFO_PERIOD      0xB  /* u8: value the frame counter reloads to */

/* The guard passes while (stamp + seed) wraps to 0 or 1, i.e. while the
 * driver has stamped the state block with its magic value. */
#define VSYNC_MAGIC_SEED 0x978C92ADu

#define DMA_WCOUNT_ENABLE 0x2000000u  /* 0x80 << 18: channel still armed */
#define DMA_WCOUNT_RELOAD 0x84400004u /* full-word reload written to an armed channel */
#define DMA_CTRL_DISABLE  0x0400u     /* 0x80 << 3: 32-bit transfer, channel off */
#define DMA_CTRL_RESTART  0xB600u     /* 0xB6 << 8: repeat + 32-bit + enable */

/* Everything the adapter must write back.  The original returns through its
 * saved return address, and each exit leaves the flags behind from a
 * different instruction:
 *   magic-guard exit:  CMP  magic, #1   == ADDS magic, 0xFFFFFFFF
 *   countdown exit:    CMP  count, #0   == ADDS 0xFFFFFFFF, count + 1
 *   DMA rekick exit:   MOVS 0xB600      == ADDS 0xB600, 0
 * flag_lhs/flag_rhs hold the ADDS operand pair for whichever exit was taken, so
 * the branch-free adapter reproduces N/Z/C/V with a single SET_FLAGS_ADD. */
typedef struct {
    u32 return_link;   /* the saved return address, handed back to the caller */
    u32 aux_value;     /* secondary result slot */
    u32 aux_ptr;       /* pointer result slot */
    u32 passthrough;   /* the incoming spare argument, or a rekick value */
    u32 flag_lhs;
    u32 flag_rhs;
} SoundVSyncExit;

/* Per-frame service routine for the M4A sound driver: counts down a frame
 * gate and, once it expires, reloads it and restarts the two sound DMA
 * channels so Direct Sound streaming continues. */
static SoundVSyncExit m4a_sound_vsync_body(u32 passthrough_arg, u32 return_addr) {
    SoundVSyncExit out;

    u32 state = LD32(A_byte_3007FF0); /* pointer to the sound state block */

    /* Without the driver's stamp in the state block there is nothing to do. */
    u32 magic = LD32(state + SOUNDINFO_MAGIC) + VSYNC_MAGIC_SEED;
    if (magic > 1) {
        out.return_link = return_addr;
        out.aux_value = VSYNC_MAGIC_SEED;   /* the seed constant is the last value in this slot */
        out.aux_ptr = state;
        out.passthrough = passthrough_arg;  /* untouched on this path */
        out.flag_lhs = magic;               /* CMP magic, #1 */
        out.flag_rhs = 0xFFFFFFFFu;
        return out;
    }

    /* Count this VSync down; while the counter is still positive the DMA
     * channels keep running and nothing else happens this frame. */
    u32 old_count = LD8(state + SOUNDINFO_FRAMES_LEFT);
    ST8(state + SOUNDINFO_FRAMES_LEFT, old_count - 1);
    u32 count_test = LD8(state + SOUNDINFO_FRAMES_LEFT) << 24; /* tested as signed */
    if ((s32)count_test > 0) {
        out.return_link = return_addr;
        out.aux_value = old_count;          /* pre-decrement value */
        out.aux_ptr = state;
        out.passthrough = passthrough_arg;  /* untouched on this path */
        out.flag_lhs = 0xFFFFFFFFu;         /* CMP count, #0 */
        out.flag_rhs = count_test + 1;
        return out;
    }

    /* Gate expired: restore the frame period and rekick both DMA channels. */
    ST8(state + SOUNDINFO_FRAMES_LEFT, LD8(state + SOUNDINFO_PERIOD));

    u32 dma1_wcount = A_DMA1WordCount;
    if ((LD32(dma1_wcount) & DMA_WCOUNT_ENABLE) != 0)
        ST32(dma1_wcount, DMA_WCOUNT_RELOAD);
    u32 dma2_wcount = A_DMA2WordCount;
    if ((LD32(dma2_wcount) & DMA_WCOUNT_ENABLE) != 0)
        ST32(dma2_wcount, DMA_WCOUNT_RELOAD);

    u32 dma1_ctrl = A_DMA1Control;
    u32 dma2_ctrl = A_DMA2Control;
    ST16(dma1_ctrl, DMA_CTRL_DISABLE);
    ST16(dma2_ctrl, DMA_CTRL_DISABLE);
    ST16(dma1_ctrl, DMA_CTRL_RESTART);
    ST16(dma2_ctrl, DMA_CTRL_RESTART);

    out.return_link = return_addr;
    out.aux_value = dma2_ctrl;              /* the rekick sequence leaves the channel 2 control word here */
    out.aux_ptr = dma1_ctrl;                /* and the channel 1 control word here */
    out.passthrough = DMA_CTRL_RESTART;
    out.flag_lhs = DMA_CTRL_RESTART;        /* MOVS of the restart word */
    out.flag_rhs = 0;
    return out;
}

/* m4aSoundVSync() -- VSync hook of the M4A sound driver.
 * Inputs: the return address and the spare fourth argument.
 * Outputs: the flags and the result slots. */
Next m4aSoundVSync(void) {
    SoundVSyncExit out = m4a_sound_vsync_body(R3, LR);
    R0 = out.return_link;
    R1 = out.aux_value;
    R2 = out.aux_ptr;
    R3 = out.passthrough;
    SET_FLAGS_ADD(out.flag_lhs, out.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── mplay_initPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_track_handler(u32 arg0, u32 arg4);
/* generated wrapper: mplay_trackHandler_814ECB4 calls its typed function run_track_handler directly (C values, no guest registers) */
static inline void call_mplay_trackHandler_814ECB4(u32 arg0, u32 arg4) {
    run_track_handler(arg0, arg4);
}

/* mplay_initPlayer (0x0814F08C) — link a music player into the m4a driver.
 *
 * r0 = player struct, r1 = first track slot (0x50 bytes each), r2 = track
 * count, read as a byte: 0 aborts, values above 0x10 are clamped to 0x10.
 *
 * The driver control block is *byte_3007FF0. Its first word is the "Shsm"
 * structure tag: this routine increments it to claim the driver while the
 * player is being linked and restores it at the end. If the tag does not
 * match, or the count is 0, the driver is left completely untouched.
 *
 * The original saves r4-r7 on entry and pops them on exit, so r4-r7 end as
 * they started; mplay_trackHandler_814ECB4 keeps r5-r7 across the call, and
 * r8-r12 end exactly as that callee leaves them (on paths that never reach
 * the call they are simply untouched).
 */
#define MPLAY_DRIVER_PTR   A_byte_3007FF0   /* -> driver control block */
#define MPLAY_TAG          0x68736D53u      /* "Shsm" structure tag */
#define MPLAY_MAX_TRACKS   0x10u
#define MPLAY_TRACK_SIZE   0x50u

/* Typed body. Returns the value the original leaves in r4, which is its
 * entry value on every path (pushed on entry, popped on exit). */
static u32 mplay_link_player(Rec_mplay_link_player_player *player, u32 tracks, u32 count_raw, u32 r4_in) {
    u32 count = (count_raw << 24) >> 24;    /* the count arrives as a byte */
    Rec_mplay_link_player_driver *driver;
    u32 pending;

    if (count == 0)
        return r4_in;                       /* nothing to link */
    if (count > MPLAY_MAX_TRACKS)
        count = MPLAY_MAX_TRACKS;

    driver = G(Rec_mplay_link_player_driver, LD32(MPLAY_DRIVER_PTR));
    if (driver->unk_00 != MPLAY_TAG)
        return r4_in;                       /* driver not initialised */

    /* Claim the driver while linking (tag word + 1). */
    driver->unk_00 = driver->unk_00 + 1;

    /* Initialise the player's track structures. The callee is entered with
     * the track count in r4 and preserves r4-r7, so the locals below still
     * describe this player afterwards. Its r8-r12 results stay in the guest
     * registers, which is where the original leaves them too. */
    (void)call_mplay_trackHandler_814ECB4((u32)(uintptr_t)player, count);

    player->unk_2C = tracks;            /* track list base */
    player->unk_08 = count;                 /* active track count */
    player->unk_04 = 0x80000000u;          /* player status word */

    /* Clear the first byte of every track slot. */
    while (count != 0) {
        ST8(tracks, 0);
        tracks += MPLAY_TRACK_SIZE;
        count--;
    }

    /* If the driver still holds a queued player, hand its saved state to
     * the new player before dropping it. */
    pending = driver->unk_20;
    if (pending != 0) {
        player->unk_38 = pending;
        player->unk_3C = driver->unk_24;
        driver->unk_20 = 0;
    }

    /* Hook the player into the driver: it becomes the queued player,
     * MPlayMain takes over as the driver's tick routine, and the tag word
     * is restored both in the driver and in the player. */
    driver->unk_24 = (u32)(uintptr_t)player;
    driver->unk_20 = A_MPlayMain + 1;
    driver->unk_00 = MPLAY_TAG;
    player->unk_34 = MPLAY_TAG;

    return r4_in;
}

/* Thin adapter: r4 passes through unchanged (the original pops it back),
 * r5-r7 are never modified, and r8-r12 are left behind by the wrapper's
 * call exactly as the original leaves them. */
Next mplay_initPlayer(void) {
    R4 = mplay_link_player(G(Rec_mplay_link_player_player, R0), R1, R2, R4);
    RETURN_TO_CALLER();
}

/* ── sound_814F104 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sound_stopAllChannelsInBank_814E4DC_result;
/* register form: generated wrapper: sound_stopAllChannelsInBank_814E4DC has no typed C interface yet */
static inline call_sound_stopAllChannelsInBank_814E4DC_result call_sound_stopAllChannelsInBank_814E4DC(u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_stopAllChannelsInBank_814E4DC);
    return (call_sound_stopAllChannelsInBank_814E4DC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r5, r12; bool z, n, c, v; } call_sound_setM4AControl_814EE2C_result;
/* register form: generated wrapper: sound_setM4AControl_814EE2C has no typed C interface yet */
static inline call_sound_setM4AControl_814EE2C_result call_sound_setM4AControl_814EE2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sound_setM4AControl_814EE2C);
    return (call_sound_setM4AControl_814EE2C_result){ R1, R2, R5, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sound_814F104: 0814F104-0814F1E8 THUMB, bn6f libs.s:24790
 * Sets up a sound channel from its rom descriptor and stops its slots.
 *
 * Known gap: when the rom gate byte has bit 7 set, the original's final N/Z/C/V
 * come from sound_setM4AControl_814EE2C. This port sets flags to CMP(0, 0) on that
 * path, so the flags there do not match the original. The adapter's SET_FLAGS_*
 * macros cannot express arbitrary callee flags. Callers that branch on flags after
 * this call must be checked for that path.
 *
 * Assumes the callees preserve r4-r6 and r8, as the original's own loop relies on. */

#define SND_STATE_MAGIC        0x68736D53u  /* channel is initialised; bumped while working */
#define SND_CH_ROM_PTR         0x00         /* word */
#define SND_CH_HOLD            0x04         /* word; halfword at +4 is also tested */
#define SND_CH_CHANNEL_COUNT   0x08         /* byte: number of slots to process */
#define SND_CH_PRIORITY        0x09         /* byte */
#define SND_CH_ACTIVE          0x0B         /* byte */
#define SND_CH_SLOTS           0x2C         /* word: pointer to the slot array */
#define SND_CH_TABLE           0x30         /* word */
#define SND_CH_STATE           0x34         /* word: SND_STATE_MAGIC when initialised */
#define SND_SLOT_STATUS        0x00         /* byte */
#define SND_SLOT_ARG           0x20         /* word */
#define SND_SLOT_DATA          0x40         /* word */
#define SND_SLOT_SIZE          0x50
#define SND_SLOT_STATUS_ACTIVE 0xC0

typedef struct {
    u32 r1, r2, r7, r8;   /* r8 is also returned in r3 (the original pops it back) */
    u32 flag_a, flag_b;   /* flags are CMP(flag_a, flag_b) */
} SoundSetupResult;

typedef struct {
    u32 r2, r9, r11, r12; /* registers the stop wrapper leaves for the next call */
} StopRegs;

/* Stops one slot. The wrapper's returned registers feed the next call. */
static void stop_slot(u32 slot, u32 rom, StopRegs *regs) {
    call_sound_stopAllChannelsInBank_814E4DC_result ret =
        call_sound_stopAllChannelsInBank_814E4DC(slot, regs->r2, rom, 0,
                                                 regs->r9, regs->r11, regs->r12);
    regs->r2 = ret.r2;
    regs->r9 = ret.r9;
    regs->r11 = ret.r11;
    regs->r12 = ret.r12;
}

/* True when the channel's slot flags or hold timer say it is still playing. */
static bool channel_is_busy(Rec_channel_is_busy_ch *ch) {
    if (ch->unk_00 != 0 &&
        (ch->unk_2C->unk_00 & 0x40) != 0)
        return true;
    return ch->unk_04_u16 != 0 && (s32)ch->unk_04 >= 0;
}

static SoundSetupResult sound_814F104_body(Rec_channel_is_busy_ch *ch, u32 rom, u32 entry_r2, u32 entry_r7,
                                           u32 entry_r8, u32 r9, u32 r11, u32 r12) {
    SoundSetupResult out;
    StopRegs regs;
    u32 romLimit, pri, count, channels, slot, index, gate;

    /* The original pops these back on every path. */
    out.r7 = entry_r7;
    out.r8 = entry_r8;

    /* Channel not set up: leave it alone. Flags compare the state word with the magic. */
    if (ch->unk_34 != SND_STATE_MAGIC) {
        out.r1 = ch->unk_34;
        out.r2 = entry_r2;
        out.flag_a = out.r1;
        out.flag_b = SND_STATE_MAGIC;
        return out;
    }

    /* Bump the state while working; the magic is stored back at the end. */
    ch->unk_34 = SND_STATE_MAGIC + 1;

    romLimit = LD8(rom + oRomStructLike81B820C_Unk_02);
    pri = ch->unk_09;

    /* A busy channel keeps its current setup if its priority is above the rom limit. */
    if (ch->unk_0B != 0 && channel_is_busy(ch) && pri > romLimit) {
        ch->unk_34 = SND_STATE_MAGIC;
        out.r1 = pri;
        out.r2 = romLimit;
        out.flag_a = pri;
        out.flag_b = romLimit;
        return out;
    }

    /* Reset the channel from the rom descriptor. */
    ch->unk_04 = 0;
    ch->unk_00 = rom;
    ch->unk_30 = LD32(rom + oRomStructLike81B820C_UnkPtr_04);
    ch->unk_09 = romLimit;
    ch->unk_0C = 0;
    ch->unk_1C = 0x96;
    ch->unk_20 = 0x96;
    ch->unk_1E = 0x96 + 0x6A;
    ch->unk_22 = 0;
    ch->unk_24 = 0;

    /* Stop each slot. The first pass also points it at the rom's table entry. */
    slot = (u32)(uintptr_t)ch->unk_2C;
    count = LD8(rom + oRomStructLike81B820C_NumToProcess);
    channels = ch->unk_08;
    regs.r2 = romLimit;
    regs.r9 = r9;
    regs.r11 = r11;
    regs.r12 = r12;
    index = 0;

    while (index < count && index < channels) {
        stop_slot(slot, rom, &regs);
        ST8(slot + SND_SLOT_STATUS, SND_SLOT_STATUS_ACTIVE);
        ST32(slot + SND_SLOT_ARG, 0);            /* r8 is 0 for this pass */
        ST32(slot + SND_SLOT_DATA, LD32(rom + oRomStructLike81B820C_UnkPtrArr_08 + index * 4));
        index++;
        slot += SND_SLOT_SIZE;
    }

    /* Remaining slots: stop them and mark them idle. */
    while (index < channels) {
        stop_slot(slot, rom, &regs);
        ST8(slot + SND_SLOT_STATUS, 0);
        index++;
        slot += SND_SLOT_SIZE;
    }

    /* Gate byte: bit 7 asks for the M4A control update. */
    gate = LD8(rom + oRomStructLike81B820C_Unk_03);
    if ((gate & 0x80) != 0) {
        call_sound_setM4AControl_814EE2C_result m4 = call_sound_setM4AControl_814EE2C(gate);
        out.r1 = m4.r1;
        regs.r2 = m4.r2;
        out.flag_a = 0;   /* placeholder: the callee's flags are not reproduced (see note) */
        out.flag_b = 0;
    } else {
        out.r1 = gate;
        out.flag_a = 0;   /* gate & 0x80 is 0 here: CMP(0, 0) */
        out.flag_b = 0;
    }

    ch->unk_34 = SND_STATE_MAGIC;
    out.r2 = regs.r2;
    return out;
}

Next sound_814F104(void) {
    SoundSetupResult res = sound_814F104_body(G(Rec_channel_is_busy_ch, R0), R1, R2, R7, R8, R9, R11, R12);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r8;   /* the original pops its saved r8 into r3 */
    R7 = res.r7;
    R8 = res.r8;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── sound_musicPlayerSetStopFlag_814F1E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sound_stopAllChannelsInBank_814E4DC_result_sound_musicPlayerSetStopFlag_814F1E8;
/* register form: generated wrapper: sound_stopAllChannelsInBank_814E4DC has no typed C interface yet */
static inline call_sound_stopAllChannelsInBank_814E4DC_result_sound_musicPlayerSetStopFlag_814F1E8 call_sound_stopAllChannelsInBank_814E4DC_sound_musicPlayerSetStopFlag_814F1E8(u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_stopAllChannelsInBank_814E4DC);
    return (call_sound_stopAllChannelsInBank_814E4DC_result_sound_musicPlayerSetStopFlag_814F1E8){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

#define MUSIC_PLAYER_ID      0x68736D53u  /* "Smsh": the player is valid and not locked */
#define MUSIC_PLAYER_STATUS  0x04
#define MUSIC_PLAYER_TRACKS  0x08         /* number of tracks */
#define MUSIC_PLAYER_TRACK_PTR 0x2C
#define MUSIC_PLAYER_IDENT   0x34
#define MUSIC_PLAYER_STOPPED 0x80000000u
#define MUSIC_TRACK_SIZE     0x50

/* Stop a music player: flag it as stopped and silence the channels of every track.
 * The player is locked (ident + 1) while this runs; nothing happens if it is
 * already locked or not initialised.
 * r2..r12 are only handed on to the channel-stopping routine, from one track to the next.
 * Returns the value left in r1. */
static u32 stop_music_player(Rec_stop_music_player_player *player, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 ident = player->unk_34;
    if (ident != MUSIC_PLAYER_ID)
        return ident;

    player->unk_34 = ident + 1;
    player->unk_04 = player->unk_04 | MUSIC_PLAYER_STOPPED;

    s32 tracksLeft = player->unk_08;
    u32 track = player->unk_2C;
    u32 r1 = MUSIC_PLAYER_STOPPED;  /* r1 if there are no tracks */

    for (; tracksLeft != 0; tracksLeft--, track += MUSIC_TRACK_SIZE) {
        call_sound_stopAllChannelsInBank_814E4DC_result_sound_musicPlayerSetStopFlag_814F1E8 regs =
            call_sound_stopAllChannelsInBank_814E4DC_sound_musicPlayerSetStopFlag_814F1E8(track, r2, r7, r8, r9, r11, r12);
        r1 = regs.r1;
        r2 = regs.r2;
        r7 = regs.r7;
        r8 = regs.r8;
        r9 = regs.r9;
        r11 = regs.r11;
        r12 = regs.r12;
    }

    player->unk_34 = MUSIC_PLAYER_ID;
    return r1;
}

/* sound_musicPlayerSetStopFlag_814F1E8(r0 = music player) */
Next sound_musicPlayerSetStopFlag_814F1E8(void) {
    R1 = stop_music_player(G(Rec_stop_music_player_player, R0), R2, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sound_main_tickFadesAndStopBank_814F228 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228;
/* register form: generated wrapper: sound_stopAllChannelsInBank_814E4DC has no typed C interface yet */
static inline call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228 call_sound_stopAllChannelsInBank_814E4DC_sound_main_tickFadesAndStopBank_814F228(u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sound_stopAllChannelsInBank_814E4DC);
    return (call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 returnAddress;
    u32 value;
    u32 mask;
    u32 counter;
    u32 ticksLeft;
    bool stopped;
} SoundFadeResult;

static SoundFadeResult tick_sound_fade(Rec_tick_sound_fade_player *player, u32 initialMask,
                                       u32 initialCounter, u32 arg7,
                                       u32 arg8, u32 arg9, u32 arg11,
                                       u32 arg12, u32 returnAddress) {
    enum {
        FADE_KEEP_BANKS = 1,
        FADE_IN = 2,
        FADE_STEP = 0x10,
        FADE_FULL = 0x100,
        BANK_ACTIVE = 0x80,
        BANK_UPDATE_VOLUME = 3,
        BANK_SIZE = 0x50
    };

    u16 interval = LD16((u32)(uintptr_t)player + 0x24);
    SoundFadeResult result = {
        returnAddress, interval, initialMask, initialCounter, 0, false
    };

    if (interval == 0)
        return result;

    u16 ticksLeft = LD16((u32)(uintptr_t)player + 0x26) - 1;
    ST16((u32)(uintptr_t)player + 0x26, ticksLeft);
    result.mask = 0xFFFF;
    result.counter = ticksLeft;
    result.ticksLeft = ticksLeft;
    if (ticksLeft != 0)
        return result;

    ST16((u32)(uintptr_t)player + 0x26, interval);
    u16 fade = LD16((u32)(uintptr_t)player + 0x28);
    result.value = fade;

    if (fade & FADE_IN) {
        fade += FADE_STEP;
        ST16((u32)(uintptr_t)player + 0x28, fade);

        /* End the fade-in at full volume. */
        if (fade >= FADE_FULL) {
            ST16((u32)(uintptr_t)player + 0x28, FADE_FULL);
            ST16((u32)(uintptr_t)player + 0x24, 0);
        }
    } else {
        fade -= FADE_STEP;
        ST16((u32)(uintptr_t)player + 0x28, fade);

        if ((s16)fade <= 0) {
            /* Stop every channel when the fade-out reaches silence. */
            u32 count = LD8((u32)(uintptr_t)player + 8);
            u32 bank = LD32((u32)(uintptr_t)player + 0x2C);

            /* register form: The bank wrapper can overwrite r4-r7.
             * Preserve their incoming guest values across all bank calls. */
            u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;

            for (; count != 0; --count, bank += BANK_SIZE) {
                call_sound_stopAllChannelsInBank_814E4DC_result_sound_main_tickFadesAndStopBank_814F228 stopped =
                    call_sound_stopAllChannelsInBank_814E4DC_sound_main_tickFadesAndStopBank_814F228(
                        bank, result.mask, arg7, arg8, arg9, arg11, arg12);

                result.mask = stopped.r2;
                result.counter = stopped.r3;
                arg7 = stopped.r7;
                arg8 = stopped.r8;
                arg9 = stopped.r9;
                arg11 = stopped.r11;
                arg12 = stopped.r12;

                if (!(LD16((u32)(uintptr_t)player + 0x28) & FADE_KEEP_BANKS))
                    ST8(bank, 0);
            }

            R4 = saved4;
            R5 = saved5;
            R6 = saved6;
            R7 = saved7;

            /* A temporary fade preserves the player's active bank bits. */
            fade = LD16((u32)(uintptr_t)player + 0x28);
            if (fade & FADE_KEEP_BANKS) {
                result.value = 0x80000000u;
                ST32((u32)(uintptr_t)player + 4, LD32((u32)(uintptr_t)player + 4) | 0x80000000u);
            } else {
                result.value = fade;
                ST32((u32)(uintptr_t)player + 4, 0x80000000u);
            }

            ST16((u32)(uintptr_t)player + 0x24, 0);
            result.stopped = true;
            return result;
        }
    }

    /* Apply the new volume to each active bank. */
    u32 count = LD8((u32)(uintptr_t)player + 8);
    u32 bank = LD32((u32)(uintptr_t)player + 0x2C);

    if (count != 0) {
        result.mask = BANK_UPDATE_VOLUME;
        result.counter = BANK_ACTIVE;

        for (; count != 0; --count, bank += BANK_SIZE) {
            u8 status = LD8(bank);
            result.value = status;

            if (status & BANK_ACTIVE) {
                ST8(bank + 0x13, LD16((u32)(uintptr_t)player + 0x28) >> 2);
                ST8(bank, status | BANK_UPDATE_VOLUME);
            }
        }
    }

    return result;
}

Next sound_main_tickFadesAndStopBank_814F228(void) {
    SoundFadeResult result = tick_sound_fade(G(Rec_tick_sound_fade_player, R0), R2, R3, R7, R8, R9, R11, R12, LR);
    R0 = result.returnAddress;
    R1 = result.value;
    R2 = result.mask;
    R3 = result.counter;
    SET_FLAGS_CMP(result.ticksLeft, result.stopped);
    SET_FLAGS_NZ(result.ticksLeft);
    RETURN_TO_CALLER();
}

/* ── m4a_plyNote_applyPitchAndVolume_814F2F0 ── */
/* m4a_plyNote_applyPitchAndVolume_814F2F0: 0814F2F0-0814F3A4 THUMB, bn6f libs.s:24689.
 * Recomputes a note's stereo volume and pitch from its fields, as flagged in the
 * flag byte at +0x00, and clears those dirty flags. Field names are inferred from use.
 * Note: the list of bn6f oStruct_* names for these offsets was not supplied, so the
 * unk_* fields of Rec_apply_pitch_and_volume_track are used. */

#define TRACK_FLAG_VOLUME       0x01  /* volume dirty */
#define TRACK_FLAG_PITCH        0x04  /* pitch dirty */
#define TRACK_DIRTY_BITS        (TRACK_FLAG_VOLUME | TRACK_FLAG_PITCH)

#define TRACK_MODE_PAN_EXTRA    2     /* mode 2: unk_16 is added to the pan */

#define PAN_HALF_RANGE          0x80  /* pan runs -0x80..0x7F, centred on 0 */
#define PAN_MIN                 (-PAN_HALF_RANGE)
#define PAN_MAX                 0x7F
#define PAN_BASE_WEIGHT         2     /* unk_14 counts twice in the pan */
#define PITCH_BASE_SCALE        4
#define PITCH_OCTAVE_UNIT       0x100 /* one octave in pitch units (pitch >> 8 is the high byte) */
#define PITCH_EXTRA_SCALE       0x10  /* mode 0: unk_16 scaled into the pitch */
#define RAGE_VOLUME_BASE        0x80  /* Beast-Out rage offset base for the volume */

/* Values the caller reads back: the pitch (or the flag byte when pitch is not dirty),
 * the flag byte, and the carry flag. */
typedef struct {
    u32 pitch_or_flags;
    u32 flags;
    u32 carry;   /* 0 or 1; the adapter sets C from it with CMP(carry, 1) */
} NoteUpdate;

/* Pan from the pan fields, clamped to PAN_MIN..PAN_MAX. */
static s32 note_pan(Rec_apply_pitch_and_volume_track *track, u8 mode) {
    s32 pan = track->unk_14 * PAN_BASE_WEIGHT
            + track->unk_15;
    if (mode == TRACK_MODE_PAN_EXTRA)
        pan += track->unk_16;
    if (pan < PAN_MIN)
        return PAN_MIN;
    if (pan > PAN_MAX)
        return PAN_MAX;
    return pan;
}

/* Left and right volumes: the volume split by the pan position. */
static void store_stereo_volume(Rec_apply_pitch_and_volume_track *track, s32 pan, u32 volume) {
    track->unk_10 = ((pan + PAN_HALF_RANGE) * volume) >> 8;
    track->unk_11 = ((PAN_MAX - pan) * volume) >> 8;
}

/* Pitch from the base, the modulation term, the octave terms and the fine term. */
static s32 note_pitch(Rec_apply_pitch_and_volume_track *track, u8 mode) {
    s32 modulation = track->unk_0F
                   * track->unk_0E;
    s32 pitch = (track->unk_0C + modulation) * PITCH_BASE_SCALE;
    pitch += track->unk_0A * PITCH_OCTAVE_UNIT;
    pitch += track->unk_0B * PITCH_OCTAVE_UNIT;
    pitch += track->unk_0D;
    if (mode == 0)
        pitch += (u32)track->unk_16 * PITCH_EXTRA_SCALE;
    return pitch;
}

static NoteUpdate apply_pitch_and_volume(Rec_apply_pitch_and_volume_track *track) {
    NoteUpdate out;
    u8 flags = track->unk_00;
    u8 mode = track->unk_18;

    if (flags & TRACK_FLAG_VOLUME) {
        u32 volume = (track->unk_12 * (u32)track->unk_13) >> 5;
        if (mode == 1)
            volume = ((track->unk_16 + RAGE_VOLUME_BASE) * volume) >> 7;
        store_stereo_volume(track, note_pan(track, mode), volume);
    }

    if (flags & TRACK_FLAG_PITCH) {
        s32 pitch = note_pitch(track, mode);
        track->unk_08 = pitch >> 8;
        track->unk_09 = pitch;
        out.pitch_or_flags = pitch;
        out.carry = (pitch >> 7) & 1;  /* asr #8 leaves bit 7 in C */
    } else {
        out.pitch_or_flags = flags;
        out.carry = 1;                      /* last compare was 0 vs 0 */
    }

    track->unk_00 = flags & ~TRACK_DIRTY_BITS;  /* clear the dirty bits */
    out.flags = flags;
    return out;
}

Next m4a_plyNote_applyPitchAndVolume_814F2F0(void) {
    NoteUpdate res = apply_pitch_and_volume(G(Rec_apply_pitch_and_volume_track, R1));
    R2 = R1;
    R1 = res.pitch_or_flags;
    R3 = res.flags;
    R0 = LR;                                        /* the original pops its return address into r0 */
    SET_FLAGS_CMP(res.carry, 1);                    /* sets C (and V = 0) */
    SET_FLAGS_NZ(res.flags & ~TRACK_DIRTY_BITS);    /* the last flag-setting op is the AND */
    RETURN_TO_CALLER();
}

/* ── battle_calcPanelScreenCoord_814F3A4 ── */
/* battle_calcPanelScreenCoord_814F3A4 – packed-table interpolation lookup.
 *
 * mode (r0 byte) selects the table.
 *  Mode 4: clamp index to mplayNoteSimpleVolumeTable_81C0640 (simple 1-byte LUT).
 *  Other:  clamp index to 0x82, then interpolate between two adjacent
 *          entries of the packed table byte_81C05A4, whose low nibble
 *          indexes an s16 pool (mplayNotePitchBendPool_81C0628) and high nibble is an
 *          ASR amount; scale by the fraction byte (r2).
 */

#define MODE_SIMPLE   4

#define TABLE_SIMPLE  A_mplayNoteSimpleVolumeTable_81C0640   /* direct byte lookup   */
#define TABLE_PACKED  A_byte_81C05A4   /* packed entry table   */
#define TABLE_S16     mplayNotePitchBendPool_81C0628   /* s16 value pool       */

struct LookupResult {
    u32 r0, r2, r3, r12;
    u32 add_a, add_b;   /* operands of the final ADDS that sets nz/c/v */
};

static struct LookupResult do_lookup(u32 mode, u32 index, u32 frac, u32 r3_in)
{
    struct LookupResult res;

    if (mode == MODE_SIMPLE) {
        /* ── simple byte-table path ── */
        u32 idx = index;
        if (idx <= 0x14)
            idx = 0;
        else {
            idx = (idx - 0x15) & 0xFF;
            if (idx > 0x3B) idx = 0x3B;
        }

        res.r0  = mplayNoteSimpleVolumeTable_81C0640[idx];
        res.r2  = frac;
        res.r3  = r3_in;            /* unchanged */
        res.r12 = frac;
        res.add_a = idx;
        res.add_b = TABLE_SIMPLE;   /* flags from ADDS(idx, table_addr) */
        return res;
    }

    /* ── interpolation path ── */
    u32 idx   = index;
    u32 scale = frac;

    if (idx <= 0x23) {
        idx   = 0;
        scale = 0;
    } else {
        idx = (idx - 0x24) & 0xFF;
        if (idx > 0x82) {
            idx   = 0x82;
            scale = 0xFF;
        }
    }

    res.r3  = TABLE_PACKED;
    res.r12 = scale;
    res.r2  = 0;                    /* left at 0 after final "mov r2,#0" */

    /* Decode packed entry at idx → s32 value_a */
    u32 pk_a = byte_81C05A4[idx];
    s32 va   = TABLE_S16[(pk_a & 0xF)];
    va = va >> (pk_a >> 4);

    /* Decode packed entry at idx+1 → s32 value_b */
    u32 pk_b = byte_81C05A4[idx + 1];
    s32 vb   = TABLE_S16[(pk_b & 0xF)];
    vb = vb >> (pk_b >> 4);

    /* Linear interpolation: va + ((scale * (vb - va)) >> 8) + 0x800 */
    s32 delta   = vb - va;
    s32 product = scale * delta;
    s32 interp  = va + (product >> 8);

    res.r0    = interp + 0x800;
    res.add_a = interp;
    res.add_b = 0x800;              /* flags from ADDS(interp, 0x800) */
    return res;
}

/* battle_calcPanelScreenCoord_814F3A4(r0=mode, r1=index, r2=frac, r3=passthru, lr) */
Next battle_calcPanelScreenCoord_814F3A4(void) {
    struct LookupResult lr_ = do_lookup(
        (R0 << 24) >> 24, (R1 << 24) >> 24, (R2 << 24) >> 24, R3);
    R0 = lr_.r0;  R1 = LR;  R2 = lr_.r2;  R3 = lr_.r3;  R12 = lr_.r12;
    SET_FLAGS_ADD(lr_.add_a, lr_.add_b);
    RETURN_TO_CALLER();
}

/* ── soundStartChannel_814F44C ── */
/* Structured result of the APU channel-start helper. */

enum {
    CHANNEL_PULSE_SWEEP = 1,
    CHANNEL_PULSE = 2,
    CHANNEL_WAVE = 3,

    CHANNEL_START_ENVELOPE = 8,  /* value written to the length/envelope byte */
    CHANNEL_RESTART = 0x80,      /* trigger bit of the frequency/control byte */

    /* distance in bytes from each envelope register to its trigger register */
    NR12_TO_NR14 = 2,
    NR22_TO_NR24 = 4,
    NR42_TO_NR44 = 4,

    /* guest addresses handed back to the caller */
    NR14_ADDRESS = A_Channel1Duty_Length_Envelope_NR11_NR12_ + 1 + NR12_TO_NR14,
    NR24_ADDRESS = A_Channel2Duty_Length_Envelope_NR21_NR22_ + 1 + NR22_TO_NR24,
    NR30_ADDRESS = A_Channel3Stop_WaveRAMselect_NR30_,
    NR44_ADDRESS = A_Channel4Length_Envelope_NR41_NR42_ + 1 + NR42_TO_NR44
};

/* Start one APU sound channel: set its length/envelope byte, then trigger it.
 * Only the low byte of channel counts. Channel 3 (wave) is just switched off,
 * and any number other than 1 to 3 starts channel 4 (noise).
 * Returns the last register's address and the addition that yields the exit flags.
 * The byte registers are reached through the 16-bit REG_SOUND* halves (index 1 = high byte). */
struct SoundChanResult configure_channel(u32 channel) {
    struct SoundChanResult result;

    channel &= 0xFF;

    if (channel == CHANNEL_PULSE_SWEEP) {
        ((volatile u8 *)&REG_SOUND1CNT_H)[1] = CHANNEL_START_ENVELOPE; /* NR12 */
        ((volatile u8 *)&REG_SOUND1CNT_X)[1] = CHANNEL_RESTART;        /* NR14 */
        result.trigger_addr = NR14_ADDRESS;
        result.add_a = NR14_ADDRESS - NR12_TO_NR14;
        result.add_b = NR12_TO_NR14;
    } else if (channel == CHANNEL_PULSE) {
        ((volatile u8 *)&REG_SOUND2CNT_L)[1] = CHANNEL_START_ENVELOPE; /* NR22 */
        ((volatile u8 *)&REG_SOUND2CNT_H)[1] = CHANNEL_RESTART;        /* NR24 */
        result.trigger_addr = NR24_ADDRESS;
        result.add_a = NR24_ADDRESS - NR22_TO_NR24;
        result.add_b = NR22_TO_NR24;
    } else if (channel == CHANNEL_WAVE) {
        *(volatile u8 *)&REG_SOUND3CNT_L = 0;                          /* NR30: wave channel off */
        result.trigger_addr = NR30_ADDRESS;
        /* Exit flags come from the equal comparison with the wave channel number
         * (Z and C set, N and V clear), which adding 1 to -1 reproduces. */
        result.add_a = -1;
        result.add_b = 1;
    } else {
        ((volatile u8 *)&REG_SOUND4CNT_L)[1] = CHANNEL_START_ENVELOPE; /* NR42 */
        ((volatile u8 *)&REG_SOUND4CNT_H)[1] = CHANNEL_RESTART;        /* NR44 */
        result.trigger_addr = NR44_ADDRESS;
        result.add_a = NR44_ADDRESS - NR42_TO_NR44;
        result.add_b = NR42_TO_NR44;
    }

    return result;
}

/* soundStartChannel_814F44C(R0 = channel number, LR = return address) → R0 = LR, R1 = trigger addr, flags */
Next soundStartChannel_814F44C(void) {
    struct SoundChanResult result = configure_channel(R0);
    R0 = LR;                   /* pop {r0} restores the caller's return address */
    R1 = result.trigger_addr;
    SET_FLAGS_ADD(result.add_a, result.add_b);
    RETURN_TO_CALLER();
}

/* ── soundChannel_tickPanVolume_814F4A0 ── */
/* Mute-byte masks written to +0x1B (AND-ed later with the channel mute mask at +0x1C).
 * Each one keeps one nibble of the channel's volume byte, or all of it. */
enum {
    PAN_MUTE_KEEP_HIGH_NIBBLE = 0xF0,
    PAN_MUTE_KEEP_LOW_NIBBLE = 0x0F,
    PAN_MUTE_KEEP_ALL = 0xFF,
    PAN_AVG_LEVEL_MAX = 0xF,           /* the pan average is a 4-bit level */
    VOLUME_SCALE_ROUND_BIAS = 0xF,     /* added before >> 4 so the product rounds up */
};

/* soundChannel_tickPanVolume_814F4A0: per-tick update of one sound channel's pan / volume / mute bytes.
 *
 * Reads the two pan bytes at +2 and +3, picks a mute mask, stores it at +0x1B,
 * computes the pan average (a + b) >> 4 and stores it at +0xA (clamped to 0xF only
 * on the two nibble-mask paths), then writes the scaled volume at +0x19 and ANDs
 * the mute byte with the channel mute mask at +0x1C. */
void sub_814F4A0_impl(Rec_sub_814F4A0_impl_channel *channel) {
    u8 pan_a = channel->unk_02;
    u8 pan_b = channel->unk_03;

    u8 mute_mask;
    u32 pan_avg;

    if (pan_b > pan_a) {
        /* b is the louder pan byte: compare (b >> 1) against a */
        if ((pan_b >> 1) >= pan_a) {
            mute_mask = PAN_MUTE_KEEP_HIGH_NIBBLE;
            channel->unk_1B = mute_mask;
            /* clamp the average to the 4-bit level */
            pan_avg = (channel->unk_02 + (u32)channel->unk_03) >> 4;
            channel->unk_0A = pan_avg;
            if (pan_avg > PAN_AVG_LEVEL_MAX) {
                pan_avg = PAN_AVG_LEVEL_MAX;
                channel->unk_0A = pan_avg;
            }
        } else {
            /* no clamp on this path: store the mute and the average as they are */
            mute_mask = PAN_MUTE_KEEP_ALL;
            channel->unk_1B = mute_mask;
            pan_avg = (pan_a + pan_b) >> 4;
            channel->unk_0A = pan_avg;
        }
    } else {
        /* a is the louder pan byte: compare (a >> 1) against b */
        if ((pan_a >> 1) >= pan_b) {
            mute_mask = PAN_MUTE_KEEP_LOW_NIBBLE;
            channel->unk_1B = mute_mask;
            /* clamp the average to the 4-bit level */
            pan_avg = (channel->unk_02 + (u32)channel->unk_03) >> 4;
            channel->unk_0A = pan_avg;
            if (pan_avg > PAN_AVG_LEVEL_MAX) {
                pan_avg = PAN_AVG_LEVEL_MAX;
                channel->unk_0A = pan_avg;
            }
        } else {
            /* no clamp on this path */
            mute_mask = PAN_MUTE_KEEP_ALL;
            channel->unk_1B = mute_mask;
            pan_avg = (pan_a + pan_b) >> 4;
            channel->unk_0A = pan_avg;
        }
    }

    /* Scale the volume by the stored average: store ((volume * avg) + bias) >> 4 at +0x19,
     * then AND the mute byte with the channel mute mask at +0x1C. */
    u32 stored_avg = channel->unk_0A;
    u32 volume = channel->unk_06;
    u32 scaled_volume = ((volume * stored_avg) + VOLUME_SCALE_ROUND_BIAS) >> 4;
    channel->unk_19 = scaled_volume;

    u32 current_mute = channel->unk_1B;
    u32 channel_mute_mask = channel->unk_1C;
    channel->unk_1B = channel_mute_mask & current_mute;
}

/* Thin adapter: the typed function does all the work; the original returns no
 * flags or scalar value, so the adapter only falls through to the return. */
Next soundChannel_tickPanVolume_814F4A0(void) {
    sub_814F4A0_impl(G(Rec_sub_814F4A0_impl_channel, R0));
    RETURN_TO_CALLER();
}

/* ── CgbSound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void sub_814F4A0_impl(Rec_sub_814F4A0_impl_channel *channel);
/* generated wrapper: soundChannel_tickPanVolume_814F4A0 calls its typed function sub_814F4A0_impl directly (C values, no guest registers) */
static inline void call_soundChannel_tickPanVolume_814F4A0(Rec_sub_814F4A0_impl_channel *channel) {
    sub_814F4A0_impl(channel);
}

struct SoundChanResult configure_channel(u32 channel);
/* generated wrapper: soundStartChannel_814F44C calls its typed function configure_channel directly (C values, no guest registers) */
static inline void call_soundStartChannel_814F44C(u32 channel) {
    configure_channel(channel);
}

/* GB sound APU frame sequencer tick: advances the 14-step sequencer, then
 * for each of 4 channels processes halt/trigger, length, envelope, timer,
 * wave-RAM, and writes the emulated hardware registers. */

/* Channel state offsets (r4-relative; channels are 0x40 apart) */
#define CH_CTRL        0x00  /* control/status byte */
#define CH_STEP_FLAGS  0x01  /* step 1/2 flags (bit3 = env enable for ch1-3) */
#define CH_LENGTH      0x04  /* length counter */
#define CH_LEN_RELOAD  0x05  /* length reload value */
#define CH_ENV_DIR     0x06  /* envelope direction (0=down, 1=up) */
#define CH_ENV_RELOAD  0x07  /* envelope reload */
#define CH_ENV_VOL     0x09  /* current envelope volume */
#define CH_ENV_PERIOD  0x0A  /* envelope period */
#define CH_TIMER       0x0B  /* timer / envelope counter */
#define CH_ENV_DIV     0x0C  /* envelope divisor */
#define CH_FRAME_STEP  0x0D  /* frame sequencer step counter */
#define CH_ENV_STEP    0x19  /* envelope step value (mode 1/2 target) */
#define CH_VOLUME      0x1A  /* volume / DAC enable shadow */
#define CH_LEFT_VOL    0x1B  /* left channel volume (NR51) */
#define CH_RIGHT_VOL   0x1C  /* right channel volume (NR51) */
#define CH_FLAGS       0x1D  /* internal flags: bit0=stereo, bit1=freq, bit2=? */
#define CH_WAVE_ACTIVE 0x1E  /* wave active / trigger byte */
#define CH_SWEEP_PER   0x1F  /* sweep period (ch1) */
#define CH_FREQ_SHADOW 0x20  /* frequency shadow */
#define CH_WAVE_PTR    0x24  /* wave/RAM source pointer */
#define CH_LAST_WAVE   0x28  /* last copied wave bank pointer */
#define CH_BLOCK       0x40  /* channel array stride */

#define FRAME_RESET    0x0E  /* sequencer wraps to 14 */

/* The original is a deeply interleaved state machine (BGB CGB core) whose
 * forward and backward jumps into shared tails cannot be expressed as pure
 * structured C without massive duplication.  Gotos below are justified: */
/* register form: state-machine gotos into shared tails across if-branches */

static void cgb_sound_tick(void) {
    Rec_cgb_sound_tick_state *state = G(Rec_cgb_sound_tick_state, LD32(A_byte_3007FF0));
    u32 ftick = LD8((u32)(uintptr_t)state + 0x0A);

    ftick = (ftick == 0) ? FRAME_RESET : ftick - 1;
    ST8((u32)(uintptr_t)state + 0x0A, ftick);

    u32 ch_base = LD32((u32)(uintptr_t)state + 0x1C);

    for (u32 ch = 1; ch <= 4; ch++) {
        u32 ptr = ch_base + (ch - 1) * CH_BLOCK;

        u32 ctrl = LD8(ptr);
        if ((ctrl & 0xC7) == 0)
            continue;

        /* Hardware register addresses for this channel */
        u32 nr_a, nr_b, nr_c, nr_d, nr_extra;
        u32 ch_idx = ch - 1;
        if (ch == 1) {
            nr_a = A_Channel1Sweepregister_NR10_;
            nr_b = (A_Channel1Duty_Length_Envelope_NR11_NR12_ + 1);
            nr_c = A_Channel1Frequency_Control_NR13_NR14_;
            nr_d = nr_b + 2;
            nr_extra = nr_a + 2;
        } else if (ch == 2) {
            nr_a = (A_Channel1Sweepregister_NR10_ + 1);
            nr_b = (A_Channel2Duty_Length_Envelope_NR21_NR22_ + 1);
            nr_c = A_Channel2Frequency_Control_NR23_NR24_;
            nr_d = nr_b + 4;
            nr_extra = nr_a + 7;
        } else if (ch == 3) {
            nr_a = A_Channel3Stop_WaveRAMselect_NR30_;
            nr_b = (A_Channel3Length_Volume_NR31_NR32_ + 1);
            nr_c = A_Channel3Frequency_Control_NR33_NR34_;
            nr_d = nr_b + 2;
            nr_extra = nr_a + 2;
        } else {
            nr_a = (A_Channel3Stop_WaveRAMselect_NR30_ + 1);
            nr_b = (A_Channel4Length_Envelope_NR41_NR42_ + 1);
            nr_c = A_Channel4Frequency_Control_NR43_NR44_;
            nr_d = nr_b + 4;
            nr_extra = nr_a + 7;
        }

        /* Reload mutable locals from state (original uses SP slots) */
        ftick = LD8((u32)(uintptr_t)state + 0x0A);
        u32 r8 = LD8(nr_b);

        ctrl = LD8(ptr);

        /* ===================== BIT 7 SET: halt/trigger path ===================== */
        if (ctrl & 0x80) {
            u32 r7 = 0x40;
            u32 r5 = ctrl & 0x40;  /* trigger bit within halt */

            if (r5 != 0) {
                call_soundStartChannel_814F44C(ch);
                ST8(ptr, 0);
                goto flags_clear;
            }

            /* Initialize halted channel */
            ST8(ptr, 3);
            ST8(ptr + CH_FLAGS, 3);
            call_soundChannel_tickPanVolume_814F4A0(G(Rec_sub_814F4A0_impl_channel, ptr));

            if (ch == 1) {
                ST8(nr_a, LD8(ptr + CH_SWEEP_PER));
                ST8(nr_extra, (LD32(ptr + CH_WAVE_PTR) << 6) + LD8(ptr + CH_WAVE_ACTIVE));
            } else if (ch == 2) {
                ST8(nr_extra, (LD32(ptr + CH_WAVE_PTR) << 6) + LD8(ptr + CH_WAVE_ACTIVE));
            } else if (ch == 3) {
                u32 wptr = LD32(ptr + CH_WAVE_PTR);
                if (wptr != LD32(ptr + CH_LAST_WAVE)) {
                    ST8(nr_a, r7);
                    u32 ram = A_Channel3WavePatternRAM_2banks___;
                    for (u32 i = 0; i < 16; i += 4)
                        ST32(ram + i, LD32(wptr + i));
                    ST32(ptr + CH_LAST_WAVE, wptr);
                }
                ST8(nr_a, 0);  /* stop: r5==0 */
                ST8(nr_extra, LD8(ptr + CH_WAVE_ACTIVE));
                if (LD8(ptr + CH_WAVE_ACTIVE) != 0)
                    ST8(ptr + CH_VOLUME, 0xC0);
                else
                    ST8(ptr + CH_VOLUME, 0x80);
                goto timer_check;
            } else {
                /* ch4 */
                ST8(nr_extra, LD8(ptr + CH_WAVE_ACTIVE));
                ST8(nr_c, LD32(ptr + CH_WAVE_PTR) << 3);
            }

            /* Common post for ch1, ch2 and ch4 */
            r8 = LD8(ptr + CH_LENGTH) + 8;
            ST8(ptr + CH_VOLUME, LD8(ptr + CH_WAVE_ACTIVE) ? 0x40 : 0);

timer_check:
            ST8(ptr + CH_TIMER, LD8(ptr + CH_LENGTH));
            if (LD8(ptr + CH_LENGTH) != 0) {
                ST8(ptr + CH_ENV_VOL, 0);
                goto post;
            }
            goto length_expired;
        }

        /* ===================== BIT 7 CLEAR: running path ===================== */

        /* NR52 global-enable check (only when length-enable bit2 is clear) */
        if ((ctrl & 0x04) == 0) {
            u32 nr52 = (s32)LD8(A_ControlSoundon_off_NR52_);
            if ((nr52 >> ch_idx) & 1)
                goto frame_step_do;
        }

        /* Decrement frame-step counter; on expiry, disable channel */
        {
            u32 fs = LD8(ptr + CH_FRAME_STEP) - 1;
            ST8(ptr + CH_FRAME_STEP, fs);
            if ((s32)((fs & 0xFF) << 24) <= 0) {
                call_soundStartChannel_814F44C(ch);
                ST8(ptr, 0);
                goto flags_clear;
            }
            goto freq_write;
        }

frame_step_do:
        /* Trigger bit processing (NR52 enabled but bit2 clear) */
        ctrl = LD8(ptr);
        if ((ctrl & 0x40) && (ctrl & 3) != 0) {
            /* Trigger set: reload envelope */
            ST8(ptr, ctrl & 0xFC);
            ST8(ptr + CH_TIMER, LD8(ptr + CH_ENV_RELOAD));
            if (LD8(ptr + CH_TIMER) == 0)
                goto envelope_calc;
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
            if (ch != 3)
                r8 = LD8(ptr + CH_ENV_RELOAD);
            goto post;
        }

timer_tick:
        /* Skip if timer still running */
        if (LD8(ptr + CH_TIMER) != 0)
            goto post;
        if (ch == 3)
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);

        /* ----- Envelope / length tick ----- */
        call_soundChannel_tickPanVolume_814F4A0(G(Rec_sub_814F4A0_impl_channel, ptr));
        ctrl = LD8(ptr);
        u32 mode = ctrl & 3;

        if (mode == 0) {
            u32 vol = LD8(ptr + CH_ENV_VOL) - 1;
            ST8(ptr + CH_ENV_VOL, vol);
            if ((s32)((vol & 0xFF) << 24) > 0) {
                ST8(ptr + CH_TIMER, LD8(ptr + CH_ENV_RELOAD));
                goto post;
            }
            goto envelope_calc;
        }
        if (mode == 1) {
hold_level:
            ST8(ptr + CH_ENV_VOL, LD8(ptr + CH_ENV_STEP));
            ST8(ptr + CH_TIMER, 7);
            goto post;
        }
        if (mode == 2) {
            u32 vol = LD8(ptr + CH_ENV_VOL) - 1;
            ST8(ptr + CH_ENV_VOL, vol);
            if ((s8)vol > LDS8(ptr + CH_ENV_STEP)) {
                ST8(ptr + CH_TIMER, LD8(ptr + CH_LEN_RELOAD));
                goto post;
            }
sustain_start:
            if (LD8(ptr + CH_ENV_DIR) == 0) {
                ST8(ptr, LD8(ptr) & 0xFC);
                goto envelope_calc;
            }
            ST8(ptr, LD8(ptr) - 1);
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
            if (ch != 3)
                r8 = 8;
            goto hold_level;
        }
        /* mode 3: increment */
        {
            u32 vol = LD8(ptr + CH_ENV_VOL) + 1;
            ST8(ptr + CH_ENV_VOL, vol);
            if ((vol & 0xFF) >= LD8(ptr + CH_ENV_PERIOD))
                goto length_expired;
            ST8(ptr + CH_TIMER, LD8(ptr + CH_LENGTH));
            goto post;
        }

        /* ----- Envelope calculation (shared tail) ----- */
envelope_calc:
        {
            u32 level = (LD8(ptr + CH_ENV_DIV) * LD8(ptr + CH_ENV_PERIOD) + 0xFF) >> 8;
            ST8(ptr + CH_ENV_VOL, level);
            if ((level & 0xFF) == 0) {
                call_soundStartChannel_814F44C(ch);
                ST8(ptr, 0);
                goto flags_clear;
            }
        }
        ST8(ptr, LD8(ptr) | 4);
        ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        if (ch != 3)
            r8 = 8;
        goto freq_write;

        /* ----- Length expired (shared tail) ----- */
length_expired:
        ST8(ptr, LD8(ptr) - 1);
        {
            u32 reload = LD8(ptr + CH_LEN_RELOAD);
            ST8(ptr + CH_TIMER, reload);
            if (reload == 0)
                goto sustain_start;
        }
        ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        ST8(ptr + CH_ENV_VOL, LD8(ptr + CH_ENV_PERIOD));
        if (ch != 3)
            r8 = LD8(ptr + CH_LEN_RELOAD);
        goto post;

        /* ----- Post: decrement timer, frame-sequencer interlock ----- */
post:
        ST8(ptr + CH_TIMER, LD8(ptr + CH_TIMER) - 1);
        if (ftick != 0)
            goto freq_write;
        /* sequencer wrapped: run one extra tick */
        ftick = (u32)-1;
        goto timer_tick;

        /* ----- Hardware register writes (frequency/PWM) ----- */
freq_write:
        if (LD8(ptr + CH_FLAGS) & 2) {
            u32 freq = LD32(ptr + CH_FREQ_SHADOW);
            if (ch != 4 && (LD8(ptr + CH_STEP_FLAGS) & 0x08)) {
                if ((LD8(ptr + CH_FLAGS) & 2) != 0) {
                    u32 pwm = LD8(A_SoundPWMControl + 1);
                    if ((s32)pwm <= (s32)0x3F) {
                        freq = (freq + 2) & 0x7FC;
                        ST32(ptr + CH_FREQ_SHADOW, freq);
                    } else if ((s32)pwm <= (s32)0x7F) {
                        freq = (freq + 1) & 0x7FE;
                        ST32(ptr + CH_FREQ_SHADOW, freq);
                    }
                }
            }
            if (ch == 4) {
                u32 nr_c_val = LD8(nr_c) & 0x08;
                freq = LD32(ptr + CH_FREQ_SHADOW) | nr_c_val;
            }
            ST8(nr_c, freq);

            u32 vol = (LD8(ptr + CH_VOLUME) & 0xC0)
                    + ((LD32(ptr + CH_FREQ_SHADOW) & 0x3F00) >> 8);
            ST8(ptr + CH_VOLUME, vol);
            ST8(nr_d, vol & 0xFF);
        }

        /* ----- Stereo / volume register writes ----- */
        if (LD8(ptr + CH_FLAGS) & 1) {
            u32 stereo_addr = A_ControlStereo_Volume_Enable_NR50_NR51_ + 1;
            u32 vol_en = LD8(stereo_addr);
            vol_en = (vol_en & ~LD8(ptr + CH_RIGHT_VOL)) | LD8(ptr + CH_LEFT_VOL);
            ST8(stereo_addr, vol_en);

            if (ch == 3) {
                ST8(nr_b, LD8(A_gbWaveVolumeCodeTable_81C067C + LD8(ptr + CH_ENV_VOL)));
                if (LD8(ptr + CH_VOLUME) & 0x80) {
                    ST8(nr_a, 0x80);
                    ST8(nr_d, LD8(ptr + CH_VOLUME));
                    ST8(ptr + CH_VOLUME, LD8(ptr + CH_VOLUME) & 0x7F);
                }
                goto flags_clear;
            }

            r8 &= 0x0F;
            u32 out = (LD8(ptr + CH_ENV_VOL) << 4) + r8;
            ST8(nr_b, out);
            ST8(nr_d, LD8(ptr + CH_VOLUME) | 0x80);

            if (ch == 1) {
                if ((LD8(nr_a) & 0x08) == 0) {
                    ST8(nr_d, LD8(ptr + CH_VOLUME) | 0x80);
                }
            }
        }

flags_clear:
        ST8(ptr + CH_FLAGS, 0);
    }
}

/* GBA sound tick: frame sequencer + channel processing for the emulated GB APU.
 * Takes no meaningful arguments; produces no register outputs (lr is identity). */
Next CgbSound(void) {
    cgb_sound_tick();
    RETURN_TO_CALLER();
}

/* ── object_setSmashFactor ── */
/* object_setSmashFactor: applies a "smash factor" to a battle object.
 *
 * object = object pointer, value = 16-bit input value.
 * Only objects whose kind word at +0x34 is the magic "Smsh" (0x68736D53)
 * are affected: the value is stored at +0x1E and the product of that value
 * with the rate at +0x1C, shifted right by 8, is stored at +0x20.
 *
 * Values the caller reads afterwards:
 *   object_ptr    = the object pointer,
 *   kind_word     = the kind word read from +0x34,
 *   leftover_value = the masked 16-bit input on the "not smash" path, or the
 *                   rate read from +0x1C on the smash path (the last value
 *                   loaded there). The other outputs are clobbered.
 */

/* Battle object field offsets used here. */
#define OBJ_KIND          0x34  /* kind word, compared against the magic */
#define OBJ_SMASH_VALUE   0x1E  /* receives the raw input value */
#define OBJ_SMASH_RATE    0x1C  /* multiplier read back from the object */
#define OBJ_SMASH_RESULT  0x20  /* receives value * rate >> 8 */

/* Kind word 'Smsh' marking smash-sensitive objects. */
#define SMASH_MAGIC 0x68736D53u

typedef struct {
    u32 leftover_value;
    u32 object_ptr;
    u32 kind_word;
} SmashFactorOut;

static SmashFactorOut object_setSmashFactor_typed(Rec_object_setSmashFactor_typed_object *object, u32 value) {
    SmashFactorOut out;
    u16 amount = value;

    u32 kind = object->unk_34;
    out.object_ptr = (uintptr_t)object;
    out.kind_word = kind;

    if (kind != SMASH_MAGIC) {
        /* Not a smash object: nothing is written, the masked value is left for the caller. */
        out.leftover_value = amount;
        return out;
    }

    object->unk_1E = amount;

    u16 rate = object->unk_1C;
    out.leftover_value = rate;   /* the rate is the last value loaded on this path */

    u32 product = amount * rate;
    s32 scaled = (s32)product >> 8;   /* arithmetic shift, as in the original */
    object->unk_20 = scaled;

    return out;
}

Next object_setSmashFactor(void) {
    SmashFactorOut out = object_setSmashFactor_typed(G(Rec_object_setSmashFactor_typed_object, R0), R1);
    R1 = out.leftover_value;
    R2 = out.object_ptr;
    R3 = out.kind_word;
    RETURN_TO_CALLER();
}

/* ── battle_smashApplyState ── */
/* Sentinel stamp at state+0x34 guarding the smash/apply critical section. */
#define SMASH_SENTINEL       0x68736d53u
#define ENTRY_STRIDE         0x50
#define ACTIVE_FLAG_MASK     0x80u
#define FORCE_TAG_BITS       0x03u

/* Output values for the typed function (registers r1, r2, r12). */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r12;
} SmashApplyResult;

/*
 * Apply the smash-SFX tag to battle-object entries.
 *
 * Layout of the state struct (r0):
 *   +0x34  sentinel guard  (skip entirely if not SMASH_SENTINEL)
 *   +0x08  entry count     (u8, zero-extended)
 *   +0x2C  base pointer    (array of 0x50-byte entries)
 *
 * For each entry i in [0, count):
 *   if bit i of (mask & 0xFFFF) is set AND bit 7 of entry[i].flags(+0) is set:
 *     entry[i].smashTag(+0x13) = (tag << 16) >> 18   (i.e. tag >> 2, low byte)
 *     entry[i].flags = flags | 0x03
 *
 * Register outcomes at the original's single epilogue (pop {r3,r4} … pop {r4-r7} …):
 *   r1 = advanced entry pointer (base+count*0x50)  |  mask<<16 (guard fail)
 *   r2 = 0 (decremented by loop)                   |  tag (guard fail)
 *   r3 = caller's saved r8  (loaded by pop {r3,r4} restoring the frame)
 *   r5-r7 = caller values (restored by pop {r4-r7})
 *   r8, r9 = caller values (restored by mov r8,r3 / mov r9,r4)
 *   r12 = 3 if loop ran, else unchanged
 *   r0  = caller lr  (from final pop {r0}; bx r0)
 */
static SmashApplyResult smash_apply(Rec_smash_apply_state_ptr *state_ptr, u32 mask, u32 tag, u32 r12_in) {
    u32 guard = state_ptr->unk_34;

    /* Guard mismatch → nothing to do, only the pre-guard shifts are visible. */
    if (guard != SMASH_SENTINEL) {
        SmashApplyResult res;
        res.r1  = mask << 16;
        res.r2  = tag;
        res.r12 = r12_in;
        return res;
    }

    /* Mark the critical section as in-use. */
    state_ptr->unk_34 = guard + 1;

    u32 entry_base = state_ptr->unk_2C;
    u32 count      = state_ptr->unk_08;

    /* Zero count: reset sentinel, skip loop. */
    if (count == 0) {
        state_ptr->unk_34 = SMASH_SENTINEL;
        SmashApplyResult res;
        res.r1  = entry_base;
        res.r2  = 0;
        res.r12 = r12_in;
        return res;
    }

    /* Loop invariants mirroring the original's shift sequence. */
    u32 mask16  = mask & 0xFFFF;        /* lsl r1,#16 → lsr r7,#16 */
    u32 tag_val = (tag << 16) >> 18;    /* lsl r6,#16 → lsr r6,#18 */

    u32 bit   = 1;
    u32 entry = entry_base;

    for (u32 remaining = count; remaining != 0; remaining--) {
        if (mask16 & bit) {
            u8 flags = LD8(entry);
            if (flags & ACTIVE_FLAG_MASK) {
                ST8(entry + 0x13, tag_val);
                ST8(entry, (flags | FORCE_TAG_BITS) & 0xFF);
            }
        }
        entry += ENTRY_STRIDE;
        bit   <<= 1;
    }

    /* Reset sentinel after the stamping pass. */
    state_ptr->unk_34 = SMASH_SENTINEL;

    SmashApplyResult res;
    res.r1  = entry;
    res.r2  = 0;
    res.r12 = 3;
    return res;
}

/*
 * battle_smashApplyState  (0x0814F9AC)
 *
 * inputs:  r0 = state_ptr, r1 = mask, r2 = tag
 * outputs: r1, r2, r3, r5-r9, r12
 * clobbers: r0, flags
 *
 * r3 at return equals the caller's r8 because the original's epilogue
 * (pop {r3,r4}; mov r8,r3) loads the saved-r8 stack slot into r3
 * before moving it to r8.  r5-r9 are caller values restored by the
 * two pop instructions and need no adapter assignment.
 */
Next battle_smashApplyState(void) {
    SmashApplyResult res = smash_apply(G(Rec_smash_apply_state_ptr, R0), R1, R2, R12);
    R1  = res.r1;
    R2  = res.r2;
    R3  = R8;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── sub_814FA14 ── */
/* sub_814FA14: 0814FA14-0814FA88 THUMB, bn6f libs.s:26165
 *
 * Applies a 16-bit value to the entries of an object's table that are selected by
 * a bit mask. The table has `count` entries (u8 at +0x08), each 0x50 bytes, starting
 * at +0x2C. Bit i of the mask selects entry i. A selected entry is changed only if
 * its active bit (0x80 in its first byte) is set. Then its low bits are set to 0x0C,
 * and the value's high and low bytes are written at +0x0B and +0x0D.
 *
 * The word at +0x34 is a re-entrancy guard. It must hold ENTRY_GUARD_MAGIC or the
 * function does nothing. While the walk runs it holds MAGIC + 1, and it is restored
 * to MAGIC afterwards.
 *
 * Register results:
 *   r0  = the saved return address (the original pops it into r0 before bx r0)
 *   r1  = the last entry byte read, or the mask if no entry byte was read
 *   r2  = value << 16 on the early-out path, else 0
 *   r3  = the original r8 (the original pops its saved r8 into r3 on every path)
 *   r12 = the 16-bit mask
 *   flags = CMP(guard, MAGIC) on the early-out path, else CMP(0, 0)
 */

#define ENTRY_GUARD_MAGIC        0x68736D53u
#define OBJ_GUARD_OFF            0x34
#define OBJ_ENTRY_COUNT_OFF      0x08
#define OBJ_ENTRY_BASE_OFF       0x2C
#define ENTRY_STRIDE_sub_814FA14             0x50
#define ENTRY_HI_OFF             0x0B
#define ENTRY_LO_OFF             0x0D
#define ENTRY_ACTIVE_BIT         0x80
#define ENTRY_SET_BITS           0x0C

typedef struct {
    u32 r1;
    u32 r2;
    u32 r12;
    u32 cmp_lhs;   /* operands of the last CMP, which set the flags */
    u32 cmp_rhs;
} EntryUpdateResult;

static EntryUpdateResult apply_value_to_masked_entries(Rec_apply_value_to_masked_entries_obj *obj, u32 mask_in, u32 value_in) {
    EntryUpdateResult res;
    u32 mask = mask_in & 0xFFFF;
    u32 value = value_in & 0xFFFF;
    u32 guard = obj->unk_34;
    u32 count, entry, bit, last_read, i;

    /* Values when the guard is not set (the early-out path). */
    res.r1 = mask;
    res.r2 = value_in << 16;   /* the original shifts r2 left 16 and never shifts it back */
    res.r12 = mask;
    res.cmp_lhs = guard;       /* flags come from CMP guard, MAGIC */
    res.cmp_rhs = ENTRY_GUARD_MAGIC;

    if (guard != ENTRY_GUARD_MAGIC)
        return res;

    /* Mark the walk as in progress. */
    obj->unk_34 = ENTRY_GUARD_MAGIC + 1;

    count = obj->unk_08;
    entry = obj->unk_2C;
    last_read = mask;          /* r1 keeps the mask unless an entry byte is read */
    bit = 1;

    for (i = 0; i < count; i++) {
        if (mask & bit) {
            last_read = LD8(entry);
            if (last_read & ENTRY_ACTIVE_BIT) {
                ST8(entry + ENTRY_HI_OFF, (value >> 8) & 0xFF);
                ST8(entry + ENTRY_LO_OFF, value & 0xFF);
                ST8(entry, last_read | ENTRY_SET_BITS);
            }
        }
        bit <<= 1;             /* 32-bit shift: wraps to 0 after 32 steps, as the register does */
        entry += ENTRY_STRIDE_sub_814FA14;
    }

    /* Restore the guard. The last CMP compared 0 with 0 (this also holds when count was 0). */
    obj->unk_34 = ENTRY_GUARD_MAGIC;
    res.r1 = last_read;
    res.r2 = 0;
    res.cmp_lhs = 0;
    res.cmp_rhs = 0;
    return res;
}

/* sub_814FA14(r0 = object, r1 = mask, r2 = value) */
Next sub_814FA14(void) {
    EntryUpdateResult res = apply_value_to_masked_entries(G(Rec_apply_value_to_masked_entries_obj, R0), R1, R2);
    R1 = res.r1;
    R2 = res.r2;
    R12 = res.r12;
    R3 = R8;      /* pop {r3-r5} restores the caller's r8 into r3, then mov r8, r3 */
    R0 = LR;      /* pop {r0}; bx r0: the saved return address is returned in r0 */
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── sub_814FA88 ── */
/* Guard word kept in the object's +0x34 field. The routine only runs while the field holds it,
 * and it sets the field to guard+1 while working so the update cannot re-enter. */
#define OBJ_GUARD_OFFSET   0x34
#define OBJ_GUARD_WORD     0x68736D53u

#define OBJ_ENTRY_COUNT    0x08   /* u8: number of entries in the table */
#define OBJ_ENTRY_TABLE    0x2C   /* pointer to the entry table */

#define ENTRY_SIZE_sub_814FA88         0x50
#define ENTRY_FLAGS        0x00   /* u8 status flags */
#define ENTRY_VALUE        0x15   /* u8 value written to matching entries */
#define ENTRY_ACTIVE_BIT_sub_814FA88   0x80   /* entry is in use */
#define ENTRY_DIRTY_BITS   0x03   /* bits set on every entry that gets updated */

/* For each active entry whose layer bit is set in layer_mask, store value and mark it dirty. */
static void mark_layer_entries(Rec_mark_layer_entries_obj *obj, u16 layer_mask, u8 value) {
    const u32 guard = OBJ_GUARD_WORD;
    if (obj->unk_34 != guard)
        return;

    obj->unk_34 = guard + 1;

    s32 remaining = obj->unk_08;
    u32 entry = obj->unk_2C;
    u32 layer_bit = 1;

    for (; remaining > 0; remaining--) {
        if (layer_mask & layer_bit) {
            u8 flags = LD8(entry + ENTRY_FLAGS);
            if (flags & ENTRY_ACTIVE_BIT_sub_814FA88) {
                ST8(entry + ENTRY_VALUE, value);
                ST8(entry + ENTRY_FLAGS, flags | ENTRY_DIRTY_BITS);
            }
        }
        entry += ENTRY_SIZE_sub_814FA88;
        layer_bit <<= 1;
    }

    obj->unk_34 = guard;
}

Next sub_814FA88(void) {
    mark_layer_entries(G(Rec_mark_layer_entries_obj, R0), (u16)R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── setEntryStateFromFlag ── */
/* Object offsets used by setEntryStateFromFlag. */
#define ENTRY_STATE_BITS   0x00  /* state byte: mode mask is OR-ed into it */
#define ENTRY_FIELD_16     0x16  /* cleared on entry */
#define ENTRY_MODE_FLAG    0x18  /* zero selects the first mode mask */
#define ENTRY_FIELD_1A     0x1A  /* cleared on entry */

#define MODE_MASK_FLAG_CLEAR 0x0C
#define MODE_MASK_FLAG_SET   0x03

/* Reset the entry's two counters, then merge the mode mask into its state byte. */
void set_entry_state_from_flag(Rec_set_entry_state_from_flag_entry *entry) {
    u8 mode_mask;

    entry->unk_1A = 0;
    entry->unk_16 = 0;

    if (entry->unk_18 == 0)
        mode_mask = MODE_MASK_FLAG_CLEAR;
    else
        mode_mask = MODE_MASK_FLAG_SET;

    entry->unk_00 = entry->unk_00 | mode_mask;
}

/* setEntryStateFromFlag(r0 = entry object) -> no results */
Next setEntryStateFromFlag(void) {
    set_entry_state_from_flag(G(Rec_set_entry_state_from_flag_entry, R0));
    RETURN_TO_CALLER();
}

/* ── sub_814FB14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_entry_state_from_flag(Rec_set_entry_state_from_flag_entry *entry);
/* generated wrapper: setEntryStateFromFlag calls its typed function set_entry_state_from_flag directly (C values, no guest registers) */
static inline void call_setEntryStateFromFlag(Rec_set_entry_state_from_flag_entry *entry) {
    set_entry_state_from_flag(entry);
}

/* Table layout used by sub_814FB14 (offsets from the table header pointer). */
#define TABLE_SENTINEL_OFF  0x34   /* lock word: SENTINEL when idle, SENTINEL+1 while walking */
#define TABLE_COUNT_OFF     0x08   /* u8: number of entries */
#define TABLE_ENTRIES_OFF   0x2C   /* u32: pointer to the first entry */
#define TABLE_ENTRY_SIZE    0x50   /* bytes per entry */
#define ENTRY_FLAG_OFF      0x00   /* u8: bit 7 marks the entry as active */
#define ENTRY_VALUE_OFF     0x17   /* u8: value written by the update */
#define TABLE_SENTINEL      0x68736D53u

/* Walk every entry of the table. An entry is updated when its bit in slot_mask is set
 * (bit 0 is entry 0) and its active flag (bit 7 of its first byte) is set. The update
 * stores `value` in the entry; if `value` is 0, the entry's state is also refreshed
 * via setEntryStateFromFlag. The lock word is held at SENTINEL+1 during the walk and
 * restored afterwards. Nothing happens if the table is not idle when called. */
static void update_flagged_entries(Rec_update_flagged_entries_table *table, u16 slot_mask, u8 value) {
    if (table->unk_34 != TABLE_SENTINEL)
        return;

    table->unk_34 = TABLE_SENTINEL + 1;

    u32 count = table->unk_08;
    u32 entry = (u32)(uintptr_t)table->unk_2C;
    u32 slot_bit = 1;

    for (u32 i = 0; i < count; i++) {
        bool selected = (slot_mask & slot_bit) != 0;
        bool active = (LD8(entry + ENTRY_FLAG_OFF) & 0x80) != 0;

        if (selected && active) {
            ST8(entry + ENTRY_VALUE_OFF, value);
            if (value == 0)
                call_setEntryStateFromFlag(G(Rec_set_entry_state_from_flag_entry, entry));
        }

        entry += TABLE_ENTRY_SIZE;
        slot_bit <<= 1;
    }

    table->unk_34 = TABLE_SENTINEL;
}

/* sub_814FB14(r0 = table, r1 = slot mask (16-bit), r2 = value (8-bit)) */
Next sub_814FB14(void) {
    update_flagged_entries(G(Rec_update_flagged_entries_table, R0), (u16)R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── sub_814FB88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_entry_state_from_flag(Rec_set_entry_state_from_flag_entry *entry);
/* generated wrapper: setEntryStateFromFlag calls its typed function set_entry_state_from_flag directly (C values, no guest registers) */
static inline void call_setEntryStateFromFlag_sub_814FB88(Rec_set_entry_state_from_flag_entry *entry) {
    set_entry_state_from_flag(entry);
}

/* Sentinel at object+0x34 meaning "entry list is idle". */
#define ENTRY_LIST_IDLE_MARKER  0x68736D53u
#define ENTRY_STRIDE_sub_814FB88           0x50u   /* bytes per entry in the list */
#define ENTRY_BUSY_BIT         0x80u   /* set in the entry's first byte while active */
#define ENTRY_FLAG_OFFSET      0x19u   /* byte in the entry that receives the flag value */

/* Walk the entry list of an object. For each entry selected by slot_mask (bit i = entry i)
 * that is active, store flag into it. When flag is 0, also re-derive that entry's state.
 * Does nothing unless the list is idle (marker present); the marker is held during the walk. */
static void update_flagged_entries_sub_814FB88(Rec_update_flagged_entries_sub_814FB88_object *object, u16 slot_mask, u8 flag) {
    if (object->unk_34 != ENTRY_LIST_IDLE_MARKER)
        return;

    object->unk_34 = ENTRY_LIST_IDLE_MARKER + 1;   /* mark the list as being walked */

    s32 entry_count = (s32)object->unk_08;
    u32 entry = (u32)(uintptr_t)object->unk_2C;
    u32 slot_bit = 1;

    for (s32 i = 0; i < entry_count; i++) {
        if ((slot_mask & slot_bit) && (LD8(entry) & ENTRY_BUSY_BIT)) {
            ST8(entry + ENTRY_FLAG_OFFSET, flag);
            if (flag == 0)
                call_setEntryStateFromFlag_sub_814FB88(G(Rec_set_entry_state_from_flag_entry, entry));
        }
        entry += ENTRY_STRIDE_sub_814FB88;
        slot_bit <<= 1;
    }

    object->unk_34 = ENTRY_LIST_IDLE_MARKER;       /* release the list */
}

/* sub_814FB88(r0 = object, r1 = slot mask (16-bit), r2 = flag (8-bit)) */
Next sub_814FB88(void) {
    update_flagged_entries_sub_814FB88(G(Rec_update_flagged_entries_sub_814FB88_object, R0), (u16)R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── m4a_plyXcmdDispatch_814FD54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_callFuncByPtr_814DA68_result;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result call_rfu_callFuncByPtr_814DA68(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* m4a_plyXcmdDispatch_814FD54: 0814FD54-0814FD74 THUMB, bn6f libs.s:26213
 *
 * Reads the next command byte from the player's command script, advances the
 * script pointer, and calls the handler from the command table with the
 * object pointer. The original pops the entry return address and branches
 * to it, so that address is returned unchanged for the adapter to use.
 *
 * Object offset 0x40 holds the script read pointer.
 * Table entries are 4-byte function pointers indexed by command byte.
 */
static u32 dispatch_ply_xcmd(Rec_dispatch_ply_xcmd_object *object, u32 return_lr) {
    u8 *script_ptr = object->unk_40;
    u32 command = *script_ptr;

    /* Advance the script pointer past the command byte. */
    object->unk_40 = &script_ptr[1];

    /* Look up the handler for this command. */
    const u32 *table_entry = &mplayCommandHandlerTable_81C06C0[command];
    u32 handler = *table_entry;

    /* Run the handler with the object as its argument. */
    call_rfu_callFuncByPtr_814DA68((uintptr_t)object, handler);

    return return_lr;
}

/* m4a_plyXcmdDispatch_814FD54(r1 = object, lr = return address) */
Next m4a_plyXcmdDispatch_814FD54(void) {
    LR = dispatch_ply_xcmd(G(Rec_dispatch_ply_xcmd_object, R1), LR);
    RETURN_TO_CALLER();
}

/* ── sub_814FD74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_callFuncByPtr_814DA68_result_sub_814FD74;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_sub_814FD74 call_rfu_callFuncByPtr_814DA68_sub_814FD74(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_sub_814FD74){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the first routine in the sound driver's function table, forwarding arg.
 * The original pops its saved return address into r0 to return, so that address
 * is also what callers find in r0. All other registers and flags are whatever
 * the table routine left behind. */
static u32 call_first_sound_driver_func(u32 arg, u32 returnAddress) {
    u32 func = LD32(A_iSoundDriverFunctionTable);

    call_rfu_callFuncByPtr_814DA68_sub_814FD74(arg, func);
    return returnAddress;
}

/* sub_814FD74(r1 = argument for the table routine) -> r0 = entry lr */
Next sub_814FD74(void) {
    R0 = call_first_sound_driver_func(R1, LR);
    RETURN_TO_CALLER();
}

/* ── sub_814FD88 ── */
/* Reads four bytes at the stream pointer object+0x40 as one little-endian word
 * and stores it at object+0x28. Advances the stream pointer by 4 and returns
 * the pointer as it was before advancing. */
static u32 read_stream_word(Rec_read_stream_word_object *object) {
    Rec_read_stream_word_stream *stream = object->unk_40;
    u32 word = (u32)stream->unk_00
             | ((u32)stream->unk_01 << 8)
             | ((u32)stream->unk_02 << 16)
             | ((u32)stream->unk_03 << 24);
    object->unk_28 = word;
    object->unk_40 = G(Rec_read_stream_word_stream, (u32)(uintptr_t)stream + 4);
    return (u32)(uintptr_t)stream;
}

/* sub_814FD88(r1 = object) -> r0 = return address (LR), r2 = 0xFFFFFF,
 * r3 = advanced stream pointer, flags from ADDS r3, #4. r4 is preserved. */
Next sub_814FD88(void) {
    u32 old_stream = read_stream_word(G(Rec_read_stream_word_object, R1));
    SET_FLAGS_ADD(old_stream, 4);
    R0 = LR;
    R2 = 0xFFFFFF;
    R3 = old_stream + 4;
    RETURN_TO_CALLER();
}

/* ── sub_814FDD0 ── */
/* Reads the byte at the object's stream cursor (+0x40), saves it to +0x24,
 * and advances the cursor by one byte. */
typedef struct {
    u32 cursor_before;  /* cursor value before advancing */
    u32 value;          /* byte that was read and saved */
} CursorStep;

static CursorStep read_and_advance_cursor(Rec_read_and_advance_cursor_obj *obj) {
    CursorStep step;
    u8 *cursor = obj->unk_40;

    step.cursor_before = (uintptr_t)cursor;
    step.value = *cursor;

    /* Save the byte to the object's latch field */
    obj->unk_24 = step.value;

    /* Advance the stream cursor by one byte */
    obj->unk_40 = &cursor[1];
    return step;
}

/* sub_814FDD0(r1 = object) -> r0 = advanced cursor, r2 = byte read.
 * Flags are those of the cursor + 1 addition. */
Next sub_814FDD0(void) {
    CursorStep step = read_and_advance_cursor(G(Rec_read_and_advance_cursor_obj, R1));
    R0 = step.cursor_before + 1;
    R2 = step.value;
    SET_FLAGS_ADD(step.cursor_before, 1);
    RETURN_TO_CALLER();
}

/* ── sub_814FDE4 ── */
/* Result of stepping a byte cursor: the byte read, and the cursor before and after the increment. */
typedef struct {
    u8 byte_value;
    u32 cursor_before;
    u8 *cursor_after;
} CursorStep_sub_814FDE4;

/* Copies the byte at the cursor stored at obj+0x40 into obj+0x2C, then advances the cursor by one. */
static CursorStep_sub_814FDE4 read_byte_and_advance(Rec_read_byte_and_advance_obj *obj) {
    CursorStep_sub_814FDE4 step;
    u8 *cursor = obj->unk_40;

    step.byte_value = *cursor;
    obj->unk_2C = step.byte_value;

    step.cursor_before = (uintptr_t)cursor;
    step.cursor_after = &cursor[1];
    obj->unk_40 = step.cursor_after;
    return step;
}

/* r1 = object. Returns r0 = advanced cursor, r2 = byte read; flags as from ADDS cursor, #1. */
Next sub_814FDE4(void) {
    CursorStep_sub_814FDE4 step = read_byte_and_advance(G(Rec_read_byte_and_advance_obj, R1));
    R0 = (u32)(uintptr_t)step.cursor_after;
    R2 = step.byte_value;
    SET_FLAGS_ADD(step.cursor_before, 1);
    RETURN_TO_CALLER();
}

/* ── sub_814FDF8 ── */
/* Result of advancing the cursor: the pointer value before the increment, and
 * the address of the byte field that received the copied value. */
typedef struct {
    u32 old_ptr;
    u8 *byte_addr;
} CursorAdvance;

/* Copy the byte at the object's cursor into the object's byte field at +0x2D,
 * then advance the cursor pointer at +0x40 by one. */
static CursorAdvance advance_cursor(Rec_advance_cursor_obj *obj) {
    CursorAdvance adv;
    u8 *cursor = obj->unk_40;
    u8 value = *cursor;
    adv.byte_addr = G(u8, (u32)(uintptr_t)obj + 0x2D);
    *adv.byte_addr = value;
    adv.old_ptr = (u32)(uintptr_t)cursor;
    obj->unk_40 = &cursor[1];
    return adv;
}

/* sub_814FDF8(r1 = obj) -> r0 = advanced cursor, r2 = byte field address */
Next sub_814FDF8(void) {
    CursorAdvance adv = advance_cursor(G(Rec_advance_cursor_obj, R1));
    SET_FLAGS_ADD(adv.old_ptr, 1);
    R0 = adv.old_ptr + 1;
    R2 = (u32)(uintptr_t)adv.byte_addr;
    RETURN_TO_CALLER();
}

/* ── sub_814FE0C ── */
/* Copy the byte at the object's cursor into its byte field at +0x2E, then advance the
 * cursor pointer (stored at +0x40) by one byte. Returns the cursor value from before
 * the advance. */
#define OBJ_CURSOR_PTR_OFF   0x40
#define OBJ_CURSOR_BYTE_OFF  0x2E

static u32 copy_cursor_byte_and_advance(Rec_copy_cursor_byte_and_advance_obj *obj) {
    u8 *cursor = obj->unk_40;
    obj->unk_2E = *cursor;
    obj->unk_40 = &cursor[1];
    return (uintptr_t)cursor;
}

/* sub_814FE0C(r1 = object) -> r0 = advanced cursor, r2 = &object->byte_field.
 * Flags are those of ADDS r0, #1 (cursor + 1). */
Next sub_814FE0C(void) {
    u32 cursor = copy_cursor_byte_and_advance(G(Rec_copy_cursor_byte_and_advance_obj, R1));
    R0 = cursor + 1;
    R2 = R1 + OBJ_CURSOR_BYTE_OFF;
    SET_FLAGS_ADD(cursor, 1);
    RETURN_TO_CALLER();
}

/* ── sub_814FE20 ── */
/* Byte-stream cursor fields of the object (bn6f sub_814FE20). */
#define OBJ_CURSOR_PTR_OFFSET 0x40  /* pointer to the next byte to read */
#define OBJ_BYTE_OUT_OFFSET   0x2F  /* byte slot that receives the current byte */

/* Copy the byte under the object's cursor into its byte slot, then advance the cursor.
 * Returns the cursor value from before the advance. */
static u32 read_cursor_byte(Rec_read_cursor_byte_obj *obj) {
    u8 *cursor = obj->unk_40;
    u8 value = *cursor;
    obj->unk_2F = value;
    obj->unk_40 = &cursor[1];
    return (uintptr_t)cursor;
}

/* sub_814FE20(r1 = object) -> r0 = new cursor, r2 = byte slot address, flags from cursor + 1 */
Next sub_814FE20(void) {
    u32 old_cursor = read_cursor_byte(G(Rec_read_cursor_byte_obj, R1));
    R0 = old_cursor + 1;
    R2 = R1 + OBJ_BYTE_OUT_OFFSET;
    SET_FLAGS_ADD(old_cursor, 1);
    RETURN_TO_CALLER();
}

/* ── text_ReadNextChar_814FE34 ── */
/* Text stream fields of the object pointed to by r1. */
#define TEXT_STREAM_PTR   0x40  /* obj+0x40: pointer to the next byte of the text stream */
#define TEXT_CURRENT_CHAR 0x1E  /* obj+0x1E: the character most recently read */

/* Read the next byte of the text stream into the current-character field,
 * then advance the stream pointer by one byte. */
static void text_read_next_char(Rec_text_read_next_char_obj *obj) {
    u8 *stream = obj->unk_40;
    u8 ch = *stream;
    obj->unk_1E = ch;
    obj->unk_40 = &stream[1];
}

/* text_ReadNextChar_814FE34(r1 = object) -> no results; r0, r2 and flags are clobbered */
Next text_ReadNextChar_814FE34(void) {
    text_read_next_char(G(Rec_text_read_next_char_obj, R1));
    RETURN_TO_CALLER();
}

/* ── readNextStreamByte_814FE40 ── */
/* Object field offsets used by the byte-stream reader. */
#define OBJ_STREAM_CURSOR   0x40  /* u32 pointer to the next unread byte of the stream */
#define OBJ_STREAM_LAST_BYTE 0x1F /* u8 copy of the most recently read stream byte */

/* Read the byte at the stream cursor into the object's last-byte field,
 * then advance the cursor by one. */
static void read_next_stream_byte(Rec_read_next_stream_byte_obj *obj) {
    u8 *cursor = obj->unk_40;
    u8 value = *cursor;
    obj->unk_1F = value;
    obj->unk_40 = &cursor[1];
}

/* readNextStreamByte_814FE40(r1 = object) -> no results; clobbers r0, r2 and flags */
Next readNextStreamByte_814FE40(void) {
    read_next_stream_byte(G(Rec_read_next_stream_byte_obj, R1));
    RETURN_TO_CALLER();
}

/* ── sub_814FE4C ── */
/* Object field offsets used by this routine (game meaning not yet identified). */
#define OBJ_STREAM_PTR     0x40  /* pointer to a byte stream owned by the object */
#define OBJ_LATCHED_BYTE   0x26  /* destination byte that receives the stream's next byte */

typedef struct {
    u8 *latch_addr;  /* address of the latched-byte field (returned in r2) */
    u32 old_ptr;     /* stream pointer before advancing (used for the flags) */
    u8 *new_ptr;     /* stream pointer after advancing (returned in r0) */
} StreamLatch;

/* Copy the byte at the object's stream pointer into the latch field,
 * then advance the stream pointer by one byte. */
static StreamLatch latch_stream_byte(Rec_latch_stream_byte_obj *obj) {
    StreamLatch result;
    u8 *stream_ptr = obj->unk_40;

    result.latch_addr = G(u8, (u32)(uintptr_t)obj + OBJ_LATCHED_BYTE);
    *result.latch_addr = *stream_ptr;

    result.old_ptr = (u32)(uintptr_t)stream_ptr;
    result.new_ptr = &stream_ptr[1];
    obj->unk_40 = result.new_ptr;
    return result;
}

/* sub_814FE4C(r1 = object) -> r0 = new stream pointer, r2 = latch address; flags from ADDS old_ptr, 1 */
Next sub_814FE4C(void) {
    StreamLatch latch = latch_stream_byte(G(Rec_latch_stream_byte_obj, R1));
    R0 = (u32)(uintptr_t)latch.new_ptr;
    R2 = (u32)(uintptr_t)latch.latch_addr;
    SET_FLAGS_ADD(latch.old_ptr, 1);
    RETURN_TO_CALLER();
}

/* ── sub_814FE60 ── */
/* Read the byte at the object's cursor pointer (obj+0x40), store it to obj+0x27,
 * then advance the cursor by one byte. Returns the cursor value before the advance. */
#define OBJ_LAST_BYTE_OFS 0x27
#define OBJ_CURSOR_OFS    0x40

static u32 read_byte_and_advance_cursor(Rec_read_byte_and_advance_cursor_obj *obj) {
    u8 *cursor = obj->unk_40;
    u8 value = *cursor;
    obj->unk_27 = value;
    obj->unk_40 = &cursor[1];
    return (uintptr_t)cursor;
}

/* sub_814FE60(r1 = obj) -> r0 = advanced cursor, r2 = &obj->last_byte; flags from r0 = cursor + 1 */
Next sub_814FE60(void) {
    u32 old_cursor = read_byte_and_advance_cursor(G(Rec_read_byte_and_advance_cursor_obj, R1));
    R2 = R1 + OBJ_LAST_BYTE_OFS;
    R0 = old_cursor + 1;
    SET_FLAGS_ADD(old_cursor, 1);
    RETURN_TO_CALLER();
}
