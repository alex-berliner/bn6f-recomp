/*
 * overworld/player_trail_and_swarms.c
 * Spawns groups of map objects, and keeps the trail of the last player positions.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ow_spawnMapGroupObjects_8086F18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);
/* generated wrapper: SpawnOverworldMapObject calls its typed function spawn_overworld_map_object directly (C values, no guest registers) */
static inline void call_SpawnOverworldMapObject_sub_8086F18(u32 index, u32 x, u32 y, u32 z, u32 objectId) {
    spawn_overworld_map_object(index, x, y, z, objectId, false);
}

enum {
    DEFAULT_COUNT_ENTRY = 3,   /* count table entry used outside the Beast Out map group */
    MAP_GROUP_OBJECT_INDEX = 9 /* object index shared by all objects spawned here */
};

/* Spawn the overworld map objects for the current map group.
 * The number of objects comes from a small table, indexed by the map number
 * in the Beast Out map group and by a fixed entry everywhere else.
 * The count is also stored in the map-object state, then the objects are
 * spawned at the origin with object IDs 0..count-1. */
void spawn_map_objects(Rec_spawn_map_objects_objectState *objectState) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableIndex;
    u32 count;
    u32 i;

    if (gameState->MapGroup == MAP_GROUP_BEAST_OUT) {
        tableIndex = gameState->MapNumber;
    } else {
        tableIndex = DEFAULT_COUNT_ENTRY;
    }

    count = dword_8086F58[tableIndex];
    objectState->unk_0A = count;

    /* the original loop always spawns at least one object */
    i = 0;
    do {
        call_SpawnOverworldMapObject_sub_8086F18(MAP_GROUP_OBJECT_INDEX, 0, 0, 0, i);
        i++;
    } while ((s32)i < (s32)count);
}

/* ow_spawnMapGroupObjects_8086F18(r10 = toolkit pointer)
 * The map-object state is at a fixed address.
 * The original pushes and pops r4-r7, so they are restored on return. */
Next ow_spawnMapGroupObjects_8086F18(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    spawn_map_objects((Rec_spawn_map_objects_objectState *)areaStatePointer_8086D18);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── spawn_spawnObjectSwarm ── */
MapObjectSpawn spawn_overworld_map_object(u32 index, u32 x, u32 y, u32 z, u32 objectId, u32 overflowIn);

#define SWARM_OBJECT_TYPE  0x0A /* object type spawned for each swarm member */
#define SWARM_DEFAULT_SLOT 3    /* swarm-size table index used outside map group 0x81 */

/* Look up how many swarm objects this map needs, record that count in the
 * swarm state, then spawn the objects at (0,0,0) with object IDs 0..count-1.
 * Like the original do/while loop, at least one object is always spawned.
 * Returns the final index and count, which the loop compared last. */
SwarmSpawnResult spawn_object_swarm(void) {
    AreaStateRecord *swarm_state = areaStatePointer_8086D18;
    GameState *game_state = eToolkit.GameStatePtr;

    /* Map group 0x81 picks its table entry by map number;
     * every other map group uses the last entry. */
    u32 table_index = SWARM_DEFAULT_SLOT;
    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT) {
        table_index = game_state->MapNumber;
    }

    s32 swarm_size = dword_8086F9C[table_index];
    swarm_state->unk_0B = swarm_size;

    s32 index = 0;
    do {
        /* the incoming overflow flag is irrelevant: the loop compare sets the final flags */
        spawn_overworld_map_object(SWARM_OBJECT_TYPE, 0, 0, 0, index, 0);
        index++;
    } while (index < swarm_size);

    SwarmSpawnResult result = {index, swarm_size};
    return result;
}

/* spawn_spawnObjectSwarm(r10 = toolkit) -> r1-r3 = the zero spawn position;
 * C/V from the final index/count compare. */
Next spawn_spawnObjectSwarm(void) {
    SwarmSpawnResult result = spawn_object_swarm();
    R1 = R2 = R3 = 0;
    RETURN_TO_CALLER();
}

/* ── ow_testTableEventFlag_8086FA4 ── */
EventFlagByte story_flag_test(u32 flag);

enum {
    FALLBACK_FLAG_SLOT = 3, /* table slot used outside the Beast Out map group */
};

/* Event-flag ID table at byte_8086FD0: halfwords, indexed by a slot number. */

/* Picks a slot (the map number in the Beast Out map group, else the fallback slot),
 * looks up that slot's event flag and tests it. */
