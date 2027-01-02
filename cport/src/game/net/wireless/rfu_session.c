/*
 * net/wireless/rfu_session.c
 * Wireless sessions of the game: player slots, packets and the send and receive steps.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── rfu_initLinkSession ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r4, r5, r6, r7, r8, r12;
} call_rfu_initializeAPI_result;
/* register form: generated wrapper: rfu_initializeAPI has no typed C interface yet */
static inline call_rfu_initializeAPI_result call_rfu_initializeAPI(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_initializeAPI);
    return (call_rfu_initializeAPI_result){R0, R4, R5, R6, R7, R8, R12};
}

void init_timer_interrupt(u32 *timer_arg, u32 timer_word);
/* generated wrapper: rfu_setTimerInterrupt calls its typed function init_timer_interrupt directly (C values, no guest registers) */
static inline void call_rfu_setTimerInterrupt(u32 timer_word, u32 *timer_arg,
                                              u32 *interrupt_master_enable_register_address) {
    init_timer_interrupt(timer_arg, timer_word);
    *interrupt_master_enable_register_address = A_InterruptMasterEnableRegister;
}

void link_request_disconnect(void);
/* generated wrapper: link_RequestDisconnect_813D8C4 calls its typed function link_request_disconnect directly (C values, no guest registers) */
static inline void call_link_RequestDisconnect_813D8C4(void) {
    link_request_disconnect();
}

void reset_link_state_for_new_use(u32 state_ptr);
/* rfu_initLinkSession: 081465BC-081465FC THUMB, bn6f libs.s:5268. Brings up the RFU link session.
 * Returns r0 = 1 on success, 0 if the API initialization reported an error. */
/* interrupt_master_enable_register_address is set from the last init_timer_interrupt call; it stays as it is when there is none. */
u32 init_link_session(u32 *interrupt_master_enable_register_address) {
    u32 session_block = A_off_3000E8C;

    call_rfu_initializeAPI_result init = call_rfu_initializeAPI(A_unk_3000000, 0xE64, session_block, 1);

    /* Only the low 16 bits of the API result are checked. */
    if ((u16)init.r0 != 0) {
        return 0;
    }

    call_rfu_setTimerInterrupt(3, G(u32, session_block - 4), interrupt_master_enable_register_address);
    call_link_RequestDisconnect_813D8C4();
    reset_link_state_for_new_use(4);
    return 1;
}

/* Thin adapter: rfu_initLinkSession has no register arguments. */
Next rfu_initLinkSession(void) {
    R0 = init_link_session(&R3);
    RETURN_TO_CALLER();
}

/* ── rfu_initRecord81465FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_813D924 has no typed C interface yet */
static inline u32 call_sub_813D924(void) {
    GUEST_CALL(sub_813D924);
    return R0;
}

/* Fill in the 0x16-byte record at `record` with the default values for a new entry.
 * The original leaves r4 unchanged, so `saved_r4` is passed in and returned as is. */
u32 fill_record(Rec_fill_record_record *record, u32 saved_r4) {
    u32 timer = call_sub_813D924(); /* value stored at +0x06 */

    record->unk_00 = 4; /* state = 4 */
    record->unk_01 = byte_2010160;
    record->unk_04 = 0;
    record->unk_06 = timer;
    record->unk_08 = A_unk_2010150; /* pointer to the buffer */
    record->unk_0C = A_unk_200FE63; /* pointer to the name */
    record->unk_11 = byte_2010164;
    record->unk_12 = word_200FE50;
    record->unk_14 = 0x96 << 2; /* 0x258 */
    record->unk_10 = 0;
    record->unk_02 = 4 - (u32)byte_200FFE4;
    return saved_r4;
}

/* rfu_initRecord81465FC(r0 = record pointer) -> r4 (unchanged) */
Next rfu_initRecord81465FC(void) {
    R4 = fill_record(G(Rec_fill_record_record, R0), R4);
    RETURN_TO_CALLER();
}

/* ── rfu_collectActivePeerSlots_814665C ── */
enum {
    RFU_MASK_SLOT_COUNT = 8,          /* slots that have a bit in the one-byte active mask */
    RFU_SLOT_STATE_LAST_CONNECTED = 3 /* slot states up to this one mean connected */
};

/* The RFU link slot table, layout as this function uses it: the number of slots
 * is a byte that lies inside the first slot entry. */
typedef union {
    struct {
        u8 pad_00[8];
        u8 SlotCount;
    } header;
    Rec_collect_active_peer_slots_link slots[1];
} RfuLinkSlotTable;

/* Collect the indices of active, connected link slots into the peer list.
 * Returns the slot index at which the scan stopped (the slot count). */
u32 collect_active_peer_slots(void) {
    u8 slot;

    byte_2010288 = 0; /* number of collected peers */
    for (slot = 0; slot < ((RfuLinkSlotTable *)dword_2010CC0)->header.SlotCount; slot++) {
        /* Slots past the mask have no bit in it, so they are never active. */
        bool active = slot < RFU_MASK_SLOT_COUNT && ((byte_2010324 >> slot) & 1);
        if (!active) {
            continue;
        }
        if (((RfuLinkSlotTable *)dword_2010CC0)->slots[slot].unk_16 > RFU_SLOT_STATE_LAST_CONNECTED) {
            continue;
        }

        /* Append this slot index to the peer list and bump the count. */
        unk_2010330[byte_2010288] = slot;
        byte_2010288++;
    }

    return slot;
}

/* rfu_collectActivePeerSlots_814665C: inputs lr; outputs r2 r3.
 * r2 = slot count, r3 = A_dword_2010CC0. r4-r7 are saved and restored by the
 * original's push/pop, so this adapter leaves them untouched. No flags are outputs. */
Next rfu_collectActivePeerSlots_814665C(void) {
    R2 = collect_active_peer_slots();
    R3 = A_dword_2010CC0;
    RETURN_TO_CALLER();
}

/* ── get_lookupEntryField15Ptr ── */
/* Layout of the list that (u32)(uintptr_t)dword_2010CC0 points to, as this function uses it:
 * a header, then 0x20-byte records. */
enum {
    LIST_HEADER_SIZE = 0x14,   /* bytes before the first record */
    RECORD_SIZE_SHIFT = 5,     /* records are 0x20 bytes each */
    RECORD_FIELD_OFFSET = 0x15 /* the 8-byte field within a record */
};

/* Address of the 8-byte field of a list record.
 * The low byte of index selects a slot in the unk_2010330 table, which holds the
 * record number within the list whose base address is in dword_2010CC0. */
u8 *lookup_entry_field15_ptr(u32 index) {
    u32 slot = index & 0xFF;
    u32 record_number = unk_2010330[slot];
    u8 *list_base = (u8 *)dword_2010CC0;

    return list_base + (record_number << RECORD_SIZE_SHIFT) + LIST_HEADER_SIZE + RECORD_FIELD_OFFSET;
}

/* get_lookupEntryField15Ptr: 081466C4-081466E4 THUMB, bn6f libs.s:5463
 * inputs:  r0 lr
 * outputs: r0
 * clobbers: nz c v r1 r2
 * preserved: - */
