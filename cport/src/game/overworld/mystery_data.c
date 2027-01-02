/*
 * overworld/mystery_data.c
 * Places the mystery data of a map and rolls what is in it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── getMysteryDataId ── */
/* Read the current mystery data id: the word at offset 8 of the block at byte_2000210. */
u32 get_mystery_data_id(void) {
    return byte_2000210.Unk_08;
}

/* getMysteryDataId() -> r7 */
Next getMysteryDataId(void) {
    R7 = get_mystery_data_id();
    RETURN_TO_CALLER();
}

/* ── zeroFill_e2004348 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Second argument to ZeroFillByEightWords for the Unk2004348 buffer: its size in bytes. */
#define UNK2004348_FILL_ARG 0x480

/* Clear the work buffer that the toolkit points to at Unk2004348_Ptr.
 * The callee preserves the saved registers, so nothing needs to be returned. */
void clear_unk2004348_buffer(void) {
    u32 buffer = eToolkit.Unk2004348_Ptr;
    call_ZeroFillByEightWords(buffer, UNK2004348_FILL_ARG);
}

/* zeroFill_e2004348: zero-fills the 0x480-byte struct pointed to by the toolkit's Unk2004348 pointer. */
Next zeroFill_e2004348(void) {
    clear_unk2004348_buffer();
    RETURN_TO_CALLER();
}

/* ── mysteryData_processMapGroups_809F9DC ── */
void roll_mystery_data(void);
void pick_gold_mystery_data(void);
WeightedPickPair pick_two_weighted(u32 firstTable, u32 secondTable, u32 excludeList);
void set_record_byte_pair(u32 key, u32 first, u32 second);
EventFlagByte story_flag_clear(u32 flag);
void record_write_u16_if_id_matches(u32 id_low, u32 id_high, u32 value);
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry);

/* Roll the place and the contents of every random mystery data of a map, and mark them as not collected. Two of them do
 * not share a place. Returns their number. */
static u32 roll_map_mystery_data(const MapMysteryData *data) {
    u8 used_places[USED_PLACES_MAX];
    u32 rolled = 0;

    fill_bytes_down(used_places, USED_PLACES_MAX, NO_PLACE);
    for (; data->Kind != 0; data++) {
        if (data->Kind == KIND_RANDOM) {
            u32 contents = resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(data->Kind, data->Contents);
            WeightedPickPair pick = pick_two_weighted(data->Places, contents, (uintptr_t)used_places);

            used_places[rolled++] = pick.second;
            set_record_byte_pair(data->Id, pick.first, pick.second);
            story_flag_clear(data->Id);
        }
    }
    return rolled;
}

/* Roll the mystery data of all internet maps, and keep how many the player's map has. */
static void process_mystery_data_map_groups(void) {
    const MysteryDataMapGroup *group = (const MysteryDataMapGroup *)InternetMysteryDataMapGroupEntries;

    pick_gold_mystery_data();
    for (; group->Group != MAP_GROUP_LIST_END_mysteryData_processMapGroups_809F9DC; group++) {
        if (group->Group == MAP_GROUP_LIST_SKIP) {
            continue;
        }
        for (u32 map = 0; group->Maps[map] != NULL; map++) {
            record_write_u16_if_id_matches(group->Group, map, roll_map_mystery_data(group->Maps[map]));
        }
    }
    roll_mystery_data();
}

/* mysteryData_processMapGroups_809F9DC() */
Next mysteryData_processMapGroups_809F9DC(void) {
    process_mystery_data_map_groups();
    RETURN_TO_CALLER();
}

/* ── mysteryData_rollPlacementAndContents_809FA68 ── */
weighted_pick pick_weighted_index(u8 *table, s32 count);

enum { MAX_WEIGHTED_ENTRIES = 0x20, EXCLUDE_LIST_END = 0xFF };

/* One entry of a mystery data table; an id of 0 ends the table. Layout as this function uses it. */
typedef struct {
    u8 Id;
    u8 Weight;
    u8 pad_02[6];
} WeightedTableEntry;

static bool is_excluded(const u8 *exclude_list, u32 index) {
    for (; *exclude_list != EXCLUDE_LIST_END; exclude_list++) {
        if (*exclude_list == index) {
            return true;
        }
    }
    return false;
}

/* Pick one entry from each of two tables, by their weights. The entries of the second table
 * that the exclusion list names get no weight. Without a first table its pick is 0.
 * The callers hold the three addresses as plain words. */
