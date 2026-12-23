/*
 * asm02.c: readable functions of bn6f asm02.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── getChip8021DA8 ── */
/* getChip8021DA8: 08021AA4-08021AB4 THUMB, bn6f asm02.s:10
 * Returns &ChipDataArr_8021DA8[which_chip] (44-byte entries).
 * Outputs: r0 = entry address, r1 = array base, r2 = entry size,
 * and C/V from the final ADDS(offset, base). */

#define CHIP_DATA_STRIDE 44


ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip) {
    ChipDataPtr p;
    p.stride = CHIP_DATA_STRIDE;
    p.offset = which_chip * p.stride;
    p.base = A_ChipDataArr_8021DA8;
    p.addr = p.offset + p.base;
    return p;
}

/* getChip8021DA8(r0 = which_chip) -> r0 = &ChipDataArr[which_chip] */
Next getChip8021DA8(void) {
    ChipDataPtr found = chip_data_ptr_getChip8021DA8(R0);
    R0 = found.addr;
    R1 = found.base;
    R2 = found.stride;
    SET_FLAGS_ADD(found.offset, found.base);
    RETURN_TO_CALLER();
}

/* ── sChip_loadRecordIntoSlot_8021AB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R3 };
}

Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct { u32 low; u32 high; } call_split9BitsFromBitfield_8021AE0_result;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result call_split9BitsFromBitfield_8021AE0(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result){ result.low, result.high };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_pack_addChipByIdSetLibraryFlag_8021B2A_result;
/* register form: generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A has no typed C interface yet */
static inline call_pack_addChipByIdSetLibraryFlag_8021B2A_result call_pack_addChipByIdSetLibraryFlag_8021B2A(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(pack_addChipByIdSetLibraryFlag_8021B2A);
    return (call_pack_addChipByIdSetLibraryFlag_8021B2A_result){ R2, R3, R4, R5, R6, R7 };
}

/* Copy one chip record (0x3C bytes, from src) into the slot at slot_index in the
 * toolkit's chip table, then add each 9-bit chip ID in that record to the library
 * and set its library flag. Callee-saved registers r4, r6 and r7 are never written,
 * so they keep their entry values, as the original's pop restores them. */
#define CHIP_RECORD_SIZE 0x3C
#define CHIP_SET_LIBRARY_FLAG 1

void load_record_into_slot(u32 src, u32 slot_index, Toolkit *toolkit) {
    /* Each slot is one record; the table base lives in the toolkit struct. */
    u32 slot_addr = slot_index * CHIP_RECORD_SIZE
                  + toolkit->S_Chip_2002178_Ptr;

    call_CopyWords(src, slot_addr, CHIP_RECORD_SIZE);

    /* The record holds one packed 9-bit chip ID per halfword. */
    for (u32 offset = 0; offset < CHIP_RECORD_SIZE; offset += 2) {
        u32 bitfield = LD16(slot_addr + offset);
        call_split9BitsFromBitfield_8021AE0_result ids =
            call_split9BitsFromBitfield_8021AE0(bitfield);
        call_pack_addChipByIdSetLibraryFlag_8021B2A(ids.low, ids.high, CHIP_SET_LIBRARY_FLAG);
    }
}

/* sChip_loadRecordIntoSlot_8021AB4: r0 = src, r1 = slot index, r10 = toolkit base.
 * Outputs (r2, r4, r6, r7) are left as the last callee wrapper set them, so the
 * adapter writes no results. */
