/*
 * minigames/crow_lesson.c
 * The lesson minigame with the crows.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ow_crowLessonSpawnObjects_8142ECC ── */
u32 crow_lesson_text_id(void);
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void clear_cybercrow_lesson_flags(void);
u32 crow_lesson_area_index(void);
event_flag_ids_result event_flag_ids_for_area(u32 base);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
void store_struct2001010_byte(u8 value);
u32 process_completed_rewards(u32 unchanged_value);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    CROW_RESET_EVENT_HIGH = 0x09, /* the event flag that requests a lesson reset, as two bytes */
    CROW_RESET_EVENT_LOW = 0x60,
    CROW_SPOT_MAP_OBJECT = 0x16,   /* overworld map object: entry of a lesson list */
    CROW_RECORD_MAP_OBJECT = 0x18, /* overworld map object: used lesson record */
    CROW_LIST_END = 0xFF,
    CROW_SECOND_LIST_OBJECT_ID = 0x100, /* marks object IDs that come from the second list */
    CROW_RECORD_COUNT_ow_crowLessonSpawnObjects_8142ECC = 8,
    CROW_RECORD_SIZE = 0x14
};

/* One entry of a Cybercrow spawn list; layout as this function uses it. */
typedef struct {
    u8 marker; /* CROW_LIST_END ends the list */
    u8 unk_01; /* read from the end entry of the first list */
    u16 x;
    u16 y;
    u16 z;
} CrowSpawnEntry;

/* Values the lesson setup leaves for its caller. */
typedef struct {
    u32 flagMask;
    u32 passedValue;
    u32 flagAddress;
} CrowLessonLeftovers_ow_crowLessonSpawnObjects_8142ECC;

/* Spawn the objects of one list whose event flag is clear and return the list's end entry.
 * The area table holds one list per crow-lesson area.
 * lastValue receives the Y position of the last object spawned. */
static CrowSpawnEntry *spawn_cybercrow_objects(CrowSpawnEntry **areaTable, bool secondList, u32 *lastValue) {
    u32 area = crow_lesson_area_index();
    CrowSpawnEntry *entry = areaTable[area];

    for (u32 index = 0; entry->marker != CROW_LIST_END; ++index, ++entry) {
        event_flag_ids_result flags = event_flag_ids_for_area(index);
        u32 flag = secondList ? flags.second_flag_id : flags.first_flag_id;
        EventFlagByte done = story_flag_test(flag);

        if ((done.value & done.mask) != 0) {
            continue;
        }

        /* Map coordinates are stored as integers and spawned in 16.16 format. */
        u32 x = entry->x << 16;
        u32 y = entry->y << 16;
        u32 z = entry->z << 16;
        u32 objectId = secondList ? (index | CROW_SECOND_LIST_OBJECT_ID) : index;

        /* the incoming overflow only affects flags that nobody reads here */
        spawn_overworld_map_object(CROW_SPOT_MAP_OBJECT, x, y, z, objectId, 0);
        *lastValue = y;
    }

    return entry;
}

static CrowLessonLeftovers_ow_crowLessonSpawnObjects_8142ECC setup_cybercrow_lesson(u32 passedValue) {
    EventFlagByte lessonDone = story_flag_test(crow_lesson_text_id());
    if ((lessonDone.value & lessonDone.mask) != 0) {
        return (CrowLessonLeftovers_ow_crowLessonSpawnObjects_8142ECC){lessonDone.mask, passedValue,
                                                                       lessonDone.address};
    }

    GameState *gameState = eToolkit.GameStatePtr;
    u8 group = gameState->MapGroup;
    u8 lastGroup = gameState->LastMapGroup;
    u8 map = gameState->MapNumber;
    u8 lastMap = gameState->LastMapNumber;

    /* Reset the lesson on a map change or an explicit reset request. */
    EventFlagByte reset = story_flag_test_from_immediate(CROW_RESET_EVENT_HIGH, CROW_RESET_EVENT_LOW);
    if ((reset.value & reset.mask) != 0 || group != lastGroup || map != lastMap) {
        clear_cybercrow_lesson_flags();
    }

    u32 lastValue = group;
    CrowSpawnEntry *end = spawn_cybercrow_objects((CrowSpawnEntry **)off_8142E14, false, &lastValue);
    store_struct2001010_byte(end->unk_01);
    spawn_cybercrow_objects((CrowSpawnEntry **)off_8142E1C, true, &lastValue);

    /* Restore an overworld object for each active lesson slot. */
    for (u32 slot = 0; slot < CROW_RECORD_COUNT_ow_crowLessonSpawnObjects_8142ECC; ++slot) {
        if (byte_2000D20[slot * CROW_RECORD_SIZE] != 0) {
            spawn_overworld_map_object(CROW_RECORD_MAP_OBJECT, 0, 0, 0, slot, 0);
            lastValue = 0;
        }
    }

    u32 rewardsValue = process_completed_rewards(lastValue);
    EventFlagByte cleared = story_flag_clear_from_immediate(CROW_RESET_EVENT_HIGH, CROW_RESET_EVENT_LOW);
    return (CrowLessonLeftovers_ow_crowLessonSpawnObjects_8142ECC){cleared.mask, rewardsValue, cleared.address};
}

