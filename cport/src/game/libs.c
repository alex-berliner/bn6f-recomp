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
static void init_sio_and_clear_link_state(void) {
    u32 ime = A_InterruptMasterEnableRegister;
    u32 ie  = A_InterruptEnableRegister;

    /* Save IME, mask out bits 6-7 from IE (disable SIO IRQ), restore IME */
    u16 ime_val = LD16(ime);
    ST16(ime, 0);
    ST16(ie, LD16(ie) & 0xFF3F);
    ST16(ime, ime_val);

    /* SIGMD = 0: general-purpose / multi-player data mode */
    ST16(A_SIOModeSelect_GeneralPurposeData, 0);

    /* SIOCTL: write SCER (0x2000), then start transfer by OR-ing SCST|SCCK|SCDT (0x4003) */
    u32 sioctl = A_SIOControlRegister;
    ST16(sioctl, 0x2000);
    ST16(sioctl, LD16(sioctl) | 0x4003);

    /* Stash IME in RAM, disable interrupts, re-enable SIO IRQ (bit 7 of IE), restore IME */
    ime_val = LD16(ime);
    ST16(A_word_2006DFC, ime_val);
    ST16(ime, 0);
    ST16(ie, LD16(ie) | 0x0080);
    ST16(ime, ime_val);

    /* Clear SIO data registers */
    ST16(A_SIOData_Normal_8bitandUARTMode_, 0);
    ST32(A_SIOData0_Parent__Multi_PlayerMode_, 0);
    ST32(A_SIOData0_Parent__Multi_PlayerMode_ + 4, 0);

    /* Zero-fill timer-enable table (614 32-bit words) and comm halfword buffer (2 halfwords) */
    cpu_set_fill_32(A_eTimerEnable200F460, 0x5000266);
    cpu_set_copy_16(A_unk_200F44C, 0x1000002);

    /* Clear per-link software state */
    ST8(A_byte_200F450, 0);
    ST8(A_byte_2006DFE, 0);
    ST8(A_byte_2006E00, 0);
    ST8(A_byte_200F440, 0);
    ST8(A_byte_200F448, 0);
    ST8(A_byte_2006E00 + 1, 0);   /* byte_2006E01 */
    ST16(A_word_2006E02, 0);
    ST16(A_word_2006E04, 0);
}

/* link_initAndClear_8144158() -> () ; no register inputs/outputs beyond preserved callee regs */
Next link_initAndClear_8144158(void) {
    init_sio_and_clear_link_state();
    RETURN_TO_CALLER();
}

/* ── link_initAndReset_8144240 ── */
/* link_initAndReset_8144240: run both steps of the (likely per-frame) update for this
 * subsystem: link_initAndClear_8144158 followed by link_resetHardwareAndClearLinkBuffers_81440D8. Neither takes arguments;
 * whatever the callees leave in r2/r3 is passed through to the caller. */
Next link_initAndReset_8144240(void) {
    GUEST_CALL(link_initAndClear_8144158);
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    RETURN_TO_CALLER();
}

/* ── ereader_updateTimerEnable_8144380 ── */
/* ereader_updateTimerEnable_8144380: update the e-Reader timer-enable flag (eTimerEnable200F460)
 * based on the current SIO mode. When the link port is in the 0x8 mode
 * and the secondary byte_200F462 flag is clear, the flag byte is set to
 * that mode value (0x8); in every other case it is cleared to 0. */
Next ereader_updateTimerEnable_8144380(void) {
    u32 sioMode = LD32(A_SIOControlRegister) & 0xC;
    u32 flagBase = A_eTimerEnable200F460;

    if (sioMode == 0x8 && LD8(flagBase + 2) == 0)
        ST8(flagBase, sioMode);
    else
        ST8(flagBase, 0);

    RETURN_TO_CALLER();
}

/* ── timer_IsEnabled_8144CE0 ── */
/* timer_IsEnabled_8144CE0: return the enabled state of the timer flags at
 * eTimerEnable200F460 (its second byte). */
Next timer_IsEnabled_8144CE0(void) {
    R0 = LD8(A_eTimerEnable200F460 + 1);
    RETURN_TO_CALLER();
}

