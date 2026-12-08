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
        ST16(A_SIOControlRegister, LD16(A_SIOControlRegister) | 0x80);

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
        status = LD16(A_LibInfoText_aNintendosio32i + phase * 2);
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
        ST16(A_SIOControlRegister, LD16(A_SIOControlRegister) | 0x80);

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
/* Sets the SRAM wait-state field of WAITCNT to 3 (slowest), then copies `count`
 * bytes from src to dst one at a time. Returns 0xFFFFFFFF, the value the original
 * leaves in r3: its loop counter ends at -1 on every path. */
static u32 copy_to_gamepak(u32 src, u32 dst, u32 count) {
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

/* ── SoundMainBTM ── */
/* Zero a 64-byte block (16 words) starting at dest.
 * The original stores four groups of four zero words, advancing by 16 bytes each time. */
static void clear_sound_block(u32 dest) {
    u32 offset;
    for (offset = 0; offset < 64; offset += 4)
        ST32(dest + offset, 0);
}

/* SoundMainBTM(r0 = dest, r4 = preserved) -> r3 = 0, r4 = r12 = original r4 */
Next SoundMainBTM(void) {
    u32 original_r4 = R4;   /* the original saves r4 in r12 and restores it */
    clear_sound_block(R0);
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
static void clear_chain_link(u32 node) {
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

/* Copy the 36-word table at off_81C0418 to dest, running each word through the
 * script pointer check on the way. */
static void copy_script_pointer_table(u32 dest) {
    u32 source = A_off_81C0418;

    for (s32 i = 0; i < SCRIPT_TABLE_WORDS; i++) {
        u32 word = LD32(source);

        ST32(dest, check_script_pointer(source, word));
        dest += 4;
        source += 4;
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

/* Fetch the byte at the script pointer, then validate it. */
static void read_and_validate_script_byte(u32 script_ptr) {
    u8 script_byte = LD8(script_ptr);

    continue_script_pointer_validation(script_ptr, script_byte);
}

/* sub_814E0B4(r2 = script pointer) -> r3, C, V (from the validation routine) */
Next sub_814E0B4(void) {
    read_and_validate_script_byte(R2);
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
 * The original also compares such addresses against off_81C0418, but none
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
    u8 count = (u8)LD8(pend + PEND_COUNT_OFFSET);
    if (count == 0)
        return;

    count--;
    ST8(pend + PEND_COUNT_OFFSET, count);

    u32 slot_offset = (u32)count << 2;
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
typedef struct { u32 r0, r3; bool c, v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C: 0814E17C-0814E190 THUMB, bn6f libs.s:21926 */

#define BATTLE_OBJECT_STEP_FIELD_OFFSET 0xA
#define BATTLE_OBJECT_NEXT_STEP_FLAGS   0x0C   /* bits 2 and 3: set when advancing to the next step */

/* Runs the object's update routine and advances its PC. Stores the routine's
 * step result in the object's step byte, then marks the object as ready for
 * its next step. */
static void battleObject_applyUpdateStepAndAdvance(u32 object) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(object);

    ST8(object + BATTLE_OBJECT_STEP_FIELD_OFFSET, (u8)update.r3);

    u8 status = LD8(object);
    status |= BATTLE_OBJECT_NEXT_STEP_FLAGS;
    ST8(object, status);
}

/* sub_814E17C(r1 = battle object) -> nothing; returns to the caller.
 * The original saves the caller's lr in r12 (mov r12, lr) before the bl and
 * returns with bx r12, so r12 leaves the function holding that return address. */
Next battleObject_runUpdateRoutineAndAdvancePCNextStep_814E17C(void) {
    R12 = LR;
    battleObject_applyUpdateStepAndAdvance(R1);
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
typedef struct { u32 r0, r3; bool c, v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObj_runUpdateAndSetActive_814E1C0: update the battle object through its
 * routine, store the routine's returned byte at +0x12, then set bits 0-1 of the
 * object's first byte. */
static void battleObj_runUpdateAndSetActive(u32 battleObj) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0(battleObj);

    ST8(battleObj + 0x12, (u8)update.r3);

    u8 state = LD8(battleObj);
    ST8(battleObj, state | 3);
}

/* battleObj_runUpdateAndSetActive_814E1C0: r1 = battle object. Returns to the caller in r12. */
Next battleObj_runUpdateAndSetActive_814E1C0(void) {
    R12 = LR;
    battleObj_runUpdateAndSetActive(R1);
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
    ST8(battleObject + 0x14, (u8)(update.r3 - 0x40));

    /* Set the dirty bits (0x3) in the object's first flag byte. */
    ST8(battleObject, (u8)(LD8(battleObject) | 3));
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8){ R0, R3 };
}

/* battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 (0814E1E8-0814E1FC):
 * Runs the object's update routine. The routine's r3 result minus 0x40 is stored
 * at object+0xE, and bits 0x0C are set in the object's flags byte at offset 0.
 * Returns the saved return address (the original jumps there with bx r12). */
static u32 battleObject_clearElementAndSetFlags(u32 object, u32 return_addr) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8 update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8(object);

    ST8(object + 0xE, (u8)(update.r3 - 0x40));
    ST8(object, LD8(object) | 0xC);
    return return_addr;
}

/* Thin adapter. The original returns with `bx r12`, so the saved return address
 * goes to both r12 and lr. RETURN_TO_CALLER() jumps through lr.
 * Caveat: the original leaves lr at the bl return address, so the lr output here
 * may not match it exactly. The porter should verify this against the test harness. */
Next battleObject_removeElementAndFlagFromUpdateRoutine_814E1E8(void) {
    u32 return_addr = battleObject_clearElementAndSetFlags(R1, LR);
    R12 = return_addr;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateRoutine_814E1FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; bool c, v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutine_814E1FC(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_runUpdateRoutine_814E1FC: 0814E1FC-0814E210 THUMB, bn6f libs.s:22024
 * Runs the object's update routine, stores its returned r3 at +0xF of the object,
 * then sets bits 2 and 3 (value 0xC) in the object's flags byte at +0x0.
 * The original keeps the object pointer in r1 across the call, so the typed
 * function uses the entry value of r1 for the stores. */
static void battleObject_runUpdateRoutine(u32 battleObject) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runUpdateRoutine_814E1FC update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runUpdateRoutine_814E1FC(battleObject);

    ST8(battleObject + 0xF, update.r3);                             /* store result byte */
    ST8(battleObject, LD8(battleObject) | 0xC);                    /* set flags 0x0C */
}

/* Entry point: the original saves the return address in r12 (mov r12, lr) and
 * returns through it (bx r12). */
Next battleObject_runUpdateRoutine_814E1FC(void) {
    u32 returnAddress = LR;
    battleObject_runUpdateRoutine(R1);
    R12 = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battleObject_runChargeTickAndStoreChargeTime_814E210 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool z, n, c, v; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210 call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runChargeTickAndStoreChargeTime_814E210(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210){ R0, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the battle object's update routine, then store the charge-tick result
 * (r3 from the routine) into the object's charge-time byte at +0x1B. */
static void run_charge_tick_and_store_charge_time(u32 battle_object) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_runChargeTickAndStoreChargeTime_814E210 tick =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_runChargeTickAndStoreChargeTime_814E210(battle_object);
    ST8(battle_object + 0x1B, (u8)tick.r3);
}

/* battleObject_runChargeTickAndStoreChargeTime_814E210: 0814E210-0814E21C THUMB
 * inputs:  r1 (battle object), r4-r11, lr (caller's return address)
 * outputs: r4-r11 preserved, r12 = caller's return address, lr from the callee
 * The original saves lr in r12 before the bl and returns with bx r12, so the
 * adapter keeps the caller's return address in r12 for the return. */
Next battleObject_runChargeTickAndStoreChargeTime_814E210(void) {
    u32 caller_return_address = LR;
    run_charge_tick_and_store_charge_time(R1);
    R12 = caller_return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_markAIDataUnk18AndMarkDirty_814E21C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C;
/* register form: generated wrapper: battleObject_runUpdateRoutineAndAdvancePC_814E0D0 has no typed C interface yet */
static inline call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_markAIDataUnk18AndMarkDirty_814E21C(u32 r1) {
    R1 = r1;
    GUEST_CALL(battleObject_runUpdateRoutineAndAdvancePC_814E0D0);
    return (call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C){ R2, R3 };
}

/* Stores the AI data byte at +0x18 and marks the object dirty (bits 0-3 of +0x00).
 * Calls the update routine first; its r3 result is the new AI data value. */
#define BATTLE_OBJECT_DIRTY_BITS 0xFu

static void mark_ai_data_unk18_and_dirty(u32 battle_object) {
    call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_result_battleObject_markAIDataUnk18AndMarkDirty_814E21C update =
        call_battleObject_runUpdateRoutineAndAdvancePC_814E0D0_battleObject_markAIDataUnk18AndMarkDirty_814E21C(battle_object);
    u32 new_ai_data = update.r3;

    /* Only write and mark dirty when the stored value actually changes. */
    if (LD8(battle_object + 0x18) != new_ai_data) {
        ST8(battle_object + 0x18, (u8)new_ai_data);
        ST8(battle_object, (u8)(LD8(battle_object) | BATTLE_OBJECT_DIRTY_BITS));
    }
}

/* battleObject_markAIDataUnk18AndMarkDirty_814E21C: r1 = battle object.
 * Original ends with bx r12, so the caller's return address is saved in r12. */
Next battleObject_markAIDataUnk18AndMarkDirty_814E21C(void) {
    R12 = LR;
    mark_ai_data_unk18_and_dirty(R1);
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

    ST8(printBuffer + oPrintBuffer_GlyphCounter, (u8)(update.r3 - 0x40));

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

/* ── sprite_crossfadeColorChannels_814E528 ── */
/* Scale one colour channel by a weight, using Q14 fixed point, clamped to 0xFF.
 * The product is taken modulo 2^32 and shifted right arithmetically by 14.
 * Weights and channels are non-negative here, so this matches the original exactly. */
static u8 scale_color_channel(u32 channel, u32 weight) {
    u32 scaled = (u32)((s32)(channel * weight) >> 14);
    if (scaled > 0xFF)
        scaled = 0xFF;
    return (u8)scaled;
}

/* Cross-fade two colour channels of a sprite toward a source colour.
 * sprite+0x12: fade intensity (unsigned), sprite+0x14: signed bias (-128..127).
 * palette+0x10 / +0x11: source channels. Results go to sprite+2 and sprite+3. */
static void crossfade_color_channels(u32 sprite, u32 palette) {
    u32 intensity = LD8(sprite + 0x12);
    s32 bias = LDS8(sprite + 0x14);

    /* First channel: weight rises with the bias, centred on 0x80. */
    u32 weightUp = (u32)(0x80 + bias) * intensity;
    ST8(sprite + 2, scale_color_channel(LD8(palette + 0x10), weightUp));

    /* Second channel: weight falls with the bias, centred on 0x7F. */
    u32 weightDown = (u32)(0x7F - bias) * intensity;
    ST8(sprite + 3, scale_color_channel(LD8(palette + 0x11), weightDown));
}

/* sprite_crossfadeColorChannels_814E528(r4 = sprite, r5 = palette) */
Next sprite_crossfadeColorChannels_814E528(void) {
    crossfade_color_channels(R4, R5);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_streamReadNextByte_814E7C0_result;
/* register form: generated wrapper: streamReadNextByte_814E7C0 has no typed C interface yet */
static inline call_streamReadNextByte_814E7C0_result call_streamReadNextByte_814E7C0(u32 r1) {
    R1 = r1;
    GUEST_CALL(streamReadNextByte_814E7C0);
    return (call_streamReadNextByte_814E7C0_result){ R2, R3 };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result;
/* register form: generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 has no typed C interface yet */
static inline call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result call_battle_aiData_resetVersionAndChargeFlags_814E7A4(u32 r1) {
    R1 = r1;
    GUEST_CALL(battle_aiData_resetVersionAndChargeFlags_814E7A4);
    return (call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Stores the next stream byte into the AI data record at +0x19. If that byte is zero,
 * also resets the version and charge flags. */
static void battle_aiData_processStreamByte(u32 stream) {
    u32 streamByte = call_streamReadNextByte_814E7C0(stream).r3;
    ST8(stream + 0x19, streamByte);   /* record field at +0x19 (no named offset in the disassembly) */
    if (streamByte == 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4(stream);
}

/* battle_aiData_processStreamByte_814E7CC: r1 = AI data record. The original saves lr in r12
 * on entry and returns through r12, so the adapter restores r12 from the entry lr. */
Next battle_aiData_processStreamByte_814E7CC(void) {
    u32 returnAddress = LR;           /* entry lr, saved before any wrapper call changes it */
    battle_aiData_processStreamByte(R1);
    R12 = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battle_aiData_readNextByteIntoVersion_814E7E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_streamReadNextByte_814E7C0_result_battle_aiData_readNextByteIntoVersion_814E7E0;
/* register form: generated wrapper: streamReadNextByte_814E7C0 has no typed C interface yet */
static inline call_streamReadNextByte_814E7C0_result_battle_aiData_readNextByteIntoVersion_814E7E0 call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(u32 r1) {
    R1 = r1;
    GUEST_CALL(streamReadNextByte_814E7C0);
    return (call_streamReadNextByte_814E7C0_result_battle_aiData_readNextByteIntoVersion_814E7E0){ R2, R3 };
}

typedef struct { u32 r2, r3; bool z, n, c, v; } call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result_battle_aiData_readNextByteIntoVersion_814E7E0;
/* register form: generated wrapper: battle_aiData_resetVersionAndChargeFlags_814E7A4 has no typed C interface yet */
static inline call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result_battle_aiData_readNextByteIntoVersion_814E7E0 call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(u32 r1) {
    R1 = r1;
    GUEST_CALL(battle_aiData_resetVersionAndChargeFlags_814E7A4);
    return (call_battle_aiData_resetVersionAndChargeFlags_814E7A4_result_battle_aiData_readNextByteIntoVersion_814E7E0){ R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_aiData_readNextByteIntoVersion_814E7E0: 0814E7E0-0814E7F4 THUMB, bn6f libs.s:22965
 * Reads the next byte of the AI data stream into the object's version field.
 * If that byte is zero, also resets the version and charge flags.
 * The original keeps its return address in r12 (saved from lr on entry) and
 * returns through it, so the typed function passes that address back out. */
#define oBattleAiData_Version 0x17

static u32 read_next_byte_into_version(u32 ai_data, u32 return_addr) {
    u32 version = call_streamReadNextByte_814E7C0_battle_aiData_readNextByteIntoVersion_814E7E0(ai_data).r3;
    ST8(ai_data + oBattleAiData_Version, version);
    if (version == 0)
        call_battle_aiData_resetVersionAndChargeFlags_814E7A4_battle_aiData_readNextByteIntoVersion_814E7E0(ai_data);
    return return_addr;
}

/* battle_aiData_readNextByteIntoVersion_814E7E0(r1 = ai_data, lr = return address) -> r12 */
Next battle_aiData_readNextByteIntoVersion_814E7E0(void) {
    R12 = read_next_byte_into_version(R1, LR);
    RETURN_TO_CALLER();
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
    u16 value = (u16)value_arg;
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
    u32 player = A_gMPlayTable;
    u32 remaining = MUSIC_PLAYER_COUNT;

    while (remaining != 0) {
        call_sound_musicPlayerSetStopFlag_814F1E8_result_sound_tickAllMusicPlayers_814EA58 st =
            call_sound_musicPlayerSetStopFlag_814F1E8_sound_tickAllMusicPlayers_814EA58(LD32(player), r2, r7, r8, r9, r11, r12);

        /* Carry the callee's register results into the next iteration. */
        r2  = st.r2;
        r7  = st.r7;
        r8  = st.r8;
        r9  = st.r9;
        r11 = st.r11;
        r12 = st.r12;

        player += MUSIC_PLAYER_STRIDE;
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