WeightedPickPair pick_two_weighted(u32 firstTable, u32 secondTable, u32 excludeList) {
    const WeightedTableEntry *placements = (const WeightedTableEntry *)(uintptr_t)firstTable;
    const WeightedTableEntry *contents = (const WeightedTableEntry *)(uintptr_t)secondTable;
    const u8 *exclude_list = (const u8 *)(uintptr_t)excludeList;
    u8 weights[MAX_WEIGHTED_ENTRIES];
    WeightedPickPair result = {0};
    s32 count = 0;

    if (placements != NULL) {
        for (; placements[count].Id != 0; count++) {
            weights[count] = placements[count].Weight;
        }
        result.first = pick_weighted_index(weights, count).index;
    }

    for (count = 0; contents[count].Id != 0; count++) {
        weights[count] = is_excluded(exclude_list, count) ? 0 : contents[count].Weight;
    }
    result.second = pick_weighted_index(weights, count).index;
    return result;
}

/* mysteryData_rollPlacementAndContents_809FA68(r0 = first table, r1 = second table, r2 = exclusion list) -> r0, r1 */
Next mysteryData_rollPlacementAndContents_809FA68(void) {
    WeightedPickPair res = pick_two_weighted(R0, R1, R2);
    R0 = res.first;
    R1 = res.second;
    RETURN_TO_CALLER();
}

/* ── mysteryData_writeFlagPairAtOffset_809FACE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_set_record_byte_pair_record *table_entry_address(u32 index);
/* generated wrapper: mysteryData_getFlagEntryAddr_809FADE calls its typed function table_entry_address directly (C values, no guest registers) */
static inline Rec_set_record_byte_pair_record *call_sub_809FADE_sub_809FACE(u32 index) {
    return table_entry_address(index);
}

/* Look up the mystery data flag entry for `key`, then store the two byte values
 * into its first two fields. */
void set_record_byte_pair(u32 key, u32 first, u32 second) {
    Rec_set_record_byte_pair_record *record = call_sub_809FADE_sub_809FACE(key);

    record->unk_00 = first;
    record->unk_01 = second;
}

/* mysteryData_writeFlagPairAtOffset_809FACE(r0 = key, r1 = first byte, r2 = second byte)
 * The original saves r1/r2 around the lookup call and returns them unchanged. */
Next mysteryData_writeFlagPairAtOffset_809FACE(void) {
    u32 first = R1;
    u32 second = R2;
    set_record_byte_pair(R0, first, second);
    R1 = first;
    R2 = second;
    RETURN_TO_CALLER();
}

/* ── mysteryData_getFlagEntryAddr_809FADE ── */
enum {
    MYSTERY_DATA_FIRST_FLAG = 0x1400 /* flag index held by the first table entry */
};

/* Address of the mystery data table entry for a flag index; the table is the
 * one the toolkit points to, with one two-byte record per flag. */
Rec_set_record_byte_pair_record *table_entry_address(u32 index) {
    u8 *table_base = eToolkit.Unk2004348Bytes;
    u32 entry_offset = (index - MYSTERY_DATA_FIRST_FLAG) * sizeof(Rec_set_record_byte_pair_record);
    return (Rec_set_record_byte_pair_record *)(table_base + entry_offset);
}