Next sChip_loadRecordIntoSlot_8021AB4(void) {
    load_record_into_slot(R0, R1, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── split9BitsFromBitfield_8021AE0 ── */
/* The original masks with the literal-pool word at .Mask9Bits. The .hword 0x01FF is
 * followed in memory by the next function's first halfword (0xB510, push {r4, lr}),
 * so the 32-bit ldr loads 0xB51001FF, not a clean 9-bit mask. The and therefore keeps
 * bits 28, 24, 20 and 16 of the input as well as bits 0-8, and the port keeps that. */
#define SPLIT9_LITERAL_POOL_MASK 0xB51001FFu

/* Low part: the masked bitfield. High part: the bitfield shifted right by 9. */

Bitfield9Split split9BitsFromBitfield(u32 bitfield) {
    Bitfield9Split parts;
    parts.high = bitfield >> 9;
    parts.low = bitfield & SPLIT9_LITERAL_POOL_MASK;
    return parts;
}

/* split9BitsFromBitfield_8021AE0(r0 = bitfield) -> r0 = masked low part, r1 = high part */
Next split9BitsFromBitfield_8021AE0(void) {
    Bitfield9Split parts = split9BitsFromBitfield(R0);
    R0 = parts.low;
    R1 = parts.high;
    RETURN_TO_CALLER();
}

/* ── GiveChips ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 packStatus, packOut4, packOut5, packOut6, packOut7; } call_encryption_applyPack_8006e70_result;
/* register form: generated wrapper: encryption_applyPack_8006e70 has no typed C interface yet */
static inline call_encryption_applyPack_8006e70_result call_encryption_applyPack_8006e70(u32 r0) {
    R0 = r0;
    GUEST_CALL(encryption_applyPack_8006e70);
    return (call_encryption_applyPack_8006e70_result){ R3, R4, R5, R6, R7 };
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

ChipCodeLookup lookup_chip_code_entry(Toolkit *toolkit, u32 chip_id, u32 search_code);
typedef struct { u8 *quantityOffset; u32 slotCode; } call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_result;
/* generated wrapper: getOffsetToQuantityOfChipCodeMaybe_8021c7c calls its typed function lookup_chip_code_entry directly (C values, no guest registers) */
static inline call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_result call_getOffsetToQuantityOfChipCodeMaybe_8021c7c(u32 chip_id, u32 search_code) {
    ChipCodeLookup result = lookup_chip_code_entry(&eToolkit, chip_id, search_code);
    return (call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_result){ result.entry_address, result.code_index };
}

ChipPackAddResult add_chips_to_chip_pack(u8 *chipCount, u32 amount);
/* generated wrapper: addChipsToChipPackOffset_8021b5a calls its typed function add_chips_to_chip_pack directly (C values, no guest registers) */
static inline u32 call_addChipsToChipPackOffset_8021b5a(u8 *chipCount, u32 amount) {
    return add_chips_to_chip_pack(chipCount, amount).status;
}

ChipPackUpdate store_chip_slot_and_decrement(u32 base, u32 index);
typedef struct { u32 unkField1; u32 unkField2; } call_setUnkFieldOfChipCodeInChipPack_81376b8_result;
/* generated wrapper: setUnkFieldOfChipCodeInChipPack_81376b8 calls its typed function store_chip_slot_and_decrement directly (C values, no guest registers) */
static inline call_setUnkFieldOfChipCodeInChipPack_81376b8_result call_setUnkFieldOfChipCodeInChipPack_81376b8(u32 base, u32 index) {
    ChipPackUpdate result = store_chip_slot_and_decrement(base, index);
    return (call_setUnkFieldOfChipCodeInChipPack_81376b8_result){ result.doubled_index, result.counter_addr };
}

/* GiveChips: 08021AEE-08021B2A THUMB, bn6f asm02.s:78.
 * Applies the chip pack, then, if count is nonzero, sets the chip's event flag,
 * finds its quantity slot in the pack for the code letter, adds `count` chips there,
 * and updates the slot's field.
 * Returns the number of chips added (0 when count is 0).
 */

/* Event flag number of the first chip; chip i uses this base plus i. */
enum { CHIP_EVENT_FLAG_BASE = 0x1E20 };


GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count) {
    GiveChipsResult out;
    call_encryption_applyPack_8006e70_result pack = call_encryption_applyPack_8006e70(chipIdx);

    /* Early-return path: nothing is given; the code letter and count come back unchanged. */
    out.chipsAdded = 0;
    out.entryField = codeLetter;
    out.countField = count;
    out.status = pack.packStatus;
    if (count == 0)
        return out;

    /* Set the chip's event flag. */
    call_SetEventFlag(CHIP_EVENT_FLAG_BASE + chipIdx);

    /* Locate the chip's quantity slot in the pack. */
    call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_result slot =
        call_getOffsetToQuantityOfChipCodeMaybe_8021c7c(chipIdx, codeLetter);
    u8 *quantityOffset = slot.quantityOffset;

    /* Add the chips at that slot; the outcome is the value the function returns. */
    u32 added = call_addChipsToChipPackOffset_8021b5a(quantityOffset, count);

    /* Update the slot's field using the slot code from the lookup. */
    call_setUnkFieldOfChipCodeInChipPack_81376b8_result unk =
        call_setUnkFieldOfChipCodeInChipPack_81376b8((u32)(uintptr_t)quantityOffset, slot.slotCode);

    out.chipsAdded = added;
    out.entryField = unk.unkField1;
    out.countField = unk.unkField2;
    out.status = added;
    return out;
}

/* GiveChips(chip index, code letter, count) -> chips added */
Next GiveChips(void) {
    GiveChipsResult res = give_chips_GiveChips(R0, R1, R2);
    R0 = res.chipsAdded;
    R1 = res.entryField;
    R2 = res.countField;
    R3 = res.status;
    RETURN_TO_CALLER();
}

/* ── pack_addChipByIdSetLibraryFlag_8021B2A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 status, aux_a, aux_b, aux_c, aux_d; } call_encryption_applyPack_8006e70_result_pack_addChipByIdSetLibraryFlag_8021B2A;
/* register form: generated wrapper: encryption_applyPack_8006e70 has no typed C interface yet */
static inline call_encryption_applyPack_8006e70_result_pack_addChipByIdSetLibraryFlag_8021B2A call_encryption_applyPack_8006e70_pack_addChipByIdSetLibraryFlag_8021B2A(u32 r0) {
    R0 = r0;
    GUEST_CALL(encryption_applyPack_8006e70);
    return (call_encryption_applyPack_8006e70_result_pack_addChipByIdSetLibraryFlag_8021B2A){ R3, R4, R5, R6, R7 };
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_pack_addChipByIdSetLibraryFlag_8021B2A(u32 flag) {
    story_flag_set(flag);
}

ChipCodeLookup lookup_chip_code_entry(Toolkit *toolkit, u32 chip_id, u32 search_code);
/* generated wrapper: getOffsetToQuantityOfChipCodeMaybe_8021c7c calls its typed function lookup_chip_code_entry directly (C values, no guest registers) */
static inline u8 *call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_pack_addChipByIdSetLibraryFlag_8021B2A(u32 chip_id, u32 search_code) {
    return lookup_chip_code_entry(&eToolkit, chip_id, search_code).entry_address;
}

ChipPackAddResult add_chips_to_chip_pack(u8 *chipCount, u32 amount);
typedef struct { u32 outcome; u32 result; } call_addChipsToChipPackOffset_8021b5a_result_pack_addChipByIdSetLibraryFlag_8021B2A;
/* generated wrapper: addChipsToChipPackOffset_8021b5a calls its typed function add_chips_to_chip_pack directly (C values, no guest registers) */
static inline call_addChipsToChipPackOffset_8021b5a_result_pack_addChipByIdSetLibraryFlag_8021B2A call_addChipsToChipPackOffset_8021b5a_pack_addChipByIdSetLibraryFlag_8021B2A(u8 *chipCount, u32 amount) {
    ChipPackAddResult result = add_chips_to_chip_pack(chipCount, amount);
    return (call_addChipsToChipPackOffset_8021b5a_result_pack_addChipByIdSetLibraryFlag_8021B2A){ result.value, result.status };
}

/* Library flags for chips start at this event flag, one per chip id. */
#define CHIP_LIBRARY_FLAG_BASE 0x1E20

/* Results of pack_addChipByIdSetLibraryFlag_8021B2A, handed back to the caller. */

/* Marks the chip as seen in the library, then adds `count` copies to the pack.
 * With count == 0 nothing is added and the result is 0. */
PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count) {
    PackAddResult out;
    call_encryption_applyPack_8006e70_result_pack_addChipByIdSetLibraryFlag_8021B2A pack = call_encryption_applyPack_8006e70_pack_addChipByIdSetLibraryFlag_8021B2A(chip_idx);

    if (count == 0) {
        /* Nothing to add: the search item and the count are passed back as they are,
         * and the status is the one the pack call left. */
        out.result = 0;
        out.outcome = search_item;
        out.count = count;
        out.status = pack.status;
        return out;
    }

    /* Set the library flag for this chip. */
    call_SetEventFlag_pack_addChipByIdSetLibraryFlag_8021B2A(CHIP_LIBRARY_FLAG_BASE + chip_idx);

    /* Find where this chip's entry lives in the pack, then add the chips there. */
    u8 *slot =
        call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_pack_addChipByIdSetLibraryFlag_8021B2A(chip_idx, search_item);
    call_addChipsToChipPackOffset_8021b5a_result_pack_addChipByIdSetLibraryFlag_8021B2A added =
        call_addChipsToChipPackOffset_8021b5a_pack_addChipByIdSetLibraryFlag_8021B2A(slot, count);

    out.result = added.result;
    out.outcome = added.outcome;
    out.count = count;
    out.status = added.result;
    return out;
}

/* pack_addChipByIdSetLibraryFlag_8021B2A: r0 = chip index, r1 = search item, r2 = count */
Next pack_addChipByIdSetLibraryFlag_8021B2A(void) {
    PackAddResult res = pack_add_chip_set_library_flag(R0, R1, R2);
    R0 = res.result;
    R1 = res.outcome;
    R2 = res.count;
    R3 = res.status;
    RETURN_TO_CALLER();
}

/* ── addChipsToChipPackOffset_8021b5a ── */
/* Chip pack counts are bytes capped at 99. */
#define CHIP_PACK_MAX 99

enum {
    CHIP_ADD_OK = 0,            /* added in full */
    CHIP_ADD_ALREADY_FULL = 1,  /* pack was already at the cap; nothing added */
    CHIP_ADD_CAPPED = 2         /* added, but clamped to the cap */
};


/* Adds `amount` chips to the chip pack count byte, clamped to CHIP_PACK_MAX.
 * The sum is compared as a signed value, as the original's signed branch does. */
ChipPackAddResult add_chips_to_chip_pack(u8 *chipCount, u32 amount) {
    ChipPackAddResult result;
    u32 count = *chipCount;
    u32 sum;

    if (count == CHIP_PACK_MAX) {
        result.value = count;
        result.status = CHIP_ADD_ALREADY_FULL;
    } else {
        sum = count + amount;
        if ((s32)sum <= CHIP_PACK_MAX) {
            result.value = sum;
            result.status = CHIP_ADD_OK;
        } else {
            result.value = CHIP_PACK_MAX;
            result.status = CHIP_ADD_CAPPED;
        }
    }

    *chipCount = result.value;
    return result;
}

/* addChipsToChipPackOffset_8021b5a(r0 = count address, r2 = amount) -> r1 = new count, r3 = status */
Next addChipsToChipPackOffset_8021b5a(void) {
    ChipPackAddResult result = add_chips_to_chip_pack(G(u8, R0), R2);
    R1 = result.value;
    R3 = result.status;
    RETURN_TO_CALLER();
}

/* ── pack_setChipQuantity ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void encryption_apply_pack_byte(u32 index);
/* generated wrapper: encryption_applyPack_8006e70 calls its typed function encryption_apply_pack_byte directly (C values, no guest registers) */
static inline void call_encryption_applyPack_8006e70_pack_setChipQuantity(u32 index) {
    encryption_apply_pack_byte(index);
}

ChipCodeLookup lookup_chip_code_entry(Toolkit *toolkit, u32 chip_id, u32 search_code);
/* generated wrapper: getOffsetToQuantityOfChipCodeMaybe_8021c7c calls its typed function lookup_chip_code_entry directly (C values, no guest registers) */
static inline u8 *call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_pack_setChipQuantity(u32 chip_id, u32 search_code) {
    return lookup_chip_code_entry(&eToolkit, chip_id, search_code).entry_address;
}

/* Apply pack encryption for nonzero quantities, then update the chip code's count. */
static u32 set_chip_quantity(u32 chipIndex, u32 chipCode, u32 quantity) {
    if (quantity != 0)
        call_encryption_applyPack_8006e70_pack_setChipQuantity(chipIndex);

    u8 *quantityAddr =
        call_getOffsetToQuantityOfChipCodeMaybe_8021c7c_pack_setChipQuantity(chipIndex, chipCode);
    *quantityAddr = quantity;
    return quantity;
}

Next pack_setChipQuantity(void) {
    R2 = set_chip_quantity(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── TakeChips ── */
/* Outcome codes TakeChips reports to its caller. */
enum TakeChipsStatus {
    TAKE_TAKEN      = 0, /* chips were removed (or exactly as many as owned) */
    TAKE_NONE_OWNED = 1, /* the owned count was already zero */
    TAKE_NOT_ENOUGH = 2  /* fewer owned than requested; nothing is taken */
};

/* Where a chip code's owned count lives, from the pack lookup. */
struct ChipCodeQuantity {
    u8 *owned_count; /* owned-count byte of this chip code in the pack stock */
    u32 empty_value; /* second value the lookup produces; TakeChips reports it
                        instead of a count once the count reaches zero */
};

/* Everything TakeChips leaves behind for its caller. */

ChipCodeLookup lookup_chip_code_entry(Toolkit *toolkit, u32 chip_id, u32 search_code);
/* generated wrapper: getOffsetToQuantityOfChipCodeMaybe_8021c7c calls its typed function lookup_chip_code_entry directly (C values, no guest registers) */
static inline struct ChipCodeQuantity call_find_chip_code_quantity(u32 chip_idx, u32 chip_code, u32 amount) {
    struct ChipCodeQuantity found;
    ChipCodeLookup result = lookup_chip_code_entry(&eToolkit, chip_idx, chip_code);
    found.owned_count = result.entry_address;
    found.empty_value = result.code_index;
    return found;
}

/* Remove `amount` copies of a chip from the pack. The owned count never drops
 * below zero: if fewer than `amount` are owned, the take is refused and the
 * count is left alone. When the count reaches zero, `empty_value` from the
 * lookup is reported instead of the count. */
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount) {
    struct ChipCodeQuantity found = call_find_chip_code_quantity(chip_idx, chip_code, amount);
    struct TakeChipsResult result;
    u32 count = *found.owned_count;
    u32 new_count;
    u32 status;

    if (count == 0) {
        status = TAKE_NONE_OWNED;
        new_count = 0;
    } else {
        status = TAKE_TAKEN;
        new_count = count - amount;
        if ((s32)count < (s32)amount) {
            /* would underflow: refuse the take, keep the current count */
            status = TAKE_NOT_ENOUGH;
            new_count = count;
        }
    }

    *found.owned_count = new_count;

    result.count = new_count != 0 ? new_count : found.empty_value;
    result.status = status;
    result.amount = amount;
    return result;
}

/* TakeChips(r0 = chip index, r1 = chip code, r2 = amount)
 * -> r0/r3 = status, r1 = new count (or the lookup's empty value), r2 kept intact */
Next TakeChips(void) {
    struct TakeChipsResult result = take_chips(R0, R1, R2);
    R0 = result.status;
    R1 = result.count;
    R2 = result.amount;
    R3 = result.status;
    RETURN_TO_CALLER();
}

/* ── GetChipCountOfCode ── */
/* register form: calls pack_hasChipOfCode_8006EA4 outside this file, which has no typed C interface yet */
static bool chip_code_is_valid(u32 chip_idx, u32 search_item) {
    R0 = chip_idx;
    R1 = search_item;
    GUEST_CALL(pack_hasChipOfCode_8006EA4);
    return ZERO_FLAG();          /* Z set ⇒ code is recognised; fall through to count path */
}

/* register form: calls getOffsetToQuantityOfChipCodeMaybe_8021c7c outside this file, which has no typed C interface yet */
static u8 *chip_code_quantity_addr(u32 chip_idx, u32 search_item, u32 off) {
    R0 = chip_idx;
    R1 = search_item;
    R2 = off;
    GUEST_CALL(getOffsetToQuantityOfChipCodeMaybe_8021c7c);
    return G(u8, R0);                   /* pointer to the quantity byte for this code */
}

/* Return the number of copies owned with this chip code. */
static u8 get_chip_count_of_code(u32 chip_id, u32 code, u32 quantity_offset) {
    if (!chip_code_is_valid(chip_id, code))
        return 0;

    const u8 *quantity = (const u8 *)(uintptr_t)chip_code_quantity_addr(chip_id, code, quantity_offset);
    return *quantity;
}

Next GetChipCountOfCode(void) {
    R0 = get_chip_count_of_code(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── GetTotalChipCount ── */
PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_pack_test_passes(u32 chip_id) {
    PackByteCheck result = check_pack_byte(chip_id);
    return (result.flag_result == 0);
}


/* Sum the 4 chip-count bytes for a given chip ID from the toolkit table. */
ChipSum compute_chip_count(u32 chip_id, Toolkit *toolkit) {
    if (!call_pack_test_passes(chip_id))
        return (ChipSum){0, 0};

    Rec_compute_chip_count_entry *base  = G(Rec_compute_chip_count_entry, toolkit->Unk2002230_Ptr);
    Rec_compute_chip_count_entry *entry = G(Rec_compute_chip_count_entry, (u32)(uintptr_t)base + chip_id * 12);  /* 12 bytes per chip entry */

    u32 b0 = entry->unk_00;
    u32 b1 = entry->unk_01;
    u32 b2 = entry->unk_02;
    u32 b3 = entry->unk_03;

    return (ChipSum){b0 + b1 + b2 + b3, b3};
}

/* GetTotalChipCount: returns the sum of 4 count bytes for chip_id = r0.
 * Calls encryption_testPack first; returns 0 if that test fails.
 * r1 ends with the 4th byte (success) or 0 (failure – unused by callers). */
Next GetTotalChipCount(void) {
    ChipSum res = compute_chip_count(R0, G(Toolkit, R10));
    R0 = res.count;
    R1 = res.last_byte;
    RETURN_TO_CALLER();
}

/* ── chatbox_countChipAcrossFolders ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5; bool z, n; } call_pack_hasChipOfCode_8006EA4_result;
/* register form: generated wrapper: pack_hasChipOfCode_8006EA4 has no typed C interface yet */
static inline call_pack_hasChipOfCode_8006EA4_result call_pack_hasChipOfCode_8006EA4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(pack_hasChipOfCode_8006EA4);
    return (call_pack_hasChipOfCode_8006EA4_result){ R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 count;      /* r0: number of matching chips */
    u32 folderBase; /* r3: base of the last folder scanned */
} ChipCountResult;

#define FOLDER_SLOT_BYTES 0x3C
#define CHIP_ID_MASK 0x1FF

/* Count the chips with the given ID and code across the folders, counting a slot
 * only when pack_hasChipOfCode reports Z set. Also returns the base address of the
 * last folder scanned, which the original leaves in r3. */
static ChipCountResult countChipAcrossFolders(u32 chipId, u32 chipCode, Toolkit *toolkit) {
    u32 folderCount = LD8((uintptr_t)toolkit->S2001c04_Ptr + 5);
    u32 folderIdx = 0;
    u32 count = 0;
    u32 folderBase;

    do {
        u32 chipsBase = toolkit->S_Chip_2002178_Ptr;
        u32 folderNum = unk_20018EC[folderIdx] >> 4;
        u32 offset;

        folderBase = folderNum * FOLDER_SLOT_BYTES + chipsBase;
        for (offset = 0; offset < FOLDER_SLOT_BYTES; offset += 2) {
            u32 entry = LD16(folderBase + offset);
            u32 entryId = entry & CHIP_ID_MASK;
            u32 entryCode = entry >> 9;
            if (chipId == entryId && chipCode == entryCode) {
                if (call_pack_hasChipOfCode_8006EA4(entryId, entryCode).z)
                    count++;
            }
        }
        folderIdx++;
        folderCount--;
    } while (folderCount != 0);

    ChipCountResult result;
    result.count = count;
    result.folderBase = folderBase;
    return result;
}

/* chatbox_countChipAcrossFolders(r0 = chip ID, r1 = chip code, r10 = toolkit) -> r0 count, r3 */
Next chatbox_countChipAcrossFolders(void) {
    u32 savedR1 = R1;
    ChipCountResult res = countChipAcrossFolders(R0, R1, G(Toolkit, R10));
    R0 = res.count;
    R3 = res.folderBase;
    R1 = savedR1;
    RETURN_TO_CALLER();
}

/* ── zeroFill_e2002230 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define ZERO_FILL_BYTES 0xF00u

/* Zero the toolkit's Unk2002230 buffer (ZERO_FILL_BYTES bytes). */
static void zero_toolkit_buffer(void) {
    u32 buffer = eToolkit.Unk2002230_Ptr;
    call_ZeroFillByWord(buffer, ZERO_FILL_BYTES);
}

/* zeroFill_e2002230(r10 = toolkit) -> no results */
Next zeroFill_e2002230(void) {
    zero_toolkit_buffer();
    RETURN_TO_CALLER();
}

/* ── getOffsetToQuantityOfChipCodeMaybe_8021c7c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Result of the chip-code lookup: the entry address, plus the values the
 * original leaves in r2 (chip id) and r3 (matched code index). */

/* Returns the index (0..3) of the first of the chip's four code slots that
 * holds search_code, or 0 if none match. */
static u32 find_chip_code_index(u8 *chip_data, u32 search_code) {
    for (u32 index = 0; index < 4; index++) {
        if (chip_data[index] == search_code)
            return index;
    }
    return 0;
}

/* Looks up the chip's data, finds the matching code slot, and returns the
 * address of that entry in the toolkit's 12-byte-per-chip table. */
ChipCodeLookup lookup_chip_code_entry(Toolkit *toolkit, u32 chip_id, u32 search_code) {
    ChipCodeLookup found;
    u8 *chip_data = call_getChip8021DA8(chip_id);
    u32 code_index = find_chip_code_index(chip_data, search_code);
    u32 table = toolkit->Unk2002230_Ptr;

    found.entry_address = G(u8, table + 12 * chip_id + code_index);
    found.chip_id = chip_id;
    found.code_index = code_index;
    return found;
}

/* getOffsetToQuantityOfChipCodeMaybe_8021c7c(r0 = chip id, r1 = search code,
 * r10 = toolkit) -> r0 = entry address, r2 = chip id, r3 = code index */
Next getOffsetToQuantityOfChipCodeMaybe_8021c7c(void) {
    ChipCodeLookup found = lookup_chip_code_entry(G(Toolkit, R10), R0, R1);
    R0 = (u32)(uintptr_t)found.entry_address;
    R2 = found.chip_id;
    R3 = found.code_index;
    RETURN_TO_CALLER();
}

/* ── battle_countValidChipSlots_8021CA8 ── */
#define NUM_CHIPS           0x140
#define SLOTS_PER_CHIP      4
#define CHIP_TABLE_STRIDE   0xC
#define CHIP_FLAGS_OFFSET   9
#define CHIP_TYPE_OFFSET    7
#define CHIP_EMPTY          0xFF
#define CHIP_FLAGS_EXCLUDE  0x20

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_get_chip_data(s32 chip_index) {
    return G(u8, chip_data_ptr_getChip8021DA8((u32)chip_index).addr);
}

PackByteCheck check_pack_byte(u32 index);
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline bool call_chip_pack_eligible(s32 chip_index) {
    PackByteCheck result = check_pack_byte((u32)chip_index);
    return (result.flag_result == 0);
}

/* Iterate all 320 chips; for each eligible one, sum the per-slot entry from the
 * toolkit chip-count table (stride 12). Also accumulate a type-2 subtotal,
 * but the original discards that (it lands in clobbered r1). Returns the grand total. */
static s32 count_valid_chip_slots(Toolkit *toolkit) {
    u32 chip_table_base = toolkit->Unk2002230_Ptr;
    s32 total = 0;
    s32 type2_total = 0;

    for (s32 idx = 0; idx < NUM_CHIPS; idx++) {
        u8 *chip = call_get_chip_data(idx);
        if (!call_chip_pack_eligible(idx))
            continue;

        for (s32 slot = 0; slot < SLOTS_PER_CHIP; slot++) {
            u8 slot_val = chip[slot];
            if (slot_val == CHIP_EMPTY)
                continue;
            if (chip[9] & CHIP_FLAGS_EXCLUDE)
                continue;

            u8 entry = *(u8 *)(chip_table_base + CHIP_TABLE_STRIDE * idx + slot);
            total += entry;
            if (chip[7] == 2)
                type2_total += entry;
        }
    }
    (void)type2_total;
    return total;
}

/* battle_countValidChipSlots_8021CA8(r10 = toolkit ptr) -> r0 = total chip-slot count */
Next battle_countValidChipSlots_8021CA8(void) {
    R0 = (u32)count_valid_chip_slots(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_ClearWorkBuffer_8021D08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fill_result; } call_ZeroFillByHalfword_result;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result call_ZeroFillByHalfword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result){ R2 };
}

/* Clears the battle work buffer at unk_203A0A0 (0x2E0 bytes) by zero-filling it
 * halfword by halfword. Returns the value the fill routine leaves behind. */
#define BATTLE_WORK_BUFFER_ADDR  A_unk_203A0A0
#define BATTLE_WORK_BUFFER_SIZE  0x2E0

static u32 clear_battle_work_buffer(void) {
    return call_ZeroFillByHalfword(BATTLE_WORK_BUFFER_ADDR, BATTLE_WORK_BUFFER_SIZE).fill_result;
}

/* battle_ClearWorkBuffer_8021D08(lr = return address) -> r2 */
Next battle_ClearWorkBuffer_8021D08(void) {
    R2 = clear_battle_work_buffer();
    RETURN_TO_CALLER();
}

/* ── incrementRecordCounterByte_8021D14 ── */
/* Counter bytes are 0x170 apart per record. A counter saturates at 0xFF.
 * The original sets its flags from CMP count, #0xFF (saturated) or
 * ADDS count, #1 (bumped). ADDS(flag_lhs, flag_rhs) reproduces both,
 * since CMP a, b has the same N/Z/C/V as ADDS a, -b. */
#define RECORD_TABLE_STRIDE 0x170
#define RECORD_COUNTER_MAX  0xFF

typedef struct {
    u32 new_count;  /* counter value after the call (r2) */
    u32 flag_lhs;   /* counter value before the call */
    u32 flag_rhs;   /* second ADDS operand for the N/Z/C/V flags */
} CounterBumpResult;

/* Increment the byte counter at table + record_index * 0x170 + counter_offset,
 * unless it is already saturated at 0xFF. */
static CounterBumpResult bump_record_counter(u32 record_index, u32 counter_offset) {
    u8 *counter_addr = G(u8, A_unk_203A0A0 + record_index * RECORD_TABLE_STRIDE + counter_offset);
    u32 count = *counter_addr;
    CounterBumpResult res;

    res.flag_lhs = count;
    if (count == RECORD_COUNTER_MAX) {
        /* Saturated: the original's CMP count, #0xFF gives the flags of ADDS count, -255 */
        res.new_count = count;
        res.flag_rhs = 0u - RECORD_COUNTER_MAX;
    } else {
        /* Bump: the original's ADDS count, #1 */
        res.new_count = count + 1;
        *counter_addr = res.new_count;
        res.flag_rhs = 1;
    }
    return res;
}

/* incrementRecordCounterByte_8021D14(r0 = record index, r1 = counter offset) -> r2 */
Next incrementRecordCounterByte_8021D14(void) {
    CounterBumpResult res = bump_record_counter(R0, R1);
    R2 = res.new_count;
    SET_FLAGS_ADD(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── getByteInStructArray ── */
static u8 get_struct_array_byte(u32 index, u32 byte_offset) {
    const u32 entry_size = 0x170;
    u8 *entry = &unk_203A0A0[index * entry_size];

    return entry[byte_offset];
}

Next getByteInStructArray(void) {
    R0 = get_struct_array_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_8021D36 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_sub_8021D36(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

typedef struct { u32 r3; } call_CopyWords_result_sub_8021D36;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_sub_8021D36 call_CopyWords_sub_8021D36(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_sub_8021D36){ R3 };
}

/* Clear the work buffer and initialize both pairs of text buffers. */
static void reset_text_buffers(void) {
    call_ZeroFillByHalfword_sub_8021D36(A_unk_2000AF0, 0x40);

    call_CopyWords_sub_8021D36(A_TextScriptJap8021D88, A_unk_2001184, 8);
    call_CopyWords_sub_8021D36(A_TextScriptJap8021D88, A_unk_200119C, 8);

    call_CopyWords_sub_8021D36(A_byte_8021D8A, A_byte_20007D6, 8);
    call_CopyWords_sub_8021D36(A_byte_8021D8A, A_byte_200083A, 8);
}

Next sub_8021D36(void) {
    reset_text_buffers();
    RETURN_TO_CALLER();
}
