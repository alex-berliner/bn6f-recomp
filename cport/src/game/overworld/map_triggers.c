/*
 * overworld/map_triggers.c
 * Runs the entry code of a map group, and tests the player position against walls, layers and coordinate
 * triggers.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── EnterMap_RunMapGroupAsmFunction_8030A00 ── */
void acdc_town_enter_map_group(GameState *gameState);
void central_town_enter_map(GameState *state);
void cyber_academy_enter_map_group(GameState *game);
void seaside_town_enter_map_group(GameState *game_state);
void green_town_enter_map_group(GameState *game_state);
void sky_town_enter_map_group(GameState *state);
void expo_site_enter_map_group(GameState *state);

void enter_map_group(GameState *game_state);
void aquarium_comp_enter_map_group(GameState *state);
void judge_tree_comp_enter_map_group(GameState *gameState);
void mrweather_enter_map_group(GameState *game_state);
void nullsub_61_body(void);
void pavilion_comp_enter_map_group(GameState *game_state);
void homepages_enter_map_group(GameState *game_state);
void enter_map_group_Comps1_EnterMapGroup(GameState *game_state);
void enter_map_group_Comps2_EnterMapGroup(GameState *game_state);
void central_area_enter_map_group(GameState *game_state);
void enter_seaside_map_group(GameState *game_state);
void green_area_enter_map_group(GameState *game_state);
void enter_underground_map_group(GameState *gameState);
void sky_acdc_area_enter_map_group(GameState *gameState);
void undernet_enter_map_group(GameState *gameState);
void enter_graveyard_immortal_area(GameState *game_state);
/* Selectors of EnterMap_RealWorldMapGroupJumptable (an index; the ROM words, in order: 0x0804ce91, 0x0804e62d, 0x08052689, 0x080595b9, 0x0805df09, 0x0806036d, 0x08062ab1). */
enum {
    REAL_ACDCTOWN_ENTER_MAP_GROUP = 0,
    REAL_CENTRAL_TOWN_ENTER_MAP_GROUP = 1,
    REAL_CYBER_ACADEMY_ENTER_MAP_GROUP = 2,
    REAL_SEASIDE_TOWN_ENTER_MAP_GROUP = 3,
    REAL_GREEN_TOWN_ENTER_MAP_GROUP = 4,
    REAL_SKY_TOWN_ENTER_MAP_GROUP = 5,
    REAL_EXPO_SITE_ENTER_MAP_GROUP = 6,
};

/* Selectors of EnterMap_InternetMapGroupJumptable (an index; the ROM words, in order: 0x080663d1, 0x08067b5d, 0x08069039, 0x08069fe9, 0x080309fd, 0x0806aa01, 0x080309fd, 0x080309fd, 0x0806c23d, 0x080309fd, 0x080309fd, 0x080309fd, 0x0806d8f9, 0x0806fc09, 0x080309fd, 0x080309fd, 0x08071b51, 0x0807544d, 0x08077d01, 0x0807931d, 0x0807a8e1, 0x0807cded, 0x0807ecd1). */
enum {
    NET_ROBOT_CONTROL_COMP_ENTER_MAP_GROUP = 0,
    NET_AQUARIUM_COMP_ENTER_MAP_GROUP = 1,
    NET_JUDGE_TREE_COMP_ENTER_MAP_GROUP = 2,
    NET_MR_WEATHER_COMP_ENTER_MAP_GROUP = 3,
    NET_NULLSUB_61 = 4,
    NET_PAVILION_COMP_ENTER_MAP_GROUP = 5,
    NET_NULLSUB_61_6 = 6,
    NET_NULLSUB_61_7 = 7,
    NET_HOME_PAGES_ENTER_MAP_GROUP = 8,
    NET_NULLSUB_61_9 = 9,
    NET_NULLSUB_61_10 = 10,
    NET_NULLSUB_61_11 = 11,
    NET_COMPS1_ENTER_MAP_GROUP = 12,
    NET_COMPS2_ENTER_MAP_GROUP = 13,
    NET_NULLSUB_61_14 = 14,
    NET_NULLSUB_61_15 = 15,
    NET_CENTRAL_AREA_ENTER_MAP_GROUP = 16,
    NET_SEASIDE_AREA_ENTER_MAP_GROUP = 17,
    NET_GREEN_AREA_ENTER_MAP_GROUP = 18,
    NET_UNDERGROUND_ENTER_MAP_GROUP = 19,
    NET_SKY_ACDCAREA_ENTER_MAP_GROUP = 20,
    NET_UNDERNET_ENTER_MAP_GROUP = 21,
    NET_GRAVEYARD_IMMORTAL_AREA_ENTER_MAP_GROUP = 22,
};

/* Selectors of EnterMap_UnkMapGroupJumptable (an index; the ROM words, in order: 0x080309fd). */
enum {
    UNKNOWN_NULLSUB_61 = 0,
};

/* Run the function that a map group runs when one of its maps is entered. */
static void run_map_group_function(s32 group, GameState *gameState) {
    if (group >= UNKNOWN_MAP_GROUP_START) {
        switch (group - UNKNOWN_MAP_GROUP_START) {
        case UNKNOWN_NULLSUB_61:
            nullsub_61_body();
            break;
        default: /* past the handler table */
            break;
        }
    } else if (group >= INTERNET_MAP_GROUP_START) {
        switch (group - INTERNET_MAP_GROUP_START) {
        case NET_ROBOT_CONTROL_COMP_ENTER_MAP_GROUP:
            enter_map_group(gameState);
            break;
        case NET_AQUARIUM_COMP_ENTER_MAP_GROUP:
            aquarium_comp_enter_map_group(gameState);
            break;
        case NET_JUDGE_TREE_COMP_ENTER_MAP_GROUP:
            judge_tree_comp_enter_map_group(gameState);
            break;
        case NET_MR_WEATHER_COMP_ENTER_MAP_GROUP:
            mrweather_enter_map_group(gameState);
            break;
        case NET_NULLSUB_61:
            nullsub_61_body();
            break;
        case NET_PAVILION_COMP_ENTER_MAP_GROUP:
            pavilion_comp_enter_map_group(gameState);
            break;
        case NET_NULLSUB_61_6:
        case NET_NULLSUB_61_7:
            nullsub_61_body();
            break;
        case NET_HOME_PAGES_ENTER_MAP_GROUP:
            homepages_enter_map_group(gameState);
            break;
        case NET_NULLSUB_61_9:
        case NET_NULLSUB_61_10:
        case NET_NULLSUB_61_11:
            nullsub_61_body();
            break;
        case NET_COMPS1_ENTER_MAP_GROUP:
            enter_map_group_Comps1_EnterMapGroup(gameState);
            break;
        case NET_COMPS2_ENTER_MAP_GROUP:
            enter_map_group_Comps2_EnterMapGroup(gameState);
            break;
        case NET_NULLSUB_61_14:
        case NET_NULLSUB_61_15:
            nullsub_61_body();
            break;
        case NET_CENTRAL_AREA_ENTER_MAP_GROUP:
            central_area_enter_map_group(gameState);
            break;
        case NET_SEASIDE_AREA_ENTER_MAP_GROUP:
            enter_seaside_map_group(gameState);
            break;
        case NET_GREEN_AREA_ENTER_MAP_GROUP:
            green_area_enter_map_group(gameState);
            break;
        case NET_UNDERGROUND_ENTER_MAP_GROUP:
            enter_underground_map_group(gameState);
            break;
        case NET_SKY_ACDCAREA_ENTER_MAP_GROUP:
            sky_acdc_area_enter_map_group(gameState);
            break;
        case NET_UNDERNET_ENTER_MAP_GROUP:
            undernet_enter_map_group(gameState);
            break;
        case NET_GRAVEYARD_IMMORTAL_AREA_ENTER_MAP_GROUP:
            enter_graveyard_immortal_area(gameState);
            break;
        default: /* past the handler table */
            break;
        }
    } else {
        switch (group) {
        case REAL_ACDCTOWN_ENTER_MAP_GROUP:
            acdc_town_enter_map_group(gameState);
            break;
        case REAL_CENTRAL_TOWN_ENTER_MAP_GROUP:
            central_town_enter_map(gameState);
            break;
        case REAL_CYBER_ACADEMY_ENTER_MAP_GROUP:
            cyber_academy_enter_map_group(gameState);
            break;
        case REAL_SEASIDE_TOWN_ENTER_MAP_GROUP:
            seaside_town_enter_map_group(gameState);
            break;
        case REAL_GREEN_TOWN_ENTER_MAP_GROUP:
            green_town_enter_map_group(gameState);
            break;
        case REAL_SKY_TOWN_ENTER_MAP_GROUP:
            sky_town_enter_map_group(gameState);
            break;
        case REAL_EXPO_SITE_ENTER_MAP_GROUP:
            expo_site_enter_map_group(gameState);
            break;
        default: /* past the handler table */
            break;
        }
    }
}

/* EnterMap_RunMapGroupAsmFunction_8030A00(r0 = map group, r5 = game state) */
Next EnterMap_RunMapGroupAsmFunction_8030A00(void) {
    run_map_group_function(R0, G(GameState, R5));
    RETURN_TO_CALLER();
}

/* ── LoadGFXAnimsForMapGroup ── */
void load_acdc_town_gfx_anims(u32 map_index);
void load_central_town_gfx_anims(u32 map_index);
void load_cyber_academy_gfx_anims(u32 map_index);
void seaside_town_load_gfx_anims(u32 map_index);
void load_green_town_gfx_anims(u32 map);
void load_sky_town_gfx_anims(u32 area);
void expo_site_load_gfx_anims(u32 area);

void load_robot_control_gfx_anims(u32 map_index);
void load_aquarium_comp_gfx_anims(u32 map_index);
void load_judge_tree_comp_gfx_anims(u32 map_index);
void load_weather_gfx_anims(u32 map_index);
void nullsub_62_body(void);
void load_pavilion_comp_gfx_anims(u32 map_index);
void load_home_page_gfx_anims(u32 map_index);
void comps1_load_gfx_anims(u32 map_index);
void comps2_load_gfx_anims(u32 variant);
void load_central_area_gfx_anims(u32 map_index);
void load_seaside_gfx_anims(u32 map_index);
void green_area_load_gfx_anims(u32 variant);
void load_underground_gfx_anims(u32 map);
void load_sky_acdc_gfx_anims(u32 map_index);
void load_undernet_gfx_anims(u32 variant);
void load_graveyard_immortal_area_gfx_anims(u32 *const *map_anim_script_lists, u32 map_index);
/* Selectors of RealWorldMapGroupLoadGFXAnimsJumptable (an index; the ROM words, in order: 0x0804cf33, 0x0804e6d1, 0x08052765, 0x08059665, 0x0805dfa3, 0x08060407, 0x08062b65). */
enum {
    REAL_ACDCTOWN_LOAD_GFXANIMS = 0,
    REAL_CENTRAL_TOWN_LOAD_GFXANIMS = 1,
    REAL_CYBER_ACADEMY_LOAD_GFXANIMS = 2,
    REAL_SEASIDE_TOWN_LOAD_GFXANIMS = 3,
    REAL_GREEN_TOWN_LOAD_GFXANIMS = 4,
    REAL_SKY_TOWN_LOAD_GFXANIMS = 5,
    REAL_EXPO_SITE_LOAD_GFXANIMS = 6,
};

/* Selectors of InternetMapGroupLoadGFXAnimsJumptable (an index; the ROM words, in order: 0x08066451, 0x08067be5, 0x080690c3, 0x0806a071, 0x080309ff, 0x0806aaab, 0x080309ff, 0x080309ff, 0x0806c2e3, 0x080309ff, 0x080309ff, 0x080309ff, 0x0806d9fd, 0x0806fcf9, 0x080309ff, 0x080309ff, 0x08071be5, 0x080754e3, 0x08077d8b, 0x0807939b, 0x0807a975, 0x0807ce91, 0x0807ed6d). */
enum {
    NET_ROBOT_CONTROL_COMP_LOAD_GFXANIMS = 0,
    NET_AQUARIUM_COMP_LOAD_GFXANIMS = 1,
    NET_JUDGE_TREE_COMP_LOAD_GFXANIMS = 2,
    NET_MR_WEATHER_COMP_LOAD_GFXANIMS = 3,
    NET_NULLSUB_62 = 4,
    NET_PAVILION_COMP_LOAD_GFXANIMS = 5,
    NET_NULLSUB_62_6 = 6,
    NET_NULLSUB_62_7 = 7,
    NET_HOME_PAGES_LOAD_GFXANIMS = 8,
    NET_NULLSUB_62_9 = 9,
    NET_NULLSUB_62_10 = 10,
    NET_NULLSUB_62_11 = 11,
    NET_COMPS1_LOAD_GFXANIMS = 12,
    NET_COMPS2_LOAD_GFXANIMS = 13,
    NET_NULLSUB_62_14 = 14,
    NET_NULLSUB_62_15 = 15,
    NET_CENTRAL_AREA_LOAD_GFXANIMS = 16,
    NET_SEASIDE_AREA_LOAD_GFXANIMS = 17,
    NET_GREEN_AREA_LOAD_GFXANIMS = 18,
    NET_UNDERGROUND_LOAD_GFXANIMS = 19,
    NET_SKY_ACDCAREA_LOAD_GFXANIMS = 20,
    NET_UNDERNET_LOAD_GFXANIMS = 21,
    NET_GRAVEYARD_IMMORTAL_AREA_LOAD_GFXANIMS = 22,
};

/* Selectors of UnkMapGroupRangeLoadGFXAnimsJumptable (an index; the ROM words, in order: 0x080309ff). */
enum {
    UNKNOWN_NULLSUB_62 = 0,
};

/* Load the graphics animations of a map: each map group has its own loader. */
void load_gfx_anims_for_map_group_LoadGFXAnimsForMapGroup(s32 group, u32 map_number) {
    if (group >= UNKNOWN_MAP_GROUP_START) {
        switch (group - UNKNOWN_MAP_GROUP_START) {
        case UNKNOWN_NULLSUB_62:
            nullsub_62_body();
            break;
        default: /* past the handler table */
            break;
        }
    } else if (group >= INTERNET_MAP_GROUP_START) {
        switch (group - INTERNET_MAP_GROUP_START) {
        case NET_ROBOT_CONTROL_COMP_LOAD_GFXANIMS:
            load_robot_control_gfx_anims(map_number);
            break;
        case NET_AQUARIUM_COMP_LOAD_GFXANIMS:
            load_aquarium_comp_gfx_anims(map_number);
            break;
        case NET_JUDGE_TREE_COMP_LOAD_GFXANIMS:
            load_judge_tree_comp_gfx_anims(map_number);
            break;
        case NET_MR_WEATHER_COMP_LOAD_GFXANIMS:
            load_weather_gfx_anims(map_number);
            break;
        case NET_NULLSUB_62:
            nullsub_62_body();
            break;
        case NET_PAVILION_COMP_LOAD_GFXANIMS:
            load_pavilion_comp_gfx_anims(map_number);
            break;
        case NET_NULLSUB_62_6:
        case NET_NULLSUB_62_7:
            nullsub_62_body();
            break;
        case NET_HOME_PAGES_LOAD_GFXANIMS:
            load_home_page_gfx_anims(map_number);
            break;
        case NET_NULLSUB_62_9:
        case NET_NULLSUB_62_10:
        case NET_NULLSUB_62_11:
            nullsub_62_body();
            break;
        case NET_COMPS1_LOAD_GFXANIMS:
            comps1_load_gfx_anims(map_number);
            break;
        case NET_COMPS2_LOAD_GFXANIMS:
            comps2_load_gfx_anims(map_number);
            break;
        case NET_NULLSUB_62_14:
        case NET_NULLSUB_62_15:
            nullsub_62_body();
            break;
        case NET_CENTRAL_AREA_LOAD_GFXANIMS:
            load_central_area_gfx_anims(map_number);
            break;
        case NET_SEASIDE_AREA_LOAD_GFXANIMS:
            load_seaside_gfx_anims(map_number);
            break;
        case NET_GREEN_AREA_LOAD_GFXANIMS:
            green_area_load_gfx_anims(map_number);
            break;
        case NET_UNDERGROUND_LOAD_GFXANIMS:
            load_underground_gfx_anims(map_number);
            break;
        case NET_SKY_ACDCAREA_LOAD_GFXANIMS:
            load_sky_acdc_gfx_anims(map_number);
            break;
        case NET_UNDERNET_LOAD_GFXANIMS:
            load_undernet_gfx_anims(map_number);
            break;
        case NET_GRAVEYARD_IMMORTAL_AREA_LOAD_GFXANIMS:
            load_graveyard_immortal_area_gfx_anims((u32 *const *)off_807ED80, map_number);
            break;
        default: /* past the handler table */
            break;
        }
    } else {
        switch (group) {
        case REAL_ACDCTOWN_LOAD_GFXANIMS:
            load_acdc_town_gfx_anims(map_number);
            break;
        case REAL_CENTRAL_TOWN_LOAD_GFXANIMS:
            load_central_town_gfx_anims(map_number);
            break;
        case REAL_CYBER_ACADEMY_LOAD_GFXANIMS:
            load_cyber_academy_gfx_anims(map_number);
            break;
        case REAL_SEASIDE_TOWN_LOAD_GFXANIMS:
            seaside_town_load_gfx_anims(map_number);
            break;
        case REAL_GREEN_TOWN_LOAD_GFXANIMS:
            load_green_town_gfx_anims(map_number);
            break;
        case REAL_SKY_TOWN_LOAD_GFXANIMS:
            load_sky_town_gfx_anims(map_number);
            break;
        case REAL_EXPO_SITE_LOAD_GFXANIMS:
            expo_site_load_gfx_anims(map_number);
            break;
        default: /* past the handler table */
            break;
        }
    }
}

/* LoadGFXAnimsForMapGroup(r0 = map group, r1 = map number) */
Next LoadGFXAnimsForMapGroup(void) {
    load_gfx_anims_for_map_group_LoadGFXAnimsForMapGroup(R0, R1);
    RETURN_TO_CALLER();
}

/* ── npc_freeAllObjectsThenSpawnObjectsFromList ── */
u32 free_object_types(u32 type_mask);
npc_spawn_caller_values spawn_npc_with_anim_script(u32 first_value, u32 which_script, u32 anim_script, u32 position,
                                                   u32 movement);

enum {
    NPC_LIST_END = 0xFF, /* terminator of an NPC script list */
};

/* Switch the overworld to a new NPC script list: free every NPC object, then
 * spawn one for each script in the terminated list. Does nothing if the list is
 * already the current one; entry_script is then returned unchanged and
 * bitfield_entry is not written. When the objects are freed, bitfield_entry
 * gets the address in ActiveObjectBitfieldPointers where the freeing ended. */
NpcListResult switch_npc_list(const u32 *list, u32 entry_script, u32 *bitfield_entry) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 list_address = (uintptr_t)list;
    u32 current_list = game_state->Ptr_20;
    NpcListResult result;

    if (list_address == current_list) {
        result.cursor = list_address;
        result.index = current_list;
        result.script = entry_script;
        return result;
    }
    game_state->Ptr_20 = list_address;

    u32 freed_slot = free_object_types(OVERWORLD_NPC_OBJECT_F);
    u32 bitfields = A_ActiveObjectBitfieldPointers + freed_slot;
    *bitfield_entry = bitfields;

    const u32 *entry = list;
    u32 index = 0;
    u32 script;
    while ((script = *entry) != NPC_LIST_END) {
        spawn_npc_with_anim_script((uintptr_t)entry, index, script, bitfields, (uintptr_t)game_state);
        index++;
        entry++;
    }

    result.cursor = (uintptr_t)entry;
    result.index = index;
    result.script = script;
    return result;
}

/* The list switch for C callers. The three free_context values are not needed:
 * the object freeing routine takes only the type mask. */
NpcListResult load_npc_list(const u32 *list, u32 entry_script, u32 free_context_a, u32 free_context_b,
                            u32 free_context_c) {
    u32 bitfield_entry;
    return switch_npc_list(list, entry_script, &bitfield_entry);
}

/* npc_freeAllObjectsThenSpawnObjectsFromList(r0 = NPC script list) */
Next npc_freeAllObjectsThenSpawnObjectsFromList(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    u32 bitfield_entry = R3;
    NpcListResult result = switch_npc_list(G(u32, R0), R2, &bitfield_entry);
    R2 = result.script;
    R3 = bitfield_entry;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c ── */
OverworldNPCObject *spawn_overworld_npc(u32 index, u32 x, u32 y, u32 z, u32 movement);

/* The caller's values that are handed back unchanged after the spawn. */

/* Spawn an overworld NPC object with index 0, then record which NPC script it
 * runs and stash the animation script pointer in its UnkFlags_60 field (temp
 * storage, overwritten later by npc_init_809E590). Nothing is written if the
 * spawn failed. */
npc_spawn_caller_values spawn_npc_with_anim_script(u32 first_value, u32 which_script, u32 anim_script, u32 position,
                                                   u32 movement) {
    npc_spawn_caller_values caller_values = {first_value, which_script, anim_script};
    /* The script selector and script pointer fill the x and y arguments; the NPC script
     * overwrites the coordinates later. */
    OverworldNPCObject *npc = spawn_overworld_npc(0, which_script, anim_script, position, movement);

    if (npc != NULL) {
        npc->WhichNPCScript = which_script;
        npc->UnkFlags_60 = anim_script;
    }
    return caller_values;
}

/* npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(r1 = which script, r2 = animation script, r3, r4 passed through) */
Next npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(void) {
    u32 r0 = R0, r1 = R1, r2 = R2; /* the original pushes and pops them */
    spawn_npc_with_anim_script(r0, r1, r2, R3, R4);
    R0 = r0;
    R1 = r1;
    R2 = r2;
    RETURN_TO_CALLER();
}

/* ── decompressCoordEventData_8030aa4 ── */
/* The events of one map: four offsets into the unpacked data, then the packed data. */
typedef struct {
    u32 offsets[4];
    u8 packed[];
} CoordEventData;

enum { COORD_EVENT_MAP, COORD_EVENT_TEXT, COORD_EVENT_CHATBOX, COORD_EVENT_STREAM };

void coordEvent_initTableHeader(u32 *dataPtr);
void text_printer_queue_end_command(const u32 *command, u32 cursor, u16 *operand, u32 *next_cursor, u8 *first_marker,
                                    u8 *second_marker);
void chatbox_loadScriptWordAndResetScroll(const u32 *scriptWord, u32 scriptPtr, u8 *secondScrollPosition);
void read_stream_entry(u32 stream_addr, const u32 *stream, u16 *last_value, u8 *first_marker, u8 *second_marker);

/* Unpack the events of a map and give each of their four sections to its reader. */
void decompress_coord_event(u32 map_group, u32 map_number) {
    u32 maps = (s32)map_group >= (s32)INTERNET_MAP_GROUP_START ? pt_803354C[map_group - INTERNET_MAP_GROUP_START]
                                                               : pt_8033530[map_group];
    const CoordEventData *events = ((const CoordEventData *const *)(uintptr_t)maps)[map_number];

    bios_lz77_unpack(events->packed, A_DecompBuf_2027A00);

    u32 *map = (u32 *)(uintptr_t)(A_DecompBuf_2027A00 + events->offsets[COORD_EVENT_MAP]);
    u32 *text = (u32 *)(uintptr_t)(A_DecompBuf_2027A00 + events->offsets[COORD_EVENT_TEXT]);
    u32 *chatbox = (u32 *)(uintptr_t)(A_DecompBuf_2027A00 + events->offsets[COORD_EVENT_CHATBOX]);
    u32 *stream = (u32 *)(uintptr_t)(A_DecompBuf_2027A00 + events->offsets[COORD_EVENT_STREAM]);

    coordEvent_initTableHeader(map);
    text_printer_queue_end_command(text, (uintptr_t)text, coord_text_operand, coord_text_cursor, &coord_text_markers[0],
                                   &coord_text_markers[1]);
    chatbox_loadScriptWordAndResetScroll(chatbox, (uintptr_t)chatbox, coord_chatbox_scroll);
    read_stream_entry((uintptr_t)stream, stream, coord_stream_value, &coord_stream_markers[0],
                      &coord_stream_markers[1]);
}

/* decompressCoordEventData_8030aa4(r0 = map group, r1 = map number) */
Next decompressCoordEventData_8030aa4(void) {
    decompress_coord_event(R0, R1);
    RETURN_TO_CALLER();
}

/* ── coordEvent_initTableHeader_8030B0C ── */
/* Size in bytes of the count word that starts a coord-event data block. */
enum { COORD_TABLE_COUNT_WORD_BYTES = 4 };

/* End-of-entry marker written into the two header bytes. */
enum { COORD_EVENT_END_MARKER = 0xFE };

/* Start a coord-event table. The table header at dword_2011D10 gets:
 *   - the read pointer, advanced past the count word at the start of the data,
 *   - the low halfword of the data's first word, stored at word_2011D14,
 *   - the end-of-entry marker at byte_2011D18 and byte_2011D19. */
void coordEvent_initTableHeader(u32 *dataPtr) {
    u32 firstWord = *dataPtr;

    word_2011D14 = firstWord;
    dword_2011D10 = (uintptr_t)dataPtr + COORD_TABLE_COUNT_WORD_BYTES;
    byte_2011D18 = COORD_EVENT_END_MARKER;
    byte_2011D19 = COORD_EVENT_END_MARKER;
}

/* coordEvent_initTableHeader_8030B0C: r0 = pointer to table data; no outputs. */
Next coordEvent_initTableHeader_8030B0C(void) {
    coordEvent_initTableHeader(G(u32, R0));
    RETURN_TO_CALLER();
}

/* ── findFirstEntryWithId_8030B1E ── */

/* Find the first entry with the given id in a sorted table.
 * `upper_bound` is returned unchanged when the table is empty. */
EntrySearch find_first_entry_with_id(u32 id, const IdTable *table, u32 upper_bound) {
    EntrySearch result = {NULL, upper_bound};

    if (table->count == 0) {
        return result;
    }

    u32 low = 0;
    u32 high = table->count;
    IdEntry *entries = table->entries;
    IdEntry *entry;
    u16 entry_id;

    /* binary search over [low, high) */
    do {
        u32 mid = (low + high) >> 1;
        entry = &entries[mid];
        entry_id = entry->id;
        if (id == entry_id) {
            break;
        }
        if ((s32)id > entry_id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    } while (low < high);

    result.upper_bound = high;
    if (id != entry_id) {
        return result;
    }

    /* step back over duplicates to the first one */
    IdEntry *table_start = table->entries;
    do {
        entry--;
    } while (entry >= table_start && id == entry->id);

    result.first = entry + 1;
    return result;
}

/* findFirstEntryWithId_8030B1E(r1 = id, r5 = table header) -> r2 = first entry or NULL,
 * r3 = final search upper bound */
Next findFirstEntryWithId_8030B1E(void) {
    EntrySearch result = find_first_entry_with_id(R1, G(IdTable, R5), R3);
    R2 = (u32)(uintptr_t)result.first;
    R3 = result.upper_bound;
    RETURN_TO_CALLER();
}

/* ── checkCollision_8030b6a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    Rec_ow_line_draw_obj *r0;
    Rec_dword_2011A20 *r5;
} call_owObject_lineDraw_8030CAC_result;
/* register form: generated wrapper: owObject_lineDraw_8030CAC has no typed C interface yet */
static inline call_owObject_lineDraw_8030CAC_result call_owObject_lineDraw_8030CAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owObject_lineDraw_8030CAC);
    return (call_owObject_lineDraw_8030CAC_result){G(Rec_ow_line_draw_obj, R0), G(Rec_dword_2011A20, R5)};
}