/* mysteryData_getFlagEntryAddr_809FADE(r0 = index, r10 = toolkit) -> r0 */
Next mysteryData_getFlagEntryAddr_809FADE(void) {
    R0 = (u32)(uintptr_t)table_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── mysteryData_InitMapGroupTables_809FAF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_mystery_data_event_flags(const MysteryDataFlagGroup *group);
/* generated wrapper: clearMysteryDataEventFlags_809FB04 calls its typed function clear_mystery_data_event_flags directly (C values, no guest registers) */
static inline void call_clearMysteryDataEventFlags_809FB04(Rec_RealWorldMysteryDataMapGroupEntries *r4) {
    clear_mystery_data_event_flags(G(MysteryDataFlagGroup, ((u32)(uintptr_t)r4)));
}

/* mysteryData_InitMapGroupTables_809FAF4: clears the event flags of both
 * mystery-data map-group tables (Internet, then Real World). */
void init_mystery_map_group_tables(void) {
    call_clearMysteryDataEventFlags_809FB04(
        (Rec_RealWorldMysteryDataMapGroupEntries *)InternetMysteryDataMapGroupEntries);
    call_clearMysteryDataEventFlags_809FB04(RealWorldMysteryDataMapGroupEntries);
}

/* The original saves r4-r7 on entry and restores them on exit (pop {r4-r7,pc}),
 * so the callee's argument register is put back to its entry value here. */
Next mysteryData_InitMapGroupTables_809FAF4(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    u32 entry_r7 = R7;
    init_mystery_map_group_tables();
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── clearMysteryDataEventFlags_809FB04 ── */
MysteryDataRewards get_mystery_data_rewards(u32 type, MysteryDataRewardEntry *list1, MysteryDataRewardEntry *list2,
                                            u32 flag);
/* generated wrapper: getMysteryDataRewards calls its typed function get_mystery_data_rewards directly (C values, no guest registers) */
static inline void call_sub_809FB4C(u32 kind, u32 placements, u32 contents, u16 eventFlag, u32 *kindR,
                                    u32 *placementR) {
    MysteryDataRewards result = get_mystery_data_rewards(kind, G(MysteryDataRewardEntry, placements),
                                                         G(MysteryDataRewardEntry, contents), eventFlag);
    *kindR = result.first;
    *placementR = result.second;
}

void set_record_byte_pair(u32 key, u32 first, u32 second);
/* generated wrapper: mysteryData_writeFlagPairAtOffset_809FACE calls its typed function set_record_byte_pair directly (C values, no guest registers) */
static inline void call_sub_809FACE_sub_809FB04(u16 eventFlag, u32 kindResult, u32 placementResult) {
    set_record_byte_pair(eventFlag, kindResult, placementResult);
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_clear_event_flag_sub_809FB04(u16 eventFlag) {
    story_flag_clear(eventFlag);
}

enum {
    MAP_GROUP_LIST_END = 1,   /* ends the list of map groups */
    MAP_GROUP_EMPTY = 0,      /* map group with nothing to walk */
    MYSTERY_DATA_LIST_END = 0 /* Kind that ends one map's mystery data */
};

/* One mystery data on a map; layout as this function uses it. */

/* One map group; MapNumberEntries is a null-terminated array with one entry list per map.
 * Layout as this function uses it. */

/* Walk every map's mystery data and clear the event flag of each one that is not GREEN. */
void clear_mystery_data_event_flags(const MysteryDataFlagGroup *group) {
    for (;; group++) {
        u32 mapGroup = group->MapGroup;
        if (mapGroup == MAP_GROUP_LIST_END) {
            return;
        }
        if (mapGroup == MAP_GROUP_EMPTY) {
            continue;
        }

        MysteryDataFlagEntry **mapSlot = group->MapNumberEntries;
        MysteryDataFlagEntry *entry;
        for (; (entry = *mapSlot) != NULL; mapSlot++) {
            u32 kind;
            for (; (kind = entry->Kind) != MYSTERY_DATA_LIST_END; entry++) {
                if (kind == GREEN_MYSTERY_DATA) {
                    continue;
                }

                u32 kindResult, placementResult;
                call_sub_809FB4C(kind, entry->Placements, entry->Contents, entry->EventFlag, &kindResult,
                                 &placementResult);
                call_sub_809FACE_sub_809FB04(entry->EventFlag, kindResult, placementResult);
                call_clear_event_flag_sub_809FB04(entry->EventFlag);
            }
        }
    }
}

Next clearMysteryDataEventFlags_809FB04(void) {
    clear_mystery_data_event_flags(G(MysteryDataFlagGroup, R4));
    RETURN_TO_CALLER();
}

/* ── getMysteryDataRewards ── */
EventFlagByte story_flag_test(u32 flag);
Rec_set_record_byte_pair_record *table_entry_address(u32 index);

/* Count the entries of a reward list; an entry that starts with 0 ends it. */
static s32 count_reward_entries(const MysteryDataRewardEntry *list) {
    s32 count = 0;
    while (list[count].unk_00 != 0) {
        count++;
    }
    return count;
}

/* The wanted index, or the last entry's if the list is shorter (-1 if it is empty). */
static u32 clamp_to_list(s32 wanted, const MysteryDataRewardEntry *list) {
    s32 count = count_reward_entries(list);
    return wanted < count ? wanted : count - 1;
}

/* Choose one reward from each of the two lists of a Mystery Data. Types 2 and 4 always use
 * the first ones. For the others the stored pair of the event flag says which were used last:
 * the next ones are chosen, or the same again if the flag is clear. */
MysteryDataRewards get_mystery_data_rewards(u32 type, MysteryDataRewardEntry *list1, MysteryDataRewardEntry *list2,
                                            u32 flag) {
    if (type == UNK_MYSTERY_DATA_2 || type == UNK_MYSTERY_DATA_4) {
        return (MysteryDataRewards){clamp_to_list(0, list1), clamp_to_list(0, list2)};
    }

    EventFlagByte test = story_flag_test(flag);
    const Rec_set_record_byte_pair_record *last = table_entry_address(flag);
    if ((test.value & test.mask) == 0) {
        return (MysteryDataRewards){last->unk_00, last->unk_01};
    }
    return (MysteryDataRewards){clamp_to_list(last->unk_00 + 1, list1), clamp_to_list(last->unk_01 + 1, list2)};
}

/* getMysteryDataRewards(r0 = type, r1 = list1, r2 = list2, r3 = event flag) -> r0, r1 */
Next getMysteryDataRewards(void) {
    MysteryDataRewards rewards =
        get_mystery_data_rewards(R0, G(MysteryDataRewardEntry, R1), G(MysteryDataRewardEntry, R2), R3);
    R0 = rewards.first;
    R1 = rewards.second;
    RETURN_TO_CALLER();
}

/* ── mysteryData_resolveMapGroupEntry_809FBF2 ── */
/* Map-group id of the mystery-data group, whose table starts at entry 0. */
enum { MAP_GROUP_MYSTERY_DATA = 5 };

/* Entry 0 of the mystery-data table sits at a zero offset from the base. */
enum { MYSTERY_DATA_ENTRY0_OFFSET = 0 };

/* Map-group selector MAP_GROUP_MYSTERY_DATA uses table entry 0 of the 64-byte-stride map group table.
 * Entry 0 has a zero offset, so the result is just the entry pointer.
 * Any other selector returns the entry unchanged. */
u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry) {
    if (group_id != MAP_GROUP_MYSTERY_DATA) {
        return entry;
    }
    return entry + MYSTERY_DATA_ENTRY0_OFFSET;
}

/* mysteryData_resolveMapGroupEntry_809FBF2(r0 = group id, r1 = entry) -> r0 */
Next mysteryData_resolveMapGroupEntry_809FBF2(void) {
    R0 = resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(R0, R1);
    RETURN_TO_CALLER();
}

/* ── mysteryData_registerNpcVisit ── */
Rec_set_record_byte_pair_record *table_entry_address(u32 index);
u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry);
u32 bump_if_matches_slot(u32 count, u32 id);

enum { NO_MYSTERY_DATA = 0xFF };

typedef struct {
    u8 Id;
    u8 Weight;
    MysteryDataSpawnPosition Position;
} MysteryDataPlace;

/* The mystery data list of the player's map. */
static const MapMysteryData *current_map_mystery_data(const GameState *game_state) {
    const Rec_RealWorldMysteryDataMapGroupEntries *groups = RealWorldMysteryDataMapGroupEntries;
    u32 group = game_state->MapGroup;

    if (group >= MAP_GROUP_REAL_WORLD_START) { /* the internet maps have their own table */
        group -= MAP_GROUP_REAL_WORLD_START;
        groups = (const Rec_RealWorldMysteryDataMapGroupEntries *)(uintptr_t)A_InternetMysteryDataMapGroupEntries;
    }
    const u32 *maps = (const u32 *)(uintptr_t)groups[group].unk_04;
    return (const MapMysteryData *)(uintptr_t)maps[game_state->MapNumber];
}

/* The mystery data with this id on the player's map, or NULL. */
const MapMysteryData *find_map_mystery_data(u32 id) {
    const MapMysteryData *data = current_map_mystery_data(eToolkit.GameStatePtr);

    if (data == NULL) { /* a map without mystery data */
        return NULL;
    }
    while (data->Kind != 0 && data->Id != id) {
        data++;
    }
    return data->Kind != 0 ? data : NULL;
}

/* Look up the mystery data with this id on the player's map, and count the visit. Returns what
 * the count gives (0 = already collected), its variant and its place. */
NpcVisitResult register_npc_visit(u32 npcId) {
    const MapMysteryData *entry = find_map_mystery_data(npcId);
    if (entry == NULL) {
        /* the caller stops at the result 0; the original has the same value for all it did not find */
        return (NpcVisitResult){0, NO_MYSTERY_DATA, (MysteryDataSpawnPosition *)(uintptr_t)NO_MYSTERY_DATA};
    }

    MysteryDataPlace *places = (MysteryDataPlace *)(uintptr_t)entry->Places;
    MysteryDataPlace *place = &places[table_entry_address(npcId)->unk_00];
    resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(entry->Kind, entry->Contents);
    return (NpcVisitResult){bump_if_matches_slot(entry->Kind, npcId), entry->Variant, &place->Position};
}

/* mysteryData_registerNpcVisit(r0 = mystery data id) -> r0, r1, r2 */
Next mysteryData_registerNpcVisit(void) {
    NpcVisitResult visit = register_npc_visit(R0);
    R0 = visit.result;
    R1 = visit.entryByte1;
    R2 = (u32)(uintptr_t)visit.dataPtr;
    RETURN_TO_CALLER();
}

/* ── mysteryData_lookupForNavi_809FC96 ── */
const MapMysteryData *find_map_mystery_data(u32 id);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsLookup navi_stats_lookup_GetNaviStatsByte(u32 record_flag, u32 field_offset);
Rec_set_record_byte_pair_record *table_entry_address(u32 index);
u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry);
GoldMysteryLookup lookup_gold_mystery_entry(u32 id, u32 content, Rec_extract_gold_output_entry_addr *data);

