/*
 * battle/custom_screen_graphics.c
 * Draws the custom screen: chip names, images, icons, buttons and the Beast Out picture.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── tilemap_stampTileIndexRect_8027CCC ── */
/* unk_2035000 is a grid of u16 tile indices, read and written row by row. */
enum {
    GRID_ROW_ENTRIES = 15 /* entries in one grid row */
};

/* Stamp a width x height rectangle of running tile indices into the grid at
 * unk_2035000, starting with firstTile at (column, row).
 *
 * columnWise == 1: consecutive indices run down a column; stepping one
 *   column right advances by the rectangle's height, and the next row of the
 *   rectangle starts one index after the row above.
 * otherwise: consecutive indices run across a row, and each row continues
 *   where the row above ended.
 *
 * Returns the index that follows the filled rectangle (firstTile plus the
 * number of cells written). */
u32 fill_grid_rect(u32 column, u32 row, u32 firstTile, u32 width, u32 height, u32 columnWise) {
    u32 step = (columnWise == 1) ? height : 1; /* index change per column */

    u32 rowStart = row * GRID_ROW_ENTRIES + column; /* grid entry that begins the current row */
    u32 rowStartTile = firstTile;                   /* first index written on the current row */
    u32 tile = firstTile;                           /* running index */

    do {
        u32 cell = rowStart;
        u32 remaining = width;

        tile = rowStartTile;
        do {
            unk_2035000[cell] = tile;
            cell++;
            tile += step;
        } while (--remaining != 0);

        rowStart += GRID_ROW_ENTRIES; /* one grid row down */

        if (step == 1) {
            rowStartTile = tile; /* next row simply carries on from here */
        } else {
            rowStartTile += 1; /* next row starts one index later */
            tile -= step - 1;  /* index that follows the rectangle so far */
        }
    } while (--height != 0);

    return tile;
}

/* tilemap_stampTileIndexRect_8027CCC(r0 = column, r1 = row, r2 = first tile index, r3 = width,
 *             r4 = height, r5 = numbering order) -> r2 = index after the block.
 * The original pushes r6/r7 and pops them back before returning, so it leaves
 * them (and r0/r1/r3-r5) as the caller had them; they are simply not touched. */