typedef struct {
    u32 r2, r3;
} call_findFirstEntryWithId_8030B1E_result;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result call_findFirstEntryWithId_8030B1E(u32 r1,
                                                                                         Rec_dword_2011A20 *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result){R2, R3};
}

typedef struct {
    u32 r3;
    bool z, n;
} call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){R3, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* checkCollision_8030b6a: 08030B6A-08030CAC THUMB, bn6f asm03_0.s:24014
 * Scans the id list in the collision state block for the object in r0. Each record whose
 * id matches is tested against the object's position (signed 16-bit field at +0xA). An
 * event flag may veto the record, and otherwise its handler runs. Handler results add to
 * the hit total. A handler that reports zero with a total below 4 moves on to the next
 * record; a non-zero result restarts the pass. Returns the r12 accumulator when the list is
 * exhausted, or 0 after the object-stack copy. The entry values of r4-r9 and r12 are
 * written back on exit, as the original's pops do. */

#define COLL_BASE_ADDR       A_dword_2011D10 /* collision state block */
#define COLL_OFF_SCAN_START  0x18            /* u32: first id-list entry */
#define COLL_CURSOR_STEP     0x10            /* size of one id-list entry */
#define COLL_RECORD_STEP     4               /* size of one record: u16 id, u16 data offset */
#define COLL_OBJ_POS         0x0A            /* signed 16-bit object field tested against the record range */
#define COLL_EVENT_FLAG_BASE 0x1640          /* first event flag used by record flag bytes */
#define COLL_OBJECT_PTR      dword_200F3D0   /* holds the current object pointer */
#define COLL_HANDLER_TABLE   A_dword_8030C40 /* table of handler code addresses */

typedef struct {
    Rec_ow_line_draw_obj *r0;
    u32 r1, r2, r3, r12;
} CollisionHandlerRegs;

/* register form: GUEST_CALL_ADDR returns only R0, but the handler's r1, r2, r3 and r12
 * results are read here after the call. The handler is reached through a table, so no
 * wrapper covers it. */
static CollisionHandlerRegs call_collision_handler(u32 handler, u32 obj, u32 id, u32 record, u32 arg3, u32 base,
                                                   u32 rec, u32 idx4, u32 acc) {
    R0 = obj;
    R1 = id;
    R2 = record;
    R3 = arg3;
    R5 = base;
    R6 = idx4;
    R7 = rec;
    R12 = acc;
    GUEST_CALL_ADDR(handler);
    return (CollisionHandlerRegs){G(Rec_ow_line_draw_obj, R0), R1, R2, R3, R12};
}

/* One full scan. Returns the accumulator, or 0 if a handler result pushed the hit total to 4
 * or more (after copying the object's words, as the original does). */
static u32 scan_collision_list(u32 obj) {
    Rec_dword_2011A20 *base = G(Rec_dword_2011A20, COLL_BASE_ADDR);
    u32 acc = 0; /* the r12 accumulator, updated by handler calls */

    COLL_OBJECT_PTR = G(Rec_camera_move_by_delta_camera, obj);
    base->unk_0B = 0;

    for (;;) { /* one pass over the id list; a handler result may restart it */
        base->unk_14 = (u32)(uintptr_t)base + COLL_OFF_SCAN_START;
        base->unk_0A = 0;
        base->unk_06 = 0;

        call_owObject_lineDraw_8030CAC_result ld = call_owObject_lineDraw_8030CAC(obj, (u32)(uintptr_t)base);
        obj = (u32)(uintptr_t)ld.r0;
        base = ld.r5;

        u16 *cursor = G(u16, (u32)(uintptr_t)base + COLL_OFF_SCAN_START);
        base->unk_10 = (u32)(uintptr_t)cursor;

        bool restart = false;
        while ((u32)(uintptr_t)cursor != base->unk_14) {
            u32 id = *cursor;
            call_findFirstEntryWithId_8030B1E_result found = call_findFirstEntryWithId_8030B1E(id, base);

            u32 record = found.r2;
            while (record != 0 && LD16(record) == id) {
                /* record: data pointer + offset gives min, range, flag byte, handler index */
                Rec_scan_collision_list_rec *rec = G(Rec_scan_collision_list_rec, base->unk_00 + LD16(record + 2));
                s32 min = rec->unk_00;
                s32 max = min + (u32)rec->unk_02;
                s32 pos = LDS16(obj + COLL_OBJ_POS);

                if (pos < min || pos > max) { /* outside the range: next record */
                    record += COLL_RECORD_STEP;
                    continue;
                }

                u8 flags = rec->unk_01;
                base->unk_0C_u8 = flags;

                u32 arg3 = pos;
                if (flags & 0x80) {
                    /* the high bit gates the record on an event flag */
                    call_TestEventFlag_result te = call_TestEventFlag(COLL_EVENT_FLAG_BASE + (flags & 0x7F));
                    if (!te.z) { /* flag already set: skip this record */
                        record += COLL_RECORD_STEP;
                        continue;
                    }
                    arg3 = te.r3;
                }

                u32 idx4 = (u32)rec->unk_03 << 2;
                u32 handler = LD32(COLL_HANDLER_TABLE + idx4);
                CollisionHandlerRegs h = call_collision_handler(handler, obj, id, record, arg3, (u32)(uintptr_t)base,
                                                                (u32)(uintptr_t)rec, idx4, acc);
                obj = (u32)(uintptr_t)h.r0;
                id = h.r1;
                acc = h.r12;

                s32 hits = (u32)base->unk_0B + h.r3;
                base->unk_0B = hits;

                if (hits >= 4) {
                    /* enough hits: copy the words at +0x0C..+0x14 over the first three
                     * words of the object pointer saved at entry, then finish with 0 */
                    Rec_scan_collision_list_p *p = G(Rec_scan_collision_list_p, COLL_OBJECT_PTR);
                    p->unk_00 = p->unk_0C;
                    p->unk_04 = p->unk_10;
                    p->unk_08 = p->unk_14;
                    return 0;
                }
                if (h.r3 != 0) { /* handler asked for a rescan */
                    restart = true;
                    break;
                }
                record = h.r2 + COLL_RECORD_STEP; /* continue with the next record */
            }

            if (restart) {
                break;
            }

            /* no more matching records for this id: advance the cursor */
            cursor = G(u16, base->unk_10 + COLL_CURSOR_STEP);
            base->unk_10 = (u32)(uintptr_t)cursor;
        }

        if (!restart) {
            return acc;
        }
    }
}

/* register form: the original pushes r4-r9 and r12 on entry and pops them back on every
 * exit. The callees it reaches may leave these changed, so their entry values are kept
 * here and written back once the scan has finished. */
u32 check_collision(Rec_ow_line_draw_obj *obj) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    u32 result = scan_collision_list((u32)(uintptr_t)obj);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    return result;
}

Next checkCollision_8030b6a(void) {
    R0 = check_collision(G(Rec_ow_line_draw_obj, R0));
    RETURN_TO_CALLER();
}

/* ── owObject_lineDraw_8030CAC ── */
void trail_add_tile(s32 x, s32 y);
/* generated wrapper: owObject_trailAddTile_8030DA2 calls its typed function trail_add_tile directly (C values, no guest registers) */
static inline void call_draw_tile(u32 tile_x, u32 tile_y) {
    trail_add_tile((s32)tile_x, (s32)tile_y);
}

/* Bresenham error term: each step adds this multiple of the minor-axis distance. */
enum { BRESENHAM_ERR_SCALE = 2 };

/* Bresenham line-draw on OWObjectCoords: draws from target to current position. */
void ow_line_draw(Rec_ow_line_draw_obj *obj) {
    /* First draw at the "next" position. */
    s32 next_x = obj->NextX;
    s32 next_y = obj->NextY;
    call_draw_tile(next_x, next_y);

    /* Deltas from current (offset 2/6) to target (offset 0xE/0x12). */
    s32 dx = obj->unk_02 - (u32)obj->NextX;
    s32 dy = obj->unk_06 - (u32)obj->NextY;

    s32 adx = dx < 0 ? -dx : dx;
    s32 ady = dy < 0 ? -dy : dy;

    if (adx > ady) {
        /* X-dominant: step along x, conditionally adjust y. */
        s32 x = obj->NextX;
        s32 end_x = obj->unk_02;
        s32 y = obj->NextY;
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;
        s32 err = -adx - 1;

        for (;;) {
            x += sx;
            if (x == end_x) {
                break;
            }
            err += BRESENHAM_ERR_SCALE * ady;
            if (err >= adx) {
                y += sy;
                err -= BRESENHAM_ERR_SCALE * adx;
            }
            call_draw_tile(x, y);
        }

        /* Final draw at cur position. */
        call_draw_tile(end_x, obj->unk_06);
        return;
    } else if (adx < ady) {
        /* Y-dominant: step along y, conditionally adjust x. */
        s32 x = obj->NextX;
        s32 y = obj->NextY;
        s32 end_y = obj->unk_06;
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;
        s32 err = -ady - 1;

        for (;;) {
            y += sy;
            if (y == end_y) {
                break;
            }
            err += BRESENHAM_ERR_SCALE * adx;
            if (err >= ady) {
                x += sx;
                err -= BRESENHAM_ERR_SCALE * ady;
            }
            call_draw_tile(x, y);
        }

        call_draw_tile(obj->unk_02, obj->unk_06);
        return;
    } else if (dx != 0) {
        /* |dx| == |dy|, diagonal: step both axes every iteration. */
        s32 x = obj->NextX;
        s32 y = obj->NextY;
        s32 end_y = obj->unk_06;
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;

        for (;;) {
            y += sy;
            if (y == end_y) {
                break;
            }
            x += sx;
            call_draw_tile(x, y);
        }

        call_draw_tile(obj->unk_02, obj->unk_06);
        return;
    } else {
        /* Degenerate: dx == 0 and dy == 0, no line to draw. */
        s32 tgt_y = obj->NextY;
        call_draw_tile(obj->unk_02, obj->unk_06);
        return;
    }
}

/* owObject_lineDraw_8030CAC(obj = OWObjectCoords*, ctx = draw context) -> step direction */
Next owObject_lineDraw_8030CAC(void) {
    ow_line_draw(G(Rec_ow_line_draw_obj, R0));
    RETURN_TO_CALLER();
}

/* ── owObject_trailAddTile_8030DA2 ── */
enum {
    TILE_SHIFT = 3,                /* pixel position to tile number */
    TILE_PIXELS = 1 << TILE_SHIFT, /* width and height of a tile */
    TRAIL_MAX_ENTRIES = 16
};

/* One recorded tile of the movement trail; layout as this function uses it. */
typedef struct {
    u16 Tile; /* flattened tile index */
    u8 pad_02[2];
    u32 X; /* pixel x, aligned down to a tile */
    u32 Y; /* pixel y, aligned down to a tile */
    u8 pad_0C[4];
} TrailEntry;

/* The movement trail recorder at dword_2011D10; layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u16 LastTile; /* index of the last tile recorded */
    u8 Pitch;     /* tiles per row used to flatten a position (low bit ignored) */
    u8 RowBias;   /* rows the grid origin is shifted down (halved when used) */
    u8 Count;     /* number of entries recorded so far */
    u8 pad_0B[9];
    u32 BytesUsed; /* bytes of entry data recorded so far */
    TrailEntry Entries[TRAIL_MAX_ENTRIES];
} TrailRecorder;

/* Record the tile containing pixel position (x, y) in the trail recorder.
 * A run of positions over the same tile is recorded only once, and further
 * tiles are ignored once the recorder is full. */
void trail_add_tile(s32 x, s32 y) {
    TrailRecorder *trail = (TrailRecorder *)&dword_2011D10;

    /* Flatten the position into a single tile index: each axis is converted
     * from pixels to tiles and biased (x by half the pitch, y by half the row
     * bias); the pitch's low bit is dropped for the row stride. */
    u32 pitch = trail->Pitch;
    u32 column = (x >> TILE_SHIFT) + (pitch >> 1);
    u32 row = (y >> TILE_SHIFT) + (trail->RowBias >> 1);
    u32 tile = row * (pitch & ~1u) + column;

    u32 count = trail->Count;
    if (trail->LastTile == tile || count + 1 >= TRAIL_MAX_ENTRIES) {
        return; /* same tile as the previous entry, or the recorder is full */
    }

    trail->LastTile = tile;
    trail->Count = count + 1;
    trail->BytesUsed += sizeof(TrailEntry);

    /* Fill the next free entry, indexed by the count from before the increment. */
    TrailEntry *entry = &trail->Entries[count];
    entry->Tile = tile;
    entry->X = x & ~(TILE_PIXELS - 1);
    entry->Y = y & ~(TILE_PIXELS - 1);
}

/* owObject_trailAddTile_8030DA2(r4 = pixel x, r7 = pixel y) -> r0, r4, r5, r7 unchanged.
 * The original only writes the trail recorder and saves/restores those
 * registers, so the adapter simply leaves them alone. */
Next owObject_trailAddTile_8030DA2(void) {
    trail_add_tile((s32)R4, (s32)R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_segmentHitTestOffset_8030E14 ── */
/* battleObject_segmentHitTestOffset_8030E14 — hit-test a segment against a point table and solve the crossing.
 *
 * The segment runs from (x1,y1) to (x2,y2).  The point table holds two
 * reference points.  Mode 1 makes the test one-sided (reference point 1 is
 * not checked).  A hit needs reference point 0 strictly on the negative side
 * of the segment's (extended) line and, unless the test is one-sided,
 * reference point 1 not on that side.  On a hit each axis of the crossing
 * point is solved by dividing the line equation at reference point 0 by the
 * other axis's delta (battleObject_collisionProjectRay_8031048) and
 * un-biasing by reference point 0's coordinates; a miss answers (0,0).  The
 * remaining results carry the working values the original leaves behind on
 * each path. */

enum {
    HIT_TEST_ONE_SIDED = 1 /* mode: only reference point 0 is tested */
};

/* The two reference points, layout as this function uses it. */

typedef struct {
    u32 quotient;  /* battleObject_collisionProjectRay_8031048's solved value */
    u32 remainder; /* the other value it leaves behind */
} DivideResult;

ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);
/* generated wrapper: battleObject_collisionProjectRay_8031048 calls its typed function project_ray_divide directly (C values, no guest registers) */
static inline DivideResult call_axis_divide(u32 dividend, u32 divisor) {
    DivideResult out;
    ProjectRayResult result = project_ray_divide((s32)dividend, (s32)divisor);
    out.quotient = ((u32)result.quotient);
    out.remainder = ((u32)result.remainder);
    return out;
}

/* Sign of the segment's (extended) line at (px,py): negative on one side,
 * positive on the other, zero on the line. */
static s32 line_side(u32 cross, u32 dy, u32 neg_dx, u32 px, u32 py) {
    return cross + px * dy + py * neg_dx;
}

/* Miss: answer (0,0).  The other results keep the last py*neg_dx product, the
 * segment deltas and the mode, and the carried value passes through untouched. */
static SegmentHit miss(u32 last_product, u32 dy, u32 neg_dx, u32 mode, u32 carried_value) {
    SegmentHit hit;
    hit.x = 0;
    hit.y = 0;
    hit.reg4 = last_product;
    hit.reg6 = dy;
    hit.reg7 = neg_dx;
    hit.reg8 = mode;
    hit.reg9 = carried_value;
    return hit;
}

SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value) {
    u32 dy = y2 - y1;              /* segment y delta */
    u32 neg_dx = x1 - x2;          /* negated segment x delta */
    u32 cross = x2 * y1 - x1 * y2; /* constant of the segment's line */

    u32 ref0_x = points->Ref0X;
    u32 ref0_y = points->Ref0Y;

    /* Reference point 0 must lie strictly on the negative side of the line. */
    s32 side0 = line_side(cross, dy, neg_dx, ref0_x, ref0_y);
    if (side0 >= 0) {
        return miss(ref0_y * neg_dx, dy, neg_dx, mode, carried_value);
    }

    /* Unless the test is one-sided, reference point 1 must not be on that
     * side too. */
    if (mode != HIT_TEST_ONE_SIDED) {
        u32 ref1_x = points->Ref1X;
        u32 ref1_y = points->Ref1Y;
        s32 side1 = line_side(cross, dy, neg_dx, ref1_x, ref1_y);
        if (side1 < 0) {
            return miss(ref1_y * neg_dx, dy, neg_dx, mode, carried_value);
        }
    }

    /* Hit: solve one axis at a time, dividing out the other axis's delta.
     * Reference point 0 is read again after each divide, as the original
     * does. */
    DivideResult y_axis = call_axis_divide(0u - (cross + ref0_x * dy), neg_dx);
    ref0_y = points->Ref0Y;
    u32 y = y_axis.quotient - ref0_y;

    DivideResult x_axis = call_axis_divide(0u - (cross + ref0_y * neg_dx), dy);
    ref0_x = points->Ref0X;
    u32 x = x_axis.quotient - ref0_x;

    SegmentHit hit;
    hit.x = x;
    hit.y = y;
    hit.reg4 = x;                /* mirrors the x result */
    hit.reg6 = x_axis.remainder; /* the last divide's leftovers */
    hit.reg7 = x_axis.quotient;
    hit.reg8 = y; /* mirrors the y result */
    hit.reg9 = x;
    return hit;
}

/* battleObject_segmentHitTestOffset_8030E14(r0 = points, r2/r4 = (x1,y1), r3/r5 = (x2,y2), r6 = mode,
 *             r9 passed through on a miss)
 *   -> r0/r1 crossing offset from reference point 0 ((0,0) on a miss),
 *      plus the r4/r6..r9 outputs */
Next battleObject_segmentHitTestOffset_8030E14(void) {
    SegmentHit hit = segment_line_hit(G(SegmentRefPoints, R0), R2, R4, R3, R5, R6, R9);
    R0 = hit.x, R1 = hit.y, R4 = hit.reg4;
    R6 = hit.reg6, R7 = hit.reg7, R8 = hit.reg8, R9 = hit.reg9;
    RETURN_TO_CALLER();
}

/* ── camera_computeScrollDelta_8030E8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);
typedef struct {
    u32 pass_through;
    u32 remainder;
    u32 quotient;
} call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C;
/* generated wrapper: battleObject_collisionProjectRay_8031048 calls its typed function project_ray_divide directly (C values, no guest registers) */
static inline call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C
call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(u32 r2, u32 r6, u32 r7) {
    ProjectRayResult result = project_ray_divide((s32)r6, (s32)r7);
    return (call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C){
        r2, (u32)result.remainder, (u32)result.quotient};
}

/* camera_computeScrollDelta_8030E8C: 08030E8C-08030F04 THUMB, bn6f asm03_0.s:24452
 *
 * Checks the reference point against the object's two boundary edges. Inside them,
 * projects a ray along each axis and returns the scroll deltas from the hits.
 * Outside them, returns zero deltas.
 */

/* One boundary edge: its X and Y coefficients, layout as this function uses it */
/* The two edges that bound the camera, layout as this function uses it */

enum { BOUNDS_MODE_FIRST_EDGE_ONLY = 1 };

/* Out of bounds: zero deltas. The last edge product, dx, dy and the mode are
 * passed back, and the previous X delta is kept. */
static ScrollDelta scroll_out_of_bounds(u32 edge_product, u32 dx, u32 dy, u32 mode, u32 previous_delta_x) {
    ScrollDelta d = {0, 0, edge_product, dx, dy, mode, previous_delta_x};
    return d;
}

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x) {
    u32 dx = ref_b - ref_a;
    u32 dy = pos_a - pos_b;
    u32 cross = pos_b * ref_a - pos_a * ref_b;

    /* First boundary edge: the sum must be negative for the point to be inside */
    u32 first_x_coeff = bounds->first.xCoeff;
    u32 first_y_coeff = bounds->first.yCoeff;
    u32 first_product = first_y_coeff * dy;
    if ((s32)(cross + first_x_coeff * dx + first_product) >= 0) {
        return scroll_out_of_bounds(first_product, dx, dy, mode, previous_delta_x);
    }

    /* Second boundary edge, checked unless the mode asks for the first only */
    if (mode != BOUNDS_MODE_FIRST_EDGE_ONLY) {
        u32 second_x_coeff = bounds->second.xCoeff;
        u32 second_y_coeff = bounds->second.yCoeff;
        u32 second_product = second_y_coeff * dy;
        if ((s32)(cross + second_x_coeff * dx + second_product) < 0) {
            return scroll_out_of_bounds(second_product, dx, dy, mode, previous_delta_x);
        }
    }

    /* Project a ray along X, then along Y, and take the hit offsets */
    u32 x_ray_dividend = 0 - (first_x_coeff * dx + cross);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C x_hit =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(cross, x_ray_dividend, dy);
    u32 delta_y = x_hit.quotient - bounds->first.yCoeff;

    u32 y_ray_dividend = 0 - (bounds->first.yCoeff * dy + x_hit.pass_through);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C y_hit =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(x_hit.pass_through,
                                                                                        y_ray_dividend, dx);
    u32 delta_x = y_hit.quotient - bounds->first.xCoeff;

    ScrollDelta d = {delta_x, delta_y, delta_x, y_hit.remainder, y_hit.quotient, delta_y, delta_x};
    return d;
}

/* camera_computeScrollDelta_8030E8C(r0 = bounds, r2, r3, r4, r5, r6 = mode, r9 passed through)
 *   -> r0, r1, r4, r6, r7, r8, r9 */
Next camera_computeScrollDelta_8030E8C(void) {
    ScrollDelta d = camera_scroll_delta(G(CameraBounds, R0), R2, R3, R4, R5, R6, R9);
    R0 = d.delta_x, R1 = d.delta_y, R4 = d.r4, R6 = d.r6;
    R7 = d.r7, R8 = d.r8, R9 = d.r9;
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_8030F04 ── */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);