enum {
    CONTENTS_PER_LIST = 8,
    CONTENT_KIND_3 = 3, /* the two kinds that the Navi with the stat can pick out */
    CONTENT_KIND_7 = 7,
    MESSAGES_PER_CONTENT_KIND = 10,
    NOTHING_FOUND = 0xFF,
    NAVI_STAT_33 = 0x33
};

/* Count through the contents of kind 3 and 7, again and again, up to the one with this index. */
static const Rec_extract_gold_output_entry_addr *find_special_content(const Rec_extract_gold_output_entry_addr *list,
                                                                      u32 index) {
    u32 place = 0;

    for (;;) {
        u32 kind = list[place].unk_00;
        if ((kind == CONTENT_KIND_3 || kind == CONTENT_KIND_7) && index-- == 0) {
            return &list[place];
        }
        place = (place + 1) % CONTENTS_PER_LIST;
    }
}

/* What the mystery data with this id holds: the two numbers for its message, the message and the kind of content. All are
 * NOTHING_FOUND if the player's map does not have it. */
MysteryDataResult_mysteryData_lookupForNavi_809FC96 look_up_mystery_data_contents(u32 id) {
    bool special = navi_stats_lookup_GetNaviStatsByte(read_cur_pet_navi().navi, NAVI_STAT_33).value == 1;
    const MapMysteryData *data = find_map_mystery_data(id);

    if (data == NULL) {
        return (MysteryDataResult_mysteryData_lookupForNavi_809FC96){NOTHING_FOUND, NOTHING_FOUND, NOTHING_FOUND,
                                                                     NOTHING_FOUND};
    }

    const Rec_set_record_byte_pair_record *rolled = table_entry_address(id);
    Rec_extract_gold_output_entry_addr *list = (Rec_extract_gold_output_entry_addr *)(uintptr_t)
        resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(data->Kind, data->Contents);
    GoldMysteryLookup lookup = lookup_gold_mystery_entry(id, rolled->unk_01, list);
    const Rec_extract_gold_output_entry_addr *content = &lookup.list[lookup.index];

    if (data->Kind == KIND_RANDOM && special) {
        content = find_special_content(lookup.list, lookup.index);
    }
    return (MysteryDataResult_mysteryData_lookupForNavi_809FC96){
        content->unk_04, content->unk_03, (content->unk_00 - 1) * MESSAGES_PER_CONTENT_KIND + data->Kind - 1,
        content->unk_00};
}

