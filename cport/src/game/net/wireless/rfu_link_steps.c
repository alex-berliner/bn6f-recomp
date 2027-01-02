/*
 * net/wireless/rfu_link_steps.c
 * Wireless link steps of the game: start the link, send and receive blocks, and follow the state of each
 * partner.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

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

u32 fill_record(Rec_fill_record_record *record, u32 saved_r4);

RfuInitResult_rfu_initREQ rfu_init_request(u32 value40, u32 value44);
/* generated wrapper: rfu_initREQ calls its typed function rfu_init_request directly (C values, no guest registers) */
static inline void call_rfu_initREQ(u32 value40, u32 value44) {
    rfu_init_request(value40, value44);
}

void zero_fill_shared_state_block(void);

enum {
    WIRELESS_LINK_STATE_VALUE = 4, /* stored in the eLink state block for this use */
    LINK_BUFFER_HALFWORDS = 0x20,  /* length of the shared buffer to clear */
    LINK_TIMER_CONTROL = 0x83,     /* timer enabled, 1024-cycle prescaler */
    LINK_RECORD_INITIAL_VALUE = 1
};

/* The S200 link record, layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 unk_05;
    u8 pad_06[2];
    u16 unk_08;
} LinkRecord;

/* Reset the RFU wireless link state: clear the link flags and shadow bytes,
 * zero the shared buffer, initialise the given record and the RFU request
 * block, and reset the link timer and the S200 link record. */
static void rfu_init_wireless_link_state(Rec_fill_record_record *record) {
    const u16 zero = 0;
    call_eLinkState_ResetForNewUse_803DE88_rfu_initWirelessLinkState_8147350(WIRELESS_LINK_STATE_VALUE);

    /* Clear the link-state flags and their shadow bytes. */
    byte_2010280 = 0;
    byte_201033C = 0;
    byte_201028C = 0;
    byte_2010340 = 0;
    byte_2010328 = 0;
    rfuLinkStateChangeFlag = 0;

    call_zeroFill_813D960();

    bios_cpu_set(&zero, A_byte_2010290, BIOS_FIXED_SOURCE | LINK_BUFFER_HALFWORDS);

    fill_record(record, 0);

    call_rfu_initREQ(A_rfu_dispatchLinkEvent + 1, A_rfu_armDataReceive_81475B8 + 1);

    /* Restart the link timer from zero. */
    REG_TM2CNT_L = 0;
    REG_TM2CNT_H = LINK_TIMER_CONTROL;

    LinkRecord *link_record = (LinkRecord *)&eS200BC50;
    link_record->unk_08 = LINK_RECORD_INITIAL_VALUE;
    link_record->unk_05 = LINK_RECORD_INITIAL_VALUE;

    zero_fill_shared_state_block();
}

/* rfu_initWirelessLinkState_8147350: no arguments. The record it initialises is at a
 * fixed label with no typed global, so the adapter supplies its address. The original
 * pops its saved r4 back at the end, so the adapter restores the entry value of r4. */
Next rfu_initWirelessLinkState_8147350(void) {
    u32 saved_r4 = R4;
    rfu_init_wireless_link_state(G(Rec_fill_record_record, A_unk_2010350));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchLinkEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2;
    bool z, n, c, v;
} call_rfu_setLinkCommand_result_rfu_dispatchLinkEvent;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_dispatchLinkEvent call_rfu_setLinkCommand_rfu_dispatchLinkEvent(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_dispatchLinkEvent){
        R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r2;
} call_rfu_linkCommandDiffers_result;
/* register form: generated wrapper: rfu_linkCommandDiffers has no typed C interface yet */
static inline call_rfu_linkCommandDiffers_result call_rfu_linkCommandDiffers(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_linkCommandDiffers);
    return (call_rfu_linkCommandDiffers_result){R0, R2};
}

/* rfu_dispatchLinkEvent: handles one link event code (the low byte of r0). */

#define RFU_STATUS_BYTE (A_byte_2010280)    /* status bits set and cleared by events */
#define RFU_SLOT_BYTE   (A_byte_2010284)    /* one bit per slot */
#define RFU_CONFIG_HALF word_200FE14        /* halfword holding the slot/status mask */
#define RFU_LINK_STATE  (A_eS200BC50 + 0x8) /* link state halfword */