/* Coordinate indices in the box's array of 32-bit words. */
enum { BOX_A_X = 0, BOX_A_Y = 1, BOX_B_X = 3, BOX_B_Y = 4 };

/* A miss preserves the segment direction and previous horizontal offset. */
static TextboxRayResult textbox_miss(u32 edge_product, u32 dx, u32 dy, u32 mode, u32 previous_offset_x) {
    return (TextboxRayResult){.offset_x = 0,
                              .offset_y = 0,
                              .offset_x_or_edge_product = edge_product,
                              .direction_x = dx,
                              .direction_y = dy,
                              .offset_y_or_mode = mode,
                              .saved_offset_x = previous_offset_x};
}

/* Test the box corners against the segment and project both offsets. */
TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x) {
    u32 dx = end_x - start_x;
    u32 dy = end_y - start_y;
    u32 line_constant = start_y * start_x - end_y * end_x;

    /* Corner A must lie on the positive side of the segment. */
    u32 corner_a_x = box[BOX_A_X];
    u32 edge_a_y = box[BOX_A_Y] * dy;
    u32 edge_a_x = line_constant + corner_a_x * dx;

    if ((s32)(edge_a_x + edge_a_y) <= 0) {
        return textbox_miss(edge_a_y, dx, dy, mode, previous_offset_x);
    }

    /* Mode 1 skips the opposite corner test. */
    if (mode != 1) {
        u32 corner_b_x = box[BOX_B_X];
        u32 edge_b_y = box[BOX_B_Y] * dy;

        if ((s32)(line_constant + corner_b_x * dx + edge_b_y) > 0) {
            return textbox_miss(edge_b_y, dx, dy, mode, previous_offset_x);
        }
    }

    /* Find the vertical offset from corner A. */
    u32 vertical_numerator = -(box[BOX_A_X] * dx + line_constant);
    ProjectRayResult vertical = project_ray_divide(vertical_numerator, dy);
    u32 offset_y = vertical.quotient - box[BOX_A_Y];

    /* Then the horizontal offset from the same corner. */
    u32 horizontal_numerator = -(box[BOX_A_Y] * dy + line_constant);
    ProjectRayResult horizontal = project_ray_divide(horizontal_numerator, dx);
    u32 offset_x = horizontal.quotient - box[BOX_A_X];

    return (TextboxRayResult){.offset_x = offset_x,
                              .offset_y = offset_y,
                              .offset_x_or_edge_product = offset_x,
                              .direction_x = horizontal.remainder,
                              .direction_y = horizontal.quotient,
                              .offset_y_or_mode = offset_y,
                              .saved_offset_x = offset_x};
}

Next battle_runTextboxUpdateAndSetStateBit1_8030F04(void) {
    TextboxRayResult result = textbox_projectRaysAcrossSegment(G(u32, R0), R4, R3, R5, R2, R6, R9);
    R0 = result.offset_x, R1 = result.offset_y;
    R4 = result.offset_x_or_edge_product;
    R6 = result.direction_x, R7 = result.direction_y;
    R8 = result.offset_y_or_mode, R9 = result.saved_offset_x;
    RETURN_TO_CALLER();
}

/* ── battle_scrollHitTestLineVsWedge_8030F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);
typedef struct {
    u32 value;
    u32 value2;
    u32 value3;
} call_sub_8031048_result;
/* generated wrapper: battleObject_collisionProjectRay_8031048 calls its typed function project_ray_divide directly (C values, no guest registers) */
static inline call_sub_8031048_result call_sub_8031048(u32 r2, u32 r6, u32 r7) {
    ProjectRayResult result = project_ray_divide((s32)r6, (s32)r7);
    return (call_sub_8031048_result){r2, (u32)result.remainder, (u32)result.quotient};
}

/* The two edge points of the wedge, layout as this function uses it. */

enum {
    TEST_FIRST_EDGE_ONLY = 1,
};

/* Results of the hit test. Besides the two offsets, it carries the working values
 * that the original leaves behind, which differ between a hit and a miss_battle_scrollHitTestLineVsWedge_8030F7C. */

/* battle_scrollHitTestLineVsWedge_8030F7C: line-vs-wedge hit test.
 * The line runs from (xA, yA) to (xB, yB). Each wedge edge point is checked for
 * the side of the line it lies on. On a miss_battle_scrollHitTestLineVsWedge_8030F7C both offsets are 0.
 * TEST_FIRST_EDGE_ONLY checks only edge 0; otherwise both edges must have the right sign.
 * previousOffsetX is handed back unchanged on a miss_battle_scrollHitTestLineVsWedge_8030F7C. */
LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX) {
    /* direction of the line and the 2-D cross product of its end points */
    u32 dy = yB - xB;
    u32 dx = xA - yA;
    u32 cross = yA * xB - xA * yB;

    /* side of the line that edge point 0 is on (signed compare) */
    u32 edge0X = wedge->Edge0X;
    u32 edge0Y = wedge->Edge0Y;
    s32 side0 = cross + edge0X * dy + edge0Y * dx;

    if (side0 <= 0) {
        LineWedgeHit miss_battle_scrollHitTestLineVsWedge_8030F7C = {0,  0,        edge0Y * dx,    dy,
                                                                     dx, testMode, previousOffsetX};
        return miss_battle_scrollHitTestLineVsWedge_8030F7C;
    }

    /* edge point 1 must be on the other side */
    if (testMode != TEST_FIRST_EDGE_ONLY) {
        u32 edge1X = wedge->Edge1X;
        u32 edge1Y = wedge->Edge1Y;
        s32 side1 = cross + edge1X * dy + edge1Y * dx;
        if (side1 > 0) {
            LineWedgeHit miss_battle_scrollHitTestLineVsWedge_8030F7C = {0,  0,        edge1Y * dx,    dy,
                                                                         dx, testMode, previousOffsetX};
            return miss_battle_scrollHitTestLineVsWedge_8030F7C;
        }
    }

    /* hit: project from edge point 0, first for the Y offset, then for the X offset */
    u32 numeratorY = -(edge0X * dy + cross);
    call_sub_8031048_result projectionY = call_sub_8031048(cross, numeratorY, dx);
    u32 offsetY = projectionY.value3 - wedge->Edge0Y;

    u32 numeratorX = -(wedge->Edge0Y * dx + projectionY.value);
    call_sub_8031048_result projectionX = call_sub_8031048(projectionY.value, numeratorX, dy);
    u32 offsetX = projectionX.value3 - wedge->Edge0X;

    LineWedgeHit hit = {offsetX, offsetY, offsetX, projectionX.value2, projectionX.value3, offsetY, offsetX};
    return hit;
}

Next battle_scrollHitTestLineVsWedge_8030F7C(void) {
    LineWedgeHit hit = hit_test_line_vs_wedge(G(ScrollWedge, R0), R2, R3, R4, R5, R6, R9);
    R0 = hit.offsetX, R1 = hit.offsetY, R4 = hit.lastProductOrOffsetX, R6 = hit.lineDyOrRemainder,
    R7 = hit.lineDxOrQuotient, R8 = hit.testModeOrOffsetY, R9 = hit.offsetXOrPrevious;
    RETURN_TO_CALLER();
}

/* ── battleObject_collisionProjectRay_8031048 ── */
/* Divide the ray dividend by the step divisor. Both the quotient and
 * remainder take the sign determined by the two operands. */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor) {
    ProjectRayResult result;
    u32 steps = 0;
    bool negate = false;

    /* A zero divisor leaves the dividend untouched. */
    if (divisor == 0) {
        result.remainder = dividend;
        result.quotient = 0;
        return result;
    }

    /* Each negative operand flips the sign of both results. */
    if (dividend < 0) {
        dividend = 0u - dividend;
        negate = !negate;
    }
    if (divisor < 0) {
        divisor = 0u - divisor;
        negate = !negate;
    }

    if (dividend < 0 || divisor < 0) {
        /* INT_MIN stays negative after negation. Preserve the original
         * signed comparison and wrapping subtraction in this case. */
        while (dividend >= divisor) {
            dividend = dividend - divisor;
            steps++;
        }
    } else {
        steps = dividend / divisor;
        dividend %= divisor;
    }

    if (negate) {
        steps = 0u - steps;
        dividend = 0u - dividend;
    }

    result.remainder = dividend;
    result.quotient = steps;
    return result;
}

/* battleObject_collisionProjectRay_8031048(r6 = dividend, r7 = divisor) -> r6 remainder, r7 quotient. */
Next battleObject_collisionProjectRay_8031048(void) {
    ProjectRayResult result = project_ray_divide((s32)R6, (s32)R7);
    R6 = result.remainder;
    R7 = result.quotient;
    RETURN_TO_CALLER();
}

/* ── sub_8031078 ── */
/*
 * sub_8031078: Proposed name: math_divideRoundSigned_8031078. Divides one signed value by another by repeated
 * subtraction and returns the quotient rounded to the nearest whole number
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08031078-080310B0 THUMB, bn6f asm03_0.s:25137). Contract: inputs r6 r7 lr; outputs nz c v r2 r3 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031078_typed) */
static Next L_sub_8031078(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r2 = R2, r3 = R3, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08031078:;
    /* 08031078: push {r2,r3,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r2);
        ST32(a + 4, r3);
        ST32(a + 8, lr);
    }
    /* 0803107A: mov r2, #0 */
    r2 = 0;
    /* 0803107C: mov r3, #0 */
    r3 = 0;
    /* 0803107E: cmp r7, #0 */
    if (r7 == 0) {
        goto L_0803109C;
    }
    /* 08031080: beq loc_803109C */
    /* 08031082: cmp r6, #0 */
    if ((s32)r6 >= (s32)0) {
        goto L_0803108A;
    }
    /* 08031084: bge loc_803108A */
    /* 08031086: neg r6, r6 */
    r6 = 0 - r6;
    /* 08031088: mvn r3, r3 */
    r3 = ~r3;
L_0803108A:;
    /* 0803108A: cmp r7, #0 */
    if ((s32)r7 >= (s32)0) {
        goto L_08031092;
    }
    /* 0803108C: bge loc_8031092 */
    /* 0803108E: neg r7, r7 */
    r7 = 0 - r7;
    /* 08031090: mvn r3, r3 */
    r3 = ~r3;
L_08031092:;
    /* 08031092: cmp r6, r7 */
    if ((s32)r6 < (s32)r7) {
        goto L_0803109C;
    }
    /* 08031094: blt loc_803109C */
    /* 08031096: sub r6, r6, r7 */
    r6 = r6 - r7;
    /* 08031098: add r2, #1 */
    r2 = r2 + 1;
    /* 0803109A: b loc_8031092 */
    goto L_08031092;
L_0803109C:;
    /* 0803109C: lsr r7, r7, #1 */
    r7 = (r7 >> 1);
    /* 0803109E: cmp r6, r7 */
    if ((s32)r6 < (s32)r7) {
        goto L_080310A4;
    }
    /* 080310A0: blt loc_80310A4 */
    /* 080310A2: add r2, #1 */
    r2 = r2 + 1;
L_080310A4:;
    /* 080310A4: mov r7, r2 */
    r7 = r2;
    /* 080310A6: cmp r3, #0 */
    nz = SUBS(r3, 0);
    /* 080310A8: beq locret_80310AE */
    if (COND_EQ) {
        goto L_080310AE;
    }
    /* 080310AA: neg r7, r7 */
    r7 = 0 - r7;
    /* 080310AC: neg r6, r6 */
    r6 = SUBS(0, r6);
    nz = r6;
L_080310AE:;
    /* 080310AE: pop {r2,r3,pc} */
    {
        u32 a = SP;
        r2 = LD32(a);
        r3 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r6,
 * r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031078_typed(u32 a6, u32 a7) {
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8031078);
    LR = return_address;
}

/*
 * sub_8031078(r6 = a6, r7 = a7) -> nothing. The other results its contract lists (nz c v r2 r3 r6 r7) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sub_8031078(void) {
    sub_8031078_typed(R6, R7);
    return DONE;
}

/* ── camera_moveByDelta_80310B0 ── */
/* Result of camera_move_by_delta: whether the camera moved, the limits block
 * address, the new Y position, and the two operands of the add that decides
 * the carry and overflow flags. */

/* Scale the delta into camera units and add it to the camera position,
 * plus the offsets from the limits block. The limits address and Y position
 * passed in are returned unchanged when nothing moves. */
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in) {
    u32 dx = dx_raw << 14;
    u32 dy = dy_raw << 14;
    Rec_camera_move_by_delta_camera *camera;
    u32 x, y, y_offset, new_y;

    if (dx == 0 && dy == 0) {
        /* Nothing to move. The original's final compare with zero leaves carry
         * set and overflow clear, and adding -1 and 1 gives the same flags. */
        return (CameraDeltaResult){0, limits_in, y_in, -1, 1};
    }

    camera = dword_200F3D0;

    /* X position: add the delta and the limits-block offset. */
    x = camera->unk_00 + dx;
    x += dword_200F3F8;
    camera->unk_00 = x;

    /* Y position: same, using the second offset. The flags come from the
     * final add, so keep its operands for the adapter. */
    y = camera->unk_04 + dy;
    y_offset = dword_200F3FC;
    new_y = y + y_offset;
    camera->unk_04 = new_y;

    return (CameraDeltaResult){1, A_dword_200F3E0, new_y, y, y_offset};
}

/* camera_moveByDelta_80310B0: r0 = dx, r1 = dy */
Next camera_moveByDelta_80310B0(void) {
    CameraDeltaResult res = camera_move_by_delta(R0, R1, R4, R6);
    R3 = res.moved;
    R6 = res.camera_y;
    RETURN_TO_CALLER();
}

/* ── sprite_worldToScreenPos_80310EC ── */
/* Converts a world-space position to screen space. Each world value is 18.14
 * fixed point (>> 14). The view offsets are in pixels, scaled by << 2 here as
 * in the original. Writes the four screen coordinates (left, top, right,
 * bottom) into the sprite. */
static u32 fixed_to_pixels(u32 fixedValue) {
    return (s32)fixedValue >> 14;
}

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos) {
    Rec_sprite_worldToScreenPos_view *view = owner->view;
    u32 viewX = view->unk_04 << 2;
    u32 viewY = view->unk_08 << 2;

    /* Left edge: world X plus the sprite's X offset, minus the view X. */
    sprite->left = fixed_to_pixels(worldPos->unk_00 + sprite->worldOffsetX) - viewX;
    /* Top edge: world Y plus the sprite's Y offset, minus the view Y. */
    sprite->top = fixed_to_pixels(worldPos->unk_04 + sprite->worldOffsetY) - viewY;
    /* Right edge: world X2 minus the view X. */
    sprite->right = fixed_to_pixels(worldPos->unk_0C) - viewX;
    /* Bottom edge: world Y2 minus the view Y. */
    sprite->bottom = fixed_to_pixels(worldPos->unk_10) - viewY;
}

Next sprite_worldToScreenPos_80310EC(void) {
    sprite_worldToScreenPos(G(SpriteScreenBox, R0), G(SpriteViewOwner, R5), G(Rec_scroll_accumulate_step_srcBlock, R6));
    RETURN_TO_CALLER();
}

/* ── sub_8031122 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Clear two words of the screen position block at dword_200F3E0, then project
 * the world position into it for the given view owner.
 * Returns the address of the block. */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner) {
    SpriteScreenBox *screenBox = (SpriteScreenBox *)dword_200F3E0;

    screenBox->worldOffsetX = 0;
    screenBox->worldOffsetY = 0;

    sprite_worldToScreenPos(screenBox, viewOwner, worldPos);
    return (SpriteScreenBox *)dword_200F3E0;
}

/* sub_8031122(r0 = world position, r5 = view owner) -> r0 = screen position block */
Next sub_8031122(void) {
    R0 = (u32)(uintptr_t)reset_and_project_sprite(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyShakeOffsetAndProject_8031136 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Keep the shake offset of the position, then project the position to screen coordinates.
 * Returns the address of the screen projection block. */
u32 *applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner) {
    s32 shakeX = coords->WorldX - coords->CameraX;
    dword_200F3F8 = shakeX;

    s32 shakeY = coords->WorldY - coords->CameraY;
    dword_200F3FC = shakeY;

    /* Keep the shake only when both axes have the same positive offset. */
    if (shakeX <= 0 || shakeX != shakeY) {
        shakeX = 0;
        shakeY = 0;
    }

    dword_200F3F8 = shakeX;
    dword_200F3FC = shakeY;

    sprite_worldToScreenPos((SpriteScreenBox *)dword_200F3E0, owner, (Rec_scroll_accumulate_step_srcBlock *)coords);
    return dword_200F3E0;
}

Next battleObject_applyShakeOffsetAndProject_8031136(void) {
    R0 = (u32)(uintptr_t)applyShakeOffsetAndProject(G(ShakeCoords, R0), G(SpriteViewOwner, R5));
    RETURN_TO_CALLER();
}

/* ── battle_scrollAccumulateStep_8031176 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Scroll accumulator update: store the offset between the source block and its
 * scroll reference, then convert the source position to screen coordinates.
 * Returns the address of the scroll work area. */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner) {
    s32 dx, dy;

    /* Offset between the source block and the scroll reference, per axis. */
    dx = srcBlock->unk_00 - srcBlock->unk_0C;
    dword_200F3F8 = dx;
    dy = srcBlock->unk_04 - srcBlock->unk_10;
    dword_200F3FC = dy;

    /* Keep the offset only when both axes are negative and equal; otherwise clear it. */
    if (dx < 0 && dy < 0 && dx == dy) {
        dword_200F3F8 = dx;
        dword_200F3FC = dy;
    } else {
        dword_200F3F8 = 0;
        dword_200F3FC = 0;
    }

    sprite_worldToScreenPos((SpriteScreenBox *)dword_200F3E0, owner, srcBlock);
    return (SpriteScreenBox *)dword_200F3E0;
}

/* battle_scrollAccumulateStep_8031176(r0 = source block, r5 = view owner) -> r0 = scroll work area */
Next battle_scrollAccumulateStep_8031176(void) {
    /* Hold the return address across the call. */
    u32 returnAddr = LR;
    R0 = (u32)(uintptr_t)scroll_accumulate_step(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5));
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── scroll_updateObjectDelta_80311B6 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Store the object's movement since its last recorded position as the scroll
 * delta (a diagonal move, with both axes nonzero, is dropped), then convert the
 * object's world position to screen coordinates in the shared sprite state.
 * Returns the address of that sprite state. */
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner) {
    dword_200F3F8 = obj->unk_00 - obj->unk_0C;
    dword_200F3FC = obj->unk_04 - obj->unk_10;

    u32 delta_x = dword_200F3F8;
    u32 delta_y = dword_200F3FC;
    if (delta_x != 0 && delta_y != 0) {
        dword_200F3F8 = 0;
        dword_200F3FC = 0;
    } else {
        /* the game writes the unchanged delta back */
        dword_200F3F8 = delta_x;
        dword_200F3FC = delta_y;
    }

    sprite_worldToScreenPos((SpriteScreenBox *)dword_200F3E0, owner, obj);
    return (SpriteScreenBox *)dword_200F3E0;
}

/* scroll_updateObjectDelta_80311B6(r0 = object position record, r5 = view owner) -> r0 = sprite state address */
Next scroll_updateObjectDelta_80311B6(void) {
    R0 = (u32)(uintptr_t)update_scroll_delta(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80311F4 ── */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb);
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    HIT_AREA_SIZE = 0x20,       /* extent of the diagonal line used by both hit tests */
    SEGMENT_HIT_MODE = 1,       /* mode of the segment/line crossing test */
    CAMERA_NUDGE_DONE_FLAGS = 3 /* bits 0 and 1, set whether or not there was a hit */
};

/* "neg ; lsr #1 ; neg" on the crossing offset, matching the original's bit pattern. */
static u32 neg_lsr1_neg(u32 value) {
    return 0u - ((0u - value) >> 1);
}

/* Project the position to the screen and, if it is past the hit line, nudge the
 * camera by half of the crossing offset of its latest movement. */
CameraNudgeResult_sub_80311F4 nudge_camera_on_panel_hit(Rec_scroll_accumulate_step_srcBlock *position,
                                                        SpriteViewOwner *viewOwner, u32 carriedValue, u32 flags) {
    CameraNudgeResult_sub_80311F4 result;
    SpriteScreenBox *screenPos = reset_and_project_sprite(position, viewOwner);

    result.camera = (CameraDeltaResult){0};
    if (battleObject_panelHitHead((Rec_battleObject_panelHitHead_obj *)screenPos, 0, HIT_AREA_SIZE, HIT_AREA_SIZE, 0)
            .hit != 0) {
        SpriteScreenBox *deltaPos = update_scroll_delta(position, viewOwner);
        SegmentHit hit = segment_line_hit((SegmentRefPoints *)deltaPos, 0, HIT_AREA_SIZE, HIT_AREA_SIZE, 0,
                                          SEGMENT_HIT_MODE, carriedValue);
        result.camera = camera_move_by_delta(neg_lsr1_neg(hit.x), neg_lsr1_neg(hit.y), hit.reg4, hit.reg6);
    }

    result.flags = flags | CAMERA_NUDGE_DONE_FLAGS;
    return result;
}

Next sub_80311F4(void) {
    u32 position = R0, savedSecond = R1, savedThird = R2, viewOwner = R5;
    CameraNudgeResult_sub_80311F4 nudge =
        nudge_camera_on_panel_hit(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5), R9, R12);
    R0 = position, R1 = savedSecond, R2 = savedThird, R5 = viewOwner;
    R3 = nudge.camera.moved;
    R12 = nudge.flags;
    SET_FLAGS_NZ(nudge.flags);
    RETURN_TO_CALLER();
}