/* mysteryData_lookupForNavi_809FC96(r0 = mystery data id) -> r0-r3 */
Next mysteryData_lookupForNavi_809FC96(void) {
    MysteryDataResult_mysteryData_lookupForNavi_809FC96 found = look_up_mystery_data_contents(R0);
    R0 = found.first_text_param, R1 = found.second_text_param, R2 = found.type_offset, R3 = found.reward_type;
    RETURN_TO_CALLER();
}

/* ── mysteryData_rollGoldMysteryData_809FD70 ── */
weighted_pick pick_weighted_index(u8 *table, s32 count);
WeightedPickPair pick_two_weighted(u32 firstTable, u32 secondTable, u32 excludeList);

/* One entry of GoldMysteryDataEntries; an id of 0 ends the table. Layout as this function uses it. */
typedef struct {
    u32 Id;
    u32 ContentsTable; /* address of a weighted table */
    u32 Weight;
} GoldMysteryEntry;

enum { MAX_GOLD_ENTRIES = 0x20, NOTHING_EXCLUDED = 0xFF /* ends a list of excluded entries */ };

/* Pick a gold Mystery Data by the entries' weights, and its contents by the weights of the
 * picked entry's table. Stores both picks and the entry's id in the mystery data state. */
void pick_gold_mystery_data(void) {
    S2000210 *state = &byte_2000210;
    const GoldMysteryEntry *entries = (const GoldMysteryEntry *)(uintptr_t)A_GoldMysteryDataEntries;
    u8 weights[MAX_GOLD_ENTRIES];
    u8 excluded = NOTHING_EXCLUDED;
    u32 count = 0;

    state->Unk_02 = 0;
    state->PickedSpotId = 0;
    state->MapId = 0;

    for (; entries[count].Id != 0; count++) {
        weights[count] = entries[count].Weight;
    }

    u32 index = pick_weighted_index(weights, count).index;
    state->Unk_03 = index;
    state->MapId = entries[index].Id;
    state->Unk_02 = pick_two_weighted(0, entries[index].ContentsTable, (uintptr_t)&excluded).second;
}

