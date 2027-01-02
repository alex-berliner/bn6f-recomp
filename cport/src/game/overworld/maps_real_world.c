/*
 * overworld/maps_real_world.c
 * Entry code of the real-world maps: graphics, animations and objects.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ACDCTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_map_tiles_state(u32 map_group, u32 map_number);

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_acdc_town_map_objects(u32 r5);
/* generated wrapper: ACDCTown_SpawnMapObjectsForMap calls its typed function spawn_acdc_town_map_objects directly (C values, no guest registers) */
static inline void call_ACDCTown_SpawnMapObjectsForMap(u32 r5) {
    spawn_acdc_town_map_objects(r5);
}

/* Load ACDC Town's map for the current map number: set the warp data, load
 * tiles, coordinate events, camera, sprites, text archives and map objects,
 * then store the map's per-map data pointer in the game state. */
void acdc_town_enter_map_group(GameState *gameState) {
    u32 mapNumber = gameState->MapNumber;
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;

    /* Point the warp state at this map's warp data */
    warp->WarpDataPtr = off_804CE68[mapNumber];

    /* Map tiles and coordinate-triggered events */
    init_map_tiles_state(gameState->MapGroup, gameState->MapNumber);
    decompress_coord_event(gameState->MapGroup, gameState->MapNumber);

    /* Camera centred on the player */
    camera_init(gameState->PlayerX, gameState->PlayerY, gameState->PlayerZ, gameState->MapGroup, gameState->MapNumber);
    call_decompAndCopyMapTiles_8030472();

    /* Uncompressed sprites used by this map */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = gameState->MapNumber;
    call_uncompSprite_8002906(off_804CEFC[mapNumber]);

    /* Map text and NPC/objects */
    gameState = chatbox_uncomp_map_text_archives(gameState);
    call_ACDCTown_SpawnMapObjectsForMap((uintptr_t)gameState);

    /* Per-map data pointer */
    mapNumber = gameState->MapNumber;
    gameState->Unk_64 = off_804D0E4[mapNumber];
}

/* ACDCTown_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next ACDCTown_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    acdc_town_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── ACDCTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Load ACDC Town's background tile animations. The table holds one
 * 0xFFFFFFFF-terminated list of animation scripts per map (all empty here). */
void load_acdc_town_gfx_anims(u32 map_index) {
    call_LoadGFXAnims(off_804CF44[map_index]);
}

/* ACDCTown_LoadGFXAnims(r1 = map index within ACDC Town) */
Next ACDCTown_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2; /* the original leaves the scaled index in r1 unless the loader replaces it */
    load_acdc_town_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── ACDCTown_SpawnMapObjectsForMap ── */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);

/* ACDC Town: one spawn list per map number (byte_804CFBC, byte_804CFD4, dword_804D08C, ...). */
#define ACDC_TOWN_SPAWN_LISTS off_804CF9C

/* Spawn the map objects of the current ACDC Town map.
 * The object is handed on to the spawn handlers.
 * last_z_or_pool_end is set from the last spawn_objects_from_list call; it stays as it is when there is none. */
void spawn_acdc_town_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = ACDC_TOWN_SPAWN_LISTS[map_number];

    *last_z_or_pool_end = spawn_listed_objects(spawn_list, object, 0, *last_z_or_pool_end).last_z_or_pool_end;
}

/* The same for callers that do not need last_z_or_pool_end. */
void spawn_acdc_town_map_objects(u32 object) {
    u32 last_z_or_pool_end = 0;
    spawn_acdc_town_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
}

Next ACDCTown_SpawnMapObjectsForMap(void) {
    spawn_acdc_town_map_objects_with_last_z_or_pool_end(R5, &R3);
    RETURN_TO_CALLER();
}

/* ── CentralTown_EnterMapGroup ── */
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void spawn_central_town_map_objects(u32 state_address);

/* Per-map-number ROM tables for the Central Town map group (word entries). */
#define CENTRAL_TOWN_WARP_DATA    asm04       /* off_804E38C */
#define CENTRAL_TOWN_SPRITE_LISTS off_804E698 /* sprites to decompress */
#define CENTRAL_TOWN_UNK_64_TABLE off_804E9CC
#define MAP_SPRITE_STATE_BUFFER   A_eT4BattleObject20_LinkedList_Prev /* unk_2037800 */

/* Load everything needed to enter a Central Town map: warp data, tiles,
 * collision/event data, camera, sprites, text and map objects. */
