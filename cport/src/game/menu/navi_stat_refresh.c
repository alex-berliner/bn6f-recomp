/*
 * menu/navi_stat_refresh.c
 * Recomputes the stats of the current navi from its items and programs.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── pet_copyNaviStatsToCurrent_8120BE4 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    DEFAULT_PET_NAVI = 0,
    /* NaviStats byte offsets of the settings carried over to the active navi */
    SHARED_STAT_LONE_OFFSET = 0x09,
    SHARED_STAT_BLOCK_FIRST_OFFSET = 0x2D,
    SHARED_STAT_BLOCK_SECOND_OFFSET = 0x2E,
    SHARED_STAT_BLOCK_THIRD_OFFSET = 0x2F,
    SHARED_STAT_BLOCK_LAST_OFFSET = 0x30
};

/* Copy five PET navi stat bytes from the default PET navi to the currently
 * selected one. All reads happen before the target lookup, and the writes
 * follow in the same order. */
CopiedNaviStats copy_default_navi_stats(void) {
    u8 lone = find_curpet_navi_stats_byte(DEFAULT_PET_NAVI, SHARED_STAT_LONE_OFFSET).value;
    u8 block_first = find_curpet_navi_stats_byte(DEFAULT_PET_NAVI, SHARED_STAT_BLOCK_FIRST_OFFSET).value;
    u8 block_second = find_curpet_navi_stats_byte(DEFAULT_PET_NAVI, SHARED_STAT_BLOCK_SECOND_OFFSET).value;
    u8 block_third = find_curpet_navi_stats_byte(DEFAULT_PET_NAVI, SHARED_STAT_BLOCK_THIRD_OFFSET).value;
    u8 block_last = find_curpet_navi_stats_byte(DEFAULT_PET_NAVI, SHARED_STAT_BLOCK_LAST_OFFSET).value;

    /* Target: the navi currently selected on the PET. */
    u8 target_navi = read_cur_pet_navi().navi;

    store_cur_pet_navi_stats_byte(target_navi, SHARED_STAT_LONE_OFFSET, lone);
    store_cur_pet_navi_stats_byte(target_navi, SHARED_STAT_BLOCK_FIRST_OFFSET, block_first);
    store_cur_pet_navi_stats_byte(target_navi, SHARED_STAT_BLOCK_SECOND_OFFSET, block_second);
    store_cur_pet_navi_stats_byte(target_navi, SHARED_STAT_BLOCK_THIRD_OFFSET, block_third);
    NaviStatsSlot slot = store_cur_pet_navi_stats_byte(target_navi, SHARED_STAT_BLOCK_LAST_OFFSET, block_last);

    return (CopiedNaviStats){block_last, slot.entry};
}

void copy_pet_navi_stats(void) {
    copy_default_navi_stats();
}

/* pet_copyNaviStatsToCurrent_8120BE4() -> r2 = last byte copied, r3 = address of the stats record written */
Next pet_copyNaviStatsToCurrent_8120BE4(void) {
    CopiedNaviStats copied = copy_default_navi_stats();
    R2 = copied.last_value;
    R3 = (u32)(uintptr_t)copied.last_entry;
    RETURN_TO_CALLER();
}

/* ── gfx_fillTilemapConsecutiveBanded_8120C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_gfx_fillTilemapConsecutiveBanded_8120C94(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clears width * rows halfwords of the tilemap, then writes consecutive tile numbers in
 * two-row bands: each column puts tile in the upper row and tile + 1 in the row
 * below it, advancing tile by 2 per column. The row loop runs at least once.
 * dest and tilemap are the same buffer: its address for the fill, and its entries. */
void fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(u32 dest, u16 *tilemap, u32 width, u32 rows,
                                                                  u32 first_tile) {
    u32 stride = width << 1; /* bytes per tilemap row */
    u32 tile = first_tile;
    s32 row = 0;

    call_ZeroFillByHalfword_gfx_fillTilemapConsecutiveBanded_8120C94(dest, stride * rows);

    do {
        s32 column = 0;
        do {
            tilemap[column] = tile;
            tile++;
            tilemap[width + column] = tile;
            tile++;
            column++;
        } while (column < (s32)width);

        /* Advance past the two rows just written. */
        tilemap += width + column;
        row++;
    } while (row < (s32)rows);
}

/* gfx_fillTilemapConsecutiveBanded_8120C94(r0 = dest, r1 = width, r2 = rows, r3 = first tile)
 * The original's final pop {r4-r7,pc} restores r5, r6 and r7 to their entry values,
 * so this routine leaves them unchanged and writes no output registers. */