SlotFlagTest battle_slot_flag_is_set(void) {
    GameState *state = eToolkit.GameStatePtr;
    u32 slot;

    if (state->MapGroup == MAP_GROUP_BEAST_OUT) {
        slot = state->MapNumber;
    } else {
        slot = FALLBACK_FLAG_SLOT;
    }

    EventFlagByte flag = story_flag_test(byte_8086FD0[slot]);

    SlotFlagTest result = {0, flag.mask, flag.address};
    if (flag.value & flag.mask) {
        result.is_set = 1;
    }
    return result;
}

/* ow_testTableEventFlag_8086FA4() -> r0 = 1 if the slot's event flag is set, else 0; r1 and r3 as the flag test leaves them. */
Next ow_testTableEventFlag_8086FA4(void) {
    SlotFlagTest result = battle_slot_flag_is_set();
    R0 = result.is_set;
    R1 = result.flag_mask;
    R3 = result.flag_address;
    RETURN_TO_CALLER();
}

/* ── startScreen_runBeastCutscene_8086FD8 ── */
u32 reqBBS_81409F4_typed(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
u32 check_state_event_flag(const Rec_beast_cutscene_transition_state *state);
void queue_sfx_with_volume(u32 sfx_id, u32 request_arg);
void spawn_map_objects(Rec_spawn_map_objects_objectState *objectState);
SwarmSpawnResult spawn_object_swarm(void);
u32 start_cutscene_StartCutscene(u32 script, u32 param);

enum {
    /* BBS request codes in [first, end) pick a cutscene variant directly */
    BBS_VARIANT_FIRST = 0xB0,
    BBS_VARIANT_END = 0xC0,

    /* event flags, as the two halves the flag functions take */
    CUTSCENE_FLAG_HIGH = 0x05,
    GIGA_CUTSCENE_FLAG_LOW = 0xF1,
    BRANCH_CUTSCENE_FLAG_LOW = 0xF2,
    FIRST_REQUEST_FLAG_LOW = 0xF3,
    SECOND_REQUEST_FLAG_LOW = 0xF4,
    MAP_0_SEEN_FLAG_LOW = 0xE1,
    MAP_1_SEEN_FLAG_LOW = 0xE2,
    OTHER_MAP_SEEN_FLAG_LOW = 0xE3,
    OVERWORLD_FLAG_HIGH = 0x0F,
    OVERWORLD_SEEN_FLAG_LOW = 0xC0,

    /* entry points inside the cutscene script data */
    REQUEST_SCRIPT_OFFSET = 4,
    OVERWORLD_SCRIPT_OFFSET = 8,
    MAP_0_SCRIPT_OFFSET = 0x14,
    MAP_1_SCRIPT_OFFSET = 0x68,
    OTHER_MAP_SCRIPT_OFFSET = 0xBC,

    /* which event-flag request started the start-screen cutscene */
    SECOND_REQUEST = 2,

    BEAST_OUT_CLEANUP_SFX = 0x23
};

/* startScreen_runBeastCutscene_8086FD8: dispatches the Beast-cutscene transition.
 *
 * While the state's second byte is clear it routes by the BBS request value or
 * the priority-ordered event flags 5F1/5F3/5F4.  When that byte is set it checks
 * the "seen" event flag of the current map: if the flag is set it runs the
 * cleanup sequence, otherwise it sets the flag and starts the map's cutscene. */
void beast_cutscene_transition(Rec_beast_cutscene_transition_state *state, u32 cutscene_request) {
    if (state->unk_01 == 0) {
        u32 bbs = reqBBS_81409F4_typed();

        if (bbs >= BBS_VARIANT_FIRST && bbs < BBS_VARIANT_END) {
            /* a variant request: remember which one and pick its script */
            u32 variant = bbs - BBS_VARIANT_FIRST;
            state->unk_0C = variant;

            u32 script = A_beastStartScreenAltCutscene_8086D5C;
            if (check_state_event_flag(state) == 0) {
                EventFlagByte branch = story_flag_test_from_immediate(CUTSCENE_FLAG_HIGH, BRANCH_CUTSCENE_FLAG_LOW);
                if ((branch.value & branch.mask) != 0) {
                    script = A_beastStartScreenBranchCutscene_8086D74;
                }
            }
            start_cutscene_StartCutscene(script, variant);
            return;
        }

        /* any other request: event flags in priority order 5F1, 5F3, 5F4 */
        EventFlagByte giga = story_flag_test_from_immediate(CUTSCENE_FLAG_HIGH, GIGA_CUTSCENE_FLAG_LOW);
        if ((giga.value & giga.mask) != 0) {
            state->unk_09 = 1;
            start_cutscene_StartCutscene(A_beastGigaCutsceneScript_8086D2C + REQUEST_SCRIPT_OFFSET, giga.mask);
            return;
        }

        EventFlagByte first = story_flag_test_from_immediate(CUTSCENE_FLAG_HIGH, FIRST_REQUEST_FLAG_LOW);
        if ((first.value & first.mask) != 0) {
            state->unk_05 = 1;
            state->unk_07 = 1;
            state->unk_01 = 1;
            story_flag_clear_from_immediate(CUTSCENE_FLAG_HIGH, FIRST_REQUEST_FLAG_LOW);
            u32 param = story_flag_set_from_immediate(CUTSCENE_FLAG_HIGH, BRANCH_CUTSCENE_FLAG_LOW).mask;
            start_cutscene_StartCutscene(A_beastStartScreenCutscene_8086D1C + REQUEST_SCRIPT_OFFSET, param);
            return;
        }

        EventFlagByte second = story_flag_test_from_immediate(CUTSCENE_FLAG_HIGH, SECOND_REQUEST_FLAG_LOW);
        if ((second.value & second.mask) == 0) {
            return;
        }
        state->unk_05 = SECOND_REQUEST;
        state->unk_07 = SECOND_REQUEST;
        u32 param = story_flag_clear_from_immediate(CUTSCENE_FLAG_HIGH, SECOND_REQUEST_FLAG_LOW).mask;
        start_cutscene_StartCutscene(A_beastStartScreenCutscene_8086D1C + REQUEST_SCRIPT_OFFSET, param);
        return;
    }

    state->unk_01 = 0;

    GameState *game_state = eToolkit.GameStatePtr;
    u32 flag_high = CUTSCENE_FLAG_HIGH;
    u32 flag_low;
    u32 script;

    if (game_state->MapGroup == MAP_GROUP_OVERWORLD) {
        /* Green Town Foyer: event FC0 */
        flag_high = OVERWORLD_FLAG_HIGH;
        flag_low = OVERWORLD_SEEN_FLAG_LOW;
        script = A_beastBbsCutsceneScript_8086460 + OVERWORLD_SCRIPT_OFFSET;
    } else {
        u32 map_number = game_state->MapNumber;
        if (map_number == 0) {
            flag_low = MAP_0_SEEN_FLAG_LOW;
            script = A_beastBbsCutsceneScripts_8086340 + MAP_0_SCRIPT_OFFSET;
        } else if (map_number == 1) {
            flag_low = MAP_1_SEEN_FLAG_LOW;
            script = A_beastBbsCutsceneScripts_8086340 + MAP_1_SCRIPT_OFFSET;
        } else {
            flag_low = OTHER_MAP_SEEN_FLAG_LOW;
            script = A_beastBbsCutsceneScripts_8086340 + OTHER_MAP_SCRIPT_OFFSET;
        }
    }

    EventFlagByte seen = story_flag_test_from_immediate(flag_high, flag_low);
    if ((seen.value & seen.mask) == 0) {
        /* not seen yet: record it and play the cutscene */
        u32 param = story_flag_set_from_immediate(flag_high, flag_low).mask;
        start_cutscene_StartCutscene(script, param);
        return;
    }

    /* already seen: clean up and repopulate the map */
    if (eToolkit.GameStatePtr->MapGroup == MAP_GROUP_BEAST_OUT) {
        queue_sfx_with_volume(BEAST_OUT_CLEANUP_SFX, cutscene_request);
    }

    spawn_map_objects(((Rec_spawn_map_objects_objectState *)areaStatePointer_8086D18));
    spawn_object_swarm();
}

/* Thin adapter: transition state and the request argument of the cleanup sound.
 * The registers the original saves are put back after the call. */
Next startScreen_runBeastCutscene_8086FD8(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    beast_cutscene_transition(G(Rec_beast_cutscene_transition_state, R5), R2);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStartCutscene ── */
u32 start_cutscene_StartCutscene(u32 script, u32 param);

enum {
    HIGH_VALUE_MIN = 0x32,     /* compared values from here up are lowered before the match */
    HIGH_VALUE_REBASE = 0x28,  /* amount a high compared value is lowered by */
    SCRIPT_START_OFFSET = 0x20 /* where the cutscene script starts past its label */
};

/* Start the beast special-attack cutscene. Picks one of two scripts depending on
 * whether the object's selector byte matches its compared byte (lowered first when
 * it is in the high range). The selector is also the cutscene's parameter.
 * Returns the object's address. */
CutsceneSourceRecord *battle_beast_sp_start_cutscene(Rec_battle_beast_sp_start_cutscene_obj *obj) {
    u32 selector = obj->unk_0C;
    u32 compared = obj->unk_06;
    u32 script;

    if (compared >= HIGH_VALUE_MIN) {
        compared -= HIGH_VALUE_REBASE;
    }

    if (selector == compared) {
        script = A_byte_80868C8 + SCRIPT_START_OFFSET;
    } else {
        script = A_battleBeastSpCameraScript_8086678 + SCRIPT_START_OFFSET;
    }

    start_cutscene_StartCutscene(script, selector);
    return (CutsceneSourceRecord *)obj;
}

/* battle_beastSpStartCutscene(r5 = object pointer, r10 unchanged) -> r5 */
Next battle_beastSpStartCutscene(void) {
    R5 = (u32)(uintptr_t)battle_beast_sp_start_cutscene(G(Rec_battle_beast_sp_start_cutscene_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetCurActionPanelY_8087140 ── */
/* Return the panel Y coordinate of the current actor: toolkit -> game state ->
 * current object -> PanelY.
 * Note on the signature: other files call this with one u32 argument, so it is
 * kept, but it is not used. The toolkit is a global and is read directly.
 * Dropping the parameter would require updating those callers too. */
u8 ai_get_cur_action_panel_y(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    /* The field is named for the overworld player; this lookup treats the
     * object it points to as a battle object. */
    BattleObject *actor = (BattleObject *)game_state->OverworldPlayerObjectPtr;
    return actor->PanelY;
}

/* battle_aiGetCurActionPanelY_8087140() -> panel Y */
Next battle_aiGetCurActionPanelY_8087140(void) {
    R0 = ai_get_cur_action_panel_y();
    RETURN_TO_CALLER();
}

/* ── init_playerTrailCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords
call_ReadOWPlayerObjectCoords_init_playerTrailCoords(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords){result.x, result.y, result.z};
}

enum { TRAIL_ENTRY_COUNT = 10 };

/* layout as this function uses it: a 16-byte header, then the player's recent positions */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} PlayerTrailPoint;
typedef struct {
    u8 pad_00[0x10];
    PlayerTrailPoint points[TRAIL_ENTRY_COUNT];
} PlayerTrail;

/* Fill every entry of the player trail buffer with the player object's
 * current overworld coordinates (X, Y, Z), one axis at a time. */
void init_player_trail_coords(PlayerTrail *trail) {
    call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords pos =
        call_ReadOWPlayerObjectCoords_init_playerTrailCoords();
    u32 i;

    for (i = 0; i < TRAIL_ENTRY_COUNT; i++) {
        trail->points[i].x = pos.x;
    }
    for (i = 0; i < TRAIL_ENTRY_COUNT; i++) {
        trail->points[i].y = pos.y;
    }
    for (i = 0; i < TRAIL_ENTRY_COUNT; i++) {
        trail->points[i].z = pos.z;
    }
}

/* init_playerTrailCoords(r5 = trail buffer base); r4-r7 preserved */
Next init_playerTrailCoords(void) {
    init_player_trail_coords(G(PlayerTrail, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastSpRefreshAIDataFromBattleObject_8087184 ── */
enum { TRAIL_SLOTS = 10 };

OWPlayerCoords read_ow_player_coords(void);

/* Push the overworld player's current position into the trail. Each older
 * entry moves one slot toward the end and the oldest is dropped. Copying runs
 * from the last slot downward, so no source slot is overwritten before it is
 * read. Returns the Z position just recorded. */
static u32 push_player_position(PlayerTrailWork *work) {
    for (int slot = TRAIL_SLOTS - 1; slot != 0; slot--) {
        u32 x = work->trail[slot - 1].x;
        u32 y = work->trail[slot - 1].y;
        u32 z = work->trail[slot - 1].z;
        work->trail[slot].x = x;
        work->trail[slot].y = y;
        work->trail[slot].z = z;
    }

    /* Newest entry: where the player stands right now. */
    OWPlayerCoords coords = read_ow_player_coords();
    work->trail[0].x = coords.x;
    work->trail[0].y = coords.y;
    work->trail[0].z = coords.z;
    return coords.z;
}

void refresh_coord_history(PlayerTrailWork *object) {
    push_player_position(object);
}

/* battle_beastSpRefreshAIDataFromBattleObject_8087184(r5 = trail work area)
 * r2 is left holding the player's Z position; r5 is unchanged. */
Next battle_beastSpRefreshAIDataFromBattleObject_8087184(void) {
    R2 = push_player_position(G(PlayerTrailWork, R5));
    RETURN_TO_CALLER();
}

/* ── npc_checkStateEventFlag_80871C0 ── */
EventFlagByte story_flag_test(u32 flag);

/* Test the story flag that belongs to the NPC's current state: the state index
 * selects a flag id from npcStateEventFlagTable. Returns the flag's bit within
 * its byte, which is nonzero when the flag is set. */
u32 check_state_event_flag(const Rec_beast_cutscene_transition_state *state) {
    EventFlagByte flag = story_flag_test(npcStateEventFlagTable[state->unk_0C]);
    return flag.value & flag.mask;
}

Next npc_checkStateEventFlag_80871C0(void) {
    u32 flag_bit = check_state_event_flag(G(Rec_beast_cutscene_transition_state, R5));
    SET_FLAGS_NZ(flag_bit);
    RETURN_TO_CALLER();
}

/* ── sub_80871F4 ── */
/* Copies a 9-byte header and a 33-word block from the source record into the
 * beast start-screen cutscene state. Returns the loop cursors, the state's address
 * and the word count, which the original leaves for its caller. */

enum {
    CUTSCENE_HEADER_BYTES = 9,
    CUTSCENE_BLOCK_WORDS = 0x21,
    CUTSCENE_BLOCK_SRC = 0x10, /* offset of the block in the source record */
    CUTSCENE_BLOCK_DST = 0x5C  /* offset of the block in the cutscene state */
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[0x5];
    u8 header[CUTSCENE_HEADER_BYTES]; /* 0x05 */
    u8 pad_0E[0x2];
    u32 block[CUTSCENE_BLOCK_WORDS]; /* 0x10 */
} BeastCutsceneSource;

/* layout as this function uses it */
typedef struct {
    u8 unk_00;
    u8 header[CUTSCENE_HEADER_BYTES]; /* 0x01 */
    u8 pad_0A[0x52];
    u32 block[CUTSCENE_BLOCK_WORDS]; /* 0x5C */
} BeastCutsceneState;

CutsceneCopyResult copy_cutscene_state(CutsceneSourceRecord *record) {
    CutsceneCopyResult result;
    const BeastCutsceneSource *source = (const BeastCutsceneSource *)record;
    /* The word after the area state pointer points to the cutscene state. */
    BeastCutsceneState *state = (BeastCutsceneState *)(&areaStatePointer_8086D18)[1];
    u32 i;

    for (i = 0; i < CUTSCENE_HEADER_BYTES; i++) {
        state->header[i] = source->header[i];
    }

    for (i = 0; i < CUTSCENE_BLOCK_WORDS; i++) {
        state->block[i] = source->block[i];
    }

    /* byte offsets just past the copied block on each side */
    result.srcOffset = CUTSCENE_BLOCK_SRC + sizeof(source->block);
    result.dstOffset = CUTSCENE_BLOCK_DST + sizeof(state->block);
    result.base = (uintptr_t)state;
    result.wordCount = CUTSCENE_BLOCK_WORDS;
    return result;
}

/* sub_80871F4(r5 = record) -> r1 r2 r3 r4 */
Next sub_80871F4(void) {
    CutsceneCopyResult copy = copy_cutscene_state(G(CutsceneSourceRecord, R5));
    R1 = copy.srcOffset;
    R2 = copy.dstOffset;
    R3 = copy.base;
    R4 = copy.wordCount;
    RETURN_TO_CALLER();
}

/* ── init_copyPlayerTrailFromSave ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

enum { TRAIL_HEADER_BYTES = 9, TRAIL_WORDS = 33 };

/* Active player trail buffer, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x5];
    u8 header[TRAIL_HEADER_BYTES];
    u8 pad_0E[0x2];
    u32 words[TRAIL_WORDS];
} ActivePlayerTrail;

/* Copies the player trail from the save state into the active trail buffer, then
 * sets the trail-copied event flag. Returns the size of the saved record, which
 * is the save-state offset just past the last copied word. */
u32 copy_player_trail_from_save(ActivePlayerTrail *trail) {

    SavedPlayerTrail *save = beastStartScreenCutscene_8086D1C;
    u32 i;

    for (i = 0; i < TRAIL_HEADER_BYTES; i++) {
        trail->header[i] = save->header[i];
    }

    for (i = 0; i < TRAIL_WORDS; i++) {
        trail->words[i] = save->words[i];
    }

    call_reqBBS_setFlag_e17b0f7_8140A00();
    return sizeof(SavedPlayerTrail);
}

/* init_copyPlayerTrailFromSave(r5 = trail buffer) -> r2.
 * r4 and r7 are restored by the original's pop, so they keep their entry values. */
Next init_copyPlayerTrailFromSave(void) {
    R2 = copy_player_trail_from_save(G(ActivePlayerTrail, R5));
    RETURN_TO_CALLER();
}
