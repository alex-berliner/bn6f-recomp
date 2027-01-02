/*
 * minigames/groundman_minigame.c
 * The GroundMan drill minigame: grid, programs, time and score.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ow_groundmanMinigameTick ── */
SetFlagRangeResult set_event_flag_range_from_immediate(u32 flag_group, u32 flag_index, u32 count);
GroundmanMapLookup lookup_groundman_minigame_map(void);
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void reset_groundman_minigame_progress(void);
u32 find_groundman_minigame_map_index(void);
EntryFlagPair groundman_entry_flag_pair(u32 add_value);
EventFlagByte story_flag_clear(u32 flag);
MapCoords convert_groundman_grid_to_map(u32 packed_cell);
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
void store_groundman_state_word(u32 state_word);
u32 save_groundman_minigame_data(u32 r2_on_entry);
u32 load_groundman_npcs(u32 entry_script, u32 free_context_a, u32 free_context_b, u32 free_context_c);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
u32 set_cutscene_active_head(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    LAYOUT_FLAG_COUNT = 0x30,      /* event flags from EVENT_1670 set on every tick */
    LAYOUT_END = 0xFF,             /* first byte of the layout's terminator entry */
    GROUNDMAN_MAP_OBJECT_ID = 0x2B /* overworld map object spawned for each layout entry */
};

/* One entry of a map's minigame layout; layout as this function uses it. */
typedef struct {
    u8 endMarker;     /* LAYOUT_END on the terminator */
    u8 minigameState; /* read from the terminator */
    u16 packedCell;   /* packed grid position */
} GroundmanLayoutEntry;

typedef struct {
    u32 flagMask;       /* bit mask of the last event flag accessed */
    u32 rangeRemaining; /* flag range loop counter, for a tick that stops early */
    u32 flagAddress;    /* byte address of the last event flag accessed */
    bool ranFullTick;   /* false when the map's flag stopped the tick */
} GroundmanTickResult;

/* remaining_value is set by the last of these calls: set_event_flag_range_from_immediate, save_groundman_minigame_data, switch_groundman_npc_list. */
static GroundmanTickResult groundman_minigame_tick(u32 *remaining_value) {
    SetFlagRangeResult range =
        set_event_flag_range_from_immediate(EVENT_1670 >> 8, EVENT_1670 & 0xFF, LAYOUT_FLAG_COUNT);
    *remaining_value = range.remaining;

    EventFlagByte mapFlag = story_flag_test(lookup_groundman_minigame_map().map_id);
    if ((mapFlag.value & mapFlag.mask) != 0) {
        return (GroundmanTickResult){mapFlag.mask, range.remaining, mapFlag.address, false};
    }

    /* Reset progress when entering a different map or restarting the minigame. */
    GameState *mapState = eToolkit.GameStatePtr;
    u8 area = mapState->MapGroup;
    u8 previousArea = mapState->LastMapGroup;
    u8 map = mapState->MapNumber;
    u8 previousMap = mapState->LastMapNumber;

    EventFlagByte restartFlag = story_flag_test_from_immediate(EVENT_D30 >> 8, EVENT_D30 & 0xFF);
    if ((restartFlag.value & restartFlag.mask) != 0 || area != previousArea || map != previousMap) {
        reset_groundman_minigame_progress();
    }

    /* Spawn the remaining objects in this map's minigame layout. */
    u32 mapIndex = find_groundman_minigame_map_index();

    const GroundmanLayoutEntry *entry = ((const GroundmanLayoutEntry *)off_8143804[mapIndex]);
    u32 progressWord = area;

    for (u32 index = 0; entry->endMarker != LAYOUT_END; ++index, ++entry) {
        EntryFlagPair flags = groundman_entry_flag_pair(index);

        EventFlagByte doneFlag = story_flag_test(flags.first);
        if ((doneFlag.value & doneFlag.mask) != 0) {
            continue;
        }

        story_flag_clear(flags.second);

        MapCoords position = convert_groundman_grid_to_map(entry->packedCell);
        spawn_overworld_map_object(GROUNDMAN_MAP_OBJECT_ID, position.x, position.y, 0, index, 0);
        progressWord = position.y;
    }

    /* The layout terminator also holds the map's minigame state. */
    store_groundman_state_word(entry->minigameState);
    *remaining_value = save_groundman_minigame_data(progressWord);
    *remaining_value = load_groundman_npcs(*remaining_value, 0, 0, 0);

    /* Play the pending cutscene once. */
    EventFlagByte cutsceneFlag = story_flag_test_from_immediate(EVENT_D36 >> 8, EVENT_D36 & 0xFF);
    if ((cutsceneFlag.value & cutsceneFlag.mask) != 0) {
        start_cutscene_StartCutscene(A_byte_8093358, 0);
        set_cutscene_active_head();
        story_flag_clear_from_immediate(EVENT_D36 >> 8, EVENT_D36 & 0xFF);
    }

    story_flag_clear_from_immediate(EVENT_D30 >> 8, EVENT_D30 & 0xFF);
    story_flag_clear_from_immediate(EVENT_D34 >> 8, EVENT_D34 & 0xFF);
    EventFlagByte lastCleared = story_flag_clear_from_immediate(EVENT_D35 >> 8, EVENT_D35 & 0xFF);

    return (GroundmanTickResult){lastCleared.mask, 0, lastCleared.address, true};
}

