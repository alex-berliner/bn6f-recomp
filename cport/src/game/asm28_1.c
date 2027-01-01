/*
 * asm28_1.c: readable functions of bn6f asm28_1.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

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
void pick_gold_mystery_data(void);
/* generated wrapper: mysteryData_rollGoldMysteryData_809FD70 calls its typed function pick_gold_mystery_data directly (C values, no guest registers) */
static inline void call_sub_809FD70(void) {
    pick_gold_mystery_data();
}

void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_byte_fill(u8 *mem, int count, u8 fill) {
    fill_bytes_down(mem, (u32)count, (u8)((u32)fill));
}

u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry);
/* generated wrapper: mysteryData_resolveMapGroupEntry_809FBF2 calls its typed function resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2 directly (C values, no guest registers) */
static inline u32 call_resolve_map_group(u32 entry_type, Rec_extract_gold_output_entry_addr *param) {
    return resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(entry_type, (u32)(uintptr_t)param);
}

WeightedPickPair pick_two_weighted(u32 firstTable, u32 secondTable, u32 excludeList);
/* generated wrapper: mysteryData_rollPlacementAndContents_809FA68 calls its typed function pick_two_weighted directly (C values, no guest registers) */
static inline void call_sub_809FA68(u32 entry_off4, u32 resolved, u32 buf_addr, u32 *out_r0, u32 *out_r1) {
    WeightedPickPair result = pick_two_weighted(entry_off4, resolved, buf_addr);
    *out_r0 = result.first;
    *out_r1 = result.second;
}

