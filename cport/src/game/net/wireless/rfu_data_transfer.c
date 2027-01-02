/*
 * net/wireless/rfu_data_transfer.c
 * The adapter library: reliable and fast data transfer.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── rfu_NI_setSendData ── */
RfuSendResult rfu_set_send_data(u8 state, u8 slotMask, u8 size, u32 src, u32 *stackArgs, u8 *budget, u32 r12);

enum {
    /* Communication state passed to the shared send routine for an NI (numbered, reliable) transfer. */
    RFU_SEND_STATE_NI = 0x20,
    /* Stack used by the NI send: the saved registers plus the size argument at the bottom. */
    NI_SEND_FRAME_BYTES = 20
};

/* Start an NI transfer of `size` bytes from `src` to the client slots in `client_slots`.
 * The shared send setup takes the size as a stack argument: it is stored in `size_arg`,
 * found at guest address `stack_args`. The result's error is its 16-bit error code. */
static RfuSendResult ni_set_send_data(u8 client_slots, u8 subframe_size, u32 src, u32 size, u32 *size_arg,
                                      u32 *stack_args, u8 *budget, u32 uni_slot) {
    RfuSendResult result;

    *size_arg = size;
    result = rfu_set_send_data(RFU_SEND_STATE_NI, client_slots, subframe_size, src, stack_args, budget, uni_slot);
    result.error = (u16)result.error;
    return result;
}

/* rfu_NI_setSendData(r0 = client slots, r1 = subframe size, r2 = src, r3 = size) -> r0 */
Next rfu_NI_setSendData(void) {
    SP -= NI_SEND_FRAME_BYTES;
    RfuSendResult result = ni_set_send_data((u8)R0, (u8)R1, R2, R3, G(u32, SP), G(u32, SP), G(u8, R9), R12);
    SP += NI_SEND_FRAME_BYTES;
    R0 = result.error;
    R2 = result.link_status_or_slot;
    R3 = R8; /* as the shared send routine leaves it */
    R12 = result.uni_slot_address;
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_setSendData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r10, r12;
} call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData;
/* register form: generated wrapper: rfu_STC_setSendData_org has no typed C interface yet */
static inline call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData call_rfu_STC_setSendData_org_rfu_UNI_setSendData(
    u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_STC_setSendData_org);
    return (call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData){R0, R10, R12};
}

/* rfu_UNI_setSendData: sends one byte through rfu_STC_setSendData_org.
 * The destination slot is the data byte plus 3 when the mode byte is 1, else plus 2.
 * Returns the callee's r0 truncated to 16 bits. */
u32 uni_set_send_data(u32 cmd, u32 data_word, u32 data_byte) {
    u8 mode = LD8(LD32(A_dword_2010CC0));
    u8 slot = (u8)((u8)data_byte + (mode == 1 ? 3 : 2));
    call_rfu_STC_setSendData_org_result_rfu_UNI_setSendData res;

    /* register form: the callee's 5th argument (0) is passed on the stack at [sp],
     * so the outgoing argument slot is reserved and written before the call. */
    SP -= 8;
    ST32(SP, 0);
    res = call_rfu_STC_setSendData_org_rfu_UNI_setSendData(0x10, (u8)cmd, slot, data_word);
    SP += 8;
    return res.r0 & 0xFFFF;
}

/* rfu_UNI_setSendData: r0 = command byte, r1 = data word, r2 = data byte. Returns r0. */
Next rfu_UNI_setSendData(void) {
    R0 = uni_set_send_data(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── rfu_NI_CHILD_setSendGameName ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r10, r12;
} call_rfu_STC_setSendData_org_result;
/* register form: generated wrapper: rfu_STC_setSendData_org has no typed C interface yet */
static inline call_rfu_STC_setSendData_org_result call_rfu_STC_setSendData_org(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_STC_setSendData_org);
    return (call_rfu_STC_setSendData_org_result){R0, R10, R12};
}

/* rfu_NI_CHILD_setSendGameName: 0814ABB8-0814ABEC THUMB, bn6f libs.s:15029.
 * Sends one byte of game name through rfu_STC_setSendData_org. The first argument
 * selects a bit in the send mask (slots 0..7; anything higher selects nothing).
 * Returns the callee's result, zero-extended to 16 bits. */
u32 send_game_name_chunk(u32 slot_arg, u32 chunk_arg) {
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
    result = call_rfu_STC_setSendData_org(0x40, slot_mask, chunk, send_state).r0;
    SP += 8;

    return result & 0xFFFF;
}