void central_town_enter_map(GameState *state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 warp_map = state->MapNumber;
    warp->WarpDataPtr = CENTRAL_TOWN_WARP_DATA[warp_map];

    /* background tiles */
    u32 tiles_group = state->MapGroup;
    u32 tiles_map = state->MapNumber;
    init_map_tiles_state(tiles_group, tiles_map);

    /* collision and event data */
    u32 event_group = state->MapGroup;
    u32 event_map = state->MapNumber;
    decompress_coord_event(event_group, event_map);

    /* camera on the player */
    u32 player_x = state->PlayerX;
    u32 player_y = state->PlayerY;
    u32 player_z = state->PlayerZ;
    u32 map_group = state->MapGroup;
    u32 map_number = state->MapNumber;
    camera_init(player_x, player_y, player_z, map_group, map_number);

    decomp_and_copy_map_tiles();

    /* sprites used by this map */
    init_uncomp_sprite_state(MAP_SPRITE_STATE_BUFFER);
    u32 sprite_map = state->MapNumber;
    uncomp_sprite_list(CENTRAL_TOWN_SPRITE_LISTS[sprite_map]);

    state = chatbox_uncomp_map_text_archives(state);
    spawn_central_town_map_objects((uintptr_t)state);

    u32 table_map = state->MapNumber;
    state->Unk_64 = CENTRAL_TOWN_UNK_64_TABLE[table_map];
}

/* CentralTown_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next CentralTown_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    central_town_enter_map(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── CentralTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_CentralTown_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* generated wrappers of the game functions it calls (tools/abi/gen.py)
 * call_LoadGFXAnims_CentralTown_LoadGFXAnims(r0 = guest address of a GFX anim script list) runs LoadGFXAnims
 * and leaves its results in the registers, so it takes the guest address directly. */

/* Start the background tile/palette animations for one Central Town map.
 * off_804E6E4 holds, per map, a 0xFFFFFFFF-terminated list of GFX anim scripts. */
void load_central_town_gfx_anims(u32 map_index) {
    /* Guest address of this map's GFX anim script list. */
    u32 *anim_list = off_804E6E4[map_index];

    call_LoadGFXAnims_CentralTown_LoadGFXAnims(anim_list);
}

/* CentralTown_LoadGFXAnims(r1 = map index within Central Town) */
Next CentralTown_LoadGFXAnims(void) {
    u32 map_index = R1;

    R1 = map_index * 4; /* the original's table offset stays in r1 unless LoadGFXAnims changes it */
    load_central_town_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── CentralTown_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the overworld map objects of the current Central Town area map
 * (town, Lan's house, Lan's room, bathroom, AsterLand), using the per-map
 * spawn list table. */
void spawn_central_town_map_objects(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_804E738[map_number];

    spawn_objects_from_list(spawn_list, object);
}

/* CentralTown_SpawnMapObjectsForMap(r5) */
Next CentralTown_SpawnMapObjectsForMap(void) {
    spawn_central_town_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── CyberAcademy_EnterMapGroup ── */
/* typed functions of the game it calls */
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void spawn_cyber_academy_map_objects(u32 game_state_address);

/* Load everything for entering a Cyber Academy map: warp data, map tiles,
 * coordinate events, camera, sprites, map text and map objects. */
void cyber_academy_enter_map_group(GameState *game) {
    u32 map_number = game->MapNumber;

    /* Point the warp state at this map's warp table */
    eToolkit.Warp2011bb0_Ptr->WarpDataPtr = asm05[map_number];

    init_map_tiles_state(game->MapGroup, game->MapNumber);
    decompress_coord_event(game->MapGroup, game->MapNumber);

    /* Place the camera at the player's position */
    camera_init(game->PlayerX, game->PlayerY, game->PlayerZ, game->MapGroup, game->MapNumber);
    decomp_and_copy_map_tiles();

    /* Load this map's sprite set */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    map_number = game->MapNumber;
    uncomp_sprite_list(off_80526F4[map_number]);

    chatbox_uncomp_map_text_archives(game);
    spawn_cyber_academy_map_objects((uintptr_t)game);

    /* Per-map data pointer */
    map_number = game->MapNumber;
    game->Unk_64 = off_8052EE8[map_number];
}

/* CyberAcademy_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next CyberAcademy_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    cyber_academy_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── CyberAcademy_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_CyberAcademy_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Start the GFX animations of one Cyber Academy map. Each table entry points to that map's
 * 0xFFFFFFFF-terminated list of animation scripts (some maps have an empty list).
 * The list is loaded by the game's LoadGFXAnims, called through its generated wrapper
 * call_LoadGFXAnims_CyberAcademy_LoadGFXAnims, which takes the list's address as a guest value. */
void load_cyber_academy_gfx_anims(u32 map_index) {
    u32 *anim_list = off_8052778[map_index];
    call_LoadGFXAnims_CyberAcademy_LoadGFXAnims(anim_list);
}

/* CyberAcademy_LoadGFXAnims(r1 = map index)
 * r1 is an output: the original leaves the table offset in it going into LoadGFXAnims,
 * so it is set here before the call and the callee's wrapper does not overwrite it. */
Next CyberAcademy_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2;
    load_cyber_academy_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── CyberAcademy_SpawnMapObjectsForMap ── */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);

/* Pick the spawn list of the current Cyber Academy map (GameState.MapNumber
 * indexes the table of per-map lists) and spawn every object on it.
 * Returns how many objects spawned.
 * last_z_or_pool_end is set from the last spawn_objects_from_list call; it stays as it is when there is none. */
u32 spawn_current_map_object_list(u32 object, u32 *last_z_or_pool_end) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_8052808[map_number];

    SpawnListResult list_result = spawn_listed_objects(spawn_list, object, 0, *last_z_or_pool_end);
    *last_z_or_pool_end = list_result.last_z_or_pool_end;
    return list_result.count;
}

