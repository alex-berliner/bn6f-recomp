/*
 * overworld/folder_gifts.c
 * Gives and takes folders and gift chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── GiveFolder ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum { CHIP_COPIES_PER_ENTRY = 1 };

FolderSlotScan scan_folder_slots(u32 key);

u32 give_folder_to_slot(u32 folderId);
/* generated wrapper: takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C calls its typed function give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C directly (C values, no guest registers) */
static inline void call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(u32 folderId, u32 *last_value) {
    *last_value = give_folder_to_slot(folderId);
}

ChipRotation rotate_chip_slots(u32 record, u32 last_value);
/* generated wrapper: chipCycle_rotateSChipSlotsAndReapply_8137790 calls its typed function rotate_chip_slots directly (C values, no guest registers) */
static inline u32 call_sub_8137790(u32 record, u32 *last_value) {
    ChipRotation rotation = rotate_chip_slots(record, *last_value);
    *last_value = rotation.leftover;
    return rotation.rotated;
}

void load_record_into_slot(u32 src, u32 slot_index);
/* generated wrapper: sChip_loadRecordIntoSlot_8021AB4 calls its typed function load_record_into_slot directly (C values, no guest registers) */
static inline void call_sChip_loadRecordIntoSlot_8021AB4(u32 src, u32 slot_index, u32 *last_value) {
    load_record_into_slot(src, slot_index);
    *last_value = CHIP_COPIES_PER_ENTRY;
}