Next gfx_fillTilemapConsecutiveBanded_8120C94(void) {
    fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(R0, G(u16, R0), R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceAnimTableBy0xFF_8120CC8 ── */
/* Marker byte that ends the animation table data. */
enum { ANIM_TABLE_END_MARKER = 0xFF };

/* Read one byte out of an animation table at the given index. A 0xFF byte
 * marks the end of the table: when the caller's index lands on it, the read
 * wraps around to the table's first byte and the index reported back to the
 * caller becomes 0; otherwise the requested index passes through untouched. */

anim_table_read_result read_anim_table_byte(u32 index, u8 *table) {
    anim_table_read_result res;
    u32 first = table[index];

    res.tested = first;
    if (first == ANIM_TABLE_END_MARKER) {
        res.byte = table[0]; /* wrap around to the first table byte */
        res.index = 0;
    } else {
        res.byte = first;
        res.index = index;
    }
    return res;
}

/* battleObject_advanceAnimTableBy0xFF_8120CC8(index, table) ->
 *   index (0 when the slot held the end marker), byte read,
 *   table pointer copy, index copy; carry/overflow as the original's
 *   compare against 0xFF leaves them (carry set iff the first byte read was 0xFF,
 *   overflow clear). */
Next battleObject_advanceAnimTableBy0xFF_8120CC8(void) {
    R2 = R1;
    R3 = R0;
    anim_table_read_result res = read_anim_table_byte(R0, G(u8, R1));
    R0 = res.index;
    R1 = res.byte;
    RETURN_TO_CALLER();
}

/* ── petNaviTryGiveElementFolder_8120D10 ── */
u32 s_chip_entry_address(u32 index);
/* generated wrapper: get_sChipEntryAt calls its typed function s_chip_entry_address directly (C values, no guest registers) */
static inline u32 call_get_sChipEntryAt(u32 index) {
    return s_chip_entry_address(index);
}

ChipLimitCheck check_element_chip_limits(u32 element);
/* generated wrapper: petNaviCheckElementChipLimits calls its typed function check_element_chip_limits directly (C values, no guest registers) */
static inline bool call_petNaviCheckElementChipLimits(u32 element) {
    ChipLimitCheck result = check_element_chip_limits(element);
    return result.over_limit == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviFolderElementCount count_navi_folder_chips_with_element(u32 element);
void give_folder(u32 folder_id);
FolderSlotScan scan_folder_slots(u32 key);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Result codes of the element folder check (0 means nothing needed doing). */
enum {
    ELEMENT_FOLDER_NOT_NEEDED = 0,
    ELEMENT_FOLDER_KEPT = 0x0F,   /* the folder is already held and was left as is */
    ELEMENT_FOLDER_GIVEN = 0x10,  /* the folder was handed out */
    ELEMENT_FOLDER_REGIVEN = 0x11 /* the held folder failed the chip check, so it was given again */
};

enum {
    ELEMENT_FOLDER_ID = 0x22,
    FOLDER_SLOT_COUNT = 3,
    FIRST_LIMITED_ELEMENT = 1,
    SECOND_LIMITED_ELEMENT = 2,
    NAVI_STAT_ELEMENT1_LIMIT = 0x0B,
    NAVI_STAT_ELEMENT2_LIMIT = 0x0C,
    NAVI_STAT_ELEMENT_FOLDER = 0x2D /* folder slot holding the element folder */
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[5];
    u8 FolderCount;
} FolderInventoryRecord;

/* True if the navi's folder has more chips of this element than its stat allows. */
static bool exceeds_element_limit(u32 navi, u32 limit_stat, u32 element, NaviFolderElementCount *chips) {
    s32 limit = find_curpet_navi_stats_byte(navi, limit_stat).value;
    *chips = count_navi_folder_chips_with_element(element);
    return (s32)chips->count > limit;
}

static u32 folder_count(void) {
    return ((FolderInventoryRecord *)eToolkit.S2001c04_Ptr)->FolderCount;
}

/* Hand out the element folder and return the slot it went into (the newest one). */
static u32 give_element_folder(void) {
    give_folder(ELEMENT_FOLDER_ID);
    return folder_count() - 1;
}

/* True if the folder in this slot fails the element chip limit check (Z clear). */
static bool held_folder_fails_check(u32 slot) {
    u32 entry = call_get_sChipEntryAt(slot);
    bool check = call_petNaviCheckElementChipLimits(entry);
    return !check;
}

/* If the current PET navi's folder is over either element chip limit, make sure
 * it has the element folder and record which slot that folder is in.
 * A nonzero skip_check keeps an already held folder without checking its chips. */
ElementFolderOutcome try_give_element_folder(u32 skip_check) {
    u32 navi = read_cur_pet_navi().navi;
    NaviFolderElementCount chips;
    ElementFolderOutcome outcome;
    NaviStatsSlot stats;
    u32 slot;

    if (!exceeds_element_limit(navi, NAVI_STAT_ELEMENT1_LIMIT, FIRST_LIMITED_ELEMENT, &chips) &&
        !exceeds_element_limit(navi, NAVI_STAT_ELEMENT2_LIMIT, SECOND_LIMITED_ELEMENT, &chips)) {
        outcome.code = ELEMENT_FOLDER_NOT_NEEDED;
        outcome.slot_or_chip_stride = chips.chip_stride;
        outcome.stats_entry = chips.stats_entry;
        return outcome;
    }

    outcome.code = ELEMENT_FOLDER_KEPT;
    if (folder_count() == 1) {
        outcome.code = ELEMENT_FOLDER_GIVEN;
        slot = give_element_folder();
    } else {
        /* slot of the element folder if it is already held */
        slot = scan_folder_slots(ELEMENT_FOLDER_ID).slotIndex;
        if ((s32)slot >= FOLDER_SLOT_COUNT) {
            outcome.code = ELEMENT_FOLDER_GIVEN;
            slot = give_element_folder();
        } else if (skip_check == 0 && held_folder_fails_check(slot)) {
            outcome.code = ELEMENT_FOLDER_REGIVEN;
            slot = give_element_folder();
        }
    }

    stats = store_cur_pet_navi_stats_byte(navi, NAVI_STAT_ELEMENT_FOLDER, slot);
    outcome.slot_or_chip_stride = slot;
    outcome.stats_entry = (uintptr_t)stats.entry;
    return outcome;
}

/* petNaviTryGiveElementFolder_8120D10(r0 = skip chip check) -> r1 = result code, flags */
Next petNaviTryGiveElementFolder_8120D10(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    ElementFolderOutcome outcome = try_give_element_folder(R0);
    R1 = outcome.code;
    R2 = outcome.slot_or_chip_stride;
    SET_FLAGS_ADD(R1, 0);                        /* N/Z from the result, C and V clear */
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7; /* some callees can leave these changed */
    RETURN_TO_CALLER();
}

/* ── petNaviCheckElementChipLimits ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_petNaviCheckElementChipLimits(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_petNaviCheckElementChipLimits(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

CountChipsResult count_chips_with_byte7(u32 wanted_byte, const u16 *chips);
/* generated wrapper: get_countChipsWithByte7 calls its typed function count_chips_with_byte7 directly (C values, no guest registers) */
static inline u32 call_get_countChipsWithByte7(u32 wanted_byte, u32 chips) {
    return count_chips_with_byte7(wanted_byte, G(u16, chips)).count;
}

enum {
    /* NaviStats byte offsets of the folder's per-class chip limits */
    STAT_MEGA_CHIP_LIMIT = 0x0B,
    STAT_GIGA_CHIP_LIMIT = 0x0C,

    /* chip class, byte 7 of a chip's data record */
    CHIP_CLASS_MEGA = 1,
    CHIP_CLASS_GIGA = 2
};

/* Result of the chip-limit check. over_limit is 1 if a chip count exceeds its
 * limit, else 0. count and limit are the operands of the last comparison the
 * original made; that comparison sets the condition flags. */

/* Checks a folder's Mega and Giga chip counts against the current PET navi's
 * two limits, Mega first; stops at the first limit exceeded. */
ChipLimitCheck check_element_chip_limits(u32 folder_chips) {
    ChipLimitCheck check;
    u32 navi = call_GetCurPETNavi_petNaviCheckElementChipLimits();

    check.limit = call_GetCurPETNaviStatsByte_petNaviCheckElementChipLimits(navi, STAT_MEGA_CHIP_LIMIT);
    check.count = call_get_countChipsWithByte7(CHIP_CLASS_MEGA, folder_chips);
    check.over_limit = 1;
    if ((s32)check.count > (s32)check.limit) {
        return check;
    }

    check.limit = call_GetCurPETNaviStatsByte_petNaviCheckElementChipLimits(navi, STAT_GIGA_CHIP_LIMIT);
    check.count = call_get_countChipsWithByte7(CHIP_CLASS_GIGA, folder_chips);
    check.over_limit = 0;
    if ((s32)check.count > (s32)check.limit) {
        check.over_limit = 1;
    }
    return check;
}

/* petNaviCheckElementChipLimits(r0 = folder chips) -> r0 = 1 if over a limit, else 0.
 * The original moves the result into r0 and tests it: N and Z of it, C and V clear. */
Next petNaviCheckElementChipLimits(void) {
    ChipLimitCheck check = check_element_chip_limits(R0);
    R0 = check.over_limit;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── reloadCurNaviBaseStats_8120df0 ── */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
void init_navi_by_side(u32 side, u32 navi_index);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
u32 find_progress_stage_flag_index(void);
u32 reload_cur_navi_effects(void);

enum {
    STAT_CUR_HP = 0x40, /* the 16-bit HP stat; the other listed stats are bytes */
    STAT_MAX_HP = 0x42,
    STAT_BASE_HP = 0x3E,
    STAT_ID_A = 0x0A,
    STAT_ID_B = 0x0B,
    STAT_ID_C = 0x0C,
    EVENT_163_HIGH = 1, /* event flag 0x163, passed as two bytes */
    EVENT_163_LOW = 0x63,
    MAP_GROUP_LIMIT = 0x80, /* map groups >= this do not get HP restored */
    SAVED_STAT_SLOTS = 16
};

#define STAT_TABLE_END 0xFFFFFFFF

static ReloadOutcome make_outcome(u32 value, u32 stat_field, u32 stat_value, u32 compared, u32 compared_with,
                                  u32 lookup_address) {
    ReloadOutcome outcome = {{value, stat_field, stat_value, compared, compared_with}, lookup_address};
    return outcome;
}

/* Final step: if the map group allows it, set the navi's current HP to the stage HP. */
static ReloadOutcome restore_hp_if_in_map(u32 navi, u32 stage_hp, u32 stat_field, u32 stat_value, u32 lookup_address) {
    u32 map_group = eToolkit.GameStatePtr->MapGroup;
    if (map_group >= MAP_GROUP_LIMIT) {
        return make_outcome(map_group, stat_field, stat_value, map_group, MAP_GROUP_LIMIT, lookup_address);
    }

    NaviStatsEntryAddr location = set_cur_pet_navi_stats_hword(navi, STAT_CUR_HP, stage_hp);
    return make_outcome(navi, STAT_CUR_HP, stage_hp, 0, 0, location.entry_addr);
}

static bool is_event_163_set(const EventFlagByte *flag) {
    return (flag->value & flag->mask) != 0;
}

/* The navi's HP for the current story progress stage. */
static u32 get_stage_hp(u32 navi) {
    /* off_8120F44 holds the address of each navi's per-stage HP table */
    const u32 *hp_by_stage = (const u32 *)(uintptr_t)off_8120F44[navi];
    return hp_by_stage[find_progress_stage_flag_index()];
}

/* Snapshot the current navi's base stats, re-initialise the navi, then write
 * the stats back and reset the progress-based HP. */
ReloadOutcome reload_cur_navi_base_stats_reloadCurNaviBaseStats_8120df0(void) {
    u32 saved_stats[SAVED_STAT_SLOTS];
    u32 count;

    /* Pass 1: read every listed stat of the current PET navi. */
    for (count = 0;; count++) {
        u32 stat = byte_81210C8[count];
        if (stat == STAT_TABLE_END) {
            break;
        }
        u32 navi_id = eToolkit.S2001c04_Ptr->CurPETNaviId;
        if (stat == STAT_CUR_HP) {
            saved_stats[count] = get_cur_pet_navi_stats_hword(navi_id, STAT_CUR_HP).value;
        } else {
            saved_stats[count] = find_curpet_navi_stats_byte(navi_id, stat).value;
        }
    }

    u32 navi = read_cur_pet_navi().navi;

    if (navi == 0) {
        EventFlagByte flag = story_flag_test_from_immediate(EVENT_163_HIGH, EVENT_163_LOW);
        if (!is_event_163_set(&flag)) {
            /* Navi 0 and event 163 not set: write back the byte stats only. */
            u32 entry_address = flag.array;
            for (u32 i = 0;; i++) {
                u32 stat = byte_81210C8[i];
                if (stat == STAT_CUR_HP) {
                    continue;
                }
                if (stat == STAT_TABLE_END) {
                    return make_outcome(0, stat, STAT_TABLE_END, stat, STAT_TABLE_END, entry_address);
                }
                NaviStatsSlot slot = store_cur_pet_navi_stats_byte(0, stat, saved_stats[i]);
                entry_address = (uintptr_t)slot.entry;
            }
        }
    }

    /* Re-init the stats of the active navi. */
    u32 stats_index = call_GetNaviStatsIndexGivenCurPETNavi(navi);
    init_navi_by_side(stats_index, navi);

    /* Pass 2: write the saved stats back. */
    for (u32 i = 0;; i++) {
        u32 current_navi = read_cur_pet_navi().navi;
        u32 stat = byte_81210C8[i];
        if (stat == STAT_CUR_HP) {
            set_cur_pet_navi_stats_hword(current_navi, stat, saved_stats[i]);
        } else if (stat == STAT_TABLE_END) {
            break;
        } else {
            if (stat == STAT_ID_B || stat == STAT_ID_C || stat == STAT_ID_A) {
                /* These three are left alone when event 163 is set. */
                EventFlagByte flag = story_flag_test_from_immediate(EVENT_163_HIGH, EVENT_163_LOW);
                if (is_event_163_set(&flag)) {
                    continue;
                }
            }
            store_cur_pet_navi_stats_byte(current_navi, stat, saved_stats[i]);
        }
    }

    EventFlagByte flag = story_flag_test_from_immediate(EVENT_163_HIGH, EVENT_163_LOW);

    if (is_event_163_set(&flag)) {
        /* Event 163 set: reset HP stats from the stage table, reload navi effects. */
        u32 pet_navi = read_cur_pet_navi().navi;
        u32 stage_hp = get_stage_hp(pet_navi);

        set_cur_pet_navi_stats_hword(pet_navi, STAT_MAX_HP, stage_hp);
        set_cur_pet_navi_stats_hword(pet_navi, STAT_BASE_HP, stage_hp);

        u32 effects_value = reload_cur_navi_effects();

        NaviStatHword max_hp = get_cur_pet_navi_stats_hword(pet_navi, STAT_MAX_HP);
        return restore_hp_if_in_map(pet_navi, max_hp.value, STAT_MAX_HP, effects_value, max_hp.entry_addr);
    }

    /* Event 163 clear. */
    CurPETNaviInfo info = read_cur_pet_navi();
    if (info.navi == 0) {
        return make_outcome(0, flag.mask, STAT_TABLE_END, 0, 0, info.game_state);
    }

    u32 stage_hp = get_stage_hp(info.navi);

    set_cur_pet_navi_stats_hword(info.navi, STAT_MAX_HP, stage_hp);
    NaviStatsEntryAddr base_hp = set_cur_pet_navi_stats_hword(info.navi, STAT_BASE_HP, stage_hp);
    return restore_hp_if_in_map(info.navi, stage_hp, STAT_BASE_HP, stage_hp, base_hp.entry_addr);
}

ReloadNaviResult reload_with_frame(void) {
    return reload_cur_navi_base_stats_reloadCurNaviBaseStats_8120df0().result;
}

/* reloadCurNaviBaseStats_8120df0() -> r2, r3 */
Next reloadCurNaviBaseStats_8120df0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    ReloadOutcome outcome = reload_cur_navi_base_stats_reloadCurNaviBaseStats_8120df0();
    R2 = outcome.result.reloaded_value;
    R3 = outcome.lookup_address;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── get_progressStageFlagIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum {
    LAST_PROGRESS_STAGE = 6 /* index of the latest entry in the stage flag table */
};

/* Scan the progress-stage flag table from the last entry down to the first and
 * return the index (0..6) of the first flag that is set; returns 0 if none is set.
 * The table at off_8121128 holds 32-bit flag IDs. */
u32 find_progress_stage_flag_index(void) {
    for (u32 stage = LAST_PROGRESS_STAGE;; stage--) {
        u32 flag_id = off_8121128[stage];
        /* TestEventFlag reports "set" as Z clear. */
        if (!call_TestEventFlag(flag_id)) {
            return stage;
        }
        if (stage == 0) {
            return 0;
        }
    }
}

/* get_progressStageFlagIndex: returns the stage flag index. */
Next get_progressStageFlagIndex(void) {
    R0 = find_progress_stage_flag_index();
    RETURN_TO_CALLER();
}

/* ── clearWorkArea_200DCF0_8121144 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

enum {
    WORK_AREA_SIZE = 0x18 /* size argument of the zero fill for the work area */
};

/* Zero the work area at word_200DCF0 (ZeroFillByHalfword does the fill).
 * The original's push/pop only saves registers the callee does not change, so nothing is restored here. */
void clear_work_area_clearWorkArea_200DCF0_8121144(void) {
    call_ZeroFillByHalfword(A_word_200DCF0, WORK_AREA_SIZE);
}

/* clearWorkArea_200DCF0_8121144(lr = return address). Inputs and outputs are unchanged. */
Next clearWorkArea_200DCF0_8121144(void) {
    clear_work_area_clearWorkArea_200DCF0_8121144();
    RETURN_TO_CALLER();
}

/* ── pet_reloadCurNaviEffects ── */
void clear_work_area_clearWorkArea_200DCF0_8121144(void);
CurPETNaviInfo read_cur_pet_navi(void);
void apply_navi_effect(u32 effect, u32 amount);
u32 apply_navi_stat_updates(void);

/* One step of a list of navi effects; the list ends with NAVI_EFFECTS_END. */
typedef struct {
    u32 effect; /* byte offset into off_81211D0 */
    u32 amount;
} NaviEffect;

#define NAVI_EFFECTS_END 0xFFFFFFFF

/* Where the save data keeps the number of the current navi's level; each navi has its own range of 15. */
typedef struct {
    u8 pad_00[0x30];
    u32 level_number;
} NaviLevelRecord;

/* Add up the effects of the program list that the current navi uses, and put them into its stats. Hands on what that update returns. */
u32 reload_cur_navi_effects(void) {
    clear_work_area_clearWorkArea_200DCF0_8121144();

    u32 navi = read_cur_pet_navi().navi;
    u32 level = ((const NaviLevelRecord *)eToolkit.S2001c04_Ptr)->level_number - byte_81211B4[navi];
    const u32 *effect_lists = (const u32 *)(uintptr_t)*pt_8121200[navi];
    for (const NaviEffect *step = (const NaviEffect *)(uintptr_t)effect_lists[level]; step->effect != NAVI_EFFECTS_END;
         step++) {
        apply_navi_effect(step->effect, step->amount);
    }
    return apply_navi_stat_updates();
}

Next pet_reloadCurNaviEffects(void) {
    R2 = reload_cur_navi_effects();
    RETURN_TO_CALLER();
}

/* ── battle_getCurNaviStatDelta_8121198 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_battle_getCurNaviStatDelta_8121198(void) {
    return read_cur_pet_navi().navi;
}

/* The toolkit's navi block, layout as this function uses it: only the current
 * navi's base stat is read. */
typedef struct {
    u8 pad_00[0x30];
    u32 BaseStat;
} NaviStatBlock;

/* Navi stat delta: the current navi's base stat from the toolkit's navi block,
 * minus a per-navi table entry (halfword, indexed by the navi's id * 2). */
u32 navi_stat_delta(void) {
    NaviStatBlock *navi_block = (NaviStatBlock *)eToolkit.S2001c04_Ptr;
    u32 base_stat = navi_block->BaseStat;

    u32 navi_id = call_GetCurPETNavi_battle_getCurNaviStatDelta_8121198();
    u32 table_offset = navi_id << 1;
    u32 table_value = byte_81211B4[table_offset / sizeof(*byte_81211B4)];

    return base_stat - table_value;
}

/* battle_getCurNaviStatDelta_8121198() -> stat delta. The original restores its
 * saved register before returning, so only the result is written here. */
Next battle_getCurNaviStatDelta_8121198(void) {
    R0 = navi_stat_delta();
    RETURN_TO_CALLER();
}

/* ── sub_8123198 ── */
/* Halfword counter at word_200DCF0 (no game-side name yet). Adds delta to it,
 * storing the low 16 bits. Returns the old value and the full 32-bit sum. */
CounterAdd add_to_counter_200DCF0(u32 delta) {
    CounterAdd result;
    result.old_value = word_200DCF0[0];
    result.sum = result.old_value + delta; /* full 32-bit sum */
    word_200DCF0[0] = result.sum;          /* only the low halfword is kept */
    return result;
}

Next sub_8123198(void) {
    CounterAdd result = add_to_counter_200DCF0(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231A4 ── */
/* Halfword counter at word_200DCF0 + 2 (a running total). Adds delta to it and returns both
 * the old value and the new sum; the 16-bit store keeps the low half, as strh does. */
CounterAdd_sub_81231A4 add_to_word_200DCF0_counter(u32 delta) {
    CounterAdd_sub_81231A4 result;
    result.old_value = word_200DCF0[1];
    result.sum = result.old_value + delta;
    word_200DCF0[1] = result.sum;
    return result;
}

Next sub_81231A4(void) {
    CounterAdd_sub_81231A4 result = add_to_word_200DCF0_counter(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231B0 ── */
enum {
    COUNTER_INDEX = 2 /* halfword of word_200DCF0 that holds the counter */
};

/* Adds delta to the 16-bit counter in word_200DCF0 (the stored value keeps only the low 16 bits). */
CounterAddResult add_to_word_200DCF0_counter_sub_81231B0(u32 delta) {
    CounterAddResult result;
    result.old_value = word_200DCF0[COUNTER_INDEX];
    result.sum = result.old_value + delta;
    word_200DCF0[COUNTER_INDEX] = result.sum;
    return result;
}

Next sub_81231B0(void) {
    CounterAddResult result = add_to_word_200DCF0_counter_sub_81231B0(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231BC ── */
/* Index in word_200DCF0 of the halfword that gets adjusted. */
enum { ADJUSTED_VALUE_INDEX = 3 };

/* Add a signed delta to one halfword of word_200DCF0.
 * Returns the old halfword and the full 32-bit sum (the flags come from that sum). */
CounterAdd_sub_81231BC add_to_counter_6(u32 delta) {
    CounterAdd_sub_81231BC result;
    result.old_value = word_200DCF0[ADJUSTED_VALUE_INDEX];
    result.sum = result.old_value + delta;
    word_200DCF0[ADJUSTED_VALUE_INDEX] = result.sum;
    return result;
}

Next sub_81231BC(void) {
    u32 delta = R0;
    CounterAdd_sub_81231BC result = add_to_counter_6(delta);
    RETURN_TO_CALLER();
}

/* ── timerAccumulate ── */
/* Result of timerAccumulate: the timer value before and after the add. */
enum {
    /* halfword index of the accumulator in the global timer state (byte offset 8) */
    TIMER_ACCUMULATOR_INDEX = 4
};

/* Add delta to the 16-bit accumulator in the global timer state (stored as a halfword).
 * Returns the previous value and the full 32-bit sum; the flags come from that sum. */
TimerSum timer_accumulate(u32 delta) {
    u16 *accumulator = &word_200DCF0[TIMER_ACCUMULATOR_INDEX];
    TimerSum result;

    result.old = *accumulator;
    result.sum = result.old + delta;
    *accumulator = result.sum;
    return result;
}

Next timerAccumulate(void) {
    TimerSum t = timer_accumulate(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231D4 ── */
/* The counter is the halfword at byte 0xA of word_200DCF0, given here as an element index.
 * Only the low halfword of the sum is kept when storing. */
enum { COUNTER_INDEX_sub_81231D4 = 5 };

/* Result of adding a delta to the halfword counter.
 * sum: the full 32-bit sum (the stored value is its low halfword);
 * old_value: the halfword before the add. */

/* Adds delta to the halfword counter in word_200DCF0 and stores it back. */
void add_to_word_200DCF0_counter_sub_81231D4(u32 delta) {
    u16 *counter = &word_200DCF0[COUNTER_INDEX_sub_81231D4];
    u32 old_value = *counter;
    u32 sum = old_value + delta;

    *counter = sum;
}

Next sub_81231D4(void) {
    add_to_word_200DCF0_counter_sub_81231D4(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81231E0 ── */
enum {
    FLAG_HALFWORD_INDEX = 6 /* halfword at byte offset 0xC of word_200DCF0 */
};

/* Set the flag halfword at word_200DCF0 + 0xC to 1. */
void set_flag_word_200DCF0(void) {
    u16 *base = word_200DCF0;
    base[FLAG_HALFWORD_INDEX] = 1;
}

Next sub_81231E0(void) {
    set_flag_word_200DCF0();
    RETURN_TO_CALLER();
}

/* ── sub_81231E8 ── */
enum {
    SHARED_STATE_FLAG_INDEX = 7 /* halfword at byte offset 0xE of the shared state block */
};

/* Sets the flag halfword in the shared state block word_200DCF0. */
void set_state_flag_e(void) {
    word_200DCF0[SHARED_STATE_FLAG_INDEX] = 1;
}

Next sub_81231E8(void) {
    set_state_flag_e();
    RETURN_TO_CALLER();
}

/* ── sub_81231F0 ── */
/* Index in word_200DCF0 of the halfword this function sets (byte offset 0x10);
 * what the flag stands for in the game is not known from this code. */
enum { SET_FLAG_HALFWORD_INDEX = 0x10 / sizeof(u16) };

/* Set the flag halfword of word_200DCF0 to 1. */
void set_word_200DCF0_halfword_flag(void) {
    word_200DCF0[SET_FLAG_HALFWORD_INDEX] = 1;
}

Next sub_81231F0(void) {
    set_word_200DCF0_halfword_flag();
    RETURN_TO_CALLER();
}

/* ── sub_81231F8 ── */
enum {
    /* Index of the flag halfword (byte offset 0x12) within the block at word_200DCF0. */
    BLOCK_FLAG_INDEX = 0x12 / sizeof(u16)
};

/* Sets the block's flag halfword to 1.
 * Returns the value written and the block address. */

void set_block_flag_halfword(void) {
    u16 *block = word_200DCF0;
    block[BLOCK_FLAG_INDEX] = 1;
}

/* sub_81231F8: sets the flag halfword; also leaves the value written and the block address
 * behind, with the flags set from the value. */
Next sub_81231F8(void) {
    set_block_flag_halfword();
    RETURN_TO_CALLER();
}

/* ── sub_8123200 ── */
TimerSum timer_accumulate(u32 delta);
void set_word_200DCF0_halfword_flag(void);
void set_state_flag_e(void);
void set_flag_word_200DCF0(void);
void set_block_flag_halfword(void);
void add_to_word_200DCF0_counter_sub_81231D4(u32 delta);
CounterAddResult add_to_word_200DCF0_counter_sub_81231B0(u32 delta);
CounterAdd_sub_81231A4 add_to_word_200DCF0_counter(u32 delta);
CounterAdd_sub_81231BC add_to_counter_6(u32 delta);
CounterAdd add_to_counter_200DCF0(u32 delta);
/* Halfword of word_200DCF0 that is raised to 1 (byte offset 0x14); layout as this function uses it. */
enum { WORD_200DCF0_FLAG_INDEX = 10 };

static void set_word_200DCF0_flag(void) {
    u16 *base = word_200DCF0;
    base[WORD_200DCF0_FLAG_INDEX] = 1;
}

Next sub_8123200(void) {
    set_word_200DCF0_flag();
    RETURN_TO_CALLER();
}

/* What an entry of a navi's list does: a byte offset into off_81211D0. */
enum NaviEffectKind {
    NAVI_EFFECT_ADD_00 = 0x00, /* add to the halfword at 0x00 of word_200DCF0, and so on */
    NAVI_EFFECT_ADD_02 = 0x04,
    NAVI_EFFECT_ADD_04 = 0x08,
    NAVI_EFFECT_ADD_06 = 0x0C,
    NAVI_EFFECT_ADD_08 = 0x10,
    NAVI_EFFECT_ADD_0A = 0x14,
    NAVI_EFFECT_SET_0C = 0x18, /* set the halfword at 0x0C, and so on */
    NAVI_EFFECT_SET_0E = 0x1C,
    NAVI_EFFECT_SET_10 = 0x20,
    NAVI_EFFECT_SET_12 = 0x24,
    NAVI_EFFECT_SET_14 = 0x28,
};

/* Add one effect of the current navi's list to the work area. */
void apply_navi_effect(u32 effect, u32 amount) {
    switch (effect) {
    case NAVI_EFFECT_ADD_00:
        add_to_counter_200DCF0(amount);
        break;
    case NAVI_EFFECT_ADD_02:
        add_to_word_200DCF0_counter(amount);
        break;
    case NAVI_EFFECT_ADD_04:
        add_to_word_200DCF0_counter_sub_81231B0(amount);
        break;
    case NAVI_EFFECT_ADD_06:
        add_to_counter_6(amount);
        break;
    case NAVI_EFFECT_ADD_08:
        timer_accumulate(amount);
        break;
    case NAVI_EFFECT_ADD_0A:
        add_to_word_200DCF0_counter_sub_81231D4(amount);
        break;
    case NAVI_EFFECT_SET_0C:
        set_flag_word_200DCF0();
        break;
    case NAVI_EFFECT_SET_0E:
        set_state_flag_e();
        break;
    case NAVI_EFFECT_SET_10:
        set_word_200DCF0_halfword_flag();
        break;
    case NAVI_EFFECT_SET_12:
        set_block_flag_halfword();
        break;
    case NAVI_EFFECT_SET_14:
        set_word_200DCF0_flag();
        break;
    default:
        /* the lists in ROM hold no other effect */
        break;
    }
}

/* ── pet_applyNaviStatUpdates ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_applyNaviStatUpdates(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_applyNaviStatUpdates(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_applyNaviStatUpdates(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_applyNaviStatUpdates(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    /* NaviStats fields that receive updates */
    STAT_ATTACK = 0x1,
    STAT_SPEED = 0x2,
    STAT_CHARGE = 0x3,
    STAT_UNK_07 = 0x7,
    STAT_UNK_0A = 0xA,
    STAT_UNK_0B = 0xB,
    STAT_UNK_1B = 0x1B,
    STAT_UNK_1C = 0x1C,
    STAT_UNK_23 = 0x23,
    PET_STAT_MAX_HP = 0x42,

    /* halfword slots of the pending bonuses at word_200DCF0 */
    BONUS_MAX_HP = 0,
    BONUS_ATTACK = 1,
    BONUS_UNK_0B = 2,
    BONUS_UNK_0A = 3,
    BONUS_SPEED = 4,
    BONUS_CHARGE = 5,

    /* upper limits of the byte stats */
    BUSTER_STAT_CAP = 4,
    UNK_0B_CAP = 10,
    UNK_0A_CAP = 8,

    /* values the two grants of the same stat write */
    UNK_07_FIRST_GRANT = 0x30,
    UNK_07_LAST_GRANT = 0x34
};

/* Adds a pending bonus to a navi stat byte, limits the sum to cap (signed compare) and writes it back. */
static void add_capped_navi_stat(u32 navi, u32 stat_id, u32 bonus_slot, s32 cap) {
    u32 current = call_GetCurPETNaviStatsByte_pet_applyNaviStatUpdates(navi, stat_id);
    s32 total = word_200DCF0[bonus_slot] + current;
    if (total > cap) {
        total = cap;
    }
    store_cur_pet_navi_stats_byte(navi, stat_id, total);
}

/* Applies the pending stat bonuses to the current PET navi.
 * Returns the value of the last grant if its flag is set, otherwise 0. */
u32 apply_navi_stat_updates(void) {
    u32 navi = call_GetCurPETNavi_pet_applyNaviStatUpdates();

    /* The max HP bonus has no cap. */
    u32 current_max_hp = call_GetCurPETNaviStatsHword_pet_applyNaviStatUpdates(navi, PET_STAT_MAX_HP);
    u32 new_max_hp = word_200DCF0[BONUS_MAX_HP] + current_max_hp;
    call_SetCurPETNaviStatsHword_pet_applyNaviStatUpdates(navi, PET_STAT_MAX_HP, new_max_hp);

    add_capped_navi_stat(navi, STAT_ATTACK, BONUS_ATTACK, BUSTER_STAT_CAP);
    add_capped_navi_stat(navi, STAT_SPEED, BONUS_SPEED, BUSTER_STAT_CAP);
    add_capped_navi_stat(navi, STAT_CHARGE, BONUS_CHARGE, BUSTER_STAT_CAP);
    add_capped_navi_stat(navi, STAT_UNK_0B, BONUS_UNK_0B, UNK_0B_CAP);
    add_capped_navi_stat(navi, STAT_UNK_0A, BONUS_UNK_0A, UNK_0A_CAP);

    /* Flag-gated grants: a nonzero flag halfword writes the listed stat value. */
    if (word_200DCFC != 0) {
        store_cur_pet_navi_stats_byte(navi, STAT_UNK_07, UNK_07_FIRST_GRANT);
    }
    if (word_200DCFE != 0) {
        store_cur_pet_navi_stats_byte(navi, STAT_UNK_1C, 1);
    }
    if (word_200DD00 != 0) {
        store_cur_pet_navi_stats_byte(navi, STAT_UNK_1B, 1);
    }
    if (word_200DD02 != 0) {
        store_cur_pet_navi_stats_byte(navi, STAT_UNK_23, 1);
    }

    if (word_200DD04 != 0) {
        store_cur_pet_navi_stats_byte(navi, STAT_UNK_07, UNK_07_LAST_GRANT);
        return UNK_07_LAST_GRANT;
    }
    return 0;
}

/* pet_applyNaviStatUpdates: 08123208-08123300 THUMB */
Next pet_applyNaviStatUpdates(void) {
    R2 = apply_navi_stat_updates();
    RETURN_TO_CALLER();
}

/* ── battle_loadTileGridByNavi_8123300 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool pet_navi_active(void);
/* generated wrapper: isPetNaviPresent_8123360 calls its typed function pet_navi_active directly (C values, no guest registers) */
static inline u32 call_sub_8123360(void) {
    return pet_navi_active();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyHalfwords calls its typed function copy_halfwords_CopyHalfwords directly (C values, no guest registers) */
static inline void call_CopyHalfwords(u32 src, u32 dest, u32 size) {
    copy_halfwords_CopyHalfwords(src, dest, size);
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

enum {
    DEFAULT_GRAPHIC_ENTRY = 12,  /* table entry used when no PET navi is present */
    LZ77_HEADER_SIZE = 4,        /* bytes at the start of the decompressed data, before the payload */
    HALFWORD_ALIGN_MASK = 1,     /* size bits that rule out halfword copies */
    WORD_ALIGN_MASK = 3,         /* size bits that rule out word copies */
    EIGHT_WORD_ALIGN_MASK = 0x1F /* size bits that rule out eight-word bursts */
};

/* Decompress the current navi's LZ77 graphic (picked from bank_table) into out_buf,
 * then copy the payload after the 4-byte header into dest_buf using the widest
 * copy routine that the payload size allows. */
void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf) {
    u32 entry = DEFAULT_GRAPHIC_ENTRY;
    u32 size;
    u32 *payload;

    if (call_sub_8123360() != 0) {
        entry = call_GetCurPETNavi();
    }

    /* The table address arrives as a number from the callers. */
    bios_lz77_unpack((const void *)(uintptr_t)bank_table[entry], (uintptr_t)out_buf);

    /* The upper 24 bits of the first word are a length in bytes, header included. */
    size = (*out_buf >> 8) - LZ77_HEADER_SIZE;
    payload = out_buf + 1;

    if (size & HALFWORD_ALIGN_MASK) {
        call_CopyBytes((u8 *)payload, dest_buf, size);
    } else if (size & WORD_ALIGN_MASK) {
        call_CopyHalfwords((uintptr_t)payload, (uintptr_t)dest_buf, size);
    } else if (size & EIGHT_WORD_ALIGN_MASK) {
        call_CopyWords((uintptr_t)payload, (uintptr_t)dest_buf, size);
    } else {
        call_CopyByEightWords((uintptr_t)payload, (uintptr_t)dest_buf, size);
    }
}

/* battle_loadTileGridByNavi_8123300(r0 = bank_table, r1 = dest_buf, r2 = out_buf)
 * Loads the current navi's tile graphic into dest_buf, using out_buf for decompression.
 * The destination and staging buffer registers are written back with their entry values. */
Next battle_loadTileGridByNavi_8123300(void) {
    u32 dest_buf = R1;
    u32 out_buf = R2;

    decompress_navi_graphic(G(u32, R0), G(u8, dest_buf), G(u32, out_buf));

    R1 = dest_buf;
    RETURN_TO_CALLER();
}

/* ── isPetNaviPresent_8123360 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8123360(void) {
    return read_cur_pet_navi().navi;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Event flags tested by the PET navi check (movflag operands: group, index). */
#define EVENT_172A_GROUP            0x17
#define EVENT_172A_INDEX            0x2A
#define EVENT_PET_NAVI_ACTIVE_GROUP 0x17
#define EVENT_PET_NAVI_ACTIVE_INDEX 0x1D

/* True when the PET navi should be treated as active.
 * EVENT_172A set (with no current PET navi) suppresses it.
 * Map groups 0x80 and up always count as active.
 * Otherwise it depends on EVENT_PET_NAVI_ACTIVE. */
bool pet_navi_active(void) {
    if (call_GetCurPETNavi_sub_8123360() == 0) {
        if (!call_TestEventFlagFromImmediate(EVENT_172A_GROUP, EVENT_172A_INDEX)) {
            return false;
        }
    }

    GameState *gameState = eToolkit.GameStatePtr;
    if (gameState->MapGroup >= MAP_GROUP_REAL_WORLD_START) {
        return true;
    }

    return !call_TestEventFlagFromImmediate(EVENT_PET_NAVI_ACTIVE_GROUP, EVENT_PET_NAVI_ACTIVE_INDEX);
}

/* isPetNaviPresent_8123360(r10 = toolkit) -> r0 (bool).
 * r4 is saved and restored by the original's push/pop, so it is not written here. */
Next isPetNaviPresent_8123360(void) {
    R0 = pet_navi_active();
    RETURN_TO_CALLER();
}
