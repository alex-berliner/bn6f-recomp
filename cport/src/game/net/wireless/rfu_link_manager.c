/*
 * net/wireless/rfu_link_manager.c
 * Connects, keeps and drops wireless partners on top of the adapter library.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── rfu_softResetLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3, r5, r7, r8, r12;
} call_rfu_REQBN_softReset_and_checkID_result_rfu_softResetLinkState;
/* register form: generated wrapper: rfu_REQBN_softReset_and_checkID has no typed C interface yet */
static inline call_rfu_REQBN_softReset_and_checkID_result_rfu_softResetLinkState
call_rfu_REQBN_softReset_and_checkID_rfu_softResetLinkState(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_REQBN_softReset_and_checkID);
    return (call_rfu_REQBN_softReset_and_checkID_result_rfu_softResetLinkState){R0, R3, R5, R7, R8, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_reqEndConnection_result_rfu_softResetLinkState;
/* register form: generated wrapper: rfu_reqEndConnection has no typed C interface yet */
static inline call_rfu_reqEndConnection_result_rfu_softResetLinkState call_rfu_reqEndConnection_rfu_softResetLinkState(
    void) {
    GUEST_CALL(rfu_reqEndConnection);
    return (call_rfu_reqEndConnection_result_rfu_softResetLinkState){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

#define RFU_SOFT_RESET_ID 0x8001 /* ID check result from a soft-reset wireless adapter */

/* Soft-reset the wireless adapter, clear the link state at eStruct200FE00 and end any
 * connection. Returns the adapter ID check result. */
/* register form: the original holds the old link state in r2 across the call to
 * rfu_reqEndConnection, which can return r2 untouched to this function's callers. It takes no
 * r2 argument, so r2 has to be set before the call. */
u32 soft_reset_link_state(u32 r6) {
    u32 adapter_id = call_rfu_REQBN_softReset_and_checkID_rfu_softResetLinkState(r6).r0;
    if (adapter_id == RFU_SOFT_RESET_ID) {
        ST8(A_byte_200FE08, 1);
    }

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
SendDataResult send_data_in_frame(u8 clockChange, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* rfu_sendLinkState: 08144DB0-08144DF0 THUMB, bn6f libs.s:1910.
 * Sends one link-state byte through rfu_REQ_sendData. If the first byte of the
 * link status at dword_2010CC0 is zero, the sent value is the ready flag at
 * byte_200FE02 (1 when ready, else 0). Otherwise the pending flag at
 * byte_200FE03 is cleared and the byte passed in is sent. Returns what the send
 * request leaves behind. The carried values are only forwarded to the send
 * request. */
SendDataResult send_link_state(u8 requested_value, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d,
                               u32 carried_e, u32 carried_f) {
    u8 link_busy = *(u8 *)dword_2010CC0;
    u8 value_to_send = requested_value;

    if (link_busy == 0) {
        /* Idle link: report the ready flag. */
        if (byte_200FE02 == 1) {
            value_to_send = 1;
        } else {
            value_to_send = 0;
        }
    } else {
        /* Link busy: clear the pending flag and send the requested value. */
        byte_200FE03 = 0;
    }

    return send_data_in_frame(value_to_send, carried_a, carried_b, carried_c, carried_d, carried_e, carried_f);
}

Next rfu_sendLinkState(void) {
    u32 saved_r11 = R11;
    SendDataResult result = send_link_state((u8)R0, R3, R7, R8, R9, R11, R12);
    R1 = result.r1, R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flagA, result.flagB);
    SET_FLAGS_NZ(result.nzValue);
    R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── rfu_initREQ ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_msc_callback(u32 callback);
/* generated wrapper: rfu_setMSCCallback calls its typed function set_msc_callback directly (C values, no guest registers) */
static inline void call_rfu_setMSCCallback(u32 callback) {
    set_msc_callback(callback);
}

void set_rfu_req_callback(u32 callback);

/* CpuSet: fixed source (fill), 16-bit units, 0x24 halfwords (0x48 bytes). */
#define RFU_INIT_CLEAR_MODE 0x1000024

enum {
    RFU_INIT_OK_rfu_initREQ = 0,
    RFU_INIT_NO_ARGUMENT = 4,
    RFU_INIT_STATE_UNSET = 0xFF /* initial value of the state byte after the clear */
};

/* Wireless REQ state block, layout as this function uses it. */
typedef struct {
    u16 fill_source;
    u8 pad_02[0x42];
    u32 unk_44;
} RfuInitRecord;

/* Reset the wireless adapter state block and install its MSC and connection-event
 * callbacks. Does nothing but report an error if the first value is zero. */
RfuInitResult_rfu_initREQ rfu_init_request(u32 value40, u32 value44) {
    RfuInitResult_rfu_initREQ result;

    if (value40 == 0) {
        result.status = RFU_INIT_NO_ARGUMENT;
        result.flag_lhs = value40; /* flags of the zero check: value40 - 0 */
        result.flag_rhs = 0;
        return result;
    }

    /* Zero the block's first halfword and use it as the fixed source that fills the whole block. */
    RfuInitRecord *state = (RfuInitRecord *)&eStruct200FE00;
    state->fill_source = 0;
    bios_cpu_set((const void *)(uintptr_t)A_eStruct200FE00, A_eStruct200FE00, RFU_INIT_CLEAR_MODE);

    byte_200FE06 = RFU_INIT_STATE_UNSET;
    dword_200FE40 = value40;
    state->unk_44 = value44;

    call_rfu_setMSCCallback(A_rfu_runMscCallback_8145D54 + 1);
    set_rfu_req_callback(A_rfu_handleConnectionEvent + 1);

    result.status = RFU_INIT_OK_rfu_initREQ;
    result.flag_lhs = RFU_INIT_OK_rfu_initREQ;
    result.flag_rhs = 0;
    return result;
}

Next rfu_initREQ(void) {
    RfuInitResult_rfu_initREQ result = rfu_init_request(R0, R1);
    RETURN_TO_CALLER();
}

/* ── rfu_clearConnectionInfo ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum {
    CPUSET_FILL = 0x01000000,         /* CpuSet mode: repeat one source halfword */
    CONNECTION_INFO_HALFWORDS = 0x20, /* 0x40 bytes */
    CONNECTION_INFO_NONE = 0xFF
};

/* Reset the wireless adapter's connection info: zero the whole block,
 * then set its byte at offset 6 to 0xFF. */
void clear_connection_info(void) {
    const u16 zero = 0;
    bios_cpu_set(&zero, A_eStruct200FE00, CPUSET_FILL | CONNECTION_INFO_HALFWORDS);
    byte_200FE06 = CONNECTION_INFO_NONE;
}

/* rfu_clearConnectionInfo() -> r1, r2, r3 as CpuSet leaves them */
Next rfu_clearConnectionInfo(void) {
    clear_connection_info();
    R1 = A_eStruct200FE00;
    R2 = CPUSET_FILL | CONNECTION_INFO_HALFWORDS;
    R3 = BIOS_CPU_SET_RETURN;
    RETURN_TO_CALLER();
}

/* ── rfu_initConnState ── */
ConnStateRegs clear_conn_state(void);

enum {
    INITIAL_CONN_PHASE = 2 /* value the connection state starts in for a new target */
};

/* rfu_initConnState: clear the RFU connection state, then fill the state block
 * from the connection record `conn`. Also returns the record's byte at +0x10, which
 * the original's final compare tests. */
InitConnStateResult init_conn_state(Rec_init_conn_state_conn *conn) {
    InitConnStateResult result;
    result.cleared = clear_conn_state();

    byte_200FE04 = 1;
    byte_200FE05 = INITIAL_CONN_PHASE;
    dword_200FE3C = (uintptr_t)conn;
    byte_200FE09 = conn->unk_11;
    word_200FE32 = conn->unk_12;
    word_200FE18 = conn->unk_14;

    result.hasFlagByte = conn->unk_10;
    if (result.hasFlagByte != 0) {
        byte_200FE0B = 1;
    }
    return result;
}

/* rfu_initConnState(r0 = connection record) */
Next rfu_initConnState(void) {
    InitConnStateResult result = init_conn_state(G(Rec_init_conn_state_conn, R0));
    R2 = 1;
    R3 = result.cleared.slot_count;
    /* The original's last flag setter is cmp r0, #0 on the loaded byte. */
    SET_FLAGS_CMP(result.hasFlagByte, 0);
    RETURN_TO_CALLER();
}

/* ── rfu_clearConnState ── */
/* rfu_clearConnState (08144EA4): reset the RFU connection-state block at eStruct200FE00.
 * Clears the state bytes, sets byte +6 to 0xFF, and zeroes two tables of
 * CONN_SLOT_COUNT halfwords each.
 * Returns where the second table's walk ended, its start and the slot count. */
enum { CONN_SLOT_COUNT = 4, CONN_UNK_06_SENTINEL = 0xFF };

/* The two per-slot tables of eStruct200FE00, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x28];
    u16 unk_28[CONN_SLOT_COUNT]; /* first slot table */
    u8 pad_30[4];
    u16 unk_34[CONN_SLOT_COUNT]; /* second slot table */
} ConnSlotTables;

ConnStateRegs clear_conn_state(void) {
    Rec_eStruct200FE00 *state = &eStruct200FE00;
    ConnSlotTables *tables = (ConnSlotTables *)&eStruct200FE00;

    /* Reset the single-byte connection state fields. */
    state->unk_04 = 0;
    state->unk_05 = 0;
    state->unk_06 = CONN_UNK_06_SENTINEL;
    state->unk_07 = 0;
    state->unk_10 = 0;
    state->unk_0C = 0;
    state->unk_24 = 0;
    state->unk_30 = 0;

    /* Zero both halfword tables, one slot at a time. */
    for (u32 slot = 0; slot < CONN_SLOT_COUNT; slot++) {
        tables->unk_28[slot] = 0;
        tables->unk_34[slot] = 0;
    }

    /* Loop exit state: last entry of the second table, that table, slot count. */
    ConnStateRegs end = {(uintptr_t)&tables->unk_34[CONN_SLOT_COUNT - 1], (uintptr_t)tables->unk_34, CONN_SLOT_COUNT};
    return end;
}

Next rfu_clearConnState(void) {
    ConnStateRegs regs = clear_conn_state();
    R2 = regs.table_address;
    R3 = regs.slot_count;
    SET_FLAGS_CMP(R3, 3); /* the loop's exit compare: CMP r3, #3 */
    RETURN_TO_CALLER();
}

/* ── eStruct200FE00_setUnk04To15h ── */
enum {
    STRUCT_200FE00_UNK04_MARK = 0x15 /* value this function puts in the byte at eStruct200FE00 + 0x04 */
};

/* Mark the byte at offset 4 of the eStruct200FE00 block. */
void set_eStruct200FE00_unk04_to_15h(void) {
    byte_200FE04 = STRUCT_200FE00_UNK04_MARK; /* same address as eStruct200FE00 + 0x4 */
}

/* eStruct200FE00_setUnk04To15h: no inputs or outputs. */
Next eStruct200FE00_setUnk04To15h(void) {
    set_eStruct200FE00_unk04_to_15h();
    RETURN_TO_CALLER();
}

/* ── rfu_setStateWithHalfwordList_8144EF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
/* generated wrapper: rfu_fireConnCallbackAndClearState calls its typed function fire_conn_callback_and_clear_state directly (C values, no guest registers) */
static inline u32 call_rfu_fireConnCallbackAndClearState_sub_8144EF8(u32 command, u32 r1) {
    return fire_conn_callback_and_clear_state((u8)command, (u8)r1).message;
}

u32 get_master_slave_status(void);
/* generated wrapper: rfu_getMasterSlave calls its typed function get_master_slave_status directly (C values, no guest registers) */
static inline u32 call_rfu_getMasterSlave_sub_8144EF8(void) {
    return get_master_slave_status();
}

enum {
    /* link states */
    LINK_STATE_IDLE_rfu_setStateWithHalfwordList_8144EF8 = 0,
    LINK_STATE_START_WITH_MODE = 5,
    LINK_STATE_RESTARTABLE = 8,
    LINK_STATE_START_WITHOUT_MODE = 9,

    /* new value of a nonzero byte_200FE0B when starting without the mode */
    LINK_PENDING_RESTART = 2,

    /* step status */
    LINK_OK = 0,
    LINK_ERROR_BUSY = 1,
    LINK_ERROR_SLAVE = 2,
    LINK_ERROR_NO_TERMINATOR = 4,

    /* connection callback arguments on an error */
    LINK_ERROR_CALLBACK_COMMAND = 0xF3,
    LINK_ERROR_CALLBACK_RESULT = 1,

    /* halfword list */
    LIST_MAX_ENTRIES = 16,
    LIST_TERMINATOR = 0xFFFF
};

/* Link state block from its state byte on, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    const u16 *List;
    u8 pad_20[0x2];
    u16 unk_22;
} RfuSendListRecord;

/* Result of one connection step: the status (an error, or LINK_OK) and a second
 * value, which is the callback's leftover on an error and the terminator's list
 * index on success. */

/* Index of the first terminator among the first LIST_MAX_ENTRIES halfwords of
 * the list, or LIST_MAX_ENTRIES if there is none. */
static u32 find_list_terminator(const u16 *list) {
    u32 i;
    for (i = 0; i < LIST_MAX_ENTRIES; i++) {
        if (list[i] == LIST_TERMINATOR) {
            return i;
        }
    }
    return LIST_MAX_ENTRIES;
}

/* Record the link error, fire the error connection callback, and return the
 * error as the step status. */
static ConnStepResult_sub_8144EF8 report_status(u32 status) {
    word_200FE14.unk_00 = status;
    u32 callback_leftover =
        call_rfu_fireConnCallbackAndClearState_sub_8144EF8(LINK_ERROR_CALLBACK_COMMAND, LINK_ERROR_CALLBACK_RESULT);
    return (ConnStepResult_sub_8144EF8){status, callback_leftover};
}

/* One step of the link-connection state machine.
 *   mode:  0, 1, or a larger value from the caller (stored as the mode byte)
 *   arg_b: halfword stored to the 0x1A field
 *   arg_c: halfword stored to the 0x26 field
 *   list:  terminated halfword list, its address stored to the 0x20 field */
ConnStepResult_sub_8144EF8 step_link_connection(u32 mode, u32 arg_b, u32 arg_c, const u16 *list) {
    u8 state = byte_200FE04;

    /* Busy unless idle, or restartable with mode 1. */
    bool busy = (state != LINK_STATE_IDLE_rfu_setStateWithHalfwordList_8144EF8) &&
                !(state == LINK_STATE_RESTARTABLE && mode == 1);
    if (busy) {
        return report_status(LINK_ERROR_BUSY);
    }

    /* Master/slave check: only the low byte of the return value matters. */
    if ((u8)call_rfu_getMasterSlave_sub_8144EF8() == 0) {
        return report_status(LINK_ERROR_SLAVE);
    }

    u32 terminator_index = find_list_terminator(list);
    if (terminator_index == LIST_MAX_ENTRIES) {
        return report_status(LINK_ERROR_NO_TERMINATOR);
    }

    /* Success: update the link state block. */
    if (mode > 1) {
        byte_200FE07 = 1;
        mode = 1;
        arg_b = 0;
    } else {
        byte_200FE07 = 0;
    }

    if (mode != 0) {
        byte_200FE04 = LINK_STATE_START_WITH_MODE;
    } else {
        byte_200FE04 = LINK_STATE_START_WITHOUT_MODE;
        if (byte_200FE0B != 0) {
            byte_200FE0B = LINK_PENDING_RESTART;
        }
    }

    byte_200FE06 = mode;
    word_200FE1A = arg_b;

    RfuSendListRecord *link = (RfuSendListRecord *)&byte_200FE04;
    link->unk_22 = arg_c;
    link->List = list;

    return (ConnStepResult_sub_8144EF8){LINK_OK, terminator_index};
}

/* rfu_setStateWithHalfwordList_8144EF8(r0 = mode, r1 = arg_b, r2 = arg_c, r3 = list_ptr) -> r0 */
Next rfu_setStateWithHalfwordList_8144EF8(void) {
    u32 saved_r4 = R4;
    /* The original restores r1 (saved lr) and r3 (saved r8) from the stack on return. */
    u32 return_addr = LR, entry_r8 = R8;

    ConnStepResult_sub_8144EF8 res = step_link_connection((u8)R0, (u16)R1, (u16)R2, G(const u16, R3));

    R0 = res.status;
    R2 = res.r2;
    R1 = return_addr, R3 = entry_r8, R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_childConnRequest ── */
ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
u32 get_master_slave_status(void);

/* Reason codes: stored in word_200FE14 and returned when a request is refused. */
enum {
    CONN_REQUEST_OK = 0,
    CONN_REQUEST_BAD_STATE = 1,
    CONN_REQUEST_NOT_CHILD_CAPABLE = 2, /* the master/slave status was 0 */
    CONN_REQUEST_UNKNOWN_PARENT = 3
};

enum {
    CHILD_CONN_CALLBACK_COMMAND = 0xF3, /* callback command for a refused child connection request */

    /* connection states and steps (byte_200FE04, byte_200FE05) */
    CONN_STATE_IDLE = 0,
    CONN_STATE_RESTARTABLE_FIRST = 9, /* first of the states that accept a new request */
    CONN_STATE_RESTARTABLE_SPAN = 2,  /* how far that range extends past its first state */
    CONN_STEP_END_PREVIOUS = 11,
    CONN_STEP_START_CONNECT = 12,
    CONN_STEP_POLL_CONNECT = 13,

    LINK_PHASE_CONNECT_REQUESTED = 7 /* byte_200FE07, only replaces a nonzero value */
};

/* layout as this function uses it: one parent found by the scan */
typedef struct {
    u16 id;
    u8 pad_02[30];
} ChildConnParentEntry;

/* layout as this function uses it: the list of parents found by the scan */
typedef struct {
    u8 pad_00[8];
    u8 parent_count;
    u8 pad_09[11];
    ChildConnParentEntry parents[];
} ChildConnScanList;

/* Record why the request was refused and report it to the connection callback. */
static u32 reject_conn_request(u32 reason) {
    word_200FE14.unk_00 = reason;
    fire_conn_callback_and_clear_state(CHILD_CONN_CALLBACK_COMMAND, 1);
    return reason;
}

/* Index of the parent with this ID in the scan list, or the list's size if absent. */
static u32 find_parent_index(u32 parent_id) {
    const ChildConnScanList *scan = ((ChildConnScanList *)dword_2010CC0);
    u32 parent_count = scan->parent_count;
    u32 index;

    for (index = 0; index < parent_count; index++) {
        if (scan->parents[index].id == parent_id) {
            break;
        }
    }
    return index;
}

/* Start connecting to a parent as a wireless adapter child.
 * Returns 0 if the request was set up, else the reason it was refused. */
static u32 request_child_connection(u16 parent_id, u16 param) {
    u32 state, index, parent_count;

    state = byte_200FE04;
    /* only allowed when idle or in the restartable states */
    if (state != CONN_STATE_IDLE && (state - CONN_STATE_RESTARTABLE_FIRST) > CONN_STATE_RESTARTABLE_SPAN) {
        return reject_conn_request(CONN_REQUEST_BAD_STATE);
    }
    if ((u8)get_master_slave_status() == 0) {
        return reject_conn_request(CONN_REQUEST_NOT_CHILD_CAPABLE);
    }

    index = find_parent_index(parent_id);
    parent_count = ((ChildConnScanList *)dword_2010CC0)->parent_count;
    if (parent_count == 0 || index == parent_count) {
        return reject_conn_request(CONN_REQUEST_UNKNOWN_PARENT);
    }

    /* queue the connect step and the one after it */
    state = byte_200FE04;
    if (state == CONN_STATE_IDLE || state == CONN_STATE_RESTARTABLE_FIRST) {
        byte_200FE04 = CONN_STEP_START_CONNECT;
        byte_200FE05 = CONN_STEP_POLL_CONNECT;
    } else {
        byte_200FE04 = CONN_STEP_END_PREVIOUS;
        byte_200FE05 = CONN_STEP_START_CONNECT;
    }
    word_200FE1E = parent_id;
    word_200FE1A = param;
    if (byte_200FE07 != 0) {
        byte_200FE07 = LINK_PHASE_CONNECT_REQUESTED;
    }
    return CONN_REQUEST_OK;
}

/* rfu_childConnRequest(r0 = parent ID, r1 = parameter) -> r0 = result.
 * r3 ends as the entry value of r8 (the original pops its saved r8 through r3). */
Next rfu_childConnRequest(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    R0 = request_child_connection((u16)R0, (u16)R1);
    R3 = R8 = saved_r8;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_endSlotConnections ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ForceDisconnectResult force_disconnect(u32 reason, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
/* generated wrapper: rfu_forceDisconnect calls its typed function force_disconnect directly (C values, no guest registers) */
static inline void call_rfu_forceDisconnect_rfu_endSlotConnections(u32 reason, u32 r7, u32 r8, u32 r9, u32 r11,
                                                                   u32 r12) {
    force_disconnect(reason, r7, r8, r9, r11, r12);
}

ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
/* generated wrapper: rfu_fireConnCallbackAndClearState calls its typed function fire_conn_callback_and_clear_state directly (C values, no guest registers) */
static inline void call_rfu_fireConnCallbackAndClearState_rfu_endSlotConnections(u32 command, u32 r1) {
    fire_conn_callback_and_clear_state((u8)command, (u8)r1);
}

/* End the RFU link connections in slotMask (one bit per child slot): drop them from the
 * connected set, clear their per-slot halfwords, force-disconnect those the library still
 * reports, and notify the connection callback.
 * r8, r9, r11 and r12 are only passed through to rfu_forceDisconnect. */

/* register form: the callees run with this function's stack frame below SP and its working
 * values still live in r1-r6 (rfu_forceDisconnect hands several of them back), so that guest
 * state is set up as the original has it, and r4-r7 are restored from the frame's values. */
static void end_slot_connections(u32 slotMask, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    SP -= 20;
    ST32(SP, savedR4);
    ST32(SP + 4, savedR5);
    ST32(SP + 8, savedR6);
    ST32(SP + 12, savedR7);
    ST32(SP + 16, LR);

    u32 slots = slotMask & 0xFF;
    u32 connectedAddr = A_eStruct200FE00 + 0x30;
    u32 slotHalfwords = connectedAddr + 4;
    u32 connected = LD8(connectedAddr);

    if ((slots & connected) != 0) {
        ST8(connectedAddr, connected & ~slots);
        for (u32 slot = 0; slot < 4; slot++) {
            if ((slots >> slot) & 1) {
                ST16(slotHalfwords + slot * 2, 0);
            }
        }

        u32 linked = LD8(LD32(A_dword_2010CC0) + 3) & slots;

        R1 = slots;
        R2 = 0;
        R3 = slotHalfwords;
        R4 = linked;
        R5 = 1;
        R6 = A_eStruct200FE00;
        R7 = A_dword_2010CC0;

        if (linked != 0) {
            call_rfu_forceDisconnect_rfu_endSlotConnections(linked, A_dword_2010CC0, r8, r9, r11, r12);
        }

        ST16(A_word_200FE14, linked);
        call_rfu_fireConnCallbackAndClearState_rfu_endSlotConnections(0x33, linked);
    }

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    SP += 20;
}

/* rfu_endSlotConnections(r0 = slot mask) */
Next rfu_endSlotConnections(void) {
    u32 saved_r9 = R9, saved_r11 = R11;
    end_slot_connections(R0, R8, R9, R11, R12);
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── rfu_updateConnState ── */
/* States of the link manager (the state byte of the connection struct). */
enum {
    LINK_STATE_START_SEARCH_CHILD = 5,
    LINK_STATE_POLL_SEARCH_CHILD = 6,
    LINK_STATE_END_SEARCH_CHILD = 7,
    LINK_STATE_WAIT_CHILD_NAME = 8,
    LINK_STATE_START_SEARCH_PARENT = 9,
    LINK_STATE_POLL_SEARCH_PARENT = 10,
    LINK_STATE_END_SEARCH_PARENT = 11,
    LINK_STATE_START_CONNECT_PARENT = 12,
    LINK_STATE_POLL_CONNECT_PARENT = 13,
    LINK_STATE_END_CONNECT_PARENT = 14,
    LINK_STATE_WAIT_SEND_NAME = 15,
    LINK_STATE_START_RECOVERY = 16,
    LINK_STATE_POLL_RECOVERY = 17,
    LINK_STATE_END_RECOVERY = 18,
    LINK_STATE_FORCED_STOP = 0x17
};

/* Message codes given to the connection callback. */
enum {
    LINK_MSG_SEARCH_CHILD_EXPIRED = 0x13,
    LINK_MSG_SEARCH_PARENT_EXPIRED = 0x21,
    LINK_MSG_CONNECT_PARENT_FAILED = 0x23,
    LINK_MSG_RECOVERY_FAILED = 0x33,
    LINK_MSG_MANAGER_STOPPED = 0x43
};

enum {
    RECOVERY_FAILED_PARAM_COUNT = 1,
    LAST_LINK_SLOT = 3 /* the clear ends by comparing its slot count with this */
};

/* Link status record that dword_2010CC0 points to; layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 linkLossSlotFlag;
} RfuUpdateConnStateRecord;

ConnStateRegs clear_conn_state(void);
ForceDisconnectResult force_disconnect(u32 reason, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d,
                                       u32 carried_e);
ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);

/* Fires the connection callback with a message code and its parameter count. */
static ConnUpdateOutcome report_link_message(u8 message, u8 param_count) {
    ConnCallbackResult fired = fire_conn_callback_and_clear_state(message, param_count);
    return (ConnUpdateOutcome){fired.message, fired.carry, fired.overflow};
}

/* Drops the link and marks the manager as force-stopped. */
static ConnUpdateOutcome clear_link(u32 *link_value) {
    ConnStateRegs cleared = clear_conn_state();
    u32 count = cleared.slot_count;
    ConnUpdateOutcome out;

    byte_200FE04 = LINK_STATE_FORCED_STOP;
    *link_value = count;
    out.message = cleared.table_address;
    out.carry = count >= LAST_LINK_SLOT;
    out.overflow = (((count ^ LAST_LINK_SLOT) & (count ^ (count - LAST_LINK_SLOT))) >> 31) != 0;
    return out;
}

/* Link recovery is being stopped: restore the saved state pair, disconnect the lost
 * slots, record them and report that recovery failed. */
static ConnUpdateOutcome abort_link_recovery(u32 *link_value, u32 context_a, u32 context_b, u32 context_c,
                                             u32 context_d, u32 context_e) {
    byte_200FE04 = byte_200FE11;
    byte_200FE05 = byte_200FE12;
    force_disconnect(((const RfuUpdateConnStateRecord *)dword_2010CC0)->linkLossSlotFlag, context_a, context_b,
                     context_c, context_d, context_e);
    *link_value = A_pSTWIWork;
    /* The pointer is read again after the call. */
    word_200FE14.unk_00 = ((const RfuUpdateConnStateRecord *)dword_2010CC0)->linkLossSlotFlag;
    return report_link_message(LINK_MSG_RECOVERY_FAILED, RECOVERY_FAILED_PARAM_COUNT);
}

/* Connection-state update for the RFU link: a non-zero request clears the link,
 * otherwise the current state is wound down and, once idle, reported. */
ConnUpdateOutcome advance_link_state_rfu_updateConnState(u8 request, u32 *link_value, u32 context_a, u32 context_b,
                                                         u32 context_c, u32 context_d, u32 context_e) {
    u8 message = 0;

    byte_200FE07 = 0; /* cleared on every path */

    if (request != 0) {
        return clear_link(link_value);
    }

    switch (byte_200FE04) {
    case LINK_STATE_START_SEARCH_CHILD:
        byte_200FE04 = LINK_STATE_WAIT_CHILD_NAME;
        byte_200FE05 = 0;
        message = LINK_MSG_SEARCH_CHILD_EXPIRED;
        break;
    case LINK_STATE_POLL_SEARCH_CHILD:
    case LINK_STATE_END_SEARCH_CHILD:
        byte_200FE04 = LINK_STATE_END_SEARCH_CHILD;
        byte_200FE05 = LINK_STATE_WAIT_CHILD_NAME;
        break;
    case LINK_STATE_WAIT_CHILD_NAME:
        break;
    case LINK_STATE_START_SEARCH_PARENT:
        byte_200FE05 = 0;
        byte_200FE04 = 0;
        message = LINK_MSG_SEARCH_PARENT_EXPIRED;
        break;
    case LINK_STATE_POLL_SEARCH_PARENT:
    case LINK_STATE_END_SEARCH_PARENT:
        byte_200FE04 = LINK_STATE_END_SEARCH_PARENT;
        byte_200FE05 = 0;
        break;
    case LINK_STATE_START_CONNECT_PARENT:
        byte_200FE05 = 0;
        byte_200FE04 = 0;
        message = LINK_MSG_CONNECT_PARENT_FAILED;
        break;
    case LINK_STATE_POLL_CONNECT_PARENT:
    case LINK_STATE_END_CONNECT_PARENT:
        byte_200FE04 = LINK_STATE_END_CONNECT_PARENT;
        break;
    case LINK_STATE_WAIT_SEND_NAME:
        break;
    case LINK_STATE_START_RECOVERY:
        return abort_link_recovery(link_value, context_a, context_b, context_c, context_d, context_e);
    case LINK_STATE_POLL_RECOVERY:
    case LINK_STATE_END_RECOVERY:
        byte_200FE04 = LINK_STATE_END_RECOVERY;
        break;
    default:
        /* Any other state: reset both bytes and report that the manager stopped. */
        byte_200FE05 = 0;
        byte_200FE04 = 0;
        message = LINK_MSG_MANAGER_STOPPED;
        break;
    }

    /* A non-zero state means nothing is reported yet; comparing it with 0 leaves
     * carry set and overflow clear. */
    if (byte_200FE04 != 0) {
        return (ConnUpdateOutcome){message, true, false};
    }

    return report_link_message(message, 0);
}

Next rfu_updateConnState(void) {
    u32 return_address = LR, saved_r4 = R4, saved_r5 = R5, saved_r9 = R9, saved_r11 = R11;
    ConnUpdateOutcome r = advance_link_state_rfu_updateConnState((u8)R0, &R3, R7, R8, R9, R11, R12);
    R0 = return_address, R2 = r.message;
    R4 = saved_r4, R5 = saved_r5, R9 = saved_r9, R11 = saved_r11;
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_pollLinkWatchdog ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r4, r5, r8, r10, r11, r12;
} call_rfu_REQBN_watchLink_result;
/* register form: generated wrapper: rfu_REQBN_watchLink has no typed C interface yet */
static inline call_rfu_REQBN_watchLink_result call_rfu_REQBN_watchLink(u32 r0, u32 r1, u32 r2, u32 r3, u32 r9, u32 r11,
                                                                       u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQBN_watchLink);
    return (call_rfu_REQBN_watchLink_result){R2, R4, R5, R8, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r10, r11, r12;
} call_rfu_forceDisconnect_result_rfu_pollLinkWatchdog;
/* register form: generated wrapper: rfu_forceDisconnect has no typed C interface yet */
static inline call_rfu_forceDisconnect_result_rfu_pollLinkWatchdog call_rfu_forceDisconnect_rfu_pollLinkWatchdog(
    u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_forceDisconnect);
    return (call_rfu_forceDisconnect_result_rfu_pollLinkWatchdog){R3, R4, R5, R6, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog
call_rfu_fireConnCallbackAndClearState_rfu_pollLinkWatchdog(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog){R2, R3, R4,  R5,  R6, R7,
                                                                                R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r7, r8, r9, r10, r11, r12;
} call_rfu_reqEndConnection_result_rfu_pollLinkWatchdog;
/* register form: generated wrapper: rfu_reqEndConnection has no typed C interface yet */
static inline call_rfu_reqEndConnection_result_rfu_pollLinkWatchdog call_rfu_reqEndConnection_rfu_pollLinkWatchdog(
    void) {
    GUEST_CALL(rfu_reqEndConnection);
    return (call_rfu_reqEndConnection_result_rfu_pollLinkWatchdog){R2, R7, R8, R9, R10, R11, R12};
}

/* Link state block (eStruct200FE00) */
#define LINK_ACTIVE_SLOTS (A_eStruct200FE00 + 0x30) /* u8: slot mask being timed */
#define LINK_SLOT_TIMERS  (A_eStruct200FE00 + 0x34) /* u16[4]: countdown per slot */

#define LINK_SLOT_COUNT 4
/* The original's frame: 7 saved registers plus the 4-byte watch buffer. */
#define WATCHDOG_FRAME_SIZE 32

/* Add every newly lost slot to the active mask and start its countdown. */
static void start_slot_timers(u32 lost_addr) {
    u32 slot;

    for (slot = 0; slot < LINK_SLOT_COUNT; slot++) {
        if ((LD8(lost_addr) >> slot) & 1) {
            ST8(LINK_ACTIVE_SLOTS, (1u << slot) | LD8(LINK_ACTIVE_SLOTS));
            ST16(LINK_SLOT_TIMERS + slot * 2, LD16(A_word_200FE32));
        }
    }
}

/* Stop the countdown of every active slot reported in the mask at recovered_addr. */
static void stop_slot_timers(u32 recovered_addr) {
    u32 slot;

    for (slot = 0; slot < LINK_SLOT_COUNT; slot++) {
        if (((LD8(LINK_ACTIVE_SLOTS) >> slot) & 1) && ((LD8(recovered_addr) >> slot) & 1)) {
            ST16(LINK_SLOT_TIMERS + slot * 2, 0);
        }
    }
}

/* Count down the active slots; returns the mask of those that just timed out. */
static u32 tick_slot_timers(void) {
    u32 expired = 0;
    u32 slot;

    for (slot = 0; slot < LINK_SLOT_COUNT; slot++) {
        u32 timer_addr, timer;

        if (!((LD8(LINK_ACTIVE_SLOTS) >> slot) & 1)) {
            continue;
        }

        timer_addr = LINK_SLOT_TIMERS + slot * 2;
        timer = LD16(timer_addr);
        if (timer == 0) {
            continue;
        }

        timer--;
        ST16(timer_addr, timer);
        if ((u16)timer == 0) {
            u32 bit = 1u << slot;

            ST8(LINK_ACTIVE_SLOTS, LD8(LINK_ACTIVE_SLOTS) & ~bit);
            expired |= bit;
        }
    }
    return expired;
}

/* Poll the wireless adapter for lost links, and disconnect slots that are lost or time out. */
/* register form: rfu_REQBN_watchLink writes into a 4-byte stack buffer passed by guest address;
 * r4-r9 are also restored here because the callee wrappers load some of them. */
LinkWatchdogResult poll_link_watchdog(u32 watch_arg, u32 r9, u32 r11, u32 r12) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    u32 saved_r7 = R7, saved_r8 = R8, saved_r9 = R9;
    LinkWatchdogResult result;
    u32 lost_addr, reason_addr, recovered_addr;
    u32 disconnected = 0;
    u32 r2;

    SP -= WATCHDOG_FRAME_SIZE;
    lost_addr = SP;          /* mask of slots whose link was lost */
    reason_addr = SP + 1;    /* why it was lost */
    recovered_addr = SP + 2; /* mask of slots that recovered */

    {
        call_rfu_REQBN_watchLink_result watch =
            call_rfu_REQBN_watchLink(watch_arg, lost_addr, reason_addr, recovered_addr, r9, r11, r12);
        r2 = watch.r2;
        r11 = watch.r11;
        r12 = watch.r12;
    }

    if (LD8(lost_addr) != 0) {
        ST16(A_word_200FE14, LD8(lost_addr));
        ST16(A_word_200FE16, LD8(reason_addr));

        if (LD8(A_byte_200FE09) != 0) {
            ST8(A_byte_200FE0A, 1);
            if (LD8(A_byte_200FE06) == 0 && LD8(reason_addr) == 0) {
                ST8(A_byte_200FE0A, 4);
            }

            if (LD8(A_byte_200FE0A) == 1) {
                /* give the lost slots some time to come back */
                start_slot_timers(lost_addr);
                r9 = LINK_SLOT_TIMERS;
                R12 = A_eStruct200FE00; /* the original's loop keeps the struct's address there */
                {
                    call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog fired =
                        call_rfu_fireConnCallbackAndClearState_rfu_pollLinkWatchdog(0x31, 1);
                    r11 = fired.r11;
                    r12 = fired.r12;
                }
            } else {
                ST8(A_byte_200FE0A, 0);
                {
                    call_rfu_forceDisconnect_result_rfu_pollLinkWatchdog forced =
                        call_rfu_forceDisconnect_rfu_pollLinkWatchdog(LD8(lost_addr), recovered_addr, 0, r9, r11, r12);
                    r11 = forced.r11;
                    r12 = forced.r12;
                }
                disconnected = 1;
                {
                    call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog fired =
                        call_rfu_fireConnCallbackAndClearState_rfu_pollLinkWatchdog(0x33, 1);
                    r11 = fired.r11;
                    r12 = fired.r12;
                }
            }
        } else {
            {
                call_rfu_forceDisconnect_result_rfu_pollLinkWatchdog forced =
                    call_rfu_forceDisconnect_rfu_pollLinkWatchdog(LD8(lost_addr), recovered_addr, 0, r9, r11, r12);
                r11 = forced.r11;
                r12 = forced.r12;
            }
            disconnected = 1;
            {
                call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog fired =
                    call_rfu_fireConnCallbackAndClearState_rfu_pollLinkWatchdog(0x30, 2);
                r11 = fired.r11;
                r12 = fired.r12;
            }
        }

        {
            call_rfu_reqEndConnection_result_rfu_pollLinkWatchdog ended =
                call_rfu_reqEndConnection_rfu_pollLinkWatchdog();
            r2 = ended.r2;
            r11 = ended.r11;
            r12 = ended.r12;
        }
    }

    if (LD8(LD32(A_dword_2010CC0)) == 1) {
        if (LD8(recovered_addr) != 0) {
            stop_slot_timers(recovered_addr);
            ST8(LINK_ACTIVE_SLOTS, LD8(LINK_ACTIVE_SLOTS) & ~LD8(recovered_addr));
            ST16(A_word_200FE14, LD8(recovered_addr));
            {
                call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog fired =
                    call_rfu_fireConnCallbackAndClearState_rfu_pollLinkWatchdog(0x32, 1);
                r2 = fired.r2;
                r11 = fired.r11;
                r12 = fired.r12;
            }
        }

        if (LD8(LINK_ACTIVE_SLOTS) != 0) {
            u32 expired = tick_slot_timers();

            r2 = LINK_SLOT_COUNT;
            if (expired != 0) {
                {
                    call_rfu_forceDisconnect_result_rfu_pollLinkWatchdog forced =
                        call_rfu_forceDisconnect_rfu_pollLinkWatchdog(expired, recovered_addr, disconnected, r9, r11,
                                                                      r12);
                    r11 = forced.r11;
                    r12 = forced.r12;
                }
                disconnected = 1;
                ST16(A_word_200FE14, expired);
                {
                    call_rfu_fireConnCallbackAndClearState_result_rfu_pollLinkWatchdog fired =
                        call_rfu_fireConnCallbackAndClearState_rfu_pollLinkWatchdog(0x33, 1);
                    r2 = fired.r2;
                }
            }
        }

        if (LD8(LINK_ACTIVE_SLOTS) == 0) {
            ST8(A_byte_200FE0A, 0);
        }
    }

    SP += WATCHDOG_FRAME_SIZE;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;

    result.disconnected = disconnected;
    result.r2 = r2;
    return result;
}

/* rfu_pollLinkWatchdog(r0 = watch argument) -> r0 = 1 if a link was disconnected */
Next rfu_pollLinkWatchdog(void) {
    u32 return_address = LR;
    LinkWatchdogResult result = poll_link_watchdog((u16)R0, R9, R11, R12);
    R0 = result.disconnected;
    R1 = return_address; /* the original pops its return address into r1 */
    R2 = result.r2;
    R3 = R8; /* and the saved r8 into r3 */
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

ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
/* generated wrapper: rfu_fireConnCallbackAndClearState calls its typed function fire_conn_callback_and_clear_state directly (C values, no guest registers) */
static inline void call_rfu_fireConnCallbackAndClearState(u32 command, u32 r1) {
    fire_conn_callback_and_clear_state((u8)command, (u8)r1);
}

typedef struct {
    u32 leftover_1, leftover_2, leftover_3, leftover_4, leftover_5, leftover_6, leftover_7, leftover_8, leftover_9,
        leftover_10, leftover_11, leftover_12;
    bool zero, negative, carry, overflow;
} call_rfu_reqEndConnection_result;
/* register form: generated wrapper: rfu_reqEndConnection has no typed C interface yet */
static inline call_rfu_reqEndConnection_result call_rfu_reqEndConnection(void) {
    GUEST_CALL(rfu_reqEndConnection);
    return (call_rfu_reqEndConnection_result){
        R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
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
    u32 saved_r4 = R4;
    handle_rfu_vblank_connection();
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_stepConnectionStateMachine_81453F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r12;
} call_e_advanceScrollWrap_result;
/* register form: generated wrapper: e_advanceScrollWrap has no typed C interface yet */
static inline call_e_advanceScrollWrap_result call_e_advanceScrollWrap(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_advanceScrollWrap);
    return (call_e_advanceScrollWrap_result){R2, R12};
}

typedef struct {
    u32 r2, r3;
} call_rfu_waitREQComplete_result_rfu_stepConnectionStateMachine_81453F0;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_rfu_stepConnectionStateMachine_81453F0
call_rfu_waitREQComplete_rfu_stepConnectionStateMachine_81453F0(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_rfu_stepConnectionStateMachine_81453F0){R2, R3};
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0;
/* register form: generated wrapper: rfu_softResetLinkState has no typed C interface yet */
static inline call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0
call_rfu_softResetLinkState_rfu_stepConnectionStateMachine_81453F0(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_softResetLinkState);
    return (call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0){R0, R3, R4,  R5,  R6, R7,
                                                                                       R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0
call_rfu_fireConnCallbackAndClearState_rfu_stepConnectionStateMachine_81453F0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_stepConnectionStateMachine_81453F0){R4, R5,  R6,  R7, R8,
                                                                                                  R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_reset_result;
/* register form: generated wrapper: rfu_REQ_reset has no typed C interface yet */
static inline call_rfu_REQ_reset_result call_rfu_REQ_reset(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_reset);
    return (call_rfu_REQ_reset_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_configSystem_result;
/* register form: generated wrapper: rfu_REQ_configSystem has no typed C interface yet */
static inline call_rfu_REQ_configSystem_result call_rfu_REQ_configSystem(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9,
                                                                         u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_configSystem);
    return (call_rfu_REQ_configSystem_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_configGameData_result;
/* register form: generated wrapper: rfu_REQ_configGameData has no typed C interface yet */
static inline call_rfu_REQ_configGameData_result call_rfu_REQ_configGameData(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8,
                                                                             u32 r9, u32 r11) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    GUEST_CALL(rfu_REQ_configGameData);
    return (call_rfu_REQ_configGameData_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_startSearchChild_result;
/* register form: generated wrapper: rfu_REQ_startSearchChild has no typed C interface yet */
static inline call_rfu_REQ_startSearchChild_result call_rfu_REQ_startSearchChild(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                                 u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_startSearchChild);
    return (call_rfu_REQ_startSearchChild_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_pollSearchChild_result;
/* register form: generated wrapper: rfu_REQ_pollSearchChild has no typed C interface yet */
static inline call_rfu_REQ_pollSearchChild_result call_rfu_REQ_pollSearchChild(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                               u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_pollSearchChild);
    return (call_rfu_REQ_pollSearchChild_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_endSearchChild_result;
/* register form: generated wrapper: rfu_REQ_endSearchChild has no typed C interface yet */
static inline call_rfu_REQ_endSearchChild_result call_rfu_REQ_endSearchChild(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_endSearchChild);
    return (call_rfu_REQ_endSearchChild_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_startSearchParent_result;
/* register form: generated wrapper: rfu_REQ_startSearchParent has no typed C interface yet */
static inline call_rfu_REQ_startSearchParent_result call_rfu_REQ_startSearchParent(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                                   u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_startSearchParent);
    return (call_rfu_REQ_startSearchParent_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_pollSearchParent_result;
/* register form: generated wrapper: rfu_REQ_pollSearchParent has no typed C interface yet */
static inline call_rfu_REQ_pollSearchParent_result call_rfu_REQ_pollSearchParent(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                                 u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_pollSearchParent);
    return (call_rfu_REQ_pollSearchParent_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_endSearchParent_result;
/* register form: generated wrapper: rfu_REQ_endSearchParent has no typed C interface yet */
static inline call_rfu_REQ_endSearchParent_result call_rfu_REQ_endSearchParent(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                               u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_endSearchParent);
    return (call_rfu_REQ_endSearchParent_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_startConnectParent_result;
/* register form: generated wrapper: rfu_REQ_startConnectParent has no typed C interface yet */
static inline call_rfu_REQ_startConnectParent_result call_rfu_REQ_startConnectParent(u32 r0, u32 r7, u32 r8, u32 r9,
                                                                                     u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_startConnectParent);
    return (call_rfu_REQ_startConnectParent_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_pollConnectParent_result;
/* register form: generated wrapper: rfu_REQ_pollConnectParent has no typed C interface yet */
static inline call_rfu_REQ_pollConnectParent_result call_rfu_REQ_pollConnectParent(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                                   u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_pollConnectParent);
    return (call_rfu_REQ_pollConnectParent_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_endConnectParent_result;
/* register form: generated wrapper: rfu_REQ_endConnectParent has no typed C interface yet */
static inline call_rfu_REQ_endConnectParent_result call_rfu_REQ_endConnectParent(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                                 u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_endConnectParent);
    return (call_rfu_REQ_endConnectParent_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_CHILD_startConnectRecovery_result;
/* register form: generated wrapper: rfu_REQ_CHILD_startConnectRecovery has no typed C interface yet */
static inline call_rfu_REQ_CHILD_startConnectRecovery_result call_rfu_REQ_CHILD_startConnectRecovery(u32 r0, u32 r7,
                                                                                                     u32 r8, u32 r9,
                                                                                                     u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_CHILD_startConnectRecovery);
    return (call_rfu_REQ_CHILD_startConnectRecovery_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_CHILD_pollConnectRecovery_result;
/* register form: generated wrapper: rfu_REQ_CHILD_pollConnectRecovery has no typed C interface yet */
static inline call_rfu_REQ_CHILD_pollConnectRecovery_result call_rfu_REQ_CHILD_pollConnectRecovery(u32 r7, u32 r8,
                                                                                                   u32 r9, u32 r11,
                                                                                                   u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_CHILD_pollConnectRecovery);
    return (call_rfu_REQ_CHILD_pollConnectRecovery_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_CHILD_endConnectRecovery_result;
/* register form: generated wrapper: rfu_REQ_CHILD_endConnectRecovery has no typed C interface yet */
static inline call_rfu_REQ_CHILD_endConnectRecovery_result call_rfu_REQ_CHILD_endConnectRecovery(u32 r7, u32 r8, u32 r9,
                                                                                                 u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_CHILD_endConnectRecovery);
    return (call_rfu_REQ_CHILD_endConnectRecovery_result){R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_REQ_changeMasterSlave_result;
/* register form: generated wrapper: rfu_REQ_changeMasterSlave has no typed C interface yet */
static inline call_rfu_REQ_changeMasterSlave_result call_rfu_REQ_changeMasterSlave(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                                   u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_changeMasterSlave);
    return (call_rfu_REQ_changeMasterSlave_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12;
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
    return (call_rfu_REQ_stopMode_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_pollLinkWatchdog_result;
/* register form: generated wrapper: rfu_pollLinkWatchdog has no typed C interface yet */
static inline call_rfu_pollLinkWatchdog_result call_rfu_pollLinkWatchdog(u32 r0, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_pollLinkWatchdog);
    return (call_rfu_pollLinkWatchdog_result){R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_processConnectionState_result;
/* register form: generated wrapper: rfu_processConnectionState has no typed C interface yet */
static inline call_rfu_processConnectionState_result call_rfu_processConnectionState(u32 r11, u32 r12) {
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_processConnectionState);
    return (call_rfu_processConnectionState_result){R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_handleConnTimeout_result;
/* register form: generated wrapper: rfu_handleConnTimeout has no typed C interface yet */
static inline call_rfu_handleConnTimeout_result call_rfu_handleConnTimeout(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_handleConnTimeout);
    return (call_rfu_handleConnTimeout_result){R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

void rfu_advance_conn_state(void);
/* generated wrapper: rfu_advanceConnState calls its typed function rfu_advance_conn_state directly (C values, no guest registers) */
static inline void call_rfu_advanceConnState(void) {
    rfu_advance_conn_state();
}

typedef struct {
    u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r12;
    bool z, n, c, v;
} call_rfu_updateSendRecvTargets_result;
/* register form: generated wrapper: rfu_updateSendRecvTargets has no typed C interface yet */
static inline call_rfu_updateSendRecvTargets_result call_rfu_updateSendRecvTargets(void) {
    GUEST_CALL(rfu_updateSendRecvTargets);
    return (call_rfu_updateSendRecvTargets_result){
        R1, R2, R3, R5, R6, R7, R8, R9, R10, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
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

/* Flags the step leaves behind for its caller. */

#define KEEP_CARRIED(carried, res)                                                                                     \
    do {                                                                                                               \
        (carried).r6 = (res).r6;                                                                                       \
        (carried).r7 = (res).r7;                                                                                       \
        (carried).r8 = (res).r8;                                                                                       \
        (carried).r9 = (res).r9;                                                                                       \
        (carried).r11 = (res).r11;                                                                                     \
        (carried).r12 = (res).r12;                                                                                     \
    } while (0)

/* Issue the RFU request that belongs to the current connection state.
 * r1Out and r2Out receive the leftover values that the original leaves behind. */
static void rfu_run_state_request(u32 state, RfuCarried *regs, u32 *r1Out, u32 *r2Out) {
    /* states in range go through the jump table, whose address is left over */
    if (state - 1 <= RFU_STATE_SOFT_RESET_FINAL - 1) {
        *r1Out = A_jpt_814543E;
    }

    switch (state) {
    case RFU_STATE_SOFT_RESET_RETRY: {
        call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0 reset =
            call_rfu_softResetLinkState_rfu_stepConnectionStateMachine_81453F0(regs->r6);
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
        call_rfu_softResetLinkState_result_rfu_stepConnectionStateMachine_81453F0 reset =
            call_rfu_softResetLinkState_rfu_stepConnectionStateMachine_81453F0(regs->r6);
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
        call_rfu_REQ_reset_result res = call_rfu_REQ_reset(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_CONFIG_SYSTEM: {
        Rec_rfu_run_state_request_config *config = G(Rec_rfu_run_state_request_config, dword_200FE3C);
        u32 availSlots = config->unk_02;
        u32 maxMFrame = config->unk_00;
        u32 mcTimer = config->unk_01;
        call_rfu_REQ_configSystem_result res = call_rfu_REQ_configSystem(availSlots, maxMFrame, mcTimer, regs->r7,
                                                                         regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_CONFIG_GAME_DATA: {
        Rec_rfu_run_state_request_config *config = G(Rec_rfu_run_state_request_config, dword_200FE3C);
        u32 mbootFlag = config[1].unk_00;
        u32 serialNo = config[1].unk_02;
        u32 gameName = LD32((u32)(uintptr_t)config + 8);
        u32 userName = LD32((u32)(uintptr_t)config + 0xC);
        call_rfu_REQ_configGameData_result res =
            call_rfu_REQ_configGameData(mbootFlag, serialNo, gameName, userName, regs->r8, regs->r9, regs->r11);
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
        call_rfu_REQ_startConnectParent_result res =
            call_rfu_REQ_startConnectParent(word_200FE1E, regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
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
        u32 slot = LD8((u32)(uintptr_t)dword_2010CC0 + 3);
        call_rfu_REQ_CHILD_startConnectRecovery_result res =
            call_rfu_REQ_CHILD_startConnectRecovery(slot, regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_POLL_RECOVERY: {
        call_rfu_REQ_CHILD_pollConnectRecovery_result res =
            call_rfu_REQ_CHILD_pollConnectRecovery(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    case RFU_STATE_END_RECOVERY: {
        call_rfu_REQ_CHILD_endConnectRecovery_result res =
            call_rfu_REQ_CHILD_endConnectRecovery(regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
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
        call_rfu_REQ_stopMode_result res =
            call_rfu_REQ_stopMode(regs->r6, regs->r7, regs->r8, regs->r9, regs->r11, regs->r12);
        KEEP_CARRIED(*regs, res);
        break;
    }
    default:
        break;
    }
}

/* Advance the wireless adapter connection by one step.
 * r1Out..r3Out receive the leftover values; callees that change them overwrite these. */
RfuStepFlags rfu_step_connection(u32 scrollArg, RfuCarried regs, u32 *r1Out, u32 *r2Out, u32 *r3Out) {
    u32 gate = dword_200FE40;
    *r1Out = A_eStruct200FE00;
    *r2Out = gate;
    *r3Out = scrollArg;

    /* with the gate word clear, just drop any pending state and leave */
    if (gate == 0) {
        u32 pending = byte_200FE04;
        if (pending != 0) {
            byte_200FE04 = gate;
            return (RfuStepFlags){pending, true, false};
        }
    }

    if (byte_200FE07 != 0) {
        call_e_advanceScrollWrap_result scroll = call_e_advanceScrollWrap(scrollArg);
        regs.r12 = scroll.r12;
    }

    /* run requests; states 0x12 and 0x13 are processed again straight away */
    while (byte_200FE04 != RFU_STATE_IDLE) {
        call_rfu_waitREQComplete_rfu_stepConnectionStateMachine_81453F0();
        byte_200FE0E = 1; /* request in progress */
        rfu_run_state_request(byte_200FE04, &regs, r1Out, r2Out);
        call_rfu_waitREQComplete_rfu_stepConnectionStateMachine_81453F0();
        *r1Out = A_eStruct200FE00;
        byte_200FE0E = 0;
        if ((u8)((u32)byte_200FE04 - 0x12) > 1) {
            break;
        }
    }

    if (LD8((u32)(uintptr_t)dword_2010CC0) == 1) {
        call_rfu_pollLinkWatchdog_result watchdog = call_rfu_pollLinkWatchdog(0, regs.r9, regs.r11, regs.r12);
        u32 handled = watchdog.r0 << 24;
        if (handled != 0) {
            return (RfuStepFlags){handled, true, false};
        }
        KEEP_CARRIED(regs, watchdog);
    }

    call_rfu_processConnectionState_result processed = call_rfu_processConnectionState(regs.r11, regs.r12);
    KEEP_CARRIED(regs, processed);
    call_rfu_handleConnTimeout_result timeout =
        call_rfu_handleConnTimeout(regs.r7, regs.r8, regs.r9, regs.r11, regs.r12);
    KEEP_CARRIED(regs, timeout);
    call_rfu_advanceConnState();
    call_rfu_updateSendRecvTargets_result targets = call_rfu_updateSendRecvTargets();

    u32 value = targets.z ? 0 : (targets.n ? 0x80000000u : 1);
    return (RfuStepFlags){value, targets.c, targets.v};
}

/* register form: the callees leave addresses of their own frames in r2, so they run below the original's saved r4 and
 * lr on the guest stack; C has no such frame */
RfuStepFlags step_below_saved_registers(u32 scrollArg, u32 savedR4, u32 returnAddress) {
    SP -= 8;
    ST32(SP, savedR4);
    ST32(SP + 4, returnAddress);
    RfuStepFlags flags = rfu_step_connection(scrollArg, (RfuCarried){R6, R7, R8, R9, R11, R12}, &R1, &R2, &R3);
    SP += 8;
    return flags;
}

Next rfu_stepConnectionStateMachine_81453F0(void) {
    u32 returnAddress = LR, savedR4 = R4;
    RfuStepFlags flags = step_below_saved_registers(R0, savedR4, returnAddress);
    R4 = savedR4;
    cpu.c = flags.carry;
    cpu.v = flags.overflow;
    RETURN_TO_CALLER();
}

/* ── e_advanceScrollWrap ── */
UnsignedModResult unsigned_mod32(u32 dividend, u32 divisor, u32 quotient_in, u32 mark_in);

/* Values of the step byte at byte_200FE07 */
enum {
    SCROLL_STEP_START = 1,   /* set up the first leg from a new position */
    SCROLL_STEP_SPLIT = 2,   /* the position is partway through a period */
    SCROLL_STEP_ALIGNED = 3, /* the position is exactly on a period boundary */
    SCROLL_STEP_HOLD = 4,
    SCROLL_STEP_WRAP = 5, /* first leg done: move on to the wrapped part */
    SCROLL_STEP_WRAPPED = 6
};

enum {
    SCROLL_PERIOD = 0x8C,     /* length of one wrap of the scroll position */
    SCROLL_HOLD_COUNT = 0x28, /* counter value set when the hold begins */
    SCROLL_REQUEST_LEG = 5,   /* byte_200FE04 value when a leg begins */
    SCROLL_REQUEST_HOLD = 9   /* byte_200FE04 value when the hold begins */
};

/* What the last remainder calculation left behind, or the values passed in if none changed them */

/* Advance the wrapping scroll state at eStruct200FE00 by one step.
 * `position` is only used on the START step, where it is split into the
 * offset within the period and the distance left to the end of it.
 * `quotient` and `mark` are the incoming division by-products, which are
 * only sometimes overwritten. */
ScrollWrapResult advance_scroll_wrap(u32 position, u32 quotient, u32 mark) {
    if (byte_200FE07 == SCROLL_STEP_WRAP) {
        u32 remaining = word_200FE1C;

        quotient = 1;
        byte_200FE06 = 1;
        byte_200FE04 = SCROLL_REQUEST_LEG;
        word_200FE1A = remaining;
        /* with nothing left over, start again right away */
        byte_200FE07 = remaining != 0 ? SCROLL_STEP_WRAPPED : SCROLL_STEP_START;
    }

    if (byte_200FE07 == SCROLL_STEP_START) {
        UnsignedModResult split;

        byte_200FE06 = 1;
        byte_200FE04 = SCROLL_REQUEST_LEG;

        split = unsigned_mod32(position, SCROLL_PERIOD, quotient, mark);
        quotient = split.quotient;
        mark = split.mark;

        word_200FE1A = split.remainder;
        word_200FE1C = SCROLL_PERIOD - split.remainder;
        byte_200FE07 = split.remainder != 0 ? SCROLL_STEP_SPLIT : SCROLL_STEP_ALIGNED;
    }

    if (byte_200FE07 == SCROLL_STEP_ALIGNED) {
        byte_200FE06 = 0;
        word_200FE1A = SCROLL_HOLD_COUNT;
        byte_200FE07 = SCROLL_STEP_HOLD;
        byte_200FE04 = SCROLL_REQUEST_HOLD;
    }

    return (ScrollWrapResult){quotient, mark};
}

/* e_advanceScrollWrap(r0 = position) -> r2, r12: the remainder calculation's by-products */
Next e_advanceScrollWrap(void) {
    ScrollWrapResult res = advance_scroll_wrap(R0, R2, R12);
    R2 = res.quotient;
    R12 = res.mark;
    RETURN_TO_CALLER();
}

/* ── rfu_handleConnectionEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r6, r7, r8, r9, r10, r12;
} call_rfu_buildConnectedIdBitmap_result;
/* register form: generated wrapper: rfu_buildConnectedIdBitmap has no typed C interface yet */
static inline call_rfu_buildConnectedIdBitmap_result call_rfu_buildConnectedIdBitmap(void) {
    GUEST_CALL(rfu_buildConnectedIdBitmap);
    return (call_rfu_buildConnectedIdBitmap_result){R0, R2, R6, R7, R8, R9, R10, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_fireConnCallbackAndClearState_result_rfu_handleConnectionEvent;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_handleConnectionEvent
call_rfu_fireConnCallbackAndClearState_rfu_handleConnectionEvent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_handleConnectionEvent){R1, R2, R3, R4,  R5,  R6,
                                                                                     R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r9, r10, r11, r12;
} call_rfu_REQ_endSearchParent_result_rfu_handleConnectionEvent;
/* register form: generated wrapper: rfu_REQ_endSearchParent has no typed C interface yet */
static inline call_rfu_REQ_endSearchParent_result_rfu_handleConnectionEvent
call_rfu_REQ_endSearchParent_rfu_handleConnectionEvent(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_endSearchParent);
    return (call_rfu_REQ_endSearchParent_result_rfu_handleConnectionEvent){R4, R5, R6, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3;
    bool z, n, c, v;
} call_rfu_waitREQComplete_result_rfu_handleConnectionEvent;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_rfu_handleConnectionEvent
call_rfu_waitREQComplete_rfu_handleConnectionEvent(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_rfu_handleConnectionEvent){
        R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

ConnectParentResult get_connect_parent_status(u8 *out_first, u8 *out_second);
typedef struct {
    u32 status;
    u32 state_ptr;
} call_rfu_getConnectParentStatus_result;
/* generated wrapper: rfu_getConnectParentStatus calls its typed function get_connect_parent_status directly (C values, no guest registers) */
static inline call_rfu_getConnectParentStatus_result call_rfu_getConnectParentStatus(u8 *out_first, u8 *out_second) {
    ConnectParentResult result = get_connect_parent_status(out_first, out_second);
    return (call_rfu_getConnectParentStatus_result){result.status, result.state_ptr};
}

u32 child_get_connect_recovery_status(u8 *status_out);
typedef struct {
    u32 result;
    u32 status_out;
} call_rfu_CHILD_getConnectRecoveryStatus_result;
/* generated wrapper: rfu_CHILD_getConnectRecoveryStatus calls its typed function child_get_connect_recovery_status directly (C values, no guest registers) */
static inline call_rfu_CHILD_getConnectRecoveryStatus_result call_rfu_CHILD_getConnectRecoveryStatus(u8 *status_out) {
    u32 result = child_get_connect_recovery_status(status_out);
    return (call_rfu_CHILD_getConnectRecoveryStatus_result){result, (u32)(uintptr_t)status_out};
}

typedef struct {
    u32 r3, r4, r5, r6, r9, r10, r11, r12;
} call_rfu_forceDisconnect_result_rfu_handleConnectionEvent;
/* register form: generated wrapper: rfu_forceDisconnect has no typed C interface yet */
static inline call_rfu_forceDisconnect_result_rfu_handleConnectionEvent
call_rfu_forceDisconnect_rfu_handleConnectionEvent(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_forceDisconnect);
    return (call_rfu_forceDisconnect_result_rfu_handleConnectionEvent){R3, R4, R5, R6, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r8, r9, r10;
} call_rfu_clearSlot_result_rfu_handleConnectionEvent;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_handleConnectionEvent call_rfu_clearSlot_rfu_handleConnectionEvent(u32 r0,
                                                                                                               u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_handleConnectionEvent){R5, R6, R7, R8, R9, R10};
}

typedef struct {
    u32 r0, r2, r9, r10, r12;
} call_rfu_NI_CHILD_setSendGameName_result;
/* register form: generated wrapper: rfu_NI_CHILD_setSendGameName has no typed C interface yet */
static inline call_rfu_NI_CHILD_setSendGameName_result call_rfu_NI_CHILD_setSendGameName(u32 r0, u32 r1, u32 r4, u32 r5,
                                                                                         u32 r6, u32 r7, u32 r8,
                                                                                         u32 r9) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_NI_CHILD_setSendGameName);
    return (call_rfu_NI_CHILD_setSendGameName_result){R0, R2, R9, R10, R12};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_rfu_reqEndConnection_result_rfu_handleConnectionEvent;
/* register form: generated wrapper: rfu_reqEndConnection has no typed C interface yet */
static inline call_rfu_reqEndConnection_result_rfu_handleConnectionEvent
call_rfu_reqEndConnection_rfu_handleConnectionEvent(void) {
    GUEST_CALL(rfu_reqEndConnection);
    return (call_rfu_reqEndConnection_result_rfu_handleConnectionEvent){
        R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r6, r9, r10, r11, r12;
} call_rfu_REQ_RFUStatus_result;
/* register form: generated wrapper: rfu_REQ_RFUStatus has no typed C interface yet */
static inline call_rfu_REQ_RFUStatus_result call_rfu_REQ_RFUStatus(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_RFUStatus);
    return (call_rfu_REQ_RFUStatus_result){R6, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2;
} call_rfu_getRFUStatus_result;
/* register form: generated wrapper: rfu_getRFUStatus has no typed C interface yet */
static inline call_rfu_getRFUStatus_result call_rfu_getRFUStatus(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_getRFUStatus);
    return (call_rfu_getRFUStatus_result){R1, R2};
}

Rec_read_drac_ack_recv *rfu_get_stwi_recv_buffer(void);
/* generated wrapper: rfu_getSTWIRecvBuffer calls its typed function rfu_get_stwi_recv_buffer directly (C values, no guest registers) */
static inline u32 call_rfu_getSTWIRecvBuffer_rfu_handleConnectionEvent(void) {
    Rec_read_drac_ack_recv *result = rfu_get_stwi_recv_buffer();
    return (u32)(uintptr_t)result;
}

typedef struct {
    u32 r1, r2, r3, r5, r7, r8, r9, r10, r11, r12;
} call_rfu_pollLinkWatchdog_result_rfu_handleConnectionEvent;
/* register form: generated wrapper: rfu_pollLinkWatchdog has no typed C interface yet */
static inline call_rfu_pollLinkWatchdog_result_rfu_handleConnectionEvent
call_rfu_pollLinkWatchdog_rfu_handleConnectionEvent(u32 r0, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_pollLinkWatchdog);
    return (call_rfu_pollLinkWatchdog_result_rfu_handleConnectionEvent){R1, R2, R3, R5, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r6, r8, r9, r10, r12;
} call_rfu_disconnectSlots_result;
/* register form: generated wrapper: rfu_disconnectSlots has no typed C interface yet */
static inline call_rfu_disconnectSlots_result call_rfu_disconnectSlots(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_disconnectSlots);
    return (call_rfu_disconnectSlots_result){R4, R6, R8, R9, R10, R12};
}

typedef struct {
    u32 r1, r2, r6, r8, r9, r10, r11, r12;
} call_rfu_handleDisconnectPacket_result;
/* register form: generated wrapper: rfu_handleDisconnectPacket has no typed C interface yet */
static inline call_rfu_handleDisconnectPacket_result call_rfu_handleDisconnectPacket(void) {
    GUEST_CALL(rfu_handleDisconnectPacket);
    return (call_rfu_handleDisconnectPacket_result){R1, R2, R6, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2;
} call_rfu_clearConnectionInfo_result;
/* register form: generated wrapper: rfu_clearConnectionInfo has no typed C interface yet */
static inline call_rfu_clearConnectionInfo_result call_rfu_clearConnectionInfo(void) {
    GUEST_CALL(rfu_clearConnectionInfo);
    return (call_rfu_clearConnectionInfo_result){R1, R2};
}

/* Fields of the wireless link state at eStruct200FE00 */
enum {
    CONN_SLOT_MASK = 0x00, /* connected slots */
    CONN_SLOT_COUNT_rfu_handleConnectionEvent = 0x01,
    CONN_FLAG_02 = 0x02,
    CONN_STATE = 0x04,
    CONN_NEXT_STATE = 0x05,
    CONN_FLAG_06 = 0x06,
    CONN_RECOVERY_MODE = 0x07,
    CONN_FLAG_0A = 0x0A,
    CONN_SEARCH_STOPPED = 0x0B,
    CONN_FLAG_0D = 0x0D,
    CONN_AWAITING_EVENT = 0x0E,
    CONN_FLAG_0F = 0x0F,
    CONN_SLOT = 0x10,
    CONN_SAVED_STATE = 0x11,
    CONN_SAVED_NEXT = 0x12,
    CONN_EVENT_PARAM = 0x14,
    CONN_EVENT_STATUS = 0x16,
    CONN_TIMER = 0x1A,
    CONN_TIMER_RELOAD = 0x1C,
    CONN_CALLBACK_CODE = 0x1E,
    CONN_LOST_MASK = 0x24,
    CONN_LOST_TIME = 0x26,
    CONN_LOST_TIMERS = 0x28, /* u16 per slot */
    CONN_RECOVERING_MASK = 0x30,
    CONN_SLOT_TIMERS = 0x34 /* u16 per slot */
};

/* Stack frame: a scratch byte for the status callees, then the caller's saved values */
enum {
    FRAME_SAVED_8 = 0x04,
    FRAME_SAVED_4 = 0x08,
    FRAME_SAVED_5 = 0x0C,
    FRAME_SAVED_6 = 0x10,
    FRAME_SAVED_7 = 0x14,
    FRAME_RETURN = 0x18,
    FRAME_SIZE_rfu_handleConnectionEvent = 0x1C
};

/* The caller's values that are kept on the stack for the duration of the call */
typedef struct {
    u32 keep4, keep5, keep6, keep7, keep8, return_address;
} SavedValues;

/* What this function hands back: callee leftovers, final flags and the restored values */
typedef struct {
    u32 r1, r2, r9, r11, r12;
    u32 flag_value;
    bool carry, overflow;
    SavedValues saved;
} ConnResult;

/* Run the game's connection callback for `code` */
static void conn_fire_callback(ConnResult *out, u32 code, u32 arg) {
    call_rfu_fireConnCallbackAndClearState_result_rfu_handleConnectionEvent r =
        call_rfu_fireConnCallbackAndClearState_rfu_handleConnectionEvent(code, arg);
    out->r1 = r.r1;
    out->r2 = r.r2;
    out->r9 = r.r9;
    out->r11 = r.r11;
    out->r12 = r.r12;
}

static void conn_end_connection(ConnResult *out) {
    call_rfu_reqEndConnection_result_rfu_handleConnectionEvent r =
        call_rfu_reqEndConnection_rfu_handleConnectionEvent();
    out->r1 = r.r1;
    out->r2 = r.r2;
    out->r9 = r.r9;
    out->r11 = r.r11;
    out->r12 = r.r12;
    out->flag_value = r.z ? 0 : r.n ? 0x80000000u : 1;
    out->carry = r.c;
    out->overflow = r.v;
}

static void conn_force_disconnect(ConnResult *out, u32 slots, u32 base, u32 event) {
    call_rfu_forceDisconnect_result_rfu_handleConnectionEvent r =
        call_rfu_forceDisconnect_rfu_handleConnectionEvent(slots, base, event, out->r9, out->r11, out->r12);
    out->r9 = r.r9;
    out->r11 = r.r11;
    out->r12 = r.r12;
}

static void conn_wait_request(ConnResult *out) {
    call_rfu_waitREQComplete_result_rfu_handleConnectionEvent r = call_rfu_waitREQComplete_rfu_handleConnectionEvent();
    out->r1 = r.r1;
    out->r2 = r.r2;
    out->flag_value = r.z ? 0 : r.n ? 0x80000000u : 1;
    out->carry = r.c;
    out->overflow = r.v;
}

/* Count a u16 timer down; true on the tick where it reaches zero */
static bool conn_tick_timer(u32 timer) {
    u32 left = LD16(timer);
    if (left == 0) {
        return false;
    }
    left--;
    ST16(timer, left);
    return (u16)left == 0;
}

static void conn_set_both_states(u32 state) {
    ST8(A_eStruct200FE00 + CONN_NEXT_STATE, state);
    ST8(A_eStruct200FE00 + CONN_STATE, state);
}

/* The state machine step for an event the link was waiting on */
static void conn_handle_awaited_event(ConnResult *out, u32 event, u32 status, u8 *buf) {
    const u32 conn = A_eStruct200FE00;

    switch (event) {
    case 0x10:
        if (status == 0) {
            ST8(conn + CONN_STATE, LD8(conn + CONN_NEXT_STATE));
            ST8(conn + CONN_NEXT_STATE, 4);
        }
        break;

    case 0x16:
        if (status == 0) {
            conn_set_both_states(0);
            conn_fire_callback(out, 0, 0);
        }
        break;

    case 0x17:
        if (status == 0) {
            ST8(conn + CONN_STATE, LD8(conn + CONN_NEXT_STATE));
            ST8(conn + CONN_NEXT_STATE, 0);
        }
        break;

    case 0x19:
        if (status == 0) {
            conn_set_both_states(6);
        }
        break;

    case 0x1A:
        if (conn_tick_timer(conn + CONN_TIMER)) {
            ST8(conn + CONN_STATE, 7);
            ST8(conn + CONN_NEXT_STATE, 8);
        }
        break;

    case 0x1B:
        if (status == 0) {
            ST8(conn + CONN_STATE, LD8(conn + CONN_NEXT_STATE));
            ST8(conn + CONN_NEXT_STATE, 0);
            if (LD8(conn + CONN_RECOVERY_MODE) == 0) {
                conn_fire_callback(out, 0x13, 0);
            }
        }
        break;

    case 0x1C:
        if (status == 0) {
            if (LD8(conn + CONN_SEARCH_STOPPED) == 1) {
                u32 left = LD16(conn + CONN_TIMER);
                if (left > 1) {
                    ST16(conn + CONN_TIMER, left - 1);
                }
            }
            conn_set_both_states(0xA);
        }
        break;

    case 0x1D: /* waiting for children to connect */
        if (status == 0) {
            call_rfu_buildConnectedIdBitmap_result built = call_rfu_buildConnectedIdBitmap();
            u32 connected = built.r0 & 0xFF;
            out->r2 = built.r2;
            out->r9 = built.r9;
            out->r12 = built.r12;
            ST8((u32)(uintptr_t)buf, connected);
            ST16(conn + CONN_EVENT_PARAM, connected);
            if (connected != 0) {
                conn_fire_callback(out, 0x20, 1);
            }
            if (LD8(conn + CONN_SEARCH_STOPPED) != 0 && LD16(conn + CONN_TIMER) != 1 &&
                LD8(LD32(A_dword_2010CC0) + 8) == 4) {
                call_rfu_REQ_endSearchParent_result_rfu_handleConnectionEvent ended =
                    call_rfu_REQ_endSearchParent_rfu_handleConnectionEvent(conn, event, out->r9, out->r11, out->r12);
                out->r9 = ended.r9;
                out->r11 = ended.r11;
                out->r12 = ended.r12;
                conn_wait_request(out);
                ST8(conn + CONN_STATE, 9);
                ST8(conn + CONN_SEARCH_STOPPED, 1);
            }
        }
        if (conn_tick_timer(conn + CONN_TIMER)) {
            ST8(conn + CONN_STATE, 0xB);
            ST8(conn + CONN_NEXT_STATE, 0);
        }
        break;

    case 0x1E:
        if (status == 0) {
            u32 next = LD8(conn + CONN_NEXT_STATE);
            ST8(conn + CONN_STATE, next);
            u32 mode = LD8(conn + CONN_RECOVERY_MODE);
            out->r2 = conn;
            if (mode == 0) {
                if (next == 0) {
                    conn_fire_callback(out, 0x21, 0);
                }
            } else if (mode != 7) {
                ST8(conn + CONN_STATE, 5);
                ST8(conn + CONN_RECOVERY_MODE, 5);
            }
        }
        break;

    case 0x1F:
        if (status == 0) {
            conn_set_both_states(0xD);
        }
        break;

    case 0x20:
        if (status == 0) {
            call_rfu_getConnectParentStatus_result parent = call_rfu_getConnectParentStatus(buf, G(u8, A_byte_200FE10));
            out->r2 = parent.state_ptr;
            if ((u16)parent.status == 0 && LD8((u32)(uintptr_t)buf) == 0) {
                ST8(conn + CONN_STATE, 0xE);
            }
        }
        if (conn_tick_timer(conn + CONN_TIMER)) {
            ST8(conn + CONN_STATE, 0xE);
        }
        break;

    case 0x21: /* result of connecting to a parent */
        if (status == 0) {
            call_rfu_getConnectParentStatus_result parent = call_rfu_getConnectParentStatus(buf, G(u8, A_byte_200FE10));
            out->r2 = parent.state_ptr;
            if ((u16)parent.status != 0) {
                break;
            }
            if (LD8((u32)(uintptr_t)buf) == 0) {
                ST8(conn + CONN_STATE, 0x13);
                ST8(conn + CONN_NEXT_STATE, 0xF);
                ST16(conn + CONN_CALLBACK_CODE, 0x22);
                ST16(conn + CONN_EVENT_PARAM, LD8(conn + CONN_SLOT));
            } else {
                conn_set_both_states(0);
                ST16(conn + CONN_CALLBACK_CODE, 0x23);
                ST16(conn + CONN_EVENT_PARAM, LD8((u32)(uintptr_t)buf));
                if (LD8(conn + CONN_RECOVERY_MODE) != 0) {
                    ST8(conn + CONN_RECOVERY_MODE, 3);
                    ST8(conn + CONN_STATE, 9);
                }
            }
            conn_fire_callback(out, LD8(conn + CONN_CALLBACK_CODE), 1);
            ST16(conn + CONN_CALLBACK_CODE, 0);
        }
        break;

    case 0x27:
        if (status == 0) {
            u32 next = LD8(conn + CONN_NEXT_STATE);
            if (next == 0x16) {
                ST8(conn + CONN_STATE, LD8(conn + CONN_SAVED_STATE));
                ST8(conn + CONN_NEXT_STATE, LD8(conn + CONN_SAVED_NEXT));
                ST8(conn + CONN_FLAG_02, 1);
                conn_fire_callback(out, 0x41, 0);
            } else if (next == 0xF) {
                ST8(conn + CONN_STATE, next);
                ST8(conn + CONN_FLAG_02, 1);
                conn_fire_callback(out, 0x41, 0);

                u32 slot = LD8(conn + CONN_SLOT);
                u32 slot_bit = slot < 32 ? 1u << slot : 0;
                ST8(conn + CONN_LOST_MASK, slot_bit | LD8(conn + CONN_LOST_MASK));
                u32 lost_timer = conn + CONN_LOST_TIMERS + (LD8(conn + CONN_SLOT) << 1);
                ST16(lost_timer, LD16(conn + CONN_LOST_TIME));

                call_rfu_clearSlot_result_rfu_handleConnectionEvent cleared =
                    call_rfu_clearSlot_rfu_handleConnectionEvent(4, LD8(conn + CONN_SLOT));
                out->r9 = cleared.r9;
                call_rfu_NI_CHILD_setSendGameName_result named = call_rfu_NI_CHILD_setSendGameName(
                    LD8(conn + CONN_SLOT), 0xE, (u32)(uintptr_t)buf, conn, status, 0, event, out->r9);
                out->r2 = named.r2;
                out->r9 = named.r9;
                out->r12 = named.r12;
                ST8((u32)(uintptr_t)buf, named.r0);

                if ((u8)named.r0 != 0) {
                    conn_set_both_states(0);
                    conn_end_connection(out);
                    u32 link = LD32(A_dword_2010CC0);
                    u32 slots = LD8(link + 2);
                    conn_force_disconnect(out, LD8(link + 3) | slots, 0, event);
                    ST16(conn + CONN_EVENT_PARAM, LD8((u32)(uintptr_t)buf));
                    conn_fire_callback(out, 0x25, 1);
                }
            }
        }
        break;

    case 0x32: /* pick the first slot that is not yet in the mask */
        if (status == 0) {
            u32 link = LD32(A_dword_2010CC0);
            out->r2 = A_dword_2010CC0;
            ST16(conn + CONN_EVENT_PARAM, LD8(link + 3));
            conn_set_both_states(0x11);
            ST8(conn + CONN_SLOT, 0);
            if ((LD8(link + 3) & 1) == 0) {
                for (;;) {
                    u32 slot = LD8(conn + CONN_SLOT) + 1;
                    ST8(conn + CONN_SLOT, slot);
                    if ((u8)slot > 3) {
                        break;
                    }
                    u32 mask = LD8(LD32(A_dword_2010CC0) + 3);
                    if ((mask >> LD8(conn + CONN_SLOT)) & 1) {
                        break;
                    }
                }
            }
        }
        break;

    case 0x33: { /* recovering a lost connection */
        if (status == 0) {
            call_rfu_CHILD_getConnectRecoveryStatus_result recovery = call_rfu_CHILD_getConnectRecoveryStatus(buf);
            if ((u16)recovery.result == 0 && LD8((u32)(uintptr_t)buf) <= 1) {
                ST8(conn + CONN_STATE, 0x12);
            }
        }
        u32 slot = LD8(conn + CONN_SLOT);
        out->r2 = conn;
        if (conn_tick_timer(conn + CONN_SLOT_TIMERS + (slot << 1))) {
            ST8(conn + CONN_STATE, 0x12);
        }
        break;
    }

    case 0x34: /* recovery finished */
        if (status == 0) {
            call_rfu_CHILD_getConnectRecoveryStatus_result recovery = call_rfu_CHILD_getConnectRecoveryStatus(buf);
            out->r2 = recovery.status_out;
            if ((u16)recovery.result != 0) {
                break;
            }
            if (LD8((u32)(uintptr_t)buf) == 0) {
                ST8(conn + CONN_STATE, 0x13);
                ST8(conn + CONN_NEXT_STATE, 0x16);
                ST16(conn + CONN_CALLBACK_CODE, 0x32);
            } else {
                conn_set_both_states(0);
                conn_force_disconnect(out, LD8(LD32(A_dword_2010CC0) + 3), conn, event);
                ST16(conn + CONN_CALLBACK_CODE, 0x33);
            }
            ST16(conn + CONN_SLOT_TIMERS + (LD8(conn + CONN_SLOT) << 1), 0);
            ST8(conn + CONN_RECOVERING_MASK, 0);
            ST8(conn + CONN_FLAG_0A, 0);
            conn_fire_callback(out, LD8(conn + CONN_CALLBACK_CODE), 1);
            ST16(conn + CONN_CALLBACK_CODE, 0);
        }
        break;

    case 0x3D:
        if (status == 0) {
            conn_set_both_states(0);
            conn_fire_callback(out, 0x42, 0);
        }
        break;
    }
}

/* Event 0x30: the adapter reports which slots dropped */
static void conn_handle_slots_dropped(ConnResult *out, u32 buf) {
    const u32 conn = A_eStruct200FE00;
    u32 packet = call_rfu_getSTWIRecvBuffer_rfu_handleConnectionEvent();
    u32 dropped = LD8(packet + 8);
    ST16(conn + CONN_EVENT_PARAM, dropped);
    call_rfu_disconnectSlots_result disconnected = call_rfu_disconnectSlots(dropped);
    out->r9 = disconnected.r9;
    out->r12 = disconnected.r12;

    u32 recovering = LD8(conn + CONN_RECOVERING_MASK);
    if (recovering != 0) {
        ST8(conn + CONN_RECOVERING_MASK, recovering & ~LD8(conn + CONN_EVENT_PARAM));
        for (u32 slot = 0; slot <= 3; slot++) {
            if ((LD16(conn + CONN_EVENT_PARAM) >> slot) & 1) {
                ST16(conn + CONN_SLOT_TIMERS + (slot << 1), 0);
            }
        }
        if (LD8(conn + CONN_FLAG_06) == 0) {
            conn_set_both_states(0);
        }
    }

    u32 slot_mask = LD8(conn + CONN_SLOT_MASK);
    ST8(buf, LD8(conn + CONN_EVENT_PARAM) & slot_mask);
    for (u32 slot = 0; slot <= 3; slot++) {
        if ((LD8(buf) >> slot) & 1) {
            u32 count = LD8(conn + CONN_SLOT_COUNT_rfu_handleConnectionEvent);
            if (count != 0) {
                ST8(conn + CONN_SLOT_COUNT_rfu_handleConnectionEvent, count - 1);
            }
        }
    }
    u32 lost = LD8(conn + CONN_EVENT_PARAM);
    ST8(conn + CONN_SLOT_MASK, LD8(conn + CONN_SLOT_MASK) & ~lost);

    u32 mode = LD8(conn + CONN_RECOVERY_MODE);
    out->r1 = mode;
    out->r2 = A_dword_2010CC0;

    bool check_idle = true;
    if (mode != 0) {
        if (LD8(LD32(A_dword_2010CC0)) != 0xFF) {
            check_idle = false;
        } else if (mode == 8) {
            ST16(conn + CONN_TIMER, LD16(conn + CONN_TIMER_RELOAD));
            ST8(conn + CONN_RECOVERY_MODE, 6);
            ST8(conn + CONN_STATE, 6);
        } else if ((u8)(LD8(conn + CONN_STATE) - 6) > 1) {
            ST8(conn + CONN_RECOVERY_MODE, 1);
            ST8(conn + CONN_STATE, 5);
        }
    }
    if (check_idle && LD8(LD32(A_dword_2010CC0)) == 0xFF && LD8(conn + CONN_STATE) == 0) {
        ST8(conn + CONN_FLAG_06, 0xFF);
    }

    if (LD8(conn + CONN_AWAITING_EVENT) == 0) {
        conn_fire_callback(out, 0x40, 1);
    }
}

/* register form: a stack byte's guest address is passed to the status callees, and the
 * caller's saved values live above it in the same frame */
static ConnResult conn_handle_event(u32 event, u32 status, u32 r2, u32 r9, u32 r11, u32 r12, SavedValues entry) {
    const u32 conn = A_eStruct200FE00;
    ConnResult out = {0, r2, r9, r11, r12, 0, false, false, entry};

    SP -= FRAME_SIZE_rfu_handleConnectionEvent;
    const u32 buf = SP;
    ST32(buf + FRAME_SAVED_4, entry.keep4);
    ST32(buf + FRAME_SAVED_5, entry.keep5);
    ST32(buf + FRAME_SAVED_6, entry.keep6);
    ST32(buf + FRAME_SAVED_7, entry.keep7);
    ST32(buf + FRAME_RETURN, entry.return_address);
    ST32(buf + FRAME_SAVED_8, entry.keep8);

    u32 awaiting = LD8(conn + CONN_AWAITING_EVENT);
    out.r1 = awaiting;
    if (awaiting != 0) {
        ST8(conn + CONN_AWAITING_EVENT, 0);
        conn_handle_awaited_event(&out, event, status, G(u8, buf));
        ST8(conn + CONN_AWAITING_EVENT, 1);
        out.r1 = conn;
    } else if (status == 3 && LD8(conn + CONN_FLAG_0F) != 0 && (event == 0x24 || event == 0x26 || event == 0x27)) {
        call_rfu_REQ_RFUStatus_result requested = call_rfu_REQ_RFUStatus(conn, event, out.r9, out.r11, out.r12);
        out.r9 = requested.r9;
        out.r11 = requested.r11;
        out.r12 = requested.r12;
        conn_wait_request(&out);
        call_rfu_getRFUStatus_result got = call_rfu_getRFUStatus(buf);
        out.r1 = got.r1;
        out.r2 = got.r2;
        if (LD8(buf) == 0 && LD8(LD32(A_dword_2010CC0)) == 0) {
            u32 packet = call_rfu_getSTWIRecvBuffer_rfu_handleConnectionEvent();
            ST8(packet + 4, LD8(LD32(A_dword_2010CC0) + 2));
            ST8(packet + 5, 1);
            call_rfu_pollLinkWatchdog_result_rfu_handleConnectionEvent polled =
                call_rfu_pollLinkWatchdog_rfu_handleConnectionEvent(0x29, out.r9, out.r11, out.r12);
            out.r1 = polled.r1;
            out.r2 = polled.r2;
            out.r9 = polled.r9;
            out.r11 = polled.r11;
            out.r12 = polled.r12;
            status = 0;
        }
    }

    /* events that act regardless of what was awaited */
    if (event == 0x26) {
        call_rfu_handleDisconnectPacket_result packet = call_rfu_handleDisconnectPacket();
        out.r1 = packet.r1;
        out.r2 = packet.r2;
        out.r9 = packet.r9;
        out.r11 = packet.r11;
        out.r12 = packet.r12;
        if (LD8(LD32(A_dword_2010CC0)) != 0xFF) {
            conn_fire_callback(&out, 0x50, 0);
        }
    } else if ((event == 0x10 || event == 0x3D) && status == 0) {
        ST8(conn + CONN_FLAG_0D, 0);
        ST8(conn + CONN_SLOT_COUNT_rfu_handleConnectionEvent, 0);
        ST8(conn + CONN_SLOT_MASK, 0);
        ST8(conn + CONN_FLAG_06, 0xFF);
        conn_end_connection(&out);
        if (event == 0x3D) {
            call_rfu_clearConnectionInfo_result cleared = call_rfu_clearConnectionInfo();
            out.r1 = cleared.r1;
            out.r2 = cleared.r2;
        }
    } else if (event == 0x30 && status == 0) {
        conn_handle_slots_dropped(&out, buf);
    }

    /* report a failed request */
    bool done = false;
    if (status != 0) {
        if (event == 0x1C && LD8(conn + CONN_RECOVERY_MODE) == 4) {
            ST8(LD32(A_dword_2010CC0), 1);
            ST8(LD32(A_dword_2010CC0) + 2, 0xF);
            conn_force_disconnect(&out, 0xF, conn, event);
            conn_wait_request(&out);
            done = true;
        } else {
            out.r1 = 0;
            ST16(conn + CONN_EVENT_PARAM, event);
            ST16(conn + CONN_EVENT_STATUS, status);
            if (LD8(conn + CONN_AWAITING_EVENT) != 0) {
                conn_set_both_states(0);
            }
            conn_fire_callback(&out, 0xF0, 2);
            conn_end_connection(&out);
        }
    }

    if (!done) {
        if (event == 0xFF) {
            conn_fire_callback(&out, 0xF2, 0);
            conn_end_connection(&out);
        } else {
            /* flags of the final compare of the event with 0xFF */
            out.flag_value = event - 0xFF;
            out.carry = event >= 0xFF;
            out.overflow = false;
        }
    }

    /* restore the caller's values from the frame */
    out.saved.keep4 = LD32(buf + FRAME_SAVED_4);
    out.saved.keep5 = LD32(buf + FRAME_SAVED_5);
    out.saved.keep6 = LD32(buf + FRAME_SAVED_6);
    out.saved.keep7 = LD32(buf + FRAME_SAVED_7);
    out.saved.keep8 = LD32(buf + FRAME_SAVED_8);
    out.saved.return_address = LD32(buf + FRAME_RETURN);
    SP += FRAME_SIZE_rfu_handleConnectionEvent;
    return out;
}

/* rfu_handleConnectionEvent(r0 = event, r1 = status) */
Next rfu_handleConnectionEvent(void) {
    const ConnResult r = conn_handle_event((u16)R0, (u16)R1, R2, R9, R11, R12, (SavedValues){R4, R5, R6, R7, R8, LR});
    R0 = r.saved.return_address, R1 = r.r1, R2 = r.r2, R3 = r.saved.keep8;
    R4 = r.saved.keep4, R5 = r.saved.keep5, R6 = r.saved.keep6, R7 = r.saved.keep7, R8 = r.saved.keep8,
    LR = r.saved.return_address;
    SET_FLAGS_NZ(r.flag_value);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_runMscCallback_8145D54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_pollLinkWatchdog has no typed C interface yet */
static inline void call_rfu_pollLinkWatchdog_sub_8145D54(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_pollLinkWatchdog);
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_rfu_reqEndConnection_result_sub_8145D54;
/* register form: generated wrapper: rfu_reqEndConnection has no typed C interface yet */
static inline call_rfu_reqEndConnection_result_sub_8145D54 call_rfu_reqEndConnection_sub_8145D54(void) {
    GUEST_CALL(rfu_reqEndConnection);
    return (call_rfu_reqEndConnection_result_sub_8145D54){
        R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 read_drac_ack(u8 *out_ptr);
/* generated wrapper: rfu_UNI_PARENT_getDRAC_ACK calls its typed function read_drac_ack directly (C values, no guest registers) */
static inline u32 call_rfu_UNI_PARENT_getDRAC_ACK(u32 out_ptr) {
    return read_drac_ack((u8 *)(uintptr_t)out_ptr);
}

/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline void call_rfufunc_tailCallStub_814DA64_sub_8145D54(u32 r0, u32 r1, u32 r4) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
}

typedef struct {
    u32 r2, r3;
} call_rfu_waitREQComplete_result_sub_8145D54;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_8145D54 call_rfu_waitREQComplete_sub_8145D54(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_8145D54){R2, R3};
}

/* register form: the original keeps its saved state in r4-r7 across calls that may change r5/r7
 * (rfu_pollLinkWatchdog, rfu_reqEndConnection) and stores whatever they hold afterwards; the call
 * wrappers cannot set or carry those registers. It also passes the guest address of a stack buffer
 * to rfu_UNI_PARENT_getDRAC_ACK. */
Next rfu_runMscCallback_8145D54(void) {
    /* stack frame: saved r4-r7 and return address, then a 4-byte acknowledge buffer */
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    SP -= 4;

    R6 = (u16)R0;             /* link mode */
    R4 = A_eStruct200FE00;    /* wireless link state */
    R7 = LD8(A_byte_200FE0E); /* restored when the update is done */
    ST8(A_byte_200FE0E, 0);
    ST8(A_byte_200FE0F, 1); /* update in progress */
    R0 = 1;

    R0 = LD32(A_dword_2010CC0);
    R5 = LD8(R0); /* nonzero on the parent side */
    SET_FLAGS_CMP(R5, 0);

    bool endLink = false;
    if (R5 == 0) {
        call_rfu_pollLinkWatchdog_sub_8145D54(R6);
        R0 = LD8(R4 + (A_byte_200FE02 - A_eStruct200FE00));
        SET_FLAGS_CMP(R0, 1);
        endLink = R0 != 1;
    } else {
        /* on success, add the slots that acknowledged to the state's mask */
        u32 status = call_rfu_UNI_PARENT_getDRAC_ACK(SP);
        R0 = status << 16;
        if (R0 == 0) {
            R0 = LD8(R4 + (A_byte_200FE03 - A_eStruct200FE00)) | LD8(SP);
            R1 = LD8(R4 + (A_byte_200FE03 - A_eStruct200FE00));
            ST8(R4 + (A_byte_200FE03 - A_eStruct200FE00), R0);
        }
    }

    if (endLink) {
        call_rfu_reqEndConnection_sub_8145D54();
        ST8(R4 + (A_byte_200FE0F - A_eStruct200FE00), R5);
        ST8(R4 + (A_byte_200FE0E - A_eStruct200FE00), R7);
    } else {
        R4 = A_eStruct200FE00;
        R1 = LD32(A_dword_200FE44); /* per-frame link callback */
        SET_FLAGS_CMP(R1, 0);
        if (R1 != 0) {
            R0 = R6;
            SET_FLAGS_ADD(R6, 0);
            call_rfufunc_tailCallStub_814DA64_sub_8145D54(R0, R1, R4);
            call_rfu_waitREQComplete_sub_8145D54();

            R0 = LD8(R4 + (A_byte_200FE02 - A_eStruct200FE00));
            SET_FLAGS_CMP(R0, 2);
            if (R0 == 2) {
                call_rfu_reqEndConnection_sub_8145D54();
            }
        }

        R1 = A_eStruct200FE00;
        R0 = 0;
        SET_FLAGS_NZ(R0);
        ST8(A_byte_200FE0F, 0);
        ST8(A_byte_200FE0E, R7);
    }

    /* drop the buffer, restore r4-r7, leave the return address in r0 */
    SP += 4;
    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    R0 = LD32(SP + 16);
    SP += 20;
    RETURN_TO_CALLER();
}

/* ── rfu_processConnectionState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_fireConnCallbackAndClearState_result_rfu_processConnectionState;
/* register form: generated wrapper: rfu_fireConnCallbackAndClearState has no typed C interface yet */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_processConnectionState
call_rfu_fireConnCallbackAndClearState_rfu_processConnectionState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_fireConnCallbackAndClearState);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_processConnectionState){R2, R4, R5,  R6,  R7,
                                                                                      R8, R9, R10, R11, R12};
}

RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);
/* generated wrapper: rfu_clearSlot calls its typed function clear_rfu_slot directly (C values, no guest registers) */
static inline void call_rfu_clearSlot_rfu_processConnectionState(u32 clearMask, u32 slot) {
    clear_rfu_slot(clearMask, slot, 0);
}

/* register form: generated wrapper: rfu_forceDisconnect has no typed C interface yet */
static inline void call_rfu_forceDisconnect_rfu_processConnectionState(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11,
                                                                       u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_forceDisconnect);
}

#define RFU_STATE           A_eStruct200FE00
#define RFU_PARENT_MASK     (RFU_STATE + 0x00)
#define RFU_ACCEPTED_COUNT  (RFU_STATE + 0x01)
#define RFU_READY_MASK      (RFU_STATE + 0x03)
#define RFU_MODE            (RFU_STATE + (A_byte_200FE04 - 0x200FE00))
#define RFU_SUBMODE         (RFU_STATE + (A_byte_200FE05 - 0x200FE00))
#define RFU_PHASE           (RFU_STATE + (A_byte_200FE07 - 0x200FE00))
#define RFU_PREV_CONNECTED  (RFU_STATE + (A_byte_200FE0C - 0x200FE00))
#define RFU_DROP_MASK       (RFU_STATE + (A_byte_200FE0D - 0x200FE00))
#define RFU_EVENT_MASK      (RFU_STATE + (A_word_200FE14 - 0x200FE00))
#define RFU_RETRY_COUNT     (RFU_STATE + (A_word_200FE1A - 0x200FE00))
#define RFU_ACCEPT_LIST_PTR (RFU_STATE + 0x20)
#define RFU_PENDING_MASK    (RFU_STATE + 0x24)
#define RFU_TIMEOUT_RELOAD  (RFU_STATE + 0x26)
#define RFU_SLOT_TIMERS     (RFU_STATE + 0x28)

enum {
    SLOT_NAME_CHECKED = 1 << 0, /* the child's ID was found in the accept list */
    SLOT_RELEASE = 1 << 1,      /* stop tracking the slot and clear it */
    SLOT_DROP = 1 << 2,         /* disconnect the child */
};

#define ACCEPT_LIST_END 0xFFFF

/* Is the child in this slot on the accept list? `leftover` receives the last list entry read. */
static bool rfu_is_child_on_accept_list(u32 slot, u32 *leftover) {
    u32 entry = LD32(RFU_ACCEPT_LIST_PTR);
    u32 listedId = LD16(entry);
    u32 childId;

    *leftover = listedId;
    if (listedId == ACCEPT_LIST_END) {
        return false;
    }

    childId = LD16(LD32(A_dword_2010CC0) + slot * 32 + 0x18);
    do {
        if (childId == listedId) {
            return true;
        }
        entry += 2;
        listedId = LD16(entry);
        *leftover = listedId;
    } while (listedId != ACCEPT_LIST_END);
    return false;
}

/* Advance one slot that is still waiting to be accepted or to time out. */
static void rfu_update_pending_slot(u32 slot, u32 slotBit, u32 *acceptedMask, u32 *leftover) {
    u32 connection = LD32(A_rfuConnectionSlots + slot * 4);
    u32 timer = RFU_SLOT_TIMERS + slot * 2;
    u32 actions = 0;

    if (LD16(connection + 0x34) == 0x46) {
        if (LD8(connection + 0x61) == 1) {
            actions = SLOT_RELEASE;
            if (rfu_is_child_on_accept_list(slot, leftover)) {
                ST8(RFU_PARENT_MASK, LD8(RFU_PARENT_MASK) | slotBit);
                ST8(RFU_ACCEPTED_COUNT, LD8(RFU_ACCEPTED_COUNT) + 1);
                *acceptedMask |= slotBit;
                actions |= SLOT_NAME_CHECKED;
            }
            if (!(actions & SLOT_NAME_CHECKED)) {
                actions |= SLOT_DROP;
            }
        }
    } else {
        u32 remaining = LD16(timer) - 1;

        ST16(timer, remaining);
        if ((remaining & 0xFFFF) == 0) {
            actions = SLOT_RELEASE | SLOT_DROP;
        }
    }

    if (actions & SLOT_RELEASE) {
        ST8(RFU_PENDING_MASK, LD8(RFU_PENDING_MASK) & ~slotBit);
        ST16(timer, 0);
        *leftover = 0;
        call_rfu_clearSlot_rfu_processConnectionState(8, slot);
    }
    if (actions & SLOT_DROP) {
        ST8(RFU_DROP_MASK, LD8(RFU_DROP_MASK) | slotBit);
    }
}

/* Once no child is pending in mode 8, move the link on to its next mode. */
static void rfu_finish_accepting(u32 *leftover) {
    u32 phase;
    u32 nextMode;

    if (LD8(RFU_PENDING_MASK) != 0 || LD8(RFU_MODE) != 8) {
        return;
    }

    phase = LD8(RFU_PHASE);
    if (phase == 0) {
        ST8(RFU_SUBMODE, 0);
        ST8(RFU_MODE, 0);
        *leftover = call_rfu_fireConnCallbackAndClearState_rfu_processConnectionState(0x14, 0).r2;
        return;
    }

    if (phase == 2) {
        ST8(RFU_PHASE, 3);
        nextMode = 9;
    } else {
        ST8(RFU_PHASE, 1);
        nextMode = 5;
    }
    ST8(RFU_MODE, nextMode);

    if (LD8(RFU_PARENT_MASK) != 0) {
        ST16(RFU_RETRY_COUNT, 0);
        ST8(RFU_PHASE, 8);
        ST8(RFU_MODE, 5);
    }
}

/* Track newly connected wireless children, accept or time them out, and drop the rejected ones
 * (link modes 5-8 only). `leftover`, `high11` and `high12` are values the original carries
 * through in scratch registers; the returned value is the final `leftover`. */
u32 rfu_process_connection_state(u32 leftover, u32 high11, u32 high12) {
    u32 link, connected, newMask, acceptedMask, slot;

    if ((u8)(LD8(RFU_MODE) - 5) > 3) {
        return leftover;
    }

    link = LD32(A_dword_2010CC0);
    leftover = link;
    connected = LD8(link + 2);
    newMask = (connected ^ LD8(RFU_PREV_CONNECTED)) & connected & ~LD8(link + 7);
    ST8(RFU_PREV_CONNECTED, connected);
    if (newMask != 0) {
        call_rfu_fireConnCallbackAndClearState_result_rfu_processConnectionState fired;

        ST16(RFU_EVENT_MASK, newMask);
        fired = call_rfu_fireConnCallbackAndClearState_rfu_processConnectionState(0x10, 1);
        leftover = fired.r2;
        high11 = fired.r11;
        high12 = fired.r12;
    }

    acceptedMask = 0;
    for (slot = 0; slot < 4; slot++) {
        u32 slotBit = 1 << slot;

        if (newMask & slotBit) {
            /* new child: start its timeout */
            ST16(RFU_SLOT_TIMERS + slot * 2, LD16(RFU_TIMEOUT_RELOAD));
            ST8(RFU_PENDING_MASK, slotBit | LD8(RFU_PENDING_MASK));
            leftover = RFU_PENDING_MASK;
        } else {
            u32 pending = LD8(RFU_PENDING_MASK) & slotBit;

            leftover = slot + 1;
            if (pending) {
                rfu_update_pending_slot(slot, slotBit, &acceptedMask, &leftover);
            }
        }
    }

    if (acceptedMask != 0) {
        call_rfu_fireConnCallbackAndClearState_result_rfu_processConnectionState fired;

        ST16(RFU_EVENT_MASK, acceptedMask);
        fired = call_rfu_fireConnCallbackAndClearState_rfu_processConnectionState(0x11, 1);
        leftover = fired.r2;
        high11 = fired.r11;
        high12 = fired.r12;
    }

    if (LD8(RFU_DROP_MASK) != 0) {
        bool canDisconnect = true;

        if (LD8(LD32(A_dword_2010CC0) + 6) != 0) {
            u32 parentMask = LD8(RFU_PARENT_MASK);

            if ((LD8(RFU_READY_MASK) & parentMask) != parentMask) {
                canDisconnect = false;
            }
        }
        if (canDisconnect) {
            call_rfu_forceDisconnect_rfu_processConnectionState(LD8(RFU_DROP_MASK), RFU_STATE, newMask,
                                                                RFU_PENDING_MASK, high11, high12);
            ST16(RFU_EVENT_MASK, LD8(RFU_DROP_MASK));
            ST8(RFU_DROP_MASK, 0);
            leftover = call_rfu_fireConnCallbackAndClearState_rfu_processConnectionState(0x12, 1).r2;
        }
    }

    rfu_finish_accepting(&leftover);
    return leftover;
}

Next rfu_processConnectionState(void) {
    u32 kept_r6 = R6;
    u32 saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r10 = R10; /* the original pushes and pops r7, r8, r9, r10 */
    R2 = rfu_process_connection_state(R2, R11, R12);
    R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R10 = saved_r10;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_handleConnTimeout ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_pollLinkLossState_result_rfu_handleConnTimeout;
/* register form: generated wrapper: rfu_pollLinkLossState has no typed C interface yet */
static inline call_rfu_pollLinkLossState_result_rfu_handleConnTimeout call_rfu_pollLinkLossState_rfu_handleConnTimeout(
    void) {
    GUEST_CALL(rfu_pollLinkLossState);
    return (call_rfu_pollLinkLossState_result_rfu_handleConnTimeout){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearSlot_result_rfu_handleConnTimeout;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_handleConnTimeout call_rfu_clearSlot_rfu_handleConnTimeout(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_handleConnTimeout){R3, R4, R5, R6, R7, R8, R9, R10};
}

/* register form: generated wrapper: rfu_forceDisconnect has no typed C interface yet */
static inline void call_rfu_forceDisconnect_rfu_handleConnTimeout(u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_forceDisconnect);
}

ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
/* generated wrapper: rfu_fireConnCallbackAndClearState calls its typed function fire_conn_callback_and_clear_state directly (C values, no guest registers) */
static inline u32 call_rfu_fireConnCallbackAndClearState_rfu_handleConnTimeout(u32 command, u32 r1) {
    return fire_conn_callback_and_clear_state((u8)command, (u8)r1).message;
}

/* States of the connection byte at eStruct200FE00+4 */
enum {
    RFU_CONN_AWAIT_TIMEOUT = 0xF,
    RFU_CONN_LOST = 0x18,
};

#define RFU_CONN_STATE                        A_byte_200FE04
#define RFU_LINK_BUSY                         A_byte_200FE02
#define RFU_CONN_SUBSTATE                     A_byte_200FE05
#define RFU_TIMEOUT_SLOT                      A_byte_200FE10
#define RFU_DISCONNECT_TIMER                  A_word_200FE14
#define RFU_SLOT_MASK                         (A_eStruct200FE00 + 0x24)
#define RFU_SLOT_TIMERS_rfu_handleConnTimeout (A_eStruct200FE00 + 0x28) /* u16 per slot */
#define RFU_FRAME_SIZE                        16                        /* saved r4, r5, r6, lr */

/* Count down the pending slot's connection timeout. On expiry (or if the slot reports
 * 0x27) drop the slot and mark the connection lost. Once lost and the link is idle,
 * disconnect and fire the connection callback.
 * The r7..r12 values are threaded through because rfu_forceDisconnect takes them.
 * Returns the value left in r2. */
/* register form: the callees (including the connection callback) must run with the original's
 * stack depth and r4-r6 values, and the return address is taken back from the stack frame. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 rfu_handle_conn_timeout(u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* the guest calls below take these registers from here */
    R7 = r7;
    R8 = r8;
    R9 = r9;
    SP -= RFU_FRAME_SIZE;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, LR);

    u16 saved_ime = LD16(A_InterruptMasterEnableRegister);
    R6 = saved_ime;
    ST16(A_InterruptMasterEnableRegister, 0);
    R4 = A_eStruct200FE00;

    if (LD8(RFU_CONN_STATE) == RFU_CONN_AWAIT_TIMEOUT) {
        u32 timer_addr = RFU_SLOT_TIMERS_rfu_handleConnTimeout + (u32)LD8(RFU_TIMEOUT_SLOT) * 2;
        u16 time_left = (u16)(LD16(timer_addr) - 1);
        bool expired;

        R5 = RFU_SLOT_TIMERS_rfu_handleConnTimeout;
        ST16(timer_addr, time_left);
        expired = time_left == 0;
        if (!expired) {
            u32 slot_data = LD32(A_rfuConnectionSlots + (u32)LD8(RFU_TIMEOUT_SLOT) * 4);
            expired = LD16(slot_data) == 0x27;
        }

        if (expired) {
            call_rfu_pollLinkLossState_result_rfu_handleConnTimeout poll =
                call_rfu_pollLinkLossState_rfu_handleConnTimeout();
            r11 = poll.r11;
            r12 = poll.r12;

            ST8(RFU_CONN_STATE, RFU_CONN_LOST);
            call_rfu_clearSlot_result_rfu_handleConnTimeout cleared =
                call_rfu_clearSlot_rfu_handleConnTimeout(4, LD8(RFU_TIMEOUT_SLOT));
            r7 = cleared.r7;
            r8 = cleared.r8;
            r9 = cleared.r9;

            r2 = RFU_SLOT_MASK;
            u32 slot = LD8(RFU_TIMEOUT_SLOT);
            u32 slot_bit = slot < 32 ? 1u << slot : 0;
            ST8(RFU_SLOT_MASK, LD8(RFU_SLOT_MASK) & ~slot_bit);
            ST16(RFU_SLOT_TIMERS_rfu_handleConnTimeout + (u32)LD8(RFU_TIMEOUT_SLOT) * 2, 0);
        }
    }

    ST16(A_InterruptMasterEnableRegister, saved_ime);
    R5 = A_eStruct200FE00;

    if (LD8(RFU_CONN_STATE) == RFU_CONN_LOST) {
        if (LD8(RFU_LINK_BUSY) == 1) {
            call_rfu_pollLinkLossState_result_rfu_handleConnTimeout poll =
                call_rfu_pollLinkLossState_rfu_handleConnTimeout();
            r2 = poll.r2;
            r7 = poll.r7;
            r8 = poll.r8;
            r9 = poll.r9;
            r11 = poll.r11;
            r12 = poll.r12;
        }

        u32 link_busy = LD8(RFU_LINK_BUSY);
        R4 = link_busy;
        if (link_busy == 0) {
            ST8(RFU_CONN_SUBSTATE, 0);
            ST8(RFU_CONN_STATE, 0);

            u32 info = LD32(A_dword_2010CC0);
            u32 slot_bits = LD8(info + 2);
            slot_bits |= LD8(info + 3);
            call_rfu_forceDisconnect_rfu_handleConnTimeout(slot_bits, r7, r8, r9, r11, r12);

            ST16(RFU_DISCONNECT_TIMER, 0);
            r2 = call_rfu_fireConnCallbackAndClearState_rfu_handleConnTimeout(0x25, 1);
        }
    }

    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    LR = LD32(SP + 12);
    SP += RFU_FRAME_SIZE;
    return r2;
}

/* rfu_handleConnTimeout(r7, r8, r9, r11, r12) -> r2 (r7..r12 are left by the callees) */
Next rfu_handleConnTimeout(void) {
    R2 = rfu_handle_conn_timeout(R2, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_handleDisconnectPacket ── */
enum {
    LINK_STATE_CONNECTED = 0xF, /* link state in which a disconnect packet is handled */
    COMMAND_DISCONNECT = 0x26,  /* opcode that opens a disconnect packet */
    CLEAR_SLOT_PARTS = 4,       /* parts of the link slot to clear */
    DISCONNECT_CALLBACK_COMMAND = 0x24,
    RFU_SLOT_COUNT_rfu_handleDisconnectPacket = 4,
    MASK_BITS = 32
};

/* eStruct200FE00, layout as this function uses it: one timer per link slot. */
typedef struct {
    u8 pad_00[0x28];
    u16 slotTimers[RFU_SLOT_COUNT_rfu_handleDisconnectPacket];
} RfuLinkTimers;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);
/* generated wrapper: rfu_clearSlot calls its typed function clear_rfu_slot directly (C values, no guest registers) */
static inline void call_rfu_clearSlot_rfu_handleDisconnectPacket(u32 clearMask, u32 slot) {
    clear_rfu_slot(clearMask, slot, 0);
}

ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
typedef struct {
    u32 value;
    u32 value2;
} call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket;
/* generated wrapper: rfu_fireConnCallbackAndClearState calls its typed function fire_conn_callback_and_clear_state directly (C values, no guest registers) */
static inline call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket
call_rfu_fireConnCallbackAndClearState_rfu_handleDisconnectPacket(u32 command, u32 r1) {
    ConnCallbackResult result = fire_conn_callback_and_clear_state((u8)command, (u8)r1);
    return (call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket){result.result, result.message};
}

/* Results of the disconnect handler, as the adapter hands them back to the caller. */

/* Turn a slot's connection bit into a mask; a slot past the mask width gives 0. */
static u32 slot_bit_rfu_handleDisconnectPacket(u32 slot) {
    return slot < MASK_BITS ? (1u << slot) : 0;
}

/* Handle a disconnect packet. If the link is in the connected state and the slot's
 * packet opens with the disconnect opcode, reset the link state, clear the slot, drop
 * the slot's bit in the connected mask, zero its timer and fire the connection callback.
 * The incoming values pass through while the link is in any other state. A packet with
 * another opcode returns the slot table and slot index. After a disconnect, the
 * callback's results are returned. */
DisconnectRegs handle_disconnect_packet(u32 incomingFirst, u32 incomingSecond) {
    if (byte_200FE04 != LINK_STATE_CONNECTED) {
        DisconnectRegs unchanged = {incomingFirst, incomingSecond};
        return unchanged;
    }

    u32 slot = byte_200FE10;

    if (*((u16 *)rfuConnectionSlots[slot]) != COMMAND_DISCONNECT) {
        DisconnectRegs ignored = {A_rfuConnectionSlots, slot};
        return ignored;
    }

    /* Reset the link state and its companion byte. */
    byte_200FE05 = 0;
    byte_200FE04 = 0;

    call_rfu_clearSlot_rfu_handleDisconnectPacket(CLEAR_SLOT_PARTS, slot);

    /* Clear this slot's bit in the connected mask. The slot is read again because
     * the call above may have changed it. */
    u32 connectedMask = eStruct200FE00.unk_24;
    connectedMask &= ~slot_bit_rfu_handleDisconnectPacket(byte_200FE10);
    eStruct200FE00.unk_24 = connectedMask;

    /* Zero this slot's timer. */
    RfuLinkTimers *timers = (RfuLinkTimers *)&eStruct200FE00;
    timers->slotTimers[byte_200FE10] = 0;

    call_rfu_fireConnCallbackAndClearState_result_rfu_handleDisconnectPacket callback =
        call_rfu_fireConnCallbackAndClearState_rfu_handleDisconnectPacket(DISCONNECT_CALLBACK_COMMAND, 0);
    DisconnectRegs disconnected = {callback.value, callback.value2};
    return disconnected;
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
 * phase 0 and at the pending step, save the two link-status codes, set the next
 * codes, and move to the advanced step. Otherwise do nothing. */
enum {
    RFU_STEP_PENDING = 1,     /* step from which the handshake advances */
    RFU_STEP_ADVANCED = 2,    /* step after the new codes are installed */
    RFU_NEXT_STATUS_A = 0x10, /* status code A installed on advancing */
    RFU_NEXT_STATUS_B = 0x11  /* status code B installed on advancing */
};

void rfu_advance_conn_state(void) {
    Rec_eStruct200FE00 *state = &eStruct200FE00;

    /* unk_06 is the handshake phase, unk_0A the step within it. */
    if (state->unk_06 != 0) {
        return;
    }
    if (state->unk_0A != RFU_STEP_PENDING) {
        return;
    }

    /* Back up the current status codes, then install the new ones. */
    state->unk_11 = state->unk_04;
    state->unk_12 = state->unk_05;
    state->unk_04 = RFU_NEXT_STATUS_A;
    state->unk_05 = RFU_NEXT_STATUS_B;
    state->unk_0A = RFU_STEP_ADVANCED;
}

Next rfu_advanceConnState(void) {
    rfu_advance_conn_state();
    RETURN_TO_CALLER();
}

/* ── rfu_buildConnectedIdBitmap ── */
enum {
    ID_LIST_END = 0xFFFF, /* terminator of the connected-ID list */
    SLOT_BITMAP_BITS = 8  /* the connected-slot mask is one byte */
};

/* Build an 8-bit mask of the link slots that are connected. For each slot below
 * the slot count, walk the connected-ID list (0xFFFF-terminated) and set the
 * slot's bit when its peer ID appears in the list. The last ID read and the
 * number of slots walked are returned too, since callers read them; with no
 * slots they stay as passed in. */
ConnectedSlotScan scan_connected_slots(u32 last_id, u32 slots_scanned) {
    ConnectedSlotScan out;
    Rec_scan_connected_ids_slot_base *slot_base =
        (Rec_scan_connected_ids_slot_base *)dword_2010CC0; /* slot record array, 32 bytes each */
    u32 slot_count = slot_base->unk_08;
    u8 bitmap = 0;

    for (u32 slot = 0; slot < slot_count; slot++) {
        const u16 *entry = eStruct200FE00.ConnectedIdEntry;
        u32 id = *entry;
        u32 peer_id = slot_base[slot].unk_18;
        u8 slot_bit = (slot < SLOT_BITMAP_BITS) ? 1u << slot : 0;

        slots_scanned = slot + 1;
        while (id != ID_LIST_END) {
            if (peer_id == id) {
                bitmap |= slot_bit;
            }
            id = *++entry;
        }
        last_id = id; /* last value read is the list terminator */
    }

    out.bitmap = bitmap;
    out.last_id = last_id;
    out.slots_scanned = slots_scanned;
    return out;
}

/* rfu_buildConnectedIdBitmap(r2, r12) -> r0 = connected-slot bitmap */
Next rfu_buildConnectedIdBitmap(void) {
    ConnectedSlotScan scan = scan_connected_slots(R2, R12);
    R0 = scan.bitmap;
    R2 = scan.last_id;
    R12 = scan.slots_scanned;
    RETURN_TO_CALLER();
}

/* ── rfu_fireConnCallbackAndClearState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_rfu_callFuncByPtr_814DA68_result_rfu_fireConnCallbackAndClearState;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_rfu_fireConnCallbackAndClearState
call_rfu_callFuncByPtr_814DA68_rfu_fireConnCallbackAndClearState(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_rfu_fireConnCallbackAndClearState){
        R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Report a finished wireless adapter connection request to the registered callback (if any),
 * then clear the two connection state halfwords. */
/* register form: the callback takes the command in r0 and runs with r4 = the state struct, and
 * the halfwords are cleared through r4 as the callback returns it (not necessarily the struct),
 * so r4 is saved in the original's stack frame around the call. */
ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result) {
    /* Without a callback: the flags are those of comparing the null pointer with 0. */
    ConnCallbackResult out = {result, 0, true, false};
    u32 state = A_eStruct200FE00;
    u32 callback = LD32(A_dword_200FE40);

    SP -= 8;
    ST32(SP, R4);
    ST32(SP + 4, LR);

    if (callback != 0) {
        R0 = command;
        R4 = state;
        SET_FLAGS_CMP(callback, 0);
        call_rfu_callFuncByPtr_814DA68_result_rfu_fireConnCallbackAndClearState r =
            call_rfu_callFuncByPtr_814DA68_rfu_fireConnCallbackAndClearState(result, callback);
        out = (ConnCallbackResult){r.r1, r.r2, r.c, r.v};
        state = r.r4;
    }

    ST16(state + (A_word_200FE16 - A_eStruct200FE00), 0);
    ST16(state + (A_word_200FE14 - A_eStruct200FE00), 0);

    R4 = LD32(SP);
    SP += 8;
    return out;
}

/* rfu_fireConnCallbackAndClearState(r0 = request command id, r1 = request result) */
Next rfu_fireConnCallbackAndClearState(void) {
    ConnCallbackResult r = fire_conn_callback_and_clear_state((u8)R0, (u8)R1);
    R1 = r.result;
    R2 = r.message;
    SET_FLAGS_NZ(0);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_forceDisconnect ── */
void request_disconnect_mask(u8 mask, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
RfuWaitResult rfu_wait_req_complete(u32 return_addr);

/* rfu_forceDisconnect: tear down the RFU links named by the reason byte. The
 * busy flag of the link struct is held at 1 during the disconnect request and
 * then restored to the value it had on entry. */

enum {
    RFU_LINK_BUSY_rfu_forceDisconnect = 1,
    /* Thumb return address of the wait call inside rfu_forceDisconnect */
    WAIT_RETURN_ADDRESS = 0x081461EF
};

/* The carried values are only handed on to the disconnect request. The result
 * struct is returned empty: what the callers find afterwards is left behind by
 * the two callees themselves. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
ForceDisconnectResult force_disconnect(u32 reason, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d,
                                       u32 carried_e) {
    /* the guest calls below take these registers from here */
    R7 = carried_a;
    ForceDisconnectResult result = {0};

    /* Remember the flag as it was, then hold it busy during the request. */
    u8 saved_busy_flag = byte_200FE0E;
    byte_200FE0E = RFU_LINK_BUSY_rfu_forceDisconnect;

    /* Only the low byte of the reason is the slot mask. */
    request_disconnect_mask(reason, carried_a, carried_b, carried_c, carried_d, carried_e);
    rfu_wait_req_complete(WAIT_RETURN_ADDRESS);

    byte_200FE0E = saved_busy_flag;
    return result;
}

/* rfu_forceDisconnect(r0 = reason, r7, r8, r9, r11, r12) -> r3, r6..r9, r11, r12 */
Next rfu_forceDisconnect(void) {
    u32 kept_r5 = R5, saved_r9 = R9, saved_r11 = R11;
    u32 entry_r4 = R4;
    force_disconnect(R0, R7, R8, R9, R11, R12);
    R3 = A_pSTWIWork; /* what the call leaves there */
    R4 = entry_r4;
    R5 = kept_r5;
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── rfu_disconnectSlots ── */
StopReceivingResult stop_receiving_data(u32 slot_arg, u32 entry_r2);
/* generated wrapper: rfu_NI_stopReceivingData calls its typed function stop_receiving_data directly (C values, no guest registers) */
static inline void call_rfu_NI_stopReceivingData(u32 slot_arg) {
    stop_receiving_data(slot_arg, 0);
}

SendTargetExit change_send_target(u32 kind, u32 index, u32 newTargets);

enum {
    RFU_SLOT_COUNT_rfu_disconnectSlots = 4,
    RFU_SLOT_ACTIVE_BIT = 0x8000,     /* in a slot's send or receive status */
    RFU_CHILD_LINK_ID = 0x8024,       /* identifier of a child entry to update */
    RFU_SEND_TARGET_DISCONNECT = 0x20 /* operation kind for changing the send targets */
};

/* Link control block, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 SendEnabled; /* nonzero: send targets are in use */
    u8 RecvEnabled; /* nonzero: receiving is in use */
    u8 ActiveMask;  /* bitmask of active targets */
} RfuControlBlock;

/* Connection slot record, layout as this function uses it. */
typedef struct {
    u16 SendStatus;
    u8 pad_02[0x18];
    u8 SendTargets; /* send-target bitmask */
    u8 pad_1B[0x19];
    u16 RecvStatus;
    u8 pad_36[0x18];
    u8 RecvTargets; /* receive-target bitmask */
    u8 pad_4F[1];
} RfuSlot;

/* Child entry of the link table, layout as this function uses it. */
typedef struct {
    u16 LinkId;
    u8 pad_02[1];
    u8 Flags; /* target bitmask */
} RfuChildEntry;

/* Drop the send target of every active slot whose targets overlap mask.
 * Returns the last target change that leaves a scratch value behind, or an
 * empty one if none did. */
static SendTargetExit rfu_clear_send_targets(u8 mask) {
    SendTargetExit latest = {0, 0, 0};
    if (((RfuControlBlock *)dword_2010CC0)->SendEnabled == 0) {
        return latest;
    }
    for (u32 i = 0; i < RFU_SLOT_COUNT_rfu_disconnectSlots; i++) {
        RfuSlot *slot = ((RfuSlot *const *)rfuConnectionSlots)[i];
        if ((slot->SendStatus & RFU_SLOT_ACTIVE_BIT) == 0) {
            continue;
        }
        u8 targets = slot->SendTargets;
        if ((mask & targets) == 0) {
            continue;
        }
        SendTargetExit change = change_send_target(RFU_SEND_TARGET_DISCONNECT, i, targets & ~mask);
        if (change.r12Mask != 0) {
            latest = change;
        }
    }
    return latest;
}

/* Stop receiving on every receiving slot whose targets overlap mask. */
static void rfu_stop_receiving_on_mask(u8 mask) {
    if (((RfuControlBlock *)dword_2010CC0)->RecvEnabled == 0) {
        return;
    }
    for (u32 i = 0; i < RFU_SLOT_COUNT_rfu_disconnectSlots; i++) {
        RfuSlot *slot = ((RfuSlot *const *)rfuConnectionSlots)[i];
        if ((slot->RecvStatus & RFU_SLOT_ACTIVE_BIT) == 0) {
            continue;
        }
        if ((slot->RecvTargets & mask) == 0) {
            continue;
        }
        call_rfu_NI_stopReceivingData(i);
    }
}

/* Clear mask bits from the control block and from matching child entries. */
static void rfu_clear_active_masks(u8 mask) {
    RfuControlBlock *ctrl = (RfuControlBlock *)dword_2010CC0;
    u8 active = ctrl->ActiveMask;
    if (active == 0) {
        return;
    }
    ctrl->ActiveMask = active & ~mask;

    for (u32 i = 0; i < RFU_SLOT_COUNT_rfu_disconnectSlots; i++) {
        RfuChildEntry *entry = ((RfuChildEntry *const *)off_2010CA0)[i];
        if (entry->LinkId != RFU_CHILD_LINK_ID) {
            continue;
        }
        u8 flags = entry->Flags;
        if ((mask & flags) == 0) {
            continue;
        }
        entry->Flags = flags & ~mask;
    }
}

/* Tear down the link slots in mask: send targets, reception, then link table bits. */
SendTargetExit rfu_disconnect_slots_matching(u8 mask) {
    SendTargetExit latest = rfu_clear_send_targets(mask);
    rfu_stop_receiving_on_mask(mask);
    rfu_clear_active_masks(mask);
    return latest;
}

Next rfu_disconnectSlots(void) {
    SendTargetExit x = rfu_disconnect_slots_matching((u8)R0);
    R12 = (x.table_address & x.r12Mask) | (R12 & ~x.r12Mask);
    RETURN_TO_CALLER();
}

/* ── rfu_updateSendRecvTargets ── */
/* rfu_updateSendRecvTargets (081462D8): refresh the send targets of active RFU slots,
 * then stop receiving from peers whose counter is past the limit. */

enum {
    LINK_SLOT_COUNT_rfu_updateSendRecvTargets = 4,
    LINK_SLOT_ACTIVE = 0x8000,      /* bit 15 of a send or receive state */
    LINK_SEND_TARGET_KIND = 0x20,   /* first argument to change_send_target */
    LINK_SLOT_TABLE_ENTRY_BYTES = 4 /* size of one entry in the slot pointer table */
};

/* One wireless link slot, layout as this function uses it. */
typedef struct {
    u16 send_state;
    u16 send_fail_counter;
    u8 pad_04[0x16];
    u8 send_targets;
    u8 pad_1B[0x19];
    u16 recv_state;
    u16 recv_fail_counter;
} RfuLinkSlot;

/* Values the link update leaves for its caller. */

SendTargetExit change_send_target(u32 kind, u32 index, u32 newTargets);
StopReceivingResult stop_receiving_data(u32 slot_arg, u32 incoming_address);

static RfuLinkSlot *link_slot_rfu_updateSendRecvTargets(u32 index) {
    return (RfuLinkSlot *)rfuConnectionSlots[index];
}

/* Fail-counter limit for the peers; zero while it is not set. */
static u32 link_fail_limit(void) {
    return eStruct200FE00.unk_18;
}

/* One active slot. For each peer: if the slot sends to the peer and the peer's counter
 * is above the limit, add the peer to the mask. Whenever the mask is non-zero, toggle
 * those peers in the slot's send targets. */
static void update_send_targets_for_slot(u32 slot_index, LinkUpdateExit *result) {
    u8 mask = 0;
    u32 peer;

    for (peer = 0; peer < LINK_SLOT_COUNT_rfu_updateSendRecvTargets; peer++) {
        u8 send_targets = link_slot_rfu_updateSendRecvTargets(slot_index)->send_targets;

        if (((send_targets >> peer) & 1) &&
            link_slot_rfu_updateSendRecvTargets(peer)->send_fail_counter > link_fail_limit()) {
            mask |= 1 << peer;
        }

        if (mask != 0) {
            u8 current = link_slot_rfu_updateSendRecvTargets(slot_index)->send_targets;
            SendTargetExit change = change_send_target(LINK_SEND_TARGET_KIND, slot_index, mask ^ current);

            result->last_value = change.targets_or_status;
            result->table_address = (change.table_address & change.r12Mask) | (result->table_address & ~change.r12Mask);
        }
    }
}

/* Send-target pass over all slots. */
static void update_send_targets_for_all_slots(LinkUpdateExit *result) {
    u32 slot;

    for (slot = 0; slot < LINK_SLOT_COUNT_rfu_updateSendRecvTargets; slot++) {
        result->last_value = slot * LINK_SLOT_TABLE_ENTRY_BYTES;

        if (link_slot_rfu_updateSendRecvTargets(slot)->send_state & LINK_SLOT_ACTIVE) {
            update_send_targets_for_slot(slot, result);
        }
    }
}

/* Stop receiving on each active slot whose counter is past the limit. */
static void stop_receiving_pass(LinkUpdateExit *result) {
    u32 slot;

    for (slot = 0; slot < LINK_SLOT_COUNT_rfu_updateSendRecvTargets; slot++) {
        RfuLinkSlot *link = link_slot_rfu_updateSendRecvTargets(slot);

        result->last_value = (uintptr_t)link;

        if ((link->recv_state & LINK_SLOT_ACTIVE) && link->recv_fail_counter > link_fail_limit()) {
            StopReceivingResult stopped = stop_receiving_data(slot, result->last_value);

            result->last_value = stopped.slot_address;
        }
    }
}

LinkUpdateExit update_send_recv_targets(u32 last_value, u32 table_address) {
    LinkUpdateExit result;
    Rec_update_send_recv_targets_control *control;

    result.last_value = last_value;
    result.table_address = table_address;

    /* Nothing to do until the limit is set. */
    if (link_fail_limit() == 0) {
        return result;
    }

    control = (Rec_update_send_recv_targets_control *)dword_2010CC0;
    if (control->unk_04 != 0) {
        update_send_targets_for_all_slots(&result);
    }

    control = (Rec_update_send_recv_targets_control *)dword_2010CC0;
    if (control->unk_05 != 0) {
        stop_receiving_pass(&result);
    }

    return result;
}

Next rfu_updateSendRecvTargets(void) {
    LinkUpdateExit result = update_send_recv_targets(R2, R12);
    R2 = result.last_value;
    /* The original's epilogue leaves the saved r8 in r3. */
    R3 = R8;
    R12 = result.table_address;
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
 * rfu_runMscCallback_8145D54 (Thumb address) as the MSC callback. */
void set_msc_callback_arg(u32 callback_arg) {
    eStruct200FE00.unk_44 = callback_arg;
    call_rfu_setMSCCallback_rfu_setMscCallbackArg(A_rfu_runMscCallback_8145D54 + 1);
}

/* rfu_setMscCallbackArg(r0 = arg) -> - */
Next rfu_setMscCallbackArg(void) {
    set_msc_callback_arg(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setCallbackArg ── */
/* rfu_setCallbackArg (081463E8): store the callback argument in the RFU struct at +0x40. */
void store_rfu_callback_arg(u32 callbackArg) {
    eStruct200FE00.unk_40 = callbackArg; /* same address as dword_200FE40 */
}

/* rfu_setCallbackArg(r0 = callback argument) -> no outputs */
Next rfu_setCallbackArg(void) {
    store_rfu_callback_arg(R0);
    RETURN_TO_CALLER();
}

/* ── struct200FE00_trySetByte9AndHalf32_81463F4 ── */
enum {
    SET_STATE_SKIPPED = 5 /* result when the state update is refused */
};

/* Sets the byte at eStruct200FE00+9 and the halfword at +0x32 with the interrupt
 * master enable cleared around the writes. Returns SET_STATE_SKIPPED without
 * writing when the byte at +9 is set, the state argument is 0, and the byte at
 * +0x30 is set. */
static u32 set_battle_state_guarded(u8 state, u16 param) {
    if (eStruct200FE00.unk_09 != 0 && state == 0 && eStruct200FE00.unk_30 != 0) {
        return SET_STATE_SKIPPED;
    }

    u16 savedIme = REG_IME;
    REG_IME = 0; /* disable interrupts while updating state */
    eStruct200FE00.unk_09 = state;
    eStruct200FE00.unk_32 = param;
    REG_IME = savedIme; /* restore interrupt master enable */
    return 0;
}

/* struct200FE00_trySetByte9AndHalf32_81463F4(r0 = state, r1 = param) -> r0 (SET_STATE_SKIPPED if skipped, else 0) */
Next struct200FE00_trySetByte9AndHalf32_81463F4(void) {
    R0 = set_battle_state_guarded((u8)R0, (u16)R1);
    RETURN_TO_CALLER();
}

/* ── rfu_setConnState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
/* generated wrapper: rfu_fireConnCallbackAndClearState calls its typed function fire_conn_callback_and_clear_state directly (C values, no guest registers) */
static inline void call_rfu_fireConnCallbackAndClearState_rfu_setConnState(u32 command, u32 r1) {
    fire_conn_callback_and_clear_state((u8)command, (u8)r1);
}

enum {
    CONN_STATE_REFUSED = 6,   /* connection state forced when a request is dropped */
    CONN_EVENT_REFUSED = 0xF3 /* callback code reporting the dropped request */
};

/* layout as this function uses it: the two link-status bytes of the wireless adapter */
typedef struct {
    u8 pad_00[4];
    u8 unk_04;
    u8 unk_05;
} RfuSetConnStateRecord;

/* Record a new wireless adapter connection state.
 * While neither of the two link-status bytes is set, the state is only stored as pending.
 * Otherwise the requested state is dropped: the connection is marked as refused and
 * the connection callback is fired. */
static void set_conn_state(u16 state) {
    RfuSetConnStateRecord *link = ((RfuSetConnStateRecord *)dword_2010CC0);
    u8 status4 = link->unk_04;
    u8 status5 = link->unk_05;

    if ((status4 | status5) == 0) {
        word_200FE18 = state;
        return;
    }

    word_200FE14.unk_00 = CONN_STATE_REFUSED;
    call_rfu_fireConnCallbackAndClearState_rfu_setConnState(CONN_EVENT_REFUSED, 1);
}

/* rfu_setConnState(r0 = state) */
Next rfu_setConnState(void) {
    u32 saved_r4 = R4;
    u32 return_address = LR; /* the callback call overwrites lr */
    set_conn_state((u16)R0);
    LR = return_address;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_setByteBUnlessState9To11_8146474 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);
/* generated wrapper: rfu_fireConnCallbackAndClearState calls its typed function fire_conn_callback_and_clear_state directly (C values, no guest registers) */
static inline void call_rfu_fireConnCallbackAndClearState_sub_8146474(u32 command, u32 r1) {
    fire_conn_callback_and_clear_state((u8)command, (u8)r1);
}

enum {
    FIRE_STATE_FIRST = 9,      /* first connection state that fires the callback */
    FIRE_STATE_COUNT = 3,      /* states 9 to 11 fire it */
    CONN_STATUS_FIRED = 7,     /* stored in the state halfword and returned */
    CONN_FIRED_COMMAND = 0xF3, /* first argument of the connection callback */
    CONN_FIRED_RESULT = 1      /* second argument of the connection callback */
};

/* layout as this function uses it: the request flag lies in a gap of the header record of eStruct200FE00 */
typedef struct {
    u8 pad_00[0xB];
    u8 RequestFlag;
} RfuRequestFlagRecord;

/* Connection-state handler. In connection states 9 to 11, set the state
 * halfword, fire the connection callback and return the fired status.
 * Otherwise store whether the request is non-zero and return 0. */
static u32 handle_rfu_connection_state(u8 request) {
    u8 state_index = byte_200FE04 - FIRE_STATE_FIRST;

    if (state_index < FIRE_STATE_COUNT) {
        word_200FE14.unk_00 = CONN_STATUS_FIRED;
        call_rfu_fireConnCallbackAndClearState_sub_8146474(CONN_FIRED_COMMAND, CONN_FIRED_RESULT);
        return CONN_STATUS_FIRED;
    }

    ((RfuRequestFlagRecord *)&eStruct200FE00)->RequestFlag = request != 0;
    return 0;
}

/* rfu_setByteBUnlessState9To11_8146474(r0 = request) -> r0 (clobbered; r0 = 7 or 0 as in the original) */
Next rfu_setByteBUnlessState9To11_8146474(void) {
    u32 saved_r4 = R4;
    R0 = handle_rfu_connection_state((u8)R0);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_reqEndConnection ── */
/* rfu_reqEndConnection: if the RFU connection is still marked active, clear the
 * flag and fire the end-of-connection callback. */

ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);

enum { RFU_REQUEST_END_CONNECTION = 0x45 };

typedef struct {
    ConnCallbackResult callback; /* values and carry/overflow left behind by the request */
    u32 return_address;          /* carried across the callback */
} EndConnectionResult;

static EndConnectionResult end_connection_request(u32 untouched_value, u32 return_address) {
    EndConnectionResult res;
    res.return_address = return_address;

    /* Nothing to do: leave the connection struct's address behind, with the
     * carry set and no overflow from the test against zero. */
    if (byte_200FE02 == 0) {
        res.callback = (ConnCallbackResult){A_eStruct200FE00, untouched_value, true, false};
        return res;
    }

    /* Connection is active: clear the flag and fire the callback. */
    byte_200FE02 = 0;
    res.callback = fire_conn_callback_and_clear_state(RFU_REQUEST_END_CONNECTION, 0);
    return res;
}

Next rfu_reqEndConnection(void) {
    u32 saved_r4 = R4;
    EndConnectionResult res = end_connection_request(R2, LR);
    R1 = res.callback.result, R2 = res.callback.message, LR = res.return_address;
    SET_FLAGS_NZ(0);
    cpu.c = res.callback.carry;
    cpu.v = res.callback.overflow;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_pollLinkLossState ── */
ConnCallbackResult fire_conn_callback_and_clear_state(u8 command, u8 result);

enum {
    LINK_STATE_IDLE = 0,
    LINK_STATE_LOST = 1,
    LINK_STATE_LOSS_HANDLED = 2,
    /* Command byte passed to the connection callback when the link state is idle. */
    LINK_LOSS_CALLBACK_COMMAND = 0x45
};

/* Check the wireless link-loss state byte.
 * Idle: fire the connection callback and clear its state.
 * Lost: advance to "handled", so the loss is only handled once.
 * Any other state: do nothing. */
LinkLossCheck check_link_loss_state(void) {
    LinkLossCheck check;
    u8 state = byte_200FE02;

    if (state == LINK_STATE_IDLE) {
        check.callback = fire_conn_callback_and_clear_state(LINK_LOSS_CALLBACK_COMMAND, 0);
        check.flagValue = 0;
        return check;
    }

    /* The state record's address, with carry set and overflow clear from comparing a nonzero state. */
    check.callback = (ConnCallbackResult){A_eStruct200FE00, 0, true, false};
    check.flagValue = state - LINK_STATE_LOST;

    if (state == LINK_STATE_LOST) {
        byte_200FE02 = LINK_STATE_LOSS_HANDLED;
        check.flagValue = LINK_STATE_LOSS_HANDLED;
    }
    return check;
}

Next rfu_pollLinkLossState(void) {
    u32 saved_r4 = R4;
    LinkLossCheck r = check_link_loss_state();
    cpu.c = r.callback.carry;
    cpu.v = r.callback.overflow;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── struct200FE00_updateByByte4_81464FC ── */
/* Modes, stages and timer values of the state block, as this function uses them. */
enum {
    STAGE_IDLE = 0,
    STAGE_PLAIN = 2,
    STAGE_WITH_FOLLOW_UP = 3,

    MODE_START_FOLLOW_UP = 5,
    MODE_START_BRIEF = 6,
    MODE_START_PLAIN_A = 7,
    MODE_START_PLAIN_B = 8,
    MODE_LONG_WAIT_A = 9,
    MODE_LONG_WAIT_B = 10,
    MODE_LONG_WAIT_THEN_B = 11,

    FIRST_TRANSITION_MODE = MODE_START_FOLLOW_UP,
    LAST_TRANSITION_MODE = MODE_LONG_WAIT_THEN_B,

    BRIEF_TIMER_FRAMES = 1,
    LONG_TIMER_FRAMES = 40
};

/* Advance the state machine one step according to its mode, unless it is idle.
 * The exit struct carries the operands of a compare that yields the original's flags. */
static void advance_state_machine(void) {
    u32 stage = eStruct200FE00.unk_07;
    u32 mode;
    u32 mode_index;

    if (stage == STAGE_IDLE) {
        return;
    }

    mode = eStruct200FE00.unk_04;
    mode_index = mode - FIRST_TRANSITION_MODE;
    if (mode_index > LAST_TRANSITION_MODE - FIRST_TRANSITION_MODE) { /* no transition for this mode */
        return;
    }

    switch (mode) {
    case MODE_START_FOLLOW_UP:
        eStruct200FE00.unk_07 = STAGE_WITH_FOLLOW_UP;
        eStruct200FE00.unk_04 = MODE_LONG_WAIT_A;
        break;
    case MODE_START_BRIEF:
        eStruct200FE00.unk_07 = STAGE_PLAIN;
        eStruct200FE00.unk_1A = BRIEF_TIMER_FRAMES;
        break;
    case MODE_START_PLAIN_A:
    case MODE_START_PLAIN_B:
        eStruct200FE00.unk_07 = STAGE_PLAIN;
        break;
    case MODE_LONG_WAIT_A:
    case MODE_LONG_WAIT_B:
        eStruct200FE00.unk_1A = LONG_TIMER_FRAMES;
        break;
    default: /* MODE_LONG_WAIT_THEN_B */
        eStruct200FE00.unk_1A = LONG_TIMER_FRAMES;
        eStruct200FE00.unk_04 = MODE_LONG_WAIT_B;
        break;
    }
}

Next struct200FE00_updateByByte4_81464FC(void) {
    advance_state_machine();
    RETURN_TO_CALLER();
}

/* ── rfu_isNotConnected ── */
/* rfu connection state value meaning the link is fully connected. */
#define RFU_STATE_CONNECTED 3

/* Result of the connection check: r0 is 0 when connected and 1 otherwise,
 * and state is the raw value the compare flags are taken from. */

RfuConnectionCheck check_rfu_connection(void) {
    RfuConnectionCheck check;
    check.state = rfu_connectionState;
    if (check.state == RFU_STATE_CONNECTED) {
        check.notConnected = 0;
    } else {
        check.notConnected = 1;
    }
    return check;
}

/* rfu_isNotConnected: 0814656C-08146588 THUMB, bn6f libs.s:5253
 * inputs: lr  outputs: c v r0  clobbers: nz r1  preserved: - */
Next rfu_isNotConnected(void) {
    RfuConnectionCheck check = check_rfu_connection();
    R0 = check.notConnected;
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkSessionStateVars ── */
enum { LINK_SESSION_START_BYTE_2010160 = 0x20, LINK_SESSION_START_HALFWORD_200FE50 = 0xF0 };

/* Reset the RFU link-session state bytes and halfword to their startup values. */
void init_link_session_state_vars(void) {
    byte_200FE80 = 0;
    byte_2010160 = LINK_SESSION_START_BYTE_2010160;
    byte_200FFE4 = 1;
    byte_2010164 = 1;
    word_200FE50 = LINK_SESSION_START_HALFWORD_200FE50;
}

/* rfu_initLinkSessionStateVars: 08146588-081465BC THUMB, bn6f libs.s:5276
 * inputs: lr | outputs: - | clobbers: nz r0 r1 | preserved: - */
Next rfu_initLinkSessionStateVars(void) {
    init_link_session_state_vars();
    RETURN_TO_CALLER();
}