/* Spawn the map objects of the current Cyber Academy map. */
void spawn_cyber_academy_map_objects(u32 object) {
    u32 last_z_or_pool_end = 0;
    spawn_current_map_object_list(object, &last_z_or_pool_end);
}

Next CyberAcademy_SpawnMapObjectsForMap(void) {
    u32 spawned_count = spawn_current_map_object_list(R5, &R3);
    RETURN_TO_CALLER();
}

/* ── SeasideTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void spawn_seaside_town_map_objects(u32 game_state_address);

/* Enter a map of the Seaside Town group: set up its warp table, tiles, coordinate
 * events, camera, sprites, text archives and map objects. */
void seaside_town_enter_map_group(GameState *game_state) {

    /* per-map warp data */
    eToolkit.Warp2011bb0_Ptr->WarpDataPtr = asm06[game_state->MapNumber];

    init_map_tiles_state(game_state->MapGroup, game_state->MapNumber);
    decompress_coord_event(game_state->MapGroup, game_state->MapNumber);

    camera_init(game_state->PlayerX, game_state->PlayerY, game_state->PlayerZ, game_state->MapGroup,
                game_state->MapNumber);

    decomp_and_copy_map_tiles();

    /* load the map's sprites from its sprite list */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    uncomp_sprite_list(off_8059624[game_state->MapNumber]);

    game_state = chatbox_uncomp_map_text_archives(game_state);
    spawn_seaside_town_map_objects((uintptr_t)game_state);

    /* per-map pointer */
    game_state->Unk_64 = off_8059DE8[game_state->MapNumber];
}

/* SeasideTown_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next SeasideTown_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    seaside_town_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── SeasideTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_SeasideTown_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Load the tile/palette animation scripts for the given Seaside Town map (0..4).
 * off_8059678 has one script list per map, each a 0xFFFFFFFF-terminated array of GFX animation scripts. */
void seaside_town_load_gfx_anims(u32 map_index) {

    u32 *anim_scripts = off_8059678[map_index];
    call_LoadGFXAnims_SeasideTown_LoadGFXAnims(anim_scripts);
}

/* SeasideTown_LoadGFXAnims(r1 = map index). The original scales r1 to the table byte offset
 * before loading, so it is set ahead of the call; LoadGFXAnims may then change it. */
Next SeasideTown_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2;
    seaside_town_load_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── SeasideTown_SpawnMapObjectsForMap ── */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);

/* Spawn the map objects of the current Seaside Town map.
 * The map number indexes a table of spawn-data lists.
 * last_z_or_pool_end is set from the last spawn_objects_from_list call; it stays as it is when there is none. */
void spawn_seaside_town_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_80596E0[map_number];

    *last_z_or_pool_end = spawn_listed_objects(spawn_list, object, 0, *last_z_or_pool_end).last_z_or_pool_end;
}

/* The same for callers that do not need last_z_or_pool_end. */
void spawn_seaside_town_map_objects(u32 object) {
    u32 last_z_or_pool_end = 0;
    spawn_seaside_town_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
}

/* SeasideTown_SpawnMapObjectsForMap(r5) */
Next SeasideTown_SpawnMapObjectsForMap(void) {
    spawn_seaside_town_map_objects_with_last_z_or_pool_end(R5, &R3);
    /* left as the list spawner leaves them: the end marker it stopped on, carry and overflow clear */
    RETURN_TO_CALLER();
}

/* ── GreenTown_EnterMapGroup ── */
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void green_town_spawn_map_objects(u32 game_state_address);

/* Load everything needed to enter a Green Town map: warp data, map tiles,
 * coordinate events, camera, sprites, text archives and the map's objects,
 * then remember the map's per-map data pointer. */
void green_town_enter_map_group(GameState *game_state) {
    u32 map_number = game_state->MapNumber;

    /* Point the warp state at this map's warp table */
    Warp2011bb0 *warp_state = eToolkit.Warp2011bb0_Ptr;
    warp_state->WarpDataPtr = asm07[map_number];

    init_map_tiles_state(game_state->MapGroup, game_state->MapNumber);
    decompress_coord_event(game_state->MapGroup, game_state->MapNumber);

    /* Center the camera on the player */
    camera_init(game_state->PlayerX, game_state->PlayerY, game_state->PlayerZ, game_state->MapGroup,
                game_state->MapNumber);
    decomp_and_copy_map_tiles();

    /* Load this map's uncompressed sprite set */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    map_number = game_state->MapNumber;
    uncomp_sprite_list(off_805DF74[map_number]);

    chatbox_uncomp_map_text_archives(game_state);
    green_town_spawn_map_objects((uintptr_t)game_state);

    /* Per-map data pointer */
    map_number = game_state->MapNumber;
    game_state->Unk_64 = off_805E1FC[map_number];
}

