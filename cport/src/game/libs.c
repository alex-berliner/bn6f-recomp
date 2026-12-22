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

typedef struct { u32 r4, r8, r9, r10; } call_sub_81444E4_result;
/* register form: generated wrapper: sub_81444E4 has no typed C interface yet */
static inline call_sub_81444E4_result call_sub_81444E4(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_81444E4);
    return (call_sub_81444E4_result){ R4, R8, R9, R10 };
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
static LinkStepResult link_runStateMachineStep(u32 requestAddr, u32 sendArg, u32 receiveArg) {
    switch (LD8(A_byte_200F461)) {
    case LINK_STEP_RESET:
        /* the request pointer is whatever the callee leaves in r4 */
        requestAddr = call_link_resetHardwareAndClearLinkBuffers_81440D8_link_stateMachineRunStep_8144250().r4;
        ST8(A_byte_200F461, LINK_STEP_WAIT_FOR_START);
        break;

    case LINK_STEP_WAIT_FOR_START:
        if (LD8(requestAddr) == LINK_REQUEST_START) {
            requestAddr = call_link_initAndClear_8144158_link_stateMachineRunStep_8144250().r4;
            ST8(A_byte_200F461, LINK_STEP_HANDSHAKE);
        }
        break;

    case LINK_STEP_HANDSHAKE: {
        u32 request = LD8(requestAddr);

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
    case LINK_STEP_TRANSFER: {
        u32 nextReceiveArg = call_sub_81443FC(sendArg).r6;

        /* sub_81443FC may replace r6, which held receiveArg */
        receiveArg = nextReceiveArg;
        requestAddr = call_sub_81444E4(receiveArg).r4;
        break;
    }

    case LINK_STEP_FAIL:
        ST8(A_byte_200F475, 2);
        break;
    }

    ST8(requestAddr, 0);
    return link_packStatus();
}

/* link_stateMachineRunStep_8144250(r0 = request byte address, r1, r2) -> r0 = link status */
Next link_stateMachineRunStep_8144250(void) {
    const u32 saved[5] = { R4, R5, R6, R7, LR };
    LinkStepResult step = link_runStateMachineStep(R0, R1, R2);
    R4 = saved[0], R5 = saved[1], R6 = saved[2], R7 = saved[3];
    R0 = R2 = step.status;
    R1 = saved[4]; /* the original pops its return address into r1 */
    R3 = step.r3, R12 = step.r12;
    SET_FLAGS_ADD(step.status, 0);
    RETURN_TO_CALLER();
}

/* ── ereader_updateTimerEnable_8144380 ── */
/* eTimerEnable200F460 is set to 8 when the SIO control mode bits (mask 0xC)
 * read 8 and the byte at +2 is zero. Otherwise it is cleared. */
void update_timer_enable(void) {
    u32 sio_mode = LD32(A_SIOControlRegister) & 0xC;
    Rec_eTimerEnable200F460 *timer_enable = &eTimerEnable200F460;

    if (sio_mode == 8 && timer_enable->unk_02 == 0)
        timer_enable->unk_00 = 8;
    else
        timer_enable->unk_00 = 0;
}

/* ereader_updateTimerEnable_8144380(lr) -> none (returns via lr) */
Next ereader_updateTimerEnable_8144380(void) {
    update_timer_enable();
    RETURN_TO_CALLER();
}

/* ── sub_81443AC ── */
/* Arms Timer 3 with the battle tick reload and unmasks its IRQ (IE bit 6).
 * Does nothing unless the enable byte is set. The IME value is saved in
 * word_2006DFC and restored at the end, so the interrupt-enable state the
 * caller sees is unchanged. */
void arm_timer3_irq(void) {
    if (eTimerEnable200F460.unk_00 == 0)
        return;

    /* Timer 3: reload 0xFF7C, control 0x41 (IRQ on overflow, 64-cycle prescaler, not started). */
    REG_TM3CNT_L = 0xFF7C;
    REG_TM3CNT_H = 0x41;

    /* Mask interrupts while IE is updated, then restore the saved IME. */
    u16 saved_ime = REG_IME;
    word_2006DFC = saved_ime;
    REG_IME = 0;
    REG_IE = REG_IE | 0x40;
    REG_IME = saved_ime;
}

/* sub_81443AC(): no arguments. r4 is saved and restored by the original's
 * push/pop, so it is left untouched here. */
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
    u32 base = A_eTimerEnable200F460;

    /* Save IME and disable interrupts while the buffer is touched. */
    word_2006DFC = REG_IME;
    REG_IME = 0;

    u32 counter = LD8(base + TIMER_COUNTER_OFF);

    if (counter > 0x1D) {
        /* Counter out of range: just mark the overflow flag. */
        ST8(base + TIMER_FLAG_OFF, LD8(base + TIMER_FLAG_OFF) | 1);
    } else {
        u8 slot = counter + LD8(base + TIMER_SLOT_BIAS_OFF);
        if (slot > TIMER_SLOT_COUNT - 1)
            slot = slot - TIMER_SLOT_COUNT;
        u32 column_offset = (u32)slot * 2;

        u32 word_ptr = src;
        for (u32 row = 0; row < 8; row++) {
            u16 value = LD16(word_ptr);
            /* Mark these bits as pending, store the word in the table, clear the source. */
            word_2006E02 = word_2006E02 | value;
            ST16(base + TIMER_TABLE_OFF + column_offset + row * 60, value);
            ST16(word_ptr, 0);
            word_ptr += 2;
        }
    }

    /* If anything was pending, bump the counter and clear the pending mask. */
    if (word_2006E02 != 0) {
        ST8(base + TIMER_COUNTER_OFF, LD8(base + TIMER_COUNTER_OFF) + 1);
        word_2006E02 = 0;
    }

    /* Restore IME and publish the counter. */
    REG_IME = word_2006DFC;
    byte_200F440 = LD8(base + TIMER_COUNTER_OFF);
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
static void zero_timer_rows(u32 rows) {
    for (u32 row = 0; row < TIMERBLK_ROW_COUNT; row++) {
        u32 entries = eTimerEnable200F460.unk_03;
        u32 dst = rows + row * TIMERBLK_ROW_BYTES;
        for (u32 j = 0; j < entries; j++)
            ST16(dst + j * 2, 0);
    }
}

/* Active state: copy each row from the source table, starting at the column
 * selected by byte_200FDF4. */
static void copy_timer_rows(u32 rows) {
    for (u32 row = 0; row < TIMERBLK_ROW_COUNT; row++) {
        u32 entries = eTimerEnable200F460.unk_03;
        u32 phase = (u32)byte_200FDF4 << 1;
        u32 src_row = A_eTimerEnable200F460 + TIMERBLK_SOURCE_TABLE + phase + row * 60;
        u32 dst = rows + row * TIMERBLK_ROW_BYTES;
        for (u32 j = 0; j < entries; j++) {
            u16 value = LD16(src_row + j * 480);
            ST16(dst + j * 2, value);
        }
    }
}

/* Rebuild the timer rows into the buffer, with the interrupt master enable
 * switched off for the duration and restored afterwards. */
static void refresh_timer_rows(u32 rows) {
    Rec_eTimerEnable200F460 *timer = &eTimerEnable200F460;

    u16 saved_ime = REG_IME;
    word_2006DFC = saved_ime;
    REG_IME = 0;

    if (timer->unk_995 == 0) {
        zero_timer_rows(rows);
        timer->unk_0C = 1;
    } else {
        copy_timer_rows(rows);

        timer->unk_995 = (u32)timer->unk_995 - 1;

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
    refresh_timer_rows(R0);
    RETURN_TO_CALLER();
}

/* ── libSIOControlPoll_81445F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_libSIOControlStart_result;
/* register form: generated wrapper: libSIOControlStart has no typed C interface yet */
static inline call_libSIOControlStart_result call_libSIOControlStart(void) {
    GUEST_CALL(libSIOControlStart);
    return (call_libSIOControlStart_result){ R1 };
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

#define SIO_TICK_COUNT    A_byte_200F450   /* shared 8-bit tick counter */
#define SIO_LINK_STATE    A_byte_200F454   /* link state, 2 = ready */

/* Bump the shared tick counter (stored back as 8 bits).
 * Returns true once the truncated count is above 6. */
static bool sio_tick_passed_limit(void) {
    u8 ticks = LD8(SIO_TICK_COUNT) + 1;
    ST8(SIO_TICK_COUNT, ticks);
    return ticks > 6;
}

/* Start the link, then once the link state reads 2 and enough ticks have
 * passed, latch the phase and clear the timer's status bytes. */
static void sio_start_and_latch(void) {
    u8 linkState;

    call_libSIOControlStart();
    linkState = LD8(SIO_LINK_STATE);
    if (linkState != 2)
        return;
    if (!sio_tick_passed_limit())
        return;

    ST8(SIO_TIMER_BASE + SIO_TIMER_PHASE, linkState);
    ST8(SIO_TIMER_BASE + SIO_TIMER_FLAG2, 0);
    ST8(SIO_TIMER_BASE + SIO_TIMER_FLAG3, 0);
    ST8(SIO_TIMER_BASE + SIO_TIMER_STATE11, 0);
}

/* Body of libSIOControlPoll_81445F8. The original restores r4 on every path
 * (push/pop), so r4 is left as the caller set it and needs no write here. */
static void poll_sio_control(void) {
    u8 timerEnabled = LD8(SIO_TIMER_BASE + SIO_TIMER_ENABLE);
    u8 mode = LD8(SIO_TIMER_BASE + SIO_TIMER_MODE);

    if (timerEnabled != 0) {
        /* Armed timer: mode 2 starts the link directly. */
        if (mode == 2) {
            sio_start_and_latch();
            return;
        }
        if (mode != 4)
            return;

        if (LD8(SIO_TIMER_BASE + SIO_TIMER_D) <= 8) {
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
        ST8(SIO_TIMER_BASE + SIO_TIMER_D, 0);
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
        ST8(SIO_TIMER_BASE + SIO_TIMER_FLAG2, 0);
        ST8(SIO_TIMER_BASE + SIO_TIMER_FLAG3, 0);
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
        u32 block = A_eTimerEnable200F460;
        if ((u8)probe.r0 != 0) {
            if (LD8(block) == 0) {
                ST8(block + 0x1, 4);
            } else {
                ST8(block + 0x1, 3);
                ST8(block + 0xD, 8);
            }
        } else {
            /* Fill four bytes at block+0x2A with 0xFF. */
            for (u32 i = 0; i < 4; i++)
                ST8(block + 0x2A + i, 0xFF);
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
static u32 sio_control_set_start_bit(void) {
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
#define LINK_OWN_SLOT_ADDR      A_byte_200F462           /* this unit's slot number */
#define LINK_PLAYER_COUNT_ADDR  A_byte_200F463           /* players counted by this probe */
#define LINK_SLOT_VALUES_ADDR   A_dword_200F464          /* copy of SIOMULTI0..3, 4 halfwords */
#define LINK_SLOT_STATUS_ADDR   (A_eTimerEnable200F460 + 0x2A) /* 4 status bytes, one per slot */
#define LINK_REQUEST_ADDR       A_byte_200F470           /* 1 = alternate SIO mode; cleared on use */
#define LINK_ASSIGNED_ID_ADDR   A_byte_200F471           /* (lowest slot id & 3) + 1, or 0 */
#define LINK_LAST_COUNT_ADDR    A_byte_2006E00           /* player count of the previous probe */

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
    u32 mode = (LD8(LINK_REQUEST_ADDR) == 1) ? SIO_CNT_REQUESTED : SIO_CNT_DEFAULT;
    ST16(A_SIOData_Normal_8bitandUARTMode_, mode);
    ST8(LINK_REQUEST_ADDR, 0);
}

/* Copy SIOMULTI0/1 and SIOMULTI2/3 into the link block. */
static void copy_slot_values(void) {
    u32 high_pair = LD32(A_SIOData2_2ndChild__Multi_PlayerMode_);
    u32 low_pair = LD32(A_SIOData0_Parent__Multi_PlayerMode_);
    ST32(LINK_SLOT_VALUES_ADDR, low_pair);
    ST32(A_dword_200F468, high_pair);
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
        } else if (slot == LD8(LINK_OWN_SLOT_ADDR)) {
            /* Our own empty slot resets the count. */
            count = 0;
        }
    }

    ST8(LINK_PLAYER_COUNT_ADDR, count);
    if (count <= 1) {
        ST8(LINK_ASSIGNED_ID_ADDR, 0);
        ST8(LINK_LAST_COUNT_ADDR, count);
        return (ProbeResult){0, lowest_id};
    }
    /* Same player count as last time and slot 0 reads 0x8FFF: report 1, store nothing more. */
    if (count == LD8(LINK_LAST_COUNT_ADDR) && LD16(LINK_SLOT_VALUES_ADDR) == SLOT_ALTERNATE)
        return (ProbeResult){1, lowest_id};

    lowest_id &= 3;
    ST8(LINK_ASSIGNED_ID_ADDR, lowest_id + 1);
    ST8(LINK_LAST_COUNT_ADDR, count);
    return (ProbeResult){0, lowest_id};
}

static ProbeResult probe_multiplayer_start(void) {
    u32 link_state = LD8(A_byte_200F454);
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
#define SIO_PLAYER_COUNT      A_byte_200F463
#define SIO_MISMATCH_FLAG     A_byte_200F473
#define SIO_ERROR_FLAGS       A_byte_200F474
#define SIO_CHECKSUM          A_word_200F476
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
static void sio_check_handshake(u32 payloads) {
    u8 player;

    for (player = 0; player < LD8(SIO_PLAYER_COUNT); player++) {
        u8 type = LD8(SIO_PLAYER_TYPES + player);

        if (type == 1) {
            if (LD16(SIO_CHECKSUM) != LD16(payloads + player * 2) && LD8(A_byte_2006E01) != 0)
                ST8(SIO_MISMATCH_FLAG, type);
        } else if (type == 2) {
            if (LD16(payloads + player * 2) == SIO_IDLE_PAYLOAD)
                ST16(SIO_WORDS_20 + player * 2, 0);
        }
    }

    ST16(SIO_CHECKSUM, 0);
    ST8(A_byte_2006E01, 1);
}

/* Store each player's halfword for the current packet at ring position `slot`. */
static void sio_store_payloads(u32 payloads, u8 slot) {
    u8 player;

    for (player = 0; player < LD8(SIO_PLAYER_COUNT); player++) {
        u8 type = LD8(SIO_PLAYER_TYPES + player);

        if (type == 1) {
            u16 value = LD16(payloads + player * 2);
            u32 dest;

            ST16(SIO_CHECKSUM, value + LD16(SIO_CHECKSUM));
            ST16(A_word_2006E04, LD16(A_word_2006E04) | value);
            dest = SIO_RECEIVE_BUFFERS + player * SIO_PLAYER_BYTES
                   + LD8(SIO_PACKET_INDEX) * SIO_FRAME_BYTES + slot * 2;
            ST16(dest, value);
        } else if (type == 2) {
            u8 mode = LD8(SIO_MODE);

            if (mode == 4) {
                ST16(SIO_WORDS_18 + player * 2, LD16(payloads + player * 2));
            } else if (mode == 3) {
                u32 counter = SIO_WORDS_20 + player * 2;
                u32 count = LD16(counter) + 1;
                ST16(counter, count + LD16(payloads + player * 2));
            } else if (mode == 5) {
                u32 total = SIO_WORDS_20 + player * 2;
                u32 value = LD16(payloads + player * 2);
                ST16(total, value + LD16(total));
            }
        }
    }
}

/* Forward the four received halfwords, then check or record them by link mode. */
static void sio_handle_payloads(u32 payloads) {
    u8 player, pending, slot, packet;

    for (player = 0; player < SIO_PLAYER_SLOTS; player++)
        call_copy_storeHalfwordRecord(LD16(payloads + player * 2), player,
                                      LD8(A_eSioMultiPayloadFlags));

    if (LD8(SIO_MODE) == 0) {
        sio_check_handshake(payloads);
        return;
    }

    pending = LD8(SIO_PENDING_COUNT);
    slot = (u8)(pending + LD8(SIO_READ_POS));
    if (slot >= SIO_RING_FRAMES)
        slot = (u8)(slot - SIO_RING_FRAMES);

    if (pending < SIO_RING_FRAMES)
        sio_store_payloads(payloads, slot);
    else
        ST8(SIO_ERROR_FLAGS, LD8(SIO_ERROR_FLAGS) | 2);    /* receive ring is full */

    packet = (u8)(LD8(SIO_PACKET_INDEX) + 1);
    ST8(SIO_PACKET_INDEX, packet);

    /* a full set of packets with any non-zero data adds one pending entry */
    if (packet == SIO_PACKETS_PER_CYCLE && LD16(A_word_2006E04) != 0) {
        ST8(SIO_PENDING_COUNT, LD8(SIO_PENDING_COUNT) + 1);
        ST16(A_word_2006E04, 0);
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

    sio_handle_payloads(SP);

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
    u32 base = TIMER_BLOCK;
    u8 phase = LD8(base + TIMER_PHASE_OFF);

    if (phase == PHASE_COLLECT) {
        /* Mirror the input word to the serial data register. */
        REG_SIOMLT_SEND = LD16(base + TIMER_INPUT_OFF);

        if (byte_2006DFE != 0) {
            /* Sync flag is set: just clear it. */
            byte_2006DFE = 0;
        } else {
            /* Count down, then advance the index and wrap it. */
            ST8(base + TIMER_COUNTDOWN_OFF, LD8(base + TIMER_COUNTDOWN_OFF) - 1);
            u8 counter = LD8(base + TIMER_COUNTER_OFF_sub_8144AFC) + 1;
            ST8(base + TIMER_COUNTER_OFF_sub_8144AFC, counter);
            if (counter > COUNTER_WRAP)
                ST8(base + TIMER_COUNTER_OFF_sub_8144AFC, 0);
        }
        return base;
    }

    /* Phase 0 with an expired countdown raises the sync flag. */
    if (phase == 0 && LD8(base + TIMER_COUNTDOWN_OFF) == 0)
        byte_2006DFE = 1;

    if (byte_2006DFE != 0) {
        REG_SIOMLT_SEND = 0;
    } else {
        /* Load the table entry for the current phase and index. */
        u32 entry = base + TIMER_TABLE_OFF_sub_8144AFC
                  + LD8(base + TIMER_COUNTER_OFF_sub_8144AFC) * 2
                  + (u32)phase * TABLE_BYTES_PER_PHASE;
        REG_SIOMLT_SEND = LD16(entry);
    }

    ST8(base + TIMER_PHASE_OFF, phase + 1);
    return base;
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
    u32 phase_addr = (u32)(uintptr_t)enable_state + 0x29;

    if (LD8(phase_addr) == 8) {
        enable_state->unk_28 = 0;
        ST8(phase_addr, 0);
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

/* ── battle_getTimerEnableFlag ── */
/* battle_getTimerEnableFlag: reads one byte of the timer-enable table.
 * The table is at A_eTimerEnable200F460 + 0x2A. The index is the low byte of r0.
 * Returns the byte in r0 and the table base (before adding the index) in r1,
 * as the original leaves it. */
#define TIMER_ENABLE_TABLE_OFFSET 0x2A

typedef struct {
    u32 flag_value;
    u32 table_address;
} TimerEnableRead;

static TimerEnableRead read_timer_enable_flag(u8 index) {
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

/* ── rfu_handleVBlank_81453D4 ── */
/* Callback code for the connection callback when the sync timer ran out.
 * The game sends it as RFU command 0xF1. */
enum { RFU_CALLBACK_CODE_SYNC_TIMEOUT = 0xF1 };

/* register form: rfu_syncVBlank has no typed C interface yet; the call leaves its status in R0 */
static u32 rfu_sync_vblank_body_rfu_handleVBlank_81453D4(void) {
    GUEST_CALL(rfu_syncVBlank);
    return R0;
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
    u16 sync_status = rfu_sync_vblank_body_rfu_handleVBlank_81453D4();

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

/* ── library_isCommsBusy_8146BF4 ── */
/* Returns 1 when the comms state byte is 0 or 1, else 0.
 * The state byte is read through the pointer stored at dword_2010CC0. */
static u32 is_comms_busy(void) {
    u32 state_ptr = dword_2010CC0;
    u8 state = LD8(state_ptr);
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

/* ── rfu_initializeAPI ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_init(u32 owner, u32 link_slot, u32 mode);
/* generated wrapper: STWI_init_all calls its typed function stwi_init directly (C values, no guest registers) */
static inline void call_STWI_init_all(u32 owner, u32 link_slot, u32 mode) {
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

static RfuInitResult rfu_initialize(u32 workArea, u32 sizeArg, u32 interruptTable, u32 copyInterruptArg) {
    u32 size = (u16)sizeArg;
    u32 copyInterrupt = (u8)copyInterruptArg;
    u32 requiredSize, slot, source, dest, fixedArea, stwiBuffer;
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
        u32 slotStatus = rfuConnectionSlots[slot];
        u32 niData;

        ST32(slotStatus + 0x68, 0);
        ST32(slotStatus + 0x6C, 0);
        niData = off_2010CA0[slot];
        ST32(niData + 0x14, 0);
        ST32(niData + 0x18, 0);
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
    fixedArea = dword_2010CC8;
    ST32(fixedArea + 4, fixedArea + 9);

    return (RfuInitResult){ RFU_INIT_OK, A_dword_2010CC8, 0xFFFF };
}

/* rfu_initializeAPI(r0 = work area, r1 = its size, r2 = interrupt table, r3 = copy interrupt flag)
 * -> r0 = status */
Next rfu_initializeAPI(void) {
    R12 = R2;
    RfuInitResult result = rfu_initialize(R0, R1, R12, R3);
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
    u32 link_state = dword_2010CC4;
    u8 kept_flag = LD8(link_state) & 0x08;
    cpu_set_fill16(0, link_state, 20);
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
    u32 rfuWork = LD32(A_dword_2010CC4);
    ST16(rfuWork + 0x1C, reqCmd);

    u32 status = LD8(rfuWork);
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

/* ── rfu_syncVBlank ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7, r12; } call_rfu_NI_checkCommFailCounter_result;
/* register form: generated wrapper: rfu_NI_checkCommFailCounter has no typed C interface yet */
static inline call_rfu_NI_checkCommFailCounter_result call_rfu_NI_checkCommFailCounter(void) {
    GUEST_CALL(rfu_NI_checkCommFailCounter);
    return (call_rfu_NI_checkCommFailCounter_result){ R6, R7, R12 };
}

/* register form: generated wrapper: rfu_getMasterSlave has no typed C interface yet */
static inline u32 call_rfu_getMasterSlave(void) {
    GUEST_CALL(rfu_getMasterSlave);
    return R0;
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

static u32 rfu_sync_vblank_body(void) {
    u32 ctrl, link, countdown, master, flags, timer, mask, slot;

    call_rfu_NI_checkCommFailCounter();

    ctrl = dword_2010CC0;
    if (LD8(ctrl) == RFU_CTRL_IDLE)
        return 0;

    link = dword_2010CC4;
    countdown = LD8(link + RFU_LINK_COUNTDOWN);
    if (countdown != 0)
        ST8(link + RFU_LINK_COUNTDOWN, countdown - 1);

    master = call_rfu_getMasterSlave() & 0xFF;

    /* Reload: the link pointer is read again after the call, as the original does. */
    link = dword_2010CC4;
    flags = LD8(link + RFU_LINK_FLAGS_rfu_syncVBlank);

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
        ST16(link + RFU_LINK_TIMER, RFU_TIMER_RESET);
    }
    ST8(link + RFU_LINK_FLAGS_rfu_syncVBlank, flags);

    if (!(flags & RFU_FLAG_B))
        return 0;

    timer = LD16(link + RFU_LINK_TIMER);
    if (timer != 0) {
        ST16(link + RFU_LINK_TIMER, timer - 1);
        return 0;
    }

    ST8(link + RFU_LINK_FLAGS_rfu_syncVBlank, flags & ~RFU_FLAG_B);

    ctrl = dword_2010CC0;
    mask = LD8(ctrl + RFU_CTRL_MASK_HI) | LD8(ctrl + RFU_CTRL_MASK_LO);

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
    u32 fill_word  = SP;     /* [SP+0] = 0 → src for data-buffer fill   */
    u32 fill_word2 = SP + 2; /* [SP+2] = 0 → src for link-buffer fill   */

    for (u32 slot = 0; slot < 4; slot++) {
        /* Zero the slot's received-data buffer (0x34 halfwords) */
        ST16(fill_word, 0);
        u32 data_ptr = LD32(A_rfuConnectionSlots + slot * 4);
        call_SWI_CpuSet_rfu_clearAllSlot(fill_word, data_ptr, 0x1000034);

        /* Zero the slot's link/destination buffer (10 halfwords) */
        ST16(fill_word2, 0);
        u32 link_ptr = LD32(A_off_2010CA0 + slot * 4);
        call_SWI_CpuSet_rfu_clearAllSlot(fill_word2, link_ptr, 0x100000A);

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
    u32 status = dword_2010CC0;
    u32 status_mask_a = LD8(status + RFU_STATUS_MASK_A);
    u32 status_mask_b = LD8(status + RFU_STATUS_MASK_B);

    if ((status_mask_a | status_mask_b) == 0)
        return r12_in;

    /* Mask interrupts while the counters are updated. */
    u32 saved_ime = REG_IME;
    REG_IME = 0;

    u32 link = dword_2010CC4;
    u32 link_flags = LD8(link + RFU_LINK_FLAGS);
    u32 link_flags_high = link_flags >> 4;

    for (u32 i = 0; i < RFU_SLOT_COUNT; i++) {
        u32 bit = 1u << i;

        if ((status_mask_a & bit) != 0 && (link_flags & bit) == 0) {
            u32 slot = rfuConnectionSlots[i];
            ST16(slot + RFU_SLOT_FAIL_A, LD16(slot + RFU_SLOT_FAIL_A) + 1);
        }

        if ((status_mask_b & bit) != 0 && (link_flags_high & bit) == 0) {
            u32 slot = rfuConnectionSlots[i];
            ST16(slot + RFU_SLOT_FAIL_B, LD16(slot + RFU_SLOT_FAIL_B) + 1);
        }
    }

    /* Clear the link flags and restore the interrupt enable register. */
    ST8(link + RFU_LINK_FLAGS, 0);
    REG_IME = saved_ime;
    return saved_ime;
}

Next rfu_NI_checkCommFailCounter(void) {
    R12 = check_comm_fail_counters(R12);
    RETURN_TO_CALLER();
}

/* ── STWI_init_all ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_init_callback_m(void);
/* generated wrapper: STWI_init_Callback_M calls its typed function stwi_init_callback_m directly (C values, no guest registers) */
static inline void call_STWI_init_Callback_M(void) {
    stwi_init_callback_m();
}

/* register form: generated wrapper: STWI_init_Callback_S has no typed C interface yet */
static inline void call_STWI_init_Callback_S(void) {
    GUEST_CALL(STWI_init_Callback_S);
}

/* STWI_init_all(r0 = owner, r1 = link slot address, r2 = mode).
 * Points the SIO work area at the owner, resets its state, sets the SIO
 * mode registers, then enables the SIO bit in IE with the master switch
 * off. Returns nothing. */
void stwi_init(u32 owner, u32 link_slot, u32 mode) {
    u32 work;

    if ((u8)mode == 1) {
        /* Mode 1 also sets up DMA3 for the link buffer. */
        u32 link_buffer = owner + 0xE8;
        ST32(link_slot, link_buffer);
        REG_DMA3SAD = A_IntrSIO32;
        REG_DMA3DAD = link_buffer;
        ST32(A_DMA3WordCount, 0x800004B0);
        work = owner + 0xA48;
    } else {
        ST32(link_slot, A_IntrSIO32);
        work = owner + 0xE8;
    }
    pSTWIWork = work;

    /* Set the back-pointers and clear the work struct's state fields. */
    ST32(work + 0x28, owner);
    ST32(work + 0x24, owner + 0x74);
    ST8(work + 0x14, 1);
    ST32(work + 0x00, 0);
    ST8(work + 0x04, 0);
    ST8(work + 0x05, 0);
    ST8(work + 0x07, 0);
    ST8(work + 0x08, 0);
    ST8(work + 0x09, 0);
    ST32(work + 0x0C, 0);
    ST8(work + 0x10, 0);
    ST16(work + 0x12, 0);
    ST8(work + 0x15, 0);
    ST8(work + 0x2C, 0);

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
    stwi_init(R0, R1, R2);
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
static u32 stwi_init_timer(u32 handler_slot, u8 timer_index) {
    u32 work;
    u16 old_ime;
    u16 ie;

    /* Install the timer interrupt handler (Thumb address, so +1). */
    ST32(handler_slot, A_STWI_intr_timer + 1);

    /* Record which timer this work struct uses. */
    work = pSTWIWork;
    ST8(work + STWI_WORK_TIMER_INDEX, timer_index);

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
    R2 = stwi_init_timer(R0, (u8)R1);
    R3 = A_InterruptMasterEnableRegister;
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
static void stwi_clear_callback(void) {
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
    u32 work = pSTWIWork;
    ST32(work + oSTWIWork_Callback, callback);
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
    u32 work = pSTWIWork;   /* pSTWIWork holds a pointer to the driver's work struct */
    ST32(work + STWI_WORK_CALLBACK_S, callback);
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
static void set_STWI_callback_id(u32 callback_id) {
    u32 stwi_work = pSTWIWork;   /* load the work-struct pointer */
    ST32(stwi_work + 0x20, callback_id); /* +0x20: callback ID field */
}

/* STWI_set_Callback_ID(r0 = callback id) -> nothing */
Next STWI_set_Callback_ID(void) {
    set_STWI_callback_id(R0);
    RETURN_TO_CALLER();
}

/* ── Sio32IDInit ── */
/* Typed implementation of Sio32IDInit. The GBA serial I/O has to be put into a known state
 * before the link cable handshake, which is what this routine does. */
static void sio32_id_init(void) {
    /* Disable IRQs at the master enable while we reconfigure IE. */
    REG_IME = 0;

    /* Clear the multiplayer-SIO IRQ bit (bit 8 << multiplayer_id, with the id read from
     * the save data at pSTWIWork + 0xA) and the generic SIO IRQ bit 0x80 in IE.
     * The original's `lsl r1, r0` by a register gives 0 for a shift of 32 or more; C's
     * << does not (x86 takes the count mod 32), so such an id clears no timer bit here. */
    {
        u32 save_ptr = pSTWIWork;
        u32 shift = LD8(save_ptr + 0xA);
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
#define SIO32_PHASE    A_word_2010CD2   /* u16: handshake phase counter */
#define SIO32_STATUS   A_word_2010CD4   /* u16: status text index or code for the game */
#define SIO32_ECHO     A_word_2010CD6   /* u16: inverted peer id, echoed back */
#define SIO32_LOCKED   A_word_2010CDA   /* u16: peer id once the handshake locks, else 0 */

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
    if (LD16(SIO32_LOCKED) == 0) {
        echo = LD16(SIO32_ECHO);
        if (my_id != echo) {
            ST16(SIO32_PHASE, 0);               /* out of step: restart */
        } else {
            phase = LD16(SIO32_PHASE);
            if (phase > 3) {
                ST16(SIO32_LOCKED, peer_id);    /* handshake done: lock on peer id */
            } else {
                status = LD16(SIO32_STATUS);
                if (my_id == (~status & 0xFFFF) && peer_id == (~echo & 0xFFFF))
                    ST16(SIO32_PHASE, phase + 1);
            }
        }
    }

    /* Publish the status for the game and the inverted peer id for the next exchange. */
    phase = LD16(SIO32_PHASE);
    if (phase > 3)
        status = 0x8001;
    else
        status = LibInfoText_aNintendosio32i[phase];
    ST16(SIO32_STATUS, status);
    ST16(SIO32_ECHO, ~peer_id & 0xFFFF);

    /* Repack the outgoing SIO word from the status and echo halfwords. */
    ST32(A_SIOData0_Parent__Multi_PlayerMode_,
         lsl_by_reg(status, (1 - slot) * 16) + lsl_by_reg(~peer_id & 0xFFFF, slot * 16));

    /* Exit flags depend on the path taken; each case returns the operands of its last CMP. */
    if (slot != 1) {
        flags.lhs = slot;                       /* CMP slot, 1 */
        flags.rhs = 1;
        return flags;
    }

    phase = LD16(SIO32_PHASE);
    if (phase == 0 && peer_id != 0x494E) {
        flags.lhs = peer_id;                    /* CMP peer_id, 0x494E */
        flags.rhs = 0x494E;
        return flags;
    }

    /* Short busy-wait with no effect beyond timing. */
    for (u32 spin = 0; spin < 0x258; spin++) {
    }

    /* Lock the control bit for slot 1 if the handshake has not locked yet. */
    if (LD16(SIO32_LOCKED) == 0)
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
    u32 span, halfword_count, src, buffer;

    /* Set the low two bits of GamePakWaitstateControl to 3. */
    ST16(A_GamePakWaitstateControl, (LD16(A_GamePakWaitstateControl) & 0xFFFC) | 3);

    /* register form: the copied code runs from a stack buffer whose guest address
     * is passed to the callee in r3, so the buffer must sit at the guest SP.
     * 0x90 = 0x10 bytes for the registers the original pushes + 0x80 for the buffer,
     * which keeps the buffer at the same guest address as the original. */
    SP -= 0x90;
    buffer = SP;

    /* Copy (span << 15) >> 16 halfwords, as the original's shift loop does. */
    span = (A_sub_814D8F0 + 1) - (A_copyBytes + 1);
    halfword_count = (span << 15) >> 16;
    src = (A_copyBytes + 1) & ~1u;
    for (u32 i = 0; i < halfword_count; i++)
        ST16(buffer + 2 * i, LD16(src + 2 * i));

    /* The callee takes r4-r6 from the original's moves: r4 = r0, r5 = r1, r6 = r2. */
    call_rfu_dispatchCallFromCallback_814DA6C(r0, r1, r2, buffer + 1,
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
u32 copy_to_gamepak(u32 src, u32 dst, u32 count) {
    u16 waitcnt = LD16(GamePakWaitstateControl);
    ST16(GamePakWaitstateControl, (waitcnt & 0xFFFC) | 3);

    u32 i;
    for (i = 0; i < count; i++) {
        ST8(dst + i, LD8(src + i));
    }
    return 0xFFFFFFFF;
}

/* libSave_CopyToGamePak(r0 = src, r1 = dst, r2 = byte count) -> r3 = 0xFFFFFFFF.
 * r4 and r5 are restored from the stack by the original, so they are left alone. */
Next libSave_CopyToGamePak(void) {
    R3 = copy_to_gamepak(R0, R1, R2);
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
static void copy_code_to_stack(u32 buffer) {
    u32 src = (A_copy_compareToFirstMismatch + 1) & ~1u;
    u32 distance = (A_save_runCompareRoutineFromStack_814D9C4 + 1) - (A_copy_compareToFirstMismatch + 1);
    u32 halfword_count = (distance << 15) >> 16;

    for (u32 i = 0; i < halfword_count; i++)
        ST16(buffer + 2 * i, LD16(src + 2 * i));
}

/* Set up the copied code, then call the RFU callback dispatcher through the stack buffer.
 * The dispatcher receives the entry r0-r2 both as its arguments and as r4-r6.
 * The caller's r4-r6 and return address are passed back so the adapter can restore them. */
static callback_epilogue_regs run_callback_from_stack_copy(
    u32 buffer,
    u32 arg0, u32 arg1, u32 arg2,
    u32 saved_r4, u32 saved_r5, u32 saved_r6,
    u32 r7, u32 r8, u32 r9, u32 r11, u32 r12,
    u32 return_addr)
{
    callback_epilogue_regs regs;

    set_gamepak_waitstate_low_bits();
    copy_code_to_stack(buffer);

    /* r3 is the Thumb address of the copied code (buffer + 1). */
    call_rfu_dispatchCallFromCallback_814DA6C_sub_814D9C4(arg0, arg1, arg2, buffer + 1,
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
    callback_epilogue_regs regs = run_callback_from_stack_copy(SP, R0, R1, R2,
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
void clear_chain_link(u32 node) {
    u32 owner = LD32(node + NODE_OWNER_OFF);
    if (owner == 0)
        return;  /* not in a chain, nothing to do */

    u32 next = LD32(node + NODE_NEXT_OFF);
    u32 prev = LD32(node + NODE_PREV_OFF);

    /* Splice the node out: the previous node, or the owner's head if this was first. */
    if (prev != 0)
        ST32(prev + NODE_NEXT_OFF, next);
    else
        ST32(owner + OWNER_HEAD_OFF, next);

    /* Point the next node back at the previous one. */
    if (next != 0)
        ST32(next + NODE_PREV_OFF, prev);

    ST32(node + NODE_OWNER_OFF, 0);
}

/* RealClearChain(r0 = node) */
Next RealClearChain(void) {
    clear_chain_link(R0);
    RETURN_TO_CALLER();
}

/* ── ply_fine ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_chain_link(u32 node);
/* generated wrapper: RealClearChain calls its typed function clear_chain_link directly (C values, no guest registers) */
static inline void call_RealClearChain(u32 node) {
    clear_chain_link(node);
}

/* Release the track's active sound channels and stop playback. */
static void finish_track(u32 track) {
    u32 channel = LD32(track + 0x20);

    while (channel != 0) {
        u8 status = LD8(channel);
        if (status & 0xC7) {
            ST8(channel, status | 0x40);
        }

        call_RealClearChain(channel);

        u32 next = LD32(channel + 0x34);
        if (next == channel) {
            /* Break a self-link at the end of the chain. */
            ST32(channel + 0x34, 0);
            break;
        }
        channel = next;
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
static void read_script_byte(u32 object, u32 cursor) {
    ST32(object + SCRIPT_CURSOR_OFFSET, cursor + 1);
    R3 = LD8(cursor);
    SET_FLAGS_ADD(cursor, 1);
    call_battleObject_validateScriptPointer_814E0B6_battleObject_runUpdateRoutineAndAdvancePC_814E0D0(cursor);
}

/* Read the next byte of the object's script, starting from its saved PC. */
static void read_next_script_byte(u32 object) {
    read_script_byte(object, LD32(object + SCRIPT_CURSOR_OFFSET));
}

/* battleObject_runUpdateRoutineAndAdvancePC_814E0D0(r1 = object) -> r0, r2, r3, flags */
Next battleObject_runUpdateRoutineAndAdvancePC_814E0D0(void) {
    read_next_script_byte(R1);
    RETURN_TO_CALLER();
}

/* loc_814E0D2(r1 = object, r2 = script cursor) -> r0, r2, r3, flags */
Next loc_814E0D2(void) {
    read_script_byte(R1, R2);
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
static u32 goto_target(u32 track) {
    u32 operand = LD32(track + TRACK_CMD_PTR);

    u32 upper = LD8(operand + 3);
    upper = (upper << 8) | LD8(operand + 2);
    upper = (upper << 8) | LD8(operand + 1);
    upper <<= 8;

    /* sub_814E0B4 fetches the lowest byte (at operand) into r3 */
    u32 target = upper | call_sub_814E0B4(operand).r3;

    ST32(track + TRACK_CMD_PTR, target);
    return target;
}

/* Entry after the push: the return address is already on the guest stack. */
static PushedGoto goto_with_pushed_return(u32 track, u32 stack_top) {
    PushedGoto result;
    result.return_address = LD32(stack_top);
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
    PushedGoto result = goto_with_pushed_return(R1, SP);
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

/* ── battleObject_updateChipCharge_814E168 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; bool v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_updateChipCharge_814E168;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_updateChipCharge_814E168 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_updateChipCharge_814E168(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_updateChipCharge_814E168){ R0, R3, OVERFLOW_FLAG() };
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

    u32 battle_object = upd.r0;
    u32 charge = upd.r3 << 1;

    ST16(battle_object + 0x1C, charge);

    u32 charge_rate = LD16(battle_object + 0x1E);
    u32 scaled_charge = charge * charge_rate;

    ST16(battle_object + 0x20, scaled_charge >> 8);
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
static void load_next_queued_params(u32 source, u32 state) {
    u32 cursor = LD32(state + STATE_QUEUE_CURSOR);
    u32 set_index = LD8(cursor);
    ST32(state + STATE_QUEUE_CURSOR, cursor + 1);

    u32 param_set = set_index * PARAM_SET_SIZE + LD32(source + SOURCE_PARAM_TABLE);

    for (u32 i = 0; i < PARAMS_PER_SET; i++) {
        u32 word = LD32(param_set + i * 4);
        ST32(state + STATE_PARAMS + i * 4, validate_queued_param(param_set, word));
    }
}

/* loadNextQueuedParams_814E190(r0 = source of the parameter table, r1 = object state)
 * Also leaves the return address in r12, as the original does. */
Next loadNextQueuedParams_814E190(void) {
    R12 = LR;
    load_next_queued_params(R0, R1);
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
static void sprite_moveYUp64AndMarkDirty(u32 battleObject) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_sprite_moveYUp64AndMarkDirty_814E1D4 update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_sprite_moveYUp64AndMarkDirty_814E1D4(battleObject);

    /* Store the new Y (current Y - 0x40) as a byte at offset 0x14. */
    ST8(battleObject + 0x14, update.r3 - 0x40);

    /* Set the dirty bits (0x3) in the object's first flag byte. */
    ST8(battleObject, LD8(battleObject) | 3);
}

/* sprite_moveYUp64AndMarkDirty_814E1D4(r1 = battle object) -> none.
 * Returns to the caller's return address, which is kept in r12 as in the original. */
Next sprite_moveYUp64AndMarkDirty_814E1D4(void) {
    u32 returnAddress = LR;
    sprite_moveYUp64AndMarkDirty(R1);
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
static void chatbox_writeNextGlyph(u32 printBuffer) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_chatbox_PrintBuffer_WriteNextGlyph_814E234 update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_chatbox_PrintBuffer_WriteNextGlyph_814E234(printBuffer);

    ST8(printBuffer + oPrintBuffer_GlyphCounter, update.r3 - 0x40);

    u8 flags = LD8(printBuffer + oPrintBuffer_Flags);
    ST8(printBuffer + oPrintBuffer_Flags, flags | 0x0C);
}

/* chatbox_PrintBuffer_WriteNextGlyph_814E234: r1 = print buffer object.
 * The original saves the return address in r12 and returns with bx r12.
 * The return is through r12 here; RETURN_TO_CALLER() must honor that. */
Next chatbox_PrintBuffer_WriteNextGlyph_814E234(void) {
    R12 = LR;                       /* mov r12, lr */
    chatbox_writeNextGlyph(R1);
    RETURN_TO_CALLER();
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

static StopTrackResult stop_track_channels(u32 track, u32 r2, u32 r3, u32 r7, u32 r8,
                                           u32 r9, u32 r11, u32 r12, u32 returnAddress) {
    /* register values carried from one CgbOscOff call to the next */
    call_m4a_mplay_trackEndJumpStub_814E4CC_result regs;
    regs.r1 = LD8(track + oTrack_Flags);
    regs.r2 = r2;
    regs.r3 = r3;
    regs.r7 = r7;
    regs.r8 = r8;
    regs.r9 = r9;
    regs.r11 = r11;
    regs.r12 = r12;

    if (!(regs.r1 & TRACK_FLAG_EXISTS))
        return (StopTrackResult){ returnAddress, regs.r1, regs.r3, 0 };

    u32 channel = LD32(track + oTrack_ChannelList);
    while (channel != 0) {
        if (LD8(channel + oChannel_Status) != 0) {
            u32 cgbType = LD8(channel + oChannel_Type) & CHANNEL_TYPE_CGB;
            regs.r3 = CHANNEL_TYPE_CGB;
            if (cgbType != 0) {
                /* turn off the PSG oscillator through SoundInfo's CgbOscOff hook */
                u32 cgbOscOff = LD32(LD32(A_byte_3007FF0) + oSoundInfo_CgbOscOff);
                regs = call_m4a_mplay_trackEndJumpStub_814E4CC(
                    cgbType, regs.r1, regs.r2, cgbOscOff, channel, track, 0,
                    regs.r7, regs.r8, regs.r9, regs.r11, regs.r12);
            }
            ST8(channel + oChannel_Status, 0);
        }
        ST32(channel + oChannel_Track, 0);

        u32 next = LD32(channel + oChannel_Next);
        if (next == channel) {   /* break a self-referencing link */
            next = 0;
            ST32(channel + oChannel_Next, 0);
        }
        channel = next;
    }
    ST32(track + oTrack_ChannelList, 0);

    return (StopTrackResult){ returnAddress, regs.r1, regs.r3, 1 };
}

/* sound_stopAllChannelsInBank_814E4DC(r1 = music player track) */
Next sound_stopAllChannelsInBank_814E4DC(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    StopTrackResult result = stop_track_channels(R1, R2, R3, R7, R8, R9, R11, R12, LR);
    R0 = result.r0;
    R1 = result.r1;
    R3 = result.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    /* Z set, V clear; C set only if the channel list was walked */
    SET_FLAGS_ADD(result.walkedList, 0u - result.walkedList);
    RETURN_TO_CALLER();
}

/* ── sprite_crossfadeColorChannels_814E528 ── */
/* Scale one colour channel by a weight, using Q14 fixed point, clamped to 0xFF.
 * The product is taken modulo 2^32 and shifted right arithmetically by 14.
 * Weights and channels are non-negative here, so this matches the original exactly. */
static u8 scale_color_channel(u32 channel, u32 weight) {
    u32 scaled = (s32)(channel * weight) >> 14;
    if (scaled > 0xFF)
        scaled = 0xFF;
    return scaled;
}

/* Cross-fade two colour channels of a sprite toward a source colour.
 * sprite+0x12: fade intensity (unsigned), sprite+0x14: signed bias (-128..127).
 * palette+0x10 / +0x11: source channels. Results go to sprite+2 and sprite+3. */
void crossfade_color_channels(u32 sprite, u32 palette) {
    u32 intensity = LD8(sprite + 0x12);
    s32 bias = LDS8(sprite + 0x14);

    /* First channel: weight rises with the bias, centred on 0x80. */
    u32 weightUp = (0x80 + bias) * intensity;
    ST8(sprite + 2, scale_color_channel(LD8(palette + 0x10), weightUp));

    /* Second channel: weight falls with the bias, centred on 0x7F. */
    u32 weightDown = (0x7F - bias) * intensity;
    ST8(sprite + 3, scale_color_channel(LD8(palette + 0x11), weightDown));
}

/* sprite_crossfadeColorChannels_814E528(r4 = sprite, r5 = palette) */
Next sprite_crossfadeColorChannels_814E528(void) {
    crossfade_color_channels(R4, R5);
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

/* register form: generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 has no typed C interface yet */
static inline void call_battle_aiData_resetVersionAndChargeFlags_814E7A4_ply_note(u32 r1) {
    R1 = r1;
    GUEST_CALL(battle_aiData_resetVersionAndChargeFlags_814E7A4);
}

typedef struct { u32 r4; } call_m4a_plyNote_applyPitchAndVolume_814F2F0_result;
/* register form: generated wrapper: m4a_plyNote_applyPitchAndVolume_814F2F0 has no typed C interface yet */
static inline call_m4a_plyNote_applyPitchAndVolume_814F2F0_result call_m4a_plyNote_applyPitchAndVolume_814F2F0(u32 r1) {
    R1 = r1;
    GUEST_CALL(m4a_plyNote_applyPitchAndVolume_814F2F0);
    return (call_m4a_plyNote_applyPitchAndVolume_814F2F0_result){ R4 };
}

void crossfade_color_channels(u32 sprite, u32 palette);
/* generated wrapper: sprite_crossfadeColorChannels_814E528 calls its typed function crossfade_color_channels directly (C values, no guest registers) */
static inline void call_sprite_crossfadeColorChannels_814E528(u32 sprite, u32 palette) {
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
static void read_note_args(u32 track) {
    u32 cmd = LD32(track + 0x40);
    u32 value = LD8(cmd);

    if (value >= 0x80)
        return;
    ST8(track + 5, value);                         /* key */
    cmd++;

    value = LD8(cmd);
    if (value < 0x80) {
        ST8(track + 6, value);                     /* velocity */
        cmd++;

        value = LD8(cmd);
        if (value < 0x80) {
            ST8(track + 4, LD8(track + 4) + value); /* extra gate time */
            cmd++;
        }
    }
    ST32(track + 0x40, cmd);
}

/* The CGB channel for this sound type, if the new note may take it; otherwise 0. */
static u32 find_cgb_channel(u32 soundInfo, u32 cgbType, u32 priority, u32 track) {
    u32 channels = LD32(soundInfo + 0x1C);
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
static u32 find_direct_sound_channel(u32 soundInfo, u32 priority, u32 track) {
    u32 bestPriority = priority;
    u32 bestTrack = track;
    u32 bestChannel = 0;
    bool foundStopping = false;
    s32 remaining = LD8(soundInfo + 6);
    u32 channel = soundInfo + 0x50;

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
static void play_note(u32 clockIndex, u32 mplay, u32 track, u32 r8) {
    u32 soundInfo = LD32(A_byte_3007FF0);
    u32 rhythmPan = 0;
    u32 tone, toneType, key, priority, cgbType, channel;
    u32 head, modType, wave, frequency;
    s32 midiKey;
    call_m4a_ply_trampoline_814ECA0_result cleared;

    ST8(track + 4, mplayGateTimeTable[clockIndex]);    /* gate time */
    read_note_args(track);

    /* pick the instrument */
    toneType = LD8(track + 0x24);
    if (toneType & (TONE_TYPE_RHYTHM | TONE_TYPE_SPLIT)) {
        u32 index;

        key = LD8(track + 5);
        index = (toneType & TONE_TYPE_SPLIT) ? LD8(LD32(track + 0x2C) + key) : key;
        tone = LD32(track + 0x28) + index * TONE_SIZE;
        if (LD8(tone) & (TONE_TYPE_RHYTHM | TONE_TYPE_SPLIT))
            return;                                      /* no nested instrument tables */

        if (toneType & TONE_TYPE_RHYTHM) {
            u32 panSweep = LD8(tone + 3);

            if (panSweep & 0x80)
                rhythmPan = (panSweep - 0xC0) << 1;
            key = LD8(tone + 1);                         /* drums play at their own key */
        }
    } else {
        tone = track + 0x24;
        key = LD8(track + 5);
    }

    priority = LD8(track + 0x1D) + LD8(mplay + 9);
    if (priority > 0xFF)
        priority = 0xFF;

    cgbType = LD8(tone) & TONE_TYPE_CGB_MASK;
    if (cgbType != 0)
        channel = find_cgb_channel(soundInfo, cgbType, priority, track);
    else
        channel = find_direct_sound_channel(soundInfo, priority, track);
    if (channel == 0)
        return;

    /* detach the channel from its old track and put it at the head of this one's list */
    cleared = call_m4a_ply_trampoline_814ECA0(channel, channel);
    channel = cleared.r4;
    ST32(channel + 0x30, 0);
    head = LD32(track + 0x20);
    ST32(channel + 0x34, head);
    if (head != 0)
        ST32(head + 0x30, channel);
    ST32(track + 0x20, channel);
    ST32(channel + 0x2C, track);

    modType = LD8(track + 0x1B);
    ST8(track + 0x1C, modType);                          /* restart the LFO delay */
    if (modType != 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4_ply_note(track);
    channel = call_m4a_plyNote_applyPitchAndVolume_814F2F0(track).r4;

    /* set up the channel from the track and instrument */
    ST32(channel + 0x10, LD32(track + 4));               /* gate time, key, velocity */
    ST8(channel + 0x13, priority);
    ST8(channel + 8, key);
    ST8(channel + 0x14, rhythmPan);
    ST8(channel + 1, LD8(tone));
    wave = LD32(tone + 4);
    ST32(channel + 0x24, wave);
    ST32(channel + 4, LD32(tone + 8));                   /* envelope */
    ST16(channel + 0xC, LD16(track + 0x1E));             /* echo volume and length */
    call_sprite_crossfadeColorChannels_814E528(channel, track); /* set channel volume */

    midiKey = LD8(channel + 8) + LDS8(track + 8); /* apply the track's key shift */
    if (midiKey < 0)
        midiKey = 0;

    if (cgbType != 0) {
        u32 sweep;
        call_m4a_mplay_trackEndJumpStub_814E4CC_result_ply_note result;

        ST8(channel + 0x1E, LD8(tone + 2));              /* length */
        sweep = LD8(tone + 3);
        if ((sweep & 0x80) || !(sweep & 0x70))
            sweep = 8;
        ST8(channel + 0x1F, sweep);

        /* CGB pitch routine, through the sound info's function pointer */
        result = call_m4a_mplay_trackEndJumpStub_814E4CC_ply_note(
            cgbType, midiKey, LD8(track + 9), LD32(soundInfo + 0x30),
            channel, track, tone, wave, r8, tone, cleared.r11, cleared.r12);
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
    play_note(R0, R1, R2, r8);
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
static u8 read_target_key(u32 chan) {
    u32 ptr  = LD32(chan + oChan_StreamPtr);
    u8  byte = LD8(ptr);

    if (byte < STREAM_HALT) {
        ST8(chan + oChan_StoredKey, byte);
        ST32(chan + oChan_StreamPtr, ptr + 1);
        return byte;
    }
    return LD8(chan + oChan_StoredKey);
}

/* Walk the active-note list from `head`.  Look for the first entry whose
 * flag byte has at least one NOTE_QUAL_MASK bit set, NOTE_PLAYED clear,
 * and whose key byte equals `key`.  On a match set NOTE_PLAYED and stop.
 * A node whose next pointer references itself is treated as a terminator
 * (the field is zeroed). */
static bool match_and_flag_note(u32 head, u8 key) {
    u32 node = head;
    while (node) {
        u8 flags = LD8(node);

        if ((flags & NOTE_QUAL_MASK) != 0
            && !(flags & NOTE_PLAYED)
            && LD8(node + oNote_Key) == key) {
            ST8(node, flags | NOTE_PLAYED);
            return true;
        }

        u32 next = LD32(node + oNote_Next);
        if (next == node) {
            next = 0;
            ST32(node + oNote_Next, 0);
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
static struct preserved_pair dispatch_channel_note(u32 chan, u32 in_r4, u32 in_r5) {
    u8  key  = read_target_key(chan);
    u32 head = LD32(chan + oChan_NoteList);

    if (head)
        match_and_flag_note(head, key);

    struct preserved_pair ret = { in_r4, in_r5 };
    return ret;
}

/* snd_dispatchChannelNote_814E758(r1 = channel ptr) -> r4, r5 preserved */
Next snd_dispatchChannelNote_814E758(void) {
    struct preserved_pair saved = dispatch_channel_note(R1, R4, R5);
    R4 = saved.r4;
    R5 = saved.r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_resetVersionAndChargeFlags_814E7A4 ── */
/* Results of the typed flag update: the final values of r2 and r3, plus the
 * loaded charge state (needed to reproduce the CMP's effect on C and V). */
typedef struct {
    u32 r2;
    u32 r3;
    u32 chargeState;
} AiFlagsResult;

/* Clear the two AI flag bytes at +0x16 and +0x1A, then set the low flag
 * bits in the byte at +0x00 from the charge state at +0x18: 0x3 if the
 * charge state is nonzero, else 0xC. */
static AiFlagsResult reset_version_and_charge_flags(u32 aiData) {
    AiFlagsResult result;

    ST8(aiData + 0x16, 0);
    ST8(aiData + 0x1A, 0);

    result.chargeState = LD8(aiData + 0x18);
    if (result.chargeState != 0)
        result.r2 = 3;
    else
        result.r2 = 0xC;

    result.r3 = LD8(aiData) | result.r2;
    ST8(aiData, result.r3);
    return result;
}

/* battle_aiData_resetVersionAndChargeFlags_814E7A4(r1 = aiData) -> r2, r3
 * The original's CMP r2, #0 sets C = 1 and V = 0 (no borrow, no overflow),
 * and the final ORR only changes N and Z. So C ends as 1 and V as 0,
 * and N/Z come from the ORR result. */
Next battle_aiData_resetVersionAndChargeFlags_814E7A4(void) {
    AiFlagsResult result = reset_version_and_charge_flags(R1);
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
typedef struct {
    u32 cursor;
    u32 byte;
} StreamByte;

/* Read the byte at the stream's cursor and advance the cursor by one.
 * The cursor is written back before the byte is loaded; it still points at the byte read. */
static StreamByte stream_read_next_byte(u32 stream) {
    StreamByte result;
    result.cursor = LD32(stream + STREAM_CURSOR_OFFSET);
    ST32(stream + STREAM_CURSOR_OFFSET, result.cursor + 1);
    result.byte = LD8(result.cursor);
    return result;
}

/* streamReadNextByte_814E7C0(r1 = stream) -> r2 = old cursor, r3 = byte */
Next streamReadNextByte_814E7C0(void) {
    StreamByte result = stream_read_next_byte(R1);
    R2 = result.cursor;
    R3 = result.byte;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_processStreamByte_814E7CC ── */
typedef struct { u32 streamCursor, streamByte; } call_streamReadNextByte_814E7C0_result;
/* register form: generated wrapper: streamReadNextByte_814E7C0 has no typed C interface yet */
static inline call_streamReadNextByte_814E7C0_result call_streamReadNextByte_814E7C0(u32 r1) {
    R1 = r1;
    GUEST_CALL(streamReadNextByte_814E7C0);
    return (call_streamReadNextByte_814E7C0_result){ R2, R3 };
}

typedef struct { u32 beastOutMask, objectFlags; bool z, n, c, v; } call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result;
/* register form: generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 has no typed C interface yet */
static inline call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result call_battle_aiData_resetVersionAndChargeFlags_814E7A4(u32 r1) {
    R1 = r1;
    GUEST_CALL(battle_aiData_resetVersionAndChargeFlags_814E7A4);
    return (call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Read the chip lockout timer and reset version and charge flags if it is zero. */
static void battle_aiData_processStreamByte(AIData *aiData, u32 aiDataAddress) {
    u32 lockoutTimer = call_streamReadNextByte_814E7C0(aiDataAddress).streamByte;
    aiData->ChipLockoutTimer = lockoutTimer;
    if (lockoutTimer == 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4(aiDataAddress);
}

Next battle_aiData_processStreamByte_814E7CC(void) {
    u32 returnAddress = LR;
    battle_aiData_processStreamByte(G(AIData, R1), R1);
    R12 = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_readNextByteIntoVersion_814E7E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 cursor, value; } call_streamReadNextByte_814E7C0_result_battle_aiData_readNextByteIntoVersion_814E7E0;
/* register form: generated wrapper: streamReadNextByte_814E7C0 has no typed C interface yet */
static inline call_streamReadNextByte_814E7C0_result_battle_aiData_readNextByteIntoVersion_814E7E0 call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(u32 r1) {
    R1 = r1;
    GUEST_CALL(streamReadNextByte_814E7C0);
    return (call_streamReadNextByte_814E7C0_result_battle_aiData_readNextByteIntoVersion_814E7E0){ R2, R3 };
}

typedef struct { u32 flags, beast_out_mask; bool z, n, c, v; } call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result_battle_aiData_readNextByteIntoVersion_814E7E0;
/* register form: generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 has no typed C interface yet */
static inline call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result_battle_aiData_readNextByteIntoVersion_814E7E0 call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(u32 r1) {
    R1 = r1;
    GUEST_CALL(battle_aiData_resetVersionAndChargeFlags_814E7A4);
    return (call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result_battle_aiData_readNextByteIntoVersion_814E7E0){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Read the AI version from the stream. A zero version also resets charge flags. */
static u32 read_next_byte_into_version(AIData *ai_data, u32 ai_data_addr, u32 return_addr) {
    u32 version = call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(ai_data_addr).value;

    ai_data->Version_17 = version;
    if (version == 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(ai_data_addr);

    return return_addr;
}

/* battle_aiData_readNextByteIntoVersion_814E7E0(r1 = ai_data, lr = return address) -> r12 */
Next battle_aiData_readNextByteIntoVersion_814E7E0(void) {
    R12 = read_next_byte_into_version(G(AIData, R1), R1, LR);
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
    const u32 *base_values = G(u32, A_byte_81C055C);
    u32 slot  = packed & 0xFu;
    u32 shift = packed >> 4;
    return base_values[slot] >> shift;
}

static u32 interp_blend(const u32 *sound_header, u32 raw_index, u32 raw_blend) {
    const u8 *packed_samples = G(u8, A_audioInterpSampleTable_81C04A8);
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

/* ── battle_smashFx_SetParams_814E87C ── */
/* Tag word that marks a smash effect object ("Smsh" as bytes 53 6D 73 68). */
#define SMASHFX_TAG 0x68736D53u

/* Registers the caller reads back: r1 = truncated value, r2 = object, r3 = tag word. */
typedef struct {
    u32 value;
    u32 object;
    u32 tag;
} SmashFxSetParamsResult;

/* If the object at `object` carries the smash tag, store `value` (truncated to 16 bits)
 * at +0x24 and +0x26, and set +0x28 to 0x100. Otherwise leave the object untouched. */
static SmashFxSetParamsResult battle_smashFx_SetParams(u32 object, u32 value_arg) {
    u16 value = value_arg;
    u32 tag = LD32(object + 0x34);
    SmashFxSetParamsResult result;

    if (tag == SMASHFX_TAG) {
        ST16(object + 0x26, value);
        ST16(object + 0x24, value);
        ST16(object + 0x28, 0x100);
    }

    result.value = value;
    result.object = object;
    result.tag = tag;
    return result;
}

/* battle_smashFx_SetParams_814E87C(r0 = object, r1 = value) -> r1, r2, r3 */
Next battle_smashFx_SetParams_814E87C(void) {
    SmashFxSetParamsResult res = battle_smashFx_SetParams(R0, R1);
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
    u32 slot = A_gMPlayTable + track_index * 12;
    u32 track = LD32(slot);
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
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_mplay_trackHandler_814ECB4_result_sound_mplayStop;
/* register form: generated wrapper: mplay_trackHandler_814ECB4 has no typed C interface yet */
static inline call_mplay_trackHandler_814ECB4_result_sound_mplayStop call_mplay_trackHandler_814ECB4_sound_mplayStop(u32 r0, u32 r4) {
    R0 = r0;
    R4 = r4;
    GUEST_CALL(mplay_trackHandler_814ECB4);
    return (call_mplay_trackHandler_814ECB4_result_sound_mplayStop){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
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
static MPlayStopLeftovers mplay_stop(u32 player, u32 entry_r2) {
    MPlayStopLeftovers left;
    u32 ident = LD32(player + MPLAY_IDENT_FIELD);

    left.r1 = ident;
    left.r2 = entry_r2;
    if (ident != MPLAY_IDENT)
        return left;

    /* lock the player while its tracks are being changed */
    ST32(player + MPLAY_IDENT_FIELD, ident + 1);

    s32 remaining = LD8(player + MPLAY_TRACK_COUNT);
    u32 track = LD32(player + MPLAY_TRACKS);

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

    ST32(player + MPLAY_IDENT_FIELD, MPLAY_IDENT);
    return left;
}

/* sound_mplayStop(r0 = music player) -> r1, r2; r4 is preserved */
Next sound_mplayStop(void) {
    u32 saved_r4 = R4; /* the track handler call takes the track pointer in r4 */
    MPlayStopLeftovers left = mplay_stop(R0, R2);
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
static void init_cgb_sound(u32 sound_buf) {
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
    u32 state_ptr = LD32(A_byte_3007FF0);
    u32 tag = LD32(state_ptr);
    if (tag != 0x68736D53)
        return;

    /* Temporarily bump tag to guard against re-entry while patching */
    ST32(state_ptr, tag + 1);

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
    ST32(state_ptr + 0x1C, sound_buf);
    ST32(state_ptr + 0x28, (A_CgbSound | 1));
    ST32(state_ptr + 0x2C, (A_soundStartChannel_814F44C | 1));
    ST32(state_ptr + 0x30, (A_battle_calcPanelScreenCoord_814F3A4 | 1));
    ST8(state_ptr + 0x0C, 0);

    /* Zero-fill the 256-byte buffer (64 × 32-bit, fixed source/dest) */
    cpu_set_fill_zero(sound_buf, 0x05000040);

    /* Stamp channel-pattern identification bytes into the buffer */
    ST8(sound_buf + 0x01, 1);
    ST8(sound_buf + 0x1C, 0x11);
    ST8(sound_buf + 0x41, 2);
    ST8(sound_buf + 0x5C, 0x22);
    ST8(sound_buf + 0x81, 3);
    ST8(sound_buf + 0x9C, 0x44);
    ST8(sound_buf + 0xC1, 4);
    ST8(sound_buf + 0xDC, 0x88);

    /* Restore original tag (undo the temporary bump) */
    ST32(state_ptr, tag);
}

/* cgbSoundInit_814EB84(r0 = CGB sound buffer) -> r2, r3 (r4/r5/r6 preserved by push/pop).
 * Mismatch path: r2=0, r3=NR50 address (set by adapter before the call).
 * Match path:    r2/r3 left behind by SWI_CpuSet inside the typed function. */
Next cgbSoundInit_814EB84(void) {
    R2 = 0;
    R3 = A_ControlStereo_Volume_Enable_NR50_NR51_;
    init_cgb_sound(R0);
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
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_mplay_trackHandler_814ECB4_result;
/* register form: generated wrapper: mplay_trackHandler_814ECB4 has no typed C interface yet */
static inline call_mplay_trackHandler_814ECB4_result call_mplay_trackHandler_814ECB4(u32 r0, u32 r4) {
    R0 = r0;
    R4 = r4;
    GUEST_CALL(mplay_trackHandler_814ECB4);
    return (call_mplay_trackHandler_814ECB4_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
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
static u32 mplay_link_player(u32 player, u32 tracks, u32 count_raw, u32 r4_in) {
    u32 count = (count_raw << 24) >> 24;    /* the count arrives as a byte */
    u32 driver;
    u32 pending;

    if (count == 0)
        return r4_in;                       /* nothing to link */
    if (count > MPLAY_MAX_TRACKS)
        count = MPLAY_MAX_TRACKS;

    driver = LD32(MPLAY_DRIVER_PTR);
    if (LD32(driver) != MPLAY_TAG)
        return r4_in;                       /* driver not initialised */

    /* Claim the driver while linking (tag word + 1). */
    ST32(driver, LD32(driver) + 1);

    /* Initialise the player's track structures. The callee is entered with
     * the track count in r4 and preserves r4-r7, so the locals below still
     * describe this player afterwards. Its r8-r12 results stay in the guest
     * registers, which is where the original leaves them too. */
    (void)call_mplay_trackHandler_814ECB4(player, count);

    ST32(player + 0x2C, tracks);            /* track list base */
    ST8(player + 8, count);                 /* active track count */
    ST32(player + 4, 0x80000000u);          /* player status word */

    /* Clear the first byte of every track slot. */
    while (count != 0) {
        ST8(tracks, 0);
        tracks += MPLAY_TRACK_SIZE;
        count--;
    }

    /* If the driver still holds a queued player, hand its saved state to
     * the new player before dropping it. */
    pending = LD32(driver + 0x20);
    if (pending != 0) {
        ST32(player + 0x38, pending);
        ST32(player + 0x3C, LD32(driver + 0x24));
        ST32(driver + 0x20, 0);
    }

    /* Hook the player into the driver: it becomes the queued player,
     * MPlayMain takes over as the driver's tick routine, and the tag word
     * is restored both in the driver and in the player. */
    ST32(driver + 0x24, player);
    ST32(driver + 0x20, A_MPlayMain + 1);
    ST32(driver, MPLAY_TAG);
    ST32(player + 0x34, MPLAY_TAG);

    return r4_in;
}

/* Thin adapter: r4 passes through unchanged (the original pops it back),
 * r5-r7 are never modified, and r8-r12 are left behind by the wrapper's
 * call exactly as the original leaves them. */
Next mplay_initPlayer(void) {
    R4 = mplay_link_player(R0, R1, R2, R4);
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
static bool channel_is_busy(u32 ch) {
    if (LD32(ch + SND_CH_ROM_PTR) != 0 &&
        (LD8(LD32(ch + SND_CH_SLOTS)) & 0x40) != 0)
        return true;
    return LD16(ch + SND_CH_HOLD) != 0 && (s32)LD32(ch + SND_CH_HOLD) >= 0;
}

static SoundSetupResult sound_814F104_body(u32 ch, u32 rom, u32 entry_r2, u32 entry_r7,
                                           u32 entry_r8, u32 r9, u32 r11, u32 r12) {
    SoundSetupResult out;
    StopRegs regs;
    u32 romLimit, pri, count, channels, slot, index, gate;

    /* The original pops these back on every path. */
    out.r7 = entry_r7;
    out.r8 = entry_r8;

    /* Channel not set up: leave it alone. Flags compare the state word with the magic. */
    if (LD32(ch + SND_CH_STATE) != SND_STATE_MAGIC) {
        out.r1 = LD32(ch + SND_CH_STATE);
        out.r2 = entry_r2;
        out.flag_a = out.r1;
        out.flag_b = SND_STATE_MAGIC;
        return out;
    }

    /* Bump the state while working; the magic is stored back at the end. */
    ST32(ch + SND_CH_STATE, SND_STATE_MAGIC + 1);

    romLimit = LD8(rom + oRomStructLike81B820C_Unk_02);
    pri = LD8(ch + SND_CH_PRIORITY);

    /* A busy channel keeps its current setup if its priority is above the rom limit. */
    if (LD8(ch + SND_CH_ACTIVE) != 0 && channel_is_busy(ch) && pri > romLimit) {
        ST32(ch + SND_CH_STATE, SND_STATE_MAGIC);
        out.r1 = pri;
        out.r2 = romLimit;
        out.flag_a = pri;
        out.flag_b = romLimit;
        return out;
    }

    /* Reset the channel from the rom descriptor. */
    ST32(ch + SND_CH_HOLD, 0);
    ST32(ch + SND_CH_ROM_PTR, rom);
    ST32(ch + SND_CH_TABLE, LD32(rom + oRomStructLike81B820C_UnkPtr_04));
    ST8(ch + SND_CH_PRIORITY, romLimit);
    ST32(ch + 0x0C, 0);
    ST16(ch + 0x1C, 0x96);
    ST16(ch + 0x20, 0x96);
    ST16(ch + 0x1E, 0x96 + 0x6A);
    ST16(ch + 0x22, 0);
    ST16(ch + 0x24, 0);

    /* Stop each slot. The first pass also points it at the rom's table entry. */
    slot = LD32(ch + SND_CH_SLOTS);
    count = LD8(rom + oRomStructLike81B820C_NumToProcess);
    channels = LD8(ch + SND_CH_CHANNEL_COUNT);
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

    ST32(ch + SND_CH_STATE, SND_STATE_MAGIC);
    out.r2 = regs.r2;
    return out;
}

Next sound_814F104(void) {
    SoundSetupResult res = sound_814F104_body(R0, R1, R2, R7, R8, R9, R11, R12);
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
static u32 stop_music_player(u32 player, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 ident = LD32(player + MUSIC_PLAYER_IDENT);
    if (ident != MUSIC_PLAYER_ID)
        return ident;

    ST32(player + MUSIC_PLAYER_IDENT, ident + 1);
    ST32(player + MUSIC_PLAYER_STATUS,
         LD32(player + MUSIC_PLAYER_STATUS) | MUSIC_PLAYER_STOPPED);

    s32 tracksLeft = LD8(player + MUSIC_PLAYER_TRACKS);
    u32 track = LD32(player + MUSIC_PLAYER_TRACK_PTR);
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

    ST32(player + MUSIC_PLAYER_IDENT, MUSIC_PLAYER_ID);
    return r1;
}

/* sound_musicPlayerSetStopFlag_814F1E8(r0 = music player) */
Next sound_musicPlayerSetStopFlag_814F1E8(void) {
    R1 = stop_music_player(R0, R2, R7, R8, R9, R11, R12);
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

static SoundFadeResult tick_sound_fade(u32 player, u32 initialMask,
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

    u16 interval = LD16(player + 0x24);
    SoundFadeResult result = {
        returnAddress, interval, initialMask, initialCounter, 0, false
    };

    if (interval == 0)
        return result;

    u16 ticksLeft = LD16(player + 0x26) - 1;
    ST16(player + 0x26, ticksLeft);
    result.mask = 0xFFFF;
    result.counter = ticksLeft;
    result.ticksLeft = ticksLeft;
    if (ticksLeft != 0)
        return result;

    ST16(player + 0x26, interval);
    u16 fade = LD16(player + 0x28);
    result.value = fade;

    if (fade & FADE_IN) {
        fade += FADE_STEP;
        ST16(player + 0x28, fade);

        /* End the fade-in at full volume. */
        if (fade >= FADE_FULL) {
            ST16(player + 0x28, FADE_FULL);
            ST16(player + 0x24, 0);
        }
    } else {
        fade -= FADE_STEP;
        ST16(player + 0x28, fade);

        if ((s16)fade <= 0) {
            /* Stop every channel when the fade-out reaches silence. */
            u32 count = LD8(player + 8);
            u32 bank = LD32(player + 0x2C);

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

                if (!(LD16(player + 0x28) & FADE_KEEP_BANKS))
                    ST8(bank, 0);
            }

            R4 = saved4;
            R5 = saved5;
            R6 = saved6;
            R7 = saved7;

            /* A temporary fade preserves the player's active bank bits. */
            fade = LD16(player + 0x28);
            if (fade & FADE_KEEP_BANKS) {
                result.value = 0x80000000u;
                ST32(player + 4, LD32(player + 4) | 0x80000000u);
            } else {
                result.value = fade;
                ST32(player + 4, 0x80000000u);
            }

            ST16(player + 0x24, 0);
            result.stopped = true;
            return result;
        }
    }

    /* Apply the new volume to each active bank. */
    u32 count = LD8(player + 8);
    u32 bank = LD32(player + 0x2C);

    if (count != 0) {
        result.mask = BANK_UPDATE_VOLUME;
        result.counter = BANK_ACTIVE;

        for (; count != 0; --count, bank += BANK_SIZE) {
            u8 status = LD8(bank);
            result.value = status;

            if (status & BANK_ACTIVE) {
                ST8(bank + 0x13, LD16(player + 0x28) >> 2);
                ST8(bank, status | BANK_UPDATE_VOLUME);
            }
        }
    }

    return result;
}

Next sound_main_tickFadesAndStopBank_814F228(void) {
    SoundFadeResult result = tick_sound_fade(R0, R2, R3, R7, R8, R9, R11, R12, LR);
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
 * TRACK_* offsets from the existing part are kept. */

#define TRACK_FLAGS            0x00  /* bit 0: volume dirty, bit 2: pitch dirty */
#define TRACK_FLAG_VOLUME      0x01
#define TRACK_FLAG_PITCH       0x04
#define TRACK_PITCH_OUT_HI     0x08
#define TRACK_PITCH_OUT_LO     0x09
#define TRACK_PITCH_OCT_HI     0x0A  /* signed */
#define TRACK_PITCH_OCT_LO     0x0B  /* signed */
#define TRACK_PITCH_BASE       0x0C  /* signed */
#define TRACK_PITCH_FINE       0x0D  /* unsigned */
#define TRACK_PITCH_MOD_DEPTH  0x0E  /* signed */
#define TRACK_PITCH_MOD_VALUE  0x0F  /* unsigned */
#define TRACK_LEFT_VOL_OUT     0x10
#define TRACK_RIGHT_VOL_OUT    0x11
#define TRACK_VOLUME_A         0x12  /* unsigned */
#define TRACK_VOLUME_B         0x13  /* unsigned */
#define TRACK_PAN_BASE         0x14  /* signed, counted twice */
#define TRACK_PAN_TRIM         0x15  /* signed */
#define TRACK_EXTRA            0x16  /* signed; used by mode checks below */
#define TRACK_MODE             0x18  /* 0, 1 or 2 */

/* Values the caller reads back: the pitch (or the flag byte when pitch is not dirty),
 * the flag byte, and the carry flag. */
typedef struct {
    u32 pitch_or_flags;
    u32 flags;
    u32 carry;   /* 0 or 1; the adapter sets C from it with CMP(carry, 1) */
} NoteUpdate;

/* Pan from the pan fields, clamped to -128..127. */
static s32 note_pan(u32 track, u8 mode) {
    s32 pan = LDS8(track + TRACK_PAN_BASE) * 2
            + LDS8(track + TRACK_PAN_TRIM);
    if (mode == 2)
        pan += LDS8(track + TRACK_EXTRA);
    if (pan < -0x80)
        return -0x80;
    if (pan > 0x7F)
        return 0x7F;
    return pan;
}

/* Left and right volumes: the volume split by the pan position. */
static void store_stereo_volume(u32 track, s32 pan, u32 volume) {
    ST8(track + TRACK_LEFT_VOL_OUT,  ((pan + 0x80) * volume) >> 8);
    ST8(track + TRACK_RIGHT_VOL_OUT, ((0x7F - pan) * volume) >> 8);
}

/* Pitch from the base, the modulation term, the octave terms and the fine term. */
static s32 note_pitch(u32 track, u8 mode) {
    s32 modulation = LD8(track + TRACK_PITCH_MOD_VALUE)
                   * LDS8(track + TRACK_PITCH_MOD_DEPTH);
    s32 pitch = (LDS8(track + TRACK_PITCH_BASE) + modulation) * 4;
    pitch += (s32)LDS8(track + TRACK_PITCH_OCT_HI) * 0x100;
    pitch += (s32)LDS8(track + TRACK_PITCH_OCT_LO) * 0x100;
    pitch += LD8(track + TRACK_PITCH_FINE);
    if (mode == 0)
        pitch += LDS8(track + TRACK_EXTRA) * 0x10;
    return pitch;
}

static NoteUpdate apply_pitch_and_volume(u32 track) {
    NoteUpdate out;
    u8 flags = LD8(track + TRACK_FLAGS);
    u8 mode = LD8(track + TRACK_MODE);

    if (flags & TRACK_FLAG_VOLUME) {
        u32 volume = (LD8(track + TRACK_VOLUME_A) * LD8(track + TRACK_VOLUME_B)) >> 5;
        if (mode == 1)
            volume = ((LDS8(track + TRACK_EXTRA) + 0x80) * volume) >> 7;
        store_stereo_volume(track, note_pan(track, mode), volume);
    }

    if (flags & TRACK_FLAG_PITCH) {
        s32 pitch = note_pitch(track, mode);
        ST8(track + TRACK_PITCH_OUT_HI, pitch >> 8);
        ST8(track + TRACK_PITCH_OUT_LO, pitch);
        out.pitch_or_flags = pitch;
        out.carry = ((u32)pitch >> 7) & 1;  /* asr #8 leaves bit 7 in C */
    } else {
        out.pitch_or_flags = flags;
        out.carry = 1;                      /* last compare was 0 vs 0 */
    }

    ST8(track + TRACK_FLAGS, flags & 0xFA); /* clear the dirty bits */
    out.flags = flags;
    return out;
}

Next m4a_plyNote_applyPitchAndVolume_814F2F0(void) {
    NoteUpdate res = apply_pitch_and_volume(R1);
    R2 = R1;
    R1 = res.pitch_or_flags;
    R3 = res.flags;
    R0 = LR;                                /* the original pops its return address into r0 */
    SET_FLAGS_CMP(res.carry, 1);            /* sets C (and V = 0) */
    SET_FLAGS_NZ(res.flags & 0xFA);         /* the last flag-setting op is the AND */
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
#define TABLE_S16     A_mplayNotePitchBendPool_81C0628   /* s16 value pool       */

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

        res.r0  = LD8(TABLE_SIMPLE + idx);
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
    u32 pk_a = LD8(TABLE_PACKED + idx);
    s32 va   = LDS16(TABLE_S16 + ((pk_a & 0xF) << 1));
    va = va >> (pk_a >> 4);

    /* Decode packed entry at idx+1 → s32 value_b */
    u32 pk_b = LD8(TABLE_PACKED + idx + 1);
    s32 vb   = LDS16(TABLE_S16 + ((pk_b & 0xF) << 1));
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
struct SoundChanResult {
    u32 trigger_addr; /* address of the last byte written (the trigger/consecutive register) */
    u32 add_a;        /* SET_FLAGS_ADD operands that reproduce the original exit flags        */
    u32 add_b;
};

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
static struct SoundChanResult configure_channel(u32 channel) {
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
/* soundChannel_tickPanVolume_814F4A0: per-tick update of one sound channel's pan / volume / mute bytes.
 *
 * inputs:  r0 = channel struct pointer
 * outputs: r2 r3 r4 (preserved; the typed function never touches them)
 * clobbers: r0 r1
 *
 * Reads pan bytes at [+2] and [+3], picks a "mute" byte (0xF0 / 0x0F / 0xFF),
 * stores it at +0x1B, computes avg = (a+b)>>4 and stores at +0xA (clamped to
 * 0xF only on the 0xF0/0x0F path), then writes (vol*avg + 0xF)>>4 at +0x19 and
 * updates +0x1B with (LD8(+0x1B) & LD8(+0x1C)) — the channel mute mask. */
static void sub_814F4A0_impl(u32 channel) {
    u8 a = LD8(channel + 2);
    u8 b = LD8(channel + 3);

    u8 mute;
    u32 avg;

    if (b > a) {
        /* av < bv branch (loc_814F4C0): compare (b>>1) against a */
        if ((b >> 1) >= a) {
            mute = 0xF0;
            ST8(channel + 0x1B, mute);
            /* loc_814F4DA: recompute, store, possibly clamp */
            avg = (LD8(channel + 2) + LD8(channel + 3)) >> 4;
            ST8(channel + 0xA, avg);
            if (avg > 0xF) {
                avg = 0xF;
                ST8(channel + 0xA, avg);
            }
        } else {
            /* loc_814F4CC (0xFF): store mute, store unclamped avg, no clamp */
            mute = 0xFF;
            ST8(channel + 0x1B, mute);
            avg = (a + b) >> 4;
            ST8(channel + 0xA, avg);
        }
    } else {
        /* av >= bv branch: compare (a>>1) against b */
        if ((a >> 1) >= b) {
            mute = 0x0F;
            ST8(channel + 0x1B, mute);
            /* loc_814F4DA: recompute, store, possibly clamp */
            avg = (LD8(channel + 2) + LD8(channel + 3)) >> 4;
            ST8(channel + 0xA, avg);
            if (avg > 0xF) {
                avg = 0xF;
                ST8(channel + 0xA, avg);
            }
        } else {
            /* loc_814F4CC (0xFF) */
            mute = 0xFF;
            ST8(channel + 0x1B, mute);
            avg = (a + b) >> 4;
            ST8(channel + 0xA, avg);
        }
    }

    /* Scale volume by the stored average: store ((vol*avg)+0xF)>>4 at +0x19,
     * then AND-mask the mute byte with the channel mute flag at +0x1C. */
    u32 ab = LD8(channel + 0xA);
    u32 vol = LD8(channel + 6);
    u32 scaled = ((vol * ab) + 0xF) >> 4;
    ST8(channel + 0x19, scaled);

    u32 cur_mute = LD8(channel + 0x1B);
    u32 mask = LD8(channel + 0x1C);
    ST8(channel + 0x1B, mask & cur_mute);
}

/* Thin adapter. r2/r3/r4 are listed as outputs (preserved); the typed function
 * never touches them, so its presence automatically keeps them unchanged.
 * The original returns no flags or scalar value — just falls off the tail. */
Next soundChannel_tickPanVolume_814F4A0(void) {
    sub_814F4A0_impl(R0);
    RETURN_TO_CALLER();
}

/* ── CgbSound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; } call_soundChannel_tickPanVolume_814F4A0_result;
/* register form: generated wrapper: soundChannel_tickPanVolume_814F4A0 has no typed C interface yet */
static inline call_soundChannel_tickPanVolume_814F4A0_result call_soundChannel_tickPanVolume_814F4A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(soundChannel_tickPanVolume_814F4A0);
    return (call_soundChannel_tickPanVolume_814F4A0_result){ R4 };
}

typedef struct { u32 r1; } call_soundStartChannel_814F44C_result;
/* register form: generated wrapper: soundStartChannel_814F44C has no typed C interface yet */
static inline call_soundStartChannel_814F44C_result call_soundStartChannel_814F44C(u32 r0) {
    R0 = r0;
    GUEST_CALL(soundStartChannel_814F44C);
    return (call_soundStartChannel_814F44C_result){ R1 };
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
    u32 state = LD32(A_byte_3007FF0);
    u32 ftick = LD8(state + 0x0A);

    ftick = (ftick == 0) ? FRAME_RESET : ftick - 1;
    ST8(state + 0x0A, ftick);

    u32 ch_base = LD32(state + 0x1C);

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
        ftick = LD8(state + 0x0A);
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
            r8 = call_soundChannel_tickPanVolume_814F4A0(ptr).r4;

            if (ch == 1) {
                ST8(nr_a, LD8(ptr + CH_SWEEP_PER));
                ST8(nr_extra, (LD32(ptr + CH_WAVE_PTR) << 6) | LD8(ptr + CH_WAVE_ACTIVE));
            } else if (ch == 2) {
                ST8(nr_extra, (LD32(ptr + CH_WAVE_PTR) << 6) | LD8(ptr + CH_WAVE_ACTIVE));
            } else if (ch == 3) {
                u32 wptr = LD32(ptr + CH_WAVE_PTR);
                if (wptr != LD32(ptr + CH_LAST_WAVE)) {
                    ST8(nr_a, r7);
                    u32 ram = A_Channel3WavePatternRAM_2banks___;
                    for (u32 i = 0; i < 16; i++)
                        ST8(ram + i, LD8(wptr + i));
                    ST32(ptr + CH_LAST_WAVE, wptr);
                }
                ST8(nr_a, 0);  /* stop: r5==0 */
                ST8(nr_extra, LD8(ptr + CH_WAVE_ACTIVE));
                if (LD8(ptr + CH_WAVE_ACTIVE) != 0) {
                    ST8(ptr + CH_VOLUME, 0xC0);
                } else {
                    ST8(ptr + CH_VOLUME, 0x80);
                    goto timer_check;
                }
            } else {
                /* ch4 */
                ST8(nr_extra, LD8(ptr + CH_WAVE_ACTIVE));
                ST8(nr_c, LD32(ptr + CH_WAVE_PTR) << 3);
            }

            /* Common post for ch1, ch2, ch4, and ch3 with wave_active!=0 */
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
        if (ctrl & 0x40) {
            /* Trigger set: reload envelope */
            if ((ctrl & 3) != 0) {
                ST8(ptr, ctrl & 0xFC);
                ST8(ptr + CH_TIMER, LD8(ptr + CH_ENV_RELOAD));
                if (LD8(ptr + CH_TIMER) != 0) {
                    ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
                    goto post;
                }
                if (ch != 3)
                    r8 = LD8(ptr + CH_ENV_RELOAD);
                goto post;
            }
        } else {
            /* Trigger clear: skip if timer still running */
            if (LD8(ptr + CH_TIMER) != 0)
                goto post;
            if (ch == 3)
                ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        }

        /* ----- Envelope / length tick ----- */
        r8 = call_soundChannel_tickPanVolume_814F4A0(ptr).r4;
        ctrl = LD8(ptr);
        u32 mode = ctrl & 3;

        if (mode == 0) {
            u32 len = LD8(ptr + CH_LENGTH) - 1;
            ST8(ptr + CH_LENGTH, len);
            if ((s32)((len & 0xFF) << 24) > 0) {
                r8 = LD8(ptr + CH_ENV_RELOAD);
                goto post;
            }
            goto envelope_calc;
        }
        if (mode == 1) {
            r8 = LD8(ptr + CH_ENV_STEP);
            ST8(ptr + CH_LENGTH, r8);
            goto post;
        }
        if (mode == 2) {
            u32 len = LD8(ptr + CH_LENGTH) - 1;
            ST8(ptr + CH_LENGTH, len);
            if ((s32)(len << 24) > LDS8(ptr + CH_ENV_STEP)) {
                r8 = LD8(ptr + CH_ENV_RELOAD);
                goto post;
            }
            if (LD8(ptr + CH_ENV_DIR) == 0) {
                ST8(ptr, LD8(ptr) & 0xFC);
                goto envelope_calc;
            }
            ST8(ptr, LD8(ptr) - 1);
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
            if (ch == 3) {
                r8 = LD8(ptr + CH_ENV_STEP);
                goto post;
            }
            r8 = 8;
            goto post;
        }
        /* mode 3: increment */
        {
            u32 len = LD8(ptr + CH_LENGTH) + 1;
            ST8(ptr + CH_LENGTH, len);
            if ((len & 0xFF) >= LD8(ptr + CH_ENV_PERIOD))
                goto length_expired;
            r8 = LD8(ptr + CH_ENV_DIR);
            goto post;
        }

        /* ----- Envelope calculation (shared tail) ----- */
envelope_calc:
        r8 = (LD8(ptr + CH_TIMER) * LD8(ptr + CH_ENV_PERIOD) + 0xFF) >> 8;
        ST8(ptr + CH_ENV_VOL, r8);
        if ((r8 & 0xFF) == 0) {
            call_soundStartChannel_814F44C(ch);
            ST8(ptr, 0);
            goto flags_clear;
        }
        ST8(ptr, LD8(ptr) | 4);
        ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        if (ch == 3) {
            r8 = 8;
            goto freq_write;
        }
        r8 = 8;
        goto freq_write;

        /* ----- Length expired (shared tail) ----- */
length_expired:
        ctrl = LD8(ptr);
        r8 = ctrl - 1;
        ST8(ptr, r8);
        r8 = LD8(ptr + CH_LEN_RELOAD);
        ST8(ptr + CH_TIMER, r8);
        if ((r8 & 0xFF) == 0) {
            ST8(ptr + CH_ENV_VOL, 0);
            goto freq_write;
        }
        ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        ST8(ptr + CH_ENV_VOL, LD8(ptr + CH_ENV_PERIOD));
        if (ch != 3)
            r8 = LD8(ptr + CH_LEN_RELOAD);
        goto post;

        /* ----- Post: decrement timer, frame-sequencer interlock ----- */
post:
        r8 = LD8(ptr + CH_TIMER) - 1;
        ST8(ptr + CH_TIMER, r8);
        if (ftick != 0)
            goto freq_write;
        ftick = (u32)-1;
        /* frame-tick wrapped: check if timer reached zero */
        if (LD8(ptr + CH_TIMER) != 0) {
            /* one more tick */
            r8 = LD8(ptr + CH_TIMER) - 1;
            ST8(ptr + CH_TIMER, r8);
            goto freq_write;
        }
        if (ch == 3)
            ST8(ptr + CH_FLAGS, LD8(ptr + CH_FLAGS) | 1);
        goto post;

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
                    | ((LD32(ptr + CH_FREQ_SHADOW) >> 8) & 0xFC);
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

static SmashFactorOut object_setSmashFactor_typed(u32 object, u32 value) {
    SmashFactorOut out;
    u16 amount = value;

    u32 kind = LD32(object + OBJ_KIND);
    out.object_ptr = object;
    out.kind_word = kind;

    if (kind != SMASH_MAGIC) {
        /* Not a smash object: nothing is written, the masked value is left for the caller. */
        out.leftover_value = amount;
        return out;
    }

    ST16(object + OBJ_SMASH_VALUE, amount);

    u16 rate = LD16(object + OBJ_SMASH_RATE);
    out.leftover_value = rate;   /* the rate is the last value loaded on this path */

    u32 product = amount * rate;
    s32 scaled = (s32)product >> 8;   /* arithmetic shift, as in the original */
    ST16(object + OBJ_SMASH_RESULT, scaled);

    return out;
}

Next object_setSmashFactor(void) {
    SmashFactorOut out = object_setSmashFactor_typed(R0, R1);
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
static SmashApplyResult smash_apply(u32 state_ptr, u32 mask, u32 tag, u32 r12_in) {
    u32 guard = LD32(state_ptr + 0x34);

    /* Guard mismatch → nothing to do, only the pre-guard shifts are visible. */
    if (guard != SMASH_SENTINEL) {
        SmashApplyResult res;
        res.r1  = mask << 16;
        res.r2  = tag;
        res.r12 = r12_in;
        return res;
    }

    /* Mark the critical section as in-use. */
    ST32(state_ptr + 0x34, guard + 1);

    u32 entry_base = LD32(state_ptr + 0x2C);
    u32 count      = LD8(state_ptr + 0x08);

    /* Zero count: reset sentinel, skip loop. */
    if (count == 0) {
        ST32(state_ptr + 0x34, SMASH_SENTINEL);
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
    ST32(state_ptr + 0x34, SMASH_SENTINEL);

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
    SmashApplyResult res = smash_apply(R0, R1, R2, R12);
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

static EntryUpdateResult apply_value_to_masked_entries(u32 obj, u32 mask_in, u32 value_in) {
    EntryUpdateResult res;
    u32 mask = mask_in & 0xFFFF;
    u32 value = value_in & 0xFFFF;
    u32 guard = LD32(obj + OBJ_GUARD_OFF);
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
    ST32(obj + OBJ_GUARD_OFF, ENTRY_GUARD_MAGIC + 1);

    count = LD8(obj + OBJ_ENTRY_COUNT_OFF);
    entry = LD32(obj + OBJ_ENTRY_BASE_OFF);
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
    ST32(obj + OBJ_GUARD_OFF, ENTRY_GUARD_MAGIC);
    res.r1 = last_read;
    res.r2 = 0;
    res.cmp_lhs = 0;
    res.cmp_rhs = 0;
    return res;
}

/* sub_814FA14(r0 = object, r1 = mask, r2 = value) */
Next sub_814FA14(void) {
    EntryUpdateResult res = apply_value_to_masked_entries(R0, R1, R2);
    R1 = res.r1;
    R2 = res.r2;
    R12 = res.r12;
    R3 = R8;      /* pop {r3-r5} restores the caller's r8 into r3, then mov r8, r3 */
    R0 = LR;      /* pop {r0}; bx r0: the saved return address is returned in r0 */
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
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
static u32 dispatch_ply_xcmd(u32 object, u32 return_lr) {
    u32 script_ptr = LD32(object + 0x40);
    u32 command = LD8(script_ptr);

    /* Advance the script pointer past the command byte. */
    ST32(object + 0x40, script_ptr + 1);

    /* Look up the handler for this command. */
    const u32 *table_entry = &mplayCommandHandlerTable_81C06C0[command];
    u32 handler = *table_entry;

    /* Run the handler with the object as its argument. */
    call_rfu_callFuncByPtr_814DA68(object, handler);

    return return_lr;
}

/* m4a_plyXcmdDispatch_814FD54(r1 = object, lr = return address) */
Next m4a_plyXcmdDispatch_814FD54(void) {
    LR = dispatch_ply_xcmd(R1, LR);
    RETURN_TO_CALLER();
}

/* ── text_ReadNextChar_814FE34 ── */
/* Text stream fields of the object pointed to by r1. */
#define TEXT_STREAM_PTR   0x40  /* obj+0x40: pointer to the next byte of the text stream */
#define TEXT_CURRENT_CHAR 0x1E  /* obj+0x1E: the character most recently read */

/* Read the next byte of the text stream into the current-character field,
 * then advance the stream pointer by one byte. */
static void text_read_next_char(u32 obj) {
    u32 stream = LD32(obj + TEXT_STREAM_PTR);
    u8 ch = LD8(stream);
    ST8(obj + TEXT_CURRENT_CHAR, ch);
    ST32(obj + TEXT_STREAM_PTR, stream + 1);
}

/* text_ReadNextChar_814FE34(r1 = object) -> no results; r0, r2 and flags are clobbered */
Next text_ReadNextChar_814FE34(void) {
    text_read_next_char(R1);
    RETURN_TO_CALLER();
}

/* ── readNextStreamByte_814FE40 ── */
/* Object field offsets used by the byte-stream reader. */
#define OBJ_STREAM_CURSOR   0x40  /* u32 pointer to the next unread byte of the stream */
#define OBJ_STREAM_LAST_BYTE 0x1F /* u8 copy of the most recently read stream byte */

/* Read the byte at the stream cursor into the object's last-byte field,
 * then advance the cursor by one. */
static void read_next_stream_byte(u32 obj) {
    u32 cursor = LD32(obj + OBJ_STREAM_CURSOR);
    u8 value = LD8(cursor);
    ST8(obj + OBJ_STREAM_LAST_BYTE, value);
    ST32(obj + OBJ_STREAM_CURSOR, cursor + 1);
}

/* readNextStreamByte_814FE40(r1 = object) -> no results; clobbers r0, r2 and flags */
Next readNextStreamByte_814FE40(void) {
    read_next_stream_byte(R1);
    RETURN_TO_CALLER();
}
