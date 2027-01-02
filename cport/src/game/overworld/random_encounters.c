/*
 * overworld/random_encounters.c
 * Starts random encounters, picks their battle, and rolls the chips and zenny they give.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_tryEncounter_80AA4C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

PositiveRngResult step_positive_rng(void);
typedef struct {
    u32 value;
    u32 seed_shl1;
} call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0;
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0
call_GetPositiveSignedRNG_battle_tryEncounter_80AA4C0(void) {
    PositiveRngResult result = step_positive_rng();
    return (call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0){result.value, result.seed_shl1};
}

PickResult_pickBattleSettingsEntry_80AA5F4 pick_battle_settings_entry(u32 filter, u32 r4, u32 r5, u32 r6, u32 r7);

u32 get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(
    Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings);
/* generated wrapper: GetBattleSettingsUnk01FromBattleSettings calls its typed function get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings directly (C values, no guest registers) */
static inline u32 call_GetBattleSettingsUnk01FromBattleSettings(
    Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *battle_settings) {
    return get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings(battle_settings);
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

enum {
    STEPS_PER_ENCOUNTER_CHECK = 0x40,
    ENCOUNTER_CLASS_NONE = 7,
    MAX_STEP_BUCKET = 0x10,
    ENCOUNTER_ROLL_MASK = 0x1F,
    ROM_ADDRESS_PAGE = 8,
    SLOT_PICK_MIN_VALUE = 8,
    SLOT_PICK_FILTER = 0x40,
    RARE_PICK_FILTER = 0x20,
    LAST_RESORT_PICK_FILTER = 0x1F,
    RARE_PICK_DIVISOR = 12,
    RARE_PICK_REMAINDER = 6,
    NAVI_STAT_CANCEL_ENCOUNTER_CLASS = 0x28,
    NAVI_STAT_PICK_FILTER = 0x27,
    NAVI_STAT_BATTLE_CANCEL = 0x1E,
    NAVI_STAT_LEVEL_HWORD = 0x3E,
    LEVEL_ROUNDING_BIAS = 4,
    LEVEL_DIVISOR = 5,
};

/* battle_tryEncounter_80AA4C0 (0x080AA4C0): roll for a random battle on a step.
 * Returns the chosen BattleSettings pointer, or 0 if no battle starts,
 * together with the last value looked up on the way. */

static EncounterResult make_result(Rec_get_battle_effects_from_settings_settings *result, u32 last_value) {
    EncounterResult res = {result, last_value};
    return res;
}

EncounterResult try_encounter(u32 initial_value) {
    GameState *game_state = eToolkit.GameStatePtr;
    S2001c04 *encounter = eToolkit.S2001c04_Ptr;
    u32 last_value = initial_value;

    /* Random encounters only happen in map groups 0x80 and up. */
    u8 map_group = game_state->MapGroup;
    if (map_group < MAP_GROUP_REAL_WORLD_START) {
        return make_result(0, last_value);
    }

    /* A roll is made every STEPS_PER_ENCOUNTER_CHECK steps. */
    u32 step_acc = encounter->EncounterStepAccumulator;
    u32 last_check_steps = encounter->LastEncounterCheckSteps;
    last_value = last_check_steps;
    if ((s32)(step_acc - last_check_steps) < STEPS_PER_ENCOUNTER_CHECK) {
        return make_result(0, last_value);
    }
    encounter->LastEncounterCheckSteps = step_acc;

    /* Look up the encounter class for this map. */
    u32 area = map_group - MAP_GROUP_REAL_WORLD_START;
    u8 map_number = game_state->MapNumber;
    u8 encounter_class = overworldEncounterClassTable[(area << 4) + map_number];
    last_value = encounter_class;
    if (encounter_class == ENCOUNTER_CLASS_NONE) {
        return make_result(0, last_value);
    }

    /* A stat of the current NAVI cancels this class. */
    u32 navi = call_GetCurPETNavi();
    u32 cancel_class = call_GetCurPETNaviStatsByte(navi, NAVI_STAT_CANCEL_ENCOUNTER_CLASS);
    u32 effective_class = encounter_class;
    if (cancel_class != 0) {
        effective_class = 0;
    }
    last_value = effective_class;

    /* Per-class threshold, indexed by accumulated steps (capped). */
    u32 step_bucket = step_acc >> 6;
    if (step_bucket > MAX_STEP_BUCKET) {
        step_bucket = MAX_STEP_BUCKET;
    }
    u8 threshold = overworldEncounterThresholdTable_8020C5C[(step_bucket << 3) + effective_class];

    /* Roll 0..31; the encounter fails if the roll meets the threshold. */
    u32 roll = call_GetRNG() & ENCOUNTER_ROLL_MASK;
    last_value = roll;
    if (roll >= threshold) {
        return make_result(0, last_value);
    }

    /* Gated encounters can reuse a battle that was already set up. */
    if (encounter->EncounterGateFlag != 0) {
        call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0 gated =
            call_GetPositiveSignedRNG_battle_tryEncounter_80AA4C0();
        last_value = gated.seed_shl1;
        if ((gated.value & 1) == 0) {
            u32 battle_data = encounter->OptCurBattleDataPtr;
            if (battle_data != 0 && (battle_data >> 24) == ROM_ADDRESS_PAGE) {
                BattleState *prepared = (BattleState *)(uintptr_t)battle_data;
                game_state->CurBattleDataPtr = prepared;
                return make_result((Rec_get_battle_effects_from_settings_settings *)prepared, last_value);
            }
        }
    }

    /* The fixed slot in dword_2000B30 is tried once, then marked used.
     * The pick only hands its last four arguments back, so they are 0. */
    BattleState *settings = NULL;
    bool have_settings = false;
    if (dword_2000B30.unk_02 == 0 && dword_2000B30.unk_00_u16 >= SLOT_PICK_MIN_VALUE) {
        BattleState *slot_entry = pick_battle_settings_entry(SLOT_PICK_FILTER, 0, 0, 0, 0).entry;
        last_value = SLOT_PICK_FILTER;
        if (slot_entry != NULL) {
            dword_2000B30.unk_02 = 1;
            last_value = 1;
            settings = slot_entry;
            have_settings = true;
        }
    }

    /* Otherwise, a roll with the right remainder tries the rare pick. */
    if (!have_settings) {
        call_GetPositiveSignedRNG_result_battle_tryEncounter_80AA4C0 rare_roll =
            call_GetPositiveSignedRNG_battle_tryEncounter_80AA4C0();
        last_value = rare_roll.seed_shl1;
        if (bios_divide(rare_roll.value, RARE_PICK_DIVISOR).remainder == RARE_PICK_REMAINDER) {
            BattleState *rare_entry = pick_battle_settings_entry(RARE_PICK_FILTER, 0, 0, 0, 0).entry;
            last_value = RARE_PICK_FILTER;
            if (rare_entry != NULL) {
                settings = rare_entry;
                have_settings = true;
            }
        }
    }

    /* Fall back to the filter chosen by a NAVI stat, then the last resort. */
    if (!have_settings) {
        u32 filter_navi = call_GetCurPETNavi();
        u32 navi_filter = call_GetCurPETNaviStatsByte(filter_navi, NAVI_STAT_PICK_FILTER);
        settings = pick_battle_settings_entry(navi_filter, 0, 0, 0, 0).entry;
        last_value = navi_filter;
        if (settings == NULL) {
            settings = pick_battle_settings_entry(LAST_RESORT_PICK_FILTER, 0, 0, 0, 0).entry;
            last_value = LAST_RESORT_PICK_FILTER;
        }
    }

    /* Record the chosen battle. */
    game_state->CurBattleDataPtr = settings;

    /* Without Sneak Run, a NAVI stat decides whether the level check applies. */
    if (encounter->SneakRunStepsLeft == 0) {
        u32 cancel_navi = call_GetCurPETNavi();
        u32 battle_cancel = call_GetCurPETNaviStatsByte(cancel_navi, NAVI_STAT_BATTLE_CANCEL);
        if (battle_cancel == 0) {
            return make_result((Rec_get_battle_effects_from_settings_settings *)settings, last_value);
        }
    }

    /* Accept the battle unless the NAVI's level value exceeds the battle's. */
    s32 battle_level = call_GetBattleSettingsUnk01FromBattleSettings(
        (Rec_get_battle_settings_unk01_GetBattleSettingsUnk01FromBattleSettings_battle_settings *)settings);
    u32 level_navi = call_GetCurPETNavi();
    u32 navi_hword = call_GetCurPETNaviStatsHword(level_navi, NAVI_STAT_LEVEL_HWORD);
    s32 navi_level = bios_divide(navi_hword + LEVEL_ROUNDING_BIAS, LEVEL_DIVISOR).quotient;
    if (navi_level <= battle_level) {
        return make_result((Rec_get_battle_effects_from_settings_settings *)settings, last_value);
    }

    /* Reset the step counters after a battle is cancelled. */
    encounter->EncounterStepAccumulator = 0;
    encounter->LastEncounterCheckSteps = 0;
    return make_result(0, last_value);
}

Next battle_tryEncounter_80AA4C0(void) {
    u32 saved_r7 = R7; /* the battle-settings pick can leave it changed */
    EncounterResult res = try_encounter(R2);
    R0 = (u32)(uintptr_t)res.result;
    R2 = res.out_r2;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chooseRandomEncounterMaybe_80aa5e4 ── */
PickResult_pickBattleSettingsEntry_80AA5F4 pick_battle_settings_entry(u32 filter, u32 r4, u32 r5, u32 r6, u32 r7);

enum {
    /* bitmask of the battle settings entries allowed for this random encounter */
    RANDOM_ENCOUNTER_FILTER = 0x1F
};

/* Pick a random encounter for the current map, make it the current battle data and return its entry.
 * The first three values are carried through the pick for the caller. */
u32 choose_random_encounter_maybe(u32 kept_first, u32 kept_second, u32 kept_third) {
    GameState *game_state = eToolkit.GameStatePtr;
    /* the pick runs with the game state address as its last carried value */
    PickResult_pickBattleSettingsEntry_80AA5F4 picked =
        pick_battle_settings_entry(RANDOM_ENCOUNTER_FILTER, kept_first, kept_second, kept_third, (uintptr_t)game_state);

    /* the picker returns the entry's address as a number */
    game_state->CurBattleDataPtr = picked.entry;
    return (uintptr_t)picked.entry;
}

/* chooseRandomEncounterMaybe_80aa5e4 (080AA5E4): no arguments beyond the toolkit, no flags. */
Next chooseRandomEncounterMaybe_80aa5e4(void) {
    u32 saved_first = R4, saved_second = R5, saved_third = R6, saved_fourth = R7;
    R2 = RANDOM_ENCOUNTER_FILTER;
    R0 = choose_random_encounter_maybe(saved_first, saved_second, saved_third);
    R4 = saved_first;
    R5 = saved_second;
    R6 = saved_third;
    R7 = saved_fourth;
    RETURN_TO_CALLER();
}

/* ── pickBattleSettingsEntry_80AA5F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct {
    u32 r0, r2, r4, r5, r6, r8, r9, r10, r11, r12;
} call_dispatchGameHandlerByIndex_80AA6A4_result;
/* register form: generated wrapper: dispatchGameHandlerByIndex_80AA6A4 has no typed C interface yet */
static inline call_dispatchGameHandlerByIndex_80AA6A4_result call_dispatchGameHandlerByIndex_80AA6A4(u32 r0, u32 r7) {
    R0 = r0;
    R7 = r7;
    GUEST_CALL(dispatchGameHandlerByIndex_80AA6A4);
    return (call_dispatchGameHandlerByIndex_80AA6A4_result){R0, R2, R4, R5, R6, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r2, r4, r6, r7;
} call_battle_getEnemyIconFlags_80AA824_result;
/* register form: generated wrapper: battle_getEnemyIconFlags_80AA824 has no typed C interface yet */
static inline call_battle_getEnemyIconFlags_80AA824_result call_battle_getEnemyIconFlags_80AA824(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getEnemyIconFlags_80AA824);
    return (call_battle_getEnemyIconFlags_80AA824_result){R0, R2, R4, R6, R7};
}

/* pickBattleSettingsEntry_80AA5F4 (080AA5F4-080AA6A4, bn6f).
 *
 * Picks one entry from the current map's battle-settings list. The list is
 * chosen by story-event flags, filtered by the caller's mask (r2), and the
 * winner is chosen by the current frame counter.
 *
 * Scratch candidate storage is a C array, not guest stack memory. Nothing
 * outside this function reads the original's frame, and its address is never
 * passed to a callee.
 *
 * The original saves r4-r7 with push and restores them with pop, so the
 * caller sees their entry values. The callee wrappers may change them, so the
 * entry values are passed in and returned unchanged. */

#define PICK_CANDIDATE_CAP 29   /* the original's 0xEC-byte frame holds 29 eight-byte slots */
#define PICK_ENTRY_SIZE    0x10 /* list entries are 16 bytes */
#define PICK_END_MARKER    0xFF /* first byte of the terminating entry */
#define PICK_HANDLER_OFF   7    /* offset of the handler index byte within an entry */

/* Returns the address of the table-pointer slot for the active event set. */
static u32 settings_slot_for_events(void) {
    /* movflag EVENT_67F: r0 = 6, r1 = 0x7F. The flag is set when Z is clear. */
    if (!call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(6, 0x7F)) {
        return A_off_8020178;
    }
    /* movflag EVENT_680 */
    if (!call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(6, 0x80)) {
        return A_off_8020180;
    }
    /* movflag EVENT_681 */
    if (!call_TestEventFlagFromImmediate_pickBattleSettingsEntry_80AA5F4(6, 0x81)) {
        return A_off_8020188;
    }
    return A_off_8020170;
}

/* filter:   the caller's mask (original r2).
 * toolkit:  the global toolkit pointer (original r10).
 * r4..r7:   the caller's register values, returned unchanged.
 * The chosen entry address goes in .entry, or 0 if no entry qualifies. */
PickResult_pickBattleSettingsEntry_80AA5F4 pick_battle_settings_entry(u32 filter, u32 r4, u32 r5, u32 r6, u32 r7) {
    PickResult_pickBattleSettingsEntry_80AA5F4 res = {0, r4, r5, r6, r7};

    u32 slot = settings_slot_for_events();
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Groups 0x80 and up use the second table, with the group index rebased. */
    if (mapGroup >= MAP_GROUP_REAL_WORLD_START) {
        mapGroup -= MAP_GROUP_REAL_WORLD_START;
        slot += 4;
    }

    /* Two-level lookup: table -> group list -> entry list for this map. */
    u32 *groupList = G(u32, LD32(LD32(slot) + mapGroup * 4));
    u32 entry = groupList[mapNumber];

    /* Collect entries whose handler dispatch succeeds and whose icon flags
     * overlap the filter. Each candidate has weight 1. */
    u32 candidates[PICK_CANDIDATE_CAP];
    u32 count = 0;
    for (; LD8(entry) != PICK_END_MARKER; entry += PICK_ENTRY_SIZE) {
        u8 handlerIndex = LD8(entry + PICK_HANDLER_OFF);
        if (call_dispatchGameHandlerByIndex_80AA6A4(handlerIndex, entry).r0 == 0) {
            continue;
        }
        if ((call_battle_getEnemyIconFlags_80AA824(entry).r0 & filter) == 0) {
            continue;
        }
        if (count < PICK_CANDIDATE_CAP) {
            candidates[count++] = entry;
        }
    }

    if (count == 0) {
        return res;
    }

    /* Every candidate has weight 1, so the frame counter modulo the count
     * selects the same index the original's remainder loop would. */
    u32 frame = iCurrFrame;
    res.entry = G(BattleState, candidates[frame % count]);
    return res;
}

/* pickBattleSettingsEntry_80AA5F4(r2 = filter, r10 = toolkit, r4-r7 kept) -> r0 */
Next pickBattleSettingsEntry_80AA5F4(void) {
    PickResult_pickBattleSettingsEntry_80AA5F4 res = pick_battle_settings_entry(R2, R4, R5, R6, R7);
    R0 = (u32)(uintptr_t)res.entry;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── dispatchGameHandlerByIndex_80AA6A4 ── */
u32 always_true_alwaysTrue_80AA6E8(void);
u32 check_version_boss_spawn(Rec_check_version_boss_spawn_table *table);
CounterCheck check_counter_at_least_eight(void);
u32 is_event_flag_212_set(void);
u32 check_event_213(void);
LuckyRollResult lucky_roll_succeeds(u32 rng_seed_shl1);
bool read_event_flag_215(void);
EventFlag216Result check_event_flag_216(u32 passthrough);
u32 check_event_flag_217(void);
u32 is_event_218_set(void);
u32 is_event_flag_219_set(void);
u32 is_event_222_set(void);

/* Selectors of JumpTable80AA6B8 (an index; the ROM words, in order: 0x080aa6e9, 0x080aa6ed, 0x080aa757, 0x080aa765, 0x080aa779, 0x080aa78d, 0x080aa7ad, 0x080aa7c1, 0x080aa7d5, 0x080aa7e9, 0x080aa7fd, 0x080aa811). */
enum {
    RUN_ALWAYS_TRUE = 0,
    RUN_BATTLE_CHECK_VERSION_BOSS_SPAWN = 1,
    RUN_IS_HALFWORD2000_B30_AT_LEAST8 = 2,
    RUN_IS_EVENT_FLAG212_SET = 3,
    RUN_IS_EVENT_FLAG213_SET = 4,
    RUN_TRY_EVENT214_LUCKY_ROLL = 5,
    RUN_GET_EVENT_FLAG215_AS_BOOL = 6,
    RUN_IS_EVENT_FLAG216_SET = 7,
    RUN_CHECK_EVENT_FLAG217 = 8,
    RUN_E_IS_EVENT218_SET = 9,
    RUN_GET_EVENT_FLAG219 = 10,
    RUN_GET_EVENT_FLAG222 = 11,
};

/* Whether the battle settings entry with condition INDEX can be picked. TABLE is the group of entries it is in. */
static u32 dispatch_handler(u32 index, const Rec_check_version_boss_spawn_table *table, u32 rng_seed_shl1,
                            u32 passthrough) {
    switch (index) {
    case RUN_ALWAYS_TRUE:
        return always_true_alwaysTrue_80AA6E8();
    case RUN_BATTLE_CHECK_VERSION_BOSS_SPAWN:
        return check_version_boss_spawn(table);
    case RUN_IS_HALFWORD2000_B30_AT_LEAST8:
        return check_counter_at_least_eight().result;
    case RUN_IS_EVENT_FLAG212_SET:
        return is_event_flag_212_set();
    case RUN_IS_EVENT_FLAG213_SET:
        return check_event_213();
    case RUN_TRY_EVENT214_LUCKY_ROLL:
        return lucky_roll_succeeds(rng_seed_shl1).succeeded;
    case RUN_GET_EVENT_FLAG215_AS_BOOL:
        return read_event_flag_215();
    case RUN_IS_EVENT_FLAG216_SET:
        return check_event_flag_216(passthrough).is_set;
    case RUN_CHECK_EVENT_FLAG217:
        return check_event_flag_217();
    case RUN_E_IS_EVENT218_SET:
        return is_event_218_set();
    case RUN_GET_EVENT_FLAG219:
        return is_event_flag_219_set();
    case RUN_GET_EVENT_FLAG222:
        return is_event_222_set();
    default: /* past the handler table */
        return 0;
    }
}

/* dispatchGameHandlerByIndex_80AA6A4(r0 = index, r7 = settings entries) */
Next dispatchGameHandlerByIndex_80AA6A4(void) {
    R0 = dispatch_handler(R0, G(Rec_check_version_boss_spawn_table, R7), R2, R4);
    RETURN_TO_CALLER();
}

/* ── alwaysTrue_80AA6E8 ── */
/* alwaysTrue_80AA6E8: returns 1 unconditionally. */
u32 always_true_alwaysTrue_80AA6E8(void) {
    return 1;
}

/* alwaysTrue_80AA6E8(void) -> r0 = 1 (flags clobbered, not part of the contract) */
Next alwaysTrue_80AA6E8(void) {
    R0 = always_true_alwaysTrue_80AA6E8();
    RETURN_TO_CALLER();
}

/* ── battle_checkVersionBossSpawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_battle_checkVersionBossSpawn(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_check_version_boss_spawn_info *call_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx) {
    u32 offset;
    Rec_check_version_boss_spawn_info *result =
        G(Rec_check_version_boss_spawn_info, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

u32 spawn_slot_byte(u32 slot);
/* generated wrapper: battle_getSpawnSlotByte calls its typed function spawn_slot_byte directly (C values, no guest registers) */
static inline u32 call_battle_getSpawnSlotByte(u32 slot) {
    return spawn_slot_byte(slot);
}

enum {
    BOSS_SPAWN_EVENT_FLAG = 0x1D8, /* story flag that enables the boss spawn */
    ENTRY_KIND_ENEMY = 0x10,
    ENTRY_KIND_END = 0xF0,
    ENTRY_KIND_MASK = 0xFE,      /* bit 0 of the kind byte is ignored */
    ENEMY_INDEX_HIGH_MASK = 0xF, /* top 4 bits of the 12-bit enemy index */
    BOSS_MIN_ACTOR_TYPE = 4
};

/* Scans the enemy list of `table` for a version-0 boss actor whose spawn slot
 * passes the limit for its actor type. Returns 1 if the check passes, else 0. */
u32 check_version_boss_spawn(Rec_check_version_boss_spawn_table *table) {
    u32 result = 0;
    u32 boss_type = 0; /* actor type of the last matching enemy (0 if none) */
    u32 boss_slot = 0; /* spawn slot byte of that enemy */

    /* The event flag must be set, otherwise there is no boss spawn. */
    if (call_TestEventFlagFromImmediate_battle_checkVersionBossSpawn(BOSS_SPAWN_EVENT_FLAG >> 8,
                                                                     BOSS_SPAWN_EVENT_FLAG & 0xFF)) {
        return result;
    }

    EnemySpawnEntry *entry = table->unk_0C;
    for (;;) {
        u32 kind = entry->Kind & ENTRY_KIND_MASK;
        if (kind == ENTRY_KIND_END) {
            break;
        }

        if (kind == ENTRY_KIND_ENEMY) {
            u32 enemy_index = entry->EnemyIndexLow + ((entry->EnemyIndexHigh & ENEMY_INDEX_HIGH_MASK) << 8);
            Rec_check_version_boss_spawn_info *info = call_GetVerActorTyAndAIIdx_80182B4(enemy_index);

            /* Only version 0 enemies with a boss-range actor type qualify. */
            if (info->unk_01 == 0) {
                u32 actor_type = info->unk_00;
                if (actor_type >= BOSS_MIN_ACTOR_TYPE) {
                    boss_type = actor_type;
                    boss_slot = info->unk_02;
                }
            }
        }

        entry++;
    }

    if (boss_type < BOSS_MIN_ACTOR_TYPE) {
        return result;
    }

    /* The slot must be at or above the per-type limit. */
    u32 slot_byte = call_battle_getSpawnSlotByte(boss_slot);
    u32 limit = word_80AA754[boss_type - BOSS_MIN_ACTOR_TYPE];
    if (slot_byte >= limit) {
        result = 1;
    }

    return result;
}

/* battle_checkVersionBossSpawn: takes the table pointer and returns 0 or 1.
 * The original's push/pop restores the registers it works in, so they are left untouched. */
Next battle_checkVersionBossSpawn(void) {
    R0 = check_version_boss_spawn(G(Rec_check_version_boss_spawn_table, R7));
    RETURN_TO_CALLER();
}

/* ── isHalfword2000B30AtLeast8_80AA756 ── */
enum {
    COUNTER_THRESHOLD = 8 /* the counter value from which the check reports true */
};

/* Reads the battle counter at dword_2000B30 and reports whether it has reached the threshold. */
CounterCheck check_counter_at_least_eight(void) {
    CounterCheck out;
    u16 count = dword_2000B30.unk_00_u16;

    out.count = count;
    if (count < COUNTER_THRESHOLD) {
        out.result = 0;
    } else {
        out.result = 1;
    }
    return out;
}

Next isHalfword2000B30AtLeast8_80AA756(void) {
    CounterCheck check = check_counter_at_least_eight();
    R0 = check.result;
    R2 = check.count;
    RETURN_TO_CALLER();
}

/* ── isEventFlag212Set_80AA764 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_isEventFlag212Set_80AA764(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Event flag 0x212 is passed to TestEventFlagFromImmediate as two bytes. */
enum {
    EVENT_212_FLAG_HIGH_BYTE = 0x2,
    EVENT_212_FLAG_LOW_BYTE = 0x12,
};

/* isEventFlag212Set_80AA764: returns 1 if event flag 0x212 is set, else 0.
 * TestEventFlagFromImmediate sets Z when the flag is clear. The original
 * pops r4 back to its entry value, so r4 is never written here. */
u32 is_event_flag_212_set(void) {
    if (call_TestEventFlagFromImmediate_isEventFlag212Set_80AA764(EVENT_212_FLAG_HIGH_BYTE, EVENT_212_FLAG_LOW_BYTE)) {
        return 0;
    }
    return 1;
}

/* isEventFlag212Set_80AA764 -> r0 = 1 if flag 0x212 is set, else 0; r4 unchanged */
Next isEventFlag212Set_80AA764(void) {
    R0 = is_event_flag_212_set();
    RETURN_TO_CALLER();
}

/* ── isEventFlag213Set_80AA778 ── */
/* Event flag EVENT_213 as TestEventFlagFromImmediate takes it: bank and index. */
enum {
    EVENT_213_FLAG_BANK = 2,
    EVENT_213_FLAG_INDEX = 0x13,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_80AA778(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Returns 1 if event flag EVENT_213 is set, else 0.
 * (Z is clear when the flag is set.) */
u32 check_event_213(void) {
    if (!call_TestEventFlagFromImmediate_sub_80AA778(EVENT_213_FLAG_BANK, EVENT_213_FLAG_INDEX)) {
        return 1; /* flag set */
    }
    return 0; /* flag clear */
}

/* isEventFlag213Set_80AA778() -> r0 = EVENT_213 state; r4 is preserved (pushed/popped). */
Next isEventFlag213Set_80AA778(void) {
    R0 = check_event_213();
    RETURN_TO_CALLER();
}

/* ── tryEvent214LuckyRoll_80AA78C ── */
/* Event 214 is passed to TestEventFlagFromImmediate as two bytes. */
enum {
    EVENT_214_FLAG_HIGH_BYTE = 2,
    EVENT_214_FLAG_LOW_BYTE = 0x14,
    LUCKY_ROLL_MAX = 0xC0, /* roll at or below this succeeds: ~75% chance */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_tryEvent214LuckyRoll_80AA78C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

PositiveRngResult step_positive_rng(void);

/* Event 214 lucky roll: succeeds only if EVENT_214 is set and the low byte
 * of the positive-signed RNG roll is at most LUCKY_ROLL_MAX.
 * succeeded is 1 on success, 0 otherwise. rng_seed_shl1 keeps the value passed
 * in when the RNG is not stepped. */
LuckyRollResult lucky_roll_succeeds(u32 rng_seed_shl1) {
    LuckyRollResult result = {0, rng_seed_shl1};

    /* true when the event flag is clear */
    bool event_flag_clear =
        call_TestEventFlagFromImmediate_tryEvent214LuckyRoll_80AA78C(EVENT_214_FLAG_HIGH_BYTE, EVENT_214_FLAG_LOW_BYTE);
    if (event_flag_clear) {
        return result;
    }

    PositiveRngResult rng = step_positive_rng();
    result.rng_seed_shl1 = rng.seed_shl1;

    u32 roll = rng.value & 0xFF;
    if (roll <= LUCKY_ROLL_MAX) {
        result.succeeded = 1;
    }

    return result;
}

/* tryEvent214LuckyRoll_80AA78C: returns 1 if the lucky roll succeeded, else 0.
 * The original's saved registers are restored by its pop, so they are not written here. */
Next tryEvent214LuckyRoll_80AA78C(void) {
    LuckyRollResult result = lucky_roll_succeeds(R2);
    R0 = result.succeeded;
    R2 = result.rng_seed_shl1;
    RETURN_TO_CALLER();
}

/* ── get_eventFlag215AsBool ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_get_eventFlag215AsBool(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Read the story/scene event flag EVENT_215 (bank in the high byte, index in the
 * low byte) and return it as a plain boolean: 1 when the flag is set, 0 when not.
 * TestEventFlagFromImmediate leaves Z clear when the flag is set. */
bool read_event_flag_215(void) {
    if (call_TestEventFlagFromImmediate_get_eventFlag215AsBool(EVENT_215 >> 8, EVENT_215 & 0xFF)) {
        return false; /* flag clear */
    }
    return true; /* flag set */
}

/* get_eventFlag215AsBool() -> r0 = flag as 0/1 (r4 is saved and restored) */
Next get_eventFlag215AsBool(void) {
    R0 = read_event_flag_215();
    RETURN_TO_CALLER();
}

/* ── isEventFlag216Set ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_isEventFlag216Set(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* EVENT_216 is flag bank 2, index 0x16 (the "movflag EVENT_216" of the original). */
enum {
    EVENT_216_BANK = 2,
    EVENT_216_INDEX = 0x16,
};

/* Returns whether event flag 216 is currently set. */
EventFlag216Result check_event_flag_216(u32 passthrough) {
    EventFlag216Result result;

    /* TestEventFlagFromImmediate: Z is clear when the flag is set. */
    bool is_set = !call_TestEventFlagFromImmediate_isEventFlag216Set(EVENT_216_BANK, EVENT_216_INDEX);

    result.is_set = is_set ? 1u : 0u;
    result.passthrough = passthrough;
    return result;
}

/* isEventFlag216Set() -> r0 = flag state, r4 = passthrough */
Next isEventFlag216Set(void) {
    EventFlag216Result result = check_event_flag_216(R4);
    R0 = result.is_set;
    R4 = result.passthrough;
    RETURN_TO_CALLER();
}

/* ── checkEventFlag217 ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

/* The two bytes of the story flag number 0x217, as the flag test takes them. */
enum { EVENT_FLAG_217_HIGH = 0x02, EVENT_FLAG_217_LOW = 0x17 };

/* Checks whether story/event flag 217 is set. */
u32 check_event_flag_217(void) {
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_FLAG_217_HIGH, EVENT_FLAG_217_LOW);
    u32 check;

    check = (flag.value & flag.mask) != 0;
    return check;
}

/* checkEventFlag217: returns r0 = 1 if EVENT_217 is set, else 0. r4 is preserved. */
Next checkEventFlag217(void) {
    u32 check = check_event_flag_217();
    R0 = check;
    RETURN_TO_CALLER();
}

/* ── e_isEvent218Set ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_e_isEvent218Set(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Whether story event flag 0x218 is set: 1 if set, 0 if clear. */
u32 is_event_218_set(void) {
    /* The flag number is passed as two immediates: high byte, then low byte.
     * TestEventFlagFromImmediate leaves Z set when the flag is clear. */
    if (call_TestEventFlagFromImmediate_e_isEvent218Set(EVENT_218 >> 8, EVENT_218 & 0xFF)) {
        return 0;
    }
    return 1;
}

/* e_isEvent218Set() -> r0 */
Next e_isEvent218Set(void) {
    R0 = is_event_218_set();
    RETURN_TO_CALLER();
}

/* ── get_eventFlag219 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_get_eventFlag219(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Is event flag 219 set? Returns 1 if it is, 0 if not. */
u32 is_event_flag_219_set(void) {
    /* TestEventFlagFromImmediate takes the flag number split into high and low bytes;
     * Z is clear when the flag is set. */
    if (call_TestEventFlagFromImmediate_get_eventFlag219(EVENT_219 >> 8, EVENT_219 & 0xFF)) {
        return 0;
    }
    return 1;
}

/* get_eventFlag219() -> r0 (r4 is saved and restored, so it is left untouched) */
Next get_eventFlag219(void) {
    R0 = is_event_flag_219_set();
    RETURN_TO_CALLER();
}

/* ── get_eventFlag222 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_get_eventFlag222(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Whether event flag 0x222 is set: 1 if so, 0 if not. */
u32 is_event_222_set(void) {
    /* The flag number is passed split into its high and low bytes.
     * TestEventFlag leaves Z clear when the flag is set. */
    if (call_TestEventFlagFromImmediate_get_eventFlag222(EVENT_222 >> 8, EVENT_222 & 0xFF)) {
        return 0;
    }
    return 1;
}

/* get_eventFlag222() -> r0 (r4 is left as on entry) */
Next get_eventFlag222(void) {
    R0 = is_event_222_set();
    RETURN_TO_CALLER();
}

/* ── battle_getEnemyIconFlags_80AA824 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Struct2Lookup lookup_enemy_struct2(u32 enemy_idx);
/* generated wrapper: enemy_getStruct2 calls its typed function lookup_enemy_struct2 directly (C values, no guest registers) */
static inline u32 call_enemy_getStruct2(u32 enemy_idx) {
    return (u32)(uintptr_t)lookup_enemy_struct2(enemy_idx).r0;
}

enum {
    SEEDED_OBJ_TYPE = 2, /* object byte value that pre-sets an icon flag */
    SEEDED_ICON_FLAGS = 0x40,
    ENTRY_KIND_MASK_battle_getEnemyIconFlags_80AA824 = 0xF0,
    ENTRY_KIND_ENEMY_battle_getEnemyIconFlags_80AA824 = 0x10,
    ENTRY_KIND_END_battle_getEnemyIconFlags_80AA824 = 0xF0,
    ENEMY_INDEX_HIGH_MASK_battle_getEnemyIconFlags_80AA824 = 0x0F,
    ICON_NUMBER_SHIFT = 12,
    SPECIAL_ENEMY_MIN_CLASS = 4,
    SPECIAL_ENEMY_ICON_FLAGS = 0x20
};

/* One 4-byte entry of the object's enemy list; layout as this function uses it. */
typedef struct {
    u8 Kind;
    u8 pad_01;
    u8 EnemyIndexLow;
    u8 EnemyIndexHigh;
} EnemyIconListEntry;

/* The 6-byte enemy data record; layout as this function uses it. */
typedef struct {
    u16 IconInfo; /* top nibble: icon bit number */
    u8 IconClass;
    u8 pad_03[3];
} EnemyIconRecord;

/* Walk the object's enemy list and collect the HUD icon bit of each enemy.
 * An enemy of a special class ends the walk with the special icon flags alone.
 * Also returns the last icon bit that was added (the incoming value if none was). */
struct enemy_icon_walk_result sub_80AA824_impl(Rec_sub_80AA824_impl_obj *obj, u32 lastIconBit) {
    u32 flags = (obj->unk_07 == SEEDED_OBJ_TYPE) ? SEEDED_ICON_FLAGS : 0;
    const EnemyIconListEntry *entry = (const EnemyIconListEntry *)obj->unk_0C;

    for (;; entry++) {
        u32 kind = entry->Kind & ENTRY_KIND_MASK_battle_getEnemyIconFlags_80AA824;
        if (kind == ENTRY_KIND_END_battle_getEnemyIconFlags_80AA824) {
            return (struct enemy_icon_walk_result){flags, lastIconBit};
        }

        if (kind != ENTRY_KIND_ENEMY_battle_getEnemyIconFlags_80AA824) {
            continue;
        }

        u32 enemyIndex = entry->EnemyIndexLow +
                         ((entry->EnemyIndexHigh & ENEMY_INDEX_HIGH_MASK_battle_getEnemyIconFlags_80AA824) << 8);
        Struct2Lookup lookup = lookup_enemy_struct2(enemyIndex);
        const EnemyIconRecord *record;
        /* the lookup result begins with the address of the enemy's data record */
        __builtin_memcpy(&record, &lookup, sizeof record);

        lastIconBit = 1u << (record->IconInfo >> ICON_NUMBER_SHIFT);
        flags |= lastIconBit;

        if (record->IconClass >= SPECIAL_ENEMY_MIN_CLASS) {
            return (struct enemy_icon_walk_result){SPECIAL_ENEMY_ICON_FLAGS, lastIconBit};
        }
    }
}

/* battle_getEnemyIconFlags_80AA824(r0 = enemy object ptr, r2 = in/out flag word) -> r0, r2 */
Next battle_getEnemyIconFlags_80AA824(void) {
    struct enemy_icon_walk_result res = sub_80AA824_impl(G(Rec_sub_80AA824_impl_obj, R0), R2);
    R0 = res.r0;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── nullsub_80AA86E ── */
/* nullsub_80AA86E: a no-op return stub. The original pushes r4 and lr, then pops
 * them straight back into r4 and pc, so the only effect is a return to the
 * caller with r4 unchanged. The literal pool after the code is data, not code. */
void return_without_effect(void) {
    /* Nothing to do: r4 is preserved and the return is done by the adapter. */
}

/* nullsub_80AA86E(lr = return address) -> r4 unchanged */
Next nullsub_80AA86E(void) {
    return_without_effect();
    RETURN_TO_CALLER();
}

/* ── battle_rollRandomItemDrops_80AA88C ── */
PositiveRngResult step_positive_rng(void);
EnemyAiRecordResult resolve_enemy_ai_record(u32 enemyIndex);

enum {
    OPPONENT_SLOTS = 4,
    CHIP_OFFSET_MASK = 0x1E, /* byte offset of one of 16 halfword table entries */
    NO_HELD_CHIP = 0xFFFF
};

/* Battle state, layout as this function uses it: the list of opponent objects. */
typedef struct {
    u8 pad_00[0x90];
    BattleObject *opponents[OPPONENT_SLOTS];
} BattleOpponentList;

/*
 * Give at most one enemy a held chip: each opponent draws an entry from its
 * held-chip table with bits of one RNG value, and the last one that draws a
 * real chip receives it.
 */
HeldChipRollResult roll_held_chip_drop(void) {
    PositiveRngResult random = step_positive_rng();
    u32 rng = random.value;
    BattleObject *chosen_enemy = NULL;
    u32 chosen_chip = 0;
    BattleOpponentList *list = (BattleOpponentList *)eToolkit.BattleStatePtr;
    HeldChipRollResult result;
    u32 slot;

    result.seed_or_ai_offset = random.seed_shl1;
    result.sign_or_version_offset = random.seed_sign;

    for (slot = 0; slot < OPPONENT_SLOTS; slot++) {
        BattleObject *enemy = list->opponents[slot];
        if (enemy != NULL) {
            EnemyAiRecordResult table = resolve_enemy_ai_record(enemy->NameID);
            u32 entry;
            u32 chip;

            result.seed_or_ai_offset = table.aiOffset;
            result.sign_or_version_offset = table.versionOffset;

            rng >>= 4;
            entry = (rng & CHIP_OFFSET_MASK) >> 1;
            rng >>= 5;

            chip = table.record[entry];
            if (chip != NO_HELD_CHIP) {
                chosen_enemy = enemy;
                chosen_chip = chip;
            }
        }
    }

    if (chosen_enemy != NULL) {
        chosen_enemy->Chip = chosen_chip;
        chosen_enemy->ChipsHeld = 1;
    }

    result.slots_checked = slot;
    return result;
}

/* Roll the held chip at enemy spawn; returns the number of opponent slots checked. */
u32 roll_random_drop(void) {
    return roll_held_chip_drop().slots_checked;
}

/* battle_rollRandomItemDrops_80AA88C(r10 = toolkit) -> flags c/v from the loop exit compare */
Next battle_rollRandomItemDrops_80AA88C(void) {
    HeldChipRollResult result = roll_held_chip_drop();
    R2 = result.seed_or_ai_offset;
    R3 = result.sign_or_version_offset;
    SET_FLAGS_CMP(result.slots_checked, OPPONENT_SLOTS);
    RETURN_TO_CALLER();
}

/* ── battle_rollRewardAndBonus_80AA8E0 ── */
ChipAttrResult pick_chip_attr(u16 *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);

/* The rolled chip attribute and the battle's second reward bonus (both 0 when nothing is rolled),
 * with the carry and overflow left for the caller. */

/* Rolls the chip reward when count is nonzero and reads the battle state's Reward2Bonus.
 * With count 0 the carry and overflow passed in are returned unchanged. */
RewardRollResult roll_reward_and_bonus(u16 *source, u32 count, u32 roll_param_a, u32 roll_param_b, u32 roll_param_c,
                                       u32 roll_param_d, bool carry, bool overflow) {
    RewardRollResult result = {0, 0, carry, overflow};

    if (count != 0) {
        ChipAttrResult pick = pick_chip_attr(source, count, roll_param_a, roll_param_b, roll_param_c, roll_param_d);
        u32 sum = pick.flag_a + pick.flag_b;

        result.chip_attr = pick.value;
        result.bonus = eToolkit.BattleStatePtr->Reward2Bonus;
        /* The flags are those of the addition the roll ends with. */
        result.carry = sum < pick.flag_a;
        result.overflow = ((~(pick.flag_a ^ pick.flag_b) & (pick.flag_a ^ sum)) >> 31) != 0;
    }

    return result;
}

/* battle_rollRewardAndBonus_80AA8E0(r0..r5, r10) -> r0 = chip attribute, r1 = bonus, C/V */
Next battle_rollRewardAndBonus_80AA8E0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    RewardRollResult result = roll_reward_and_bonus(G(u16, R0), R1, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.chip_attr;
    R1 = result.bonus;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickChipAttr_80AA910 ── */
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
u32 pick_random_reward(u16 *list, s32 count, u32 filtered);
u16 *get_reward_table_row(u32 row_index);
TaggedPick pick_tagged_table_entry(u16 *table, s32 level, u32 threshold_source);
u32 damage_jitter(u32 param1, s32 bonus, u32 raw_mag, u32 mode);
PositiveRngResult step_positive_rng(void);

enum {
    NAVI_STATS_REWARD_FLAGS = 0x26, /* NaviStats byte that restricts the reward */
    REWARD_FLAG_ZENNY_ONLY = 1,
    REWARD_FLAG_CHIPS_ONLY = 2,
    JITTER_MODE_CHIPS_ONLY = 2,
    SECOND_HALF_OFFSET = 0x14, /* byte offset of the reward row's second half */
    LAST_ENTRY_OFFSET = 0x12,  /* byte offset of the last entry in a half */
    PAIR_SIZE = 2,             /* entries looked at in one scan step */
    PAIR_STRIDE = 4            /* bytes between scan steps */
};

/* Look at the reward entry and the one before it. Entries with tag bits 15:14
 * equal to zero are collected into pool[]. Returns how many were found. */
static u32 scan_reward_pair(const u16 *entry, u16 pool[PAIR_SIZE]) {
    u32 count = 0;
    for (u32 i = 0; i < PAIR_SIZE; i++) {
        u16 reward = *entry;
        if ((reward >> 14) == 0) {
            pool[count++] = reward;
        }
        entry--;
    }
    return count;
}

/*
 * Pick the battle reward from a random enemy's reward row, as restricted by the
 * Navi's reward flags:
 * - zenny only: pick among the tagged zenny entries;
 * - unrestricted: read the entry at the rolled offset;
 * - chips only: search around the rolled offset for untagged entries and pick
 *   one of them at random (-1 if there is none).
 */
ChipAttrResult pick_chip_attr(u16 *enemy_list, u32 enemy_count, u32 offset_row, u32 bonus, u32 magnitude,
                              u32 alliance) {
    ChipAttrResult res;
    res.flag_a = 0;
    res.flag_b = 0;

    u32 reward_flags = read_navi_stats_byte(alliance, NAVI_STATS_REWARD_FLAGS).value;

    if (reward_flags & REWARD_FLAG_ZENNY_ONLY) {
        u32 enemy = pick_random_reward(enemy_list, enemy_count, 0);
        u16 *row = get_reward_table_row(enemy);
        res.value = pick_tagged_table_entry(row, bonus, magnitude).value;
        return res;
    }

    if (!(reward_flags & REWARD_FLAG_CHIPS_ONLY)) {
        u32 enemy = pick_random_reward(enemy_list, enemy_count, 0);
        u16 *row = get_reward_table_row(enemy);
        u32 offset = damage_jitter(offset_row, bonus, magnitude, 0);
        res.value = row[offset >> 1];
        return res;
    }

    u32 enemy = pick_random_reward(enemy_list, enemy_count, 1);
    if (enemy == 0) {
        res.value = -1;
        return res;
    }

    u16 *row = get_reward_table_row(enemy);
    s32 offset = damage_jitter(offset_row, bonus, magnitude, JITTER_MODE_CHIPS_ONLY);

    /* work within the half of the row that the offset falls in */
    if (offset >= SECOND_HALF_OFFSET) {
        row += SECOND_HALF_OFFSET >> 1;
        offset -= SECOND_HALF_OFFSET;
    }

    u16 pool[PAIR_SIZE];
    u32 found_count = 0;

    /* search backward from the rolled offset */
    for (s32 col = offset; col >= 0; col -= PAIR_STRIDE) {
        found_count = scan_reward_pair(row + (col >> 1), pool);
        if (found_count != 0) {
            break;
        }
    }

    if (found_count == 0) {
        if (offset >= LAST_ENTRY_OFFSET) {
            res.value = -1;
            return res;
        }

        /* then forward, to the end of the half */
        for (s32 col = offset; col < SECOND_HALF_OFFSET; col += PAIR_STRIDE) {
            found_count = scan_reward_pair(row + (col >> 1), pool);
            if (found_count != 0) {
                break;
            }
        }

        if (found_count == 0) {
            res.value = -1;
            return res;
        }
    }

    u32 roll = step_positive_rng().value;
    u32 choice = bios_divide(roll, found_count).remainder;

    res.value = pool[choice];
    res.flag_a = choice;
    res.flag_b = choice;
    return res;
}

/* battle_pickChipAttr_80AA910(r0=enemy list, r1=enemy count, r2=offset row, r3=bonus, r4=magnitude,
 * r5=alliance) -> r0; outputs c,v; clobbers nz,r1-r3,lr */
Next battle_pickChipAttr_80AA910(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    ChipAttrResult cr = pick_chip_attr(G(u16, R0), R1, R2, R3, R4, R5);
    R0 = cr.value;
    SET_FLAGS_ADD(cr.flag_a, cr.flag_b);
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7; /* callees may leave these changed */
    RETURN_TO_CALLER();
}

/* ── battle_collectRewardRarityMask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 *get_reward_table_row(u32 row_index);
/* generated wrapper: battle_getRewardTableRow_80AAE98 calls its typed function get_reward_table_row directly (C values, no guest registers) */
static inline u16 *call_battle_getRewardTableRow_80AAE98(u32 row_index) {
    return get_reward_table_row(row_index);
}

enum {
    REWARD_ROW_ENTRIES = 0x14,
    REWARD_RARITY_SHIFT = 14 /* top two bits of a reward entry */
};

/* Returns a mask with bit N set if any entry of the selected reward table row
 * has rarity N (0-3). */
u32 collect_reward_rarity_mask(u32 rowSelector) {
    /* the row lookup returns the address of the row's halfword entries as a number */
    const u16 *entries = call_battle_getRewardTableRow_80AAE98(rowSelector);
    u32 mask = 0;

    for (s32 i = 0; i < REWARD_ROW_ENTRIES; i++) {
        u32 rarity = entries[i] >> REWARD_RARITY_SHIFT;
        mask |= 1u << rarity;
    }
    return mask;
}

/* battle_collectRewardRarityMask(r0 = row selector) -> r0 = rarity mask */
Next battle_collectRewardRarityMask(void) {
    R0 = collect_reward_rarity_mask(R0);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRewardId_80AAA3C ── */
PositiveRngResult step_positive_rng(void);
u32 collect_reward_rarity_mask(u32 rowSelector);

enum { REWARD_RARITY_WANTED = 1 << 0 };

static u32 random_below(u32 count) {
    return bios_divide(step_positive_rng().value, count).remainder;
}

static bool is_wanted(u32 reward) {
    return (collect_reward_rarity_mask(reward) & REWARD_RARITY_WANTED) != 0;
}

/* Pick a random reward of the list. With `filtered` only the rewards of the wanted rarity
 * count, and the result is 0 if there is none. The original gathers those in a list of four
 * halfwords that its own variables overlap, docs/ORIGINAL_BUGS.md. */
u32 pick_random_reward(u16 *list, s32 count, u32 filtered) {
    if (!filtered) {
        return list[random_below(count)];
    }

    u32 wanted = 0;
    for (s32 i = 0; i < count; i++) {
        wanted += is_wanted(list[i]);
    }
    if (wanted == 0) {
        return 0;
    }

    u32 skip = random_below(wanted);
    for (s32 i = 0; i < count; i++) {
        if (is_wanted(list[i]) && skip-- == 0) {
            return list[i];
        }
    }
    return 0; /* not reached: skip is below the number of wanted rewards */
}

/* battle_pickRandomRewardId_80AAA3C(r0 = reward list, r1 = entry count, r2 = filter by rarity) -> r0 = reward */
Next battle_pickRandomRewardId_80AAA3C(void) {
    R0 = pick_random_reward(G(u16, R0), R1, R2);
    RETURN_TO_CALLER();
}

/* ── damage_jitter_80AAA98 ── */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_get_positive_signed_rng(void) {
    return step_positive_rng().value;
}

/* Tuning constants for the damage jitter. */
enum {
    JITTER_CAP = 0x14,         /* jitter cap when the bonus does not exceed the threshold */
    BONUS_THRESHOLD_SCALE = 3, /* threshold = (raw_mag >> 3) * 3 */
    RNG_STEP_UNIT = 2,         /* the RNG bit adds 0 or 2 */
    FORCED_JITTER_STEP = 2,    /* forced-jitter mode uses a fixed step of 2 */
    RNG_LOOKUP_MASK = 0xF,     /* lookup nibble taken from the RNG */
    DAMAGE_MODE_LOOKUP = 0,    /* table lookup + jitter + bonus */
    DAMAGE_MODE_JITTER = 1,    /* jitter + cap only */
    DAMAGE_MODE_FORCED = 2,    /* forced jitter, then table lookup */
};

/* Damage jitter for one hit.
 *   param1   base index of the lookup table row
 *   bonus    signed value compared against the threshold
 *   raw_mag  drives the threshold cap
 *   mode     DAMAGE_MODE_* selector
 * Returns the jittered damage value. */
u32 damage_jitter(u32 param1, s32 bonus, u32 raw_mag, u32 mode) {
    u32 cap = JITTER_CAP;
    u32 mag_units = raw_mag >> 3;
    u32 threshold = mag_units * BONUS_THRESHOLD_SCALE;

    if (bonus > (s32)threshold) {
        cap = 0;
    }

    u32 rng = call_get_positive_signed_rng();
    u32 step = ((rng >> 8) & 1u) * RNG_STEP_UNIT;
    u32 lookup = (rng >> 16) & RNG_LOOKUP_MASK;

    for (;;) {
        switch (mode) {
        case DAMAGE_MODE_LOOKUP:
            return byte_8020B9C[(param1 << 4) + lookup] + step + cap;
        case DAMAGE_MODE_JITTER:
            return step + cap;
        case DAMAGE_MODE_FORCED:
            step = FORCED_JITTER_STEP;
            mode = DAMAGE_MODE_LOOKUP;
            continue;
        default:
            /* unknown mode: the original loops forever here */
            continue;
        }
    }
}

/* Adapter: reads the arguments, calls the typed function, writes the result back. */
Next damage_jitter_80AAA98(void) {
    R0 = damage_jitter(R0, (s32)R1, R2, R3);
    /* Flags follow ADD r0, #0 as in the original's last flag-setting instruction. */
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomTaggedTableEntry_80AAB04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_sub_80AAB04(void) {
    return step_positive_rng().value;
}

/* Entry-scan constants for battle_pickRandomTaggedTableEntry_80AAB04. */
enum {
    TAGGED_SCAN_SLOTS = 10, /* entries per table; the second table follows the first */
    TAGGED_KIND_SHIFT = 14, /* top two bits of an entry hold its kind */
    TAGGED_KIND_WANTED = 1,
    TAGGED_THRESHOLD_SCALE = 3 /* threshold is this many times an eighth of the source */
};

/* Scans the 10-entry table (or the second table when `level` is at or below the
 * threshold derived from `threshold_source`) and picks one RNG-chosen entry.
 * Entries with kind TAGGED_KIND_WANTED are collected; if there are none, one of the
 * table's first two entries is returned. The RNG value is non-negative. */
TaggedPick pick_tagged_table_entry(u16 *table, s32 level, u32 threshold_source) {
    s32 threshold = (threshold_source >> 3) * TAGGED_THRESHOLD_SCALE;
    if (level <= threshold) {
        table += TAGGED_SCAN_SLOTS;
    }

    u16 tagged[TAGGED_SCAN_SLOTS];
    u32 tagged_count = 0;
    for (u32 i = 0; i < TAGGED_SCAN_SLOTS; i++) {
        u16 entry = table[i];
        if ((entry >> TAGGED_KIND_SHIFT) == TAGGED_KIND_WANTED) {
            tagged[tagged_count++] = entry;
        }
    }

    u32 rng = call_GetPositiveSignedRNG_sub_80AAB04();
    TaggedPick pick;
    if (tagged_count == 0) {
        /* Nothing tagged: take one of the first two table entries. */
        pick.add_operand = rng & 1;
        pick.value = table[pick.add_operand];
    } else {
        /* Same as the BIOS Div remainder (rng % count) for non-negative rng. */
        pick.add_operand = rng % tagged_count;
        pick.value = tagged[pick.add_operand];
    }
    return pick;
}

Next battle_pickRandomTaggedTableEntry_80AAB04(void) {
    TaggedPick pick = pick_tagged_table_entry(G(u16, R0), (s32)R1, R2);
    R0 = pick.value;
    RETURN_TO_CALLER();
}

/* ── rand_pickTable2bit ── */
/* Column mask: each table row holds 16 entries. */
enum { TABLE_COLUMN_MASK = 0xF };

RngStep advance_rng_GetRNG(void);

/* Pick a 2-bit value from a 16-entry row of the table at byte_8020B9C.
 * The row is selected by table_row; the column by the low nibble of a random number.
 * Returns the stored byte shifted down to 2 bits. */
TablePick pick_table_2bit(u32 table_row) {
    RngStep rng = advance_rng_GetRNG();
    u32 column = rng.result & TABLE_COLUMN_MASK;
    u32 entry = byte_8020B9C[(table_row << 4) + column];
    return (TablePick){entry >> 2, rng.signBit};
}

/* rand_pickTable2bit(r0 = row) -> r0, r3 */
Next rand_pickTable2bit(void) {
    TablePick pick = pick_table_2bit(R0);
    R0 = pick.value;
    R3 = pick.rng_sign_bit;
    RETURN_TO_CALLER();
}

/* ── util_nandByteArray40_80AAB88 ── */
/* Bitwise NAND of two 40-byte arrays: dst[i] = ~(a[i] | b[i]) for i in [0, 40).
 * The original's push/pop restores r5-r7, so r6/r7 keep their entry values. */
#define NAND_ARRAY_LEN 0x28

void nand_byte_array40(u8 *src_a, u8 *src_b, u8 *dst) {
    for (u32 i = 0; i < NAND_ARRAY_LEN; i++) {
        u8 a = src_a[i];
        u8 b = src_b[i];
        dst[i] = ~(a | b);
    }
}

/* util_nandByteArray40_80AAB88(r0 = src_a, r1 = src_b, r2 = dst) */
Next util_nandByteArray40_80AAB88(void) {
    nand_byte_array40(G(u8, R0), G(u8, R1), G(u8, R2)); /* r6/r7 are left as the caller set them */
    RETURN_TO_CALLER();
}

/* ── chip_rollMarkedChipWithCode_80AABA4 ── */
TablePick pick_table_2bit(u32 table_row);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
PositiveRngResult step_positive_rng(void);

enum {
    MARKED_CHIPS = 320, /* the chips that can be marked */
    CHIPS_PER_MARK_BYTE = 8,
    FIRST_MARK_BIT = 0x80,
    CHIP_RARITIES = 5,
    CHIPS_OF_A_RARITY = 0x80,
    CHIP_FLAG_TRADABLE = 8,
    CHIP_CODE_COUNT = 4,
    CHIP_CODE_ASTERISK = 0x1A,
    CHIP_CODE_NONE = 0xFF,
    CHIP_CODE_BITS_SHIFT = 9,
    NO_MARKED_CHIP = 0x201
};

/* A chip's record; layout as this function uses it. */
typedef struct {
    u8 Codes[CHIP_CODE_COUNT];
    u8 pad_04;
    u8 Rarity;
    u8 pad_06[3];
    u8 Flags;
} ChipCodesRecord;

static const ChipCodesRecord *chip_codes_record(u32 chip) {
    return (const ChipCodesRecord *)(uintptr_t)chip_data_ptr_getChip8021DA8(chip).addr;
}

/* One of the chip's lettered codes, or the asterisk if it has none. */
static u32 pick_chip_code(u32 chip) {
    const ChipCodesRecord *record = chip_codes_record(chip);
    u32 codes = 0;

    while (codes < CHIP_CODE_COUNT && record->Codes[codes] != CHIP_CODE_ASTERISK &&
           record->Codes[codes] != CHIP_CODE_NONE) {
        codes++;
    }
    return codes == 0 ? CHIP_CODE_ASTERISK : record->Codes[step_positive_rng().value % codes];
}

/* Pick one of the chips that are marked in the bits at 0x2036750, with a code. The table row sets the chances of the
 * rarities; if there is no chip of the one that was drawn, the next lower one counts, and below all of them the next higher
 * one (ORIGINAL_BUGS 91). Returns the chip and its code, or NO_MARKED_CHIP. */
u32 pick_random_chip(u32 table_row) {
    const u8 *marks = (const u8 *)(uintptr_t)A_unk_2036750;
    u16(*chips)[CHIPS_OF_A_RARITY] = (u16(*)[CHIPS_OF_A_RARITY])(uintptr_t)A_dword_2033000;
    u8 counts[CHIP_RARITIES] = {0};
    u32 found = 0;
    u32 drawn = pick_table_2bit(table_row).value;

    for (u32 chip = 0; chip < MARKED_CHIPS; chip++) {
        if (!(marks[chip / CHIPS_PER_MARK_BYTE] & FIRST_MARK_BIT >> chip % CHIPS_PER_MARK_BYTE)) {
            continue;
        }
        const ChipCodesRecord *record = chip_codes_record(chip);
        if (record->Flags & CHIP_FLAG_TRADABLE) {
            chips[record->Rarity][counts[record->Rarity]++] = chip;
            found++;
        }
    }
    if (found == 0) {
        return NO_MARKED_CHIP;
    }

    u32 rarity = drawn;
    while (rarity != 0 && counts[rarity] == 0) {
        rarity--;
    }
    while (counts[rarity] == 0) {
        rarity++;
    }

    u32 chip = chips[rarity][step_positive_rng().value % counts[rarity]];
    return pick_chip_code(chip) << CHIP_CODE_BITS_SHIFT | chip;
}

/* chip_rollMarkedChipWithCode_80AABA4(r0 = table row) -> r0 = chip and code */
Next chip_rollMarkedChipWithCode_80AABA4(void) {
    R0 = pick_random_chip(R0);
    RETURN_TO_CALLER();
}

/* ── battle_rollRandomChipDrop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_rollRandomChipDrop(void) {
    return step_positive_rng().value;
}

u32 scan_marked_chips(void);
typedef struct {
    u32 result;
    bool c;
    bool v;
} call_sub_80AAE36_result;
/* generated wrapper: chip_hasNoMarkedFlag8Chip_80AAE36 calls its typed function scan_marked_chips directly (C values, no guest registers) */
static inline call_sub_80AAE36_result call_sub_80AAE36(void) {
    u32 result = scan_marked_chips();
    return (call_sub_80AAE36_result){result, (u32)result >= (u32)1,
                                     ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0};
}

void pack_sort_and_reinit_chip_aux_data(void);
/* generated wrapper: pack_sortAndReinitChipAuxData calls its typed function pack_sort_and_reinit_chip_aux_data directly (C values, no guest registers) */
static inline void call_pack_sortAndReinitChipAuxData(void) {
    pack_sort_and_reinit_chip_aux_data();
}

void tally_owned_chips_by_attr(OwnedChipAttrTally *tally);
/* generated wrapper: get_tallyOwnedChipsByAttr calls its typed function tally_owned_chips_by_attr directly (C values, no guest registers) */
static inline void call_get_tallyOwnedChipsByAttr(u32 tally) {
    tally_owned_chips_by_attr(G(OwnedChipAttrTally, tally));
}

TablePick pick_table_2bit(u32 table_row);
/* generated wrapper: rand_pickTable2bit calls its typed function pick_table_2bit directly (C values, no guest registers) */
static inline u32 call_rand_pickTable2bit(u32 table_row) {
    return pick_table_2bit(table_row).value;
}

ChipBonus pick_random_chip_bonus(u32 bonusKind, s32 matchesToSkip);
typedef struct {
    u32 chipId;
    u32 bonus;
    bool v;
} call_getRandomChipBonusOfKindFromTable_result;
/* generated wrapper: getRandomChipBonusOfKindFromTable calls its typed function pick_random_chip_bonus directly (C values, no guest registers) */
static inline call_getRandomChipBonusOfKindFromTable_result call_getRandomChipBonusOfKindFromTable(u32 bonusKind,
                                                                                                   u32 r1) {
    ChipBonus result = pick_random_chip_bonus(bonusKind, (s32)r1);
    return (call_getRandomChipBonusOfKindFromTable_result){
        result.chipId, result.bonus,
        ((~((u32)0 ^ (u32)result.slot) & ((u32)0 ^ ((u32)0 + (u32)result.slot))) >> 31) != 0};
}

/* battle_rollRandomChipDrop (bn6f, 080AAC8C-080AAD04)
 * Rolls the chip drop after a battle. Returns 0xFFFF when the roll gives nothing,
 * 0 when no owned chip is in range, otherwise a packed chip-bonus reward.
 * The original's C and V flags depend on the path, so the result also carries
 * CMP operands that leave the same flags. */

#define NO_DROP_VALUE 0xFFFF

/* Operand values used to produce a chosen carry/overflow pair from a compare. */
#define S32_MIN_BITS   0x80000000u
#define S32_MAX_BITS   0x7FFFFFFFu
#define MINUS_ONE_BITS 0xFFFFFFFFu

enum {
    GATED_ROLL_LIMIT = 8, /* rolls below this (out of 256) must also pass the chip gate */
    TALLY_SLOTS = 6       /* entries in the owned-chip tally */
};

/* CMP a, b sets C = (a >= b) unsigned and V = signed overflow of a - b.
 * Pick operands that produce the requested carry and overflow. */
static ChipDropResult chip_drop_result(u32 value, bool carry, bool overflow) {
    ChipDropResult res;
    res.value = value;
    if (carry) {
        res.cmp_lhs = overflow ? S32_MIN_BITS : 1u;
        res.cmp_rhs = overflow ? 1u : 0u;
    } else {
        res.cmp_lhs = overflow ? S32_MAX_BITS : 0u;
        res.cmp_rhs = overflow ? MINUS_ONE_BITS : 1u;
    }
    return res;
}

/* frame: stack scratch area. The first word holds the drop table row, and the
 * owned-chip tally filled by get_tallyOwnedChipsByAttr starts at the second word. */
ChipDropResult roll_chip_drop(u32 table_row, u32 *frame) {
    u16 *tally = (u16 *)&frame[1];
    *frame = table_row;

    /* A low roll must also pass the marked-chip gate. */
    u32 roll = call_GetPositiveSignedRNG_battle_rollRandomChipDrop() & 0xFF;
    if (roll < GATED_ROLL_LIMIT) {
        call_sub_80AAE36_result gate = call_sub_80AAE36();
        if (gate.result == 0) {
            return chip_drop_result(NO_DROP_VALUE, gate.c, gate.v);
        }
    }

    /* Pick a chip category, then find a non-empty tally slot near it. */
    call_pack_sortAndReinitChipAuxData();
    call_get_tallyOwnedChipsByAttr((uintptr_t)tally);
    s32 first_slot = call_rand_pickTable2bit(*frame);

    s32 slot = first_slot;
    bool searching_up = false; /* true once the search has turned around */
    u16 owned_count;
    for (;;) {
        owned_count = tally[slot];
        if (owned_count != 0) {
            break;
        }
        if (!searching_up) {
            /* Walk down toward the start of the tally. */
            if (slot > 0) {
                slot--;
                continue;
            }
            /* Reached the start: walk up from the original slot. */
            searching_up = true;
            slot = first_slot;
            continue;
        }
        if (++slot >= TALLY_SLOTS) {
            return chip_drop_result(0, false, false); /* no owned chip in range */
        }
    }

    /* Choose one of the owned chips in that category at random and fetch its bonus. */
    s32 rng = call_GetPositiveSignedRNG_battle_rollRandomChipDrop();
    /* BIOS Div: the remainder selects the chip. */
    u32 matches_to_skip = rng % owned_count;
    call_getRandomChipBonusOfKindFromTable_result drop = call_getRandomChipBonusOfKindFromTable(slot, matches_to_skip);

    /* The reward packs the bonus above the chip ID; the shift's carry is bit 23 of the bonus. */
    bool carry = ((drop.bonus >> 23) & 1) != 0;
    return chip_drop_result(drop.chipId | (drop.bonus << 9), carry, drop.v);
}

/* The original's push/pop of r4, r6, r7 is not reproduced. Those registers are
 * restored by the original on return, so the adapter leaves them alone. */
Next battle_rollRandomChipDrop(void) {
    /* register form: the 0x20-byte frame is reserved on the guest stack, as in the original,
     * and its address is passed to the typed core, which stores and reads the scratch slots */
    SP -= 0x20;
    ChipDropResult res = roll_chip_drop(R0, G(u32, SP));
    SP += 0x20;
    R0 = res.value;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── getRandomChipBonusOfKindFromTable ── */
/* getRandomChipBonusOfKindFromTable: 080AAD04-080AAD70 THUMB, bn6f asm29.s:12834
 *
 * Finds the (skip+1)-th chip whose kind byte equals bonusKind, then picks at
 * random one of the nonzero bonus slots of that chip's 4-byte row and returns
 * the chip id plus the chip data byte at that slot.
 */

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
PositiveRngResult step_positive_rng(void);

enum {
    CHIP_ID_LIMIT = 0x140, /* chip ids scanned: 1 up to this, exclusive */
    CHIP_ROW_SLOTS = 4     /* bonus slots per chip */
};

/* Start of a chip data entry, layout as this function uses it. */
typedef struct {
    u8 slotBonus[CHIP_ROW_SLOTS]; /* the bonus value belonging to each slot */
    u8 unk_04;
    u8 kind;
} ChipKindRecord;

/* One chip's row of the table at dword_2033000, layout as this function uses it. */
typedef struct {
    u8 slot[CHIP_ROW_SLOTS]; /* nonzero: the slot can be picked */
    u8 pad_04[8];
} ChipSlotRow;

ChipBonus pick_random_chip_bonus(u32 bonusKind, s32 matchesToSkip) {
    u32 chipId = 1;
    Rec_dword_203300C *record = dword_203300C; /* row of chipId */
    const ChipKindRecord *chip = NULL;         /* data of the last chip looked at */

    /* Scan for the (matchesToSkip+1)-th chip of the requested kind. */
    for (; chipId < CHIP_ID_LIMIT; chipId++, record++) {
        chip = NULL;
        if (record->unk_00 == 0) {
            continue;
        }
        chip = (const ChipKindRecord *)chip_data_ptr_getChip8021DA8(chipId).addr;
        if (chip->kind != bonusKind) {
            continue;
        }
        if (matchesToSkip < 1) {
            break;
        }
        matchesToSkip--;
    }

    /* Collect the indices of the nonzero bonus slots in this chip's row. */
    const ChipSlotRow *row = &((const ChipSlotRow *)dword_2033000)[chipId];
    u32 slots[CHIP_ROW_SLOTS];
    u32 slotCount = 0;
    for (u32 i = 0; i < CHIP_ROW_SLOTS; i++) {
        if (row->slot[i] != 0) {
            slots[slotCount] = i;
            slotCount++;
        }
    }

    /* Random pick among the nonzero slots. */
    u32 roll = step_positive_rng().value;
    u32 slot = slots[bios_divide(roll, slotCount).remainder];
    u32 bonus = chip->slotBonus[slot];

    ChipBonus result;
    result.chipId = chipId;
    result.bonus = bonus;
    result.slot = slot;
    return result;
}

/* Thin adapter: r0 = bonus kind, r1 = matches to skip -> r0 = chip id, r1 = bonus.
 * The original's last flag-setting op is ADDS 0 + slot, so V is set from that. */
Next getRandomChipBonusOfKindFromTable(void) {
    ChipBonus picked = pick_random_chip_bonus(R0, (s32)R1);
    R0 = picked.chipId;
    R1 = picked.bonus;
    SET_FLAGS_ADD(0, picked.slot);
    RETURN_TO_CALLER();
}

/* ── get_tallyOwnedChipsByAttr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_tally_owned_chips_by_attr_chip_data *call_getChip8021DA8_get_tallyOwnedChipsByAttr(u32 which_chip) {
    return G(Rec_tally_owned_chips_by_attr_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* get_tallyOwnedChipsByAttr: 080AAD70-080AADA6 THUMB, bn6f asm29.s:12900
 * Zeroes the attribute counters at the output pointer, then for each owned
 * chip slot (1..0x13F) adds 1 to the u16 counter for that chip's attribute.
 * Slots with a zero flag word or an attribute of 0xFF are skipped. */

enum {
    OWNED_CHIP_SLOT_FIRST = 1,
    OWNED_CHIP_SLOT_END = 0x140, /* exclusive upper bound on chip index */
    CHIP_ATTR_NONE = 0xFF
};

/* layout as this function uses it: cleared as three words, counted as one halfword per attribute */
typedef union {
    struct {
        u32 unk_00;
        u32 unk_04;
        u32 unk_08;
    } words;
    u16 by_attr[CHIP_ATTR_NONE];
} OwnedChipAttrCounts;

void tally_owned_chips_by_attr(OwnedChipAttrTally *tally) {
    OwnedChipAttrCounts *counts = (OwnedChipAttrCounts *)tally;

    counts->words.unk_00 = 0;
    counts->words.unk_04 = 0;
    counts->words.unk_08 = 0;

    Rec_dword_203300C *slot = dword_203300C;
    for (u32 chip = OWNED_CHIP_SLOT_FIRST; chip < OWNED_CHIP_SLOT_END; chip++, slot++) {
        /* Skip slots that are not owned. */
        if (slot->unk_00 == 0) {
            continue;
        }

        Rec_tally_owned_chips_by_attr_chip_data *chip_data = call_getChip8021DA8_get_tallyOwnedChipsByAttr(chip);
        u8 attr = chip_data->unk_05;
        if (attr == CHIP_ATTR_NONE) {
            continue;
        }

        counts->by_attr[attr]++;
    }
}

/* get_tallyOwnedChipsByAttr(r0 = tally pointer) */
Next get_tallyOwnedChipsByAttr(void) {
    tally_owned_chips_by_attr(G(OwnedChipAttrTally, R0));
    RETURN_TO_CALLER();
}

/* ── pack_sortAndReinitChipAuxData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords_pack_sortAndReinitChipAuxData(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline void call_pack_addChipByIdSetLibraryFlag_8021B2A(u32 chip_idx, u32 search_item, u32 count) {
    pack_add_chip_set_library_flag(chip_idx, search_item, count);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_reinit_chip_aux_data_chip *call_getChip8021DA8_pack_sortAndReinitChipAuxData(u32 which_chip) {
    return G(Rec_reinit_chip_aux_data_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    CHIP_LIST_ENTRIES_PER_SLOT = 0x1E, /* list entries held by one slot */
    CHIP_ENTRY_ID_MASK = 0x1FF,        /* list entry: low bits are the chip id */
    CHIP_ENTRY_CODE_SHIFT = 9,         /* list entry: high bits are the chip code */
    CHIP_AUX_BUFFER_SIZE = 0xF00,      /* bytes copied into the aux records */
    CHIP_AUX_RECORD_COUNT = 0x140,     /* one aux record per chip id */
    CLEARED_CHIP_CLASS = 2,            /* chips of this class lose their aux record */
    CLEARED_CHIP_FLAG = 0x20,          /* so do chips with this data flag */
    FIRST_CLEARED_CHIP_ID = 0x137,     /* and these three chips */
    MIDDLE_CLEARED_CHIP_ID = 0x138,
    LAST_CLEARED_CHIP_ID = 0x139
};

/* layout as this function uses it: the slot count of the chip list */
typedef struct {
    u8 pad_00[5];
    u8 SlotCount;
} ChipSlotInfo;

/* layout as this function uses it: one per-chip aux record, first word cleared */
typedef struct {
    u32 unk_00;
    u8 pad_04[8];
} ChipAuxRecord;

/* Number of list entries: a fixed number per slot, times the slot count. */
static u32 chip_list_entry_count(void) {
    const ChipSlotInfo *slot_info = (const ChipSlotInfo *)eToolkit.S2001c04_Ptr;
    return CHIP_LIST_ENTRIES_PER_SLOT * slot_info->SlotCount;
}

static const u16 *chip_list_cursor(void) {
    return (const u16 *)eToolkit.S_Chip_2002178_Ptr;
}

/* Take every chip in the list from the pool. The entry count is never zero in practice;
 * the do-while matches the original's first-iteration-always behavior exactly. */
static void take_chips_from_list(void) {
    const u16 *cursor = chip_list_cursor();
    u32 remaining = chip_list_entry_count();
    do {
        u32 entry = *cursor;
        call_TakeChips(entry & CHIP_ENTRY_ID_MASK, entry >> CHIP_ENTRY_CODE_SHIFT, 1);
        cursor++;
    } while (--remaining != 0);
}

/* Re-add every chip in the list to the pool, setting its library flag. */
static void add_chips_from_list(void) {
    const u16 *cursor = chip_list_cursor();
    u32 remaining = chip_list_entry_count();
    do {
        u32 entry = *cursor;
        call_pack_addChipByIdSetLibraryFlag_8021B2A(entry & CHIP_ENTRY_ID_MASK, entry >> CHIP_ENTRY_CODE_SHIFT, 1);
        cursor++;
    } while (--remaining != 0);
}

/* Clear the aux record of every chip that is not kept: chips of the cleared class,
 * chips with the cleared flag set, and three specific chips. */
static void reinit_chip_aux_data(void) {
    ChipAuxRecord *record = (ChipAuxRecord *)dword_2033000;
    for (s32 chip_index = 0; chip_index < CHIP_AUX_RECORD_COUNT; chip_index++) {
        Rec_reinit_chip_aux_data_chip *chip = call_getChip8021DA8_pack_sortAndReinitChipAuxData(chip_index);
        bool keep = true;

        if (chip->unk_07 == CLEARED_CHIP_CLASS) {
            keep = false;
        } else if (chip->unk_09 & CLEARED_CHIP_FLAG) {
            keep = false;
        } else if (chip_index == FIRST_CLEARED_CHIP_ID || chip_index == MIDDLE_CLEARED_CHIP_ID ||
                   chip_index == LAST_CLEARED_CHIP_ID) {
            keep = false;
        }

        if (!keep) {
            record->unk_00 = 0;
        }
        record++;
    }
}

/* Rebuild the chip pool packing and reset the chip aux data. */
void pack_sort_and_reinit_chip_aux_data(void) {
    take_chips_from_list();

    /* Copy the toolkit's buffer into the aux records. */
    call_CopyWords_pack_sortAndReinitChipAuxData((uintptr_t)eToolkit.Unk2002230_Ptr, A_dword_2033000,
                                                 CHIP_AUX_BUFFER_SIZE);

    add_chips_from_list();
    reinit_chip_aux_data();
}

Next pack_sortAndReinitChipAuxData(void) {
    pack_sort_and_reinit_chip_aux_data();
    RETURN_TO_CALLER();
}

/* ── chip_hasNoMarkedFlag8Chip_80AAE36 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_scan_marked_chips_chip *call_getChip8021DA8_sub_80AAE36(u32 which_chip) {
    return G(Rec_scan_marked_chips_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Chip flag byte (ChipData +9): bit 3 marks a chip. Its bit in the table at
 * unk_2036750 (one bit per chip index, MSB first within each byte) is checked. */
#define CHIP_MARKED_BIT       0x8u
#define CHIP_INDEX_END        0x140u
#define CHIP_BITMAP_FIRST_BIT 0x80u /* bitmap mask of the first chip in a byte */
#define CHIP_BITMAP_BIT_MASK  0x7u  /* chip index -> position within its bitmap byte */

/* Scan chip indices 1..0x13F. A marked chip whose table bit is set ends the scan.
 * Returns 0 if such a chip was found, else 1. */
u32 scan_marked_chips(void) {
    for (u32 idx = 1; idx < CHIP_INDEX_END; idx++) {
        Rec_scan_marked_chips_chip *chip = call_getChip8021DA8_sub_80AAE36(idx);
        u32 flags = chip->unk_09;
        if ((flags & CHIP_MARKED_BIT) == 0) {
            continue;
        }

        u32 table_byte = unk_2036750[(idx >> 3)];
        u32 table_bit = CHIP_BITMAP_FIRST_BIT >> (idx & CHIP_BITMAP_BIT_MASK);
        if (table_byte & table_bit) {
            return 0;
        }
    }
    return 1;
}

/* chip_hasNoMarkedFlag8Chip_80AAE36(lr) -> r0, r0 = 0 or 1 as above. */
Next chip_hasNoMarkedFlag8Chip_80AAE36(void) {
    u32 result = scan_marked_chips();
    R0 = result;
    RETURN_TO_CALLER();
}

/* ── battle_getRewardTableRow_80AAE98 ── */
/* Each battle reward table row occupies 0x28 bytes. */
enum { REWARD_TABLE_ROW_BYTES = 0x28 };

/* Address of the reward table row for the given enemy index. */
u16 *get_reward_table_row(u32 row_index) {
    return (u16 *)(byte_80AAEA8 + row_index * REWARD_TABLE_ROW_BYTES);
}

Next battle_getRewardTableRow_80AAE98(void) {
    R0 = (u32)(uintptr_t)get_reward_table_row(R0);
    RETURN_TO_CALLER();
}