/* ── camera_initAndActivate_803123E ── */
/* Constants of the camera init. */
enum {
    CAMERA_CENTER_EXTENT = 0x20, /* scroll extent of a centered view */
    CAMERA_SINGLE_POINT = 1,     /* scroll delta mode: check only the first point */
    CAMERA_ACTIVE_BIT = 1 << 0,  /* status: camera is active */
    CAMERA_READY_BIT = 1 << 1,   /* status: camera is ready */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
/* generated wrapper: sub_8031122 calls its typed function reset_and_project_sprite directly (C values, no guest registers) */
static inline u32 call_sub_8031122(Rec_scroll_accumulate_step_srcBlock *worldPos, u32 viewOwner) {
    return (u32)(uintptr_t)reset_and_project_sprite(worldPos, G(SpriteViewOwner, viewOwner));
}

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
typedef struct {
    u32 scrollX;
    u32 scrollY;
} call_camera_computeScrollDelta_8030E8C_result;
/* generated wrapper: camera_computeScrollDelta_8030E8C calls its typed function camera_scroll_delta directly (C values, no guest registers) */
static inline call_camera_computeScrollDelta_8030E8C_result call_camera_computeScrollDelta_8030E8C(u32 bounds,
                                                                                                   u32 pos_a, u32 pos_b,
                                                                                                   u32 ref_a, u32 ref_b,
                                                                                                   u32 mode) {
    ScrollDelta result = camera_scroll_delta(G(CameraBounds, bounds), pos_a, pos_b, ref_a, ref_b, mode, 0);
    return (call_camera_computeScrollDelta_8030E8C_result){result.delta_x, result.delta_y};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* Start the camera with a centered scroll, then flag it active.
 * setupArg (world position) and cameraArg (view owner) are projected to the
 * screen. The scroll delta is halved and applied to the camera. The active and
 * ready bits are set on the way out. */
CameraInitResult camera_initAndActivate(Rec_scroll_accumulate_step_srcBlock *setupArg, u32 entryArg1, u32 entryArg2,
                                        u32 cameraArg, u32 statusWord) {
    CameraInitResult out;

    u32 scrollBase = call_sub_8031122(setupArg, cameraArg);

    /* Centered scroll: zero origin, centered extents */
    call_camera_computeScrollDelta_8030E8C_result delta = call_camera_computeScrollDelta_8030E8C(
        scrollBase, 0, CAMERA_CENTER_EXTENT, 0, CAMERA_CENTER_EXTENT, CAMERA_SINGLE_POINT);

    u32 deltaX = delta.scrollX >> 1;
    s32 deltaY = (s32)delta.scrollY >> 1;

    u32 moved = call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(deltaX, deltaY);

    out.setupArg = (uintptr_t)setupArg;
    out.entryArg1 = entryArg1;
    out.entryArg2 = entryArg2;
    out.moveResult = moved;
    out.cameraArg = cameraArg;
    out.statusWord = statusWord | CAMERA_ACTIVE_BIT | CAMERA_READY_BIT;
    return out;
}

/* camera_initAndActivate_803123E(r0, r5, r12) -> r0 r1 r2 r3 r5 r12 */
Next camera_initAndActivate_803123E(void) {
    CameraInitResult result = camera_initAndActivate(G(Rec_scroll_accumulate_step_srcBlock, R0), R1, R2, R5, R12);
    R0 = result.setupArg;
    R1 = result.entryArg1;
    R2 = result.entryArg2;
    R3 = result.moveResult;
    R5 = result.cameraArg;
    R12 = result.statusWord;
    RETURN_TO_CALLER();
}

/* ── battle_advanceCinematicCameraByTextboxCharCount_8031264 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
/* generated wrapper: sub_8031122 calls its typed function reset_and_project_sprite directly (C values, no guest registers) */
static inline u32 call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(
    Rec_scroll_accumulate_step_srcBlock *worldPos, u32 viewOwner) {
    return (u32)(uintptr_t)reset_and_project_sprite(worldPos, G(SpriteViewOwner, viewOwner));
}

TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
typedef struct {
    u32 delta_x;
    u32 delta_y;
} call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result;
/* generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 calls its typed function textbox_projectRaysAcrossSegment directly (C values, no guest registers) */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result
call_battle_runTextboxUpdateAndSetStateBit1_8030F04(u32 box, u32 end_y, u32 start_y, u32 start_x, u32 end_x, u32 mode) {
    TextboxRayResult result = textbox_projectRaysAcrossSegment(G(u32, box), start_x, start_y, end_x, end_y, mode, 0);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result){result.offset_x, result.offset_y};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(u32 dx_raw,
                                                                                                          u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* Window extent passed to the textbox update in both the horizontal and vertical slots. */
static const u32 TEXTBOX_WINDOW_SPAN = 0x20;
/* Low two bits of the status word that the caller reads. */
static const u32 CINEMATIC_STATUS_BITS = 3;

CinematicCameraResult advance_cinematic_camera_by_textbox(Rec_scroll_accumulate_step_srcBlock *char_count,
                                                          u32 saved_arg1, u32 saved_arg2, u32 camera_context,
                                                          u32 status_word) {
    CinematicCameraResult out;

    /* Textbox progress feeds the update; the first call's result is the textbox position. */
    u32 textbox_progress =
        call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(char_count, camera_context);
    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04(textbox_progress, 0, TEXTBOX_WINDOW_SPAN, 0,
                                                            TEXTBOX_WINDOW_SPAN, 1);

    /* Halve the horizontal delta, keeping the sign of the negated value. */
    u32 dx = 0u - textbox.delta_x;
    dx = dx >> 1;
    dx = 0u - dx;

    /* Halve the vertical delta. */
    u32 dy = textbox.delta_y >> 1;

    u32 camera = call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(dx, dy);

    /* Inputs come back unchanged; the camera's first position word is the output; set the status bits. */
    out.char_count = (uintptr_t)char_count;
    out.saved_arg1 = saved_arg1;
    out.saved_arg2 = saved_arg2;
    out.camera_pos_a = camera;
    out.camera_context = camera_context;
    out.status_word = status_word | CINEMATIC_STATUS_BITS;
    return out;
}

/* battle_advanceCinematicCameraByTextboxCharCount_8031264 (r0 r5 r12 lr -> r0 r1 r2 r3 r5 r12) */
Next battle_advanceCinematicCameraByTextboxCharCount_8031264(void) {
    CinematicCameraResult res =
        advance_cinematic_camera_by_textbox(G(Rec_scroll_accumulate_step_srcBlock, R0), R1, R2, R5, R12);
    R0 = res.char_count;
    R1 = res.saved_arg1;
    R2 = res.saved_arg2;
    R3 = res.camera_pos_a;
    R5 = res.camera_context;
    R12 = res.status_word;
    RETURN_TO_CALLER();
}

/* ── camera_panOnScrollLineTest_803128E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
/* generated wrapper: sub_8031122 calls its typed function reset_and_project_sprite directly (C values, no guest registers) */
static inline u32 *call_sub_8031122_sub_803128E(Rec_scroll_accumulate_step_srcBlock *r0, u32 r5) {
    return (u32 *)reset_and_project_sprite(r0, G(SpriteViewOwner, r5));
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC(u32 *point, u32 y2, u32 y1, u32 x1, u32 x2) {
    return math_point_left_of_line(point, y2, y1, x1, x2).leftOfLine;
}

SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
/* generated wrapper: scroll_updateObjectDelta_80311B6 calls its typed function update_scroll_delta directly (C values, no guest registers) */
static inline u32 call_sub_80311B6(Rec_scroll_accumulate_step_srcBlock *obj, u32 owner) {
    return (u32)(uintptr_t)update_scroll_delta(obj, G(SpriteViewOwner, owner));
}

LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
typedef struct {
    u32 offsetX;
    u32 offsetY;
} call_battle_scrollHitTestLineVsWedge_8030F7C_result;
/* generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C calls its typed function hit_test_line_vs_wedge directly (C values, no guest registers) */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result call_battle_scrollHitTestLineVsWedge_8030F7C(
    u32 wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode) {
    LineWedgeHit result = hit_test_line_vs_wedge(G(ScrollWedge, wedge), xA, yA, xB, yB, testMode, 0);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result){result.offsetX, result.offsetY};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_sub_803128E(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* camera_panOnScrollLineTest_803128E: 0803128E-080312D0 THUMB, bn6f asm03_0.s:25060
 * Probes a point against a scroll line. If the point lies to the left of that line,
 * it runs the line-vs-wedge hit test and nudges the camera by half the hit result.
 * Either way, bit 0 and bit 1 of the camera-state word are set on return.
 * The world position, the view owner and two other caller values are returned unchanged.
 */
enum {
    SCROLL_LINE_SPAN = 0x20,          /* the line runs from (0, span) to (span, 0) */
    HIT_TEST_FIRST_POINT_ONLY = 1,    /* wedge hit test mode that skips the second point */
    CAMERA_STATE_PAN_CHECKED_BITS = 3 /* bits 0 and 1 of the camera-state word */
};

ScrollCheckResult scroll_check_and_nudge_camera(Rec_scroll_accumulate_step_srcBlock *worldPos, u32 passThroughA,
                                                u32 passThroughB, u32 viewOwner, u32 cameraState) {
    ScrollCheckResult result;

    /* Project the point to the screen, then test it against the scroll line. */
    u32 *screenPos = call_sub_8031122_sub_803128E(worldPos, viewOwner);
    u32 isLeftOfLine = call_math_pointLeftOfLineTest_80315DC(screenPos, 0, SCROLL_LINE_SPAN, SCROLL_LINE_SPAN, 0);

    result.cameraMoveValue = 0;
    if (isLeftOfLine != 0) {
        /* Point is left of the line: run the wedge hit test, then nudge the camera. */
        u32 wedge = call_sub_80311B6(worldPos, viewOwner);
        call_battle_scrollHitTestLineVsWedge_8030F7C_result hit = call_battle_scrollHitTestLineVsWedge_8030F7C(
            wedge, 0, SCROLL_LINE_SPAN, SCROLL_LINE_SPAN, 0, HIT_TEST_FIRST_POINT_ONLY);
        result.cameraMoveValue = call_camera_moveByDelta_80310B0_sub_803128E(hit.offsetX >> 1, hit.offsetY >> 1);
    }

    result.worldPos = (uintptr_t)worldPos;
    result.passThroughA = passThroughA;
    result.passThroughB = passThroughB;
    result.viewOwner = viewOwner;
    result.cameraState = cameraState | CAMERA_STATE_PAN_CHECKED_BITS;
    return result;
}

/* Thin adapter: r0 r1 r2 r5 r12 in; r0 r1 r2 r3 r5 r12 out. */
Next camera_panOnScrollLineTest_803128E(void) {
    ScrollCheckResult out = scroll_check_and_nudge_camera(G(Rec_scroll_accumulate_step_srcBlock, R0), R1, R2, R5, R12);
    R0 = out.worldPos;
    R1 = out.passThroughA;
    R2 = out.passThroughB;
    R3 = out.cameraMoveValue;
    R5 = out.viewOwner;
    R12 = out.cameraState;
    RETURN_TO_CALLER();
}

/* ── sub_80312D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
/* generated wrapper: scroll_updateObjectDelta_80311B6 calls its typed function update_scroll_delta directly (C values, no guest registers) */
static inline u32 call_sub_80311B6_sub_80312D0(Rec_scroll_accumulate_step_srcBlock *obj, u32 owner) {
    return (u32)(uintptr_t)update_scroll_delta(obj, G(SpriteViewOwner, owner));
}

SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value);
typedef struct {
    u32 hit_x;
    u32 hit_y;
} call_sub_8030E14_result_sub_80312D0;
/* generated wrapper: battleObject_segmentHitTestOffset_8030E14 calls its typed function segment_line_hit directly (C values, no guest registers) */
static inline call_sub_8030E14_result_sub_80312D0 call_sub_8030E14_sub_80312D0(u32 points, u32 x1, u32 x2, u32 y1,
                                                                               u32 y2, u32 mode) {
    SegmentHit result = segment_line_hit(G(SegmentRefPoints, points), x1, y1, x2, y2, mode, 0);
    return (call_sub_8030E14_result_sub_80312D0){result.x, result.y};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_sub_80312D0(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* Halve a signed camera offset the way the original does: negate, shift right
 * logically by one, negate again. */
static u32 halve_camera_offset(u32 offset) {
    return -(-offset >> 1);
}

/* The probe reaches this many pixels to either side of the reference point;
 * the state bits are the ones the nudge sets. */
enum {
    PROBE_OFFSET_PIXELS = 0x20,
    NUDGE_STATE_BITS = 0x3,
};

/* Update the scroll delta, hit-test a fixed probe at the resulting point,
 * halve the hit offset, and nudge the camera by that amount. */
CameraNudgeResult camera_nudge(Rec_scroll_accumulate_step_srcBlock *scroll_source, u32 view_owner, u32 state_word) {
    u32 target = call_sub_80311B6_sub_80312D0(scroll_source, view_owner);

    /* Probe from (0, 0) to (+offset, -offset) in step mode 1 */
    call_sub_8030E14_result_sub_80312D0 probe =
        call_sub_8030E14_sub_80312D0(target, 0, PROBE_OFFSET_PIXELS, 0, -PROBE_OFFSET_PIXELS, 1);

    u32 dx = halve_camera_offset(probe.hit_x);
    u32 dy = halve_camera_offset(probe.hit_y);

    CameraNudgeResult out;
    out.moved_pos = call_camera_moveByDelta_80310B0_sub_80312D0(dx, dy);
    out.state_word = state_word | NUDGE_STATE_BITS;
    return out;
}

/* sub_80312D0: thin adapter. */
Next sub_80312D0(void) {
    /* register form: the callees may overwrite LR and the argument registers, so the
     * caller's return address and the preserved registers are saved here and restored before returning */
    u32 return_addr = LR;
    u32 kept_arg0 = R0, kept_arg1 = R1, kept_arg2 = R2, kept_arg5 = R5;

    CameraNudgeResult out = camera_nudge(G(Rec_scroll_accumulate_step_srcBlock, R0), R5, R12);
    R0 = kept_arg0, R1 = kept_arg1, R2 = kept_arg2, R5 = kept_arg5;
    R3 = out.moved_pos, R12 = out.state_word;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── camera_moveByHalfScrollDelta_8031302 ── */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    /* the boundary line runs from (0, -0x20) to (0x20, 0) */
    FOLLOW_LINE_START_X = 0,
    FOLLOW_LINE_START_Y = -0x20,
    FOLLOW_LINE_END_X = 0x20,
    FOLLOW_LINE_END_Y = 0,
    CHECK_FIRST_POINT_ONLY = 1,
    FOLLOW_STEP_DONE_BITS = 0x3
};

/* Camera follow step: project the world position to the screen, compute the scroll correction against the
 * boundary line, and move the camera by half of it. The Y component is negated before and after the
 * halving. Returns the step flags with bits 0-1 set, and what the camera move reported. */
FollowStepResult camera_follow_scroll_step(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner,
                                           u32 previousDeltaX, u32 stepFlags) {
    SpriteScreenBox *screenBox = reset_and_project_sprite(worldPos, viewOwner);

    ScrollDelta scroll =
        camera_scroll_delta((const CameraBounds *)screenBox, FOLLOW_LINE_START_X, FOLLOW_LINE_END_X,
                            FOLLOW_LINE_START_Y, FOLLOW_LINE_END_Y, CHECK_FIRST_POINT_ONLY, previousDeltaX);

    u32 moveX = scroll.delta_x >> 1;
    u32 moveY = 0u - ((0u - scroll.delta_y) >> 1);

    /* the last two arguments of the move only come back in results that this step does not use */
    CameraDeltaResult move = camera_move_by_delta(moveX, moveY, 0, 0);

    return (FollowStepResult){stepFlags | FOLLOW_STEP_DONE_BITS, move.moved};
}

/* camera_moveByHalfScrollDelta_8031302: the original pops r0-r2 and r5 back to their entry values, so the adapter
 * saves them at entry and writes them back before returning. */
Next camera_moveByHalfScrollDelta_8031302(void) {
    u32 in_r0 = R0, in_r1 = R1, in_r2 = R2, in_r5 = R5;
    FollowStepResult step =
        camera_follow_scroll_step(G(Rec_scroll_accumulate_step_srcBlock, in_r0), G(SpriteViewOwner, in_r5), R9, R12);
    R3 = step.moved;
    R12 = step.stepFlags;
    R0 = in_r0, R1 = in_r1, R2 = in_r2, R5 = in_r5;
    RETURN_TO_CALLER();
}

/* ── camera_moveByHalvedDelta_8031330 ── */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    TEXTBOX_START_X = 0x20,
    TEXTBOX_START_Y = 0x20,
    TEXTBOX_END_X = 0x40,
    TEXTBOX_END_Y = 0,
    TEXTBOX_RAY_MODE = 1,
    CAMERA_STEP_DONE_BITS = 3
};

/* Project the sprite to the screen, run the text box update against the resulting box,
 * then nudge the camera by half the returned offsets (the x offset is halved as a negated value).
 * Returns the accumulator with its two low bits set; *camera receives the camera move's result. */
u32 run_textbox_and_camera_step(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner,
                                u32 accumulator, u32 previousOffsetX, CameraDeltaResult *camera) {
    SpriteScreenBox *box = reset_and_project_sprite(worldPos, viewOwner);

    TextboxRayResult textbox =
        textbox_projectRaysAcrossSegment((const volatile u32 *)box, TEXTBOX_START_X, TEXTBOX_START_Y, TEXTBOX_END_X,
                                         TEXTBOX_END_Y, TEXTBOX_RAY_MODE, previousOffsetX);

    u32 deltaX = 0u - ((0u - textbox.offset_x) >> 1);
    u32 deltaY = textbox.offset_y >> 1;
    *camera = camera_move_by_delta(deltaX, deltaY, textbox.offset_x_or_edge_product, textbox.direction_x);

    return accumulator | CAMERA_STEP_DONE_BITS;
}

/* camera_moveByHalvedDelta_8031330: thin adapter. */
Next camera_moveByHalvedDelta_8031330(void) {
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5;
    CameraDeltaResult camera;
    R12 = run_textbox_and_camera_step(G(Rec_scroll_accumulate_step_srcBlock, r0), G(SpriteViewOwner, r5), R12, R9,
                                      &camera);
    R3 = camera.moved;
    R0 = r0, R1 = r1, R2 = r2, R5 = r5;
    RETURN_TO_CALLER();
}

/* ── camera_recenterAndSetCtrlBits_803135E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

/* The line handed to the scroll wedge hit test, and the bits set in the control word afterwards. */
enum {
    RECENTER_LINE_XA = 0,
    RECENTER_LINE_YA = 0x20,
    RECENTER_LINE_XB = 0x40,
    RECENTER_LINE_YB = 0x20,
    RECENTER_TEST_MODE = 1, /* the hit test's single-point mode */
    RECENTER_CTRL_BITS = 3
};

/* Recenter the camera: update the object's scroll delta, run it through the wedge
 * hit test, move the camera by half of the result, and return the control word
 * with its two low bits set. */
RecenterResult recenter_camera_and_set_ctrl_bits(Rec_scroll_accumulate_step_srcBlock *position, SpriteViewOwner *owner,
                                                 u32 ctrl, u32 previousOffsetX) {
    SpriteScreenBox *wedge = update_scroll_delta(position, owner);

    LineWedgeHit hit = hit_test_line_vs_wedge((ScrollWedge *)wedge, RECENTER_LINE_XA, RECENTER_LINE_YA,
                                              RECENTER_LINE_XB, RECENTER_LINE_YB, RECENTER_TEST_MODE, previousOffsetX);

    CameraDeltaResult move =
        camera_move_by_delta(hit.offsetX >> 1, hit.offsetY >> 1, hit.lastProductOrOffsetX, hit.lineDyOrRemainder);

    return (RecenterResult){move, ctrl | RECENTER_CTRL_BITS};
}

/* camera_recenterAndSetCtrlBits_803135E(r0, r5, r12) -> r3, r12; r0, r1, r2, r5 are kept */
Next camera_recenterAndSetCtrlBits_803135E(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2, saved_r5 = R5;
    RecenterResult result = recenter_camera_and_set_ctrl_bits(G(Rec_scroll_accumulate_step_srcBlock, saved_r0),
                                                              G(SpriteViewOwner, saved_r5), R12, R9);
    R3 = result.move.moved, R12 = result.ctrl;
    R0 = saved_r0, R1 = saved_r1;
    R2 = saved_r2, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyFullscreenShakeAndCameraBump_8031388 ── */
u32 *applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);
SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    SHAKE_SEGMENT_X = -1, /* both ends of the tested segment share this x */
    SHAKE_SEGMENT_START_Y = 0x20,
    SHAKE_SEGMENT_END_Y = 0,
    SHAKE_HIT_TEST_MODE = 1,
    CAMERA_SHAKE_UPDATED = 1
};

/* Project the shaken object and apply the horizontal camera bump for this frame. */
CameraShakeBump apply_fullscreen_shake_and_camera_bump(ShakeCoords *shakeOffset, SpriteViewOwner *owner, u32 shakeFlags,
                                                       u32 hitTestValue) {
    u32 *projected = applyShakeOffsetAndProject(shakeOffset, owner);

    /* Use the crossing offset from the full-screen segment test.
     * The projection hands back the reference points' address as a u32: its return type is not yet a pointer. */
    SegmentHit hit = segment_line_hit((SegmentRefPoints *)projected, SHAKE_SEGMENT_X, SHAKE_SEGMENT_START_Y,
                                      SHAKE_SEGMENT_X, SHAKE_SEGMENT_END_Y, SHAKE_HIT_TEST_MODE, hitTestValue);

    CameraDeltaResult camera = camera_move_by_delta(hit.x, 0, hit.reg4, hit.reg6);

    return (CameraShakeBump){camera.moved, shakeFlags | CAMERA_SHAKE_UPDATED};
}

Next battleObject_applyFullscreenShakeAndCameraBump_8031388(void) {
    u32 savedR0 = R0, savedR1 = R1, savedR2 = R2, savedR5 = R5;
    CameraShakeBump bump = apply_fullscreen_shake_and_camera_bump(G(ShakeCoords, R0), G(SpriteViewOwner, R5), R12, R9);
    R0 = savedR0, R1 = savedR1;
    R2 = savedR2, R5 = savedR5;
    R3 = bump.cameraMoved;
    R12 = bump.shakeFlags;
    RETURN_TO_CALLER();
}

/* ── battle_setupMessageWindow_80313B0 ── */
/* The message window setup scrolls the camera against a 0x20 by 0x20 window. */
enum {
    MESSAGE_WINDOW_SIZE = 0x20,
    SCROLL_MODE_IGNORE_PREVIOUS_POINT = 1 /* no check of the previous position */
};

SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);
ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

/* Start the message window's camera scroll: accumulate a scroll step for the position,
 * compute the scroll delta for a message-sized window, move the camera by that delta,
 * and set bit 0 of the request flags. */
MessageWindowOutputs battle_setupMessageWindow(Rec_scroll_accumulate_step_srcBlock *position, SpriteViewOwner *owner,
                                               u32 previous_delta_x, u32 request_flags) {
    MessageWindowOutputs out;

    /* The step returns the address of the bounds to correct against, as a u32. */
    const CameraBounds *bounds = (const CameraBounds *)scroll_accumulate_step(position, owner);
    ScrollDelta delta = camera_scroll_delta(bounds, MESSAGE_WINDOW_SIZE, MESSAGE_WINDOW_SIZE, 0, MESSAGE_WINDOW_SIZE,
                                            SCROLL_MODE_IGNORE_PREVIOUS_POINT, previous_delta_x);
    /* The last two arguments are only handed back, and nobody reads them here. */
    CameraDeltaResult moved = camera_move_by_delta(delta.delta_x, 0, 0, 0);

    out.camera_move_value = moved.moved;
    out.request_flags = request_flags | 1;
    return out;
}

Next battle_setupMessageWindow_80313B0(void) {
    MessageWindowOutputs out =
        battle_setupMessageWindow(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5), R9, R12);
    R3 = out.camera_move_value;
    R12 = out.request_flags;
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_80313D4 ── */
u32 *applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);
TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    TEXTBOX_SEGMENT_START_X = -1,
    TEXTBOX_SEGMENT_START_Y = 0,
    TEXTBOX_SEGMENT_END_X = -1,
    TEXTBOX_SEGMENT_END_Y = 0x20,
    TEXTBOX_RAY_MODE_battle_runTextboxUpdateAndSetStateBit1_80313D4 = 1,
    BATTLE_STATE_TEXTBOX_UPDATED = 1 << 1
};

/* Apply the object's shake offset, project the textbox rays across their segment
 * and move the camera vertically to match, then mark the textbox update complete. */
TextboxUpdateResult battle_runTextboxUpdateAndSetStateBit1(ShakeCoords *coords, SpriteViewOwner *owner,
                                                           u32 previousOffsetX, u32 stateFlags) {

    u32 *box = applyShakeOffsetAndProject(coords, owner);

    TextboxRayResult rays = textbox_projectRaysAcrossSegment(
        box, TEXTBOX_SEGMENT_START_X, TEXTBOX_SEGMENT_START_Y, TEXTBOX_SEGMENT_END_X, TEXTBOX_SEGMENT_END_Y,
        TEXTBOX_RAY_MODE_battle_runTextboxUpdateAndSetStateBit1_80313D4, previousOffsetX);

    CameraDeltaResult camera = camera_move_by_delta(0, rays.offset_y, rays.offset_x_or_edge_product, rays.direction_x);

    return (TextboxUpdateResult){camera.moved, stateFlags | BATTLE_STATE_TEXTBOX_UPDATED};
}

/* battle_runTextboxUpdateAndSetStateBit1_80313D4 (r0 r5 r12 lr -> r0 r1 r2 r3 r5 r12) */
Next battle_runTextboxUpdateAndSetStateBit1_80313D4(void) {
    u32 savedR0 = R0, savedR1 = R1, savedR2 = R2, savedR5 = R5;
    TextboxUpdateResult result =
        battle_runTextboxUpdateAndSetStateBit1(G(ShakeCoords, R0), G(SpriteViewOwner, R5), R9, R12);
    R0 = savedR0, R1 = savedR1, R2 = savedR2, R5 = savedR5;
    R3 = result.cameraMoved;
    R12 = result.stateFlags;
    RETURN_TO_CALLER();
}

/* ── battle_scrollTickStepOrStop_80313FC ── */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);
LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    /* extent of the wedge hit test (used for three of its line coordinates) */
    WEDGE_HIT_EXTENT = 0x20,
    /* hit-test mode that checks only the first point */
    WEDGE_TEST_SINGLE_POINT = 1,
    /* bit 1 of the status flags: the scroll has arrived at its target */
    SCROLL_ARRIVED_FLAG = 2,
};

battle_scrollTickResult battle_scrollTickStepOrStop(Rec_scroll_accumulate_step_srcBlock *scrollInput,
                                                    SpriteViewOwner *scrollObject, u32 statusFlags,
                                                    u32 previousOffsetX) {
    battle_scrollTickResult out;

    /* Advance the scroll and test the new position against the wedge */
    SpriteScreenBox *wedge = scroll_accumulate_step(scrollInput, scrollObject);
    LineWedgeHit wedgeHit = hit_test_line_vs_wedge((ScrollWedge *)wedge, 0, WEDGE_HIT_EXTENT, WEDGE_HIT_EXTENT,
                                                   WEDGE_HIT_EXTENT, WEDGE_TEST_SINGLE_POINT, previousOffsetX);

    /* Move the camera by the hit test's vertical offset only */
    out.camera = camera_move_by_delta(0, wedgeHit.offsetY, wedgeHit.lastProductOrOffsetX, wedgeHit.lineDyOrRemainder);

    out.statusFlags = statusFlags | SCROLL_ARRIVED_FLAG;
    return out;
}