/* GreenTown_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next GreenTown_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    green_town_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── GreenTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_GreenTown_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Start the background tile/palette animations for a Green Town map.
 * off_805DFB4 holds one 0xFFFFFFFF-terminated list of GFX anim scripts per map. */
void load_green_town_gfx_anims(u32 map) {
    u32 *anim_list = off_805DFB4[map];
    call_LoadGFXAnims_GreenTown_LoadGFXAnims(anim_list);
}

/* GreenTown_LoadGFXAnims(r1 = map number within Green Town) */
Next GreenTown_LoadGFXAnims(void) {
    u32 map = R1;
    R1 = map * 4; /* the original leaves the table offset in r1 going into LoadGFXAnims */
    load_green_town_gfx_anims(map);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── GreenTown_SpawnMapObjectsForMap ── */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);

/* GreenTown spawn lists, indexed by the current map number (5 maps). */
#define GREEN_TOWN_SPAWN_LIST_TABLE pt_805E008

/* Spawn the map objects of the current Green Town map from that map's spawn list.
 * `object` is handed on to the spawn routines.
 * last_z_or_pool_end is set from the last spawn_objects_from_list call; it stays as it is when there is none. */
void green_town_spawn_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = GREEN_TOWN_SPAWN_LIST_TABLE[map_number];
    *last_z_or_pool_end = spawn_listed_objects(spawn_list, object, 0, *last_z_or_pool_end).last_z_or_pool_end;
}

/* The same for callers that do not need last_z_or_pool_end. */
void green_town_spawn_map_objects(u32 object) {
    u32 last_z_or_pool_end = 0;
    green_town_spawn_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
}

Next GreenTown_SpawnMapObjectsForMap(void) {
    green_town_spawn_map_objects_with_last_z_or_pool_end(R5, &R3);
    RETURN_TO_CALLER();
}

/* ── SkyTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_SkyTown_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_SkyTown_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_SkyTown_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_sky_town_map_objects(u32 object_ctx);
/* generated wrapper: SkyTown_SpawnMapObjectsForMap calls its typed function spawn_sky_town_map_objects directly (C values, no guest registers) */
static inline void call_SkyTown_SpawnMapObjectsForMap(u32 object_ctx) {
    spawn_sky_town_map_objects(object_ctx);
}

/* Set up a Sky Town map on entry: warp data, map tiles, coordinate events, camera,
 * sprites, text archives, map objects and the per-map data pointer. */
void sky_town_enter_map_group(GameState *state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 map_number = state->MapNumber;

    /* A_asm08 is off_8060184: warp data pointers, indexed by map number */
    warp->WarpDataPtr = asm08[map_number];

    call_initMapTilesState_803037c_SkyTown_EnterMapGroup(state->MapGroup, state->MapNumber);
    decompress_coord_event(state->MapGroup, state->MapNumber);
    camera_init(state->PlayerX, state->PlayerY, state->PlayerZ, state->MapGroup, state->MapNumber);
    call_decompAndCopyMapTiles_8030472_SkyTown_EnterMapGroup();

    /* load this map's sprites */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev); /* unk_2037800 */
    map_number = state->MapNumber;
    call_uncompSprite_8002906_SkyTown_EnterMapGroup(off_80603D8[map_number]);

    chatbox_uncomp_map_text_archives(state);
    call_SkyTown_SpawnMapObjectsForMap((uintptr_t)state);

    map_number = state->MapNumber;
    state->Unk_64 = off_80606BC[map_number];
}

/* SkyTown_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next SkyTown_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    sky_town_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── SkyTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_SkyTown_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Per-area tables of animated-tile scripts for Sky Town, each a
 * list of GFXAnimScript pointers terminated by 0xFFFFFFFF. The outer
 * table A_off_8060418 has one entry per Sky Town sub-area. */

/* Start the background tile animations for the given Sky Town sub-area. */
void load_sky_town_gfx_anims(u32 area) {
    u32 *scriptList = off_8060418[area];
    call_LoadGFXAnims_SkyTown_LoadGFXAnims(scriptList);
}

/* SkyTown_LoadGFXAnims(r1 = sub-area index) */
Next SkyTown_LoadGFXAnims(void) {
    load_sky_town_gfx_anims(R1);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── SkyTown_SpawnMapObjectsForMap ── */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);

/* Spawn the map objects of the current Sky Town map.
 * pt_8060464 holds one spawn-data list pointer per map number.
 * object_ctx is the caller's object context, handed straight on to the spawner.
 * last_z_or_pool_end is set from the last spawn_objects_from_list call; it stays as it is when there is none. */