Next get_lookupEntryField15Ptr(void) {
    R0 = (u32)(uintptr_t)lookup_entry_field15_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── ow_getEntryPtr2009750_81466E4 ── */
/* Size in bytes of one entry of the table at unk_2009750. */
enum { TABLE_2009750_ENTRY_SIZE = 8 };

/* Address of entry `index` in the table at unk_2009750.
 * Only the low byte of the index is used. */
u8 *table_entry_address_sub_81466E4(u32 index) {
    u32 byte_index = index & 0xFF;
    return unk_2009750 + byte_index * TABLE_2009750_ENTRY_SIZE;
}

/* ow_getEntryPtr2009750_81466E4(r0 = index) -> r0 = table entry address */
Next ow_getEntryPtr2009750_81466E4(void) {
    R0 = (u32)(uintptr_t)table_entry_address_sub_81466E4(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_getMappedEntryDataPtr_81466F4 ── */
/* Layout of the block that dword_2010CC0 points at, as this function uses it. */
enum {
    MAPPED_ENTRIES_OFFSET = 0x14, /* first entry, from the start of the block */
    MAPPED_ENTRY_SIZE_SHIFT = 5,  /* each entry is 32 bytes */
    MAPPED_ENTRY_DATA_OFFSET = 6  /* data within an entry */
};

/* Looks up the slot number for an index (low byte of the argument) in the byte
 * table at unk_2010330, and returns the address of that slot's entry data in the
 * block pointed to by dword_2010CC0. */
u8 *get_slot_field_address(u32 index_arg) {
    u32 index = (u8)index_arg;
    u32 slot = unk_2010330[index];
    u8 *block = (u8 *)dword_2010CC0;
    return block + ((slot << MAPPED_ENTRY_SIZE_SHIFT) + MAPPED_ENTRIES_OFFSET) + MAPPED_ENTRY_DATA_OFFSET;
}

/* rfu_getMappedEntryDataPtr_81466F4(r0 = index) -> r0 = entry data address */
Next rfu_getMappedEntryDataPtr_81466F4(void) {
    R0 = (u32)(uintptr_t)get_slot_field_address(R0);
    RETURN_TO_CALLER();
}

/* ── ow_getOverworldEntry ── */
/* Address of an overworld entry: the low byte of the index, scaled by 16, offset from unk_20098B0. */
u8 *ow_entry_address(u32 index) {
    u32 byte_offset = (index & 0xFF) << 4;
    return unk_20098B0 + byte_offset;
}

/* ow_getOverworldEntry(r0 = index) -> r0 */
Next ow_getOverworldEntry(void) {
    R0 = (u32)(uintptr_t)ow_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── getStruct0BHalfptr ── */
enum {
    /* Position of the halfword field the caller reads, within the struct. */
    HALFWORD_FIELD_OFFSET = 0x0B
};

/* Returns the address of the struct's halfword field, which the caller dereferences. */
static u32 struct0BHalfptr_address(u32 struct_base) {
    return struct_base + HALFWORD_FIELD_OFFSET;
}

/* getStruct0BHalfptr(r0 = struct base) -> r0 */
Next getStruct0BHalfptr(void) {
    R0 = struct0BHalfptr_address(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8146728 ── */
/* Reads a little-endian 16-bit value stored at base + 0x0B (an unaligned
 * halfword, since the two bytes are loaded separately). */
u32 read_u16_le_at_offset_0B(Rec_read_u16_le_at_offset_0B_base *base) {
    u32 low_byte = base->unk_0B;
    u32 high_byte = base->unk_0C;
    return low_byte | (high_byte << 8);
}

/* sub_8146728(r0 = base) -> r0 = 16-bit value at base + 0x0B */
Next sub_8146728(void) {
    R0 = read_u16_le_at_offset_0B(G(Rec_read_u16_le_at_offset_0B_base, R0));
    RETURN_TO_CALLER();
}

/* ── getByte0xA_8146738 ── */
/* Read the byte at offset 0x0A of the object at `object` (ldrb r0, [r0,#0xa]).
 * No named struct field is known for this offset, so the name describes the access. */
u32 read_object_byte_0A(Rec_read_object_byte_0A_object *object) {
    return object->unk_0A;
}

/* getByte0xA_8146738(r0 = object pointer) -> r0 = byte at object+0x0A */
Next getByte0xA_8146738(void) {
    R0 = read_object_byte_0A(G(Rec_read_object_byte_0A_object, R0));
    RETURN_TO_CALLER();
}

/* ── populateLookupEntriesFromStaging ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *get_slot_field_address(u32 slot_arg);
/* generated wrapper: rfu_getMappedEntryDataPtr_81466F4 calls its typed function get_slot_field_address directly (C values, no guest registers) */
static inline u8 *call_sub_81466F4(u32 slot_arg) {
    return get_slot_field_address(slot_arg);
}

u32 copy_peer_buffer_bytes(u8 *src, u8 *dst, u32 byteCount);

u8 *lookup_entry_field15_ptr(u32 index);
/* generated wrapper: get_lookupEntryField15Ptr calls its typed function lookup_entry_field15_ptr directly (C values, no guest registers) */
static inline u8 *call_get_lookupEntryField15Ptr(u32 index) {
    return lookup_entry_field15_ptr(index);
}

/* populateLookupEntriesFromStaging: 0814673C-081467A0 THUMB, bn6f libs.s:5571 */

enum {
    NAME_BLOCK_SIZE = 0x0D,     /* bytes copied for each entry's name block */
    NAME_STAGING_STRIDE = 0x10, /* spacing of the names in their staging table */
    FIELD15_BLOCK_SIZE = 8      /* size and staging spacing of the field-15 block */
};

/* The flags come from the final loop test: the index against the count it was compared to. */

/* Copies each lookup entry's name block and field-15 block between the entry and the
 * staging tables, and counts copied entries in the staging counter. The two
 * out-parameters receive the value left by the last block copy; they are untouched
 * if there are no entries. */
LookupCopyResult copy_lookup_entries_from_staging(u8 *name_dst, u8 *field_dst, u32 *lastCopyCount,
                                                  u32 *lastCopyCountMirror) {
    u32 index = 0;
    u32 count;

    byte_2009470 = 0;
    count = byte_2010288;
    while (index < count) {
        u8 *name_src = call_sub_81466F4(index);
        copy_peer_buffer_bytes(name_src, name_dst, NAME_BLOCK_SIZE);

        u8 *field_src = call_get_lookupEntryField15Ptr(index);
        u32 copied = copy_peer_buffer_bytes(field_src, field_dst, FIELD15_BLOCK_SIZE);
        *lastCopyCount = copied;
        *lastCopyCountMirror = copied;

        name_dst += NAME_STAGING_STRIDE;
        field_dst += FIELD15_BLOCK_SIZE;
        byte_2009470++;

        index = (index + 1) & 0xFF;
        count = byte_2010288;
    }

    LookupCopyResult result = {index, count};
    return result;
}

Next populateLookupEntriesFromStaging(void) {
    u32 lastCopyCount = R2;
    u32 lastCopyCountMirror = R3;
    LookupCopyResult result = copy_lookup_entries_from_staging(G(u8, A_unk_20098B0), G(u8, A_unk_2009750),
                                                               &lastCopyCount, &lastCopyCountMirror);
    R2 = lastCopyCount;
    R3 = lastCopyCountMirror;
    RETURN_TO_CALLER();
}

/* ── rfu_refreshPeerBuffers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r6, r7;
} call_rfu_collectActivePeerSlots_814665C_result_rfu_refreshPeerBuffers;
/* register form: generated wrapper: rfu_collectActivePeerSlots_814665C has no typed C interface yet */
static inline call_rfu_collectActivePeerSlots_814665C_result_rfu_refreshPeerBuffers
call_rfu_collectActivePeerSlots_814665C_rfu_refreshPeerBuffers(void) {
    GUEST_CALL(rfu_collectActivePeerSlots_814665C);
    return (call_rfu_collectActivePeerSlots_814665C_result_rfu_refreshPeerBuffers){R2, R3, R6, R7};
}

u8 *get_slot_field_address(u32 slot_arg);
/* generated wrapper: rfu_getMappedEntryDataPtr_81466F4 calls its typed function get_slot_field_address directly (C values, no guest registers) */
static inline u32 call_sub_81466F4_rfu_refreshPeerBuffers(u32 slot_arg) {
    return (u32)(uintptr_t)get_slot_field_address(slot_arg);
}

/* register form: generated wrapper: rfu_copyPeerBufferBytes_81469F0 has no typed C interface yet */
static inline void call_rfu_copyPeerBufferBytes_81469F0_rfu_refreshPeerBuffers(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_copyPeerBufferBytes_81469F0);
}

u8 *lookup_entry_field15_ptr(u32 index);
/* generated wrapper: get_lookupEntryField15Ptr calls its typed function lookup_entry_field15_ptr directly (C values, no guest registers) */
static inline u32 call_get_lookupEntryField15Ptr_rfu_refreshPeerBuffers(u32 index) {
    return (u32)(uintptr_t)lookup_entry_field15_ptr(index);
}

enum {
    PEER_DATA_SIZE = 0xD, /* bytes copied from each peer's data block */
    PEER_DATA_STRIDE = 0x10,
    PEER_FIELD15_SIZE = 8 /* bytes copied from each peer's lookup entry */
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

    PeerRefreshEnd end = {slot, byte_2010288};
    return end;
}

Next rfu_refreshPeerBuffers(void) {
    u32 returnAddress = LR;
    PeerRefreshEnd end = refresh_peer_buffers();
    RETURN_TO_CALLER();
}

/* ── rfu_findMatchingPeerSlot ── */
u32 collect_active_peer_slots(void);
u8 *get_slot_field_address(u32 slot_arg);
CompareBytesResult compare_bytes(u8 *a, u8 *b, u32 len_arg);

enum { PEER_KEY_LENGTH = 13, NO_MATCHING_PEER_SLOT = 4 };

/* Find the first peer slot whose record matches the key. Returns the slot index,
 * or 4 if no active slot matches. The low byte of key_index selects a 16-byte
 * record in unk_20098B0. Each slot is compared against it over 13 bytes. */
PeerSearchResult find_matching_peer_slot(u32 key_index) {
    u8 *key_record = &unk_20098B0[(key_index & 0xFF) << 4];
    PeerSearchResult search;
    u32 slot;

    /* Refresh the active-peer list. */
    search.compare_length = collect_active_peer_slots();
    search.compare_index = A_dword_2010CC0;

    for (slot = 0; slot < byte_2010288; slot++) {
        u8 *slot_key = get_slot_field_address(slot);
        CompareBytesResult compare = compare_bytes(key_record, slot_key, PEER_KEY_LENGTH);

        search.compare_length = compare.len;
        search.compare_index = compare.index;
        /* the low byte of the result is 0 when the records match */
        if ((u8)compare.result == 0) {
            search.slot = slot;
            return search;
        }
    }
    search.slot = NO_MATCHING_PEER_SLOT;
    return search;
}

Next rfu_findMatchingPeerSlot(void) {
    PeerSearchResult search = find_matching_peer_slot(R0);
    R0 = search.slot;
    R2 = search.compare_length;
    R3 = search.compare_index;
    RETURN_TO_CALLER();
}

/* ── clearDualTables ── */
void zero_fill_by_word(u32 dest, u32 size);

enum {
    DUAL_TABLE_ENTRIES = 8,
    DUAL_TABLE_A_ENTRY_SIZE = 16,
    DUAL_TABLE_B_ENTRY_SIZE = 8,
};

/* Clear the two parallel tables, one entry of table A and one entry of table B per round. */
static void clear_dual_tables(void) {
    u32 entry_a = A_unk_20098B0;
    u32 entry_b = A_unk_2009750;

    for (u32 entry = 0; entry < DUAL_TABLE_ENTRIES; entry++) {
        zero_fill_by_word(entry_a, DUAL_TABLE_A_ENTRY_SIZE);
        zero_fill_by_word(entry_b, DUAL_TABLE_B_ENTRY_SIZE);
        entry_a += DUAL_TABLE_A_ENTRY_SIZE;
        entry_b += DUAL_TABLE_B_ENTRY_SIZE;
    }
}

/* clearDualTables: 08146854-08146888 THUMB, bn6f libs.s:5731 */
Next clearDualTables(void) {
    clear_dual_tables();
    /* flags of the loop's final counter check */
    RETURN_TO_CALLER();
}

/* ── rfu_trySetByte20103E4_8146888 ── */
enum {
    RFU_FIRST_ACCEPTING_MODE = 9, /* first of the three modes that take a request */
    RFU_LAST_ACCEPTING_MODE_INDEX = 2,
    RFU_REQUEST_PENDING = 7 /* written next to the latched request byte */
};

/* layout of eS200BC50 as this function uses it */
typedef struct {
    u8 pad_00[8];
    u16 unk_08;
} RfuRequestState;

/* Outcome of a request: the status (0 latched, 1 refused), the request byte and
 * the mode's position among the accepting modes (compared to set the flags). */

/* If the current mode (byte_200FE04) is one of the three accepting modes, latch
 * the request: mark it pending in eS200BC50 and store the request byte in
 * byte_20103E4. */
RfuModeRequestResult latch_mode_request(u8 request) {
    u8 mode_index = byte_200FE04 - RFU_FIRST_ACCEPTING_MODE;
    RfuModeRequestResult result;

    result.request = request;
    result.mode_index = mode_index;
    if (mode_index <= RFU_LAST_ACCEPTING_MODE_INDEX) {
        ((RfuRequestState *)&eS200BC50)->unk_08 = RFU_REQUEST_PENDING;
        byte_20103E4 = request;
        result.status = 0;
    } else {
        result.status = 1;
    }
    return result;
}

Next rfu_trySetByte20103E4_8146888(void) {
    RfuModeRequestResult result = latch_mode_request(R0);
    R0 = result.status;
    R2 = result.request;
    RETURN_TO_CALLER();
}

/* ── link_getByte2010293_81468BC ── */
/* Reads the byte at 0x02010293, which is offset 3 into the block at 0x02010290. Returns it zero-extended. */
static u8 read_byte_2010293(void) {
    return byte_2010290.unk_03;
}

/* link_getByte2010293_81468BC(void) -> r0 = byte at 0x02010293 */
Next link_getByte2010293_81468BC(void) {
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

/* ── get13ByteEntryPtr_20102E0_81468E0 ── */
enum {
    RECORD_SIZE = 13 /* bytes per record in the table at unk_20102E0 */
};

/* Address of the 13-byte record for a table index. Only the low byte of the
 * index is used; no bounds check is made. */
static u32 record_address(u32 index) {
    u8 slot = index;
    return A_unk_20102E0 + slot * RECORD_SIZE;
}

/* get13ByteEntryPtr_20102E0_81468E0(r0 = index) -> r0 = record address */
Next get13ByteEntryPtr_20102E0_81468E0(void) {
    R0 = record_address(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_getSlotLinkState ── */
/* The RFU child table in eStruct200FE00, layout as this function uses it:
 * one link-state halfword per RFU slot. */
typedef struct {
    u8 pad_00[0x28];
    u16 LinkState[4];
} RfuChildTable;

/* Read the link state of the current RFU slot from the RFU child table. */
u32 get_slot_link_state(void) {
    u32 slot_id = rfuSlotId;
    const RfuChildTable *table = (const RfuChildTable *)&eStruct200FE00;
    return table->LinkState[slot_id];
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
/* RFU work struct at eStruct200FE00, layout as this function uses it: a u16 player count per slot. */
typedef struct {
    u8 pad_00[0x34];
    u16 playerCounts[];
} RfuSlotPlayerCounts;

/* Player count the wireless work struct holds for a slot; only the low byte of the slot index is used. */
u32 get_slot_player_count(u32 slot_index) {
    const RfuSlotPlayerCounts *work = (const RfuSlotPlayerCounts *)&eStruct200FE00;
    u32 slot = slot_index & 0xFF;
    return work->playerCounts[slot];
}

/* rfu_getSlotPlayerCount(r0 = slot index) -> r0 = player count */
Next rfu_getSlotPlayerCount(void) {
    R0 = get_slot_player_count(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_vblankTrampoline_814692C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_handleVBlank_81453D4 has no typed C interface yet */
static inline call_rfu_handleVBlank_81453D4_result call_rfu_handleVBlank_81453D4(void) {
    GUEST_CALL(rfu_handleVBlank_81453D4);
    return (call_rfu_handleVBlank_81453D4_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* rfu_vblankTrampoline_814692C: tail-call trampoline into the RFU VBlank handler.
 *
 * The original is:  push {lr}; bl rfu_handleVBlank_81453D4; pop {r0}; bx r0
 * i.e. the return address is parked on the stack, the handler runs, and its
 * return lands on the pop/bx that jumps straight back to our caller. The
 * handler's r4-r12 are this function's results; r0-r3, lr and the flags are
 * clobbered, and the stack pointer ends where it started. */
call_rfu_handleVBlank_81453D4_result run_rfu_vblank(u32 return_address) {
    /* register form: push {lr} lowers the guest SP and leaves the return
     * address on the guest stack across the call (the callee's own frame
     * sits below it), and the trailing pop {r0} removes it again, so the
     * guest SP must actually move here; no parameter can carry this. */
    SP -= 4;
    ST32(SP, return_address);

    call_rfu_handleVBlank_81453D4_result res = call_rfu_handleVBlank_81453D4();

    SP += 4; /* pop {r0}: stack back to the caller's level */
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

/* Record holding the saved copy of the link state (layout as this function uses it). */

RfuStateBytes read_rfu_state_bytes(const RfuSavedRecord *saved) {
    RfuStateBytes state;
    state.current_state = byte_2010280;
    state.saved_state = saved->State;
    return state;
}

Next rfu_checkStateChanged(void) {
    RfuStateBytes state = read_rfu_state_bytes(G(RfuSavedRecord, A_dword_2010CC0));
    R0 = (u32)(state.current_state != state.saved_state);
    R2 = A_byte_2010280;
    RETURN_TO_CALLER();
}

/* ── rfu_copy8BytesAndStoreLength_814695C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_peer_buffer_bytes(u8 *src, u8 *dst, u32 byteCount);
/* generated wrapper: rfu_copyPeerBufferBytes_81469F0 calls its typed function copy_peer_buffer_bytes directly (C values, no guest registers) */
static inline void call_rfu_copyPeerBufferBytes_81469F0_sub_814695C(u8 *src, u8 *dst, u32 byteCount) {
    copy_peer_buffer_bytes(src, dst, byteCount);
}

enum {
    PEER_STRING_BYTES = 8 /* bytes of peer data copied into the string buffer */
};

/* Fetch 8 bytes of peer data into the name/text buffer, measure the
 * zero-terminated string in it, and flag the block as ready.
 * The length starts at 1 and only grows if byte 1 is non-zero, so byte 0
 * is never tested for the terminator. */
void receive_peer_string(u8 *source) {
    u8 *text = unk_200FE63;
    u8 length;

    call_rfu_copyPeerBufferBytes_81469F0_sub_814695C(source, text, PEER_STRING_BYTES);

    byte_200FE62 = 1;
    if (byte_200FE64 != 0) {
        do {
            length = byte_200FE62 + 1;
            byte_200FE62 = length;
        } while (text[length] != 0);
    }

    byte_200FE60 = 1;
}

/* rfu_copy8BytesAndStoreLength_814695C(r0 = peer data source); r4 is preserved */
Next rfu_copy8BytesAndStoreLength_814695C(void) {
    receive_peer_string(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── getRfuGlobalStatePtr ── */
/* Address of the RFU (wireless adapter) global state block. */
u32 get_rfu_global_state_ptr(void) {
    return A_unk_200FE63;
}

Next getRfuGlobalStatePtr(void) {
    get_rfu_global_state_ptr();
    RETURN_TO_CALLER();
}

/* ── mem_copy11BytesToUnk2010150_81469A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_bytes_sub_8146A48(u8 *src, u8 *dst, u8 count);
/* generated wrapper: mem_copyBytesU8Count_8146A48 calls its typed function copy_bytes_sub_8146A48 directly (C values, no guest registers) */
static inline void call_sub_8146A48(u8 *src, u8 *dst, u32 count) {
    copy_bytes_sub_8146A48(src, dst, (u8)count);
}

enum {
    UNK_2010150_COPY_SIZE = 11 /* bytes copied into the unk_2010150 buffer */
};

/* Copy 11 bytes from the source buffer into the destination (the unk_2010150
 * buffer), then hand back the caller's return address (the original pops it
 * and branches to it). */
static u32 forward_to_sub_8146A48(u8 *src, u8 *dst, u32 return_addr) {
    call_sub_8146A48(src, dst, UNK_2010150_COPY_SIZE);
    return return_addr;
}

/* mem_copy11BytesToUnk2010150_81469A8(r0 = source buffer, lr = return address) -> returns to the saved lr */
Next mem_copy11BytesToUnk2010150_81469A8(void) {
    R0 = forward_to_sub_8146A48(G(u8, R0), G(u8, A_unk_2010150), LR);
    LR = R0;
    RETURN_TO_CALLER();
}

/* ── rfu_copy11BytesAndHalfwordTo2010150_81469BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_bytes_sub_8146A48(u8 *src, u8 *dst, u8 count);
/* generated wrapper: mem_copyBytesU8Count_8146A48 calls its typed function copy_bytes_sub_8146A48 directly (C values, no guest registers) */
static inline void call_sub_8146A48_sub_81469BC(u8 *src, u8 *dst, u32 count) {
    copy_bytes_sub_8146A48(src, dst, (u8)count);
}

enum {
    BLOCK_SIZE_BYTES = 11 /* bytes copied from the source buffer into the block at unk_2010150 */
};

/* Fills the block at unk_2010150: copies 11 bytes from the source buffer, then
 * stores the low two bytes of the value over the block's offsets 0xB (low byte)
 * and 0xC (next byte). */
void store_value_bytes(u8 *src, u32 value) {
    call_sub_8146A48_sub_81469BC(src, unk_2010150, BLOCK_SIZE_BYTES);
    byte_201015B = value & 0xFF;
    byte_201015C = (value >> 8) & 0xFF;
}

/* rfu_copy11BytesAndHalfwordTo2010150_81469BC(r0 = source buffer, r1 = value) */
Next rfu_copy11BytesAndHalfwordTo2010150_81469BC(void) {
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
u32 unk_2010150_address(void) {
    return A_unk_2010150;
}

Next sub_81469E8(void) {
    unk_2010150_address();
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

CompareBytesResult compare_bytes(u8 *a, u8 *b, u32 len_arg) {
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

/* ── mem_copyBytesU8Count_8146A48 ── */
/* Copy `count` bytes from `src` to `dst`, one byte at a time, front to back.
 * A count of 0 copies nothing. The original pops r4 back off the stack,
 * so the caller's r4 is preserved. */
void copy_bytes_sub_8146A48(u8 *src, u8 *dst, u8 count) {
    for (u8 i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* mem_copyBytesU8Count_8146A48(r0 = src, r1 = dst, r2 = count); r4 preserved, flags clobbered */
Next mem_copyBytesU8Count_8146A48(void) {
    copy_bytes_sub_8146A48(G(u8, R0), G(u8, R1), (u8)R2);
    RETURN_TO_CALLER();
}

/* ── rfu_clearSlotBuffer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* CpuSet control word: 32-bit fill (bits 26 and 24) of 0x55 words. */
#define SLOT_BUFFER_CLEAR_MODE 0x05000055

/* Zero an RFU (wireless adapter) slot buffer, then set its first byte to 1. */
void clear_slot_buffer(u8 *slot_buffer) {
    const u32 zero = 0;
    bios_cpu_set(&zero, (uintptr_t)slot_buffer, SLOT_BUFFER_CLEAR_MODE);

    slot_buffer[0] = 1; /* mark the buffer active */
}

/* rfu_clearSlotBuffer(r0 = slot buffer) */
Next rfu_clearSlotBuffer(void) {
    clear_slot_buffer(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── getByte2010480_8146B64 ── */
/* Returns the byte at EWRAM 0x02010480 (zero-extended, as ldrb does).
 * The game-state meaning of this byte is not known yet, so it is named by address. */
static u8 read_byte_2010480(void) {
    return byte_2010480;
}

/* getByte2010480_8146B64(lr) -> r0 = byte at 0x02010480 */
Next getByte2010480_8146B64(void) {
    R0 = read_byte_2010480();
    RETURN_TO_CALLER();
}

/* ── e_copyStateIfChanged_8146B70 ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum {
    COPY_BLOCK_BYTES = 0x10,           /* size of each of the two copies */
    SECOND_BLOCK_SOURCE_OFFSET = 0x0C, /* where the second copy starts in the live state */
    RESULT_STATE_COPIED = 2,
    RESULT_STATE_UNCHANGED = 8
};

/* Compare the byte at +0x3C of the live state block with the cached byte in
 * byte_200FE80. If it changed, cache the new value, copy two 16-byte blocks of
 * the live state into the mirror buffer at unk_20399F0 and report 2; otherwise
 * report 8. The caller uses the result as a code, not as a count. */
static u32 copy_state_if_changed(void) {
    Rec_unk_2010440 *live_state = &unk_2010440;
    u8 new_flag = live_state->unk_3C;
    u8 cached_flag = byte_200FE80;

    if (cached_flag == new_flag) {
        return RESULT_STATE_UNCHANGED;
    }

    byte_200FE80 = new_flag;
    copy_words_CopyWords((uintptr_t)live_state, A_unk_20399F0, COPY_BLOCK_BYTES);
    copy_words_CopyWords((uintptr_t)live_state + SECOND_BLOCK_SOURCE_OFFSET, A_unk_20399F0 + COPY_BLOCK_BYTES,
                         COPY_BLOCK_BYTES);
    return RESULT_STATE_COPIED;
}

/* e_copyStateIfChanged_8146B70: 08146B70-08146BB8 THUMB, bn6f libs.s:6203
 * inputs: lr   outputs: r0   preserved: r3 r4 r5 */
Next e_copyStateIfChanged_8146B70(void) {
    u32 preserved = R3;
    R0 = copy_state_if_changed();
    R3 = preserved;
    RETURN_TO_CALLER();
}

/* ── getIndexedByteRangeClass_8146BB8 ── */
enum {
    SLOT_ENTRIES_OFFSET = 10, /* the per-slot entry bytes start here in the table */
    CLASS3_MIN_ENTRY = 0x80,  /* lowest entry byte of class 3 */
    CLASS2_MIN_ENTRY = 0x1A,  /* lowest entry byte of class 2 */
    CLASS3_MAX_ENTRY = 0xE5,  /* highest entry byte of class 3 */
    ENTRY_CLASS_1 = 1,
    ENTRY_CLASS_2 = 2,
    ENTRY_CLASS_3 = 3,
    ENTRY_CLASS_4 = 4
};

/* Look up the entry byte for the current slot index and classify it.
 * Returns class 4 if the byte is above 0xE5, 3 if it is 0x80..0xE5,
 * 2 if it is 0x1A..0x7F, and 1 otherwise. */
u32 classify_slot_entry(void) {
    u8 *table_base = (u8 *)dword_2010CC0;
    u32 slot_index = byte_200AF80.unk_04;
    u8 entry = table_base[slot_index + SLOT_ENTRIES_OFFSET];

    if (entry > CLASS3_MAX_ENTRY) {
        return ENTRY_CLASS_4;
    }
    if (entry >= CLASS3_MIN_ENTRY) {
        return ENTRY_CLASS_3;
    }
    if (entry >= CLASS2_MIN_ENTRY) {
        return ENTRY_CLASS_2;
    }
    return ENTRY_CLASS_1;
}

/* getIndexedByteRangeClass_8146BB8(void) -> r0 */
Next getIndexedByteRangeClass_8146BB8(void) {
    R0 = classify_slot_entry();
    RETURN_TO_CALLER();
}

/* ── library_isCommsBusy_8146BF4 ── */

u32 is_comms_busy(void) {
    const u8 *comms_state = (u8 *)dword_2010CC0;
    return *comms_state <= 1 ? 1 : 0;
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

/* ── rfu_stepSendState_8146C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_words_from_request(Rec_copy_words_from_request_request *request);
/* generated wrapper: rfu_copyToBuffer200DD10_8146CE4 calls its typed function copy_words_from_request directly (C values, no guest registers) */
static inline void call_sub_8146CE4(Rec_copy_words_from_request_request *request) {
    copy_words_from_request(request);
}

typedef struct {
    u32 r1, r2, r3, r5, r6, r10, r12;
    bool c, v;
} call_sub_8146C60_result;
/* register form: generated wrapper: rfu_startNiSend_8146C60 has no typed C interface yet */
static inline call_sub_8146C60_result call_sub_8146C60(u32 r0, u32 r7, u32 r8, u32 r9) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_startNiSend_8146C60);
    return (call_sub_8146C60_result){R1, R2, R3, R5, R6, R10, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r5, r6, r7, r8, r9, r10;
    bool c, v;
} call_rfu_handleDisconnectMsg_result;
/* register form: generated wrapper: rfu_handleDisconnectMsg has no typed C interface yet */
static inline call_rfu_handleDisconnectMsg_result call_rfu_handleDisconnectMsg(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_handleDisconnectMsg);
    return (call_rfu_handleDisconnectMsg_result){R1, R2, R3, R5, R6, R7, R8, R9, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Link-state step for the RFU/link handler. Reads the state byte at the object pointer and runs the
 * matching step. */

static CmpOperands_sub_8146C20 make_cmp(u32 lhs, u32 rhs) {
    CmpOperands_sub_8146C20 ops;
    ops.lhs = lhs;
    ops.rhs = rhs;
    return ops;
}

static CmpOperands_sub_8146C20 cmp_operands_for_cv(bool c, bool v) {
    if (c) {
        if (v) {
            return make_cmp(0x80000000u, 1u);
        }
        return make_cmp(1u, 0u);
    }
    if (v) {
        return make_cmp(0x7FFFFFFFu, 0x80000000u);
    }
    return make_cmp(0u, 1u);
}

/* State 1: run the state step (rfu_startNiSend_8146C60). */
static CmpOperands_sub_8146C20 run_state_step(u32 state_addr, u32 r7, u32 r8, u32 r9) {
    call_sub_8146C60_result res = call_sub_8146C60(state_addr, r7, r8, r9);
    return cmp_operands_for_cv(res.c, res.v);
}

/* State 2: handle the disconnect message. */
static CmpOperands_sub_8146C20 run_disconnect_handler(u32 state_addr) {
    call_rfu_handleDisconnectMsg_result res = call_rfu_handleDisconnectMsg(state_addr);
    return cmp_operands_for_cv(res.c, res.v);
}

CmpOperands_sub_8146C20 link_state_step_sub_8146C20(Rec_copy_words_from_request_request *state_addr, u32 r7, u32 r8,
                                                    u32 r9) {
    u32 state = state_addr->unk_00;

    if (state == 1) {
        return run_state_step((u32)(uintptr_t)state_addr, r7, r8, r9);
    }

    if (state == 2) {
        return run_disconnect_handler((u32)(uintptr_t)state_addr);
    }

    if (state == 0 || state == 3) {
        /* State 3 is reset to 0 before the common path. */
        if (state == 3) {
            state_addr->unk_00 = 0;
        }

        /* Byte at +2 nonzero: run the extra cleanup (rfu_copyToBuffer200DD10_8146CE4) first. */
        u32 link_flag = state_addr->unk_02;
        if (link_flag == 0) {
            return make_cmp(link_flag, 0u); /* last flag setter: cmp flag, #0 */
        }

        call_sub_8146CE4(state_addr);
        return run_state_step((u32)(uintptr_t)state_addr, r7, r8, r9);
    }

    /* Any other state: the last compare is cmp state, #3. */
    return make_cmp(state, 3u);
}

/* rfu_stepSendState_8146C20(r0 = state object, r7, r8, r9) -> flags only */
Next rfu_stepSendState_8146C20(void) {
    CmpOperands_sub_8146C20 flags = link_state_step_sub_8146C20(G(Rec_copy_words_from_request_request, R0), R7, R8, R9);
    RETURN_TO_CALLER();
}

/* ── rfu_startNiSend_8146C60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r4, r5, r6, r10, r12;
} call_rfu_NI_setSendData_result_sub_8146C60;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result_sub_8146C60 call_rfu_NI_setSendData_sub_8146C60(u32 r0, u32 r1, u32 r2,
                                                                                             u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result_sub_8146C60){R0, R4, R5, R6, R10, R12};
}

enum { RFU_SEND_STATE_STARTED = 2, RFU_SEND_STATE_FAILED = 4 };

/* Start an NI (guaranteed delivery) send of the buffer at byte_200DD10 to the
 * current RFU slot and record whether the library accepted it.
 * r7-r9 are only handed through to the library call.
 * Returns the library's error code, shifted into the upper halfword as the
 * original compares it. */
u32 start_rfu_ni_send(Rec_copy_words_from_request_request *transfer) {
    u32 slot = rfuSlotId;
    u32 slotMask = slot < 8 ? 1u << slot : 0;
    u32 dataSize = transfer->unk_10;
    u32 subFrameSize = (u8)(dataSize + 2);
    u32 error;

    error = call_rfu_NI_setSendData_sub_8146C60(slotMask, subFrameSize, A_byte_200DD10, dataSize).r0 << 16;

    if (error != 0) {
        transfer->unk_00 = RFU_SEND_STATE_FAILED;
    } else {
        transfer->unk_00 = RFU_SEND_STATE_STARTED;
    }

    return error;
}

Next rfu_startNiSend_8146C60(void) {
    u32 error = start_rfu_ni_send(G(Rec_copy_words_from_request_request, R0));
    RETURN_TO_CALLER();
}

/* ── rfu_handleDisconnectMsg ── */
RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);

/* Command codes of the wireless adapter reply that report a disconnect */
enum {
    RFU_REPLY_DISCONNECT_NOTICE = 0x26,
    RFU_REPLY_DISCONNECT_COMMAND = 0x27,
};

enum {
    RFU_CLEAR_MASK_DISCONNECT = 4, /* parts of the link slot cleared on a disconnect */
    RFU_STATE_DISCONNECT_NOTICED = 3,
    RFU_STATE_DISCONNECT_COMMANDED = 4,
    RFU_SUBSTATE_FIRST = 0,
};

/* The caller's status block, layout as this function uses it */

/* If the current slot's reply is a disconnect message, clear that slot and
 * record the outcome in the caller's status block. */
DisconnectOutcome resolve_disconnect_message(RfuStatusBlock *status, u32 leftoverOnEntry, u32 leftoverAfterClear) {
    u32 slot = rfuSlotId;
    u32 reply = *((u16 *)rfuConnectionSlots[slot]);
    DisconnectOutcome outcome;

    if (reply == RFU_REPLY_DISCONNECT_NOTICE) {
        outcome.slotResult = clear_rfu_slot(RFU_CLEAR_MASK_DISCONNECT, slot, slot);
        outcome.leftover = leftoverAfterClear;
        status->State = RFU_STATE_DISCONNECT_NOTICED;
        status->SubState = RFU_SUBSTATE_FIRST;
    } else if (reply == RFU_REPLY_DISCONNECT_COMMAND) {
        outcome.slotResult = clear_rfu_slot(RFU_CLEAR_MASK_DISCONNECT, slot, slot);
        outcome.leftover = leftoverAfterClear;
        status->State = RFU_STATE_DISCONNECT_COMMANDED;
    } else {
        /* Flags of comparing the 16-bit reply with the disconnect command: it cannot overflow */
        outcome.slotResult = (RfuClearSlotResult){0, slot, reply >= RFU_REPLY_DISCONNECT_COMMAND, false};
        outcome.leftover = leftoverOnEntry;
    }
    return outcome;
}

/* rfu_handleDisconnectMsg(r0 = status block) -> r2, r3, c, v */
Next rfu_handleDisconnectMsg(void) {
    DisconnectOutcome r = resolve_disconnect_message(G(RfuStatusBlock, R0), R3, R8);
    R2 = r.slotResult.saved_ime;
    R3 = r.leftover;
    cpu.c = r.slotResult.carry;
    cpu.v = r.slotResult.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_copyToBuffer200DD10_8146CE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_sub_8146CE4(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

/* Copy a block of words described by a request struct into the shared buffer at byte_200DD10.
 * The request holds the source address at +0x08 and the word count at +0x10. */
void copy_words_from_request(Rec_copy_words_from_request_request *request) {
    u32 src = request->unk_08;
    u32 word_count = request->unk_10;
    call_CopyWords_sub_8146CE4(src, A_byte_200DD10, word_count);
}

/* rfu_copyToBuffer200DD10_8146CE4(r0 = request) -> - */
Next rfu_copyToBuffer200DD10_8146CE4(void) {
    copy_words_from_request(G(Rec_copy_words_from_request_request, R0));
    RETURN_TO_CALLER();
}

/* ── mem_fillZeroSharedStateBlock_8146CFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* CpuSet mode word: bits 0-20 = unit count (12), bit 24 = fixed source (fill),
 * bit 26 clear = 16-bit units. Fills 24 bytes at the shared state block with 0. */
#define CPUSET_FILL_HALFWORDS_12 0x100000C

/* Fill the shared state block (24 bytes at byte_200AF80) with zeros. */
void zero_fill_shared_state_block(void) {
    const u16 zero = 0;
    bios_cpu_set(&zero, A_byte_200AF80, CPUSET_FILL_HALFWORDS_12);
}

/* mem_fillZeroSharedStateBlock_8146CFC() -> r2, r3 as CpuSet leaves them */
Next mem_fillZeroSharedStateBlock_8146CFC(void) {
    zero_fill_shared_state_block();
    R2 = CPUSET_FILL_HALFWORDS_12;
    R3 = BIOS_CPU_SET_RETURN;
    RETURN_TO_CALLER();
}

/* ── rfu_testAndSetByte200AF82_8146D20 ── */
/* Claim the one-shot flag at byte_200AF82. Returns the flag's previous value.
 * If it was clear, the function sets it; if it was already set, it leaves it alone. */
u8 claim_flag(void) {
    u8 old = byte_200AF82;
    if (old == 0) {
        byte_200AF82 = 1;
    }
    return old;
}

/* rfu_testAndSetByte200AF82_8146D20(r1 = return address in LR) -> r0 = 0 if the flag was claimed here,
 * 1 if it was already set. */
Next rfu_testAndSetByte200AF82_8146D20(void) {
    u8 old = claim_flag();
    R0 = (u32)(old != 0);
    RETURN_TO_CALLER();
}

/* ── rfu_setSlotRecvBuffers_8146D40 ── */
RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);
RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi);

enum {
    RECV_SLOT_COUNT = 4,
    FIRST_SLOT_ACTIVE_BIT = 2,                        /* slot n is active when this bit << n is set */
    CLEAR_NI_RECV_rfu_setSlotRecvBuffers_8146D40 = 8, /* rfu_clearSlot part mask */
    RECV_BUFFER_TYPE_NI = 0x20,                       /* rfu_setRecvBuffer mode */
    RECV_SIZE_ALIGN = 4                               /* receive buffers advance in whole words */
};

/* Byte whose bits mark each RFU slot as active. */
#define RFU_SLOT_ACTIVE_BYTE byte_2010292
/* Receive pool; each slot's buffer follows the previous one. */
#define RFU_RECV_POOL A_unk_2009480

/* Arms the receive buffer of every active RFU slot, advancing through the
 * receive pool by the receive size (rounded down to whole words) after each slot.
 * Fails as soon as one slot's setup reports an error. The buffer and size words
 * stay as passed in when no slot is active. */
ArmRecvBuffersResult arm_recv_buffers(Rec_arm_recv_buffers_ctx *ctx, u32 recvBufferWord, u32 recvSizeWord) {
    ArmRecvBuffersResult result = {0, recvBufferWord, recvSizeWord};
    u32 buffer = RFU_RECV_POOL;

    for (u32 slot = 0; slot < RECV_SLOT_COUNT; slot++) {
        u8 active = RFU_SLOT_ACTIVE_BYTE;

        if (active & (FIRST_SLOT_ACTIVE_BIT << slot)) {
            /* The last argument is only handed back for a bad slot or mask,
             * which cannot happen here, and the result is not used. */
            clear_rfu_slot(CLEAR_NI_RECV_rfu_setSlotRecvBuffers_8146D40, slot, buffer);

            u32 size = ctx->unk_14;
            RfuRecvResult recv = set_recv_buffer(RECV_BUFFER_TYPE_NI, slot, buffer, size);
            result.recvBufferWord = recv.r2_out;
            result.recvSizeWord = recv.r3_out;
            if ((u16)recv.status != 0) {
                result.failed = 1;
                return result;
            }
        }

        buffer += ctx->unk_14 & ~(RECV_SIZE_ALIGN - 1);
    }
    return result;
}

/* rfu_setSlotRecvBuffers_8146D40(r0 = rfu context) -> r0 = 1 on a failed arm, else 0;
 * r2 and r3 as the last buffer setup leaves them. */
Next rfu_setSlotRecvBuffers_8146D40(void) {
    ArmRecvBuffersResult result = arm_recv_buffers(G(Rec_arm_recv_buffers_ctx, R0), R2, R3);
    R0 = result.failed;
    R2 = result.recvBufferWord;
    R3 = result.recvSizeWord;
    RETURN_TO_CALLER();
}

/* ── rfu_clearDisconnectedSlots ── */
enum {
    LINK_SLOT_COUNT_rfu_clearDisconnectedSlots = 4,
    FIRST_SLOT_BIT = 2, /* slot n is bit n + 1 of the slot mask */

    SLOT_STATE_RECV_SUCCESS = 0x46,
    SLOT_STATE_RECV_FAILED = 0x47,
    SLOT_STATE_RECV_IGNORE = 0x48,

    CLEAR_NI_RECV = 8, /* rfu_clearSlot mask: the slot's receive state */

    RECORD_STATUS_DONE = 1,
    RECORD_STATUS_FAILED = 2
};

/* Status of one wireless link slot, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x34];
    u16 recvState;
} RfuSlotStatusRecord;

RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);

void zero_fill_by_word(u32 dest, u32 size);

u32 copy_recv_slot_data(Rec_clear_disconnected_slots_record *slot, u32 dest);

/* rfu_clearDisconnectedSlots (0x08146D98): clear link slots whose peer has
 * dropped, then, if every connected slot has been cleared, reset this
 * record and copy the received data into the link buffer.
 * savedIme is the value a slot clear hands back (the previous interrupt enable);
 * it is returned as passed in when no slot is cleared, and replaced by the copy's
 * result when the data is copied. */
u32 clear_disconnected_slots(Rec_clear_disconnected_slots_record *record, u32 savedIme) {
    u32 clearedSlots = 0;           /* slots cleared in this call */
    u32 linkBuffer = A_unk_2009480; /* moves forward as data is copied */

    for (u32 slot = 0; slot < LINK_SLOT_COUNT_rfu_clearDisconnectedSlots; slot++) {
        u32 slotBit = FIRST_SLOT_BIT << slot;
        if ((byte_2010290.unk_02 & slotBit) == 0) {
            continue; /* slot not in use */
        }

        u32 slotState = ((const RfuSlotStatusRecord *)rfuConnectionSlots[slot])->recvState;
        /* The slot number and mask are always valid, so the clear always happens
         * and its fallback value (the last argument) is never used. */
        if (slotState == SLOT_STATE_RECV_FAILED || slotState == SLOT_STATE_RECV_IGNORE) {
            savedIme = clear_rfu_slot(CLEAR_NI_RECV, slot, 0).saved_ime;
            record->unk_01 = RECORD_STATUS_FAILED;
        } else if (slotState == SLOT_STATE_RECV_SUCCESS) {
            savedIme = clear_rfu_slot(CLEAR_NI_RECV, slot, 0).saved_ime;
            clearedSlots |= slotBit;
        }
    }

    /* Slot 0 is always treated as cleared; all connected slots must be cleared to continue. */
    clearedSlots |= 1;
    u32 connectedSlots = byte_2010290.unk_02;
    clearedSlots &= connectedSlots;
    if (clearedSlots != connectedSlots) {
        return savedIme;
    }

    record->unk_01 = RECORD_STATUS_DONE;

    /* Advance the buffer past the space reserved for this record. */
    u32 recvWords = record->unk_14 >> 2;
    u32 count = byte_2010328;
    linkBuffer += (count * recvWords) << 2;

    zero_fill_by_word(record->unk_0C, record->unk_14);
    return copy_recv_slot_data(record, linkBuffer);
}

/* rfu_clearDisconnectedSlots(r0 = record) */
Next rfu_clearDisconnectedSlots(void) {
    R2 = clear_disconnected_slots(G(Rec_clear_disconnected_slots_record, R0), R2);
    R3 = R8; /* the original pops its saved r8 back into r3 on exit */
    RETURN_TO_CALLER();
}

/* ── rfu_copyRecvSlotData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline u32 call_CopyWords(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
    return size;
}

/* rfu_copyRecvSlotData: copy one received RFU slot's data block.
 * slot: pointer to the slot record; dest: destination buffer.
 * The source pointer is read from slot+0xC and the size (in words) from slot+0x14.
 * Returns the r2 result of CopyWords. */
u32 copy_recv_slot_data(Rec_clear_disconnected_slots_record *slot, u32 dest) {
    u32 src = slot->unk_0C;
    u32 size = slot->unk_14;
    return call_CopyWords(dest, src, size);
}

/* rfu_copyRecvSlotData(r0 = slot, r1 = dest) -> r2 */
Next rfu_copyRecvSlotData(void) {
    R2 = copy_recv_slot_data(G(Rec_clear_disconnected_slots_record, R0), R1);
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkState ── */
/* Store the RFU link state byte at offset 5 of the RFU control block.
 * The original writes only that one byte and returns; no results. */
void set_rfu_link_state(Rec_set_rfu_link_state_rfu_block *rfu_block, u8 link_state) {
    rfu_block->unk_05 = link_state;
}

/* rfu_setLinkState(r0 = RFU control block, r1 = link state) */
Next rfu_setLinkState(void) {
    set_rfu_link_state(G(Rec_set_rfu_link_state_rfu_block, R0), (u8)R1);
    RETURN_TO_CALLER();
}

/* ── rfu_reinitRecvSlots ── */
enum {
    REINIT_RECV_BUFFER_SIZE = 0xC, /* receive size handed to the slot reset */
};

RfuResetRegs reset_recv_slots(u32 ctrlBuf, u32 recvBuf, u32 recvSize, u32 entryR8);

/* rfu_reinitRecvSlots: reset the RFU receive slots to their default buffers. Passes the byte_20101E0
 * table and rfuPerSlotRecvBuffers to the slot reset with a size of 12. The reset's leftover values go
 * out through reset_values. */
static void reinit_recv_slots(u32 carried_value, RfuResetRegs *reset_values) {
    *reset_values = reset_recv_slots(A_byte_20101E0, A_rfuPerSlotRecvBuffers, REINIT_RECV_BUFFER_SIZE, carried_value);
}

Next rfu_reinitRecvSlots(void) {
    RfuResetRegs regs;
    reinit_recv_slots(R8, &regs);
    RETURN_TO_CALLER();
}

/* ── rfu_callSub8146F90WithFixedArgs_8146E78 ── */
LinkUpdateResult_sub_8146F90 update_wireless_link(u32 linkArg0, u32 linkArg1, u32 linkArg2, u32 r9, u32 r11, u32 r12);

enum {
    LINK_RECV_LENGTH = 0xC /* length handed to the link tick with the receive buffers */
};

/* Run one tick of the wireless link connection with the fixed buffer (byte_20101E0), the per-slot
 * receive buffers and their length. The caller's other values pass straight through to the tick,
 * and its result goes back to the caller. */
LinkUpdateResult_sub_8146F90 forward_to_rfu_recv_buffers(u32 callerWordB, u32 callerWordC, u32 callerWordD) {
    return update_wireless_link(A_byte_20101E0, A_rfuPerSlotRecvBuffers, LINK_RECV_LENGTH, callerWordB, callerWordC,
                                callerWordD);
}

/* rfu_callSub8146F90WithFixedArgs_8146E78 (r4..r12, lr as inputs; results come from rfu_tickLinkConnectionState_8146F90) */
Next rfu_callSub8146F90WithFixedArgs_8146E78(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8;
    R2 = LINK_RECV_LENGTH;
    LinkUpdateResult_sub_8146F90 result = forward_to_rfu_recv_buffers(R9, R11, R12);
    R3 = savedR8;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8;
    SET_FLAGS_NZ(result.nzValue);
    cpu.c = result.cvIndex & 1, cpu.v = (result.cvIndex >> 1) & 1;
    RETURN_TO_CALLER();
}

/* ── rfu_resetRecvSlots ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_slot_buffer(u8 *slot_buffer);
/* generated wrapper: rfu_clearSlotBuffer calls its typed function clear_slot_buffer directly (C values, no guest registers) */
static inline void call_rfu_clearSlotBuffer_rfu_resetRecvSlots(u32 slot_buffer) {
    clear_slot_buffer((u8 *)(uintptr_t)slot_buffer);
}

RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2);
/* generated wrapper: rfu_clearSlot calls its typed function clear_rfu_slot directly (C values, no guest registers) */
static inline void call_rfu_clearSlot_rfu_resetRecvSlots(u32 clearMask, u32 slot) {
    clear_rfu_slot(clearMask, slot, 0);
}

RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi);
typedef struct {
    u32 status;
    u32 r2_out;
} call_rfu_setRecvBuffer_result_rfu_resetRecvSlots;
/* generated wrapper: rfu_setRecvBuffer calls its typed function set_recv_buffer directly (C values, no guest registers) */
static inline call_rfu_setRecvBuffer_result_rfu_resetRecvSlots call_rfu_setRecvBuffer_rfu_resetRecvSlots(u32 mode_word,
                                                                                                         u32 slot_word,
                                                                                                         u32 lo,
                                                                                                         u32 hi) {
    RfuRecvResult result = set_recv_buffer(mode_word, slot_word, lo, hi);
    return (call_rfu_setRecvBuffer_result_rfu_resetRecvSlots){result.status, result.r2_out};
}

#define CPUSET_FIXED_SRC_HALF             0x01000000u /* SWI_CpuSet mode: 16-bit units, fixed source */
#define CPUSET_COUNT_MASK                 0x001FFFFFu /* SWI_CpuSet unit-count field */
#define RFU_SLOT_COUNT_rfu_resetRecvSlots 4u

/* Result registers the original leaves behind. */

/* Reset the RFU receive state: zero the control buffer and the receive buffer,
 * reset the slot tables, then arm each slot that is flagged as pending.
 * recvSize is in bytes; the control buffer gets recvSize/2 halfwords and the
 * receive buffer gets recvSize*2 halfwords (the original's CpuSet counts).
 * entryR8 is the r8 the caller passed in; the original restores it and leaves
 * it in r3 as a side effect of its pop. */
RfuResetRegs reset_recv_slots(u32 ctrlBuf, u32 recvBuf, u32 recvSize, u32 entryR8) {
    const u32 zero = 0;
    RfuResetRegs out;
    /* r2 is 0 after the table-clear loop, or the r2 returned by the last
     * rfu_setRecvBuffer call if one was made. */
    u32 lastR2 = 0;

    bios_cpu_set(&zero, ctrlBuf, ((recvSize >> 1) & CPUSET_COUNT_MASK) | CPUSET_FIXED_SRC_HALF);

    bios_cpu_set(&zero, recvBuf, ((recvSize << 1) & CPUSET_COUNT_MASK) | CPUSET_FIXED_SRC_HALF);

    call_rfu_clearSlotBuffer_rfu_resetRecvSlots(A_unk_200FFF0);
    call_rfu_clearSlotBuffer_rfu_resetRecvSlots(A_unk_200FE90);

    /* Mark the connection as active and publish the slot-enable bits. */
    ST8(A_uniConnectionState, 1);
    ST8(A_byte_2010290 + 2, (u8)((LD8(LD32(A_dword_2010CC0) + 2) << 1) | 1));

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
        if ((pendingMask & (2u << slot)) == 0) {
            continue;
        }

        call_rfu_clearSlot_rfu_resetRecvSlots(0xC, slot);
        u32 slotRecvBuf = recvBuf + slot * 4;
        call_rfu_setRecvBuffer_result_rfu_resetRecvSlots posted =
            call_rfu_setRecvBuffer_rfu_resetRecvSlots(0x20, slot, slotRecvBuf, recvSize);
        lastR2 = posted.r2_out;
        if ((u16)posted.status != 0) {
            ST16(A_eS200BC50 + 8, LD16(A_eS200BC50 + 8) | 0x80);
        }
    }

    ST16(A_eS200BC50 + 8, 0);

    out.r1 = A_eS200BC50; /* the original's last load before its exit */
    out.r2 = lastR2;
    out.r3 = entryR8; /* popped saved r8 lands in r3 */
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

/* ── rfu_tickLinkConnectionState_8146F90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r9, r10, r11, r12;
} call_rfu_stepConnectionStateMachine_81453F0_result;
/* register form: generated wrapper: rfu_stepConnectionStateMachine_81453F0 has no typed C interface yet */
static inline call_rfu_stepConnectionStateMachine_81453F0_result call_rfu_stepConnectionStateMachine_81453F0(
    u32 r0, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_stepConnectionStateMachine_81453F0);
    return (call_rfu_stepConnectionStateMachine_81453F0_result){R3, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r9, r10, r11, r12;
} call_rfu_REQ_disconnect_result_sub_8146F90;
/* register form: generated wrapper: rfu_REQ_disconnect has no typed C interface yet */
static inline call_rfu_REQ_disconnect_result_sub_8146F90 call_rfu_REQ_disconnect_sub_8146F90(u32 r0, u32 r7, u32 r8,
                                                                                             u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_disconnect);
    return (call_rfu_REQ_disconnect_result_sub_8146F90){R4, R5, R6, R9, R10, R11, R12};
}

typedef struct {
    u32 r3;
} call_rfu_waitREQComplete_result_sub_8146F90;
/* register form: generated wrapper: rfu_waitREQComplete has no typed C interface yet */
static inline call_rfu_waitREQComplete_result_sub_8146F90 call_rfu_waitREQComplete_sub_8146F90(void) {
    GUEST_CALL(rfu_waitREQComplete);
    return (call_rfu_waitREQComplete_result_sub_8146F90){R3};
}

typedef struct {
    u32 r4, r5, r6, r9, r10, r11, r12;
} call_rfu_sendLinkState_result_sub_8146F90;
/* register form: generated wrapper: rfu_sendLinkState has no typed C interface yet */
static inline call_rfu_sendLinkState_result_sub_8146F90 call_rfu_sendLinkState_sub_8146F90(u32 r0, u32 r7, u32 r8,
                                                                                           u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_sendLinkState);
    return (call_rfu_sendLinkState_result_sub_8146F90){R4, R5, R6, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r10, r11, r12;
} call_sub_81472F8_result;
/* register form: generated wrapper: rfu_dispatchSendDataState_81472F8 has no typed C interface yet */
static inline call_sub_81472F8_result call_sub_81472F8(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8,
                                                       u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(rfu_dispatchSendDataState_81472F8);
    return (call_sub_81472F8_result){R2, R3, R10, R11, R12};
}

typedef struct {
    u32 r1, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_sub_814713C_result;
/* register form: generated wrapper: rfu_checkSlotStatesAndAdvance_814713C has no typed C interface yet */
static inline call_sub_814713C_result call_sub_814713C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_checkSlotStatesAndAdvance_814713C);
    return (call_sub_814713C_result){R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

void set_eStruct200FE00_unk04_to_15h(void);
/* generated wrapper: eStruct200FE00_setUnk04To15h calls its typed function set_eStruct200FE00_unk04_to_15h directly (C values, no guest registers) */
static inline void call_eStruct200FE00_setUnk04To15h(void) {
    set_eStruct200FE00_unk04_to_15h();
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8;
    bool c, v;
} call_rfu_clearAllSlot_result_sub_8146F90;
/* register form: generated wrapper: rfu_clearAllSlot has no typed C interface yet */
static inline call_rfu_clearAllSlot_result_sub_8146F90 call_rfu_clearAllSlot_sub_8146F90(void) {
    GUEST_CALL(rfu_clearAllSlot);
    return (call_rfu_clearAllSlot_result_sub_8146F90){R2, R3, R4, R5, R6, R7, R8, CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 clear_rfu_conn_flag(void);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_rfu_clearConnFlag_result;
/* generated wrapper: rfu_clearConnFlag calls its typed function clear_rfu_conn_flag directly (C values, no guest registers) */
static inline call_rfu_clearConnFlag_result call_rfu_clearConnFlag(void) {
    u32 result = clear_rfu_conn_flag();
    return (call_rfu_clearConnFlag_result){result, result == 0, (s32)result < 0};
}

typedef struct {
    u32 r2, r10;
    bool c, v;
} call_rfu_updateConnState_result;
/* register form: generated wrapper: rfu_updateConnState has no typed C interface yet */
static inline call_rfu_updateConnState_result call_rfu_updateConnState(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                                                       u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_rfu_updateConnState_result){R2, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Bit of the link status halfword that makes the whole update a no-op. */
#define LINK_STATUS_HALT   0x80
#define LINK_STATUS_OFFSET 8

/* The status values that need extra work are offsets from this one in the jump table. */
#define LINK_STATUS_FIRST_CASE      9
#define LINK_STATUS_LAST_CASE_INDEX 0x37

/* Code addresses stored in the jump table for the statuses that do something. */
#define CASE_REPORT_CONNECTED 0x08147104
#define CASE_SET_UNK04        0x08147108
#define CASE_CLEAR_SLOTS      0x08147118
#define CASE_REPORT_CLEARED   0x08147122

/* (a, b) pairs whose addition produces the wanted carry and overflow flags. */
static const u32 sCarryOverflowOperands[4][2] = {
    {0, 0},                   /* C=0 V=0 */
    {0xFFFFFFFF, 1},          /* C=1 V=0 */
    {0x7FFFFFFF, 1},          /* C=0 V=1 */
    {0x80000000, 0x80000000}, /* C=1 V=1 */
};

/* Run one tick of the wireless link: step the connection state machine, service
 * pending disconnect / link-state requests, exchange data, then react to the
 * resulting link status. r4, r9, r11 and r12 are only handed on to the callees. */
LinkUpdateResult_sub_8146F90 update_wireless_link(u32 linkArg0, u32 linkArg1, u32 linkArg2, u32 r9, u32 r11, u32 r12) {
    LinkUpdateResult_sub_8146F90 result;
    u32 buffer = A_byte_200AF80;
    u8 *disconnectPending = &byte_2010340;
    u32 status = LD16(A_eS200BC50 + LINK_STATUS_OFFSET);
    u32 disconnectRequest, caseIndex;
    Rec_update_wireless_link_tableOffset *tableOffset;
    u32 target;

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
        call_rfu_stepConnectionStateMachine_81453F0(0, linkArg2, linkArg0, linkArg1, buffer, r9, r11, r12);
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

    u32 linkStateRequest = LD8((u32)(uintptr_t)dword_2010CC0);
    if (linkStateRequest == 1) {
        rfuLinkStateChangeFlag = linkStateRequest;
        call_rfu_sendLinkState_result_sub_8146F90 sent =
            call_rfu_sendLinkState_sub_8146F90(1, linkArg1, buffer, r9, r11, r12);
        r9 = sent.r9;
        r11 = sent.r11;
        r12 = sent.r12;
    }

    call_sub_81472F8_result first = call_sub_81472F8(buffer, linkArg0, linkArg2, (u32)(uintptr_t)disconnectPending,
                                                     linkArg2, linkArg0, linkArg1, buffer, r9, r11, r12);
    call_sub_814713C_result second = call_sub_814713C(buffer, linkArg1, first.r2, first.r3, first.r11, first.r12);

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
        call_rfu_updateConnState_result updated = call_rfu_updateConnState(
            target == CASE_REPORT_CONNECTED ? 1 : 0, second.r3, (u32)(uintptr_t)disconnectPending, linkArg2, linkArg0,
            linkArg1, buffer, second.r9, second.r11, second.r12);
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

/* rfu_tickLinkConnectionState_8146F90(r0, r1, r2 = link arguments) */
Next rfu_tickLinkConnectionState_8146F90(void) {
    /* the epilogue leaves the return address in r0 and the entry r8 in r3 */
    u32 returnAddress = LR, savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8;
    LinkUpdateResult_sub_8146F90 result = update_wireless_link(R0, R1, R2, R9, R11, R12);
    R0 = returnAddress, R1 = result.r1, R3 = savedR8;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8;
    SET_FLAGS_ADD(sCarryOverflowOperands[result.cvIndex][0], sCarryOverflowOperands[result.cvIndex][1]);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── rfu_checkSlotStatesAndAdvance_814713C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearSlot_result_sub_814713C;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_sub_814713C call_rfu_clearSlot_sub_814713C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_sub_814713C){R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

typedef struct {
    u32 r1, r10;
} call_t1StepSequence_result;
/* register form: generated wrapper: t1StepSequence has no typed C interface yet */
static inline call_t1StepSequence_result call_t1StepSequence(u32 r0, u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(t1StepSequence);
    return (call_t1StepSequence_result){R1, R10};
}

#define RFU_SLOT_COUNT_sub_814713C 4
#define SLOT_STATE_MASK_RESET      0x46 /* clear the slot and count it in the reset mask */
#define SLOT_STATE_FLAG_RESET      0x47 /* clear the slot and report 2 in the connection byte */
#define SLOT_STATE_FLAG_RESET2     0x48 /* same handling as 0x47 */
#define SLOT_CLEAR_REASON          8
#define RFU_LINK_CONST             2 /* slot i tests bit (2 << i); also the value reported to conn+1 */
#define STEP_CONN_DONE             1 /* value stored to conn+1 once every link is covered */

/* Registers the adapter writes back. */

rfu_scan_regs scan_rfu_slots_and_step(Rec_scan_rfu_slots_and_step_conn *conn, u32 base, u32 in_r2, u32 in_r3,
                                      u32 caller_r4, u32 caller_r6, u32 caller_r8, u32 caller_r9) {
    rfu_scan_regs out;
    u32 reset_mask = 0;
    u32 r2 = in_r2; /* scratch values, as the last callee left them */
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

        if ((byte_2010292 & slot_bit) == 0) {
            continue;
        }

        slot_ptr = G(Rec_scan_rfu_slots_and_step_slot_ptr, rfuConnectionSlots[slot]);
        state = slot_ptr->unk_34;
        if (state != SLOT_STATE_MASK_RESET && state != SLOT_STATE_FLAG_RESET && state != SLOT_STATE_FLAG_RESET2) {
            continue;
        }

        cleared = call_rfu_clearSlot_sub_814713C(SLOT_CLEAR_REASON, slot);
        r2 = cleared.r2;
        r3 = cleared.r3;

        if (state == SLOT_STATE_MASK_RESET) {
            reset_mask |= slot_bit;
        } else {
            conn->unk_01 = RFU_LINK_CONST;
        }
    }

    /* Every link flag must be covered; flag 0 is always added. */
    link_flags = byte_2010292;
    reset_mask = (reset_mask | 1u) & link_flags;
    if (reset_mask != link_flags) {
        return out;
    }

    conn->unk_01 = STEP_CONN_DONE;

    /* The step-table entry is selected by the byte at byte_2010328 (4 bytes each). */
    step = call_t1StepSequence(base + ((u32)byte_2010328 << 2), r2, r3,
                               RFU_SLOT_COUNT_sub_814713C, /* loop index left in r4 */
                               reset_mask, RFU_LINK_CONST, /* r8 */
                               base);
    out.r1 = step.r1;
    return out;
}

Next rfu_checkSlotStatesAndAdvance_814713C(void) {
    rfu_scan_regs regs = scan_rfu_slots_and_step(G(Rec_scan_rfu_slots_and_step_conn, R0), R1, R2, R3, R4, R6, R8, R9);
    R3 = regs.r3;
    R4 = regs.r4;
    R6 = regs.r6;
    R8 = regs.r8;
    R9 = regs.r9;
    RETURN_TO_CALLER();
}

/* ── rfu_requestSendData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r4, r6, r10, r12;
} call_rfu_NI_setSendData_result_rfu_requestSendData;
/* register form: generated wrapper: rfu_NI_setSendData has no typed C interface yet */
static inline call_rfu_NI_setSendData_result_rfu_requestSendData call_rfu_NI_setSendData_rfu_requestSendData(u32 r0,
                                                                                                             u32 r1,
                                                                                                             u32 r2,
                                                                                                             u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(rfu_NI_setSendData);
    return (call_rfu_NI_setSendData_result_rfu_requestSendData){R0, R2, R4, R6, R10, R12};
}

#define S200BC50_CONNECT_FLAGS_OFFSET 0x8  /* halfword with the connection bits */
#define CONNECT_FLAG_BIT              0x80 /* set once a send has been queued */
#define CONNECT_STATE_SENDING         0x83 /* uniConnectionState value after success */
#define SEND_REPORT_OK                4    /* report byte: send was queued */
#define SEND_REPORT_FAILED            2    /* report byte: send failed */

/* Queue a send of payload_len bytes from the slot named in byte_2010280 and record the
 * outcome in the report at report_addr. */
SendRequestOutcome request_send_data(Rec_request_send_data_report_addr *report_addr, u32 payload_len) {
    u32 slot = (u32)byte_2010280;
    u32 length_byte = (u8)(payload_len + 3);

    call_rfu_NI_setSendData_result_rfu_requestSendData sent =
        call_rfu_NI_setSendData_rfu_requestSendData(slot, length_byte, A_byte_20101E0, payload_len);
    u16 send_result = (u16)sent.r0;
    SendRequestOutcome outcome;

    if (send_result != 0) {
        /* Send queued: mark the report OK and set the connection bits. */
        report_addr->unk_00 = SEND_REPORT_OK;
        u16 connect_flags = LD16(A_eS200BC50 + S200BC50_CONNECT_FLAGS_OFFSET);
        ST16(A_eS200BC50 + S200BC50_CONNECT_FLAGS_OFFSET, connect_flags | CONNECT_FLAG_BIT);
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

Next rfu_requestSendData(void) {
    u32 entry_r4 = R4; /* the original pops r4 back to its entry value */
    SendRequestOutcome outcome = request_send_data(G(Rec_request_send_data_report_addr, R0), R1);
    R2 = outcome.r2_out;
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_processLinkClose ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
    bool c, v;
} call_rfu_clearSlot_result_rfu_processLinkClose;
/* register form: generated wrapper: rfu_clearSlot has no typed C interface yet */
static inline call_rfu_clearSlot_result_rfu_processLinkClose call_rfu_clearSlot_rfu_processLinkClose(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_clearSlot);
    return (call_rfu_clearSlot_result_rfu_processLinkClose){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

Table32Entry table32_entry_address(u32 index);
/* generated wrapper: getTableEntryPtr32_802D064 calls its typed function table32_entry_address directly (C values, no guest registers) */
static inline u32 call_getTableEntryPtr32_802D064(u32 index) {
    return (u32)(uintptr_t)table32_entry_address(index).entry;
}

typedef struct {
    u32 r2;
    bool z, n, c;
} call_rfu_setEntryFlagBit_result;
/* register form: generated wrapper: rfu_setEntryFlagBit has no typed C interface yet */
static inline call_rfu_setEntryFlagBit_result call_rfu_setEntryFlagBit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_setEntryFlagBit);
    return (call_rfu_setEntryFlagBit_result){R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG()};
}

/* Link states of a connection slot that this step handles. */
enum {
    LINK_STATE_CLOSE_CHECK = 0x26, /* clear the slot, then see whether it dropped cleanly */
    LINK_STATE_CLOSE = 0x27        /* just clear the slot */
};

/* Results written back to the caller's status byte. */
enum { LINK_CLOSE_FLAG_ENTRY = 3, LINK_CLOSE_DONE = 4 };

#define AFTER_CLEAR_CHECK_CALL 0x08147253u
#define AFTER_CLEAR_CLOSE_CALL 0x08147281u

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
LinkCloseResult process_link_close(Rec_process_link_close_statusOut *statusOut,
                                   Rec_process_link_close_request *request) {
    LinkCloseResult result;
    u32 slot = byte_2010328;
    u32 connection = (u32)(uintptr_t)rfuConnectionSlots[slot];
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
    LinkCloseResult result =
        process_link_close(G(Rec_process_link_close_statusOut, R0), G(Rec_process_link_close_request, R1));
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── rfu_refreshRecord20101E0_814728C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_sub_814728C(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

/* rfu_refreshRecord20101E0_814728C: clears the 12-byte link-state block at byte_20101E0, then, while the
 * link is up, copies the shared block into it for each slot whose bit is set in
 * byte_2010292. Finally bumps the counter byte if the link is up. */
enum {
    LINK_STATE_HALFWORDS = 6, /* the 12 bytes at byte_20101E0 */
    LINK_STATE_BYTES = 12,
    PLAYER_COUNT_MAX = 4,
    FIRST_SLOT_FLAG = 2, /* slot 0's bit in byte_2010292; later slots use the bits above it */
    CONNECTION_UP = 1
};

void refresh_link_slots(void) {
    const u16 zero = 0;
    u8 old_counter = byte_20101E0[0];

    bios_cpu_set(&zero, A_byte_20101E0, BIOS_FIXED_SOURCE | LINK_STATE_HALFWORDS);

    for (u32 slot = 0; slot < PLAYER_COUNT_MAX; slot++) {
        bool slot_flagged = (byte_2010292 & (FIRST_SLOT_FLAG << slot)) != 0;
        if (!slot_flagged || uniConnectionState != CONNECTION_UP) {
            continue;
        }
        call_CopyWords_sub_814728C(A_byte_200DD10, A_byte_20101E0, LINK_STATE_BYTES);
    }

    if (uniConnectionState == CONNECTION_UP) {
        byte_20101E0[0] = old_counter + 1;
    }
}

Next rfu_refreshRecord20101E0_814728C(void) {
    refresh_link_slots();
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchSendDataState_81472F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5;
} call_sub_814728C_result;
/* register form: generated wrapper: rfu_refreshRecord20101E0_814728C has no typed C interface yet */
static inline call_sub_814728C_result call_sub_814728C(void) {
    GUEST_CALL(rfu_refreshRecord20101E0_814728C);
    return (call_sub_814728C_result){R4, R5};
}

typedef struct {
    u32 r1, r2, r3, r6, r10, r12;
    bool z, n, c, v;
} call_rfu_requestSendData_result;
/* register form: generated wrapper: rfu_requestSendData has no typed C interface yet */
static inline call_rfu_requestSendData_result call_rfu_requestSendData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_requestSendData);
    return (call_rfu_requestSendData_result){
        R1, R2, R3, R6, R10, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r6, r7, r8, r9, r10;
    bool z, n, c, v;
} call_rfu_processLinkClose_result;
/* register form: generated wrapper: rfu_processLinkClose has no typed C interface yet */
static inline call_rfu_processLinkClose_result call_rfu_processLinkClose(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_processLinkClose);
    return (call_rfu_processLinkClose_result){
        R1, R2, R3, R6, R7, R8, R9, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* States of the link send/close sequence (byte 0 of the control block). */
enum {
    LINK_SEND_WAIT = 0,    /* wait until byte 2 is set, then start sending */
    LINK_SEND_REQUEST = 1, /* keep requesting the data send */
    LINK_SEND_CLOSE = 2,   /* process the link close */
    LINK_SEND_RESTART = 3, /* reset to LINK_SEND_WAIT and run it at once */
    LINK_SEND_IDLE = 4
};

/* Two addends whose ADDS produces the flags this step ends with. */

static FlagSum_sub_81472F8 flag_sum(u32 a, u32 b) {
    FlagSum_sub_81472F8 sum;
    sum.a = a;
    sum.b = b;
    return sum;
}

/* Express the flags left by a callee as an addition, so they can be handed back. */
static FlagSum_sub_81472F8 flag_sum_from(bool n, bool z, bool c, bool v) {
    if (v) {
        if (!c) {
            return flag_sum(0x7FFFFFFF, 1);
        }
        return flag_sum(0x80000000, z ? 0x80000000 : 0x80000001);
    }
    if (c) {
        if (z) {
            return flag_sum(1, 0xFFFFFFFF);
        }
        return flag_sum(n ? 0xFFFFFFFF : 2, 0xFFFFFFFF);
    }
    if (z) {
        return flag_sum(0, 0);
    }
    return flag_sum(n ? 0x80000000 : 1, 0);
}

/* register form: rfu_refreshRecord20101E0_814728C takes no arguments but hands r4/r5 back, so they must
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
LinkSendStep step_link_send(Rec_process_link_close_statusOut *control, u32 closeArg, u32 sendArg) {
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
        call_rfu_requestSendData_result sent = call_rfu_requestSendData(target, size);

        step.r1 = sent.r1;
        step.r3 = sent.r3;
        step.flags = flag_sum_from(sent.n, sent.z, sent.c, sent.v);
        break;
    }
    case LINK_SEND_CLOSE: {
        call_rfu_processLinkClose_result closed = call_rfu_processLinkClose((u32)(uintptr_t)control, closeArg);

        step.r1 = closed.r1;
        step.r3 = closed.r3;
        step.flags = flag_sum_from(closed.n, closed.z, closed.c, closed.v);
        break;
    }
    }
    return step;
}

/* rfu_dispatchSendDataState_81472F8(r0 = control block, r1 = close argument, r2 = send argument) */
Next rfu_dispatchSendDataState_81472F8(void) {
    u32 returnAddress = LR;
    LinkSendStep step = step_link_send(G(Rec_process_link_close_statusOut, R0), R1, R2);
    R0 = returnAddress; /* the original pops its return address into r0 */
    R1 = step.r1;
    R3 = step.r3;
    SET_FLAGS_ADD(step.flags.a, step.flags.b);
    RETURN_TO_CALLER();
}