/* rfu_NI_CHILD_setSendGameName(r0 = slot, r1 = chunk) -> r0 */
Next rfu_NI_CHILD_setSendGameName(void) {
    R0 = send_game_name_chunk(R0, R1);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_setSendData_org ── */
/* Error codes returned to the caller */
#define RFU_ERR_NOT_LINKED    0x301 /* neither parent nor child */
#define RFU_ERR_NO_SLOT       0x400 /* no target slot given */
#define RFU_ERR_SLOT_NOT_CONN 0x401 /* a target slot is not connected */
#define RFU_ERR_SLOT_BUSY     0x402 /* a target slot is already sending */
#define RFU_ERR_DATA_SIZE     0x500 /* over the frame budget, or no room past the header */

/* Bits of the send state argument */
#define SEND_STATE_NI       0x10
#define SEND_STATE_UNI      0x20
#define SEND_STATE_UNI_ONLY 0x40

enum {
    RFU_ROLE_CHILD = 0,
    RFU_ROLE_PARENT = 1,
    RFU_ROLE_NOT_LINKED = 0xFF,
    RFU_SLOT_COUNT_rfu_STC_setSendData_org = 4,
    RFU_ALL_SLOTS_MASK = 0xF,
    SLOT_STATE_SEND_START = 0x8021,
    SLOT_STATE_SENDING = 0x8024,
    START_PACKET_SIZE = 7 /* data type, payload size and data size */
};

/* Link status, layout as this function uses it */
typedef struct {
    u8 role; /* parent, child or not linked */
    u8 pad_01;
    u8 unk_02; /* together with unk_03: the connected slots */
    u8 unk_03;
    u8 slotsSendingUni;
    u8 pad_05;
    u8 slotsSendingNi;
    u8 pad_07[8];
    u8 parentFrameBytesLeft;
    u8 childFrameBytesLeft[RFU_SLOT_COUNT_rfu_STC_setSendData_org];
} RfuSendLinkStatus;

/* Connection slot send entry for a UNI send state, layout as this function uses it */
typedef struct {
    u16 state;
    u16 failCounter;
    u8 *nowPtr; /* next byte to send */
    u8 pad_08[0xC];
    u32 remainSize;
    u16 errorCode;
    u8 targetSlots;
    u8 recvAckFlags[RFU_SLOT_COUNT_rfu_STC_setSendData_org];
    u8 ack;
    u8 phase;
    u8 sequence[RFU_SLOT_COUNT_rfu_STC_setSendData_org];
    u8 pad_25[3];
    u32 src;
    u8 originalTargetSlots;
    u8 dataType; /* first byte of the start packet */
    u16 payloadSize;
    u32 dataSize;
} RfuSendSlot;

/* Send entry for an NI send state, layout as this function uses it */
typedef struct {
    u16 state;
    u8 pad_02;
    u8 targetSlots;
    u16 payloadSize;
    u8 pad_06[2];
    u32 src;
} RfuSendNiRecord;

/* Queue data for sending to the slots in slotMask.
 * dataSizeArg: address of the fifth argument, the data size stored in a UNI slot.
 * budget: byte holding the bytes left in the frame; only replaced for parent and child.
 * uniSlotIn: passed back unchanged unless a UNI slot is set up. */
RfuSendResult rfu_set_send_data(u8 state, u8 slotMask, u8 size, u32 src, u32 *dataSizeArg, u8 *budget, u32 uniSlotIn) {
    RfuSendResult result;
    RfuSendLinkStatus *link = (RfuSendLinkStatus *)dword_2010CC0;
    u32 busyMask;
    u32 slot;
    u32 headerSize;
    u32 savedIme;
    u32 i;

    result.link_status_or_slot = (uintptr_t)link;
    result.uni_slot_address = uniSlotIn;

    if (link->role == RFU_ROLE_NOT_LINKED) {
        result.error = RFU_ERR_NOT_LINKED;
        return result;
    }
    if ((slotMask & RFU_ALL_SLOTS_MASK) == 0) {
        result.error = RFU_ERR_NO_SLOT;
        return result;
    }
    if (((link->unk_02 | link->unk_03) & slotMask) != slotMask) {
        result.error = RFU_ERR_SLOT_NOT_CONN;
        return result;
    }
    busyMask = (state & SEND_STATE_NI) ? link->slotsSendingNi : link->slotsSendingUni;
    if (busyMask & slotMask) {
        result.error = RFU_ERR_SLOT_BUSY;
        return result;
    }

    /* lowest slot in the mask */
    slot = 0;
    if (!(slotMask & 1)) {
        do {
            slot++;
        } while (slot < RFU_SLOT_COUNT_rfu_STC_setSendData_org && !((slotMask >> slot) & 1));
    }
    result.link_status_or_slot = slot;

    /* pick the frame budget byte: parent has one, a child has one per slot */
    link = (RfuSendLinkStatus *)dword_2010CC0;
    if (link->role == RFU_ROLE_PARENT) {
        budget = &link->parentFrameBytesLeft;
    } else if (link->role == RFU_ROLE_CHILD) {
        budget = &link->childFrameBytesLeft[slot];
    }

    /* the header size is the first byte of the role's frame parameters */
    link = (RfuSendLinkStatus *)dword_2010CC0;
    headerSize = *(const u8 *)&rfuLLSFParamTable_81C03AC[link->role];
    if (size > *budget || size <= headerSize) {
        result.error = RFU_ERR_DATA_SIZE;
        return result;
    }

    savedIme = REG_IME;
    REG_IME = 0;

    if ((state & SEND_STATE_UNI) || state == SEND_STATE_UNI_ONLY) {
        RfuSendSlot *uni = (RfuSendSlot *)rfuConnectionSlots[slot];

        uni->errorCode = 0;
        uni->nowPtr = &uni->dataType;
        uni->remainSize = START_PACKET_SIZE;
        uni->originalTargetSlots = slotMask;
        uni->targetSlots = slotMask;
        uni->payloadSize = size - headerSize;
        uni->dataType = (state & SEND_STATE_UNI) ? 0 : 1;
        uni->dataSize = *dataSizeArg;
        uni->src = src;
        uni->ack = 0;
        uni->phase = 0;
        for (i = 0; i < RFU_SLOT_COUNT_rfu_STC_setSendData_org; i++) {
            uni->recvAckFlags[i] = 0;
            uni->sequence[i] = 1;
        }
        /* reset the counter of every targeted slot */
        for (i = 0; i < RFU_SLOT_COUNT_rfu_STC_setSendData_org; i++) {
            if ((slotMask >> i) & 1) {
                ((RfuSendSlot *)rfuConnectionSlots[i])->failCounter = 0;
            }
        }
        link = (RfuSendLinkStatus *)dword_2010CC0;
        link->slotsSendingUni |= slotMask;
        *budget -= size;
        uni->state = SLOT_STATE_SEND_START;

        result.link_status_or_slot = (uintptr_t)uni;
        result.uni_slot_address = (uintptr_t)uni;
    } else if (state & SEND_STATE_NI) {
        RfuSendNiRecord *ni = (RfuSendNiRecord *)off_2010CA0[slot];

        ni->targetSlots = slotMask;
        ni->src = src;
        ni->payloadSize = size - headerSize;
        *budget -= size;
        ni->state = SLOT_STATE_SENDING;
        link = (RfuSendLinkStatus *)dword_2010CC0;
        link->slotsSendingNi |= slotMask;

        result.link_status_or_slot = (uintptr_t)link;
    }

    REG_IME = savedIme;
    result.error = 0;
    return result;
}

/* rfu_STC_setSendData_org(r0 = state, r1 = slot mask, r2 = size, r3 = source, [sp] = fifth arg) -> r0 */
Next rfu_STC_setSendData_org(void) {
    RfuSendResult result = rfu_set_send_data(R0, R1, R2, R3, G(u32, SP), G(u8, R9), R12);
    R0 = result.error;
    R2 = result.link_status_or_slot;
    R3 = R8; /* the original's epilogue leaves the caller's r8 in r3 */
    R12 = result.uni_slot_address;
    RETURN_TO_CALLER();
}

/* ── rfu_changeSendTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_frame(u32 slot_arg, u32 suppress_arg, Rec_set_recv_buffer_conn *frame);
/* generated wrapper: rfu_STC_releaseFrame calls its typed function release_frame directly (C values, no guest registers) */
static inline u32 call_rfu_STC_releaseFrame_rfu_changeSendTarget(u32 slot_arg, u32 suppress_arg,
                                                                 Rec_set_recv_buffer_conn *frame) {
    return release_frame(slot_arg, suppress_arg, frame);
}

/* Changes which peers a wireless connection sends to. Kind 0x20 works on rfuConnectionSlots,
 * kind 0x10 on the link table at off_2010CA0. A bad index, kind, state or a conflicting peer
 * leaves everything unchanged. */

#define RFU_CONN_COUNT          4
#define RFU_KIND_SLOT           0x20
#define RFU_KIND_LINK           0x10
#define RFU_STATUS_SLOT_MASK    0x8020
#define RFU_STATUS_LINK         0x8024
#define RFU_CONN_STATE_RELEASED 0x27 /* state written after releasing the frame */
#define REPLACE_ALL_BITS_MASK   0xFFFFFFFFu

/* One connection entry of either table; layout as this function uses it. */
typedef struct {
    u16 Status; /* 0x00 */
    union {
        u16 unk_02; /* 0x02: zeroed when a send target is dropped */
        struct {
            u8 pad_02[1];
            u8 LinkTargets; /* 0x03: target bits owned by this link */
        };
    };
    u8 pad_04[22];
    u8 SendTargets; /* 0x1A: current send-target bitmask */
} RfuConnection;

/* The caller's table address is left as it was. */
static SendTargetExit exit_keep_table(u32 targets_or_status) {
    SendTargetExit e = {targets_or_status, 0, 0};
    return e;
}

/* The exit also hands back the address of rfuConnectionSlots. */
static SendTargetExit exit_slot_table(u32 targets_or_status) {
    SendTargetExit e = {targets_or_status, A_rfuConnectionSlots, REPLACE_ALL_BITS_MASK};
    return e;
}

/* Target bits used by the other links in the table (not `index`). */
static u32 other_links_mask(RfuConnection **table, u32 index) {
    u32 mask = 0;
    for (u32 i = 0; i < RFU_CONN_COUNT; i++) {
        if (i != index) {
            mask |= table[i]->LinkTargets;
        }
    }
    return mask;
}

/* Kind 0x20: change the send target of a connection in rfuConnectionSlots. */
static SendTargetExit change_slot_targets(u32 index, u32 newTargets) {
    RfuConnection **table = (RfuConnection **)rfuConnectionSlots;
    RfuConnection *slot = table[index];
    u32 status = slot->Status;
    u32 oldTargets = slot->SendTargets;
    u32 changed = newTargets ^ oldTargets; /* bits that differ */
    u32 added = changed & newTargets;      /* bits that would be newly set */
    u32 savedIme;
    Rec_change_slot_targets_shared *shared;
    u32 sharedRemaining;
    SendTargetExit result;

    if ((status & RFU_STATUS_SLOT_MASK) != RFU_STATUS_SLOT_MASK) {
        return exit_slot_table(status);
    }
    if (added != 0) {
        return exit_slot_table(added);
    }
    if (changed == 0) {
        return exit_slot_table(added);
    }

    /* Only dropped bits remain in `changed`. Clear them with interrupts off. */
    savedIme = REG_IME;
    REG_IME = 0;

    for (u32 i = 0; i < RFU_CONN_COUNT; i++) {
        if ((changed >> i) & 1) {
            table[i]->unk_02 = 0;
        }
    }

    shared = (Rec_change_slot_targets_shared *)dword_2010CC0;
    sharedRemaining = shared->unk_04 & ~changed;
    shared->unk_04 = sharedRemaining;

    slot->SendTargets = newTargets;

    result = exit_slot_table(sharedRemaining);
    if (newTargets == 0) {
        /* No targets left: release the connection frame. The original then
         * writes the state through the same slot pointer. */
        u32 released = call_rfu_STC_releaseFrame_rfu_changeSendTarget(index, 0, (Rec_set_recv_buffer_conn *)slot);
        slot->Status = RFU_CONN_STATE_RELEASED;
        result = exit_slot_table(released);
    }

    REG_IME = savedIme;
    return result;
}

/* Kind 0x10: change the target bits of a link in off_2010CA0. */
static SendTargetExit change_link_targets(u32 index, u32 newTargets) {
    RfuConnection **table = (RfuConnection **)off_2010CA0;
    RfuConnection *link = table[index];
    u32 status = link->Status;
    u32 others;
    u32 savedIme;
    Rec_change_link_targets_shared *shared;

    if (status != RFU_STATUS_LINK) {
        return exit_keep_table(status);
    }

    others = other_links_mask(table, index);
    if ((newTargets & others) != 0) {
        return exit_keep_table(newTargets & others);
    }

    savedIme = REG_IME;
    REG_IME = 0;

    /* Drop this link's old bits from the shared mask, then add the new ones. */
    shared = (Rec_change_link_targets_shared *)dword_2010CC0;
    shared->unk_06 = shared->unk_06 & ~link->LinkTargets;

    shared = (Rec_change_link_targets_shared *)dword_2010CC0;
    shared->unk_06 = shared->unk_06 | newTargets;

    link->LinkTargets = newTargets;

    REG_IME = savedIme;
    return exit_keep_table(savedIme);
}

SendTargetExit change_send_target(u32 kind, u32 index, u32 newTargets) {
    /* The error exits hand back the new targets shifted to the top byte. */
    if (index >= RFU_CONN_COUNT) {
        return exit_keep_table(newTargets << 24);
    }
    if (kind == RFU_KIND_SLOT) {
        return change_slot_targets(index, newTargets);
    }
    if (kind == RFU_KIND_LINK) {
        return change_link_targets(index, newTargets);
    }
    return exit_keep_table(newTargets << 24);
}

Next rfu_changeSendTarget(void) {
    u32 entryLr = LR; /* the caller's lr. */
    SendTargetExit x = change_send_target((u8)R0, (u8)R1, (u8)R2);
    R2 = x.targets_or_status;
    R12 = (x.table_address & x.r12Mask) | (R12 & ~x.r12Mask);
    RETURN_TO_CALLER();
}

/* ── rfu_NI_stopReceivingData ── */
u32 release_frame(u32 slot_arg, u32 suppress_arg, Rec_set_recv_buffer_conn *frame);

/* Connection slot status, layout as this function uses it: the receive state is at 0x34. */
typedef struct {
    u8 pad_00[0x34];
    u16 RecvState;
} RfuStopSlotStatus;

enum {
    RFU_SLOT_COUNT_rfu_NI_stopReceivingData = 4,
    RFU_RECV_ACTIVE_BIT = 0x8000,           /* receive state bit 15: slot is active */
    RFU_RECV_STATE_LAST = 0x8043,           /* active, on the last block */
    RFU_RECV_STATE_FAILED = 0x47,           /* stopped before the last block */
    RFU_RECV_STATE_SENDSIDE_UNKNOWN = 0x48, /* stopped on the last block */
    RELEASE_FRAME_SUPPRESS = 1              /* suppress argument of release_frame */
};

/* Stop receiving on one RFU connection slot (0..3); a bad index does nothing.
 * The first result is the last slot or frame address used, the second is passed through. */
StopReceivingResult stop_receiving_data(u32 slot_arg, u32 incoming_address) {
    u32 slot = slot_arg & 0xFF;

    if (slot >= RFU_SLOT_COUNT_rfu_NI_stopReceivingData) {
        return (StopReceivingResult){incoming_address};
    }

    RfuStopSlotStatus *slot_status = (RfuStopSlotStatus *)rfuConnectionSlots[slot];
    u16 *recv_state = &slot_status->RecvState;

    /* Interrupts off while the slot is edited; the old IME value is restored at the end. */
    u32 ime_saved = REG_IME;
    REG_IME = 0;

    u32 state = *recv_state;
    u32 last_address = (uintptr_t)slot_status;

    if (state & RFU_RECV_ACTIVE_BIT) {
        /* Mark the slot as stopped, then clear its receive bit and release the frame. */
        u32 new_state = (state == RFU_RECV_STATE_LAST) ? RFU_RECV_STATE_SENDSIDE_UNKNOWN : RFU_RECV_STATE_FAILED;
        *recv_state = new_state;

        Rec_stop_receiving_data_flags_obj *link_table = (Rec_stop_receiving_data_flags_obj *)dword_2010CC0;
        u32 receive_bits = link_table->unk_05;
        link_table->unk_05 = receive_bits & ~(1u << slot);

        last_address = release_frame(slot, RELEASE_FRAME_SUPPRESS, (Rec_set_recv_buffer_conn *)recv_state);
    }

    REG_IME = ime_saved;
    return (StopReceivingResult){last_address};
}

Next rfu_NI_stopReceivingData(void) {
    StopReceivingResult res = stop_receiving_data(R0, R2);
    R2 = res.slot_address;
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
enum {
    RFU_SEND_SLOT_COUNT = 4,
    RFU_SLOT_MAGIC = 0x8024,
    RFU_MODE_SHARED_COUNTER = 1, /* control mode: one counter is used for any slot */
    RFU_SHARED_COUNTER_OFFSET = 0xF,
    RFU_SLOT_COUNTERS_OFFSET = 0x10
};

/* Queues a payload on a slot if enough bytes are available. Gives back the slot
 * number if the slot is rejected, else the number of bytes that were available. */
u32 rfu_change_and_ready_send(u8 slot, u32 payload, u8 length) {
    u32 result = slot;

    if (slot >= RFU_SEND_SLOT_COUNT) {
        return result;
    }
    Rec_rfu_change_and_ready_send_slotPtr *slotPtr = (Rec_rfu_change_and_ready_send_slotPtr *)off_2010CA0[slot];
    if (slotPtr->unk_00 != RFU_SLOT_MAGIC) {
        return result;
    }

    /* Find the byte counter that this slot draws from. */
    u8 *control = (u8 *)dword_2010CC0;
    u8 *counter;
    if (*control == RFU_MODE_SHARED_COUNTER) {
        counter = &control[RFU_SHARED_COUNTER_OFFSET];
    } else {
        counter = &control[slot + RFU_SLOT_COUNTERS_OFFSET];
    }

    u8 available = slotPtr->unk_04_u8 + *counter;
    result = available;

    if (available < length) {
        return result;
    }

    /* Queue the payload with interrupts masked, then restore IME. */
    u16 savedIme = REG_IME;
    REG_IME = 0;

    slotPtr->unk_08 = payload;
    *counter = available - length;
    slotPtr->unk_04 = length;
    slotPtr->unk_02 = 1;

    REG_IME = savedIme;
    return result;
}

Next rfu_UNI_changeAndReadySendData(void) {
    u32 res = rfu_change_and_ready_send((u8)R0, R1, (u8)R2);
    R3 = res;
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_readySendData ── */
/* rfu_UNI_readySendData (0814B068): for a link slot index 0..3, look up that slot's
 * UNI send buffer. If the buffer header halfword holds the expected value (0x8024),
 * mark the slot ready to send.
 * Returns the operands of the last comparison, which set the flags: slot index vs. the
 * last slot when out of range, else the header halfword vs. the expected value. */

enum { UNI_SEND_SLOT_COUNT = 4, UNI_SEND_HEADER_MAGIC = 0x8024 };

CompareOperands_rfu_UNI_readySendData rfu_ready_send_data(u32 slot_index) {
    CompareOperands_rfu_UNI_readySendData last_cmp;

    /* Out-of-range slot: nothing to do. */
    if (slot_index > UNI_SEND_SLOT_COUNT - 1) {
        last_cmp.lhs = slot_index;
        last_cmp.rhs = UNI_SEND_SLOT_COUNT - 1;
        return last_cmp;
    }

    /* The slot table holds one buffer address per slot. */

    RfuSlotState *buffer = off_2010CA0[slot_index];
    u32 header = buffer->unk_00;

    last_cmp.lhs = header;
    last_cmp.rhs = UNI_SEND_HEADER_MAGIC;

    /* Mark the buffer ready only if its header carries the expected value. */
    if (header == UNI_SEND_HEADER_MAGIC) {
        buffer->unk_02 = 1;
    }

    return last_cmp;
}

Next rfu_UNI_readySendData(void) {
    CompareOperands_rfu_UNI_readySendData cmp = rfu_ready_send_data((u8)R0);
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_clearRecvNewDataFlag ── */
enum {
    UNI_RECV_SLOT_COUNT = 4, /* receive slots that have a control block */
};

/* Clear the "new data received" flag of receive slot `channel`.
 * Only slots 0..3 have a control block; other indices do nothing. */
void clear_recv_new_data_flag(u8 channel) {
    if (channel >= UNI_RECV_SLOT_COUNT) {
        return;
    }

    RfuSlotState *slot_block = off_2010CA0[channel];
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

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_STWI_send_DataTxREQ_result;
/* register form: generated wrapper: STWI_send_DataTxREQ has no typed C interface yet */
static inline call_STWI_send_DataTxREQ_result call_STWI_send_DataTxREQ(u32 r0, u32 r1, u32 r7, u32 r8, u32 r9, u32 r11,
                                                                       u32 r12) {
    R0 = r0;
    R1 = r1;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_DataTxREQ);
    return (call_STWI_send_DataTxREQ_result){
        R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_STWI_send_DataTxAndChangeREQ_result;
/* register form: generated wrapper: STWI_send_DataTxAndChangeREQ has no typed C interface yet */
static inline call_STWI_send_DataTxAndChangeREQ_result call_STWI_send_DataTxAndChangeREQ(u32 r0, u32 r1, u32 r7, u32 r8,
                                                                                         u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_DataTxAndChangeREQ);
    return (call_STWI_send_DataTxAndChangeREQ_result){
        R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_constructSendLLFrame_result;
/* register form: generated wrapper: rfu_constructSendLLFrame has no typed C interface yet */
static inline call_rfu_constructSendLLFrame_result call_rfu_constructSendLLFrame(u32 r11) {
    R11 = r11;
    GUEST_CALL(rfu_constructSendLLFrame);
    return (call_rfu_constructSendLLFrame_result){R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_rfufunc_tailCallStub_814DA64_result_rfu_REQ_sendData;
/* register form: generated wrapper: rfufunc_tailCallStub_814DA64 has no typed C interface yet */
static inline call_rfufunc_tailCallStub_814DA64_result_rfu_REQ_sendData
call_rfufunc_tailCallStub_814DA64_rfu_REQ_sendData(u32 r0, u32 r1, u32 r4) {
    SET_FLAGS_CMP(r1, 0); /* the callback is entered with the flags of the test for it */
    R0 = r0;
    R1 = r1;
    R4 = r4;
    GUEST_CALL(rfufunc_tailCallStub_814DA64);
    return (call_rfufunc_tailCallStub_814DA64_result_rfu_REQ_sendData){
        R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r6, r10;
    bool z, n, c, v;
} call_STWI_send_MS_ChangeREQ_result_rfu_REQ_sendData;
/* register form: generated wrapper: STWI_send_MS_ChangeREQ has no typed C interface yet */
static inline call_STWI_send_MS_ChangeREQ_result_rfu_REQ_sendData call_STWI_send_MS_ChangeREQ_rfu_REQ_sendData(
    u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_MS_ChangeREQ);
    return (call_STWI_send_MS_ChangeREQ_result_rfu_REQ_sendData){
        R1, R2, R3, R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

enum {
    LINK_MODE_PARENT = 1,
    LINK_MODE_NONE = 0xFF,
    SAVED_FRAME_BYTES = 12, /* r4, r5, lr */
};

/* r1-r3 as the original leaves them, plus operands that reproduce its final flags:
 * ADDS flagA, flagB gives C and V; then nzValue gives N and Z. */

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

    if (n) {
        result->nzValue = 0x80000000;
    } else if (z) {
        result->nzValue = 0;
    } else {
        result->nzValue = 1;
    }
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
    Rec_send_data_linkStatus *linkStatus = (Rec_send_data_linkStatus *)dword_2010CC0;
    u32 linkMode = linkStatus->unk_00;
    bool sendNullFrame = false;
    bool nothingToSend = false;

    result.r1 = linkMode;
    result.r2 = (u32)(uintptr_t)linkStatus;
    result.r3 = r3;
    /* every exit that doesn't end in a callee leaves the flags of an "equal" compare */
    keep_flags(&result, true, false, true, false);

    if (linkMode == LINK_MODE_NONE) {
        return result;
    }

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
        Rec_send_data_linkStatus *rfuStatic = (Rec_send_data_linkStatus *)dword_2010CC4;
        u32 current;

        tablePtr = A_dword_2010CC4;
        result.r2 = (u32)(uintptr_t)rfuStatic;
        if (rfuStatic->unk_03 != 0) {
            rfuStatic->unk_08 = 0x10;
            ST8((u32)(uintptr_t)dword_2010CC4 + 7, 0);
        }

        current = (u32)(uintptr_t)dword_2010CC4;
        if (LD8(current + 8) != 0) {
            ST8(current + 8, LD8(current + 8) - 1);
        } else {
            ST8(current + 7, LD8(current + 7) + 1);
        }

        current = (u32)(uintptr_t)dword_2010CC4;
        if (LD8(current + 8) != 0) {
            result.r1 = current;
            sendNullFrame = true;
        } else {
            result.r1 = LD8(current + 7);
            sendNullFrame = (result.r1 & 0xF) == 0;
        }

        if (sendNullFrame) {
            u32 rfuFixed = (u32)(uintptr_t)dword_2010CC8;

            ST32(rfuFixed + 0x68, 1);
            ST32(rfuFixed + 0x78, 0xFF);
            result.r1 = rfuFixed;
            set_live_registers(&result, A_dword_2010CC8, clockChange);
            call_STWI_set_Callback_M_rfu_REQ_sendData(A_rfu_CB_sendData3 + 1);
            if (clockChange == 0) {
                call_STWI_send_DataTxREQ_result sent =
                    call_STWI_send_DataTxREQ((u32)(uintptr_t)dword_2010CC8 + 0x68, 1, r7, r8, r9, r11, r12);
                result.r1 = sent.r1;
                result.r2 = sent.r2;
                result.r3 = sent.r3;
                keep_flags(&result, sent.z, sent.n, sent.c, sent.v);
            } else {
                call_STWI_send_DataTxAndChangeREQ_result sent =
                    call_STWI_send_DataTxAndChangeREQ((u32)(uintptr_t)dword_2010CC8 + 0x68, 1, r7, r8, r9, r11, r12);
                result.r1 = sent.r1;
                result.r2 = sent.r2;
                result.r3 = sent.r3;
                keep_flags(&result, sent.z, sent.n, sent.c, sent.v);
            }
            return result;
        }
    } else {
        /* build the link-layer frame if none is ready, then send it */
        if (LD8((u32)(uintptr_t)dword_2010CC0 + 0xE) == 0) {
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

        if (LD8((u32)(uintptr_t)dword_2010CC0 + 0xE) != 0) {
            u32 buffer;
            u32 words;

            set_live_registers(&result, tablePtr, clockChange);
            call_STWI_set_Callback_M_rfu_REQ_sendData(A_rfu_CB_sendData + 1);
            buffer = (u32)(uintptr_t)dword_2010CC8 + 0x68;
            words = (u8)(LD32((u32)(uintptr_t)dword_2010CC4 + 0x24) + 4);

            if (clockChange != 0) {
                call_STWI_send_DataTxAndChangeREQ_result sent =
                    call_STWI_send_DataTxAndChangeREQ(buffer, words, r7, r8, r9, r11, r12);
                result.r1 = sent.r1;
                result.r2 = sent.r2;
                result.r3 = sent.r3;
                keep_flags(&result, sent.z, sent.n, sent.c, sent.v);
                return result;
            } else {
                call_STWI_send_DataTxREQ_result sent = call_STWI_send_DataTxREQ(buffer, words, r7, r8, r9, r11, r12);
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

    if (LD8((u32)(uintptr_t)dword_2010CC0) == LINK_MODE_PARENT) {
        /* parent: report to the request callback, if one is set */
        u32 callback = LD32((u32)(uintptr_t)pSTWIWork + 0x1C);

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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
SendDataResult send_data_in_frame(u8 clockChange, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* the guest calls below take these registers from here */
    R7 = r7;
    R8 = r8;
    R9 = r9;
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
u32 release_frame(u32 slot_arg, u32 suppress_arg, Rec_set_recv_buffer_conn *frame);
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

enum {
    RFU_SLOT_COUNT_rfu_CB_sendData = 4,
    SLOT_STATE_SEND_NULL = 0x8020, /* slot state: empty (terminating) frame being sent */
    SLOT_STATE_SEND_OK = 0x26,     /* slot state: send finished successfully */
    REQ_ID_SEND_DATA = 0x24
};

/* RFU library work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 SendingSlots; /* bitmask of the slots still sending */
    u8 pad_05[2];
    u8 DoneSlots; /* bitmask of the slots whose completion is to be reported */
    u8 pad_08[6];
    u8 SendBusy; /* cleared when the send request has finished */
} RfuSendWork;

/* Close every connection slot that was sending its terminating null frame.
 * Returns the scratch value the original leaves behind: the last slot's table offset,
 * or the address of the RFU work area if the last slot was closed. */
static u32 close_null_frame_slots(void) {
    u32 scratch = 0;

    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_CB_sendData; slot++) {
        scratch = slot << 2; /* byte offset of the slot in the pointer tables */

        Rec_close_null_frame_slots_slotStatus *slotStatus =
            ((Rec_close_null_frame_slots_slotStatus *)off_2010CA0[slot]);
        if (slotStatus->unk_02 != 0) {
            slotStatus->unk_02 = 0;
        }

        Rec_close_null_frame_slots_comm *comm = (Rec_close_null_frame_slots_comm *)rfuConnectionSlots[slot];
        if (comm->unk_00 != SLOT_STATE_SEND_NULL) {
            continue;
        }

        release_frame(slot, 0, (Rec_set_recv_buffer_conn *)comm);

        RfuSendWork *work = (RfuSendWork *)dword_2010CC0;
        scratch = (uintptr_t)work;
        work->SendingSlots &= ~comm->unk_1A;

        if (comm->unk_2D == 1) { /* this slot's completion is to be reported */
            ((RfuSendWork *)dword_2010CC0)->DoneSlots |= 1 << slot;
        }
        comm->unk_00 = SLOT_STATE_SEND_OK;
    }
    return scratch;
}

/* Wireless adapter "send data" request finished: on success, close the slots that were
 * ending their transfer, then mark the send as no longer busy.
 * Returns the scratch value, unchanged from the one passed in if the request failed. */
static u32 finish_send_data(u16 reqResult, u32 scratch) {
    if (reqResult == 0) {
        scratch = close_null_frame_slots();
    }

    ((RfuSendWork *)dword_2010CC0)->SendBusy = 0;
    return scratch;
}

/* rfu_CB_sendData(r1 = request result) */
/* register form: r2 must hold finish_send_data's result before the request callback runs, because
 * the callback dispatch can return it unchanged and handle_rfu_request_done has no parameter for it. */
Next rfu_CB_sendData(void) {
    u32 returnAddress = LR;
    R2 = finish_send_data((u16)R1, R2);
    RfuReqCallbackResult r = handle_rfu_request_done(REQ_ID_SEND_DATA, (u16)R1);
    R1 = r.r1;
    SET_FLAGS_NZ(r.flagsNZ);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    R0 = returnAddress; /* the original returns with `pop {r0}; bx r0` */
    R3 = R8;            /* and restores r8 by way of r3 */
    RETURN_TO_CALLER();
}

/* ── rfu_CB_sendData2 ── */
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

/* RFU command ID of the "send data" request */
enum { RFU_REQ_SEND_DATA = 0x24 };

/* Completion callback of the wireless adapter's send-data request: forward the
 * 16-bit request result to the common request-callback handler. */
static RfuReqCallbackResult rfu_send_data_done(u16 reqResult) {
    return handle_rfu_request_done(RFU_REQ_SEND_DATA, reqResult);
}

/* rfu_CB_sendData2(r1 = request result) -> r0 = return address, r1 and flags from the handler */
Next rfu_CB_sendData2(void) {
    u32 returnAddress = LR;
    RfuReqCallbackResult result = rfu_send_data_done(R1);
    R0 = returnAddress;
    R1 = result.r1;
    SET_FLAGS_NZ(result.flagsNZ);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_sendData3 ── */
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

/* rfu_CB_sendData3 (0814B2A0): send-data callback of the RFU library.
 *
 * - If the 16-bit length is nonzero, reports request 0x24 with that length.
 * - Otherwise, if the code is 0xFF, reports the end-mark request (0xFF, 0).
 * - Otherwise nothing is reported: the status is the zero length and the flags
 *   are those of comparing the code with the end mark.
 *
 * On the reporting paths the status and flags are the ones the request callback
 * leaves. */

enum { RFU_REQ_SEND_DATA_rfu_CB_sendData3 = 0x24, RFU_REQ_END_MARK = 0xFF };

static RfuReqCallbackResult send_data3(u8 code, u16 length) {
    if (length != 0) {
        return handle_rfu_request_done(RFU_REQ_SEND_DATA_rfu_CB_sendData3, length);
    }

    if (code == RFU_REQ_END_MARK) {
        return handle_rfu_request_done(RFU_REQ_END_MARK, 0);
    }

    /* Nothing sent. The difference of two byte values cannot overflow. */
    return (RfuReqCallbackResult){length, code - RFU_REQ_END_MARK, code >= RFU_REQ_END_MARK, false};
}

/* rfu_CB_sendData3(r0 = code, r1 = length, lr = return address) -> r0, r1, flags */
Next rfu_CB_sendData3(void) {
    u32 returnAddress = LR;
    RfuReqCallbackResult r = send_data3((u8)R0, (u16)R1);
    R0 = returnAddress; /* the original pops the saved return address here */
    R1 = r.r1;
    SET_FLAGS_NZ(r.flagsNZ);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_UNI_constructLLSF ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r8, r10;
} call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_UNI_constructLLSF;
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_UNI_constructLLSF
call_rfu_dispatchCallFromCallback_814DA6C_rfu_STC_UNI_constructLLSF(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5,
                                                                    u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_UNI_constructLLSF){R4, R5, R8, R10};
}

/* UNI send slot (librfu), one per connection slot, pointed to by off_2010CA0 */
#define UNI_SLOT_STATE        0 /* u16 */
#define UNI_SLOT_DATA_READY   2 /* u8 */
#define UNI_SLOT_BM_SLOT      3 /* u8: bitmask of destination slots */
#define UNI_SLOT_PAYLOAD_SIZE 4 /* u16 */
#define UNI_SLOT_SRC          8 /* u32: payload source pointer */

/* rfuLLSFParamTable entry (16 bytes), indexed by parent/child mode */
#define LLSF_PARAM_FRAME_SIZE  0 /* u8: size of the frame header in bytes */
#define LLSF_PARAM_STATE_SHIFT 3 /* u8 */

/* RFU link status (*dword_2010CC0) */
#define LINK_PARENT_CHILD_rfu_STC_UNI_constructLLSF 0x0 /* u8: 1 = parent */
#define LINK_LLSF_READY                             0xE /* u8 */

#define LLSF_MODE_PARENT_rfu_STC_UNI_constructLLSF 1

typedef struct {
    u32 size;       /* bytes of the frame (header + payload), 0 if nothing to send */
    u32 linkStatus; /* what the original leaves in r2 */
} UniLlsfResult;

/* Append the UNI frame of one connection slot (header, then payload) at *destCursor. */
/* register form: the header and source cursor live in a stack buffer whose guest address is
 * passed to the copy routine, and the registers the call overwrites are kept on that stack */
static UniLlsfResult construct_uni_llsf(u8 slotIndex, u32 destCursor, u32 r2) {
    UniLlsfResult result = {0, r2};

    /* stack frame: header word, source cursor, then the saved r8, r4-r7 and lr */
    SP -= 32;
    u32 header = SP;
    u32 srcCursor = SP + 4;
    u32 saved = SP + 8;
    ST32(saved + 4, R4);
    ST32(saved + 8, R5);
    ST32(saved + 12, R6);
    ST32(saved + 16, R7);
    ST32(saved + 20, LR);
    ST32(saved, R8);

    u32 slot = LD32(A_off_2010CA0 + slotIndex * 4);

    if (LD8(slot + UNI_SLOT_DATA_READY) != 0 && LD8(slot + UNI_SLOT_BM_SLOT) != 0) {
        u32 linkStatus = LD32(A_dword_2010CC0);
        u32 param = A_rfuLLSFParamTable_81C03AC + LD8(linkStatus + LINK_PARENT_CHILD_rfu_STC_UNI_constructLLSF) * 16;

        u32 stateBits = LD16(slot + UNI_SLOT_STATE) & 0xF;
        u32 shift = LD8(param + LLSF_PARAM_STATE_SHIFT);
        u32 frame = (shift < 32 ? stateBits << shift : 0) | LD16(slot + UNI_SLOT_PAYLOAD_SIZE);
        ST32(header, frame);
        if (LD8(linkStatus + LINK_PARENT_CHILD_rfu_STC_UNI_constructLLSF) ==
            LLSF_MODE_PARENT_rfu_STC_UNI_constructLLSF) {
            frame |= (u32)LD8(slot + UNI_SLOT_BM_SLOT) << 18;
            ST32(header, frame);
        }

        /* copy the header bytes to the destination */
        u32 copied;
        for (copied = 0; copied < LD8(param + LLSF_PARAM_FRAME_SIZE); copied++) {
            u32 dest = LD32(destCursor);
            ST8(dest, LD8(header + copied));
            ST32(destCursor, dest + 1);
        }

        /* copy the payload with the RFU library's fast copy routine */
        ST32(srcCursor, LD32(slot + UNI_SLOT_SRC));
        u32 rfuFixed = LD32(A_dword_2010CC8);
        u32 payloadSize = LD16(slot + UNI_SLOT_PAYLOAD_SIZE);
        u32 fastCopy = LD32(rfuFixed + 4);
        call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_UNI_constructLLSF after =
            call_rfu_dispatchCallFromCallback_814DA6C_rfu_STC_UNI_constructLLSF(
                srcCursor, destCursor, payloadSize, fastCopy, slot, param, destCursor, srcCursor, slotIndex, R9, R11,
                A_dword_2010CC8);
        slot = after.r4;
        param = after.r5;

        /* mark this slot's frame as ready */
        linkStatus = LD32(A_dword_2010CC0);
        u32 readyBits;
        if (LD8(linkStatus + LINK_PARENT_CHILD_rfu_STC_UNI_constructLLSF) ==
            LLSF_MODE_PARENT_rfu_STC_UNI_constructLLSF) {
            readyBits = 0x10;
        } else {
            u32 bitShift = after.r8 & 0xFF;
            u32 bit = bitShift < 32 ? (u32)0x10 << bitShift : 0;
            readyBits = bit | LD8(linkStatus + LINK_LLSF_READY);
        }
        ST8(linkStatus + LINK_LLSF_READY, readyBits);

        result.size = (LD16(slot + UNI_SLOT_PAYLOAD_SIZE) + LD8(param + LLSF_PARAM_FRAME_SIZE)) & 0xFFFF;
        result.linkStatus = linkStatus;
    }

    R8 = LD32(saved);
    R4 = LD32(saved + 4);
    R5 = LD32(saved + 8);
    R6 = LD32(saved + 12);
    R7 = LD32(saved + 16);
    LR = LD32(saved + 20); /* the call overwrote lr: return to our caller */
    SP += 32;
    return result;
}

/* rfu_STC_UNI_constructLLSF(r0 = slot index, r1 = destination cursor pointer) -> r0 = frame size */
Next rfu_STC_UNI_constructLLSF(void) {
    UniLlsfResult r = construct_uni_llsf(R0, R1, R2);
    R0 = r.size;
    R2 = r.linkStatus;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_recvData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_recvData(u32 callback) {
    stwi_set_callback(callback);
}

StwiDataRxResult stwi_send_data_rx_req(u32 hookArgA, u32 hookArgB, u32 hookArgC, u32 hookArgD, u32 hookArgE,
                                       u32 hookArgF);

/* rfu_REQ_recvData: 0814B694-0814B6D4 THUMB, bn6f libs.s:16589.
 * If the RFU receive request block is armed (first byte not 0xFF), OR its three flag bytes
 * into the context byte at +3, clear the context byte at +4, install rfu_CB_recvData as the
 * STWI callback and send the data-receive request.
 *
 * The flags come from the last flag-setting instruction: the compare on the early-exit path,
 * or STWI_send_DataRxREQ on the request path. The adapter sets them with SET_FLAGS_ADD,
 * using operands chosen by operands_for_flags_rfu_REQ_recvData so the resulting N, Z, C and V match. */

enum { REQUEST_NOT_ARMED = 0xFF };

/* addends used to reproduce a given set of flags */
#define SIGN_BIT_ADDEND           0x80000000u
#define ALL_ONES_ADDEND           0xFFFFFFFFu
#define TOP_TWO_BITS_ADDEND       0xC0000000u
#define SECOND_BIT_ADDEND         0x40000000u
#define WRAP_PAST_ALL_ONES_ADDEND 2u

/* layout of the receive context as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 unk_03; /* combined flag byte of the request */
    u8 unk_04; /* cleared before the request is sent */
} RfuRecvDataContext;

/* Operands a, b such that ADDS a, b (SET_FLAGS_ADD(a, b)) sets the given N, Z, C and V.
 * Covers every combination an ARM flag-setting instruction can produce. */
static AddOperands_rfu_REQ_recvData operands_for_flags_rfu_REQ_recvData(bool n, bool z, bool c, bool v) {
    AddOperands_rfu_REQ_recvData ops;
    if (z) { /* sum is zero */
        if (c && v) {
            ops.a = SIGN_BIT_ADDEND;
            ops.b = SIGN_BIT_ADDEND;
        } else if (c) {
            ops.a = 1u;
            ops.b = ALL_ONES_ADDEND;
        } else {
            ops.a = 0u;
            ops.b = 0u;
        }
    } else if (n) { /* negative sum */
        if (c) {
            ops.a = TOP_TWO_BITS_ADDEND;
            ops.b = TOP_TWO_BITS_ADDEND;
        } else if (v) {
            ops.a = SECOND_BIT_ADDEND;
            ops.b = SECOND_BIT_ADDEND;
        } else {
            ops.a = 1u;
            ops.b = SIGN_BIT_ADDEND;
        }
    } else { /* positive, non-zero sum */
        if (c && v) {
            ops.a = SIGN_BIT_ADDEND;
            ops.b = SIGN_BIT_ADDEND + 1u;
        } else if (c) {
            ops.a = ALL_ONES_ADDEND;
            ops.b = WRAP_PAST_ALL_ONES_ADDEND;
        } else {
            ops.a = 1u;
            ops.b = 1u;
        }
    }
    return ops;
}

/* Send the armed receive request. The three result words and the second hook argument
 * come back as passed in when no request is armed. */
RequestRecvDataResult request_recv_data_full(u32 errorOrReturnAddress, u32 sioControlOrCallback, u32 callbackOrOldIme,
                                             u32 hookArgB, u32 hookArgC, u32 hookArgD, u32 hookArgE, u32 hookArgF) {
    RequestRecvDataResult result;
    result.errorOrReturnAddress = errorOrReturnAddress;
    result.sioControlOrCallback = sioControlOrCallback;
    result.callbackOrOldIme = callbackOrOldIme;
    result.hookArgB = hookArgB;

    Rec_request_recv_data_request *request = (Rec_request_recv_data_request *)dword_2010CC0;
    if (request->unk_00 == REQUEST_NOT_ARMED) {
        /* No receive request armed: the equal compare leaves Z and C set, N and V clear. */
        result.flags = operands_for_flags_rfu_REQ_recvData(false, true, true, false);
        return result;
    }

    /* Publish the combined flag byte, then clear the context byte at +4. */
    RfuRecvDataContext *context = (RfuRecvDataContext *)dword_2010CC4;
    context->unk_03 = request->unk_04 | request->unk_05 | request->unk_06;
    ((RfuRecvDataContext *)dword_2010CC4)->unk_04 = 0;

    call_STWI_set_Callback_M_rfu_REQ_recvData(A_rfu_CB_recvData + 1);
    StwiDataRxResult sent = stwi_send_data_rx_req((uintptr_t)context, hookArgB, hookArgC, hookArgD, hookArgE, hookArgF);

    result.errorOrReturnAddress = sent.errorOrReturnAddress;
    result.sioControlOrCallback = sent.sioControlOrCallback;
    result.callbackOrOldIme = sent.callbackOrOldIme;
    result.flags = operands_for_flags_rfu_REQ_recvData((s32)sent.flagValue < 0, sent.flagValue == 0, sent.carry, false);
    return result;
}

AddOperands_rfu_REQ_recvData request_recv_data(void) {
    return request_recv_data_full(0, 0, 0, 0, 0, 0, 0, 0).flags;
}

/* Thin adapter: r7 r8 r9 r11 r12 are the request arguments. */
Next rfu_REQ_recvData(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    RequestRecvDataResult result = request_recv_data_full(R1, R2, R3, R7, R8, R9, R11, R12);
    R1 = result.errorOrReturnAddress, R2 = result.sioControlOrCallback, R3 = result.callbackOrOldIme;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = result.hookArgB;
    SET_FLAGS_ADD(result.flags.a, result.flags.b);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_recvData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_STC_PARENT_analyzeRecvPacket has no typed C interface yet */
static inline void call_rfu_STC_PARENT_analyzeRecvPacket(void) {
    GUEST_CALL(rfu_STC_PARENT_analyzeRecvPacket);
}

/* register form: generated wrapper: rfu_STC_CHILD_analyzeRecvPacket has no typed C interface yet */
static inline void call_rfu_STC_CHILD_analyzeRecvPacket(u32 r11) {
    R11 = r11;
    GUEST_CALL(rfu_STC_CHILD_analyzeRecvPacket);
}

typedef struct {
    u32 r4, r5, r6;
} call_rfu_STC_releaseFrame_result;
/* register form: generated wrapper: rfu_STC_releaseFrame has no typed C interface yet */
static inline call_rfu_STC_releaseFrame_result call_rfu_STC_releaseFrame(u32 r0, u32 r1,
                                                                         Rec_complete_receiving_slots_recv *r2) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    GUEST_CALL(rfu_STC_releaseFrame);
    return (call_rfu_STC_releaseFrame_result){R4, R5, R6};
}

/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline void call_rfu_STC_REQ_callback_rfu_CB_recvData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
}

/* Offsets and values of the wireless adapter (RFU) structures used here. */
enum {
    RFU_CHILD_MAX = 4,
    RFU_MODE_PARENT = 1,

    /* gRfuStatic (dword_2010CC4) */
    RFU_STATIC_NI_END_RECV_FLAGS = 0x01, /* one bit per slot */
    RFU_STATIC_RECV_ERROR_FLAGS = 0x04,

    /* gRfuLinkStatus (dword_2010CC0) */
    RFU_LINK_PARENT_CHILD = 0x00,
    RFU_LINK_RECV_SLOT_NI_FLAGS = 0x05,

    /* per-slot NI status: the receive NIComm and its fields */
    RFU_SLOT_RECV = 0x34,

    NI_STATE_RECEIVING = 0x8043,
    NI_STATE_RECV_SUCCESS = 0x46,
    NI_DATA_TYPE_NAME = 1,

    RFU_ERR_DATA_RECV = 0x700,

    /* stack used by the original: saved r4-r7, lr, r8, r9 and one local word */
    RECV_DATA_STACK_FRAME = 0x20
};

/* Values the original's epilogue leaves in r0 and r3. */
typedef struct {
    u32 return_address; /* popped into r0 for the final bx */
    u32 saved_r8;       /* popped into r3 to restore r8 */
} RecvDataExit;

/* Finish every slot that is still receiving but got no end-of-transfer packet this time. */
static void complete_receiving_slots(void) {
    for (u32 slot = 0; slot < RFU_CHILD_MAX; slot++) {
        u32 slot_status = (u32)(uintptr_t)rfuConnectionSlots[slot];
        Rec_complete_receiving_slots_recv *recv = G(Rec_complete_receiving_slots_recv, slot_status + RFU_SLOT_RECV);

        if (recv->unk_00 != NI_STATE_RECEIVING) {
            continue;
        }
        if ((LD8((u32)(uintptr_t)dword_2010CC4 + RFU_STATIC_NI_END_RECV_FLAGS) >> slot) & 1) {
            continue;
        }

        u32 data_type = recv->unk_2D;
        if (data_type == NI_DATA_TYPE_NAME) {
            Rec_complete_receiving_slots_link *link = (Rec_complete_receiving_slots_link *)dword_2010CC0;
            link->unk_07 = (data_type << slot) | link->unk_07;
        }

        call_rfu_STC_releaseFrame(slot, 1, recv);

        Rec_complete_receiving_slots_link *link = (Rec_complete_receiving_slots_link *)dword_2010CC0;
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
static RecvDataExit rfu_cb_recv_data(u32 command, u32 result, u32 analyzer_r11, u32 return_address, u32 saved_r8) {
    u32 request = (u8)command;
    u32 status = (u16)result;

    SP -= RECV_DATA_STACK_FRAME;

    if (status == 0 && LD8(LD32(LD32(A_dword_2010CC8) + 0xDC) + 1) != 0) {
        ST8(LD32(A_dword_2010CC4) + RFU_STATIC_NI_END_RECV_FLAGS, status);

        if (LD8(LD32(A_dword_2010CC0) + RFU_LINK_PARENT_CHILD) == RFU_MODE_PARENT) {
            call_rfu_STC_PARENT_analyzeRecvPacket();
        } else {
            call_rfu_STC_CHILD_analyzeRecvPacket(analyzer_r11);
        }

        complete_receiving_slots();

        u32 error_flags = LD8(LD32(A_dword_2010CC4) + RFU_STATIC_RECV_ERROR_FLAGS);
        if (error_flags != 0) {
            status = error_flags | RFU_ERR_DATA_RECV;
        }
    }

    /* r1, r2, r10-r12 and the flags are left as this call returns them */
    call_rfu_STC_REQ_callback_rfu_CB_recvData(request, status);

    SP += RECV_DATA_STACK_FRAME;

    RecvDataExit out = {return_address, saved_r8};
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
typedef struct {
    u32 r0, r2, r4, r5, r6, r7, r9, r10, r11, r12;
} call_rfu_STC_analyzeLLSF_result_rfu_STC_PARENT_analyzeRecvPacket;
/* register form: generated wrapper: rfu_STC_analyzeLLSF has no typed C interface yet */
static inline call_rfu_STC_analyzeLLSF_result_rfu_STC_PARENT_analyzeRecvPacket
call_rfu_STC_analyzeLLSF_rfu_STC_PARENT_analyzeRecvPacket(u32 r0, u32 r1, u32 r2, u32 r11) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R11 = r11;
    GUEST_CALL(rfu_STC_analyzeLLSF);
    return (call_rfu_STC_analyzeLLSF_result_rfu_STC_PARENT_analyzeRecvPacket){R0, R2, R4,  R5,  R6,
                                                                              R7, R9, R10, R11, R12};
}

#define RFU_SLOT_COUNT_rfu_STC_PARENT_analyzeRecvPacket 4
/* stack used by the original: push {r4-r7,lr} plus 4 bytes of byte counts */
#define RECV_PACKET_FRAME_SIZE_rfu_STC_PARENT_analyzeRecvPacket 24

/* Read the parent's packet from the connected children.
 * The header word holds one 5-bit byte count per child slot. A slot with a count of 0 gets
 * its bit set in the flag byte at +1 of the (u32)(uintptr_t)dword_2010CC4 struct. The other slots have their
 * LLSF frames, packed one after another, analyzed until the count is used up.
 * Returns what the original leaves in r2: the last callee's r2, or, if no slot sent data,
 * the flag byte as it was before the last slot's bit was set. */
/* register form: rfu_STC_analyzeLLSF returns a stack address in r2 that reaches our caller,
 * so it must run with SP as deep as in the original. */
u32 analyze_parent_recv_packet(u32 r11) {
    u8 bytes_left[RFU_SLOT_COUNT_rfu_STC_PARENT_analyzeRecvPacket];
    u32 header = LD32(LD32(LD32(A_dword_2010CC8) + 0xDC) + 4) >> 8;
    u32 r2 = 0;

    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_STC_PARENT_analyzeRecvPacket; slot++) {
        bytes_left[slot] = header & 0x1F;
        header >>= 5;
        if (bytes_left[slot] == 0) {
            Rec_analyze_parent_recv_packet_status *status =
                G(Rec_analyze_parent_recv_packet_status, LD32(A_dword_2010CC4));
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
            if (bytes_left[slot] & 0x80) {
                break;
            }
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
typedef struct {
    u32 r0, r4, r5, r6, r7, r9, r10, r11, r12;
} call_rfu_STC_analyzeLLSF_result;
/* register form: generated wrapper: rfu_STC_analyzeLLSF has no typed C interface yet */
static inline call_rfu_STC_analyzeLLSF_result call_rfu_STC_analyzeLLSF(u32 r0, u32 r1, u32 r2, u32 r11) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R11 = r11;
    GUEST_CALL(rfu_STC_analyzeLLSF);
    return (call_rfu_STC_analyzeLLSF_result){R0, R4, R5, R6, R7, R9, R10, R11, R12};
}

#define oRfuFixed_STWIRxPacket   0xDC /* pointer to the received packet */
#define oRfuRxPacket_Header      4    /* child receive header; low 7 bits = payload size */
#define oRfuRxPacket_Data        8    /* first LLSF sub-frame */
#define RFU_CHILD_RECV_SIZE_MASK 0x7F
#define RFU_SIZE_UNDERFLOW       0x8000 /* the 16-bit remaining size went negative */
#define RECV_PACKET_FRAME_SIZE   16     /* the original's push {r4-r6,lr} */

/* Walk the LLSF sub-frames of the packet a child received from the parent,
 * handing each one to rfu_STC_analyzeLLSF until the payload is used up. */
/* register form: rfu_STC_analyzeLLSF can leave a stack address in r2, which is an output of
 * this function, so it must be called at the original's stack depth. */
void analyze_child_recv_packet(u32 r11) {
    Rec_analyze_child_recv_packet_packet *packet =
        G(Rec_analyze_child_recv_packet_packet, LD32(LD32(A_dword_2010CC8) + oRfuFixed_STWIRxPacket));
    u32 remaining = LD16((u32)(uintptr_t)packet + oRfuRxPacket_Header) & RFU_CHILD_RECV_SIZE_MASK;
    u32 frame = (u32)(uintptr_t)packet + oRfuRxPacket_Data;

    /* Nothing received: write 0xF to byte 1 of the block at dword_2010CC4. */
    if (remaining == 0) {
        ST8(LD32(A_dword_2010CC4) + 1, 0xF);
    }

    SP -= RECV_PACKET_FRAME_SIZE;
    while (remaining != 0 && !(remaining & RFU_SIZE_UNDERFLOW)) {
        call_rfu_STC_analyzeLLSF_result result = call_rfu_STC_analyzeLLSF(0, frame, remaining, r11);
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

/* ── rfu_STC_analyzeLLSF ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_STC_UNI_receive_result;
/* register form: generated wrapper: rfu_STC_UNI_receive has no typed C interface yet */
static inline call_rfu_STC_UNI_receive_result call_rfu_STC_UNI_receive(u32 r0, u32 r1, u32 r2, u32 r8, u32 r9, u32 r11,
                                                                       u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_STC_UNI_receive);
    return (call_rfu_STC_UNI_receive_result){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_STC_NI_receive_Receiver_result;
/* register form: generated wrapper: rfu_STC_NI_receive_Receiver has no typed C interface yet */
static inline call_rfu_STC_NI_receive_Receiver_result call_rfu_STC_NI_receive_Receiver(u32 r0, u32 r1, u32 r2, u32 r11,
                                                                                       u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_STC_NI_receive_Receiver);
    return (call_rfu_STC_NI_receive_Receiver_result){R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r12;
} call_rfu_STC_NI_receive_Sender_result;
/* register form: generated wrapper: rfu_STC_NI_receive_Sender has no typed C interface yet */
static inline call_rfu_STC_NI_receive_Sender_result call_rfu_STC_NI_receive_Sender(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_STC_NI_receive_Sender);
    return (call_rfu_STC_NI_receive_Sender_result){R2, R4, R5, R6, R7, R8, R9, R10, R12};
}

#define LLSF_STATE_UNI   4 /* slot state of a UNI (single-frame) transfer */
#define LLSF_MODE_PARENT 1
#define LLSF_SLOT_COUNT  4

/* Stack frame of the original: 8 saved registers below the entry SP, then the 8-byte header. */
#define LLSF_FRAME_BYTES 40

typedef struct {
    u32 consumed; /* r0: bytes of the received data taken by this subframe */
    u32 r2;       /* r2 as the original leaves it */
    u32 r12;      /* r12: the slot, or whatever the last receive handler left */
} LlsfResult;

/* Test bit `bit` of a slot bitmap; out-of-range bits read as clear. */
static bool llsf_slot_bit(u32 flags, u32 bit) {
    return bit < 32 && ((flags >> bit) & 1) != 0;
}

/* One header field: the table gives its shift (at +index) and mask (at +index + 6). */
static u32 llsf_field(u32 frames, u32 param, u32 index) {
    return (frames >> LD8(param + index)) & LD8(param + index + 6);
}

/* Decode one link-layer subframe header from the wireless adapter data and
 * hand the subframe to the matching UNI / NI receive handler. */
static LlsfResult analyze_llsf(u32 slot, u32 src, u32 length, u32 r11, u32 r12) {
    /* register form: the decoded header lives in a guest stack buffer whose address is passed to the callees */
    LlsfResult result;
    u32 param, frameSize, frames, header, word0, oldWord1, status, mode, targets;
    u32 r8, r9; /* working values the receive handlers hand on to each other */
    u8 i;

    result.r12 = r12;

    /* The header layout depends on whether the sender is the parent or a child. */
    mode = LD8(LD32(A_dword_2010CC0));
    param = A_rfuLLSFParamTable_81C03AC + ((~mode & 1) << 4);
    frameSize = LD8(param);
    if (length < frameSize) {
        result.consumed = length;
        result.r2 = A_dword_2010CC0;
        return result;
    }

    SP -= LLSF_FRAME_BYTES;
    header = SP;

    /* Assemble the raw header bytes, little-endian. */
    frames = 0;
    for (i = 0; i < frameSize; i++) {
        frames |= (u32)LD8(src) << (i * 8);
        src++;
    }

    /* Unpack it: +0 recvFirst, +1 target slots, +2 slot state, +3 ack,
     * +4 phase, +5 n, +6 payload length. */
    word0 = llsf_field(frames, param, 1) | (llsf_field(frames, param, 2) << 8) | (llsf_field(frames, param, 3) << 16) |
            (llsf_field(frames, param, 4) << 24);
    ST32(header, word0);

    oldWord1 = LD32(header + 4);
    result.r2 = (oldWord1 & 0xFFFFFF00) | llsf_field(frames, param, 5);
    ST32(header + 4, (result.r2 & 0xFFFF00FF) | (llsf_field(frames, param, 6) << 8));
    ST16(header + 6, frames & LD16(param + 0xE));

    result.consumed = (u16)(LD16(header + 6) + LD8(param));

    r8 = word0;
    r9 = header;

    if (LD8(header) == 0) {
        status = LD32(A_dword_2010CC0);
        mode = LD8(status);
        if (mode == LLSF_MODE_PARENT) {
            /* Parent: the data comes from the child in `slot`. */
            result.r2 = mode;
            if (llsf_slot_bit(LD8(status + 2), slot)) {
                if (((word0 >> 16) & 0xFF) == LLSF_STATE_UNI) {
                    call_rfu_STC_UNI_receive_result uni =
                        call_rfu_STC_UNI_receive(slot, header, src, r8, r9, r11, result.r12);
                    result.r2 = uni.r2;
                    result.r12 = uni.r12;
                } else if (LD8(header + 3) == 0) {
                    call_rfu_STC_NI_receive_Receiver_result recv =
                        call_rfu_STC_NI_receive_Receiver(slot, header, src, r11, result.r12);
                    result.r2 = recv.r2;
                    result.r12 = recv.r12;
                } else {
                    /* An ack: give it to the first NI send that involves this child. */
                    for (i = 0; i < LLSF_SLOT_COUNT; i++) {
                        u32 slotStatus = LD32(A_rfuConnectionSlots + i * 4);
                        if (llsf_slot_bit(LD8(slotStatus + 0x1A), slot) &&
                            llsf_slot_bit(LD8(LD32(A_dword_2010CC0) + 4), slot)) {
                            call_rfu_STC_NI_receive_Sender_result send =
                                call_rfu_STC_NI_receive_Sender(i, slot, header);
                            result.r2 = send.r2;
                            result.r12 = send.r12;
                            break;
                        }
                    }
                }
            }
        } else {
            /* Child: handle every one of our slots that the parent addressed. */
            targets = LD8(status + 2) & LD8(header + 1);
            result.r2 = header;
            if (targets != 0) {
                for (i = 0; i < LLSF_SLOT_COUNT; i++) {
                    if (!llsf_slot_bit(targets, i)) {
                        continue;
                    }
                    if (LD8(header + 2) == LLSF_STATE_UNI) {
                        call_rfu_STC_UNI_receive_result uni =
                            call_rfu_STC_UNI_receive(i, header, src, r8, r9, r11, result.r12);
                        result.r2 = uni.r2;
                        result.r12 = uni.r12;
                        r8 = uni.r8;
                        r9 = uni.r9;
                        r11 = uni.r11;
                    } else if (LD8(header + 3) == 0) {
                        call_rfu_STC_NI_receive_Receiver_result recv =
                            call_rfu_STC_NI_receive_Receiver(i, header, src, r11, result.r12);
                        result.r2 = recv.r2;
                        result.r12 = recv.r12;
                        r8 = recv.r8;
                        r9 = recv.r9;
                        r11 = recv.r11;
                    } else if (llsf_slot_bit(LD8(LD32(A_dword_2010CC0) + 4), i)) {
                        call_rfu_STC_NI_receive_Sender_result send = call_rfu_STC_NI_receive_Sender(i, i, header);
                        result.r2 = send.r2;
                        result.r12 = send.r12;
                        r8 = send.r8;
                        r9 = send.r9;
                    }
                }
            }
        }
    }

    SP += LLSF_FRAME_BYTES;
    return result;
}

/* rfu_STC_analyzeLLSF(r0 = slot, r1 = data, r2 = bytes left) -> r0 = bytes consumed */
Next rfu_STC_analyzeLLSF(void) {
    u32 saved_r8 = R8, saved_r9 = R9, saved_r10 = R10;
    LlsfResult r = analyze_llsf((u8)R0, R1, (u16)R2, R11, (u8)R0);
    R0 = r.consumed;
    R2 = r.r2;
    R12 = r.r12;
    R8 = saved_r8, R9 = saved_r9, R10 = saved_r10;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_NI_receive_Sender ── */
enum {
    NI_SLOT_SEND_SUCCESS = 0x8020,
    NI_SLOT_SEND_START = 0x8021,
    NI_SLOT_SENDING = 0x8022,
    NI_SLOT_SEND_LAST = 0x8023
};

enum { NI_ACK_START = 1, NI_ACK_SENDING = 2, NI_ACK_END = 3 };

enum {
    NI_PHASE_COUNT = 4,   /* the data is sent in four interleaved phases */
    NI_SEQUENCE_MASK = 3, /* sequence numbers are 2 bits wide */
    NI_WORD_BITS = 32,
    NI_RECV_RENEWAL_SENDER_BIT = 0x10 /* renewal flag of child 0 on the sender side */
};

/* NI send slot, layout as this function uses it */
typedef struct {
    u16 state;
    u16 failCounter;
    u32 nowPtr[NI_PHASE_COUNT]; /* next data to send, per phase */
    s32 remainSize;
    u8 pad_18[2];
    u8 bmSlot;                   /* children this transfer goes to */
    u8 ackFlags[NI_PHASE_COUNT]; /* children that acknowledged, per phase */
    u8 pad_1F[1];
    u8 phase;
    u8 n[NI_PHASE_COUNT]; /* sequence number, per phase */
    u8 pad_25[3];
    u32 src; /* start of the data */
    u8 pad_2C[2];
    u16 payloadSize;
    u32 dataSize;
} NiSendSlot;

/* Received LLSF header, layout as this function uses it */

/* Link library status block, layout as this function uses it */
typedef struct {
    u8 pad_00[2];
    u8 recvRenewalFlag;
} RfuStatus;

/* Register-style shift: amounts of a word or more give 0. */
static u32 ni_shift_left(u32 value, u32 amount) {
    return amount < NI_WORD_BITS ? value << amount : 0;
}

/* Every child has acknowledged this phase: advance the data pointer and the state. */
static void ni_sender_advance(NiSendSlot *slot, u32 phase) {
    u32 state = slot->state;
    u32 i;

    if (state == NI_SLOT_SEND_START || state == NI_SLOT_SENDING) {
        if (state == NI_SLOT_SEND_START) {
            slot->nowPtr[phase] += slot->payloadSize;
        } else {
            slot->nowPtr[phase] += slot->payloadSize << 2;
        }

        slot->remainSize -= slot->payloadSize;
        if (slot->remainSize > 0) {
            return;
        }

        slot->phase = 0;
        if (slot->state == NI_SLOT_SEND_START) {
            /* The size header is through: set up the four phases for the data itself. */
            for (i = 0; i < NI_PHASE_COUNT; i++) {
                slot->n[i] = 1;
                slot->nowPtr[i] = slot->src + slot->payloadSize * i;
            }
            slot->remainSize = slot->dataSize;
            slot->state = NI_SLOT_SENDING;
        } else {
            /* All data is through: send the end marker. */
            slot->n[0] = 0;
            slot->remainSize = 0;
            slot->state = NI_SLOT_SEND_LAST;
        }
    } else if (state == NI_SLOT_SEND_LAST) {
        slot->state = NI_SLOT_SEND_SUCCESS;
    }
}

/* Handle a child's ACK for the NI data being sent from the given slot. */
NiSenderResult ni_receive_sender(u8 slotIndex, u8 bmSlot, const LlsfHeader *header) {
    NiSendSlot *slot = (NiSendSlot *)rfuConnectionSlots[slotIndex];
    u32 oldState = slot->state;
    u32 oldSequence = slot->n[header->phase];
    u32 ackState = header->state;
    u32 phase, wanted;
    NiSenderResult result;

    result.slot = (uintptr_t)slot;

    /* Record this child's ACK if it matches the current state and sequence number. */
    if ((ackState == NI_ACK_SENDING && oldState == NI_SLOT_SENDING) ||
        (ackState == NI_ACK_START && oldState == NI_SLOT_SEND_START) ||
        (ackState == NI_ACK_END && oldState == NI_SLOT_SEND_LAST)) {
        phase = header->phase;
        if (slot->n[phase] == header->n) {
            slot->ackFlags[phase] |= ni_shift_left(1, bmSlot);
        }
    }

    phase = header->phase;
    wanted = slot->bmSlot;
    if ((slot->ackFlags[phase] & wanted) == wanted) {
        slot->n[phase] = (slot->n[phase] + 1) & NI_SEQUENCE_MASK;
        slot->ackFlags[header->phase] = 0;
        ni_sender_advance(slot, header->phase);
    }

    /* If nothing moved and this child has not acknowledged, leave the counters alone. */
    if (slot->state == oldState) {
        phase = header->phase;
        if (slot->n[phase] == oldSequence && !(bmSlot < NI_WORD_BITS && ((slot->ackFlags[phase] >> bmSlot) & 1))) {
            result.r2Left = bmSlot;
            return result;
        }
    }

    /* Progress was made: flag the slot and reset its fail counter, with interrupts off. */
    {
        u16 savedIme = REG_IME;
        RfuStatus *status;

        REG_IME = 0;
        status = ((RfuStatus *)dword_2010CC4);
        status->recvRenewalFlag |= ni_shift_left(NI_RECV_RENEWAL_SENDER_BIT, bmSlot);
        ((NiSendSlot *)rfuConnectionSlots[bmSlot])->failCounter = 0;
        REG_IME = savedIme;
        result.r2Left = savedIme;
    }
    return result;
}

/* rfu_STC_NI_receive_Sender(r0 = slot index, r1 = child slot number, r2 = LLSF header) */
Next rfu_STC_NI_receive_Sender(void) {
    NiSenderResult result = ni_receive_sender(R0, R1, G(LlsfHeader, R2));
    R2 = result.r2Left;
    R12 = result.slot;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_NI_receive_Receiver ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_init_recv_slot_entity(u32 slot_raw, RecvDataEntity *entity);
/* generated wrapper: rfu_STC_NI_initSlot_asRecvDataEntity calls its typed function rfu_init_recv_slot_entity directly (C values, no guest registers) */
static inline u32 call_rfu_STC_NI_initSlot_asRecvDataEntity(u32 slot_raw, RecvDataEntity *entity) {
    return rfu_init_recv_slot_entity(slot_raw, entity);
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r12;
} call_rfu_STC_NI_initSlot_asRecvControllData_result;
/* register form: generated wrapper: rfu_STC_NI_initSlot_asRecvControllData has no typed C interface yet */
static inline call_rfu_STC_NI_initSlot_asRecvControllData_result call_rfu_STC_NI_initSlot_asRecvControllData(u32 r0,
                                                                                                             u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_NI_initSlot_asRecvControllData);
    return (call_rfu_STC_NI_initSlot_asRecvControllData_result){R2, R4, R5, R6, R7, R12};
}

typedef struct {
    u32 r2, r10;
} call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_NI_receive_Receiver;
/* register form: generated wrapper: rfu_dispatchCallFromCallback_814DA6C has no typed C interface yet */
static inline call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_NI_receive_Receiver
call_rfu_dispatchCallFromCallback_814DA6C_rfu_STC_NI_receive_Receiver(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5,
                                                                      u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                                      u32 r12) {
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
    return (call_rfu_dispatchCallFromCallback_814DA6C_result_rfu_STC_NI_receive_Receiver){R2, R10};
}

enum {
    NI_STATE_START = 1,
    NI_STATE_SENDING = 2,
    NI_STATE_LAST = 3,

    NI_RECV_READY = 0x8041,
    NI_RECV_ACTIVE = 0x8042,
    NI_RECV_ENDING = 0x8043,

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
static u32 copy_ni_payload(u32 src, u32 destPtr, u32 size, u32 callback, u32 seqs, u32 recv, u32 packet, u32 startFlag,
                           u32 slot, u32 oldState, u32 oldSeq) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9, saved10 = R10;
    u32 r2After;

    SP -= 36;
    ST32(SP, src);
    R10 = oldSeq;
    r2After = call_rfu_dispatchCallFromCallback_814DA6C_rfu_STC_NI_receive_Receiver(
                  SP, destPtr, size, callback, seqs, recv, packet, startFlag, slot, oldState, R11, R12)
                  .r2;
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 ni_receive_packet(u32 slot, Rec_ni_receive_packet_packet *packet, u32 src, u32 entry_r11, u32 entry_r12) {
    /* the guest calls below take these registers from here */
    R11 = entry_r11;
    R12 = entry_r12;
    u32 r2 = src;
    u32 conn = (u32)(uintptr_t)rfuConnectionSlots[slot];
    u32 recv = conn + CONN_RECV;
    u8 *seqs = G(u8, recv + RECV_SEQ);
    u32 oldState = LD16(recv + RECV_STATE);
    u32 oldSeq = seqs[(u32)packet->unk_04];
    u32 packetState = packet->unk_02;
    u32 startFlag = 0;
    bool takeData = false;

    if (packetState == NI_STATE_LAST) {
        u32 status = (u32)(uintptr_t)dword_2010CC4;
        r2 = status;
        ST8(status + 1, (1u << slot) | LD8(status + 1));
        if (LD16(recv + RECV_STATE) == NI_RECV_ACTIVE) {
            ST8(recv + RECV_PHASE, 0);
            *seqs = 0;
            ST16(recv + RECV_STATE, NI_RECV_ENDING);
        }
    } else if (packetState == NI_STATE_SENDING) {
        if (oldState == NI_RECV_READY && LD32(recv + RECV_REMAIN_SIZE) == 0) {
            r2 = call_rfu_STC_NI_initSlot_asRecvDataEntity(slot, G(RecvDataEntity, recv));
        }
        takeData = LD16(recv + RECV_STATE) == NI_RECV_ACTIVE;
    } else if (packetState == NI_STATE_START) {
        if (oldState == NI_RECV_READY) {
            startFlag = NI_RECV_READY;
            takeData = true;
        } else {
            r2 = call_rfu_STC_NI_initSlot_asRecvControllData(slot, recv).r2;
            if (LD16(recv + RECV_STATE) != NI_RECV_READY) {
                return r2;
            }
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
            Rec_ni_receive_packet_library *library = (Rec_ni_receive_packet_library *)dword_2010CC8;
            r2 = copy_ni_payload(src, recv + phase * 4 + RECV_DEST_PTRS, packet->unk_06, library->unk_04,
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
            if (newSeq == oldSeq && newSeq != packet->unk_05) {
                acknowledge = false;
            }
        }

        if (acknowledge) {
            /* flag the slot for an acknowledgement, with interrupts off */
            u32 ime = REG_IME;
            Rec_ni_receive_packet_status *status;
            u32 flags;
            r2 = ime;
            REG_IME = 0;
            status = (Rec_ni_receive_packet_status *)dword_2010CC4;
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
    R2 = ni_receive_packet((u8)R0, G(Rec_ni_receive_packet_packet, R1), R2, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_NI_initSlot_asRecvControllData ── */
/* Layouts as this function uses them. */

/* RFU control block, addressed by dword_2010CC0. */
typedef struct {
    u8 Mode;
    u8 pad_01[4];
    u8 ActiveSlots; /* one bit per slot that is receiving */
    u8 pad_06[9];
    u8 SharedFreeUnits; /* used in shared mode */
    u8 SlotFreeUnits[]; /* one counter per slot, used otherwise */
} RfuControlBlock_rfu_STC_NI_initSlot_asRecvControllData;

/* RFU flags block, addressed by dword_2010CC4. */
typedef struct {
    u8 pad_00[4];
    u8 PendingSlots; /* one bit per slot waiting for free units */
} RfuFlagsBlock;

/* The receive data area inside a slot entry, over a gap of the entry record. */
typedef struct {
    u8 pad_00[0x2D];
    u8 RecvData;
} RfuRecvDataView;

enum {
    CONTROL_MODE_SHARED_UNITS = 1,
    SHARED_MODE_UNIT_COST = 3,
    SLOT_MODE_UNIT_COST = 2,
    SLOT_MASK_BITS_rfu_STC_NI_initSlot_asRecvControllData = 8,
    SLOT_STATE_WAITING = 0x49,
    SLOT_STATE_RECEIVING = 0x8041,
    SLOT_ERROR_NO_FREE_UNITS = 0x702,
    RECV_DATA_SIZE = 7
};

/* Set up a receive-control slot for incoming data, if its entry is idle.
 * Claims free units from the control block; when too few are left, marks the entry
 * as waiting and sets the slot's bit in the flags block.
 * Returns the address of the flags block on the waiting path, else that of the entry. */
static u32 init_recv_control_slot(u8 slot, Rec_init_recv_control_slot_entry *entry) {
    RfuControlBlock_rfu_STC_NI_initSlot_asRecvControllData *control =
        (RfuControlBlock_rfu_STC_NI_initSlot_asRecvControllData *)dword_2010CC0;
    u32 cost;
    u8 *free_units;
    u8 slot_bit;

    if (control->Mode == CONTROL_MODE_SHARED_UNITS) {
        cost = SHARED_MODE_UNIT_COST;
        free_units = &control->SharedFreeUnits;
    } else {
        cost = SLOT_MODE_UNIT_COST;
        free_units = &control->SlotFreeUnits[slot];
    }

    /* The mask is one byte wide: a slot of 8 or more leaves no bit in it. */
    slot_bit = (slot < SLOT_MASK_BITS_rfu_STC_NI_initSlot_asRecvControllData) ? 1u << slot : 0;

    /* Entry already in use: nothing to do. */
    if (entry->unk_00 != 0) {
        return (uintptr_t)entry;
    }

    if (*free_units < cost) {
        RfuFlagsBlock *flags;

        entry->unk_00 = SLOT_STATE_WAITING;
        entry->unk_18 = SLOT_ERROR_NO_FREE_UNITS;
        flags = (RfuFlagsBlock *)dword_2010CC4;
        flags->PendingSlots |= slot_bit;
        return (uintptr_t)flags;
    }

    /* Enough units: claim them and set up the entry. */
    entry->unk_18 = 0;
    *free_units -= cost;
    entry->unk_04 = (uintptr_t)&((RfuRecvDataView *)entry)->RecvData;
    entry->unk_14 = RECV_DATA_SIZE;
    entry->unk_1F = 1; /* in use */
    entry->unk_2E = 0;
    entry->unk_1A = slot_bit;
    entry->unk_00 = SLOT_STATE_RECEIVING;

    /* Mark the slot active; the control block address is read again. */
    control = (RfuControlBlock_rfu_STC_NI_initSlot_asRecvControllData *)dword_2010CC0;
    control->ActiveSlots |= slot_bit;
    return (uintptr_t)entry;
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
u32 release_frame(u32 slot_arg, u32 suppress_arg, Rec_set_recv_buffer_conn *frame);
/* generated wrapper: rfu_STC_releaseFrame calls its typed function release_frame directly (C values, no guest registers) */
static inline u32 call_rfu_STC_releaseFrame_rfu_STC_NI_initSlot_asRecvDataEntity(u32 slot_arg, u32 suppress_arg,
                                                                                 Rec_set_recv_buffer_conn *frame) {
    return release_frame(slot_arg, suppress_arg, frame);
}

enum {
    RECV_MODE_TABLE = 1,  /* the buffer comes from the per-slot table */
    RECV_ENTRY_COUNT = 4, /* sub-buffers the receive buffer is split into */
    RECV_CONFIG_RELEASED = 0x0701,
    RECV_CMD_RELEASED = 0x0047,
    RECV_CMD_READY = 0x8042,
    SLOT_MASK_BITS = 8,           /* width of the slot masks */
    RECV_TABLE_OFFSET = 0x18,     /* start of the per-slot buffers in their block */
    RECV_TABLE_BUFFER_SIZE = 0x20 /* bytes of buffer for each slot */
};

/* Block holding the table-driven receive buffers, layout as this function uses it. */
typedef struct {
    u8 pad_00[RECV_TABLE_OFFSET];
    u8 SlotBuffer[][RECV_TABLE_BUFFER_SIZE];
} RecvBufferTable;

/* Bit for a slot in the 8-bit slot masks. Slots past the mask width get 0, because the
 * original shifts the bit out of the word. */
static u32 slot_bit_rfu_STC_NI_initSlot_asRecvDataEntity(u32 slot) {
    return (slot < SLOT_MASK_BITS) ? (1u << slot) : 0;
}

/* The request is over the slot's buffer limit: set the slot's bit in the released mask,
 * clear it in the active mask, mark the entity released, and let rfu_STC_releaseFrame
 * finish. Returns what the release call returns. */
static u32 release_overfull_slot(u32 slot, RecvDataEntity *entity) {
    u32 bit = slot_bit_rfu_STC_NI_initSlot_asRecvDataEntity(slot);

    Rec_release_overfull_slot_releasedMask *releasedMask = (Rec_release_overfull_slot_releasedMask *)dword_2010CC4;
    releasedMask->unk_04 |= bit;

    Rec_release_overfull_slot_activeMask *activeMask = (Rec_release_overfull_slot_activeMask *)dword_2010CC0;
    activeMask->unk_05 &= ~bit;

    entity->Config = RECV_CONFIG_RELEASED;
    entity->Command = RECV_CMD_RELEASED;
    return call_rfu_STC_releaseFrame_rfu_STC_NI_initSlot_asRecvDataEntity(slot, 1, (Rec_set_recv_buffer_conn *)entity);
}

/* Point the entity at its buffer, give each sub-buffer its address, and mark it ready.
 * Returns the offset of the last sub-buffer. */
static u32 setup_entry_buffers(RecvDataEntity *entity, u32 bufferBase) {
    u32 entryOffset = 0;
    u32 i;

    entity->EntryBuffer[0] = bufferBase;
    for (i = 0; i < RECV_ENTRY_COUNT; i++) {
        entity->FrameFlags[i] = 0;
        entryOffset = entity->EntrySize * i;
        entity->EntryBuffer[i] = entity->EntryBuffer[0] + entryOffset;
    }

    entity->RequestCopy = entity->RequestSize;
    entity->Command = RECV_CMD_READY;
    return entryOffset;
}

/* Init a receive entity for connection slot 'slot_raw'. Returns the last sub-buffer's
 * offset, or the release call's result if the request does not fit. */
u32 rfu_init_recv_slot_entity(u32 slot_raw, RecvDataEntity *entity) {
    u32 slot = slot_raw & 0xFF;
    RecvDataEntity *recv = entity;
    u32 bufferBase;

    if (recv->Mode == RECV_MODE_TABLE) {
        RecvBufferTable *table = (RecvBufferTable *)dword_2010CC0;
        bufferBase = (uintptr_t)table->SlotBuffer[slot];
    } else {
        Rec_rfu_init_recv_slot_entity_conn *conn = (Rec_rfu_init_recv_slot_entity_conn *)rfuConnectionSlots[slot];
        if (recv->RequestSize > conn->unk_6C) {
            return release_overfull_slot(slot, recv);
        }
        bufferBase = conn->unk_68;
    }

    return setup_entry_buffers(recv, bufferBase);
}

/* rfu_STC_NI_initSlot_asRecvDataEntity(r0 = slot, r1 = entity) -> r2 */
Next rfu_STC_NI_initSlot_asRecvDataEntity(void) {
    R2 = rfu_init_recv_slot_entity(R0, G(RecvDataEntity, R1));
    RETURN_TO_CALLER();
}

/* ── rfu_NI_checkCommFailCounter ── */
/* rfu_NI_checkCommFailCounter: 0814C058-0814C0F4 THUMB, bn6f libs.s:17655
 * For each of the 4 connection slots, bumps the slot's communication-failure
 * counters when the status bit is set and the link flag bit is clear, then
 * clears the link flags. Interrupts are masked while this runs and the saved
 * IME value is restored.
 * Returns the saved IME value. If both status masks are empty, returns the
 * value passed in unchanged. */

enum { RFU_SLOT_COUNT = 4 };

/* One connection slot's status; layout as this function uses it. */
typedef struct RfuSlotFailCounters {
    u8 pad_00[2];
    u16 FailCounterA;
    u8 pad_04[0x32];
    u16 FailCounterB;
} RfuSlotFailCounters;

u32 check_comm_fail_counters(u32 unchanged_result) {
    Rec_check_comm_fail_counters_status *status = (Rec_check_comm_fail_counters_status *)dword_2010CC0;
    u32 status_mask_a = status->unk_04;
    u32 status_mask_b = status->unk_05;

    if ((status_mask_a | status_mask_b) == 0) {
        return unchanged_result;
    }

    /* Mask interrupts while the counters are updated. */
    u32 saved_ime = REG_IME;
    REG_IME = 0;

    Rec_check_comm_fail_counters_link *link = (Rec_check_comm_fail_counters_link *)dword_2010CC4;
    u32 link_flags = link->unk_02;
    /* The low nibble of the link flags pairs with mask A, the high nibble with mask B. */
    u32 link_flags_high = link_flags >> 4;

    for (u32 i = 0; i < RFU_SLOT_COUNT; i++) {
        u32 bit = 1u << i;

        if ((status_mask_a & bit) != 0 && (link_flags & bit) == 0) {
            RfuSlotFailCounters *slot = (RfuSlotFailCounters *)rfuConnectionSlots[i];
            slot->FailCounterA++;
        }

        if ((status_mask_b & bit) != 0 && (link_flags_high & bit) == 0) {
            RfuSlotFailCounters *slot = (RfuSlotFailCounters *)rfuConnectionSlots[i];
            slot->FailCounterB++;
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
static void start_rfu_noise_test(u32 passthru_r7, u32 passthru_r8, u32 passthru_r9, u32 passthru_r11,
                                 u32 passthru_r12) {
    call_STWI_set_Callback_M_rfu_REQ_noise(A_rfu_STC_REQ_callback + 1); /* Thumb bit set */
    call_STWI_send_TestModeREQ(1, 0, passthru_r7, passthru_r8, passthru_r9, passthru_r11, passthru_r12);
}

/* rfu_REQ_noise: no register outputs; returns to the caller via lr. */
Next rfu_REQ_noise(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    start_rfu_noise_test(R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}
