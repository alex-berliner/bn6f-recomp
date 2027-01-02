/*
 * menu/chip_folder_data.c
 * Builds chip packs and folders, counts and checks their chips, and draws folder rows.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_buildChipPackFromFolderEntriesAltEntry ── */
u32 build_pack_from_folder(ChipIconListEntry *pack_base, ChipIconListEntry *pack_cursor, u16 *folder_cursor,
                           u16 *folder_start, u32 take_skip, Rec_unk_20343E0 *hit_list);

/* battle_buildChipPackFromFolderEntriesAltEntry(r0 = folder entries, r1 = pack, r2 = keep the chips in the pool,
 * r3 = hit list) -> r0 = 0, or 1 if a chip has no such code */
Next battle_buildChipPackFromFolderEntriesAltEntry(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChipIconListEntry *pack = G(ChipIconListEntry, R1);
    R0 = build_pack_from_folder(pack, pack, G(u16, R0), G(u16, R0), R2, G(Rec_unk_20343E0, R3));
    SET_FLAGS_NZ(R0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_buildChipPackFromFolderEntries_811FCB8 ── */
void battle_clear_buffer(u32 dst);
void zero_fill_by_eight_words(u32 dest, u32 size);
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
u32 pack_entry_slot_from_search_result(u32 search_result);
u32 chip_code_for(u32 which_chip);
void register_counter_hit(Rec_unk_20343E0 *counter_array, Rec_register_counter_hit_source *source);

enum {
    PACK_ENTRY_COUNT = 30,                                             /* entries in the chip pack */
    FOLDER_SLOT_ENTRIES = 30,                                          /* halfword entries in one folder slot */
    CHIP_CODE_COUNT_battle_buildChipPackFromFolderEntries_811FCB8 = 4, /* codes a chip can come in */
    HIT_LIST_BYTES = 0x78                                              /* 30 hit records */
};

/* Tally of one key, layout as this function uses it. */
typedef struct {
    u16 key;
    u16 count;
} PackHitRecord;

/* The chip data fields this function reads. */
typedef struct {
    u8 codes[CHIP_CODE_COUNT_battle_buildChipPackFromFolderEntries_811FCB8];
    u8 pad_04[2];
    u8 element;
    u8 pad_07[1];
    u8 unk_08;
    u8 pad_09[15];
    u16 unk_18;
    u8 pad_1A[2];
    u16 sortNumber;
} PackChipData;

/* The builder's saved arguments on the stack, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 *folderStart;
    ChipIconListEntry *packBase;
    u32 takeSkip;
    Rec_unk_20343E0 *hitList;
} PackBuildFrame;

/* True if one of the chip's four codes is `code`. */
static bool chip_has_code(const PackChipData *chip, u32 code) {
    for (u32 i = 0; i < CHIP_CODE_COUNT_battle_buildChipPackFromFolderEntries_811FCB8; i++) {
        if (chip->codes[i] == code) {
            return true;
        }
    }
    return false;
}

/* Builds the chip pack from one folder slot. Returns 1 when a folder entry is rejected
 * early (chip 0, or no matching chip code), otherwise 0. */
u32 build_pack_from_folder(ChipIconListEntry *pack_base, ChipIconListEntry *pack_cursor, u16 *folder_cursor,
                           u16 *folder_start, u32 take_skip, Rec_unk_20343E0 *hit_list) {
    u16 *folder_end = folder_start + FOLDER_SLOT_ENTRIES;

    battle_clear_buffer((uintptr_t)pack_cursor);
    zero_fill_by_eight_words((uintptr_t)hit_list, HIT_LIST_BYTES);

    /* First pass: one pack entry per folder entry. */
    do {
        Bitfield9Split folder_chip = split9BitsFromBitfield(*folder_cursor);
        u32 chip_index = folder_chip.low;
        u32 code = folder_chip.high;

        /* Mark this code in the pack's flag word, even if the entry is then rejected. */
        pack_cursor->CodeBits |= (chip_index << 7) | code;

        if (chip_index == 0) {
            return 1;
        }

        const PackChipData *chip = (const PackChipData *)chip_data_ptr_getChip8021DA8(chip_index).addr;
        if (!chip_has_code(chip, code)) {
            return 1;
        }

        /* Take the chip from the pool unless the caller asked us not to. */
        if (take_skip == 0) {
            take_chips(chip_index, code, 1);
        }

        u32 sort_number = chip->sortNumber;
        u32 key = (sort_number << 7) | code;
        pack_cursor->BySortNumber = (sort_number << 16) | key;
        pack_cursor->ByCode = (code << 16) | key;
        pack_cursor->ByUnk18 = (chip->unk_18 << 16) | key;

        u32 element_slot = pack_entry_slot_from_search_result(chip->element);
        pack_cursor->ByElement = (element_slot << 16) | key;
        pack_cursor->ByUnk08 = (chip->unk_08 << 16) | key;

        u32 category = chip_code_for(chip_index);
        pack_cursor->ByCategory = (category << 16) | key;
        pack_cursor->ByCount = (1u << 16) | key;

        register_counter_hit(hit_list, (Rec_register_counter_hit_source *)pack_cursor);
        pack_cursor++;
        folder_cursor++;
    } while (folder_cursor < folder_end);

    /* Second pass: put each entry's tally into the high half of its count word. */
    ChipIconListEntry *entry = pack_base;
    for (u32 n = 0; n < PACK_ENTRY_COUNT; n++) {
        PackHitRecord *record = (PackHitRecord *)hit_list;
        while (entry->ChipAndCode != record->key) {
            record++;
        }

        u32 count_high = record->count << 16;
        u32 key_low = entry->ByCount & 0xFFFF;
        entry->ByCount = count_high | key_low;

        entry++;
    }
    return 0;
}

/* Finds this slot's folder entries through the toolkit and builds the pack from them.
  */
u32 build_pack_for_slot(u32 slot, ChipIconListEntry *pack, u32 take_skip, Rec_unk_20343E0 *hit_list) {
    u16 *folder_start = (u16 *)eToolkit.S_Chip_2002178_Ptr + slot * FOLDER_SLOT_ENTRIES;
    return build_pack_from_folder(pack, pack, folder_start, folder_start, take_skip, hit_list);
}

/* Entry at loc_811FCD0: the caller has already set up the frame, so the saved
 * arguments are read from it. */
static u32 build_pack_from_frame(ChipIconListEntry *pack_cursor, u16 *folder_cursor, PackBuildFrame *frame) {
    u16 *folder_start = frame->folderStart;
    ChipIconListEntry *pack_base = frame->packBase;
    u32 take_skip = frame->takeSkip;
    Rec_unk_20343E0 *hit_list = frame->hitList;
    return build_pack_from_folder(pack_base, pack_cursor, folder_cursor, folder_start, take_skip, hit_list);
}

/* battle_buildChipPackFromFolderEntries_811FCB8(r0 = slot, r1 = pack, r2 = take_skip, r3 = hit_list) */
Next battle_buildChipPackFromFolderEntries_811FCB8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = build_pack_for_slot(R0, G(ChipIconListEntry, R1), R2, G(Rec_unk_20343E0, R3));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_811FCD0: r5 = pack cursor, r7 = folder cursor, frame already on the guest stack. */
Next loc_811FCD0(void) {
    /* register form: the saved arguments are read through SP */
    u32 result = build_pack_from_frame(G(ChipIconListEntry, R5), G(u16, R7), G(PackBuildFrame, SP));
    R0 = result;
    SET_FLAGS_NZ(result);
    /* register form: drop the 0x18-byte frame so the pop below reads the saved r4-r7, lr */
    SP += 0x18;
    RETURN_POP_FRAME(0xF0); /* pops r4-r7 and returns through lr */
}

/* ── sub_811FDB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct {
    u32 low;
    u32 high;
} call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8 call_split9BitsFromBitfield_8021AE0_sub_811FDB8(
    u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8){result.low, result.high};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_sub_811FDB8(u32 which_chip) {
    return ((u8 *)chip_data_ptr_getChip8021DA8(which_chip).addr);
}

struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips_sub_811FDB8(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

enum { FOLDER_CHIP_SLOTS_sub_811FDB8 = 30, CHIP_CODE_COUNT_sub_811FDB8 = 4 };

/* Folder state, layout as this function uses it: only the number of folders. */
typedef struct {
    u8 pad_00[5];
    u8 FolderCount;
} FolderStateRecord_sub_811FDB8;

/* One chip folder: each slot packs a chip ID and a chip code. */
typedef struct {
    u16 Chips[FOLDER_CHIP_SLOTS_sub_811FDB8];
} ChipFolderRecord_sub_811FDB8;

/* Take one copy of each chip in every folder except the selected one.
 * Return 1 at the first empty slot or invalid chip code, else 0. */
u32 take_chips_from_other_folders(u32 selectedFolder) {
    u32 folderCount = ((FolderStateRecord_sub_811FDB8 *)eToolkit.S2001c04_Ptr)->FolderCount;
    if (folderCount <= 1) {
        return 0;
    }

    ChipFolderRecord_sub_811FDB8 *folders = ((ChipFolderRecord_sub_811FDB8 *)eToolkit.S_Chip_2002178_Ptr);
    for (u32 folder = 0; folder < folderCount; folder++) {
        if (folder == selectedFolder) {
            continue;
        }

        for (u32 slot = 0; slot < FOLDER_CHIP_SLOTS_sub_811FDB8; slot++) {
            call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8 chip =
                call_split9BitsFromBitfield_8021AE0_sub_811FDB8(folders[folder].Chips[slot]);
            u32 chipId = chip.low;
            u32 code = chip.high;
            if (chipId == 0) {
                return 1;
            }

            /* The first bytes of the chip data list its valid codes. */
            u8 *chipData = call_getChip8021DA8_sub_811FDB8(chipId);
            u32 i;
            for (i = 0; i < CHIP_CODE_COUNT_sub_811FDB8; i++) {
                if (chipData[i] == code) {
                    break;
                }
            }
            if (i == CHIP_CODE_COUNT_sub_811FDB8) {
                return 1;
            }

            call_TakeChips_sub_811FDB8(chipId, code, 1);
        }
    }

    return 0;
}

Next sub_811FDB8(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    R0 = take_chips_from_other_folders(R0);
    R4 = savedR4;
    R7 = savedR7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_ClearBuffer_811FE34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Clear the battle buffer at dst: 0x3C0 bytes, zero-filled by ZeroFillByEightWords. */
#define BATTLE_BUFFER_CLEAR_SIZE 0x3C0

void battle_clear_buffer(u32 dst) {
    call_ZeroFillByEightWords(dst, BATTLE_BUFFER_CLEAR_SIZE);
}

/* battle_ClearBuffer_811FE34(r0 = buffer) */
Next battle_ClearBuffer_811FE34(void) {
    battle_clear_buffer(R0);
    RETURN_TO_CALLER();
}

/* ── registerHitCounter_811FE48 ── */
/* One tally of the hit counter list; layout as this function uses it. */
typedef struct {
    u16 id; /* 0 marks a free slot */
    u16 count;
} HitCounterSlot;

enum { HIT_COUNTER_SLOTS = 30 };

/* Record a hit in the 30-slot id -> count list. The slots are scanned in order: the first free one is
 * claimed for the new id with a count of 1, or the slot already holding the id has its count raised.
 * If the list is full and the id is not in it, nothing is recorded. */
void register_counter_hit(Rec_unk_20343E0 *counter_array, Rec_register_counter_hit_source *source) {
    HitCounterSlot *slots = (HitCounterSlot *)counter_array;
    u16 new_id = source->unk_1C;

    for (u32 i = 0; i < HIT_COUNTER_SLOTS; i++) {
        u16 slot_id = slots[i].id;
        if (slot_id == 0) {
            slots[i].id = new_id;
            slots[i].count = 1;
            return;
        }
        if (slot_id == new_id) {
            slots[i].count++;
            return;
        }
    }
}

Next registerHitCounter_811FE48(void) {
    register_counter_hit(G(Rec_unk_20343E0, R0), G(Rec_register_counter_hit_source, R5));
    RETURN_TO_CALLER();
}

/* ── buildChipSearchTable_811FE7C ── */
/* u16 table, layout as load_u16_from_table_entry reads it: the entries start 4 bytes in. */
typedef struct {
    u8 pad_00[4];
    u16 entries[];
} U16TableRecord;

void zero_fill_0xA000_words(u32 dst);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
ChipCodeLookup lookup_chip_code_entry(u32 chip_id, u32 search_code);
u32 load_u16_from_table_entry(U16TableRecord *table, u32 index);
u32 pack_entry_slot_from_search_result(u32 search_result);
u32 chip_code_for(u32 which_chip);

enum {
    SEARCH_FIRST_CHIP_ID = 1,
    SEARCH_LAST_CHIP_ID = 0x13A,
    SEARCH_FILTERED_CHIP_ID = 0x137,    /* left out of a filtered table */
    SEARCH_FILTERED_CHIP_CLASS = 2,     /* left out of a filtered table */
    SEARCH_FILTERED_EFFECT_FLAG = 0x20, /* left out of a filtered table */
    SEARCH_UNUSABLE_FLAG = 0x20,        /* never listed */
    SEARCH_CODE_SLOTS = 4,
    SEARCH_NO_CODE = 0xFF
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 codes[SEARCH_CODE_SLOTS];
    u8 pad_04[2];
    u8 element;
    u8 chip_class;
    u8 mb;
    u8 effect_flags;
    u8 pad_0A[12];
    u8 search_flags;
    u8 pad_17[1];
    u16 unk_18;
    u8 pad_1A[2];
    u16 sort_number;
} SearchChipFields;

/* Build the chip-search table: one entry for each listed chip code that is in the pack.
 * A non-zero filtered mode leaves out some more chips. Returns the number of entries written. */
u32 build_chip_search_table(ChipSearchEntry *table, u32 filtered) {
    ChipSearchEntry *entry = table;

    zero_fill_0xA000_words((uintptr_t)table);

    for (s32 chip_id = SEARCH_FIRST_CHIP_ID; chip_id <= SEARCH_LAST_CHIP_ID; chip_id++) {
        const SearchChipFields *chip = (const SearchChipFields *)chip_data_ptr_getChip8021DA8(chip_id).addr;

        if (filtered != 0) {
            if (chip_id == SEARCH_FILTERED_CHIP_ID) {
                continue;
            }
            if (chip->chip_class == SEARCH_FILTERED_CHIP_CLASS) {
                continue;
            }
            if (chip->effect_flags & SEARCH_FILTERED_EFFECT_FLAG) {
                continue;
            }
        }

        if (chip->search_flags & SEARCH_UNUSABLE_FLAG) {
            continue;
        }

        for (u32 slot = 0; slot < SEARCH_CODE_SLOTS; slot++) {
            u32 code = chip->codes[slot];
            if (code == SEARCH_NO_CODE) {
                continue;
            }

            ChipCodeLookup pack = lookup_chip_code_entry(chip_id, code);
            u32 quantity = *pack.entry_address;
            if (quantity == 0) {
                continue;
            }

            /* the halfword table is addressed from the quantity byte */
            u32 pack_value = load_u16_from_table_entry((U16TableRecord *)pack.entry_address, pack.code_index);

            /* the last word's key holds the chip id, all others the chip's sort number */
            u32 id_key = (chip_id << 7) | code;
            u32 key = (chip->sort_number << 7) | code;

            entry->by_pack_value = (pack_value << 16) | id_key;
            entry->by_number = (chip->sort_number << 16) | key;
            entry->by_code = (code << 16) | key;
            entry->by_unk_18 = (chip->unk_18 << 16) | key;
            entry->by_element = (pack_entry_slot_from_search_result(chip->element) << 16) | key;
            entry->by_mb = (chip->mb << 16) | key;
            entry->by_quantity = (quantity << 16) | key;
            entry->by_category = (chip_code_for(chip_id) << 16) | key;

            entry++;
        }
    }

    return entry - table;
}

/* buildChipSearchTable_811FE7C(r0 = dest buffer, r1 = mode) -> r0 = entry count */
Next buildChipSearchTable_811FE7C(void) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = build_chip_search_table(G(ChipSearchEntry, R0), R1);
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    RETURN_TO_CALLER();
}

/* ── battle_synthesizePackEntryFromChipSearchResult_811FF54 ── */
/* Maps a chip-search result index to a pack entry slot using the 12-byte table at byte_811FF60.
 * Returns the table byte, zero-extended. */
u32 pack_entry_slot_from_search_result(u32 search_result) {
    /* ROM byte table of pack entry slots, indexed by search result; */
    return byte_811FF60[search_result];
}

/* battle_synthesizePackEntryFromChipSearchResult_811FF54(r0 = search result index) -> r0 */
Next battle_synthesizePackEntryFromChipSearchResult_811FF54(void) {
    R0 = pack_entry_slot_from_search_result(R0);
    RETURN_TO_CALLER();
}

/* ── zeroFill_0xA000Words_811FF6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_zeroFill_0xA000Words_811FF6C(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Zero-fill 0xA000 words starting at dst, via ZeroFillByEightWords.
 * The original loads the count from the literal pool at byte_811FF78 (0x0000A000). */
#define ZERO_FILL_WORD_COUNT 0xA000u

void zero_fill_0xA000_words(u32 dst) {
    call_ZeroFillByEightWords_zeroFill_0xA000Words_811FF6C(dst, ZERO_FILL_WORD_COUNT);
}

/* zeroFill_0xA000Words_811FF6C(r0 = dst) -> nothing; clobbers r1 */
Next zeroFill_0xA000Words_811FF6C(void) {
    zero_fill_0xA000_words(R0);
    RETURN_TO_CALLER();
}

/* ── classifyChipElement_811FF80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_code_for_chip *call_getChip8021DA8_sub_811FF80(u32 which_chip) {
    return G(Rec_chip_code_for_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 chip_scale_or_raw(u32 chip_id);

#define CHIP_FLAG_PRIMARY   0x10  /* chip is in the primary class: code 1 */
#define CHIP_FLAG_SECONDARY 0x02  /* chip has the secondary class bit; clear means the no-secondary code */
#define CHIP_VALUE_LIMIT    0x3E7 /* values above this are rescaled */

enum {
    CHIP_CODE_NO_SECONDARY = 5 /* code of a chip in neither class */
};

/* Returns the code for a chip: 1 for primary-class chips, 5 for chips without
 * the secondary bit, otherwise the chip's 16-bit value, rescaled when it
 * exceeds CHIP_VALUE_LIMIT. */
u32 chip_code_for(u32 which_chip) {
    Rec_chip_code_for_chip *chip = call_getChip8021DA8_sub_811FF80(which_chip);
    u8 flags = chip->unk_09;

    if (flags & CHIP_FLAG_PRIMARY) {
        return 1;
    }
    if (!(flags & CHIP_FLAG_SECONDARY)) {
        return CHIP_CODE_NO_SECONDARY;
    }

    u32 value = chip->unk_1A;
    if (value <= CHIP_VALUE_LIMIT) {
        return value;
    }
    return chip_scale_or_raw(which_chip);
}

/* classifyChipElement_811FF80(r0 = which_chip) -> r0
 * The original pops r3 back to its entry value, but the callee clobbers r3
 * (it is caller-saved), so the adapter restores it from the entry value. */
Next classifyChipElement_811FF80(void) {
    u32 entry_r3 = R3;
    R0 = chip_code_for(R0);
    R3 = entry_r3;
    RETURN_TO_CALLER();
}

/* ── chip_giveFlaggedChipsAllCodes_811FFC0 ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
GiveChipsResult give_chips_keeping_status(u32 chipIdx, u32 codeLetter, u32 count, u32 priorStatus);

enum {
    CHIP_ID_FIRST = 1,
    CHIP_ID_END = 0x140,
    CHIP_ID_MAX_FLAGGED = 0x136, /* ids above this are never flagged */
    CHIP_FLAG_MASK = 0x60,       /* either bit of the flag byte selects the chip */
    CHIP_CODE_COUNT_chip_giveFlaggedChipsAllCodes_811FFC0 = 4,
    CHIP_CODE_NONE = 0xFF, /* empty code slot */
    GIFT_CHIP_COPIES = 90
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 codes[CHIP_CODE_COUNT_chip_giveFlaggedChipsAllCodes_811FFC0];
    u8 pad_04[5];
    u8 flags;
} GiftChipRecord;

static bool chip_is_flagged(const GiftChipRecord *chip, u32 chip_id) {
    if (chip_id > CHIP_ID_MAX_FLAGGED) {
        return false;
    }
    return (chip->flags & CHIP_FLAG_MASK) != 0;
}

/* Chip-table scan: for every flagged chip, give the player copies of it in each
 * of its codes, last code slot first.
 * Returns the last callee's third result (record size from the chip lookup, or
 * the count field from GiveChips). */
u32 give_chips_for_flagged_ids(u32 give_status) {
    u32 last_third_result = 0;
    for (u32 chip_id = CHIP_ID_FIRST; chip_id < CHIP_ID_END; chip_id++) {
        ChipDataPtr found = chip_data_ptr_getChip8021DA8(chip_id);
        const GiftChipRecord *chip = (const GiftChipRecord *)found.addr;
        last_third_result = found.stride;
        if (!chip_is_flagged(chip, chip_id)) {
            continue;
        }
        for (s32 slot = CHIP_CODE_COUNT_chip_giveFlaggedChipsAllCodes_811FFC0 - 1; slot >= 0; slot--) {
            u8 code = chip->codes[slot];
            if (code == CHIP_CODE_NONE) {
                continue;
            }
            GiveChipsResult given = give_chips_keeping_status(chip_id, code, GIFT_CHIP_COPIES, give_status);
            last_third_result = given.countField;
            give_status = given.status;
        }
    }
    return last_third_result;
}

/* chip_giveFlaggedChipsAllCodes_811FFC0: the original's push/pop keeps r4-r7 at their
 * entry values, so the adapter restores them. */
Next chip_giveFlaggedChipsAllCodes_811FFC0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = give_chips_for_flagged_ids(R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_fieldLockDispatch_8120018 ── */
void sort_entries_ascending(ChipSearchEntry *entries, s32 count, u32 key_index);
void sort_entries_descending(ChipSearchEntry *entries, s32 count, u32 key_index);

enum {
    SORT_BY_VALUE = 0,         /* smallest value first */
    SORT_BY_VALUE_REVERSED = 4 /* largest value first */
};

#define ENTRY_NUMBER_MASK 0xFFFFu     /* the low half of a sort word; the value is above it */
#define NO_NUMBER_MARK    0x7FFFFFFFu /* sorts after every real word */

/* One word of an entry: the (value << 16) | number that the list is sorted by. */
static u32 *sort_word(ChipSearchEntry *entry, u32 key_index) {
    return &entry->by_number + key_index;
}

/* Sort by value, smallest first; words without a number go to the end. */
static void sort_smallest_first(ChipSearchEntry *entries, u32 count, u32 key_index) {
    for (u32 i = 0; i < count; i++) {
        u32 *word = sort_word(&entries[i], key_index);
        if ((*word & ENTRY_NUMBER_MASK) == 0) {
            *word = NO_NUMBER_MARK;
        }
    }
    sort_entries_ascending(entries, count, key_index);
    /* FIXED BUG (docs/ORIGINAL_BUGS.md, 6): every row is looked at. The original loses the base address at the first
     * row without a mark (its bne skips restoring r0) and reads the other rows at wild addresses. */
    for (u32 i = 0; i < count; i++) {
        u32 *word = sort_word(&entries[i], key_index);
        if (*word == NO_NUMBER_MARK) {
            *word = 0;
        }
    }
}

static void invert_numbers(ChipSearchEntry *entries, u32 count, u32 key_index) {
    for (u32 i = 0; i < count; i++) {
        *sort_word(&entries[i], key_index) ^= ENTRY_NUMBER_MASK;
    }
}

/* Sort by value, largest first. The numbers are inverted meanwhile, so entries of one value keep their rising order. */
static void sort_largest_first(ChipSearchEntry *entries, u32 count, u32 key_index) {
    invert_numbers(entries, count, key_index);
    sort_entries_descending(entries, count, key_index);
    invert_numbers(entries, count, key_index);
}

/* Sort a chip list by the word at key_index. The result holds what the original's row loops leave. */
FieldLockResult field_lock_dispatch(ChipSearchEntry *entries, u32 count, u32 key_index, u32 order) {
    FieldLockResult left = {0, 0, -1};
    switch (order) {
    case SORT_BY_VALUE:
        sort_smallest_first(entries, count, key_index);
        left.sweepValue = byte_81200E0[SORT_BY_VALUE];
        break;
    case SORT_BY_VALUE_REVERSED:
        sort_largest_first(entries, count, key_index);
        left.sweepValue = *sort_word(&entries[0], key_index) & ~ENTRY_NUMBER_MASK;
        break;
    default: /* no such order in the table */
        break;
    }
    return left;
}

Next battle_fieldLockDispatch_8120018(void) {
    FieldLockResult res = field_lock_dispatch(G(ChipSearchEntry, R0), R1, R2, R3);
    R4 = res.sweepValue;
    R6 = res.sweepOffset;
    R7 = res.row;
    SET_FLAGS_NZ(res.row);
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectFighterNames_81200EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count);
typedef struct {
    u32 value;
    u32 value2;
} call_sub_81202B4_result;
/* generated wrapper: text_encodeStringToTileIndexPairs_81202B4 calls its typed function encode_string_table directly (C values, no guest registers) */
static inline call_sub_81202B4_result call_sub_81202B4_battle_drawChipSelectFighterNames_81200EC(u32 text, u32 id_out,
                                                                                                 u32 next_out, u32 base,
                                                                                                 u32 r5) {
    struct EncodeResult result = encode_string_table(G(u8, text), G(u16, id_out), G(u16, next_out), base, (s32)r5);
    return (call_sub_81202B4_result){id_out + (result.entries * sizeof(u16)),
                                     next_out + (result.entries * sizeof(u16))};
}

void word_fill_WordFill(u32 dest, u32 size, u32 value);
/* generated wrapper: WordFill calls its typed function word_fill_WordFill directly (C values, no guest registers) */
static inline void call_WordFill(u32 dest, u32 size, u32 value) {
    word_fill_WordFill(dest, size, value);
}

enum {
    NAME_TILE_ATTR_BASE = 0x200,
    NAME_LENGTH = 8,         /* character slots given to the text drawer */
    NAME_ROW_STRIDE = 0x10,  /* bytes between the two destination cursors */
    NAME_BLOCK_BYTES = 0x20, /* both rows of one name, cleared for an empty entry */
    /* Chip ids whose names come from RAM instead of the ROM text scripts. */
    CHIP_ID_RAM_NAME_A = 0x137,
    CHIP_ID_RAM_NAME_B = 0x139
};

/* One entry of the list being drawn, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u16 ChipWord; /* chip id in bits 7..15 */
    u8 pad_1E[2];
} ChipNameListRow_81200EC;

/* Address of the name string for a chip. */
static const u8 *chip_name_string(u32 chip_id) {
    if (chip_id == CHIP_ID_RAM_NAME_A) {
        return unk_2001186;
    }
    if (chip_id == CHIP_ID_RAM_NAME_B) {
        return unk_200119E;
    }

    /* Two text script banks of 256 names, each starting with a table of
     * 16-bit offsets to its strings. */
    u16 *script = off_8120178[chip_id >> 8];
    return (const u8 *)script + script[chip_id & 0xFF];
}

/* Draw the names for `count` consecutive entries (at least one is processed),
 * starting at entry `first_index` of the list. An entry with chip id 0 gets
 * its space cleared instead. */
void draw_chip_select_names(u32 first_index, ChipFolderEntry *list, u16 *dest, u32 palette, s32 count) {
    u32 tile_attr = (palette << 12) | NAME_TILE_ATTR_BASE;
    const ChipNameListRow_81200EC *entry = (const ChipNameListRow_81200EC *)list + first_index;
    u32 upper_dest = (uintptr_t)dest;
    u32 lower_dest = upper_dest + NAME_ROW_STRIDE;
    s32 i = 0;

    do {
        u32 chip_id = entry->ChipWord >> 7;

        if (chip_id != 0) {
            /* The text drawer hands back advanced destination cursors. */
            call_sub_81202B4_result next = call_sub_81202B4_battle_drawChipSelectFighterNames_81200EC(
                (uintptr_t)chip_name_string(chip_id), upper_dest, lower_dest, tile_attr, NAME_LENGTH);
            upper_dest = next.value;
            lower_dest = next.value2;
        } else {
            call_WordFill(upper_dest, NAME_BLOCK_BYTES, 0);
            upper_dest += NAME_ROW_STRIDE;
            lower_dest += NAME_ROW_STRIDE;
        }

        entry++;
        upper_dest += NAME_ROW_STRIDE;
        lower_dest += NAME_ROW_STRIDE;
        i++;
    } while (i < count);
}

/* battle_drawChipSelectFighterNames_81200EC(r0 = first index, r1 = list,
 *     r2 = destination, r3 = palette, r5 = count) */
Next battle_drawChipSelectFighterNames_81200EC(void) {
    /* register form: r4 and r5 are preserved for the caller, but the text
     * drawer's wrapper loads its own arguments into them. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_chip_select_names(R0, G(ChipFolderEntry, R1), G(u16, R2), R3, (s32)saved_r5);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chip_drawListNameRows_8120194 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void word_fill_WordFill(u32 dest, u32 size, u32 value);
/* generated wrapper: WordFill calls its typed function word_fill_WordFill directly (C values, no guest registers) */
static inline void call_WordFill_sub_8120194(u32 dest, u32 size, u32 value) {
    word_fill_WordFill(dest, size, value);
}

struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count);
typedef struct {
    u32 value;
    u32 value2;
} call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194;
/* generated wrapper: text_encodeStringToTileIndexPairs_81202B4 calls its typed function encode_string_table directly (C values, no guest registers) */
static inline call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194
call_text_encodeStringToTileIndexPairs_81202B4_sub_8120194(u32 text, u32 id_out, u32 next_out, u32 base, u32 r5) {
    struct EncodeResult result = encode_string_table(G(u8, text), G(u16, id_out), G(u16, next_out), base, (s32)r5);
    return (call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194){
        id_out + (result.entries * sizeof(u16)), next_out + (result.entries * sizeof(u16))};
}

/* One 0x20-byte chip list entry, layout as this function uses it: the top 9 bits of idField are the chip ID. */
typedef struct {
    u8 pad_00[0x1C];
    u16 idField;
    u8 pad_1E[2];
} ChipIdFieldEntry;

enum {
    CHIP_ENTRY_ID_SHIFT = 7,
    END_OF_LIST_SCRIPT_SLOT = 2, /* slot of the script table, after the two chip name scripts */
    END_OF_LIST_TEXT_ID = 0x31,  /* script entry drawn on the first empty row */
    CHIP_NAME_LENGTH = 8,
    NAME_TILE_BASE = 0x200,
    BOTTOM_ROW_OFFSET = 0x10, /* from a name's top tile indices to its bottom ones */
    NAME_ROW_BYTES = 0x20,    /* size cleared for an empty row */
    NAME_ROW_STEP = 0x10
};

/* Draw the names of `rowCount` chips from a chip list, starting at entry `firstEntry`.
 * The first empty entry gets the end-of-list text; any later empty rows are cleared.
 * tileDest is the graphics destination of the first row. */
void draw_chip_list_names(u32 firstEntry, Rec_word_2023FA0 *chipList, u32 tileDest, u32 palette, s32 rowCount) {
    u32 tileAttr = (palette << 12) | NAME_TILE_BASE;
    ChipIdFieldEntry *entry = (ChipIdFieldEntry *)chipList + firstEntry;
    u32 topDest = tileDest;
    u32 bottomDest = tileDest + BOTTOM_ROW_OFFSET;
    bool endTextDrawn = false;
    s32 row = 0;

    do {
        u32 chipId = entry->idField >> CHIP_ENTRY_ID_SHIFT;

        if (chipId == 0 && endTextDrawn) {
            /* blank out the rest of the list */
            call_WordFill_sub_8120194(topDest, NAME_ROW_BYTES, 0);
            topDest += NAME_ROW_STEP;
            bottomDest += NAME_ROW_STEP;
        } else {
            u16 *script;
            u32 textId;

            if (chipId == 0) {
                endTextDrawn = true;
                script = off_8120218[END_OF_LIST_SCRIPT_SLOT];
                textId = END_OF_LIST_TEXT_ID;
            } else {
                /* chip names are split into two scripts of 256 entries each */
                script = off_8120218[(chipId >> 8)];
                textId = chipId & 0xFF;
            }

            u32 text = (uintptr_t)script + script[textId];
            call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194 next =
                call_text_encodeStringToTileIndexPairs_81202B4_sub_8120194(text, topDest, bottomDest, tileAttr,
                                                                           CHIP_NAME_LENGTH);
            topDest = next.value;
            bottomDest = next.value2;
        }

        entry++;
        topDest += NAME_ROW_STEP;
        bottomDest += NAME_ROW_STEP;
        row++;
    } while (row < rowCount);
}

/* chip_drawListNameRows_8120194(r0 = first entry, r1 = chip list, r2 = tile destination, r3 = palette, r5 = row count)
 * r4 and r5 are loaded for the text encoder call, so they are saved and restored here,
 * as the original does with push/pop. */
Next chip_drawListNameRows_8120194(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    draw_chip_list_names(R0, G(Rec_word_2023FA0, R1), R2, R3, (s32)savedR5);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── chatbox_expandStringById ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count);
/* generated wrapper: text_encodeStringToTileIndexPairs_81202B4 calls its typed function encode_string_table directly (C values, no guest registers) */
static inline u32 call_text_encodeStringToTileIndexPairs_81202B4(u32 text, u32 id_out, u32 next_out, u32 base, u32 r5) {
    return encode_string_table(G(u8, text), G(u16, id_out), G(u16, next_out), base, (s32)r5).count;
}

/* chatbox_expandStringById: 08120228-08120280 THUMB, bn6f asm32.s:39460
 *
 * Looks up the text for a string id and encodes it into tile index pairs.
 * Id 0 selects one fixed string of eTextScript201BA20. Any other id selects a
 * chip-name table by its high byte and a string within it by its low byte.
 *
 * The original stores the tile flags and output address into a scratch area on
 * the stack before the call. Nothing reads those values back, and the callee
 * takes no stack arguments, so this port passes them as arguments and does not
 * reproduce the scratch stores.
 */

enum {
    FIXED_STRING_TABLE = 2,    /* eTextScript201BA20: its pointer follows the two chip-name tables */
    FIXED_STRING_INDEX = 0x31, /* string that id 0 stands for */
    CHATBOX_BASE_TILE = 0x200,
    PALETTE_BANK_SHIFT = 12,
    TILE_SLOT_COUNT = 8,          /* tile index pairs encoded per string */
    SECOND_TILE_IDS_OFFSET = 0x10 /* bytes from the first tile index array to the second */
};

/* Address of the text bytes for string_id: a table's start plus the halfword offset stored at the string's index. */
static u32 chatbox_string_address(u32 string_id) {
    u16 *table;
    u32 index;

    if (string_id == 0) {
        table = off_8120270[FIXED_STRING_TABLE];
        index = FIXED_STRING_INDEX;
    } else {
        table = off_8120270[(string_id >> 8)]; /* TextScriptChipNames0/1 */
        index = string_id & 0xFF;
    }
    return (uintptr_t)table + table[index];
}

/* Encodes the string into the chatbox's two tile index arrays, starting at tile_ids.
 * palette selects the tile palette bank. Returns the encoder's result. */
u32 chatbox_encode_string(u32 string_id, u32 tile_ids, u32 palette) {
    u32 tile_flags = (palette << PALETTE_BANK_SHIFT) | CHATBOX_BASE_TILE;
    u32 text = chatbox_string_address(string_id);
    return call_text_encodeStringToTileIndexPairs_81202B4(text, tile_ids, tile_ids + SECOND_TILE_IDS_OFFSET, tile_flags,
                                                          TILE_SLOT_COUNT);
}

/* chatbox_expandStringById(r2 = tile index buffer, r3 = palette, r4 = string id) -> r0 */
Next chatbox_expandStringById(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = chatbox_encode_string(R4, R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_renderIndexedText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count);
/* generated wrapper: text_encodeStringToTileIndexPairs_81202B4 calls its typed function encode_string_table directly (C values, no guest registers) */
static inline u32 call_text_encodeStringToTileIndexPairs_81202B4_t3_renderIndexedText(u32 text, u32 id_out,
                                                                                      u32 next_out, u32 base, u32 r5) {
    return encode_string_table(G(u8, text), G(u16, id_out), G(u16, next_out), base, (s32)r5).count;
}

/* t3_renderIndexedText (0x08120280): look up a text string by index and
 * encode it into tile index pairs for a row of text. The encoder call
 * overwrites two preserved registers, so the adapter saves them on entry and
 * writes them back before returning. */

enum {
    FONT_BASE_TILE = 0x200,     /* first tile of the encoded text */
    TILE_PALETTE_SHIFT = 12,    /* palette bits of a tile map entry */
    TEXT_SLOT_COUNT = 8,        /* slot count given to the encoder */
    NEXT_TILE_IDS_OFFSET = 0x10 /* bytes from the first output array to the second */
};

/* Typed core: returns the encoder's result. */
u32 render_indexed_text(u32 tile_ids_addr, u32 palette, u32 string_index) {
    /* Halfword offsets from the start of the table locate each string. */
    const u16 *table_base = TextScript873EA50;
    u32 string_addr = (uintptr_t)table_base + table_base[string_index];

    u32 tile_base = (palette << TILE_PALETTE_SHIFT) | FONT_BASE_TILE;
    u32 next_tile_ids_addr = tile_ids_addr + NEXT_TILE_IDS_OFFSET;

    return call_text_encodeStringToTileIndexPairs_81202B4_t3_renderIndexedText(
        string_addr, tile_ids_addr, next_tile_ids_addr, tile_base, TEXT_SLOT_COUNT);
}

/* t3_renderIndexedText(r2 = tile id arrays, r3 = palette, r4 = string index) -> r0; r4 and r5 preserved */
Next t3_renderIndexedText(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R0 = render_indexed_text(R2, R3, R4);
    R4 = saved_r4; /* the encoder call overwrote r4 and r5 */
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── text_encodeStringToTileIndexPairs_81202B4 ── */
/* Byte codes used by the string encoder. */
#define TEXT_END_MIN   0xE6 /* a byte >= this ends the string */
#define TEXT_SKIP_CODE 0xE5 /* ignored: produces no entry */
#define TEXT_WIDE_LEAD 0xE4 /* two-byte code: lead byte + next byte */

/* Writes one 16-bit tile index per code into the id table (index = base + 2 * code)
 * and index + 1 into the next table, then pads both tables with zeros up to
 * slot_count entries. Returns the number of codes written (before padding) and
 * the total number of entries each table advanced by. */
struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count) {
    s32 written = 0;
    u32 entries = 0;

    for (;;) {
        u8 byte = *text;
        if (byte >= TEXT_END_MIN) {
            break;
        }

        if (byte != TEXT_SKIP_CODE) {
            u32 code = byte;
            if (byte == TEXT_WIDE_LEAD) {
                /* The original reads the next byte without advancing the cursor,
                 * so this reads the same byte again. Kept as is. */
                code = byte | (*text << 8);
            }
            u32 index = base + (code << 1);
            *id_out++ = index;
            *next_out++ = index + 1;
            entries++;
            written++;
        }
        text++;
    }

    /* Pad the remaining slots with zero entries. */
    for (s32 slot = written; slot < slot_count; slot++) {
        *id_out++ = 0;
        *next_out++ = 0;
        entries++;
    }

    struct EncodeResult result;
    result.count = written;
    result.entries = entries;
    return result;
}

/* text_encodeStringToTileIndexPairs_81202B4(r0 = text, r2 = id_out, r3 = next_out, r4 = base, r5 = slot_count) -> r0, r2, r3.
 * The original's pop restores r6, so R6 is left as the caller had it. */
Next text_encodeStringToTileIndexPairs_81202B4(void) {
    struct EncodeResult out = encode_string_table(G(u8, R0), G(u16, R2), G(u16, R3), R4, (s32)R5);
    R0 = out.count;
    R2 += out.entries * sizeof(u16);
    R3 += out.entries * sizeof(u16);
    RETURN_TO_CALLER();
}

/* ── chatbox_initFolderNameDisplayBuffer_81202FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count);
/* generated wrapper: text_encodeStringToTileIndexPairs_81202B4 calls its typed function encode_string_table directly (C values, no guest registers) */
static inline void call_sub_81202B4_chatbox_initFolderNameDisplayBuffer_81202FC(u32 text, u16 *id_out, u16 *next_out,
                                                                                u32 base, u32 r5) {
    encode_string_table(G(u8, text), id_out, next_out, base, (s32)r5);
}

enum { FOLDER_NAME_TILE_BASE = 0x200 };

void init_folder_name_display_buffer(u32 folderIndex, u16 *bufferBase, u32 paletteBank, u32 rowWidth, u32 rowStride) {
    u32 blankTile = (paletteBank << 12) | FOLDER_NAME_TILE_BASE;
    u16 *backRow = bufferBase;
    u16 *frontRow = bufferBase + rowStride;
    u32 remaining = rowWidth;

    /* Fill both rows with blank tiles, always writing at least one pair. */
    do {
        *backRow++ = blankTile;
        *frontRow++ = blankTile;
    } while ((s32)remaining-- > 1);

    /* Expand the folder name into the remaining slots of both rows. */
    u32 nameAddr = A_TextScriptFolderNames + TextScriptFolderNames[folderIndex];
    call_sub_81202B4_chatbox_initFolderNameDisplayBuffer_81202FC(nameAddr, backRow, frontRow, blankTile,
                                                                 rowStride - rowWidth);
}

/* chatbox_initFolderNameDisplayBuffer_81202FC: r0 = folder index, r1 = buffer base,
 * r2 = palette bank, r3 = row width, r4 = row stride. */
Next chatbox_initFolderNameDisplayBuffer_81202FC(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    init_folder_name_display_buffer(R0, G(u16, R1), R2, R3, entryR4);
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── chatbox_fillBlankRowsAndExpandText_8120348 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *lookup_table_entry(u32 index);
/* generated wrapper: chatbox_getTextScriptPointerByIndex_804A24C calls its typed function lookup_table_entry directly (C values, no guest registers) */
static inline u32 call_chatbox_getTextScriptPointerByIndex_804A24C(u32 index) {
    return (u32)(uintptr_t)lookup_table_entry(index);
}

struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count);
/* generated wrapper: text_encodeStringToTileIndexPairs_81202B4 calls its typed function encode_string_table directly (C values, no guest registers) */
static inline void call_sub_81202B4(u32 text, u16 *id_out, u16 *next_out, u32 base, u32 count) {
    encode_string_table(G(u8, text), id_out, next_out, base, (s32)count);
}

/* Tile index of the blank text-box tile; the palette goes into the bits above it. */
enum {
    BLANK_TILE_INDEX = 0x200,
};

/* Fills two parallel halfword runs with the blank tile word, then encodes the
 * leftover text. chatbox_index selects the text script, base is the first
 * destination run, tile supplies the palette, start is the length of the first
 * run and count sets where the second run begins (count halfwords after base). */
void fill_text_rows_and_notify(u32 chatbox_index, u16 *base, u32 tile, s32 start, s32 count) {
    u32 fill_value = (tile << 12) | BLANK_TILE_INDEX; /* packed tilemap word */
    u16 *first_run = base;
    u16 *second_run = base + count;
    s32 remaining = start;

    /* Write the word to both runs. The loop always runs once, then continues
     * while the old remaining count is greater than 1. */
    do {
        *first_run = fill_value;
        *second_run = fill_value;
        first_run++;
        second_run++;
    } while (remaining-- > 1);

    {
        u32 text = call_chatbox_getTextScriptPointerByIndex_804A24C(chatbox_index);
        call_sub_81202B4(text, first_run, second_run, fill_value, count - start);
    }
}

/* chatbox_fillBlankRowsAndExpandText_8120348(r0..r4) -> r7 preserved, r4-r6 preserved.
 * The callees clobber r4-r7, and the original restores them from its frame
 * with pop {r4-r7,pc}. C has no way to keep a callee's clobbered guest
 * registers from leaking out, so the adapter restores the entry values. */
Next chatbox_fillBlankRowsAndExpandText_8120348(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    fill_text_rows_and_notify(R0, G(u16, R1), R2, (s32)R3, (s32)R4);
    /* register form: restore r4-r7 after callees clobber them (original's pop) */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_loadFolderChipGfx_8120390 ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_copy_words(u32 src, u32 dest, u32 byte_size) {
    copy_words_CopyWords(src, dest, byte_size);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_load_folder_chip_gfx_chip *call_get_chip_data_sub_8120390(s32 chip_id) {
    return G(Rec_load_folder_chip_gfx_chip, chip_data_ptr_getChip8021DA8((u32)chip_id).addr);
}

GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
/* generated wrapper: QueueWordAlignedGFXTransfer calls its typed function queue_gfx_transfer_QueueWordAlignedGFXTransfer directly (C values, no guest registers) */
static inline void call_queue_gfx_transfer_sub_8120390(u32 src, u32 dest, u32 byte_size) {
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(src, dest, byte_size, 3);
}

enum {
    FOLDER_RECORD_SIZE = 0x38,                          /* bytes copied from the template record */
    CHIP_ID_SHIFT_battle_loadFolderChipGfx_8120390 = 7, /* the chip ID sits above the entry's flag bits */
    CHIP_IMAGE_SIZE = 0x80                              /* bytes of one chip's graphics */
};

/* Load battle-chip graphics for a run of folder entries.
 *
 * First copies the template record over `dest`. Then, for each of `count`
 * folder entries starting at entry `first_entry` of `entry_array`:
 *   - if the entry names a chip, queues that chip's image into the next
 *     GFX slot;
 *   - otherwise clears the entry's two output words.
 *
 * The GFX slot and the output words advance with every entry. */
void load_folder_chip_gfx(u32 first_entry, ChipFolderEntry *entry_array, FolderChipSlot *dest, u32 template_src,
                          u32 gfx_slots, s32 count) {
    call_copy_words(template_src, (uintptr_t)dest, FOLDER_RECORD_SIZE);

    ChipFolderEntry *entry = entry_array + first_entry;
    FolderChipSlot *slot = dest;
    u32 gfx = gfx_slots;

    for (s32 i = 0; i < count; i++) {
        u32 chip_id = entry->PackedChipId >> CHIP_ID_SHIFT_battle_loadFolderChipGfx_8120390;
        if (chip_id != 0) {
            Rec_load_folder_chip_gfx_chip *chip = call_get_chip_data_sub_8120390(chip_id);
            call_queue_gfx_transfer_sub_8120390(chip->unk_20, gfx, CHIP_IMAGE_SIZE);
        } else {
            slot->unk_00 = 0;
            slot->unk_04 = 0;
        }
        entry++;
        gfx += CHIP_IMAGE_SIZE;
        slot++;
    }
}

/* battle_loadFolderChipGfx_8120390(r0 = first entry index, r1 = entry array, r2 = dest record,
 *              r3 = template source, r4 = GFX slot base, r5 = entry count)
 * The original pushes/pops r4-r7, so r6/r7 (listed as outputs) simply keep
 * their entry values; the typed function never touches them. */
Next battle_loadFolderChipGfx_8120390(void) {
    load_folder_chip_gfx(R0, G(ChipFolderEntry, R1), G(FolderChipSlot, R2), R3, R4, (s32)R5);
    RETURN_TO_CALLER();
}

/* ── battle_buildChipFolderOamPack_81203E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline ChipRecord *call_getChip8021DA8(u32 which_chip) {
    return chip_data_ptr_getChip8021DA8(which_chip).addr;
}

u32 pack_entry_slot_from_search_result(u32 search_result);
/* generated wrapper: battle_synthesizePackEntryFromChipSearchResult_811FF54 calls its typed function pack_entry_slot_from_search_result directly (C values, no guest registers) */
static inline u32 call_sub_811FF54(u32 search_result) {
    return pack_entry_slot_from_search_result(search_result);
}

enum {
    CHIP_LIST_SIZE = 0x38, /* bytes zero-filled in the output list */
    CHIP_ID_SHIFT_battle_buildChipFolderOamPack_81203E4 =
        7,                   /* the chip ID sits above this bit in an entry's packed halfword */
    TILES_PER_CHIP = 4,      /* tiles reserved for each pack slot */
    NEXT_TILE_PAIR = 0x20002 /* advances both packed tile numbers by two */
};

/* battle_buildChipFolderOamPack_81203E4 -- build the packed tile list for a run of chips.
 *
 * Zero-fills the output list, then walks `count` consecutive table entries
 * starting at `entry_index`. An entry holding a chip gets the four consecutive
 * tile numbers of that chip's pack slot; an empty entry gets zeros.
 *
 * The loop body always runs at least once, even when the count is zero or
 * negative.
 */
void build_chip_slot_list(u32 entry_index, ChipFolderEntry *entry_base, ChipTilePair *out_list, u32 slot_base,
                          u32 count) {
    call_ZeroFillByWord((uintptr_t)out_list, CHIP_LIST_SIZE);

    /* both addresses arrive as numbers from the callers */
    ChipFolderEntry *entry = entry_base + entry_index;
    ChipTilePair *out = out_list;
    s32 i = 0;

    do {
        u32 chip_id = entry->PackedChipId >> CHIP_ID_SHIFT_battle_buildChipFolderOamPack_81203E4;

        u32 top_tiles, bottom_tiles;
        if (chip_id != 0) {
            ChipRecord *chip = call_getChip8021DA8(chip_id);
            u32 slot = call_sub_811FF54(chip->unk_06);
            u32 tile = slot_base + slot * TILES_PER_CHIP;
            top_tiles = tile | ((tile + 1) << 16);
            bottom_tiles = top_tiles + NEXT_TILE_PAIR;
        } else {
            top_tiles = 0;
            bottom_tiles = 0;
        }
        out->TopTiles = top_tiles;
        out->BottomTiles = bottom_tiles;

        entry++;
        out++;
        i++;
    } while (i < (s32)count);
}

/* battle_buildChipFolderOamPack_81203E4(r0 = entry_index, r1 = entry_base, r2 = out_list,
 *             r3 = slot_base, r5 = count) -> r7 (unchanged, preserved) */
Next battle_buildChipFolderOamPack_81203E4(void) {
    build_chip_slot_list(R0, G(ChipFolderEntry, R1), G(ChipTilePair, R2), R3, R5);
    RETURN_TO_CALLER();
}

/* ── battle_loadChipIconSlots_8120458 ── */
void zero_fill_halfwords(u32 dest, u32 size);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_battle_loadChipIconSlots_8120458(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    SLOT_TABLE_CLEAR_BYTES = 0xE,                       /* bytes of the destination table cleared before filling */
    CHIP_ID_SHIFT_battle_loadChipIconSlots_8120458 = 7, /* list entry: chip ID above the chip code */
    CHIP_CODE_MASK = 0x7F,
    CODES_PER_CHIP = 4, /* code bytes at the start of a chip's data */
    TILES_PER_CODE = 2
};

/* One entry of the chip list, layout as this function uses it. */

/* battle_loadChipIconSlots_8120458: fills a table of 4-byte slot entries.
 * Each entry holds two halfword tile numbers. A slot with no chip, or with a
 * code the chip does not offer, gets zeros. The loop always runs at least once. */

/* True if code is one of the chip's codes. */
static bool chip_offers_code(const u8 *chip_codes, u32 code) {
    for (u32 k = 0; k < CODES_PER_CHIP; k++) {
        if (chip_codes[k] == code) {
            return true;
        }
    }
    return false;
}

/* list_pos:  first list entry to show
 * list:      the chip list
 * table:     destination table, cleared first
 * count:     number of slots to process
 * tile_base: tile number of the first code's tiles */
void load_chip_icon_slots(u32 list_pos, const ChipIconListEntry *list, Rec_load_chip_icon_slots_entry *table, s32 count,
                          u32 tile_base) {
    zero_fill_halfwords((uintptr_t)table, SLOT_TABLE_CLEAR_BYTES);

    const ChipIconListEntry *slot = &list[list_pos];
    s32 i = 0;

    do {
        u32 chip_and_code = slot->ChipAndCode;
        u32 chip_id = chip_and_code >> CHIP_ID_SHIFT_battle_loadChipIconSlots_8120458;
        u32 code = chip_and_code & CHIP_CODE_MASK;
        bool listed = false;

        if (chip_id != 0) {
            u8 *chip_codes = call_getChip8021DA8_battle_loadChipIconSlots_8120458(chip_id);
            listed = chip_offers_code(chip_codes, code);
        }

        if (listed) {
            /* Two consecutive tile numbers for the code. */
            u32 tile = tile_base + code * TILES_PER_CODE;
            table[i].unk_00 = tile;
            table[i].unk_02 = tile + 1;
        } else {
            table[i].unk_00 = 0;
            table[i].unk_02 = 0;
        }

        slot++;
        i++;
    } while (i < count);
}

/* Entry point: list position, chip list, destination table, tile base and
 * slot count. Nothing is written back: the caller's saved registers are kept. */
Next battle_loadChipIconSlots_8120458(void) {
    load_chip_icon_slots(R0, G(ChipIconListEntry, R1), G(Rec_load_chip_icon_slots_entry, R2), (s32)R5, R3);
    RETURN_TO_CALLER();
}

/* ── battle_fillChipPackEntries_81204C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_fill_chip_pack_entries_chip_data *call_getChip8021DA8_battle_fillChipPackEntries_81204C4(
    u32 which_chip) {
    return G(Rec_fill_chip_pack_entries_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

void write_battle_pack_entry(u32 *entry, s32 value, u32 base);
/* generated wrapper: battle_packChipIntoBattlePackEntry_8120504 calls its typed function write_battle_pack_entry directly (C values, no guest registers) */
static inline void call_battle_packChipIntoBattlePackEntry_8120504(u32 r0, u32 *entry, u32 base) {
    write_battle_pack_entry(entry, (s32)r0, base);
}

enum { CHIP_ID_SHIFT = 7, PACK_ENTRY_WORDS = 2 };

/* Build `count` 8-byte battle pack entries from consecutive chip records,
 * starting at record `first_index`. A record with chip id 0 gives a zeroed entry.
 * At least one record is always processed. */
void fill_chip_pack_entries(u32 first_index, ChipFolderEntry *records, u32 *entries, u32 pack_arg, s32 count) {
    ChipFolderEntry *record = records + first_index;
    u32 *entry = entries;
    s32 i = 0;

    do {
        u32 chip_id = record->PackedChipId >> CHIP_ID_SHIFT;

        if (chip_id != 0) {
            Rec_fill_chip_pack_entries_chip_data *chip_data =
                call_getChip8021DA8_battle_fillChipPackEntries_81204C4(chip_id);
            call_battle_packChipIntoBattlePackEntry_8120504(chip_data->unk_08, entry, pack_arg);
        } else {
            entry[0] = 0;
            entry[1] = 0;
        }

        record++;
        entry += PACK_ENTRY_WORDS;
        i++;
    } while (i < count);
}

/* battle_fillChipPackEntries_81204C4(r0 = first record index, r1 = record array,
 * r2 = destination entries, r3 = argument forwarded to the packer, r5 = count).
 * r7 is left as it was on entry. */
Next battle_fillChipPackEntries_81204C4(void) {
    fill_chip_pack_entries(R0, G(ChipFolderEntry, R1), G(u32, R2), R3, (s32)R5);
    RETURN_TO_CALLER();
}

/* ── battle_packChipIntoBattlePackEntry_8120504 ── */
enum {
    DECIMAL_BASE_battle_packChipIntoBattlePackEntry_8120504 = 10,
    FIRST_LABEL_SLOT_OFFSET = 11, /* first fixed slot id after the digit ids */
    SECOND_LABEL_SLOT_OFFSET = 12 /* second fixed slot id after the digit ids */
};

/* Splits value into tens and ones the way the BIOS Div does with a divisor of ten:
 * signed quotient and remainder, truncated toward zero. Then writes the two packed words
 * of the battle chip pack entry. Each word holds two slot ids, one per halfword.
 * First word: the ones digit id (base + digit + 1) in the high half and the tens digit id
 * in the low half (base when the tens digit is zero, else base + digit + 1).
 * Second word: the two fixed ids that follow the digits. */
void write_battle_pack_entry(u32 *entry, s32 value, u32 base) {
    s32 ones = value % DECIMAL_BASE_battle_packChipIntoBattlePackEntry_8120504;
    s32 tens = value / DECIMAL_BASE_battle_packChipIntoBattlePackEntry_8120504;

    u32 tens_slot = tens + base;
    if (tens != 0) {
        tens_slot += 1;
    }
    u32 ones_slot = ones + base + 1;

    entry[0] = (ones_slot << 16) | tens_slot;

    u32 first_label_slot = base + FIRST_LABEL_SLOT_OFFSET;
    u32 second_label_slot = base + SECOND_LABEL_SLOT_OFFSET;
    entry[1] = (second_label_slot << 16) | first_label_slot;
}

/* battle_packChipIntoBattlePackEntry_8120504(r0 = value, r1 = entry address, r2 = base) -> writes two words, preserves r4-r7 */
Next battle_packChipIntoBattlePackEntry_8120504(void) {
    write_battle_pack_entry(G(u32, R1), (s32)R0, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_drawIndicatorOrStatusIcon_812053C ── */
u32 queue_two_digit_sprites(s32 number, u32 baseAttr2, u32 attr01, u32 tileShift);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Attr01 bits cleared and set for the label sprite (values as the original uses them). */
#define INDICATOR_ATTR_CLEAR_MASK 0xC0008000u
#define INDICATOR_ATTR_SET_BITS   0x00004000u

enum {
    DIGIT_TILE_SHIFT = 0,    /* digit tile offsets are used unscaled */
    LABEL_TILE_OFFSET = 0xC, /* from the digits' base tile to the label's tile */
    LABEL_LAYER = 0,
    LABEL_ORDER = 1
};

typedef struct {
    u32 attr01;       /* position word of the last step */
    u32 keptBits;     /* which bits of the digit routine's leftover layer/order survive */
    u32 layer;        /* layer and list position used for the label */
    bool labelQueued; /* the label step ran, so its condition flags stand */
} IndicatorDraw;

/* Draws the two-digit number and then, unless the digit routine returned a negative value,
 * the label sprite that goes with it. */
static IndicatorDraw draw_indicator(u32 number, u32 baseAttr2, u32 attr01) {
    u32 digitsAttr01 = queue_two_digit_sprites(number, baseAttr2, attr01, DIGIT_TILE_SHIFT);

    if ((s32)digitsAttr01 < 0) {
        return (IndicatorDraw){digitsAttr01, ~0u, 0, false};
    }

    u32 labelAttr01 = (digitsAttr01 & ~INDICATOR_ATTR_CLEAR_MASK) | INDICATOR_ATTR_SET_BITS;
    queue_sprite_oam_entry(labelAttr01, baseAttr2 + LABEL_TILE_OFFSET, LABEL_LAYER, LABEL_ORDER);
    return (IndicatorDraw){labelAttr01, 0, LABEL_LAYER, true};
}

/* Queues the status icon for a battle object. */
u32 battleObject_drawIndicatorOrStatusIcon(u32 number, u32 baseAttr2, u32 attr01) {
    return draw_indicator(number, baseAttr2, attr01).attr01;
}

/* C and V are clear after the digits alone, else as the label step leaves them. */
Next battleObject_drawIndicatorOrStatusIcon_812053C(void) {
    cpu.c = false;
    cpu.v = false;
    IndicatorDraw drawn = draw_indicator(R0, R1, R2);
    R2 = (R2 & drawn.keptBits) | drawn.layer;
    cpu.c = CARRY_FLAG() && drawn.labelQueued;
    cpu.v = OVERFLOW_FLAG() && drawn.labelQueued;
    RETURN_TO_CALLER();
}

/* ── sprite_queueTwoOamPairsWithTails_8120568 ── */
/*
 * sprite_queueTwoOamPairsWithTails_8120568: Proposed name: sprite_queueTopBottomOamPair_8120568. Queues a pair of sprite OAM entries, one
 * for the top half and one for the bottom half, using a shared blended extent.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08120568-081205C0
 * THUMB, bn6f asm32.s:39981). Contract: inputs r0 r1 r2 r3 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8120568_typed) */
static Next L_sprite_queueTwoOamPairsWithTails_8120568(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
    /* 08120568: push {r4-r7, lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0812056A: add r6, r3, #0 */
    r6 = r3;
    /* 0812056C: add r4, r1, #0 */
    r4 = r1;
    /* 0812056E: mov r3, #0 */
    r3 = 0;
    /* 08120570: bl sprite_queueTwoOamEntries_81205C0 */
    {
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x8120574 | 1u;
        CALL_LEAF(sprite_queueTwoOamEntries_81205C0, 0x8120574);
        SYNC_CHECK(0x8120574, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8120574);
    }
    /* 08120574: add r7, r0, #0 */
    r7 = ADDS(r0, 0);
    /* 08120576: tst r0, r0 */
    nz = r0 & r0;
    /* 08120578: blt loc_8120586 */
    if (COND_LT) {
        goto L_08120586;
    }
    /* 0812057A: mov r1, #0xb */
    r1 = 0xB;
    /* 0812057C: add r1, r1, r4 */
    r1 = r1 + r4;
    /* 0812057E: mov r2, #0 */
    r2 = 0;
    /* 08120580: mov r3, #1 */
    r3 = 1;
    /* 08120582: bl sprite_queueOamEntryThunk_802FE28 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x8120586 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x8120586);
        SYNC_CHECK(0x8120586, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x8120586);
    }
L_08120586:;
    /* 08120586: lsl r1, r7, #0x10 */
    r1 = (r7 << 16);
    /* 08120588: lsr r1, r1, #0x10 */
    r1 = (r1 >> 16);
    /* 0812058A: asr r2, r7, #0x10 */
    r2 = (u32)((s32)r7 >> 16);
    /* 0812058C: add r2, #7 */
    r2 = r2 + 7;
    /* 0812058E: lsl r2, r2, #0x10 */
    r2 = (r2 << 16);
    /* 08120590: orr r2, r1 */
    r2 = r2 | r1;
    /* 08120592: add r0, r6, #0 */
    r0 = r6;
    /* 08120594: add r1, r4, #0 */
    r1 = r4;
    /* 08120596: mov r3, #0 */
    r3 = 0;
    /* 08120598: bl sprite_queueTwoOamEntries_81205C0 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x812059C | 1u;
        CALL_LEAF(sprite_queueTwoOamEntries_81205C0, 0x812059C);
        SYNC_CHECK(0x812059C, R4, R5, R6);
        r0 = R0;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x812059C);
    }
    /* 0812059C: tst r0, r0 */
    nz = r0 & r0;
    /* 0812059E: blt loc_81205B4 */
    if (COND_LT) {
        goto L_081205B4;
    }
    /* 081205A0: ldr r1, =0x0 */
    r1 = 0;
    /* 081205A2: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 081205A4: ldr r1, =0x4000 */
    r1 = 0x4000;
    /* 081205A6: orr r0, r1 */
    r0 = r0 | r1;
    /* 081205A8: mov r1, #0xc */
    r1 = 0xC;
    /* 081205AA: add r1, r1, r4 */
    r1 = r1 + r4;
    /* 081205AC: mov r2, #0 */
    r2 = 0;
    /* 081205AE: mov r3, #1 */
    r3 = 1;
    /* 081205B0: bl sprite_queueOamEntryThunk_802FE28 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81205B4 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x81205B4);
        SYNC_CHECK(0x81205B4, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x81205B4);
    }
L_081205B4:;
    /* 081205B4: pop {r4-r7, pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8120568_typed(u32 a0, u32 a1, u32 a2, u32 a3) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    u32 return_address = LR;
    run(L_sprite_queueTwoOamPairsWithTails_8120568);
    LR = return_address;
}

/*
 * sprite_queueTwoOamPairsWithTails_8120568(r0 = a0, r1 = a1, r2 = a2, r3 = a3) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sprite_queueTwoOamPairsWithTails_8120568(void) {
    sub_8120568_typed(R0, R1, R2, R3);
    return DONE;
}

/* ── sprite_queueTwoOamEntries_81205C0 ── */
BiosDivision bios_divide(s32 numerator, s32 denominator);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    TWO_DIGITS = 2,
    TWO_DIGITS_BASE = 10,
    SMALL_DIGIT_WIDTH = 7, /* pixels to the next digit when a digit is one tile */
    LARGE_DIGIT_WIDTH = 8, /* pixels to the next digit when a digit has several tiles */
    DIGIT_TILE_SHIFT_MASK = 0xFF,
    DIGIT_TILE_BITS = 32,
    DIGIT_SPRITE_ORDER = 1
};

/* Draw a two-digit number as two sprites, tens then ones. The tiles of digit d start at (d + 1) << tileShift; a leading
 * zero shows tile 0, which is empty. `attr01` holds OAM attribute 1 (with X) in its high half and attribute 0 in its low
 * half. Returns it for the place after the number. */
u32 queue_two_digit_sprites(s32 number, u32 baseAttr2, u32 attr01, u32 tileShift) {
    BiosDivision split = bios_divide(number, TWO_DIGITS_BASE);
    u32 digits[TWO_DIGITS] = {split.quotient, split.remainder};

    for (u32 i = 0; i < TWO_DIGITS; i++) {
        /* a digit whose attr01 has the top bit set is not queued */
        if ((s32)attr01 >= 0) {
            u32 graphic = digits[i];
            if (i != 0 || graphic != 0) {
                graphic++;
            }
            u32 shift = tileShift & DIGIT_TILE_SHIFT_MASK;
            u32 tileOffset = shift < DIGIT_TILE_BITS ? graphic << shift : 0;
            queue_sprite_oam_entry(attr01, tileOffset + baseAttr2, 0, DIGIT_SPRITE_ORDER);
        }
        /* move X right for the next digit, keeping attribute 0 */
        s32 x = ((s32)attr01 >> 16) + (tileShift == 0 ? SMALL_DIGIT_WIDTH : LARGE_DIGIT_WIDTH);
        attr01 = x << 16 | (u16)attr01;
    }
    return attr01;
}

Next sprite_queueTwoOamEntries_81205C0(void) {
    R0 = queue_two_digit_sprites((s32)R0, R1, R2, R3);
    R1 = R0 & 0xFFFF;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_decodePanelTiles_8120618 ── */
/* Tilemap constants for this part. */
enum {
    PANEL_OUTPUT_WORDS = 2, /* two u32 tilemap words per panel */
    PANEL_ACTIVE_SHIFT = 7, /* activity flag: any bit 7 and up of the contact halfword */
    PANEL_MAX_VALUE = 99,   /* clamp for the panel value (two decimal digits) */
    DECIMAL_RADIX = 10,     /* splits the value into tens and ones */
    TILE_WORD_STEP = 2,     /* each tile index advances by two */
    HALFWORD_SHIFT = 16     /* position of the high halfword */
};

/* Store two consecutive 32-bit words at dst. */
static void store_word_pair(u32 *dst, u32 first_word, u32 second_word) {
    dst[0] = first_word;
    dst[1] = second_word;
}

/* Decode one panel. If the panel is active (bit 7 or higher of its contact halfword is
 * set) and the low halfword of its future panel field is nonzero, clamp the high halfword
 * to PANEL_MAX_VALUE, split it into tens and ones, offset each by src_base, and pack the
 * two results into two consecutive words at dst. Otherwise store two zeros. */
static void convert_panel(const ChipFolderEntry *panel, u32 src_base, u32 *dst) {
    if ((panel->PackedChipId >> PANEL_ACTIVE_SHIFT) == 0) {
        store_word_pair(dst, 0, 0);
        return;
    }

    u32 future_xy = panel->unk_14;
    if ((u16)future_xy == 0) {
        store_word_pair(dst, 0, 0);
        return;
    }

    u32 value = future_xy >> HALFWORD_SHIFT;
    if (value > PANEL_MAX_VALUE) {
        value = PANEL_MAX_VALUE;
    }

    /* Unsigned division by 10: quotient is the tens digit, remainder the ones digit. */
    u32 tens = value / DECIMAL_RADIX;
    u32 ones = value % DECIMAL_RADIX;

    /* Low halfword: src_base for tens == 0, otherwise src_base + (tens + 1) * 2. */
    u32 low_bits = (tens == 0) ? src_base : src_base + (tens + 1) * TILE_WORD_STEP;
    /* High halfword: src_base + (ones + 1) * 2. */
    u32 high_bits = src_base + (ones + 1) * TILE_WORD_STEP;

    u32 packed = (high_bits << HALFWORD_SHIFT) | low_bits;
    store_word_pair(dst, packed, packed + (1u << HALFWORD_SHIFT) + 1);
}

/* Decode `count` panels starting at index `first` in the table at `table_base`.
 * Output is two u32 words per panel at `dst`. The loop is do-while: it
 * executes at least once even when count is zero or negative (as signed). */
void decode_panels(u32 first, ChipFolderEntry *table_base, u32 *dst, u32 src_base, u32 count) {
    const ChipFolderEntry *panel = table_base + first;
    u32 i = 0;
    do {
        convert_panel(panel, src_base, dst);
        panel++;
        dst += PANEL_OUTPUT_WORDS;
        i++;
    } while ((s32)i < (s32)count);
}

/* battle_decodePanelTiles_8120618(r0 = first panel index, r1 = table base, r2 = output buffer,
 *             r3 = tile source base, r5 = panel count) */
Next battle_decodePanelTiles_8120618(void) {
    decode_panels(R0, G(ChipFolderEntry, R1), G(u32, R2), R3, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_queueTwoSpritePairs_812068C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_two_digit_sprites(s32 number, u32 baseAttr2, u32 attr01, u32 tileShift);
/* generated wrapper: sprite_queueTwoOamEntries_81205C0 calls its typed function queue_two_digit_sprites directly (C values, no guest registers) */
static inline u32 call_sprite_queueTwoOamEntries_81205C0_sub_812068C(u32 r0, u32 baseAttr2, u32 attr01, u32 tileShift) {
    return queue_two_digit_sprites((s32)r0, baseAttr2, attr01, tileShift);
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sub_812068C(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    FOLLOWUP_TILE_DELTA = 0x16, /* added to the tile argument for the extra OAM entry */
    SECOND_PAIR_STEP = 8        /* added to the upper halfword of the packed position */
};

/* Queue two sprite pairs side by side. The first pair uses first_gfx at the given
 * packed position. If it returns a non-negative value, one extra OAM entry is queued
 * with that value. The second pair uses second_gfx, placed from the same value with
 * its upper halfword moved on by 8.
 * The results and flags are those left by the last queue call. */
void queue_two_sprite_pairs(u32 first_gfx, u32 tile, u32 position, u32 second_gfx) {
    u32 first_status = call_sprite_queueTwoOamEntries_81205C0_sub_812068C(first_gfx, tile, position, 1);

    if ((s32)first_status >= 0) {
        call_sprite_queueOamEntryThunk_802FE28_sub_812068C(first_status, tile + FOLLOWUP_TILE_DELTA, 0, 1);
    }

    u32 low_half = first_status & 0xFFFF;
    u32 high_half = (first_status >> 16) + SECOND_PAIR_STEP;
    u32 second_position = (high_half << 16) | low_half;

    call_sprite_queueTwoOamEntries_81205C0_sub_812068C(second_gfx, tile, second_position, 1);
}

/* sprite_queueTwoSpritePairs_812068C(r0 = first gfx, r1 = tile, r2 = packed position, r3 = second gfx) */
Next sprite_queueTwoSpritePairs_812068C(void) {
    queue_two_sprite_pairs(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── chip_giveRewardEntryList_81206C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);
/* generated wrapper: GiveChips calls its typed function give_chips_GiveChips directly (C values, no guest registers) */
static inline void call_GiveChips(u32 chipIdx, u32 codeLetter, u32 count) {
    give_chips_GiveChips(chipIdx, codeLetter, count);
}

/* A packed chip holds the chip ID above the code letter. */
enum {
    REWARD_CHIP_CODE_MASK = 0x7F, /* bits 0-6: code letter */
};

/* Give the player the chips listed in a table of 0x20-byte entries, last entry
 * first. The number of entries is held by the owner object. Each entry has the
 * number of copies in the upper halfword of one word and the packed chip in the
 * lower halfword of another. Entries with chip ID 0 are skipped. */
void give_listed_chips(Rec_give_listed_chips_entry *entries, SubMenu *owner) {
    u32 count = owner->PieceXOrCount;

    for (u32 i = 0; i < count; i++) {
        Rec_give_listed_chips_entry *entry = &entries[count - 1 - i];
        u32 amount = entry->unk_14 >> 16;
        u32 packed_chip = entry->unk_1C & 0xFFFF;
        u32 chip_id = packed_chip >> 7;
        u32 chip_code = packed_chip & REWARD_CHIP_CODE_MASK;

        if (chip_id != 0) {
            call_GiveChips(chip_id, chip_code, amount);
        }
    }
}

/* chip_giveRewardEntryList_81206C4(r0 = chip entry table, r5 = owner object); r5 is left unchanged */
Next chip_giveRewardEntryList_81206C4(void) {
    give_listed_chips(G(Rec_give_listed_chips_entry, R0), G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── pack_installChipFolderFromChipList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline void call_pack_addChipByIdSetLibraryFlag_8021B2A(u32 chip_idx, u32 search_item, u32 count) {
    pack_add_chip_set_library_flag(chip_idx, search_item, count);
}

enum {
    FOLDER_CHIP_COUNT = 30,
    FOLDER_SIZE_BYTES = FOLDER_CHIP_COUNT * sizeof(u16), /* one halfword per chip */
    LIST_CHIP_CODE_MASK = 0x7F,                          /* chip list: bits 0-6 are the chip code */
    LIST_CHIP_ID_SHIFT = 7,                              /* chip list: the chip ID starts at bit 7 */
    LIST_CHIP_ID_MASK = 0x1FF,
    FOLDER_CHIP_CODE_SHIFT = 9 /* folder entry: code above the 9-bit chip ID */
};

/* One record of a chip list; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u32 IdAndCode; /* 0x1C: chip ID and code */
} ChipListRecord;

/* Give the player every chip in a 30-entry chip list (one copy each, marked in
 * the library). If the byte at offset 2 of the submenu is zero, the list is also
 * written into the chip folder numbered folderIndex. Entries with chip ID 0 are
 * skipped, and their folder slot is left as it was. */
void install_chip_folder(const ChipListRecord *chipList, u32 folderIndex, SubMenu *params) {
    u16 *folder = (u16 *)(eToolkit.S_Chip_2002178_Ptr + folderIndex * FOLDER_SIZE_BYTES);

    for (int i = 0; i < FOLDER_CHIP_COUNT; i++) {
        u32 idAndCode = chipList[i].IdAndCode;
        u32 chipId = (idAndCode >> LIST_CHIP_ID_SHIFT) & LIST_CHIP_ID_MASK;
        u32 chipCode = idAndCode & LIST_CHIP_CODE_MASK;

        if (chipId != 0) {
            if (params->JumpOffset02 == 0) {
                folder[i] = (chipCode << FOLDER_CHIP_CODE_SHIFT) | chipId;
            }
            call_pack_addChipByIdSetLibraryFlag_8021B2A(chipId, chipCode, 1);
        }
    }
}

/* pack_installChipFolderFromChipList(r0 = chip list, r1 = folder index, r5 = params, r10 = toolkit) */
Next pack_installChipFolderFromChipList(void) {
    install_chip_folder(G(ChipListRecord, R0), R1, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── pack_reAddChipsFromFolders ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct {
    u32 low;
    u32 high;
} call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders
call_split9BitsFromBitfield_8021AE0_pack_reAddChipsFromFolders(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders){result.low, result.high};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_pack_reAddChipsFromFolders(u32 which_chip) {
    return ((u8 *)chip_data_ptr_getChip8021DA8(which_chip).addr);
}

PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline void call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_reAddChipsFromFolders(u32 chip_idx, u32 search_item,
                                                                                          u32 count) {
    pack_add_chip_set_library_flag(chip_idx, search_item, count);
}

/* Layout of the toolkit's S2001c04 record as this function uses it: only the folder count. */
typedef struct {
    u8 pad_00[5];
    u8 FolderCount;
} ReAddFoldersRecord;

/* Give every chip stored in the folders (except the selected one) back to the pack.
 * Stop at the first empty slot or invalid chip code. */
void re_add_folder_chips(u32 selectedFolder) {
    enum { FOLDER_CHIPS_pack_reAddChipsFromFolders = 30, CHIP_CODE_COUNT_pack_reAddChipsFromFolders = 4 };

    ReAddFoldersRecord *state = (ReAddFoldersRecord *)eToolkit.S2001c04_Ptr;
    u32 folderCount = state->FolderCount;

    if (folderCount <= 1) {
        return;
    }

    for (u32 folder = 0; folder < folderCount; folder++) {
        u16 *folders = ((u16 *)eToolkit.S_Chip_2002178_Ptr);

        if (folder == selectedFolder) {
            continue;
        }

        u16 *entry = folders + folder * FOLDER_CHIPS_pack_reAddChipsFromFolders;
        u16 *end = entry + FOLDER_CHIPS_pack_reAddChipsFromFolders;

        do {
            call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders chip =
                call_split9BitsFromBitfield_8021AE0_pack_reAddChipsFromFolders(*entry);
            u32 chipId = chip.low;
            u32 chipCode = chip.high;

            if (chipId == 0) {
                return;
            }

            /* Check the code against the chip's four available codes. */
            u8 *chipData = call_getChip8021DA8_pack_reAddChipsFromFolders(chipId);
            u32 i;
            for (i = 0; i < CHIP_CODE_COUNT_pack_reAddChipsFromFolders; i++) {
                if (chipData[i] == chipCode) {
                    break;
                }
            }
            if (i == CHIP_CODE_COUNT_pack_reAddChipsFromFolders) {
                return;
            }

            call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_reAddChipsFromFolders(chipId, chipCode, 1);
            entry++;
        } while (entry < end);
    }
}

Next pack_reAddChipsFromFolders(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    re_add_folder_chips(R0);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── packRecordFieldsToHalfwords_81207C4 ── */
/* Each 0x20-byte row record holds a packed word at +0x1C:
 *   bits 7..15  9-bit upper field  (the row is skipped when this is zero)
 *   bits 0..6   7-bit lower field
 * For every row (0x1E of them) whose upper field is non-zero, a 16-bit entry
 * (lower field << 9) | upper field is written to the output.
 * The output pointer advances by one entry for every row, written or not. */
enum {
    PACK_ROW_COUNT = 0x1E,
    UPPER_FIELD_SHIFT = 7,
    UPPER_FIELD_MASK = 0x1FF,
    LOWER_FIELD_MASK = 0x7F,
    ENTRY_LOWER_SHIFT = 9
};

/* layout as this function uses it: one 0x20-byte row record */
typedef struct {
    u8 pad_00[0x1C];
    u32 Packed;
} PackedRowRecord;

void pack_row_entries(PackedRowRecord *rows, u16 *out) {
    PackedRowRecord *row = rows;
    PackedRowRecord *rows_end = rows + PACK_ROW_COUNT;

    /* Rows are always processed at least once (bottom-tested loop). */
    do {
        u32 packed = row->Packed;
        u32 upper_field = (packed >> UPPER_FIELD_SHIFT) & UPPER_FIELD_MASK;
        u32 lower_field = packed & LOWER_FIELD_MASK;

        if (upper_field != 0) {
            *out = (lower_field << ENTRY_LOWER_SHIFT) | upper_field;
        }

        out++;
        row++;
    } while (row < rows_end);
}

/* packRecordFieldsToHalfwords_81207C4(r0 = rows base, r1 = output pointer) -> nothing.
 * r4..r7 are restored by the original's pop, so the adapter leaves them alone. */
Next packRecordFieldsToHalfwords_81207C4(void) {
    pack_row_entries(G(PackedRowRecord, R0), G(u16, R1));
    RETURN_TO_CALLER();
}

/* ── countEventFlagChips_81207F8 ── */
EventFlagByte story_flag_test(u32 flag);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

/* Categories below 4 are values of the chip's class. */
enum {
    CHIP_CATEGORY_NAVI = 4, /* the chips from 320 on, with event flags of their own */
    CHIP_CATEGORY_SECRET = 5,
    CHIP_CATEGORY_ALL = 6
};

enum { FIRST_NAVI_CHIP = 320 };

enum {
    CHIP_FLAG_ANY_CLASS = 0x20, /* counts in each category but the secret one */
    CHIP_FLAG_IN_LIBRARY = 0x40,
    CHIP_FLAG_SECRET = 1
};

/* A chip's record; layout as this function uses it. */
typedef struct {
    u8 pad_00[7];
    u8 Class;
    u8 pad_08;
    u8 Flags;
    u8 pad_0A[12];
    u8 SecretFlags;
} ChipCategoryRecord;

static bool tally_flag_is_set(u32 flag, ChipTally *tally) {
    EventFlagByte at = story_flag_test(flag);
    tally->flag_address = at.address;
    return (at.value & at.mask) != 0;
}

static bool chip_in_category(const ChipCategoryRecord *chip, u32 category, ChipTally *tally) {
    tally->chip_flag = CHIP_FLAG_IN_LIBRARY;
    if (category != CHIP_CATEGORY_ALL && (chip->Flags & CHIP_FLAG_IN_LIBRARY) == 0) {
        return false;
    }
    tally->chip_flag = CHIP_FLAG_SECRET;
    if (category == CHIP_CATEGORY_SECRET) {
        return (chip->SecretFlags & CHIP_FLAG_SECRET) != 0;
    }
    if (chip->Flags & CHIP_FLAG_ANY_CLASS) {
        tally->chip_flag = CHIP_FLAG_ANY_CLASS;
        return true;
    }
    return (chip->SecretFlags & CHIP_FLAG_SECRET) == 0 && chip->Class == category;
}

/* Count the chips of a category for which one of three event flags is set. */
ChipTally tally_event_chips(u32 category) {
    const Rec_word_8120888 *flags = &word_8120888; /* three first flags and the last index */
    u32 first_chip = 0;
    ChipTally tally = {0, 0, 0};
    if (category == CHIP_CATEGORY_NAVI) {
        flags = &word_8120890;
        first_chip = FIRST_NAVI_CHIP;
    }

    for (u32 i = 0; i <= flags->unk_06; i++) {
        if (!tally_flag_is_set(flags->unk_00 + i, &tally) && !tally_flag_is_set(flags->unk_02 + i, &tally) &&
            !tally_flag_is_set(flags->unk_04 + i, &tally)) {
            continue;
        }
        if (chip_in_category((const ChipCategoryRecord *)chip_data_ptr_getChip8021DA8(first_chip + i).addr, category,
                             &tally)) {
            tally.count++;
        }
    }
    return tally;
}

u32 count_event_chips(s32 chip_type) {
    return tally_event_chips(chip_type).count;
}

/* countEventFlagChips_81207F8(r0 = category) -> r0 = number of chips, r2, r3 */
Next countEventFlagChips_81207F8(void) {
    ChipTally tally = tally_event_chips(R0);
    R0 = tally.count;
    R3 = tally.flag_address;
    R2 = set_or_kept(tally.chip_flag != 0, tally.chip_flag, R2);
    RETURN_TO_CALLER();
}

/* ── getOwnedChipCountOfLibraryCategory ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_matches_category_chip *call_getChip8021DA8_getOwnedChipCountOfLibraryCategory(u32 which_chip) {
    return G(Rec_chip_matches_category_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u8 get_chip_count_of_code(u32 chip_id, u32 code, u32 quantity_offset);

/* getOwnedChipCountOfLibraryCategory: 08120898-08120900 THUMB, bn6f asm32.s:40058
 *
 * Counts how many copies of the player's owned chips belong to a library
 * category. Chip indices 1..0x13F are scanned. Each chip that matches the
 * category contributes the owned count of each of its four codes.
 *
 * Returns the total. The original leaves no flags set for the caller. */

#define CHIP_CODE_COUNT      4    /* code bytes at the start of the chip record */
#define CHIP_FLAG_SPECIAL_20 0x20 /* matches only the special category */
#define CHIP_FLAG_LISTED_40  0x40 /* chip must carry this flag to count */
#define CHIP_PRIMARY_BIT     0x01

#define FIRST_CHIP_INDEX   1
#define LAST_CHIP_INDEX    0x13F
#define CATEGORY_SPECIAL   6
#define CATEGORY_LOW_LIMIT 5 /* categories below this use the category byte */

/* Returns 0 when the chip is not in the requested category, else the chip bit
 * that was last tested to decide that it is. */
static u32 chip_category_match_bit(Rec_chip_matches_category_chip *chip, u32 category) {
    u8 flags = chip->unk_09;

    if ((flags & CHIP_FLAG_SPECIAL_20) && category == CATEGORY_SPECIAL) {
        return CHIP_FLAG_SPECIAL_20;
    }

    if (!(flags & CHIP_FLAG_LISTED_40)) {
        return 0;
    }

    u8 primary = chip->unk_16;
    if ((s32)category < CATEGORY_LOW_LIMIT || category == CATEGORY_SPECIAL) {
        /* Low and special categories match on the category byte, unless the primary bit is set. */
        if (!(primary & CHIP_PRIMARY_BIT) && chip->unk_07 == category) {
            return CHIP_PRIMARY_BIT;
        }
        return 0;
    }

    /* Higher categories match whenever the primary bit is set. */
    return primary & CHIP_PRIMARY_BIT;
}

/* Sums the owned count of every code printed on one chip. The game does not set
 * up the count lookup's third argument: it is given the bit left by the category match. */
static u32 count_owned_codes_of_chip(u32 chip_index, const u8 *codes, u32 match_bit) {
    u32 total = 0;
    for (u32 k = 0; k < CHIP_CODE_COUNT; k++) {
        u32 code = codes[k];
        total += get_chip_count_of_code(chip_index, code, match_bit);
    }
    return total;
}

u32 count_owned_in_category(u32 category) {
    u32 total = 0;
    for (u32 index = FIRST_CHIP_INDEX; index <= LAST_CHIP_INDEX; index++) {
        Rec_chip_matches_category_chip *chip = call_getChip8021DA8_getOwnedChipCountOfLibraryCategory(index);
        u32 match_bit = chip_category_match_bit(chip, category);
        if (match_bit != 0) {
            total += count_owned_codes_of_chip(index, (const u8 *)chip, match_bit);
        }
    }
    return total;
}

/* getOwnedChipCountOfLibraryCategory(r0 = category) -> r0 = owned count */
Next getOwnedChipCountOfLibraryCategory(void) {
    R0 = count_owned_in_category(R0);
    RETURN_TO_CALLER();
}

/* ── scoreboard_buildScoreBcdTilemap_8120900 ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_bcd_convert(u32 value) {
    BcdResult outcome = bcd_convert_memory_bcdConvert(value, 0, 0);
    u32 result = outcome.packed_digits;
    return result;
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_bg_tiles_sub_8120900(u32 j, u32 i, u16 *tile_map) {
    copy_background_tile_block(j, i, 2, tile_map, 0xB, 2);
}

enum {
    TILEMAP_COLUMNS = 11, /* width of each of the two rows */

    LEFT_EDGE_COLUMN = 0,
    FIRST_NUMBER_COLUMN = 1,
    DASH_COLUMN = 5,
    SECOND_NUMBER_COLUMN = 6,
    RIGHT_EDGE_COLUMN = 10,

    DIGITS_PER_NUMBER = 4,
    BITS_PER_DIGIT = 4,
    DIGIT_MASK = 0xF,
    TOP_DIGIT_SHIFT = (DIGITS_PER_NUMBER - 1) * BITS_PER_DIGIT,

    /* tile ids relative to the base tile; the bottom half is the next id */
    FIRST_DIGIT_TILE = 2,
    TILES_PER_DIGIT = 2,
    DASH_TILE = 0x16,
    BLANK_TILE = 0x18,

    TILE_HFLIP = 0x400 /* tilemap entry bit: mirror horizontally */
};

/* Write the low four BCD digits, most significant first, as two-tile-high glyphs.
 * Leading zeros are blanked, but the last digit is always drawn. */
static void write_score_digits(u16 *top_row, u16 *bottom_row, u32 bcd, s32 column, u32 base_id) {
    s32 last_column = column + DIGITS_PER_NUMBER - 1;
    bool seen_nonzero = false;

    for (s32 shift = TOP_DIGIT_SHIFT; shift >= 0; shift -= BITS_PER_DIGIT) {
        u32 digit = (bcd >> shift) & DIGIT_MASK;

        if (digit == 0 && !seen_nonzero && column != last_column) {
            top_row[column] = base_id + BLANK_TILE;
            bottom_row[column] = base_id + BLANK_TILE + 1;
        } else {
            u32 digit_tile = base_id + digit * TILES_PER_DIGIT + FIRST_DIGIT_TILE;

            top_row[column] = digit_tile;
            bottom_row[column] = digit_tile + 1;
            seen_nonzero = true;
        }
        column++;
    }
}

/*
 * Build an 11x2 score tilemap, "1234-5678": two 4-digit numbers separated by a
 * dash, between a left edge tile and its mirror image. Then copy the grid to
 * the background.
 */
void build_bcd_tilemap(u16 *tile_map, u32 val1, u32 val2, u32 base_id, u32 bg_j, u32 bg_i) {
    u16 *top_row = tile_map; /* the address arrives as a u32 from the callers */
    u16 *bottom_row = top_row + TILEMAP_COLUMNS;

    u32 first_bcd = call_bcd_convert(val1);
    u32 second_bcd = call_bcd_convert(val2);

    top_row[LEFT_EDGE_COLUMN] = base_id;
    bottom_row[LEFT_EDGE_COLUMN] = base_id + 1;

    write_score_digits(top_row, bottom_row, first_bcd, FIRST_NUMBER_COLUMN, base_id);

    top_row[DASH_COLUMN] = base_id + DASH_TILE;
    bottom_row[DASH_COLUMN] = base_id + DASH_TILE + 1;

    write_score_digits(top_row, bottom_row, second_bcd, SECOND_NUMBER_COLUMN, base_id);

    u32 right_edge = base_id | TILE_HFLIP;
    top_row[RIGHT_EDGE_COLUMN] = right_edge;
    bottom_row[RIGHT_EDGE_COLUMN] = right_edge + 1;

    /* copy the finished grid to the background layer */
    call_copy_bg_tiles_sub_8120900(bg_j, bg_i, tile_map);
}

/* scoreboard_buildScoreBcdTilemap_8120900(r0=tile_map, r1=val1, r2=val2, r3=base_tile, r4=j, r6=i) */
Next scoreboard_buildScoreBcdTilemap_8120900(void) {
    build_bcd_tilemap(G(u16, R0), R1, R2, R3, R4, R6);
    RETURN_TO_CALLER();
}

/* ── battle_pickElementAndBias_81209DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 advance_secondary_rng(void);
/* generated wrapper: GetPositiveSignedRNGSecondary calls its typed function advance_secondary_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNGSecondary(void) {
    return advance_secondary_rng();
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

enum { FIRST_SHIFTED_ELEMENT_CATEGORY = 2, ELEMENT_POOL_OFFSET = 0x60, BIAS_TABLE_SIZE = 21 };

/* Pick an element from the category's pool and a weighted bias modifier. */
RollResult roll_table_entry(u32 index) {
    s32 pool_size = off_8120A14[index];
    s32 element_roll = call_GetPositiveSignedRNGSecondary();
    u32 element = element_roll % pool_size;

    if ((s32)index >= FIRST_SHIFTED_ELEMENT_CATEGORY) {
        element += ELEMENT_POOL_OFFSET;
    }

    s32 bias_roll = call_GetPositiveSignedRNG();
    s32 bias_slot = bias_roll % BIAS_TABLE_SIZE;
    u8 bias = byte_8120A20[bias_slot];

    return (RollResult){element & 0xFF, bias};
}

Next battle_pickElementAndBias_81209DC(void) {
    RollResult result = roll_table_entry(R0);
    R0 = result.element;
    R1 = result.bias;
    RETURN_TO_CALLER();
}

/* ── pack_countCategoriesWithoutFolderChips_8120A38 ── */
/* Library categories counted for the screen, and the chip id whose total is probed. */
enum {
    LIBRARY_CATEGORY_CAT2 = 2,
    LIBRARY_CATEGORY_CAT5 = 5,
    TOTAL_COUNT_PROBE_CHIP_ID = 0x137,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void remove_folder_chips_from_pack(void);
/* generated wrapper: removeFolderChipsFromPack calls its typed function remove_folder_chips_from_pack directly (C values, no guest registers) */
static inline void call_removeFolderChipsFromPack(void) {
    remove_folder_chips_from_pack();
}

u32 count_owned_in_category(u32 category);
/* generated wrapper: getOwnedChipCountOfLibraryCategory calls its typed function count_owned_in_category directly (C values, no guest registers) */
static inline u32 call_getOwnedChipCountOfLibraryCategory(u32 category) {
    return count_owned_in_category(category);
}

ChipSum compute_chip_count(u32 chip_id);
/* generated wrapper: GetTotalChipCount calls its typed function compute_chip_count directly (C values, no guest registers) */
static inline void call_GetTotalChipCount(u32 chip_id) {
    compute_chip_count(chip_id);
}

pack_all_folder_result add_all_folder_chips_to_pack(void);
/* generated wrapper: pack_addAllFolderChipsToPack calls its typed function add_all_folder_chips_to_pack directly (C values, no guest registers) */
static inline void call_pack_addAllFolderChipsToPack(void) {
    add_all_folder_chips_to_pack();
}

/* Owned chip counts for library categories 0, 1, 2 and 5. */

/* Remove the folder chips from the pack, count the owned chips in library
 * categories 0, 1, 2 and 5, then add all folder chips back into the pack. */
PackRebuildResult rebuild_pack_and_count_categories(void) {
    PackRebuildResult out;

    call_removeFolderChipsFromPack();
    out.cat0_count = call_getOwnedChipCountOfLibraryCategory(0);
    out.cat1_count = call_getOwnedChipCountOfLibraryCategory(1);

    /* The original subtracts this total from a stack slot, but that slot is
     * overwritten with the category 2 count before anything reads it, so the
     * subtraction has no effect and is dropped. The call itself is kept. */
    call_GetTotalChipCount(TOTAL_COUNT_PROBE_CHIP_ID);

    out.cat2_count = call_getOwnedChipCountOfLibraryCategory(LIBRARY_CATEGORY_CAT2);
    out.cat5_count = call_getOwnedChipCountOfLibraryCategory(LIBRARY_CATEGORY_CAT5);
    call_pack_addAllFolderChipsToPack();
    return out;
}

/* pack_countCategoriesWithoutFolderChips_8120A38(r4..r7 preserved) -> r0..r3 = category counts.
 * The callee wrappers clobber r5 and r7, so the entry values are restored here. */
Next pack_countCategoriesWithoutFolderChips_8120A38(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    PackRebuildResult counts = rebuild_pack_and_count_categories();
    R0 = counts.cat0_count, R1 = counts.cat1_count, R2 = counts.cat2_count, R3 = counts.cat5_count;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── removeFolderChipsFromPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct {
    u32 low;
    u32 high;
} call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack
call_split9BitsFromBitfield_8021AE0_removeFolderChipsFromPack(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack){result.low, result.high};
}

struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

enum {
    FOLDER_CHIP_COUNT_removeFolderChipsFromPack = 30 /* chip entries in one folder */
};

/* layout as this function uses it: only the number of folders is known */
typedef struct {
    u8 pad_00[5];
    u8 FolderCount;
} FolderCountRecord_removeFolderChipsFromPack;

/* layout as this function uses it: one folder, each entry a packed 9-bit pair */
typedef struct {
    u16 Entries[FOLDER_CHIP_COUNT_removeFolderChipsFromPack];
} FolderChipList;

/* Remove every chip of every folder from the pack.
 * Walks the folders from the last one down to the first, splits each entry
 * into its two 9-bit halves and takes one copy of that chip out of the pack. */
void remove_folder_chips_from_pack(void) {
    s32 folder_number = ((FolderCountRecord_removeFolderChipsFromPack *)eToolkit.S2001c04_Ptr)->FolderCount;

    do {

        FolderChipList *folder = &((FolderChipList *)eToolkit.S_Chip_2002178_Ptr)[folder_number - 1];
        s32 slot;

        for (slot = 0; slot < FOLDER_CHIP_COUNT_removeFolderChipsFromPack; slot++) {
            call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack split =
                call_split9BitsFromBitfield_8021AE0_removeFolderChipsFromPack(folder->Entries[slot]);
            call_TakeChips(split.low, split.high, 1);
        }
    } while (--folder_number > 0);
}

/* removeFolderChipsFromPack(): the original saves and restores the registers it works in, so no results are written. */
Next removeFolderChipsFromPack(void) {
    remove_folder_chips_from_pack();
    RETURN_TO_CALLER();
}

/* ── pack_addAllFolderChipsToPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct {
    u32 low;
    u32 high;
} call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack
call_split9BitsFromBitfield_8021AE0_pack_addAllFolderChipsToPack(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack){result.low, result.high};
}

PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
typedef struct {
    u32 result;
    u32 outcome;
    u32 count;
    u32 status;
} call_pack_addChipByIdSetLibraryFlag_8021B2A_result_pack_addAllFolderChipsToPack;
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline call_pack_addChipByIdSetLibraryFlag_8021B2A_result_pack_addAllFolderChipsToPack
call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_addAllFolderChipsToPack(u32 chip_idx, u32 search_item, u32 count) {
    PackAddResult result = pack_add_chip_set_library_flag(chip_idx, search_item, count);
    return (call_pack_addChipByIdSetLibraryFlag_8021B2A_result_pack_addAllFolderChipsToPack){
        result.result, result.outcome, result.count, result.status};
}

enum {
    FOLDER_CHIPS = 30 /* chip entries in one folder record */
};

/* The toolkit's S2001c04 data, layout as this function uses it: only the number of folders. */
typedef struct {
    u8 pad_00[5];
    u8 folderCount;
} FolderCountRecord;

/* One folder's packed chip entries, layout as this function uses it. */
typedef struct {
    u16 chips[FOLDER_CHIPS];
} FolderChipRecord;

/* Add every chip of every folder to the pack, counting folders down from the folder count.
 * Returns what the final pack call returned and the folder number of the last pass
 * (the original's flags come from counting that number down). */
pack_all_folder_result add_all_folder_chips_to_pack(void) {
    s32 folder = ((FolderCountRecord *)eToolkit.S2001c04_Ptr)->folderCount;
    s32 last_folder;

    do {
        /* Folder records are laid out back to back; folder 1 is the first record. */

        FolderChipRecord *records = ((FolderChipRecord *)eToolkit.S_Chip_2002178_Ptr);
        FolderChipRecord *record = &records[folder - 1];
        s32 slot;

        for (slot = 0; slot < FOLDER_CHIPS; slot++) {
            call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack split =
                call_split9BitsFromBitfield_8021AE0_pack_addAllFolderChipsToPack(record->chips[slot]);

            call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_addAllFolderChipsToPack(split.low, split.high, 1);
        }

        last_folder = folder;
    } while (--folder > 0);

    return (pack_all_folder_result){last_folder};
}

/* pack_addAllFolderChipsToPack: returns what the last pack call left; flags from the final
 * count down of the folder number (compare of the counter with 1). */
Next pack_addAllFolderChipsToPack(void) {
    pack_all_folder_result res = add_all_folder_chips_to_pack();
    RETURN_TO_CALLER();
}

/* ── countNaviFolderChipsWithElement_8120AE8 ── */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum {
    NAVI_STATS_FOLDER_BLOCK_FIELD = 0x2D, /* NaviStats byte: which folder block the navi uses */
    FOLDER_CHIP_COUNT_countNaviFolderChipsWithElement_8120AE8 = 30
};

/* One folder block, layout as this function uses it: a packed chip halfword per slot. */
typedef struct {
    u16 chips[FOLDER_CHIP_COUNT_countNaviFolderChipsWithElement_8120AE8];
} NaviFolderBlock;

/* Chip database record, layout as this function uses it. */

/* Counts the chips in the current Navi's folder block whose element matches. */
NaviFolderElementCount count_navi_folder_chips_with_element(u32 element) {
    CurPETNaviInfo current = read_cur_pet_navi();
    NaviStatsByteResult folder_index = find_curpet_navi_stats_byte(current.navi, NAVI_STATS_FOLDER_BLOCK_FIELD);

    /* The folder pointer is read after the calls above, as the original does. */

    NaviFolderBlock *folders = ((NaviFolderBlock *)eToolkit.S_Chip_2002178_Ptr);
    NaviFolderBlock *folder = &folders[folder_index.value];

    NaviFolderElementCount result;
    result.count = 0;
    result.stats_entry = folder_index.entry;
    for (u32 slot = 0; slot < FOLDER_CHIP_COUNT_countNaviFolderChipsWithElement_8120AE8; slot++) {
        u32 chip_id = split9BitsFromBitfield(folder->chips[slot]).low;
        ChipDataPtr found = chip_data_ptr_getChip8021DA8(chip_id);

        ChipRecord *chip = found.addr;

        result.chip_stride = found.stride;
        if (chip->element == element) {
            result.count++;
        }
    }
    return result;
}

/* countNaviFolderChipsWithElement_8120AE8(r0 = element) -> r0 = count.
 * r2 and r3 end as the chip and stats lookups leave them.
 * r4-r7 are restored by the original's pop, so they are left untouched here. */
Next countNaviFolderChipsWithElement_8120AE8(void) {
    NaviFolderElementCount result = count_navi_folder_chips_with_element(R0);
    R0 = result.count;
    R2 = result.chip_stride;
    R3 = result.stats_entry;
    RETURN_TO_CALLER();
}

/* ── get_countChipsWithByte7 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline u32 call_split9BitsFromBitfield_8021AE0_get_countChipsWithByte7(u32 bitfield) {
    return split9BitsFromBitfield(bitfield).low;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum { CHIP_LIST_ENTRIES = 30, CHIP_RECORD_BYTES = 44 };

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[7];
    u8 unk_07;
} ChipByte7Record;

/* Count how many of the chips in the 30-entry chip list have byte 7 of their
 * chip data equal to wanted_byte. The wanted byte is returned alongside the count. */
CountChipsResult count_chips_with_byte7(u32 wanted_byte, const u16 *chips) {
    u32 count = 0;
    for (u32 i = 0; i < CHIP_LIST_ENTRIES; i++) {
        u32 chip_id = call_split9BitsFromBitfield_8021AE0_get_countChipsWithByte7(chips[i]);
        const ChipByte7Record *chip = (const ChipByte7Record *)chip_data_ptr_getChip8021DA8(chip_id).addr;
        if (chip->unk_07 == wanted_byte) {
            count++;
        }
    }
    CountChipsResult result = {count, wanted_byte};
    return result;
}

Next get_countChipsWithByte7(void) {
    CountChipsResult result = count_chips_with_byte7(R0, G(u16, R1));
    R0 = result.count;
    R2 = CHIP_RECORD_BYTES;
    RETURN_TO_CALLER();
}

/* ── style_getChipOverrideCode_8120B54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

PlayerStatusCounts count_players_by_status(void);
/* generated wrapper: rfu_countPlayersByStatus calls its typed function count_players_by_status directly (C values, no guest registers) */
static inline u32 call_sub_803F674(void) {
    return count_players_by_status().count_status1;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 enable_timer5(void);
/* generated wrapper: eEnableTimer5 calls its typed function enable_timer5 directly (C values, no guest registers) */
static inline void call_sub_8144D30(void) {
    enable_timer5();
}

ModeLookupResult lookup_slot_state(u32 previous_second_value);

/*
 * Determine the style-override code for a chip.
 *
 * Checks a RAM guard byte, the linked players' status, the battle effects and
 * the link slot state, then scans a table of chip ranges to map the chip to a
 * small code.
 */
enum {
    MIN_STATUS1_PLAYERS = 2,    /* from this count on, the battle effects are checked */
    REQUIRED_BATTLE_EFFECT = 8, /* battle-effects bit that lets the lookup go on */
    CHIP_RANGE_COUNT = 6,       /* the scan runs one entry past each declared table */
    CHIPS_PER_RANGE = 15,       /* consecutive chips that share one code */
    DEFAULT_CODE_INDEX = 5      /* code entry used when there is no override */
};

ChipOverride find_chip_override(u32 chip_value, u32 previous_column) {
    ChipOverride result;
    result.chip_value = chip_value;
    result.column = previous_column;

    /* Guard: a zero event byte means no override. */
    bool event_byte_clear = call_notZero_eByte200AD04();
    if (event_byte_clear) {
        result.code = byte_8120BCC[DEFAULT_CODE_INDEX];
        return result;
    }

    u32 status1_players = call_sub_803F674();
    if ((s32)status1_players >= MIN_STATUS1_PLAYERS) {
        u32 effects = call_GetBattleEffects();
        if ((effects & REQUIRED_BATTLE_EFFECT) == 0) {
            /* Effect not active: enable timer 5 and give no override. */
            call_sub_8144D30();
            result.code = byte_8120BCC[DEFAULT_CODE_INDEX];
            return result;
        }
    }

    ModeLookupResult slot = lookup_slot_state(result.chip_value);
    result.chip_value = slot.partner_slot_value;
    if (slot.is_empty != 0) {
        result.code = byte_8120BCC[DEFAULT_CODE_INDEX];
        return result;
    }

    /* Each table entry is the first chip of a range; a match takes that range's code. */
    for (u32 range = 0; range < CHIP_RANGE_COUNT; range++) {
        for (u32 column = 0; column < CHIPS_PER_RANGE; column++) {
            if (byte_8120BB4[range] + column == result.chip_value) {
                result.code = byte_8120BCC[range];
                result.column = column;
                return result;
            }
        }
    }

    /* No range holds the chip: the column is left one past the last one tried. */
    result.code = byte_8120BCC[DEFAULT_CODE_INDEX];
    result.column = CHIPS_PER_RANGE;
    return result;
}

/* The code and column only, for C callers. */
style_result_t compute_style_override(u32 chip_value, u32 previous_column) {
    ChipOverride found = find_chip_override(chip_value, previous_column);
    return (style_result_t){found.code, found.column};
}

/* style_getChipOverrideCode_8120B54(r2 = chip_value) -> r0 = style code,
 * r2 = value looked up, r3 = column found (or unchanged) */
Next style_getChipOverrideCode_8120B54(void) {
    ChipOverride result = find_chip_override(R2, R3);
    R0 = result.code;
    R2 = result.chip_value;
    R3 = result.column;
    RETURN_TO_CALLER();
}