/* Values the adapter writes back to r0..r3 and the flags. */
typedef struct {
    u32 return_address; /* r0 on exit: the return address the original pops */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 nz_value; /* N and Z are taken from this value */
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
    if (z) {
        return 0;
    }
    if (n) {
        return 0x80000000u;
    }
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
    if (event < 0x10) {
        return 0x00; /* 0x01..0x0F */
    }
    if (event <= 0x11) {
        return 0x10; /* 0x10, 0x11 */
    }
    if (event == 0x12) {
        return 0x12;
    }
    if (event <= 0x14) {
        return 0x14; /* 0x13, 0x14 */
    }
    if (event < 0x32) {
        return 0x31; /* 0x15..0x31 */
    }
    if (event == 0x32) {
        return 0x32;
    }
    if (event < 0x42) {
        return 0x33; /* 0x33..0x41 */
    }
    if (event < 0x44) {
        return 0x42; /* 0x42, 0x43 */
    }
    if (event == 0x44) {
        return 0x44;
    }
    if (event < 0xF2) {
        return 0x50; /* 0x45..0xF1 */
    }
    return 0xFF; /* 0xF2..0xFF */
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
    res.r1 = event; /* r1 keeps the event code unless a handler sets it */
    res.r2 = r2;
    res.r3 = r3;
    set_compare_flags(&res, event, dispatch_compare_operand(event));

    switch (event) {
    case 0x00: /* reset: link state = 3 */
        ST16(RFU_LINK_STATE, 3);
        res.r1 = A_eS200BC50;
        res.nz_value = 3;
        break;

    case 0x11: { /* OR the config mask into the status byte */
        u32 mask = RFU_CONFIG_HALF.unk_00_u8;
        u32 status = byte_2010280 | mask;
        byte_2010280 = status;
        res.r1 = mask;
        res.r2 = RFU_STATUS_BYTE;
        res.nz_value = status;
        break;
    }

    case 0x12: { /* set the slot bit for each of the first four bits of the config halfword */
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
        set_compare_flags(&res, 4, 3); /* loop exit: cmp r2, #3 with r2 = 4 */
        break;
    }

    case 0x14: { /* state 3 if the peer flag is clear, otherwise 0x22 */
        u32 peer_flag = LD8((u32)(uintptr_t)dword_2010CC0 + 1);
        u32 state = (peer_flag == 0) ? 3 : 0x22;
        set_compare_flags(&res, peer_flag, 0);
        ST16(RFU_LINK_STATE, state);
        res.r1 = A_eS200BC50;
        res.nz_value = state;
        break;
    }

    case 0x30:
    case 0x33: { /* clear the config bits from the status byte, then fix up the link state */
        u32 mask = RFU_CONFIG_HALF.unk_00_u8;
        u32 status = byte_2010280 & ~mask;
        u32 state;
        byte_2010280 = status;
        res.r1 = A_eS200BC50;
        res.r2 = RFU_STATUS_BYTE;

        state = LD16(RFU_LINK_STATE);
        set_compare_flags(&res, state, 4);
        if (state != 4) {
            u32 peer_flag = LD8((u32)(uintptr_t)dword_2010CC0);
            set_compare_flags(&res, peer_flag, 0xFF);
            if (peer_flag == 0xFF) {
                ST16(RFU_LINK_STATE, 3);
                res.nz_value = 3;
            }
        }
        break;
    }

    case 0x31: /* send command 0x0E */
        take_link_command_result(&res, call_rfu_setLinkCommand_rfu_dispatchLinkEvent(0x0E));
        break;

    case 0x42: /* link state 0x34 */
        ST16(RFU_LINK_STATE, 0x34);
        res.r1 = A_eS200BC50;
        res.nz_value = 0x34;
        break;

    case 0x43: /* link state 3, then send command 0x14 */
        ST16(RFU_LINK_STATE, 3);
        take_link_command_result(&res, call_rfu_setLinkCommand_rfu_dispatchLinkEvent(0x14));
        break;

    case 0x44: /* link state 0x0B */
        ST16(RFU_LINK_STATE, 0x0B);
        res.r1 = A_eS200BC50;
        res.nz_value = 0x0B;
        break;

    case 0x50: /* clear the link-state-change flag */
        rfuLinkStateChangeFlag = 0;
        res.r1 = A_rfuLinkStateChangeFlag;
        res.nz_value = 0;
        break;

    case 0xF0: { /* re-send command 0x15 if the link command differs, then latch the connection state */
        call_rfu_linkCommandDiffers_result diff = call_rfu_linkCommandDiffers(0x15);
        res.r2 = diff.r2;
        set_compare_flags(&res, diff.r0, 0);
        if (diff.r0 != 0) {
            take_link_command_result(&res, call_rfu_setLinkCommand_rfu_dispatchLinkEvent(0x15));
        }

        rfu_connectionState = RFU_CONFIG_HALF.unk_00;
        rfuLinkStateChangeFlag = 0;
        ST16(RFU_LINK_STATE, 0x3F);
        res.r1 = A_eS200BC50;
        res.nz_value = 0x3F;
        break;
    }

    case 0xF1: /* send command 0x0D */
        send_command_and_clear_flag(&res, 0x0D);
        break;

    case 0xFF: /* send command 0x01 */
        send_command_and_clear_flag(&res, 0x01);
        break;

    default: /* no handler: registers and the dispatch compare's flags stay as set above */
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
RequestRecvDataResult request_recv_data_full(u32 errorOrReturnAddress, u32 sioControlOrCallback, u32 callbackOrOldIme,
                                             u32 hookArgB, u32 hookArgC, u32 hookArgD, u32 hookArgE, u32 hookArgF);

/* Arms a wireless data receive (librfu REQ_recvData).
 * The values the caller was holding are handed on and come back when no request is armed. */
static RequestRecvDataResult arm_data_receive(u32 error_or_return_address, u32 sio_control_or_callback,
                                              u32 callback_or_old_ime, u32 hook_arg_b, u32 hook_arg_c, u32 hook_arg_d,
                                              u32 hook_arg_e, u32 hook_arg_f) {
    return request_recv_data_full(error_or_return_address, sio_control_or_callback, callback_or_old_ime, hook_arg_b,
                                  hook_arg_c, hook_arg_d, hook_arg_e, hook_arg_f);
}

/* r0 comes back as the return address, which the original pops into it. */
Next rfu_armDataReceive_81475B8(void) {
    u32 return_address = LR;
    RequestRecvDataResult result = arm_data_receive(R1, R2, R3, R7, R8, R9, R11, R12);
    R0 = return_address;
    R1 = result.errorOrReturnAddress, R2 = result.sioControlOrCallback, R3 = result.callbackOrOldIme;
    R7 = result.hookArgB;
    SET_FLAGS_ADD(result.flags.a, result.flags.b);
    RETURN_TO_CALLER();
}

/* ── rfu_connectionStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r5, r7, r8, r9, r10, r11, r12;
} call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate
call_rfu_stepConnectionStateMachine_81453F0_rfu_connectionStateUpdate(u32 r0, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11,
                                                                      u32 r12) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate){R3, R5,  R7,  R8,
                                                                                          R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_disconnect_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_REQ_disconnect has no typed C interface yet */
static inline call_rfu_REQ_disconnect_result_rfu_connectionStateUpdate
call_rfu_REQ_disconnect_rfu_connectionStateUpdate(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_disconnect);
    return (call_rfu_REQ_disconnect_result_rfu_connectionStateUpdate){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3;
} call_rfu_waitREQComplete_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_rfu_connectionStateUpdate
call_rfu_waitREQComplete_rfu_connectionStateUpdate(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_rfu_connectionStateUpdate){R3};
}

typedef struct {
    u32 r4, r5, r6, r9, r10, r11;
} call_rfu_sendLinkState_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result_rfu_connectionStateUpdate call_rfu_sendLinkState_rfu_connectionStateUpdate(
    u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result_rfu_connectionStateUpdate){R4, R5, R6, R9, R10, R11};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r10, r12;
} call_rfu_syncWirelessState_result;
/* register form: generated wrapper: rfu_syncWirelessState has no typed C interface yet */
static inline call_rfu_syncWirelessState_result call_rfu_syncWirelessState(u32 r9) {
    R9 = r9;
    GUEST_CALL(rfu_syncWirelessState);
    return (call_rfu_syncWirelessState_result){R2, R3, R4, R5, R6, R7, R8, R10, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_pollSlotDisconnect_result;
/* register form: generated wrapper: rfu_pollSlotDisconnect has no typed C interface yet */
static inline call_rfu_pollSlotDisconnect_result call_rfu_pollSlotDisconnect(void) {
    GUEST_CALL(rfu_pollSlotDisconnect);
    return (call_rfu_pollSlotDisconnect_result){R1, R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

typedef struct {
    u32 r2, r3;
    bool c, v;
} call_rfu_initConnState_result;
/* register form: generated wrapper: rfu_initConnState has no typed C interface yet */
static inline call_rfu_initConnState_result call_rfu_initConnState(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_initConnState);
    return (call_rfu_initConnState_result){R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r2, r6, r7, r8, r9, r10, r11, r12;
} call_sub_8144EF8_result;
/* register form: generated wrapper: rfu_setStateWithHalfwordList_8144EF8 has no typed C interface yet */
static inline call_sub_8144EF8_result call_sub_8144EF8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_setStateWithHalfwordList_8144EF8);
    return (call_sub_8144EF8_result){R0, R2, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2;
    bool z, n, c, v;
} call_rfu_setLinkCommand_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_connectionStateUpdate
call_rfu_setLinkCommand_rfu_connectionStateUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_connectionStateUpdate){
        R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2;
    bool z, n, c, v;
} call_rfu_endConnection_result;
/* register form: generated wrapper: rfu_endConnection has no typed C interface yet */
static inline call_rfu_endConnection_result call_rfu_endConnection(void) {
    GUEST_CALL(rfu_endConnection);
    return (call_rfu_endConnection_result){R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2;
    bool z, n, c, v;
} call_rfu_setStateEnded_result;
/* register form: generated wrapper: rfu_setStateEnded has no typed C interface yet */
static inline call_rfu_setStateEnded_result call_rfu_setStateEnded(void) {
    GUEST_CALL(rfu_setStateEnded);
    return (call_rfu_setStateEnded_result){R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r3;
} call_rfu_setFlag10h_result;
/* register form: generated wrapper: rfu_setFlag10h has no typed C interface yet */
static inline call_rfu_setFlag10h_result call_rfu_setFlag10h(void) {
    GUEST_CALL(rfu_setFlag10h);
    return (call_rfu_setFlag10h_result){R3};
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h_rfu_connectionStateUpdate(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8;
    bool c, v;
} call_rfu_clearAllSlot_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_rfu_connectionStateUpdate call_rfu_clearAllSlot_rfu_connectionStateUpdate(
    void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_rfu_connectionStateUpdate){
        R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1;
    bool z, n;
} call_rfu_clearConnFlag_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_clearConnFlag has no typed C interface yet */
static inline call_rfu_clearConnFlag_result_rfu_connectionStateUpdate call_rfu_clearConnFlag_rfu_connectionStateUpdate(
    void) {
    GUEST_CALL(rfu_clearConnFlag);
    return (call_rfu_clearConnFlag_result_rfu_connectionStateUpdate){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r2, r10;
    bool c, v;
} call_rfu_updateConnState_result_rfu_connectionStateUpdate;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result_rfu_connectionStateUpdate
call_rfu_updateConnState_rfu_connectionStateUpdate(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9,
                                                   u32 r11, u32 r12) {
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
    return (call_rfu_updateConnState_result_rfu_connectionStateUpdate){R2, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Wireless connection states handled by the main dispatcher (value of eS200BC50 + 8). */
enum {
    RFU_CONN_INIT = 1,
    RFU_CONN_WAIT_START = 3,
    RFU_CONN_PICK_COMMAND = 4,
    RFU_CONN_UPDATE_1 = 9,
    RFU_CONN_SET_UNK04 = 11,
    RFU_CONN_CHECK_END = 34,
    RFU_CONN_CLEAR_SLOTS = 52,
    RFU_CONN_UPDATE_0 = 64
};

/* rfu_setStateWithHalfwordList_8144EF8 returns through r1, so r1 is left holding this return address (Thumb). */
#define START_WAIT_RETURN_ADDRESS 0x8147769

typedef struct {
    u32 r1, r2;    /* scratch values left behind on each path */
    u32 flagValue; /* value whose N/Z flags the caller sees */
    bool carry, overflow;
} ConnectionUpdateResult;

/* A value that yields the given N and Z flags. */
static u32 value_with_flags(bool isZero, bool isNegative) {
    if (isZero) {
        return 0;
    }
    return isNegative ? 0x80000000u : 1;
}

static void set_connection_state(u32 state) {
    ST16(A_eS200BC50 + 8, state);
}

/* One frame of the wireless adapter connection: step the low-level state machine,
 * service disconnect and link-state requests, then act on the connection state. */
static ConnectionUpdateResult update_rfu_connection(u32 arg, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    ConnectionUpdateResult result;

    /* wait until the pending link state change has been consumed */
    while (LD8(A_rfuLinkStateChangeFlag) == 1) {
    }

    call_rfu_stepConnectionStateMachine_81453F0_result_rfu_connectionStateUpdate step =
        call_rfu_stepConnectionStateMachine_81453F0_rfu_connectionStateUpdate(REG_TM2CNT_L, arg, r7, r8, r9, r11, r12);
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

    u32 linkRequest = LD8((u32)(uintptr_t)dword_2010CC0);
    if (linkRequest == 1) {
        rfuLinkStateChangeFlag = linkRequest;
        call_rfu_sendLinkState_result_rfu_connectionStateUpdate sent =
            call_rfu_sendLinkState_rfu_connectionStateUpdate(1, r7, r8, r9, r11, r12);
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
        if (expected != 0 && expected == LD8((u32)(uintptr_t)dword_2010CC0 + 2)) {
            command = 0xC;
        }
        call_rfu_setLinkCommand_result_rfu_connectionStateUpdate set =
            call_rfu_setLinkCommand_rfu_connectionStateUpdate(command);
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
            call_rfu_updateConnState_rfu_connectionStateUpdate(mode, poll.r3, A_byte_2010340, savedArg, poll.r6,
                                                               poll.r7, poll.r8, poll.r9, r11, sync.r12);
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
            call_rfu_setLinkCommand_result_rfu_connectionStateUpdate set =
                call_rfu_setLinkCommand_rfu_connectionStateUpdate(0);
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
        call_rfu_clearAllSlot_result_rfu_connectionStateUpdate slots =
            call_rfu_clearAllSlot_rfu_connectionStateUpdate();
        call_rfu_clearConnFlag_result_rfu_connectionStateUpdate flag =
            call_rfu_clearConnFlag_rfu_connectionStateUpdate();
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
    ConnectionUpdateResult r = update_rfu_connection(R0, R7, R8, R9, R11, R12);
    R0 = returnAddress, R4 = savedR4, R5 = savedR5;
    R1 = r.r1, R2 = r.r2;
    SET_FLAGS_NZ(r.flagValue);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_syncWirelessState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r4, r5, r8, r9, r10;
} call_rfu_buildLinkStatusPacket_814794C_result;
/* register form: generated wrapper: rfu_buildLinkStatusPacket_814794C has no typed C interface yet */
static inline call_rfu_buildLinkStatusPacket_814794C_result call_rfu_buildLinkStatusPacket_814794C(void) {
    GUEST_CALL(rfu_buildLinkStatusPacket_814794C);
    return (call_rfu_buildLinkStatusPacket_814794C_result){R2, R4, R5, R8, R9, R10};
}

typedef struct {
    u32 r0, r2, r5, r6, r10, r12;
} call_rfu_NI_setSendData_result_rfu_syncWirelessState;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result_rfu_syncWirelessState call_rfu_NI_setSendData_rfu_syncWirelessState(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result_rfu_syncWirelessState){R0, R2, R5, R6, R10, R12};
}

/* rfu_syncWirelessState: 08147834-0814794C THUMB, bn6f libs.s:7949 */

#define SYNC_FLAG_PENDING_SEND 0x01 /* a send is queued in byte_2010290 */
#define SYNC_FLAG_BUSY         0x02 /* set once a send is started; blocks new syncs */
#define SYNC_FLAG_STATUS_DIRTY 0x04 /* link status changed; rebuild the status packet */
#define SYNC_FLAG_LINK_HOLD    0x40 /* suppresses the link-up update */
#define SYNC_FLAG_LOCKED       0x80 /* sync disabled */
#define SYNC_FLAGS_LINK_UP     0x45 /* hold | dirty | pending, set when the link reports 0x22 */

/* Syncs the wireless link state: rebuilds the status packet when it is dirty and
 * queues the next outgoing send. Callers' r4-r8 are restored on every path. */
WirelessSyncResult sync_wireless_state(u32 saved_r4, u32 saved_r5, u32 saved_r6, u32 saved_r7, u32 saved_r8, u32 r9) {
    WirelessSyncResult out;
    u32 flags = byte_201028C;
    u32 r2 = flags; /* early-exit paths leave r2 holding the flags byte */
    u32 sent = 0;

    if (!(flags & SYNC_FLAG_BUSY) && LD8((u32)(uintptr_t)dword_2010CC0 + 3) == 0 && !(flags & SYNC_FLAG_LOCKED)) {

        /* Link reports 0x22 and no hold is active: mark the link as up. */
        if (LD16(A_eS200BC50 + 8) == 0x22 && !(flags & SYNC_FLAG_LINK_HOLD)) {
            byte_201028C = SYNC_FLAGS_LINK_UP | flags;
        }

        /* Compare the last synced state with the current one. */
        u32 cur = byte_201033C;
        u32 next = byte_2010280;
        r2 = cur;
        if (cur != next) {
            byte_201028C = byte_201028C | SYNC_FLAG_STATUS_DIRTY;
            if (LD8((u32)(uintptr_t)dword_2010CC0 + 2) != 0) {
                byte_201028C = byte_201028C | SYNC_FLAG_PENDING_SEND;
            }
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
            call_rfu_NI_setSendData_result_rfu_syncWirelessState send = call_rfu_NI_setSendData_rfu_syncWirelessState(
                next, 0x43, A_byte_2010290, 0x40, sent, A_byte_200AF80, r9);
            r2 = send.r2;

            /* Success is a zero low halfword in the return code. */
            if ((u16)send.r0 == 0) {
                Rec_sync_wireless_state_link *link = (Rec_sync_wireless_state_link *)dword_2010CC0;
                u32 idx = 0;

                /* Find the next index whose bit is set in link[2] (indices 0..3). */
                if ((link->unk_02 & 1) == 0) {
                    do {
                        idx++;
                        if (idx > 3) {
                            break;
                        }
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
    out.r3 = saved_r8; /* pop {r3} gets the caller's r8 */
    out.r4 = saved_r4;
    out.r5 = saved_r5;
    out.r6 = saved_r6;
    out.r7 = saved_r7;
    out.r8 = saved_r8;
    return out;
}

Next rfu_syncWirelessState(void) {
    WirelessSyncResult out = sync_wireless_state(R4, R5, R6, R7, R8, R9);
    R0 = out.result, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7, R8 = out.r8;
    RETURN_TO_CALLER();
}

/* ── rfu_buildLinkStatusPacket_814794C ── */
u32 copy_peer_buffer_bytes(u8 *src, u8 *dst, u32 byteCount);

enum {
    PACKET_CLEAR_HALFWORDS = 32, /* the first 64 bytes of the packet are zeroed */
    PEER_SLOT_COUNT = 4,
    PEER_NAME_BYTES = 8,
    PEER_SLOT_BYTES = 10,
    PEER_BLOCK_BYTES = 13,
    LINK_STATUS_BIT = 0x40
};

/* Outgoing link-status packet, layout as this function uses it. */
typedef struct {
    u8 LinkStateFlag; /* 1 when (link state byte - 1) is 0 or 1 */
    u8 StatusBitFlag; /* mirrors the link status bit */
    u8 SlotMask;      /* (peer mask << 1) | 1 */
    u8 SlotCount;     /* 1 + number of connected peers */
    u8 HeaderData[PEER_NAME_BYTES];
    u8 pad_0C[2];
    u8 PeerNames[PEER_SLOT_COUNT][PEER_SLOT_BYTES];
    u16 unk_36;
    u16 PeerValues[PEER_SLOT_COUNT];
    u8 pad_40[0x1D];
    u8 PeerBlocks[PEER_SLOT_COUNT][PEER_BLOCK_BYTES];
} LinkStatusPacket;

/* One peer's record in the peer-state block, layout as this function uses it. */
typedef struct {
    u16 unk_00;
    u8 pad_02[4];
    u8 Block[PEER_BLOCK_BYTES];
    u8 pad_13[2];
    u8 Name[PEER_NAME_BYTES];
    u8 pad_1D[3];
} LinkPeerRecord;

/* Peer-state block, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    LinkPeerRecord Peers[PEER_SLOT_COUNT];
    u16 unk_94;
    u8 pad_96[4];
    u8 unk_9A[PEER_BLOCK_BYTES];
    u8 pad_A7[2];
    u8 HeaderData[PEER_NAME_BYTES];
} LinkStateBlock;

/* The peer-state block that is currently in use. */
static LinkStateBlock *link_block(void) {
    return ((LinkStateBlock *)dword_2010CC0);
}

/* Fills the link-status packet. Returns the result of the last fixed copy if no
 * peer is connected, otherwise the address of the peer-state block pointer
 * (which the original leaves behind after handling a peer). */
u32 build_link_status_packet(void) {
    LinkStatusPacket *packet = (LinkStatusPacket *)&byte_2010290;
    u16 *halfwords = (u16 *)&byte_2010290;
    u8 peer_mask;
    u32 slot;
    u32 result;

    /* Clear the packet (the original does this with a CpuSet fill). */
    for (u32 i = 0; i < PACKET_CLEAR_HALFWORDS; i++) {
        halfwords[i] = 0;
    }

    if ((u8)(byte_200AF85 - 1) <= 1) {
        packet->LinkStateFlag = 1;
    }

    packet->StatusBitFlag = (byte_201028C & LINK_STATUS_BIT) ? 1 : 0;

    /* Count this player plus the connected peers. */
    packet->SlotCount = 1;
    peer_mask = byte_2010280;
    for (slot = 0; slot < PEER_SLOT_COUNT; slot++) {
        if ((peer_mask >> slot) & 1) {
            packet->SlotCount++;
        }
    }
    packet->SlotMask = (peer_mask << 1) | 1;

    /* Fixed copies. */
    copy_peer_buffer_bytes(link_block()->HeaderData, packet->HeaderData, PEER_NAME_BYTES);
    packet->unk_36 = link_block()->unk_94;
    result = copy_peer_buffer_bytes(link_block()->unk_9A, unk_20102E0, PEER_BLOCK_BYTES);

    /* Data of each connected peer. */
    for (slot = 0; slot < PEER_SLOT_COUNT; slot++) {
        if (!((peer_mask >> slot) & 1)) {
            continue;
        }

        copy_peer_buffer_bytes(link_block()->Peers[slot].Name, packet->PeerNames[slot], PEER_NAME_BYTES);
        copy_peer_buffer_bytes(link_block()->Peers[slot].Block, packet->PeerBlocks[slot], PEER_BLOCK_BYTES);
        packet->PeerValues[slot] = link_block()->Peers[slot].unk_00;

        result = A_dword_2010CC0;
    }

    return result;
}

/* Entry point. */
Next rfu_buildLinkStatusPacket_814794C(void) {
    R2 = build_link_status_packet();
    RETURN_TO_CALLER();
}

/* ── rfu_pollSlotDisconnect ── */
/* rfu_pollSlotDisconnect: 08147A84-08147B24 THUMB, bn6f libs.s:8269.
 * Polls the RFU connection slot named by byte_2010328. While a disconnect is
 * pending (bit 1 of byte_201028C), a slot in drop state A or B is cleared, and
 * the drop key is OR-ed into the sticky byte at byte_2010340. */

RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);

enum {
    RFU_FLAG_DISCONNECT_PENDING = 0x02,
    RFU_FLAG_HOLD = 0x40,
    RFU_FLAG_HOLD_SET = 0x80,
    CONN_STATE_DROP_A = 0x26,
    CONN_STATE_DROP_B = 0x27,
    CONN_STATE_ARMED = 0x22,
    CONN_STATE_RESET = 0x03,
    RFU_CLEAR_NI_SEND = 0x04,                /* part of the slot that is cleared */
    DROP_A_CLEAR_RETURN_ADDRESS = 0x08147ABB /* left behind by the slot clear in drop state A */
};

/* Connection slot record, layout as this function uses it. */
typedef struct {
    u16 State;
    u8 pad_02[0x18];
    u8 unk_1A; /* XOR-ed with unk_2C to give the drop key */
    u8 pad_1B[0x11];
    u8 unk_2C;
} RfuConnectionRecord;

/* Link state word inside eS200BC50, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 ConnState;
} RfuLinkStateRecord;

/* Values the poll leaves behind for its caller; their meaning depends on the path taken. */

DisconnectPollResult poll_rfu_slot_disconnect(u32 recordIn, u32 slotIn, u32 savedValue) {
    DisconnectPollResult out;
    RfuClearSlotResult cleared;
    u32 flags = byte_201028C;
    u32 slot, recordAddress, state, dropKey = 0;

    /* No disconnect pending: nothing changes, the incoming values pass through. */
    if ((flags & RFU_FLAG_DISCONNECT_PENDING) == 0) {
        out.addressOrFlags = flags;
        out.recordOrFlags = recordIn;
        out.slotOrSaved = slotIn;
        return out;
    }

    slot = byte_2010328;
    RfuConnectionRecord *record = (RfuConnectionRecord *)rfuConnectionSlots[slot];
    recordAddress = (uintptr_t)record;
    state = record->State;
    out.addressOrFlags = A_rfuConnectionSlots;
    out.recordOrFlags = recordAddress;
    out.slotOrSaved = slot;

    if (state == CONN_STATE_DROP_A) {
        /* Drop key from the connection record; clear the slot, then the pending bit. */
        dropKey = record->unk_2C ^ record->unk_1A;
        clear_rfu_slot(RFU_CLEAR_NI_SEND, slot, recordAddress);
        flags = byte_201028C & ~RFU_FLAG_DISCONNECT_PENDING;
        byte_201028C = flags;
        out.addressOrFlags = DROP_A_CLEAR_RETURN_ADDRESS;
        out.recordOrFlags = flags;
        out.slotOrSaved = savedValue;
        if ((flags & RFU_FLAG_HOLD) != 0) {
            out.addressOrFlags = RFU_FLAG_HOLD_SET;
            byte_201028C = flags | RFU_FLAG_HOLD_SET;
        }
    } else if (state == CONN_STATE_DROP_B) {
        /* Drop key; clear the slot and the whole flag byte, then re-arm the state word. */
        dropKey = record->unk_2C ^ record->unk_1A;
        cleared = clear_rfu_slot(RFU_CLEAR_NI_SEND, slot, recordAddress);
        byte_201028C = 0;
        out.addressOrFlags = A_eS200BC50;
        out.recordOrFlags = cleared.saved_ime;
        out.slotOrSaved = savedValue;
        RfuLinkStateRecord *link = (RfuLinkStateRecord *)&eS200BC50;
        if (link->ConnState == CONN_STATE_ARMED) {
            link->ConnState = CONN_STATE_RESET;
        }
    }

    /* Record the drop key in the sticky byte (also leaves its address behind). */
    if (dropKey != 0) {
        byte_2010340 |= dropKey;
        out.addressOrFlags = A_byte_2010340;
    }
    return out;
}

/* Thin adapter: the incoming values are needed for the pass-through and slot-clear paths. */
Next rfu_pollSlotDisconnect(void) {
    DisconnectPollResult result = poll_rfu_slot_disconnect(R2, R3, R8);
    R1 = result.addressOrFlags;
    R2 = result.recordOrFlags;
    R3 = result.slotOrSaved;
    RETURN_TO_CALLER();
}

/* ── rfu_initCommStateCall ── */
enum {
    RFU_RECV_BYTES = 0xC, /* size handed to the comm state reset for the RFU receive buffer */
};

void init_comm_state(u32 buf_a, u32 buf_b, u32 recv_bytes);

/* rfu_initCommStateCall (0x08147B24): resets the wireless-adapter link state
 * using the game's RFU comm buffers. */
void init_rfu_comm_state(void) {
    init_comm_state(A_byte_2010390, A_unk_20103A0, RFU_RECV_BYTES);
}

Next rfu_initCommStateCall(void) {
    u32 entry_r8 = R8;
    R2 = RFU_RECV_BYTES;
    init_rfu_comm_state();
    R8 = entry_r8;
    RETURN_TO_CALLER();
}

/* ── rfu_tickLinkStateWithBuffers_8147B3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_runLinkStateMachineTick_8147C20 has no typed C interface yet */
static inline void call_sub_8147C20(u8 *r0, u32 r1, u32 r2) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_runLinkStateMachineTick_8147C20);
}

/* Calls rfu_runLinkStateMachineTick_8147C20 with the two buffers at byte_2010390 and unk_20103A0 and a length of 0xC.
 * The callee's results stay in the guest registers, so nothing is returned here. */
void call_sub_8147C20_with_buffers(void) {
    call_sub_8147C20(G(u8, A_byte_2010390), A_unk_20103A0, 0xC);
}

/* rfu_tickLinkStateWithBuffers_8147B3C: pushes lr, calls rfu_runLinkStateMachineTick_8147C20 with the buffers, then returns to the saved lr.
 * Registers r2..r12 and the flags are left as rfu_runLinkStateMachineTick_8147C20 set them. */
Next rfu_tickLinkStateWithBuffers_8147B3C(void) {
    call_sub_8147C20_with_buffers();
    RETURN_TO_CALLER();
}

/* ── rfu_initCommState ── */
/* layout as this function uses it: the comm state halfword lies in a gap of S200BC50 */
typedef struct {
    u8 pad_00[8];
    u16 CommState;
} CommStateRecord;

enum {
    RFU_SLOT_COUNT_rfu_initCommState = 4,
    RFU_CLEAR_SLOT_MASK = 0xC,    /* parts of the current slot that rfu_clearSlot resets */
    RFU_RECV_SLOT_MODE = 0x20,    /* mode flag for the receive buffer binding */
    COMM_STATE_INITIALIZED = 0x31 /* comm state after the reset */
};

void clear_slot_buffer(u8 *slot_buffer);

RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);
/* generated wrapper: rfu_clearSlot calls its typed function clear_rfu_slot directly (C values, no guest registers) */
static inline void call_rfu_clearSlot_rfu_initCommState(u32 clearMask, u32 slot) {
    clear_rfu_slot(clearMask, slot, 0);
}

RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi);
/* generated wrapper: rfu_setRecvBuffer calls its typed function set_recv_buffer directly (C values, no guest registers) */
static inline void call_rfu_setRecvBuffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi) {
    set_recv_buffer(mode_word, slot_word, lo, hi);
}

/* rfu_initCommState: resets the RFU comm state. Fills the two scratch buffers, clears the
 * per-slot tables and receive buffer, and sets the connection flags.
 * buf_a and buf_b are the fill targets. recv_bytes sets the fill count and the receive size. */
void init_comm_state(u32 buf_a, u32 buf_b, u32 recv_bytes) {
    const u16 zero = 0;
    /* CpuSet fill in halfword units with a fixed source.
     * Count = bits 1..21 of recv_bytes (the original shifts left 10, then right 11). */
    u32 fill_mode = ((recv_bytes << 10) >> 11) | BIOS_FIXED_SOURCE;

    bios_cpu_set(&zero, buf_a, fill_mode);
    bios_cpu_set(&zero, buf_b, fill_mode);

    /* Reset the two slot buffers and the connection flags. */
    clear_slot_buffer(unk_200FFF0);
    clear_slot_buffer(unk_200FE90);
    uniConnectionState = 1;
    byte_2010274 = byte_2010290.unk_02;

    /* Zero the four per-slot tables. */
    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_initCommState; slot++) {
        byte_2010220[slot] = 0;
        word_2010400[slot] = 0;
        word_2010428[slot] = 0;
    }

    uni_send_block[0] = 0;
    call_rfu_clearSlot_rfu_initCommState(RFU_CLEAR_SLOT_MASK, rfuSlotId);
    /* The receive buffer's result is left by this call. */
    call_rfu_setRecvBuffer(RFU_RECV_SLOT_MODE, rfuSlotId, buf_b, recv_bytes);
    ((CommStateRecord *)&eS200BC50)->CommState = COMM_STATE_INITIALIZED;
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

/* ── rfu_runLinkStateMachineTick_8147C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline void call_rfu_setLinkCommand_sub_8147C20(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
}

typedef struct {
    u32 r3, r7, r8, r9, r10, r11;
} call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20
call_rfu_stepConnectionStateMachine_81453F0_sub_8147C20(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9,
                                                        u32 r11) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20){R3, R7, R8, R9, R10, R11};
}

typedef struct {
    u32 r3, r4, r5, r6, r8, r9, r10, r12;
} call_sub_8147F50_result;
/* register form: generated wrapper: rfu_stepSendState_8147F50 has no typed C interface yet */
static inline call_sub_8147F50_result call_sub_8147F50(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_stepSendState_8147F50);
    return (call_sub_8147F50_result){R3, R4, R5, R6, R8, R9, R10, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_sub_8147DE0_result;
/* register form: generated wrapper: rfu_handleSlotState46To48_8147DE0 has no typed C interface yet */
static inline call_sub_8147DE0_result call_sub_8147DE0(u32 r0, u32 r1, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_handleSlotState46To48_8147DE0);
    return (call_sub_8147DE0_result){R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

LinkLossCheck check_link_loss_state(void);
typedef struct {
    u32 value;
    bool z;
    bool n;
    bool c;
    bool v;
} call_rfu_pollLinkLossState_result;
/* generated wrapper: rfu_pollLinkLossState calls its typed function check_link_loss_state directly (C values, no guest registers) */
static inline call_rfu_pollLinkLossState_result call_rfu_pollLinkLossState(void) {
    LinkLossCheck result = check_link_loss_state();
    return (call_rfu_pollLinkLossState_result){result.callback.result, result.flagValue == 0, (s32)result.flagValue < 0,
                                               result.callback.carry != 0, result.callback.overflow != 0};
}

/* register form: generated wrapper: rfu_REQ_disconnect has no typed C interface yet */
static inline void call_rfu_REQ_disconnect_sub_8147C20(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_disconnect);
}

typedef struct {
    u32 r1, r2, r3;
    bool z, n, c, v;
} call_rfu_waitREQComplete_result_sub_8147C20;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_8147C20 call_rfu_waitREQComplete_sub_8147C20(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_8147C20){
        R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r10;
    bool c, v;
} call_rfu_updateConnState_result_sub_8147C20;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result_sub_8147C20 call_rfu_updateConnState_sub_8147C20(u32 r0, u32 r3, u32 r4,
                                                                                               u32 r5, u32 r6, u32 r7,
                                                                                               u32 r8, u32 r9, u32 r11,
                                                                                               u32 r12) {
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
    return (call_rfu_updateConnState_result_sub_8147C20){R2, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h_sub_8147C20(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8;
    bool c, v;
} call_rfu_clearAllSlot_result_sub_8147C20;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_sub_8147C20 call_rfu_clearAllSlot_sub_8147C20(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_sub_8147C20){R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 clear_rfu_conn_flag(void);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_rfu_clearConnFlag_result_sub_8147C20;
/* generated wrapper: rfu_clearConnFlag calls its typed function clear_rfu_conn_flag directly (C values, no guest registers) */
static inline call_rfu_clearConnFlag_result_sub_8147C20 call_rfu_clearConnFlag_sub_8147C20(void) {
    u32 result = clear_rfu_conn_flag();
    return (call_rfu_clearConnFlag_result_sub_8147C20){result, result == 0, (s32)result < 0};
}

/* Link states this update reacts to (the halfword at eS200BC50 + 8).
 * The original dispatches them through a 55-entry jump table starting at state 9. */
enum {
    LINK_STATE_UPDATE_CONNECTION = 9,
    LINK_STATE_SET_UNK04 = 11,
    LINK_STATE_DISCONNECT = 16,
    LINK_STATE_CHECK_SLOTS = 0x33,
    LINK_STATE_CLEAR_SLOTS = 0x34,

    LINK_STATE_FIRST = LINK_STATE_UPDATE_CONNECTION,
    LINK_STATE_TABLE_LAST = 0x36 /* last jump table index */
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
    if (z) {
        return 0;
    }
    return n ? 0x80000000u : 1;
}

/* Bitmask of the connected slots: bytes 2 and 3 of the structure at dword_2010CC0. */
static u32 link_slot_mask(void) {
    Rec_link_slot_mask_status *status = (Rec_link_slot_mask_status *)dword_2010CC0;
    return status->unk_02 | status->unk_03;
}

static void link_set_state(u32 state) {
    ST16(A_eS200BC50 + 8, state);
}

/* Per-frame wireless link update: step the RFU library, exchange data through the
 * two buffers, then act on the current link state. */
static LinkUpdateResult update_link(u32 arg0, u32 arg1, u32 arg2, u32 r8, u32 r9, u32 r11) {
    LinkUpdateResult result;

    if (byte_200AF81 == 2 || byte_200AF80.unk_00 == 4) {
        call_rfu_setLinkCommand_sub_8147C20(0xF);
    }

    call_rfu_stepConnectionStateMachine_81453F0_result_sub_8147C20 step =
        call_rfu_stepConnectionStateMachine_81453F0_sub_8147C20(REG_TM2CNT_L, A_byte_200AF80, arg2, arg0, arg1, r8, r9,
                                                                r11);
    call_sub_8147F50_result first = call_sub_8147F50(A_byte_200AF80, arg0, arg2, step.r7, step.r8, step.r9);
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
        result.overflow = (((index ^ LINK_STATE_TABLE_LAST) & (index ^ difference)) >> 31) != 0;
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
            1, second.r3, second.r4, second.r5, second.r6, second.r7, second.r8, second.r9, second.r11, second.r12);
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
        call_rfu_REQ_disconnect_sub_8147C20(link_slot_mask(), second.r7, second.r8, second.r9, second.r11, second.r12);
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
            result.r1 = poll.value;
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
        result.r1 = flag.result;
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

/* rfu_runLinkStateMachineTick_8147C20(r0, r1, r2): r4-r7 are restored, r0 ends as the return address. */
Next rfu_runLinkStateMachineTick_8147C20(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedLr = LR;
    LinkUpdateResult r = update_link(R0, R1, R2, R8, R9, R11);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    R0 = savedLr, R1 = r.r1;
    SET_FLAGS_NZ(r.nzValue);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_handleSlotState46To48_8147DE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearSlot_result_sub_8147DE0;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_sub_8147DE0 call_rfu_clearSlot_sub_8147DE0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_sub_8147DE0){R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

typedef struct {
    u32 r1, r2, r7, r10;
} call_t1StepSequence_result_sub_8147DE0;
/* register form: generated wrapper: t1StepSequence has no typed C interface yet */
static inline call_t1StepSequence_result_sub_8147DE0 call_t1StepSequence_sub_8147DE0(u32 r0, u32 r2, u32 r3, u32 r4,
                                                                                     u32 r6, u32 r8, u32 r9) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(t1StepSequence);
    return (call_t1StepSequence_result_sub_8147DE0){R1, R2, R7, R10};
}

#define RFU_CLEAR_SLOT_FLAGS 8
#define CLEAR_SLOT_RETURN_R1 0x08147E2Du

/* While the link step (state[1]) is still 0, react to the command held by the current wireless
 * connection slot: 0x46 - clear the slot, move to step 1 and run the step sequence; 0x47 / 0x48 -
 * clear the slot, then move to step 2 if eS200BC50 reports 0x31. */
LinkStepLeftovers update_link_step(Rec_update_link_step_state *state, u32 sequence, u32 r2) {
    LinkStepLeftovers left = {sequence, r2};

    if (state->unk_01 != 0) {
        return left;
    }

    u32 slot_id = rfuSlotId;
    Rec_update_link_step_slot *slot = G(Rec_update_link_step_slot, rfuConnectionSlots[slot_id]);
    u32 command = slot->unk_34;

    left.sequence_or_slot_table = A_rfuConnectionSlots;
    left.slot_id = slot_id;

    if (command == 0x46) {
        call_rfu_clearSlot_result_sub_8147DE0 cleared = call_rfu_clearSlot_sub_8147DE0(RFU_CLEAR_SLOT_FLAGS, slot_id);
        state->unk_01 = 1;
        call_t1StepSequence_result_sub_8147DE0 stepped = call_t1StepSequence_sub_8147DE0(
            sequence, cleared.r2, cleared.r3, (u32)(uintptr_t)state, cleared.r6, cleared.r8, cleared.r9);
        left.sequence_or_slot_table = stepped.r1;
        left.slot_id = stepped.r2;
    } else if (command == 0x47 || command == 0x48) {
        call_rfu_clearSlot_result_sub_8147DE0 cleared = call_rfu_clearSlot_sub_8147DE0(RFU_CLEAR_SLOT_FLAGS, slot_id);
        left.sequence_or_slot_table = CLEAR_SLOT_RETURN_R1;
        left.slot_id = cleared.r2;
        if (LD16(A_eS200BC50 + 8) == 0x31) {
            state->unk_01 = 2;
        }
    }

    return left;
}

/* rfu_handleSlotState46To48_8147DE0(r0 = link state, r1 = step sequence argument) */
Next rfu_handleSlotState46To48_8147DE0(void) {
    u32 saved_r4 = R4;
    LinkStepLeftovers left = update_link_step(G(Rec_update_link_step_state, R0), R1, R2);
    R2 = left.slot_id;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_niSendPacket ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r4, r6, r10, r12;
} call_rfu_NI_setSendData_result;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result call_rfu_NI_setSendData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result){R0, R4, R6, R10, R12};
}

/* Start an NI (reliable) wireless-adapter transfer of the packet buffer to the current slot,
 * and record the outcome in *status:
 *   2 = the send was set up;
 *   4 = it was refused while the field at eS200BC50+8 was 0x31
 *       (otherwise *status is left alone on refusal).
 * Any refusal also sets uniConnectionState to 0x83.
 * r7-r9 are only handed through to rfu_NI_setSendData. */
void rfu_ni_send_packet(Rec_rfu_ni_send_packet_status *status, u32 size, u32 r7) {
    u32 slot = rfuSlotId;
    /* one-bit slot mask; slots 8 and up give an empty mask */
    u32 slot_mask = slot < 32 ? (0x01000000u << slot) >> 24 : 0;
    u32 subframe_size = (u8)(size + 2);

    u32 error = call_rfu_NI_setSendData(slot_mask, subframe_size, A_byte_2010390, size, r7).r0;

    if ((u16)error != 0) {
        if (LD16(A_eS200BC50 + 8) == 0x31) {
            status->unk_00 = 4;
        }
        uniConnectionState = 0x83;
    } else {
        status->unk_00 = 2;
    }
}

/* rfu_niSendPacket(r0 = status byte pointer, r1 = packet size) */
Next rfu_niSendPacket(void) {
    rfu_ni_send_packet(G(Rec_rfu_ni_send_packet_status, R0), R1, R7);
    RETURN_TO_CALLER();
}

/* ── rfu_handleSlotState26And27_8147E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearSlot_result_sub_8147E98;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_sub_8147E98 call_rfu_clearSlot_sub_8147E98(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_sub_8147E98){R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

Table32Entry table32_entry_address(u32 index);
/* generated wrapper: getTableEntryPtr32_802D064 calls its typed function table32_entry_address directly (C values, no guest registers) */
static inline u32 call_getTableEntryPtr32_802D064_sub_8147E98(u32 index) {
    return (u32)(uintptr_t)table32_entry_address(index).entry;
}

typedef struct {
    u32 r2;
} call_rfu_setEntryFlagBit_result_sub_8147E98;
/* register form: generated wrapper: rfu_setEntryFlagBit has no typed C interface yet */
static inline call_rfu_setEntryFlagBit_result_sub_8147E98 call_rfu_setEntryFlagBit_sub_8147E98(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_setEntryFlagBit);
    return (call_rfu_setEntryFlagBit_result_sub_8147E98){R2};
}

/* Connection-state codes the RFU slot's state word can hold (game-side meaning not yet known). */
#define RFU_STATE_CODE_26 0x26
#define RFU_STATE_CODE_27 0x27
#define RFU_STATE_CODE_31 0x31

/* Handles the RFU slot's state word for the current slot.
 * Writes the status byte(s) at status_ptr and returns the value the original leaves in r2:
 * the last RFU call's r2 when a call was made, else the slot id. */
u32 update_rfu_slot_state(Rec_rfu_ni_send_packet_status *status_ptr, Rec_update_rfu_slot_state_msg_ptr *msg_ptr) {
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

/* rfu_handleSlotState26And27_8147E98(r0 = status ptr, r1 = message ptr) -> r2 */
Next rfu_handleSlotState26And27_8147E98(void) {
    R2 = update_rfu_slot_state(G(Rec_rfu_ni_send_packet_status, R0), G(Rec_update_rfu_slot_state_msg_ptr, R1));
    RETURN_TO_CALLER();
}

/* ── rfu_clearBufferAndCopyData_8147F00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_sub_8147F00(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

/* CpuSet mode bit 24: fill mode, repeat one source unit across the destination. */
#define CPUSET_FILL_BIT 0x01000000u

/* Zero-fill the buffer at byte_2010390. While uniConnectionState is 1, also store the
 * buffer's old first byte plus 1 back into it and copy `size` bytes from `src` to byte_200DD10. */
void clear_block_and_maybe_copy(u32 src, u32 size) {
    const u32 zero = 0;
    u32 previous_count = uni_send_block[0];
    u32 halfword_count = (size << 10) >> 11; /* size / 2, keeping the low 21 bits */

    bios_cpu_set(&zero, A_byte_2010390, halfword_count | CPUSET_FILL_BIT);

    if (uniConnectionState == 1) {
        uni_send_block[0] = previous_count + 1;
        call_CopyWords_sub_8147F00(A_byte_200DD10, src, size);
    }
}

/* rfu_clearBufferAndCopyData_8147F00(r0 = src, r1 = size) -> nothing; r4-r7 are preserved. */
Next rfu_clearBufferAndCopyData_8147F00(void) {
    clear_block_and_maybe_copy(R0, R1);
    RETURN_TO_CALLER();
}

/* ── rfu_stepSendState_8147F50 ── */
void rfu_ni_send_packet(Rec_rfu_ni_send_packet_status *status, u32 size, u32 r7);
/* generated wrapper: rfu_niSendPacket calls its typed function rfu_ni_send_packet directly (C values, no guest registers) */
static inline void call_rfu_niSendPacket(Rec_rfu_ni_send_packet_status *status, u32 size, u32 r7) {
    rfu_ni_send_packet(status, size, r7);
}

void clear_block_and_maybe_copy(u32 dest, u32 size);
u32 update_rfu_slot_state(Rec_rfu_ni_send_packet_status *status_ptr, Rec_update_rfu_slot_state_msg_ptr *msg_ptr);

enum {
    NI_SEND_WAIT = 0,   /* start sending once the ready byte is set */
    NI_SEND_ACTIVE = 1, /* send the next packet */
    NI_SEND_FINISH = 2, /* follow the RFU slot's state until the transfer ends */
    NI_SEND_RESTART = 3 /* go back to WAIT and check the ready byte right away */
};

/* Advance one step of the wireless adapter's NI send state machine.
 * The finish step stores the result of the slot state update in slot_update_result;
 * the other steps do not write it. */
void update_ni_send(Rec_rfu_ni_send_packet_status *transfer, Rec_update_rfu_slot_state_msg_ptr *message, u32 size,
                    u32 send_context, u32 *slot_update_result) {
    u32 state = transfer->unk_00;

    if (state == NI_SEND_FINISH) {
        *slot_update_result = update_rfu_slot_state(transfer, message);
        return;
    }

    if (state == NI_SEND_RESTART) {
        transfer->unk_00 = NI_SEND_WAIT;
        state = NI_SEND_WAIT;
    }

    if (state == NI_SEND_WAIT) {
        if (transfer->unk_02 == 0) {
            return;
        }
        clear_block_and_maybe_copy((uintptr_t)message, size);
    } else if (state != NI_SEND_ACTIVE) {
        return;
    }

    call_rfu_niSendPacket(transfer, size, send_context);
}

/* rfu_stepSendState_8147F50(r0 = transfer, r1 = message, r2 = size) */
Next rfu_stepSendState_8147F50(void) {
    update_ni_send(G(Rec_rfu_ni_send_packet_status, R0), G(Rec_update_rfu_slot_state_msg_ptr, R1), R2, R7, &R2);
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkSession_8147F98 ── */
u32 fill_record(Rec_fill_record_record *record, u32 saved_r4);
void reset_link_state_for_new_use(u32 state_ptr);
void zero_fill_keep_byte(void);
RfuInitResult_rfu_initREQ rfu_init_request(u32 value40, u32 value44);
void zero_fill_shared_state_block(void);

enum {
    LINK_RESET_STATE_ARG = 4,                              /* stored by the eLink reset as its state pointer */
    LINK_TIMER_CONTROL_rfu_initLinkSession_8147F98 = 0x83, /* Timer 2: enabled, 1/1024 prescaler */
    LINK_BUFFER_CLEAR_HALFWORDS = 0x20
};

/* Fields of the shared link block at eS200BC50, layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 unk_05;
    u8 pad_06[2];
    u16 unk_08;
} LinkSessionFields;

/* Initialise the RFU link: reset the link state and the link record, register the
 * RFU callbacks, start the Timer 2 link timer and clear the link flags, slot id and
 * buffers. */
void init_link_hardware(void) {
    /* Unfinished typing: the headers declare no global for the record at unk_2010350,
     * so its address still needs a cast until one is added. */
    Rec_fill_record_record *record = unk_2010350;
    LinkSessionFields *link = (LinkSessionFields *)&eS200BC50;
    const u16 zero = 0;

    reset_link_state_for_new_use(LINK_RESET_STATE_ARG);

    fill_record(record, A_unk_2010350);
    record->unk_02 = 0;

    zero_fill_keep_byte();
    rfu_init_request(A_rfu_handleLinkCommand + 1, A_rfu_callRecvData_8148208 + 1);

    /* Timer 2: clear the reload value, then start it. */
    REG_TM2CNT_L = 0;
    REG_TM2CNT_H = LINK_TIMER_CONTROL_rfu_initLinkSession_8147F98;

    link->unk_08 = 1;
    link->unk_05 = 1;

    /* Clear the link flag byte and the RFU slot id. */
    byte_2010288 = 0;
    rfuSlotId = 0;

    bios_cpu_set(&zero, A_byte_2010290, BIOS_FIXED_SOURCE | LINK_BUFFER_CLEAR_HALFWORDS);

    zero_fill_shared_state_block();
}

/* rfu_initLinkSession_8147F98: link init. The original pops r4-r6 back to their entry values,
 * so the adapter restores them. C and V come from the last callee and are not
 * set here. */
Next rfu_initLinkSession_8147F98(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    init_link_hardware();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_handleLinkCommand ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r10;
    bool z, n, c, v;
} call_rfu_sendLinkState_result_rfu_handleLinkCommand;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result_rfu_handleLinkCommand call_rfu_sendLinkState_rfu_handleLinkCommand(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result_rfu_handleLinkCommand){
        R1, R2, R3, R4, R5, R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: rfu_setRecvBuffer has no typed C interface yet */
static inline void call_rfu_setRecvBuffer_rfu_handleLinkCommand(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_setRecvBuffer);
}

typedef struct {
    u32 r1, r2;
    bool z, n, c, v;
} call_rfu_setLinkCommand_result_rfu_handleLinkCommand;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_handleLinkCommand call_rfu_setLinkCommand_rfu_handleLinkCommand(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_handleLinkCommand){
        R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8;
    bool c, v;
} call_rfu_clearAllSlot_result_rfu_handleLinkCommand;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_rfu_handleLinkCommand call_rfu_clearAllSlot_rfu_handleLinkCommand(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_rfu_handleLinkCommand){
        R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* rfu_handleLinkCommand: final r1/r2 and flags for the adapter. */
typedef struct {
    u32 result_r1;
    u32 result_r2;
    u32 nz_value; /* N and Z of the final flags, applied with SET_FLAGS_NZ */
    bool carry;
    bool overflow;
} LinkCommandResult;

#define RFU_LINK_COMMAND_REG                 (A_eS200BC50 + 0x8) /* word_200BC58: link command sent to the RFU */
#define RFU_LINK_STATE_rfu_handleLinkCommand word_200FE14        /* word_200FE14: link state halfword */

/* A value whose N and Z bits match the given flags (for SET_FLAGS_NZ). */
static u32 nz_value_from_flags_rfu_handleLinkCommand(bool zero, bool negative) {
    if (zero) {
        return 0;
    }
    if (negative) {
        return 0x80000000u;
    }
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
    if (command < 0x20) {
        return 0;
    }
    if (command < 0x30) {
        return 0x31;
    }
    if (command < 0x42) {
        return 0x33;
    }
    if (command < 0x50) {
        return 0x44;
    }
    if (command < 0xF0) {
        return 0xF0;
    }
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

static LinkCommandResult handle_link_command_rfu_handleLinkCommand(u32 raw_command) {
    u32 command = raw_command & 0xFF; /* lsl/lsr #24: keep the low byte */
    LinkCommandResult out;

    out.result_r1 = command;        /* r1 = copy of the command */
    out.result_r2 = A_byte_200AF80; /* r2 = table pointer loaded on entry */
    /* Flags left by the compare chain for unhandled commands; handled cases set their own. */
    set_compare_flags_rfu_handleLinkCommand(&out, command, unhandled_compare_operand(command));

    switch (command) {
    case 0x00:
    case 0x21:
        ST16(RFU_LINK_COMMAND_REG, 5);
        out.result_r1 = A_eS200BC50;
        out.nz_value = 5; /* MOV sets N/Z; the compare left C=1, V=0 */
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
        out.nz_value = 0xE; /* MOV sets N/Z; C and V come from the callee */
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
        out.nz_value = 0x34; /* MOV sets N/Z; the equal compare left C=1, V=0 */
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
        call_rfu_sendLinkState_result_rfu_handleLinkCommand sent = call_rfu_sendLinkState_rfu_handleLinkCommand(1);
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
    LinkCommandResult out = handle_link_command_rfu_handleLinkCommand(R0);
    R1 = out.result_r1;
    R2 = out.result_r2;
    SET_FLAGS_NZ(out.nz_value);
    cpu.c = out.carry;
    cpu.v = out.overflow;
    R0 = LR;
    RETURN_TO_CALLER();
}

/* ── rfu_callRecvData_8148208 ── */
RequestRecvDataResult request_recv_data_full(u32 errorOrReturnAddress, u32 sioControlOrCallback, u32 callbackOrOldIme,
                                             u32 hookArgB, u32 hookArgC, u32 hookArgD, u32 hookArgE, u32 hookArgF);

/* Asks the wireless adapter for the data it has received (librfu REQ_recvData).
 * The values the caller was holding are handed on and come back when no request is armed. */
static RequestRecvDataResult request_received_data(u32 error_or_return_address, u32 sio_control_or_callback,
                                                   u32 callback_or_old_ime, u32 hook_arg_b, u32 hook_arg_c,
                                                   u32 hook_arg_d, u32 hook_arg_e, u32 hook_arg_f) {
    return request_recv_data_full(error_or_return_address, sio_control_or_callback, callback_or_old_ime, hook_arg_b,
                                  hook_arg_c, hook_arg_d, hook_arg_e, hook_arg_f);
}

/* r0 comes back as the return address, which the original pops into it. */
Next rfu_callRecvData_8148208(void) {
    u32 return_address = LR;
    RequestRecvDataResult result = request_received_data(R1, R2, R3, R7, R8, R9, R11, R12);
    R0 = return_address;
    R1 = result.errorOrReturnAddress, R2 = result.sioControlOrCallback, R3 = result.callbackOrOldIme;
    R7 = result.hookArgB;
    SET_FLAGS_ADD(result.flags.a, result.flags.b);
    RETURN_TO_CALLER();
}

/* ── rfu_tickConnectionContext_8148214 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_stepConnectionStateMachine_8148234 has no typed C interface yet */
static inline void call_rfu_stepConnectionStateMachine_8148234(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_stepConnectionStateMachine_8148234);
}

/* rfu_tickConnectionContext_8148214: tick the RFU connection state machine on the
 * global connection context. Tail-passes the callee's results (r2, r3, r8-r12, c, v)
 * through unchanged, so the adapter does not need to write them. */
void rfu_tick_connection_context(void) {
    call_rfu_stepConnectionStateMachine_8148234(A_rfuConnectionContext_814FE90);
}

/* 08148214: push {lr}; ldr r0, =rfuConnectionContext_814FE90; bl rfu_stepConnectionStateMachine_8148234; pop {pc} */
/* The same, for callers that queue a sound next: returns the word the tick leaves in r2.
 * register form: the state machine has no typed C interface yet */
u32 rfu_tick_connection_word(void) {
    rfu_tick_connection_context();
    return R2;
}

Next rfu_tickConnectionContext_8148214(void) {
    rfu_tick_connection_context();
    RETURN_TO_CALLER();
}

/* ── rfu_tickConnectionState_8148224 ── */
/* register form: generated wrapper: rfu_stepConnectionStateMachine_8148234 has no typed C interface yet */
static inline void call_rfu_stepConnectionStateMachine_8148234_rfu_tickConnectionState_8148224(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_stepConnectionStateMachine_8148234);
}

/* Tick the connection state machine on the lobby's connection context. */
void rfu_tick_connection_state(void) {
    call_rfu_stepConnectionStateMachine_8148234_rfu_tickConnectionState_8148224(A_rfuConnectionContext_814FE94);
}

/* 08148224: push {lr}; ldr r0, =rfuConnectionContext_814FE94; bl rfu_stepConnectionStateMachine_8148234; pop {r0}; bx r0 */
Next rfu_tickConnectionState_8148224(void) {
    rfu_tick_connection_state();
    RETURN_TO_CALLER();
}

/* ── rfu_startLinkTransfer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_slot_buffer(u8 *slot_buffer);
/* generated wrapper: rfu_clearSlotBuffer calls its typed function clear_slot_buffer directly (C values, no guest registers) */
static inline void call_rfu_clearSlotBuffer_rfu_startLinkTransfer(u32 slot_buffer) {
    clear_slot_buffer((u8 *)(uintptr_t)slot_buffer);
}

call_copyIntoRingSlot_result queue_marked_block_to_ring(void);
/* generated wrapper: rfu_queueMarkedBlockToRing_803ECFC calls its typed function queue_marked_block_to_ring directly (C values, no guest registers) */
static inline void call_rfu_queueMarkedBlockToRing_803ECFC_rfu_startLinkTransfer(void) {
    queue_marked_block_to_ring();
}

u32 rfu_queue_push_entry(u32 block, u32 size);
/* generated wrapper: rfu_queuePushEntry calls its typed function rfu_queue_push_entry directly (C values, no guest registers) */
static inline void call_rfu_queuePushEntry_rfu_startLinkTransfer(u32 block, u32 size) {
    rfu_queue_push_entry(block, size);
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

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearSlot_result_rfu_startLinkTransfer;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_startLinkTransfer call_rfu_clearSlot_rfu_startLinkTransfer(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_startLinkTransfer){R4, R5, R6, R7, R8, R9, R10};
}

typedef struct {
    u32 r0, r2, r9, r10, r12;
} call_rfu_UNI_setSendData_result_rfu_startLinkTransfer;
/* register form: generated wrapper: rfu_UNI_setSendData has no typed C interface yet */
static inline call_rfu_UNI_setSendData_result_rfu_startLinkTransfer call_rfu_UNI_setSendData_rfu_startLinkTransfer(
    u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9) {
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
    return (call_rfu_UNI_setSendData_result_rfu_startLinkTransfer){R0, R2, R9, R10, R12};
}

CompareOperands_rfu_UNI_readySendData rfu_ready_send_data(u32 slot_index);
typedef struct {
    bool c;
    bool v;
} call_rfu_UNI_readySendData_result;
/* generated wrapper: rfu_UNI_readySendData calls its typed function rfu_ready_send_data directly (C values, no guest registers) */
static inline call_rfu_UNI_readySendData_result call_rfu_UNI_readySendData_rfu_startLinkTransfer(u32 slot_index) {
    CompareOperands_rfu_UNI_readySendData result = rfu_ready_send_data((u8)slot_index);
    return (call_rfu_UNI_readySendData_result){
        (u32)result.lhs >= (u32)result.rhs,
        ((((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs - (u32)result.rhs))) >> 31) != 0};
}

#define LINK_SLOT_COUNT             4
#define RECV_FILL_ZERO_32_HALFWORDS 0x1000020 /* CpuSet: 16-bit fill, 0x20 units */
#define SEND_DATA_SIZE              0x40
/* rfu_UNI_readySendData returns with its return address still in r0; this is the
 * address of the instruction after the original's call, with the THUMB bit. */
#define READY_SEND_LEFTOVER_R0 0x81486A5u

typedef struct {
    u32 status; /* leftover of readySendData, or 1 if setSendData failed */
    u32 r2;
    bool carry;
    bool overflow;
} LinkStartResult;

static void clear_transfer_buffers(void) {
    const u32 zero = 0;
    bios_cpu_set(&zero, A_byte_20101E0, RECV_FILL_ZERO_32_HALFWORDS);
    bios_cpu_set(&zero, A_rfuPerSlotRecvBuffers, RECV_FILL_ZERO_32_HALFWORDS);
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
    byte_2010292 = (LD8((u32)(uintptr_t)dword_2010CC0 + 2) << 1) | 1;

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
        byte_2010292 >> 1, A_byte_20101E0, SEND_DATA_SIZE, LINK_SLOT_COUNT, A_byte_2010290, 2, A_word_2010400,
        A_byte_200AF80, r9);
    sendStatus = (u16)send.r0;

    if (sendStatus != 0) {
        result.status = 1;
        result.r2 = send.r2;
        result.carry = true; /* from comparing the nonzero status with 0 */
        result.overflow = false;
        return result;
    }

    /* Find the first connected slot (stops at 4 if there is none). */
    byte_2010328 = 0;
    if (!(byte_2010292 & 2)) {
        do {
            byte_2010328 = (u32)byte_2010328 + 1;
        } while ((u32)byte_2010328 < LINK_SLOT_COUNT && !(byte_2010292 & (2 << (u32)byte_2010328)));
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
void update_rfu_link_state(void);
u32 poll_peer_value_changes(u32 peer_mask);
LinkCommandChange set_link_command(u32 command);

/* RFU session block: layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 LinkState;
} RfuSessionRecord;

enum {
    /* link event codes */
    EVENT_LINK_LOST_DISCONNECTED = 0x30,
    EVENT_LINK_LOST_RECOVERING = 0x31,
    EVENT_LINK_RECOVERED = 0x32,
    EVENT_LINK_RECOVERY_FAILED = 0x33,
    EVENT_IGNORED_FIRST_MANAGER_MESSAGE = 0x40,
    EVENT_IGNORED_SECOND_MANAGER_MESSAGE = 0x41,
    EVENT_MANAGER_STOPPED = 0x42,
    EVENT_IGNORED_LAST_MANAGER_MESSAGE = 0x43,
    EVENT_MANAGER_FORCE_STOPPED = 0x44,
    EVENT_PEERS_CHANGED = 0x50,
    EVENT_REQUEST_ERROR = 0xF0,
    EVENT_WATCHDOG_ERROR = 0xF1,
    EVENT_CLOCK_SLAVE_ERROR = 0xF2,
    EVENT_MANAGER_ERROR = 0xFF,

    /* link commands */
    COMMAND_ON_MANAGER_ERROR = 1,
    COMMAND_ON_WATCHDOG_ERROR = 0xD,
    COMMAND_RESUME_LINK = 0xE,
    COMMAND_BECOME_PARENT = 0xF,
    COMMAND_ON_CLOCK_SLAVE_ERROR = 0x13,
    COMMAND_RETRY_PENDING_REQUEST = 0x15,

    /* values of the session's link state */
    LINK_STATE_FORCE_STOPPED = 0xB,
    LINK_STATE_RETRY_REQUEST = 0x32,
    LINK_STATE_STOPPED = 0x34,
    LINK_STATE_ERROR = 0x3F,

    REQUEST_CONNECTING = 0x26, /* failed request that only needs its error cleared */
    CONNECTION_ESTABLISHED = 0x8F
};

/* What the dispatch leaves behind for its caller. */
typedef struct {
    u32 return_address;
    u32 work_value;    /* event code, or the address of the block last worked on */
    u32 carried_value; /* passed through, or the previous link command */
    u32 peer_mask;
    u32 cmp_a, cmp_b; /* last compare: gives C and V */
    u32 flag_result;  /* value whose N and Z the final flags show */
} LinkEventExit;

/* The last flag-setting step was a compare of a with b. */
static void end_with_compare(LinkEventExit *result, u32 a, u32 b) {
    result->cmp_a = a;
    result->cmp_b = b;
    result->flag_result = a - b;
}

/* The last flag-setting steps were a compare of a with b and then a move of value. */
static void end_with_move(LinkEventExit *result, u32 a, u32 b, u32 value) {
    result->cmp_a = a;
    result->cmp_b = b;
    result->flag_result = value;
}

/* Send a link command. */
static void send_link_command_rfu_handleLinkEventCode_8148738(LinkEventExit *result, u32 command) {
    LinkCommandChange change = set_link_command(command);

    result->work_value = A_eS200BC50;
    result->carried_value = change.previous_command;
    end_with_move(result, command, change.previous_command, 0);
}

/* Send a link command, then clear the link state change flag. */
static void command_then_clear_flag(LinkEventExit *result, u32 command) {
    send_link_command_rfu_handleLinkEventCode_8148738(result, command);
    rfuLinkStateChangeFlag = 0;
}

/* Mark this unit as the parent (ready), clear the change flag, send the command. */
static void become_parent_ready(LinkEventExit *result) {
    eRfuParentReadyFlag = 1;
    rfuLinkStateChangeFlag = 0;
    send_link_command_rfu_handleLinkEventCode_8148738(result, COMMAND_BECOME_PARENT);
}

/* Request error: check the link status and maybe start the next link step. */
static void handle_request_error(LinkEventExit *result) {
    Rec_eStruct200FE00 *status = &eStruct200FE00;

    result->work_value = A_eStruct200FE00;

    if (status->unk_14 != REQUEST_CONNECTING) {
        u32 pending = status->unk_16;
        if (pending == 0) {
            end_with_compare(result, pending, 0);
            return;
        }
        ((RfuSessionRecord *)&eS200BC50)->LinkState = LINK_STATE_RETRY_REQUEST;
        rfuLinkStateChangeFlag = 0;
        send_link_command_rfu_handleLinkEventCode_8148738(result, COMMAND_RETRY_PENDING_REQUEST);
        return;
    }

    u32 connection = uniConnectionState;
    if (connection == CONNECTION_ESTABLISHED) {
        status->unk_16 = 0;
        end_with_move(result, connection, CONNECTION_ESTABLISHED, 0);
        return;
    }

    u32 ready = byte_2010290.unk_02;
    if (ready != 1) {
        end_with_compare(result, ready, 1);
        return;
    }
    status->unk_16 = 0;
    end_with_move(result, ready, 1, 0);
}

static void dispatch_link_event_rfu_handleLinkEventCode_8148738(LinkEventExit *result, u32 code) {
    /* nothing to do */
    if (code == EVENT_IGNORED_LAST_MANAGER_MESSAGE || code == EVENT_LINK_RECOVERED) {
        end_with_compare(result, code, code);
        return;
    }

    if (code < EVENT_LINK_RECOVERED) {
        if (code == EVENT_LINK_LOST_DISCONNECTED) {
            become_parent_ready(result);
        } else if (code == EVENT_LINK_LOST_RECOVERING) {
            send_link_command_rfu_handleLinkEventCode_8148738(result, COMMAND_RESUME_LINK);
        } else {
            end_with_compare(result, code, EVENT_LINK_LOST_RECOVERING);
        }
        return;
    }

    if (code < EVENT_IGNORED_LAST_MANAGER_MESSAGE) {
        if (code == EVENT_LINK_RECOVERY_FAILED) {
            become_parent_ready(result);
        } else if (code == EVENT_IGNORED_FIRST_MANAGER_MESSAGE) {
            end_with_compare(result, code, code);
        } else if (code == EVENT_IGNORED_SECOND_MANAGER_MESSAGE) {
            end_with_compare(result, code, EVENT_MANAGER_STOPPED);
        } else if (code == EVENT_MANAGER_STOPPED) {
            ((RfuSessionRecord *)&eS200BC50)->LinkState = LINK_STATE_STOPPED;
            result->work_value = A_eS200BC50;
            end_with_move(result, code, code, LINK_STATE_STOPPED);
        } else {
            end_with_compare(result, code, EVENT_LINK_RECOVERY_FAILED);
        }
        return;
    }

    if (code < EVENT_REQUEST_ERROR) {
        if (code == EVENT_MANAGER_FORCE_STOPPED) {
            ((RfuSessionRecord *)&eS200BC50)->LinkState = LINK_STATE_FORCE_STOPPED;
            result->work_value = A_eS200BC50;
            end_with_move(result, code, code, LINK_STATE_FORCE_STOPPED);
        } else if (code == EVENT_PEERS_CHANGED) {
            update_rfu_link_state();
            result->peer_mask = poll_peer_value_changes(result->peer_mask);
            rfuLinkStateChangeFlag = 0;
            send_link_command_rfu_handleLinkEventCode_8148738(result, COMMAND_RESUME_LINK);
        } else {
            end_with_compare(result, code, EVENT_PEERS_CHANGED);
        }
        return;
    }

    if (code == EVENT_REQUEST_ERROR) {
        handle_request_error(result);
    } else if (code == EVENT_WATCHDOG_ERROR) {
        ((RfuSessionRecord *)&eS200BC50)->LinkState = LINK_STATE_ERROR;
        command_then_clear_flag(result, COMMAND_ON_WATCHDOG_ERROR);
    } else if (code == EVENT_CLOCK_SLAVE_ERROR) {
        rfuLinkStateChangeFlag = 0;
        send_link_command_rfu_handleLinkEventCode_8148738(result, COMMAND_ON_CLOCK_SLAVE_ERROR);
    } else if (code == EVENT_MANAGER_ERROR) {
        ((RfuSessionRecord *)&eS200BC50)->LinkState = LINK_STATE_ERROR;
        command_then_clear_flag(result, COMMAND_ON_MANAGER_ERROR);
    } else {
        end_with_compare(result, code, EVENT_MANAGER_ERROR);
    }
}

static LinkEventExit handle_link_event_code(u32 event, u32 carried_value, u32 peer_mask, u32 return_address) {
    u32 code = event & 0xFF; /* the event code is the low byte */
    LinkEventExit result = {return_address, code, carried_value, peer_mask, 0, 0, 0};

    dispatch_link_event_rfu_handleLinkEventCode_8148738(&result, code);
    return result;
}

/* rfu_handleLinkEventCode_8148738: 08148738-08148878 THUMB
 *   inputs:  r0 lr
 *   outputs: N Z C V r0 r1 r2 r3 r4 r5 r6 r7 lr
 *   preserved: r4 r5 r6 r7 */
Next rfu_handleLinkEventCode_8148738(void) {
    LinkEventExit res = handle_link_event_code(R0, R2, R3, LR);
    R0 = res.return_address; /* the original pops its saved lr into r0 and returns through it */
    R1 = res.work_value;
    R2 = res.carried_value;
    R3 = res.peer_mask;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(res.flag_result);
    RETURN_TO_CALLER();
}

/* ── rfu_startDataReceive_8148878 ── */
RequestRecvDataResult request_recv_data_full(u32 errorOrReturnAddress, u32 sioControlOrCallback, u32 callbackOrOldIme,
                                             u32 hookArgB, u32 hookArgC, u32 hookArgD, u32 hookArgE, u32 hookArgF);

/* What arming a data receive hands back: where to return to, and the operands of the
 * addition that rfu_REQ_recvData's condition flags come from. */
typedef struct {
    u32 return_address;
    AddOperands_rfu_REQ_recvData flag_operands_rfu_startDataReceive_8148878;
} StartDataReceiveResult;

/* Arms a wireless data receive by forwarding the caller's values to rfu_REQ_recvData.
 * The result carries the caller's return address.
 * error_or_return_address is set from the last request_recv_data call; it stays as it is when there is none.
 * sio_control_or_callback is set from the last request_recv_data_full call; it stays as it is when there is none.
 * callback_or_old_ime is set from the last request_recv_data_full call; it stays as it is when there is none. */
static StartDataReceiveResult start_data_receive(u32 return_address, u32 *error_or_return_address,
                                                 u32 *sio_control_or_callback, u32 *callback_or_old_ime) {
    StartDataReceiveResult result;

    RequestRecvDataResult data_result =
        request_recv_data_full(*error_or_return_address, *sio_control_or_callback, *callback_or_old_ime, 0, 0, 0, 0, 0);
    *callback_or_old_ime = data_result.callbackOrOldIme;
    *sio_control_or_callback = data_result.sioControlOrCallback;
    *error_or_return_address = data_result.errorOrReturnAddress;
    result.flag_operands_rfu_startDataReceive_8148878 = data_result.flags;
    result.return_address = return_address;
    return result;
}

/* rfu_startDataReceive_8148878(r7, r8, r9, r11, r12, lr) -> r0 = saved lr, flags from rfu_REQ_recvData */
Next rfu_startDataReceive_8148878(void) {
    StartDataReceiveResult result = start_data_receive(LR, &R1, &R2, &R3);
    R0 = result.return_address;
    SET_FLAGS_ADD(result.flag_operands_rfu_startDataReceive_8148878.a,
                  result.flag_operands_rfu_startDataReceive_8148878.b);
    RETURN_TO_CALLER();
}

/* ── rfu_linkStateMachineTick_8148884 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r8, r9, r10, r11, r12;
} call_rfu_stepConnectionStateMachine_81453F0_result_rfu_linkStateMachineTick_8148884;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result_rfu_linkStateMachineTick_8148884
call_rfu_stepConnectionStateMachine_81453F0_rfu_linkStateMachineTick_8148884(u32 r0, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result_rfu_linkStateMachineTick_8148884){R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
} call_sub_8148A80_result;
/* register form: generated wrapper: rfu_buildAndQueueSlotBlock_8148A80 has no typed C interface yet */
static inline call_sub_8148A80_result call_sub_8148A80(void) {
    GUEST_CALL(rfu_buildAndQueueSlotBlock_8148A80);
    return (call_sub_8148A80_result){R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
} call_rfu_UNI_changeAndReadySendData_result;
/* register form: generated wrapper: rfu_UNI_changeAndReadySendData has no typed C interface yet */
static inline call_rfu_UNI_changeAndReadySendData_result call_rfu_UNI_changeAndReadySendData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_UNI_changeAndReadySendData);
    return (call_rfu_UNI_changeAndReadySendData_result){R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_sendLinkState_result_rfu_linkStateMachineTick_8148884;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result_rfu_linkStateMachineTick_8148884
call_rfu_sendLinkState_rfu_linkStateMachineTick_8148884(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result_rfu_linkStateMachineTick_8148884){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_PARENT_resumeRetransmitAndChange_result;
/* register form: generated wrapper: rfu_REQ_PARENT_resumeRetransmitAndChange has no typed C interface yet */
static inline call_rfu_REQ_PARENT_resumeRetransmitAndChange_result call_rfu_REQ_PARENT_resumeRetransmitAndChange(
    u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_PARENT_resumeRetransmitAndChange);
    return (call_rfu_REQ_PARENT_resumeRetransmitAndChange_result){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8;
    bool c, v;
} call_rfu_clearAllSlot_result;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result call_rfu_clearAllSlot_rfu_linkStateMachineTick_8148884(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result){R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3, r4, r5, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_rfu_softResetLinkState_result_rfu_linkStateMachineTick_8148884;
/* register form: generated wrapper: rfu_softResetLinkState has no typed C interface yet */
static inline call_rfu_softResetLinkState_result_rfu_linkStateMachineTick_8148884
call_rfu_softResetLinkState_rfu_linkStateMachineTick_8148884(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_softResetLinkState);
    return (call_rfu_softResetLinkState_result_rfu_linkStateMachineTick_8148884){
        R2, R3, R4, R5, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 clear_rfu_conn_flag(void);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_rfu_clearConnFlag_result_rfu_linkStateMachineTick_8148884;
/* generated wrapper: rfu_clearConnFlag calls its typed function clear_rfu_conn_flag directly (C values, no guest registers) */
static inline call_rfu_clearConnFlag_result_rfu_linkStateMachineTick_8148884
call_rfu_clearConnFlag_rfu_linkStateMachineTick_8148884(void) {
    u32 result = clear_rfu_conn_flag();
    return (call_rfu_clearConnFlag_result_rfu_linkStateMachineTick_8148884){result, result == 0, (s32)result < 0};
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h_rfu_linkStateMachineTick_8148884(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct {
    u32 r2, r10;
    bool c, v;
} call_rfu_updateConnState_result_rfu_linkStateMachineTick_8148884;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result_rfu_linkStateMachineTick_8148884
call_rfu_updateConnState_rfu_linkStateMachineTick_8148884(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8,
                                                          u32 r9, u32 r11, u32 r12) {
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
    return (call_rfu_updateConnState_result_rfu_linkStateMachineTick_8148884){R2, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Values the link routines hand on from one call to the next. The tick does not use
 * them itself; it only forwards them to the callees that read them. */
typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r11, r12;
} LinkCarry;

/* A value that yields the given Z and N flags. */
static u32 link_nz_value_rfu_linkStateMachineTick_8148884(bool z, bool n) {
    if (z) {
        return 0;
    }
    return n ? 0x80000000u : 1;
}

/* One tick of the wireless adapter link: step the connection state machine, pick up a
 * newly ready parent, start or resume data transfer, then act on the link state. */
/* register form: rfu_buildAndQueueSlotBlock_8148A80 can leave r3 untouched, and r3 is an output of this function, so
 * r3 must hold the ready flag's address when it is called; its wrapper takes no r3 argument. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
LinkTickResult link_state_machine_tick(u32 returnAddress, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                       u32 r12) {
    /* the guest calls below take these registers from here */
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    LinkTickResult result;
    LinkCarry carry;
    u32 state;

    /* wait while the state-change flag is held */
    while (LD8(A_rfuLinkStateChangeFlag) == 1) {
    }

    call_rfu_stepConnectionStateMachine_81453F0_result_rfu_linkStateMachineTick_8148884 step =
        call_rfu_stepConnectionStateMachine_81453F0_rfu_linkStateMachineTick_8148884(0, r8, r9, r11, r12);
    carry.r8 = step.r8;
    carry.r9 = step.r9;
    carry.r11 = step.r11;
    carry.r12 = step.r12;

    /* a parent became ready and a change is pending: flag the new peer */
    if (LD8(A_eRfuParentReadyFlag) != 0 && LD8(A_byte_2010270) != 0) {
        ST8(A_byte_2010270, 0);
        ST8(A_byte_20101D0, 1);
        ST8(A_rfuPeerChangeBitmask, 1);
        ST8(A_eRfuParentReadyFlag, 0);
    }

    R3 = A_eRfuParentReadyFlag;
    call_sub_8148A80_result poll = call_sub_8148A80();
    carry.r3 = poll.r3;
    carry.r4 = poll.r4;
    carry.r5 = poll.r5;
    carry.r6 = poll.r6;
    carry.r7 = poll.r7;

    if (LD8(LD32(A_dword_2010CC0) + 3) == 0 && LD16(A_eS200BC50 + 8) == 0x30 && LD8(A_eRfuLinkFlags) != 0) {
        ST8(A_rfuLinkStateChangeFlag, 1);
        if (LD8(A_byte_2010270) == 0) {
            call_rfu_UNI_changeAndReadySendData_result send =
                call_rfu_UNI_changeAndReadySendData(LD8(A_byte_2010328), A_byte_20101E0, 0x40);
            call_rfu_sendLinkState_result_rfu_linkStateMachineTick_8148884 sent =
                call_rfu_sendLinkState_rfu_linkStateMachineTick_8148884(1, send.r7, carry.r8, carry.r9, carry.r11,
                                                                        carry.r12);
            carry = (LinkCarry){sent.r3, sent.r4, sent.r5, sent.r6, sent.r7, sent.r8, sent.r9, sent.r11, sent.r12};
        } else {
            call_rfu_REQ_PARENT_resumeRetransmitAndChange_result resumed =
                call_rfu_REQ_PARENT_resumeRetransmitAndChange(carry.r7, carry.r8, carry.r9, carry.r11, carry.r12);
            carry = (LinkCarry){resumed.r3, resumed.r4, resumed.r5,  resumed.r6, resumed.r7,
                                resumed.r8, resumed.r9, resumed.r11, resumed.r12};
        }
    }

    state = LD16(A_eS200BC50 + 8);
    result.r0 = returnAddress;
    result.r2 = A_eS200BC50;

    if (state > 0x3F) {
        result.r1 = state;
        result.nzValue = state - 0x3F;
        result.carry = true;
        result.overflow = false;
        return result;
    }

    /* flags and r1 as left by the jump table lookup */
    result.r1 = A_jpt_8148934;
    result.nzValue = state * 4 + A_jpt_8148934;
    result.carry = false;
    result.overflow = false;

    switch (state) {
    case 0x32: { /* drop the link and soft reset */
        ST16(A_eS200BC50 + 8, 0);
        call_rfu_clearAllSlot_result cleared = call_rfu_clearAllSlot_rfu_linkStateMachineTick_8148884();
        call_rfu_softResetLinkState_result_rfu_linkStateMachineTick_8148884 reset =
            call_rfu_softResetLinkState_rfu_linkStateMachineTick_8148884(cleared.r6);
        call_rfu_clearConnFlag_result_rfu_linkStateMachineTick_8148884 flag =
            call_rfu_clearConnFlag_rfu_linkStateMachineTick_8148884();
        result.r1 = flag.result;
        result.r2 = reset.r2;
        result.nzValue = link_nz_value_rfu_linkStateMachineTick_8148884(flag.z, flag.n);
        result.carry = reset.c;
        result.overflow = reset.v;
        break;
    }
    case 0x34: { /* clear the slots and connection flag */
        call_rfu_clearAllSlot_result cleared = call_rfu_clearAllSlot_rfu_linkStateMachineTick_8148884();
        call_rfu_clearConnFlag_result_rfu_linkStateMachineTick_8148884 flag =
            call_rfu_clearConnFlag_rfu_linkStateMachineTick_8148884();
        result.r1 = flag.result;
        result.r2 = cleared.r2;
        result.nzValue = link_nz_value_rfu_linkStateMachineTick_8148884(flag.z, flag.n);
        result.carry = cleared.c;
        result.overflow = cleared.v;
        break;
    }
    case 0xB:
        call_eStruct200FE00_setUnk04To15h_rfu_linkStateMachineTick_8148884();
        ST16(A_eS200BC50 + 8, 0xC);
        result.r1 = A_eS200BC50;
        result.nzValue = 0xC;
        break;
    case 9: {
        call_rfu_updateConnState_result_rfu_linkStateMachineTick_8148884 updated =
            call_rfu_updateConnState_rfu_linkStateMachineTick_8148884(
                1, carry.r3, carry.r4, carry.r5, carry.r6, carry.r7, carry.r8, carry.r9, carry.r11, carry.r12);
        ST16(A_eS200BC50 + 8, 0xA);
        result.r1 = A_eS200BC50;
        result.r2 = updated.r2;
        result.nzValue = 0xA;
        result.carry = updated.c;
        result.overflow = updated.v;
        break;
    }
    default:
        break;
    }
    return result;
}

Next rfu_linkStateMachineTick_8148884(void) {
    LinkTickResult r = link_state_machine_tick(LR, R4, R5, R6, R7, R8, R9, R11, R12);
    R0 = r.r0;
    R1 = r.r1;
    R2 = r.r2;
    SET_FLAGS_NZ(r.nzValue);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_buildAndQueueSlotBlock_8148A80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void prepare_link_state(u8 *arg0, u32 arg1);
/* generated wrapper: rfu_prepareLinkState calls its typed function prepare_link_state directly (C values, no guest registers) */
static inline void call_rfu_prepareLinkState_sub_8148A80(u8 *arg0, u32 arg1) {
    prepare_link_state(arg0, arg1);
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_sub_8148A80(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

u32 rfu_queue_push_entry(u32 block, u32 size);

void advance_tick_counter(void);
/* generated wrapper: rfu_advanceTickCounter calls its typed function advance_tick_counter directly (C values, no guest registers) */
static inline void call_rfu_advanceTickCounter_sub_8148A80(void) {
    advance_tick_counter();
}

/* Wireless-link (RFU) state refresh: rfu_buildAndQueueSlotBlock_8148A80, 08148A80-08148B4E.
 * Runs as a pure update step: it does nothing unless the link is up and all
 * required peers are ready. */

#define RFU_CONN_INACTIVE          0x8F         /* uniConnectionState: link is torn down */
#define RFU_CONN_CONNECTED         1            /* uniConnectionState: link is up */
#define RFU_LINK_PEER_MASK         byte_2010292 /* peer slots that must be ready */
#define RFU_LINK_PLAYER_COUNT      byte_2010293 /* number of linked players */
#define RFU_BLOCK_SIZE             0x40         /* bytes in the outgoing block */
#define RFU_BLOCK_PEND_COUNT       0x3C         /* outgoing block: pending entry count */
#define RFU_BLOCK_PLAYER_COUNT     0x3D         /* outgoing block: copy of player count */
#define RFU_CPUSET_FILL_32         0x01000020   /* CpuSet: fixed source (fill), 0x20 halfwords */
#define RFU_SLOT_COPY_SIZE         0xC          /* bytes copied from each slot, and its stride at unk_20101EC */
#define RFU_SLOT_COUNT_sub_8148A80 4
#define RFU_QUEUE_ENTRY_SIZE       0xC

typedef enum {
    RFU_BLOCK_NOT_BUILT, /* the link is down, or a peer is not ready */
    RFU_BLOCK_BUILT,     /* built, but the link is not up yet */
    RFU_BLOCK_OFFERED    /* built and offered to the send queue */
} RfuBlockStep;

/* Builds the outgoing block from the peers' receive buffers and queues it while connected. */
static RfuBlockStep refresh_rfu_link_state(void) {
    const u16 zero = 0;
    RfuBlockStep step = RFU_BLOCK_BUILT;
    u8 *block = byte_20101E0;
    u8 connState = uniConnectionState;
    u8 peerMask;
    u8 pendingCount;

    if (connState == RFU_CONN_INACTIVE) {
        return RFU_BLOCK_NOT_BUILT;
    }

    /* Every peer in the required mask must be marked ready. */
    peerMask = RFU_LINK_PEER_MASK;
    if ((byte_20101D0 & peerMask) != peerMask) {
        return RFU_BLOCK_NOT_BUILT;
    }

    /* Pending count of the outgoing block, read before any further calls. */
    pendingCount = block[RFU_BLOCK_PEND_COUNT];

    /* Re-prepare the link once when connected and the start-up flag is set. */
    if (connState == RFU_CONN_CONNECTED && byte_20103F0 == 1) {
        call_rfu_prepareLinkState_sub_8148A80(block, RFU_BLOCK_SIZE);
    }

    eRfuLinkFlags = 0;

    /* Clear the outgoing block. */
    bios_cpu_set(&zero, (uintptr_t)block, RFU_CPUSET_FILL_32);
    block[RFU_BLOCK_PLAYER_COUNT] = RFU_LINK_PLAYER_COUNT;

    /* Copy the receive buffer of every slot whose peer bit is set. */
    for (u32 slot = 0; slot < RFU_SLOT_COUNT_sub_8148A80; slot++) {
        u32 slotBit = 1u << (slot + 1);
        if ((RFU_LINK_PEER_MASK & slotBit) != 0 && uniConnectionState == RFU_CONN_CONNECTED) {
            call_CopyWords_sub_8148A80((uintptr_t)&rfuPerSlotRecvBuffers[slot],
                                       A_unk_20101EC + slot * RFU_SLOT_COPY_SIZE, RFU_SLOT_COPY_SIZE);
        }
    }

    /* While connected, queue the outgoing block. */
    connState = uniConnectionState;
    if (connState == RFU_CONN_CONNECTED) {
        u32 queueFull = rfu_queue_push_entry((uintptr_t)block, RFU_QUEUE_ENTRY_SIZE);
        step = RFU_BLOCK_OFFERED;

        if (!queueFull) {
            /* Entry queued: mark the block as sent, bump the pending count, tick. */
            byte_20103F0 = connState;
            block[RFU_BLOCK_PEND_COUNT] = pendingCount + 1;
            call_rfu_advanceTickCounter_sub_8148A80();
        }
        byte_20101D0 = connState;
        rfuPeerChangeBitmask = connState;
    }

    /* Flag the link as multiplayer when more than one player is linked. */
    if (RFU_LINK_PLAYER_COUNT > 1) {
        eRfuLinkFlags = 1;
    }
    return step;
}

/* The address the last step used: the send queue's, or the one CpuSet returns through. */
static u32 address_after_block_step(RfuBlockStep step, u32 previousAddress) {
    switch (step) {
    case RFU_BLOCK_OFFERED:
        return A_byte_200AC20;
    case RFU_BLOCK_BUILT:
        return BIOS_CPU_SET_RETURN;
    default:
        return previousAddress;
    }
}

/* rfu_buildAndQueueSlotBlock_8148A80() -> r3 = what CpuSet or the queue left there, if the block was built */
Next rfu_buildAndQueueSlotBlock_8148A80(void) {
    RfuBlockStep step = refresh_rfu_link_state();
    R3 = address_after_block_step(step, R3);
    RETURN_TO_CALLER();
}

/* ── rfu_mergeBitsAndCheckRequiredMask_8148B80 ── */
/* Fold the link-state bits from byte_200FE03 into the pending byte at byte_20101D0.
 * If every bit in byte_2010292 is now set, clear the link flags; otherwise mark the link as pending. */
void update_rfu_link_state(void) {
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

/* rfu_mergeBitsAndCheckRequiredMask_8148B80(lr) -> no outputs */
Next rfu_mergeBitsAndCheckRequiredMask_8148B80(void) {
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

enum {
    UNI_STATE_SKIP_POLL = 0x8F, /* connection state that disables polling */
    UNI_STATE_RESYNC = 0x83,    /* state set when the link has to resync  */
    UNI_PEER_SLOTS = 4,
    FIRST_PEER_BIT = 2,    /* peer mask bit of slot 0 */
    STEP_BACK_COUNTERS = 8 /* the step-back counters follow the repeat counters in the next row of 8 */
};

/* Handle one peer slot: if it has a pending change, flag it, clear its
 * receive flag, and update its per-slot counters. */
static void poll_peer_slot(u32 slot) {
    u32 peer_bit = FIRST_PEER_BIT << slot;

    /* Skip slots that are not in the expected-peers mask or have no active connection. */
    if ((byte_2010292 & peer_bit) == 0) {
        return;
    }

    RfuSlotState *peer = off_2010CA0[slot];
    if (peer->unk_12 == 0) {
        return;
    }

    /* Mark this peer as changed, then clear its receive flag. */
    rfuPeerChangeBitmask |= peer_bit;
    call_rfu_UNI_clearRecvNewDataFlag(slot);

    u32 seen_seq = byte_2010220[slot];
    u32 new_seq = rfuPerSlotRecvBuffers[slot].unk_0C;

    if (((seen_seq + 1) & 0xFF) == new_seq) {
        /* Sequence advanced by one: reset the per-slot word. */
        word_2010420[slot] = 0;
    } else if (seen_seq == new_seq) {
        /* Same sequence again: bump both counters for this slot. */
        word_2010400[slot]++;
        word_2010420[slot]++;
    } else if (((seen_seq - 1) & 0xFF) == new_seq) {
        /* Sequence went back by one. */
        word_2010400[STEP_BACK_COUNTERS + slot]++;
    } else {
        /* Any other jump. */
        word_2010428[slot]++;
    }

    /* Remember the sequence number for the next poll. */
    byte_2010220[slot] = new_seq;
}

/* After all slots are polled: check whether the expected peers all report
 * changes, count mismatches, and update the connection state.
 * Returns the expected-peers mask, narrowed to the stable peers when every
 * expected peer reported a change. */
static u32 check_link_after_poll(void) {
    u8 expected = byte_2010292;
    u8 active = expected & rfuPeerChangeBitmask;
    u8 peer_mask = expected;
    bool skip_link_check = false;

    if (active == expected) {
        u8 stable = expected & byte_20101D0;
        peer_mask = stable;
        if (stable == active) {
            skip_link_check = true;
        } else {
            rfuLinkMismatchCount++;
        }
    }

    /* Not every expected peer is stable: nothing more to do. */
    if (!skip_link_check && (byte_20101D0 & expected) != expected) {
        return peer_mask;
    }

    /* Every expected peer has already reported a change: nothing more to do. */
    if ((rfuPeerChangeBitmask & expected) == expected) {
        return peer_mask;
    }

    /* First time: raise the flag. Afterwards: count it and request a resync. */
    if (byte_20103F8 == 0) {
        byte_20103F8 = 1;
    } else {
        byte_20101D4++;
        uniConnectionState = UNI_STATE_RESYNC;
    }
    return peer_mask;
}

/* The incoming mask is returned unchanged when polling is skipped. */
u32 poll_peer_value_changes(u32 peer_mask) {
    if (uniConnectionState == UNI_STATE_SKIP_POLL) {
        return peer_mask;
    }

    for (u32 slot = 0; slot < UNI_PEER_SLOTS; slot++) {
        poll_peer_slot(slot);
    }

    return check_link_after_poll();
}

/* r5-r7 are restored by the original's pop, so they stay as on entry. */
Next rfu_uniPollPeerValueChanges(void) {
    R3 = poll_peer_value_changes(R3);
    RETURN_TO_CALLER();
}

/* ── rfu_initWirelessSession ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_slot_buffer(u8 *slot_buffer);
/* generated wrapper: rfu_clearSlotBuffer calls its typed function clear_slot_buffer directly (C values, no guest registers) */
static inline void call_rfu_clearSlotBuffer_rfu_initWirelessSession(u32 slot_buffer) {
    clear_slot_buffer((u8 *)(uintptr_t)slot_buffer);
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

RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi);
/* generated wrapper: rfu_setRecvBuffer calls its typed function set_recv_buffer directly (C values, no guest registers) */
static inline void call_rfu_setRecvBuffer_rfu_initWirelessSession(u32 mode_word, u32 slot_word, u32 lo, u32 hi) {
    set_recv_buffer(mode_word, slot_word, lo, hi);
}

RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);

call_copyIntoRingSlot_result queue_marked_block_to_ring(void);
/* generated wrapper: rfu_queueMarkedBlockToRing_803ECFC calls its typed function queue_marked_block_to_ring directly (C values, no guest registers) */
static inline void call_rfu_queueMarkedBlockToRing_803ECFC(void) {
    queue_marked_block_to_ring();
}

u32 rfu_queue_push_entry(u32 block, u32 size);
/* generated wrapper: rfu_queuePushEntry calls its typed function rfu_queue_push_entry directly (C values, no guest registers) */
static inline void call_rfu_queuePushEntry(u32 block, u32 size) {
    rfu_queue_push_entry(block, size);
}

u32 uni_set_send_data(u32 cmd, u32 data_word, u32 data_byte);

enum {
    SEND_BUFFER_HALFWORDS = 8,
    RECV_BUFFER_HALFWORDS = 32,
    RECV_BUFFER_BYTES = 64,
    RECV_TYPE_UNI = 0x10,
    CLEAR_UNI_SEND_AND_RECV = 3,
    FIRST_BLOCK_BYTES = 12,
    UNI_SEND_DATA_BYTES = 14,
    SESSION_STARTED_CODE = 0x31,
    PARENT_ID_RETRY_LIMIT = 4,
    RFU_SLOT_COUNT_rfu_initWirelessSession = 4,
    SHIFT_OUT_COUNT = 32 /* a shift by this many bits or more leaves nothing */
};

/* slot 0's bit, placed so that shifting left by the slot and right by 24 gives the slot's mask */
#define SLOT_MASK_SEED 0x01000000u

/* Link status of the wireless adapter, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x94];
    u16 ParentId;
} WirelessLinkStatus;

/* Start of the block at eS200BC50, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 unk_08;
} WirelessSessionCode;

/* Does the saved ID in entry `index` match the ID the wireless adapter currently reports? */
static bool saved_id_matches(u32 index) {
    const WirelessLinkStatus *status = (const WirelessLinkStatus *)dword_2010CC0;
    u32 saved = word_20102C6[index];

    return saved == status->ParentId;
}

/* Count how far down the saved ID list we must go to find the adapter's current ID. */
static void find_saved_id(void) {
    byte_2010480 = 0;
    if (saved_id_matches(0)) {
        return;
    }
    while (++byte_2010480 <= PARENT_ID_RETRY_LIMIT) {
        if (saved_id_matches(byte_2010480)) {
            break;
        }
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
 * The session setup does not read the two values its callers hand over. */
u32 init_wireless_session(u32 link_option, u32 link_workspace) {
    const u16 zero = 0;
    u32 slot;
    u32 slot_mask;
    u32 send_status;

    (void)link_option;
    (void)link_workspace;

    find_saved_id();

    bios_cpu_set(&zero, A_byte_2010390, BIOS_FIXED_SOURCE | SEND_BUFFER_HALFWORDS);
    bios_cpu_set(&zero, A_unk_20103A0, BIOS_FIXED_SOURCE | RECV_BUFFER_HALFWORDS);

    call_rfu_clearSlotBuffer_rfu_initWirelessSession(A_unk_200FFF0);
    call_rfu_clearSlotBuffer_rfu_initWirelessSession(A_unk_200FE90);

    clear_slot_state();
    uniConnectionState = 0;
    byte_2010274 = byte_2010292;
    byte_201039C = 0;

    call_rfu_setCallbackArg(A_rfu_handleLinkCallbackCode_8148E74 + 1);
    call_rfu_setMscCallbackArg(A_rfu_recvData + 1);
    call_rfu_setRecvBuffer_rfu_initWirelessSession(RECV_TYPE_UNI, rfuSlotId, A_unk_20103A0, RECV_BUFFER_BYTES);

    /* the previous interrupt enable value in the result is not needed */
    clear_rfu_slot(CLEAR_UNI_SEND_AND_RECV, rfuSlotId, 0);
    call_rfu_queueMarkedBlockToRing_803ECFC();
    call_rfu_queuePushEntry(A_byte_2010390, FIRST_BLOCK_BYTES);

    /* bit mask of the slot we are sending to */
    slot = rfuSlotId;
    slot_mask = slot < SHIFT_OUT_COUNT ? (SLOT_MASK_SEED << slot) >> 24 : 0;

    send_status = uni_set_send_data(slot_mask, A_byte_2010390, UNI_SEND_DATA_BYTES);
    if ((u16)send_status != 0) {
        return 1;
    }

    ((WirelessSessionCode *)&eS200BC50)->unk_08 = SESSION_STARTED_CODE;
    return 0;
}

/* The same, for callers that have no values to hand over. */
void begin_wireless_session(void) {
    init_wireless_session(0, 0);
}

/* rfu_initWirelessSession() -> r0; r1 = return address */
Next rfu_initWirelessSession(void) {
    u32 return_address = LR;
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9;
    R0 = init_wireless_session(R8, R9);
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7, R8 = kept_r8, R9 = kept_r9;
    R1 = return_address;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── rfu_handleLinkCallbackCode_8148E74 ── */
void ready_uni_send_if_flagged(void);
LinkCommandChange set_link_command(u32 command);

/* Link command dispatcher (rfu_handleLinkCallbackCode_8148E74). Maps the event byte to the RFU call it
 * needs and the value it stages in the link command slot. The result carries the two values and the
 * flags the original leaves behind.
 *
 * Flags are described as "CMP(cmp_lhs, cmp_rhs) for C and V, then N and Z from
 * nz_value", which covers both a compare and a MOVS that follows one. */

enum {
    /* event codes */
    EVENT_SEND_COMMAND_F = 0x30,
    EVENT_SAVE_AND_SEND_COMMAND_E = 0x31,
    EVENT_RESTORE_SAVED = 0x32,
    EVENT_SEND_COMMAND_F_ALT = 0x33,
    EVENT_RANGE_40 = 0x40, /* 0x40 and 0x41 do nothing */
    EVENT_RANGE_40_LAST = 0x41,
    EVENT_STAGE_34 = 0x42,
    EVENT_IGNORED_43 = 0x43,
    EVENT_STAGE_B = 0x44,
    EVENT_READY_UNI_SEND = 0x50,
    EVENT_CHECK_HANDSHAKE = 0xF0,
    EVENT_SEND_COMMAND_D = 0xF1,
    EVENT_SEND_COMMAND_13 = 0xF2,
    EVENT_SEND_COMMAND_1 = 0xFF,

    /* values staged in the link command slot */
    SLOT_PENDING = 0x32,
    SLOT_AFTER_EVENT_42 = 0x34,
    SLOT_AFTER_EVENT_44 = 0xB,
    SLOT_AFTER_EVENT_31 = 0xE,
    SLOT_AFTER_EVENT_FF = 0x3F,

    /* link commands sent to the RFU */
    LINK_COMMAND_FOR_EVENT_30 = 0xF,
    LINK_COMMAND_FOR_EVENT_31 = 0xE,
    LINK_COMMAND_FOR_EVENT_F0 = 0x15,
    LINK_COMMAND_FOR_EVENT_F1 = 0xD,
    LINK_COMMAND_FOR_EVENT_F2 = 0x13,
    LINK_COMMAND_FOR_EVENT_FF = 1,

    /* state that completes the handshake */
    HANDSHAKE_STATUS_READY = 0x30,
    HANDSHAKE_CONNECTION_STATE = 0x8F,
    HANDSHAKE_COUNT_COMPLETE = 3
};

/* layout as this function uses it: the halfword the link state machine reads */
typedef struct {
    u8 LinkStep;
    u8 pad_01[7];
    u16 LinkCommand;
} LinkCommandSlotRecord;

typedef struct {
    u32 cmp_lhs;
    u32 cmp_rhs;
    u32 nz_value;
} CondFlags;

typedef struct {
    u32 first_value;
    u32 second_value;
    CondFlags flags;
    bool left_by_callee; /* the values and flags are whatever the UNI send call left */
} LinkCmdOutcome;

static CondFlags flags_from_compare(u32 lhs, u32 rhs) {
    CondFlags f = {lhs, rhs, lhs - rhs};
    return f;
}

/* A MOVS after the last flag setter: only N and Z change. */
static CondFlags flags_after_move(CondFlags before, u32 value) {
    before.nz_value = value;
    return before;
}

static LinkCmdOutcome make_outcome(u32 first_value, u32 second_value, CondFlags flags) {
    LinkCmdOutcome out;
    out.first_value = first_value;
    out.second_value = second_value;
    out.flags = flags;
    out.left_by_callee = false;
    return out;
}

/* Sends a link command: leaves the session address, the previous command and the flags of the send. */
static LinkCmdOutcome send_link_command(u32 link_command) {
    LinkCommandChange change = set_link_command(link_command);
    return make_outcome(A_eS200BC50, change.previous_command,
                        flags_after_move(flags_from_compare(link_command, change.previous_command), 0));
}

/* The value the dispatch last compared against for commands that do nothing. */
static u32 idle_compare_value(u32 command) {
    if (command < EVENT_SEND_COMMAND_F) {
        return EVENT_SEND_COMMAND_F;
    }
    if (command < EVENT_RANGE_40) {
        return EVENT_SEND_COMMAND_F_ALT;
    }
    if (command <= EVENT_RANGE_40_LAST) {
        return EVENT_RANGE_40;
    }
    if (command == EVENT_IGNORED_43) {
        return EVENT_IGNORED_43;
    }
    if (command < EVENT_READY_UNI_SEND) {
        return EVENT_STAGE_B;
    }
    if (command < EVENT_CHECK_HANDSHAKE) {
        return EVENT_CHECK_HANDSHAKE;
    }
    return EVENT_SEND_COMMAND_1;
}

static LinkCmdOutcome handle_link_command(u32 command, u32 untouched_value) {
    LinkCommandSlotRecord *slot = (LinkCommandSlotRecord *)&eS200BC50;
    LinkCmdOutcome out;

    if (command == EVENT_READY_UNI_SEND) {
        /* Ask the RFU whether a send is ready. */
        ready_uni_send_if_flagged();
        out = make_outcome(0, 0, flags_from_compare(0, 0));
        out.left_by_callee = true;
        return out;
    }

    if (command == EVENT_SEND_COMMAND_F || command == EVENT_SEND_COMMAND_F_ALT) {
        slot->LinkCommand = SLOT_PENDING;
        return send_link_command(LINK_COMMAND_FOR_EVENT_30);
    }

    if (command == EVENT_SAVE_AND_SEND_COMMAND_E) {
        /* Send the link command, then save the old slot value. */
        out = send_link_command(LINK_COMMAND_FOR_EVENT_31);
        word_2010338 = slot->LinkCommand;
        slot->LinkCommand = SLOT_AFTER_EVENT_31;
        return make_outcome(A_eS200BC50, A_word_2010338, flags_after_move(out.flags, SLOT_AFTER_EVENT_31));
    }

    if (command == EVENT_RESTORE_SAVED) {
        /* Restore the saved slot value. */
        u32 saved = word_2010338;
        slot->LinkCommand = saved;
        return make_outcome(saved, untouched_value, flags_from_compare(command, EVENT_RESTORE_SAVED));
    }

    if (command == EVENT_STAGE_34) {
        slot->LinkCommand = SLOT_AFTER_EVENT_42;
        return make_outcome(A_eS200BC50, untouched_value,
                            flags_after_move(flags_from_compare(command, EVENT_IGNORED_43), SLOT_AFTER_EVENT_42));
    }

    if (command == EVENT_STAGE_B) {
        slot->LinkCommand = SLOT_AFTER_EVENT_44;
        return make_outcome(A_eS200BC50, untouched_value,
                            flags_after_move(flags_from_compare(command, EVENT_STAGE_B), SLOT_AFTER_EVENT_44));
    }

    if (command == EVENT_CHECK_HANDSHAKE) {
        if (eStruct200FE00.unk_14 == HANDSHAKE_STATUS_READY && uniConnectionState == HANDSHAKE_CONNECTION_STATE &&
            eStruct200FE00.unk_16 == HANDSHAKE_COUNT_COMPLETE) {
            /* Handshake complete: clear the counter, stage the pending value, send. */
            eStruct200FE00.unk_16 = 0;
            slot->LinkCommand = SLOT_PENDING;
            out = send_link_command(LINK_COMMAND_FOR_EVENT_F0);
            /* The original re-tests the counter afterwards; it is now 0. */
            out.flags = flags_from_compare(0, 0);
            return out;
        }
        if (eStruct200FE00.unk_16 != 0) {
            slot->LinkCommand = SLOT_PENDING;
            return send_link_command(LINK_COMMAND_FOR_EVENT_F0);
        }
        return make_outcome(A_eStruct200FE00, untouched_value, flags_from_compare(0, 0));
    }

    if (command == EVENT_SEND_COMMAND_D) {
        slot->LinkCommand = SLOT_PENDING;
        return send_link_command(LINK_COMMAND_FOR_EVENT_F1);
    }

    if (command == EVENT_SEND_COMMAND_13) {
        slot->LinkCommand = SLOT_PENDING;
        return send_link_command(LINK_COMMAND_FOR_EVENT_F2);
    }

    if (command == EVENT_SEND_COMMAND_1) {
        slot->LinkCommand = SLOT_AFTER_EVENT_FF;
        return send_link_command(LINK_COMMAND_FOR_EVENT_FF);
    }

    /* Nothing to do: the command is left over, the second value is untouched, and the
     * flags come from the last compare the dispatch made. */
    return make_outcome(command, untouched_value, flags_from_compare(command, idle_compare_value(command)));
}

/* register form: on the UNI send event the output values and flags are whatever the register code
 * under ready_uni_send_if_flagged leaves; its typed function returns nothing, so C cannot hand them
 * back and they must be left unwritten on that path only.
 *
 * rfu_handleLinkCallbackCode_8148E74(r0 = command, r2, r8, r9, r11, r12) -> r0 = return address,
 * r1, r2, flags. The final pop in the original puts the saved LR into r0. */
Next rfu_handleLinkCallbackCode_8148E74(void) {
    u32 return_address = LR;
    LinkCmdOutcome out = handle_link_command(R0 & 0xFF, R2);
    R0 = return_address;
    if (!out.left_by_callee) {
        R1 = out.first_value;
        R2 = out.second_value;
        SET_FLAGS_CMP(out.flags.cmp_lhs, out.flags.cmp_rhs);
        SET_FLAGS_NZ(out.flags.nz_value);
    }
    RETURN_TO_CALLER();
}

/* ── rfu_recvData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_REQ_recvData has no typed C interface yet */
static inline void call_rfu_REQ_recvData_rfu_recvData(void) {
    GUEST_CALL(rfu_REQ_recvData);
}

/* rfu_recvData: 08148FB4-08148FC0 THUMB, bn6f libs.s:11022
 * Pushes LR, calls rfu_REQ_recvData, pops the saved value and returns to it.
 *
 * register form: the callee must run with SP lowered by the pushed return
 * address, and the pushed slot must be real guest memory that is read back
 * after the call, so the push and pop go through SP. */
static u32 rfu_recvData_tail(u32 return_addr) {
    SP -= 4;
    ST32(SP, return_addr);                /* push {lr} */
    call_rfu_REQ_recvData_rfu_recvData(); /* bl rfu_REQ_recvData */
    u32 saved_return = LD32(SP);          /* pop {r0} */
    SP += 4;
    return saved_return;
}

Next rfu_recvData(void) {
    u32 return_addr = rfu_recvData_tail(LR);
    R0 = return_addr; /* pop {r0} leaves the saved address in r0 */
    LR = return_addr; /* bx r0: jump to the saved address */
    RETURN_TO_CALLER();
}

/* ── rfu_tickLinkStepStates_8148FC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0
call_rfu_stepConnectionStateMachine_81453F0_sub_8148FC0(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                        u32 r12) {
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
    return (call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0){R1, R2, R3, R4,  R5,  R6,
                                                                            R7, R8, R9, R10, R11, R12};
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h_sub_8148FC0(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8;
    bool c, v;
} call_rfu_clearAllSlot_result_sub_8148FC0;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_sub_8148FC0 call_rfu_clearAllSlot_sub_8148FC0(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_sub_8148FC0){R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 soft_reset_link_state(u32 r6);
typedef struct {
    bool c;
    bool v;
} call_rfu_softResetLinkState_result;
/* generated wrapper: rfu_softResetLinkState calls its typed function soft_reset_link_state directly (C values, no guest registers) */
static inline call_rfu_softResetLinkState_result call_rfu_softResetLinkState(u32 r6) {
    soft_reset_link_state(r6);
    return (call_rfu_softResetLinkState_result){false, false};
}

u32 clear_rfu_conn_flag(void);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_rfu_clearConnFlag_result_sub_8148FC0;
/* generated wrapper: rfu_clearConnFlag calls its typed function clear_rfu_conn_flag directly (C values, no guest registers) */
static inline call_rfu_clearConnFlag_result_sub_8148FC0 call_rfu_clearConnFlag_sub_8148FC0(void) {
    u32 result = clear_rfu_conn_flag();
    return (call_rfu_clearConnFlag_result_sub_8148FC0){result, result == 0, (s32)result < 0};
}

typedef struct {
    u32 r2, r10;
    bool c, v;
} call_rfu_updateConnState_result_sub_8148FC0;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result_sub_8148FC0 call_rfu_updateConnState_sub_8148FC0(u32 r0, u32 r3, u32 r4,
                                                                                               u32 r5, u32 r6, u32 r7,
                                                                                               u32 r8, u32 r9, u32 r11,
                                                                                               u32 r12) {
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
    return (call_rfu_updateConnState_result_sub_8148FC0){R2, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Result of one connection-state step, written back by the adapter. */

/* The four condition flags. */
typedef struct {
    bool negative, zero, carry, overflow;
} Nzcv;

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
    return x.negative == y.negative && x.zero == y.zero && x.carry == y.carry && x.overflow == y.overflow;
}

/* Some combinations (e.g. */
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

/* One step of the RFU connection state machine (rfu_tickLinkStepStates_8148FC0 body).
 * Steps the state machine, then acts on the connection state stored at
 * eS200BC50 + 0x8: states 0x09, 0x0B, 0x32 and 0x34 have handlers and any
 * other state does nothing. */
ConnStepResult connection_state_step_sub_8148FC0(u32 return_address, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9,
                                                 u32 r11, u32 r12) {
    ConnStepResult out;
    Nzcv flags = {false, false, false, false};
    call_rfu_stepConnectionStateMachine_81453F0_result_sub_8148FC0 step =
        call_rfu_stepConnectionStateMachine_81453F0_sub_8148FC0(0, r4, r5, r6, r7, r8, r9, r11, r12);
    u32 state = LD16(A_eS200BC50 + 0x8);

    out.return_address = return_address;

    if (state > 0x3F) {
        out.r1 = step.r1;
        out.cmp_a = state;
        out.cmp_b = 0x3F;
        return out;
    }

    out.r1 = A_jpt_8148FDA;

    switch (state) {
    case 0x09: {
        /* Connection update: state becomes 0x0A; flags come from the update call. */
        call_rfu_updateConnState_result_sub_8148FC0 update = call_rfu_updateConnState_sub_8148FC0(
            1, step.r3, step.r4, step.r5, step.r6, step.r7, step.r8, step.r9, step.r11, step.r12);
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
    case 0x32: {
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
    case 0x34: {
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

/* rfu_tickLinkStepStates_8148FC0 thin adapter: r4-r12 and lr are passed in, r10 is the toolkit. */
Next rfu_tickLinkStepStates_8148FC0(void) {
    ConnStepResult result = connection_state_step_sub_8148FC0(LR, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_readyUniSendIfFlagged ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3, r4, r5, r6, r7;
} call_rfu_uniProcessRecvChunk_result;
/* register form: generated wrapper: rfu_uniProcessRecvChunk has no typed C interface yet */
static inline call_rfu_uniProcessRecvChunk_result call_rfu_uniProcessRecvChunk(void) {
    GUEST_CALL(rfu_uniProcessRecvChunk);
    return (call_rfu_uniProcessRecvChunk_result){R0, R3, R4, R5, R6, R7};
}

CompareOperands_rfu_UNI_readySendData rfu_ready_send_data(u32 slot_index);
/* generated wrapper: rfu_UNI_readySendData calls its typed function rfu_ready_send_data directly (C values, no guest registers) */
static inline void call_rfu_UNI_readySendData(u32 slot_index) {
    rfu_ready_send_data((u8)slot_index);
}

/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline void call_rfu_sendLinkState(u32 r0, u32 r7) {
    R0 = r0;
    R7 = r7;
    GUEST_CALL(rfu_sendLinkState);
}

/* rfu_readyUniSendIfFlagged (0814912C): if the receive-chunk routine reports a
 * pending chunk, send the RFU slot id as ready data; then always send link state.
 * r7 comes from rfu_uniProcessRecvChunk's result, since that call changes it. */
void ready_uni_send_if_flagged(void) {
    call_rfu_uniProcessRecvChunk_result recv = call_rfu_uniProcessRecvChunk();

    /* Only the low byte of r0 is tested (lsl #24; cmp #0). */
    if ((u8)recv.r0 != 0) {
        u8 slot_id = rfuSlotId;
        call_rfu_UNI_readySendData(slot_id);
    }

    /* Link-state send with r0 = 1. Its flags and r1..r12 are left as the callee leaves them. */
    call_rfu_sendLinkState(1, recv.r7);
}

/* Thin adapter: r8, r9, r11, r12 are the values on entry. */
Next rfu_readyUniSendIfFlagged(void) {
    ready_uni_send_if_flagged();
    RETURN_TO_CALLER();
}

/* ── rfu_uniProcessRecvChunk ── */
void clear_recv_new_data_flag(u8 channel);
void prepare_link_state(u8 *arg0, u32 arg1);
u32 rfu_queue_push_entry(u32 block, u32 size);
void advance_tick_counter(void);

/* rfu_uniProcessRecvChunk (08149150-08149220).
 * Takes one received chunk through the UNI state machine. */

enum {
    UNI_STATE_IDLE = 0x8F,         /* connection idle: nothing to process */
    UNI_STATE_PUSH_FAILED = 0x83,  /* queue push failed */
    RECV_LINK_BUFFER_BYTES = 0x40, /* size handed over when preparing the link state */
    COMPLETION_PACKET_BYTES = 0x0C /* packet queued for sending */
};

/* Take one received chunk through the UNI state machine.
 * The result pairs "a chunk was pending" with a mask that is all ones only
 * when the chunk arrived out of sequence. */
struct RecvChunkResult process_recv_chunk(void) {
    u8 slot, fresh_seq, link_seq;
    RfuSlotState *info;

    /* Nothing to do while the connection is idle. */
    if (uniConnectionState == UNI_STATE_IDLE) {
        return (struct RecvChunkResult){0, 0};
    }

    /* Find this slot's receive buffer; stop if no chunk is pending. */
    slot = rfuSlotId;
    info = off_2010CA0[slot];
    if (info->unk_12 == 0) {
        return (struct RecvChunkResult){0, 0};
    }

    /* A chunk is pending: clear its new-data flag. */
    clear_recv_new_data_flag(slot);

    fresh_seq = byte_2010220[0];
    link_seq = unk_20103A0.unk_3C;

    if ((u8)(fresh_seq + 1) == link_seq) {
        /* In sequence: prepare the link state and push the queue entry. */
        prepare_link_state((u8 *)&unk_20103A0, RECV_LINK_BUFFER_BYTES);
        uniConnectionState = 1;

        if (rfu_queue_push_entry(A_byte_2010390, COMPLETION_PACKET_BYTES) != 0) {
            uniConnectionState = UNI_STATE_PUSH_FAILED;
        } else {
            /* Push succeeded: count one more tick and advance the timer. */
            byte_201039C++;
            advance_tick_counter();
        }

        /* Sync the fresh-sequence byte with the link state and reset the counter. */
        byte_2010220[0] = unk_20103A0.unk_3C;
        word_2010420[0] = 0;
        return (struct RecvChunkResult){1, 0};
    }

    /* Out of sequence: count the chunk in the statistics halfwords. */
    if (fresh_seq == link_seq) {
        word_2010400[0]++;
        word_2010420[0]++;
    } else {
        word_2010428[0]++;
    }
    return (struct RecvChunkResult){1, -1};
}

/* r0 = 1 if a chunk was pending, else 0.
 * r3 = &unk_20103A0 on the out-of-sequence path, &byte_200AC20 (left by the queue push)
 * on the in-sequence path, and the entry value on the no-chunk paths.
 * r4-r6 are restored as the original's pop does. */
Next rfu_uniProcessRecvChunk(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    struct RecvChunkResult res = process_recv_chunk();
    R0 = res.r0;
    R3 = (A_unk_20103A0 & res.r3_mask) | (A_byte_200AC20 & (0 - res.r0) & ~res.r3_mask) | (R3 & (res.r0 - 1));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