void spawn_sky_town_map_objects_with_last_z_or_pool_end(u32 object_ctx, u32 *last_z_or_pool_end) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = pt_8060464[map_number];

    *last_z_or_pool_end = spawn_listed_objects(spawn_list, object_ctx, 0, *last_z_or_pool_end).last_z_or_pool_end;
}

/* The same for callers that do not need last_z_or_pool_end. */
void spawn_sky_town_map_objects(u32 object_ctx) {
    u32 last_z_or_pool_end = 0;
    spawn_sky_town_map_objects_with_last_z_or_pool_end(object_ctx, &last_z_or_pool_end);
}

/* SkyTown_SpawnMapObjectsForMap(r5) */
Next SkyTown_SpawnMapObjectsForMap(void) {
    spawn_sky_town_map_objects_with_last_z_or_pool_end(R5, &R3);
    RETURN_TO_CALLER();
}

/* ── cutscene_setWords74And78ClearObjByte19_8061408 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_sub_809F904_result;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result call_sub_809F904_sub_8061408(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result){result, result == 0, (s32)result < 0};
}

/* Cutscene state, layout as this function uses it: two words set during setup. */
typedef struct {
    u8 pad_00[0x74];
    s32 unk_74;
    s32 unk_78;
} CutsceneSetupRecord;

enum { CUTSCENE_UNK_74_INITIAL = -(4 << 16), CUTSCENE_UNK_78_INITIAL = 1 << 15 };

/* Initialise two words of the cutscene state, then clear byte 0x19 of the NPC.
 * Returns the result of that clear. */
static u32 start_cutscene_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneSetupRecord *cutscene = (CutsceneSetupRecord *)eToolkit.CutsceneStatePtr;
    cutscene->unk_74 = CUTSCENE_UNK_74_INITIAL;
    cutscene->unk_78 = CUTSCENE_UNK_78_INITIAL;

    return call_sub_809F904_sub_8061408(npc).result;
}

/* cutscene_setWords74And78ClearObjByte19_8061408(r5 = NPC) -> r0 = callee's result; N and Z from it, C and V clear. */
Next cutscene_setWords74And78ClearObjByte19_8061408(void) {
    R0 = start_cutscene_and_clear_npc_byte(G(OverworldNPCObject, R5));
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── npc_stepCutsceneMotionFloorZero_8061422 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_sub_809F904_result_sub_8061422;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061422 call_sub_809F904_sub_8061422(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061422){result, result == 0, (s32)result < 0};
}

/* a value that sets only the N flag when compared with 0 */
#define NEGATIVE_FLAG_VALUE 0x80000000u

/* Motion values in the cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 Speed;
    u32 Deceleration;
} NPCMotionState;

/* The NPC object with its Z position taken as a whole word, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x2C];
    u32 Z;
} NPCWordZView;

typedef struct {
    u32 speed;
    u32 deceleration;
} DecelerateResult;

/* Slow the motion down by one step and move the object's Z by the new speed.
 * Once Z reaches 0 (or passes it), pin it there and run sub_809F904 on the
 * object. */
static DecelerateResult step_decelerating_z(OverworldNPCObject *object) {
    NPCMotionState *motion = (NPCMotionState *)eToolkit.CutsceneStatePtr;
    NPCWordZView *position = (NPCWordZView *)object;
    u32 z = position->Z;
    DecelerateResult result;

    result.speed = motion->Speed;
    result.deceleration = motion->Deceleration;
    result.speed -= result.deceleration;
    motion->Speed = result.speed;

    z += result.speed;
    position->Z = z;

    if ((s32)z > 0) {
    } else {
        position->Z = 0;
        call_sub_809F904_sub_8061422(object);
    }
    return result;
}

Next npc_stepCutsceneMotionFloorZero_8061422(void) {
    DecelerateResult result = step_decelerating_z(G(OverworldNPCObject, R5));
    R2 = result.deceleration;
    RETURN_TO_CALLER();
}

/* ── npc_initCutsceneStepAndDecay_8061B6C ── */
/* layout as this function uses it: part of the cutscene state */
typedef struct {
    u8 pad_00[0x74];
    u32 Step;  /* 0x74 */
    u32 Decay; /* 0x78 */
} CutsceneStepRecord;

enum {
    CUTSCENE_STEP_INIT = 5 << 16,
    CUTSCENE_DECAY_INIT = 1 << 15,
};

u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* Set the cutscene's starting step and decay, then clear byte 0x19 of the NPC. */
static void init_cutscene_step_and_decay(OverworldNPCObject *npc) {
    CutsceneStepRecord *cutscene = (CutsceneStepRecord *)eToolkit.CutsceneStatePtr;

    cutscene->Step = CUTSCENE_STEP_INIT;
    cutscene->Decay = CUTSCENE_DECAY_INIT;

    clear_npc_byte_19(npc);
}