Next battle_scrollTickStepOrStop_80313FC(void) {
    u32 scrollInput = R0, callerArg1 = R1, callerArg2 = R2, scrollObject = R5;
    battle_scrollTickResult res =
        battle_scrollTickStepOrStop(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5), R12, R9);
    R0 = scrollInput, R1 = callerArg1, R2 = callerArg2, R5 = scrollObject;
    R3 = res.camera.moved;
    R12 = res.statusFlags;
    RETURN_TO_CALLER();
}

/* ── camera_edgeScrollTwoPass_8031420 ── */
u32 *applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);
SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value);
TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);

enum { SCROLL_EDGE_LENGTH = 0x20, SECOND_PASS_STATUS_SHIFT = 1 };

/* Keep the camera inside the edges of the map, in two passes: one along x and, if that did not
 * move the camera, one along y. Each pass projects the owner again and measures how far it is
 * past the edge. `status` comes in from the caller and gets the passes' bits added. */
EdgeScrollResult camera_edge_scroll(ShakeCoords *coords, SpriteViewOwner *owner, u32 status) {
    u32 *points = applyShakeOffsetAndProject(coords, owner);
    u32 past_edge_x = segment_line_hit((SegmentRefPoints *)points, -1, SCROLL_EDGE_LENGTH, -1, 0, 0, 0).x;
    u32 moved = camera_move_by_delta(past_edge_x, 0, 0, 0).moved;
    status |= moved;
    if (moved == true) {
        return (EdgeScrollResult){moved, status};
    }

    points = applyShakeOffsetAndProject(coords, owner);
    u32 past_edge_y = textbox_projectRaysAcrossSegment(points, -1, 0, -1, SCROLL_EDGE_LENGTH, 0, 0).offset_y;
    moved = camera_move_by_delta(0, past_edge_y, 0, 0).moved;
    return (EdgeScrollResult){moved, status | (moved << SECOND_PASS_STATUS_SHIFT)};
}

/* camera_edgeScrollTwoPass_8031420(r0 = coordinates, r5 = owner, r12 = status) -> r3, r12 */
Next camera_edgeScrollTwoPass_8031420(void) {
    EdgeScrollResult result = camera_edge_scroll(G(ShakeCoords, R0), G(SpriteViewOwner, R5), R12);
    R3 = result.last_moved;
    R12 = result.status;
    RETURN_TO_CALLER();
}

/* ── battle_camScrollTwoPass_8031478 ── */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
/* generated wrapper: camera_computeScrollDelta_8030E8C calls its typed function camera_scroll_delta directly (C values, no guest registers) */
static inline u32 call_sub_8030E8C(u32 bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode) {
    return camera_scroll_delta(G(CameraBounds, bounds), pos_a, pos_b, ref_a, ref_b, mode, 0).delta_x;
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_sub_8031478(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

u32 *applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);

TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
/* generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 calls its typed function textbox_projectRaysAcrossSegment directly (C values, no guest registers) */
static inline u32 call_sub_8030F04_sub_8031478(u32 box, u32 end_y, u32 start_y, u32 start_x, u32 end_x, u32 mode) {
    return textbox_projectRaysAcrossSegment(G(u32, box), start_x, start_y, end_x, end_y, mode, 0).offset_y;
}

/* Two-pass camera scroll used during battle transitions.
 * Pass 1 nudges the camera horizontally; pass 2 (only if the horizontal move != 1)
 * nudges it vertically. The scroll bits accumulate the results of both moves. */

enum {
    /* vertical boundary line of the horizontal pass */
    BOUNDARY_LINE_X = 0x20,
    BOUNDARY_LINE_END_Y = 0x20,
    /* end of the segment the vertical pass casts rays across */
    SEGMENT_END_Y = 0x20,
};

cam_scroll_result_t two_pass_cam_scroll(Rec_scroll_accumulate_step_srcBlock *coords, SpriteViewOwner *owner,
                                        u32 scroll_bits) {
    /* Pass 1: accumulate the scroll step, then nudge the camera horizontally (dy = 0). */
    u32 bounds = (uintptr_t)scroll_accumulate_step(coords, owner);
    u32 delta_x = call_sub_8030E8C(bounds, BOUNDARY_LINE_X, BOUNDARY_LINE_X, 0, BOUNDARY_LINE_END_Y, 0);
    u32 horizontal_move = call_camera_moveByDelta_80310B0_sub_8031478(delta_x, 0);

    /* Fold the horizontal result (shift 0) into the accumulated mask. */
    scroll_bits |= horizontal_move;

    /* If the horizontal result is exactly one, skip the vertical pass. */
    if (horizontal_move == 1) {
        return (cam_scroll_result_t){.last_move = horizontal_move, .scroll_bits = scroll_bits};
    }

    /* Pass 2: apply the shake offset, then nudge the camera vertically (dx = 0). */
    u32 box = (uintptr_t)applyShakeOffsetAndProject((ShakeCoords *)coords, owner);
    u32 delta_y = call_sub_8030F04_sub_8031478(box, SEGMENT_END_Y, 0, -1, -1, 0);
    u32 vertical_move = call_camera_moveByDelta_80310B0_sub_8031478(0, delta_y);

    /* Fold the vertical result (shift 1) into the mask. */
    scroll_bits |= vertical_move << 1;

    return (cam_scroll_result_t){.last_move = vertical_move, .scroll_bits = scroll_bits};
}

/* battle_camScrollTwoPass_8031478(r0, r5, r12) -> r0 r1 r2 r3 r5 r12
 * r0, r1, r2, r5 are preserved (saved/restored via stack in the original).
 * r3, r12 are computed by the two-pass scroll. */
Next battle_camScrollTwoPass_8031478(void) {
    u32 s0 = R0, s1 = R1, s2 = R2, s5 = R5;
    cam_scroll_result_t res =
        two_pass_cam_scroll(G(Rec_scroll_accumulate_step_srcBlock, s0), G(SpriteViewOwner, s5), R12);
    R0 = s0, R1 = s1, R2 = s2, R5 = s5, R3 = res.last_move, R12 = res.scroll_bits;
    RETURN_TO_CALLER();
}

/* ── battle_scrollStep_80314CC ── */
u32 *applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);
SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 previous_offset);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);
LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);

/* battle_scrollStep_80314CC (0x080314CC), with its shared tail entered at loc_803150E. The original
 * saves the object's coordinates and owner arguments at entry and restores them before returning, so
 * the adapter writes the entry values back. The shared tail at loc_803150E pops the frame itself. */

enum {
    PROBE_EXTENT = 0x20, /* coordinate of the test lines used by both hit tests */
    HIT_TEST_MODE = 0
};

/* What the shared tail leaves: the second camera step and the flags of the final OR. */
typedef struct {
    u32 camera_moved;
    u32 camera_y;
    u32 scroll_bits;
    bool carry;
    bool overflow;
} TailResult;

/* Shared tail, also entered directly at loc_803150E: move the camera vertically by the wedge
 * correction, then OR twice the camera's "moved" flag into the scroll bits. */
static TailResult scroll_tail(u32 wedge_offset_y, u32 scroll_bits, u32 camera_limits, u32 camera_y, bool overflow) {
    CameraDeltaResult camera = camera_move_by_delta(0, wedge_offset_y, camera_limits, camera_y);
    TailResult tail;

    tail.camera_moved = camera.moved;
    tail.camera_y = camera.camera_y;
    tail.scroll_bits = scroll_bits | (camera.moved << 1);
    tail.carry = (camera.moved >> 31) != 0; /* bit shifted out by the doubling */
    tail.overflow = overflow;
    return tail;
}

/* What one collision-corrected step leaves behind. */
typedef struct {
    u32 camera_moved;
    u32 camera_y;
    u32 hit_quotient;
    u32 hit_mode;
    u32 hit_previous_offset;
    u32 scroll_bits;
} StepResult;

static StepResult battle_scroll_step(ShakeCoords *coords, SpriteViewOwner *owner, u32 scroll_bits,
                                     u32 previous_offset) {
    StepResult step;

    /* Shake the object, hit-test its segment, then move the camera by the correction. */
    u32 *shaken = applyShakeOffsetAndProject(coords, owner);
    SegmentHit segment =
        segment_line_hit((SegmentRefPoints *)shaken, -1, PROBE_EXTENT, -1, 0, HIT_TEST_MODE, previous_offset);
    CameraDeltaResult camera = camera_move_by_delta(segment.x, 0, segment.reg4, segment.reg6);
    u32 bits = scroll_bits | camera.moved;

    step.camera_moved = camera.moved;
    step.camera_y = camera.camera_y;
    step.hit_quotient = segment.reg7;
    step.hit_mode = segment.reg8;
    step.hit_previous_offset = segment.reg9;
    step.scroll_bits = bits;

    /* The camera reports 1: no line-vs-wedge sweep. */
    if (camera.moved == 1) {
        return step;
    }

    /* Sweep the scroll line against the wedge, then run the shared tail. */
    SpriteScreenBox *box = scroll_accumulate_step((Rec_scroll_accumulate_step_srcBlock *)coords, owner);
    LineWedgeHit wedge = hit_test_line_vs_wedge((ScrollWedge *)box, 0, PROBE_EXTENT, PROBE_EXTENT, PROBE_EXTENT,
                                                HIT_TEST_MODE, segment.reg9);
    TailResult tail = scroll_tail(wedge.offsetY, bits, wedge.lastProductOrOffsetX, wedge.lineDyOrRemainder, false);

    step.camera_moved = tail.camera_moved;
    step.camera_y = tail.camera_y;
    step.hit_quotient = wedge.lineDxOrQuotient;
    step.hit_mode = wedge.testModeOrOffsetY;
    step.hit_previous_offset = wedge.offsetXOrPrevious;
    step.scroll_bits = tail.scroll_bits;
    return step;
}

/* battle_scrollStep_80314CC (0x080314CC) */
Next battle_scrollStep_80314CC(void) {
    /* The original restores r0, r1, r2 and r5 to their entry values before returning. */
    u32 entry_r0 = R0, entry_r1 = R1, entry_r2 = R2, entry_r5 = R5;
    StepResult s = battle_scroll_step(G(ShakeCoords, R0), G(SpriteViewOwner, R5), R12, R9);
    R3 = s.camera_moved, R6 = s.camera_y, R7 = s.hit_quotient, R8 = s.hit_mode, R9 = s.hit_previous_offset,
    R12 = s.scroll_bits;
    R0 = entry_r0, R1 = entry_r1, R2 = entry_r2, R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* loc_803150E: entered after the wedge sweep, with r1 and r12 live. The code after it pops
 * {r0, r1, r2, r5} from the frame the head pushed, then returns through the saved lr. */
Next loc_803150E(void) {
    TailResult t = scroll_tail(R1, R12, R4, R6, OVERFLOW_FLAG());
    R3 = t.camera_moved, R6 = t.camera_y, R12 = t.scroll_bits;
    SET_FLAGS_NZ(t.scroll_bits);
    cpu.c = t.carry;
    cpu.v = t.overflow;
    RETURN_POP_FRAME(0x27);
}

/* ── battle_scrollAdvanceByPanelStep_8031520 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
/* generated wrapper: camera_computeScrollDelta_8030E8C calls its typed function camera_scroll_delta directly (C values, no guest registers) */
static inline u32 call_camera_computeScrollDelta_8030E8C_battle_scrollAdvanceByPanelStep_8031520(u32 bounds, u32 pos_a,
                                                                                                 u32 pos_b, u32 ref_a,
                                                                                                 u32 ref_b, u32 mode) {
    return camera_scroll_delta(G(CameraBounds, bounds), pos_a, pos_b, ref_a, ref_b, mode, 0).delta_x;
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
/* generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C calls its typed function hit_test_line_vs_wedge directly (C values, no guest registers) */
static inline u32 call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollAdvanceByPanelStep_8031520(u32 wedge,
                                                                                                       u32 xA, u32 yA,
                                                                                                       u32 xB, u32 yB,
                                                                                                       u32 testMode) {
    return hit_test_line_vs_wedge(G(ScrollWedge, wedge), xA, yA, xB, yB, testMode, 0).offsetY;
}

#define PANEL_STEP_PX 0x20 /* one battle panel is 32 px */

/* Advance the camera by one panel step against collision, adding each move's flag to the hit mask. */
ScrollStepResult advance_scroll_by_panel_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner,
                                              u32 hitMask) {
    ScrollStepResult result;
    u32 scrollStep;
    u32 deltaX;
    u32 offsetY;
    u32 moveFlag;

    /* First move: scroll by the collision-adjusted delta of the accumulated step. */
    scrollStep = (uintptr_t)scroll_accumulate_step(srcBlock, owner);
    deltaX = call_camera_computeScrollDelta_8030E8C_battle_scrollAdvanceByPanelStep_8031520(
        scrollStep, PANEL_STEP_PX, PANEL_STEP_PX, 0, PANEL_STEP_PX, 0);
    moveFlag = call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(deltaX, 0);
    hitMask |= moveFlag;

    /* Unless the first move's flag is 1, also move by the wedge hit-test offset. */
    if (moveFlag != 1) {
        scrollStep = (uintptr_t)scroll_accumulate_step(srcBlock, owner);
        offsetY = call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollAdvanceByPanelStep_8031520(
            scrollStep, 0, PANEL_STEP_PX, PANEL_STEP_PX, PANEL_STEP_PX, 0);
        moveFlag = call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(0, offsetY);
        hitMask |= moveFlag << 1;
    }

    result.lastMoveFlag = moveFlag;
    result.hitMask = hitMask;
    return result;
}

/* battle_scrollAdvanceByPanelStep_8031520(r0, r5, r12) -> r3, r5, r12 */
Next battle_scrollAdvanceByPanelStep_8031520(void) {
    u32 owner = R5;
    ScrollStepResult res =
        advance_scroll_by_panel_step(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, owner), R12);
    R3 = res.lastMoveFlag;
    R5 = owner;
    R12 = res.hitMask;
    RETURN_TO_CALLER();
}

/* ── battleObject_isHitByPanelRectangle_8031570 ── */
/* Panel-rectangle hit test (bn6f 0x08031570). The object's two stored extents are
 * scaled by the rectangle's width and height and offset by the cross term. The
 * object counts as hit when the total is negative. */

/* Sign test: a negative total means the object overlaps the rectangle. */
static u32 panel_hit_verdict(u32 total) {
    return (s32)total < 0 ? 1 : 0;
}

/* Fall-through of the sign test (mov r0, #1): the object is hit. */
static u32 panel_hit_result(void) {
    return 1;
}

/* Shared tail, entered at loc_8031584: edgeA = r3, edgeB = r4, cross = r5. */
static PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 panel_hit_tail(u32 edgeA, u32 edgeB, u32 cross) {
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out = {0};
    out.edgeB = edgeB;
    out.edgeSum = edgeA + edgeB;
    out.total = cross + out.edgeSum;
    out.hit = panel_hit_verdict(out.total);
    return out;
}

/* Head of battleObject_isHitByPanelRectangle_8031570: r0 = object, r2 = ya,
 * r3 = yb, r4 = xa, r5 = xb. Computes the rectangle deltas and cross term,
 * then the shared tail does the rest. */
PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb) {
    u32 dx = xb - xa;
    u32 dy = ya - yb;
    u32 cross = yb * xa - ya * xb;
    u32 edgeA = obj->unk_00 * dx;
    u32 edgeB = obj->unk_04 * dy;
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out = panel_hit_tail(edgeA, edgeB, cross);
    out.cross = cross;
    out.dx = dx;
    out.dy = dy;
    return out;
}

/* Entry at battleObject_isHitByPanelRectangle_8031570 */
Next battleObject_isHitByPanelRectangle_8031570(void) {
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out =
        battleObject_panelHitHead(G(Rec_battleObject_panelHitHead_obj, R0), R2, R3, R4, R5);
    R0 = out.hit, R2 = out.cross, R3 = out.edgeSum, R4 = out.edgeB, R5 = out.total, R6 = out.dx, R7 = out.dy;
    RETURN_TO_CALLER();
}