Next mysteryData_rollGoldMysteryData_809FD70(void) {
    pick_gold_mystery_data();
    RETURN_TO_CALLER();
}

/* ── record_writeU16IfIdMatches_809FDCE ── */
/* Update the record's value only if its ID matches the supplied ID. */
void record_write_u16_if_id_matches(u32 id_low, u32 id_high, u32 value) {
    u32 id = id_low | (id_high << 8);

    if (byte_2000210.MapId == id) {
        byte_2000210.PickedSpotId = value;
    }
}

Next record_writeU16IfIdMatches_809FDCE(void) {
    record_write_u16_if_id_matches(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── rollInternetMysteryData_809FDE0 ── */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
weighted_pick pick_weighted_index(u8 *table, s32 count);

enum {
    SPOT_WEIGHT_COUNT = 16,         /* size of the weight table built for the pick */
    SPOT_WEIGHT = 0x20,             /* every candidate is equally likely */
    INTERNET_MAP_GROUP_BASE = 0x80, /* first map group of the internet areas */
    ENTRY_LIST_END = 0,
    ENTRY_MYSTERY_DATA = 5
};

/* Map position of the pending roll, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 MapGroup;
    u8 MapNumber;
} MysteryRollLocation;

/* Roll which mystery data the current internet map spawns. A nonzero PickedSpotId is the number
 * of candidates: one is picked at random (1-based), and the spot id of that mystery-data entry
 * in the map's entry list replaces it, or 0 when the list ends first. */
void roll_mystery_data(void) {
    if (byte_2000210.PickedSpotId == 0) {
        return;
    }

    u8 weights[SPOT_WEIGHT_COUNT];
    fill_bytes_down(weights, SPOT_WEIGHT_COUNT, SPOT_WEIGHT);
    u32 target = pick_weighted_index(weights, byte_2000210.PickedSpotId).index + 1;

    const MysteryRollLocation *location = (const MysteryRollLocation *)&byte_2000210;
    u32 group = location->MapGroup;
    u32 map = location->MapNumber;
    const MysteryDataMapGroup *map_groups = (const MysteryDataMapGroup *)InternetMysteryDataMapGroupEntries;
    const MapMysteryData *entry = map_groups[group - INTERNET_MAP_GROUP_BASE].Maps[map];

    u32 found = 0;
    for (; entry->Kind != ENTRY_LIST_END; entry++) {
        if (entry->Kind == ENTRY_MYSTERY_DATA && ++found == target) {
            byte_2000210.PickedSpotId = entry->Id;
            return;
        }
    }
    byte_2000210.PickedSpotId = 0;
}

/* rollInternetMysteryData_809FDE0() */
Next rollInternetMysteryData_809FDE0(void) {
    roll_mystery_data();
    RETURN_TO_CALLER();
}

/* ── bumpCounterIfMatchesWord2000210_6_809FE36 ── */
/* Bump a counter when the id matches the halfword at byte_2000210 + 6.
 * Returns count + 1 if id equals that halfword, else count unchanged. */
u32 bump_if_matches_slot(u32 count, u32 id) {
    u32 slot_id = byte_2000210.PickedSpotId;
    if (id != slot_id) {
        return count;
    }
    return count + 1;
}

/* bumpCounterIfMatchesWord2000210_6_809FE36(r0 = count, r4 = id) -> r0. Flags are clobbered, so none are set. */
Next bumpCounterIfMatchesWord2000210_6_809FE36(void) {
    R0 = bump_if_matches_slot(R0, R4);
    RETURN_TO_CALLER();
}

/* ── goldMysteryData_GetEntryDataIfIdMatches_809FE44 ── */
/* Keep the previous content byte and data pointer if the registered ID differs. */
GoldMysteryLookup lookup_gold_mystery_entry(u32 id, u32 content, Rec_extract_gold_output_entry_addr *data) {
    if (id == byte_2000210.PickedSpotId) {
        u8 entry_index = byte_2000210.Unk_03;
        data = GoldMysteryDataEntries[entry_index].unk_04;
        content = byte_2000210.Unk_02;
    }

    return (GoldMysteryLookup){content, data};
}

Next goldMysteryData_GetEntryDataIfIdMatches_809FE44(void) {
    GoldMysteryLookup result = lookup_gold_mystery_entry(R0, R3, G(Rec_extract_gold_output_entry_addr, R4));
    R3 = result.index;
    R4 = (u32)(uintptr_t)result.list;
    RETURN_TO_CALLER();
}

/* ── chatbox_setTextParamsFromBcdByte_809FE5E ── */
void chatbox_set_text_params(u32 text_param1, u32 text_param2, u32 param_c, u32 text_param4);

enum { BCD_DIGIT_BASE = 16, DECIMAL_BASE = 10 };

/* Set up the chatbox text parameters from the record: the BCD number is passed on as
 * its binary value, the second byte is passed through as is.
 * The original splits the digits with the BIOS Div call; plain C division gives the same result. */
ChatboxExtraParams set_chatbox_params_from_bcd(const ChatboxBcdParamRecord *record) {
    u32 bcd = record->NumberBcd;
    u32 number = (bcd / BCD_DIGIT_BASE) * DECIMAL_BASE + (bcd % BCD_DIGIT_BASE);
    ChatboxExtraParams params = {record->TextParam2, 0, 0};

    chatbox_set_text_params(number, params.text_param2, params.param_c, params.text_param4);
    return params;
}

/* chatbox_setTextParamsFromBcdByte_809FE5E(): no register arguments */
Next chatbox_setTextParamsFromBcdByte_809FE5E(void) {
    ChatboxExtraParams params = set_chatbox_params_from_bcd(G(ChatboxBcdParamRecord, A_byte_2000210));
    R2 = params.param_c;
    R3 = params.text_param4;
    RETURN_TO_CALLER();
}

/* ── eventFlag1740_loadBytes2000210_809FE7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_809FE7A(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Event flag 0x1740 is passed to TestEventFlagFromImmediate split across r0 and r1. */
#define EVENT_1740_R0 0x17
#define EVENT_1740_R1 0x40

/* Original: if flag 0x1740 is clear, load three bytes from byte_2000210 into r1-r3 and return.
 * Those loads have no side effects, and r1-r3 are clobbered for every caller, so the port
 * only keeps the flag test. Nothing is written to guest memory or returned. */
static void check_event_1740_config(void) {
    /* TestEventFlagFromImmediate: Z is set when the flag is clear (beq taken). */
    if (call_TestEventFlagFromImmediate_sub_809FE7A(EVENT_1740_R0, EVENT_1740_R1)) {
        return;
    }
    /* Flag is set. The original reads byte_2000210 + 2, + 4 and + 5 into r1-r3
     * here. Those values are discarded, so no further work is needed. */
}

/* eventFlag1740_loadBytes2000210_809FE7A: no register outputs; clobbers r0-r3 and flags. */
Next eventFlag1740_loadBytes2000210_809FE7A(void) {
    check_event_1740_config();
    RETURN_TO_CALLER();
}