u32 write_folder_name_window(u32 folderIndex);
/* generated wrapper: folder_fillNameWindow_804A1D0 calls its typed function fill_folder_name_window directly (C values, no guest registers) */
static inline void call_sub_804A1D0(u32 folderName, u32 *last_value) {
    *last_value = write_folder_name_window(folderName);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

CurPETNaviInfo read_cur_pet_navi(void);

CopiedNaviStats copy_default_navi_stats(void);
/* generated wrapper: pet_copyNaviStatsToCurrent_8120BE4 calls its typed function copy_pet_navi_stats directly (C values, no guest registers) */
static inline void call_pet_copyNaviStatsToCurrent_8120BE4(u32 *last_value, u32 *last_entry) {
    CopiedNaviStats navi_stats = copy_default_navi_stats();
    *last_entry = (uintptr_t)navi_stats.last_entry;
    *last_value = navi_stats.last_value;
}

#define NO_FREE_FOLDER_SLOT   3 /* slot lookup result: every folder slot is taken */
#define LAST_REPLACE_CURSOR   3
#define FIRST_EXTRA_FOLDER_ID 0x22
#define FOLDER_INDEX_MASK     0xF /* part of the folder id that indexes the folder table and names */

/* layout as this function uses it: the next folder slot to overwrite */
typedef struct {
    u8 pad_00[5];
    u8 replaceCursor;
} FolderReplaceState;

/* Give the player a folder: pick a folder slot, load the folder's chips into it,
 * and refresh the current navi stats when needed.
 * last_value is set by the last of these calls: give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C, rotate_chip_slots, load_record_into_slot, fill_folder_name_window, copy_pet_navi_stats.
 * last_entry is set from the copy_default_navi_stats call; without one it is the game state from the PET navi lookup. */
void give_folder_with_last_value(u32 folder_id, u32 *last_value, u32 *last_entry) {
    u32 folder_data = FolderTable[(folder_id & FOLDER_INDEX_MASK)];
    u32 slot = scan_folder_slots(folder_id).slotIndex;
    bool replacing_slot = false;

    /* No free slot: overwrite the one at the replace cursor. */
    if (slot == NO_FREE_FOLDER_SLOT) {
        replacing_slot = true;
        slot = ((FolderReplaceState *)eToolkit.S2001c04_Ptr)->replaceCursor;
    }

    call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(folder_id, last_value);

    if (call_sub_8137790(folder_data, last_value) == 0) {
        call_sChip_loadRecordIntoSlot_8021AB4(folder_data, slot, last_value);
        if ((s32)folder_id >= FIRST_EXTRA_FOLDER_ID) {
            call_sub_804A1D0(folder_id & FOLDER_INDEX_MASK, last_value);
        }
    }

    /* Advance the replace cursor, stopping at its last value. */
    if (replacing_slot) {
        FolderReplaceState *replace_state = (FolderReplaceState *)eToolkit.S2001c04_Ptr;
        s32 next_cursor = replace_state->replaceCursor + 1;
        if (next_cursor <= LAST_REPLACE_CURSOR) {
            replace_state->replaceCursor = next_cursor;
        }
    }

    /* Copy the navi stats unless EVENT_163 is set and a non-zero PET navi is active. */
    EventFlagByte event_flag = story_flag_test_from_immediate(EVENT_163 >> 8, EVENT_163 & 0xFF);
    bool copy_stats = (event_flag.value & event_flag.mask) == 0;
    if (!copy_stats) {
        CurPETNaviInfo pet_navi = read_cur_pet_navi();
        *last_entry = pet_navi.game_state;
        copy_stats = pet_navi.navi == 0;
    }
    if (copy_stats) {
        call_pet_copyNaviStatsToCurrent_8120BE4(last_value, last_entry);
    }
}

/* The same for callers that do not need last_value. */
void give_folder(u32 folder_id) {
    u32 last_entry = 0;
    u32 last_value = 0;
    give_folder_with_last_value(folder_id, &last_value, &last_entry);
}

/* GiveFolder(r0 = folder id, r10 = toolkit); r4-r7 are preserved for the caller. */
Next GiveFolder(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    give_folder_with_last_value(R0, &R2, &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipCycle_rotateSChipSlotsAndReapply_8137790 ── */
void load_record_into_slot(u32 src, u32 slot_index);
/* generated wrapper: sChip_loadRecordIntoSlot_8021AB4 calls its typed function load_record_into_slot directly (C values, no guest registers) */
static inline void call_sChip_loadRecordIntoSlot_8021AB4_sub_8137790(u32 src, u32 slot_index) {
    load_record_into_slot(src, slot_index);
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_sub_8137790(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    CHIP_STATE_KIND_SHIFT = 4, /* the kind is the high nibble of the state byte */
    CHIP_STATE_KIND_ROTATE = 1,
    NEW_CHIP_SLOT = 1,     /* slot the caller's record is loaded into */
    SHIFTED_CHIP_SLOT = 2, /* slot that keeps the record previously in the new chip's slot */
    CHIP_RECORD_STRIDE = 0x3C,
    PET_STAT_INDEX = 0x2D,
    PET_STAT_TO_PROMOTE = 1,
    PET_STAT_PROMOTED = 2,
    LOADER_LEFTOVER = 1 /* third argument value left behind by loading the record */
};

/* Rotates the two saved chip state bytes. When the high nibble of the newer byte asks for it,
 * shifts the chip record in slot 1 to slot 2, loads the new record into slot 1 and
 * promotes PET stat 0x2D from 1 to 2. */
ChipRotation rotate_chip_slots(u32 record, u32 leftover) {
    ChipRotation out = {0, leftover};

    u32 state = byte_20018EE;
    if ((state >> CHIP_STATE_KIND_SHIFT) != CHIP_STATE_KIND_ROTATE) {
        return out;
    }
    out.rotated = 1;

    /* Swap the two state bytes. */
    u32 previous = byte_20018ED;
    byte_20018ED = state;
    byte_20018EE = previous;

    /* Copy chip record 1 over record 2 in the toolkit's chip table. */
    u32 chips = (uintptr_t)eToolkit.S_Chip_2002178_Ptr;
    copy_words_CopyWords(chips + NEW_CHIP_SLOT * CHIP_RECORD_STRIDE, chips + SHIFTED_CHIP_SLOT * CHIP_RECORD_STRIDE,
                         CHIP_RECORD_STRIDE);

    call_sChip_loadRecordIntoSlot_8021AB4_sub_8137790(record, NEW_CHIP_SLOT);
    out.leftover = LOADER_LEFTOVER;

    if (call_GetCurPETNaviStatsByte_sub_8137790(0, PET_STAT_INDEX) == PET_STAT_TO_PROMOTE) {
        store_cur_pet_navi_stats_byte(0, PET_STAT_INDEX, PET_STAT_PROMOTED);
        out.leftover = PET_STAT_PROMOTED;
    }

    return out;
}

/* Thin adapter: r0 = flag, r2 = leftover argument, r4/r6/r7 restored to their entry values. */
Next chipCycle_rotateSChipSlotsAndReapply_8137790(void) {
    u32 record = R4, saved_r6 = R6, saved_r7 = R7;
    ChipRotation res = rotate_chip_slots(record, R2);
    R0 = res.rotated;
    R2 = res.leftover;
    R4 = record;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── isFolderSlotInUse_81377EC ── */
/* Result of scanning the folder slot table: the matching slot index (0..2, or 3
 * if none matched), plus the high nibble of the last byte read. */

#define FOLDER_SLOT_COUNT     3
#define FOLDER_SLOT_NOT_FOUND 3

/* Looks for a slot whose high nibble equals the high nibble of key. */
FolderSlotScan scan_folder_slots(u32 key) {
    FolderSlotScan result;
    u32 keyNibble = key >> 4;
    u32 slot;
    u32 nibble = 0;

    for (slot = 0; slot < FOLDER_SLOT_COUNT; slot++) {
        nibble = unk_20018EC[slot] >> 4;
        if (keyNibble == nibble) {
            result.slotIndex = slot;
            result.lastNibble = nibble;
            return result;
        }
    }

    /* No match: the last byte read is from the final slot, so its nibble is still in nibble. */
    result.slotIndex = FOLDER_SLOT_NOT_FOUND;
    result.lastNibble = nibble;
    return result;
}

/* isFolderSlotInUse_81377EC(key) -> slot index, last nibble read */
Next isFolderSlotInUse_81377EC(void) {
    FolderSlotScan scan = scan_folder_slots(R0);
    R0 = scan.slotIndex;
    R2 = scan.lastNibble;
    RETURN_TO_CALLER();
}

/* ── clearChipGiftRecordAndTakeChipsSlot0_8137808 ── */
/* Size in bytes of the chip gift record at unk_20018EC. */
enum { CHIP_GIFT_RECORD_BYTES = 4 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_clearChipGiftRecordAndTakeChipsSlot0_8137808(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* The summary does not yet say what the two results hold, so they keep neutral names. */
void give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(u32 folderId);
/* generated wrapper: takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C calls its typed function give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C directly (C values, no guest registers) */
static inline void
call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_clearChipGiftRecordAndTakeChipsSlot0_8137808(
    u32 folderId) {
    give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(folderId);
}

/* clearChipGiftRecordAndTakeChipsSlot0_8137808 (0x08137808):
 * Zero the chip gift record at unk_20018EC, then run the
 * chip-take routine with argument 0. The callee's results are
 * left in place as the original leaves them; r4 is restored by the
 * original's pop, so it is not written here. */
void clear_chip_gift_record_and_take_slot0(void) {
    call_ZeroFillByByte_clearChipGiftRecordAndTakeChipsSlot0_8137808(unk_20018EC, CHIP_GIFT_RECORD_BYTES);
    call_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C_clearChipGiftRecordAndTakeChipsSlot0_8137808(0);
}

/* Entry point: no arguments, no results written by this adapter. */
Next clearChipGiftRecordAndTakeChipsSlot0_8137808(void) {
    clear_chip_gift_record_and_take_slot0();
    RETURN_TO_CALLER();
}

/* ── takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C ── */
FolderSlotScan scan_folder_slots(u32 key);
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);

Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct {
    u32 low;
    u32 high;
} call_split9BitsFromBitfield_8021AE0_result;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result call_split9BitsFromBitfield_8021AE0(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result){result.low, result.high};
}

enum {
    SLOT_NOT_IN_USE = 3,          /* the slot scan found no in-use entry for the folder */
    CHIP_TAKING_FOLDER_GROUP = 2, /* high nibble of folder ids that take their chips from the pack */
    FOLDER_CHIP_COUNT_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C = 30,
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[5];
    u8 SelectedFolderSlot;
} SelectedFolderRecord;

/* layout as this function uses it: one folder of packed chip id and code entries */
typedef struct {
    u16 Chips[FOLDER_CHIP_COUNT_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C];
} FolderChipList_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C;

/* Put a folder into its in-use slot, or into the selected slot if the scan finds none.
 * For the chip-taking group, one copy of each chip in that slot's folder leaves the chip pack first.
 * Returns the value left over from the last callee: the scan's last nibble, or the amount taken. */
u32 give_folder_to_slot(u32 folderId) {
    FolderSlotScan scan = scan_folder_slots(folderId);
    u32 slot = scan.slotIndex;
    u32 leftover = scan.lastNibble;

    if (slot == SLOT_NOT_IN_USE) {
        /* Use the selected folder slot. */
        slot = ((SelectedFolderRecord *)eToolkit.S2001c04_Ptr)->SelectedFolderSlot;
    } else if ((folderId >> 4) == CHIP_TAKING_FOLDER_GROUP) {
        /* Take one copy of each chip in the existing folder. */
        FolderChipList_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C *folder =
            (FolderChipList_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C *)eToolkit.S_Chip_2002178_Ptr +
            slot;

        for (u32 i = 0; i < FOLDER_CHIP_COUNT_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C; i++) {
            call_split9BitsFromBitfield_8021AE0_result chip = call_split9BitsFromBitfield_8021AE0(folder->Chips[i]);
            leftover = take_chips(chip.low, chip.high, 1).amount;
        }
    }

    unk_20018EC[slot] = folderId;
    return leftover;
}

void give_folder_takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(u32 folderId) {
    give_folder_to_slot(folderId);
}

Next takeChipsWhenGivingFolderIfFolderSlotInUseMaybe_813781C(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    R2 = give_folder_to_slot(R0);
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}