/* ── rfu_handleVBlank_81453D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7, r8, r12; } call_rfu_syncVBlank_result;
/* register form: generated wrapper: rfu_syncVBlank has no typed C interface yet */
static inline call_rfu_syncVBlank_result call_rfu_syncVBlank(void) {
    GUEST_CALL(rfu_syncVBlank);
    return (call_rfu_syncVBlank_result){ R0, R4, R5, R6, R7, R8, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_fireConnCallbackAndClearState_result;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result call_rfu_fireConnCallbackAndClearState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_reqEndConnection_result;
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
    u16 sync_status = (u16)call_rfu_syncVBlank().r0;

    if (sync_status != 0) {
        call_rfu_fireConnCallbackAndClearState(0xF1, 0);
        call_rfu_reqEndConnection();
    }
}

/* Entry point: returns to the caller saved in LR. */
Next rfu_handleVBlank_81453D4(void) {
    handle_rfu_vblank_connection();
    RETURN_TO_CALLER();
}

/* ── sub_814692C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_rfu_handleVBlank_81453D4_result;
/* register form: generated wrapper: rfu_handleVBlank_81453D4 has no typed C interface yet */
static inline call_rfu_handleVBlank_81453D4_result call_rfu_handleVBlank_81453D4(void) {
    GUEST_CALL(rfu_handleVBlank_81453D4);
    return (call_rfu_handleVBlank_81453D4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* sub_814692C: tail-call trampoline into the RFU VBlank handler.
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

Next sub_814692C(void) {
    call_rfu_handleVBlank_81453D4_result res = run_rfu_vblank(LR);

    R4 = res.r4, R5 = res.r5, R6 = res.r6, R7 = res.r7;
    R8 = res.r8, R9 = res.r9, R10 = res.r10, R11 = res.r11, R12 = res.r12;

    RETURN_TO_CALLER();
}

/* ── library_isCommsBusy_8146BF4 ── */
/* library_isCommsBusy_8146BF4: read the state byte of the object referenced by dword_2010CC0
 * (dword_2010CC0 -> struct; first byte is its state code).
 * R0 = 1 if the state is 0 or 1, else 0. NZ/C/V are left as the original's
 * final CMP + MOV sequence leaves them so callers can branch on the result. */
Next library_isCommsBusy_8146BF4(void) {
    u32 state = LD8(LD32(A_dword_2010CC0));

    SET_FLAGS_CMP(state, 1);
    if (state == 1) {
        R0 = 1;
    } else {
        SET_FLAGS_CMP(state, 0);
        if (state != 0)
            R0 = 0;
        else
            R0 = 1;
    }
    SET_FLAGS_NZ(R0);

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
    u16 saved_ime = LD16(A_InterruptMasterEnableRegister);
    ST16(A_InterruptMasterEnableRegister, 0);

    /* Link-state block: clear 40 bytes, but bit 3 of byte 0 survives the reset. */
    u32 link_state = LD32(A_dword_2010CC4);
    u8 kept_flag = LD8(link_state) & 0x08;
    cpu_set_fill16(0, link_state, 20);
    ST8(LD32(A_dword_2010CC4), kept_flag);

    /* API work block: clear 180 bytes, then re-seed the header fields. */
    cpu_set_fill16(0, LD32(A_dword_2010CC0), 90);
    ST8(LD32(A_dword_2010CC0) + 9, 4);
    ST8(LD32(A_dword_2010CC4) + 6, 0);
    ST8(LD32(A_dword_2010CC0), 0xFF);

    rfu_clear_all_slots();

    ST8(LD32(A_dword_2010CC4) + 9, 0);
    /* Four halfword flags at +0x12..+0x18 of the link-state block
     * (the pointer is re-read every iteration, as the original does). */
    for (u32 i = 0; i < 4; i++)
        ST16(LD32(A_dword_2010CC4) + 0x12 + 2 * i, 0);

    ST16(A_InterruptMasterEnableRegister, saved_ime);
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
/* rfu_setTimerInterrupt(r0, r1): set up the hardware timer used by the
 * wireless library, with the two arguments swapped and the first one
 * truncated to 8 bits before being handed to STWI_init_timer.
 * Whatever STWI_init_timer leaves in r2-r5 is passed through to our caller. */
Next rfu_setTimerInterrupt(void) {
    u32 argA = R0;
    u32 argB = R1;

    R0 = argB;
    R1 = argA & 0xFF;
    GUEST_CALL(STWI_init_timer);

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

/* ── STWI_init_timer ── */
/* STWI_init_timer(r0 = callback slot, r1 = timer id):
 * Install STWI_intr_timer as the handler stored at *r0 and record the timer id
 * in the STWI work area (pSTWIWork). Then enable the timer's IRQ bit in
 * REG_IE, briefly disabling interrupts (REG_IME) around the update so the new
 * bit can't fire mid-write.
 *
 * Results left for the caller:
 *   r2 = REG_IME value as it was before the update
 *   r3 = &REG_IME (InterruptMasterEnableRegister)
 * r4/r5 are clobbered internally but restored, so they stay as they came in. */
Next STWI_init_timer(void) {
    u32 slot = R0;
    u32 timerId = R1;

    /* Hook the timer interrupt handler into the caller's callback slot. */
    ST32(slot, A_STWI_intr_timer | 1);

    /* Save the timer id in the STWI work area. */
    u32 workSlot = A_pSTWIWork;
    u32 work = LD32(workSlot);
    ST8(work + 0xA, timerId);

    /* Turn interrupts off while we update the enable mask. */
    u32 imeReg = A_InterruptMasterEnableRegister;
    u32 savedIme = LD16(imeReg);
    ST16(imeReg, 0);

    /* Set the IRQ enable bit for the selected timer (bit 3 << timer id),
     * keeping any enables that were already requested. */
    u32 ieReg = A_InterruptEnableRegister;
    u32 idByte = LD8(work + 0xA);          /* reread the id just stored */
    u32 timerBit = LSL_REG(8, idByte & 0xFF);
    ST16(ieReg, timerBit | LD16(ieReg));

    /* Restore the previous interrupt master enable state. */
    ST16(imeReg, savedIme);

    R2 = savedIme;
    R3 = imeReg;
    RETURN_TO_CALLER();
}

/* ── STWI_init_Callback_M ── */
/* STWI_init_Callback_M: clear the wireless callback handler (pass NULL to
 * STWI_set_Callback_M) so no more STWI callback is invoked. */
Next STWI_init_Callback_M(void) {
    R0 = 0;
    GUEST_CALL(STWI_set_Callback_M);
    RETURN_TO_CALLER();
}

/* ── STWI_init_Callback_S ── */
/* STWI_init_Callback_S:
 * Registers the default (NULL) callback for the STWI wireless lib and
 * returns to our caller. Equivalent to STWI_set_Callback_S(NULL). */
Next STWI_init_Callback_S(void) {
    R0 = 0;
    GUEST_CALL(STWI_set_Callback_S);
    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_M ── */
/* STWI_set_Callback_M(r0 = callback function pointer):
 * Store the given callback into the STWI work struct's callback slot (offset 0x18),
 * so the wireless library invokes it when a message arrives. */
Next STWI_set_Callback_M(void) {
    u32 stwiWork = LD32(A_pSTWIWork);

    ST32(stwiWork + 0x18, R0);

    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_S ── */
/* STWI_set_Callback_S(r0 = callback function pointer):
 * Register r0 as the "send done" callback in the STWI library's work struct. */
Next STWI_set_Callback_S(void) {
    u32 stwiWork = LD32(A_pSTWIWork);
    ST32(stwiWork + 0x1C, R0); /* oStwiWork_Callback */
    RETURN_TO_CALLER();
}

/* ── STWI_set_Callback_ID ── */
/* STWI_set_Callback_ID(r0 = callback ID):
 * Store the given ID as the STWI (wireless) callback ID in the STWI work
 * struct pointed to by pSTWIWork. */
Next STWI_set_Callback_ID(void) {
    ST32(LD32(A_pSTWIWork) + 0x20, R0);
    RETURN_TO_CALLER();
}

/* ── Sio32IDInit ── */
/* Typed implementation of Sio32IDInit. The GBA serial I/O has to be put into a known state
 * before the link cable handshake, which is what this routine does. */
static void sio32_id_init(void) {
    /* Disable IRQs at the master enable while we reconfigure IE. */
    ST16(A_InterruptMasterEnableRegister, 0);

    /* Clear the multiplayer-SIO IRQ bit (bit 8 << multiplayer_id, with the id read from
     * the save data at pSTWIWork + 0xA) and the generic SIO IRQ bit 0x80 in IE.
     * The original's `lsl r1, r0` by a register gives 0 for a shift of 32 or more; C's
     * << does not (x86 takes the count mod 32), so such an id clears no timer bit here. */
    {
        u32 save_ptr = LD32(A_pSTWIWork);
        u32 shift = LD8(save_ptr + 0xA);
        u32 mask = (shift < 32 ? 8u << shift : 0u) | 0x80u;
        ST16(A_InterruptEnableRegister,
             LD16(A_InterruptEnableRegister) & (u16)~mask);
    }

    /* Re-enable IRQs at the master enable. */
    ST16(A_InterruptMasterEnableRegister, 1);

    /* Put the SIO mode select register into "general-purpose data" mode. */
    ST16(A_SIOModeSelect_GeneralPurposeData, 0);

    /* Program RCNT (InterruptEnableRegister - 0xD8) for multiplayer:
     * write 0x1000 (parent-to-child transfer enable), then OR in 0x4080 (multiplayer
     * mode flag), mirroring the original's read-modify-write sequence. */
    {
        u32 rcnt = (u32)A_InterruptEnableRegister - 0xD8;
        ST16(rcnt, 0x1000);
        ST16(rcnt, LD16(rcnt) | 0x4080);
    }

    /* Zero the 12-byte link ID buffer at byte_2010CD0. The original clears it with
     * SWI_CpuSet using a stack-zero source (count = 3 u32 words); the resulting
     * memory state is identical to writing the zeros directly. */
    ST32((u32)A_byte_2010CD0 + 0, 0);
    ST32((u32)A_byte_2010CD0 + 4, 0);
    ST32((u32)A_byte_2010CD0 + 8, 0);

    /* Acknowledge the SIO interrupt. */
    ST16(A_InterruptRequestFlags_IRQAcknowledge, 0x80);
}

Next Sio32IDInit(void) {
    sio32_id_init();
    RETURN_TO_CALLER();
}

/* ── Sio32IDMain ── */
/* Sio32IDMain (0x0814CD70): the 32-bit multiplayer ID handshake state machine.
 *
 * byte_2010CD0 is a small RAM control block; byte_2010CD1 holds the current
 * stage. r12 is set to that stage on entry and kept as a result (the original
 * never rewrites r12 on any path). r0 is the function's real return value.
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
 * r4/r5/r6/r7 are saved and restored by the prologue/epilogue, so the caller's
 * values survive; only r0 and r12 are real results. The flags are clobbered and
 * callers do not read them. */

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
    u32 r0;     /* partner ID (or 0 for the "busy/wait" paths) */
    u32 state;  /* stage byte as it was on entry (returned in r12) */
} Sio32Result;

/* The handshake, with base = the byte_2010CD0 control block. */
static Sio32Result sio32_id_run(u32 base) {
    u32 state = LD8(base + SIO32_ID_STATE_OFF);   /* captured before any write */
    u32 result;

    if (state == 0) {
        /* First entry: bring the SIO link up and advance the stage byte. */
        ST8(base, 1);
        ST16(A_SIOControlRegister,
             LD16(A_SIOControlRegister) | SIO32_ID_START);
        ST16(A_InterruptMasterEnableRegister, state);       /* mask IME (0) */
        ST16(A_InterruptEnableRegister,
             LD16(A_InterruptEnableRegister) | SIO32_ID_ENABLE);
        ST16(A_InterruptMasterEnableRegister, 1);           /* unmask IME (1) */
        ST8(base + SIO32_ID_STATE_OFF, 1);                  /* advance stage */
        ST8(A_SIOControlRegister,
            (u8)(LD8(A_SIOControlRegister) | SIO32_ID_ENABLE)); /* low-byte pulse */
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
                ST16(A_InterruptMasterEnableRegister, 0);
                ST16(A_SIOControlRegister,
                     LD16(A_SIOControlRegister) | SIO32_ID_ENABLE);
                ST16(A_InterruptMasterEnableRegister, state);
            }
        } else {
            /* Full session finalisation: tear SIO down, restart it in 32-bit
             * mode, ack the IRQ, then re-enable the SIO IRQ under IME. */
            result = 0;
            if (LD16(base + SIO32_ID_MODE_OFF) != SIO32_ID_MODE_FULL &&
                LD16(base + SIO32_ID_SEND_OFF) == 0) {
                ST16(A_InterruptMasterEnableRegister, 0);
                ST16(A_InterruptEnableRegister,
                     LD16(A_InterruptEnableRegister) & SIO32_ID_CLR);
                ST16(A_InterruptMasterEnableRegister, state);
                ST16(A_SIOControlRegister, 0);
                ST16(A_SIOControlRegister, SIO32_ID_PARENT32);
                ST16(A_InterruptRequestFlags_IRQAcknowledge, SIO32_ID_ENABLE);
                ST16(A_SIOControlRegister,
                     LD16(A_SIOControlRegister) | SIO32_ID_MULT32);
                ST16(A_InterruptMasterEnableRegister, 0);
                ST16(A_InterruptEnableRegister,
                     LD16(A_InterruptEnableRegister) | SIO32_ID_ENABLE);
                ST16(A_InterruptMasterEnableRegister, state);
            }
        }
    } else {
        /* Idle stage: just report the partner slot. */
        result = LD16(base + SIO32_ID_PARTNER_OFF);
    }

    Sio32Result out;
    out.r0    = result;
    out.state = state;
    return out;
}

/* Sio32IDMain() -> r0 = result, r12 = original stage byte. */
Next Sio32IDMain(void) {
    Sio32Result out = sio32_id_run(A_byte_2010CD0);
    R0  = out.r0;
    R12 = out.state;
    RETURN_TO_CALLER();
}

/* ── Sio32IDIntr ── */
/* Sio32IDIntr -- SIO32 multiplayer ID interrupt: examine the data the other
 * GBA just sent, advance the link-local negotiation state, and put our
 * outbound word plus the next receive mask into SIODATA0. The parent (slot
 * 1) additionally waits a bit and re-arms the SIO start bit when its peer
 * still hasn't finished responding.
 *
 *   inputs:  lr
 *   outputs: nz c v r4 r5
 *   clobbers: r0 r1 r2 r3
 *   preserved: r4 r5
 */
Next Sio32IDIntr(void) {
    u32 r4_save = R4;
    u32 r5_save = R5;

    /* THUMB LSL-by-register: shift count comes from the low 8 bits;
     * counts >= 32 produce 0. */
    #define LSLR32(x, n) ((u32)(((n) & 0xFFu) < 32u ? ((x) << ((n) & 31u)) : 0u))

    u32 sio_data0 = LD32(A_SIOData0_Parent__Multi_PlayerMode_);
    u32 r4 = A_byte_2010CD0;
    u32 slot_id = LD8(r4);

    /* Non-parent slot isn't the one that starts transfers -- clear START. */
    if (slot_id != 1) {
        u32 ctrl = LD16(A_SIOControlRegister);
        ST16(A_SIOControlRegister, ctrl | 0x80);
    }

    /* Pull this slot's 16-bit word and the partner's 16-bit word out of the
     * packed 32-bit SIODATA0 register. */
    u32 rx_mine = LSLR32(sio_data0, slot_id << 4) >> 16;
    u32 r5      = LSLR32(sio_data0, (1u - slot_id) << 4) >> 16;

    u32 done_flag = LD16(r4 + 0xA);
    SET_FLAGS_CMP(done_flag, 0);
    if (done_flag == 0) {
        u32 expected_rx = LD16(r4 + 6);
        SET_FLAGS_CMP(rx_mine, expected_rx);
        if (rx_mine != expected_rx) {
            /* Mismatch on this attempt -- store zero (the ldrh/0 result
             * that's still in r0) into the state counter. */
            ST16(r4 + 2, done_flag);
        } else {
            u32 state = LD16(r4 + 2);
            SET_FLAGS_CMP(state, 3);
            if (state > 3) {
                /* Done with the negotiation dance -- remember what the
                 * partner last sent us so the caller can see it. */
                ST16(r4 + 0xA, r5);
            } else {
                u32 mask_tx = (u16)~LD16(r4 + 4);
                SET_FLAGS_CMP(rx_mine, mask_tx);
                if (rx_mine == mask_tx) {
                    u32 mask_rx = (u16)~expected_rx;
                    SET_FLAGS_CMP(r5, mask_rx);
                    if (r5 == mask_rx) {
                        ST16(r4 + 2, state + 1);
                    }
                }
            }
        }
    }

    /* Schedule the next round's expected partner ID and the receive mask. */
    u32 state_now = LD16(r4 + 2);
    SET_FLAGS_CMP(state_now, 3);
    u32 new_tx;
    if (state_now <= 3) {
        new_tx = LD16(A_LibInfoText_aNintendosio32i + (state_now << 1));
    } else {
        new_tx = 0x8001;
    }
    ST16(r4 + 4, new_tx);
    ST16(r4 + 6, (u16)~r5);

    /* Repack both 16-bit halves back into SIODATA0. */
    {
        u32 sid     = LD8(r4);
        u32 tx_word = LD16(r4 + 4);
        u32 rx_word = LD16(r4 + 6);
        u32 hi = LSLR32(tx_word, (1u - sid) << 4);
        u32 lo = LSLR32(rx_word, sid << 4);
        ST32(A_SIOData0_Parent__Multi_PlayerMode_, hi + lo);
    }

    /* Parent only: settle wait, then re-arm the SIO start bit if the peer
     * hasn't finished yet. */
    u32 s = LD8(r4);
    SET_FLAGS_CMP(s, 1);
    if (s == 1) {
        u32 st = LD16(r4 + 2);
        SET_FLAGS_CMP(st, 0);
        u32 do_delay = (st != 0);
        if (!do_delay) {
            SET_FLAGS_CMP(r5, 0x494E);
            if (r5 == 0x494E) do_delay = 1;
        }
        if (do_delay) {
            for (u32 i = 0; i <= 0x257u; i++) {}
            u32 df = LD16(r4 + 0xA);
            SET_FLAGS_CMP(df, 0);
            if (df == 0) {
                u32 ctrl_val = LD16(A_SIOControlRegister);
                u32 val = ctrl_val | 0x80;
                SET_FLAGS_NZ(val);
                ST16(A_SIOControlRegister, val);
            }
        }
    }
    #undef LSLR32

    R4 = r4_save;
    R5 = r5_save;
    RETURN_TO_CALLER();
}

/* ── SWI_CpuFastSet ── */
/* SWI_CpuFastSet(r0 = src, r1 = dest, r2 = length | mode):
 * BIOS call 0xC. Copies or fills words in 8-word bursts.
 *   r2 bit 24 set: fill dest with the word at [src]; otherwise copy.
 * Length (bits 0-20) is rounded up by the BIOS to a multiple of 8 words;
 * both addresses must be 4-byte aligned. */
Next SWI_CpuFastSet(void) {
    swi_call(0xC);
    RETURN_TO_CALLER();
}

/* ── SWI_CpuSet ── */
/* SWI_CpuSet: thin wrapper around BIOS CpuSet (svc 0xB).
 *   r0 = source address (word-aligned for 32-bit transfers, halfword-aligned for 16-bit)
 *   r1 = destination address (same alignment rules)
 *   r2 = length/mode: bits 0-20 = element count, bit 24 = fixed source (fill),
 *        bit 26 = 32-bit transfers when set, 16-bit otherwise.
 * No return value; the result is the data written to the destination.
 * r0 is clobbered by the BIOS; r1-r3 pass through unchanged. */
Next SWI_CpuSet(void) {
    swi_call(0xB);
    RETURN_TO_CALLER();
}

/* ── SWI_Div ── */
/* SWI_Div(r0 = dividend, r1 = divisor):
 * Thin wrapper around the BIOS signed-division call (svc 6). The BIOS itself
 * produces the results: r0 = dividend / divisor, r1 = dividend % divisor
 * (both signed), and r3 = abs(quotient) as an unsigned value. r2 and lr are
 * passed through untouched. */
Next SWI_Div(void) {
    swi_call(6);
    RETURN_TO_CALLER();
}

/* ── libSave_CopyToGamePak ── */
/* libSave_CopyToGamePak(r0 = source, r1 = destination, r2 = byte count):
 * Copy `count` bytes (e.g. save data) to or from Game Pak address space.
 * While doing so, the WS0 field of the Game Pak waitstate control is forced
 * to 3 (the fastest setting) and left that way afterwards. The copy loop is
 * skipped entirely when count == 0. Always returns r3 = -1; r4/r5 (and the
 * waitstate bits above WS0) are preserved. */
Next libSave_CopyToGamePak(void) {
    u32 src = R0;
    u32 dst = R1;
    s32 count = (s32)R2;

    /* Force the Game Pak waitstates to 0b11 while touching the save chip. */
    u32 waitcnt = LD16(A_GamePakWaitstateControl);
    ST16(A_GamePakWaitstateControl, (waitcnt & 0xFFFCu) | 0x3u);

    /* Copy count bytes; the decrement-first structure means count == 0
     * copies nothing. */
    count--;
    if (count != -1) {
        do {
            ST8(dst, LD8(src));
            src++;
            dst++;
        } while (--count != -1);
    }

    R3 = 0xFFFFFFFF;
    RETURN_TO_CALLER();
}

/* ── umul3232H32 ── */
/* umul3232H32(r0, r1): 64-bit unsigned multiply r0 * r1.
 * Returns the high 32 bits of the product in r0; the low 32 bits are also
 * left in r2 and the high bits in r3 (as the original's umull does).
 * The original switches to ARM just to execute the single umull. */
Next umul3232H32(void) {
    u64 product = (u64)R0 * (u64)R1;
    R2 = (u32)product;        /* low word  */
    R3 = (u32)(product >> 32); /* high word */
    R0 = R3;                  /* result: high word */
    RETURN_TO_CALLER();
}

/* ── SoundMainBTM ── */
/* SoundMainBTM(r0 = sound work struct):
 * clear the 64-byte struct at r0 (four STM blocks of {r1-r4}), leaving r0
 * pointing just past it and r1-r3 zeroed. r4 is preserved; r12 receives the
 * incoming r4. Flags come from the final "movs r4, #0" (zero). */
Next SoundMainBTM(void) {
    u32 ptr = R0;

    R12 = R4;   /* saved r4, restored into r4 after the stores */
    R1 = 0;
    R2 = 0;
    R3 = 0;
    /* R4 is momentarily zeroed in the original, then restored from r12;
     * net effect: r4 unchanged. */

    for (u32 off = 0; off < 64; off += 4)
        ST32(ptr + off, 0);
    R0 = ptr + 64;

    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── RealClearChain ── */
/* RealClearChain(r0 = chain node): unlink a node from its doubly linked list.
 *
 * Each node links to its list anchor at +0x2C, to the previous node at +0x30
 * and to the next node at +0x34; the anchor keeps the first node at +0x20.
 * If the node is attached, splice it out (fixing up the head pointer when it
 * was the first entry) and clear its anchor link. If it is not attached
 * (anchor == NULL), leave everything untouched.
 *
 * On return: r3 = the anchor link as read, r2 = the node's old "prev" and
 * r1 = its old "next" (both only written when the node was attached, r1 ends
 * as 0 afterwards). Flags: every path ends with Z set / C set / V clear,
 * i.e. "equal". */
Next RealClearChain(void) {
    R3 = LD32(R0 + 0x2C);               /* the list this node is attached to */

    if (R3 != 0) {
        R1 = LD32(R0 + 0x34);           /* next node in the chain */
        R2 = LD32(R0 + 0x30);           /* previous node in the chain */

        if (R2 != 0)
            ST32(R2 + 0x34, R1);        /* prev->next = next */
        else
            ST32(R3 + 0x20, R1);        /* node was first: update list head */

        if (R1 != 0)
            ST32(R1 + 0x30, R2);        /* next->prev = prev */

        R1 = 0;
        ST32(R0 + 0x2C, 0);             /* mark the node as detached */
    }

    /* Both exit paths leave the flags as if comparing 0 against 0. */
    SET_FLAGS_CMP(0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_814E09C ── */
/* sub_814E09C: convert/copy the 36-word table at off_81C0418 into the buffer
 * whose address arrives in r0. Each word is fetched and then passed through
 * battleObject_validateScriptPointer_814E0B6 (destination pointer in r0, source address in r2, word value in
 * r3; the converted word comes back in r3) before being stored. Like the
 * original, r12 is left holding the return address. */
Next sub_814E09C(void) {
    u32 dest = R0;
    u32 ret = LR;
    u32 src = A_off_81C0418;

    for (s32 count = 0x24; count > 0; count--) {
        u32 word = LD32(src);

        R0 = dest;
        R1 = (u32)count;
        R2 = src;
        R3 = word;
        R12 = ret;
        GUEST_CALL(battleObject_validateScriptPointer_814E0B6);

        ST32(dest, R3);
        dest += 4;
        src += 4;
    }

    R12 = ret;
    RETURN_TO_CALLER();
}

/* ── sub_814E0B4 ── */
/* sub_814E0B4(r0 = arg, r2 = pointer): read the byte at *r2 into r3 and
 * tail-call battleObject_validateScriptPointer_814E0B6, which continues the work with that byte.
 * r0 is passed through untouched; flags and results come from the callee. */
Next sub_814E0B4(void) {
    R3 = LD8(R2);
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
    RETURN_TO_CALLER();
}

/* ── battleObject_validateScriptPointer_814E0B6 ── */
/* battleObject_validateScriptPointer_814E0B6(r0 preserved, r2 = value to check, r3):
 * Range-check r2 and clear r3 when it is not an acceptable address.
 * Always returns with r0 unchanged. Flags reflect the last check performed:
 *   - if r2 has bit 25 set (>= 0x02000000) the check passes untouched and the
 *     flags come from that top-bit shift,
 *   - otherwise r2 is compared against the ROM constant off_81C0418; values
 *     below it fail (r3 = 0, flags from the comparison's MOV after it),
 *   - values at/above it are split on bit 14 (r2 >> 14) before r3 is cleared. */
Next battleObject_validateScriptPointer_814E0B6(void) {
    u32 addr = R2;
    u32 saved_r0 = R0; /* the original pushes/pops r0 around its scratch use */

    /* Top-bit test: anything with bit 25 set is accepted as-is. */
    R0 = addr >> 25;
    SET_FLAGS_NZ(R0);
    cpu.c = (addr >> 24) & 1; /* LSR #25 carry: last bit shifted out */
    if (R0 != 0) {
        R0 = saved_r0;
        RETURN_TO_CALLER();
    }

    /* Below 0x02000000: compare against the ROM constant. */
    {
        u32 limit = A_off_81C0418;
        SET_FLAGS_CMP(addr, limit);
        if (addr < limit) {
            R3 = 0; /* mov r3,#0: N,Z only, C/V still from the CMP */
            SET_FLAGS_NZ(R3);
            R0 = saved_r0;
            RETURN_TO_CALLER();
        }
    }

    /* At/above the constant: shift test on bit 14, then clear r3 unless zero. */
    R0 = addr >> 14;
    SET_FLAGS_NZ(R0);
    cpu.c = (addr >> 13) & 1; /* LSR #14 carry: last bit shifted out */
    if (R0 != 0) {
        R3 = 0; /* mov r3,#0: N,Z only, C/V still from the shift/CMP */
        SET_FLAGS_NZ(R3);
    }
    R0 = saved_r0;
    RETURN_TO_CALLER();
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
/* ply_pend(r1 = pending-entry list):
 * Pop the most recently queued entry and make it the current one. The list
 * header holds a count at offset 2; the queued entries start at offset 0x44
 * (4 bytes each), and the "current" slot is at offset 0x40. An empty list is
 * left untouched (except that r2 still holds the count read from the header).
 * Flags come from the count test on the empty path and from the address
 * addition on the pop path. */
Next ply_pend(void) {
    u32 list = R1;

    R2 = LD8(list + 2);
    if (R2 == 0) {
        /* list empty: nothing to pop, only the count test's flags remain */
        SET_FLAGS_CMP(R2, 0);
        RETURN_TO_CALLER();
    }

    R2 = R2 - 1;
    ST8(list + 2, R2);

    R2 = R2 << 2;
    R3 = list + R2;
    SET_FLAGS_ADD(list, R2);

    R2 = LD32(R3 + 0x44);
    ST32(list + 0x40, R2);

    RETURN_TO_CALLER();
}

/* ── battleObject_updateChipCharge_814E168 ── */
/* battleObject_updateChipCharge_814E168: refresh two halfword fields of the object whose address
 * battleObject_runUpdateRoutineAndAdvancePC_814E0D0 returns in r0. Field +0x1C receives the callee's r3 doubled;
 * field +0x20 receives that doubled value scaled by the halfword at +0x1E
 * (an 8.8 fixed-point multiply: (doubled * scale) >> 8).
 * The original saves its return address into r12 and returns through it,
 * so r12 must end as the incoming lr; the callee preserves r12.
 * Flags come from the final shift: nz from the result, c from the last bit
 * shifted out (bit 7 of the product). The callee's r0/r2/r3 results stay in
 * r0/r2/r3 as the original leaves them. */
Next battleObject_updateChipCharge_814E168(void) {
    R12 = LR;   /* mov r12, lr — the original returns via bx r12 */

    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);

    u32 obj = R0;

    R3 <<= 1;                       /* doubled value from the callee */
    ST16(obj + 0x1C, R3);

    R2 = LD16(obj + 0x1E);          /* fixed-point scale factor */
    u32 product = R3 * R2;
    cpu.c = (product >> 7) & 1;     /* carry out of the lsr #8 */
    R3 = product >> 8;
    SET_FLAGS_NZ(R3);
    ST16(obj + 0x20, R3);

    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C ── */
/* battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(r1 = object, remaining inputs forwarded to battleObject_runUpdateRoutineAndAdvancePC_814E0D0):
 * Runs battleObject_runUpdateRoutineAndAdvancePC_814E0D0, which computes a byte value in r3 from the object state.
 * That byte is written to offset 0xA of the object, and the flag byte at
 * offset 0 gets its 0xC bits forced on (object marked as ...).
 * Returns r2 = 0xC, r3 = updated flag byte; NZ flags come from the ORR.
 * r1 and r12 pass through unchanged (battleObject_runUpdateRoutineAndAdvancePC_814E0D0 preserves both). */
Next battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(void) {
    R12 = LR; /* battleObject_runUpdateRoutineAndAdvancePC_814E0D0 preserves r12; it still holds our return address */

    u32 obj = R1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);

    ST8(obj + 0xA, R3);      /* store the computed byte */

    R2 = 0xC;
    R3 = LD8(obj) | R2;      /* set the 0xC bits in the object's flag byte */
    SET_FLAGS_NZ(R3);
    ST8(obj, R3);

    RETURN_TO_CALLER();
}

/* ── loadNextQueuedParams_814E190 ── */
/* loadNextQueuedParams_814E190(r0 = owner struct, r1 = work struct):
 * Read the next entry index from the byte queue at r1+0x40, then fetch the
 * three words of that 12-byte entry from the table pointed to by r0+0x30.
 * Each word is passed through battleObject_validateScriptPointer_814E0B6 and stored to r1+0x24/0x28/0x2C.
 * Like the original, this uses r12 to hold the return address (mov r12, lr;
 * bx r12), so r12 must be set to the incoming LR before returning. */
Next loadNextQueuedParams_814E190(void) {
    R12 = LR;

    u32 cursor = LD32(R1 + 0x40);
    u32 index = LD8(cursor);          /* queue holds 8-bit entry numbers */
    ST32(R1 + 0x40, cursor + 1);

    u32 entry = LD32(R0 + 0x30) + index * 12;
    R2 = entry;

    R3 = LD32(entry + 0);
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
    ST32(R1 + 0x24, R3);

    R3 = LD32(entry + 4);
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
    ST32(R1 + 0x28, R3);

    R3 = LD32(entry + 8);
    GUEST_CALL(battleObject_validateScriptPointer_814E0B6);
    ST32(R1 + 0x2C, R3);

    RETURN_TO_CALLER();
}

/* ── battleObj_runUpdateAndSetActive_814E1C0 ── */
/* battleObj_runUpdateAndSetActive_814E1C0: run battleObject_runUpdateRoutineAndAdvancePC_814E0D0's update for the object pointer in r1, then
 * store the byte result it leaves in r3 at offset 0x12 and set the low two
 * bits of the object's status byte (marking it active/updated).
 * Returns to the caller; flags come from the final ORR. */
Next battleObj_runUpdateAndSetActive_814E1C0(void) {
    R12 = LR;                    /* the original returns through a saved copy of LR */

    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);

    {
        u32 obj = R1;            /* object pointer, preserved by the callee */

        ST8(obj + 0x12, R3);     /* result byte produced by the call */

        R2 = 3;
        R3 = LD8(obj) | R2;      /* set status bits 0-1 */
        ST8(obj, R3);
        SET_FLAGS_NZ(R3);
    }

    RETURN_TO_CALLER();
}

/* ── sprite_moveYUp64AndMarkDirty_814E1D4 ── */
/* sprite_moveYUp64AndMarkDirty_814E1D4: adjust an object's Y coordinate and mark it as changed.
 * Calls battleObject_runUpdateRoutineAndAdvancePC_814E0D0 to compute a value (R1 = object pointer, R3 = value),
 * stores value - 0x40 (shifted up 64 pixels/units) into the object's
 * field at +0x14, then sets the low two bits of the object's byte at +0x00
 * (its "dirty"/state flags) so the change is picked up.
 * Returns via the saved LR in R12, as the original does with `bx r12`. */
Next sprite_moveYUp64AndMarkDirty_814E1D4(void) {
    R12 = LR;                     /* battleObject_runUpdateRoutineAndAdvancePC_814E0D0 clobbers LR; keep our return address */

    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);      /* R1 = object ptr, R3 = computed value */

    SET_FLAGS_CMP(R3, 0x40);      /* SUBS r3, #0x40 */
    R3 -= 0x40;
    ST8(R1 + 0x14, R3);

    R2 = 3;
    R3 = LD8(R1) | R2;            /* ORR r3, r2 sets N/Z only */
    SET_FLAGS_NZ(R3);
    ST8(R1, R3);

    RETURN_TO_CALLER();
}

/* ── battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 ── */
/* battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8: run the check performed by battleObject_runUpdateRoutineAndAdvancePC_814E0D0, then record its
 * outcome in the state struct whose address is left in r1:
 *   - the status byte returned in r3, biased down by 0x40, is stored
 *     as the result field at offset 0x0E;
 *   - the flag bits 0x0C are set in the header byte at offset 0x00.
 * Returns to the caller through r12, like the original. */
Next battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8(void) {
    R12 = LR; /* the original branches back through r12 */

    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);

    /* store the callee's status byte, biased down by 0x40 */
    u32 result = R3 - 0x40;
    SET_FLAGS_CMP(R3, 0x40); /* SUB r3, #0x40 sets c/v for the caller */
    ST8(R1 + 0xE, result);

    /* set the 0x0C flag bits in the struct's header byte */
    R2 = 0xC;
    u32 header = LD8(R1) | R2;
    SET_FLAGS_NZ(header); /* ORR is the original's last flag-setting op */
    ST8(R1, header);
    R3 = header;

    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutine_814E1FC ── */
/* battleObject_runUpdateRoutine_814E1FC: finish some state update on the structure pointed to by r1.
 * Calls battleObject_runUpdateRoutineAndAdvancePC_814E0D0 (which produces a status byte in r3), stores that byte at
 * [r1+0xF], then sets the 0xC flag bits in the state byte at [r1].
 * Preserves the caller's return address in r12, as the original does. */
Next battleObject_runUpdateRoutine_814E1FC(void) {
    u32 state = R1;

    R12 = LR; /* mov r12, lr: keep the return address across the call */

    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0); /* leaves the new status byte in R3 */

    ST8(state + 0xF, R3);

    R3 = LD8(state) | 0xC;
    R2 = 0xC;
    SET_FLAGS_NZ(R3);
    ST8(state, R3);

    RETURN_TO_CALLER();
}

/* ── battleObject_runChargeTickAndStoreChargeTime_814E210 ── */
/* battleObject_runChargeTickAndStoreChargeTime_814E210: wrapper around battleObject_runUpdateRoutineAndAdvancePC_814E0D0 — calls it, then stores the byte
 * result it leaves in r3 at [r1 + 0x1B]. Everything else (including r0 and
 * the flags left by the callee) passes through unchanged; returns to the
 * caller's original return address, kept in r12 like the original does. */
Next battleObject_runChargeTickAndStoreChargeTime_814E210(void) {
    R12 = LR;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    ST8(R1 + 0x1B, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_markAIDataUnk18AndMarkDirty_814E21C ── */
/* battleObject_markAIDataUnk18AndMarkDirty_814E21C:
 * Calls battleObject_runUpdateRoutineAndAdvancePC_814E0D0 (which fills r1 with a record pointer and r3 with the
 * record's current/new state value), then syncs the state byte at [r1+0x18]:
 * if it differs from r3, the new value is written back and the low nibble of
 * the byte at [r1] is set to 0xF (marking the record as "needs refresh").
 * Flags are left as the last executed flag-setting instruction leaves them:
 * CMP r0, r3 on the equal path, ORR on the update path. */
Next battleObject_markAIDataUnk18AndMarkDirty_814E21C(void) {
    R12 = LR;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);

    R0 = LD8(R1 + 0x18);
    SET_FLAGS_CMP(R0, R3);
    if (R0 != R3) {
        ST8(R1 + 0x18, R3);
        R2 = 0xF;
        R3 = LD8(R1) | R2;
        ST8(R1, R3);
        SET_FLAGS_NZ(R3);
    }
    RETURN_TO_CALLER();
}

/* ── chatbox_PrintBuffer_WriteNextGlyph_814E234 ── */
/* chatbox_PrintBuffer_WriteNextGlyph_814E234: emit one character into the print buffer at r1.
 * Calls battleObject_runUpdateRoutineAndAdvancePC_814E0D0 to fetch the next glyph code (returned in r3),
 * stores the adjusted glyph index (code - 0x40) at [r1+0xC], then sets
 * bits 0x0C of the state byte at [r1] to mark that a glyph was written.
 * Preserves r1 and r12 across the call; returns to the original caller. */
Next chatbox_PrintBuffer_WriteNextGlyph_814E234(void) {
    R12 = LR; /* original return address; handed back unchanged on exit */

    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0); /* -> R3 = glyph code */

    /* SUBS r3, #0x40: adjust the code and keep its carry/overflow flags,
     * since the ORR below only refreshes nz. */
    SET_FLAGS_CMP(R3, 0x40);
    R3 -= 0x40;
    ST8(R1 + 0xC, R3);

    /* set the "glyph written" flag bits in the state byte (r2 = 0xC,
     * as the original writes the constant via r2) */
    R2 = 0xC;
    R3 = LD8(R1) | R2;
    SET_FLAGS_NZ(R3);
    ST8(R1, R3);

    RETURN_TO_CALLER();
}

/* ── sprite_crossfadeColorChannels_814E528 ── */
/* Applies one channel of a color crossfade: multiply the source channel by a
 * fixed-point factor (12.14), then saturate at 0xFF. Only values above 0xFF
 * are clamped, matching the original. */
static u32 fade_channel(u32 channel, u32 factor) {
    u32 result = channel * factor;
    result = (u32)((s32)result >> 14);
    if (result > 0xFF)
        result = 0xFF;
    return result;
}

/* sprite_crossfadeColorChannels_814E528(r4 = destination color struct, r5 = source color struct):
 * Crossfade the two color bytes at [r4+2]/[r4+3] toward the source bytes at
 * [r5+0x10]/[r5+0x11]. The signed byte at [r4+0x14] is the fade position
 * (-0x80..0x7F): the first channel fades in with (0x80 + pos), the second
 * fades out with (0x7F - pos). The byte at [r4+0x12] scales both factors.
 * Leaves r2 = the sign-extended fade position. */
Next sprite_crossfadeColorChannels_814E528(void) {
    u32 weight = LD8(R4 + 0x12);
    u32 pos = (u32)(s8)LD8(R4 + 0x14);

    /* Channel 1 rises as the fade position moves from -0x80 toward +0x7F. */
    ST8(R4 + 2, fade_channel(LD8(R5 + 0x10), (0x80 + pos) * weight));

    /* Channel 2 falls over the same range. */
    ST8(R4 + 3, fade_channel(LD8(R5 + 0x11), (0x7F - pos) * weight));

    R2 = pos;
    RETURN_TO_CALLER();
}

/* ── sub_814E758 ── */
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
            ST8(node, (u8)(flags | NOTE_PLAYED));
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

/* Channel note-dispatch (sub_814E758).  Advances the script stream,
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

/* sub_814E758(r1 = channel ptr) -> r4, r5 preserved */
Next sub_814E758(void) {
    struct preserved_pair saved = dispatch_channel_note(R1, R4, R5);
    R4 = saved.r4;
    R5 = saved.r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_resetVersionAndChargeFlags_814E7A4 ── */
/* battle_aiData_resetVersionAndChargeFlags_814E7A4(r1 = status struct ptr):
 * Clear the two status bytes at +0x16 and +0x1A, then OR a mode flag into
 * byte 0: 0xC if byte +0x18 is zero, 3 otherwise.
 * Leaves r2 = mode flag, r3 = new byte 0.
 * Flags: N/Z from the OR result; the final ORR leaves C and V alone, so
 * they still hold what the "cmp r2, #0" left there (C set, V clear). */
Next battle_aiData_resetVersionAndChargeFlags_814E7A4(void) {
    ST8(R1 + 0x16, 0);
    ST8(R1 + 0x1A, 0);

    u32 delayByte = LD8(R1 + 0x18);
    SET_FLAGS_CMP(delayByte, 0);    /* C=1 (no borrow), V=0, kept by the ORR */

    u32 mode = (delayByte == 0) ? 0xC : 3;

    u32 flags = LD8(R1) | mode;
    ST8(R1, flags);

    R2 = mode;
    R3 = flags;
    SET_FLAGS_NZ(flags);

    RETURN_TO_CALLER();
}

/* ── streamReadNextByte_814E7C0 ── */
/* streamReadNextByte_814E7C0(r1 = stream state):
 * Reads the next byte from a byte stream whose current position is stored at
 * [r1+0x40], then advances the position. Outputs:
 *   r2 = address the byte was read from (position before the increment)
 *   r3 = the byte value itself. */
Next streamReadNextByte_814E7C0(void) {
    u32 stream = R1;
    u32 pos = LD32(stream + 0x40);
    ST32(stream + 0x40, pos + 1);
    R2 = pos;
    R3 = LD8(pos);
    RETURN_TO_CALLER();
}

/* ── battle_aiData_processStreamByte_814E7CC ── */
/* battle_aiData_processStreamByte_814E7CC: tail of a getter/setter pair.
 * Calls streamReadNextByte_814E7C0 (which returns a byte in r3 and a struct pointer in r1),
 * stores the byte at [r1 + 0x19], and if it was zero also calls
 * battle_aiData_resetVersionAndChargeFlags_814E7A4. r12 is kept as the original does (r12 = lr on entry). */
Next battle_aiData_processStreamByte_814E7CC(void) {
    R12 = LR;

    GUEST_CALL(streamReadNextByte_814E7C0);

    ST8(R1 + 0x19, R3);
    if (R3 == 0) {
        /* Value was zero: run the extra fixup. Flags on this path are
         * whatever battle_aiData_resetVersionAndChargeFlags_814E7A4 leaves behind. */
        GUEST_CALL(battle_aiData_resetVersionAndChargeFlags_814E7A4);
    } else {
        /* Reproduce the `cmp r3, #0` for callers that branch on return. */
        SET_FLAGS_CMP(R3, 0);
    }

    RETURN_TO_CALLER(); /* original returns via `bx r12` with r12 == lr */
}

/* ── battle_aiData_readNextByteIntoVersion_814E7E0 ── */
/* battle_aiData_readNextByteIntoVersion_814E7E0: wrapper around streamReadNextByte_814E7C0.
 * Calls streamReadNextByte_814E7C0, stores its byte result at [r1 + 0x17], and — when the
 * result is zero — follows up with battle_aiData_resetVersionAndChargeFlags_814E7A4 before returning to the caller
 * (the return address is kept in r12 across both calls). */
Next battle_aiData_readNextByteIntoVersion_814E7E0(void) {
    R12 = LR;                       /* mov r12, lr: remember where to return */

    GUEST_CALL(streamReadNextByte_814E7C0);

    ST8(R1 + 0x17, R3);             /* store the byte result into the struct */
    SET_FLAGS_CMP(R3, 0);
    if (R3 == 0)
        GUEST_CALL(battle_aiData_resetVersionAndChargeFlags_814E7A4);    /* extra fixup only when result was zero */

    RETURN_TO_CALLER();             /* bx r12 */
}

/* ── sub_814E7F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: umul3232H32 has no typed C interface yet */
static inline u32 call_umul3232H32(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(umul3232H32);
    return R0;
}

/* Interpolate between two adjacent audio samples from the sample-decoding
 * tables, blend by the 8-bit factor (high byte), and scale by struct amplitude. */

static u32 decode_sample(u8 packed) {
    u32 slot  = (u32)(packed & 0xFu);
    u32 shift = (u32)(packed >> 4);
    return LD32(A_byte_81C055C + slot * 4u) >> shift;
}

static u32 interp_blend(u32 struct_ptr, u32 raw_index, u32 raw_blend) {
    u32 idx        = raw_index & 0xFFu;
    u32 blend_word = raw_blend << 24;

    /* Clamp past the end of the sample table */
    if (idx > 0xB2u) {
        idx = 0xB2u;
        blend_word = 0xFF000000u;
    }

    /* Decode the two adjacent samples */
    u8  cur_byte  = LD8(A_byte_81C04A8 + idx);
    u32 base      = decode_sample(cur_byte);

    u8  next_byte = LD8(A_byte_81C04A8 + idx + 1);
    u32 next_val  = decode_sample(next_byte);

    /* Linear interpolation: base + (next - base) * blend >> 32 */
    u32 delta        = next_val - base;
    u32 interp_delta = call_umul3232H32(delta, blend_word);
    u32 blended      = base + interp_delta;

    /* Scale by the struct's amplitude field */
    u32 amplitude = LD32(struct_ptr + 4);
    return call_umul3232H32(amplitude, blended);
}

/* sub_814E7F4(r0 = sample struct ptr, r1 = sample index byte, r2 = blend factor byte)
 * -> r0 = scaled interpolated value; r12 = struct ptr */
Next sub_814E7F4(void) {
    u32 struct_ptr = R0;
    R0  = interp_blend(struct_ptr, R1, R2);
    R12 = struct_ptr;
    RETURN_TO_CALLER();
}

/* ── battle_smashFx_SetParams_814E87C ── */
/* battle_smashFx_SetParams_814E87C(r0 = object, r1 = halfword value):
 * If the object's field at +0x34 holds the magic ID 'Smsh' (0x68736D53),
 * store the value (zero-extended to 16 bits) into fields +0x24 and +0x26
 * and store 0x100 into field +0x28.
 * The original pushes LR and pops it into r0 (`pop {r0}; bx r0`), so on
 * exit R0 is the return address. Flags reflect the magic comparison (or,
 * on the match path, the final `lsl r0, r0, #1`). */
Next battle_smashFx_SetParams_814E87C(void) {
    u32 return_address = LR; /* push {lr} ... pop {r0} */

    R2 = R0;
    R1 &= 0xFFFF; /* lsl #16 / lsr #16: keep only the low halfword */

    R3 = LD32(R2 + 0x34);
    R0 = 0x68736D53; /* 'Smsh' */
    SET_FLAGS_CMP(R3, R0);

    if (R3 == R0) {
        ST16(R2 + 0x26, R1);
        ST16(R2 + 0x24, R1);

        R0 = 0x80 << 1; /* 0x100; lsl sets C from the pre-shift top bit */
        cpu.c = 0;
        SET_FLAGS_NZ(R0);
        ST16(R2 + 0x28, R0);
    }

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
    u32 entry = A_sound_MusicTable + ((index & 0xFFFF) << 3);
    /* The entry's halfword at +4 selects a gMPlayTable slot of 12 bytes. */
    u32 track_index = LD16(entry + 4);
    u32 slot = A_gMPlayTable + track_index * 12;
    u32 track = LD32(slot);
    u32 track_id = LD32(track);
    u32 expected_id = LD32(entry);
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
/* sound_tickAllMusicPlayers_814EA58: walk the fixed music-player table gMPlayTable (0x20 entries,
 * 12 bytes each, first word is the player info pointer) and call
 * sound_musicPlayerSetStopFlag_814F1E8 on every entry. The entry count is a literal pool constant
 * in the original, so its "count == 0" early-out can never be taken.
 * On return r0 holds the return address: the original pops lr into r0
 * and returns with "bx r0", leaving r0 = lr. */

#define MPLAY_TABLE_COUNT      0x20u
#define MPLAY_TABLE_ENTRY_SIZE 0xCu

Next sound_tickAllMusicPlayers_814EA58(void) {
    const u32 *entry = (const u32 *)A_gMPlayTable;

    for (u32 i = MPLAY_TABLE_COUNT; i != 0; i--) {
        R0 = LD32((u32)entry);
        GUEST_CALL(sound_musicPlayerSetStopFlag_814F1E8);
        entry = (const u32 *)((u32)entry + MPLAY_TABLE_ENTRY_SIZE);
    }

    /* Flags on exit come from the loop's final "cmp r4, #0"; the loop
     * ends with the counter having just decremented to 0. */
    SET_FLAGS_CMP(0, 0);
    R0 = LR;
    RETURN_TO_CALLER();
}

/* ── sub_814EAF0 ── */
/* Tag word at +0x34 that identifies the object type this routine patches. */
#define SHADOW_OBJECT_TAG 0x68736D53u

/* Registers returned by the typed routine: r1, r2 (object pointer), r3 (tag word read from +0x34). */
typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} ObjectRegs;

/* If the object carries the expected tag, store the 16-bit value at +0x24 and +0x26,
 * set +0x28 to 2, and clear bit 31 of the word at +4. Otherwise leave the object untouched.
 * On the tagged path r1 ends up holding the 0x7FFFFFFF mask the original loaded into it. */
static ObjectRegs update_tagged_object(u32 object, u32 value) {
    ObjectRegs out;
    u32 tag = LD32(object + 0x34);
    u16 value16 = (u16)value;

    out.r1 = value16;
    out.r2 = object;
    out.r3 = tag;

    if (tag == SHADOW_OBJECT_TAG) {
        ST16(object + 0x26, value16);
        ST16(object + 0x24, value16);
        ST16(object + 0x28, 2);
        ST32(object + 4, LD32(object + 4) & 0x7FFFFFFFu);
        out.r1 = 0x7FFFFFFFu;
    }
    return out;
}

/* sub_814EAF0(r0 = object, r1 = 16-bit value) -> r1, r2, r3 */
Next sub_814EAF0(void) {
    ObjectRegs regs = update_tagged_object(R0, R1);
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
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
    ST16(A_ControlSoundon_off_NR52_, 0x8F);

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
    u32 fp = A_iSoundDriverFunctionTable;
    ST32(fp + 0x20, (A_t3_condScriptVmStep | 1));
    ST32(fp + 0x44, (A_battle_aiData_processStreamByte_814E7CC | 1));
    ST32(fp + 0x4C, (A_battle_aiData_readNextByteIntoVersion_814E7E0 | 1));
    ST32(fp + 0x70, (A_m4a_plyXcmdDispatch_814FD54 | 1));
    ST32(fp + 0x74, (A_sub_814E758 | 1));
    ST32(fp + 0x78, (A_SampleFreqSet_814EDC0 | 1));
    ST32(fp + 0x7C, (A_sound_stopAllChannelsInBank_814E4DC | 1));
    ST32(fp + 0x80, (A_sound_main_tickFadesAndStopBank_814F228 | 1));
    ST32(fp + 0x84, (A_m4a_plyNote_applyPitchAndVolume_814F2F0 | 1));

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

/* Everything the adapter must write back.  The original exits through
 * `pop {r0}; bx r0`, so r0 always comes out as the entry LR, and each exit
 * leaves the flags behind from a different instruction:
 *   magic-guard exit:  CMP  magic, #1   == ADDS magic, 0xFFFFFFFF
 *   countdown exit:    CMP  count, #0   == ADDS 0xFFFFFFFF, count + 1
 *   DMA rekick exit:   MOVS r0, 0xB600  == ADDS 0xB600, 0
 * flag_a/flag_b hold the ADDS operand pair for whichever exit was taken, so
 * the branch-free adapter reproduces N/Z/C/V with a single SET_FLAGS_ADD. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 flag_a, flag_b;
} SoundVSyncExit;

/* Per-frame service routine for the M4A sound driver: counts down a frame
 * gate and, once it expires, reloads it and restarts the two sound DMA
 * channels so Direct Sound streaming continues. */
static SoundVSyncExit m4a_sound_vsync_body(u32 entry_r3, u32 return_addr) {
    SoundVSyncExit out;

    u32 state = LD32(A_byte_3007FF0); /* pointer to the sound state block */

    /* Without the driver's stamp in the state block there is nothing to do. */
    u32 magic = LD32(state + SOUNDINFO_MAGIC) + VSYNC_MAGIC_SEED;
    if (magic > 1) {
        out.r0 = return_addr;
        out.r1 = VSYNC_MAGIC_SEED;     /* the seed add is the last thing r1 held */
        out.r2 = state;
        out.r3 = entry_r3;             /* untouched on this path */
        out.flag_a = magic;            /* CMP magic, #1 */
        out.flag_b = 0xFFFFFFFFu;
        return out;
    }

    /* Count this VSync down; while the counter is still positive the DMA
     * channels keep running and nothing else happens this frame. */
    u32 old_count = LD8(state + SOUNDINFO_FRAMES_LEFT);
    ST8(state + SOUNDINFO_FRAMES_LEFT, old_count - 1);
    u32 count_test = LD8(state + SOUNDINFO_FRAMES_LEFT) << 24; /* tested as signed */
    if ((s32)count_test > 0) {
        out.r0 = return_addr;
        out.r1 = old_count;            /* pre-decrement value, loaded for the strb */
        out.r2 = state;
        out.r3 = entry_r3;             /* untouched on this path */
        out.flag_a = 0xFFFFFFFFu;      /* CMP count, #0 */
        out.flag_b = count_test + 1;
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

    out.r0 = return_addr;
    out.r1 = dma2_ctrl;                /* the DMA addresses/word are what the
                                          rekick sequence last left in r1..r3 */
    out.r2 = dma1_ctrl;
    out.r3 = DMA_CTRL_RESTART;
    out.flag_a = DMA_CTRL_RESTART;     /* MOVS r0, r3 */
    out.flag_b = 0;
    return out;
}

/* m4aSoundVSync() -- VSync hook of the M4A sound driver.
 * Inputs: lr (pushed around the body; the final pop loads it into r0).
 * Outputs: nz c v r0 r1 r2 r3. */
Next m4aSoundVSync(void) {
    SoundVSyncExit out = m4a_sound_vsync_body(R3, LR);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_ADD(out.flag_a, out.flag_b);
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

/* ── battle_calcPanelScreenCoord_814F3A4 ── */
/* battle_calcPanelScreenCoord_814F3A4 – packed-table interpolation lookup.
 *
 * mode (r0 byte) selects the table.
 *  Mode 4: clamp index to byte_81C0640 (simple 1-byte LUT).
 *  Other:  clamp index to 0x82, then interpolate between two adjacent
 *          entries of the packed table byte_81C05A4, whose low nibble
 *          indexes an s16 pool (byte_81C0628) and high nibble is an
 *          ASR amount; scale by the fraction byte (r2).
 */

#define MODE_SIMPLE   4

#define TABLE_SIMPLE  A_byte_81C0640   /* direct byte lookup   */
#define TABLE_PACKED  A_byte_81C05A4   /* packed entry table   */
#define TABLE_S16     A_byte_81C0628   /* s16 value pool       */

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
    va = (s32)va >> (s32)(pk_a >> 4);

    /* Decode packed entry at idx+1 → s32 value_b */
    u32 pk_b = LD8(TABLE_PACKED + idx + 1);
    s32 vb   = LDS16(TABLE_S16 + ((pk_b & 0xF) << 1));
    vb = (s32)vb >> (s32)(pk_b >> 4);

    /* Linear interpolation: va + ((scale * (vb - va)) >> 8) + 0x800 */
    s32 delta   = vb - va;
    s32 product = (s32)scale * delta;
    s32 interp  = va + (product >> 8);

    res.r0    = (u32)(interp + 0x800);
    res.add_a = (u32)interp;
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
    u32 r1;       /* address of the last byte written (the trigger/consecutive register) */
    u32 add_a;    /* SET_FLAGS_ADD operands that reproduce the original exit flags        */
    u32 add_b;
};

/* Write the envelope/length and trigger bytes for one APU sound channel.
 * channel is masked to its low byte; the mapping is:
 *   1 → NR12 (len/env) then NR14 (trigger = 0x80)
 *   2 → NR22 (len/env) then NR24 (trigger = 0x80)
 *   3 → NR30 = 0 (stop wave channel; no separate trigger write)
 *   0 or >3 → NR42 (len/env) then NR44 (trigger = 0x80)
 * Returns the final register address and the ADDS operands whose flags match the
 * original's last flag-setting instruction on each path. */
static struct SoundChanResult configure_channel(u32 channel) {
    channel &= 0xFF;
    struct SoundChanResult res;
    u32 reg;

    if (channel == 1) {
        reg = A_Channel1Duty_Length_Envelope_NR11_NR12_ + 1;
        ST8(reg, 8);           /* envelope / length on NR12 */
        reg += 2;              /* ADDS r1,#2 → flags */
        ST8(reg, 0x80);        /* trigger on NR14 */
        res.add_a = reg - 2;
        res.add_b = 2;
    } else if (channel == 2) {
        reg = A_Channel2Duty_Length_Envelope_NR21_NR22_ + 1;
        ST8(reg, 8);           /* envelope / length on NR22 */
        reg += 4;              /* ADDS r1,#4 → flags */
        ST8(reg, 0x80);        /* trigger on NR24 */
        res.add_a = reg - 4;
        res.add_b = 4;
    } else if (channel == 3) {
        reg = A_Channel3Stop_WaveRAMselect_NR30_;
        ST8(reg, 0);           /* stop wave channel */
        /* Exit flags were set by CMP r1,#3 (with r1==3), which is equivalent to
         * ADDS 0xFFFFFFFF,1 → N=0 Z=1 C=1 V=0. */
        res.add_a = 0xFFFFFFFF;
        res.add_b = 1;
    } else {
        /* channel 0 or > 3 → use channel 4 */
        reg = A_Channel4Length_Envelope_NR41_NR42_ + 1;
        ST8(reg, 8);           /* envelope / length on NR42 */
        reg += 4;              /* ADDS r1,#4 → flags */
        ST8(reg, 0x80);        /* trigger on NR44 */
        res.add_a = reg - 4;
        res.add_b = 4;
    }

    res.r1 = reg;
    return res;
}

/* soundStartChannel_814F44C(r0 = channel number, lr = return address) → r0=lr, r1=trigger addr, flags */
Next soundStartChannel_814F44C(void) {
    struct SoundChanResult res = configure_channel(R0);
    R0 = LR;                    /* pop {r0} restores the caller's return address */
    R1 = res.r1;
    SET_FLAGS_ADD(res.add_a, res.add_b);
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
            avg = ((u32)LD8(channel + 2) + (u32)LD8(channel + 3)) >> 4;
            ST8(channel + 0xA, (u8)avg);
            if (avg > 0xF) {
                avg = 0xF;
                ST8(channel + 0xA, (u8)avg);
            }
        } else {
            /* loc_814F4CC (0xFF): store mute, store unclamped avg, no clamp */
            mute = 0xFF;
            ST8(channel + 0x1B, mute);
            avg = ((u32)a + (u32)b) >> 4;
            ST8(channel + 0xA, (u8)avg);
        }
    } else {
        /* av >= bv branch: compare (a>>1) against b */
        if ((a >> 1) >= b) {
            mute = 0x0F;
            ST8(channel + 0x1B, mute);
            /* loc_814F4DA: recompute, store, possibly clamp */
            avg = ((u32)LD8(channel + 2) + (u32)LD8(channel + 3)) >> 4;
            ST8(channel + 0xA, (u8)avg);
            if (avg > 0xF) {
                avg = 0xF;
                ST8(channel + 0xA, (u8)avg);
            }
        } else {
            /* loc_814F4CC (0xFF) */
            mute = 0xFF;
            ST8(channel + 0x1B, mute);
            avg = ((u32)a + (u32)b) >> 4;
            ST8(channel + 0xA, (u8)avg);
        }
    }

    /* Scale volume by the stored average: store ((vol*avg)+0xF)>>4 at +0x19,
     * then AND-mask the mute byte with the channel mute flag at +0x1C. */
    u32 ab = LD8(channel + 0xA);
    u32 vol = LD8(channel + 6);
    u32 scaled = ((vol * ab) + 0xF) >> 4;
    ST8(channel + 0x19, (u8)scaled);

    u32 cur_mute = LD8(channel + 0x1B);
    u32 mask = LD8(channel + 0x1C);
    ST8(channel + 0x1B, (u8)(mask & cur_mute));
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
                ST8(nr_b, LD8(A_byte_81C067C + LD8(ptr + CH_ENV_VOL)));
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
 * r0 = object pointer, r1 = 16-bit input value.
 * Only objects whose kind word at +0x34 is the magic "Smsh" (0x68736D53)
 * are affected: the value is stored at +0x1E and the product of that value
 * with the rate at +0x1C, shifted right by 8, is stored at +0x20.
 *
 * Register leftovers the callers rely on (outputs r1/r2/r3):
 *   r2 = object pointer,
 *   r3 = kind word read from +0x34,
 *   r1 = the masked 16-bit input on the "not smash" path, but the rate
 *        read from +0x1C on the smash path (it is the last thing loaded
 *        into r1 there). r0 and the flags are clobbered.
 */

/* Battle object field offsets used here. */
#define OBJ_KIND          0x34  /* kind word, compared against the magic */
#define OBJ_SMASH_VALUE   0x1E  /* receives the raw input value */
#define OBJ_SMASH_RATE    0x1C  /* multiplier read back from the object */
#define OBJ_SMASH_RESULT  0x20  /* receives value * rate >> 8 */

/* Kind word 'Smsh' marking smash-sensitive objects. */
#define SMASH_MAGIC 0x68736D53u

typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
} SmashFactorOut;

static SmashFactorOut object_setSmashFactor_typed(u32 object, u32 value) {
    SmashFactorOut out;
    u16 amount = (u16)value;

    u32 kind = LD32(object + OBJ_KIND);
    out.r2 = object;
    out.r3 = kind;

    if (kind != SMASH_MAGIC) {
        /* Not a smash object: nothing is written, r1 keeps the masked value. */
        out.r1 = amount;
        return out;
    }

    ST16(object + OBJ_SMASH_VALUE, amount);

    u16 rate = LD16(object + OBJ_SMASH_RATE);
    out.r1 = rate;               /* r1 ends up holding the rate on this path */

    u32 product = (u32)amount * rate;
    s32 scaled = (s32)product >> 8;   /* arithmetic shift, as in the original */
    ST16(object + OBJ_SMASH_RESULT, (u32)scaled);

    return out;
}

Next object_setSmashFactor(void) {
    SmashFactorOut out = object_setSmashFactor_typed(R0, R1);
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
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

    for (u32 remaining = count; remaining > 0; remaining--) {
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

/* ── text_ReadNextChar_814FE34 ── */
/* text_ReadNextChar_814FE34(r1 = text state):
 * Read the next character of a text script: load the byte at the current
 * read pointer, copy it to the state's current-character field, then advance
 * the pointer past it.
 * Returns r0 = advanced read pointer, r2 = the byte that was read;
 * flags reflect the pointer increment (ADDS). */
Next text_ReadNextChar_814FE34(void) {
    u32 state = R1;

    u32 readPos = LD32(state + 0x40);
    u32 ch = LD8(readPos);
    ST8(state + 0x1E, ch);

    readPos = readPos + 1;
    SET_FLAGS_ADD(readPos, 1);
    ST32(state + 0x40, readPos);

    R0 = readPos;
    R2 = ch;
    RETURN_TO_CALLER();
}

/* ── readNextStreamByte_814FE40 ── */
/* readNextStreamByte_814FE40(r1 = record pointer):
 * Copies the next byte of the data stream referenced by [r1+0x40] into the
 * byte field at [r1+0x1F], then advances the stream pointer past it.
 * Outputs: r0 = advanced stream pointer, r2 = the byte that was read;
 * nz/c/v come from the pointer increment (ADDS r0, #1). */
Next readNextStreamByte_814FE40(void) {
    u32 streamPos = LD32(R1 + 0x40);
    u8 value = LD8(streamPos);

    ST8(R1 + 0x1F, value);

    streamPos += 1;
    ST32(R1 + 0x40, streamPos);

    R0 = streamPos;
    R2 = value;
    SET_FLAGS_ADD(streamPos, 1);
    RETURN_TO_CALLER();
}