void set_record_byte_pair(u32 key, u32 first, u32 second);
/* generated wrapper: mysteryData_writeFlagPairAtOffset_809FACE calls its typed function set_record_byte_pair directly (C values, no guest registers) */
static inline void call_sub_809FACE(u32 r0_val, u32 r1_val, u32 r2_val) {
    set_record_byte_pair(r0_val, r1_val, r2_val);
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_clear_event_flag(u32 flag) {
    story_flag_clear(flag);
}

/* register form: calls record_writeU16IfIdMatches_809FDCE outside this file */
void record_write_u16_if_id_matches(u32 id_low, u32 id_high, u32 value);
/* generated wrapper: record_writeU16IfIdMatches_809FDCE calls its typed function record_write_u16_if_id_matches directly (C values, no guest registers) */
static inline u32 call_record_write(u32 group_type, u32 slots, u32 match_count) {
    record_write_u16_if_id_matches(group_type, slots, match_count);
    return slots;
}

/* register form: calls rollInternetMysteryData_809FDE0 outside this file, which has no typed C interface yet.
   Sets R4/R6/R7/R12 as inputs; restores R4-R7/R12 (original uses pop to preserve them). */
static void call_sub_809FDE0(u32 orig_r4, u32 orig_r5, u32 orig_r6, u32 orig_r7, u32 orig_r12) {
    GUEST_CALL(rollInternetMysteryData_809FDE0);
    R4 = orig_r4;
    R5 = orig_r5;
    R6 = orig_r6;
    R7 = orig_r7;
    R12 = orig_r12;
}

/* Walk the InternetMysteryDataMapGroupEntries table.  For each valid group, iterate its
 * list of 12-byte entry blocks; resolve type-5 entries, accumulate results in a 16-byte
 * scratch buffer on the guest stack, clear their event flags, and record per-group
 * statistics.  Terminates on a group whose type field is 1, calling rollInternetMysteryData_809FDE0 for
 * final output (r1/r2/r3/flags pass through from that callee). */
static void process_mystery_data_map_groups(void) {
    u32 orig_r4 = R4, orig_r5 = R5, orig_r6 = R6, orig_r7 = R7, orig_r12 = R12;

    /* mysteryData_rollGoldMysteryData_809FD70 is called with the caller's r12 in r4 (original: mov r4,r12; push r4; bl) */
    call_sub_809FD70();

    u32 group_ptr = A_InternetMysteryDataMapGroupEntries;
    u32 r6 = 0;         /* group type / list pointer, varies by path */
    u32 r7 = orig_r7;   /* entry block cursor */
    u32 r12 = orig_r12; /* type-5 match counter; initialized to caller's r12 (original keeps it) */

    for (;;) {
        r6 = LD32(group_ptr);

        /* type 1 = sentinel: finalize and return */
        if (r6 == 1) {
            call_sub_809FDE0(orig_r4, orig_r5, orig_r6, orig_r7, orig_r12);
            return;
        }

        /* type 0 = skip this group */
        if (r6 == 0) {
            group_ptr += 8;
            continue;
        }

        /* valid group: r6 = pointer to list of 4-byte entry-block pointers */
        r6 = LD32(group_ptr + 4);
        u32 list_base = r6;

        while (LD32(r6) != 0) {
            r7 = LD32(r6);

            r12 = 0;

            /* allocate 16-byte scratch buffer on the guest stack */
            SP -= 0x10;
            u8 *buf = G(u8, SP);
            u32 write_pos = (u32)(uintptr_t)buf;

            /* register form: ByteFill needs guest-stack address (SP) as mem */
            call_byte_fill(buf, 0x10, 0xFF);

            /* walk 12-byte entries until type byte is 0 */
            while (LD8(r7) != 0) {
                u32 type = LD8(r7);

                if (type == 5) {
                    Rec_extract_gold_output_entry_addr *param = G(Rec_extract_gold_output_entry_addr, LD32(r7 + 8));
                    u32 resolved = call_resolve_map_group(type, param);

                    u32 off4 = LD32(r7 + 4);
                    u32 sub_r0, sub_r1;
                    call_sub_809FA68(off4, resolved, (u32)(uintptr_t)buf, &sub_r0, &sub_r1);

                    /* store resolved id byte into scratch buffer */
                    ST8(write_pos, sub_r1);
                    write_pos += 1;

                    u32 flag = (u32)LD16(r7 + 2);
                    call_sub_809FACE(flag, sub_r0, sub_r1);

                    call_clear_event_flag(flag);

                    r12++;
                }

                r7 += 0xC;
            }

            SP += 0x10;

            /* record per-block statistics: how many list slots consumed so far */
            u32 slots = (r6 - list_base) >> 2;
            call_record_write(LD32(group_ptr), slots, r12);

            r6 += 4;
        }

        group_ptr += 8;
    }
}

/* mysteryData_processMapGroups_809F9DC() -> c v r1 r2 r3 (all from rollInternetMysteryData_809FDE0 via GUEST_CALL) */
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

/* One mystery data of a map; a kind of 0 ends the map's list. Layout as this function uses it. */
typedef struct {
    u8 Kind;
    u8 Variant;
    u16 Id;
    u32 Places; /* address of its MysteryDataPlace list */
    u32 Contents;
} MapMysteryData;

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

/* Look up the mystery data with this id on the player's map, and count the visit. Returns what
 * the count gives (0 = already collected), its variant and its place. */
NpcVisitResult register_npc_visit(u32 npcId) {
    const MapMysteryData *entry = current_map_mystery_data(eToolkit.GameStatePtr);
    while (entry->Kind != 0 && entry->Id != npcId) {
        entry++;
    }
    if (entry->Kind == 0) {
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
/* mysteryData_lookupForNavi_809FC96: 0809FC96-0809FD70 THUMB */
/*   inputs:  r0 r4 r5 r6 r7 r10 r12 lr
 *   outputs: c v r0 r1 r2 r3 r4 r5 r6 r7 r12 lr
 *   clobbers (unused by callers): nz
 *   preserved: r4 r5 r6 r7 r12 */

typedef struct {
    u32 out_index;
    Rec_extract_gold_output_entry_addr *out_base;
} GoldEntryPair;

/* register form: calls GetCurPETNavi outside this file, which has no typed C interface yet */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_get_cur_pet_navi(void) {
    CurPETNaviInfo outcome = read_cur_pet_navi();
    u32 result = outcome.navi;
    return result;
}

/* register form: calls GetNaviStatsByte outside this file, which has no typed C interface yet */
NaviStatsLookup navi_stats_lookup_GetNaviStatsByte(u32 record_flag, u32 field_offset);
/* generated wrapper: GetNaviStatsByte calls its typed function navi_stats_lookup_GetNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_get_navi_stats_byte(u32 pet_id, u32 byte_index) {
    NaviStatsLookup outcome = navi_stats_lookup_GetNaviStatsByte(pet_id, byte_index);
    u32 result = outcome.value;
    return result;
}

/* register form: calls mysteryData_getFlagEntryAddr_809FADE outside this file, which has no typed C interface yet */
Rec_set_record_byte_pair_record *table_entry_address(u32 index);
/* generated wrapper: mysteryData_getFlagEntryAddr_809FADE calls its typed function table_entry_address directly (C values, no guest registers) */
static inline Rec_set_record_byte_pair_record *call_pet_resolve_lookup(u32 navi_id) {
    Rec_set_record_byte_pair_record *outcome = table_entry_address(navi_id);
    Rec_set_record_byte_pair_record *result = outcome;
    return result;
}

/* register form: calls mysteryData_resolveMapGroupEntry_809FBF2 outside this file, which has no typed C interface yet */
u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry);
/* generated wrapper: mysteryData_resolveMapGroupEntry_809FBF2 calls its typed function resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2 directly (C values, no guest registers) */
static inline Rec_extract_gold_output_entry_addr *call_resolve_map_group_entry(
    u32 type, Rec_extract_gold_output_entry_addr *data_ptr) {
    Rec_extract_gold_output_entry_addr *outcome =
        G(Rec_extract_gold_output_entry_addr,
          resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(type, (u32)(uintptr_t)data_ptr));
    Rec_extract_gold_output_entry_addr *result = outcome;
    return result;
}

/* register form: calls goldMysteryData_GetEntryDataIfIdMatches_809FE44 outside this file, which has no typed C interface yet */
GoldMysteryLookup lookup_gold_mystery_entry(u32 id, u32 r3, Rec_extract_gold_output_entry_addr *r4);
/* generated wrapper: goldMysteryData_GetEntryDataIfIdMatches_809FE44 calls its typed function lookup_gold_mystery_entry directly (C values, no guest registers) */
static inline GoldEntryPair call_gold_get_entry(u32 navi_id, u32 index, Rec_extract_gold_output_entry_addr *base_ptr) {
    GoldMysteryLookup result = lookup_gold_mystery_entry(navi_id, index, base_ptr);
    GoldEntryPair r;
    r.out_index = result.r3;
    r.out_base = result.r4;
    return r;
}

/* Extract the four output fields from a resolved 8-byte gold-data entry. */
static MysteryDataResult_mysteryData_lookupForNavi_809FC96 extract_gold_output(
    Rec_extract_gold_output_entry_addr *entry_addr, u32 mystery_type) {
    MysteryDataResult_mysteryData_lookupForNavi_809FC96 res;
    res.first_text_param = entry_addr->unk_04;
    res.second_text_param = entry_addr->unk_03;
    u32 gold_type = entry_addr->unk_00;
    res.cmp_val = (gold_type - 1) * 10 + mystery_type;
    res.type_offset = res.cmp_val - 1;
    res.reward_type = gold_type;
    return res;
}

/* Cyclically scan 8 gold entries (stride 8) for the (remaining_count+1)-th
 * entry whose type byte is 3 or 7.  Wraps around indefinitely until found. */
static Rec_extract_gold_output_entry_addr *scan_gold_cyclic(Rec_extract_gold_output_entry_addr *base,
                                                            u32 remaining_count) {
    u32 idx = 0;
    for (;;) {
        Rec_extract_gold_output_entry_addr *pos = G(Rec_extract_gold_output_entry_addr, (uintptr_t)base + idx * 8);
        u32 t = pos->unk_00;
        if (t == 3 || t == 7) {
            if ((s32)remaining_count - 1 < 0) {
                return pos;
            }
            remaining_count -= 1;
        }
        idx++;
        if (idx >= 8) {
            idx = 0;
        }
    }
}

/* Look up mystery-data output for the given Navi ID.
 * toolkit_ptr is the caller's r10 (game toolkit struct).
 * Returns four 0xFF values with C=1 if the ID is absent. */
MysteryDataResult_mysteryData_lookupForNavi_809FC96 lookup_mystery_data_mysteryData_lookupForNavi_809FC96(u32 navi_id) {
    /* Check whether the current PET Navi has stat byte 0x33 == 1 ("special"). */
    u32 pet_id = call_get_cur_pet_navi();
    u32 special = (call_get_navi_stats_byte(pet_id, 0x33) == 1) ? 1 : 0;

    /* Resolve current map location to the appropriate mystery-data table. */
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;

    Rec_RealWorldMysteryDataMapGroupEntries *table;
    if (map_group >= MAP_GROUP_REAL_WORLD_START) {
        map_group -= MAP_GROUP_REAL_WORLD_START;
        table = G(Rec_RealWorldMysteryDataMapGroupEntries, A_InternetMysteryDataMapGroupEntries);
    } else {
        table = RealWorldMysteryDataMapGroupEntries;
    }

    /* Two-level index: group table (8-byte entries, word at +4 = sub-list ptr)
     * then sub-list of 4-byte map-number entries. */
    u32 *group_entry = G(u32, table[map_group].unk_04);
    u32 entry_addr = group_entry[map_number];

    /* Linear search (stride 0xC) for the entry whose u16 Navi ID at +2 matches. */
    while (LD8(entry_addr) != 0) {
        if (LD16(entry_addr + 2) == navi_id) {
            break;
        }
        entry_addr += 0xC;
    }

    if (LD8(entry_addr) == 0) {
        /* Not found: return 0xFF sentinel (C=1, V=0 from CMP 0,0). */
        MysteryDataResult_mysteryData_lookupForNavi_809FC96 res = {0xFF, 0xFF, 0xFF, 0xFF, 1};
        return res;
    }

    /* Found: resolve PET info and mystery-group entry data. */
    Rec_set_record_byte_pair_record *pet_info = call_pet_resolve_lookup(navi_id);
    u32 mystery_type = LD8(entry_addr);
    Rec_extract_gold_output_entry_addr *data_ptr = G(Rec_extract_gold_output_entry_addr, LD32(entry_addr + 8));

    Rec_extract_gold_output_entry_addr *resolved = call_resolve_map_group_entry(mystery_type, data_ptr);

    u32 skip_index = pet_info->unk_01;

    if (mystery_type == 5 && special) {
        /* Type-5 with special Navi: cyclic scan through gold entries. */
        GoldEntryPair gp = call_gold_get_entry(navi_id, skip_index, resolved);
        Rec_extract_gold_output_entry_addr *found = scan_gold_cyclic(gp.out_base, gp.out_index);
        return extract_gold_output(found, mystery_type);
    }

    /* Normal path: direct index into the gold-entry array. */
    GoldEntryPair gp = call_gold_get_entry(navi_id, skip_index, resolved);
    Rec_extract_gold_output_entry_addr *target =
        G(Rec_extract_gold_output_entry_addr, (uintptr_t)gp.out_base + gp.out_index * 8);
    return extract_gold_output(target, mystery_type);
}

/* mysteryData_lookupForNavi_809FC96(r0 = navi_id, r10 = toolkit_ptr) -> r0-r3 */
Next mysteryData_lookupForNavi_809FC96(void) {
    MysteryDataResult_mysteryData_lookupForNavi_809FC96 res = lookup_mystery_data_mysteryData_lookupForNavi_809FC96(R0);
    R0 = res.first_text_param;
    R1 = res.second_text_param;
    R2 = res.type_offset;
    R3 = res.reward_type;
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

/* One record of a map's entry list, layout as this function uses it. */
typedef struct {
    u8 Type;
    u8 pad_01;
    u16 SpotId;
    u8 pad_04[8];
} MysteryDataEntry;

/* One internet map group of the entry table, layout as this function uses it: the second word
 * points to the group's per-map entry lists. */
typedef struct {
    u32 unk_00;
    const MysteryDataEntry *const *EntryLists;
} MysteryDataMapGroup;

/* Roll which mystery data the current internet map spawns. A nonzero PickedSpotId is the number
 * of candidates: one is picked at random (1-based), and the spot id of that mystery-data entry
 * in the map's entry list replaces it, or 0 when the list ends first. */
static void roll_mystery_data(void) {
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
    const MysteryDataEntry *entry = map_groups[group - INTERNET_MAP_GROUP_BASE].EntryLists[map];

    u32 found = 0;
    for (; entry->Type != ENTRY_LIST_END; entry++) {
        if (entry->Type == ENTRY_MYSTERY_DATA && ++found == target) {
            byte_2000210.PickedSpotId = entry->SpotId;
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
    R3 = result.r3;
    R4 = (u32)(uintptr_t)result.r4;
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
