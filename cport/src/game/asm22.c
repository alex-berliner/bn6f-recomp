/*
 * asm22.c: readable functions of bn6f asm22.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── ow_spawnMapGroupObjects_8086F18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6; } call_SpawnOverworldMapObject_result_sub_8086F18;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_8086F18 call_SpawnOverworldMapObject_sub_8086F18(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_8086F18){ R6 };
}

/* Spawn the overworld map objects for the current map group.
 * The number of objects comes from a small table indexed by the sub-area
 * (byte 5 of the game state when the map group is 0x81, else entry 3).
 * The count is also stored in the map-object state, then objects 0..count-1
 * are spawned with type 9. */
static void spawn_map_objects(Toolkit *toolkit) {
    Rec_spawn_map_objects_objectState *objectState = G(Rec_spawn_map_objects_objectState, areaStatePointer_8086D18);
    GameState *gameState = toolkit->GameStatePtr;
    u32 tableIndex;
    u32 count;
    u32 i;

    if (gameState->MapGroup == MAP_GROUP_BEAST_OUT)
        tableIndex = gameState->MapNumber;
    else
        tableIndex = 3;

    count = dword_8086F58[tableIndex];
    objectState->unk_0A = count;

    /* the original loop always spawns at least one object */
    i = 0;
    do {
        call_SpawnOverworldMapObject_sub_8086F18(9, 0, 0, 0, i);
        i++;
    } while ((s32)i < (s32)count);
}

/* ow_spawnMapGroupObjects_8086F18(r10 = toolkit pointer)
 * The original pushes and pops r4-r7, so they are restored on return. */
Next ow_spawnMapGroupObjects_8086F18(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    spawn_map_objects(G(Toolkit, R10));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── spawn_spawnObjectSwarm ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r6; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, R6 };
}

#define SWARM_OBJECT_TYPE   0x0A   /* object type spawned for each swarm member */
#define SWARM_DEFAULT_SLOT  3      /* swarm-size table index used outside map group 0x81 */

/* The loop's final comparison (index against count): the caller reads C and V from it. */
typedef struct {
    s32 last_index;
    s32 swarm_size;
} SwarmSpawnResult;

/* Look up how many swarm objects this map needs, record that count in the
 * swarm state, then spawn the objects one by one (indices 0..count-1).
 * Like the original do/while loop, at least one object is always spawned. */
static SwarmSpawnResult spawn_object_swarm(Toolkit *toolkit) {
    Rec_spawn_object_swarm_swarm_state *swarm_state = G(Rec_spawn_object_swarm_swarm_state, areaStatePointer_8086D18);
    GameState *game_state = toolkit->GameStatePtr;

    /* Map group 0x81 picks its table entry from game state byte 5;
     * every other map group uses the last entry. */
    u32 table_index = SWARM_DEFAULT_SLOT;
    if (game_state->MapGroup == MAP_GROUP_BEAST_OUT)
        table_index = game_state->MapNumber;

    s32 swarm_size = dword_8086F9C[table_index];
    swarm_state->unk_0B = swarm_size;

    s32 index = 0;
    do {
        call_SpawnOverworldMapObject(SWARM_OBJECT_TYPE, 0, 0, 0, index);
        index++;
    } while (index < swarm_size);

    SwarmSpawnResult result = { index, swarm_size };
    return result;
}

/* spawn_spawnObjectSwarm(r10 = toolkit) -> C/V from the final index/count compare;
 * r4-r7 come back as on entry (the original pushes and pops them). */