Next ow_crowLessonSpawnObjects_8142ECC(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    CrowLessonLeftovers_ow_crowLessonSpawnObjects_8142ECC left = setup_cybercrow_lesson(R2);
    R1 = left.flagMask, R2 = left.passedValue, R3 = left.flagAddress;
    R4 = saved4, R5 = saved5;
    R6 = saved6, R7 = saved7;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonInteraction ── */
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void try_spawn_cybercrow(void);
void crow_lesson_check_crow_collisions_with_hypot_fixed12_value(u32 *hypot_fixed12_value);
CoordInteractionCheck check_coord_interaction(u32 stride);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
FlagCount count_flags_from_first_id(u32 *last_flag_address);

bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36_ow_crowLessonInteraction(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

u32 crow_lesson_text_id(void);
/* generated wrapper: ow_crowLessonGetTextId calls its typed function crow_lesson_text_id directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetTextId(void) {
    return crow_lesson_text_id();
}

u8 crow_lesson_flag(void);
/* generated wrapper: ow_crowLessonFlagCheck calls its typed function crow_lesson_flag directly (C values, no guest registers) */
static inline bool call_ow_crowLessonFlagCheck(void) {
    u32 result = crow_lesson_flag();
    return result == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_ow_crowLessonInteraction(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

void subtract_crow_lesson_counter(u32 amount);
/* generated wrapper: ow_crowLessonSubtractCounter calls its typed function subtract_crow_lesson_counter directly (C values, no guest registers) */
static inline void call_ow_crowLessonSubtractCounter(u32 amount) {
    subtract_crow_lesson_counter(amount);
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonInteraction(void) {
    return crow_lesson_area_index();
}

/* ow_crowLessonInteraction: 08142FC8. The crow lesson checks the player's
 * interaction each frame and stages its cutscene with two event flags. */

enum {
    EVENT_FLAG_GROUP = 9, /* movflag EVENT_9xx: flag group = 9 */
    EVENT_962_ID = 0x62,  /* movflag EVENT_962: flag id = 0x62 */
    EVENT_963_ID = 0x63,  /* movflag EVENT_963: flag id = 0x63 */
    /* The "can't jack in" sound takes its parameter from what the crow
     * collision check leaves behind, taken here to be zero. */
    SOUND_PARAM_AFTER_CROW_CHECK = 0
};

/* Values the handler leaves behind from its last event flag operation or count. */
typedef struct {
    u32 flag_mask_or_total; /* bit mask of the last cleared flag, or size of the counted flag group */
    u32 flag_address;       /* address of the last flag byte touched */
} CrowLessonLeftovers;

/* Clear both lesson flags. */
static CrowLessonLeftovers crow_lesson_clear_flags(void) {
    story_flag_clear_from_immediate(EVENT_FLAG_GROUP, EVENT_962_ID);
    EventFlagByte flag = story_flag_clear_from_immediate(EVENT_FLAG_GROUP, EVENT_963_ID);
    return (CrowLessonLeftovers){flag.mask, flag.address};
}

/* EVENT_962 is not set yet. If a coordinate interaction was triggered, either
 * play the "can't jack in" sound or set EVENT_962. */
static void crow_lesson_when_962_clear(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    if (game_state->CoordInteractionTriggered == 0) {
        return;
    }
    if (call_ow_crowLessonFlagCheck()) {
        call_PlaySoundEffect_ow_crowLessonInteraction(SOUND_CANT_JACK_IN, SOUND_PARAM_AFTER_CROW_CHECK);
    } else {
        story_flag_set_from_immediate(EVENT_FLAG_GROUP, EVENT_962_ID);
    }
}

/* EVENT_962 is set. If EVENT_963 is also set, run the crow cutscene when the
 * coordinate interaction check returns zero, then clear the flags. Otherwise set EVENT_963. */
static void crow_lesson_when_962_set(u32 *stride) {
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_FLAG_GROUP, EVENT_963_ID);
    if ((flag.value & flag.mask) == 0) {
        story_flag_set_from_immediate(EVENT_FLAG_GROUP, EVENT_963_ID);
        return;
    }
    CoordInteractionCheck interaction_check = check_coord_interaction(*stride);
    *stride = interaction_check.stride;
    if (interaction_check.allowed == 0) {
        start_cutscene_StartCutscene(A_byte_808C2F0, 0);
        call_ow_crowLessonSubtractCounter(1);
    }
    crow_lesson_clear_flags();
}

/* stride is set by the last of these calls: crow_lesson_check_crow_collisions, coord_interaction_allowed; it stays as it is when there is none. */
static CrowLessonLeftovers crow_lesson_interaction(u32 *stride) {
    /* Stop unless the player may advance and the text flag is still clear. */
    if (call_check_playerCanAdvanceForward_8034C36_ow_crowLessonInteraction()) {
        return crow_lesson_clear_flags();
    }
    u32 text_id = call_ow_crowLessonGetTextId();
    EventFlagByte text_flag = story_flag_test(text_id);
    if ((text_flag.value & text_flag.mask) != 0) { /* flag already set */
        return crow_lesson_clear_flags();
    }

    try_spawn_cybercrow();
    crow_lesson_check_crow_collisions_with_hypot_fixed12_value(stride);

    EventFlagByte stage_flag = story_flag_test_from_immediate(EVENT_FLAG_GROUP, EVENT_962_ID);
    if ((stage_flag.value & stage_flag.mask) != 0) {
        crow_lesson_when_962_set(stride);
    } else {
        crow_lesson_when_962_clear();
    }

    /* Unless every flag of the group is set, skip the area cutscene. */
    u32 last_flag_address;
    bool loaded_event_anims; /* the event animations were loaded in between */
    FlagCount counts = count_flags_from_first_id(&last_flag_address);
    if (counts.set_count != counts.flag_total) {
        return (CrowLessonLeftovers){counts.flag_total, last_flag_address};
    }

    u32 area = call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonInteraction();
    start_cutscene_StartCutscene(off_8143078[area], 0);
    return crow_lesson_clear_flags();
}

Next ow_crowLessonInteraction(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7, returnAddress = LR;
    CrowLessonLeftovers leftovers = crow_lesson_interaction(&R2);
    R1 = leftovers.flag_mask_or_total;
    R3 = leftovers.flag_address;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonGetAreaIndex_8143088 ── */
/* Index of the crow lesson area for the current map group.
 * Walks the zero-terminated u16 table at byte_81430B0 and returns the
 * matching entry's position in halfwords, or CROW_LESSON_AREA_NONE if the map group is not listed. */
enum { CROW_LESSON_AREA_NONE = 0xFF };

u32 crow_lesson_area_index(void) {
    GameState *state = eToolkit.GameStatePtr;
    /* the map group is read as a full halfword (the header's MapGroup member is only u8) */
    u16 mapGroup = *(u16 *)&state->MapGroup;

    for (u32 offset = 0;; offset += sizeof(u16)) {
        /* Table of crow lesson map groups */
        u16 entry = byte_81430B0[offset / sizeof(*byte_81430B0)];
        if (entry == 0) {
            return CROW_LESSON_AREA_NONE;
        }
        if (entry == mapGroup) {
            return offset >> 1;
        }
    }
}

/* ow_crowLessonGetAreaIndex_8143088: no arguments; the area index goes in r0.
 * The original pops r4-r7 back to their entry values, so r4 and r5 are left alone. */
Next ow_crowLessonGetAreaIndex_8143088(void) {
    R0 = crow_lesson_area_index();
    RETURN_TO_CALLER();
}

/* ── ow_getEventFlagIds ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_ow_getEventFlagIds(void) {
    return crow_lesson_area_index();
}

/* Apply the base offset to both event flags for the current crow lesson area. */
event_flag_ids_result event_flag_ids_for_area(u32 base) {
    u32 area = call_ow_crowLessonGetAreaIndex_8143088_ow_getEventFlagIds();
    const Rec_byte_81430D4 *entry = &byte_81430D4[area];

    event_flag_ids_result ids;
    ids.first_flag_id = entry->unk_00 + base;
    ids.second_flag_id = entry->unk_02 + base;
    return ids;
}

/* ow_getEventFlagIds: r0 = base offset -> r0, r1 = the two offset flag IDs */
Next ow_getEventFlagIds(void) {
    event_flag_ids_result ids = event_flag_ids_for_area(R0);
    R0 = ids.first_flag_id;
    R1 = ids.second_flag_id;
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonGetTextId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088(void) {
    return crow_lesson_area_index();
}

/* Text ID for the current crow lesson. The lesson's area index selects a
 * 16-bit entry in the text ID table. */
u32 crow_lesson_text_id(void) {
    u32 area_index = call_ow_crowLessonGetAreaIndex_8143088();
    /* Crow lesson text ID table in ROM (u16 entries) */
    return dword_81430F0[area_index];
}

/* ow_crowLessonGetTextId(void) -> r0 */
Next ow_crowLessonGetTextId(void) {
    R0 = crow_lesson_text_id();
    RETURN_TO_CALLER();
}

/* ── reqBBS_processCompletedRewards ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_reqBBS_processCompletedRewards(void) {
    set_event_flag_e17_b0_f7();
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_reqBBS_processCompletedRewards(void) {
    return crow_lesson_area_index();
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

enum {
    REWARD_FLAG_BASE = 0x16F1,        /* event flag of reward slot 1 */
    REWARD_TABLE_STRIDE = sizeof(u32) /* bytes per slot of the reward table */
};

/* Each area has a list of reward entries, ended by a slot of 0.
 * Every entry stores its value, then sets its slot's event flag.
 * Returns the reward table stride if any entry was processed, else unchanged_value. */
u32 process_completed_rewards(u32 unchanged_value) {
    call_reqBBS_setFlag_e17b0f7_8140A00_reqBBS_processCompletedRewards();
    u32 area = call_ow_crowLessonGetAreaIndex_8143088_reqBBS_processCompletedRewards();

    const RewardEntry *entry = off_8143168[area];
    bool any_processed = false;
    while (entry->slot != 0) {
        unk_2011EA0[entry->slot] = entry->value;
        call_SetEventFlag(REWARD_FLAG_BASE + entry->slot - 1);
        entry++;
        any_processed = true;
    }

    if (any_processed) {
        return REWARD_TABLE_STRIDE;
    }
    return unchanged_value;
}

/* reqBBS_processCompletedRewards (0x081430F4): r2 out, r4-r7 preserved. */
Next reqBBS_processCompletedRewards(void) {
    R2 = process_completed_rewards(R2);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonClearAreaFlags_814312C ── */
u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_sub_814312C(void) {
    return crow_lesson_area_index();
}

BbsClearResult bbs_clear_request_flag(void);
EventFlagByte story_flag_clear(u32 flag);

/* ow_crowLessonClearAreaFlags_814312C: clear the crow-lesson event flags for the current overworld area.
 * The area's record list is a run of 8-byte entries ending with a zero byte. Each entry's
 * first byte is a slot index: its slot in unk_2011EA0 is zeroed and its event flag is cleared. */

enum {
    CROW_FLAG_BASE = 0x16F1, /* event flag of slot 1 */
    CROW_SLOT_BYTES = 4      /* size of one slot in unk_2011EA0 */
};

/* layout as this function uses it: one entry of an area's list */
typedef struct {
    u8 slot; /* 0 ends the list */
    u8 pad_01[7];
} CrowLessonAreaRecord;

static u32 clear_crow_lesson_flags(u32 slot_bytes_before) {
    u32 out;
    const CrowLessonAreaRecord *record;
    u32 area;

    bbs_clear_request_flag();
    out = slot_bytes_before;

    area = call_ow_crowLessonGetAreaIndex_8143088_sub_814312C();

    /* Walk the records of this area until the zero terminator. */
    for (record = (const CrowLessonAreaRecord *)off_8143168[area]; record->slot != 0; record++) {
        unk_2011EA0[record->slot] = 0;
        story_flag_clear(CROW_FLAG_BASE + record->slot - 1);
        out = CROW_SLOT_BYTES;
    }

    return out;
}

Next ow_crowLessonClearAreaFlags_814312C(void) {
    u32 res = clear_crow_lesson_flags(R2);
    R2 = res;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── e_countSetEventFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_flag_total(void);
/* generated wrapper: e_getFlagTotal calls its typed function read_flag_total directly (C values, no guest registers) */
static inline u32 call_e_getFlagTotal(void) {
    return read_flag_total();
}

event_flag_ids_result event_flag_ids_for_area(u32 base);
/* generated wrapper: ow_getEventFlagIds calls its typed function event_flag_ids_for_area directly (C values, no guest registers) */
static inline u32 call_ow_getEventFlagIds(u32 base) {
    return event_flag_ids_for_area(base).first_flag_id;
}

EventFlagByte story_flag_test(u32 flag);

/* Count how many event flags are set, walking the flag list from the first id.
 * Returns the number of set flags and the total number of flags.
 * Also reports the address of the flag byte used by the last test. */
FlagCount count_flags_from_first_id(u32 *last_flag_address) {
    FlagCount result;
    u32 remaining = call_e_getFlagTotal();
    u32 flag_id = call_ow_getEventFlagIds(0);
    u32 set_count = 0;
    s32 remaining_before;

    /* Runs at least once, then continues while the count before this pass was signed > 1. */
    do {
        EventFlagByte flag = story_flag_test(flag_id);
        if ((flag.value & flag.mask) != 0) {
            set_count++;
        }
        *last_flag_address = flag.address;
        flag_id++;
        remaining_before = remaining;
        remaining--;
    } while (remaining_before > 1);

    result.set_count = set_count;
    result.flag_total = call_e_getFlagTotal();
    return result;
}

/* e_countSetEventFlags: - -> r0 (set count), r1 (total), r3 (last flag byte's address); flags from cmp r0, r1.
 * r5 and r7 are restored by the original's pop, so they stay as on entry. */
Next e_countSetEventFlags(void) {
    u32 last_flag_address;
    bool loaded_event_anims; /* the event animations were loaded in between */
    FlagCount counts = count_flags_from_first_id(&last_flag_address);
    R0 = counts.set_count;
    R1 = counts.flag_total;
    R3 = last_flag_address;
    SET_FLAGS_CMP(counts.set_count, counts.flag_total);
    RETURN_TO_CALLER();
}

/* ── clearCybercrowLesson ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_minigame_effect_slot2(void);
/* generated wrapper: e_initMinigameEffectSlot2 calls its typed function init_minigame_effect_slot2 directly (C values, no guest registers) */
static inline void call_e_initMinigameEffectSlot2(void) {
    init_minigame_effect_slot2();
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearCybercrowLesson(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

event_flag_ids_result event_flag_ids_for_area(u32 base);

ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);
/* generated wrapper: ClearEventFlagRange calls its typed function clear_event_flag_range_ClearEventFlagRange directly (C values, no guest registers) */
static inline void call_ClearEventFlagRange(u32 flag, u32 count) {
    clear_event_flag_range_ClearEventFlagRange(flag, count);
}

/* Sizes for the cybercrow lesson reset. */
enum {
    LESSON_BUFFER_BYTES = 0xA0, /* size of the lesson buffer at byte_2000D20 */
    LESSON_FLAGS_PER_RANGE = 8, /* event flags cleared per flag range */
};

/* Clears the cybercrow lesson flags. Runs the effect-slot init, zero-fills the
 * lesson buffer (byte_2000D20), then clears the event flag range starting at each
 * of the two flag ids of area 0. */
void clear_cybercrow_lesson_flags(void) {
    call_e_initMinigameEffectSlot2();
    call_ZeroFillByWord_clearCybercrowLesson(A_byte_2000D20, LESSON_BUFFER_BYTES);

    u32 first_flag_id = event_flag_ids_for_area(0).first_flag_id;
    call_ClearEventFlagRange(first_flag_id, LESSON_FLAGS_PER_RANGE);

    u32 second_flag_id = event_flag_ids_for_area(0).second_flag_id;
    call_ClearEventFlagRange(second_flag_id, LESSON_FLAGS_PER_RANGE);
}

/* clearCybercrowLesson: 081431C6-081431F8 THUMB */
Next clearCybercrowLesson(void) {
    clear_cybercrow_lesson_flags();
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowGetCrowRecord ── */
/* Address of crow record number `index`: the table at byte_2000D20 holds
 * 0x14-byte records. Returns the record's address (the original's r0 result). */
#define CYBERCROW_RECORD_SIZE 0x14

u8 *cybercrow_record_address(u32 index) {
    return byte_2000D20 + index * CYBERCROW_RECORD_SIZE;
}

/* ow_cybercrowGetCrowRecord(r0 = index) -> r0 = record address.
 * r4-r6 are restored by the original's pop, so they keep their values
 * and the adapter does not write them. */
Next ow_cybercrowGetCrowRecord(void) {
    R0 = (u32)(uintptr_t)cybercrow_record_address(R0);
    RETURN_TO_CALLER();
}

/* ── init_setRandomTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *cybercrow_record_address(u32 index);
/* generated wrapper: ow_cybercrowGetCrowRecord calls its typed function cybercrow_record_address directly (C values, no guest registers) */
static inline u8 *call_ow_cybercrowGetCrowRecord(u32 index) {
    return cybercrow_record_address(index);
}

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

enum {
    CROW_TIMER_MIN_FRAMES = 30,
    CROW_TIMER_RANDOM_MASK = 0x3F,
};

/* One Cybercrow crow record, layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u16 Timer; /* frame delay */
    u8 pad_08[0xC];
} CrowRecord;

/* Set the crow's delay timer to 30 frames plus a random 0..63. */
void set_random_timer(u32 crow_id) {
    CrowRecord *crow = (CrowRecord *)call_ow_cybercrowGetCrowRecord(crow_id);
    u32 rng = call_GetRNG();
    crow->Timer = CROW_TIMER_MIN_FRAMES + (rng & CROW_TIMER_RANDOM_MASK);
}

/* init_setRandomTimer(r0 = crow_id) -> r4 r5 r7 (restored to their entry values).
 * The entry values of r4-r7 are saved and written back, as the original's pop does. */
Next init_setRandomTimer(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    set_random_timer(R0);
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowRearmRandomCountdown_8143220 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *cybercrow_record_address(u32 index);
/* generated wrapper: ow_cybercrowGetCrowRecord calls its typed function cybercrow_record_address directly (C values, no guest registers) */
static inline u8 *call_ow_cybercrowGetCrowRecord_sub_8143220(u32 index) {
    return cybercrow_record_address(index);
}

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_8143220(void) {
    return advance_rng_GetRNG().result;
}

void set_crow_record_state(u32 crowId, u8 newState);
/* generated wrapper: ow_cybercrowSetCrowRecordState calls its typed function set_crow_record_state directly (C values, no guest registers) */
static inline void call_ow_cybercrowSetCrowRecordState_sub_8143220(u32 crowId, u32 newState) {
    set_crow_record_state(crowId, (u8)newState);
}

/* One of the Cybercrow crow records, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 Countdown;
    u8 pad_04[0x10];
} CybercrowRecord;

enum { COUNTDOWN_MIN_FRAMES = 0x1E, COUNTDOWN_RANDOM_MASK = 0x3F, CROW_STATE_REARMED = 1 };

/* Give a crow record a new random countdown of 30..93 frames, then set the record's
 * state to 1 (the state setter leaves a record locked at state 3 alone). */
void reseed_crow_record(u32 crowId) {
    CybercrowRecord *record = (CybercrowRecord *)call_ow_cybercrowGetCrowRecord_sub_8143220(crowId);
    u32 rng = call_GetRNG_sub_8143220();

    record->Countdown = COUNTDOWN_MIN_FRAMES + (rng & COUNTDOWN_RANDOM_MASK);
    call_ow_cybercrowSetCrowRecordState_sub_8143220(crowId, CROW_STATE_REARMED);
}

/* ow_cybercrowRearmRandomCountdown_8143220(r0 = crowId); r4, r5 and r7 keep their entry values */
Next ow_cybercrowRearmRandomCountdown_8143220(void) {
    reseed_crow_record(R0);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonCheckCrowCollisions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hypot_fixed12(s32 x, s32 y);
/* generated wrapper: calc_hypotFixed12 calls its typed function hypot_fixed12 directly (C values, no guest registers) */
static inline u32 call_calc_hypotFixed12_ow_crowLessonCheckCrowCollisions(u32 r0, u32 r1, u32 *hypot_fixed12_value) {
    *hypot_fixed12_value = ((s32)((s32)r1)) >> 12;
    return hypot_fixed12((s32)r0, (s32)r1);
}

void set_crow_record_state(u32 crowId, u8 newState);
/* generated wrapper: ow_cybercrowSetCrowRecordState calls its typed function set_crow_record_state directly (C values, no guest registers) */
static inline void call_ow_cybercrowSetCrowRecordState(u32 crowId, u32 newState) {
    set_crow_record_state(crowId, (u8)newState);
}

/* One Cybercrow lesson crow record, layout as this function uses it. */
typedef struct {
    u8 Active; /* 0 = empty record */
    u8 pad_01[7];
    u32 X; /* fixed-point position */
    u32 Y;
    u8 pad_10[4];
} CrowLessonRecord;

enum {
    CROW_RECORD_COUNT = 8,
    CROW_HIT_DISTANCE = 6 << 16, /* crows closer than this collide */
    CROW_STATE_COLLIDED = 2
};

/* For each active crow, look at the later records. The first active crow
 * within CROW_HIT_DISTANCE sets the record state of the earlier crow, and
 * the scan then moves on to the next earlier crow. The inner loop tests its
 * bound after the body, so the last crow also checks the record past the end.
 * hypot_fixed12_value is set from the last hypot_fixed12 call; it stays as it is when there is none. */
void crow_lesson_check_crow_collisions_with_hypot_fixed12_value(u32 *hypot_fixed12_value) {
    CrowLessonRecord *records = (CrowLessonRecord *)byte_2000D20;

    for (u32 crow = 0; crow < CROW_RECORD_COUNT; crow++) {
        if (records[crow].Active == 0) {
            continue;
        }

        u32 other = crow + 1;
        do {
            if (records[other].Active != 0) {
                u32 dx = records[other].X - records[crow].X;
                u32 dy = records[other].Y - records[crow].Y;
                s32 distance = call_calc_hypotFixed12_ow_crowLessonCheckCrowCollisions(dx, dy, hypot_fixed12_value);

                if (distance < CROW_HIT_DISTANCE) {
                    call_ow_cybercrowSetCrowRecordState(crow, CROW_STATE_COLLIDED);
                    break;
                }
            }
            other++;
        } while (other < CROW_RECORD_COUNT);
    }
}

/* The same for callers that do not need hypot_fixed12_value. */
void crow_lesson_check_crow_collisions(void) {
    u32 hypot_fixed12_value = 0;
    crow_lesson_check_crow_collisions_with_hypot_fixed12_value(&hypot_fixed12_value);
}

/* Adapter: the collision check takes no arguments and computes no result of its own. */
Next ow_crowLessonCheckCrowCollisions(void) {
    crow_lesson_check_crow_collisions_with_hypot_fixed12_value(&R2);
    RETURN_TO_CALLER();
}

/* ── t3_tickCrows ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hypot_fixed12(s32 x, s32 y);
/* generated wrapper: calc_hypotFixed12 calls its typed function hypot_fixed12 directly (C values, no guest registers) */
static inline u32 call_calc_hypotFixed12_t3_tickCrows(u32 r0, u32 r1) {
    return hypot_fixed12((s32)r0, (s32)r1);
}

void set_crow_record_state(u32 crowId, u8 newState);
/* generated wrapper: ow_cybercrowSetCrowRecordState calls its typed function set_crow_record_state directly (C values, no guest registers) */
static inline void call_ow_cybercrowSetCrowRecordState_t3_tickCrows(u32 crowId, u32 newState) {
    set_crow_record_state(crowId, (u8)newState);
}

/* t3_tickCrows: 08143294-081432D8 THUMB, bn6f asm37_1.s:3144
 * For each of the 8 Cybercrow records: if it is active, alert it when the
 * player is close enough, then tick its state. */

enum {
    CROW_COUNT = 8,
    CROW_STATE_ALERTED = 8,
    CROW_ALERT_RANGE = 0x00FA0000 /* distance (signed) below this alerts the crow */
};

/* One Cybercrow record, layout as this function uses it. */
typedef struct {
    u8 Active;
    u8 State;
    u8 pad_02[6];
    u32 X;
    u32 Y;
    u8 pad_10[4];
} CrowRecord_t3_tickCrows;

void tick_crows(void) {
    CrowRecord_t3_tickCrows *crow = (CrowRecord_t3_tickCrows *)byte_2000D20;

    for (u32 slot = 0; slot < CROW_COUNT; slot++, crow++) {
        if (crow->Active == 0) {
            continue;
        }

        OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
        u32 toCrowY = crow->Y - player->Y;
        u32 toCrowX = crow->X - player->X;
        u32 distance = call_calc_hypotFixed12_t3_tickCrows(toCrowY, toCrowX);

        if ((s32)distance < CROW_ALERT_RANGE) {
            crow->State = CROW_STATE_ALERTED;
        }

        call_ow_cybercrowSetCrowRecordState_t3_tickCrows(slot, 1);
    }
}

Next t3_tickCrows(void) {
    tick_crows();
    RETURN_TO_CALLER();
}

/* ── getCybercrowCrowsState3 ── */
/* Cybercrow lesson slots have their state byte at the start of each record. */
#define CROW_SLOT_COUNT 8
#define CROW_SLOT_SIZE  0x14
#define CROW_STATE_3    3

/* Count crows in state 3. */
static u32 count_crows_in_state3(void) {
    u32 count = 0;
    u8 *slot = byte_2000D20;

    for (u32 i = 0; i < CROW_SLOT_COUNT; i++) {
        if (*slot == CROW_STATE_3) {
            count++;
        }
        slot += CROW_SLOT_SIZE;
    }
    return count;
}

/* getCybercrowCrowsState3() -> r0 = count, with N/Z set from r0. */
Next getCybercrowCrowsState3(void) {
    R0 = count_crows_in_state3();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowSetCrowRecordState ── */
enum {
    CROW_RECORD_STATE_LOCKED = 3 /* a crow record in this state is never overwritten */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *cybercrow_record_address(u32 index);
/* generated wrapper: ow_cybercrowGetCrowRecord calls its typed function cybercrow_record_address directly (C values, no guest registers) */
static inline u8 *call_ow_cybercrowGetCrowRecord_ow_cybercrowSetCrowRecordState(u32 index) {
    return cybercrow_record_address(index);
}

/* Set a crow's record state byte, unless the record is locked. */
void set_crow_record_state(u32 crowId, u8 newState) {
    u8 *recordState = call_ow_cybercrowGetCrowRecord_ow_cybercrowSetCrowRecordState(crowId);
    if (*recordState != CROW_RECORD_STATE_LOCKED) {
        *recordState = newState;
    }
}

/* ow_cybercrowSetCrowRecordState(r0 = crow id, r1 = new state) -> nothing */
Next ow_cybercrowSetCrowRecordState(void) {
    set_crow_record_state(R0, (u8)R1);
    RETURN_TO_CALLER();
}

/* ── ow_cybercrowTrySpawnAroundPlayer_8143314 ── */
CrowCounterStep crow_tick_counter(void);
weighted_pick pick_cybercrow_spawn_cooldown(void);
RngStep advance_rng_GetRNG(void);
void set_random_timer(u32 crow_id);
void reseed_crow_record(u32 crowId);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

enum {
    CROWS_MAX = 6,
    CROW_MAP_OBJECT = 0x18,
    CROW_ANGLE_MASK = 0xF0,  /* one of 16 directions */
    CROW_DISTANCE_SHIFT = 16 /* sine and cosine become 16.16 coordinates */
};

/* A crow of the lesson; layout as this function uses it. */
typedef struct {
    u8 Active;
    u8 State;
    u8 pad_02[2];
    u16 Seed;
    u8 pad_06[2];
    s32 StartX;
    s32 StartY;
    u8 pad_10[4];
} CyberCrow;

/* Place the crow on a circle around the player. */
static void place_crow(CyberCrow *crow) {
    u32 angle = advance_rng_GetRNG().result & CROW_ANGLE_MASK;
    const Rec_try_spawn_cybercrow_player *player =
        (const Rec_try_spawn_cybercrow_player *)eToolkit.GameStatePtr->OverworldPlayerObjectPtr;

    crow->StartX = player->unk_1C - (math_cosTable[angle] << CROW_DISTANCE_SHIFT);
    crow->StartY = player->unk_20 - (math_sinTable[angle] << CROW_DISTANCE_SHIFT);
}

/* When the countdown ends, let a crow appear near the player, if one of the six is free. */
void try_spawn_cybercrow(void) {
    CyberCrow *crows = (CyberCrow *)byte_2000D20;

    if (crow_tick_counter().remaining != 0) {
        return;
    }
    pick_cybercrow_spawn_cooldown();
    for (u32 i = 0; i < CROWS_MAX; i++) {
        CyberCrow *crow = &crows[i];
        if (!crow->Active) {
            crow->Active = true;
            crow->State = 0;
            crow->Seed = advance_rng_GetRNG().result;
            set_random_timer(i);
            reseed_crow_record(i);
            place_crow(crow);
            spawn_overworld_map_object(CROW_MAP_OBJECT, 0, 0, 0, i, false);
            return;
        }
    }
}

/* ow_cybercrowTrySpawnAroundPlayer_8143314() */
Next ow_cybercrowTrySpawnAroundPlayer_8143314(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    try_spawn_cybercrow();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_initMinigameEffectSlot2 ── */
MinigameEffectResult init_minigame_effect(u32 effect_arg);
void zero_fill_by_word(u32 dest, u32 size);
void set_minigame_effect_slot2_mode(u8 mode);
void store_rng_low_bits(void);
weighted_pick pick_cybercrow_spawn_cooldown(void);

enum {
    MINIGAME_EFFECT_SLOT2_INDEX = 2,       /* effect index passed to the effect init */
    MINIGAME_EFFECT_SLOT2_BUF_SIZE = 0x40, /* bytes of the slot 2 work area to clear */
    MINIGAME_EFFECT_SLOT2_MODE = 5         /* mode set for slot 2 */
};

/* e_initMinigameEffectSlot2: 0814339C-081433C2 THUMB
 * Sets up minigame effect slot 2: initializes the effect, clears its work area
 * inside the effect block, sets the slot's mode, then runs the two follow-up steps
 * (a random byte and the spawn cooldown pick). */
void init_minigame_effect_slot2(void) {
    init_minigame_effect(MINIGAME_EFFECT_SLOT2_INDEX);
    zero_fill_by_word((uintptr_t)&eStruct2001010.Unk_08, MINIGAME_EFFECT_SLOT2_BUF_SIZE);
    set_minigame_effect_slot2_mode(MINIGAME_EFFECT_SLOT2_MODE);
    store_rng_low_bits();
    pick_cybercrow_spawn_cooldown();
}

/* e_initMinigameEffectSlot2: no register results; the saved register is restored to its entry value */
Next e_initMinigameEffectSlot2(void) {
    u32 caller_value = R5;
    init_minigame_effect_slot2();
    R5 = caller_value;
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonSetByte2001018_81433C2 ── */
/* Store the low byte of value at byte_2001018 (eStruct2001010 + 0x8).
 * eStruct2001010 is a fixed address, so the store needs no base register. */
void store_struct2001010_byte(u8 value) {
    byte_2001018 = value;
}

/* ow_crowLessonSetByte2001018_81433C2(r0 = value) -> nothing; r4-r7 and the return address are untouched. */
Next ow_crowLessonSetByte2001018_81433C2(void) {
    store_struct2001010_byte((u8)R0);
    RETURN_TO_CALLER();
}

/* ── e_getFlagTotal ── */
/* Returns the flag total byte kept at byte_2001018 (the struct at eStruct2001010, offset 8). */
u32 read_flag_total(void) {
    /* The header lists no member for this byte (total flag count) */
    return byte_2001018;
}

/* e_getFlagTotal: no inputs. Returns the flag total in r0; r4-r7 are left as the caller had them. */
Next e_getFlagTotal(void) {
    R0 = read_flag_total();
    RETURN_TO_CALLER();
}

/* ── e_setMinigameEffectSlot2Mode ── */
/* Set the minigame effect slot 2 mode byte (eStruct2001010.Unk_09). */
void set_minigame_effect_slot2_mode(u8 mode) {
    eStruct2001010.Unk_09 = mode;
}

/* e_setMinigameEffectSlot2Mode(r0 = mode) -> - */
Next e_setMinigameEffectSlot2Mode(void) {
    set_minigame_effect_slot2_mode((u8)R0);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonFlagCheck ── */
/* Crow lesson flag: the byte at 0x2001019 (eStruct2001010 + 9).
 * Returns the raw byte; the caller tests it for zero. */
u8 crow_lesson_flag(void) {
    return byte_2001019;
}

/* ow_crowLessonFlagCheck(): sets Z if the crow lesson flag byte is zero, N from its bit 7.
 * The original pops r4-r7 back to their entry values, so r5 is left untouched here
 * (not set to eStruct2001010) and r4-r7 are preserved. */
Next ow_crowLessonFlagCheck(void) {
    R0 = crow_lesson_flag();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_addByteSaturatingAt5 ── */
/* Largest value the byte at eStruct2001010.Unk_09 may hold after an add. */
enum { BYTE_SATURATION_MAX = 5 };

/* Adds the addend to eStruct2001010.Unk_09, capping the stored result at BYTE_SATURATION_MAX.
 * Only that byte and the flags change. */
void add_byte_saturating_at_5(u32 addend) {
    u32 sum = eStruct2001010.Unk_09 + addend;

    /* Signed compare: anything above the maximum saturates to it. */
    if ((s32)sum > BYTE_SATURATION_MAX) {
        sum = BYTE_SATURATION_MAX;
    }
    eStruct2001010.Unk_09 = sum;
}

/* e_addByteSaturatingAt5(addend in the first argument register) -> nothing */
Next e_addByteSaturatingAt5(void) {
    add_byte_saturating_at_5(R0);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonSubtractCounter ── */
/* Subtract `amount` from the crow lesson counter byte, clamping at zero.
 * The original compares as signed (bge), so the clamp applies when the
 * counter is below `amount` in signed terms. */
void subtract_crow_lesson_counter(u32 amount) {
    u32 counter = byte_2001019;
    u32 result = counter - amount;

    if ((s32)counter < (s32)amount) {
        result = 0;
    }

    byte_2001019 = result;
}

/* ow_crowLessonSubtractCounter(r0 = amount) -> none */
Next ow_crowLessonSubtractCounter(void) {
    subtract_crow_lesson_counter(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8143406 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum { RNG_LOW_BITS_MASK = 3 }; /* keeps the two low bits of the RNG value */

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_8143406(void) {
    return advance_rng_GetRNG().result;
}

/* Store the low two bits of a fresh RNG roll in byte_200101A (eStruct2001010 + 0xA). */
void store_rng_low_bits(void) {
    u32 new_seed = call_GetRNG_sub_8143406();
    byte_200101A = new_seed & RNG_LOW_BITS_MASK;
}

/* sub_8143406() -> (no outputs; r0-r3 and lr are clobbered, r4-r7 preserved) */
Next sub_8143406(void) {
    store_rng_low_bits();
    RETURN_TO_CALLER();
}

/* ── sub_814343A ── */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
weighted_pick pick_weighted_index(u8 *table, s32 count);

enum {
    COOLDOWN_CHOICES = 3,       /* entries in the cooldown table */
    WEIGHT_BUFFER_BYTES = 0x10, /* size of the temporary weight table */
    EQUAL_WEIGHT = 0x20         /* same weight for every choice */
};

/* Pick one of the Cybercrow spawn cooldowns with equal weights and store it.
 * Returns the weighted pick. */
weighted_pick pick_cybercrow_spawn_cooldown(void) {
    u8 weights[WEIGHT_BUFFER_BYTES];

    fill_bytes_down(weights, WEIGHT_BUFFER_BYTES, EQUAL_WEIGHT);
    weighted_pick pick = pick_weighted_index(weights, COOLDOWN_CHOICES);
    /* Cybercrow spawn cooldown */
    dword_200101C.unk_00 = byte_8143464[pick.index];
    return pick;
}

Next sub_814343A(void) {
    u32 entry_r5 = R5;
    weighted_pick pick = pick_cybercrow_spawn_cooldown();
    R5 = entry_r5;
    R2 = pick.index;
    RETURN_TO_CALLER();
}

/* ── crow_decrementCounter ── */
/* Counter value after one tick, plus the value it had before the tick.
 * The previous value is kept because the original's flags come from its
 * subtraction of 1. */

/* Count the crow counter down by one, stopping at zero. */
CrowCounterStep crow_tick_counter(void) {
    CrowCounterStep step;
    u32 counter = dword_200101C.unk_00; /* Crow counter (eStruct2001010+0xC) */

    step.previous = counter;
    if ((s32)counter > 0) {
        step.remaining = counter - 1;
    } else {
        step.remaining = 0;
    }

    dword_200101C.unk_00 = step.remaining; /* Crow counter */
    return step;
}

/* crow_decrementCounter: 08143470-08143482 THUMB, bn6f asm37_1.s:3464 */
Next crow_decrementCounter(void) {
    u32 saved_r5 = R5; /* the original pushes and pops r5, so it comes back unchanged */
    CrowCounterStep step = crow_tick_counter();

    R5 = saved_r5;
    SET_FLAGS_CMP(step.previous, 1);
    SET_FLAGS_NZ(step.remaining);
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonUpdateAiObjects_8143482 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 ow_crow_lesson_test_available(void);
/* generated wrapper: ow_crowLessonTestAvailable_81434BA calls its typed function ow_crow_lesson_test_available directly (C values, no guest registers) */
static inline bool call_ow_crowLessonTestAvailable_81434BA(void) {
    u32 result = ow_crow_lesson_test_available();
    return result == 0;
}

work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_initWorkArea5_80468BA_sub_8143482(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6_sub_8143482(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

void run_ai_dispatch(void);
/* generated wrapper: battle_callAIDispatch_8046818 calls its typed function run_ai_dispatch directly (C values, no guest registers) */
static inline void call_battle_callAIDispatch_8046818_sub_8143482(void) {
    run_ai_dispatch();
}

enum {
    LESSON_FIRST_SLOT_OWNER = 8,  /* actor of the first AI chip queue slot set up for the lesson */
    LESSON_SECOND_SLOT_OWNER = 9, /* actor of the second one */
};

/* ow_crowLessonUpdateAiObjects_8143482 (0x08143482): crow lesson check, run once per frame.
 * If the lesson test is not available, do nothing. Otherwise, if the
 * lesson-pending flag is set, clear it and re-init the two AI chip queue
 * slots, then run the AI dispatch and sprite update. */
void update_crow_lesson_state(void) {
    if (!call_ow_crowLessonTestAvailable_81434BA()) {
        return;
    }

    if (eStruct2001010.Unk_03 != 0) {
        eStruct2001010.Unk_03 = 0; /* consume the pending flag */
        call_initWorkArea5_80468BA_sub_8143482();
        call_battleObject_initAIChipQueueSlot_80468C6_sub_8143482(LESSON_FIRST_SLOT_OWNER, 0, 0);
        call_battleObject_initAIChipQueueSlot_80468C6_sub_8143482(LESSON_SECOND_SLOT_OWNER, 1, 0);
    }

    call_battle_callAIDispatch_8046818_sub_8143482();
    battleObject_updateSpriteGfxForAll();
}

Next ow_crowLessonUpdateAiObjects_8143482(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    update_crow_lesson_state();
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── ow_crowLessonTestAvailable_81434BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline bool call_TestPETMenuDataFlag_ow_crowLessonTestAvailable_81434BA(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return result.result == 0;
}

u32 crow_lesson_area_index(void);
/* generated wrapper: ow_crowLessonGetAreaIndex_8143088 calls its typed function crow_lesson_area_index directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonTestAvailable_81434BA(void) {
    return crow_lesson_area_index();
}

u32 crow_lesson_text_id(void);
/* generated wrapper: ow_crowLessonGetTextId calls its typed function crow_lesson_text_id directly (C values, no guest registers) */
static inline u32 call_ow_crowLessonGetTextId_ow_crowLessonTestAvailable_81434BA(void) {
    return crow_lesson_text_id();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_ow_crowLessonTestAvailable_81434BA(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

enum { CROW_LESSON_NO_AREA = 0xFF };

/* Return 0 if the Cybercrow lesson can be offered here, or 1 otherwise. */
u32 ow_crow_lesson_test_available(void) {
    if (!call_TestPETMenuDataFlag_ow_crowLessonTestAvailable_81434BA(1)) {
        return 1;
    }

    if (call_ow_crowLessonGetAreaIndex_8143088_ow_crowLessonTestAvailable_81434BA() == CROW_LESSON_NO_AREA) {
        return 1;
    }

    /* The lesson's text ID also identifies its event flag. */
    u32 text_id = call_ow_crowLessonGetTextId_ow_crowLessonTestAvailable_81434BA();
    if (!call_TestEventFlag_ow_crowLessonTestAvailable_81434BA(text_id)) {
        return 1;
    }

    return 0;
}

Next ow_crowLessonTestAvailable_81434BA(void) {
    R0 = ow_crow_lesson_test_available();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
