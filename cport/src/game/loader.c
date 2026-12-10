/*
 * loader.c: readable functions of bn6f loader.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── ACDCTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result call_initMapTilesState_803037c(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result call_decompressCoordEventData_8030aa4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result call_camera_init_802FF4C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result call_decompAndCopyMapTiles_8030472(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result call_initUncompSpriteState_80028d4(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result call_uncompSprite_8002906(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result call_chatbox_uncompMapTextArchives_803FD08(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; bool v; } call_ACDCTown_SpawnMapObjectsForMap_result;
void spawn_acdc_town_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: ACDCTown_SpawnMapObjectsForMap runs its typed function spawn_acdc_town_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_ACDCTown_SpawnMapObjectsForMap_result call_ACDCTown_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_acdc_town_map_objects(R10, R5);
    return (call_ACDCTown_SpawnMapObjectsForMap_result){ R2, R3, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Load ACDC Town's map for the current map number: set the warp data, load
 * tiles, coordinate events, camera, sprites, text archives and map objects,
 * then store the map's per-map data pointer in the game state. */
static void acdc_town_enter_map_group(u32 gameState, u32 toolkit) {
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);

    /* Point the warp state at this map's warp data */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_off_804CE68 + mapNumber * 4));

    /* Map tiles and coordinate-triggered events */
    call_initMapTilesState_803037c(LD8(gameState + oGameState_MapGroup),
                                   LD8(gameState + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4(LD8(gameState + oGameState_MapGroup),
                                          LD8(gameState + oGameState_MapNumber));

    /* Camera centred on the player */
    call_camera_init_802FF4C(LD32(gameState + oGameState_PlayerX),
                             LD32(gameState + oGameState_PlayerY),
                             LD32(gameState + oGameState_PlayerZ),
                             LD8(gameState + oGameState_MapGroup),
                             LD8(gameState + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472();

    /* Uncompressed sprites used by this map */
    call_initUncompSpriteState_80028d4(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906(LD32(A_off_804CEFC + mapNumber * 4));

    /* Map text and NPC/objects */
    call_chatbox_uncompMapTextArchives_803FD08();
    call_ACDCTown_SpawnMapObjectsForMap(gameState);

    /* Per-map data pointer */
    mapNumber = LD8(gameState + oGameState_MapNumber);
    ST32(gameState + oGameState_Unk_64, LD32(A_off_804D0E4 + mapNumber * 4));
}

/* ACDCTown_EnterMapGroup(r5 = game state, r10 = toolkit);
 * r4-r7 are restored as the original's push/pop does;
 * r8-r12 are left as the callees leave them. */
Next ACDCTown_EnterMapGroup(void) {
    u32 gameState = R5, savedR4 = R4, savedR6 = R6, savedR7 = R7;
    acdc_town_enter_map_group(gameState, R10);
    R4 = savedR4;
    R5 = gameState;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ACDCTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result call_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load ACDC Town's background tile animations. The table holds one
 * 0xFFFFFFFF-terminated list of animation scripts per map (all empty here). */
static void load_acdc_town_gfx_anims(u32 table_offset) {
    call_LoadGFXAnims(LD32(A_off_804CF44 + table_offset));
}

/* ACDCTown_LoadGFXAnims(r1 = map index within ACDC Town) */
Next ACDCTown_LoadGFXAnims(void) {
    u32 table_offset = R1 * 4;
    R1 = table_offset;   /* the original leaves the scaled index in r1 unless the loader replaces it */
    load_acdc_town_gfx_anims(table_offset);
    RETURN_TO_CALLER();
}

/* ── ACDCTown_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result call_SpawnObjectsFromList(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ACDC Town: one spawn list per map number (byte_804CFBC, byte_804CFD4, dword_804D08C, ...). */
#define ACDC_TOWN_SPAWN_LISTS  A_off_804CF9C

/* Spawn the map objects of the current ACDC Town map.
 * The callee's register and flag results are what the caller sees. */
void spawn_acdc_town_map_objects(u32 toolkit, u32 r5)
{
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(ACDC_TOWN_SPAWN_LISTS + map_number * 4);

    call_SpawnObjectsFromList(spawn_list, r5);
}

/* ACDCTown_SpawnMapObjectsForMap(r5, r10 = toolkit) -> registers/flags as left by SpawnObjectsFromList */
Next ACDCTown_SpawnMapObjectsForMap(void) {
    spawn_acdc_town_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── CentralTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_CentralTown_EnterMapGroup;
/* register form: generated wrapper: initMapTilesState_803037c has no typed C interface yet */
static inline call_initMapTilesState_803037c_result_CentralTown_EnterMapGroup call_initMapTilesState_803037c_CentralTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(initMapTilesState_803037c);
    return (call_initMapTilesState_803037c_result_CentralTown_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_CentralTown_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_CentralTown_EnterMapGroup call_decompressCoordEventData_8030aa4_CentralTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_CentralTown_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_CentralTown_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_CentralTown_EnterMapGroup call_camera_init_802FF4C_CentralTown_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_CentralTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_CentralTown_EnterMapGroup;
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 has no typed C interface yet */
static inline call_decompAndCopyMapTiles_8030472_result_CentralTown_EnterMapGroup call_decompAndCopyMapTiles_8030472_CentralTown_EnterMapGroup(void) {
    GUEST_CALL(decompAndCopyMapTiles_8030472);
    return (call_decompAndCopyMapTiles_8030472_result_CentralTown_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_CentralTown_EnterMapGroup;
/* register form: generated wrapper: initUncompSpriteState_80028d4 has no typed C interface yet */
static inline call_initUncompSpriteState_80028d4_result_CentralTown_EnterMapGroup call_initUncompSpriteState_80028d4_CentralTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(initUncompSpriteState_80028d4);
    return (call_initUncompSpriteState_80028d4_result_CentralTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_CentralTown_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_CentralTown_EnterMapGroup call_uncompSprite_8002906_CentralTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_CentralTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_CentralTown_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_CentralTown_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_CentralTown_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_CentralTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; bool v; } call_CentralTown_SpawnMapObjectsForMap_result;
/* register form: generated wrapper: CentralTown_SpawnMapObjectsForMap has no typed C interface yet */
static inline call_CentralTown_SpawnMapObjectsForMap_result call_CentralTown_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    GUEST_CALL(CentralTown_SpawnMapObjectsForMap);
    return (call_CentralTown_SpawnMapObjectsForMap_result){ R2, R3, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Per-map-number tables for the Central Town map group (word entries). */
#define CENTRAL_TOWN_WARP_DATA    A_asm04                              /* off_804E38C */
#define CENTRAL_TOWN_SPRITE_LISTS A_off_804E698                        /* sprites to decompress */
#define CENTRAL_TOWN_UNK_64_TABLE A_off_804E9CC
#define MAP_SPRITE_STATE_BUFFER   A_eT4BattleObject20_LinkedList_Prev  /* unk_2037800 */

/* Load everything needed to enter a Central Town map: warp data, tiles,
 * collision/event data, camera, sprites, text and map objects. */
static void central_town_enter_map(u32 game_state, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 warp_map = LD8(game_state + oGameState_MapNumber);
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(CENTRAL_TOWN_WARP_DATA + warp_map * 4));

    /* background tiles */
    call_initMapTilesState_803037c_CentralTown_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                   LD8(game_state + oGameState_MapNumber));

    /* collision and event data */
    call_decompressCoordEventData_8030aa4_CentralTown_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                          LD8(game_state + oGameState_MapNumber));

    /* camera on the player */
    u32 player_x = LD32(game_state + oGameState_PlayerX);
    u32 player_y = LD32(game_state + oGameState_PlayerY);
    u32 player_z = LD32(game_state + oGameState_PlayerZ);
    u32 map_group = LD8(game_state + oGameState_MapGroup);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    call_camera_init_802FF4C_CentralTown_EnterMapGroup(player_x, player_y, player_z, map_group, map_number);

    call_decompAndCopyMapTiles_8030472_CentralTown_EnterMapGroup();

    /* sprites used by this map */
    call_initUncompSpriteState_80028d4_CentralTown_EnterMapGroup(MAP_SPRITE_STATE_BUFFER);
    u32 sprite_map = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_CentralTown_EnterMapGroup(LD32(CENTRAL_TOWN_SPRITE_LISTS + sprite_map * 4));

    call_chatbox_uncompMapTextArchives_803FD08_CentralTown_EnterMapGroup();
    call_CentralTown_SpawnMapObjectsForMap(game_state);

    u32 table_map = LD8(game_state + oGameState_MapNumber);
    ST32(game_state + oGameState_Unk_64, LD32(CENTRAL_TOWN_UNK_64_TABLE + table_map * 4));
}

/* CentralTown_EnterMapGroup(r5 = game state, r10 = toolkit); r4 is preserved. */
Next CentralTown_EnterMapGroup(void) {
    u32 saved_r4 = R4;
    central_town_enter_map(R5, R10);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── CentralTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_CentralTown_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_CentralTown_LoadGFXAnims call_LoadGFXAnims_CentralTown_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_CentralTown_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background tile/palette animations for one Central Town map.
 * off_804E6E4 holds, per map, a 0xFFFFFFFF-terminated list of GFX anim scripts. */
static void load_central_town_gfx_anims(u32 map_index) {
    u32 anim_list = LD32(A_off_804E6E4 + map_index * 4);

    call_LoadGFXAnims_CentralTown_LoadGFXAnims(anim_list);
}

/* CentralTown_LoadGFXAnims(r1 = map index within Central Town) */
Next CentralTown_LoadGFXAnims(void) {
    u32 map_index = R1;

    R1 = map_index * 4; /* the original's table offset stays in r1 unless LoadGFXAnims changes it */
    load_central_town_gfx_anims(map_index);
    RETURN_TO_CALLER();
}

/* ── CentralTown_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_CentralTown_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_CentralTown_SpawnMapObjectsForMap call_SpawnObjectsFromList_CentralTown_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_CentralTown_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the overworld map objects of the current Central Town area map
 * (town, Lan's house, Lan's room, bathroom, AsterLand), using the per-map
 * spawn list table. */
static void spawn_central_town_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_804E738 + map_number * 4);

    call_SpawnObjectsFromList_CentralTown_SpawnMapObjectsForMap(spawn_list, r5);
}

/* CentralTown_SpawnMapObjectsForMap(r5, r10 = toolkit); results are those of SpawnObjectsFromList */
Next CentralTown_SpawnMapObjectsForMap(void) {
    /* the original leaves the table address in r1 going into the spawner */
    R1 = A_off_804E738;
    spawn_central_town_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── CyberAcademy_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_CyberAcademy_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_CyberAcademy_EnterMapGroup call_initMapTilesState_803037c_CyberAcademy_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_CyberAcademy_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_CyberAcademy_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_CyberAcademy_EnterMapGroup call_decompressCoordEventData_8030aa4_CyberAcademy_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_CyberAcademy_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_CyberAcademy_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_CyberAcademy_EnterMapGroup call_camera_init_802FF4C_CyberAcademy_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_CyberAcademy_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_CyberAcademy_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_CyberAcademy_EnterMapGroup call_decompAndCopyMapTiles_8030472_CyberAcademy_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_CyberAcademy_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_CyberAcademy_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_CyberAcademy_EnterMapGroup call_initUncompSpriteState_80028d4_CyberAcademy_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_CyberAcademy_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_CyberAcademy_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_CyberAcademy_EnterMapGroup call_uncompSprite_8002906_CyberAcademy_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_CyberAcademy_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_CyberAcademy_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_CyberAcademy_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_CyberAcademy_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_CyberAcademy_EnterMapGroup){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; bool v; } call_CyberAcademy_SpawnMapObjectsForMap_result;
void spawn_cyber_academy_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: CyberAcademy_SpawnMapObjectsForMap runs its typed function spawn_cyber_academy_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_CyberAcademy_SpawnMapObjectsForMap_result call_CyberAcademy_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_cyber_academy_map_objects(R10, R5);
    return (call_CyberAcademy_SpawnMapObjectsForMap_result){ R2, R3, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Load everything for entering a Cyber Academy map: warp data, map tiles,
 * coordinate events, camera, sprites, map text and map objects. */
static void cyber_academy_enter_map_group(u32 gameState, u32 toolkit) {
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    /* Point the warp state at this map's warp table */
    u32 warpState = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    ST32(warpState + oWarp2011bb0_WarpDataPtr, LD32(A_asm05 + mapNumber * 4));

    call_initMapTilesState_803037c_CyberAcademy_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                   LD8(gameState + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_CyberAcademy_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                          LD8(gameState + oGameState_MapNumber));

    /* Place the camera at the player's position */
    call_camera_init_802FF4C_CyberAcademy_EnterMapGroup(LD32(gameState + oGameState_PlayerX),
                             LD32(gameState + oGameState_PlayerY),
                             LD32(gameState + oGameState_PlayerZ),
                             LD8(gameState + oGameState_MapGroup),
                             LD8(gameState + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_CyberAcademy_EnterMapGroup();

    /* Load this map's sprite set */
    call_initUncompSpriteState_80028d4_CyberAcademy_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906_CyberAcademy_EnterMapGroup(LD32(A_off_80526F4 + mapNumber * 4));

    call_chatbox_uncompMapTextArchives_803FD08_CyberAcademy_EnterMapGroup();
    call_CyberAcademy_SpawnMapObjectsForMap(gameState);

    /* Per-map data pointer */
    mapNumber = LD8(gameState + oGameState_MapNumber);
    ST32(gameState + oGameState_Unk_64, LD32(A_off_8052EE8 + mapNumber * 4));
}

/* CyberAcademy_EnterMapGroup(r5 = game state, r10 = toolkit).
 * The original pushes and pops r4-r7, so they are restored here. */
Next CyberAcademy_EnterMapGroup(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    cyber_academy_enter_map_group(R5, R10);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── CyberAcademy_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_CyberAcademy_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_CyberAcademy_LoadGFXAnims call_LoadGFXAnims_CyberAcademy_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_CyberAcademy_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the GFX animations of one Cyber Academy map. Each table entry points to that map's
 * 0xFFFFFFFF-terminated list of animation scripts (some maps have an empty list). */
static void load_cyber_academy_gfx_anims(u32 map_index) {
    u32 anim_list = LD32(A_off_8052778 + map_index * 4);
    call_LoadGFXAnims_CyberAcademy_LoadGFXAnims(anim_list);
}

/* CyberAcademy_LoadGFXAnims(r1 = map index) */
Next CyberAcademy_LoadGFXAnims(void) {
    u32 map_index = R1;
    /* r1 is an output: the original leaves the table offset in it going into LoadGFXAnims,
     * so it must hold that value if the callee does not overwrite it. */
    R1 = map_index << 2;
    load_cyber_academy_gfx_anims(map_index);
    RETURN_TO_CALLER();
}

/* ── CyberAcademy_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_CyberAcademy_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_CyberAcademy_SpawnMapObjectsForMap call_SpawnObjectsFromList_CyberAcademy_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_CyberAcademy_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current Cyber Academy map: the map number
 * (GameState.MapNumber) indexes the table of per-map spawn lists at
 * off_8052808, and the chosen list goes to SpawnObjectsFromList.
 * Its registers and flags are left as SpawnObjectsFromList leaves them. */
void spawn_cyber_academy_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_8052808 + map_number * 4);

    call_SpawnObjectsFromList_CyberAcademy_SpawnMapObjectsForMap(spawn_list, r5);
}

/* CyberAcademy_SpawnMapObjectsForMap(r10 = toolkit, r5 passed through to the spawner) */
Next CyberAcademy_SpawnMapObjectsForMap(void) {
    spawn_cyber_academy_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── SeasideTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_SeasideTown_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_SeasideTown_EnterMapGroup call_initMapTilesState_803037c_SeasideTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_SeasideTown_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_SeasideTown_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_SeasideTown_EnterMapGroup call_decompressCoordEventData_8030aa4_SeasideTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_SeasideTown_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_SeasideTown_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_SeasideTown_EnterMapGroup call_camera_init_802FF4C_SeasideTown_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_SeasideTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_SeasideTown_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_SeasideTown_EnterMapGroup call_decompAndCopyMapTiles_8030472_SeasideTown_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_SeasideTown_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_SeasideTown_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_SeasideTown_EnterMapGroup call_initUncompSpriteState_80028d4_SeasideTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_SeasideTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_SeasideTown_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_SeasideTown_EnterMapGroup call_uncompSprite_8002906_SeasideTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_SeasideTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_SeasideTown_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_SeasideTown_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_SeasideTown_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_SeasideTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; bool v; } call_SeasideTown_SpawnMapObjectsForMap_result;
void spawn_seaside_town_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: SeasideTown_SpawnMapObjectsForMap runs its typed function spawn_seaside_town_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_SeasideTown_SpawnMapObjectsForMap_result call_SeasideTown_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_seaside_town_map_objects(R10, R5);
    return (call_SeasideTown_SpawnMapObjectsForMap_result){ R2, R3, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Enter a map of the Seaside Town group: set up its warp table, tiles, coordinate
 * events, camera, sprites, text archives and map objects.
 * game_state is the GameState struct; toolkit is the Toolkit struct. */
static void seaside_town_enter_map_group(u32 game_state, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* per-map warp data (table off_8059294) */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_asm06 + map_number * 4));

    call_initMapTilesState_803037c_SeasideTown_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                   LD8(game_state + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_SeasideTown_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                          LD8(game_state + oGameState_MapNumber));
    call_camera_init_802FF4C_SeasideTown_EnterMapGroup(LD32(game_state + oGameState_PlayerX),
                             LD32(game_state + oGameState_PlayerY),
                             LD32(game_state + oGameState_PlayerZ),
                             LD8(game_state + oGameState_MapGroup),
                             LD8(game_state + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_SeasideTown_EnterMapGroup();

    /* load the map's sprites from its sprite list */
    call_initUncompSpriteState_80028d4_SeasideTown_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_SeasideTown_EnterMapGroup(LD32(A_off_8059624 + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_SeasideTown_EnterMapGroup();
    call_SeasideTown_SpawnMapObjectsForMap(game_state);

    /* per-map pointer (table off_8059DE8) */
    map_number = LD8(game_state + oGameState_MapNumber);
    ST32(game_state + oGameState_Unk_64, LD32(A_off_8059DE8 + map_number * 4));
}

/* SeasideTown_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next SeasideTown_EnterMapGroup(void) {
    u32 saved_r4 = R4;   /* camera_init takes the map number in r4; the original restores r4 */
    seaside_town_enter_map_group(R5, R10);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── SeasideTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_SeasideTown_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_SeasideTown_LoadGFXAnims call_LoadGFXAnims_SeasideTown_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_SeasideTown_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Seaside Town's animated-tile script lists, one per map index (0..4).
 * Each entry points to a 0xFFFFFFFF-terminated array of GFX animation scripts. */
#define SEASIDE_GFX_ANIM_TABLE A_off_8059678

/* Byte offset of a map's entry in the script-list table. */
static u32 seaside_gfx_anim_offset(u32 map_index) {
    return map_index << 2;
}

/* Load the tile/palette animation scripts for the given Seaside Town map. */
static void seaside_town_load_gfx_anims(u32 table_offset) {
    u32 anim_scripts = LD32(SEASIDE_GFX_ANIM_TABLE + table_offset);
    call_LoadGFXAnims_SeasideTown_LoadGFXAnims(anim_scripts);
}

/* SeasideTown_LoadGFXAnims(r1 = map index); other outputs are what LoadGFXAnims leaves.
 * The original scales r1 in place, so r1 holds the byte offset when LoadGFXAnims
 * leaves it untouched. */
Next SeasideTown_LoadGFXAnims(void) {
    R1 = seaside_gfx_anim_offset(R1);
    seaside_town_load_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── SeasideTown_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_SeasideTown_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_SeasideTown_SpawnMapObjectsForMap call_SpawnObjectsFromList_SeasideTown_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_SeasideTown_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current Seaside Town map.
 * The map number indexes a table of spawn-data lists. All result registers and
 * flags are the ones SpawnObjectsFromList leaves behind. */
void spawn_seaside_town_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_80596E0 + map_number * 4);

    call_SpawnObjectsFromList_SeasideTown_SpawnMapObjectsForMap(spawn_list, r5);
}

/* SeasideTown_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next SeasideTown_SpawnMapObjectsForMap(void) {
    spawn_seaside_town_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── GreenTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_GreenTown_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_GreenTown_EnterMapGroup call_initMapTilesState_803037c_GreenTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_GreenTown_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_GreenTown_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_GreenTown_EnterMapGroup call_decompressCoordEventData_8030aa4_GreenTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_GreenTown_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_GreenTown_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_GreenTown_EnterMapGroup call_camera_init_802FF4C_GreenTown_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_GreenTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_GreenTown_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_GreenTown_EnterMapGroup call_decompAndCopyMapTiles_8030472_GreenTown_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_GreenTown_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_GreenTown_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_GreenTown_EnterMapGroup call_initUncompSpriteState_80028d4_GreenTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_GreenTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_GreenTown_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_GreenTown_EnterMapGroup call_uncompSprite_8002906_GreenTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_GreenTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_GreenTown_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_GreenTown_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_GreenTown_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_GreenTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; bool v; } call_GreenTown_SpawnMapObjectsForMap_result;
void green_town_spawn_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: GreenTown_SpawnMapObjectsForMap runs its typed function green_town_spawn_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_GreenTown_SpawnMapObjectsForMap_result call_GreenTown_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    green_town_spawn_map_objects(R10, R5);
    return (call_GreenTown_SpawnMapObjectsForMap_result){ R2, R3, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* Load everything needed to enter a Green Town map: warp data, map tiles,
 * coordinate events, camera, sprites, text archives and the map's objects,
 * then remember the map's per-map data pointer.
 * Returns the GameState pointer (the original restores r5 on exit). */
static u32 green_town_enter_map_group(u32 gameState, u32 toolkit) {
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    /* Point the warp state at this map's warp table */
    u32 warpState = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    ST32(warpState + oWarp2011bb0_WarpDataPtr, LD32(A_asm07 + mapNumber * 4));

    call_initMapTilesState_803037c_GreenTown_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                   LD8(gameState + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_GreenTown_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                          LD8(gameState + oGameState_MapNumber));

    /* Center the camera on the player */
    call_camera_init_802FF4C_GreenTown_EnterMapGroup(LD32(gameState + oGameState_PlayerX),
                             LD32(gameState + oGameState_PlayerY),
                             LD32(gameState + oGameState_PlayerZ),
                             LD8(gameState + oGameState_MapGroup),
                             LD8(gameState + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_GreenTown_EnterMapGroup();

    /* Load this map's uncompressed sprite set */
    call_initUncompSpriteState_80028d4_GreenTown_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906_GreenTown_EnterMapGroup(LD32(A_off_805DF74 + mapNumber * 4));

    call_chatbox_uncompMapTextArchives_803FD08_GreenTown_EnterMapGroup();
    call_GreenTown_SpawnMapObjectsForMap(gameState);

    /* Per-map data pointer */
    mapNumber = LD8(gameState + oGameState_MapNumber);
    ST32(gameState + oGameState_Unk_64, LD32(A_off_805E1FC + mapNumber * 4));

    return gameState;
}

/* GreenTown_EnterMapGroup(r5 = GameState, r10 = toolkit); r4-r7 preserved
 * (the original pushes/pops them; callees such as camera_init clobber r4). */
Next GreenTown_EnterMapGroup(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = green_town_enter_map_group(R5, R10);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── GreenTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_GreenTown_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_GreenTown_LoadGFXAnims call_LoadGFXAnims_GreenTown_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_GreenTown_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background tile/palette animations for a Green Town map.
 * off_805DFB4 holds one 0xFFFFFFFF-terminated list of GFX anim scripts per map. */
static void load_green_town_gfx_anims(u32 map) {
    u32 anim_list = LD32(A_off_805DFB4 + map * 4);
    call_LoadGFXAnims_GreenTown_LoadGFXAnims(anim_list);
}

/* GreenTown_LoadGFXAnims(r1 = map number within Green Town) */
Next GreenTown_LoadGFXAnims(void) {
    u32 map = R1;
    R1 = map * 4; /* the original leaves the table offset in r1 going into LoadGFXAnims */
    load_green_town_gfx_anims(map);
    RETURN_TO_CALLER();
}

/* ── GreenTown_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_GreenTown_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_GreenTown_SpawnMapObjectsForMap call_SpawnObjectsFromList_GreenTown_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_GreenTown_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* GreenTown spawn lists, indexed by the current map number (5 maps). */
#define GREEN_TOWN_SPAWN_LIST_TABLE A_pt_805E008

/* Spawn the map objects of the current Green Town map.
 * SpawnObjectsFromList leaves r0-r12 and the flags as this function's
 * results; nothing is done after it, so they pass through untouched. */
void green_town_spawn_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u8 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(GREEN_TOWN_SPAWN_LIST_TABLE + map_number * 4);
    call_SpawnObjectsFromList_GreenTown_SpawnMapObjectsForMap(spawn_list, r5);
}

/* GreenTown_SpawnMapObjectsForMap(r5, r10 = toolkit) -> results of SpawnObjectsFromList */
Next GreenTown_SpawnMapObjectsForMap(void) {
    green_town_spawn_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── SkyTown_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_SkyTown_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_SkyTown_EnterMapGroup call_initMapTilesState_803037c_SkyTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_SkyTown_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_SkyTown_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_SkyTown_EnterMapGroup call_decompressCoordEventData_8030aa4_SkyTown_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_SkyTown_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_SkyTown_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_SkyTown_EnterMapGroup call_camera_init_802FF4C_SkyTown_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_SkyTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_SkyTown_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_SkyTown_EnterMapGroup call_decompAndCopyMapTiles_8030472_SkyTown_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_SkyTown_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_SkyTown_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_SkyTown_EnterMapGroup call_initUncompSpriteState_80028d4_SkyTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_SkyTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_SkyTown_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_SkyTown_EnterMapGroup call_uncompSprite_8002906_SkyTown_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_SkyTown_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_SkyTown_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_SkyTown_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_SkyTown_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_SkyTown_EnterMapGroup){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; } call_SkyTown_SpawnMapObjectsForMap_result;
void spawn_sky_town_map_objects(u32 toolkit, u32 object_ctx);
/* register form: generated wrapper: SkyTown_SpawnMapObjectsForMap runs its typed function spawn_sky_town_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_SkyTown_SpawnMapObjectsForMap_result call_SkyTown_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_sky_town_map_objects(R10, R5);
    return (call_SkyTown_SpawnMapObjectsForMap_result){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

/* Set up a Sky Town map on entry: warp data, map tiles, coordinate events, camera,
 * sprites, text archives, map objects and the per-map data pointer.
 * `toolkit` is the game's toolkit struct, `state` is the game state struct. */
static void sky_town_enter_map_group(u32 toolkit, u32 state) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(state + oGameState_MapNumber);

    /* A_asm08 is off_8060184: warp data pointers, indexed by map number */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_asm08 + map_number * 4));

    call_initMapTilesState_803037c_SkyTown_EnterMapGroup(LD8(state + oGameState_MapGroup),
                                   LD8(state + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_SkyTown_EnterMapGroup(LD8(state + oGameState_MapGroup),
                                          LD8(state + oGameState_MapNumber));
    call_camera_init_802FF4C_SkyTown_EnterMapGroup(LD32(state + oGameState_PlayerX),
                             LD32(state + oGameState_PlayerY),
                             LD32(state + oGameState_PlayerZ),
                             LD8(state + oGameState_MapGroup),
                             LD8(state + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_SkyTown_EnterMapGroup();

    /* load this map's sprites */
    call_initUncompSpriteState_80028d4_SkyTown_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev); /* unk_2037800 */
    map_number = LD8(state + oGameState_MapNumber);
    call_uncompSprite_8002906_SkyTown_EnterMapGroup(LD32(A_off_80603D8 + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_SkyTown_EnterMapGroup();
    call_SkyTown_SpawnMapObjectsForMap(state);

    map_number = LD8(state + oGameState_MapNumber);
    ST32(state + oGameState_Unk_64, LD32(A_off_80606BC + map_number * 4));
}

/* SkyTown_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next SkyTown_EnterMapGroup(void) {
    u32 caller_r4 = R4; /* camera_init takes and changes r4; the caller's value must survive */
    sky_town_enter_map_group(R10, R5);
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── SkyTown_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_SkyTown_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_SkyTown_LoadGFXAnims call_LoadGFXAnims_SkyTown_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_SkyTown_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-area tables of animated-tile scripts for Sky Town, each a
 * list of GFXAnimScript pointers terminated by 0xFFFFFFFF. The outer
 * table A_off_8060418 has one entry per Sky Town sub-area. */

/* Start the background tile animations for the given Sky Town sub-area. */
static void load_sky_town_gfx_anims(u32 area)
{
    u32 scriptList = LD32(A_off_8060418 + area * 4);
    call_LoadGFXAnims_SkyTown_LoadGFXAnims(scriptList);
}

/* SkyTown_LoadGFXAnims(r1 = sub-area index) */
Next SkyTown_LoadGFXAnims(void) {
    load_sky_town_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── SkyTown_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_SkyTown_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_SkyTown_SpawnMapObjectsForMap call_SpawnObjectsFromList_SkyTown_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_SkyTown_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current Sky Town map.
 * pt_8060464 holds one spawn-data list pointer per map number.
 * object_ctx is the caller's r5, handed straight on to the spawner. */
void spawn_sky_town_map_objects(u32 toolkit, u32 object_ctx) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_pt_8060464 + map_number * 4);

    call_SpawnObjectsFromList_SkyTown_SpawnMapObjectsForMap(spawn_list, object_ctx);
}

/* SkyTown_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next SkyTown_SpawnMapObjectsForMap(void) {
    spawn_sky_town_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── ExpoSite_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_ExpoSite_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_ExpoSite_EnterMapGroup call_initMapTilesState_803037c_ExpoSite_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_ExpoSite_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_ExpoSite_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_ExpoSite_EnterMapGroup call_decompressCoordEventData_8030aa4_ExpoSite_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_ExpoSite_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_ExpoSite_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_ExpoSite_EnterMapGroup call_camera_init_802FF4C_ExpoSite_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_ExpoSite_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_ExpoSite_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_ExpoSite_EnterMapGroup call_decompAndCopyMapTiles_8030472_ExpoSite_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_ExpoSite_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_ExpoSite_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_ExpoSite_EnterMapGroup call_initUncompSpriteState_80028d4_ExpoSite_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_ExpoSite_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_ExpoSite_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_ExpoSite_EnterMapGroup call_uncompSprite_8002906_ExpoSite_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_ExpoSite_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_ExpoSite_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_ExpoSite_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_ExpoSite_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_ExpoSite_EnterMapGroup){ R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; } call_ExpoSite_SpawnMapObjectsForMap_result;
void expo_site_spawn_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: ExpoSite_SpawnMapObjectsForMap runs its typed function expo_site_spawn_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_ExpoSite_SpawnMapObjectsForMap_result call_ExpoSite_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    expo_site_spawn_map_objects(R10, R5);
    return (call_ExpoSite_SpawnMapObjectsForMap_result){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

/* Per-map tables of the Expo Site map group, indexed by map number. */
#define EXPO_WARP_DATA_TABLE     A_asm09                               /* off_8062728 */
#define EXPO_SPRITE_LOAD_TABLE   A_off_8062B1C
#define EXPO_MAP_UNK64_TABLE     A_off_8063008
#define EXPO_UNCOMP_SPRITE_STATE A_eT4BattleObject20_LinkedList_Prev   /* unk_2037800 */

/* Load everything needed to enter a map of the Expo Site group:
 * warp data, map tiles, coordinate events, camera, sprites, text archives
 * and map objects, then set the map's GameState Unk_64 pointer. */
static void expo_site_enter_map_group(u32 game_state, u32 toolkit) {
    /* Point the warp state at this map's warp data */
    u32 warp_state = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    ST32(warp_state + oWarp2011bb0_WarpDataPtr,
         LD32(EXPO_WARP_DATA_TABLE + map_number * 4));

    call_initMapTilesState_803037c_ExpoSite_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                   LD8(game_state + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_ExpoSite_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                          LD8(game_state + oGameState_MapNumber));

    /* Place the camera on the player */
    {
        u32 player_x = LD32(game_state + oGameState_PlayerX);
        u32 player_y = LD32(game_state + oGameState_PlayerY);
        u32 player_z = LD32(game_state + oGameState_PlayerZ);
        u32 map_group = LD8(game_state + oGameState_MapGroup);
        u32 map_num = LD8(game_state + oGameState_MapNumber);
        call_camera_init_802FF4C_ExpoSite_EnterMapGroup(player_x, player_y, player_z, map_group, map_num);
    }

    call_decompAndCopyMapTiles_8030472_ExpoSite_EnterMapGroup();

    /* Load this map's sprites */
    call_initUncompSpriteState_80028d4_ExpoSite_EnterMapGroup(EXPO_UNCOMP_SPRITE_STATE);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_ExpoSite_EnterMapGroup(LD32(EXPO_SPRITE_LOAD_TABLE + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_ExpoSite_EnterMapGroup();
    call_ExpoSite_SpawnMapObjectsForMap(game_state);

    map_number = LD8(game_state + oGameState_MapNumber);
    ST32(game_state + oGameState_Unk_64, LD32(EXPO_MAP_UNK64_TABLE + map_number * 4));
}

/* ExpoSite_EnterMapGroup(r5 = game state, r10 = toolkit);
 * r4-r7 are restored on return, as the original's push/pop does. */
Next ExpoSite_EnterMapGroup(void) {
    u32 game_state = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    expo_site_enter_map_group(game_state, R10);
    R4 = saved_r4;
    R5 = game_state;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ExpoSite_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_ExpoSite_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_ExpoSite_LoadGFXAnims call_LoadGFXAnims_ExpoSite_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_ExpoSite_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load the graphics animations used by one Expo site area.
 * off_8062B78 holds one list of GFX anim scripts per area, each ending in 0xFFFFFFFF. */
static void expo_site_load_gfx_anims(u32 area) {
    u32 anim_list = LD32(A_off_8062B78 + area * 4);

    call_LoadGFXAnims_ExpoSite_LoadGFXAnims(anim_list);
}

/* ExpoSite_LoadGFXAnims(r1 = area index) -> r1 = whatever LoadGFXAnims leaves there */
/* register form: r1 must hold the table offset (area * 4) before the call, because it is an
 * output and LoadGFXAnims can return without changing it. */
Next ExpoSite_LoadGFXAnims(void) {
    u32 area = R1;

    R1 = area << 2;
    expo_site_load_gfx_anims(area);
    RETURN_TO_CALLER();
}

/* ── ExpoSite_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_ExpoSite_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_ExpoSite_SpawnMapObjectsForMap call_SpawnObjectsFromList_ExpoSite_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_ExpoSite_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map object spawn lists for the Expo Site area, indexed by map number. */
#define EXPO_SITE_SPAWN_LIST_TABLE  A_pt_8062BE4

/* Spawn the map objects of the current Expo Site map: look up the spawn list
 * for the game state's map number and hand it to SpawnObjectsFromList.
 * Registers the callee leaves behind (r1-r3, r5, r8-r12) are left as it set them. */
void expo_site_spawn_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u8 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(EXPO_SITE_SPAWN_LIST_TABLE + map_number * 4);

    call_SpawnObjectsFromList_ExpoSite_SpawnMapObjectsForMap(spawn_list, r5);
}

/* ExpoSite_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next ExpoSite_SpawnMapObjectsForMap(void) {
    expo_site_spawn_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_RobotControlComp_LoadBGAnim_result;
void load_robot_control_comp_bg_anim(u32 toolkit);
/* register form: generated wrapper: RobotControlComp_LoadBGAnim runs its typed function load_robot_control_comp_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_RobotControlComp_LoadBGAnim_result call_RobotControlComp_LoadBGAnim(void) {
    load_robot_control_comp_bg_anim(R10);
    return (call_RobotControlComp_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_RobotControlComp_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_RobotControlComp_EnterMapGroup call_initMapTilesState_803037c_RobotControlComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_RobotControlComp_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_RobotControlComp_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_RobotControlComp_EnterMapGroup call_decompressCoordEventData_8030aa4_RobotControlComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_RobotControlComp_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_RobotControlComp_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_RobotControlComp_EnterMapGroup call_camera_init_802FF4C_RobotControlComp_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_RobotControlComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_RobotControlComp_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_RobotControlComp_EnterMapGroup call_decompAndCopyMapTiles_8030472_RobotControlComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_RobotControlComp_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_RobotControlComp_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_RobotControlComp_EnterMapGroup call_initUncompSpriteState_80028d4_RobotControlComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_RobotControlComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_RobotControlComp_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_RobotControlComp_EnterMapGroup call_uncompSprite_8002906_RobotControlComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_RobotControlComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_RobotControlComp_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_RobotControlComp_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_RobotControlComp_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_RobotControlComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_RobotControlComp_SpawnMapObjectsForMap_result;
/* register form: generated wrapper: RobotControlComp_SpawnMapObjectsForMap has no typed C interface yet */
static inline call_RobotControlComp_SpawnMapObjectsForMap_result call_RobotControlComp_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    GUEST_CALL(RobotControlComp_SpawnMapObjectsForMap);
    return (call_RobotControlComp_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_RobotControlComp_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Set up everything for the map group/number held in the game state: warp data,
 * background animation, tiles, coordinate events, camera, map sprites, text,
 * map objects, and any cutscene that starts on entering after a jack-in. */
static void enter_map_group(u32 game_state, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* Warp data table, indexed by map number (off_8066020 in the disassembly). */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_asm10 + map_number * 4));

    call_RobotControlComp_LoadBGAnim();

    /* The map ids are re-read before each loader, as the original does. */
    u32 group = LD8(game_state + oGameState_MapGroup);
    u32 number = LD8(game_state + oGameState_MapNumber);
    call_initMapTilesState_803037c_RobotControlComp_EnterMapGroup(group, number);

    group = LD8(game_state + oGameState_MapGroup);
    number = LD8(game_state + oGameState_MapNumber);
    call_decompressCoordEventData_8030aa4_RobotControlComp_EnterMapGroup(group, number);

    /* Place the camera on the player. */
    u32 x = LD32(game_state + oGameState_PlayerX);
    u32 y = LD32(game_state + oGameState_PlayerY);
    u32 z = LD32(game_state + oGameState_PlayerZ);
    group = LD8(game_state + oGameState_MapGroup);
    number = LD8(game_state + oGameState_MapNumber);
    call_camera_init_802FF4C_RobotControlComp_EnterMapGroup(x, y, z, group, number);

    call_decompAndCopyMapTiles_8030472_RobotControlComp_EnterMapGroup();

    /* Load the sprites listed for this map number (unk_2037800 is the state buffer). */
    call_initUncompSpriteState_80028d4_RobotControlComp_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_RobotControlComp_EnterMapGroup(LD32(A_off_8066434 + number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_RobotControlComp_EnterMapGroup();
    call_RobotControlComp_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_RobotControlComp_EnterMapGroup();
}

/* RobotControlComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next RobotControlComp_EnterMapGroup(void) {
    u32 saved_r4 = R4, saved_r7 = R7;   /* callees may change these; the original restores them */
    enter_map_group(R5, R10);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_RobotControlComp_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_RobotControlComp_LoadGFXAnims call_LoadGFXAnims_RobotControlComp_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_RobotControlComp_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load the GFX animation scripts for one robot control computer:
 * look up its script table in off_8066464 (one pointer per computer)
 * and hand it to LoadGFXAnims. */
static void load_robot_control_gfx_anims(u32 tableOffset) {
    u32 animScripts = LD32(A_off_8066464 + tableOffset);
    call_LoadGFXAnims_RobotControlComp_LoadGFXAnims(animScripts);
}

/* RobotControlComp_LoadGFXAnims(r1 = robot control computer index) */
Next RobotControlComp_LoadGFXAnims(void) {
    u32 tableOffset = R1 << 2;
    /* register form: the original scales r1 in place before calling LoadGFXAnims,
     * which can return without writing r1, so callers then see index * 4 in r1;
     * the LoadGFXAnims wrapper does not set r1, so it must be written here. */
    R1 = tableOffset;
    load_robot_control_gfx_anims(tableOffset);
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_RobotControlComp_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_RobotControlComp_LoadBGAnim call_SetBGScrollCallbacks_RobotControlComp_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_RobotControlComp_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_RobotControlComp_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_RobotControlComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_RobotControlComp_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_RobotControlComp_LoadBGAnim call_LoadBGAnimData_RobotControlComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_RobotControlComp_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set up the Robot Control Comp's animated background for the current map:
 * install its scroll callbacks, turn on the LCD control bits it needs and
 * load its background animation. */
void load_robot_control_comp_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);

    /* Per-map table of scroll callbacks and LCD control flags */
    u32 scroll_data = A_off_80664D4 + LD8(game_state + oGameState_MapNumber) * 16;

    call_SetBGScrollCallbacks_RobotControlComp_LoadBGAnim(LD32(scroll_data + oBGScrollCallbacksData_Callback0),
                              LD32(scroll_data + oBGScrollCallbacksData_Callback1),
                              LD32(scroll_data + oBGScrollCallbacksData_HBlankCallback));

    u32 lcd_control = call_GetRenderInfoLCDControl_RobotControlComp_LoadBGAnim();
    call_SetRenderInfoLCDControl_RobotControlComp_LoadBGAnim(lcd_control | LD32(scroll_data + oBGScrollCallbacksData_LCDControlFlags));

    /* Per-map table of BG animation data pointers */
    u32 map = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_RobotControlComp_LoadBGAnim(LD32(A_off_80664F8 + map * 4));
}

/* RobotControlComp_LoadBGAnim(r10 = toolkit); r0-r3 and flags are left as LoadBGAnimData sets them */
Next RobotControlComp_LoadBGAnim(void) {
    load_robot_control_comp_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_UnkFunction_806651c ── */
/* Per-map handler table used by the robot control computer (one entry per map number). */
#define ROBOT_CONTROL_MAP_HANDLERS A_off_8066534

/* register form: indirect call through a jump-table entry; the original enters the handler
 * with r5 = game state, r6 = table offset, r7 = handler address, and pops r4-r7 afterwards. */
static void call_map_handler_RobotControlComp_UnkFunction_806651c(u32 gameState, u32 tableOffset, u32 handler) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R5 = gameState;
    R6 = tableOffset;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the robot-control handler for the current map (all known entries are nullsubs). */
static void robot_control_run_map_handler(u32 toolkit) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u32 tableOffset = (u32)LD8(gameState + oGameState_MapNumber) << 2;
    u32 handler = LD32(ROBOT_CONTROL_MAP_HANDLERS + tableOffset);
    call_map_handler_RobotControlComp_UnkFunction_806651c(gameState, tableOffset, handler);
}

/* RobotControlComp_UnkFunction_806651c(r10 = toolkit) */
Next RobotControlComp_UnkFunction_806651c(void) {
    robot_control_run_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_29 ── */
/* Empty subroutine: the original does nothing but return to its caller. */
static void do_nothing(void) {
}

/* nullsub_29() */
Next nullsub_29(void) {
    do_nothing();
    RETURN_TO_CALLER();
}

/* ── nullsub_30 ── */
/* nullsub_30: an empty callback in the loader. It does nothing and returns at once. */
static void loader_null_callback(void) {
}

/* nullsub_30() -> (nothing) */
Next nullsub_30(void) {
    loader_null_callback();
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_RobotControlComp_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_RobotControlComp_SpawnMapObjectsForMap call_SpawnObjectsFromList_RobotControlComp_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_RobotControlComp_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects listed for the current map number. */
static void spawn_map_objects_for_map(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_8066558 + map_number * 4);  /* per-map MapObjectSpawnData list */

    /* The results (registers and flags) are SpawnObjectsFromList's own. */
    call_SpawnObjectsFromList_RobotControlComp_SpawnMapObjectsForMap(spawn_list, r5);
}

/* RobotControlComp_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next RobotControlComp_SpawnMapObjectsForMap(void) {
    /* The original holds the table address in r1 across the call, so r1 keeps
     * that value if SpawnObjectsFromList never overwrites it. */
    R1 = A_off_8066558;
    spawn_map_objects_for_map(R10, R5);
    RETURN_TO_CALLER();
}

/* ── AquariumComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_AquariumComp_LoadBGAnim_result;
void aquarium_comp_load_bg_anim(u32 toolkit);
/* register form: generated wrapper: AquariumComp_LoadBGAnim runs its typed function aquarium_comp_load_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_AquariumComp_LoadBGAnim_result call_AquariumComp_LoadBGAnim(void) {
    aquarium_comp_load_bg_anim(R10);
    return (call_AquariumComp_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_AquariumComp_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_AquariumComp_EnterMapGroup call_initMapTilesState_803037c_AquariumComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_AquariumComp_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_AquariumComp_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_AquariumComp_EnterMapGroup call_decompressCoordEventData_8030aa4_AquariumComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_AquariumComp_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_AquariumComp_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_AquariumComp_EnterMapGroup call_camera_init_802FF4C_AquariumComp_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_AquariumComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_AquariumComp_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_AquariumComp_EnterMapGroup call_decompAndCopyMapTiles_8030472_AquariumComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_AquariumComp_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_AquariumComp_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_AquariumComp_EnterMapGroup call_initUncompSpriteState_80028d4_AquariumComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_AquariumComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_AquariumComp_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_AquariumComp_EnterMapGroup call_uncompSprite_8002906_AquariumComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_AquariumComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_AquariumComp_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_AquariumComp_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_AquariumComp_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_AquariumComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_AquariumComp_SpawnMapObjectsForMap_result;
void spawn_aquarium_comp_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: AquariumComp_SpawnMapObjectsForMap runs its typed function spawn_aquarium_comp_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_AquariumComp_SpawnMapObjectsForMap_result call_AquariumComp_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_aquarium_comp_objects(R10, R5);
    return (call_AquariumComp_SpawnMapObjectsForMap_result){ R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Run all the setup needed when entering an Aquarium Comp map: warp data, BG
 * animation, tiles, coord events, camera, sprites, map text, map objects, and
 * any jack-in cutscene. */
static void aquarium_comp_enter_map_group(u32 game_state, u32 toolkit) {
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* Point the warp state at this map's warp data */
    u32 warp_state = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 warp_data = LD32(A_off_80676E8 + map_number * 4);
    ST32(warp_state + oWarp2011bb0_WarpDataPtr, warp_data);

    call_AquariumComp_LoadBGAnim();

    call_initMapTilesState_803037c_AquariumComp_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                   LD8(game_state + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_AquariumComp_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                          LD8(game_state + oGameState_MapNumber));

    call_camera_init_802FF4C_AquariumComp_EnterMapGroup(LD32(game_state + oGameState_PlayerX),
                             LD32(game_state + oGameState_PlayerY),
                             LD32(game_state + oGameState_PlayerZ),
                             LD8(game_state + oGameState_MapGroup),
                             LD8(game_state + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_AquariumComp_EnterMapGroup();

    /* Load this map's uncompressed sprite set */
    call_initUncompSpriteState_80028d4_AquariumComp_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_AquariumComp_EnterMapGroup(LD32(A_off_8067BC0 + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_AquariumComp_EnterMapGroup();
    call_AquariumComp_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8();
}

/* AquariumComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next AquariumComp_EnterMapGroup(void) {
    /* the original pushes and pops r4-r7; the callees overwrite them */
    u32 game_state = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    aquarium_comp_enter_map_group(game_state, R10);
    R4 = saved_r4;
    R5 = game_state;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── AquariumComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_AquariumComp_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_AquariumComp_LoadGFXAnims call_LoadGFXAnims_AquariumComp_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_AquariumComp_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background tile animations for one of the three Aquarium Comp areas.
 * area_offset is the area index times 4 (an offset into the table of script lists).
 * All three areas currently use the same list of animation scripts. */
static void load_aquarium_comp_gfx_anims(u32 area_offset) {
    u32 anim_script_list = LD32(A_off_8067BF8 + area_offset);

    call_LoadGFXAnims_AquariumComp_LoadGFXAnims(anim_script_list);
}

/* AquariumComp_LoadGFXAnims(r1 = area index within the comp)
 * r1 is turned into the table offset before the call: if LoadGFXAnims does not
 * overwrite it, that offset is what the caller gets back. The other output
 * registers are the ones LoadGFXAnims leaves behind. */
Next AquariumComp_LoadGFXAnims(void) {
    R1 <<= 2;
    load_aquarium_comp_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── AquariumComp_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result call_SetBGScrollCallbacks(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result call_LoadBGAnimData(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map BG scroll setup for the Aquarium Comp area: three scroll callbacks
 * plus the LCD control bits to OR in (16 bytes per map). */
#define AQUARIUM_SCROLL_ENTRY_SIZE   16
#define SCROLL_ENTRY_CALLBACK0       0x0
#define SCROLL_ENTRY_CALLBACK1       0x4
#define SCROLL_ENTRY_CALLBACK2       0x8
#define SCROLL_ENTRY_LCD_BITS        0xC

/* Install the current map's BG scroll callbacks, enable its extra LCD control
 * bits, then load the map's BG animation data. */
void aquarium_comp_load_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 scroll_entry = A_off_8067CC0 + map_number * AQUARIUM_SCROLL_ENTRY_SIZE;

    call_SetBGScrollCallbacks(LD32(scroll_entry + SCROLL_ENTRY_CALLBACK0),
                              LD32(scroll_entry + SCROLL_ENTRY_CALLBACK1),
                              LD32(scroll_entry + SCROLL_ENTRY_CALLBACK2));

    u32 lcd_control = call_GetRenderInfoLCDControl();
    call_SetRenderInfoLCDControl(lcd_control | LD32(scroll_entry + SCROLL_ENTRY_LCD_BITS));

    /* The map number is re-read here, as the original does. */
    map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData(LD32(A_off_8067CF4 + map_number * 4));
}

/* AquariumComp_LoadBGAnim(r10 = toolkit); r0-r3 and flags are left by LoadBGAnimData */
Next AquariumComp_LoadBGAnim(void) {
    aquarium_comp_load_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── AquariumComp_UnkFunction_8067d1c ── */
/* Call a per-map handler through its code address. */
static void call_map_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Run the Aquarium Comp handler for the current map.
 * The map number indexes a table of code pointers (all three entries are empty stubs). */
static void aquarium_comp_run_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 handler = LD32(A_off_8067D34 + map_number * 4);

    call_map_handler(handler);
}

/* AquariumComp_UnkFunction_8067d1c(r10 = toolkit) */
Next AquariumComp_UnkFunction_8067d1c(void) {
    aquarium_comp_run_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_64 ── */
/* nullsub_64: an empty routine in the game; it does nothing and returns. */
static void nullsub_64_body(void) {
}

/* nullsub_64() -> nothing */
Next nullsub_64(void) {
    nullsub_64_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_65 ── */
/* Empty stub: does nothing. */
static void do_nothing_65(void) {
}

/* nullsub_65: no arguments, no results */
Next nullsub_65(void) {
    do_nothing_65();
    RETURN_TO_CALLER();
}

/* ── nullsub_66 ── */
/* nullsub_66: empty placeholder routine; it has no effect and returns immediately. */
static void nullsub_66_body(void) {
    /* intentionally empty */
}

/* nullsub_66() -- no arguments, no results */
Next nullsub_66(void) {
    nullsub_66_body();
    RETURN_TO_CALLER();
}

/* ── AquariumComp_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_AquariumComp_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_AquariumComp_SpawnMapObjectsForMap call_SpawnObjectsFromList_AquariumComp_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_AquariumComp_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current Aquarium Comp map, picked by map number
 * from the table of spawn lists. */
void spawn_aquarium_comp_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_pt_8067D60 + map_number * 4);

    call_SpawnObjectsFromList_AquariumComp_SpawnMapObjectsForMap(spawn_list, r5);
}

/* AquariumComp_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next AquariumComp_SpawnMapObjectsForMap(void) {
    spawn_aquarium_comp_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_JudgeTreeComp_LoadBGAnim_result;
void judge_tree_comp_load_bg_anim(u32 toolkit);
/* register form: generated wrapper: JudgeTreeComp_LoadBGAnim runs its typed function judge_tree_comp_load_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_JudgeTreeComp_LoadBGAnim_result call_JudgeTreeComp_LoadBGAnim(void) {
    judge_tree_comp_load_bg_anim(R10);
    return (call_JudgeTreeComp_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_JudgeTreeComp_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_JudgeTreeComp_EnterMapGroup call_initMapTilesState_803037c_JudgeTreeComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_JudgeTreeComp_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_JudgeTreeComp_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_JudgeTreeComp_EnterMapGroup call_decompressCoordEventData_8030aa4_JudgeTreeComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_JudgeTreeComp_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_JudgeTreeComp_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_JudgeTreeComp_EnterMapGroup call_camera_init_802FF4C_JudgeTreeComp_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_JudgeTreeComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_JudgeTreeComp_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_JudgeTreeComp_EnterMapGroup call_decompAndCopyMapTiles_8030472_JudgeTreeComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_JudgeTreeComp_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_JudgeTreeComp_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_JudgeTreeComp_EnterMapGroup call_initUncompSpriteState_80028d4_JudgeTreeComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_JudgeTreeComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_JudgeTreeComp_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_JudgeTreeComp_EnterMapGroup call_uncompSprite_8002906_JudgeTreeComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_JudgeTreeComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_JudgeTreeComp_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_JudgeTreeComp_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_JudgeTreeComp_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_JudgeTreeComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_JudgeTreeComp_SpawnMapObjectsForMap_result;
void spawn_judge_tree_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: JudgeTreeComp_SpawnMapObjectsForMap runs its typed function spawn_judge_tree_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_JudgeTreeComp_SpawnMapObjectsForMap_result call_JudgeTreeComp_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_judge_tree_map_objects(R10, R5);
    return (call_JudgeTreeComp_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_JudgeTreeComp_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Enter a map of the Judge Tree Comp map group.
 * Sets the warp data for the map, loads the background animation, map tiles,
 * coordinate events, camera, map sprites, text archives and map objects, then
 * starts the map's jack-in cutscene if one applies. */
static void judge_tree_comp_enter_map_group(u32 gameState, u32 toolkit) {
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    /* Per-map warp data table */
    u32 warpState = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    ST32(warpState + oWarp2011bb0_WarpDataPtr, LD32(A_off_8068CCC + mapNumber * 4));

    call_JudgeTreeComp_LoadBGAnim();

    call_initMapTilesState_803037c_JudgeTreeComp_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                   LD8(gameState + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_JudgeTreeComp_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                          LD8(gameState + oGameState_MapNumber));

    /* Place the camera on the player */
    call_camera_init_802FF4C_JudgeTreeComp_EnterMapGroup(LD32(gameState + oGameState_PlayerX),
                             LD32(gameState + oGameState_PlayerY),
                             LD32(gameState + oGameState_PlayerZ),
                             LD8(gameState + oGameState_MapGroup),
                             LD8(gameState + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_JudgeTreeComp_EnterMapGroup();

    /* Map-specific sprites */
    call_initUncompSpriteState_80028d4_JudgeTreeComp_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906_JudgeTreeComp_EnterMapGroup(LD32(A_off_806909C + mapNumber * 4));

    call_chatbox_uncompMapTextArchives_803FD08_JudgeTreeComp_EnterMapGroup();
    call_JudgeTreeComp_SpawnMapObjectsForMap(gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_JudgeTreeComp_EnterMapGroup();
}

/* JudgeTreeComp_EnterMapGroup(r5 = game state, r10 = toolkit)
 * r4-r7 are restored as the original's push/pop does (the callees clobber them);
 * r8-r12 are left as the callees leave them. */
Next JudgeTreeComp_EnterMapGroup(void) {
    u32 savedR4 = R4, gameState = R5, savedR6 = R6, savedR7 = R7;
    judge_tree_comp_enter_map_group(gameState, R10);
    R4 = savedR4;
    R5 = gameState;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_JudgeTreeComp_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_JudgeTreeComp_LoadGFXAnims call_LoadGFXAnims_JudgeTreeComp_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_JudgeTreeComp_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the GFX animations for one Judge Tree computer map.
 * off_80690D4 is a table of GFX animation script lists, one 32-bit pointer per map. */
static void load_judge_tree_comp_gfx_anims(u32 table_offset) {
    u32 anim_list = LD32(A_off_80690D4 + table_offset);

    call_LoadGFXAnims_JudgeTreeComp_LoadGFXAnims(anim_list);
}

/* JudgeTreeComp_LoadGFXAnims(r1 = map index); the output registers are those LoadGFXAnims leaves.
 * r1 becomes the table offset before the call, and stays that way if LoadGFXAnims does not write it. */
Next JudgeTreeComp_LoadGFXAnims(void) {
    R1 = R1 << 2;
    load_judge_tree_comp_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_JudgeTreeComp_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_JudgeTreeComp_LoadBGAnim call_SetBGScrollCallbacks_JudgeTreeComp_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_JudgeTreeComp_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_JudgeTreeComp_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_JudgeTreeComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_JudgeTreeComp_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_JudgeTreeComp_LoadBGAnim call_LoadBGAnimData_JudgeTreeComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_JudgeTreeComp_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of one entry in the per-map BG scroll table (off_8069178). */
#define BG_SCROLL_ENTRY_SIZE 16

/* Set up the Judge Tree computer area's background for the current map:
 * install that map's BG scroll callbacks, OR its extra bits into the LCD
 * control value, then load its BG animation data. */
void judge_tree_comp_load_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* Per-map entry: { scroll cb 0, scroll cb 1, scroll cb 2, LCD control bits } */
    u32 entry = A_off_8069178 + map_number * BG_SCROLL_ENTRY_SIZE;
    call_SetBGScrollCallbacks_JudgeTreeComp_LoadBGAnim(LD32(entry), LD32(entry + 4), LD32(entry + 8));

    u32 lcd_control = call_GetRenderInfoLCDControl_JudgeTreeComp_LoadBGAnim();
    call_SetRenderInfoLCDControl_JudgeTreeComp_LoadBGAnim(lcd_control | LD32(entry + 0xC));

    /* Per-map BG animation data pointer table (off_80691AC).
     * Map number is re-read, as the original does. */
    map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_JudgeTreeComp_LoadBGAnim(LD32(A_off_80691AC + map_number * 4));
    /* r0-r3 and flags are left as LoadBGAnimData leaves them. */
}

/* JudgeTreeComp_LoadBGAnim(r10 = toolkit) */
Next JudgeTreeComp_LoadBGAnim(void) {
    judge_tree_comp_load_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_UnkFunction_80691d4 ── */
/* register form: the handler is entered with r5 = game state, r6 = table offset and
 * r7 = its own address, and r4-r7 must survive the call even if the handler overwrites them */
static void call_map_handler_JudgeTreeComp_UnkFunction_80691d4(u32 handler, u32 game_state, u32 table_offset) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R5 = game_state;
    R6 = table_offset;
    R7 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the JudgeTree comp routine that belongs to the current map number. */
static void run_judge_tree_comp_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 table_offset = (u32)LD8(game_state + oGameState_MapNumber) * 4;
    u32 handler = LD32(A_off_80691EC + table_offset);

    call_map_handler_JudgeTreeComp_UnkFunction_80691d4(handler, game_state, table_offset);
}

/* JudgeTreeComp_UnkFunction_80691d4(r10 = toolkit); r1-r3 and r8-r11 are left as the handler sets them */
Next JudgeTreeComp_UnkFunction_80691d4(void) {
    run_judge_tree_comp_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_31 ── */
/* Empty handler: the original returns immediately and changes nothing.
 * Kept as a typed function so the adapter has the usual shape. */
static void nullsub_31_body(void) {
}

/* nullsub_31() -> nothing */
Next nullsub_31(void) {
    nullsub_31_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_32 ── */
/* Empty placeholder routine: does nothing and returns immediately. */
static void do_nothing_nullsub_32(void) {
}

Next nullsub_32(void) {
    do_nothing_nullsub_32();
    RETURN_TO_CALLER();
}

/* ── nullsub_33 ── */
/* nullsub_33: an empty routine in the game's code. It does nothing and returns at once. */
static void nullsub_33_body(void) {
}

/* nullsub_33() -> nothing */
Next nullsub_33(void) {
    nullsub_33_body();
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_JudgeTreeComp_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_JudgeTreeComp_SpawnMapObjectsForMap call_SpawnObjectsFromList_JudgeTreeComp_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_JudgeTreeComp_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects listed for the current map number
 * (off_8069218 holds one spawn-list pointer per map). r5 is handed through
 * to the spawner unchanged. */
void spawn_judge_tree_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_8069218 + map_number * 4);

    call_SpawnObjectsFromList_JudgeTreeComp_SpawnMapObjectsForMap(spawn_list, r5);
}

/* JudgeTreeComp_SpawnMapObjectsForMap(r5, r10 = toolkit); results are those of SpawnObjectsFromList */
Next JudgeTreeComp_SpawnMapObjectsForMap(void) {
    spawn_judge_tree_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_MrWeatherComp_LoadBGAnim_result;
void mr_weather_comp_load_bg_anim(u32 toolkit);
/* register form: generated wrapper: MrWeatherComp_LoadBGAnim runs its typed function mr_weather_comp_load_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_MrWeatherComp_LoadBGAnim_result call_MrWeatherComp_LoadBGAnim(void) {
    mr_weather_comp_load_bg_anim(R10);
    return (call_MrWeatherComp_LoadBGAnim_result){ R5 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_MrWeatherComp_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_MrWeatherComp_EnterMapGroup call_initMapTilesState_803037c_MrWeatherComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_MrWeatherComp_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_MrWeatherComp_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_MrWeatherComp_EnterMapGroup call_decompressCoordEventData_8030aa4_MrWeatherComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_MrWeatherComp_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_MrWeatherComp_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_MrWeatherComp_EnterMapGroup call_camera_init_802FF4C_MrWeatherComp_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_MrWeatherComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_MrWeatherComp_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_MrWeatherComp_EnterMapGroup call_decompAndCopyMapTiles_8030472_MrWeatherComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_MrWeatherComp_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_MrWeatherComp_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_MrWeatherComp_EnterMapGroup call_initUncompSpriteState_80028d4_MrWeatherComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_MrWeatherComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_MrWeatherComp_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_MrWeatherComp_EnterMapGroup call_uncompSprite_8002906_MrWeatherComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_MrWeatherComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_MrWeatherComp_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_MrWeatherComp_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_MrWeatherComp_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_MrWeatherComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_MrWeatherComp_SpawnMapObjectsForMap_result;
void spawn_weather_comp_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: MrWeatherComp_SpawnMapObjectsForMap runs its typed function spawn_weather_comp_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_MrWeatherComp_SpawnMapObjectsForMap_result call_MrWeatherComp_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_weather_comp_map_objects(R10, R5);
    return (call_MrWeatherComp_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_MrWeatherComp_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Per-map warp data table and per-map sprite load data table for this map group. */
#define MRWEATHER_WARP_DATA_TABLE    A_off_80698DC
#define MRWEATHER_SPRITE_LOAD_TABLE  A_off_806A04C
#define MRWEATHER_SPRITE_STATE_BUF   A_eT4BattleObject20_LinkedList_Prev

/* Enter a map of the Mr. Weather computer group: set the warp data, load the BG
 * animation, map tiles, coord events, camera, sprites, text archives and map
 * objects, then try to start the cutscene for entering after a jack-in.
 * Returns game_state (the original restores r5 on exit). */
static u32 mrweather_enter_map_group(u32 game_state, u32 toolkit) {
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 warp_state = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);

    /* Point the warp state at this map's warp data */
    ST32(warp_state + oWarp2011bb0_WarpDataPtr,
         LD32(MRWEATHER_WARP_DATA_TABLE + map_number * 4));

    call_MrWeatherComp_LoadBGAnim();

    call_initMapTilesState_803037c_MrWeatherComp_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                   LD8(game_state + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_MrWeatherComp_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                          LD8(game_state + oGameState_MapNumber));

    call_camera_init_802FF4C_MrWeatherComp_EnterMapGroup(LD32(game_state + oGameState_PlayerX),
                             LD32(game_state + oGameState_PlayerY),
                             LD32(game_state + oGameState_PlayerZ),
                             LD8(game_state + oGameState_MapGroup),
                             LD8(game_state + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_MrWeatherComp_EnterMapGroup();

    /* Load this map's sprites */
    call_initUncompSpriteState_80028d4_MrWeatherComp_EnterMapGroup(MRWEATHER_SPRITE_STATE_BUF);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_MrWeatherComp_EnterMapGroup(LD32(MRWEATHER_SPRITE_LOAD_TABLE + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_MrWeatherComp_EnterMapGroup();
    call_MrWeatherComp_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_MrWeatherComp_EnterMapGroup();

    return game_state;
}

/* MrWeatherComp_EnterMapGroup(r5 = game state, r10 = toolkit) -> r5 unchanged;
 * r8-r12 are left by the callees. The original pushes/pops r4-r7, which the
 * callees clobber, so r4/r6/r7 are saved and restored here. */
Next MrWeatherComp_EnterMapGroup(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = mrweather_enter_map_group(R5, R10);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_MrWeatherComp_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_MrWeatherComp_LoadGFXAnims call_LoadGFXAnims_MrWeatherComp_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_MrWeatherComp_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load the graphics animations for one of Mr. Weather's weather types.
 * off_806A084 is a table of pointers to GFX anim script lists, one word per type;
 * table_offset is the byte offset of the wanted type's entry. */
static void load_weather_gfx_anims(u32 table_offset) {
    u32 anim_script_list = LD32(A_off_806A084 + table_offset);

    call_LoadGFXAnims_MrWeatherComp_LoadGFXAnims(anim_script_list);
}

/* MrWeatherComp_LoadGFXAnims(r1 = weather type); the other outputs are what LoadGFXAnims leaves */
Next MrWeatherComp_LoadGFXAnims(void) {
    /* r1 holds the table offset going into LoadGFXAnims, and callers see that
     * value if LoadGFXAnims does not change r1 */
    R1 = R1 * 4;
    load_weather_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_MrWeatherComp_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_MrWeatherComp_LoadBGAnim call_SetBGScrollCallbacks_MrWeatherComp_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_MrWeatherComp_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_MrWeatherComp_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_MrWeatherComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_MrWeatherComp_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_MrWeatherComp_LoadBGAnim call_LoadBGAnimData_MrWeatherComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_MrWeatherComp_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map background setup for Mr. Weather's computer area.
 * Each map has a 16-byte entry in off_806A158:
 *   +0x0, +0x4, +0x8  arguments for SetBGScrollCallbacks
 *   +0xC              bits to OR into the LCD control value
 * off_806A18C holds one BG animation data pointer per map. */
#define BG_SETUP_ENTRY_SIZE      16
#define BG_SETUP_SCROLL_ARG0     0x0
#define BG_SETUP_SCROLL_ARG1     0x4
#define BG_SETUP_SCROLL_ARG2     0x8
#define BG_SETUP_LCDCONTROL_BITS 0xC

void mr_weather_comp_load_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 setup = A_off_806A158 + map_number * BG_SETUP_ENTRY_SIZE;

    /* Install this map's background scroll callbacks */
    call_SetBGScrollCallbacks_MrWeatherComp_LoadBGAnim(LD32(setup + BG_SETUP_SCROLL_ARG0),
                              LD32(setup + BG_SETUP_SCROLL_ARG1),
                              LD32(setup + BG_SETUP_SCROLL_ARG2));

    /* Enable this map's extra display-control bits */
    u32 lcd_control = call_GetRenderInfoLCDControl_MrWeatherComp_LoadBGAnim();
    call_SetRenderInfoLCDControl_MrWeatherComp_LoadBGAnim(lcd_control | LD32(setup + BG_SETUP_LCDCONTROL_BITS));

    /* Start this map's background animation */
    map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_MrWeatherComp_LoadBGAnim(LD32(A_off_806A18C + map_number * 4));
}

/* MrWeatherComp_LoadBGAnim(r10 = toolkit) -> r1..r3 as left by LoadBGAnimData */
Next MrWeatherComp_LoadBGAnim(void) {
    mr_weather_comp_load_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_UnkFunction_806a1b4 ── */
/* register form: the map handlers are reached through a jump table and are entered
 * with r5 = game state, r6 = table offset and r7 = their own address; the original
 * also restores r4-r7 after the handler returns. */
static void call_map_handler_MrWeatherComp_UnkFunction_806a1b4(u32 handler, u32 game_state, u32 table_offset) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R5 = game_state;
    R6 = table_offset;
    R7 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the Mr. Weather's comp routine that belongs to the current map. */
static void run_mr_weather_comp_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 table_offset = (u32)LD8(game_state + oGameState_MapNumber) * 4;
    u32 handler = LD32(A_off_806A1CC + table_offset);

    call_map_handler_MrWeatherComp_UnkFunction_806a1b4(handler, game_state, table_offset);
}

Next MrWeatherComp_UnkFunction_806a1b4(void) {
    run_mr_weather_comp_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_67 ── */
/* Placeholder routine: the game calls it as a no-op hook and it does nothing. */
static void nullsub_67_body(void) {
}

/* nullsub_67() -- returns immediately, touches no registers or memory */
Next nullsub_67(void) {
    nullsub_67_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_68 ── */
/* An empty stub in the original game: it does nothing. */
static void nullsub_68_body(void) {
}

Next nullsub_68(void) {
    nullsub_68_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_69 ── */
/* Does nothing: an intentionally empty routine in the original game. */
static void do_nothing_nullsub_69(void) {
}

/* nullsub_69() */
Next nullsub_69(void) {
    do_nothing_nullsub_69();
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_MrWeatherComp_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_MrWeatherComp_SpawnMapObjectsForMap call_SpawnObjectsFromList_MrWeatherComp_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_MrWeatherComp_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current map, using the per-map spawn list table
 * (indexed by map number). Registers and flags are left as SpawnObjectsFromList
 * leaves them. */
void spawn_weather_comp_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_806A1F8 + map_number * 4);

    call_SpawnObjectsFromList_MrWeatherComp_SpawnMapObjectsForMap(spawn_list, r5);
}

/* MrWeatherComp_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next MrWeatherComp_SpawnMapObjectsForMap(void) {
    spawn_weather_comp_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── PavilionComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_PavilionComp_LoadBGAnim_result;
/* register form: generated wrapper: PavilionComp_LoadBGAnim has no typed C interface yet */
static inline call_PavilionComp_LoadBGAnim_result call_PavilionComp_LoadBGAnim(void) {
    GUEST_CALL(PavilionComp_LoadBGAnim);
    return (call_PavilionComp_LoadBGAnim_result){ R5 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_PavilionComp_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_PavilionComp_EnterMapGroup call_initMapTilesState_803037c_PavilionComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_PavilionComp_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_PavilionComp_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_PavilionComp_EnterMapGroup call_decompressCoordEventData_8030aa4_PavilionComp_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_PavilionComp_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_PavilionComp_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_PavilionComp_EnterMapGroup call_camera_init_802FF4C_PavilionComp_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_PavilionComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_PavilionComp_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_PavilionComp_EnterMapGroup call_decompAndCopyMapTiles_8030472_PavilionComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_PavilionComp_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_PavilionComp_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_PavilionComp_EnterMapGroup call_initUncompSpriteState_80028d4_PavilionComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_PavilionComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_PavilionComp_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_PavilionComp_EnterMapGroup call_uncompSprite_8002906_PavilionComp_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_PavilionComp_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_PavilionComp_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_PavilionComp_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_PavilionComp_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_PavilionComp_EnterMapGroup){ R5 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_PavilionComp_SpawnMapObjectsForMap_result;
void spawn_pavilion_comp_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: PavilionComp_SpawnMapObjectsForMap runs its typed function spawn_pavilion_comp_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_PavilionComp_SpawnMapObjectsForMap_result call_PavilionComp_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_pavilion_comp_map_objects(R10, R5);
    return (call_PavilionComp_SpawnMapObjectsForMap_result){ R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_PavilionComp_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Load everything for the current map in the Pavilion/computer map groups: warp data,
 * BG animation, tile and event data, camera, sprites, text archives and map objects,
 * then start any cutscene that triggers on entering the map after jacking in. */
static void pavilion_comp_enter_map_group(u32 game_state, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* Point the warp state at this map's warp table. */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_off_806A7AC + map_number * 4));

    call_PavilionComp_LoadBGAnim();

    {
        u32 group = LD8(game_state + oGameState_MapGroup);
        u32 number = LD8(game_state + oGameState_MapNumber);
        call_initMapTilesState_803037c_PavilionComp_EnterMapGroup(group, number);
    }
    {
        u32 group = LD8(game_state + oGameState_MapGroup);
        u32 number = LD8(game_state + oGameState_MapNumber);
        call_decompressCoordEventData_8030aa4_PavilionComp_EnterMapGroup(group, number);
    }

    /* Centre the camera on the player, then draw the map. */
    {
        u32 x = LD32(game_state + oGameState_PlayerX);
        u32 y = LD32(game_state + oGameState_PlayerY);
        u32 z = LD32(game_state + oGameState_PlayerZ);
        u32 group = LD8(game_state + oGameState_MapGroup);
        u32 number = LD8(game_state + oGameState_MapNumber);
        call_camera_init_802FF4C_PavilionComp_EnterMapGroup(x, y, z, group, number);
    }
    call_decompAndCopyMapTiles_8030472_PavilionComp_EnterMapGroup();

    /* Decompress the sprites this map needs. */
    call_initUncompSpriteState_80028d4_PavilionComp_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    {
        u32 number = LD8(game_state + oGameState_MapNumber);
        call_uncompSprite_8002906_PavilionComp_EnterMapGroup(LD32(A_off_806AA64 + number * 4));
    }

    call_chatbox_uncompMapTextArchives_803FD08_PavilionComp_EnterMapGroup();
    call_PavilionComp_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_PavilionComp_EnterMapGroup();
}

/* PavilionComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next PavilionComp_EnterMapGroup(void) {
    /* r4 is preserved for the caller, but is also an argument of camera_init. */
    u32 caller_r4 = R4;
    pavilion_comp_enter_map_group(R5, R10);
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── PavilionComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_PavilionComp_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_PavilionComp_LoadGFXAnims call_LoadGFXAnims_PavilionComp_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_PavilionComp_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load the GFX animation scripts for one Pavilion Comp area.
 * The table at off_806AABC holds one pointer per area to a 0xFFFFFFFF-terminated
 * script list; table_offset is the area's byte offset into that table. */
static void load_pavilion_comp_gfx_anims(u32 table_offset) {
    u32 anim_script_list = LD32(A_off_806AABC + table_offset);
    call_LoadGFXAnims_PavilionComp_LoadGFXAnims(anim_script_list);
}

/* PavilionComp_LoadGFXAnims(r1 = area index) */
Next PavilionComp_LoadGFXAnims(void) {
    /* r1 is an output: it holds the table offset unless LoadGFXAnims changes it,
     * so it must be set before the call. */
    R1 = R1 << 2;
    load_pavilion_comp_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── PavilionComp_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_PavilionComp_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_PavilionComp_LoadBGAnim call_SetBGScrollCallbacks_PavilionComp_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_PavilionComp_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_PavilionComp_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_PavilionComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_PavilionComp_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_PavilionComp_LoadBGAnim call_LoadBGAnimData_PavilionComp_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_PavilionComp_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map entry of the scroll table: three scroll callbacks and the LCD control bits to turn on */
#define SCROLL_ENTRY_SIZE_PavilionComp_LoadBGAnim      0x10
#define SCROLL_ENTRY_CALLBACK0_PavilionComp_LoadBGAnim 0x0
#define SCROLL_ENTRY_CALLBACK1_PavilionComp_LoadBGAnim 0x4
#define SCROLL_ENTRY_CALLBACK2_PavilionComp_LoadBGAnim 0x8
#define SCROLL_ENTRY_LCD_BITS_PavilionComp_LoadBGAnim  0xC

/* Set up the animated, scrolling background for the current Pavilion comp map:
 * install its BG scroll callbacks, enable its LCD control bits and load its BG animation. */
static void load_pavilion_comp_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 scroll_entry = A_off_806ABCC + LD8(game_state + oGameState_MapNumber) * SCROLL_ENTRY_SIZE_PavilionComp_LoadBGAnim;

    call_SetBGScrollCallbacks_PavilionComp_LoadBGAnim(LD32(scroll_entry + SCROLL_ENTRY_CALLBACK0_PavilionComp_LoadBGAnim),
                              LD32(scroll_entry + SCROLL_ENTRY_CALLBACK1_PavilionComp_LoadBGAnim),
                              LD32(scroll_entry + SCROLL_ENTRY_CALLBACK2_PavilionComp_LoadBGAnim));

    u32 lcd_control = call_GetRenderInfoLCDControl_PavilionComp_LoadBGAnim();
    call_SetRenderInfoLCDControl_PavilionComp_LoadBGAnim(lcd_control | LD32(scroll_entry + SCROLL_ENTRY_LCD_BITS_PavilionComp_LoadBGAnim));

    /* The map number is read again for the BG animation table */
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_PavilionComp_LoadBGAnim(LD32(A_off_806AC20 + map_number * 4));
}

/* PavilionComp_LoadBGAnim(r10 = toolkit); r1-r3 are left as LoadBGAnimData leaves them */
Next PavilionComp_LoadBGAnim(void) {
    u32 saved_r4 = R4; /* SetBGScrollCallbacks changes r4, which this function preserves */
    load_pavilion_comp_bg_anim(R10);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── PavilionComp_UnkFunction_806acc0 ── */
/* Call a per-map handler through its code address. */
static void call_pavilion_comp_map_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Run the Pavilion Comp handler for the current map number (one table entry per map).
 * Whatever the handler leaves in r1-r3 and r8-r11 is passed on to the caller. */
static void run_pavilion_comp_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 handler = LD32(A_off_806ACD8 + map_number * 4);

    call_pavilion_comp_map_handler(handler);
}

/* PavilionComp_UnkFunction_806acc0(r10 = toolkit) */
Next PavilionComp_UnkFunction_806acc0(void) {
    /* r4-r7 survive this function even if the map handler changes them. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_pavilion_comp_map_handler(R10);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── PavilionComp_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_PavilionComp_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_PavilionComp_SpawnMapObjectsForMap call_SpawnObjectsFromList_PavilionComp_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_PavilionComp_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current Pavilion comp map: the map number picks
 * one of the object spawn lists in the table. */
void spawn_pavilion_comp_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_806AD18 + map_number * 4);

    /* r5 is only handed through to the spawner; its other results stay in the registers */
    call_SpawnObjectsFromList_PavilionComp_SpawnMapObjectsForMap(spawn_list, r5);
}

/* PavilionComp_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next PavilionComp_SpawnMapObjectsForMap(void) {
    spawn_pavilion_comp_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── HomePages_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_HomePages_LoadBGAnim_result;
void homepages_load_bg_anim(u32 toolkit);
/* register form: generated wrapper: HomePages_LoadBGAnim runs its typed function homepages_load_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_HomePages_LoadBGAnim_result call_HomePages_LoadBGAnim(void) {
    homepages_load_bg_anim(R10);
    return (call_HomePages_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_HomePages_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_HomePages_EnterMapGroup call_initMapTilesState_803037c_HomePages_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_HomePages_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_HomePages_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_HomePages_EnterMapGroup call_decompressCoordEventData_8030aa4_HomePages_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_HomePages_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_HomePages_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_HomePages_EnterMapGroup call_camera_init_802FF4C_HomePages_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_HomePages_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_HomePages_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_HomePages_EnterMapGroup call_decompAndCopyMapTiles_8030472_HomePages_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_HomePages_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_HomePages_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_HomePages_EnterMapGroup call_initUncompSpriteState_80028d4_HomePages_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_HomePages_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_HomePages_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_HomePages_EnterMapGroup call_uncompSprite_8002906_HomePages_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_HomePages_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_HomePages_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_HomePages_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_HomePages_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_HomePages_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_HomePages_SpawnMapObjectsForMap_result;
void spawn_home_page_map_objects(u32 toolkit, u32 object_context);
/* register form: generated wrapper: HomePages_SpawnMapObjectsForMap runs its typed function spawn_home_page_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_HomePages_SpawnMapObjectsForMap_result call_HomePages_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_home_page_map_objects(R10, R5);
    return (call_HomePages_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_HomePages_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Per-map tables of the HomePages map group, indexed by map number. */
#define HOMEPAGES_WARP_DATA_TABLE    A_off_806BFF8   /* warp data pointer per map */
#define HOMEPAGES_SPRITE_LOAD_TABLE  A_off_806C2A0   /* SpriteLoadData pointer per map */
#define HOMEPAGES_SPRITE_STATE_BUF   A_eT4BattleObject20_LinkedList_Prev /* unk_2037800 */

/* Set up a HomePages map: warp data, BG animation, tiles, coord events, camera,
 * sprites, map text, map objects, and any jack-in cutscene for the map.
 * Map group and number are re-read from the game state before each use, as the
 * original does. */
static void homepages_enter_map_group(u32 game_state, u32 toolkit) {
    /* Point the warp state at this map's warp data */
    u32 warp_state = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    ST32(warp_state + oWarp2011bb0_WarpDataPtr,
         LD32(HOMEPAGES_WARP_DATA_TABLE + map_number * 4));

    call_HomePages_LoadBGAnim();

    call_initMapTilesState_803037c_HomePages_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                   LD8(game_state + oGameState_MapNumber));

    call_decompressCoordEventData_8030aa4_HomePages_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                          LD8(game_state + oGameState_MapNumber));

    /* Place the camera on the player */
    u32 player_x = LD32(game_state + oGameState_PlayerX);
    u32 player_y = LD32(game_state + oGameState_PlayerY);
    u32 player_z = LD32(game_state + oGameState_PlayerZ);
    u32 map_group = LD8(game_state + oGameState_MapGroup);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_camera_init_802FF4C_HomePages_EnterMapGroup(player_x, player_y, player_z, map_group, map_number);

    call_decompAndCopyMapTiles_8030472_HomePages_EnterMapGroup();

    /* Load this map's sprites */
    call_initUncompSpriteState_80028d4_HomePages_EnterMapGroup(HOMEPAGES_SPRITE_STATE_BUF);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_HomePages_EnterMapGroup(LD32(HOMEPAGES_SPRITE_LOAD_TABLE + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_HomePages_EnterMapGroup();

    call_HomePages_SpawnMapObjectsForMap(game_state);

    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_HomePages_EnterMapGroup();
}

/* HomePages_EnterMapGroup(r5 = game state, r10 = toolkit).
 * The original pushes/pops r4-r7, so they are restored after the callees clobber them. */
Next HomePages_EnterMapGroup(void) {
    u32 saved_r4 = R4, game_state = R5, saved_r6 = R6, saved_r7 = R7;
    homepages_enter_map_group(game_state, R10);
    R4 = saved_r4;
    R5 = game_state;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── HomePages_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_HomePages_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_HomePages_LoadGFXAnims call_LoadGFXAnims_HomePages_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_HomePages_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background/tile animations of one HomePage.
 * table_offset is the HomePage index * 4. The table holds, per HomePage, a
 * 0xFFFFFFFF-terminated list of GFX anim scripts (entry 4 is null). */
static void load_home_page_gfx_anims(u32 table_offset) {
    u32 anim_script_list = LD32(A_off_806C2F4 + table_offset);

    call_LoadGFXAnims_HomePages_LoadGFXAnims(anim_script_list);
}

/* HomePages_LoadGFXAnims(r1 = HomePage index).
 * r1 is left as the table offset unless LoadGFXAnims overwrites it, so it must be
 * set before the call; the other output registers are those LoadGFXAnims leaves. */
Next HomePages_LoadGFXAnims(void) {
    R1 = R1 << 2;
    load_home_page_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── HomePages_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_HomePages_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_HomePages_LoadBGAnim call_SetBGScrollCallbacks_HomePages_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_HomePages_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_HomePages_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_HomePages_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_HomePages_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_HomePages_LoadBGAnim call_LoadBGAnimData_HomePages_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_HomePages_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Each home page map has a 16-byte entry: three BG scroll callbacks and the
 * extra LCD control bits it needs (0x800 = BG3 enabled). */
#define HOMEPAGE_BG_ENTRY_SIZE      16
#define HOMEPAGE_BG_SCROLL_CB0      0x0
#define HOMEPAGE_BG_SCROLL_CB1      0x4
#define HOMEPAGE_BG_SCROLL_CB2      0x8
#define HOMEPAGE_BG_LCD_CONTROL     0xC

/* Set up the animated background of the current home page map: install its
 * BG scroll callbacks, enable the BG layers it uses in the LCD control
 * register, and start its BG animation data. */
void homepages_load_bg_anim(u32 toolkit) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 entry = A_JumpTable806C394 + mapNumber * HOMEPAGE_BG_ENTRY_SIZE;

    call_SetBGScrollCallbacks_HomePages_LoadBGAnim(LD32(entry + HOMEPAGE_BG_SCROLL_CB0),
                              LD32(entry + HOMEPAGE_BG_SCROLL_CB1),
                              LD32(entry + HOMEPAGE_BG_SCROLL_CB2));

    u32 lcdControl = call_GetRenderInfoLCDControl_HomePages_LoadBGAnim();
    call_SetRenderInfoLCDControl_HomePages_LoadBGAnim(lcdControl | LD32(entry + HOMEPAGE_BG_LCD_CONTROL));

    /* Map number is reread, as the original does. */
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_LoadBGAnimData_HomePages_LoadBGAnim(LD32(A_off_806C408 + mapNumber * 4));
}

/* HomePages_LoadBGAnim(r10 = toolkit) -> r0-r3 and flags as left by LoadBGAnimData */
Next HomePages_LoadBGAnim(void) {
    homepages_load_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── HomePages_UnkFunction_806c4b0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_HomePages_UnkFunction_806c4b0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r3; bool v; } call_ClearEventFlagFromImmediate_result_HomePages_UnkFunction_806c4b0;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_HomePages_UnkFunction_806c4b0 call_ClearEventFlagFromImmediate_HomePages_UnkFunction_806c4b0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_HomePages_UnkFunction_806c4b0){ R3, OVERFLOW_FLAG() };
}

/* register form: the handler is entered through a jump table with the dispatcher's r5 (GameState),
 * r6 (table offset) and r7 (handler address) live, and r4-r7 must be restored afterwards, as the
 * original's push/pop does. r1-r3 and r8-r11 are left as the handler returns them. */
static void call_home_page_handler(u32 handler, u32 arg0, u32 arg1, u32 gameState, u32 tableOffset) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = arg0;
    R1 = arg1;
    R5 = gameState;
    R6 = tableOffset;
    R7 = handler;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Set event flag 0x8E, clear event flag 0x8F, then run the current map's home page handler. */
static void run_home_page_map_handler(u32 arg0, u32 arg1, u32 toolkit) {
    call_SetEventFlagFromImmediate_HomePages_UnkFunction_806c4b0(0, 0x8E);    /* EVENT_8E */
    call_ClearEventFlagFromImmediate_HomePages_UnkFunction_806c4b0(0, 0x8F);  /* EVENT_8F */

    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u32 tableOffset = (u32)LD8(gameState + oGameState_MapNumber) * 4;
    u32 handler = LD32(A_off_806C4DC + tableOffset);

    call_home_page_handler(handler, arg0, arg1, gameState, tableOffset);
}

/* HomePages_UnkFunction_806c4b0(r0, r1 = passed through to the map handler, r10 = toolkit) */
Next HomePages_UnkFunction_806c4b0(void) {
    run_home_page_map_handler(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── homePages_loadGfxAnimAndSetFlag16F1_806C4F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result call_LoadGFXAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlagFromImmediate_result_sub_806C4F8;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_806C4F8 call_SetEventFlagFromImmediate_sub_806C4F8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_806C4F8){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define EVENT_16F1_GROUP 0x16
#define EVENT_16F1_INDEX 0xF1

/* Load the GFX animation script at off_806C1C4 and set event flag 0x16F1,
 * unless the caller passes (mode 1, step 2), in which case nothing happens.
 * Registers left by the callees (r1-r3, r8-r11) remain as the original
 * leaves them, because the wrapper calls set them directly. */
static void load_anim_and_set_flag_16F1(u32 mode, u32 step) {
    if (mode == 1 && step == 2)
        return;

    call_LoadGFXAnim(A_off_806C1C4);
    call_SetEventFlagFromImmediate_sub_806C4F8(EVENT_16F1_GROUP, EVENT_16F1_INDEX);
}

/* homePages_loadGfxAnimAndSetFlag16F1_806C4F8(r0 = mode, r1 = step) */
Next homePages_loadGfxAnimAndSetFlag16F1_806C4F8(void) {
    load_anim_and_set_flag_16F1(R0, R1);
    RETURN_TO_CALLER();
}

/* ── homePages_updateEventFlags8E8F_806C532 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_806C532(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlagFromImmediate_result_sub_806C532;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_806C532 call_SetEventFlagFromImmediate_sub_806C532(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_806C532){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear event flag 8E and set event flag 8F. The exception is map (3, 2) with a
 * saved real-world Z of 0, where both flags are left alone.
 * Returns the value the original leaves in r1: the game state pointer when the
 * flags are skipped, else r1 as SetEventFlagFromImmediate leaves it. r3 is
 * untouched when skipping and otherwise comes from that same call. */
static u32 update_event_flags_8e_8f(u32 mapGroup, u32 mapNumber, u32 toolkit) {
    if (mapGroup == 3 && mapNumber == 2) {
        u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
        if (LD32(gameState + oGameState_SavedRealWorldZ) == 0)
            return gameState;
    }

    call_ClearEventFlagFromImmediate_sub_806C532(EVENT_8E >> 8, EVENT_8E & 0xFF);
    return call_SetEventFlagFromImmediate_sub_806C532(EVENT_8F >> 8, EVENT_8F & 0xFF).r1;
}

/* homePages_updateEventFlags8E8F_806C532(r0 = map group, r1 = map number, r10 = toolkit) -> r1, r3 */
Next homePages_updateEventFlags8E8F_806C532(void) {
    R1 = update_event_flags_8e_8f(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── storyProgress_advance8Eto8F_806C55A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_806C55A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlagFromImmediate_result_sub_806C55A;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_806C55A call_SetEventFlagFromImmediate_sub_806C55A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_806C55A){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* movflag splits an event flag number into r0 = high byte, r1 = low byte. */
#define EVENT_8E_HI 0x00
#define EVENT_8E_LO 0x8E
#define EVENT_8F_HI 0x00
#define EVENT_8F_LO 0x8F

/* Unless called with (4, 1), clear event flag 0x8E and set event flag 0x8F.
 * The flag calls leave r1/r3 behind for the caller; on the (4, 1) path
 * nothing is touched. */
static void switch_event_8E_to_8F(u32 arg0, u32 arg1) {
    if (arg0 == 4 && arg1 == 1)
        return;
    call_ClearEventFlagFromImmediate_sub_806C55A(EVENT_8E_HI, EVENT_8E_LO);
    call_SetEventFlagFromImmediate_sub_806C55A(EVENT_8F_HI, EVENT_8F_LO);
}

/* storyProgress_advance8Eto8F_806C55A(r0, r1) -> r1, r3 (as left by SetEventFlagFromImmediate, or unchanged) */
Next storyProgress_advance8Eto8F_806C55A(void) {
    switch_event_8E_to_8F(R0, R1);
    RETURN_TO_CALLER();
}

/* ── storyProgress_advance8Eto8F_806C578 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_806C578(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlagFromImmediate_result_sub_806C578;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_806C578 call_SetEventFlagFromImmediate_sub_806C578(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_806C578){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flag ids, passed to the *FromImmediate routines as high byte and low byte. */
#define FLAG_HIGH_BYTE   0x00
#define FLAG_8E_LOW_BYTE 0x8E
#define FLAG_8F_LOW_BYTE 0x8F

/* Swap event flag 0x8E off and 0x8F on, except for the argument pair (5, 1),
 * which leaves both flags alone. */
static void update_event_flags_8e_8f_sub_806C578(u32 first, u32 second) {
    if (first == 5 && second == 1)
        return;

    call_ClearEventFlagFromImmediate_sub_806C578(FLAG_HIGH_BYTE, FLAG_8E_LOW_BYTE);
    call_SetEventFlagFromImmediate_sub_806C578(FLAG_HIGH_BYTE, FLAG_8F_LOW_BYTE);
}

/* storyProgress_advance8Eto8F_806C578(r0, r1): r1 and r3 are left as on entry, or as SetEventFlagFromImmediate leaves them */
Next storyProgress_advance8Eto8F_806C578(void) {
    update_event_flags_8e_8f_sub_806C578(R0, R1);
    RETURN_TO_CALLER();
}

/* ── HomePages_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_HomePages_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_HomePages_SpawnMapObjectsForMap call_SpawnObjectsFromList_HomePages_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_HomePages_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current home-page map: look up the map's
 * spawn list in pt_806C5B4 (indexed by map number) and hand it to
 * SpawnObjectsFromList. Some maps have a NULL entry; it is passed on as is.
 * All output registers and flags are whatever SpawnObjectsFromList leaves. */
void spawn_home_page_map_objects(u32 toolkit, u32 object_context) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_pt_806C5B4 + map_number * 4);

    call_SpawnObjectsFromList_HomePages_SpawnMapObjectsForMap(spawn_list, object_context);
}

/* HomePages_SpawnMapObjectsForMap(r5 = object context, r10 = toolkit) */
Next HomePages_SpawnMapObjectsForMap(void) {
    spawn_home_page_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── Comps1_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_Comps1_LoadBGAnim_result;
void load_comps1_bg_anim(u32 toolkit);
/* register form: generated wrapper: Comps1_LoadBGAnim runs its typed function load_comps1_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_Comps1_LoadBGAnim_result call_Comps1_LoadBGAnim(void) {
    load_comps1_bg_anim(R10);
    return (call_Comps1_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_Comps1_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_Comps1_EnterMapGroup call_initMapTilesState_803037c_Comps1_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_Comps1_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_Comps1_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_Comps1_EnterMapGroup call_decompressCoordEventData_8030aa4_Comps1_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_Comps1_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_Comps1_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_Comps1_EnterMapGroup call_camera_init_802FF4C_Comps1_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_Comps1_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_Comps1_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_Comps1_EnterMapGroup call_decompAndCopyMapTiles_8030472_Comps1_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_Comps1_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_Comps1_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_Comps1_EnterMapGroup call_initUncompSpriteState_80028d4_Comps1_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_Comps1_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_Comps1_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_Comps1_EnterMapGroup call_uncompSprite_8002906_Comps1_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_Comps1_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_Comps1_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_Comps1_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_Comps1_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_Comps1_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_Comps1_SpawnMapObjectsForMap_result;
void comps1_spawn_map_objects_for_map(u32 toolkit, u32 object);
/* register form: generated wrapper: Comps1_SpawnMapObjectsForMap runs its typed function comps1_spawn_map_objects_for_map directly (the adapter's statements, no GUEST_CALL) */
static inline call_Comps1_SpawnMapObjectsForMap_result call_Comps1_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    comps1_spawn_map_objects_for_map(R10, R5);
    return (call_Comps1_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Comps1_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Set up everything needed on entering a map: warp data, BG animation, map tiles,
 * coordinate events, camera, sprites, text archives, map objects and any on-enter
 * cutscene. */
static void enter_map_group_Comps1_EnterMapGroup(u32 game_state, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* The warp data table is indexed by map number. */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_off_806D6B0 + map_number * 4));

    call_Comps1_LoadBGAnim();

    u32 map_group = LD8(game_state + oGameState_MapGroup);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_initMapTilesState_803037c_Comps1_EnterMapGroup(map_group, map_number);

    map_group = LD8(game_state + oGameState_MapGroup);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_decompressCoordEventData_8030aa4_Comps1_EnterMapGroup(map_group, map_number);

    u32 player_x = LD32(game_state + oGameState_PlayerX);
    u32 player_y = LD32(game_state + oGameState_PlayerY);
    u32 player_z = LD32(game_state + oGameState_PlayerZ);
    map_group = LD8(game_state + oGameState_MapGroup);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_camera_init_802FF4C_Comps1_EnterMapGroup(player_x, player_y, player_z, map_group, map_number);

    call_decompAndCopyMapTiles_8030472_Comps1_EnterMapGroup();

    /* Load this map's uncompressed sprites. */
    call_initUncompSpriteState_80028d4_Comps1_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_Comps1_EnterMapGroup(LD32(A_off_806D95C + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_Comps1_EnterMapGroup();
    call_Comps1_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Comps1_EnterMapGroup();
}

/* Comps1_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next Comps1_EnterMapGroup(void) {
    u32 saved_r4 = R4;
    enter_map_group_Comps1_EnterMapGroup(R5, R10);
    R4 = saved_r4; /* the callees change r4; the original pushes and pops it */
    RETURN_TO_CALLER();
}

/* ── Comps1_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_Comps1_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_Comps1_LoadGFXAnims call_LoadGFXAnims_Comps1_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_Comps1_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up the GFX animation script list for this Comps1 map variant and load it.
 * table_offset is the variant index already scaled to a word offset.
 * Every entry of the 16-entry table points to the same list (off_806DA50). */
static void comps1_load_gfx_anims(u32 table_offset) {
    u32 script_list = LD32(A_off_806DA10 + table_offset);
    call_LoadGFXAnims_Comps1_LoadGFXAnims(script_list);
}

/* Comps1_LoadGFXAnims(r1 = map variant index)
 * The original scales r1 in place (lsl r1, r1, #2), and LoadGFXAnims may hand
 * that value back untouched in r1, so the scaled offset must be in r1 at the call. */
Next Comps1_LoadGFXAnims(void) {
    u32 table_offset = R1 << 2;
    R1 = table_offset;
    comps1_load_gfx_anims(table_offset);
    RETURN_TO_CALLER();
}

/* ── Comps1_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_Comps1_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_Comps1_LoadBGAnim call_SetBGScrollCallbacks_Comps1_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_Comps1_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_Comps1_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_Comps1_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_Comps1_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_Comps1_LoadBGAnim call_LoadBGAnimData_Comps1_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_Comps1_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map entry of the scroll table: three callbacks for SetBGScrollCallbacks,
 * then the bits to turn on in the LCD control value. */
enum {
    SCROLL_ENTRY_SIZE = 0x10,
    SCROLL_ENTRY_CALLBACK0_Comps1_LoadBGAnim = 0x0,
    SCROLL_ENTRY_CALLBACK1_Comps1_LoadBGAnim = 0x4,
    SCROLL_ENTRY_CALLBACK2_Comps1_LoadBGAnim = 0x8,
    SCROLL_ENTRY_LCD_BITS_Comps1_LoadBGAnim = 0xC,
};

/* Set up the background scrolling and animation for the current Comps1 map. */
void load_comps1_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 scroll_entry = A_off_806DA90 + map_number * SCROLL_ENTRY_SIZE;

    call_SetBGScrollCallbacks_Comps1_LoadBGAnim(LD32(scroll_entry + SCROLL_ENTRY_CALLBACK0_Comps1_LoadBGAnim),
                              LD32(scroll_entry + SCROLL_ENTRY_CALLBACK1_Comps1_LoadBGAnim),
                              LD32(scroll_entry + SCROLL_ENTRY_CALLBACK2_Comps1_LoadBGAnim));

    u32 lcd_control = call_GetRenderInfoLCDControl_Comps1_LoadBGAnim();
    call_SetRenderInfoLCDControl_Comps1_LoadBGAnim(lcd_control | LD32(scroll_entry + SCROLL_ENTRY_LCD_BITS_Comps1_LoadBGAnim));

    /* The map number is read again, then used to pick the map's animation list. */
    map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_Comps1_LoadBGAnim(LD32(A_off_806DB94 + map_number * 4));
}

/* Comps1_LoadBGAnim(r10 = toolkit); r0-r3, flags and lr are left as LoadBGAnimData sets them. */
Next Comps1_LoadBGAnim(void) {
    load_comps1_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── Comps1_UnkFunction_806dc0c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r3; bool v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R3, OVERFLOW_FLAG() };
}

/* Number of entries in the per-map handler table off_806DC38. */
#define MAP_HANDLER_COUNT 16

/* Call one per-map handler at `handler`, as the original's `mov lr, pc; bx r7`.
 * register form: call through a jump-table address. The handler sees the same registers as in
 * the original (r0/r1 = caller's arguments, r5 = game state, r6 = table offset, r7 = handler).
 * r4-r7 are restored afterwards, as the original's `pop {r4-r7,pc}` does.
 * Its other register results (r1-r3, r8-r11) are left as the handler leaves them. */
static void call_map_handler_Comps1_UnkFunction_806dc0c(u32 arg0, u32 arg1, u32 game_state, u32 table_offset, u32 handler) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = arg0;
    R1 = arg1;
    R5 = game_state;
    R6 = table_offset;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Set event flag 0x8E, clear event flag 0x8F, then run the current map's
 * handler from off_806DC38 (most maps use nullsub_70). r0/r1 are passed through to it. */
static void comps1_run_map_handler(u32 arg0, u32 arg1, u32 toolkit) {
    call_SetEventFlagFromImmediate(0, 0x8E);    /* EVENT_8E */
    call_ClearEventFlagFromImmediate(0, 0x8F);  /* EVENT_8F */

    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 table_offset = (u32)LD8(game_state + oGameState_MapNumber) << 2;
    u32 handler = LD32(A_off_806DC38 + table_offset);

    call_map_handler_Comps1_UnkFunction_806dc0c(arg0, arg1, game_state, table_offset, handler);
}

/* Comps1_UnkFunction_806dc0c(r0, r1, r10 = toolkit); results r1-r3, r8-r11 come from the map handler */
Next Comps1_UnkFunction_806dc0c(void) {
    comps1_run_map_handler(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_70 ── */
/* Empty stub: does nothing. */
static void do_nothing_nullsub_70(void) {
}

/* nullsub_70() */
Next nullsub_70(void) {
    do_nothing_nullsub_70();
    RETURN_TO_CALLER();
}

/* ── storyProgress_advance8Eto8F_806DC7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_806DC7A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlagFromImmediate_result_sub_806DC7A;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_806DC7A call_SetEventFlagFromImmediate_sub_806DC7A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_806DC7A){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* movflag EVENT_xx expands to r0 = flag >> 8, r1 = flag & 0xFF */
#define EVENT_8E 0x8E
#define EVENT_8F 0x8F

/* Unless called with the (2, 9) combination, clear event flag 0x8E and set 0x8F.
 * r1/r3 outputs are either untouched (skip path) or left by SetEventFlagFromImmediate. */
static void update_events_8e_8f(u32 mode, u32 sub_mode) {
    if (mode == 2 && sub_mode == 9)
        return;
    call_ClearEventFlagFromImmediate_sub_806DC7A(EVENT_8E >> 8, EVENT_8E & 0xFF);
    call_SetEventFlagFromImmediate_sub_806DC7A(EVENT_8F >> 8, EVENT_8F & 0xFF);
}

/* storyProgress_advance8Eto8F_806DC7A(r0 = mode, r1 = sub mode) -> r1, r3 as left behind */
Next storyProgress_advance8Eto8F_806DC7A(void) {
    update_events_8e_8f(R0, R1);
    RETURN_TO_CALLER();
}

/* ── event_switchFlag8EToFlag8F_806DCB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_806DCB6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlagFromImmediate_result_sub_806DCB6;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_806DCB6 call_SetEventFlagFromImmediate_sub_806DCB6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_806DCB6){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Switch the event flags from EVENT_8E to EVENT_8F (clear 8E, set 8F),
 * except when the pair of arguments is exactly (5, 0).
 * The r1/r3 that callers see are whatever the flag setter leaves behind
 * (or the untouched entry values when nothing is done). */
static void switch_event_8e_to_8f(u32 first, u32 second) {
    if (first == 5 && second == 0)
        return;

    call_ClearEventFlagFromImmediate_sub_806DCB6(EVENT_8E >> 8, EVENT_8E & 0xFF);
    call_SetEventFlagFromImmediate_sub_806DCB6(EVENT_8F >> 8, EVENT_8F & 0xFF);
}

Next event_switchFlag8EToFlag8F_806DCB6(void) {
    switch_event_8e_to_8f(R0, R1);
    RETURN_TO_CALLER();
}

/* ── Comps1_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_Comps1_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_Comps1_SpawnMapObjectsForMap call_SpawnObjectsFromList_Comps1_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_Comps1_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Comps1 area: table of MapObjectSpawnData lists, one per map number. */
#define COMPS1_SPAWN_LIST_TABLE A_pt_806DCEC

/* Spawn the map objects for the current Comps1 map.
 * Looks up the spawn list for GameState.MapNumber and hands it to
 * SpawnObjectsFromList. All registers and flags after the call are
 * whatever SpawnObjectsFromList leaves behind. */
void comps1_spawn_map_objects_for_map(u32 toolkit, u32 object) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u8  mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 spawnList = LD32(COMPS1_SPAWN_LIST_TABLE + (u32)mapNumber * 4);

    call_SpawnObjectsFromList_Comps1_SpawnMapObjectsForMap(spawnList, object);
}

/* Comps1_SpawnMapObjectsForMap(r5 = object, r10 = toolkit) -> results of SpawnObjectsFromList */
Next Comps1_SpawnMapObjectsForMap(void) {
    comps1_spawn_map_objects_for_map(R10, R5);
    RETURN_TO_CALLER();
}

/* ── Comps2_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_Comps2_LoadBGAnim_result;
void load_comps2_bg_anim(u32 toolkit);
/* register form: generated wrapper: Comps2_LoadBGAnim runs its typed function load_comps2_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_Comps2_LoadBGAnim_result call_Comps2_LoadBGAnim(void) {
    load_comps2_bg_anim(R10);
    return (call_Comps2_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_Comps2_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_Comps2_EnterMapGroup call_initMapTilesState_803037c_Comps2_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_Comps2_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_Comps2_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_Comps2_EnterMapGroup call_decompressCoordEventData_8030aa4_Comps2_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_Comps2_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_Comps2_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_Comps2_EnterMapGroup call_camera_init_802FF4C_Comps2_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_Comps2_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_Comps2_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_Comps2_EnterMapGroup call_decompAndCopyMapTiles_8030472_Comps2_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_Comps2_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_Comps2_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_Comps2_EnterMapGroup call_initUncompSpriteState_80028d4_Comps2_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_Comps2_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_Comps2_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_Comps2_EnterMapGroup call_uncompSprite_8002906_Comps2_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_Comps2_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_Comps2_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_Comps2_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_Comps2_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_Comps2_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_Comps2_SpawnMapObjectsForMap_result;
void spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(u32 toolkit, u32 r5);
/* register form: generated wrapper: Comps2_SpawnMapObjectsForMap runs its typed function spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap directly (the adapter's statements, no GUEST_CALL) */
static inline call_Comps2_SpawnMapObjectsForMap_result call_Comps2_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(R10, R5);
    return (call_Comps2_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Comps2_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Load everything for the map named in the game state: warp data, BG animation, tiles,
 * coordinate events, camera, sprites, text archives and map objects. */
static void enter_map_group_Comps2_EnterMapGroup(u32 game_state, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_off_806FA98 + map_number * 4));
    call_Comps2_LoadBGAnim();

    /* The map IDs are re-read from the game state before each use. */
    u32 group = LD8(game_state + oGameState_MapGroup);
    u32 number = LD8(game_state + oGameState_MapNumber);
    call_initMapTilesState_803037c_Comps2_EnterMapGroup(group, number);

    group = LD8(game_state + oGameState_MapGroup);
    number = LD8(game_state + oGameState_MapNumber);
    call_decompressCoordEventData_8030aa4_Comps2_EnterMapGroup(group, number);

    u32 player_x = LD32(game_state + oGameState_PlayerX);
    u32 player_y = LD32(game_state + oGameState_PlayerY);
    u32 player_z = LD32(game_state + oGameState_PlayerZ);
    group = LD8(game_state + oGameState_MapGroup);
    number = LD8(game_state + oGameState_MapNumber);
    call_camera_init_802FF4C_Comps2_EnterMapGroup(player_x, player_y, player_z, group, number);
    call_decompAndCopyMapTiles_8030472_Comps2_EnterMapGroup();

    /* Set up the sprite decompression buffer (unk_2037800), then load this map's sprites. */
    call_initUncompSpriteState_80028d4_Comps2_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_Comps2_EnterMapGroup(LD32(A_off_806FC6C + number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_Comps2_EnterMapGroup();
    call_Comps2_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Comps2_EnterMapGroup();
}

/* Comps2_EnterMapGroup(r5 = game state, r10 = toolkit); r4-r7 are preserved. */
Next Comps2_EnterMapGroup(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    enter_map_group_Comps2_EnterMapGroup(R5, R10);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── Comps2_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_Comps2_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_Comps2_LoadGFXAnims call_LoadGFXAnims_Comps2_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_Comps2_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-component GFX animation lists for Comps2: one pointer per component index.
 * Every entry points at the same list (byte_806D820, ended by 0xFFFFFFFF). */
#define COMPS2_GFX_ANIM_TABLE A_off_806FD0C

/* Start the GFX animation scripts of the given Comps2 component.
 * LoadGFXAnims leaves its outputs (r1, r2, r4..r12) in the registers itself. */
static void comps2_load_gfx_anims(u32 component_index) {
    u32 table_offset = component_index * 4;
    u32 anim_list = LD32(COMPS2_GFX_ANIM_TABLE + table_offset);
    /* register form: the original leaves the scaled table offset in r1 across the
     * call, and LoadGFXAnims hands r1 back unchanged when its list ends at once,
     * so callers can see it; the generated wrapper only sets r0. */
    R1 = table_offset;
    call_LoadGFXAnims_Comps2_LoadGFXAnims(anim_list);
}

/* Comps2_LoadGFXAnims(r1 = component index) */
Next Comps2_LoadGFXAnims(void) {
    comps2_load_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── Comps2_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_Comps2_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_Comps2_LoadBGAnim call_SetBGScrollCallbacks_Comps2_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_Comps2_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_Comps2_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_Comps2_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_Comps2_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_Comps2_LoadBGAnim call_LoadBGAnimData_Comps2_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_Comps2_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map scroll setup: 16-byte entries of { three BG scroll callbacks, LCD control bits }. */
#define SCROLL_ENTRY_SIZE_Comps2_LoadBGAnim   0x10
#define SCROLL_ENTRY_LCDCNT 0xC

/* Set up the current Comps2 (computer area) map's background: install its BG
 * scroll callbacks, enable its extra LCD control bits and load its BG animation. */
void load_comps2_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 scroll_entry = A_off_806FD8C
                     + LD8(game_state + oGameState_MapNumber) * SCROLL_ENTRY_SIZE_Comps2_LoadBGAnim;

    call_SetBGScrollCallbacks_Comps2_LoadBGAnim(LD32(scroll_entry),
                              LD32(scroll_entry + 4),
                              LD32(scroll_entry + 8));

    u32 lcd_control = call_GetRenderInfoLCDControl_Comps2_LoadBGAnim();
    call_SetRenderInfoLCDControl_Comps2_LoadBGAnim(lcd_control | LD32(scroll_entry + SCROLL_ENTRY_LCDCNT));

    /* The map number is read again to pick the animation data. */
    u32 map = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_Comps2_LoadBGAnim(LD32(A_off_806FE90 + map * 4));
}

/* Comps2_LoadBGAnim(r10 = toolkit); r0-r3 and the flags are left as LoadBGAnimData returns them. */
Next Comps2_LoadBGAnim(void) {
    load_comps2_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── Comps2_UnkFunction_806ff08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_Comps2_UnkFunction_806ff08(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r3; bool v; } call_ClearEventFlagFromImmediate_result_Comps2_UnkFunction_806ff08;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_Comps2_UnkFunction_806ff08 call_ClearEventFlagFromImmediate_Comps2_UnkFunction_806ff08(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_Comps2_UnkFunction_806ff08){ R3, OVERFLOW_FLAG() };
}

/* Run one entry of the per-map handler table (jt_806FF34) with the caller's r0/r1.
 * register form: indirect call through a code address read from the jump table;
 * the original hands the handler r5 = game state, r6 = map*4, r7 = handler and
 * restores r4-r7 (push/pop) after it returns, so they are saved and written back here. */
static void call_map_handler_Comps2_UnkFunction_806ff08(u32 handler, u32 arg0, u32 arg1, u32 game_state, u32 table_offset) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = arg0;
    R1 = arg1;
    R5 = game_state;
    R6 = table_offset;
    R7 = handler;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Set story flag 0x8E, clear 0x8F, then run this area's handler for the
 * current map (only maps 0, 1 and 8 do real work, the rest are nullsubs).
 * The handler's r1..r3, r8, r9, r11 results are left in place for the caller. */
static void update_map_story_flags(u32 arg0, u32 arg1, u32 toolkit) {
    call_SetEventFlagFromImmediate_Comps2_UnkFunction_806ff08(0, 0x8E);
    call_ClearEventFlagFromImmediate_Comps2_UnkFunction_806ff08(0, 0x8F);

    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 table_offset = (u32)LD8(game_state + oGameState_MapNumber) << 2;
    u32 handler = LD32(A_jt_806FF34 + table_offset);
    call_map_handler_Comps2_UnkFunction_806ff08(handler, arg0, arg1, game_state, table_offset);
}

/* Comps2_UnkFunction_806ff08(r0, r1 = handler args, r10 = toolkit) */
Next Comps2_UnkFunction_806ff08(void) {
    update_map_story_flags(R0, R1, R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_27 ── */
/* An empty routine in the original game: does nothing. */
static void do_nothing_nullsub_27(void) {
}

/* nullsub_27() */
Next nullsub_27(void) {
    do_nothing_nullsub_27();
    RETURN_TO_CALLER();
}

/* ── ow_swapStoryFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_ow_swapStoryFlags(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate_ow_swapStoryFlags(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Story flag swap on entering a map: everywhere except area 2, sub-area 10,
 * clear EVENT_8E and set EVENT_8F. */
static void swap_story_flags(u32 area, u32 sub_area) {
    if (area == 2 && sub_area == 0xA)
        return;                                   /* this map keeps the flags as they are */
    call_ClearEventFlagFromImmediate_ow_swapStoryFlags(0, 0x8E);    /* EVENT_8E */
    call_SetEventFlagFromImmediate_ow_swapStoryFlags(0, 0x8F);      /* EVENT_8F */
}

/* ow_swapStoryFlags(r0 = area, r1 = sub-area); r1/r3 are as the flag setter leaves them */
Next ow_swapStoryFlags(void) {
    swap_story_flags(R0, R1);
    RETURN_TO_CALLER();
}

/* ── Comps2_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_Comps2_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_Comps2_SpawnMapObjectsForMap call_SpawnObjectsFromList_Comps2_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_Comps2_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects listed for the current map number.
 * The table is indexed by map number only, not by map group. */
void spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_pt_806FFF4 + map_number * 4);

    /* The callee's registers and flags are this function's results. */
    call_SpawnObjectsFromList_Comps2_SpawnMapObjectsForMap(spawn_list, r5);
}

/* Comps2_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next Comps2_SpawnMapObjectsForMap(void) {
    spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(R10, R5);
    RETURN_TO_CALLER();
}

/* ── CentralArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_CentralArea_LoadBGAnim_result;
void central_area_load_bg_anim(u32 toolkit);
/* register form: generated wrapper: CentralArea_LoadBGAnim runs its typed function central_area_load_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_CentralArea_LoadBGAnim_result call_CentralArea_LoadBGAnim(void) {
    central_area_load_bg_anim(R10);
    return (call_CentralArea_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_CentralArea_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_CentralArea_EnterMapGroup call_initMapTilesState_803037c_CentralArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_CentralArea_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_CentralArea_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_CentralArea_EnterMapGroup call_decompressCoordEventData_8030aa4_CentralArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_CentralArea_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_CentralArea_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_CentralArea_EnterMapGroup call_camera_init_802FF4C_CentralArea_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_CentralArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_CentralArea_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_CentralArea_EnterMapGroup call_decompAndCopyMapTiles_8030472_CentralArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_CentralArea_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_CentralArea_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_CentralArea_EnterMapGroup call_initUncompSpriteState_80028d4_CentralArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_CentralArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_CentralArea_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_CentralArea_EnterMapGroup call_uncompSprite_8002906_CentralArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_CentralArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_CentralArea_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_CentralArea_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_CentralArea_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_CentralArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_CentralArea_SpawnMapObjectsForMap_result;
void spawn_central_area_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: CentralArea_SpawnMapObjectsForMap runs its typed function spawn_central_area_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_CentralArea_SpawnMapObjectsForMap_result call_CentralArea_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_central_area_map_objects(R10, R5);
    return (call_CentralArea_SpawnMapObjectsForMap_result){ R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_CentralArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Enter one of the Central Area maps: point the warp data at this map's entry,
 * load the BG animation, map tiles, coordinate events, camera, map sprites,
 * text archives and map objects, then start a jack-in cutscene if one is due.
 * Output registers r8-r12 are whatever the last callees leave there. */

/* Per-map pointers to this group's warp data (indexed by map number). */
#define CENTRAL_AREA_WARP_DATA_TABLE    A_off_8071584
/* Per-map SpriteLoadData lists (byte_8071BC0, byte_8071BCA, byte_8071BD2). */
#define CENTRAL_AREA_SPRITE_LOAD_TABLE  A_off_8071BB4
/* Uncompressed-sprite state buffer (unk_2037800). */
#define UNCOMP_SPRITE_STATE_BUFFER      A_eT4BattleObject20_LinkedList_Prev

static void central_area_enter_map_group(u32 game_state, u32 toolkit) {
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);

    /* Select the warp data for the current map. */
    ST32(warp + oWarp2011bb0_WarpDataPtr,
         LD32(CENTRAL_AREA_WARP_DATA_TABLE + map_number * 4));

    call_CentralArea_LoadBGAnim();

    call_initMapTilesState_803037c_CentralArea_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                   LD8(game_state + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_CentralArea_EnterMapGroup(LD8(game_state + oGameState_MapGroup),
                                          LD8(game_state + oGameState_MapNumber));

    /* Centre the camera on the player. */
    call_camera_init_802FF4C_CentralArea_EnterMapGroup(LD32(game_state + oGameState_PlayerX),
                             LD32(game_state + oGameState_PlayerY),
                             LD32(game_state + oGameState_PlayerZ),
                             LD8(game_state + oGameState_MapGroup),
                             LD8(game_state + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_CentralArea_EnterMapGroup();

    /* Load this map's sprites (NetCafe sign and similar). */
    call_initUncompSpriteState_80028d4_CentralArea_EnterMapGroup(UNCOMP_SPRITE_STATE_BUFFER);
    map_number = LD8(game_state + oGameState_MapNumber);
    call_uncompSprite_8002906_CentralArea_EnterMapGroup(LD32(CENTRAL_AREA_SPRITE_LOAD_TABLE + map_number * 4));

    call_chatbox_uncompMapTextArchives_803FD08_CentralArea_EnterMapGroup();
    call_CentralArea_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_CentralArea_EnterMapGroup();
}

/* CentralArea_EnterMapGroup(r5 = game state, r10 = toolkit)
 * The original pushes and pops r4-r7, so they are restored on return. */
Next CentralArea_EnterMapGroup(void) {
    u32 saved_r4 = R4, game_state = R5, saved_r6 = R6, saved_r7 = R7;
    central_area_enter_map_group(game_state, R10);
    R4 = saved_r4;
    R5 = game_state;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── CentralArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_CentralArea_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_CentralArea_LoadGFXAnims call_LoadGFXAnims_CentralArea_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_CentralArea_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background/tile animations for one Central Area map.
 * map_index selects that map's list of GFX anim scripts (terminated by -1)
 * from the per-map pointer table. */
static void load_central_area_gfx_anims(u32 map_index) {
    u32 anim_script_list = LD32(A_off_8071BF8 + map_index * 4);

    call_LoadGFXAnims_CentralArea_LoadGFXAnims(anim_script_list);
}

/* CentralArea_LoadGFXAnims(r1 = map index within Central Area) */
Next CentralArea_LoadGFXAnims(void) {
    u32 map_index = R1;

    /* r1 is an output: it holds the table offset going into LoadGFXAnims,
     * and stays that way if LoadGFXAnims does not overwrite it. */
    R1 = map_index * 4;
    load_central_area_gfx_anims(map_index);
    RETURN_TO_CALLER();
}

/* ── CentralArea_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_CentralArea_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_CentralArea_LoadBGAnim call_SetBGScrollCallbacks_CentralArea_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_CentralArea_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_CentralArea_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_CentralArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_CentralArea_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_CentralArea_LoadBGAnim call_LoadBGAnimData_CentralArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_CentralArea_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Central Area per-map BG scroll setup: 16-byte entries indexed by map number. */
#define CENTRAL_BG_SCROLL_ENTRY_SIZE   16
#define BG_SCROLL_ENTRY_CALLBACK_A     0x0   /* first scroll callback (nullsub_39) */
#define BG_SCROLL_ENTRY_CALLBACK_B     0x4   /* second scroll callback (diagonal BG3 scroll) */
#define BG_SCROLL_ENTRY_PARAM          0x8   /* third argument to SetBGScrollCallbacks */
#define BG_SCROLL_ENTRY_LCD_BITS       0xC   /* bits OR'd into the LCD control value */

/* Install the current Central Area map's background scroll callbacks,
 * enable its extra LCD control bits and start its animated-background data.
 * The final LoadBGAnimData call leaves r0-r3 and the flags as the original returns them. */
void central_area_load_bg_anim(u32 toolkit) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    u32 scrollEntry = A_off_8071C68 + mapNumber * CENTRAL_BG_SCROLL_ENTRY_SIZE;
    call_SetBGScrollCallbacks_CentralArea_LoadBGAnim(LD32(scrollEntry + BG_SCROLL_ENTRY_CALLBACK_A),
                              LD32(scrollEntry + BG_SCROLL_ENTRY_CALLBACK_B),
                              LD32(scrollEntry + BG_SCROLL_ENTRY_PARAM));

    u32 lcdControl = call_GetRenderInfoLCDControl_CentralArea_LoadBGAnim();
    call_SetRenderInfoLCDControl_CentralArea_LoadBGAnim(lcdControl | LD32(scrollEntry + BG_SCROLL_ENTRY_LCD_BITS));

    /* The map number is re-read, as the original does. */
    mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 bgAnimData = LD32(A_off_8071C9C + mapNumber * 4);
    call_LoadBGAnimData_CentralArea_LoadBGAnim(bgAnimData);
}

/* CentralArea_LoadBGAnim(r10 = toolkit) -> r0-r3 and flags as left by LoadBGAnimData */
Next CentralArea_LoadBGAnim(void) {
    central_area_load_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── CentralArea_UnkFunction_8071cc4 ── */
/* Call a per-map routine through its code address (the original's `mov lr, pc; bx r7`). */
static void run_map_routine(u32 routine) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(routine);
}

/* Run the Central Area hook for the current map, chosen by map number from a
 * three-entry table. All three entries are empty routines in this version. */
static void run_central_area_map_hook(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    run_map_routine(LD32(A_off_8071CDC + map_number * 4));
}

/* CentralArea_UnkFunction_8071cc4(r10 = toolkit) */
Next CentralArea_UnkFunction_8071cc4(void) {
    run_central_area_map_hook(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_71 ── */
/* nullsub_71: an empty handler that does nothing and returns. */
static void nullsub_71_body(void) {
}

/* nullsub_71() -> nothing */
Next nullsub_71(void) {
    nullsub_71_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_72 ── */
/* Intentionally does nothing: an empty stub left in the original game. */
static void do_nothing_nullsub_72(void) {
}

/* nullsub_72() */
Next nullsub_72(void) {
    do_nothing_nullsub_72();
    RETURN_TO_CALLER();
}

/* ── nullsub_73 ── */
/* Empty stub: the original returns immediately without reading or writing anything. */
static void nullsub_73_body(void) {
}

/* nullsub_73() -> nothing */
Next nullsub_73(void) {
    nullsub_73_body();
    RETURN_TO_CALLER();
}

/* ── CentralArea_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_CentralArea_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_CentralArea_SpawnMapObjectsForMap call_SpawnObjectsFromList_CentralArea_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_CentralArea_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects belonging to the current Central Area map.
 * off_8071D08 holds one MapObjectSpawnData list pointer per map number. */
void spawn_central_area_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u8 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_off_8071D08 + map_number * 4);

    call_SpawnObjectsFromList_CentralArea_SpawnMapObjectsForMap(spawn_list, r5);
}

/* CentralArea_SpawnMapObjectsForMap(r10 = toolkit, r5 passed on to the spawner) */
Next CentralArea_SpawnMapObjectsForMap(void) {
    spawn_central_area_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── SeasideArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_SeasideArea_LoadBGAnim_result;
void load_seaside_area_bg_anim(u32 toolkit);
/* register form: generated wrapper: SeasideArea_LoadBGAnim runs its typed function load_seaside_area_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_SeasideArea_LoadBGAnim_result call_SeasideArea_LoadBGAnim(void) {
    load_seaside_area_bg_anim(R10);
    return (call_SeasideArea_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_SeasideArea_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_SeasideArea_EnterMapGroup call_initMapTilesState_803037c_SeasideArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_SeasideArea_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_SeasideArea_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_SeasideArea_EnterMapGroup call_decompressCoordEventData_8030aa4_SeasideArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_SeasideArea_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_SeasideArea_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_SeasideArea_EnterMapGroup call_camera_init_802FF4C_SeasideArea_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_SeasideArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_SeasideArea_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_SeasideArea_EnterMapGroup call_decompAndCopyMapTiles_8030472_SeasideArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_SeasideArea_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_SeasideArea_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_SeasideArea_EnterMapGroup call_initUncompSpriteState_80028d4_SeasideArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_SeasideArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_SeasideArea_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_SeasideArea_EnterMapGroup call_uncompSprite_8002906_SeasideArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_SeasideArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_SeasideArea_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_SeasideArea_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_SeasideArea_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_SeasideArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_SeasideArea_SpawnMapObjectsForMap_result;
void seaside_area_spawn_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: SeasideArea_SpawnMapObjectsForMap runs its typed function seaside_area_spawn_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_SeasideArea_SpawnMapObjectsForMap_result call_SeasideArea_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    seaside_area_spawn_map_objects(R10, R5);
    return (call_SeasideArea_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SeasideArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Load everything for the Seaside Area map the player is entering: warp data,
 * background animation, map tiles, coordinate events, camera, sprites, text
 * and map objects, then start any post-jack-in cutscene. */
static void enter_seaside_map_group(u32 gameState, u32 toolkit) {
    u32 warpState = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    /* per-map warp table */
    ST32(warpState + oWarp2011bb0_WarpDataPtr, LD32(A_off_8074F30 + mapNumber * 4));

    call_SeasideArea_LoadBGAnim();
    call_initMapTilesState_803037c_SeasideArea_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                   LD8(gameState + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_SeasideArea_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                          LD8(gameState + oGameState_MapNumber));
    call_camera_init_802FF4C_SeasideArea_EnterMapGroup(LD32(gameState + oGameState_PlayerX),
                             LD32(gameState + oGameState_PlayerY),
                             LD32(gameState + oGameState_PlayerZ),
                             LD8(gameState + oGameState_MapGroup),
                             LD8(gameState + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_SeasideArea_EnterMapGroup();

    /* load the sprite list for this map */
    call_initUncompSpriteState_80028d4_SeasideArea_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    u32 spriteList = LD32(A_off_80754B0 + LD8(gameState + oGameState_MapNumber) * 4);
    call_uncompSprite_8002906_SeasideArea_EnterMapGroup(spriteList);

    call_chatbox_uncompMapTextArchives_803FD08_SeasideArea_EnterMapGroup();
    call_SeasideArea_SpawnMapObjectsForMap(gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SeasideArea_EnterMapGroup();
}

/* SeasideArea_EnterMapGroup(r5 = game state, r10 = toolkit); r4-r7 are preserved */
Next SeasideArea_EnterMapGroup(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    enter_seaside_map_group(R5, R10);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── SeasideArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_SeasideArea_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_SeasideArea_LoadGFXAnims call_LoadGFXAnims_SeasideArea_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_SeasideArea_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load the animated-tile scripts for one Seaside area variant.
 * A_off_80754F4 is a table of three script lists (each an 0xFFFFFFFF-terminated
 * array of GFXAnimScript pointers); table_offset (variant * 4) selects one. */
static void load_seaside_gfx_anims(u32 table_offset) {
    u32 script_list = LD32(A_off_80754F4 + table_offset);
    call_LoadGFXAnims_SeasideArea_LoadGFXAnims(script_list);
}

/* SeasideArea_LoadGFXAnims(r1 = area variant); outputs are left by LoadGFXAnims.
 * The original scales r1 in place (lsl r1, r1, #2) before the call, and
 * LoadGFXAnims leaves r1 alone on some paths, so r1 must hold variant * 4
 * when it runs. */
Next SeasideArea_LoadGFXAnims(void) {
    R1 = R1 << 2;   /* register form: r1 holds the scaled index when LoadGFXAnims runs; it can come back unchanged */
    load_seaside_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── SeasideArea_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_SeasideArea_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_SeasideArea_LoadBGAnim call_SetBGScrollCallbacks_SeasideArea_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_SeasideArea_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_SeasideArea_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_SeasideArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_SeasideArea_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_SeasideArea_LoadBGAnim call_LoadBGAnimData_SeasideArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_SeasideArea_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map BG setup entry: three BG scroll callback arguments, then LCD control bits to enable. */
enum {
    BG_SETUP_SCROLL_ARG0_SeasideArea_LoadBGAnim = 0x0,
    BG_SETUP_SCROLL_ARG1_SeasideArea_LoadBGAnim = 0x4,
    BG_SETUP_SCROLL_ARG2_SeasideArea_LoadBGAnim = 0x8,
    BG_SETUP_LCD_BITS = 0xC,
    BG_SETUP_SIZE = 0x10
};

/* Set up the background of the current Seaside Area map: install its scroll callbacks,
 * enable its LCD control bits and load its BG tile animation. */
void load_seaside_area_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 setup = A_off_8075568 + LD8(game_state + oGameState_MapNumber) * BG_SETUP_SIZE;

    call_SetBGScrollCallbacks_SeasideArea_LoadBGAnim(LD32(setup + BG_SETUP_SCROLL_ARG0_SeasideArea_LoadBGAnim),
                              LD32(setup + BG_SETUP_SCROLL_ARG1_SeasideArea_LoadBGAnim),
                              LD32(setup + BG_SETUP_SCROLL_ARG2_SeasideArea_LoadBGAnim));

    u32 lcd_control = call_GetRenderInfoLCDControl_SeasideArea_LoadBGAnim();
    call_SetRenderInfoLCDControl_SeasideArea_LoadBGAnim(lcd_control | LD32(setup + BG_SETUP_LCD_BITS));

    /* The map number is read again to pick the animation data. */
    u32 map = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_SeasideArea_LoadBGAnim(LD32(A_off_807559C + map * 4));
}

/* SeasideArea_LoadBGAnim(r10 = toolkit); r0-r3 and flags are left as LoadBGAnimData returns them */
Next SeasideArea_LoadBGAnim(void) {
    load_seaside_area_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── SeasideArea_UnkFunction_80755c4 ── */
/* Call one entry of the Seaside Area per-map handler table through its code address.
 * register form: the target comes from a jump table, so no generated wrapper covers it. */
static void call_seaside_map_handler(u32 handler_address) {
    GUEST_CALL_ADDR(handler_address);
}

/* Run the Seaside Area handler for the current map number.
 * All three handlers (nullsub_74..76) do nothing; outputs are left by the callee. */
static void run_seaside_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 handler = LD32(A_off_80755DC + map_number * 4);
    call_seaside_map_handler(handler);
}

/* SeasideArea_UnkFunction_80755c4(r10 = toolkit) */
Next SeasideArea_UnkFunction_80755c4(void) {
    run_seaside_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_74 ── */
/* Empty stub: does nothing in game terms. */
static void nullsub_74_noop(void) {
}

/* nullsub_74() -> nothing */
Next nullsub_74(void) {
    nullsub_74_noop();
    RETURN_TO_CALLER();
}

/* ── nullsub_75 ── */
/* Empty hook: the game calls this where it has nothing to do, and it returns at once. */
static void do_nothing_75(void) {
}

/* nullsub_75() */
Next nullsub_75(void) {
    do_nothing_75();
    RETURN_TO_CALLER();
}

/* ── nullsub_76 ── */
/* Empty stub: the game calls it, but it has no effect. */
static void do_nothing_nullsub_76(void) {
}

/* nullsub_76() */
Next nullsub_76(void) {
    do_nothing_nullsub_76();
    RETURN_TO_CALLER();
}

/* ── SeasideArea_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_SeasideArea_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_SeasideArea_SpawnMapObjectsForMap call_SpawnObjectsFromList_SeasideArea_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_SeasideArea_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map spawn lists for the Seaside area, indexed by map number. */
#define SEASIDE_AREA_MAP_SPAWN_LISTS  A_off_8075608

/* Spawn the map objects for the current Seaside map. The pointer table is read with
 * the raw map number, as the original does (no bounds check). All register and flag
 * outputs are those SpawnObjectsFromList leaves behind. */
void seaside_area_spawn_map_objects(u32 toolkit, u32 r5) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u8 mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 spawnList = LD32(SEASIDE_AREA_MAP_SPAWN_LISTS + (u32)mapNumber * 4);
    call_SpawnObjectsFromList_SeasideArea_SpawnMapObjectsForMap(spawnList, r5);
}

/* SeasideArea_SpawnMapObjectsForMap(r10 = toolkit, r5 passed through to the spawner) */
Next SeasideArea_SpawnMapObjectsForMap(void) {
    seaside_area_spawn_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── GreenArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_GreenArea_LoadBGAnim_result;
void green_area_load_bg_anim(u32 toolkit);
/* register form: generated wrapper: GreenArea_LoadBGAnim runs its typed function green_area_load_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_GreenArea_LoadBGAnim_result call_GreenArea_LoadBGAnim(void) {
    green_area_load_bg_anim(R10);
    return (call_GreenArea_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_GreenArea_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_GreenArea_EnterMapGroup call_initMapTilesState_803037c_GreenArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_GreenArea_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_GreenArea_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_GreenArea_EnterMapGroup call_decompressCoordEventData_8030aa4_GreenArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_GreenArea_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_GreenArea_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_GreenArea_EnterMapGroup call_camera_init_802FF4C_GreenArea_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_GreenArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_GreenArea_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_GreenArea_EnterMapGroup call_decompAndCopyMapTiles_8030472_GreenArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_GreenArea_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_GreenArea_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_GreenArea_EnterMapGroup call_initUncompSpriteState_80028d4_GreenArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_GreenArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_GreenArea_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_GreenArea_EnterMapGroup call_uncompSprite_8002906_GreenArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_GreenArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_GreenArea_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_GreenArea_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_GreenArea_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_GreenArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_GreenArea_SpawnMapObjectsForMap_result;
void spawn_green_area_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: GreenArea_SpawnMapObjectsForMap runs its typed function spawn_green_area_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_GreenArea_SpawnMapObjectsForMap_result call_GreenArea_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_green_area_map_objects(R10, R5);
    return (call_GreenArea_SpawnMapObjectsForMap_result){ R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GreenArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Set up a Green Area map on entry: remember its warp data, load its graphics,
 * collision/event data, camera, sprites, text and map objects, then start any
 * cutscene that should play after jacking in.
 * game_state is re-read from each callee that hands r5 back, as the original does. */
static void green_area_enter_map_group(u32 game_state, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* per-map warp data table */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_off_8077618 + map_number * 4));

    game_state = call_GreenArea_LoadBGAnim().r5;

    u32 map_group = LD8(game_state + oGameState_MapGroup);
    map_number = LD8(game_state + oGameState_MapNumber);
    game_state = call_initMapTilesState_803037c_GreenArea_EnterMapGroup(map_group, map_number).r5;

    map_group = LD8(game_state + oGameState_MapGroup);
    map_number = LD8(game_state + oGameState_MapNumber);
    game_state = call_decompressCoordEventData_8030aa4_GreenArea_EnterMapGroup(map_group, map_number).r5;

    u32 player_x = LD32(game_state + oGameState_PlayerX);
    u32 player_y = LD32(game_state + oGameState_PlayerY);
    u32 player_z = LD32(game_state + oGameState_PlayerZ);
    map_group = LD8(game_state + oGameState_MapGroup);
    map_number = LD8(game_state + oGameState_MapNumber);
    game_state = call_camera_init_802FF4C_GreenArea_EnterMapGroup(player_x, player_y, player_z,
                                          map_group, map_number).r5;

    game_state = call_decompAndCopyMapTiles_8030472_GreenArea_EnterMapGroup().r5;

    /* map sprites: state buffer, then this map's sprite load list */
    game_state = call_initUncompSpriteState_80028d4_GreenArea_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev).r5;
    map_number = LD8(game_state + oGameState_MapNumber);
    game_state = call_uncompSprite_8002906_GreenArea_EnterMapGroup(LD32(A_off_8077D64 + map_number * 4)).r5;

    game_state = call_chatbox_uncompMapTextArchives_803FD08_GreenArea_EnterMapGroup().r5;
    call_GreenArea_SpawnMapObjectsForMap(game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GreenArea_EnterMapGroup();
}

/* GreenArea_EnterMapGroup(r5 = game state, r10 = toolkit)
 * r8-r12 are left as the callees set them; r4-r7 are restored. */
Next GreenArea_EnterMapGroup(void) {
    u32 game_state = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    green_area_enter_map_group(game_state, R10);
    R4 = saved_r4;
    R5 = game_state;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── GreenArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_GreenArea_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_GreenArea_LoadGFXAnims call_LoadGFXAnims_GreenArea_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_GreenArea_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the animated tile graphics for one Green Area map.
 * The table at off_8077D9C holds one animation script list per map
 * (each list ends with 0xFFFFFFFF); LoadGFXAnims starts every script in it. */
static void green_area_load_gfx_anims(u32 map_index) {
    u32 table_offset = map_index * 4;
    u32 anim_script_list = LD32(A_off_8077D9C + table_offset);
    /* register form: the original passes the scaled table offset in r1 to
     * LoadGFXAnims, which leaves r1 untouched on some paths, so callers see
     * it as this function's r1 result; the generated wrapper only sets r0. */
    R1 = table_offset;
    call_LoadGFXAnims_GreenArea_LoadGFXAnims(anim_script_list);
}

/* GreenArea_LoadGFXAnims(r1 = map index within the area) */
Next GreenArea_LoadGFXAnims(void) {
    green_area_load_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── GreenArea_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_GreenArea_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_GreenArea_LoadBGAnim call_SetBGScrollCallbacks_GreenArea_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_GreenArea_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_GreenArea_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_GreenArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_GreenArea_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_GreenArea_LoadBGAnim call_LoadBGAnimData_GreenArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_GreenArea_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of one per-map scroll setup entry: three scroll callbacks and the LCD control bits. */
#define GREEN_AREA_SCROLL_ENTRY_SIZE 0x10

/* Set up a Green Area map's background: install its BG scroll callbacks,
 * turn on its extra LCD control bits and start its background tile animation. */
void green_area_load_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 scroll_setup = A_off_8077E18 +
        LD8(game_state + oGameState_MapNumber) * GREEN_AREA_SCROLL_ENTRY_SIZE;

    call_SetBGScrollCallbacks_GreenArea_LoadBGAnim(LD32(scroll_setup),
                              LD32(scroll_setup + 4),
                              LD32(scroll_setup + 8));

    u32 lcd_control = call_GetRenderInfoLCDControl_GreenArea_LoadBGAnim();
    call_SetRenderInfoLCDControl_GreenArea_LoadBGAnim(lcd_control | LD32(scroll_setup + 0xC));

    /* The map number is read again to pick the map's animation list. */
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_GreenArea_LoadBGAnim(LD32(A_off_8077E3C + map_number * 4));
}

/* GreenArea_LoadBGAnim(r10 = toolkit). r0-r3 and the flags are left as LoadBGAnimData sets them. */
Next GreenArea_LoadBGAnim(void) {
    green_area_load_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── GreenArea_UnkFunction_8077e60 ── */
/* Call one Green Area map handler through its code address.
 * The original pushes r4-r7 around the call and pops them afterwards,
 * so whatever the handler does to them is undone here as well. */
static void call_green_area_map_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    GUEST_CALL_ADDR(handler);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the per-map handler for the current Green Area map:
 * the table at off_8077E78 holds one handler per map number. */
static void run_green_area_map_handler(u32 toolkit) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 handler = LD32(A_off_8077E78 + mapNumber * 4);
    call_green_area_map_handler(handler);
}

/* GreenArea_UnkFunction_8077e60(r10 = toolkit) */
Next GreenArea_UnkFunction_8077e60(void) {
    run_green_area_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_77 ── */
/* Placeholder routine that does nothing (an empty slot in the game code). */
static void do_nothing_nullsub_77(void) {
}

/* nullsub_77() */
Next nullsub_77(void) {
    do_nothing_nullsub_77();
    RETURN_TO_CALLER();
}

/* ── nullsub_78 ── */
/* nullsub_78: an empty handler that does nothing and returns straight away.
 * It fills a slot in a callback table where no action is needed. */
static void do_nothing_nullsub_78(void) {
}

/* nullsub_78() -> nothing */
Next nullsub_78(void) {
    do_nothing_nullsub_78();
    RETURN_TO_CALLER();
}

/* ── GreenArea_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_GreenArea_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_GreenArea_SpawnMapObjectsForMap call_SpawnObjectsFromList_GreenArea_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_GreenArea_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects of the current Green Area map, using the spawn list
 * that pt_8077E9C holds for this map number. r5 is handed on to the spawner. */
void spawn_green_area_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_pt_8077E9C + map_number * 4);

    call_SpawnObjectsFromList_GreenArea_SpawnMapObjectsForMap(spawn_list, r5);
}

/* GreenArea_SpawnMapObjectsForMap(r10 = toolkit, r5) */
Next GreenArea_SpawnMapObjectsForMap(void) {
    spawn_green_area_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── Underground_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_Underground_LoadBGAnim_result;
/* register form: generated wrapper: Underground_LoadBGAnim has no typed C interface yet */
static inline call_Underground_LoadBGAnim_result call_Underground_LoadBGAnim(void) {
    GUEST_CALL(Underground_LoadBGAnim);
    return (call_Underground_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_Underground_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_Underground_EnterMapGroup call_initMapTilesState_803037c_Underground_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_Underground_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_Underground_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_Underground_EnterMapGroup call_decompressCoordEventData_8030aa4_Underground_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_Underground_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_Underground_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_Underground_EnterMapGroup call_camera_init_802FF4C_Underground_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_Underground_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_Underground_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_Underground_EnterMapGroup call_decompAndCopyMapTiles_8030472_Underground_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_Underground_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_Underground_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_Underground_EnterMapGroup call_initUncompSpriteState_80028d4_Underground_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_Underground_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_Underground_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_Underground_EnterMapGroup call_uncompSprite_8002906_Underground_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_Underground_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_Underground_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_Underground_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_Underground_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_Underground_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_Underground_SpawnMapObjectsForMap_result;
void spawn_underground_map_objects(u32 toolkit, u32 r5_context);
/* register form: generated wrapper: Underground_SpawnMapObjectsForMap runs its typed function spawn_underground_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_Underground_SpawnMapObjectsForMap_result call_Underground_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_underground_map_objects(R10, R5);
    return (call_Underground_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Underground_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Load everything for the map named in the game state: warp data, background
 * animation, tiles, coordinate events, camera, sprites, text and map objects. */
static void enter_underground_map_group(u32 gameState, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    /* Warp data table, indexed by map number */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_off_80790A4 + mapNumber * 4));

    call_Underground_LoadBGAnim();

    call_initMapTilesState_803037c_Underground_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                   LD8(gameState + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_Underground_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                          LD8(gameState + oGameState_MapNumber));

    /* Place the camera on the player */
    call_camera_init_802FF4C_Underground_EnterMapGroup(LD32(gameState + oGameState_PlayerX),
                             LD32(gameState + oGameState_PlayerY),
                             LD32(gameState + oGameState_PlayerZ),
                             LD8(gameState + oGameState_MapGroup),
                             LD8(gameState + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_Underground_EnterMapGroup();

    /* Reset the uncompressed sprite buffer (0x02037800), then load this map's sprites */
    call_initUncompSpriteState_80028d4_Underground_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906_Underground_EnterMapGroup(LD32(A_off_8079380 + mapNumber * 4));

    call_chatbox_uncompMapTextArchives_803FD08_Underground_EnterMapGroup();
    call_Underground_SpawnMapObjectsForMap(gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Underground_EnterMapGroup();
}

/* Underground_EnterMapGroup(r5 = game state, r10 = toolkit)
 * r4-r7 come back as they were on entry; r8-r12 are left as the callees set them. */
Next Underground_EnterMapGroup(void) {
    u32 gameState = R5, savedR4 = R4, savedR6 = R6, savedR7 = R7;
    enter_underground_map_group(gameState, R10);
    R5 = gameState;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── Underground_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_Underground_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_Underground_LoadGFXAnims call_LoadGFXAnims_Underground_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_Underground_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background/tile graphics animations for an Underground map.
 * `map` picks that map's GFX animation script list from the table. */
static void load_underground_gfx_anims(u32 map) {
    u32 anim_script_list = LD32(A_off_80793AC + map * 4);

    call_LoadGFXAnims_Underground_LoadGFXAnims(anim_script_list);
}

/* Underground_LoadGFXAnims(r1 = map index) */
Next Underground_LoadGFXAnims(void) {
    u32 map = R1;

    /* r1 holds the table offset going into LoadGFXAnims, and callers see it
     * if LoadGFXAnims leaves r1 alone. */
    R1 = map * 4;
    load_underground_gfx_anims(map);
    RETURN_TO_CALLER();
}

/* ── Underground_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_Underground_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_Underground_LoadBGAnim call_SetBGScrollCallbacks_Underground_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_Underground_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_Underground_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_Underground_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_Underground_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_Underground_LoadBGAnim call_LoadBGAnimData_Underground_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_Underground_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map background settings: three scroll callbacks, then extra LCD control bits */
enum {
    UNDERGROUND_BG_ENTRY_SIZE = 0x10,
    UNDERGROUND_BG_LCD_BITS = 0xC,
};

/* Set up the background of the current Underground map: install its scroll
 * callbacks, enable its LCD control bits and load its BG tile animation. */
static void load_underground_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 bg_entry = A_off_8079420
                 + LD8(game_state + oGameState_MapNumber) * UNDERGROUND_BG_ENTRY_SIZE;

    call_SetBGScrollCallbacks_Underground_LoadBGAnim(LD32(bg_entry), LD32(bg_entry + 4), LD32(bg_entry + 8));

    u32 lcd_control = call_GetRenderInfoLCDControl_Underground_LoadBGAnim();
    call_SetRenderInfoLCDControl_Underground_LoadBGAnim(lcd_control | LD32(bg_entry + UNDERGROUND_BG_LCD_BITS));

    u32 map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_Underground_LoadBGAnim(LD32(A_off_8079444 + map_number * 4));
}

Next Underground_LoadBGAnim(void) {
    /* SetBGScrollCallbacks changes r4, which this function must preserve.
     * r0-r3 and the flags are left as LoadBGAnimData returns them. */
    u32 saved_r4 = R4;
    load_underground_bg_anim(R10);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── Underground_UnkFunction_8079468 ── */
/* Call a map handler through its code address (Thumb bit included). */
static void call_underground_map_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Run the Underground handler for the current map.
 * Both table entries are currently empty stubs. */
static void run_underground_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 handler = LD32(A_off_8079480 + map_number * 4);

    call_underground_map_handler(handler);
}

/* Underground_UnkFunction_8079468(r10 = toolkit); r4-r7 are preserved across the handler. */
Next Underground_UnkFunction_8079468(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_underground_map_handler(R10);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_79 ── */
/* Empty stub: does nothing in the game. */
static void do_nothing_79(void) {
}

/* nullsub_79() */
Next nullsub_79(void) {
    do_nothing_79();
    RETURN_TO_CALLER();
}

/* ── nullsub_80 ── */
/* Empty stub: does nothing. */
static void do_nothing_nullsub_80(void) {
}

/* nullsub_80() */
Next nullsub_80(void) {
    do_nothing_nullsub_80();
    RETURN_TO_CALLER();
}

/* ── Underground_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_Underground_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_Underground_SpawnMapObjectsForMap call_SpawnObjectsFromList_Underground_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_Underground_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the overworld map objects listed for the current map of the Underground area.
 * The per-map pointer table holds one spawn list for each map number.
 * `r5_context` is not used here; it is handed on to the spawner as it arrived. */
void spawn_underground_map_objects(u32 toolkit, u32 r5_context) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_pt_80794A4 + map_number * 4);

    call_SpawnObjectsFromList_Underground_SpawnMapObjectsForMap(spawn_list, r5_context);
}

/* Underground_SpawnMapObjectsForMap(r5 = passed through, r10 = toolkit)
 * Output registers and flags are those SpawnObjectsFromList leaves behind. */
Next Underground_SpawnMapObjectsForMap(void) {
    spawn_underground_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_SkyACDCArea_LoadBGAnim_result;
void skyacdc_area_load_bg_anim(u32 toolkit);
/* register form: generated wrapper: SkyACDCArea_LoadBGAnim runs its typed function skyacdc_area_load_bg_anim directly (the adapter's statements, no GUEST_CALL) */
static inline call_SkyACDCArea_LoadBGAnim_result call_SkyACDCArea_LoadBGAnim(void) {
    skyacdc_area_load_bg_anim(R10);
    return (call_SkyACDCArea_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_SkyACDCArea_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_SkyACDCArea_EnterMapGroup call_initMapTilesState_803037c_SkyACDCArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_SkyACDCArea_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_SkyACDCArea_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_SkyACDCArea_EnterMapGroup call_decompressCoordEventData_8030aa4_SkyACDCArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_SkyACDCArea_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_SkyACDCArea_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_SkyACDCArea_EnterMapGroup call_camera_init_802FF4C_SkyACDCArea_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_SkyACDCArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_SkyACDCArea_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_SkyACDCArea_EnterMapGroup call_decompAndCopyMapTiles_8030472_SkyACDCArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_SkyACDCArea_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_SkyACDCArea_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_SkyACDCArea_EnterMapGroup call_initUncompSpriteState_80028d4_SkyACDCArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_SkyACDCArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_SkyACDCArea_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_SkyACDCArea_EnterMapGroup call_uncompSprite_8002906_SkyACDCArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_SkyACDCArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_SkyACDCArea_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_SkyACDCArea_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_SkyACDCArea_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_SkyACDCArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_SkyACDCArea_SpawnMapObjectsForMap_result;
void sky_acdc_spawn_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: SkyACDCArea_SpawnMapObjectsForMap runs its typed function sky_acdc_spawn_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_SkyACDCArea_SpawnMapObjectsForMap_result call_SkyACDCArea_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    sky_acdc_spawn_map_objects(R10, R5);
    return (call_SkyACDCArea_SpawnMapObjectsForMap_result){ R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SkyACDCArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Enter a map of the Sky / ACDC area group: set the warp table, load the BG
 * animation, map tiles, coordinate events, camera, sprites, text archives and
 * map objects, then start any jack-in cutscene for this map. */
static void sky_acdc_area_enter_map_group(u32 gameState, u32 toolkit) {
    u32 mapGroup;
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    /* Point the warp state at this map's warp data */
    u32 warpState = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    ST32(warpState + oWarp2011bb0_WarpDataPtr, LD32(A_off_8079F74 + mapNumber * 4));

    call_SkyACDCArea_LoadBGAnim();

    mapGroup  = LD8(gameState + oGameState_MapGroup);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_initMapTilesState_803037c_SkyACDCArea_EnterMapGroup(mapGroup, mapNumber);

    mapGroup  = LD8(gameState + oGameState_MapGroup);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_decompressCoordEventData_8030aa4_SkyACDCArea_EnterMapGroup(mapGroup, mapNumber);

    /* Center the camera on the player */
    {
        u32 playerX = LD32(gameState + oGameState_PlayerX);
        u32 playerY = LD32(gameState + oGameState_PlayerY);
        u32 playerZ = LD32(gameState + oGameState_PlayerZ);
        mapGroup  = LD8(gameState + oGameState_MapGroup);
        mapNumber = LD8(gameState + oGameState_MapNumber);
        call_camera_init_802FF4C_SkyACDCArea_EnterMapGroup(playerX, playerY, playerZ, mapGroup, mapNumber);
    }

    call_decompAndCopyMapTiles_8030472_SkyACDCArea_EnterMapGroup();

    /* Load this map's sprite set */
    call_initUncompSpriteState_80028d4_SkyACDCArea_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906_SkyACDCArea_EnterMapGroup(LD32(A_off_807A944 + mapNumber * 4));

    call_chatbox_uncompMapTextArchives_803FD08_SkyACDCArea_EnterMapGroup();
    call_SkyACDCArea_SpawnMapObjectsForMap(gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SkyACDCArea_EnterMapGroup();
}

/* SkyACDCArea_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next SkyACDCArea_EnterMapGroup(void) {
    u32 savedR4 = R4;   /* the original pushes/pops r4; camera_init's argument overwrites it */
    sky_acdc_area_enter_map_group(R5, R10);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_SkyACDCArea_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_SkyACDCArea_LoadGFXAnims call_LoadGFXAnims_SkyACDCArea_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_SkyACDCArea_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background tile animations for a Sky/ACDC area map.
 * `list_offset` is the byte offset (map index * 4) into the area's table of
 * 0xFFFFFFFF-terminated GFX anim script lists.
 * The registers callers read afterwards are the ones LoadGFXAnims leaves behind. */
static void load_sky_acdc_gfx_anims(u32 list_offset) {
    u32 anim_list = LD32(A_off_807A988 + list_offset);

    call_LoadGFXAnims_SkyACDCArea_LoadGFXAnims(anim_list);
}

/* SkyACDCArea_LoadGFXAnims(r1 = map index within the area) */
Next SkyACDCArea_LoadGFXAnims(void) {
    R1 = R1 << 2;   /* callers see the table offset in r1 unless LoadGFXAnims changes it */
    load_sky_acdc_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_SkyACDCArea_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_SkyACDCArea_LoadBGAnim call_SetBGScrollCallbacks_SkyACDCArea_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_SkyACDCArea_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_SkyACDCArea_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_SkyACDCArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_SkyACDCArea_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_SkyACDCArea_LoadBGAnim call_LoadBGAnimData_SkyACDCArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_SkyACDCArea_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-map tables for the Sky/ACDC areas, indexed by the current map number. */
#define SKYACDC_SCROLL_ENTRY_SIZE 16   /* { scroll cb 0, scroll cb 1, scroll cb 2, LCD control bits } */

/* Set up the BG scroll callbacks and LCD control bits for the current map,
 * then load its BG animation data. */
void skyacdc_area_load_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    /* Scroll callbacks and extra LCD control bits for this map */
    u32 entry = A_off_807AA34 + map_number * SKYACDC_SCROLL_ENTRY_SIZE;
    call_SetBGScrollCallbacks_SkyACDCArea_LoadBGAnim(LD32(entry), LD32(entry + 4), LD32(entry + 8));

    u32 lcd_control = call_GetRenderInfoLCDControl_SkyACDCArea_LoadBGAnim();
    call_SetRenderInfoLCDControl_SkyACDCArea_LoadBGAnim(lcd_control | LD32(entry + 0xC));

    /* BG animation data for this map; registers and flags are left as it leaves them */
    map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_SkyACDCArea_LoadBGAnim(LD32(A_off_807AA68 + map_number * 4));
}

/* SkyACDCArea_LoadBGAnim(r10 = toolkit) -> r0-r3 and flags as left by LoadBGAnimData */
Next SkyACDCArea_LoadBGAnim(void) {
    skyacdc_area_load_bg_anim(R10);
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_UnkFunction_807aaac ── */
/* register form: the map routine is reached through a code address (`mov lr, pc; bx r7`), and
 * the original pushes/pops r4-r7 around it, so they are saved and restored here. */
static void call_map_routine(u32 address) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    GUEST_CALL_ADDR(address);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the Sky ACDC Area routine for the current map, chosen from a table indexed by map number.
 * All three entries are empty stubs. */
static void run_sky_acdc_area_map_routine(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    call_map_routine(LD32(A_off_807AAC4 + map_number * 4));
}

/* SkyACDCArea_UnkFunction_807aaac(r10 = toolkit) */
Next SkyACDCArea_UnkFunction_807aaac(void) {
    run_sky_acdc_area_map_routine(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_81 ── */
/* Empty placeholder routine of the game: it has no effect and returns at once. */
static void nullsub_81_body(void) {
}

/* nullsub_81() -> nothing */
Next nullsub_81(void) {
    nullsub_81_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_82 ── */
/* Intentionally does nothing: an empty stub in the original game. */
static void do_nothing_nullsub_82(void) {
}

/* nullsub_82() */
Next nullsub_82(void) {
    do_nothing_nullsub_82();
    RETURN_TO_CALLER();
}

/* ── nullsub_83 ── */
/* An empty stub in the original game: it has no effect. */
static void do_nothing_nullsub_83(void) {
}

/* nullsub_83() */
Next nullsub_83(void) {
    do_nothing_nullsub_83();
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_SkyACDCArea_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_SkyACDCArea_SpawnMapObjectsForMap call_SpawnObjectsFromList_SkyACDCArea_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_SkyACDCArea_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn lists of the Sky/ACDC area, one per map number. */
#define SKY_ACDC_SPAWN_LISTS  A_pt_807AAF0

/* Spawn the map objects of the current Sky/ACDC area map.
 * Picks this map's spawn list from the table and hands it to SpawnObjectsFromList. */
void sky_acdc_spawn_map_objects(u32 toolkit, u32 r5) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 spawnList = LD32(SKY_ACDC_SPAWN_LISTS + mapNumber * 4);
    call_SpawnObjectsFromList_SkyACDCArea_SpawnMapObjectsForMap(spawnList, r5);
}

/* SkyACDCArea_SpawnMapObjectsForMap(r5, r10 = toolkit) */
Next SkyACDCArea_SpawnMapObjectsForMap(void) {
    sky_acdc_spawn_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── Undernet_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_Undernet_LoadBGAnim_result;
/* register form: generated wrapper: Undernet_LoadBGAnim has no typed C interface yet */
static inline call_Undernet_LoadBGAnim_result call_Undernet_LoadBGAnim(void) {
    GUEST_CALL(Undernet_LoadBGAnim);
    return (call_Undernet_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_Undernet_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_Undernet_EnterMapGroup call_initMapTilesState_803037c_Undernet_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_Undernet_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_Undernet_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_Undernet_EnterMapGroup call_decompressCoordEventData_8030aa4_Undernet_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_Undernet_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_Undernet_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_Undernet_EnterMapGroup call_camera_init_802FF4C_Undernet_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_Undernet_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_Undernet_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_Undernet_EnterMapGroup call_decompAndCopyMapTiles_8030472_Undernet_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_Undernet_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_Undernet_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_Undernet_EnterMapGroup call_initUncompSpriteState_80028d4_Undernet_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_Undernet_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_Undernet_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_Undernet_EnterMapGroup call_uncompSprite_8002906_Undernet_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_Undernet_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_Undernet_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_Undernet_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_Undernet_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_Undernet_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_Undernet_SpawnMapObjectsForMap_result;
void undernet_spawn_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: Undernet_SpawnMapObjectsForMap runs its typed function undernet_spawn_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_Undernet_SpawnMapObjectsForMap_result call_Undernet_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    undernet_spawn_map_objects(R10, R5);
    return (call_Undernet_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Undernet_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Set up an Undernet map on entry: warp data, BG animation, map tiles and coord events,
 * camera, map sprites, text archives, map objects and any post-jack-in cutscene. */
static void undernet_enter_map_group(u32 gameState, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 warpData = LD32(A_off_807C82C + LD8(gameState + oGameState_MapNumber) * 4);
    ST32(warp + oWarp2011bb0_WarpDataPtr, warpData);

    call_Undernet_LoadBGAnim();

    u32 mapGroup = LD8(gameState + oGameState_MapGroup);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);
    call_initMapTilesState_803037c_Undernet_EnterMapGroup(mapGroup, mapNumber);

    mapGroup = LD8(gameState + oGameState_MapGroup);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_decompressCoordEventData_8030aa4_Undernet_EnterMapGroup(mapGroup, mapNumber);

    /* centre the camera on the player */
    u32 playerX = LD32(gameState + oGameState_PlayerX);
    u32 playerY = LD32(gameState + oGameState_PlayerY);
    u32 playerZ = LD32(gameState + oGameState_PlayerZ);
    mapGroup = LD8(gameState + oGameState_MapGroup);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_camera_init_802FF4C_Undernet_EnterMapGroup(playerX, playerY, playerZ, mapGroup, mapNumber);

    call_decompAndCopyMapTiles_8030472_Undernet_EnterMapGroup();

    /* load this map's list of sprites */
    call_initUncompSpriteState_80028d4_Undernet_EnterMapGroup(A_unk_2037800);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906_Undernet_EnterMapGroup(LD32(A_off_807CE50 + mapNumber * 4));

    call_chatbox_uncompMapTextArchives_803FD08_Undernet_EnterMapGroup();
    call_Undernet_SpawnMapObjectsForMap(gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Undernet_EnterMapGroup();
}

/* Undernet_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next Undernet_EnterMapGroup(void) {
    u32 savedR4 = R4; /* the callees change r4; the caller expects it back */
    undernet_enter_map_group(R5, R10);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── Undernet_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_Undernet_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_Undernet_LoadGFXAnims call_LoadGFXAnims_Undernet_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_Undernet_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load the GFX animation scripts for one Undernet area variant.
 * off_807CEA4 is a table of four 0xFFFFFFFF-terminated lists of GFXAnimScript
 * pointers; the selected list goes to LoadGFXAnims. */
static void load_undernet_gfx_anims(u32 variant) {
    u32 table_offset = variant * 4;
    u32 anim_list = LD32(A_off_807CEA4 + table_offset);
    /* register form: the original passes the scaled table offset to LoadGFXAnims
     * in r1, which LoadGFXAnims leaves unchanged on some paths and callers then
     * see as this function's r1; the wrapper only sets r0 */
    R1 = table_offset;
    call_LoadGFXAnims_Undernet_LoadGFXAnims(anim_list);
}

/* Undernet_LoadGFXAnims(r1 = variant); r1, r2, r4..r12 are left as LoadGFXAnims leaves them */
Next Undernet_LoadGFXAnims(void) {
    load_undernet_gfx_anims(R1);
    RETURN_TO_CALLER();
}

/* ── Undernet_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_Undernet_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_Undernet_LoadBGAnim call_SetBGScrollCallbacks_Undernet_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_Undernet_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_Undernet_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_Undernet_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_Undernet_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_Undernet_LoadBGAnim call_LoadBGAnimData_Undernet_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_Undernet_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bytes per map in the scroll-callback table: three callbacks and the LCD control bits. */
#define SCROLL_ENTRY_SIZE_Undernet_LoadBGAnim 0x10

/* Set up the animated background of the current Undernet map: install its BG
 * scroll callbacks, enable its extra LCD control bits and load its BG animations. */
static void load_undernet_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 scroll_entry = A_off_807CF5C
                     + LD8(game_state + oGameState_MapNumber) * SCROLL_ENTRY_SIZE_Undernet_LoadBGAnim;

    call_SetBGScrollCallbacks_Undernet_LoadBGAnim(LD32(scroll_entry),
                              LD32(scroll_entry + 4),
                              LD32(scroll_entry + 8));

    u32 lcd_control = call_GetRenderInfoLCDControl_Undernet_LoadBGAnim();
    call_SetRenderInfoLCDControl_Undernet_LoadBGAnim(lcd_control | LD32(scroll_entry + 0xC));

    /* One BG animation list pointer per map. */
    u32 map = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_Undernet_LoadBGAnim(LD32(A_off_807CFA0 + map * 4));
}

Next Undernet_LoadBGAnim(void) {
    u32 saved_r4 = R4;              /* SetBGScrollCallbacks overwrites r4 */
    load_undernet_bg_anim(R10);     /* r0-r3 and flags are LoadBGAnimData's */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── Undernet_UnkFunction_807cfcc ── */
/* Number of per-map handlers in the Undernet table at off_807CFE4. */
#define UNDERNET_MAP_HANDLER_COUNT 4

/* Call one per-map Undernet handler through its code address
 * (the original's `mov lr, pc; bx r7`).
 * register form: the original pushes r4-r7 before the indirect call and pops
 * them after it, so whatever the handler does to them is undone here too. */
static void call_undernet_map_handler(u32 handler) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the Undernet handler for the current map: look up the map number in the
 * game state and call the handler from the table (all are nullsubs in BN6F).
 * Registers r1-r3 and r8-r11 are left as the handler leaves them. */
static void run_undernet_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 handler    = LD32(A_off_807CFE4 + map_number * 4);
    call_undernet_map_handler(handler);
}

/* Undernet_UnkFunction_807cfcc(r10 = toolkit) */
Next Undernet_UnkFunction_807cfcc(void) {
    run_undernet_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_84 ── */
/* Empty hook: does nothing. */
static void do_nothing_nullsub_84(void) {
}

/* nullsub_84() */
Next nullsub_84(void) {
    do_nothing_nullsub_84();
    RETURN_TO_CALLER();
}

/* ── nullsub_85 ── */
/* Empty routine: does nothing in game terms. */
static void do_nothing_85(void) {
}

/* nullsub_85() */
Next nullsub_85(void) {
    do_nothing_85();
    RETURN_TO_CALLER();
}

/* ── nullsub_86 ── */
/* Intentionally does nothing: a placeholder routine in the original game. */
static void do_nothing_nullsub_86(void) {
}

/* nullsub_86() */
Next nullsub_86(void) {
    do_nothing_nullsub_86();
    RETURN_TO_CALLER();
}

/* ── Undernet_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_Undernet_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_Undernet_SpawnMapObjectsForMap call_SpawnObjectsFromList_Undernet_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_Undernet_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Table of per-map spawn lists for the Undernet maps (one pointer per map number). */
#define UNDERNET_SPAWN_LIST_TABLE A_pt_807D014

/* Spawn the map objects of the current Undernet map: look up the spawn list
 * for the map number in the game state and hand it to SpawnObjectsFromList.
 * The callee's registers and flags are the function's results, left in place
 * by the wrapper's call. */
void undernet_spawn_map_objects(u32 toolkit, u32 r5) {
    u32 gameState = LD32(toolkit + oToolkit_GameStatePtr);
    u8 mapNumber = LD8(gameState + oGameState_MapNumber);
    u32 spawnList = LD32(UNDERNET_SPAWN_LIST_TABLE + mapNumber * 4);

    call_SpawnObjectsFromList_Undernet_SpawnMapObjectsForMap(spawnList, r5);
}

/* Undernet_SpawnMapObjectsForMap(r5, r10 = toolkit) -> registers/flags of SpawnObjectsFromList */
Next Undernet_SpawnMapObjectsForMap(void) {
    undernet_spawn_map_objects(R10, R5);
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_GraveyardImmortalArea_LoadBGAnim_result;
/* register form: generated wrapper: GraveyardImmortalArea_LoadBGAnim has no typed C interface yet */
static inline call_GraveyardImmortalArea_LoadBGAnim_result call_GraveyardImmortalArea_LoadBGAnim(void) {
    GUEST_CALL(GraveyardImmortalArea_LoadBGAnim);
    return (call_GraveyardImmortalArea_LoadBGAnim_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r8, r9, r12; } call_initMapTilesState_803037c_result_GraveyardImmortalArea_EnterMapGroup;
void init_map_tiles_state(u32 map_group, u32 map_number);
/* register form: generated wrapper: initMapTilesState_803037c runs its typed function init_map_tiles_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initMapTilesState_803037c_result_GraveyardImmortalArea_EnterMapGroup call_initMapTilesState_803037c_GraveyardImmortalArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    init_map_tiles_state(R0, R1);
    return (call_initMapTilesState_803037c_result_GraveyardImmortalArea_EnterMapGroup){ R5, R8, R9, R12 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r12; } call_decompressCoordEventData_8030aa4_result_GraveyardImmortalArea_EnterMapGroup;
/* register form: generated wrapper: decompressCoordEventData_8030aa4 has no typed C interface yet */
static inline call_decompressCoordEventData_8030aa4_result_GraveyardImmortalArea_EnterMapGroup call_decompressCoordEventData_8030aa4_GraveyardImmortalArea_EnterMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(decompressCoordEventData_8030aa4);
    return (call_decompressCoordEventData_8030aa4_result_GraveyardImmortalArea_EnterMapGroup){ R5, R6, R7, R8, R9, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_camera_init_802FF4C_result_GraveyardImmortalArea_EnterMapGroup;
/* register form: generated wrapper: camera_init_802FF4C has no typed C interface yet */
static inline call_camera_init_802FF4C_result_GraveyardImmortalArea_EnterMapGroup call_camera_init_802FF4C_GraveyardImmortalArea_EnterMapGroup(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(camera_init_802FF4C);
    return (call_camera_init_802FF4C_result_GraveyardImmortalArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_decompAndCopyMapTiles_8030472_result_GraveyardImmortalArea_EnterMapGroup;
void decomp_and_copy_map_tiles(void);
/* register form: generated wrapper: decompAndCopyMapTiles_8030472 runs its typed function decomp_and_copy_map_tiles directly (the adapter's statements, no GUEST_CALL) */
static inline call_decompAndCopyMapTiles_8030472_result_GraveyardImmortalArea_EnterMapGroup call_decompAndCopyMapTiles_8030472_GraveyardImmortalArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
    return (call_decompAndCopyMapTiles_8030472_result_GraveyardImmortalArea_EnterMapGroup){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_initUncompSpriteState_80028d4_result_GraveyardImmortalArea_EnterMapGroup;
void init_uncomp_sprite_state(u32 slot_value);
/* register form: generated wrapper: initUncompSpriteState_80028d4 runs its typed function init_uncomp_sprite_state directly (the adapter's statements, no GUEST_CALL) */
static inline call_initUncompSpriteState_80028d4_result_GraveyardImmortalArea_EnterMapGroup call_initUncompSpriteState_80028d4_GraveyardImmortalArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    init_uncomp_sprite_state(R0);
    return (call_initUncompSpriteState_80028d4_result_GraveyardImmortalArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; } call_uncompSprite_8002906_result_GraveyardImmortalArea_EnterMapGroup;
/* register form: generated wrapper: uncompSprite_8002906 has no typed C interface yet */
static inline call_uncompSprite_8002906_result_GraveyardImmortalArea_EnterMapGroup call_uncompSprite_8002906_GraveyardImmortalArea_EnterMapGroup(u32 r0) {
    R0 = r0;
    GUEST_CALL(uncompSprite_8002906);
    return (call_uncompSprite_8002906_result_GraveyardImmortalArea_EnterMapGroup){ R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r5; } call_chatbox_uncompMapTextArchives_803FD08_result_GraveyardImmortalArea_EnterMapGroup;
/* register form: generated wrapper: chatbox_uncompMapTextArchives_803FD08 has no typed C interface yet */
static inline call_chatbox_uncompMapTextArchives_803FD08_result_GraveyardImmortalArea_EnterMapGroup call_chatbox_uncompMapTextArchives_803FD08_GraveyardImmortalArea_EnterMapGroup(void) {
    GUEST_CALL(chatbox_uncompMapTextArchives_803FD08);
    return (call_chatbox_uncompMapTextArchives_803FD08_result_GraveyardImmortalArea_EnterMapGroup){ R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_GraveyardImmortalArea_SpawnMapObjectsForMap_result;
void spawn_graveyard_map_objects(u32 toolkit, u32 r5);
/* register form: generated wrapper: GraveyardImmortalArea_SpawnMapObjectsForMap runs its typed function spawn_graveyard_map_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_GraveyardImmortalArea_SpawnMapObjectsForMap_result call_GraveyardImmortalArea_SpawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    spawn_graveyard_map_objects(R10, R5);
    return (call_GraveyardImmortalArea_SpawnMapObjectsForMap_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void try_start_cutscene_on_map_enter_after_jack_in(u32 toolkit);
/* register form: generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 runs its typed function try_start_cutscene_on_map_enter_after_jack_in directly (the adapter's statements, no GUEST_CALL) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GraveyardImmortalArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in(R10);
}

/* Set up everything for entering a map of the Graveyard / Immortal Area map group:
 * warp data, background animation, tiles, coordinate events, camera, sprites,
 * text archives, map objects, and any cutscene that starts on entry. */
static void enter_graveyard_immortal_area(u32 gameState, u32 toolkit) {
    u32 warp = LD32(toolkit + oToolkit_Warp2011bb0_Ptr);
    u32 mapNumber = LD8(gameState + oGameState_MapNumber);

    /* per-map warp data table */
    ST32(warp + oWarp2011bb0_WarpDataPtr, LD32(A_off_807EA6C + mapNumber * 4));

    call_GraveyardImmortalArea_LoadBGAnim();

    call_initMapTilesState_803037c_GraveyardImmortalArea_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                   LD8(gameState + oGameState_MapNumber));
    call_decompressCoordEventData_8030aa4_GraveyardImmortalArea_EnterMapGroup(LD8(gameState + oGameState_MapGroup),
                                          LD8(gameState + oGameState_MapNumber));
    call_camera_init_802FF4C_GraveyardImmortalArea_EnterMapGroup(LD32(gameState + oGameState_PlayerX),
                             LD32(gameState + oGameState_PlayerY),
                             LD32(gameState + oGameState_PlayerZ),
                             LD8(gameState + oGameState_MapGroup),
                             LD8(gameState + oGameState_MapNumber));
    call_decompAndCopyMapTiles_8030472_GraveyardImmortalArea_EnterMapGroup();

    /* load this map's sprites */
    call_initUncompSpriteState_80028d4_GraveyardImmortalArea_EnterMapGroup(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = LD8(gameState + oGameState_MapNumber);
    call_uncompSprite_8002906_GraveyardImmortalArea_EnterMapGroup(LD32(A_off_807ED34 + mapNumber * 4));

    call_chatbox_uncompMapTextArchives_803FD08_GraveyardImmortalArea_EnterMapGroup();
    call_GraveyardImmortalArea_SpawnMapObjectsForMap(gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GraveyardImmortalArea_EnterMapGroup();
}

/* GraveyardImmortalArea_EnterMapGroup(r5 = game state, r10 = toolkit).
 * r4-r7 are preserved; r8, r9, r11 and r12 are left as the callees set them. */
Next GraveyardImmortalArea_EnterMapGroup(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    enter_graveyard_immortal_area(R5, R10);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnims_result_GraveyardImmortalArea_LoadGFXAnims;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result_GraveyardImmortalArea_LoadGFXAnims call_LoadGFXAnims_GraveyardImmortalArea_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result_GraveyardImmortalArea_LoadGFXAnims){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the background tile animations for one map of the Graveyard / Immortal Area.
 * off_807ED80 holds one pointer per map to that map's list of GFX animation scripts. */
static void load_graveyard_immortal_area_gfx_anims(u32 table_offset) {
    u32 anim_script_list = LD32(A_off_807ED80 + table_offset);

    call_LoadGFXAnims_GraveyardImmortalArea_LoadGFXAnims(anim_script_list);
}

/* GraveyardImmortalArea_LoadGFXAnims(r1 = map index within the area) */
/* register form: r1 is also an output. The original leaves the table offset (index * 4) in it
 * going into LoadGFXAnims, and it stays there if LoadGFXAnims does not overwrite r1. */
Next GraveyardImmortalArea_LoadGFXAnims(void) {
    u32 table_offset = R1 << 2;

    R1 = table_offset;
    load_graveyard_immortal_area_gfx_anims(table_offset);
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_LoadBGAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; } call_SetBGScrollCallbacks_result_GraveyardImmortalArea_LoadBGAnim;
/* register form: generated wrapper: SetBGScrollCallbacks has no typed C interface yet */
static inline call_SetBGScrollCallbacks_result_GraveyardImmortalArea_LoadBGAnim call_SetBGScrollCallbacks_GraveyardImmortalArea_LoadBGAnim(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBGScrollCallbacks);
    return (call_SetBGScrollCallbacks_result_GraveyardImmortalArea_LoadBGAnim){ R2, R3, R4 };
}

/* register form: generated wrapper: GetRenderInfoLCDControl has no typed C interface yet */
static inline u32 call_GetRenderInfoLCDControl_GraveyardImmortalArea_LoadBGAnim(void) {
    GUEST_CALL(GetRenderInfoLCDControl);
    return R0;
}

/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline void call_SetRenderInfoLCDControl_GraveyardImmortalArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_LoadBGAnimData_result_GraveyardImmortalArea_LoadBGAnim;
/* register form: generated wrapper: LoadBGAnimData has no typed C interface yet */
static inline call_LoadBGAnimData_result_GraveyardImmortalArea_LoadBGAnim call_LoadBGAnimData_GraveyardImmortalArea_LoadBGAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadBGAnimData);
    return (call_LoadBGAnimData_result_GraveyardImmortalArea_LoadBGAnim){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size of one per-map entry in the scroll table: three callbacks and the LCD control bits. */
#define SCROLL_ENTRY_SIZE_GraveyardImmortalArea_LoadBGAnim 0x10

/* Set up the animated background of the current Graveyard / Immortal Area map:
 * install its BG scroll callbacks, enable its LCD control bits and load its BG animation. */
static void load_graveyard_bg_anim(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 scroll_entry = A_off_807EE0C + LD8(game_state + oGameState_MapNumber) * SCROLL_ENTRY_SIZE_GraveyardImmortalArea_LoadBGAnim;

    call_SetBGScrollCallbacks_GraveyardImmortalArea_LoadBGAnim(LD32(scroll_entry), LD32(scroll_entry + 4), LD32(scroll_entry + 8));

    u32 lcd_control = call_GetRenderInfoLCDControl_GraveyardImmortalArea_LoadBGAnim();
    call_SetRenderInfoLCDControl_GraveyardImmortalArea_LoadBGAnim(lcd_control | LD32(scroll_entry + 0xC));

    /* The map number is read again to pick this map's animation data. */
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    call_LoadBGAnimData_GraveyardImmortalArea_LoadBGAnim(LD32(A_off_807EE40 + map_number * 4));
}

/* GraveyardImmortalArea_LoadBGAnim(r10 = toolkit)
 * r0-r3 and the flags are left as LoadBGAnimData returns them. */
Next GraveyardImmortalArea_LoadBGAnim(void) {
    u32 caller_r4 = R4; /* SetBGScrollCallbacks changes r4; the original restores it */
    load_graveyard_bg_anim(R10);
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_UnkFunction_807ee68 ── */
/* Call a map's handler through its code address.
 * register form: the original pushes r4-r7 and pops them after this indirect call,
 * so they are saved and restored around it. */
static void call_map_handler_GraveyardImmortalArea_UnkFunction_807ee68(u32 handler) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the per-map handler for the current map of the Graveyard / Immortal Area group.
 * The table is indexed by map number; all three of its entries are empty stubs. */
static void run_graveyard_immortal_area_map_handler(u32 toolkit) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);

    call_map_handler_GraveyardImmortalArea_UnkFunction_807ee68(LD32(A_off_807EE80 + map_number * 4));
}

/* GraveyardImmortalArea_UnkFunction_807ee68(r10 = toolkit) */
Next GraveyardImmortalArea_UnkFunction_807ee68(void) {
    run_graveyard_immortal_area_map_handler(R10);
    RETURN_TO_CALLER();
}

/* ── nullsub_89 ── */
/* Empty stub in the original game: does nothing. */
static void do_nothing_89(void) {
}

/* nullsub_89() */
Next nullsub_89(void) {
    do_nothing_89();
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_SpawnMapObjectsForMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_SpawnObjectsFromList_result_GraveyardImmortalArea_SpawnMapObjectsForMap;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_GraveyardImmortalArea_SpawnMapObjectsForMap call_SpawnObjectsFromList_GraveyardImmortalArea_SpawnMapObjectsForMap(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_GraveyardImmortalArea_SpawnMapObjectsForMap){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the map objects for the current Graveyard / Immortal Area map.
 * pt_807EEAC holds one MapObjectSpawnData list per map number. */
void spawn_graveyard_map_objects(u32 toolkit, u32 r5) {
    u32 game_state = LD32(toolkit + oToolkit_GameStatePtr);
    u32 map_number = LD8(game_state + oGameState_MapNumber);
    u32 spawn_list = LD32(A_pt_807EEAC + map_number * 4);

    call_SpawnObjectsFromList_GraveyardImmortalArea_SpawnMapObjectsForMap(spawn_list, r5);
}

/* GraveyardImmortalArea_SpawnMapObjectsForMap(r5, r10 = toolkit);
 * registers and flags are left as SpawnObjectsFromList leaves them. */
Next GraveyardImmortalArea_SpawnMapObjectsForMap(void) {
    spawn_graveyard_map_objects(R10, R5);
    RETURN_TO_CALLER();
}