Next npc_initCutsceneStepAndDecay_8061B6C(void) {
    init_cutscene_step_and_decay(G(OverworldNPCObject, R5));
    /* the original's shift that builds the decay value leaves C clear */
    cpu.c = 0;
    RETURN_TO_CALLER();
}

/* ── npc_stepCutsceneMotionFloorNeg20_8061B84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_sub_809F904_result_sub_8061B84;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061B84 call_sub_809F904_sub_8061B84(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061B84){result, result == 0, (s32)result < 0};
}

/* Cutscene motion step for an NPC: it falls under the cutscene's vertical speed while drifting along
 * X; on reaching the floor height it is clamped there and handed to sub_809F904. */

/* Cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 VerticalSpeed;
    u32 Gravity;
} CutsceneMotionState;

/* Overworld NPC object, layout as this function uses it: positions as whole 16.16 words. */
typedef struct {
    u8 pad_00[0x24];
    u32 XFixed;
    u8 pad_28[0x2C - 0x28];
    u32 ZFixed;
} CutsceneMotionActor;

#define CUTSCENE_FLOOR_Z    0xFFE00000u /* -0x20 << 16 */
#define CUTSCENE_X_STEP     0x18000u    /*  3 << 15    */
#define NEGATIVE_FLAG_VALUE 0x80000000u /* any value with the sign bit set */

static u32 cutscene_scroll_actor(OverworldNPCObject *actor) {
    u32 res;
    CutsceneMotionState *state = (CutsceneMotionState *)eToolkit.CutsceneStatePtr;
    CutsceneMotionActor *motion = (CutsceneMotionActor *)actor;

    /* Gravity lowers the cutscene's vertical speed each frame. */
    u32 speed = state->VerticalSpeed;
    u32 gravity = state->Gravity;
    u32 new_speed = speed - gravity;
    state->VerticalSpeed = new_speed;
    res = gravity;

    /* Advance the actor's height by the new speed. */
    u32 height = motion->ZFixed + new_speed;
    motion->ZFixed = height;

    if ((s32)height > (s32)CUTSCENE_FLOOR_Z) {
        /* Still above the floor: drift one step along X. */
        u32 old_x = motion->XFixed;
        u32 new_x = old_x - CUTSCENE_X_STEP;
        motion->XFixed = new_x;
        return res;
    }

    /* Reached the floor: clamp the height and let sub_809F904 handle the actor. */
    motion->ZFixed = CUTSCENE_FLOOR_Z;
    call_sub_809F904_sub_8061B84(actor);
    /* Encode the callee's Z and N as a value with those same flags. */
    return res;
}

Next npc_stepCutsceneMotionFloorNeg20_8061B84(void) {
    u32 res = cutscene_scroll_actor(G(OverworldNPCObject, R5));
    R2 = res;
    RETURN_TO_CALLER();
}

/* ── stepObjWord2CWithFloor500000_8061BB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_sub_809F904_result_sub_8061BB6;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061BB6 call_sub_809F904_sub_8061BB6(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061BB6){result, result == 0, (s32)result < 0};
}

enum {
    MOVE_STOP_POS = 0x500000, /* 80.0 in 16.16 fixed point */
    DRIFT_STEP = 0x18000      /* 1.5 in 16.16 fixed point */
};

/* cutscene state, layout as this function uses it: the speed of the slide and how fast it slows */
typedef struct {
    u8 pad_00[0x74];
    u32 Velocity;
    u32 Deceleration;
} CutsceneMotion;

typedef struct {
    u32 value; /* new drift position, or sub_809F904's result */
    u32 deceleration;
} SlideResult;

/* Slow the object's movement and advance it. While it is still short of the stop
 * position, also drift it along the other axis; once it arrives, clamp it there
 * and run sub_809F904. */
static SlideResult update_decelerating_slide(OverworldNPCObject *object) {
    SlideResult result;
    CutsceneMotion *motion = (CutsceneMotion *)eToolkit.CutsceneStatePtr;
    /* both positions are whole 16.16 words, wider than the header's members */
    u32 *move_pos = (u32 *)&object->Z;
    u32 *drift_pos = (u32 *)&object->X;
    u32 position = *move_pos;
    u32 velocity = motion->Velocity;

    result.deceleration = motion->Deceleration;
    velocity -= result.deceleration;
    motion->Velocity = velocity;

    position += velocity;
    *move_pos = position;

    if ((s32)position > MOVE_STOP_POS) {
        u32 drift = *drift_pos;

        result.value = drift - DRIFT_STEP;
        *drift_pos = result.value;
    } else {
        *move_pos = MOVE_STOP_POS;
        call_sub_809F904_result_sub_8061BB6 arrived = call_sub_809F904_sub_8061BB6(object);

        result.value = arrived.result;
    }
    return result;
}