Next spawn_spawnObjectSwarm(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SwarmSpawnResult result = spawn_object_swarm(G(Toolkit, R10));
    SET_FLAGS_CMP((u32)result.last_index, (u32)result.swarm_size);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8086FA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlag_result_sub_8086FA4;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_sub_8086FA4 call_TestEventFlag_sub_8086FA4(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_sub_8086FA4){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Event-flag ID table at byte_8086FD0: halfwords, indexed by a slot number. */

/* Picks a slot from the toolkit's battle state (slot 3 unless the state byte at +4 is 0x81),
 * looks up that slot's event flag and returns 1 if the flag is set, else 0. */
static u32 battle_slot_flag_is_set(void) {
    /* Toolkit +0x3C holds the battle state pointer. */
    GameState *state = eToolkit.GameStatePtr;
    u32 slot;
    u16 flag_id;

    if (state->MapGroup == 0x81)
        slot = state->MapNumber;
    else
        slot = 3;

    flag_id = byte_8086FD0[slot];

    if (!call_TestEventFlag_sub_8086FA4(flag_id).z)   /* TestEventFlag: Z clear when the flag is set */
        return 1;
    return 0;
}

/* sub_8086FA4() -> r0 = 1 if the slot's event flag is set, else 0. r4 is restored to its entry value. */
Next sub_8086FA4(void) {
    R0 = battle_slot_flag_is_set();
    RETURN_TO_CALLER();
}

/* ── startScreen_runBeastCutscene_8086FD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reqBBS_81409F4_typed(void);
/* generated wrapper: reqBBS_81409F4 calls its typed function reqBBS_81409F4_typed directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409F4(void) {
    return reqBBS_81409F4_typed();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
typedef struct { u32 mask; bool z; } call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8;
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8 call_TestEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8){ result.mask, (result.value & result.mask) == 0 };
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline u32 call_ClearEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(u32 high, u32 low) {
    return story_flag_clear_from_immediate(high, low).mask;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline u32 call_SetEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(u32 high, u32 low) {
    return story_flag_set_from_immediate(high, low).mask;
}

typedef struct { bool z, n; } call_sub_80871C0_result;
/* register form: generated wrapper: npc_checkStateEventFlag_80871C0 has no typed C interface yet */
static inline call_sub_80871C0_result call_sub_80871C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(npc_checkStateEventFlag_80871C0);
    return (call_sub_80871C0_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_sound_queueSfxWithVolume_result;
/* register form: generated wrapper: sound_queueSfxWithVolume has no typed C interface yet */
static inline call_sound_queueSfxWithVolume_result call_sound_queueSfxWithVolume(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(sound_queueSfxWithVolume);
    return (call_sound_queueSfxWithVolume_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r7; } call_sub_8086F18_result;
/* register form: generated wrapper: ow_spawnMapGroupObjects_8086F18 has no typed C interface yet */
static inline call_sub_8086F18_result call_sub_8086F18(void) {
    GUEST_CALL(ow_spawnMapGroupObjects_8086F18);
    return (call_sub_8086F18_result){ R4, R7 };
}

typedef struct { u32 r2; } call_spawn_spawnObjectSwarm_result;
/* register form: generated wrapper: spawn_spawnObjectSwarm has no typed C interface yet */
static inline call_spawn_spawnObjectSwarm_result call_spawn_spawnObjectSwarm(void) {
    GUEST_CALL(spawn_spawnObjectSwarm);
    return (call_spawn_spawnObjectSwarm_result){ R2 };
}

typedef struct { u32 r2; } call_StartCutscene_result;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result call_StartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result){ R2 };
}

/* startScreen_runBeastCutscene_8086FD8: dispatches the Beast-cutscene transition.
 *
 * On first call (state byte 1 == 0) it routes by the BBS request value or the
 * priority-ordered event flags 5F1/5F3/5F4.  On subsequent calls (byte 1 != 0)
 * it checks whether the player has already seen the relevant event flag for the
 * current map; if so it runs the cleanup sequence, otherwise it sets the flag
 * and starts the appropriate cutscene.
 *
 * r5 is a pointer to the per-cutscene state struct; its register value is
 * preserved (only memory through r5 is written). */

void beast_cutscene_transition(Rec_beast_cutscene_transition_state *state, Toolkit *toolkit, u32 r2_in) {
    /* --- first invocation: state byte 1 clear --- */
    if (state->unk_01 == 0) {
        u32 bbs = call_reqBBS_81409F4();

        if (bbs >= 0xB0 && bbs < 0xC0) {
            /* Variant in [0xB0,0xC0): store offset, pick script by npc_checkStateEventFlag_80871C0 / flag 5F2. */
            u32 variant = bbs - 0xB0;
            state->unk_0C = variant;

            call_sub_80871C0_result sc = call_sub_80871C0((u32)(uintptr_t)state);
            u32 script;
            if (!sc.z) {
                script = A_beastStartScreenAltCutscene_8086D5C;
            } else {
                call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8 t =
                    call_TestEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(5, 0xF2);
                script = !t.z ? A_beastStartScreenBranchCutscene_8086D74 : A_beastStartScreenAltCutscene_8086D5C;
            }
            call_StartCutscene(script, variant);
            return;
        }

        /* Out-of-range BBS: priority event-flag ladder 5F1 → 5F3 → 5F4. */
        call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8 t5f1 =
            call_TestEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(5, 0xF1);
        if (!t5f1.z) {
            state->unk_09 = 1;
            call_StartCutscene(A_beastGigaCutsceneScript_8086D2C + 4, t5f1.mask);
            return;
        }

        call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8 t5f3 =
            call_TestEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(5, 0xF3);
        if (!t5f3.z) {
            state->unk_05 = 1;
            state->unk_07 = 1;
            state->unk_01 = 1;
            call_ClearEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(5, 0xF3);
            u32 set5f2 =
                call_SetEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(5, 0xF2);
            call_StartCutscene(A_beastStartScreenCutscene_8086D1C + 4, set5f2);
            return;
        }

        call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8 t5f4 =
            call_TestEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(5, 0xF4);
        if (t5f4.z) {
            /* No flag set: nothing to do. */
            return;
        }
        state->unk_05 = 2;
        state->unk_07 = 2;
        u32 clr5f4 =
            call_ClearEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(5, 0xF4);
        call_StartCutscene(A_beastStartScreenCutscene_8086D1C + 4, clr5f4);
        return;
    }

    /* --- subsequent invocations: state byte 1 non-zero --- */
    state->unk_01 = 0;

    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group  = game_state->MapGroup;
    u32 map_number = 0;
    bool seen_already;   /* true → cleanup, false → set flag + play cutscene */
    u32 flag_bank = 0, flag_lo = 0, script_addr = 0;

    if (map_group == MAP_GROUP_OVERWORLD) {
        /* Green Town Foyer: use event FC0. */
        flag_bank = 0xF;
        flag_lo   = 0xC0;
        script_addr = A_beastBbsCutsceneScript_8086460 + 8;
    } else {
        map_number = game_state->MapNumber;
        flag_bank  = 5;
        if (map_number == 0) {
            flag_lo = 0xE1;
            script_addr = A_beastBbsCutsceneScripts_8086340 + 0x14;
        } else if (map_number == 1) {
            flag_lo = 0xE2;
            script_addr = A_beastBbsCutsceneScripts_8086340 + 0x68;
        } else {
            flag_lo = 0xE3;
            script_addr = A_beastBbsCutsceneScripts_8086340 + 0xBC;
        }
    }

    call_TestEventFlagFromImmediate_result_startScreen_runBeastCutscene_8086FD8 tmap =
        call_TestEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(flag_bank, flag_lo);

    if (!tmap.z) {
        /* Flag already set → run cleanup sequence. */
        seen_already = true;
    } else {
        /* Not yet seen → record it and play the cutscene. */
        u32 setmap =
            call_SetEventFlagFromImmediate_startScreen_runBeastCutscene_8086FD8(flag_bank, flag_lo);
        call_StartCutscene(script_addr, setmap);
        return;
    }

    /* Cleanup path (loc_80870D8): optional SFX, then ow_spawnMapGroupObjects_8086F18 + object swarm. */
    if (map_group == MAP_GROUP_BEAST_OUT) {
        call_sound_queueSfxWithVolume(0x23, r2_in);
    }
    call_sub_8086F18();
    call_spawn_spawnObjectSwarm();
}

/* Thin adapter: state struct ptr (r5), toolkit (r10), r2 for SFX volume call.
 * Output r5 is preserved (same register value as input). */
Next startScreen_runBeastCutscene_8086FD8(void) {
    beast_cutscene_transition(G(Rec_beast_cutscene_transition_state, R5), G(Toolkit, R10), R2);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpStartCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_StartCutscene_result_battle_beastSpStartCutscene;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_battle_beastSpStartCutscene call_StartCutscene_battle_beastSpStartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_battle_beastSpStartCutscene){ R5 };
}

/* Start the beast special-attack cutscene. Picks one of two scripts depending on
 * whether the object's byte at +0xC matches its byte at +6 (adjusted down by 0x28
 * when that value is 0x32 or more). Returns r5 as StartCutscene leaves it. */
u32 battle_beast_sp_start_cutscene(Rec_battle_beast_sp_start_cutscene_obj *obj) {
    u32 param = obj->unk_0C;
    u32 compare = obj->unk_06;
    u32 script;

    if (compare >= 0x32)
        compare -= 0x28;

    if (param == compare)
        script = A_byte_80868C8 + 0x20;
    else
        script = A_battleBeastSpCameraScript_8086678 + 0x20;

    return call_StartCutscene_battle_beastSpStartCutscene(script, param).r5;
}

/* battle_beastSpStartCutscene(r5 = object pointer, r10 unchanged) -> r5 */
Next battle_beastSpStartCutscene(void) {
    R5 = battle_beast_sp_start_cutscene(G(Rec_battle_beast_sp_start_cutscene_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetCurActionPanelY_8087140 ── */
/* Return the panel Y coordinate of the current actor: toolkit -> game state ->
 * current object -> PanelY.
 * Note on the signature: other files call this with one u32 argument, so it is
 * kept, but it is not used. The toolkit is a global and is read directly.
 * Dropping the parameter would require updating those callers too. */
u8 ai_get_cur_action_panel_y(u32 unused_caller_arg) {
    (void)unused_caller_arg;
    GameState *game_state = eToolkit.GameStatePtr;
    /* The field is named for the overworld player; this lookup treats the
     * object it points to as a battle object. */
    BattleObject *actor = (BattleObject *)game_state->OverworldPlayerObjectPtr;
    return actor->PanelY;
}

/* battle_aiGetCurActionPanelY_8087140() -> panel Y */
Next battle_aiGetCurActionPanelY_8087140(void) {
    R0 = ai_get_cur_action_panel_y(A_eToolkit);
    RETURN_TO_CALLER();
}

/* ── init_playerTrailCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; u32 z; } call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords call_ReadOWPlayerObjectCoords_init_playerTrailCoords(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords){ result.x, result.y, result.z };
}

#define TRAIL_ENTRY_COUNT  10
#define TRAIL_ENTRY_SIZE   0x0C
#define TRAIL_X_OFFSET     0x10
#define TRAIL_Y_OFFSET     0x14
#define TRAIL_Z_OFFSET     0x18

/* Fill every entry of the player trail buffer with the player object's
 * current overworld coordinates (X, Y, Z). Entries are 12 bytes apart. */
static void init_player_trail_coords(u32 trailBase) {
    call_ReadOWPlayerObjectCoords_result_init_playerTrailCoords pos = call_ReadOWPlayerObjectCoords_init_playerTrailCoords();
    u32 i;

    for (i = 0; i < TRAIL_ENTRY_COUNT; i++)
        ST32(trailBase + TRAIL_X_OFFSET + i * TRAIL_ENTRY_SIZE, pos.x);
    for (i = 0; i < TRAIL_ENTRY_COUNT; i++)
        ST32(trailBase + TRAIL_Y_OFFSET + i * TRAIL_ENTRY_SIZE, pos.y);
    for (i = 0; i < TRAIL_ENTRY_COUNT; i++)
        ST32(trailBase + TRAIL_Z_OFFSET + i * TRAIL_ENTRY_SIZE, pos.z);
}

/* init_playerTrailCoords(r5 = trail buffer base); r4-r7 preserved */
Next init_playerTrailCoords(void) {
    init_player_trail_coords(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastSpRefreshAIDataFromBattleObject_8087184 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_ReadOWPlayerObjectCoords_result;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result){ R0, R1, R2 };
}

/* Coordinate history kept in the object: 10 slots of (x, y, z) words. */
#define COORD_HISTORY_OFFSET   0x10
#define COORD_SLOT_SIZE        12
#define COORD_HISTORY_SLOTS    10

/* Push the overworld player's current coordinates into the object's
 * coordinate history. Each older entry moves one slot up and the oldest
 * is dropped. Copying runs from the highest slot downward, so no source
 * slot is overwritten before it is read. */
void refresh_coord_history(u32 object) {
    for (int slot = COORD_HISTORY_SLOTS - 2; slot >= 0; slot--) {
        Rec_refresh_coord_history_src *src = G(Rec_refresh_coord_history_src, object + COORD_HISTORY_OFFSET + slot * COORD_SLOT_SIZE);
        Rec_refresh_coord_history_dst *dst = G(Rec_refresh_coord_history_dst, (u32)(uintptr_t)src + COORD_SLOT_SIZE);
        u32 x = src->unk_00;
        u32 y = src->unk_04;
        u32 z = src->unk_08;
        dst->unk_00 = x;
        dst->unk_04 = y;
        dst->unk_08 = z;
    }

    /* Newest entry: where the player stands right now. The callee's r2
     * (z) stays in R2 as the original leaves it. */
    call_ReadOWPlayerObjectCoords_result pos = call_ReadOWPlayerObjectCoords();
    ST32(object + COORD_HISTORY_OFFSET, pos.r0);
    ST32(object + COORD_HISTORY_OFFSET + 4, pos.r1);
    ST32(object + COORD_HISTORY_OFFSET + 8, pos.r2);
}

/* battle_beastSpRefreshAIDataFromBattleObject_8087184(r5 = object)
 * r2 is left from ReadOWPlayerObjectCoords; r5 is unchanged. */
Next battle_beastSpRefreshAIDataFromBattleObject_8087184(void) {
    refresh_coord_history(R5);
    RETURN_TO_CALLER();
}

/* ── npc_checkStateEventFlag_80871C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlag_result_sub_80871C0;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_sub_80871C0 call_TestEventFlag_sub_80871C0(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_sub_80871C0){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Check the event flag selected by the caller's state.
 * The byte at r5+0xC, doubled, indexes a table of u16 flag ids at
 * npcStateEventFlagTable; TestEventFlag is called with that id.  This function's
 * only observable result is the N/Z state TestEventFlag leaves behind
 * (Z clear when the flag is set), so the typed function just performs
 * the call and lets those flags stand. */
static void check_state_event_flag(Rec_beast_cutscene_transition_state *statePtr) {
    u32 offset = (u32)statePtr->unk_0C << 1;
    u32 flagId = npcStateEventFlagTable[offset / sizeof(*npcStateEventFlagTable)];
    call_TestEventFlag_sub_80871C0(flagId);
}

Next npc_checkStateEventFlag_80871C0(void) {
    check_state_event_flag(G(Rec_beast_cutscene_transition_state, R5));
    RETURN_TO_CALLER();
}