Next tilemap_stampTileIndexRect_8027CCC(void) {
    R2 = fill_grid_rect(R0, R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── chip_SelectNameTextTable_8027D10 ── */
enum { CHIP_NAME_ID_MASK = 0x1FF, CHIP_NAME_INDEX_MASK = 0xFF };

/* The ninth bit of the chip ID selects the second chip-name table. */
NameTextTableSelection select_name_text_table(u32 chip_id) {
    NameTextTableSelection sel;
    u16 *const *table_slot = off_8027D2C;

    sel.index = chip_id & CHIP_NAME_ID_MASK;
    if (sel.index > CHIP_NAME_INDEX_MASK) {
        ++table_slot;
        sel.index &= CHIP_NAME_INDEX_MASK;
    }
    sel.text_table = *table_slot;
    return sel;
}

/* chip_SelectNameTextTable_8027D10(r0 = chip id) -> r0 = text table, r1 = index */
Next chip_SelectNameTextTable_8027D10(void) {
    NameTextTableSelection sel = select_name_text_table(R0);
    R0 = (u32)(uintptr_t)sel.text_table;
    R1 = sel.index;
    RETURN_TO_CALLER();
}

/* ── chip_getScript_8027D34 ── */
enum { CHIP_DESCRIPTION_ID_MASK = 0x1FF, CHIP_DESCRIPTION_INDEX_MASK = 0xFF };

/* Look up the description table and the chip's index within it. */
ChipScriptLookup chip_script_lookup(u32 chip_id) {
    ChipScriptLookup result;
    const u32 *table_entry = off_8027D50;
    u32 index = chip_id & CHIP_DESCRIPTION_ID_MASK;

    if (index > CHIP_DESCRIPTION_INDEX_MASK) {
        /* The upper half of the chip list uses the second table. */
        ++table_entry;
        index &= CHIP_DESCRIPTION_INDEX_MASK;
    }

    result.script = (u16 *)(uintptr_t)*table_entry;
    result.index = index;
    return result;
}

Next chip_getScript_8027D34(void) {
    ChipScriptLookup lookup = chip_script_lookup(R0);
    R0 = (u32)(uintptr_t)lookup.script;
    R1 = lookup.index;
    RETURN_TO_CALLER();
}

/* ── battle_countFolderChips_8027D58 ── */
/* battle_countFolderChips_8027D58: 08027D58-08027D78 THUMB, bn6f asm03_0.s:3589
 *
 * Scans the battle folder for the first 0xFFFF end marker, looking at most
 * 30 chip slots. Returns the number of chips before the marker (capped at 30),
 * the address of the slot where the scan stopped, and how many slots were
 * left unscanned. The original restores r4 with its pop, so r4 is not written. */

#define FOLDER_CHIP_SLOTS 30
#define FOLDER_END_MARKER 0xFFFF

FolderScan scan_folder_chips(void) {
    /* The scan can reach slots 28 and 29, past the 28-entry table, as the original does. */
    u32 slot = 0;
    u32 slotsLeft = FOLDER_CHIP_SLOTS;

    while (slotsLeft != 0) {
        if (eBattleFolder[slot] == FOLDER_END_MARKER) {
            break;
        }
        slot++;
        slotsLeft--;
    }

    FolderScan scan;
    scan.count = FOLDER_CHIP_SLOTS - slotsLeft;
    scan.entryAddr = A_eBattleFolder + slot * sizeof(eBattleFolder[0]);
    scan.slotsLeft = slotsLeft;
    return scan;
}

/* battle_countFolderChips_8027D58(lr) -> r0 (count), r2 (entry), r3 (slots left) */
Next battle_countFolderChips_8027D58(void) {
    FolderScan scan = scan_folder_chips();
    R0 = scan.count;
    R2 = scan.entryAddr;
    R3 = scan.slotsLeft;
    RETURN_TO_CALLER();
}

/* ── battle_customGauge_EndTurn_8027D78 ── */
void set_navi_status_gfx(u8 status_gfx);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
void post_battle_event(u32 event_kind, u32 event_arg);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);
BattleEndingCheck check_battle_ending(u32 carried_value);
u32 is_battle_flag_0x40_set(void);
u32 get_battle_mode(void);
void reset_custom_gauge_for_new_turn(void);
void reset_custom_gauge_for_link(void);
void custGauge_Init(void);
void clear_cust_gauge(void);

enum {
    HUD_CUSTOM_SCREEN = 0x80, /* the part of the display that goes away */
    /* parts of the display that come back */
    HUD_TURN_START = 0x400,
    HUD_GAUGE = 0x10,
    HUD_GAUGE_LINK = 0x20,
    HUD_GAUGE_FLAG_40 = 0x20000,
    GAUGE_BATTLE_MODE_LINK = 1,
    BATTLE_PHASE_FIRST_TURN = 1
};

static void show_hud_parts(u32 parts) {
    run_selected_routines(parts);
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(parts);
}

/* After the custom screen: put the display of the battle back, with an empty gauge of the kind that the battle needs. */
void custom_gauge_end_turn(void) {
    eToolkit.RenderInfoPtr->BG2ScrollX = 0;
    set_navi_status_gfx(0);
    run_update_handlers_dispatch_801DACC(HUD_CUSTOM_SCREEN, false);
    post_battle_event(0, 0);
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(HUD_TURN_START);
    run_selected_routines(HUD_TURN_START);
    if (check_battle_ending(0).is_ending) {
        return;
    }

    bool link = get_battle_mode() == GAUGE_BATTLE_MODE_LINK;
    if (eToolkit.BattleStatePtr->BattlePhase == BATTLE_PHASE_FIRST_TURN) {
        if (is_battle_flag_0x40_set()) {
            reset_custom_gauge_for_new_turn();
        } else if (link) {
            reset_custom_gauge_for_link();
        } else {
            custGauge_Init();
        }
    } else if (is_battle_flag_0x40_set()) {
        show_hud_parts(HUD_GAUGE_FLAG_40);
    } else {
        clear_cust_gauge();
        show_hud_parts(link ? HUD_GAUGE_LINK : HUD_GAUGE);
    }
}

/* battle_customGauge_EndTurn_8027D78() */
Next battle_customGauge_EndTurn_8027D78(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    custom_gauge_end_turn();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── getLocOfActiveChips_8027E1C ── */
enum { ACTIVE_CHIP_ENTRY_SIZE = 0xC };

/* Locate one slot's entry in the active-chip list. */
ActiveChipLoc locate_active_chip(u32 slot) {
    ActiveChipLoc loc;

    loc.entries = A_activeChipEntries;
    loc.entry = (ActiveChipEntry *)(activeChipEntries + slot * ACTIVE_CHIP_ENTRY_SIZE);
    return loc;
}

Next getLocOfActiveChips_8027E1C(void) {
    ActiveChipLoc loc = locate_active_chip(R0);
    R0 = (u32)(uintptr_t)loc.entry;
    RETURN_TO_CALLER();
}

/* ── battle_initChipSelectTurn_8027E2C ── */
BattleEmotion forward_battle_emotion(u32 alliance);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ActiveChipLoc locate_active_chip(u32 slot);

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_initChipSelectTurn_8027E2C(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void beast_update_out_counter(S20364C0 *dest);

u32 reset_battle_record(Rec_reset_battle_record_slot_array_ptr *slots, S20364C0 *screen);

void build_folder_entry_records(FolderEntryRecord *records, S20364C0 *source, u32 limit);

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C(u32 arg) {
    return sub_8015B5C_forward(arg).transformation;
}

typedef struct {
    u32 transformation;
    u32 mood;
    u32 beastOutCounter;
} call_callPossiblyGetBattleEmotion_8015B54_result;
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    BattleEmotion res = forward_battle_emotion(r0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){res.transformation, res.mood, res.beastOutCounter};
}

u32 init_beast_out_chip_entry(u32 entry, u32 slot, S20364C0 *battle_obj, u32 kind);
/* generated wrapper: battle_initBeastOutChipEntry calls its typed function init_beast_out_chip_entry directly (C values, no guest registers) */
static inline void call_battle_initBeastOutChipEntry(u32 slot, u32 entry, S20364C0 *battle_obj, u32 kind) {
    init_beast_out_chip_entry(entry, slot, battle_obj, kind);
}

u32 spawn_mirror_facing_helper(MirrorHelperSlot *slot, S20364C0 *owner);

void select_chip_table_entry(S20364C0 *obj);

void init_active_chip_entries(void);
/* generated wrapper: battle_initActiveChipEntries calls its typed function init_active_chip_entries directly (C values, no guest registers) */
static inline void call_battle_initActiveChipEntries(void) {
    init_active_chip_entries();
}

u32 find_first_free_entry(TableEntry *table, S20364C0 *owner);

u32 find_first_chip_with_flag(Rec_find_first_chip_with_flag_slot *folder_slots, S20364C0 *status);

enum {
    ACTIVE_CHIP_LIST_BYTES = 0x90 /* 12 active-chip entries of 12 bytes each */
};

/* First active-chip entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 RegularChipPending;
    u8 pad_05[7];
} TurnChipEntry;

void init_chip_select_turn(S20364C0 *chipSelect) {
    ActiveChipEntry *activeChips = locate_active_chip(0).entry;
    u32 activeChipsAddress = (uintptr_t)activeChips;
    call_ZeroFillByWord_battle_initChipSelectTurn_8027E2C(activeChipsAddress, ACTIVE_CHIP_LIST_BYTES);

    beast_update_out_counter(chipSelect);
    reset_battle_record((Rec_reset_battle_record_slot_array_ptr *)activeChips, chipSelect);

    /* Mark the first entry if the Regular Chip is still pending. */
    BattleState *battleState = eToolkit.BattleStatePtr;
    if (battleState->RegularChipPending != 0) {
        ((TurnChipEntry *)activeChips)->RegularChipPending = 1;
    }

    build_folder_entry_records((FolderEntryRecord *)activeChips, chipSelect, chipSelect->Unk_06);

    /* Determine which transformation to show on the Beast Out entry. */
    battleState = eToolkit.BattleStatePtr;
    u8 playerSide = battleState->PlayerSide;
    u32 transformation;
    if (chipSelect->ScrollPending == 0 && chipSelect->Unk_15 != 0) {
        transformation = call_battle_getPlayerEmotionPriorityThunk_8015B5C(playerSide);
    } else {
        transformation = call_callPossiblyGetBattleEmotion_8015B54(playerSide).transformation;
    }

    call_battle_initBeastOutChipEntry(transformation, activeChipsAddress, chipSelect, transformation);
    spawn_mirror_facing_helper((MirrorHelperSlot *)activeChips, chipSelect);

    /* Populate the active slots and find the initial chip selections. */
    select_chip_table_entry(chipSelect);
    call_battle_initActiveChipEntries();
    find_first_free_entry((TableEntry *)activeChips, chipSelect);
    find_first_chip_with_flag((Rec_find_first_chip_with_flag_slot *)activeChips, chipSelect);
}

Next battle_initChipSelectTurn_8027E2C(void) {
    u32 saved4 = R4, saved6 = R6, saved7 = R7;
    init_chip_select_turn(G(S20364C0, R5));
    R4 = saved4;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── resetBattleRecordSlots_8027E90 ── */
u32 get_battle_mode(void);
u32 check_event_gate(BattleState *battle_state);
EmotionCheck check_emotion(S20364C0 *actor);

enum {
    BATTLE_MODE_SINGLE = 1,
    CHIP_SLOT_COUNT = 12,
    EXTRA_CHIP_SLOT_resetBattleRecordSlots_8027E90 = 11, /* the slot whose kind depends on the battle mode */
    EXTRA_SLOT_KIND_SINGLE = 3,
    EXTRA_SLOT_KIND_OTHER = 2
};

/* Set the 12 chip slots from their template, then choose the kind of the last one by the
 * battle mode, and say there whether the emotion forbids it. screen is the Custom Screen
 * state. Returns the address after the last slot. */
u32 reset_battle_record(Rec_reset_battle_record_slot_array_ptr *slots, S20364C0 *screen) {
    for (u32 i = 0; i < CHIP_SLOT_COUNT; i++) {
        slots[i].unk_00 = dword_802A7CC[i];
        slots[i].unk_04 = 0;
        slots[i].unk_08 = 0;
    }

    Rec_reset_battle_record_slot_array_ptr *extra_slot = &slots[EXTRA_CHIP_SLOT_resetBattleRecordSlots_8027E90];
    if (get_battle_mode() == BATTLE_MODE_SINGLE) {
        if (((Rec_dword_20349A0 *)&dword_20349A0)->unk_04 == 0) {
            extra_slot->unk_00_u8 = EXTRA_SLOT_KIND_SINGLE;
        }
    } else if (check_event_gate((BattleState *)screen) != 0) {
        extra_slot->unk_07 = check_emotion(screen).allowed == 0;
        extra_slot->unk_00_u8 = EXTRA_SLOT_KIND_OTHER;
    }
    return (uintptr_t)&slots[CHIP_SLOT_COUNT];
}

Next resetBattleRecordSlots_8027E90(void) {
    R2 = reset_battle_record(G(Rec_reset_battle_record_slot_array_ptr, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_BuildFolderEntryRecords_8027EE8 ── */

/* Fill up to `limit` folder-entry records at `records` from the count in `source`.
 * Each record gets its first byte cleared and a pointer to the next battle folder
 * entry. Does nothing if the count or limit is zero. */
void build_folder_entry_records(FolderEntryRecord *records, S20364C0 *source, u32 limit) {
    s32 count = source->Unk_05;

    if (count == 0 || limit == 0) {
        return;
    }

    /* Signed minimum of count and limit. */
    if (count >= (s32)limit) {
        count = limit;
    }

    /* The shared interface passes the record buffer as a u32 address, so it
     * has to be converted to a pointer here. */
    FolderEntryRecord *record = records;
    u16 *folder_entry = eBattleFolder;

    /* count is nonzero here, so the loop always runs at least once. */
    do {
        record->unk_00 = 0;
        record->FolderEntry = folder_entry;
        record++;
        folder_entry++;
    } while (--count != 0);
}

/* battle_BuildFolderEntryRecords_8027EE8(r4 = records, r5 = source, r6 = limit).
 * r4 is returned unchanged (the original restores it from the stack). */
Next battle_BuildFolderEntryRecords_8027EE8(void) {
    build_folder_entry_records(G(FolderEntryRecord, R4), G(S20364C0, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutChipEntry ── */
/* Beast-out chip list entry: fields are at entry + 0x60 (r1 in the original).
 * Writes the entry's fields only when the battle object's state byte is 0
 * and the kind is 0x0A or 0x16. Otherwise only the common tail is written,
 * to the caller's slot pointer. Always returns entry unchanged. */
#define BEAST_OUT_ENTRY_OFFSET 0x60
#define BEAST_OUT_KIND_A       0x0A
#define BEAST_OUT_KIND_B       0x16

/* One record of the chip list; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[2];
    u8 unk_03;
    u8 unk_04;
    u8 pad_05[2];
    u8 unk_07;
    u8 pad_08[4];
    u8 unk_0C;
    u8 pad_0D;
    u8 unk_0E;
} BeastOutChipRecord;

/* The values that mark a beast out record; what each byte stands for is not known. */
enum { BEAST_OUT_UNK_00 = 8, BEAST_OUT_UNK_0C = 9, RECORD_UNK_03 = 0x0B, RECORD_UNK_0E = 7 };

u32 init_beast_out_chip_entry(u32 entry, u32 slot, S20364C0 *battle_obj, u32 kind) {
    /* both records are handed around as plain addresses */
    BeastOutChipRecord *record = (BeastOutChipRecord *)(uintptr_t)slot;

    if (battle_obj->ScrollPending != 0) {
        return entry;
    }

    if (kind == BEAST_OUT_KIND_A || kind == BEAST_OUT_KIND_B) {
        record = (BeastOutChipRecord *)(uintptr_t)(entry + BEAST_OUT_ENTRY_OFFSET);
        record->unk_00 = BEAST_OUT_UNK_00;
        record->unk_0C = BEAST_OUT_UNK_0C;
        record->unk_04 = 1 - battle_obj->ConfirmCount;
        record->unk_07 = 1;
    }

    record->unk_03 = RECORD_UNK_03;
    record->unk_0E = RECORD_UNK_0E;
    return entry;
}

/* battle_initBeastOutChipEntry(r1 = slot, r4 = entry, r5 = battle object, r7 = kind) -> r4 */
Next battle_initBeastOutChipEntry(void) {
    R4 = init_beast_out_chip_entry(R4, R1, G(S20364C0, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_initActiveChipEntries ── */
ActiveChipLoc locate_active_chip(u32 slot);
void clear_active_chip_if_mega_giga(ActiveChipSelection *object);
void update_active_chip_slot(u32 slot, Rec_update_active_chip_slot_chip_ptr *chip_ptr);
void update_regular_chip_slot(u32 slot, Rec_update_regular_chip_slot_selection *selection);

enum { LAST_ACTIVE_CHIP_SLOT = 11, ACTIVE_CHIP_TYPE_MEGA = 0x0A, ACTIVE_CHIP_TYPE_GIGA = 0x0B };

/* One 12-byte active-chip entry, layout as this function uses it. */
typedef struct {
    u8 Type;
    u8 pad_01[11];
} InitActiveChipRecord;

/* Walks the active-chip slots from the last one down to the first. Entries holding
 * a Mega or Giga chip type are skipped. For every other entry, the Mega/Giga
 * active-chip selection is cleared if needed, then the remembered chip-select
 * slots are updated so they point at usable chips. */
void init_active_chip_entries(void) {
    for (s32 slot = LAST_ACTIVE_CHIP_SLOT; slot >= 0; slot--) {
        InitActiveChipRecord *entry = (InitActiveChipRecord *)locate_active_chip(slot).entry;
        u8 chip_type = entry->Type;
        if (chip_type != ACTIVE_CHIP_TYPE_MEGA && chip_type != ACTIVE_CHIP_TYPE_GIGA) {
            clear_active_chip_if_mega_giga((ActiveChipSelection *)entry);
            update_active_chip_slot(slot, (Rec_update_active_chip_slot_chip_ptr *)entry);
            update_regular_chip_slot(slot, (Rec_update_regular_chip_slot_selection *)entry);
        }
    }
}

/* Entry point. The original restores r6 and r7 from the stack on return, so the
 * caller's values are put back here. r4 is never touched. */
Next battle_initActiveChipEntries(void) {
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    init_active_chip_entries();
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_clearActiveChipIfMegaGiga_8027F6A ── */
ActiveChipLoc locate_active_chip(u32 slot);

enum {
    ACTIVE_CHIP_NONE = 0xFF,
    ACTIVE_CHIP_KIND_MEGA = 0x0A,
    ACTIVE_CHIP_KIND_GIGA = 0x0B,
};

/* If the selected active chip is a Mega or Giga chip, reset the selection to none. */
void clear_active_chip_if_mega_giga(ActiveChipSelection *object) {
    ActiveChipSelection *selection = object;
    ActiveChipLoc chip = locate_active_chip(selection->ActiveChipSlot);
    u8 chip_kind = *(u8 *)chip.entry; /* first byte of the entry: the chip kind */

    if (chip_kind == ACTIVE_CHIP_KIND_MEGA || chip_kind == ACTIVE_CHIP_KIND_GIGA) {
        selection->ActiveChipSlot = ACTIVE_CHIP_NONE;
    }
}

/* battle_clearActiveChipIfMegaGiga_8027F6A(r7 = active-chip selection record) */
Next battle_clearActiveChipIfMegaGiga_8027F6A(void) {
    clear_active_chip_if_mega_giga(G(ActiveChipSelection, R7));
    RETURN_TO_CALLER();
}

/* ── battle_updateActiveChipSlotId_8027F84 ── */
ActiveChipLoc locate_active_chip(u32 slot);

u32 find_first_regular_chip_slot(u8 *slot_addr);
/* generated wrapper: battle_findFirstRegularChipSlot calls its typed function find_first_regular_chip_slot directly (C values, no guest registers) */
static inline u32 call_battle_findFirstRegularChipSlot(u32 slot_addr) {
    return find_first_regular_chip_slot(G(u8, slot_addr));
}

enum {
    /* active-chip entry ids that make the slot eligible for update */
    CHIP_STATE_ACTIVE_A = 0x0A,
    CHIP_STATE_ACTIVE_B = 0x0B,

    FIRST_ALT_TABLE_SLOT = 5,  /* slots from here up search the alternate table */
    DEFAULT_TABLE_SLOT = 0x0A, /* except this one, which searches the default table */

    KIND_USES_PREVIOUS_SLOT_A = 9, /* chip kinds that step an alternate-table slot back by one */
    KIND_USES_PREVIOUS_SLOT_B = 5,

    CHIP_SLOT_NONE = 0xFF
};

/* Recomputes the active chip slot for the chip at chip_ptr.
 * slot is the current lookup index; it may be decremented before the search.
 * If the search finds the same slot again, the id is cleared to CHIP_SLOT_NONE. */
void update_active_chip_slot(u32 slot, Rec_update_active_chip_slot_chip_ptr *chip_ptr) {
    ActiveChipLoc location = locate_active_chip(chip_ptr->unk_02);
    u32 state = *((u8 *)location.entry);
    if (state != CHIP_STATE_ACTIVE_A && state != CHIP_STATE_ACTIVE_B) {
        return;
    }

    /* Pick the search table. */
    u32 table_base = A_off_802A7FC;
    if (slot != DEFAULT_TABLE_SLOT && (s32)slot >= FIRST_ALT_TABLE_SLOT) {
        table_base = A_byte_802A804;
        u32 kind = chip_ptr->unk_00;
        if (kind == KIND_USES_PREVIOUS_SLOT_A || kind == KIND_USES_PREVIOUS_SLOT_B) {
            slot -= 1;
        }
    }

    u32 offset = byte_8027FD0[slot];
    u32 found = call_battle_findFirstRegularChipSlot(table_base + offset);
    if (found == slot) {
        found = CHIP_SLOT_NONE;
    }
    chip_ptr->unk_02 = found;
}

/* battle_updateActiveChipSlotId_8027F84: takes the slot index and the chip pointer. */
Next battle_updateActiveChipSlotId_8027F84(void) {
    update_active_chip_slot(R6, G(Rec_update_active_chip_slot_chip_ptr, R7));
    RETURN_TO_CALLER();
}

/* ── battle_replaceSpecialChipSelection_8027FDC ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 find_first_regular_chip_slot(u8 *slot_addr);

enum {
    SPECIAL_CHIP_ID_FIRST = 0xA,
    SPECIAL_CHIP_ID_SECOND = 0xB,
    SPECIAL_CHIP_SLOT = 10,     /* slot that always searches the first list, unshifted */
    SECOND_LIST_FIRST_SLOT = 5, /* slots from here on search the second list */
    SHIFTED_KIND_A = 4,         /* selection kinds that move the slot up by one */
    SHIFTED_KIND_B = 8,
    NO_CHIP_SLOT = 0xFF
};

/* Replace a special chip slot with the first eligible regular chip slot. */
void update_regular_chip_slot(u32 slot, Rec_update_regular_chip_slot_selection *selection) {
    ActiveChipLoc location = locate_active_chip(selection->unk_03);
    /* The active-chip entry's address is only available as a number; its first byte is the chip ID. */
    u8 chipId = *((u8 *)location.entry);
    if (chipId != SPECIAL_CHIP_ID_FIRST && chipId != SPECIAL_CHIP_ID_SECOND) {
        return;
    }

    const u8 *searchTable = byte_802A817;
    if (slot != SPECIAL_CHIP_SLOT && (s32)slot >= SECOND_LIST_FIRST_SLOT) {
        searchTable = byte_802A81F;
        u8 kind = selection->unk_00;
        if (kind == SHIFTED_KIND_B || kind == SHIFTED_KIND_A) {
            slot++;
        }
    }

    u8 offset = byte_8028028[slot];
    u32 regularSlot = find_first_regular_chip_slot(&searchTable[offset]);

    /* Clear the selection if the search returns the same slot. */
    if (regularSlot == slot) {
        regularSlot = NO_CHIP_SLOT;
    }
    selection->unk_03 = regularSlot;
}

Next battle_replaceSpecialChipSelection_8027FDC(void) {
    update_regular_chip_slot(R6, G(Rec_update_regular_chip_slot_selection, R7));
    RETURN_TO_CALLER();
}

/* ── battle_findFirstRegularChipSlot ── */
ActiveChipLoc locate_active_chip(u32 slot);

/* First byte of an active-chip entry: the two kinds that the slot scan passes over. */
enum { SPECIAL_CHIP_KIND_FIRST = 0x0A, SPECIAL_CHIP_KIND_SECOND = 0x0B };

/* battle_findFirstRegularChipSlot: starting at a slot-list pointer, skip slots whose
 * active chip is of a special kind, and return the first slot value that isn't. */
u32 find_first_regular_chip_slot(u8 *slot_addr) {
    const u8 *slot = slot_addr;

    for (;;) {
        ActiveChipLoc chip = locate_active_chip(*slot);
        u8 chip_kind = *(const u8 *)chip.entry;

        if (chip_kind != SPECIAL_CHIP_KIND_FIRST && chip_kind != SPECIAL_CHIP_KIND_SECOND) {
            return *slot;
        }

        slot++;
    }
}

/* battle_findFirstRegularChipSlot(r0 = slot list pointer) -> r0 */
Next battle_findFirstRegularChipSlot(void) {
    R0 = find_first_regular_chip_slot(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── table_findFirstOccupiedEntry_8028050 ── */
/* The table has 12 entries of 12 bytes each. An entry whose first byte is
 * one of the two empty marks is skipped. The owner's cursor position receives
 * the index of the first other entry, or CURSOR_NONE_FOUND if all are empty. */
enum { TABLE_ENTRY_COUNT = 12, ENTRY_EMPTY_MARK_A = 0x0A, ENTRY_EMPTY_MARK_B = 0x0B, CURSOR_NONE_FOUND = 0x0A };

static bool entry_is_empty(u8 mark) {
    return mark == ENTRY_EMPTY_MARK_A || mark == ENTRY_EMPTY_MARK_B;
}

/* Finds the first occupied entry of the table and stores its index as the
 * owner's cursor position. Returns the table address unchanged. */
u32 find_first_free_entry(TableEntry *table, S20364C0 *owner) {

    const TableEntry *entries = table;
    u32 index = 0;

    while (index < TABLE_ENTRY_COUNT && entry_is_empty(entries[index].Mark)) {
        index++;
    }

    owner->ChipSelectCursorPos = (index == TABLE_ENTRY_COUNT) ? CURSOR_NONE_FOUND : index;

    return (uintptr_t)table;
}

/* table_findFirstOccupiedEntry_8028050(r4 = table, r5 = owner) -> r4 */
Next table_findFirstOccupiedEntry_8028050(void) {
    R4 = find_first_free_entry(G(TableEntry, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── folder_findFirstChipWithFlag_802806C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipWordResult chip_word_if_usable(u32 chipId, u32 callerValue);
/* generated wrapper: battle_getChipWordIfUsable calls its typed function chip_word_if_usable directly (C values, no guest registers) */
static inline u32 call_battle_getChipWordIfUsable(u32 chipId) {
    return chip_word_if_usable(chipId, 0).chipWord;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_find_first_chip_with_flag_chip_data *call_getChip8021DA8_folder_findFirstChipWithFlag_802806C(
    u32 which_chip) {
    return G(Rec_find_first_chip_with_flag_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    SEARCH_SLOT_COUNT = 10,    /* folder slots examined by the search */
    CHIP_WORD_ID_MASK = 0x1FF, /* chip ID part of a chip word */
    SEARCHED_CHIP_FLAG = 0x20  /* bit looked for in the chip data flags byte */
};

/* Finds the first folder slot whose chip has the searched flag set and stores
 * its index as the chip select cursor position. Skipped if that position is
 * already non-zero; a stored index of 0 looks the same as "not set", as in the
 * original. Returns the address of status, which is never changed. */
u32 find_first_chip_with_flag(Rec_find_first_chip_with_flag_slot *folder_slots, S20364C0 *status) {
    if (status->ChipSelectCursorPos != 0) {
        return (uintptr_t)status;
    }

    for (u32 index = 0; index < SEARCH_SLOT_COUNT; index++) {
        Rec_find_first_chip_with_flag_slot *slot = &folder_slots[index];
        if (slot->unk_00 != 0) { /* non-zero: slot is not a candidate */
            continue;
        }

        u16 *slot_chip_word = slot->unk_08;
        u32 chip_word = call_battle_getChipWordIfUsable(*slot_chip_word);
        u32 chip_id = chip_word & CHIP_WORD_ID_MASK;
        Rec_find_first_chip_with_flag_chip_data *chip_data =
            call_getChip8021DA8_folder_findFirstChipWithFlag_802806C(chip_id);

        if ((chip_data->unk_09 & SEARCHED_CHIP_FLAG) != 0) {
            status->ChipSelectCursorPos = index;
            break;
        }
    }
    return (uintptr_t)status;
}

/* folder_findFirstChipWithFlag_802806C(r4 = folder slots, r5 = status) -> r5 */
Next folder_findFirstChipWithFlag_802806C(void) {
    R5 = find_first_chip_with_flag(G(Rec_find_first_chip_with_flag_slot, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── selectChipTableEntryIntoActiveSlot9_80280A2 ── */
ActiveChipLoc locate_active_chip(u32 slot);

enum {
    LAST_TABLE_CHIP_ID = 11, /* the chip table covers chip IDs 1..11 */
    ACTIVE_CHIP_SLOT = 9     /* active-chip slot that receives the table value */
};

/* layout as this function uses it: the part of the chip-select object past its header members */
typedef struct {
    u8 pad_00[0x22];
    u16 ChipTableValue; /* table value of the chosen chip */
} SelectChipTableRecord;

/* If the object's chip ID is 1..11 and that chip is not already in use,
 * copy its table value into the object and set up the active-chip slot
 * (slot 9) to point at that value. Otherwise do nothing. */
void select_chip_table_entry(S20364C0 *obj) {
    u32 chip_id = obj->ScrollPending;
    if (chip_id == 0 || chip_id > LAST_TABLE_CHIP_ID) {
        return;
    }

    u32 in_use_flags = word_20349AC; /* bit N set = chip N in use */
    if (in_use_flags & (1u << chip_id)) {
        return;
    }

    SelectChipTableRecord *record = (SelectChipTableRecord *)obj;
    record->ChipTableValue = byte_802A828[chip_id - 1];

    /* the callee returns the slot's address as a number */
    ActiveChipEntry *slot = locate_active_chip(ACTIVE_CHIP_SLOT).entry;
    slot->unk_00 = 0;
    slot->unk_04 = 0;
    slot->unk_08 = (uintptr_t)&record->ChipTableValue;
}

/* Thin adapter. r4 is restored by the original's pop, so it is never written here. */
Next selectChipTableEntryIntoActiveSlot9_80280A2(void) {
    select_chip_table_entry(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnMirrorFacingHelper_80280E0 ── */
u32 check_active_slot8_navi_ready(void);

enum { MIRROR_HELPER_KIND = 4, MIRROR_HELPER_INIT_0C = 5, MIRROR_HELPER_INIT_03 = 0xB, MIRROR_HELPER_INIT_0E = 7 };

/* Set up the mirror facing helper record when the owner is idle and the
 * active slot-8 Navi is ready. Returns the slot value unchanged. */
u32 spawn_mirror_facing_helper(MirrorHelperSlot *slot, S20364C0 *owner) {
    if (owner->ScrollPending != 0) {
        return (uintptr_t)slot;
    }

    if (check_active_slot8_navi_ready() == 0) {
        return (uintptr_t)slot;
    }

    Rec_spawn_mirror_facing_helper_record *record = &slot->helper;
    record->unk_00 = MIRROR_HELPER_KIND;
    record->unk_0C = MIRROR_HELPER_INIT_0C;

    /* Facing is 1 for the normal orientation and 0 when the owner's flag at +0x16 is set. */
    u32 facing = 1 - owner->ShuffleUseCount;
    record->unk_04 = facing;
    if (facing == 0) {
        record->unk_07 = 1;
    }

    record->unk_03 = MIRROR_HELPER_INIT_03;
    record->unk_0E = MIRROR_HELPER_INIT_0E;
    return (uintptr_t)slot;
}

Next battle_spawnMirrorFacingHelper_80280E0(void) {
    R4 = spawn_mirror_facing_helper(G(MirrorHelperSlot, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── gfx_flushDataListAndContinue_802811C ── */
void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
void queue_indexed_record_tiles(u32 record_index);

/* gfx_flushDataListAndContinue_802811C: 0802811C-0802812C THUMB, bn6f asm03_0.s:4201
 *
 * Queues the GFX data list, then queues the indexed tiles of the record
 * selected by the screen state's byte at offset 0x10. */
void flush_gfx_list_and_queue_record_tiles(u32 *gfx_list, S20364C0 *screen) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(gfx_list);

    /* The byte is read after the list is queued and serves as the tile record index here. */
    queue_indexed_record_tiles(screen->ScrollPending);
}

Next gfx_flushDataListAndContinue_802811C(void) {
    flush_gfx_list_and_queue_record_tiles(G(u32, A_off_802A744), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── gfx_queueIndexedRecordTiles_802812C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 indexed_80h_record_ptr(u32 index);
/* generated wrapper: getIndexed80hRecordPtr_8028164 calls its typed function indexed_80h_record_ptr directly (C values, no guest registers) */
static inline u32 call_getIndexed80hRecordPtr_8028164(u32 index) {
    return indexed_80h_record_ptr(index);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(u32 src, u32 dest,
                                                                                             u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

u32 permuted_record_address(u32 index);
/* generated wrapper: getPermutedRecord32_8028172 calls its typed function permuted_record_address directly (C values, no guest registers) */
static inline u32 call_getPermutedRecord32_8028172(u32 index) {
    return permuted_record_address(index);
}

/* VRAM destinations and sizes for gfx_queueIndexedRecordTiles_802812C */
#define VRAM_INDEXED_TILES_LO  0x60170E0
#define VRAM_INDEXED_TILES_HI  0x6017160
#define INDEXED_TILE_HALF_SIZE 0x40
#define PERMUTED_RECORD_SIZE   0x20

/* Queue the indexed record's two tile halves, then the permuted record's
 * 32 bytes into the IWRAM transfer buffer, for VRAM transfer. */
void queue_indexed_record_tiles(u32 record_index) {
    u32 indexed_record = call_getIndexed80hRecordPtr_8028164(record_index);
    call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(indexed_record, VRAM_INDEXED_TILES_LO,
                                                                              INDEXED_TILE_HALF_SIZE);
    call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(
        indexed_record + INDEXED_TILE_HALF_SIZE, VRAM_INDEXED_TILES_HI, INDEXED_TILE_HALF_SIZE);

    u32 permuted_record = call_getPermutedRecord32_8028172(record_index);
    call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(permuted_record, A_gfxIWRAMTransferBuffer,
                                                                              PERMUTED_RECORD_SIZE);
}

Next gfx_queueIndexedRecordTiles_802812C(void) {
    queue_indexed_record_tiles(R0);
    RETURN_TO_CALLER();
}

/* ── getIndexed80hRecordPtr_8028164 ── */
/* Size in bytes of one battle tile record. */
enum { BATTLE_TILE_RECORD_SIZE = 0x80 };

/* getIndexed80hRecordPtr_8028164: return the address of the 80h-byte record for `index`.
 * The index is first mapped through a byte table; records start at battleTileRecordTable_86F5834. */
u32 indexed_80h_record_ptr(u32 index) {
    /* Byte lookup table that maps an index to a record number */
    u32 record_index = byte_802819C[index];
    return A_battleTileRecordTable_86F5834 + record_index * BATTLE_TILE_RECORD_SIZE;
}

/* getIndexed80hRecordPtr_8028164(index) -> record pointer */
Next getIndexed80hRecordPtr_8028164(void) {
    R0 = indexed_80h_record_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── getPermutedRecord32_8028172 ── */
/* Table of 8-bit slot numbers starting at off_802818C (bn6f asm03_0.s). */

enum {
    PALETTE_RECORD_SIZE = 0x20, /* bytes per record in the battle palette record table */
};

/* Returns the address of the 0x20-byte record for table index `index`.
 * Each table byte selects a slot, and slots are laid out from battlePaletteRecordTable_86E56FC. */
u32 permuted_record_address(u32 index) {
    /* ROM permutation table of slot numbers; */
    u32 slot = off_802818C[index];
    return A_battlePaletteRecordTable_86E56FC + slot * PALETTE_RECORD_SIZE;
}

/* getPermutedRecord32_8028172(r0 = index) -> r0 = record address */
Next getPermutedRecord32_8028172(void) {
    R0 = permuted_record_address(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getChipElementData_80281A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_get_chip_element_data_chip_data *call_getChip8021DA8_battle_getChipElementData_80281A8(
    u32 which_chip) {
    return G(Rec_get_chip_element_data_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Mask of the chip id bits; the masked value 0x1FF is a sentinel meaning "no chip". */
#define CHIP_ID_MASK 0x1FF

/* Returns the element data for a chip id. The sentinel id maps to the static
 * default entry; any other id is looked up and its element field is read. */
u32 get_chip_element_data(u32 chip_id) {
    u32 index = chip_id & CHIP_ID_MASK;
    if (index == CHIP_ID_MASK) {
        return A_battleNoChipElementData_86E601C;
    }
    Rec_get_chip_element_data_chip_data *chip_data = call_getChip8021DA8_battle_getChipElementData_80281A8(index);
    return chip_data->unk_20;
}

/* battle_getChipElementData_80281A8(r0 = chip id) -> r0 = element data.
 * The lookup call clobbers r1 and r2; the original restores them from its stack,
 * so the entry values are saved here and written back before returning. */
Next battle_getChipElementData_80281A8(void) {
    u32 entry_r1 = R1;
    u32 entry_r2 = R2;
    R0 = get_chip_element_data(R0);
    R1 = entry_r1;
    R2 = entry_r2;
    RETURN_TO_CALLER();
}

/* ── gfx_QueueNextChunkedGfxTransfer_80281C4 ── */
u32 get_chip_element_data(u32 chip_id);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

/* Bytes of graphics queued by one call to the transfer queue. */
enum { GFX_CHUNK_BYTES = 0x80 };

/* Queue one chunk of a chip element's graphics for transfer to dest, and return
 * the destination of the following chunk. */
u32 queue_next_chunked_gfx_transfer(u32 chip_element_id, u32 dest) {
    u32 source = get_chip_element_data(chip_element_id);
    queue_eight_word_transfer(source, dest, GFX_CHUNK_BYTES);
    return dest + GFX_CHUNK_BYTES;
}

/* Chip element id and destination in; advanced destination out. The caller's two words are restored. */
Next gfx_QueueNextChunkedGfxTransfer_80281C4(void) {
    u32 caller_word_a = R2;
    u32 caller_word_b = R3;
    R1 = queue_next_chunked_gfx_transfer(R0, R1);
    R2 = caller_word_a;
    R3 = caller_word_b;
    RETURN_TO_CALLER();
}

/* ── sprite_CopyObjTilesToVramSlot_80281D4 ── */
u32 queue_next_chunked_gfx_transfer(u32 chip_element_id, u32 dest);

/* VRAM address of OBJ tile slot `slot`: the slot table starts at 0x600A4A0 and each slot is 0x80 bytes. */
#define OBJ_TILE_TABLE_VRAM 0x600A4A0u
#define OBJ_TILE_SLOT_BYTES 0x80u

/* Queue a chunked transfer of `source` into the OBJ tile slot `slot`.
 * The result struct carries nothing: it is zeroed, and callers ignore it. */
call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 copy_obj_tiles_to_vram_slot(
    u32 source, u32 slot) {
    u32 vram_dest = OBJ_TILE_TABLE_VRAM + slot * OBJ_TILE_SLOT_BYTES;
    queue_next_chunked_gfx_transfer(source, vram_dest);
    return (call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4){0};
}

/* sprite_CopyObjTilesToVramSlot_80281D4(r0 = source, r1 = slot); the other registers stay as they were. */
Next sprite_CopyObjTilesToVramSlot_80281D4(void) {
    copy_obj_tiles_to_vram_slot(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_queueIndexedTileBlock ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sprite_queueIndexedTileBlock(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Tile block sizes are 0x80 bytes. The source is an index into the chip icon tile
 * blocks, and the destination is an index into the sprite tile VRAM area. */
#define TILE_BLOCK_BYTES      0x80u
#define SPRITE_TILE_VRAM_BASE 0x0600A4A0u

/* Queue one 0x80-byte icon tile block from ROM to the sprite VRAM slot.
 * The transfer queue's registers are left as the callee set them. */
void queue_indexed_tile_block(u32 src_index, u32 dest_index) {
    u32 src = A_chipIconTileBlocks_8725894 + src_index * TILE_BLOCK_BYTES;
    u32 dest = SPRITE_TILE_VRAM_BASE + dest_index * TILE_BLOCK_BYTES;
    call_QueueEightWordAlignedGFXTransfer_sprite_queueIndexedTileBlock(src, dest, TILE_BLOCK_BYTES);
}

/* sprite_queueIndexedTileBlock(r0 = src index, r1 = dest index).
 * The original pushes and pops r1-r3, so they are restored to their entry values here. */
Next sprite_queueIndexedTileBlock(void) {
    u32 saved_r1 = R1;
    u32 saved_r2 = R2;
    u32 saved_r3 = R3;
    queue_indexed_tile_block(R0, R1);
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── gfx_QueueNext64ByteChunk_8028204 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_ptr_by_id(u32 record_id);
/* generated wrapper: data_getRecordPtrById_8028214 calls its typed function record_ptr_by_id directly (C values, no guest registers) */
static inline u32 call_data_getRecordPtrById_8028214(u32 record_id) {
    return record_ptr_by_id(record_id);
}

/* Field names are provisional: the callee's summary does not say what r4..r7 hold. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_gfx_QueueNext64ByteChunk_8028204(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* gfx_QueueNext64ByteChunk_8028204: 08028204-08028214 THUMB, bn6f asm03_0.s:4363.
 *
 * Queues a 64-byte graphics transfer for a record, then returns the advanced
 * destination address (dest + 0x40). The adapter reads the destination left
 * behind by the transfer call and advances it.
 * The two saved registers are restored to their entry values, matching the
 * original's pop. */

/* One chunk of a record's graphics data is 64 bytes. */
enum { GFX_CHUNK_BYTES_gfx_QueueNext64ByteChunk_8028204 = 0x40 };

/* Queue one 64-byte chunk of a record's graphics data. */
void queue_next_64_byte_chunk(u32 record_id, u32 dest) {
    u32 record = call_data_getRecordPtrById_8028214(record_id);
    call_QueueEightWordAlignedGFXTransfer_gfx_QueueNext64ByteChunk_8028204(
        record, dest, GFX_CHUNK_BYTES_gfx_QueueNext64ByteChunk_8028204);
}

/* Record id and transfer destination in. */
Next gfx_QueueNext64ByteChunk_8028204(void) {
    u32 saved_r2 = R2, saved_r3 = R3;
    queue_next_64_byte_chunk(R0, R1);
    u32 dest = R1; /* destination left behind by the transfer call */
    R1 = dest + GFX_CHUNK_BYTES_gfx_QueueNext64ByteChunk_8028204;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── data_getRecordPtrById_8028214 ── */
/* Record ids 0x1B and 0x1C both map to the special record at byte_802A700.
 * Any other id at or above 0x1C is clamped to 0x1B. Each record is 0x40 bytes
 * into the table at dword_86E591C. */
#define RECORD_ID_SPECIAL_A  0x1B
#define RECORD_ID_SPECIAL_B  0x1C
#define RECORD_ID_LAST_TABLE 0x1B
#define RECORD_SIZE_SHIFT    6

u32 record_ptr_by_id(u32 record_id) {
    if (record_id == RECORD_ID_SPECIAL_A || record_id == RECORD_ID_SPECIAL_B) {
        return A_byte_802A700;
    }

    /* Signed compare, as the original's blt does. Ids below 0x1C keep their value. */
    if ((s32)record_id >= RECORD_ID_SPECIAL_B) {
        record_id = RECORD_ID_LAST_TABLE;
    }

    return (record_id << RECORD_SIZE_SHIFT) + A_dword_86E591C;
}

/* data_getRecordPtrById_8028214(r0 = record id) -> r0 = record pointer */
Next data_getRecordPtrById_8028214(void) {
    R0 = record_ptr_by_id(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearObjVramEntry_8028238 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_next_chunked_gfx_transfer(u32 chip_element_id, u32 dest);
/* generated wrapper: gfx_QueueNextChunkedGfxTransfer_80281C4 calls its typed function queue_next_chunked_gfx_transfer directly (C values, no guest registers) */
static inline void call_gfx_QueueNextChunkedGfxTransfer_80281C4_sprite_clearObjVramEntry_8028238(u32 chip_element_id,
                                                                                                 u32 dest) {
    queue_next_chunked_gfx_transfer(chip_element_id, dest);
}

/* OBJ VRAM entries are 0xC0 bytes apart, starting at 0x6009C20. */
#define OBJ_VRAM_ENTRY_SIZE 0xC0u
#define OBJ_VRAM_ENTRY_BASE 0x6009C20u
/* Fixed argument passed as the first transfer parameter. */
#define OBJ_VRAM_CLEAR_ARG 0x1FFu

/* Queue the chunked transfer that clears OBJ VRAM entry `index`.
 * The callee's extra results (r4-r7) are left in place by the wrapper,
 * so nothing is returned here. */
void clear_obj_vram_entry(u32 index) {
    u32 entry_addr = OBJ_VRAM_ENTRY_BASE + index * OBJ_VRAM_ENTRY_SIZE;
    call_gfx_QueueNextChunkedGfxTransfer_80281C4_sprite_clearObjVramEntry_8028238(OBJ_VRAM_CLEAR_ARG, entry_addr);
}

/* sprite_clearObjVramEntry_8028238(r0 = entry index) */
Next sprite_clearObjVramEntry_8028238(void) {
    clear_obj_vram_entry(R0);
    RETURN_TO_CALLER();
}

/* ── battle_customScreenReloadFromChipEntries_8028250 ── */
ActiveChipLoc locate_active_chip(u32 slot);
CopyTilesResult reload_tile_block3_screen(void);
ChipIconPaletteResults recolor_active_chip_icons(void);
ChipIconQueueRegs queue_entry_icon_gfx(u32 dest, Rec_entry_chip_id_entry *entry);
void null_hook(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_battle_gfx(u32 dest, BattleObject *object);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_gfx_transfer_sub_80282C2(u32 dest);
u32 queue_indexed_gfx_chunk_queueIndexedGfxChunk(Rec_queue_indexed_gfx_chunk_queueIndexedGfxChunk_owner *owner,
                                                 u32 dest, GfxQueueResult_QueueEightWordAlignedGFXTransfer *transfer);
IndexedGfxChunkResult queue_indexed_gfx_chunk(Rec_queue_indexed_gfx_chunk_record *record, u32 dest);
u32 battle_end_action_setup(u32 dest);
BattleGfxChunkResult load_gfx_chunk_by_selector(u32 destination, u32 selector);

enum {
    CHIP_ENTRY_COUNT = 12,
    CHIP_GFX_VRAM_DEST = 0x6009C20,

    /* first byte of an active chip entry: which graphics handler it uses */
    ENTRY_ICON = 0,
    ENTRY_EMPTY = 1,
    ENTRY_GFX_VARIANT = 2,
    ENTRY_FIXED_GFX = 3,
    ENTRY_INDEXED_GFX = 4,
    ENTRY_UNUSED = 5,
    ENTRY_CHIP_SLOT_ICON = 6,
    ENTRY_CHIP_SLOT_ICON_ALT = 7,
    ENTRY_INDEXED_BUFFER_GFX = 8,
    ENTRY_BLANK = 9,
    ENTRY_END_ACTION = 10,
    ENTRY_SELECTED_GFX = 11
};

/* Values the reload leaves behind for its caller. */

u32 queue_chip_icon_gfx(Rec_queue_chip_icon_gfx_chip_slot *chip_slot, u32 dest);

/* Runs the graphics handler of each active chip entry, then redraws BG tile
 * block 3 (reload kind 0) or only recolors the chip icons. */
ChipReloadResult reload_chip_entries(u32 reload_kind, u32 queue_word) {
    ActiveChipEntry *entry = locate_active_chip(0).entry;
    u32 dest = CHIP_GFX_VRAM_DEST;
    ChipReloadResult reloaded;

    for (u32 remaining = CHIP_ENTRY_COUNT; remaining != 0; remaining--, entry++) {
        switch (*(const u8 *)entry) {
        case ENTRY_ICON:
            dest = queue_entry_icon_gfx(dest, (Rec_entry_chip_id_entry *)entry).next_dest;
            break;
        case ENTRY_EMPTY:
        case ENTRY_UNUSED:
        case ENTRY_BLANK:
            null_hook();
            break;
        case ENTRY_GFX_VARIANT:
            queue_word = queue_battle_gfx(dest, (BattleObject *)entry).count_address_or_queue_word;
            break;
        case ENTRY_FIXED_GFX:
            queue_word = queue_gfx_transfer_sub_80282C2(dest).count_address_or_queue_word;
            break;
        case ENTRY_INDEXED_GFX: {
            GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer;
            dest = queue_indexed_gfx_chunk_queueIndexedGfxChunk(
                (Rec_queue_indexed_gfx_chunk_queueIndexedGfxChunk_owner *)entry, dest, &transfer);
            queue_word = transfer.count_address_or_queue_word;
            break;
        }
        case ENTRY_CHIP_SLOT_ICON:
        case ENTRY_CHIP_SLOT_ICON_ALT:
            dest = queue_chip_icon_gfx((Rec_queue_chip_icon_gfx_chip_slot *)entry, dest);
            break;
        case ENTRY_INDEXED_BUFFER_GFX: {
            IndexedGfxChunkResult chunk = queue_indexed_gfx_chunk((Rec_queue_indexed_gfx_chunk_record *)entry, dest);
            dest = chunk.next_dest;
            queue_word = chunk.transfer.count_address_or_queue_word;
            break;
        }
        case ENTRY_END_ACTION:
            dest = battle_end_action_setup(dest);
            break;
        case ENTRY_SELECTED_GFX: {
            /* the number of entries left selects the chunk */
            BattleGfxChunkResult chunk = load_gfx_chunk_by_selector(dest, remaining);
            dest = chunk.destination;
            queue_word = chunk.queued.count_address_or_queue_word;
            break;
        }
        default:
            /* no handler past the end of the table */
            break;
        }
    }

    if (reload_kind != 0) {
        reloaded.last_offset = recolor_active_chip_icons().lastPalette;
        reloaded.last_word = queue_word;
    } else {
        CopyTilesResult copy = reload_tile_block3_screen();
        reloaded.last_offset = copy.offset;
        reloaded.last_word = copy.tile_ptr;
    }
    return reloaded;
}

/* Reloads the Custom screen's chip graphics from the active chip list. */
void reload_custom_screen_from_chip_entries(u32 selector) {
    reload_chip_entries(selector, 0);
}

/* r0 = reload kind. The original pops r4-r7 on exit, so they are restored to
 * their entry values here. */
Next battle_customScreenReloadFromChipEntries_8028250(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChipReloadResult reloaded = reload_chip_entries(R0, R3);
    R2 = reloaded.last_offset;
    R3 = reloaded.last_word;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipSelect_QueueEntryIconGfx_8028284 ── */
u32 get_chip_id(u32 chip_id);
u32 queue_next_chunked_gfx_transfer(u32 chip_element_id, u32 dest);
void queue_next_64_byte_chunk(u32 record_id, u32 dest);

/* chipSelect_QueueEntryIconGfx_8028284: 08028284-080282AC THUMB, bn6f asm03_0.s:4458 */

enum {
    CHIP_ENTRY_TYPE_FIXED_ICON = 2,   /* entry type that does not look up its chip for the first chunk */
    CHIP_ICON_FIXED_INDEX = 0x1FF,    /* icon index used for those entries */
    CHIP_ICON_TAIL_CHUNK_BYTES = 0x40 /* size of the last chunk queued for an icon */
};

/* The entry holds a pointer at offset 8, and that pointer refers to a halfword chip ID. */
static u32 entry_chip_id(Rec_entry_chip_id_entry *entry) {
    return *entry->unk_08;
}

/* Queue the chunked graphics for one chip-select entry's icon, starting at the given destination.
 * Returns the destination past the queued chunks, along with the entry. */
ChipIconQueueRegs queue_entry_icon_gfx(u32 dest, Rec_entry_chip_id_entry *entry) {
    u32 icon_index;
    u32 tail_dest;
    u32 tail_record;

    /* Fixed-icon entries use a set index; others look it up from their chip ID. */
    if (entry->unk_07 == CHIP_ENTRY_TYPE_FIXED_ICON) {
        icon_index = CHIP_ICON_FIXED_INDEX;
    } else {
        icon_index = get_chip_id(entry_chip_id(entry));
    }
    tail_dest = queue_next_chunked_gfx_transfer(icon_index, dest);

    /* Second lookup: the upper bits of the chip ID select the 64-byte chunk. */
    tail_record = get_chip_id(entry_chip_id(entry)) >> 9;
    queue_next_64_byte_chunk(tail_record, tail_dest);

    /* In order: destination past the last chunk, unused, the entry, unused. */
    return (ChipIconQueueRegs){tail_dest + CHIP_ICON_TAIL_CHUNK_BYTES, 0, (uintptr_t)entry, 0};
}

/* chipSelect_QueueEntryIconGfx_8028284(r1, r4 = entry) -> r1, r3, r4 */
Next chipSelect_QueueEntryIconGfx_8028284(void) {
    u32 saved_r2 = R2, saved_r3 = R3, saved_r4 = R4, saved_r6 = R6;
    R1 = queue_entry_icon_gfx(R1, G(Rec_entry_chip_id_entry, R4)).r1;
    R2 = saved_r2, R3 = saved_r3, R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── nullsub_14 ── */
/* nullsub_14 (080282AC): does nothing. Callers use it as an empty hook. */
void null_hook(void) {
}

/* nullsub_14(lr) -> (none). Returns straight to the caller. */
Next nullsub_14(void) {
    null_hook();
    RETURN_TO_CALLER();
}

/* ── battle_queueGfxVariant ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

#define GFX_VARIANT_BYTES 0x100 /* one graphics variant: 0x100 bytes of tiles */

/* battle_queueGfxVariant (0x080282AE)
 * Queues a 0x100-byte graphics transfer for a battle object. The source is
 * byte_86E79CC, or byte_86E79CC plus one variant when the object's Param4
 * field is nonzero (the object uses the second variant of the graphics).
 * The queueing itself is done by queue_eight_word_transfer, whose result is
 * passed on to the caller. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_battle_gfx(u32 dest, BattleObject *object) {
    u32 src = A_byte_86E79CC;

    if (object->Param4 != 0) {
        src += GFX_VARIANT_BYTES;
    }

    return queue_eight_word_transfer(src, dest, GFX_VARIANT_BYTES);
}

/* battle_queueGfxVariant(dest, battle object, lr) -> queue result */
Next battle_queueGfxVariant(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued = queue_battle_gfx(R1, G(BattleObject, R4));

    R3 = queued.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_queueGfx86E79CCOffset200_80282C2 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

/* Queue a 0x100-byte GFX transfer from byte_86E79CC + 0x200 into dest,
 * and hand back what the queueing call reports. */
#define GFX_TRANSFER_SRC  (A_byte_86E79CC + 0x200u)
#define GFX_TRANSFER_SIZE 0x100u

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_gfx_transfer_sub_80282C2(u32 dest) {
    return queue_eight_word_transfer(GFX_TRANSFER_SRC, dest, GFX_TRANSFER_SIZE);
}

/* battle_queueGfx86E79CCOffset200_80282C2(r1 = dest) -> r3 as the queueing call leaves it */
Next battle_queueGfx86E79CCOffset200_80282C2(void) {
    R3 = queue_gfx_transfer_sub_80282C2(R1).count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── queueIndexedGfxChunk ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    GFX_CHUNK_SIZE = 0x180 /* bytes of one battle graphics chunk */
};

/* Queue the owner's battle graphics chunk for transfer to dest.
 * Returns the destination just past the chunk, ready for the next one.
 * The result of queuing the transfer is stored in *transfer. */
u32 queue_indexed_gfx_chunk_queueIndexedGfxChunk(Rec_queue_indexed_gfx_chunk_queueIndexedGfxChunk_owner *owner,
                                                 u32 dest, GfxQueueResult_QueueEightWordAlignedGFXTransfer *transfer) {
    u32 chunk_id = owner->unk_07; /* selects the owner's chunk in the table */
    u32 src = A_IndexedBattleGfxChunks + chunk_id * GFX_CHUNK_SIZE;

    *transfer = queue_eight_word_transfer(src, dest, GFX_CHUNK_SIZE);
    return dest + GFX_CHUNK_SIZE;
}

/* queueIndexedGfxChunk(r4 = owner struct, r1 = destination) -> r1 = next destination, r3 as the transfer queue leaves it */
Next queueIndexedGfxChunk(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer;
    R1 = queue_indexed_gfx_chunk_queueIndexedGfxChunk(G(Rec_queue_indexed_gfx_chunk_queueIndexedGfxChunk_owner, R4), R1,
                                                      &transfer);
    R3 = transfer.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_queueChipIconGfx ── */
u32 get_chip_id(u32 chip_id);
u32 queue_next_chunked_gfx_transfer(u32 chip_element_id, u32 dest);
void queue_next_64_byte_chunk(u32 record_id, u32 dest);

enum {
    CHIP_SLOT_STATE_NO_CHIP = 2, /* slot state: there is no chip to read an ID from */
    NO_CHIP_ICON_INDEX = 0x1FF,  /* icon index queued for a slot with no chip */
    CHIP_CODE_CHUNK_BYTES = 0x40 /* size of the second graphics chunk */
};

/* Queue the graphics transfers that draw a chip's icon and its code-related tile.
 * A slot in the no-chip state uses a fixed icon index for the first transfer.
 * dest is the graphics destination; returns it advanced past both chunks. */
u32 queue_chip_icon_gfx(Rec_queue_chip_icon_gfx_chip_slot *chip_slot, u32 dest) {
    u32 icon_index;
    u32 chip_id;

    if (chip_slot->unk_07 == CHIP_SLOT_STATE_NO_CHIP) {
        icon_index = NO_CHIP_ICON_INDEX;
    } else {
        icon_index = get_chip_id(*chip_slot->unk_08);
    }

    dest = queue_next_chunked_gfx_transfer(icon_index, dest);

    /* The chip ID is read again; its bits above the low 9 select the 64-byte chunk. */
    chip_id = get_chip_id(*chip_slot->unk_08);
    queue_next_64_byte_chunk(chip_id >> 9, dest);

    return dest + CHIP_CODE_CHUNK_BYTES;
}

/* battle_queueChipIconGfx: 080282E8-0802830E THUMB, inputs r1 r4, no results in r0 */
Next battle_queueChipIconGfx(void) {
    u32 held_a = R2, held_b = R3, held_c = R6;
    R1 = queue_chip_icon_gfx(G(Rec_queue_chip_icon_gfx_chip_slot, R4), R1);
    R2 = held_a;
    R3 = held_b;
    R6 = held_c;
    RETURN_TO_CALLER();
}

/* ── battle_endActionSetup_8028310 ── */
u32 queue_next_chunked_gfx_transfer(u32 chip_element_id, u32 dest);
void queue_next_64_byte_chunk(u32 record_id, u32 dest);

enum {
    END_OF_ACTION_GFX_ELEMENT_ID = 0x1FF, /* graphics of the 0x80-byte chunk */
    END_OF_ACTION_GFX_RECORD_ID = 0x1D,   /* graphics of the 0x40-byte chunk that follows it */
    LAST_CHUNK_BYTES = 0x40
};

/* Queue the two graphics chunks of the end-of-action setup, one after the other.
 * Returns the destination just past the second chunk. */
u32 battle_end_action_setup(u32 dest) {
    u32 next_dest = queue_next_chunked_gfx_transfer(END_OF_ACTION_GFX_ELEMENT_ID, dest);
    queue_next_64_byte_chunk(END_OF_ACTION_GFX_RECORD_ID, next_dest);
    return next_dest + LAST_CHUNK_BYTES;
}

/* battle_endActionSetup_8028310(r1 = graphics destination) -> r1 = destination past the queued chunks */
Next battle_endActionSetup_8028310(void) {
    u32 saved_r2 = R2;
    u32 saved_r3 = R3;
    R1 = battle_end_action_setup(R1);
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── battle_loadGfxChunkBySelector_8028320 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_repeated_gfx_row(u32 src, u32 dest, u32 rowCount);

enum {
    BATTLE_GFX_FIXED_CHUNK_OFFSET = 0x300,
    BATTLE_GFX_FIXED_CHUNK_SIZE = 0x100,
    BATTLE_GFX_ROW_COUNT = 3,
    BATTLE_GFX_ROW_SIZE = 0x40,
    BATTLE_GFX_ROWS_SIZE = BATTLE_GFX_ROW_COUNT * BATTLE_GFX_ROW_SIZE
};

/* Queue the fixed graphics chunk (selector 1) or else three rows from the graphics table. */
BattleGfxChunkResult load_gfx_chunk_by_selector(u32 destination, u32 selector) {
    BattleGfxChunkResult result;

    if (selector == 1) {
        result.queued = queue_eight_word_transfer(A_byte_86E79CC + BATTLE_GFX_FIXED_CHUNK_OFFSET, destination,
                                                  BATTLE_GFX_FIXED_CHUNK_SIZE);
        result.destination = destination;
        return result;
    }

    queue_repeated_gfx_row(A_byte_802A700, destination, BATTLE_GFX_ROW_COUNT);

    /* The destination moves past the three rows; callers also receive the row count. */
    result.queued = (GfxQueueResult_QueueEightWordAlignedGFXTransfer){BATTLE_GFX_ROW_COUNT, 0, 0};
    result.destination = destination + BATTLE_GFX_ROWS_SIZE;
    return result;
}

/* battle_loadGfxChunkBySelector_8028320(r1 = destination, r7 = selector) -> r1, r3 */
Next battle_loadGfxChunkBySelector_8028320(void) {
    BattleGfxChunkResult result = load_gfx_chunk_by_selector(R1, R7);
    R1 = result.destination;
    R3 = result.queued.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_queueIndexedGfxChunk ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

/* Each indexed battle graphics chunk is 0x180 bytes of tile data. */
#define INDEXED_GFX_CHUNK_SIZE 0x180

/* Queue the record's graphics chunk for transfer to `dest`.
 * Returns the destination just past the chunk, ready for the next one. */
IndexedGfxChunkResult queue_indexed_gfx_chunk(Rec_queue_indexed_gfx_chunk_record *record, u32 dest) {
    u32 chunk_index = record->unk_07;
    u32 src = A_battleIndexedGfxChunks_86E4D9C + chunk_index * INDEXED_GFX_CHUNK_SIZE;
    IndexedGfxChunkResult result;

    result.transfer = queue_eight_word_transfer(src, dest, INDEXED_GFX_CHUNK_SIZE);
    result.next_dest = dest + INDEXED_GFX_CHUNK_SIZE;
    return result;
}

/* battle_queueIndexedGfxChunk(r1 = dest, r4 = record) -> r1 = next dest
 * (r3 is what the transfer queueing returns) */
Next battle_queueIndexedGfxChunk(void) {
    IndexedGfxChunkResult result = queue_indexed_gfx_chunk(G(Rec_queue_indexed_gfx_chunk_record, R4), R1);
    R1 = result.next_dest;
    R3 = result.transfer.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── bg_ReloadTileBlock3Screen_80283B0 ── */
ChipIconPaletteResults recolor_active_chip_icons(void);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Reload the screen in tile block 3: recolor the active chip icons on the
 * custom screen, then copy a 15x6 rectangle of tile ids into the background
 * block at column 0, row 13. */
CopyTilesResult reload_tile_block3_screen(void) {
    enum {
        BLOCK3_START_COL = 0,
        BLOCK3_START_ROW = 13,
        BLOCK3_INDEX = 3,
        BLOCK3_COPY_WIDTH = 15,
        BLOCK3_COPY_HEIGHT = 6,
    };

    recolor_active_chip_icons();
    return copy_background_tile_block(BLOCK3_START_COL, BLOCK3_START_ROW, BLOCK3_INDEX, unk_2035186, BLOCK3_COPY_WIDTH,
                                      BLOCK3_COPY_HEIGHT);
}

/* bg_ReloadTileBlock3Screen_80283B0 (080283B0): no arguments. r4 and r5 are
 * preserved for the caller; r2 and r3 are left as the tile copy ends. */
Next bg_ReloadTileBlock3Screen_80283B0(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    CopyTilesResult copy = reload_tile_block3_screen();
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── recolorActiveChipIcons_80283C8 ── */
/* recolorActiveChipIcons_80283C8: set the sprite palettes of the ten active-chip (custom screen) icons
 * from each slot's kind byte. Kinds 1-3 keep whatever palette their icon already has; kind 0xA uses
 * the standard palette; kinds 0/6/7 pick between the standard and an alternate palette via the flag
 * byte of the slot; any other kind uses a third palette. The chosen palette goes into the top six bits
 * of the four attribute halfwords of the slot's icon sprites; the low ten bits are kept. */

enum {
    ACTIVE_CHIP_SLOT_COUNT = 10,

    /* slot kinds that leave the icon's palette alone */
    SLOT_KIND_KEEP_FIRST = 1,
    SLOT_KIND_KEEP_SECOND = 2,
    SLOT_KIND_KEEP_THIRD = 3,

    /* slot kind that always takes the standard palette */
    SLOT_KIND_ALWAYS_STANDARD = 0xA,

    /* slot kinds whose palette depends on the slot's flag byte (besides kind 0) */
    SLOT_KIND_FLAGGED_SECOND = 6,
    SLOT_KIND_FLAGGED_THIRD = 7,

    ATTR_KEEP_MASK = 0x3FF, /* low 10 bits of each attribute halfword are kept */

    /* indices into the palette halfword table at byte_8028470 */
    PALETTE_STANDARD = 0,
    PALETTE_ALTERNATE = 1,
    PALETTE_OTHER = 2
};

/* one active-chip entry (12 bytes), layout as this function uses it */
typedef struct {
    u8 kind;
    u8 pad_01[6];
    u8 useAlternatePalette;
    u8 pad_08[4];
} ActiveChipSlot;

ActiveChipLoc locate_active_chip(u32 slot);

/* Replace the palette bits of one attribute halfword; returns the halfword stored. */
static u16 set_attr_palette(u16 *attr, u16 palette) {
    u16 value = (*attr & ATTR_KEEP_MASK) | palette;
    *attr = value;
    return value;
}

ChipIconPaletteResults recolor_active_chip_icons(void) {
    const ActiveChipSlot *chip = (const ActiveChipSlot *)locate_active_chip(0).entry;

    ChipIconPaletteResults out;
    out.lastAttrStored = 0;
    out.lastPalette = 0;

    for (u32 slot = 0; slot < ACTIVE_CHIP_SLOT_COUNT; slot++, chip++) {
        out.lastPalette = 0; /* a slot that is skipped reports no palette */

        u8 kind = chip->kind;
        out.lastAttrStored = kind;

        if (kind == SLOT_KIND_KEEP_FIRST || kind == SLOT_KIND_KEEP_SECOND || kind == SLOT_KIND_KEEP_THIRD) {
            continue; /* these kinds keep the palette they already have */
        }

        int paletteIndex;
        if (kind == SLOT_KIND_ALWAYS_STANDARD) {
            paletteIndex = PALETTE_STANDARD;
        } else if (kind == 0 || kind == SLOT_KIND_FLAGGED_SECOND || kind == SLOT_KIND_FLAGGED_THIRD) {
            paletteIndex = (chip->useAlternatePalette == 1) ? PALETTE_ALTERNATE : PALETTE_STANDARD;
        } else {
            paletteIndex = PALETTE_OTHER;
        }

        /* this slot's icon sprites */
        ActiveChipIconAttrs *icon = off_802843C[slot];
        u16 palette = byte_8028470[paletteIndex];

        set_attr_palette(&icon->firstAttr[0], palette);
        set_attr_palette(&icon->firstAttr[1], palette);
        set_attr_palette(&icon->secondAttr[0], palette);
        out.lastAttrStored = set_attr_palette(&icon->secondAttr[1], palette);
        out.lastPalette = palette;
    }

    return out;
}

Next recolorActiveChipIcons_80283C8(void) {
    ChipIconPaletteResults out = recolor_active_chip_icons();
    R2 = out.lastPalette;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCustomScreenChipPickerEffect_8028476 ── */
u32 queue_chip_panel_gfx(u32 chipAndCode);
u32 draw_custom_chip_preview(u32 chip_index);
u32 do_palette_gfx_and_sheets(S20364C0 *state);
ActiveChipLoc locate_active_chip(u32 slot);
u32 get_chip_id(u32 chip_id);
u32 load_chip_use_gfx(void);
void load_custom_screen_gfx(u32 *last_transfer_size, u32 *selection_sheet_3_row_count);
u32 beastout_loadSelectionScreenChipUseGfx_typed(void);
u32 load_beastout_selection_screen_gfx(void);

/* What a place of the custom screen holds. */
enum {
    PLACE_CHIP = 0,
    PLACE_BEAST_OUT = 1,
    PLACE_CROSS = 2,
    PLACE_KIND_3 = 3,
    PLACE_KIND_4 = 4,
    PLACE_KIND_5 = 5,
    PLACE_PREVIEW_6 = 6,
    PLACE_PREVIEW_7 = 7,
    PLACE_KIND_8 = 8,
    PLACE_KIND_9 = 9
};

/* Show what is under the cursor of the custom screen in the picture panel. */
void run_active_chip(S20364C0 *screen) {
    const ActiveChipEntry *place = locate_active_chip(screen->ChipSelectCursorPos).entry;
    const u16 *folder_slot = (const u16 *)(uintptr_t)place->unk_08;
    u32 transfer_size, row_count; /* nobody needs these here */

    switch (place->unk_00) {
    case PLACE_CHIP:
        queue_chip_panel_gfx(get_chip_id(*folder_slot));
        break;
    case PLACE_BEAST_OUT:
        do_palette_gfx_and_sheets(screen);
        break;
    case PLACE_CROSS:
        beastout_loadSelectionScreenChipUseGfx_typed();
        break;
    case PLACE_KIND_3:
        load_custom_screen_gfx(&transfer_size, &row_count);
        break;
    case PLACE_KIND_4:
    case PLACE_KIND_5:
        load_beastout_selection_screen_gfx();
        break;
    case PLACE_PREVIEW_6:
    case PLACE_PREVIEW_7:
        draw_custom_chip_preview(*folder_slot);
        break;
    case PLACE_KIND_8:
    case PLACE_KIND_9:
        load_chip_use_gfx();
        break;
    default:
        break;
    }
}

/* battleObject_runCustomScreenChipPickerEffect_8028476(r5 = custom screen) */
Next battleObject_runCustomScreenChipPickerEffect_8028476(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_active_chip(G(S20364C0, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_loadChipPanelGfx_80284E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NameTextTableSelection select_name_text_table(u32 chip_id);

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

ChipEffectResult dispatch_chip_effect(u32 which_chip, u32 alliance, u32 leftover);
/* generated wrapper: battle_chipEffectDispatcher_80109A4 calls its typed function dispatch_chip_effect directly (C values, no guest registers) */
static inline u32 call_battle_chipEffectDispatcher_80109A4(u32 which_chip, u32 alliance) {
    return dispatch_chip_effect(which_chip, alliance, 0).value;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

void queue_repeated_gfx_row(u32 src, u32 dest, u32 rowCount);
/* generated wrapper: battle_loadGfxChunkBySelectorWithRows_802868C calls its typed function queue_repeated_gfx_row directly (C values, no guest registers) */
static inline void call_battle_loadGfxChunkBySelectorWithRows_802868C(u32 src, u32 dest, u32 rowCount) {
    queue_repeated_gfx_row(src, dest, rowCount);
}

/* battleObject_loadChipPanelGfx_80284E2 (0x080284E2): queue the graphics for one chip panel:
 * name text, icon, frame row, code letter, element, and the power digits. */

#define CHIP_PANEL_NAME_VRAM       0x6009360 /* chip name text destination */
#define CHIP_PANEL_ICON_VRAM       0x6009560 /* chip icon destination */
#define CHIP_PANEL_ICON_BYTES      0x540
#define CHIP_PANEL_CODE_VRAM       0x6009AA0 /* chip code tiles destination */
#define CHIP_PANEL_ELEMENT_VRAM    0x6009AE0 /* element tiles destination */
#define CHIP_PANEL_ROWS_VRAM       0x6009B60 /* digit-slot rows chunk destination */
#define CHIP_PANEL_DIGITS_VRAM     0x6009BE0 /* first digit tile destination (counts down) */
#define CHIP_PANEL_CHIP_ID_MASK    0x1FF
#define CHIP_PANEL_SPECIAL_ID      0x55 /* this chip always shows the fixed value 0xAAA */
#define CHIP_PANEL_SPECIAL_DISPLAY 0xAAA

enum {
    NAME_TEXT_WIDTH_battleObject_loadChipPanelGfx_80284E2 = 8,
    NAME_TEXT_LINES_battleObject_loadChipPanelGfx_80284E2 = 1,
    NAME_TEXT_PALETTE_OFFSET_battleObject_loadChipPanelGfx_80284E2 = 8,
    CHIP_CLASS_LAST_NORMAL = 2,       /* classes above this use the first frame row */
    CHIP_FLAG_ALTERNATE_FRAME = 0x20, /* selects its own frame row */
    CHIP_FLAGS_SHOW_POWER = 0x12,     /* either bit: draw the power digits */
    FRAME_ROW_DEFAULT = 0,
    FRAME_ROW_ALTERNATE = 3,
    FRAME_ROW_BYTES = 0x20,
    ICON_PALETTE_BYTES = 0x20,
    CODE_INDEX_OUT_OF_TABLE = 0x1C,
    CODE_INDEX_LAST = 0x1B,
    CODE_TILES_BYTES = 0x40,
    ELEMENT_TILES_BYTES = 0x80,
    ELEMENT_PALETTE_BYTES = 0xC,
    COPY_WORD_ALIGNED_TYPE = 3,
    POWER_DIGIT_SLOTS = 3,
    DIGIT_MASK = 0xF,
    DIGIT_BITS = 4,
    DIGIT_TILE_BYTES = 0x40
};

/* Chip data entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u8 ChipElement;
    u8 ChipClass;
    u8 pad_08[1];
    u8 EffectFlags;
    u8 pad_0A[0x1A];
    u32 IconGfx; /* 0 = no icon */
    u32 IconPalette;
} ChipPanelRecord;

/* What the panel load hands back: the size of its last copy, and the menu values. */
typedef struct {
    u32 last_copy_size;
    chip_panel_regs menu;
} ChipPanelExit;

/* Panel frame row: the default for classes above 2, the alternate one when its flag is set, else the class. */
static u32 chip_panel_row(const ChipPanelRecord *chip) {
    u32 chipClass = chip->ChipClass;
    if (chipClass > CHIP_CLASS_LAST_NORMAL) {
        return FRAME_ROW_DEFAULT;
    }
    if (chip->EffectFlags & CHIP_FLAG_ALTERNATE_FRAME) {
        return FRAME_ROW_ALTERNATE;
    }
    return chipClass;
}

/* Queue all of the panel's graphics. Returns the size of the last copy it sized:
 * a digit tile, or the element palette when no digits are drawn. */
u32 queue_chip_panel_gfx(u32 chipAndCode) {
    /* Chip name text */
    NameTextTableSelection nameText = select_name_text_table(chipAndCode);
    render_text_entry(nameText.text_table, nameText.index, A_byte_203C4E0, CHIP_PANEL_NAME_VRAM,
                      NAME_TEXT_WIDTH_battleObject_loadChipPanelGfx_80284E2,
                      NAME_TEXT_LINES_battleObject_loadChipPanelGfx_80284E2, A_dword_86B7AE0,
                      NAME_TEXT_PALETTE_OFFSET_battleObject_loadChipPanelGfx_80284E2);

    /* Chip data and the value that drives the digits */
    u32 chipId = chipAndCode & CHIP_PANEL_CHIP_ID_MASK;
    u32 playerSide = eToolkit.BattleStatePtr->PlayerSide;
    u32 power = call_battle_chipEffectDispatcher_80109A4(chipId, playerSide);
    const ChipPanelRecord *chip = (const ChipPanelRecord *)chip_data_ptr_getChip8021DA8(chipId).addr;

    /* Chip icon, only when the chip has one */
    u32 iconGfx = chip->IconGfx;
    if (iconGfx != 0) {
        queue_eight_word_transfer(iconGfx, CHIP_PANEL_ICON_VRAM, CHIP_PANEL_ICON_BYTES);
        queue_eight_word_transfer(chip->IconPalette, A_unk_3001AA0, ICON_PALETTE_BYTES);
    }

    /* Panel frame row */
    queue_eight_word_transfer(chip_panel_row(chip) * FRAME_ROW_BYTES + A_chipPanelGfxRows_86E587C, A_iGfxTransferBuffer,
                              FRAME_ROW_BYTES);

    /* Chip code letter */
    u32 codeIndex = chipAndCode >> 9;
    if (codeIndex == CODE_INDEX_OUT_OF_TABLE) {
        codeIndex = CODE_INDEX_LAST;
    }
    queue_eight_word_transfer(codeIndex * CODE_TILES_BYTES + A_chipPanelGfxTable_86E2E98, CHIP_PANEL_CODE_VRAM,
                              CODE_TILES_BYTES);

    /* Element tiles and their palette */
    u32 powerFlags = chip->EffectFlags & CHIP_FLAGS_SHOW_POWER;
    u32 element = chip->ChipElement;
    queue_eight_word_transfer(element * ELEMENT_TILES_BYTES + A_chipPanelGfxVariants_86E3598, CHIP_PANEL_ELEMENT_VRAM,
                              ELEMENT_TILES_BYTES);
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(element * ELEMENT_PALETTE_BYTES + A_chipAttrPanelTiles_86E3B18,
                                                   A_unk_3001AD4, ELEMENT_PALETTE_BYTES, COPY_WORD_ALIGNED_TYPE);
    u32 lastCopySize = ELEMENT_PALETTE_BYTES;

    /* Power digits: the nibbles to draw (lowest first) and how many */
    u32 nibbles = 0;
    u32 digitCount = 0;
    if (powerFlags != 0) {
        if (chipAndCode == CHIP_PANEL_SPECIAL_ID) {
            nibbles = CHIP_PANEL_SPECIAL_DISPLAY;
            digitCount = POWER_DIGIT_SLOTS;
        } else {
            nibbles = bcd_convert_memory_bcdConvert(power, 0, 0).packed_digits;
            digitCount = call_countHexDigits_8000C5C(nibbles);
        }
    }

    /* Load the panel chunk for the digit slots not in use (none when all are used) */
    u32 emptySlots = POWER_DIGIT_SLOTS - digitCount;
    if (emptySlots != 0) {
        call_battle_loadGfxChunkBySelectorWithRows_802868C(A_byte_802A6C0, CHIP_PANEL_ROWS_VRAM, emptySlots);
    }

    /* One tile per digit, destinations counting down */
    u32 digitDest = CHIP_PANEL_DIGITS_VRAM;
    for (u32 i = 0; i < digitCount; i++) {
        u32 digit = nibbles & DIGIT_MASK;
        nibbles >>= DIGIT_BITS;
        queue_eight_word_transfer(digit * DIGIT_TILE_BYTES + A_battleNumberDigitTiles_86E411C, digitDest,
                                  DIGIT_TILE_BYTES);
        lastCopySize = DIGIT_TILE_BYTES;
        digitDest -= DIGIT_TILE_BYTES;
    }

    return lastCopySize;
}

/* Load the panel and collect what the custom menu gets back. */
static ChipPanelExit load_chip_panel(u32 chipAndCode, u32 menuSlot, u32 custMenu, u32 menuTable, u32 menuParam) {
    ChipPanelExit result;
    result.last_copy_size = queue_chip_panel_gfx(chipAndCode);
    /* No digits remain to draw; the menu's values are handed back as they were */
    result.menu = (chip_panel_regs){0, menuSlot, custMenu, menuTable, menuParam};
    return result;
}

chip_panel_regs load_chip_panel_gfx(u32 chipAndCode, u32 menuSlot, u32 custMenu, u32 menuTable, u32 menuParam) {
    return load_chip_panel(chipAndCode, menuSlot, custMenu, menuTable, menuParam).menu;
}

Next battleObject_loadChipPanelGfx_80284E2(void) {
    ChipPanelExit result = load_chip_panel(R0, R4, R5, R6, R7);
    R2 = result.last_copy_size;
    R3 = result.menu.r3;
    R4 = result.menu.r4;
    R5 = result.menu.r5;
    R6 = result.menu.r6;
    R7 = result.menu.r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawCustomChipPreview ── */
NameTextTableSelection select_name_text_table(u32 chip_id);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);

enum {
    CHIP_ID_MASK_battle_drawCustomChipPreview = 0x1FF, /* bits of the chip index that select the chip */
    NAME_TEXT_VRAM = 0x6009360,                        /* where the chip name is rendered */
    NAME_TEXT_WIDTH = 8,
    NAME_TEXT_LINES = 1,
    NAME_TEXT_PALETTE_OFFSET = 8,
    CHIP_IMAGE_VRAM = 0x6009560, /* where the chip picture goes */
    CHIP_IMAGE_SIZE = 0x540,
    CHIP_PALETTE_SIZE = 0x20
};

/* Chip data record, layout as this function uses it: the preview graphics sources. */
typedef struct {
    u8 pad_00[0x24];
    u32 ImageSrc;
    u32 PaletteSrc;
} ChipPreviewRecord;

enum { SELECTION_SHEET_3_ROW_COUNT_battle_drawCustomChipPreview = 3 };

/* battle_drawCustomChipPreview: 080285FE-0802868C THUMB, bn6f asm03_0.s:5067
 * Draws the custom chip preview: renders the chip's name text, queues the chip's
 * graphics if it has any, then loads the selection screen sprite sheets.
 * Only the low 9 bits of the chip index select the chip data.
 * Returns the last transfer size if graphics were queued, else the size of a
 * chip data entry (the value the original leaves behind). */
u32 draw_custom_chip_preview(u32 chip_index) {
    /* Look up the name text for this chip, then render it. */
    NameTextTableSelection name_text = select_name_text_table(chip_index);
    render_text_entry(name_text.text_table, name_text.index, A_byte_203C4E0, NAME_TEXT_VRAM, NAME_TEXT_WIDTH,
                      NAME_TEXT_LINES, A_dword_86B7AE0, NAME_TEXT_PALETTE_OFFSET);

    /* Queue the chip's picture and palette when the chip data has them. */
    ChipDataPtr found = chip_data_ptr_getChip8021DA8(chip_index & CHIP_ID_MASK_battle_drawCustomChipPreview);
    const ChipPreviewRecord *chip = (const ChipPreviewRecord *)found.addr;
    u32 left_over = found.stride;
    u32 image_src = chip->ImageSrc;
    if (image_src != 0) {
        queue_eight_word_transfer(image_src, CHIP_IMAGE_VRAM, CHIP_IMAGE_SIZE);
        queue_eight_word_transfer(chip->PaletteSrc, A_unk_3001AA0, CHIP_PALETTE_SIZE);
        left_over = CHIP_PALETTE_SIZE;
    }

    /* Load the selection screen sprite sheets (always). */
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();

    return left_over;
}

/* Values the original's push/pop keeps for the caller. */
typedef struct {
    u32 first, second, third, fourth;
} CallerValues;

/* Thin adapter: r0 = chip index. r4-r7 are read before any callee runs and
 * written back afterwards. */
Next battle_drawCustomChipPreview(void) {
    CallerValues saved = {R4, R5, R6, R7};
    R2 = draw_custom_chip_preview(R0);
    R3 = SELECTION_SHEET_3_ROW_COUNT_battle_drawCustomChipPreview; /* what the call leaves there */
    R4 = saved.first;
    R5 = saved.second;
    R6 = saved.third;
    R7 = saved.fourth;
    RETURN_TO_CALLER();
}

/* ── battle_loadGfxChunkBySelectorWithRows_802868C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battle_loadGfxChunkBySelectorWithRows_802868C(u32 src,
                                                                                                       u32 dest,
                                                                                                       u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Bytes per transfer, also the step between destination rows */
#define GFX_ROW_BYTES 0x40

/* Queue the same 0x40-byte graphics row `rowCount` times, to consecutive
 * destinations. The count is tested after each transfer, so it must be nonzero. */
void queue_repeated_gfx_row(u32 src, u32 dest, u32 rowCount) {
    do {
        call_QueueEightWordAlignedGFXTransfer_battle_loadGfxChunkBySelectorWithRows_802868C(src, dest, GFX_ROW_BYTES);
        dest += GFX_ROW_BYTES;
    } while (--rowCount != 0);
}

/* battle_loadGfxChunkBySelectorWithRows_802868C(r0 = source, r1 = destination, r3 = row count)
 * r0-r3 come back unchanged. */
Next battle_loadGfxChunkBySelectorWithRows_802868C(void) {
    u32 src = R0, dest = R1, entryR2 = R2, rowCount = R3;
    queue_repeated_gfx_row(src, dest, rowCount);
    R0 = src; /* the transfer calls overwrite these; restore them */
    R1 = dest;
    R2 = entryR2;
    R3 = rowCount;
    RETURN_TO_CALLER();
}

/* ── beastout_LoadSelectionScreenSpriteSheets_802869E ── */
void queue_repeated_gfx_row(u32 src, u32 dest, u32 rowCount);

/* Sprite-sheet VRAM destinations for the battle selection screen. */
#define SELECTION_SHEET_VRAM_1 0x6009AA0
#define SELECTION_SHEET_VRAM_2 0x6009AE0
#define SELECTION_SHEET_VRAM_3 0x6009B60

/* Number of consecutive VRAM rows filled for each selection-screen sprite sheet. */
enum {
    SELECTION_SHEET_1_ROW_COUNT = 1,
    SELECTION_SHEET_2_ROW_COUNT = 2,
    SELECTION_SHEET_3_ROW_COUNT = 3,
};

/* Load the three selection-screen sprite sheets, each repeating one source row over its own number of rows. */
void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void) {
    queue_repeated_gfx_row(A_byte_802A6C0, SELECTION_SHEET_VRAM_1, SELECTION_SHEET_1_ROW_COUNT);
    queue_repeated_gfx_row(A_byte_802A680, SELECTION_SHEET_VRAM_2, SELECTION_SHEET_2_ROW_COUNT);
    queue_repeated_gfx_row(A_byte_802A6C0, SELECTION_SHEET_VRAM_3, SELECTION_SHEET_3_ROW_COUNT);
}

/* beastout_LoadSelectionScreenSpriteSheets_802869E: 0802869E-080286D4 THUMB, bn6f asm03_0.s:5059
 * inputs: lr; outputs: r2 r3 r4 r5 r6 r7; preserved: r2 r4 r5 r6 r7 */
Next beastout_LoadSelectionScreenSpriteSheets_802869E(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
    R3 = SELECTION_SHEET_3_ROW_COUNT;
    RETURN_TO_CALLER();
}

/* ── beastout_QueuePaletteGFXAndSheets_80286D4 ── */
void load_one_sprite_tile_row(void);
enum { SELECTION_SHEET_3_ROW_COUNT_beastout_QueuePaletteGFXAndSheets_80286D4 = 3 };

/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_sub_80287D2(void) {
    load_one_sprite_tile_row();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_load_selection_screen_sprite_sheets(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

enum { SELECTION_TILES_VRAM = 0x6009560, SELECTION_TILES_SIZE = 0x540, SELECTION_PALETTE_SIZE = 0x20 };

/* Queue the tile graphics and palette for the Beast Out selection screen (the variant
 * depends on whether any chips are selected), then load its sprite sheets.
 * Returns the size of the palette transfer. */
u32 do_palette_gfx_and_sheets(S20364C0 *state) {
    call_sub_80287D2();
    u32 variant = (state->NumChipsSelected != 0) ? 1 : 0;
    queue_eight_word_transfer(off_8028708[variant], SELECTION_TILES_VRAM, SELECTION_TILES_SIZE);
    queue_eight_word_transfer(off_8028714[variant], A_unk_3001AA0, SELECTION_PALETTE_SIZE);
    call_load_selection_screen_sprite_sheets();
    return SELECTION_PALETTE_SIZE;
}

Next beastout_QueuePaletteGFXAndSheets_80286D4(void) {
    R2 = do_palette_gfx_and_sheets(G(S20364C0, R5));
    R3 = SELECTION_SHEET_3_ROW_COUNT_beastout_QueuePaletteGFXAndSheets_80286D4; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── beastout_loadSelectionScreenChipUseGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
enum { SELECTION_SHEET_3_ROW_COUNT_beastout_loadSelectionScreenChipUseGfx = 3 };

/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_loadOneSpriteTileRow_80287D2(void) {
    load_one_sprite_tile_row();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
ActiveChipLoc locate_active_chip(u32 slot);

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_beastout_LoadSelectionScreenSpriteSheets_802869E(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

enum {
    CHIP_USE_GFX_VRAM = 0x6009560, /* VRAM tile area of the chip-use art */
    CHIP_USE_GFX_SIZE = 0x540,
    SELECTED_CHIP_SLOT = 11,                                     /* active-chip list entry whose icon is shown */
    CHIP_ICON_SIZE_beastout_loadSelectionScreenChipUseGfx = 0x20 /* bytes per icon sheet */
};

/* Beast-out selection screen: load the chip-use graphics, then the selected
 * chip's icon sheet, and finally reload the screen's sprite sheets.
 * Returns the size of the icon transfer, which the caller finds afterwards. */
u32 beastout_loadSelectionScreenChipUseGfx_typed(void) {
    call_loadOneSpriteTileRow_80287D2();

    queue_eight_word_transfer(A_beastoutSelectionScreenChipUseGfx, CHIP_USE_GFX_VRAM, CHIP_USE_GFX_SIZE);

    ActiveChipEntry *chip = locate_active_chip(SELECTED_CHIP_SLOT).entry;
    u32 iconSrc = A_dword_8725814 + chip->unk_06 * CHIP_ICON_SIZE_beastout_loadSelectionScreenChipUseGfx;

    queue_eight_word_transfer(iconSrc, A_unk_3001AA0, CHIP_ICON_SIZE_beastout_loadSelectionScreenChipUseGfx);

    call_beastout_LoadSelectionScreenSpriteSheets_802869E();

    return CHIP_ICON_SIZE_beastout_loadSelectionScreenChipUseGfx;
}

/* beastout_loadSelectionScreenChipUseGfx: - -> r2, r3 */
Next beastout_loadSelectionScreenChipUseGfx(void) {
    R2 = beastout_loadSelectionScreenChipUseGfx_typed();
    R3 = SELECTION_SHEET_3_ROW_COUNT_beastout_loadSelectionScreenChipUseGfx; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── beastout_loadCustomScreenGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
enum { SELECTION_SHEET_3_ROW_COUNT_beastout_loadCustomScreenGfx = 3 };

/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_loadOneSpriteTileRow_80287D2_beastout_loadCustomScreenGfx(void) {
    load_one_sprite_tile_row();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadCustomScreenGfx(
    u32 *selection_sheet_3_row_count) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
    *selection_sheet_3_row_count = SELECTION_SHEET_3_ROW_COUNT_beastout_loadCustomScreenGfx;
}

enum {
    CUSTOM_SCREEN_TILES_VRAM = 0x6009560, /* destination in sprite VRAM */
    CUSTOM_SCREEN_TILES_BYTES = 0x540,
    CUSTOM_SCREEN_SPRITE_BUFFER_BYTES = 0x20
};

/* beastout_loadCustomScreenGfx: 08028754-08028772 THUMB, bn6f asm03_0.s:5266.
 * Queues the custom screen's tile graphics and sprite buffer for transfer, then
 * loads the selection screen sprite sheets.
 * last_transfer_size receives the size of the sprite buffer transfer, before the
 * sheets are loaded.
 * selection_sheet_3_row_count is set from the last load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E call. */
void load_custom_screen_gfx(u32 *last_transfer_size, u32 *selection_sheet_3_row_count) {
    call_loadOneSpriteTileRow_80287D2_beastout_loadCustomScreenGfx();

    /* Tile graphics to sprite VRAM. */
    queue_eight_word_transfer(A_beastoutCustomScreenTiles_87225B4, CUSTOM_SCREEN_TILES_VRAM, CUSTOM_SCREEN_TILES_BYTES);

    /* Sprite buffer data to work RAM at unk_3001AA0. */
    queue_eight_word_transfer(A_beastoutCustomScreenSpriteBuffer_87257D4, A_unk_3001AA0,
                              CUSTOM_SCREEN_SPRITE_BUFFER_BYTES);
    *last_transfer_size = CUSTOM_SCREEN_SPRITE_BUFFER_BYTES;

    call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadCustomScreenGfx(selection_sheet_3_row_count);
}

Next beastout_loadCustomScreenGfx(void) {
    load_custom_screen_gfx(&R2, &R3);
    RETURN_TO_CALLER();
}

/* ── beastout_loadChipUseGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
enum { SELECTION_SHEET_3_ROW_COUNT_beastout_loadChipUseGfx = 3 };

/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_loadOneSpriteTileRow_80287D2_beastout_loadChipUseGfx(void) {
    load_one_sprite_tile_row();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadChipUseGfx(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

#define CHIP_PREVIEW_VRAM       0x6009560 /* object VRAM slot for the chip preview tiles */
#define CHIP_PREVIEW_TILES_SIZE 0x540
#define CHIP_PREVIEW_PAL_SIZE   0x20 /* one 16-colour palette */

/* Load the graphics used while the Beast Out chip selection is in use:
 * a sprite tile row, the chip preview tiles and palette, and the
 * selection screen sprite sheets.
 * Returns the size of the last queued transfer (the palette), which the
 * original leaves behind for its caller. */
u32 load_chip_use_gfx(void) {
    call_loadOneSpriteTileRow_80287D2_beastout_loadChipUseGfx();
    queue_eight_word_transfer(A_chipPreviewTilesBase_8733E74, CHIP_PREVIEW_VRAM, CHIP_PREVIEW_TILES_SIZE);
    queue_eight_word_transfer(A_gfxData_87343D4, A_unk_3001AA0, CHIP_PREVIEW_PAL_SIZE);
    call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadChipUseGfx();
    return CHIP_PREVIEW_PAL_SIZE;
}

/* beastout_loadChipUseGfx() -> the palette transfer size; the rest is as the callees leave it */
Next beastout_loadChipUseGfx(void) {
    R2 = load_chip_use_gfx();
    R3 = SELECTION_SHEET_3_ROW_COUNT_beastout_loadChipUseGfx; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── beastout_loadSelectionScreenGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);

#define BEASTOUT_TILES_VRAM   0x6009560
#define BEASTOUT_TILES_SIZE   0x540
#define BEASTOUT_PALETTE_SIZE 0x20

enum { SELECTION_SHEET_3_ROW_COUNT_beastout_loadSelectionScreenGfx = 3 };

/* Load the graphics for the Beast Out selection screen: one sprite tile row,
 * the selection tiles (to VRAM), their palette block (to its RAM buffer),
 * then the sprite sheets. Returns the size of the palette block.
 * The original also fetches a byte from the caller's struct, but only parks it
 * on the stack and discards it, so nothing here depends on it. */
u32 load_beastout_selection_screen_gfx(void) {
    load_one_sprite_tile_row();
    queue_eight_word_transfer(A_beastoutSelectionScreenTileGfxA, BEASTOUT_TILES_VRAM, BEASTOUT_TILES_SIZE);
    queue_eight_word_transfer(A_beastOutSelectionSpriteTileRow_8725854, A_unk_3001AA0, BEASTOUT_PALETTE_SIZE);
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
    return BEASTOUT_PALETTE_SIZE;
}

Next beastout_loadSelectionScreenGfx(void) {
    R2 = load_beastout_selection_screen_gfx();
    R3 = SELECTION_SHEET_3_ROW_COUNT_beastout_loadSelectionScreenGfx; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── loadOneSpriteTileRow_80287D2 ── */
void queue_repeated_gfx_row(u32 src, u32 dest, u32 rowCount);
/* generated wrapper: battle_loadGfxChunkBySelectorWithRows_802868C calls its typed function queue_repeated_gfx_row directly (C values, no guest registers) */
static inline void call_sprite_descriptor_fill(void) {
    queue_repeated_gfx_row((u32)A_byte_802A6C0, 0x6009360, 8);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_queue_sprite_tile_gfx(void) {
    queue_eight_word_transfer((u32)A_chipPanelGfxRows_86E587C, (u32)A_iGfxTransferBuffer, 0x20);
}

/* Queue a sprite tile row into VRAM and prime the sprite descriptor slot. */
void load_one_sprite_tile_row(void) {
    call_sprite_descriptor_fill();
    call_queue_sprite_tile_gfx();
}

/* loadOneSpriteTileRow_80287D2(r2, r4, r5, r6, r7, lr) -> r4 r5 r6 r7 (preserved) */
Next loadOneSpriteTileRow_80287D2(void) {
    load_one_sprite_tile_row();
    RETURN_TO_CALLER();
}

/* ── battle_custMenuDispatchSelection_8028820 ── */
ActiveChipLoc locate_active_chip(u32 slot);
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);
BButtonOffsets compute_bbutton_offsets(BattleObject *obj);
PairTableArgs load_const_args_and_pair_table(void);
TextBoxSetup get_textbox_setup(void);
Sub8028968Result sub_8028968_values(void);
Params8028938 get_params_8028938(void);

enum { /* kinds of places on the custom screen, the entries of jt_802886C */
       PLACE_KIND_CHIP = 0,
       PLACE_KIND_OK = 1,
       PLACE_KIND_2 = 2,
       PLACE_KIND_3_battle_custMenuDispatchSelection_8028820 = 3,
       PLACE_KIND_4_battle_custMenuDispatchSelection_8028820 = 4,
       PLACE_KIND_5_battle_custMenuDispatchSelection_8028820 = 5,
       PLACE_KIND_6 = 6,
       PLACE_KIND_7 = 7,
       PLACE_KIND_8_battle_custMenuDispatchSelection_8028820 = 8,
       PLACE_KIND_9_battle_custMenuDispatchSelection_8028820 = 9,
       CURSOR_CORNERS = 4,
       CURSOR_MARGIN = 3,
       CURSOR_X_SHIFT = 16,
       CURSOR_TILE = 0xB764,
       CURSOR_BLINK_SHIFT = 3 /* the other picture every 8 frames */
};

/* Where the cursor is, and its two pictures of four corners each. */
typedef struct {
    u32 x;
    u32 y;
    const u32 *corners;
} CursorFrame;

static CursorFrame cursor_frame(S20364C0 *screen, u32 place_kind) {
    switch (place_kind) {
    case PLACE_KIND_OK: {
        PairTableArgs args = load_const_args_and_pair_table();
        return (CursorFrame){args.first_arg, args.second_arg, (const u32 *)(uintptr_t)args.pair_table};
    }
    case PLACE_KIND_2: {
        TextBoxSetup box = get_textbox_setup();
        return (CursorFrame){box.box_x, box.box_y, (const u32 *)(uintptr_t)box.entry_table};
    }
    case PLACE_KIND_3_battle_custMenuDispatchSelection_8028820: {
        Sub8028968Result place = sub_8028968_values();
        return (CursorFrame){place.x, place.y, (const u32 *)(uintptr_t)place.corners};
    }
    case PLACE_KIND_4_battle_custMenuDispatchSelection_8028820:
    case PLACE_KIND_5_battle_custMenuDispatchSelection_8028820:
    case PLACE_KIND_8_battle_custMenuDispatchSelection_8028820:
    case PLACE_KIND_9_battle_custMenuDispatchSelection_8028820: {
        Params8028938 params = get_params_8028938();
        return (CursorFrame){params.value0, params.value1, (const u32 *)(uintptr_t)params.data};
    }
    case PLACE_KIND_CHIP:
    case PLACE_KIND_6:
    case PLACE_KIND_7:
    default: {
        BButtonOffsets place = compute_bbutton_offsets((BattleObject *)screen);
        return (CursorFrame){place.verticalOffset, place.horizontalOffset,
                             (const u32 *)(uintptr_t)place.offsetTableAddr};
    }
    }
}

/* Draw the cursor of the custom screen around the place that it is on. */
void draw_cust_menu_selection(S20364C0 *screen) {
    CursorFrame frame = cursor_frame(screen, locate_active_chip(screen->ChipSelectCursorPos).entry->unk_00);
    u32 picture = (screen->StepTimer >> CURSOR_BLINK_SHIFT) & 1;
    u32 position = ((frame.x - CURSOR_MARGIN) << CURSOR_X_SHIFT) + (frame.y - CURSOR_MARGIN);
    const u32 *corners = &frame.corners[picture * CURSOR_CORNERS];

    for (s32 corner = CURSOR_CORNERS - 1; corner >= 0; corner--) {
        fifo_push_record16(corners[corner] + position, CURSOR_TILE + picture, 1, 0);
    }
}

/* battle_custMenuDispatchSelection_8028820(r5 = custom screen) */
Next battle_custMenuDispatchSelection_8028820(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_cust_menu_selection(G(S20364C0, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_computeBButtonOffsets_8028894 ── */
/* Battle-object B-button offsets: the B-button chip slot byte (Param4) selects a row.
 * Slots from BBUTTON_COLUMN2_FIRST_SLOT up use the second column set (base
 * BBUTTON_COLUMN2_BASE, slot rebased to 0). Returns the offset pair plus the address
 * of the offset table, which the caller reads through the table register. */
enum {
    BBUTTON_COLUMN2_FIRST_SLOT = 5,
    BBUTTON_COLUMN2_BASE = 0x18,
    BBUTTON_HORIZONTAL_BASE = 0x68,
    BBUTTON_VERTICAL_BASE = 8,
};

BButtonOffsets compute_bbutton_offsets(BattleObject *obj) {
    BButtonOffsets result;
    u32 columnBase = 0;
    u32 slot = obj->Param4; /* B-button chip slot */

    if (slot >= BBUTTON_COLUMN2_FIRST_SLOT) {
        columnBase = BBUTTON_COLUMN2_BASE;
        slot -= BBUTTON_COLUMN2_FIRST_SLOT;
    }

    result.verticalOffset = (slot << 4) + BBUTTON_VERTICAL_BASE;
    result.horizontalOffset = columnBase + BBUTTON_HORIZONTAL_BASE;
    result.offsetTableAddr = A_byte_80288B0;
    return result;
}

/* battleObject_computeBButtonOffsets_8028894(r5 = battle object) -> r0, r1, r6 */
Next battleObject_computeBButtonOffsets_8028894(void) {
    BButtonOffsets offsets = compute_bbutton_offsets(G(BattleObject, R5));
    R0 = offsets.verticalOffset;
    R1 = offsets.horizontalOffset;
    R6 = offsets.offsetTableAddr;
    RETURN_TO_CALLER();
}

/* ── loadConstArgsAndPairTable_80288D0 ── */
/* Two constant arguments for the caller's next operation (dialog or animation
 * parameters), and the address of the 16-entry byte pair table. */
enum {
    PAIR_TABLE_ARG_FIRST = (0x58 + 3),  /* 0x5B */
    PAIR_TABLE_ARG_SECOND = (0x70 - 2), /* 0x6E */
};

/* Returns the two constant arguments and the pair table address.
 * The original's flag results are clobbered by callers, so none are reported. */
PairTableArgs load_const_args_and_pair_table(void) {
    PairTableArgs args;
    args.first_arg = PAIR_TABLE_ARG_FIRST;
    args.second_arg = PAIR_TABLE_ARG_SECOND;
    args.pair_table = A_byte_80288E4; /* pair table used by the caller */
    return args;
}

/* loadConstArgsAndPairTable_80288D0: returns the two constant arguments and the
 * pair table address to the caller. */
Next loadConstArgsAndPairTable_80288D0(void) {
    PairTableArgs args = load_const_args_and_pair_table();
    R0 = args.first_arg;
    R1 = args.second_arg;
    R6 = args.pair_table;
    RETURN_TO_CALLER();
}

/* ── chatbox_getWindowLayout_8028904 ── */
/* chatbox_getWindowLayout_8028904: returns a fixed set-up for a text/message box:
 *   r0 = 0x5B and r1 = 0x87 (box coordinates: x=91, y=135),
 *   r6 = address of the byte table at byte_8028918 (entry data used by the caller).
 * The constants are the tail of "mov r0,#0x58; add r0,#3" / "mov r1,#0x88; sub r1,#1". */

enum {
    TEXTBOX_X = 0x5B, /* message window x: 0x58 + 3 in the original */
    TEXTBOX_Y = 0x87, /* message window y: 0x88 - 1 in the original */
};

TextBoxSetup get_textbox_setup(void) {
    TextBoxSetup setup;
    setup.box_x = TEXTBOX_X;
    setup.box_y = TEXTBOX_Y;
    setup.entry_table = A_byte_8028918;
    return setup;
}

/* chatbox_getWindowLayout_8028904(lr = return address) -> r0, r1, r6 */
Next chatbox_getWindowLayout_8028904(void) {
    TextBoxSetup setup = get_textbox_setup();
    R0 = setup.box_x;
    R1 = setup.box_y;
    R6 = setup.entry_table;
    RETURN_TO_CALLER();
}

/* ── customMenu_getPairCoordParams_8028938 ── */
/* Fixed constants of the custom menu's coordinate-pair parameter set.
 * Their game meaning is not known yet; they are named by role only. */
enum {
    CUSTOM_MENU_CONST0 = 0x38, /* returned in r0 */
    CUSTOM_MENU_CONST1 = 0x80, /* returned in r1 */
};

/* The fixed parameter set this routine hands to its caller. */

/* Return the two constants and the address of the byte table that follows
 * the function in ROM. */
Params8028938 get_params_8028938(void) {
    Params8028938 params;

    params.value0 = CUSTOM_MENU_CONST0;
    params.value1 = CUSTOM_MENU_CONST1;
    params.data = A_byte_8028948;
    return params;
}

/* customMenu_getPairCoordParams_8028938() -> r0 = 0x38, r1 = 0x80, r6 = byte_8028948 */
Next customMenu_getPairCoordParams_8028938(void) {
    Params8028938 params = get_params_8028938();
    R0 = params.value0;
    R1 = params.value1;
    R6 = params.data;
    RETURN_TO_CALLER();
}