Next stepObjWord2CWithFloor500000_8061BB6(void) {
    SlideResult result = update_decelerating_slide(G(OverworldNPCObject, R5));
    R2 = result.deceleration;
    RETURN_TO_CALLER();
}

/* ── cutscene_setWords74And78ThenClearByte19_8061BE6 ── */
u32 clear_npc_byte_19(OverworldNPCObject *npc);

enum {
    CUTSCENE_UNK_78_RESET = 1 << 15 /* value the word at 0x78 is reset to */
};

/* Cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
    u32 unk_78;
} CutsceneResetFields;

/* Reset two words of the cutscene state, then clear byte 0x19 of the NPC. */
static void reset_cutscene_fields_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneResetFields *cutscene = (CutsceneResetFields *)eToolkit.CutsceneStatePtr;
    cutscene->unk_74 = 0;
    cutscene->unk_78 = CUTSCENE_UNK_78_RESET;
    clear_npc_byte_19(npc);
}

Next cutscene_setWords74And78ThenClearByte19_8061BE6(void) {
    reset_cutscene_fields_and_clear_npc_byte(G(OverworldNPCObject, R5));
    cpu.c = false;
    RETURN_TO_CALLER();
}

/* ── npc_stepWord2CWithSpeedToLowerLimit_8061BFE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_sub_809F904_result_sub_8061BFE;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061BFE call_sub_809F904_sub_8061BFE(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061BFE){result, result == 0, (s32)result < 0};
}

/* The object's height is clamped here (-32.0 in 16.16 fixed point). */
#define OFFSET_LIMIT 0xFFE00000u

/* Speed and deceleration inside the cutscene state; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 Speed; /* added to the object's height each step */
    u32 Decel; /* taken from the speed each step */
} SlideMotion_sub_8061BFE;

/* Slow the speed by one step and move the object's height by it.
 * When the height reaches the limit, clamp it and call sub_809F904. */
static u32 step_decelerating_offset_sub_8061BFE(OverworldNPCObject *object) {
    SlideMotion_sub_8061BFE *motion = (SlideMotion_sub_8061BFE *)eToolkit.CutsceneStatePtr;
    u32 *height = (u32 *)&object->Z; /* the whole 16.16 word starting at Z */
    u32 offset = *height;
    u32 speed = motion->Speed;
    u32 decel = motion->Decel;
    u32 result;

    speed -= decel;
    motion->Speed = speed;
    offset += speed;
    *height = offset;

    result = decel;

    if ((s32)offset <= (s32)OFFSET_LIMIT) {
        *height = OFFSET_LIMIT;
        call_sub_809F904_sub_8061BFE(object);
    }
    return result;
}

Next npc_stepWord2CWithSpeedToLowerLimit_8061BFE(void) {
    u32 result = step_decelerating_offset_sub_8061BFE(G(OverworldNPCObject, R5));
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── ExpoSite_EnterMapGroup ── */
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void expo_site_spawn_map_objects(u32 game_state);

/* Per-map tables of the Expo Site map group, indexed by map number. */
#define EXPO_WARP_DATA_TABLE     asm09 /* off_8062728 */
#define EXPO_SPRITE_LOAD_TABLE   off_8062B1C
#define EXPO_MAP_UNK64_TABLE     off_8063008
#define EXPO_UNCOMP_SPRITE_STATE A_eT4BattleObject20_LinkedList_Prev /* unk_2037800 */

/* Load everything needed to enter a map of the Expo Site group:
 * warp data, map tiles, coordinate events, camera, sprites, text archives
 * and map objects, then set the map's GameState Unk_64 pointer. */
void expo_site_enter_map_group(GameState *state) {
    /* Point the warp state at this map's warp data */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u8 warp_map_number = state->MapNumber;
    warp->WarpDataPtr = EXPO_WARP_DATA_TABLE[warp_map_number];

    init_map_tiles_state(state->MapGroup, state->MapNumber);
    decompress_coord_event(state->MapGroup, state->MapNumber);

    /* Place the camera on the player */
    camera_init(state->PlayerX, state->PlayerY, state->PlayerZ, state->MapGroup, state->MapNumber);

    decomp_and_copy_map_tiles();

    /* Load this map's sprites */
    init_uncomp_sprite_state(EXPO_UNCOMP_SPRITE_STATE);
    uncomp_sprite_list(EXPO_SPRITE_LOAD_TABLE[state->MapNumber]);

    state = chatbox_uncomp_map_text_archives(state);
    expo_site_spawn_map_objects((uintptr_t)state);

    state->Unk_64 = EXPO_MAP_UNK64_TABLE[state->MapNumber];
}

/* ExpoSite_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next ExpoSite_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    expo_site_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── ExpoSite_LoadGFXAnims ── */
u32 load_gfx_anim_list(u32 *gfxAnimList);

/* Load the graphics animations used by one Expo site area.
 * off_8062B78 holds one list of GFX anim scripts per area, each ending in 0xFFFFFFFF. */
void expo_site_load_gfx_anims(u32 area) {
    /* The entries of off_8062B78 are still typed u32, so this G() stays until the table
     * is declared as a table of pointers. */
    load_gfx_anim_list(off_8062B78[area]);
}

/* ExpoSite_LoadGFXAnims(r1 = area index) -> r1 = whatever LoadGFXAnims leaves there */
/* register form: r1 must hold the table offset (area * 4) before the call, because it is an
 * output and LoadGFXAnims can return without changing it. */
Next ExpoSite_LoadGFXAnims(void) {
    u32 area = R1;

    R1 = area << 2;
    expo_site_load_gfx_anims(area);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── ExpoSite_SpawnMapObjectsForMap ── */
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);

/* Per-map object spawn lists for the Expo Site area, indexed by map number. */
#define EXPO_SITE_SPAWN_LIST_TABLE pt_8062BE4

/* Spawn the map objects of the current Expo Site map: look up the spawn list
 * for the game state's map number and hand it to the list spawner, along with
 * the object the caller is working on.
 * last_z_or_pool_end is set from the last spawn_objects_from_list call; it stays as it is when there is none. */
void expo_site_spawn_map_objects_with_last_z_or_pool_end(u32 object, u32 *last_z_or_pool_end) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = EXPO_SITE_SPAWN_LIST_TABLE[map_number];

    *last_z_or_pool_end = spawn_listed_objects(spawn_list, object, 0, *last_z_or_pool_end).last_z_or_pool_end;
}