/* Entry at loc_8031584: r3 = edgeA, r4 = edgeB, r5 = cross */
Next loc_8031584(void) {
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out = panel_hit_tail(R3, R4, R5);
    R0 = out.hit, R3 = out.edgeSum, R5 = out.total;
    SET_FLAGS_CMP(out.total, 0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Entry at loc_8031588: r5 = total */
Next loc_8031588(void) {
    R0 = panel_hit_verdict(R5);
    SET_FLAGS_CMP(R5, 0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Entry at loc_803158C: unconditional hit */
Next loc_803158C(void) {
    R0 = panel_hit_result();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── math_pointCrossHalfPlaneTest_8031594 ── */
/* Results of the half-plane test: the verdict plus the intermediate values the caller reads back. */

/* Tests a point (x first, then y) against the line described by
 * (line_p, line_q, line_r, line_s). The point is inside when the sum of the
 * cross term and the dot term is negative. */
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
    struct HalfPlaneTest test;

    test.span_s_r = line_s - line_r;
    test.span_p_q = line_p - line_q;
    test.cross = line_q * line_r - line_p * line_s;

    u32 x = point[0];
    u32 y = point[1];
    test.y_term = y * test.span_p_q;
    test.dot = x * test.span_s_r + test.y_term;

    /* The sign of the sum decides which side of the line the point is on. */
    test.inside = ((s32)(test.cross + test.dot) < 0) ? 1 : 0;
    return test;
}

Next math_pointCrossHalfPlaneTest_8031594(void) {
    struct HalfPlaneTest t = half_plane_test(G(u32, R0), R2, R3, R4, R5);
    R0 = t.inside;
    RETURN_TO_CALLER();
}

/* ── textbox_computeCursorBlinkAdvance_80315B8 ── */
/* Shared end of the line-side test (also entered at loc_80315CC): adds the two
 * point terms to each other and then to the line's cross term, and reports
 * whether the total is positive as a signed number (1) or not (0). The other
 * values are handed back unchanged. */
static CursorBlinkRegs cursor_blink_advance_tail(u32 cross_term, u32 x_term, u32 y_term, u32 base, u32 rise,
                                                 u32 negated_run) {
    u32 point_sum = x_term + y_term;
    u32 side = base + point_sum;
    /* in member order: result, cross term, point sum, y term, side, rise, negated run */
    CursorBlinkRegs out = {
        (s32)side > 0, cross_term, point_sum, y_term, side, rise, negated_run,
    };
    return out;
}

/* Tests which side of the line from (start_x, start_y) to (end_x, end_y) the
 * point lies on. Reads the point's x and y and runs the shared end. */
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 start_x, u32 end_x, u32 start_y,
                                   u32 end_y) {
    u32 rise = end_y - start_y;
    u32 negated_run = start_x - end_x;
    u32 cross_term = (end_x * start_y) - (start_x * end_y);
    u32 point_x = cursor->unk_00;
    u32 point_y = cursor->unk_04;
    return cursor_blink_advance_tail(cross_term, point_x * rise, point_y * negated_run, cross_term, rise, negated_run);
}

Next textbox_computeCursorBlinkAdvance_80315B8(void) {
    CursorBlinkRegs out = cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, R0), R2, R3, R4, R5);
    R0 = out.above_zero, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* Entry at loc_80315CC: the caller has already computed the point terms. */
Next loc_80315CC(void) {
    CursorBlinkRegs out = cursor_blink_advance_tail(R2, R3, R4, R5, R6, R7);
    R0 = out.above_zero, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    SET_FLAGS_CMP(out.r5, 0);
    SET_FLAGS_NZ(out.above_zero);
    RETURN_TO_CALLER();
}

/* ── math_pointLeftOfLineTest_80315DC ── */
/* Result of the point-versus-line test. */

/* Tests whether the point (x, then y) lies left of the line from (x1, y1) to
 * (x2, y2). The sign of the test is taken as signed. */
PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2) {
    PointLineTest test;
    u32 px;
    u32 py;

    test.dx = x2 - x1;
    test.dy = y2 - y1;
    test.cross = y1 * x1 - y2 * x2;

    px = point[0];
    py = point[1];
    test.pyDy = py * test.dy;
    test.dotTerm = px * test.dx + test.pyDy;

    test.leftOfLine = (s32)(test.cross + test.dotTerm) > 0;
    return test;
}

Next math_pointLeftOfLineTest_80315DC(void) {
    PointLineTest t = math_point_left_of_line(G(u32, R0), R2, R3, R4, R5);
    R0 = t.leftOfLine;
    RETURN_TO_CALLER();
}

/* ── coordEvent_setHalfwordAndDataPointer_8031600 ── */
enum { TEXT_COMMAND_SIZE = 4, TEXT_PRINTER_END_BYTE = 0xFE };

/* Queue the command operand and mark the text printer idle. */
void text_printer_queue_end_command(const u32 *command, u32 cursor, u16 *operand, u32 *next_cursor, u8 *first_marker,
                                    u8 *second_marker) {
    u32 entry = *command;

    *operand = entry;
    *next_cursor = cursor + TEXT_COMMAND_SIZE;
    *first_marker = TEXT_PRINTER_END_BYTE;
    *second_marker = TEXT_PRINTER_END_BYTE;
}

Next coordEvent_setHalfwordAndDataPointer_8031600(void) {
    text_printer_queue_end_command(G(u32, R0), R0, G(u16, A_word_2011A24), G(u32, A_dword_2011A20),
                                   G(u8, A_byte_2011A26), G(u8, A_byte_2011A27));
    RETURN_TO_CALLER();
}

/* ── checkZCoordModifiers_8031612 ── */
GridCellResult update_ow_object_grid_cell(const OWObjectGridCoords *coords, OverworldMapObject *grid);
EntrySearch find_first_entry_with_id(u32 id, const IdTable *table, u32 upper_bound);
EntryOffsetResult compute_entry_offset(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
EntryModifier find_entry_for_target_position(SourceCoords *source, Rec_calc_rel_pos_to_target_target *object);
EntrySumResult compute_cursor_entry_sum(SourceCoords *source, Rec_calc_rel_pos_to_target_target *scratch);
EntryHeaderRegs battle_edgeTest_currentEntryHeader(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
EntryColumnCount get_current_entry_column_count(void);
ZModifierResult ow_z_modifier_shifted_half(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
PanelDistanceResult calc_panel_distance(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
DistPanelResult calc_dist_panel_between(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
ScaledMidpoint calc_scaled_midpoint(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);

/* Kinds of height modifier: indexes into the handler table dword_8031690. Every other entry is NULL. */
enum {
    Z_MODIFIER_HALF_PLANE = 0x1,
    Z_MODIFIER_Z_TEST = 0x2,
    Z_MODIFIER_LINE_TEST = 0x3,
    Z_MODIFIER_EDGE_TEST = 0x4,
    Z_MODIFIER_ENTRY_HEIGHT = 0x11,
    Z_MODIFIER_SHIFTED_HALF = 0x12,
    Z_MODIFIER_PANEL_DISTANCE = 0x13,
    Z_MODIFIER_PANEL_BETWEEN = 0x14,
    Z_MODIFIER_SCALED_MIDPOINT = 0x15,
    Z_MODIFIER_NONE = 0xFF
};

/* The entry of the map's height list that counts for the object: the highest one at or below the object's own
 * height. The last entry wins when heights are equal. */
static Rec_check_z_coord_modifiers_best *find_z_modifier(const IdTable *table, const IdEntry *entry, u32 cell,
                                                         const LayerPoint *object) {
    Rec_check_z_coord_modifiers_best *best = NULL;
    for (; entry->id == cell; entry++) {
        /* the offsets count from the start of the list */
        Rec_check_z_coord_modifiers_best *modifier =
            (Rec_check_z_coord_modifiers_best *)((u8 *)table->entries + entry->offset);
        s32 object_height = object->Z >> 16;
        if (object_height >= modifier->unk_00 && (best == NULL || best->unk_00 <= modifier->unk_00)) {
            best = modifier;
        }
    }
    return best;
}

/* Run the handler of a height modifier. */
static ZModifier run_z_modifier(u32 kind, SourceCoords *object) {
    Rec_calc_rel_pos_to_target_target *grid = (Rec_calc_rel_pos_to_target_target *)&dword_2011A20;

    switch (kind) {
    case Z_MODIFIER_HALF_PLANE: {
        EntryOffsetResult entry = compute_entry_offset(object, grid);
        return (ZModifier){entry.sum, 0, entry.byte1};
    }
    case Z_MODIFIER_Z_TEST: {
        EntryModifier entry = find_entry_for_target_position(object, grid);
        return (ZModifier){entry.base + entry.offset, 0, entry.byte1};
    }
    case Z_MODIFIER_LINE_TEST: {
        EntrySumResult entry = compute_cursor_entry_sum(object, grid);
        return (ZModifier){entry.sum, 0, entry.header_byte1};
    }
    case Z_MODIFIER_EDGE_TEST: {
        EntryHeaderRegs entry = battle_edgeTest_currentEntryHeader(object, grid);
        return (ZModifier){entry.signed_byte0 + entry.byte2, 0, entry.byte1};
    }
    case Z_MODIFIER_ENTRY_HEIGHT: {
        EntryColumnCount entry = get_current_entry_column_count();
        return (ZModifier){entry.column_count, 0, entry.header.byte1};
    }
    case Z_MODIFIER_SHIFTED_HALF: {
        ZModifierResult half = ow_z_modifier_shifted_half(object, grid);
        return (ZModifier){half.z_modifier, half.shifted_base, half.header_byte1};
    }
    case Z_MODIFIER_PANEL_DISTANCE: {
        PanelDistanceResult panel = calc_panel_distance(object, grid);
        return (ZModifier){panel.distance, panel.step, panel.header_byte1};
    }
    case Z_MODIFIER_PANEL_BETWEEN: {
        DistPanelResult panel = calc_dist_panel_between(object, grid);
        return (ZModifier){panel.distance, panel.step, panel.header_shift};
    }
    case Z_MODIFIER_SCALED_MIDPOINT: {
        ScaledMidpoint middle = calc_scaled_midpoint(object, grid);
        return (ZModifier){middle.midpoint, middle.scale, middle.shift_raw};
    }
    default: /* no handler */
        return (ZModifier){0, 0, 0};
    }
}

/* Find the height that the map gives an overworld object where it stands, and what finding it leaves behind. */
ZModifier find_ground_height(SourceCoords *object) {
    Rec_dword_2011A20 *grid = &dword_2011A20;
    dword_200F3D0 = (Rec_camera_move_by_delta_camera *)object;

    GridCellResult cell = update_ow_object_grid_cell((const OWObjectGridCoords *)object, (OverworldMapObject *)grid);
    EntrySearch search = find_first_entry_with_id(cell.cellIndex, (const IdTable *)grid, cell.tileMask);
    if (search.first == NULL) {
        return (ZModifier){0, 0, search.upper_bound};
    }

    Rec_check_z_coord_modifiers_best *modifier =
        find_z_modifier((const IdTable *)grid, search.first, cell.cellIndex, (const LayerPoint *)object);
    if (modifier == NULL) {
        return (ZModifier){0, 0, 0};
    }

    dword_2011A34 = (Rec_EntryHeaderRegs_header_ptr *)modifier;
    if (modifier->unk_03 == Z_MODIFIER_NONE) {
        return (ZModifier){0, 0, (uintptr_t)modifier};
    }
    return run_z_modifier(modifier->unk_03, object);
}

/* The height that the map gives an overworld object where it stands. */
s32 check_z_coord_modifiers(SourceCoords *object) {
    return find_ground_height(object).height;
}

/* checkZCoordModifiers_8031612(r0 = object coords) -> r0 = height, r1, r3 */
Next checkZCoordModifiers_8031612(void) {
    ZModifier modifier = find_ground_height(G(SourceCoords, R0));
    R0 = modifier.height;
    R1 = modifier.step;
    R3 = modifier.detail;
    RETURN_TO_CALLER();
}

/* ── getOWObjectGridCellIndex_80316F8 ── */
#define GRID_TILE_SHIFT 3
#define GRID_TILE_MASK  7

/* The grid's cell index, in a gap of OverworldMapObject; layout as this function uses it. */
typedef struct {
    u8 pad_00[oUnk_Ex2011a20_Unk_08];
    u16 cellIndex; /* cell under the object */
} OWGridCellSlot;

/* Find the grid cell under an overworld object. The grid is centred on the
 * origin, so half its width/height (in tiles) is added to the object's tile
 * position. Stores the cell index and the object's tile-aligned position in `grid`. */
GridCellResult update_ow_object_grid_cell(const OWObjectGridCoords *coords, OverworldMapObject *grid) {
    OWGridCellSlot *slot = (OWGridCellSlot *)grid;

    s32 tileX = coords->x >> GRID_TILE_SHIFT;
    s32 tileY = coords->y >> GRID_TILE_SHIFT;

    u32 halfHeight = grid->Param4 >> 1; /* grid height */
    u32 halfWidth = grid->Param3 >> 1;  /* grid width */

    u32 row = tileY + halfHeight;
    u32 column = tileX + halfWidth;
    u32 rowStride = halfWidth << 1; /* width with its low bit cleared */
    slot->cellIndex = row * rowStride + column;

    /* remember the top-left corner of the object's current tile */
    s32 x = coords->x;
    s32 y = coords->y;
    grid->X = x & ~GRID_TILE_MASK;
    grid->Y = y & ~GRID_TILE_MASK;

    GridCellResult result;
    result.cellIndex = slot->cellIndex;
    result.tileMask = GRID_TILE_MASK;
    return result;
}

/* getOWObjectGridCellIndex_80316F8(r0 = overworld object coords, r5 = grid)
 *   -> r1 = grid cell index, r3 = tile mask */
Next getOWObjectGridCellIndex_80316F8(void) {
    GridCellResult result = update_ow_object_grid_cell(G(OWObjectGridCoords, R0), G(OverworldMapObject, R5));
    R1 = result.cellIndex;
    R3 = result.tileMask;
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosToTarget_803172E ── */
/* battle_calcRelPosToTarget_803172E: 0803172E-08031760 THUMB, bn6f asm03_0.s:25764
 * Writes the source object's position and next position, relative to the target's
 * tile coordinates, into the scratch block at dword_200F3E0. Each result is the
 * 16.16 fixed-point coordinate shifted down by 15 bits (whole units, doubled),
 * minus the target coordinate times 2.
 * Returns the block, the source address and the last value written. */

/* Slots of the scratch block. */
enum { REL_X = 0, REL_Y = 1, REL_NEXT_X = 3, REL_NEXT_Y = 4 };

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {

    const SourceCoords *coords = source;
    u32 *block = dword_200F3E0;
    /* Target tile coordinates, doubled. */
    u32 target_x2 = target->unk_0C << 1;
    u32 target_y2 = target->unk_10 << 1;
    u32 value;

    /* Current position. */
    value = (coords->x >> 15) - target_x2;
    block[REL_X] = value;
    value = (coords->y >> 15) - target_y2;
    block[REL_Y] = value;

    /* Next position. */
    value = (coords->nextX >> 15) - target_x2;
    block[REL_NEXT_X] = value;
    value = (coords->nextY >> 15) - target_y2;
    block[REL_NEXT_Y] = value;

    return (RelPosResult){block};
}

Next battle_calcRelPosToTarget_803172E(void) {
    RelPosResult res = calc_rel_pos_to_target(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = (u32)(uintptr_t)res.relative_position;
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryHeader_8031760 ── */
/* Result registers of table_GetCurrentEntryHeader_8031760. */

/* Reads the current entry header. selector == 1 also reads byte 2;
 * otherwise that field is 0. */
EntryHeaderRegs get_current_entry_header(u32 selector) {
    EntryHeaderRegs regs;

    regs.table_base = A_dword_2011A20;
    /* The header pointer is stored at table_base + 0x14. The typed headers
     * declare it as a number, so it cannot be followed without a conversion. */
    regs.header_ptr = dword_2011A34;
    regs.signed_byte0 = regs.header_ptr->unk_00;

    if (selector == 1) {
        regs.byte2 = regs.header_ptr->unk_02;
    } else {
        regs.byte2 = 0;
    }

    regs.byte1 = regs.header_ptr->unk_01;
    return regs;
}

Next table_GetCurrentEntryHeader_8031760(void) {
    EntryHeaderRegs regs = get_current_entry_header(R0);

    R0 = (u32)regs.signed_byte0;
    R1 = regs.byte2;
    R2 = (u32)(uintptr_t)regs.header_ptr;
    R3 = regs.byte1;
    RETURN_TO_CALLER();
}

/* ── returnZero_8031784 ── */
/*
 * returnZero_8031784: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031784-0803178A
 * THUMB, bn6f asm03_0.s:26271). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031784_typed) */
static Next L_returnZero_8031784(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031784: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08031786: mov r0, #0 */
    r0 = 0;
    /* 08031788: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031784_typed(void) {
    u32 return_address = LR;
    run(L_returnZero_8031784);
    LR = return_address;
}

/*
 * returnZero_8031784() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next returnZero_8031784(void) {
    sub_8031784_typed();
    return DONE;
}

/* ── ow_zModifierHalfPlane_803178A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
EntryHeaderRegs get_current_entry_header(u32 selector);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline const u32 *call_battle_calcRelPosToTarget_803172E_sub_803178A(SourceCoords *source,
                                                                            Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

/* ow_zModifierHalfPlane_803178A: 0803178A-080317A6 THUMB, bn6f asm03_0.s:26316
 * Z modifier: tests the position relative to the target against a fixed edge,
 * reads the current table entry's header selected by that test, and adds two of
 * its bytes.
 */

/* End points (x0, y0) and (x1, y1) of the edge for the half-plane test. */
enum { EDGE_X0 = 4, EDGE_X1 = 4, EDGE_Y0 = 0, EDGE_Y1 = 0x10 };

EntryOffsetResult compute_entry_offset(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    const u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_803178A(source, target);
    u32 inside = half_plane_test(rel_pos, EDGE_X0, EDGE_X1, EDGE_Y0, EDGE_Y1).inside;
    EntryHeaderRegs header = get_current_entry_header(inside);

    EntryOffsetResult out;
    out.first = header.signed_byte0;
    out.second = header.byte2;
    out.sum = out.first + out.second;
    out.header_ptr = header.header_ptr;
    out.byte1 = header.byte1;
    return out;
}

Next ow_zModifierHalfPlane_803178A(void) {
    EntryOffsetResult offset = compute_entry_offset(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = offset.sum;
    R1 = 0;
    R2 = (u32)(uintptr_t)offset.header_ptr;
    R3 = offset.byte1;
    RETURN_TO_CALLER();
}

/* ── ow_zModifierTest80315B8_80317A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
EntryHeaderRegs get_current_entry_header(u32 selector);

/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline void *call_battle_calcRelPosToTarget_803172E_sub_80317A6(SourceCoords *source,
                                                                       Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80317A6(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 first_extent, u32 second_extent,
                                                                             u32 start, u32 limit) {
    return cursor_blink_setup(cursor, first_extent, second_extent, start, limit).above_zero;
}

/* Settings of the Z-coordinate test run on the relative position. */
enum { ZTEST_FIRST_EXTENT = 8, ZTEST_SECOND_EXTENT = 8, ZTEST_LIMIT = 0x10 };

/* Take the position of `object` relative to its target, run the Z-coordinate
 * test on it, and read the header of the current table entry that the test
 * result selects. */
EntryModifier find_entry_for_target_position(SourceCoords *source, Rec_calc_rel_pos_to_target_target *object) {
    Rec_cursor_blink_setup_cursor *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_80317A6(source, object);
    u32 selector = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80317A6(rel_pos, ZTEST_FIRST_EXTENT,
                                                                              ZTEST_SECOND_EXTENT, 0, ZTEST_LIMIT);
    EntryHeaderRegs header = get_current_entry_header(selector);

    EntryModifier modifier = {header.signed_byte0, header.byte2, header.header_ptr, header.byte1};
    return modifier;
}

/* ow_zModifierTest80315B8_80317A6(r0, r5 = object) -> r0 = base + offset, r1 = 0, r2 = entry header, r3 = header byte 1 */
Next ow_zModifierTest80315B8_80317A6(void) {
    EntryModifier modifier =
        find_entry_for_target_position(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = modifier.base + modifier.offset;
    R1 = 0;
    R2 = (u32)(uintptr_t)modifier.header_ptr;
    R3 = modifier.byte1;
    RETURN_TO_CALLER();
}

/* ── textbox_sumCursorEntryHeader_80317C2 ── */
/* End points of the line the target's relative position is tested against:
 * from (TEST_LINE_START_X, TEST_LINE_Y) to (TEST_LINE_END_X, TEST_LINE_Y). */
enum {
    TEST_LINE_START_X = 0,
    TEST_LINE_END_X = 0x10,
    TEST_LINE_Y = 8,
};

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
EntryHeaderRegs get_current_entry_header(u32 selector);

/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline Rec_cursor_blink_setup_cursor *call_battle_calcRelPosToTarget_803172E_sub_80317C2(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return (Rec_cursor_blink_setup_cursor *)calc_rel_pos_to_target(source, target).relative_position;
}

/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8(Rec_cursor_blink_setup_cursor *point, u32 start_x,
                                                                 u32 end_x, u32 start_y, u32 end_y) {
    return cursor_blink_setup(point, start_x, end_x, start_y, end_y).above_zero;
}

/* Finds the target's relative position, tests which side of the line it is on,
 * looks up the current table entry header with that side as the selector,
 * then adds header bytes 0 and 2. */
EntrySumResult compute_cursor_entry_sum(SourceCoords *source, Rec_calc_rel_pos_to_target_target *scratch) {
    Rec_cursor_blink_setup_cursor *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_80317C2(source, scratch);

    u32 line_side_textbox_sumCursorEntryHeader_80317C2 = call_textbox_computeCursorBlinkAdvance_80315B8(
        rel_pos, TEST_LINE_START_X, TEST_LINE_END_X, TEST_LINE_Y, TEST_LINE_Y);

    EntryHeaderRegs header = get_current_entry_header(line_side_textbox_sumCursorEntryHeader_80317C2);

    EntrySumResult result;
    result.lhs = header.signed_byte0;
    result.rhs = header.byte2;
    result.sum = result.lhs + result.rhs;
    result.header_ptr = header.header_ptr;
    result.header_byte1 = header.byte1;
    return result;
}

/* textbox_sumCursorEntryHeader_80317C2(r0 = source coords, r5 = scratch) -> r0 = sum, r1 = 0, r2 =
 * entry header address, r3 = header byte 1. */
Next textbox_sumCursorEntryHeader_80317C2(void) {
    EntrySumResult res = compute_cursor_entry_sum(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.sum;
    R1 = 0;
    R2 = (u32)(uintptr_t)res.header_ptr;
    R3 = res.header_byte1;
    RETURN_TO_CALLER();
}

/* ── battle_edgeTestGetCurrentTableEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
EntryHeaderRegs get_current_entry_header(u32 selector);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline const void *call_battle_calcRelPosToTarget_803172E_battle_edgeTestGetCurrentTableEntry(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

/* The fixed edge that the relative position is tested against. */
enum { EDGE_LINE_P = 0, EDGE_LINE_Q = 0x10, EDGE_LINE_R = 0xC, EDGE_LINE_S = 0xC };

/* Relative position to the target, then a half-plane test against the fixed
 * edge. The test's outcome selects how the current table entry header is read. */
EntryHeaderRegs battle_edgeTest_currentEntryHeader(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    struct HalfPlaneTest edge_test =
        half_plane_test(call_battle_calcRelPosToTarget_803172E_battle_edgeTestGetCurrentTableEntry(source, target),
                        EDGE_LINE_P, EDGE_LINE_Q, EDGE_LINE_R, EDGE_LINE_S);
    return get_current_entry_header(edge_test.inside);
}

/* battle_edgeTestGetCurrentTableEntry: 080317DE-080317FA THUMB inputs: r0 r5 lr; outputs: nz c v r0 r1
 * r2 r3 lr Returns the sum of header bytes 0 and 2 in r0. */
Next battle_edgeTestGetCurrentTableEntry(void) {
    EntryHeaderRegs header =
        battle_edgeTest_currentEntryHeader(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = (u32)header.signed_byte0 + header.byte2;
    R1 = 0;
    R2 = (u32)(uintptr_t)header.header_ptr;
    R3 = header.byte1;
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryColumnCount_80317FA ── */
EntryHeaderRegs get_current_entry_header(u32 selector);

enum {
    HEADER_SELECT_WITH_BYTE2 = 1 /* selector that also reads header byte 2 */
};

/* Column count of the current table entry: header byte 0 (signed) plus header byte 2. */
EntryColumnCount get_current_entry_column_count(void) {
    EntryColumnCount result;
    result.header = get_current_entry_header(HEADER_SELECT_WITH_BYTE2);
    result.column_count = result.header.signed_byte0 + result.header.byte2;
    return result;
}

/* table_GetCurrentEntryColumnCount_80317FA: returns the column count, and also leaves the header
 * address and header byte 1 from the header read. The second output is always 0. */
Next table_GetCurrentEntryColumnCount_80317FA(void) {
    EntryColumnCount entry = get_current_entry_column_count();
    R0 = entry.column_count;
    R1 = 0;
    R2 = (u32)(uintptr_t)entry.header.header_ptr;
    R3 = entry.header.byte1;
    RETURN_TO_CALLER();
}

/* ── ow_computeZModifierShiftedHalf_8031808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_ow_computeZModifierShiftedHalf_8031808(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);

/* ow_computeZModifierShiftedHalf_8031808: 08031808-0803182A THUMB, bn6f asm03_0.s:26399
 *
 * Z modifier = ((header byte 0 + header byte 2) * 2 - (first relative position word >> n)) >> 1,
 * where n is the low byte of the current entry header's byte 1. The shift of the position word
 * and the final halving are arithmetic; 2 >> n (logical) is also returned.
 *
 * Flags are those left by the original's final shift of 2 by n:
 *   N and Z come from 2 >> n,
 *   C = last bit shifted out (for n == 0, the bit the earlier halving shifted out),
 *   V = signed overflow of the subtraction.
 */

enum {
    SHIFT_WIDTH_BITS = 32,   /* shifting by this much or more moves every bit out */
    MODIFIER_BASE = 2,       /* value shifted by n for the second result */
    BASE_CARRY_OUT_SHIFT = 2 /* the shift that moves the base's set bit into carry */
};

/* Logical right shift by a variable amount (amounts of 32 or more give 0). */
static u32 lsr_by_amount(u32 value, u32 amount) {
    return amount >= SHIFT_WIDTH_BITS ? 0 : value >> amount;
}

/* Arithmetic right shift by a variable amount (amounts of 32 or more keep only the sign). */
static s32 asr_by_amount(s32 value, u32 amount) {
    return value >> (amount >= SHIFT_WIDTH_BITS ? SHIFT_WIDTH_BITS - 1 : amount);
}

ZModifierResult ow_z_modifier_shifted_half(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_ow_computeZModifierShiftedHalf_8031808(source, target);

    EntryHeaderRegs header = get_current_entry_header(1); /* selector 1: also read header byte 2 */
    u32 shift = header.byte1 & 0xFF;

    u32 header_sum = header.signed_byte0 + header.byte2;
    u32 doubled = header_sum << 1;
    u32 shifted = asr_by_amount(*rel_pos, shift);
    u32 diff = doubled - shifted;

    ZModifierResult out;
    out.z_modifier = (s32)diff >> 1;
    out.shifted_base = lsr_by_amount(MODIFIER_BASE, shift);
    out.shifted_position = shifted;
    out.header_byte1 = header.byte1;

    /* A shift by 0 keeps the carry of the halving, which is bit 0 of the difference. */
    if (shift == 0) {
        out.carry = (diff & 1) != 0;
    } else {
        out.carry = (shift == BASE_CARRY_OUT_SHIFT);
    }

    /* Signed overflow of doubled - shifted. */
    out.overflow = (((doubled ^ shifted) & (doubled ^ diff)) >> 31) != 0;
    return out;
}

/* Thin adapter: r0 = source, r5 = target -> r0, r1, r2, r3, flags. */
Next ow_computeZModifierShiftedHalf_8031808(void) {
    ZModifierResult result = ow_z_modifier_shifted_half(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.z_modifier;
    R2 = result.shifted_position;
    R3 = result.header_byte1;
    SET_FLAGS_NZ(R1 = result.shifted_base);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_calcPanelDistance_803182A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);

/* battle_calcPanelDistance_803182A: 0803182A-08031852 THUMB, bn6f asm03_0.s:25936 */

enum {
    HEADER_WITH_BYTE2 = 1, /* entry header selector that also reads header byte 2 */
    SHIFT_LIMIT = 32,      /* register shifts of this much or more shift every bit out */
    SPAN_BIAS = 8,         /* subtracted (scaled) from the sum of the header counts */
    STEP_BASE = 2          /* scaled by the header shift and returned with the distance */
};

/* Thumb shift-by-register uses the low byte of the shift register, and shifts
 * of 32 or more saturate (ASR fills with the sign bit, LSR yields zero). */
static u32 asr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0) {
        return value;
    }
    if (shift >= SHIFT_LIMIT) {
        return (s32)value >> 31;
    }
    return (s32)value >> shift;
}

static u32 lsr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0) {
        return value;
    }
    if (shift >= SHIFT_LIMIT) {
        return 0;
    }
    return value >> shift;
}

/* Panel distance from the source entity to its target, adjusted by the current
 * table entry's header. */
PanelDistanceResult calc_panel_distance(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    PanelDistanceResult out;
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(source, target);
    EntryHeaderRegs header = get_current_entry_header(HEADER_WITH_BYTE2);
    u32 shift = header.byte1 & 0xFF;

    /* sum of the header counts, less the scaled bias, doubled */
    u32 span = (header.signed_byte0 + header.byte2) - asr_by_reg_battle_calcPanelDistance_803182A(SPAN_BIAS, shift);
    u32 doubled = span << 1;

    /* add the scaled relative position, then halve with an arithmetic shift */
    u32 scaled_offset = asr_by_reg_battle_calcPanelDistance_803182A(*rel_pos, shift);
    u32 sum = doubled + scaled_offset;
    bool carry;

    out.distance = (s32)sum >> 1;
    out.step = lsr_by_reg_battle_calcPanelDistance_803182A(STEP_BASE, shift);
    out.scaled_offset = scaled_offset;
    out.header_byte1 = header.byte1;

    /* V is the signed overflow of the addition */

    /* C is the last bit shifted out by the step's shift, or by the halving
     * when the step is not shifted */
    if (shift == 0) {
        carry = sum & 1;
    } else if (shift > SHIFT_LIMIT) {
        carry = 0;
    } else {
        carry = (STEP_BASE >> (shift - 1)) & 1;
    }

    return out;
}

Next battle_calcPanelDistance_803182A(void) {
    PanelDistanceResult d = calc_panel_distance(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = d.distance;
    R1 = d.step;
    R2 = d.scaled_offset;
    R3 = d.header_byte1;
    RETURN_TO_CALLER();
}

/* ── battle_calcDistPanelBetween_8031852 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);

/* battle_calcDistPanelBetween_8031852: 08031852-08031874 THUMB, bn6f asm03_0.s:25962
 *
 * Panel-column distance between a battle object and its target reference point:
 *   ((header byte 0 + header byte 2) * 2 - (relative position word >> shift)) >> 1
 * The relative position comes from battle_calcRelPosToTarget, and the shift is
 * byte 1 of the current table entry's header. Also yields the unscaled step
 * shifted right by the same amount.
 */

enum {
    WORD_BITS_battle_calcDistPanelBetween_8031852 = 32,
    UNSCALED_STEP = 2,   /* step before the entry's shift is applied */
    STEP_CARRY_SHIFT = 2 /* the only nonzero shift that carries the step's set bit out */
};

/* Arithmetic right shift by a variable amount: 32 or more fills with the sign bit. */
static u32 asr_by_reg(u32 value, u32 amount) {
    return (s32)value >> (amount >= WORD_BITS_battle_calcDistPanelBetween_8031852
                              ? WORD_BITS_battle_calcDistPanelBetween_8031852 - 1
                              : amount);
}

/* Logical right shift by a variable amount: 32 or more gives zero. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    return amount >= WORD_BITS_battle_calcDistPanelBetween_8031852 ? 0 : value >> amount;
}

DistPanelResult calc_dist_panel_between(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    DistPanelResult result;
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(source, target);
    EntryHeaderRegs header = get_current_entry_header(1); /* selector 1: also read header byte 2 */
    u32 shift = header.byte1 & 0xFF;
    u32 doubled = (header.signed_byte0 + header.byte2) << 1;
    u32 scaled = asr_by_reg(rel_pos[1], shift);
    u32 diff = doubled - scaled;

    result.distance = (s32)diff >> 1;
    result.step = lsr_by_reg(UNSCALED_STEP, shift);
    result.scaled_offset = scaled;
    result.header_shift = header.byte1;

    /* A zero shift of the step keeps the carry left by halving the difference. */
    if (shift == 0) {
        result.carry = (diff & 1) != 0;
    } else {
        result.carry = shift == STEP_CARRY_SHIFT;
    }

    result.overflow = (((doubled ^ scaled) & (doubled ^ diff)) >> 31) != 0;
    return result;
}

Next battle_calcDistPanelBetween_8031852(void) {
    DistPanelResult res = calc_dist_panel_between(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.distance;
    R2 = res.scaled_offset;
    R3 = res.header_shift;
    SET_FLAGS_NZ(R1 = res.step);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ow_zModifierCalcFromRelPos_8031874 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031874(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);
typedef struct {
    u32 value;
    u32 byte2;
    u32 byte1;
} call_table_GetCurrentEntryHeader_8031760_result_sub_8031874;
/* generated wrapper: table_GetCurrentEntryHeader_8031760 calls its typed function get_current_entry_header directly (C values, no guest registers) */
static inline call_table_GetCurrentEntryHeader_8031760_result_sub_8031874
call_table_GetCurrentEntryHeader_8031760_sub_8031874(u32 selector) {
    EntryHeaderRegs result = get_current_entry_header(selector);
    return (call_table_GetCurrentEntryHeader_8031760_result_sub_8031874){(u32)result.signed_byte0, result.byte2,
                                                                         result.byte1};
}

enum {
    WORD_BITS = 32,       /* shift amounts from here on move every bit out */
    SIGN_BIT = 31,        /* position of the sign bit in a word */
    EXTENT_INSET = 8,     /* inset taken off the entry extent, before scaling */
    SCALE_BASE = 2,       /* value shifted down to give the returned scale */
    SCALE_CARRY_SHIFT = 2 /* the one shift amount that carries out the set bit of SCALE_BASE */
};

/* Arithmetic shift right by a variable amount: large amounts fill with the sign bit. */
static u32 asr_by_reg_sub_8031874(u32 value, u32 amount) {
    if (amount >= WORD_BITS) {
        amount = SIGN_BIT;
    }
    return (s32)value >> amount;
}

/* Logical shift right by a variable amount: large amounts give zero. */
static u32 lsr_by_reg_sub_8031874(u32 value, u32 amount) {
    if (amount >= WORD_BITS) {
        return 0;
    }
    return value >> amount;
}

/* Midpoint of the battle-relative position and the current entry's extent,
 * scaled by the entry's shift amount. Only the low byte of the shift
 * amount is used. */
ScaledMidpoint calc_scaled_midpoint(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    ScaledMidpoint out;

    /* Relative position of the target. */
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031874(source, target);

    /* Current entry header for index 1. */
    call_table_GetCurrentEntryHeader_8031760_result_sub_8031874 header =
        call_table_GetCurrentEntryHeader_8031760_sub_8031874(1);
    u32 amount = header.byte1 & 0xFF;

    /* extent = ((value + byte2) - scaled inset), doubled */
    u32 extent = (header.value + header.byte2) - asr_by_reg_sub_8031874(EXTENT_INSET, amount);
    extent <<= 1;

    /* second word of the position record, scaled by the same shift */
    u32 field = asr_by_reg_sub_8031874(rel_pos[1], amount);

    /* midpoint = (extent + field) / 2, arithmetic */
    u32 sum = extent + field;
    out.midpoint = (s32)sum >> 1;
    out.scale = lsr_by_reg_sub_8031874(SCALE_BASE, amount);
    out.scaled_field = field;
    out.shift_raw = header.byte1;

    /* Carry comes from the scale shift. A shift of 0 keeps the carry of the
     * halving before it, which is the low bit of the sum. */
    if (amount != 0) {
        out.carry = (amount == SCALE_CARRY_SHIFT);
    } else {
        out.carry = (sum & 1) != 0;
    }

    /* Overflow comes from extent + field: signed overflow. */
    out.overflow = (((~(extent ^ field)) & (extent ^ sum)) >> 31) != 0;
    return out;
}

/* ow_zModifierCalcFromRelPos_8031874(r0 = position source, r5 = target record) -> r0, r1, r2, r3, flags */
Next ow_zModifierCalcFromRelPos_8031874(void) {
    ScaledMidpoint res = calc_scaled_midpoint(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.midpoint;
    R2 = res.scaled_field;
    R3 = res.shift_raw;
    /* N and Z come from the scale, which also goes out in r1. */
    SET_FLAGS_NZ(R1 = res.scale);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_loadScriptWordAndResetScroll_803189C ── */
enum { CHATBOX_SCRIPT_WORD_SIZE = 4, CHATBOX_SCROLL_RESET = 0xFE };

/* Latch the low halfword of the next script word and reset both scroll positions. */
void chatbox_loadScriptWordAndResetScroll(const u32 *scriptWord, u32 scriptPtr, u8 *secondScrollPosition) {
    word_2013944 = *scriptWord;
    dword_2013940 = scriptPtr + CHATBOX_SCRIPT_WORD_SIZE;
    byte_2013946 = CHATBOX_SCROLL_RESET;
    *secondScrollPosition = CHATBOX_SCROLL_RESET;
}

/* chatbox_loadScriptWordAndResetScroll_803189C(r0 = script pointer) */
Next chatbox_loadScriptWordAndResetScroll_803189C(void) {
    chatbox_loadScriptWordAndResetScroll(G(u32, R0), R0, G(u8, A_byte_2013947));
    RETURN_TO_CALLER();
}

/* ── checkLayerPriority_80318b0 ── */
GridCellResult update_ow_object_grid_cell(const OWObjectGridCoords *coords, OverworldMapObject *grid);
EntrySearch find_first_entry_with_id(u32 id, const IdTable *table, u32 upper_bound);
u32 count_actors_on_target_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor);
u32 resolve_target_actor_count(SourceCoords *targetSlot, Rec_calc_rel_pos_to_target_target *relArg);
u32 refresh_target_cursor_and_count(SourceCoords *target, Rec_calc_rel_pos_to_target_target *slot);
u32 count_actors_by_target_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor);
u32 ai_target_in_range_actor_count(SourceCoords *target, Rec_calc_rel_pos_to_target_target *rel_pos_mode);
u32 count_actors_past_halfplane(SourceCoords *source_position, Rec_calc_rel_pos_to_target_target *target);
u32 find_actor_for_target(SourceCoords *target_pos, Rec_calc_rel_pos_to_target_target *slot);
u32 ai_actor_count_by_field_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor);
u32 battleObject_getChipLockColourOne(void);

enum {
    DEFAULT_LAYER_PRIORITY = 2, /* result when no region covers the object */

    /* region kinds, named for the handler each one runs */
    REGION_TARGET_SIDE_COUNT = 1,
    REGION_ARGS_8_8_0_16 = 2,
    REGION_ARGS_0_16_8_8 = 3,
    REGION_COUNT_BY_TARGET_SIDE = 4,
    REGION_TARGET_IN_RANGE = 9,
    REGION_EDGE_TEST = 10,
    REGION_FULL_16X16 = 11,
    REGION_COUNT_BY_FIELD_SIDE = 12,
    REGION_CHIP_LOCK_COLOUR_ONE = 17
};

/* Layer-region list entry, layout as this function uses it. */
typedef struct {
    u16 cellId;
    u16 recordOffset; /* from the start of the entries */
} LayerRegionEntry;

/* Layer-region record, layout as this function uses it. */
typedef struct {
    s8 bottom;
    u8 unk_01;
    u8 height;
    u8 kind;
} LayerRegionRecord;

/* Layer-region list header, layout as this function uses it. */
typedef struct {
    u8 *entries;
    u8 pad_04[0x10];
    const LayerRegionRecord *matched; /* record that covered the last tested object */
} LayerRegionList;

/* Find the layer region under the object and run the handler for that region's kind.
 * Returns the handler's result, or the default priority if no region covers the object. */
u32 check_layer_priority(LayerPoint *position) {
    LayerRegionList *list = (LayerRegionList *)&dword_2013940;

    dword_200F3D0 = (Rec_camera_move_by_delta_camera *)position; /* remember the object being tested */

    GridCellResult cell = update_ow_object_grid_cell((const OWObjectGridCoords *)position, (OverworldMapObject *)list);
    EntrySearch search = find_first_entry_with_id(cell.cellIndex, (const IdTable *)list, cell.tileMask);
    const LayerRegionEntry *entry = (const LayerRegionEntry *)search.first;
    if (entry == NULL) {
        return DEFAULT_LAYER_PRIORITY;
    }

    /* Entries with the same cell id are contiguous. */
    for (; entry->cellId == cell.cellIndex; entry++) {
        const LayerRegionRecord *record = (const LayerRegionRecord *)(list->entries + entry->recordOffset);
        s32 bottom = record->bottom;
        s32 z = position->Z >> 16;

        if (z < bottom) {
            continue;
        }

        if (z > bottom + record->height) {
            continue;
        }

        list->matched = record;

        SourceCoords *target = (SourceCoords *)position;
        Rec_calc_rel_pos_to_target_target *region = (Rec_calc_rel_pos_to_target_target *)list;
        u32 priority = DEFAULT_LAYER_PRIORITY;

        switch (record->kind) {
        case REGION_TARGET_SIDE_COUNT:
            priority = count_actors_on_target_side(target, region);
            break;
        case REGION_ARGS_8_8_0_16:
            priority = resolve_target_actor_count(target, region);
            break;
        case REGION_ARGS_0_16_8_8:
            priority = refresh_target_cursor_and_count(target, region);
            break;
        case REGION_COUNT_BY_TARGET_SIDE:
            priority = count_actors_by_target_side(target, region);
            break;
        case REGION_TARGET_IN_RANGE:
            priority = ai_target_in_range_actor_count(target, region);
            break;
        case REGION_EDGE_TEST:
            priority = count_actors_past_halfplane(target, region);
            break;
        case REGION_FULL_16X16:
            priority = find_actor_for_target(target, region);
            break;
        case REGION_COUNT_BY_FIELD_SIDE:
            priority = ai_actor_count_by_field_side(target, region);
            break;
        case REGION_CHIP_LOCK_COLOUR_ONE:
            priority = battleObject_getChipLockColourOne();
            break;
        default: /* no handler: out of domain */
            break;
        }
        return priority;
    }
    return DEFAULT_LAYER_PRIORITY;
}

/* checkLayerPriority_80318b0(r0 = object) -> r0 */
Next checkLayerPriority_80318b0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the calls below change these; */
    u32 r8 = R8, r9 = R9, r12 = R12;        /* the original saves and restores them */
    R0 = check_layer_priority(G(LayerPoint, R0));
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    R8 = r8, R9 = r9, R12 = r12;
    RETURN_TO_CALLER();
}

/* ── battle_aiIndexToActorCount_8031980 ── */
/* Actor counts for an AI sub-state. */
enum {
    ACTOR_COUNT_AI_SUBSTATE_ONE = 3,   /* AI index 1 */
    ACTOR_COUNT_AI_SUBSTATE_OTHER = 2, /* every other AI index */
};

/* battle_aiIndexToActorCount_8031980: maps an AI index to an actor count.
 * Returns 3 when the index is 1, otherwise 2. */
u32 actor_count_for_ai_index(u32 aiIndex) {
    if (aiIndex == 1) {
        return ACTOR_COUNT_AI_SUBSTATE_ONE;
    }
    return ACTOR_COUNT_AI_SUBSTATE_OTHER;
}

Next battle_aiIndexToActorCount_8031980(void) {
    u32 aiIndex = R0;
    R0 = actor_count_for_ai_index(aiIndex);
    RETURN_TO_CALLER();
}

/* ── returnZero_8031998 ── */
/*
 * returnZero_8031998: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031998-0803199E
 * THUMB, bn6f asm03_0.s:26589). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031998_typed) */
static Next L_returnZero_8031998(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031998: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0803199A: mov r0, #0 */
    r0 = 0;
    /* 0803199C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031998_typed(void) {
    u32 return_address = LR;
    run(L_returnZero_8031998);
    LR = return_address;
}

/*
 * returnZero_8031998() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next returnZero_8031998(void) {
    sub_8031998_typed();
    return DONE;
}

/* ── battle_aiActorCountForTargetSide ── */
/* Directed edge of the half-plane test that splits the target's position into two sides. */
enum {
    AI_SIDE_EDGE_START_X = 4,
    AI_SIDE_EDGE_START_Y = 4,
    AI_SIDE_EDGE_END_X = 0,
    AI_SIDE_EDGE_END_Y = 0x10,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(u32 *point, u32 line_p,
                                                                                             u32 line_q, u32 line_r,
                                                                                             u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battle_aiActorCountForTargetSide(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Count the AI actors on the side where the target lies: take the target's position relative
 * to the actor, classify it with a half-plane test, and look up the actor count for the
 * resulting index. */
u32 count_actors_on_target_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(target, actor);
    u32 sideIndex = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(
        relPos, AI_SIDE_EDGE_START_X, AI_SIDE_EDGE_START_Y, AI_SIDE_EDGE_END_X, AI_SIDE_EDGE_END_Y);

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountForTargetSide(sideIndex);
}

/* battle_aiActorCountForTargetSide(r0 = target, r5 = actor) -> r0 = actor count */
Next battle_aiActorCountForTargetSide(void) {
    R0 = count_actors_on_target_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── layerRegion_handlerArgs8_8_0_16_80319B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_80319B6(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319B6(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).above_zero;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_80319B6(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Fixed box arguments of the check made against the relative position. */
enum { TARGET_BOX_X_EXTENT = 8, TARGET_BOX_Y_EXTENT = 8, TARGET_BOX_Z_OFFSET = 0, TARGET_BOX_Z_EXTENT = 0x10 };

/* Resolve a battle target's relative position, run the cursor blink step
 * on it with the fixed box arguments, then map the result to an actor count.
 * Returns that count. */
u32 resolve_target_actor_count(SourceCoords *targetSlot, Rec_calc_rel_pos_to_target_target *relArg) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_sub_80319B6(targetSlot, relArg);
    u32 blinkResult = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319B6(
        (Rec_cursor_blink_setup_cursor *)relPos, TARGET_BOX_X_EXTENT, TARGET_BOX_Y_EXTENT, TARGET_BOX_Z_OFFSET,
        TARGET_BOX_Z_EXTENT);
    return call_battle_aiIndexToActorCount_8031980_sub_80319B6(blinkResult);
}

/* layerRegion_handlerArgs8_8_0_16_80319B6(r0 = target slot, r5 = relative arg) -> r0 */
Next layerRegion_handlerArgs8_8_0_16_80319B6(void) {
    R0 = resolve_target_actor_count(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── layerRegion_handlerArgs0_16_8_8_80319CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_80319CE(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319CE(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).above_zero;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_80319CE(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* size of the region checked around the target's relative position */
enum { TARGET_REGION_DEPTH = 0x10, TARGET_REGION_EXTENT_X = 8, TARGET_REGION_EXTENT_Y = 8 };

/* Refresh the cursor for a target and return the actor count for the AI index.
 * The original passes the target's relative position through the cursor blink
 * routine and then into the actor-count lookup, which yields the result. */
u32 refresh_target_cursor_and_count(SourceCoords *target, Rec_calc_rel_pos_to_target_target *slot) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_sub_80319CE(target, slot);
    u32 cursorResult = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319CE(
        (Rec_cursor_blink_setup_cursor *)relPos, 0, TARGET_REGION_DEPTH, TARGET_REGION_EXTENT_X,
        TARGET_REGION_EXTENT_Y);
    return call_battle_aiIndexToActorCount_8031980_sub_80319CE(cursorResult);
}

/* layerRegion_handlerArgs0_16_8_8_80319CE(r0 = target, r5 = slot) -> r0; flags are left by the final call */
Next layerRegion_handlerArgs0_16_8_8_80319CE(void) {
    R0 = refresh_target_cursor_and_count(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountByTargetSide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(u32 *point, u32 line_p,
                                                                                            u32 line_q, u32 line_r,
                                                                                            u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Rectangle-style limits passed to the half-plane test as its extra arguments. */
enum { HALF_PLANE_ARG_X_MIN = 0, HALF_PLANE_ARG_Y_MIN = 0x10, HALF_PLANE_ARG_X_MAX = 0xC, HALF_PLANE_ARG_Y_MAX = 0xC };

/* AI query: work out where the target is relative to the acting object,
 * classify that offset with the half-plane test, and return the actor count
 * for the resulting index. */
u32 count_actors_by_target_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(target, actor);

    u32 side_index = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(
        rel_pos, HALF_PLANE_ARG_X_MIN, HALF_PLANE_ARG_Y_MIN, HALF_PLANE_ARG_X_MAX, HALF_PLANE_ARG_Y_MAX);

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(side_index);
}

/* battle_aiActorCountByTargetSide: target and acting object come in as the first two arguments, actor count goes out */
Next battle_aiActorCountByTargetSide(void) {
    R0 = count_actors_by_target_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiTargetInRangeActorCount ── */
/* Panel-rectangle check size (width and height passed to the hit test). */
enum { AI_RANGE_RECT_SIZE = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb);
/* generated wrapper: battleObject_isHitByPanelRectangle_8031570 calls its typed function battleObject_panelHitHead directly (C values, no guest registers) */
static inline u32 call_battleObject_isHitByPanelRectangle_8031570(u32 obj, u32 ya, u32 yb, u32 xa, u32 xb) {
    return battleObject_panelHitHead(G(Rec_battleObject_panelHitHead_obj, obj), ya, yb, xa, xb).hit;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Returns the actor count for the AI target when its panel-rectangle check hits.
 * The target and rel_pos_mode are forwarded unchanged into the relative-position calculation.
 * The rectangle check uses offset (0, 0) with an AI_RANGE_RECT_SIZE x AI_RANGE_RECT_SIZE size. */
u32 ai_target_in_range_actor_count(SourceCoords *target, Rec_calc_rel_pos_to_target_target *rel_pos_mode) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(target, rel_pos_mode);
    u32 ai_index =
        call_battleObject_isHitByPanelRectangle_8031570(rel_pos, 0, AI_RANGE_RECT_SIZE, AI_RANGE_RECT_SIZE, 0);
    return call_battle_aiIndexToActorCount_8031980(ai_index);
}

/* battle_aiTargetInRangeActorCount(r0 = target, r5 = rel_pos_mode) -> r0 */
Next battle_aiTargetInRangeActorCount(void) {
    R0 = ai_target_in_range_actor_count(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── map_layerRegionEdgeTest_8031A16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031A16(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_sub_8031A16(u32 *point, u32 line_p, u32 line_q, u32 line_r,
                                                                        u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_8031A16(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* The region's edge runs from (0, 0) to (REGION_EDGE_END, REGION_EDGE_END). */
enum { REGION_EDGE_END = 0x10 };

/* Find the source's position relative to the target, test that point against the region edge's
 * half-plane, then look up the actor count using the test result as the AI index.
 * Returns the actor count. The condition flags are left as the final callee set them. */
u32 count_actors_past_halfplane(SourceCoords *source_position, Rec_calc_rel_pos_to_target_target *target) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031A16(source_position, target);
    u32 ai_index =
        call_math_pointCrossHalfPlaneTest_8031594_sub_8031A16(rel_pos, 0, REGION_EDGE_END, 0, REGION_EDGE_END);
    return call_battle_aiIndexToActorCount_8031980_sub_8031A16(ai_index);
}

/* map_layerRegionEdgeTest_8031A16(r0 = source position, r5 = target) -> r0; flags from the last callee */
Next map_layerRegionEdgeTest_8031A16(void) {
    R0 = count_actors_past_halfplane(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_layerRegionHandler16x16_8031A2E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031A2E(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_8031A2E(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).above_zero;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_8031A2E(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

enum {
    REGION_WIDTH = 16, /* width of the layer region that is checked */
    REGION_HEIGHT = 16 /* height of the layer region that is checked */
};

/* Resolve the AI actor count for a battle target: convert the target to a
 * position relative to the attacker, check it against a 16x16 region to get the
 * cursor/blink step, then map that step to the actor count. */
u32 find_actor_for_target(SourceCoords *target_pos, Rec_calc_rel_pos_to_target_target *slot) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031A2E(target_pos, slot);
    u32 blink_step = call_textbox_computeCursorBlinkAdvance_80315B8_sub_8031A2E(
        (Rec_cursor_blink_setup_cursor *)rel_pos, 0, REGION_WIDTH, 0, REGION_HEIGHT);
    return call_battle_aiIndexToActorCount_8031980_sub_8031A2E(blink_step);
}

/* battle_layerRegionHandler16x16_8031A2E(r0 = target position, r5 = slot) -> r0 */
Next battle_layerRegionHandler16x16_8031A2E(void) {
    R0 = find_actor_for_target(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountByFieldSide ── */
/* The field's diagonal dividing line runs between this distance on one axis and on the other. */
enum { FIELD_DIAGONAL_EXTENT = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByFieldSide(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC_battle_aiActorCountByFieldSide(u32 *point, u32 y2, u32 y1,
                                                                                       u32 x1, u32 x2) {
    return math_point_left_of_line(point, y2, y1, x1, x2).leftOfLine;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByFieldSide(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Count the actors on the side of the field where the AI target lies.
 * Finds the target's position relative to the field's dividing line, then
 * returns the actor count for that side. */
u32 ai_actor_count_by_field_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByFieldSide(target, actor);
    u32 side = call_math_pointLeftOfLineTest_80315DC_battle_aiActorCountByFieldSide(rel_pos, 0, FIELD_DIAGONAL_EXTENT,
                                                                                    FIELD_DIAGONAL_EXTENT, 0);
    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByFieldSide(side);
}

/* battle_aiActorCountByFieldSide(r0 = target, r5 = actor) -> r0 */
Next battle_aiActorCountByFieldSide(void) {
    R0 = ai_actor_count_by_field_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_getChipLockColourOne_8031A5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battleObject_getChipLockColourOne_8031A5E(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* battleObject_getChipLockColourOne_8031A5E: returns the chip-lockout palette
 * index for the locked state. It asks the AI index lookup for entry 1 and
 * returns that lookup's actor count unchanged (the original tail-returns the
 * callee's result). */
u32 battleObject_getChipLockColourOne(void) {
    return call_battle_aiIndexToActorCount_8031980_battleObject_getChipLockColourOne_8031A5E(1);
}

/* battleObject_getChipLockColourOne_8031A5E(lr) -> r0 */
Next battleObject_getChipLockColourOne_8031A5E(void) {
    R0 = battleObject_getChipLockColourOne();
    RETURN_TO_CALLER();
}

/* ── overworldObject55_ReadStreamEntry_8031A68 ── */
enum { STREAM_ENTRY_SIZE = sizeof(u32), STREAM_END_MARKER = 0xFE };

/* Save the entry's low half, advance the stream, and reset both sentinels. */
void read_stream_entry(u32 stream_addr, const u32 *stream, u16 *last_value, u8 *first_marker, u8 *second_marker) {
    u32 entry = *stream;
    *last_value = entry;
    dword_2013920 = stream_addr + STREAM_ENTRY_SIZE;
    *first_marker = STREAM_END_MARKER;
    *second_marker = STREAM_END_MARKER;
}

Next overworldObject55_ReadStreamEntry_8031A68(void) {
    read_stream_entry(R0, G(u32, R0), G(u16, A_word_2013924), G(u8, A_byte_2013926), G(u8, A_byte_2013927));
    RETURN_TO_CALLER();
}

/* ── checkCoordinateTrigger_8031a7a ── */
GridCellResult update_ow_object_grid_cell(const OWObjectGridCoords *coords, OverworldMapObject *grid);
EntrySearch find_first_entry_with_id(u32 id, const IdTable *table, u32 upper_bound);
EventFlagByte story_flag_test(u32 flag);
ChatboxBlinkResult battleObject_checkCollisionWithTarget(SourceCoords *object,
                                                         Rec_calc_rel_pos_to_target_target *target);
TextboxSetupResult setup_textbox_and_start_print(SourceCoords *object, Rec_calc_rel_pos_to_target_target *target);
CursorRefreshResult textbox_stepAndRefreshWindow(SourceCoords *targetArg, Rec_calc_rel_pos_to_target_target *refArg);
CheckInRangeResult battleObject_checkInAttackRange(SourceCoords *battleObject,
                                                   Rec_calc_rel_pos_to_target_target *target);
AiUpdateResult battle_aiUpdate(SourceCoords *targetArg, Rec_calc_rel_pos_to_target_target *entityArg);
ChatboxBlinkResult test_trigger_edge(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
ChatboxBlinkResult calc_rel_pos_and_advance_textbox_blink(SourceCoords *source,
                                                          Rec_calc_rel_pos_to_target_target *target);
ChatboxBlinkResult ai_point_left_of_line_side_test(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
ChatboxBlinkResult query_cursor_blink_state(void);
ChatboxBlinkResult cursor_blink_on_negative_side(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
ChatboxBlinkResult chatbox_render_battle_cursor_step(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
StoryBlinkResult ai_story_sub3_cursor_update(SourceCoords *target, Rec_calc_rel_pos_to_target_target *rel_arg);
ChatboxBlinkResult update_target_cursor_blink(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);

#define TRIGGER_LAST_FLAGGED 0xE    /* results up to this one also need their event flag set */
#define TRIGGER_FLAG_BASE    0x16EF /* event flag of result N is TRIGGER_FLAG_BASE + N */

/* shape test selected by a trigger record's type */
enum {
    SHAPE_COLLISION_WITH_TARGET = 0x1,
    SHAPE_TEXTBOX_SETUP = 0x2,
    SHAPE_TEXTBOX_STEP = 0x3,
    SHAPE_ATTACK_RANGE = 0x4,
    SHAPE_PANEL_RECTANGLE = 0x9,
    SHAPE_EDGE = 0xA,
    SHAPE_REL_POS_BLINK = 0xB,
    SHAPE_LEFT_OF_LINE = 0xC,
    SHAPE_ALWAYS_FIRST = 0x11,
    SHAPE_ALWAYS_SECOND = 0x12,
    SHAPE_ALWAYS_THIRD = 0x13,
    SHAPE_ALWAYS_FOURTH = 0x14,
    SHAPE_ALWAYS_FIFTH = 0x15,
    SHAPE_NEGATIVE_SIDE = 0x16,
    SHAPE_CURSOR_STEP = 0x17,
    SHAPE_STORY_CURSOR = 0x18,
    SHAPE_HALF_PLANE = 0x19
};

/* layout as this function uses it: one trigger of a grid cell, entries are grouped by cell */
typedef struct {
    u16 cell;
    u16 record_offset; /* from the start of the trigger table's data */
} CellTriggerEntry;

/* layout as this function uses it: the header of the map's trigger table */
typedef struct {
    u8 *data; /* the entries and the records they point to */
} TriggerTableHeader;

/* Run the shape test of a trigger type. A nonzero result means "hit". */
static u32 run_shape_test(u32 type, SourceCoords *position, Rec_calc_rel_pos_to_target_target *target) {
    switch (type) {
    case SHAPE_COLLISION_WITH_TARGET:
        return battleObject_checkCollisionWithTarget(position, target).blink_state;
    case SHAPE_TEXTBOX_SETUP:
        return setup_textbox_and_start_print(position, target).blink_state;
    case SHAPE_TEXTBOX_STEP:
        return textbox_stepAndRefreshWindow(position, target).blinkState;
    case SHAPE_ATTACK_RANGE:
        return battleObject_checkInAttackRange(position, target).blinkState;
    case SHAPE_PANEL_RECTANGLE:
        return battle_aiUpdate(position, target).blinkState;
    case SHAPE_EDGE:
        return test_trigger_edge(position, target).blink_state;
    case SHAPE_REL_POS_BLINK:
        return calc_rel_pos_and_advance_textbox_blink(position, target).blink_state;
    case SHAPE_LEFT_OF_LINE:
        return ai_point_left_of_line_side_test(position, target).blink_state;
    case SHAPE_ALWAYS_FIRST:
    case SHAPE_ALWAYS_SECOND:
    case SHAPE_ALWAYS_THIRD:
    case SHAPE_ALWAYS_FOURTH:
    case SHAPE_ALWAYS_FIFTH:
        return query_cursor_blink_state().blink_state;
    case SHAPE_NEGATIVE_SIDE:
        return cursor_blink_on_negative_side(position, target).blink_state;
    case SHAPE_CURSOR_STEP:
        return chatbox_render_battle_cursor_step(position, target).blink_state;
    case SHAPE_STORY_CURSOR:
        return ai_story_sub3_cursor_update(position, target).blink_state;
    case SHAPE_HALF_PLANE:
        return update_target_cursor_blink(position, target).blink_state;
    default:
        break; /* no handler: not a trigger type the maps use */
    }
    return 0;
}

/* Find the first trigger in the grid cell under `coords` that the position hits. */
CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords) {
    CoordinateTrigger trigger = {0, 0, 0};

    dword_200F3D0 = (Rec_camera_move_by_delta_camera *)coords;
    GridCellResult grid =
        update_ow_object_grid_cell((const OWObjectGridCoords *)coords, (OverworldMapObject *)&dword_2013920);
    EntrySearch search = find_first_entry_with_id(grid.cellIndex, (const IdTable *)&dword_2013920, grid.tileMask);
    const CellTriggerEntry *entry = (const CellTriggerEntry *)search.first;
    if (entry == NULL) {
        return trigger;
    }

    const TriggerTableHeader *table = (const TriggerTableHeader *)&dword_2013920;
    for (; entry->cell == grid.cellIndex; entry++) {
        Rec_find_coordinate_trigger_record *record =
            (Rec_find_coordinate_trigger_record *)(table->data + entry->record_offset);
        s32 start = record->unk_00;
        s32 position = coords->unk_0A;

        if (position < start) {
            continue;
        }
        s32 width = record->unk_02;
        if (position > start + width) {
            continue;
        }

        /* run the shape test for this record's type */
        dword_2013934 = (uintptr_t)record;
        u32 type = record->unk_03;
        u32 result = run_shape_test(type, (SourceCoords *)coords, (Rec_calc_rel_pos_to_target_target *)&dword_2013920);
        if (result == 0) {
            continue;
        }

        trigger.id = result;
        trigger.result = result;
        trigger.type = type;
        if ((s32)result <= TRIGGER_LAST_FLAGGED) {
            EventFlagByte flag = story_flag_test(result + TRIGGER_FLAG_BASE);
            if ((flag.value & flag.mask) == 0) {
                trigger.id = 0;
            }
        }
        return trigger;
    }
    return trigger;
}

/* checkCoordinateTrigger_8031a7a(r0 = coords) -> r0 = trigger id, r1 = test result, r2 = type */
/* register form: the lookup and the trigger tests may overwrite r4-r9 and r12, which must be
 * restored for the caller, and the original also returns the entry value of r8 in r3 */
Next checkCoordinateTrigger_8031a7a(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    CoordinateTrigger trigger = find_coordinate_trigger(G(Rec_check_player_interaction_coords, R0));

    R0 = trigger.id;
    R1 = trigger.result;
    R2 = trigger.type;
    R3 = saved_r8;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── chatbox_getCursorBlinkState_8031B7C ── */
/* chatbox_getCursorBlinkState_8031B7C: 08031B7C-08031B94 THUMB, bn6f asm03_0.s:26408
 * Returns the blink state byte when mode == 1, else 0.
 * The chatbox state base (dword_2013920) is always returned alongside it. */

/* Start of the chatbox state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    Rec_chatbox_getCursorBlinkState_blink_state_ptr *BlinkState;
} ChatboxBlinkState;

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode) {
    ChatboxBlinkResult result;

    result.state_base = A_dword_2013920;
    if (mode != 1) {
        result.blink_state = 0;
        return result;
    }
    /* Follow the state's blink record pointer and read its blink byte. */
    const ChatboxBlinkState *chatbox = (const ChatboxBlinkState *)&dword_2013920;
    result.blink_state = chatbox->BlinkState->unk_01;
    return result;
}

/* chatbox_getCursorBlinkState_8031B7C(r0 = mode) -> r0, r5 */
Next chatbox_getCursorBlinkState_8031B7C(void) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(R0);
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── returnZero_8031B94 ── */
/*
 * returnZero_8031B94: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031B94-08031B9A
 * THUMB, bn6f asm03_0.s:26894). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031B94_typed) */
static Next L_returnZero_8031B94(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031B94: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08031B96: mov r0, #0 */
    r0 = 0;
    /* 08031B98: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031B94_typed(void) {
    u32 return_address = LR;
    run(L_returnZero_8031B94);
    LR = return_address;
}

/*
 * returnZero_8031B94() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next returnZero_8031B94(void) {
    sub_8031B94_typed();
    return DONE;
}

/* ── battleObject_checkCollisionWithTarget_8031B9A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline const u32 *call_battle_calcRelPosToTarget_803172E(SourceCoords *source,
                                                                Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* The directed edge the relative position is tested against. */
enum { HIT_EDGE_LINE_P = 4, HIT_EDGE_LINE_Q = 4, HIT_EDGE_LINE_R = 0, HIT_EDGE_LINE_S = 0x10 };

/* Compute the object's position relative to the target, test it against the hit edge,
 * then pass the side flag on as the mode of the cursor blink state query. */
ChatboxBlinkResult battleObject_checkCollisionWithTarget(SourceCoords *object,
                                                         Rec_calc_rel_pos_to_target_target *target) {
    const u32 *relativePoint = call_battle_calcRelPosToTarget_803172E(object, target);
    struct HalfPlaneTest sideTest =
        half_plane_test(relativePoint, HIT_EDGE_LINE_P, HIT_EDGE_LINE_Q, HIT_EDGE_LINE_R, HIT_EDGE_LINE_S);

    return chatbox_getCursorBlinkState(sideTest.inside);
}

/* battleObject_checkCollisionWithTarget_8031B9A: r0 r5 -> r0 r5 */
Next battleObject_checkCollisionWithTarget_8031B9A(void) {
    ChatboxBlinkResult result =
        battleObject_checkCollisionWithTarget(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── text_setupTextboxAndStartPrint_8031BB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(u32 cursor,
                                                                                                        u32 r2, u32 r3,
                                                                                                        u32 r4,
                                                                                                        u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blink_state;
    u32 cursor_aux;
} call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2
call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2){result.blink_state,
                                                                                                    result.state_base};
}

/* Fixed parameters of the cursor-blink textbox print. The names describe the
 * first, second and fifth arguments of the blink-advance call; their exact
 * meaning is inferred from the call and should be confirmed against the game. */
enum {
    TEXTBOX_BLINK_WIDTH = 8,   /* first fixed argument after the object position */
    TEXTBOX_BLINK_HEIGHT = 8,  /* second fixed argument */
    TEXTBOX_BLINK_LIMIT = 0x10 /* last fixed argument */
};

/* Locate the target relative to the object, start the cursor-blink textbox
 * print with fixed parameters, then query the chatbox blink state. */
TextboxSetupResult setup_textbox_and_start_print(SourceCoords *object, Rec_calc_rel_pos_to_target_target *target) {
    u32 relative = call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(object, target);

    u32 advance = call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(
        relative, TEXTBOX_BLINK_WIDTH, TEXTBOX_BLINK_HEIGHT, 0, TEXTBOX_BLINK_LIMIT);

    call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2 state =
        call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(advance);

    TextboxSetupResult result = {state.blink_state, state.cursor_aux};
    return result;
}

/* text_setupTextboxAndStartPrint_8031BB2: r0 r5 -> r0 r5 */
Next text_setupTextboxAndStartPrint_8031BB2(void) {
    TextboxSetupResult result =
        setup_textbox_and_start_print(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.cursor_aux;
    RETURN_TO_CALLER();
}

/* ── textbox_StepAndRefreshWindow_8031BCA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(u32 cursor,
                                                                                                      u32 r2, u32 r3,
                                                                                                      u32 r4, u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blinkState;
    u32 blinkExtra;
} call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA
call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA){result.blink_state,
                                                                                                  result.state_base};
}

/* Blink advance parameters passed by the textbox refresh (meaning of the values not yet known). */
enum {
    CURSOR_BLINK_ADVANCE_RANGE = 0x10,
    CURSOR_BLINK_ADVANCE_STEP_A = 8,
    CURSOR_BLINK_ADVANCE_STEP_B = 8,
};

CursorRefreshResult textbox_stepAndRefreshWindow(SourceCoords *targetArg, Rec_calc_rel_pos_to_target_target *refArg) {
    CursorRefreshResult result;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(targetArg, refArg);
    u32 blinkAdvance = call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(
        relPos, 0, CURSOR_BLINK_ADVANCE_RANGE, CURSOR_BLINK_ADVANCE_STEP_A, CURSOR_BLINK_ADVANCE_STEP_B);
    call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA state =
        call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(blinkAdvance);
    result.blinkState = state.blinkState;
    result.blinkExtra = state.blinkExtra;
    return result;
}

/* Thin adapter: r0 and r5 in, r0 and r5 out. */
Next textbox_StepAndRefreshWindow_8031BCA(void) {
    CursorRefreshResult res =
        textbox_stepAndRefreshWindow(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.blinkState;
    R5 = res.blinkExtra;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkInAttackRange_08031BE2 ── */
/* Attack-range bounds for the half-plane test: the edge offset is 0, and the
 * width and extent are fixed. */
enum {
    ATTACK_RANGE_WIDTH = 0x10,
    ATTACK_RANGE_EXTENT = 0xC,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(
    u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blinkState;
    u32 extent;
} call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2
call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2){
        result.blink_state, result.state_base};
}

/* Relative position of the battle object to its target, then a half-plane test
 * against fixed bounds (offset 0, width ATTACK_RANGE_WIDTH, extent ATTACK_RANGE_EXTENT),
 * then the chatbox cursor blink lookup on the test result. */
CheckInRangeResult battleObject_checkInAttackRange(SourceCoords *battleObject,
                                                   Rec_calc_rel_pos_to_target_target *target) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(battleObject, target);
    u32 halfPlaneResult = call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(
        relPos, 0, ATTACK_RANGE_WIDTH, ATTACK_RANGE_EXTENT, ATTACK_RANGE_EXTENT);
    call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2 blink =
        call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(halfPlaneResult);

    CheckInRangeResult result;
    result.blinkState = blink.blinkState;
    result.extent = blink.extent;
    return result;
}

/* battleObject_checkInAttackRange_08031BE2(r0 = battleObject, r5 = target) -> r0, r5 */
Next battleObject_checkInAttackRange_08031BE2(void) {
    CheckInRangeResult result =
        battleObject_checkInAttackRange(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blinkState;
    R5 = result.extent;
    RETURN_TO_CALLER();
}

/* ── battle_aiUpdate_8031BFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb);
/* generated wrapper: battleObject_isHitByPanelRectangle_8031570 calls its typed function battleObject_panelHitHead directly (C values, no guest registers) */
static inline u32 call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(u32 obj, u32 ya, u32 yb,
                                                                                          u32 xa, u32 xb) {
    return battleObject_panelHitHead(G(Rec_battleObject_panelHitHead_obj, obj), ya, yb, xa, xb).hit;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blinkState;
    u32 blinkAux;
} call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA
call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA){result.blink_state,
                                                                                     result.state_base};
}

/* Panel rectangle used by the hit test: x = 0, y = 0x10, size 0x10. */
static const u32 PANEL_RECT_X = 0;
static const u32 PANEL_RECT_Y = 0x10;
static const u32 PANEL_RECT_SIZE = 0x10;

/* Find the target-relative position, test whether that position hits the
 * panel rectangle, then read the chatbox cursor blink state using the hit
 * result. Only the hit flag of the rectangle test is kept; its other outputs
 * are scratch values. */
AiUpdateResult battle_aiUpdate(SourceCoords *targetArg, Rec_calc_rel_pos_to_target_target *entityArg) {
    AiUpdateResult res;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(targetArg, entityArg);
    u32 hit = call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(relPos, PANEL_RECT_X,
                                                                                      PANEL_RECT_Y, PANEL_RECT_SIZE, 0);
    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA blink =
        call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(hit);
    res.blinkState = blink.blinkState;
    res.blinkAux = blink.blinkAux;
    return res;
}

/* battle_aiUpdate_8031BFA(r0, r5) -> r0, r5 */
Next battle_aiUpdate_8031BFA(void) {
    AiUpdateResult res = battle_aiUpdate(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.blinkState;
    R5 = res.blinkAux;
    RETURN_TO_CALLER();
}

/* ── map_coordTriggerEdgeTest_8031C12 ── */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

enum {
    /* The trigger edge runs from (0, 0) to (16, 16), relative to the target. */
    TRIGGER_EDGE_START = 0,
    TRIGGER_EDGE_END = 0x10
};

/* Coordinate-trigger edge test: takes the position relative to the target,
 * checks which side of the trigger edge it falls on, and hands that answer
 * (1 = negative side) to the chatbox cursor blink query, whose result it returns. */
ChatboxBlinkResult test_trigger_edge(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult relative = calc_rel_pos_to_target(source, target);
    struct HalfPlaneTest side = half_plane_test(relative.relative_position, TRIGGER_EDGE_START, TRIGGER_EDGE_END,
                                                TRIGGER_EDGE_START, TRIGGER_EDGE_END);
    return chatbox_getCursorBlinkState(side.inside);
}

/* map_coordTriggerEdgeTest_8031C12(r0 = source coords, r5 = target record) -> r0, r5 */
Next map_coordTriggerEdgeTest_8031C12(void) {
    ChatboxBlinkResult result = test_trigger_edge(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosAndAdvanceTextboxBlink_8031C2A ── */
/* Cursor blink period in frames, passed to the textbox blink advance. */
enum { CURSOR_BLINK_PERIOD = 0x10 };

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Relative position of `target` from `source`, then advance the textbox cursor blink
 * with fixed parameters (advance step 1, period CURSOR_BLINK_PERIOD) and return the
 * resulting chatbox blink state. */
ChatboxBlinkResult calc_rel_pos_and_advance_textbox_blink(SourceCoords *source,
                                                          Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult rel_pos = calc_rel_pos_to_target(source, target);
    CursorBlinkRegs blink = cursor_blink_setup((Rec_cursor_blink_setup_cursor *)rel_pos.relative_position, 1,
                                               CURSOR_BLINK_PERIOD, 1, CURSOR_BLINK_PERIOD);
    return chatbox_getCursorBlinkState(blink.above_zero);
}

/* battle_calcRelPosAndAdvanceTextboxBlink_8031C2A: 08031C2A-08031C42 THUMB
 * source, target -> blink state and chatbox state base (from the blink state call) */
Next battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(void) {
    ChatboxBlinkResult result =
        calc_rel_pos_and_advance_textbox_blink(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_aiPointLeftOfLineSideTest_8031C42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiPointLeftOfLineSideTest_8031C42(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, target).relative_position;
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC_battle_aiPointLeftOfLineSideTest_8031C42(u32 point, u32 y2,
                                                                                                 u32 y1, u32 x1,
                                                                                                 u32 x2) {
    return math_point_left_of_line(G(u32, point), y2, y1, x1, x2).leftOfLine;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

enum {
    AI_SIDE_LINE_END = 0xE /* far coordinate of the fixed diagonal line used by the side test */
};

/* AI side-of-line check: take the position relative to the target, test whether it lies left of a
 * fixed diagonal line, and feed that verdict to the cursor blink query, whose result is returned. */
ChatboxBlinkResult ai_point_left_of_line_side_test(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    u32 relative_pos = call_battle_calcRelPosToTarget_803172E_battle_aiPointLeftOfLineSideTest_8031C42(source, target);

    u32 left_of_line = call_math_pointLeftOfLineTest_80315DC_battle_aiPointLeftOfLineSideTest_8031C42(
        relative_pos, 0, AI_SIDE_LINE_END, AI_SIDE_LINE_END, 0);

    return chatbox_getCursorBlinkState(left_of_line);
}

/* battle_aiPointLeftOfLineSideTest_8031C42(r0, r5) -> r0, r5 */
Next battle_aiPointLeftOfLineSideTest_8031C42(void) {
    ChatboxBlinkResult result =
        ai_point_left_of_line_side_test(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── sub_8031C5A ── */
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Ask the chatbox for the battle textbox cursor blink state.
 * Mode 1 reads the state byte (any other mode yields 0). */
ChatboxBlinkResult query_cursor_blink_state(void) {
    return chatbox_getCursorBlinkState(1);
}

/* sub_8031C5A() -> blink state, chatbox state base */
Next sub_8031C5A(void) {
    ChatboxBlinkResult result = query_cursor_blink_state();
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_getCursorBlinkIfTargetOnNegativeSide ── */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Half-plane test edge: runs from the start point to the end point. */
enum {
    HALF_PLANE_EDGE_START_X = 2,
    HALF_PLANE_EDGE_START_Y = 2,
    HALF_PLANE_EDGE_END_X = 0,
    HALF_PLANE_EDGE_END_Y = 0x10,
};

/* Cursor blink for a target on the negative side: relative position of the target,
 * a half-plane test against a fixed edge, then the blink state.
 * Returns the blink state and the chatbox state base that the chatbox query hands back. */
ChatboxBlinkResult cursor_blink_on_negative_side(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult rel_pos = calc_rel_pos_to_target(source, target);
    /* The first member of the result is the address of the relative-position block;
     * the header names it after a register, so it is read through the result's address. */
    const u32 *rel_pos_block = *(u32 **)&rel_pos;
    struct HalfPlaneTest test = half_plane_test(rel_pos_block, HALF_PLANE_EDGE_START_X, HALF_PLANE_EDGE_START_Y,
                                                HALF_PLANE_EDGE_END_X, HALF_PLANE_EDGE_END_Y);
    return chatbox_getCursorBlinkState(test.inside);
}

/* battle_getCursorBlinkIfTargetOnNegativeSide (0x08031C64): source and target -> blink state */
Next battle_getCursorBlinkIfTargetOnNegativeSide(void) {
    ChatboxBlinkResult result =
        cursor_blink_on_negative_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderBattleCursorStep_8031C7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

/* blinkMode: 1 if the blink advances this step, else 0. The scratch fields are
 * values the callee leaves in working registers; this step does not use them. */
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(u32 cursor,
                                                                                                        u32 r2, u32 r3,
                                                                                                        u32 r4,
                                                                                                        u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Fixed cursor geometry passed to the blink-advance step: size and span. */
enum {
    CURSOR_BLINK_SIZE = 0xE,
    CURSOR_BLINK_SPAN = 0x10,
};

/* Battle cursor step: position the cursor, advance its blink timer with fixed
 * cursor geometry, then read back the blink state. Returns that blink state. */
ChatboxBlinkResult chatbox_render_battle_cursor_step(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(source, target);
    /* Cursor geometry: size, size, unused offset, span */
    u32 blinkMode = call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(
        relPos, CURSOR_BLINK_SIZE, CURSOR_BLINK_SIZE, 0, CURSOR_BLINK_SPAN);
    return chatbox_getCursorBlinkState(blinkMode);
}

/* chatbox_renderBattleCursorStep_8031C7C: r0 r5 -> r0 r5 */
Next chatbox_renderBattleCursorStep_8031C7C(void) {
    ChatboxBlinkResult blink =
        chatbox_render_battle_cursor_step(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = blink.blink_state;
    R5 = blink.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_aiStorySub3_8031C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(u32 cursor, u32 r2, u32 r3,
                                                                                            u32 r4, u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blink_state;
    u32 blink_flag;
} call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94
call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94){result.blink_state,
                                                                                        result.state_base};
}

StoryBlinkResult ai_story_sub3_cursor_update(SourceCoords *target, Rec_calc_rel_pos_to_target_target *rel_arg) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(target, rel_arg);

    /* Fixed blink parameters passed to the textbox routine. */
    const u32 blink_mode = 0;
    const u32 blink_step = 0x10;
    const u32 blink_rate = 2;
    const u32 blink_count = 2;
    u32 advanced = call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(
        rel_pos, blink_mode, blink_step, blink_rate, blink_count);

    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94 state =
        call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(advanced);
    StoryBlinkResult result = {state.blink_state, state.blink_flag};
    return result;
}

/* battle_aiStorySub3_8031C94(r0 = target, r5 = rel_arg) -> r0, r5 */
Next battle_aiStorySub3_8031C94(void) {
    StoryBlinkResult result =
        ai_story_sub3_cursor_update(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.blink_flag;
    RETURN_TO_CALLER();
}

/* ── sub_8031CAC ── */
/* Directed edge of the hard-coded half-plane test applied to the target's relative position. */
enum { TEST_EDGE_P = 0, TEST_EDGE_Q = 16, TEST_EDGE_R = 14, TEST_EDGE_S = 14 };

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Test which side of a fixed edge the target's relative position is on, and use the answer
 * as the mode for reading the chatbox cursor blink state. */
ChatboxBlinkResult update_target_cursor_blink(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult relative = calc_rel_pos_to_target(source, target);
    struct HalfPlaneTest test =
        half_plane_test(relative.relative_position, TEST_EDGE_P, TEST_EDGE_Q, TEST_EDGE_R, TEST_EDGE_S);
    return chatbox_getCursorBlinkState(test.inside);
}

Next sub_8031CAC(void) {
    ChatboxBlinkResult result =
        update_target_cursor_blink(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}
