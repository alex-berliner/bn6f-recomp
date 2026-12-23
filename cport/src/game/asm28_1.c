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
static void clear_unk2004348_buffer(void) {
    u32 buffer = eToolkit.Unk2004348_Ptr;
    call_ZeroFillByEightWords(buffer, UNK2004348_FILL_ARG);
}

/* zeroFill_e2004348: zero-fills the 0x480-byte struct pointed to by the toolkit's Unk2004348 pointer. */
Next zeroFill_e2004348(void) {
    clear_unk2004348_buffer();
    RETURN_TO_CALLER();
}

/* ── mysteryData_processMapGroups_809F9DC ── */
/* register form: calls mysteryData_rollGoldMysteryData_809FD70 outside this file, which has no typed C interface yet */
static void call_sub_809FD70(u32 r12_val) {
    R4 = r12_val;
    GUEST_CALL(mysteryData_rollGoldMysteryData_809FD70);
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

/* register form: calls mysteryData_rollPlacementAndContents_809FA68 outside this file, which has no typed C interface yet */
static void call_sub_809FA68(u32 entry_off4, u32 resolved, u32 buf_addr,
                             u32 *out_r0, u32 *out_r1) {
    R0 = entry_off4;
    R1 = resolved;
    R2 = buf_addr;
    GUEST_CALL(mysteryData_rollPlacementAndContents_809FA68);
    *out_r0 = R0;
    *out_r1 = R1;
}

void set_record_byte_pair(u32 key, u32 first, u32 second);
/* generated wrapper: mysteryData_writeFlagPairAtOffset_809FACE calls its typed function set_record_byte_pair directly (C values, no guest registers) */
static inline void call_sub_809FACE(u32 r0_val, u32 r1_val, u32 r2_val, u32 r5_val) {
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
static void call_sub_809FDE0(u32 r4_in, u32 r6_in, u32 r7_in, u32 r12_in,
                             u32 orig_r4, u32 orig_r5, u32 orig_r6, u32 orig_r7, u32 orig_r12) {
    R4 = r4_in;
    R6 = r6_in;
    R7 = r7_in;
    R12 = r12_in;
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
    call_sub_809FD70(orig_r12);

    u32 group_ptr = A_InternetMysteryDataMapGroupEntries;
    u32 r6 = 0;       /* group type / list pointer, varies by path */
    u32 r7 = orig_r7; /* entry block cursor */
    u32 r12 = orig_r12; /* type-5 match counter; initialized to caller's r12 (original keeps it) */

    for (;;) {
        r6 = LD32(group_ptr);

        /* type 1 = sentinel: finalize and return */
        if (r6 == 1) {
            call_sub_809FDE0(group_ptr, r6, r7, r12,
                             orig_r4, orig_r5, orig_r6, orig_r7, orig_r12);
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
                    call_sub_809FACE(flag, sub_r0, sub_r1, write_pos);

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r6, r7; } call_pickWeightedIndex_8000E3A_result;
/* register form: generated wrapper: pickWeightedIndex_8000E3A has no typed C interface yet */
static inline call_pickWeightedIndex_8000E3A_result call_pickWeightedIndex_8000E3A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(pickWeightedIndex_8000E3A);
    return (call_pickWeightedIndex_8000E3A_result){ R0, R2, R3, R5, R6, R7 };
}

/* Result pair: first and second weighted picks. */
typedef struct {
    u32 first;
    u32 second;
} WeightedPickPair;

/* Pick one entry from each of two 8-byte-stride tables (byte 0 = id, 0 ends the
 * list; byte 1 = weight).
 *  - The first table (may be NULL) is used with its weights as they are. If it is
 *    NULL, the first result stays 0 (the original r0).
 *  - The second table's weight for entry n is 0 if n appears in the 0xFF-terminated
 *    exclusion list, otherwise its own weight.
 * The weights are built in a 0x20-byte scratch buffer on the stack. */
static WeightedPickPair pick_two_weighted(u32 firstTable, u32 secondTable, u32 excludeList) {
    WeightedPickPair result;
    u8 *buf;
    u32 count;
    u32 entry;
    u32 first = firstTable;

    /* register form: the guest address of a stack buffer is passed to the callee */
    SP -= 0x20;
    buf = G(u8, SP);

    if (firstTable != 0) {
        count = 0;
        for (entry = firstTable; LD8(entry) != 0; entry += 8) {
            ST8((u32)(uintptr_t)buf + count, LD8(entry + 1));
            count++;
        }
        first = call_pickWeightedIndex_8000E3A((u32)(uintptr_t)buf, count).r0;
    }

    count = 0;
    for (entry = secondTable; LD8(entry) != 0; entry += 8) {
        u32 weight;
        u32 p = excludeList;
        for (;;) {
            u32 excluded = LD8(p);
            if (excluded == 0xFF) {          /* not excluded: keep weight */
                weight = LD8(entry + 1);
                break;
            }
            if (excluded == count) {         /* excluded: weight 0 */
                weight = 0;
                break;
            }
            p++;
        }
        ST8((u32)(uintptr_t)buf + count, weight);
        count++;
    }

    result.first = first;
    result.second = call_pickWeightedIndex_8000E3A((u32)(uintptr_t)buf, count).r0;

    SP += 0x20;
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
Rec_set_record_byte_pair_record *table_entry_address(u32 index, Toolkit *toolkit);
/* generated wrapper: mysteryData_getFlagEntryAddr_809FADE calls its typed function table_entry_address directly (C values, no guest registers) */
static inline Rec_set_record_byte_pair_record *call_sub_809FADE_sub_809FACE(u32 index) {
    return table_entry_address(index, G(Toolkit, A_eToolkit));
}

/* Look up the record that mysteryData_getFlagEntryAddr_809FADE selects for `key` (it also reads r10,
 * which the wrapper leaves as on entry), then store the two byte values into
 * its first two fields. */
void set_record_byte_pair(u32 key, u32 first, u32 second) {
    Rec_set_record_byte_pair_record *record = call_sub_809FADE_sub_809FACE(key);

    ST8((u32)(uintptr_t)record, first);
    ST8((u32)(uintptr_t)record + 1, second);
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
/* Address of the entry for index (index - 0x1400, 2 bytes each) in the table
 * whose pointer is stored at toolkit + oToolkit_Unk2004348_Ptr. */
Rec_set_record_byte_pair_record *table_entry_address(u32 index, Toolkit *toolkit) {
    u32 table_base = toolkit->Unk2004348_Ptr;
    u32 entry_offset = (index - 0x1400) * 2;
    return G(Rec_set_record_byte_pair_record, table_base + entry_offset);
}

/* mysteryData_getFlagEntryAddr_809FADE(r0 = index, r10 = toolkit) -> r0 */
Next mysteryData_getFlagEntryAddr_809FADE(void) {
    R0 = (u32)(uintptr_t)table_entry_address(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── mysteryData_InitMapGroupTables_809FAF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: clearMysteryDataEventFlags_809FB04 has no typed C interface yet */
static inline void call_clearMysteryDataEventFlags_809FB04(Rec_RealWorldMysteryDataMapGroupEntries *r4) {
    R4 = (u32)(uintptr_t)r4;
    GUEST_CALL(clearMysteryDataEventFlags_809FB04);
}

/* mysteryData_InitMapGroupTables_809FAF4: clears the event flags of both
 * mystery-data map-group tables (Internet, then Real World). */
static void init_mystery_map_group_tables(void) {
    call_clearMysteryDataEventFlags_809FB04(G(Rec_RealWorldMysteryDataMapGroupEntries, A_InternetMysteryDataMapGroupEntries));
    call_clearMysteryDataEventFlags_809FB04((Rec_RealWorldMysteryDataMapGroupEntries *)RealWorldMysteryDataMapGroupEntries);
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
MysteryDataRewards get_mystery_data_rewards(u32 type, u32 list1, u32 list2, u32 flag);
/* generated wrapper: getMysteryDataRewards calls its typed function get_mystery_data_rewards directly (C values, no guest registers) */
static inline void call_sub_809FB4C(u32 kind, u32 placements, u32 contents, u16 eventFlag, u32 *kindR, u32 *placementR) {
    MysteryDataRewards result = get_mystery_data_rewards(kind, placements, contents, eventFlag);
    *kindR = result.r0;
    *placementR = result.r1;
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

/* Walk the mystery-data map and clear the event flag on every non-GREEN entry.
 * Pointer layout (per the disassembly):
 *   group -> struct MysteryDataMapGroupEntry { u32 MapGroup; u32 MapNumberPtr; }
 *          -> null-terminated array (MapGroup == 1 ends walk; MapGroup == 0 skips group)
 *   group.MapNumberPtr -> u32* -> null-terminated array of MysteryDataEntry*
 *   MysteryDataEntry { u8 Kind; u8 pad; u16 EventFlag; u32 PlacementsPtr; u32 ContentsPtr; }
 * r5/r6/r7 are taken in and returned unchanged so the in-out registers the contract lists
 * mirror what the original leaves behind on the pop. */
static void clear_mystery_data_event_flags(u32 group, u32 *r5Out, u32 *r6Out, u32 *r7Out) {
    for (;;) {
        u32 mapGroup = LD32(group + oMysteryDataMapGroupEntry_MapGroup);
        if (mapGroup == 1) {
            /* mysteryDataEntriesDone: pop leaves whatever R0/R5/R6/R7 hold here. */
            return;
        }
        if (mapGroup == 0) {
            /* doneCurrentMapGroupEntry from the very first MapGroup check. */
            group += oMysteryDataMapGroupEntry_Size;
            continue;
        }

        /* Valid group: walk its null-terminated array of MysteryDataEntry pointers. */
        u32 slotPtr = LD32(group + oMysteryDataMapGroupEntry_MapNumberPtr);
        for (;;) {
            u32 entry = LD32(slotPtr);
            if (entry == 0) {
                /* doneCurrentMapGroupEntry from the slot check: advance group and try the next. */
                group += oMysteryDataMapGroupEntry_Size;
                break;
            }

            /* Walk the per-map-number entries until Kind == 0. */
            for (;;) {
                u32 kind = LD8(entry);
                if (kind == 0) break;                      /* doneCurrentMapNumberEntry */
                if (kind == GREEN_MYSTERY_DATA) {
                    entry += oMysteryDataEntry_Size;
                    continue;                              /* skipGMD */
                }

                u32 placements = LD32(entry + oMysteryDataEntry_PlacementsPtr);
                u32 contents   = LD32(entry + oMysteryDataEntry_ContentsPtr);
                u16 eventFlag  = LD16(entry + oMysteryDataEntry_EventFlag);

                u32 kindResult, placementResult;
                call_sub_809FB4C(kind, placements, contents, eventFlag,
                                 &kindResult, &placementResult);
                call_sub_809FACE_sub_809FB04(eventFlag, kindResult, placementResult);
                call_clear_event_flag_sub_809FB04(eventFlag);

                entry += oMysteryDataEntry_Size;
            }

            slotPtr += 4;
            /* Mirror the original: after incrementing the slot pointer we re-enter the
             * group loop, which re-reads LD32(r6); a 0 there falls into doneCurrentMapGroupEntry. */
            continue;
        }
    }
}

Next clearMysteryDataEventFlags_809FB04(void) {
    Rec_RealWorldMysteryDataMapGroupEntries *group = G(Rec_RealWorldMysteryDataMapGroupEntries, R4);
    u32 r5 = R5, r6 = R6, r7 = R7;
    clear_mystery_data_event_flags((u32)(uintptr_t)group, &r5, &r6, &r7);
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── getMysteryDataRewards ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_getMysteryDataRewards(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

Rec_set_record_byte_pair_record *table_entry_address(u32 index, Toolkit *toolkit);
/* generated wrapper: mysteryData_getFlagEntryAddr_809FADE calls its typed function table_entry_address directly (C values, no guest registers) */
static inline Rec_set_record_byte_pair_record *call_sub_809FADE(u32 index) {
    return table_entry_address(index, G(Toolkit, A_eToolkit));
}

/* Count entries in a reward list (8 bytes each, terminated by a zero first byte). */
static s32 count_reward_entries(u32 list) {
    s32 count = 0;
    while (LD8(list) != 0) {
        count++;
        list += 8;
    }
    return count;
}

/* Pick a reward index: the configured maximum if it is below the entry count,
 * otherwise the last entry (count - 1). */
static u32 clamp_to_list(s32 limit, s32 count) {
    if (limit < count)
        return limit;
    return count - 1;
}

/* Returns the two reward indices (list 1 in .r0, list 2 in .r1) for a Mystery Data.
 * If the event flag is set, the stored values from mysteryData_getFlagEntryAddr_809FADE are used directly. */

MysteryDataRewards get_mystery_data_rewards(u32 type, u32 list1, u32 list2, u32 flag) {
    MysteryDataRewards out;
    s32 count;
    Rec_set_record_byte_pair_record *data;

    if (type == UNK_MYSTERY_DATA_2 || type == UNK_MYSTERY_DATA_4) {
        /* Fixed variants: always pick the first entry (or -1 if the list is empty) */
        count = count_reward_entries(list1);
        out.r0 = clamp_to_list(0, count);
        count = count_reward_entries(list2);
        out.r1 = clamp_to_list(0, count);
        return out;
    }

    /* Blue/Purple (and any other type): depends on the event flag */
    if (call_TestEventFlag_getMysteryDataRewards(flag)) {
        data = call_sub_809FADE(flag);
        out.r1 = data->unk_01;
        out.r0 = data->unk_00;
        return out;
    }

    count = count_reward_entries(list1);
    data = call_sub_809FADE(flag);
    out.r0 = clamp_to_list((u32)data->unk_00 + 1, count);

    count = count_reward_entries(list2);
    data = call_sub_809FADE(flag);
    out.r1 = clamp_to_list((u32)data->unk_01 + 1, count);
    return out;
}

/* getMysteryDataRewards(r0 = type, r1 = list1, r2 = list2, r3 = event flag) -> r0, r1 */
Next getMysteryDataRewards(void) {
    MysteryDataRewards rewards = get_mystery_data_rewards(R0, R1, R2, R3);
    R0 = rewards.r0;
    R1 = rewards.r1;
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
    if (group_id != MAP_GROUP_MYSTERY_DATA)
        return entry;
    return entry + MYSTERY_DATA_ENTRY0_OFFSET;
}

/* mysteryData_resolveMapGroupEntry_809FBF2(r0 = group id, r1 = entry) -> r0 */
Next mysteryData_resolveMapGroupEntry_809FBF2(void) {
    R0 = resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(R0, R1);
    RETURN_TO_CALLER();
}

/* ── mysteryData_registerNpcVisit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_set_record_byte_pair_record *table_entry_address(u32 index, Toolkit *toolkit);
/* generated wrapper: mysteryData_getFlagEntryAddr_809FADE calls its typed function table_entry_address directly (C values, no guest registers) */
static inline Rec_set_record_byte_pair_record *call_sub_809FADE_mysteryData_registerNpcVisit(u32 index) {
    return table_entry_address(index, G(Toolkit, A_eToolkit));
}

u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry);
/* generated wrapper: mysteryData_resolveMapGroupEntry_809FBF2 calls its typed function resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2 directly (C values, no guest registers) */
static inline void call_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, Rec_extract_gold_output_entry_addr *entry) {
    resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(group_id, (u32)(uintptr_t)entry);
}

u32 bump_if_matches_slot(u32 count, u32 id);
/* generated wrapper: bumpCounterIfMatchesWord2000210_6_809FE36 calls its typed function bump_if_matches_slot directly (C values, no guest registers) */
static inline u32 call_sub_809FE36(u32 count, u32 id) {
    return bump_if_matches_slot(count, id);
}

/* Result of registering an NPC visit: r0 from the visit handler, plus the
 * entry's second byte and the resolved data pointer left in r1/r2. */
typedef struct {
    u32 result;     /* r0 */
    u32 entryByte1; /* r1 */
    u32 dataPtr;    /* r2 */
} NpcVisitResult;

#define MYSTERY_ENTRY_SIZE   0xC

/* Look up the mystery data entry for npcId on the current map and, if there
 * is one, hand it to the visit registration routine. */
static NpcVisitResult register_npc_visit(u32 npcId, Toolkit *toolkit) {
    NpcVisitResult res;
    GameState *gameState = toolkit->GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;
    Rec_RealWorldMysteryDataMapGroupEntries *groupTable;

    /* Internet maps are numbered from 0x80 and use their own table */
    if (mapGroup >= MAP_GROUP_REAL_WORLD_START) {
        mapGroup -= MAP_GROUP_REAL_WORLD_START;
        groupTable = G(Rec_RealWorldMysteryDataMapGroupEntries, A_InternetMysteryDataMapGroupEntries);
    } else {
        groupTable = (Rec_RealWorldMysteryDataMapGroupEntries *)RealWorldMysteryDataMapGroupEntries;
    }

    u32 *mapTable = G(u32, groupTable[mapGroup].unk_04);
    u32 entry = mapTable[mapNumber];

    /* Scan the map's entry list (terminated by a zero first byte) for this NPC */
    for (;;) {
        if (LD8(entry) == 0) {
            res.result = 0;
            res.entryByte1 = 0xFF;
            res.dataPtr = 0xFF;
            return res;
        }
        if (LD16(entry + 2) == npcId)
            break;
        entry += MYSTERY_ENTRY_SIZE;
    }

    u32 entryKind = LD8(entry);
    u32 entryByte1 = LD8(entry + 1);

    Rec_set_record_byte_pair_record *visitInfo = call_sub_809FADE_mysteryData_registerNpcVisit(npcId);
    u32 dataPtr = LD32(entry + 4) + (u32)visitInfo->unk_00 * 8 + 2;

    /* Resolve the map group entry (its result pointer is indexed but unused) */
    call_mysteryData_resolveMapGroupEntry_809FBF2(entryKind, G(Rec_extract_gold_output_entry_addr, LD32(entry + 8)));

    res.result = call_sub_809FE36(entryKind, npcId);
    res.entryByte1 = entryByte1;
    res.dataPtr = dataPtr;
    return res;
}

/* mysteryData_registerNpcVisit(r0 = npc id) -> r0, r1, r2 */
Next mysteryData_registerNpcVisit(void) {
    u32 savedR4 = R4;   /* the original pushes/pops r4; bumpCounterIfMatchesWord2000210_6_809FE36 takes it as an argument */
    NpcVisitResult res = register_npc_visit(R0, G(Toolkit, R10));
    R4 = savedR4;
    R0 = res.result;
    R1 = res.entryByte1;
    R2 = res.dataPtr;
    RETURN_TO_CALLER();
}

/* ── mysteryData_lookupForNavi_809FC96 ── */
/* mysteryData_lookupForNavi_809FC96: 0809FC96-0809FD70 THUMB */
/*   inputs:  r0 r4 r5 r6 r7 r10 r12 lr
 *   outputs: c v r0 r1 r2 r3 r4 r5 r6 r7 r12 lr
 *   clobbers (unused by callers): nz
 *   preserved: r4 r5 r6 r7 r12 */

typedef struct { u32 r0, r1, r2, r3, cmp_val; } MysteryDataResult;
typedef struct { u32 out_index; Rec_extract_gold_output_entry_addr *out_base; } GoldEntryPair;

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
Rec_set_record_byte_pair_record *table_entry_address(u32 index, Toolkit *toolkit);
/* generated wrapper: mysteryData_getFlagEntryAddr_809FADE calls its typed function table_entry_address directly (C values, no guest registers) */
static inline Rec_set_record_byte_pair_record *call_pet_resolve_lookup(u32 navi_id) {
    Rec_set_record_byte_pair_record *outcome = table_entry_address(navi_id, &eToolkit);
    Rec_set_record_byte_pair_record *result = outcome;
    return result;
}

/* register form: calls mysteryData_resolveMapGroupEntry_809FBF2 outside this file, which has no typed C interface yet */
u32 resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(u32 group_id, u32 entry);
/* generated wrapper: mysteryData_resolveMapGroupEntry_809FBF2 calls its typed function resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2 directly (C values, no guest registers) */
static inline Rec_extract_gold_output_entry_addr *call_resolve_map_group_entry(u32 type, Rec_extract_gold_output_entry_addr *data_ptr, u32 entry_ptr, u32 special, u32 navi_id, u32 pet_info) {
    Rec_extract_gold_output_entry_addr *outcome = G(Rec_extract_gold_output_entry_addr, resolve_map_group_entry_mysteryData_resolveMapGroupEntry_809FBF2(type, (u32)(uintptr_t)data_ptr));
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

/* Extract the four output fields from a resolved 8-byte gold-data entry.
 * cmp_val reproduces the SUBS (r2, #1) that sets c,v before return. */
static MysteryDataResult extract_gold_output(Rec_extract_gold_output_entry_addr *entry_addr, u32 mystery_type) {
    MysteryDataResult res;
    res.r0 = entry_addr->unk_04;
    res.r1 = entry_addr->unk_03;
    u32 gold_type = entry_addr->unk_00;
    res.cmp_val = (gold_type - 1) * 10 + mystery_type;
    res.r2 = res.cmp_val - 1;
    res.r3 = gold_type;
    return res;
}

/* Cyclically scan 8 gold entries (stride 8) for the (remaining_count+1)-th
 * entry whose type byte is 3 or 7.  Wraps around indefinitely until found. */
static Rec_extract_gold_output_entry_addr *scan_gold_cyclic(Rec_extract_gold_output_entry_addr *base, u32 remaining_count) {
    u32 idx = 0;
    for (;;) {
        Rec_extract_gold_output_entry_addr *pos = G(Rec_extract_gold_output_entry_addr, (u32)(uintptr_t)base + idx * 8);
        u32 t = pos->unk_00;
        if (t == 3 || t == 7) {
            if ((s32)remaining_count - 1 < 0)
                return pos;
            remaining_count -= 1;
        }
        idx++;
        if (idx >= 8)
            idx = 0;
    }
}

/* Look up mystery-data output for the given Navi ID.
 * toolkit_ptr is the caller's r10 (game toolkit struct).
 * Returns four 0xFF values with C=1 if the ID is absent. */
static MysteryDataResult lookup_mystery_data(u32 navi_id, Toolkit *toolkit_ptr) {
    /* Check whether the current PET Navi has stat byte 0x33 == 1 ("special"). */
    u32 pet_id = call_get_cur_pet_navi();
    u32 special = (call_get_navi_stats_byte(pet_id, 0x33) == 1) ? 1 : 0;

    /* Resolve current map location to the appropriate mystery-data table. */
    GameState *game_state = toolkit_ptr->GameStatePtr;
    u32 map_group  = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;

    Rec_RealWorldMysteryDataMapGroupEntries *table;
    if (map_group >= MAP_GROUP_REAL_WORLD_START) {
        map_group -= MAP_GROUP_REAL_WORLD_START;
        table = G(Rec_RealWorldMysteryDataMapGroupEntries, A_InternetMysteryDataMapGroupEntries);
    } else {
        table = (Rec_RealWorldMysteryDataMapGroupEntries *)RealWorldMysteryDataMapGroupEntries;
    }

    /* Two-level index: group table (8-byte entries, word at +4 = sub-list ptr)
     * then sub-list of 4-byte map-number entries. */
    u32 *group_entry = G(u32, table[map_group].unk_04);
    u32 entry_addr  = group_entry[map_number];

    /* Linear search (stride 0xC) for the entry whose u16 Navi ID at +2 matches. */
    while (LD8(entry_addr) != 0) {
        if (LD16(entry_addr + 2) == navi_id)
            break;
        entry_addr += 0xC;
    }

    if (LD8(entry_addr) == 0) {
        /* Not found: return 0xFF sentinel (C=1, V=0 from CMP 0,0). */
        MysteryDataResult res = { 0xFF, 0xFF, 0xFF, 0xFF, 1 };
        return res;
    }

    /* Found: resolve PET info and mystery-group entry data. */
    Rec_set_record_byte_pair_record *pet_info     = call_pet_resolve_lookup(navi_id);
    u32 mystery_type = LD8(entry_addr);
    Rec_extract_gold_output_entry_addr *data_ptr     = G(Rec_extract_gold_output_entry_addr, LD32(entry_addr + 8));

    Rec_extract_gold_output_entry_addr *resolved = call_resolve_map_group_entry(mystery_type, data_ptr, entry_addr,
                                           special, navi_id, (u32)(uintptr_t)pet_info);

    u32 skip_index = pet_info->unk_01;

    if (mystery_type == 5 && special) {
        /* Type-5 with special Navi: cyclic scan through gold entries. */
        GoldEntryPair gp = call_gold_get_entry(navi_id, skip_index, resolved);
        Rec_extract_gold_output_entry_addr *found = scan_gold_cyclic(gp.out_base, gp.out_index);
        return extract_gold_output(found, mystery_type);
    }

    /* Normal path: direct index into the gold-entry array. */
    GoldEntryPair gp = call_gold_get_entry(navi_id, skip_index, resolved);
    Rec_extract_gold_output_entry_addr *target = G(Rec_extract_gold_output_entry_addr, (u32)(uintptr_t)gp.out_base + gp.out_index * 8);
    return extract_gold_output(target, mystery_type);
}

/* mysteryData_lookupForNavi_809FC96(r0 = navi_id, r10 = toolkit_ptr) -> r0-r3, c, v */
Next mysteryData_lookupForNavi_809FC96(void) {
    MysteryDataResult res = lookup_mystery_data(R0, G(Toolkit, R10));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.cmp_val, 1);
    RETURN_TO_CALLER();
}

/* ── mysteryData_rollGoldMysteryData_809FD70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r6, r7; } call_pickWeightedIndex_8000E3A_result_sub_809FD70;
/* register form: generated wrapper: pickWeightedIndex_8000E3A has no typed C interface yet */
static inline call_pickWeightedIndex_8000E3A_result_sub_809FD70 call_pickWeightedIndex_8000E3A_sub_809FD70(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(pickWeightedIndex_8000E3A);
    return (call_pickWeightedIndex_8000E3A_result_sub_809FD70){ R0, R3, R5, R6, R7 };
}

void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

typedef struct { u32 r1, r6; } call_sub_809FA68_result;
/* register form: generated wrapper: mysteryData_rollPlacementAndContents_809FA68 has no typed C interface yet */
static inline call_sub_809FA68_result call_sub_809FA68_sub_809FD70(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(mysteryData_rollPlacementAndContents_809FA68);
    return (call_sub_809FA68_result){ R1, R6 };
}

#define MYSTERY_STATE_BASE      byte_2000210
#define MYSTERY_ENTRY_SIZE_sub_809FD70      0xC
#define MYSTERY_WEIGHT_BUF_SIZE 0x20
#define MYSTERY_OUT_BUF_SIZE    0x10

/* Pick a random Gold Mystery Data entry (weighted) and resolve it.
 * Stores the chosen index at +3, the entry's ID at +4 and the resolved value at +2.
 * register form: both stack buffers' guest addresses are passed to callees (SP -= N; ... SP += N;) */
static void pick_gold_mystery_data(void) {
    S2000210 *state = &MYSTERY_STATE_BASE;
    u32 entry = A_GoldMysteryDataEntries;
    u32 count = 0;
    u8 *weights;
    u8 *outBuf;
    u32 index;
    u32 chosen;
    u32 param;
    u32 result;

    ST8((u32)(uintptr_t)state + 2, 0);
    ST16((u32)(uintptr_t)state + 6, 0);
    ST16((u32)(uintptr_t)state + 4, 0);

    /* Build the weight table on the stack, one byte per entry, until the terminator */
    SP -= MYSTERY_WEIGHT_BUF_SIZE;
    weights = G(u8, SP);
    while (LD32(entry) != 0) {
        ST8((u32)(uintptr_t)weights + count, LD32(entry + 8));
        entry += MYSTERY_ENTRY_SIZE_sub_809FD70;
        count++;
    }

    index = call_pickWeightedIndex_8000E3A_sub_809FD70((u32)(uintptr_t)weights, count).r0;

    SP -= MYSTERY_OUT_BUF_SIZE;
    outBuf = G(u8, SP);
    ST8((u32)(uintptr_t)state + 3, index);

    chosen = A_GoldMysteryDataEntries + index * MYSTERY_ENTRY_SIZE_sub_809FD70;
    ST16((u32)(uintptr_t)state + 4, LD32(chosen));
    param = LD32(chosen + 4);

    call_ByteFill(outBuf, MYSTERY_OUT_BUF_SIZE, 0xFF);
    result = call_sub_809FA68_sub_809FD70(0, param, (u32)(uintptr_t)outBuf).r1;
    ST8((u32)(uintptr_t)state + 2, result);

    SP += MYSTERY_OUT_BUF_SIZE;
    SP += MYSTERY_WEIGHT_BUF_SIZE;
}

/* mysteryData_rollGoldMysteryData_809FD70: no register arguments (r10 untouched) */
Next mysteryData_rollGoldMysteryData_809FD70(void) {
    pick_gold_mystery_data();
    RETURN_TO_CALLER();
}

/* ── record_writeU16IfIdMatches_809FDCE ── */
/* Update the record's value only if its ID matches the supplied ID. */
void record_write_u16_if_id_matches(u32 id_low, u32 id_high, u32 value) {
    u32 id = id_low | (id_high << 8);

    if (byte_2000210.Unk_04 == id)
        byte_2000210.Unk_06 = value;
}

Next record_writeU16IfIdMatches_809FDCE(void) {
    record_write_u16_if_id_matches(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── rollInternetMysteryData_809FDE0 ── */
/* Result of the mystery-data roll: the values the original leaves behind in r1 and r3.
 * (r2 ends up holding whatever the hash callee leaves in the register, and r0 is a
 * clobber, so neither is carried through here.) */
struct MysteryDataRoll {
    u32 r1;
    u32 r3;
};

/* register form: fills a 16-byte scratch buffer on the guest stack with 0x20 through
 * ByteFill and hashes it with pickWeightedIndex_8000E3A; both are outside this file with no typed C
 * interface yet, and the buffer's guest address has to live in SP. 0x24 bytes are
 * reserved so the buffer sits at the same guest stack address the original uses (it
 * pushes five registers before subtracting 0x10), which also keeps SP identical while
 * the callees run. */
static u32 hash_scratch_state(S2000210 *stateAddr) {
    SP -= 0x24;
    R0 = SP;
    R1 = 0x10;
    R2 = 0x20;
    GUEST_CALL(ByteFill);
    R0 = SP;
    R1 = LD16((u32)(uintptr_t)stateAddr + 6);   /* re-read the state halfword, as the original does after the fill */
    GUEST_CALL(pickWeightedIndex_8000E3A);
    SP += 0x24;
    return R0;
}

/* Roll which mystery data the current internet map block spawns. The state halfword at
 * byte_2000210+6 is hashed (via a 0x20-filled scratch buffer) into a 1-based slot
 * number; the entry list of map byte+4 (biased by 0x80) / group byte+5 is then walked
 * (12 bytes per entry: type, pad, halfword payload) and the payload of the slot-th
 * type-5 entry is stored back into the state halfword, or 0 when the list ends first.
 * When the state is still zero nothing happens and r1/r3 pass through unchanged. */
static struct MysteryDataRoll roll_mystery_data(u32 inR1, u32 inR3) {
    struct MysteryDataRoll out = { inR1, inR3 };

    u32 state = byte_2000210.Unk_06;
    if (state == 0)
        return out;

    u32 target = hash_scratch_state(&byte_2000210) + 1;

    u32 map = LD8(A_byte_2000210 + 4);
    u32 group = LD8(A_byte_2000210 + 5);
    u32 *entryList = G(u32, LD32(A_InternetMysteryDataMapGroupEntries + ((map - 0x80) * 8 + 4)));
    u32 entry = entryList[group];

    u32 hits = 0;
    for (;;) {
        u32 type = LD8(entry);
        if (type == 0) {                      /* end of list: nothing to place */
            byte_2000210.Unk_06 = 0;
            break;
        }
        if (type == 5) {                      /* a mystery-data slot: count it */
            hits++;
            if (hits == target) {             /* target-th slot reached: take it */
                byte_2000210.Unk_06 = LD16(entry + 2);
                break;
            }
        }
        entry += 0xC;
    }

    out.r1 = group << 2;                      /* r1 keeps the group table index shift */
    out.r3 = hits;                            /* r3 keeps the slot counter */
    return out;
}

/* rollInternetMysteryData_809FDE0() — roll the mystery data for the current internet map block.
 * Inputs r4-r7/r10 and r6 are preserved (the original only borrows them and restores
 * them with its pop); r2 is left exactly as pickWeightedIndex_8000E3A leaves it, so the adapter
 * never writes it. Both table-walk exits end on an equal compare, which leaves
 * Z set, N clear, C set and V clear. */
Next rollInternetMysteryData_809FDE0(void) {
    struct MysteryDataRoll out = roll_mystery_data(R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    SET_FLAGS_CMP(0, 0);
    RETURN_TO_CALLER();
}

/* ── bumpCounterIfMatchesWord2000210_6_809FE36 ── */
/* Bump a counter when the id matches the halfword at byte_2000210 + 6.
 * Returns count + 1 if id equals that halfword, else count unchanged. */
u32 bump_if_matches_slot(u32 count, u32 id) {
    u32 slot_id = byte_2000210.Unk_06;
    if (id != slot_id)
        return count;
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
    if (id == byte_2000210.Unk_06) {
        u8 entry_index = byte_2000210.Unk_03;
        data = GoldMysteryDataEntries[entry_index].unk_04;
        content = byte_2000210.Unk_02;
    }

    return (GoldMysteryLookup){ content, data };
}

Next goldMysteryData_GetEntryDataIfIdMatches_809FE44(void) {
    GoldMysteryLookup result = lookup_gold_mystery_entry(R0, R3, G(Rec_extract_gold_output_entry_addr, R4));
    R3 = result.r3;
    R4 = (u32)(uintptr_t)result.r4;
    RETURN_TO_CALLER();
}

/* ── sub_809FE5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; } call_chatbox_setTextParams_8045EFC_result;
/* register form: generated wrapper: chatbox_setTextParams_8045EFC has no typed C interface yet */
static inline call_chatbox_setTextParams_8045EFC_result call_chatbox_setTextParams_8045EFC(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(chatbox_setTextParams_8045EFC);
    return (call_chatbox_setTextParams_8045EFC_result){ R4 };
}

/* Set up the chatbox text parameters from two bytes of byte_2000210:
 * +4 is a two-digit BCD number (passed on as its binary value), +5 is passed through as is.
 * The original splits the digits with the BIOS Div call; plain C division gives the same result. */
static void set_chatbox_params_from_bcd(void) {
    u32 bcd = LD8(A_byte_2000210 + 4);
    u32 number = (bcd / 0x10) * 10 + (bcd % 0x10);
    u32 param = LD8(A_byte_2000210 + 5);

    call_chatbox_setTextParams_8045EFC(number, param, 0, 0);
}

/* sub_809FE5E(): no register arguments */
Next sub_809FE5E(void) {
    /* Flags on reaching the chatbox call: Z set, N/C/V clear (the digit sum cannot
     * carry or overflow). The callee's effect on them is what the caller sees. */
    SET_FLAGS_ADD(0, 0);
    set_chatbox_params_from_bcd();
    RETURN_TO_CALLER();
}

/* ── sub_809FE7A ── */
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
    if (call_TestEventFlagFromImmediate_sub_809FE7A(EVENT_1740_R0, EVENT_1740_R1))
        return;
    /* Flag is set. The original reads byte_2000210 + 2, + 4 and + 5 into r1-r3
     * here. Those values are discarded, so no further work is needed. */
}

/* sub_809FE7A: no register outputs; clobbers r0-r3 and flags. */
Next sub_809FE7A(void) {
    check_event_1740_config();
    RETURN_TO_CALLER();
}