/* The same for callers that do not need last_z_or_pool_end. */
void expo_site_spawn_map_objects(u32 object) {
    u32 last_z_or_pool_end = 0;
    expo_site_spawn_map_objects_with_last_z_or_pool_end(object, &last_z_or_pool_end);
}

/* ExpoSite_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next ExpoSite_SpawnMapObjectsForMap(void) {
    expo_site_spawn_map_objects_with_last_z_or_pool_end(R5, &R3);
    RETURN_TO_CALLER();
}

/* ── cutscene_setWords74And78AndClearObjByte19_80652A0 ── */
u32 clear_npc_byte_19(OverworldNPCObject *npc);

enum { CUTSCENE_UNK_74_INIT = 0x40000, CUTSCENE_UNK_78_INIT = 0x8000 };

/* The two cutscene state words set here; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
    u32 unk_78;
} CutsceneStateWords;

/* Sets two words in the cutscene state, then clears byte 0x19 of the NPC object. */
static void set_cutscene_words_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneStateWords *cutscene = (CutsceneStateWords *)eToolkit.CutsceneStatePtr;
    cutscene->unk_74 = CUTSCENE_UNK_74_INIT;
    cutscene->unk_78 = CUTSCENE_UNK_78_INIT;
    clear_npc_byte_19(npc);
}

Next cutscene_setWords74And78AndClearObjByte19_80652A0(void) {
    set_cutscene_words_and_clear_npc_byte(G(OverworldNPCObject, R5));
    cpu.c = false;
    RETURN_TO_CALLER();
}

/* ── npc_stepZVelocityUntilFloor_80652B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct {
    u32 result;
    bool z;
    bool n;
} call_sub_809F904_result_sub_80652B8;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_80652B8 call_sub_809F904_sub_80652B8(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_80652B8){result, result == 0, (s32)result < 0};
}

#define FALL_FLOOR_HEIGHT 0xFFE00000u /* -0x20 in 16.16 fixed point */
#define FALL_X_STEP       0x20000u    /* 2.0 in 16.16 fixed point */

/* The falling motion's part of the cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 FallVelocity;
    u32 FallGravity;
} CutsceneFallWork;

/* Apply gravity to a falling object. While it is above the floor height it also drifts
 * left; once it reaches the floor it is clamped there and sub_809F904 is run on it. */
static u32 update_falling_object(OverworldNPCObject *object) {
    u32 result;
    CutsceneFallWork *work = (CutsceneFallWork *)eToolkit.CutsceneStatePtr;
    /* the position words are 32-bit fixed point here */
    u32 *objectX = (u32 *)&object->X;
    u32 *objectHeight = (u32 *)&object->Z;
    u32 height = *objectHeight;
    u32 velocity = work->FallVelocity;
    u32 gravity = work->FallGravity;

    velocity -= gravity;
    work->FallVelocity = velocity;
    height += velocity;
    *objectHeight = height;

    result = gravity;

    if ((s32)height > (s32)FALL_FLOOR_HEIGHT) {
        u32 x = *objectX;
        u32 newX = x - FALL_X_STEP;

        *objectX = newX;
    } else {
        *objectHeight = FALL_FLOOR_HEIGHT;
        call_sub_809F904_sub_80652B8(object);
    }
    return result;
}

Next npc_stepZVelocityUntilFloor_80652B8(void) {
    u32 result = update_falling_object(G(OverworldNPCObject, R5));
    R2 = result;
    RETURN_TO_CALLER();
}