Next ow_groundmanMinigameTick(void) {
    u32 saved[] = {R4, R5, R6, R7};
    GroundmanTickResult result = groundman_minigame_tick(&R2);
    u32 counter[] = {result.rangeRemaining, R2}; /* a full tick keeps what its calls left */
    R1 = result.flagMask, R2 = counter[result.ranFullTick], R3 = result.flagAddress;
    R4 = saved[0], R5 = saved[1], R6 = saved[2], R7 = saved[3];
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_groundmanStartCutscene ── */
bool player_advance_allowed(void);
CoordInteractionCheck check_coord_interaction(u32 stride);
FacingTile pick_facing_tile(void);
GroundmanPlayerCell groundman_find_player_cell(void);
u32 groundman_minigame_flag_clear(u32 key);
u32 find_groundman_minigame_map_index(void);
u32 get_minigame_flag_word(void);
GroundmanMapLookup lookup_groundman_minigame_map(void);
EventFlagByte story_flag_test(u32 flag);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
FindActiveEntryResult find_active_entry(u32 target);
u32 start_cutscene_StartCutscene(u32 script, u32 param);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
CountSetEventFlagsResult count_set_event_flags_countSetEventFlags(u32 initial_value, ObjectHeader *object, u32 word);

/* ow_groundmanStartCutscene: runs the overworld groundman minigame check each frame.
 * Bails out (clearing the scratch flags) if the player can't advance or the map's
 * flag is already set. Otherwise it arms or handles the D34/D35 flag pair, then
 * starts the matching cutscene. */

#define EVENT_GROUP_D  0xD
#define EVENT_FLAG_D34 0x34
#define EVENT_FLAG_D35 0x35

/* Values the last step leaves behind, which callers of the cutscene check receive. */
typedef struct {
    u32 detail; /* last flag mask, flag list size or cutscene parameter */
    u32 source; /* last flag byte address, game state address or flag value */
} CutsceneCheckValues;

static bool event_flag_is_set(u32 flag) {
    EventFlagByte byte = story_flag_test_from_immediate(EVENT_GROUP_D, flag);
    return (byte.value & byte.mask) != 0;
}

void event_flag_set(u32 flag) {
    story_flag_set_from_immediate(EVENT_GROUP_D, flag);
}

static CutsceneCheckValues clear_scratch_flags(void) {
    story_flag_clear_from_immediate(EVENT_GROUP_D, EVENT_FLAG_D34);
    EventFlagByte byte = story_flag_clear_from_immediate(EVENT_GROUP_D, EVENT_FLAG_D35);
    return (CutsceneCheckValues){byte.mask, byte.address};
}

/* True if the event flag for the groundman minigame map is already set. */
static bool groundman_map_flag_is_set(void) {
    u32 map_id = lookup_groundman_minigame_map().map_id;
    EventFlagByte byte = story_flag_test(map_id);
    return (byte.value & byte.mask) != 0;
}

/* Coordinate interaction: starts the dialogue or start cutscene when the player is
  * in range. Always clears the scratch flags afterwards. *player_z gets the second result
 * of the last position check. */
static CutsceneCheckValues groundman_coord_interaction(u32 *player_z) {
    CoordInteractionCheck interaction = check_coord_interaction(*player_z);
    *player_z = interaction.stride;
    if (interaction.allowed == 0) {
        FacingTile facing = pick_facing_tile();
        *player_z = facing.scaledOffset;
        if (find_active_entry(facing.tile).found != 0) {
            GroundmanPlayerCell player_cell = groundman_find_player_cell();
            *player_z = player_cell.player_z;
            if (groundman_minigame_flag_clear(player_cell.grid_index) == 0) {
                start_cutscene_StartCutscene(A_groundmanMinigameDialogueCutscene_8092DE8, 0);
            } else {
                start_cutscene_StartCutscene(A_groundmanMinigameStartCutscene_80933B8, 0);
            }
        }
    }
    return clear_scratch_flags();
}

static CutsceneCheckValues groundman_start_cutscene(u32 *player_z) {
    if (!player_advance_allowed() || groundman_map_flag_is_set()) {
        return clear_scratch_flags();
    }

    u32 flag_source;
    if (!event_flag_is_set(EVENT_FLAG_D34)) {
        /* Arm D34 when the toolkit's game state reports a coordinate interaction. */
        flag_source = (uintptr_t)eToolkit.GameStatePtr;
        if (eToolkit.GameStatePtr->CoordInteractionTriggered != 0) {
            flag_source = story_flag_set_from_immediate(EVENT_GROUP_D, EVENT_FLAG_D34).address;
        }
    } else if (!event_flag_is_set(EVENT_FLAG_D35)) {
        flag_source = story_flag_set_from_immediate(EVENT_GROUP_D, EVENT_FLAG_D35).address;
    } else {
        flag_source = groundman_coord_interaction(player_z).source;
    }

    /* Both counts equal: play the map's end cutscene from the table. */
    CountSetEventFlagsResult counts = count_set_event_flags_countSetEventFlags(flag_source, NULL, 0);
    CutsceneCheckValues values = {counts.second_count, counts.last_flag_value};
    if (counts.count == counts.second_count) {
        u32 table_index = find_groundman_minigame_map_index();
        u32 script = dword_8143B1C[table_index];
        /* StartCutscene always reports zero, so the check below still runs. */
        start_cutscene_StartCutscene(script, 0);
        values.detail = 0;
    }

    /* Otherwise, if the minigame's start check passes, play the start cutscene. */
    if (get_minigame_flag_word() != 0) {
        return values;
    }
    u32 map_index = find_groundman_minigame_map_index();
    start_cutscene_StartCutscene(A_groundmanStartCutscene, map_index);
    return clear_scratch_flags();
}

Next ow_groundmanStartCutscene(void) {
    CutsceneCheckValues values = groundman_start_cutscene(&R2);
    R1 = values.detail;
    R3 = values.source;
    RETURN_TO_CALLER();
}

/* ── GetGroundmanMinigameMapIndex ── */
/* Value returned when the current map group is not a Groundman minigame map. */
#define GROUNDMAN_MINIGAME_MAP_NOT_FOUND 0xFF

/* Index of the current map group in GroundmanMinigameMaps (a halfword table ended by 0),
 * or GROUNDMAN_MINIGAME_MAP_NOT_FOUND if the map group is not a minigame map. */
u32 find_groundman_minigame_map_index(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    /* the original reads a halfword here (map group and the byte after it) */
    u16 map_group = *(u16 *)&game_state->MapGroup;
    u32 index = 0;
    for (;;) {
        /* GroundmanMinigameMaps is a halfword table ended by 0 */
        u16 table_map = GroundmanMinigameMaps[index];
        if (table_map == 0) {
            return GROUNDMAN_MINIGAME_MAP_NOT_FOUND; /* end of table: not a minigame map */
        }
        if (table_map == map_group) {
            return index; /* found: its index in the table */
        }
        index++;
    }
}

/* GetGroundmanMinigameMapIndex: returns the minigame map index, or 0xFF if none.
 * r4-r7 are preserved. V is always clear on return: the original's last
 * overflow-setting instruction is a cmp of two small halfwords (or the
 * cmp of the matching entry). */
Next GetGroundmanMinigameMapIndex(void) {
    R0 = find_groundman_minigame_map_index();
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getEntryFlagPair_8143B5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_groundmanMinigame_getEntryFlagPair_8143B5E(void) {
    return find_groundman_minigame_map_index();
}

/* Entry-flag pair for the current Groundman minigame map: two 16-bit table
 * values, each offset by the caller's value. */

EntryFlagPair groundman_entry_flag_pair(u32 add_value) {
    u32 map_index = call_GetGroundmanMinigameMapIndex_groundmanMinigame_getEntryFlagPair_8143B5E();
    u32 table_offset = map_index << 1; /* halfword tables */

    EntryFlagPair pair;
    /* ROM table of first event flag ids per minigame map */
    pair.first = dword_8143B7C[table_offset / sizeof(*dword_8143B7C)] + add_value;
    /* ROM table of second event flag ids per minigame map */
    pair.second = dword_8143B84[table_offset / sizeof(*dword_8143B84)] + add_value;
    return pair;
}

/* groundmanMinigame_getEntryFlagPair_8143B5E(r0 = add value) -> r0, r1 */
Next groundmanMinigame_getEntryFlagPair_8143B5E(void) {
    EntryFlagPair pair = groundman_entry_flag_pair(R0);
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── GetGroundmanMinigameProgGridCoordsAndTextScriptIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex(void) {
    return find_groundman_minigame_map_index();
}

/* Result of the lookup: text script index and prog grid coordinate. */

enum {
    PROG_GRID_COORD_BASE = 0x14 /* grid coordinate of the prog whose flag is EVENT_D98 */
};

/* Looks up the text script index and grid coordinate for a prog's flag number
 * on the current Groundman minigame map. */
groundman_grid_lookup_result groundman_prog_grid_lookup(u32 position) {
    u32 map = call_GetGroundmanMinigameMapIndex_GetGroundmanMinigameProgGridCoordsAndTextScriptIndex();

    /* Each map has one word in the active-flags and script tables. */
    s32 delta = position - groundmanMinigameMapActiveFlags_8143bf0[map];

    /* Halfword table of script indices for this map, indexed by delta.
     * The header still types the entries of off_814380C as numbers, so this
     * cast stays until that table is typed as a table of pointers. */
    const u16 *script_indices = off_814380C[map];

    groundman_grid_lookup_result result;
    result.text_script_index = script_indices[delta];

    /* Grid coordinate, counted from EVENT_D98. */
    result.grid_coord = position - EVENT_D98 + PROG_GRID_COORD_BASE;
    return result;
}

/* Hands the script index and grid coordinate back to the caller. */
Next GetGroundmanMinigameProgGridCoordsAndTextScriptIndex(void) {
    groundman_grid_lookup_result lookup = groundman_prog_grid_lookup(R0);
    R1 = lookup.text_script_index;
    R2 = lookup.grid_coord;
    RETURN_TO_CALLER();
}

/* ── ow_isGroundmanMinigameEntryFlagClear_8143BB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_sub_8143BB0(void) {
    return find_groundman_minigame_map_index();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_8143BB0(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Groundman minigame map flags: GetGroundmanMinigameMapIndex selects a row list
 * (u16 entries, ended by 0xFFFF) and a base event flag. Row i uses flag base + i.
 * Zero entries are empty slots and never match. */
enum { GROUNDMAN_ROW_END = 0xFFFF };

/* Returns 1 if the first row matching key has its event flag clear, else 0. */
u32 groundman_minigame_flag_clear(u32 key) {
    u32 map_index = call_GetGroundmanMinigameMapIndex_sub_8143BB0();
    const u16 *row = off_814380C[map_index];
    u32 flag = groundmanMinigameMapActiveFlags_8143bf0[map_index];

    for (; *row != GROUNDMAN_ROW_END; row++, flag++) {
        u16 entry = *row;
        if (entry == 0 || entry != key) {
            continue;
        }
        return call_TestEventFlag_sub_8143BB0(flag); /* true when the flag is clear */
    }
    return 0;
}

/* ow_isGroundmanMinigameEntryFlagClear_8143BB0(r0 = key) -> r0 = 1 if the flag is clear, else 0.
 * r3 is left by the TestEventFlag call. r5 and r7 are restored by the original's
 * pop, so this adapter does not write them. */
Next ow_isGroundmanMinigameEntryFlagClear_8143BB0(void) {
    R0 = groundman_minigame_flag_clear(R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getCountdownStart_8143BFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_groundmanMinigame_getCountdownStart_8143BFC(void) {
    return find_groundman_minigame_map_index();
}

/* Countdown start value for the current GroundMan minigame map
 * (ROM table byte_8143C10, one word per map). */
u32 groundman_countdown_start(void) {
    u32 map_index = call_GetGroundmanMinigameMapIndex_groundmanMinigame_getCountdownStart_8143BFC();
    /* Countdown start table in ROM, one word per minigame map */
    return byte_8143C10[map_index];
}

/* groundmanMinigame_getCountdownStart_8143BFC() -> r0 */
Next groundmanMinigame_getCountdownStart_8143BFC(void) {
    R0 = groundman_countdown_start();
    RETURN_TO_CALLER();
}

/* ── get_groundmanMinigameMapId ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_get_groundmanMinigameMapId(void) {
    return find_groundman_minigame_map_index();
}

/* Result of the GroundMan minigame map lookup. */

/* Look up the map ID for the current GroundMan minigame stage in a table of u16 IDs. */
GroundmanMapLookup lookup_groundman_minigame_map(void) {
    GroundmanMapLookup lookup;

    lookup.index = call_GetGroundmanMinigameMapIndex_get_groundmanMinigameMapId();
    lookup.map_table = dword_8143C2C;
    lookup.map_id = lookup.map_table[lookup.index];
    return lookup;
}

/* get_groundmanMinigameMapId() -> r0 = map ID, r1 = map ID table */
Next get_groundmanMinigameMapId(void) {
    GroundmanMapLookup lookup = lookup_groundman_minigame_map();
    R0 = lookup.map_id;
    R1 = (u32)(uintptr_t)lookup.map_table;
    /* N, Z, C as from `lsl index, #1`. This also clears V, whereas the original keeps the
     * callee's V; the two agree as long as GetGroundmanMinigameMapIndex returns with V clear. */
    RETURN_TO_CALLER();
}

/* ── ow_resetGroundmanMinigameProgress ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_effect_struct(void);
/* generated wrapper: e_resetEffectStruct calls its typed function reset_effect_struct directly (C values, no guest registers) */
static inline void call_e_resetEffectStruct(void) {
    reset_effect_struct();
}

EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E_ow_resetGroundmanMinigameProgress(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);
/* generated wrapper: ClearEventFlagRange calls its typed function clear_event_flag_range_ClearEventFlagRange directly (C values, no guest registers) */
static inline void call_ClearEventFlagRange_ow_resetGroundmanMinigameProgress(u32 flag, u32 count) {
    clear_event_flag_range_ClearEventFlagRange(flag, count);
}

ClearedFlags clear_event_flag_range_from_immediate(u32 flag_high, u32 flag_low, u32 flag_count);

u32 groundman_countdown_start(void);
/* generated wrapper: groundmanMinigame_getCountdownStart_8143BFC calls its typed function groundman_countdown_start directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getCountdownStart_8143BFC(void) {
    return groundman_countdown_start();
}

void set_struct2001010_enable(u32 enable);
/* generated wrapper: e_setFieldC calls its typed function set_struct2001010_enable directly (C values, no guest registers) */
static inline void call_e_setFieldC(u32 fieldValue) {
    set_struct2001010_enable(fieldValue);
}

/* Groundman minigame progress: entry-pair flags, plus two blocks of ten entries in flag group 0xD. */
#define GROUNDMAN_FLAG_GROUP       0xD
#define GROUNDMAN_ENTRY_RANGE_BITS 0x30
#define GROUNDMAN_FLAG_BLOCK_A     0x98
#define GROUNDMAN_FLAG_BLOCK_B     0xA2
#define GROUNDMAN_BLOCK_ENTRIES    0xA

/* Clears the minigame's event flags and resets the field state from the countdown start. */
void reset_groundman_minigame_progress(void) {
    /* reset the active effect state */
    call_e_resetEffectStruct();

    /* clear the entry flag range for the current minigame map */
    u32 entryFlag = call_groundmanMinigame_getEntryFlagPair_8143B5E_ow_resetGroundmanMinigameProgress(0);
    call_ClearEventFlagRange_ow_resetGroundmanMinigameProgress(entryFlag, GROUNDMAN_ENTRY_RANGE_BITS);

    /* clear the two blocks of minigame entry flags */
    clear_event_flag_range_from_immediate(GROUNDMAN_FLAG_GROUP, GROUNDMAN_FLAG_BLOCK_A, GROUNDMAN_BLOCK_ENTRIES);
    clear_event_flag_range_from_immediate(GROUNDMAN_FLAG_GROUP, GROUNDMAN_FLAG_BLOCK_B, GROUNDMAN_BLOCK_ENTRIES);

    /* reset the field state to the countdown start of the current minigame map */
    u32 countdownStart = call_groundmanMinigame_getCountdownStart_8143BFC();
    call_e_setFieldC(countdownStart);
}

Next ow_resetGroundmanMinigameProgress(void) {
    reset_groundman_minigame_progress();
    RETURN_TO_CALLER();
}

/* ── ow_switchGroundmanNpcList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
NpcListResult load_npc_list(const u32 *list, u32 entry_script, u32 free_context_a, u32 free_context_b,
                            u32 free_context_c);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* Event flag 1721 is passed to SetEventFlagFromImmediate as two bytes (high, low). */
enum { GROUNDMAN_NPC_EVENT_FLAG_HIGH = 0x17, GROUNDMAN_NPC_EVENT_FLAG_LOW = 0x21 };

/* Spawn the NPC list for the current groundman minigame map, then set the event flag.
 * The entry script and the free-context values are handed on to the list loader.
 * Returns the script value the loader ends with. */
u32 load_groundman_npcs(u32 entry_script, u32 free_context_a, u32 free_context_b, u32 free_context_c) {
    u32 map_index = find_groundman_minigame_map_index();
    /* off_8143C80: one NPC list per groundman minigame map */
    NpcListResult npcs =
        load_npc_list(off_8143C80[map_index], entry_script, free_context_a, free_context_b, free_context_c);
    story_flag_set_from_immediate(GROUNDMAN_NPC_EVENT_FLAG_HIGH, GROUNDMAN_NPC_EVENT_FLAG_LOW);
    return npcs.script;
}

/* Switch to the groundman minigame's NPC list, for callers with no script or context values to hand on. */
void switch_groundman_npc_list(void) {
    load_groundman_npcs(0, 0, 0, 0);
}

/* ow_switchGroundmanNpcList: 08143C62, no arguments of its own; the entry values are handed on to the list loader. */
Next ow_switchGroundmanNpcList(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R2 = load_groundman_npcs(R2, R5, R6, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── saveGroundmanMinigameData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_saveGroundmanMinigameData(void) {
    set_event_flag_e17_b0_f7();
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_saveGroundmanMinigameData(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_saveGroundmanMinigameData(void) {
    return find_groundman_minigame_map_index();
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_saveGroundmanMinigameData(u32 flag) {
    story_flag_set(flag);
}

/* One entry of a map's save list, layout as this function uses it. */

#define GROUNDMAN_SLOT_WORD_SIZE sizeof(u32)
#define GROUNDMAN_SAVE_FLAG_BASE 0x16F1

/* The two bytes of event flag 0x1BB. */
enum { GROUNDMAN_SAVED_FLAG_HIGH = 1, GROUNDMAN_SAVED_FLAG_LOW = 0xBB };

/* saveGroundmanMinigameData (0x08143C88): sets the Groundman minigame's event flags,
 * then copies this map's save records into the save buffer. Each record holds a slot
 * (0 ends the list) and a 32-bit value. The value is stored in the slot's word of
 * unk_2011EA0 and event flag (0x16F1 + slot - 1) is set.
 *
 * Returns the word size used for the slot offset if at least one record was saved;
 * an empty list returns the value passed in unchanged. */
u32 save_groundman_minigame_data(u32 word_size) {
    call_reqBBS_setFlag_e17b0f7_8140A00_saveGroundmanMinigameData();
    call_SetEventFlagFromImmediate_saveGroundmanMinigameData(GROUNDMAN_SAVED_FLAG_HIGH, GROUNDMAN_SAVED_FLAG_LOW);

    /* The map index selects this map's record list from the pointer table. */
    u32 map_index = call_GetGroundmanMinigameMapIndex_saveGroundmanMinigameData();

    const GroundmanSaveRecord *record = off_8143D0C[map_index];

    for (; record->Slot != 0; record++) {
        u32 slot = record->Slot;

        word_size = GROUNDMAN_SLOT_WORD_SIZE;

        unk_2011EA0[slot] = record->Value;
        /* The slot is read again after the value is stored. */
        call_SetEventFlag_saveGroundmanMinigameData(GROUNDMAN_SAVE_FLAG_BASE + record->Slot - 1);
    }

    return word_size;
}

Next saveGroundmanMinigameData(void) {
    R2 = save_groundman_minigame_data(R2);
    RETURN_TO_CALLER();
}

/* ── clearGroundmanMinigameState ── */
BbsClearResult bbs_clear_request_flag(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_clearGroundmanMinigameState(void) {
    return find_groundman_minigame_map_index();
}

EventFlagByte story_flag_clear(u32 flag);

/* Groundman minigame: clear the event flags and per-slot state for the current map.
 * The map table has one pointer per map index, each to a list of entries.
 * An entry's first byte is a slot number (0 ends the list). For each slot its word
 * in unk_2011EA0 is zeroed and event flag GROUNDMAN_FLAG_BASE + slot - 1 is cleared. */
enum {
    EVENT_1BB_HIGH = 1, /* event flag 0x1BB, as two bytes */
    EVENT_1BB_LOW = 0xBB,
    GROUNDMAN_FLAG_BASE = 0x16F1,
    SLOT_STATE_SIZE = 4 /* bytes per slot in unk_2011EA0 */
};

/* layout as this function uses it */
typedef struct {
    u8 Slot;
    u8 pad_01[7];
} GroundmanSlotEntry;

static u32 clear_groundman_minigame_state(u32 slot_size) {
    u32 result;
    const GroundmanSlotEntry *entry;
    u32 map_index;

    bbs_clear_request_flag();
    story_flag_clear_from_immediate(EVENT_1BB_HIGH, EVENT_1BB_LOW);
    result = slot_size;

    map_index = call_GetGroundmanMinigameMapIndex_clearGroundmanMinigameState();
    entry = (const GroundmanSlotEntry *)off_8143D0C[map_index];

    while (entry->Slot != 0) {
        unk_2011EA0[entry->Slot] = 0;
        story_flag_clear(GROUNDMAN_FLAG_BASE + entry->Slot - 1);

        result = SLOT_STATE_SIZE;
        entry++;
    }
    return result;
}

/* clearGroundmanMinigameState (0x08143CC8): returns 0 with Z set. */
Next clearGroundmanMinigameState(void) {
    u32 out = clear_groundman_minigame_state(R2);
    R2 = out;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── countSetEventFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_struct2001010_field10(void);
/* generated wrapper: get_eStruct2001010Field10 calls its typed function read_struct2001010_field10 directly (C values, no guest registers) */
static inline u32 call_get_eStruct2001010Field10(void) {
    return read_struct2001010_field10();
}

EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

EventFlagByte story_flag_test(u32 flag);
typedef struct {
    u32 value;
    bool z;
} call_TestEventFlag_result_countSetEventFlags;
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline call_TestEventFlag_result_countSetEventFlags call_TestEventFlag_countSetEventFlags(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (call_TestEventFlag_result_countSetEventFlags){result.address, (result.value & result.mask) == 0};
}

/* Counts how many of the entries in the groundman minigame table have their event flag set.
 * count: number of set flags (returned in R0).
 * second_count: the second entry count (returned in R1).
 * last_flag_value: value returned by the last TestEventFlag call, or the initial value
 *   if the loop never ran (returned in R3).
 * passthrough_a / passthrough_b: returned unchanged, since the original restores them
 *   to their entry values (R5 and R7). */

CountSetEventFlagsResult count_set_event_flags_countSetEventFlags(u32 initial_value, ObjectHeader *passthrough_a,
                                                                  u32 passthrough_b) {
    CountSetEventFlagsResult res;
    u32 total_entries = call_get_eStruct2001010Field10();
    u32 set_count = 0;
    u32 last_flag_value = initial_value;

    /* Signed comparison, as the original's blt does. */
    for (s32 index = 0; index < (s32)total_entries; index++) {
        u32 flag_id = call_groundmanMinigame_getEntryFlagPair_8143B5E(index);
        call_TestEventFlag_result_countSetEventFlags test = call_TestEventFlag_countSetEventFlags(flag_id);
        if (!test.z) { /* Z clear means the flag is set */
            set_count++;
        }
        last_flag_value = test.value;
    }

    res.count = set_count;
    res.second_count = call_get_eStruct2001010Field10();
    res.last_flag_value = last_flag_value;
    res.passthrough_a = passthrough_a;
    res.passthrough_b = passthrough_b;
    return res;
}

/* countSetEventFlags (0x08143D4C): lr = return address.
 * Returns R0 = count, R1 = second entry count, R3/R5/R7 as described above. */
Next countSetEventFlags(void) {
    CountSetEventFlagsResult res = count_set_event_flags_countSetEventFlags(R3, G(ObjectHeader, R5), R7);
    R0 = res.count;
    R1 = res.second_count;
    R3 = res.last_flag_value;
    R5 = (u32)(uintptr_t)res.passthrough_a;
    R7 = res.passthrough_b;
    RETURN_TO_CALLER();
}

/* ── groundmanMinigamePosToGridIndex ── */
/* Grid constants for the Groundman minigame. */
enum {
    GRID_CELL_CENTER = 0x80, /* half a 32-unit cell, added to both axes */
    GRID_ROW_STRIDE = 0x100, /* flat index step from one row to the next */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GroundmanGridOffsets get_groundman_grid_offsets(void);
typedef struct {
    u32 offset_x;
    u32 offset_y;
} call_GetGroundmanMinigameGridOffsetsForMap_result;
/* generated wrapper: GetGroundmanMinigameGridOffsetsForMap calls its typed function get_groundman_grid_offsets directly (C values, no guest registers) */
static inline call_GetGroundmanMinigameGridOffsetsForMap_result call_GetGroundmanMinigameGridOffsetsForMap(void) {
    GroundmanGridOffsets result = get_groundman_grid_offsets();
    return (call_GetGroundmanMinigameGridOffsetsForMap_result){result.first, result.second};
}

/* Converts a minigame position (x, y in 16.16 fixed point) to a grid index.
 * The map's grid origin offsets each axis, then the value is scaled to 32-unit
 * grid cells and centred by GRID_CELL_CENTER. The result packs as column + row * GRID_ROW_STRIDE. */
u32 groundman_minigame_pos_to_grid_index(u32 pos_x, u32 pos_y) {
    call_GetGroundmanMinigameGridOffsetsForMap_result origin = call_GetGroundmanMinigameGridOffsetsForMap();

    s32 col = ((s32)origin.offset_x + ((s32)pos_x >> 16)) >> 5;
    s32 row = ((s32)origin.offset_y + ((s32)pos_y >> 16)) >> 5;

    col += GRID_CELL_CENTER;
    row += GRID_CELL_CENTER;

    return col + row * GRID_ROW_STRIDE;
}

/* groundmanMinigamePosToGridIndex(r0 = pos x, r1 = pos y) -> r0 */
Next groundmanMinigamePosToGridIndex(void) {
    R0 = groundman_minigame_pos_to_grid_index(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetGroundmanMinigameGridOffsetsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex(void) {
    return find_groundman_minigame_map_index();
}

/* Signed grid offsets applied for the current GroundMan minigame map. */

/* Look up the current map's pair of signed bytes in the per-map offset table. */
GroundmanGridOffsets get_groundman_grid_offsets(void) {
    u32 map_index = call_GetGroundmanMinigameMapIndex();
    const Rec_GroundmanMinigameMapBasedGridOffsets *entry = &GroundmanMinigameMapBasedGridOffsets[map_index];
    GroundmanGridOffsets offsets;

    offsets.first = entry->unk_00;
    offsets.second = entry->unk_01;
    return offsets;
}

/* GetGroundmanMinigameGridOffsetsForMap() -> r0 = first offset, r1 = second offset */
Next GetGroundmanMinigameGridOffsetsForMap(void) {
    GroundmanGridOffsets offsets = get_groundman_grid_offsets();
    R0 = offsets.first;
    R1 = offsets.second;
    RETURN_TO_CALLER();
}

/* ── ConvertGroundmanMinigameGridCoordsToMapCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GroundmanGridOffsets get_groundman_grid_offsets(void);
typedef struct {
    u32 offset_x;
    u32 offset_y;
} call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords;
/* generated wrapper: GetGroundmanMinigameGridOffsetsForMap calls its typed function get_groundman_grid_offsets directly (C values, no guest registers) */
static inline call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords
call_GetGroundmanMinigameGridOffsetsForMap_ConvertGroundmanMinigameGridCoordsToMapCoords(void) {
    GroundmanGridOffsets result = get_groundman_grid_offsets();
    return (call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords){
        result.first, result.second};
}

/* A packed grid cell holds the column in the low byte and the row in the high byte. */
#define GROUNDMAN_CELL_STRIDE 256  /* packed cell: column + row * stride */
#define GROUNDMAN_CELL_CENTRE 0x80 /* grid cell index of the grid centre */
#define MAP_COORD_BIAS        0x10 /* added to each axis after the grid offset is removed */

/* Converts a packed groundman minigame grid cell to map coordinates.
 * The cell arrives as one word: BIOS Div by 256 gives the column (remainder)
 * and the row (quotient). Each is centred on the grid middle, scaled by 32,
 * shifted by this map's grid offset, biased, and placed in the upper halfword. */

MapCoords convert_groundman_grid_to_map(u32 packed_cell) {
    s32 cell_column = (s32)packed_cell % GROUNDMAN_CELL_STRIDE;
    s32 cell_row = (s32)packed_cell / GROUNDMAN_CELL_STRIDE;

    /* Centre on the grid middle and scale by 32. */
    u32 scaled_x = (cell_column - GROUNDMAN_CELL_CENTRE) << 5;
    u32 scaled_y = (cell_row - GROUNDMAN_CELL_CENTRE) << 5;

    /* Subtract this map's grid offset, add the bias, and place in the upper halfword. */
    call_GetGroundmanMinigameGridOffsetsForMap_result_ConvertGroundmanMinigameGridCoordsToMapCoords grid_offsets =
        call_GetGroundmanMinigameGridOffsetsForMap_ConvertGroundmanMinigameGridCoordsToMapCoords();
    MapCoords out;
    out.x = ((scaled_x - grid_offsets.offset_x) + MAP_COORD_BIAS) << 16;
    out.y = ((scaled_y - grid_offsets.offset_y) + MAP_COORD_BIAS) << 16;
    return out;
}

/* ConvertGroundmanMinigameGridCoordsToMapCoords(packed cell) -> map x, map y; third output is 0 */
Next ConvertGroundmanMinigameGridCoordsToMapCoords(void) {
    MapCoords coords = convert_groundman_grid_to_map(R0);
    R0 = coords.x;
    R1 = coords.y;
    R2 = 0;
    RETURN_TO_CALLER();
}

/* ── ow_groundmanMinigameGetFacingGridCell_8143DEA ── */
u32 groundman_player_grid_index(void);
PackedStep step_packed_coords(u32 packed, u32 direction, u32 distance);
OWPlayerCoords read_ow_player_coords(void);
MapCoords convert_groundman_grid_to_map(u32 packed_cell);
u32 hypot_fixed12(s32 x, s32 y);

u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_sub_8143DEA(void) {
    return get_ow_player_facing_direction();
}

/* ow_groundmanMinigameGetFacingGridCell_8143DEA: pick the tile next to the player's grid cell that lies closest to the
 * player object. Returns the chosen packed tile index.
 *
 *   inputs:  the toolkit (implicit)
 *   outputs: the chosen tile
 *
 * Facing values are 3-bit. Odd values are the four cardinal directions, which step
 * straight ahead. Even values are diagonals, which compare the two neighbouring
 * directions and keep the one nearer the object. */

#define DIR_MASK         7u
#define DIR_CARDINAL_BIT 1u

/* The chosen tile, and the scaled offset left over from the last step or distance calculation. */

/* Distance from the object to a tile, with the whole-number Y offset that went into it. */
typedef struct {
    s32 distance;
    s32 scaledDeltaY;
} TileDistance;

/* Distance from the object at (objX, objY) to the map position of 'tile'. */
static TileDistance tile_distance_from_object(u32 tile, u32 objX, u32 objY) {
    MapCoords map = convert_groundman_grid_to_map(tile);
    s32 deltaY = map.y - objY;
    return (TileDistance){hypot_fixed12(map.x - objX, deltaY), deltaY >> 12};
}

/* Choose the tile the player should move toward. */
FacingTile pick_facing_tile(void) {
    u32 playerTile = groundman_player_grid_index();
    u32 facing = call_GetOWPlayerFacingDirection_sub_8143DEA();

    /* Cardinal facing: the target is the tile straight ahead. */
    if (facing & DIR_CARDINAL_BIT) {
        PackedStep ahead = step_packed_coords(playerTile, facing, 1);
        return (FacingTile){ahead.packed, ahead.dx_scaled};
    }

    /* Diagonal facing: candidates are the tiles one direction to either side. */
    u32 leftDir = (facing - 1) & DIR_MASK;
    u32 rightDir = (facing + 1) & DIR_MASK;
    u32 leftTile = step_packed_coords(playerTile, leftDir, 1).packed;
    u32 rightTile = step_packed_coords(playerTile, rightDir, 1).packed;

    /* Keep the candidate closer to the object; ties go to the right-hand tile. */
    OWPlayerCoords obj = read_ow_player_coords();
    TileDistance left = tile_distance_from_object(leftTile, obj.x, obj.y);
    TileDistance right = tile_distance_from_object(rightTile, obj.x, obj.y);

    if (right.distance <= left.distance) {
        return (FacingTile){rightTile, right.scaledDeltaY};
    }
    return (FacingTile){leftTile, right.scaledDeltaY};
}

u32 pick_tile_toward_object(void) {
    return pick_facing_tile().tile;
}

Next ow_groundmanMinigameGetFacingGridCell_8143DEA(void) {
    FacingTile chosen = pick_facing_tile();
    R0 = chosen.tile;
    R2 = chosen.scaledOffset;
    RETURN_TO_CALLER();
}

/* ── grid_stepPackedTileCoordsInDirection ── */
/* Packed tile coordinates: column in the low byte, row from bit 8 up.
 * Direction table at A_byte_8143E94: signed (dx, dy) byte pairs, two per direction. */

/* Result of stepping packed coordinates. dx_scaled is the x offset that the original
 * leaves in r2 (dx * distance). */

/* Move packed tile coordinates by distance steps in a direction.
 * Adds the scaled offsets to the column and row without clamping, as the original does. */
PackedStep step_packed_coords(u32 packed, u32 direction, u32 distance) {
    const Rec_byte_8143E94 *entry = &byte_8143E94[direction];
    s32 dx = entry->unk_00;
    s32 dy = entry->unk_01;

    u32 column = packed & 0xFF;
    u32 row = packed >> 8;

    PackedStep step;
    step.dx_scaled = dx * distance;
    column = column + step.dx_scaled;
    row = row + dy * distance;
    step.packed = column | (row << 8);
    return step;
}

/* grid_stepPackedTileCoordsInDirection(r0 = packed coords, r1 = direction, r2 = distance)
 * -> r0 = stepped packed coords, r2 = dx * distance. r4-r7 are preserved. */
Next grid_stepPackedTileCoordsInDirection(void) {
    PackedStep step = step_packed_coords(R0, R1, R2);
    R0 = step.packed;
    R2 = step.dx_scaled;
    RETURN_TO_CALLER();
}

/* ── groundmanMinigameGetPlayerGridIndex ── */
OWPlayerCoords read_ow_player_coords(void);
u32 groundman_minigame_pos_to_grid_index(u32 pos_x, u32 pos_y);

/* Grid cell of the GroundMan minigame that the overworld player is standing on,
 * along with the player's height, which the lookup does not use. */
GroundmanPlayerCell groundman_find_player_cell(void) {
    OWPlayerCoords coords = read_ow_player_coords();
    GroundmanPlayerCell cell;

    /* the player's X and Y on the ground plane */
    cell.grid_index = groundman_minigame_pos_to_grid_index(coords.x, coords.y);
    cell.player_z = coords.z;
    return cell;
}

u32 groundman_player_grid_index(void) {
    return groundman_find_player_cell().grid_index;
}

/* groundmanMinigameGetPlayerGridIndex() -> r0 = grid index, r2 = player Z
 * r5 and r7 are untouched. */
Next groundmanMinigameGetPlayerGridIndex(void) {
    GroundmanPlayerCell cell = groundman_find_player_cell();
    R0 = cell.grid_index;
    R2 = cell.player_z;
    RETURN_TO_CALLER();
}

/* ── groundmanMinigameGridDirBetween ── */
MapCoords convert_groundman_grid_to_map(u32 packed_cell);
AngleResult calc_angle(u32 first, u32 second);

/* Angle arithmetic: the angle is a byte over a full turn, so one sixteenth
 * of a turn is 16 units. The bias rounds to the nearest sixteenth. */
enum {
    ANGLE_ROUNDING_BIAS = 0x10,
    SIXTEENTH_TURN_MASK = 0xF,
    DIRECTION_MASK = 7,
};

/* groundmanMinigameGridDirBetween: 08143EB0-08143EDC THUMB
 * Direction index (0..7) from one groundman minigame grid cell to another.
 * Both cells are converted to map coordinates, the offset between them is
 * turned into an angle, and the angle is quantized to one of eight directions. */
GroundmanGridDirection groundman_grid_dir_between(u32 from_cell, u32 to_cell) {
    MapCoords from = convert_groundman_grid_to_map(from_cell);
    MapCoords to = convert_groundman_grid_to_map(to_cell);

    /* Offset from the first cell to the second, in map units (y axis is flipped). */
    u32 dx = to.x - from.x;
    u32 dy = from.y - to.y;
    AngleResult heading = calc_angle(dx, dy);

    /* Round the angle to the nearest 16th of a turn, then pick one of 8 sectors. */
    u32 sector = ((heading.angle + ANGLE_ROUNDING_BIAS) >> 4) & SIXTEENTH_TURN_MASK;
    sector = (sector >> 1) - 1;

    return (GroundmanGridDirection){sector & DIRECTION_MASK, heading.first_hi};
}

/* Thin adapter: r0 = from cell, r1 = to cell -> r0 = direction, r2 = high halfword of the x offset. */
Next groundmanMinigameGridDirBetween(void) {
    GroundmanGridDirection result = groundman_grid_dir_between(R0, R1);
    R0 = result.direction;
    R2 = result.dx_hi;
    RETURN_TO_CALLER();
}

/* ── groundmanMinigameFindActiveEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_groundmanMinigameFindActiveEntry(void) {
    return find_groundman_minigame_map_index();
}

EntryFlagPair groundman_entry_flag_pair(u32 add_value);
/* generated wrapper: groundmanMinigame_getEntryFlagPair_8143B5E calls its typed function groundman_entry_flag_pair directly (C values, no guest registers) */
static inline u32 call_groundmanMinigame_getEntryFlagPair_8143B5E_groundmanMinigameFindActiveEntry(u32 add_value) {
    return groundman_entry_flag_pair(add_value).first;
}

EventFlagByte story_flag_test(u32 flag);

/* groundmanMinigameFindActiveEntry (08143EDC): search the current map's entry list for
 * an entry whose target matches `target` and whose event flag is not yet set.
 * Gives found = 1 and the list index on a match, else found = 0 and index 0xFF. */

enum { GROUNDMAN_ENTRY_LIST_END = 0xFF, GROUNDMAN_ENTRY_NOT_FOUND = 0xFF };

/* Also reports the address of the last event flag byte tested, which stays as passed in if none was. */
FindActiveEntryResult search_entry_list(u32 target, u32 *flag_address) {
    /* The map index selects the current map's list. */
    u32 map_index = call_GetGroundmanMinigameMapIndex_groundmanMinigameFindActiveEntry();

    const GroundmanMinigameEntry *entry = off_8143804[map_index];

    for (u32 index = 0; entry->list_marker != GROUNDMAN_ENTRY_LIST_END; index++, entry++) {
        /* Each entry's event flag comes from the pair lookup for this index. */
        u32 flag = call_groundmanMinigame_getEntryFlagPair_8143B5E_groundmanMinigameFindActiveEntry(index);
        EventFlagByte flag_byte = story_flag_test(flag);
        *flag_address = flag_byte.address;

        if ((flag_byte.value & flag_byte.mask) == 0 && entry->target == target) {
            FindActiveEntryResult found = {1, index};
            return found;
        }
    }

    FindActiveEntryResult not_found = {0, GROUNDMAN_ENTRY_NOT_FOUND};
    return not_found;
}

FindActiveEntryResult find_active_entry(u32 target) {
    u32 flag_address = 0;
    return search_entry_list(target, &flag_address);
}

Next groundmanMinigameFindActiveEntry(void) {
    u32 flag_address = R3;
    FindActiveEntryResult result = search_entry_list(R0, &flag_address);
    R0 = result.found;
    R1 = result.entry_index;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_emptyStub_8143F1C ── */
/* Empty stub: does nothing in game terms. */
void sub_8143F1C_stub(void) {
}

/* battle_emptyStub_8143F1C() */
Next battle_emptyStub_8143F1C(void) {
    sub_8143F1C_stub();
    RETURN_TO_CALLER();
}

/* ── e_resetEffectStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MinigameEffectResult init_minigame_effect(u32 effect_arg);
/* generated wrapper: initMinigameEffect_8003a64 calls its typed function init_minigame_effect directly (C values, no guest registers) */
static inline void call_initMinigameEffect_8003a64(u32 effect_arg) {
    init_minigame_effect(effect_arg);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_e_resetEffectStruct(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    EFFECT_RESET_EFFECT_ID = 5,    /* minigame effect started by the reset */
    EFFECT_STRUCT_WORK_OFFSET = 8, /* start of the work area in eStruct2001010 */
    EFFECT_STRUCT_WORK_SIZE = 0x40
};

/* Reset the effect struct: set up minigame effect 5, then clear the struct's work area. */
void reset_effect_struct(void) {
    call_initMinigameEffect_8003a64(EFFECT_RESET_EFFECT_ID);
    call_ZeroFillByWord_e_resetEffectStruct(A_eStruct2001010 + EFFECT_STRUCT_WORK_OFFSET, EFFECT_STRUCT_WORK_SIZE);
}

/* e_resetEffectStruct() */
Next e_resetEffectStruct(void) {
    /* initMinigameEffect overwrites r4, r6 and r7, which this function's callers expect to keep */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    reset_effect_struct();
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_setCutsceneActive ── */
/* Shared body at 08143F3E: stores the cutscene-active byte at eStruct2001010 + 9
 * (byte_2001019). Returns 0, as the original leaves r0 = 0 on exit. */
static u32 write_cutscene_active(u8 active) {
    eStruct2001010.Unk_09 = active;
    return 0;
}

/* Head of e_setCutsceneActive (08143F38): marks the cutscene active (r0 = 1), then runs the shared body. */
u32 set_cutscene_active_head(void) {
    return write_cutscene_active(1);
}

/* call_8143F3C: the entry at 08143F3C does `mov r0, #0` before the shared body,
 * so the stored value is always 0 whatever the caller left in r0. */
static u32 call_cutscene_active_clear(void) {
    return write_cutscene_active(0);
}

/* e_setCutsceneActive: outputs r0 = 0 and nz from that result (Z set, N clear). */
Next e_setCutsceneActive(void) {
    R0 = set_cutscene_active_head();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* call_8143F3C: enters at the shared body; r0 is overwritten with 0 first. */
Next call_8143F3C(void) {
    R0 = call_cutscene_active_clear();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── setByte2001018_8143F48 ── */
/* Store the low byte of value into the 8-bit game variable byte_2001018
 * (eStruct2001010 + 0x8). */
static void set_byte_2001018(u8 value) {
    byte_2001018 = value;
}

/* setByte2001018_8143F48(r0 = value): store r0 (low byte) to byte_2001018. Registers are preserved. */
Next setByte2001018_8143F48(void) {
    set_byte_2001018((u8)R0);
    RETURN_TO_CALLER();
}

/* ── ow_groundmanStoreStateWord_8143F58 ── */
/* Store the groundman minigame state word in the shared eStruct2001010 block. */
void store_groundman_state_word(u32 state_word) {
    eStruct2001010.Unk_10 = state_word;
}

/* ow_groundmanStoreStateWord_8143F58(value); the caller's saved registers are left unchanged. */
Next ow_groundmanStoreStateWord_8143F58(void) {
    store_groundman_state_word(R0);
    RETURN_TO_CALLER();
}

/* ── get_eStruct2001010Field10 ── */
/* Return the word at offset 0x10 of eStruct2001010. */
u32 read_struct2001010_field10(void) {
    return dword_2001020;
}

/* get_eStruct2001010Field10() -> r0 (r6 passes through unchanged) */
Next get_eStruct2001010Field10(void) {
    R0 = read_struct2001010_field10();
    RETURN_TO_CALLER();
}

/* ── e_setFieldC ── */
/* Set the 0/1 enable word at offset 0xC of the global struct at 0x2001010. */
void set_struct2001010_enable(u32 enable) {
    dword_200101C.unk_00 = enable; /* no struct member known for offset 0xC of eStruct2001010 */
}

/* e_setFieldC(r0 = enable value)
 * r4 and r5 are left as the caller had them, so there is nothing to write back. */
Next e_setFieldC(void) {
    set_struct2001010_enable(R0);
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getWordC_8143F72 ── */
/* The word at eStruct2001010 + 0xC (dword_200101C): the minigame flag word. it needs a member added to
 * the header by tools/ptr_pass.py. */
u32 get_minigame_flag_word(void) {
    return dword_200101C.unk_00; /* Minigame state flag word */
}

/* groundmanMinigame_getWordC_8143F72() -> the flag word, Z set when it is zero.
 * r4 and r5 are left as the caller had them. */
Next groundmanMinigame_getWordC_8143F72(void) {
    R0 = get_minigame_flag_word();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_decrementCountdown ── */
/* Tick down the countdown at eStruct2001010+0xC by one, stopping at zero.
 * It only runs while the blocking byte of the owner structure is zero.
 * The owner is assumed to be a battle object: the offset name is a guess,
 * since this part does not show the owner's struct type. */
void decrement_countdown(BattleObject *owner) {
    Rec_dword_200101C *countdownAddr = &dword_200101C;
    s32 remaining;

    if (owner->CurAction != 0) {
        return;
    }

    /* Signed test: zero and negative values are left untouched. */
    remaining = countdownAddr->unk_00;
    if (remaining > 0) {
        countdownAddr->unk_00 = remaining - 1;
    }
}

/* e_decrementCountdown(r5 = owner structure) */
Next e_decrementCountdown(void) {
    decrement_countdown(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getCountdownScaled40_8143F90 ── */
u32 get_minigame_flag_word(void);
u32 groundman_countdown_start(void);

/* 40.0 in 16.16 fixed point */
#define COUNTDOWN_SCALE_FIXED (0x28 << 16)

/* BIOS Div: signed numerator / denominator, returns the quotient. */
/* Not static: other files call it directly. */
u32 bios_div(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Rescale the Groundman minigame countdown so that its starting value maps to
 * 40.0 (16.16 fixed point): (40 << 16) / start * remaining. */
u32 groundman_countdown_scaled_40(void) {
    u32 remaining = get_minigame_flag_word();
    u32 start = groundman_countdown_start();

    return bios_div(COUNTDOWN_SCALE_FIXED, start) * remaining;
}

/* Adapter: returns the scaled countdown. */
Next groundmanMinigame_getCountdownScaled40_8143F90(void) {
    R0 = groundman_countdown_scaled_40();
    RETURN_TO_CALLER();
}

/* ── e_resetStateFields ── */
/* Initial value of the state word at eStruct2001010 + 0x1C. */
#define STATE_FIELD_1C_INITIAL 0x2000

/* Reset three consecutive state words in eStruct2001010 (+0x14, +0x18, +0x1C). */
void reset_state_fields(void) {
    dword_2001024.unk_00 = 0;               /* no struct member: state word +0x14 */
    dword_2001028 = 0;                      /* no struct member: state word +0x18 */
    dword_200102C = STATE_FIELD_1C_INITIAL; /* no struct member: state word +0x1C */
}

/* e_resetStateFields() -> the saved registers are left unchanged */
Next e_resetStateFields(void) {
    reset_state_fields();
    RETURN_TO_CALLER();
}

/* ── e_bounceValue ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* e_bounceValue: 08143FC4-08144010 THUMB, bn6f asm37_1.s:4630.
 * Advances a 16.16 fixed-point position by its velocity, clamps it to 0..100.0,
 * and reverses the velocity when it hits either edge. */
#define SFX_BOUNCE 0x1B8    /* played when the position rests at zero */
#define BOUNCE_TOP 0x640000 /* 100.0 in 16.16 */

BounceResult bounce_value(u32 sound_param, u32 limit) {
    u32 pos, vel, accel, next, new_pos, new_vel, reversed;
    BounceResult out;

    /* Play the bounce sound when the position is at rest at zero. */
    if (dword_2001024.unk_00 == 0) {
        play_sound_effect(SFX_BOUNCE, sound_param);
    }

    pos = dword_2001024.unk_00;
    vel = dword_2001028;
    accel = dword_200102C;
    next = pos + vel;
    new_vel = vel + accel;

    if ((s32)next < 0) {
        /* Below zero: clamp to 0 and reverse the velocity.
         * The flags come from adding the acceleration to the reversed velocity. */
        new_pos = 0;
        reversed = 0u - new_vel;
        new_vel = reversed + accel;
        out.flag_a = reversed;
        out.flag_b = accel;
    } else {
        limit = BOUNCE_TOP;
        if ((s32)next < BOUNCE_TOP) {
            /* Inside the range: the flags come from comparing with the top,
             * expressed as adding its negation. */
            new_pos = next;
            out.flag_a = next;
            out.flag_b = 0u - BOUNCE_TOP;
        } else {
            /* At or above the top: clamp to the top and reverse the velocity. */
            new_pos = BOUNCE_TOP;
            reversed = 0u - new_vel;
            new_vel = reversed + accel;
            out.flag_a = reversed;
            out.flag_b = accel;
        }
    }

    dword_2001024.unk_00 = new_pos;
    dword_2001028 = new_vel;
    dword_200102C = accel;

    out.velocity = new_vel;
    out.acceleration = accel;
    out.limit = limit;
    return out;
}

/* e_bounceValue(r2 = sound parameter, r3 = entry r3) -> r1 r2 r3, flags C V */
Next e_bounceValue(void) {
    BounceResult out = bounce_value(R2, R3);
    R1 = out.velocity, R2 = out.acceleration, R3 = out.limit;
    SET_FLAGS_ADD(out.flag_a, out.flag_b);
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_getGaugeLevel_8144010 ── */
/* Result of the level/threshold lookup: the clamped level, the index of the
 * first threshold it is below (4 if none), and that threshold byte. */

enum {
    GAUGE_LEVEL_MAX = 100,   /* the gauge value is clamped to 0..100 */
    FILL_LEVEL_MAX_INDEX = 4 /* index used when no threshold is above the gauge */
};

/* Read the signed gauge value (the halfword just after Unk_15 in the shared struct)
 * and clamp it to 0..100. Find the first of the threshold bytes that the gauge
 * is below. If there is none, the index is 4 and the threshold is the fifth byte. */
LevelLookup lookup_level_threshold(void) {
    LevelLookup found;
    /* the gauge halfword sits in the struct's padding; assemble it little-endian */
    s32 gaugeValue = (s16)(eStruct2001010.pad_16[0] | (eStruct2001010.pad_16[1] << 8));
    u32 fillIndex = 0;

    if (gaugeValue < 0) {
        gaugeValue = 0;
    } else if (gaugeValue > GAUGE_LEVEL_MAX) {
        gaugeValue = GAUGE_LEVEL_MAX;
    }

    /* Entries 0..3 are tested. If none is above the gauge, the index stops at 4. */
    /* Fill threshold table */
    while (fillIndex < FILL_LEVEL_MAX_INDEX && gaugeValue >= byte_8144040[fillIndex]) {
        fillIndex++;
    }

    found.level = gaugeValue;
    found.index = fillIndex;
    /* Fill threshold table */
    found.threshold = byte_8144040[fillIndex];
    return found;
}

/* groundmanMinigame_getGaugeLevel_8144010( -> r0 = level, r1 = index, r2 = threshold table).
 * The saved register is restored by the original's pop, so it is not written here. */
Next groundmanMinigame_getGaugeLevel_8144010(void) {
    LevelLookup found = lookup_level_threshold();
    R0 = found.level;
    R1 = found.index;
    R2 = A_byte_8144040;
    RETURN_TO_CALLER();
}

/* ── battle_initMultiEnemyAIAndTick ── */
u32 build_gauge_tiles(u32 saved_r5);

enum {
    /* actors given an AI chip-queue slot, and the slot each one gets */
    FIRST_ENEMY_ACTOR = 0xE,
    SECOND_ENEMY_ACTOR = 0xC,
    THIRD_ENEMY_ACTOR = 0xD,
    FIRST_ENEMY_SLOT = 0,
    SECOND_ENEMY_SLOT = 1,
    THIRD_ENEMY_SLOT = 2,
    GAUGE_AI_SLOT = 3,      /* the gauge is built while this AI slot is active */
    COUNTDOWN_SUBSYSTEM = 4 /* game subsystem in which the countdown ticks */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 groundman_minigame_skip_result(void);
/* generated wrapper: get_groundmanMinigameSkipCondition calls its typed function groundman_minigame_skip_result directly (C values, no guest registers) */
static inline bool call_get_groundmanMinigameSkipCondition(void) {
    u32 result = groundman_minigame_skip_result();
    return result == 0;
}

work_area_init_result do_work_area_init(void);
/* generated wrapper: initWorkArea5_80468BA calls its typed function do_work_area_init directly (C values, no guest registers) */
static inline void call_initWorkArea5_80468BA_battle_initMultiEnemyAIAndTick(void) {
    do_work_area_init();
}

AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(u32 owner, u32 index,
                                                                                                u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

void run_ai_dispatch(void);
/* generated wrapper: battle_callAIDispatch_8046818 calls its typed function run_ai_dispatch directly (C values, no guest registers) */
static inline void call_battle_callAIDispatch_8046818_battle_initMultiEnemyAIAndTick(void) {
    run_ai_dispatch();
}

u8 test_entity_state_flag(u32 entity_index);
/* generated wrapper: battle_testEntityStateFlag calls its typed function test_entity_state_flag directly (C values, no guest registers) */
static inline bool call_battle_testEntityStateFlag(u32 entity_index) {
    u8 result = test_entity_state_flag(entity_index);
    return result == 0;
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void decrement_countdown(BattleObject *owner_addr);
/* generated wrapper: e_decrementCountdown calls its typed function decrement_countdown directly (C values, no guest registers) */
static inline void call_e_decrementCountdown(BattleObject *owner_addr) {
    decrement_countdown(owner_addr);
}

void sub_8143F1C_stub(void);
/* generated wrapper: battle_emptyStub_8143F1C calls its typed function sub_8143F1C_stub directly (C values, no guest registers) */
static inline void call_sub_8143F1C(void) {
    sub_8143F1C_stub();
}

/* battle_initMultiEnemyAIAndTick (08144048-081440AE).
 * If the skip condition is clear, consume the pending init flag (byte_2001013) and
 * queue the three enemy AI chip slots. Then run the AI dispatch and sprite updates,
 * and decrement the countdown while the screen is not fading and the game is in
 * the countdown subsystem. The battle_emptyStub_8143F1C call always runs last. */
void run_multi_enemy_ai_tick(void) {
    bool run_tick = call_get_groundmanMinigameSkipCondition();
    if (run_tick) {

        /* byte_2001013: pending init flag, consumed once. */
        if (eStruct2001010.Unk_03 != 0) {
            eStruct2001010.Unk_03 = 0;
            call_initWorkArea5_80468BA_battle_initMultiEnemyAIAndTick();
            call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(FIRST_ENEMY_ACTOR,
                                                                                         FIRST_ENEMY_SLOT, 0);
            call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(SECOND_ENEMY_ACTOR,
                                                                                         SECOND_ENEMY_SLOT, 0);
            call_battleObject_initAIChipQueueSlot_80468C6_battle_initMultiEnemyAIAndTick(THIRD_ENEMY_ACTOR,
                                                                                         THIRD_ENEMY_SLOT, 0);
        }

        call_battle_callAIDispatch_8046818_battle_initMultiEnemyAIAndTick();
        battleObject_updateSpriteGfxForAll();

        if (!call_battle_testEntityStateFlag(GAUGE_AI_SLOT)) {
            build_gauge_tiles(A_eStruct2001010);
        }

        if (!call_IsScreenFadeActive()) {
            GameState *game_state = eToolkit.GameStatePtr;
            if (game_state->SubsystemIndex == COUNTDOWN_SUBSYSTEM) {
                call_e_decrementCountdown((BattleObject *)&eStruct2001010);
            }
        }
    }
    call_sub_8143F1C();
}

Next battle_initMultiEnemyAIAndTick(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    run_multi_enemy_ai_tick();
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── get_groundmanMinigameSkipCondition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline bool call_TestPETMenuDataFlag_get_groundmanMinigameSkipCondition(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return result.result == 0;
}

/* Values the callee returns that this routine does not use. */
u32 find_groundman_minigame_map_index(void);
/* generated wrapper: GetGroundmanMinigameMapIndex calls its typed function find_groundman_minigame_map_index directly (C values, no guest registers) */
static inline u32 call_GetGroundmanMinigameMapIndex_get_groundmanMinigameSkipCondition(void) {
    return find_groundman_minigame_map_index();
}

/* Values the callee returns that this routine does not use. */
GroundmanMapLookup lookup_groundman_minigame_map(void);
/* generated wrapper: get_groundmanMinigameMapId calls its typed function lookup_groundman_minigame_map directly (C values, no guest registers) */
static inline u32 call_get_groundmanMinigameMapId_get_groundmanMinigameSkipCondition(void) {
    return lookup_groundman_minigame_map().map_id;
}

/* Values the callee returns that this routine does not use. */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_get_groundmanMinigameSkipCondition(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* get_groundmanMinigameSkipCondition: 081440AE-081440D8 THUMB
 * Returns 0 when the groundman minigame should be skipped, else 1.
 * Skips only when the PET menu flag 1 is clear, a valid minigame map index
 * exists (not 0xFF), and that map's event flag is clear.
 * The original saves and restores its callee-saved registers, so the
 * caller's values are unchanged on return. */
#define GROUNDMAN_MAP_INDEX_NONE 0xFF /* map index: current map is not a minigame map */

u32 groundman_minigame_skip_result(void) {
    bool pet_flag = call_TestPETMenuDataFlag_get_groundmanMinigameSkipCondition(1);
    if (!pet_flag) {
        return 1;
    }

    u32 map_index = call_GetGroundmanMinigameMapIndex_get_groundmanMinigameSkipCondition();
    if (map_index == GROUNDMAN_MAP_INDEX_NONE) {
        return 1;
    }

    u32 map_id = call_get_groundmanMinigameMapId_get_groundmanMinigameSkipCondition();
    if (!call_TestEventFlag_get_groundmanMinigameSkipCondition(
            map_id)) { /* TestEventFlag: Z clear when the flag is set */
        return 1;
    }

    return 0;
}

/* Entry point: result 0 (skip) or 1 (don't skip); flags follow the result via MOV. */
Next get_groundmanMinigameSkipCondition(void) {
    R0 = groundman_minigame_skip_result();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
