/*
 * overworld/maps_comps.c
 * Entry code of the maps inside computers.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── RobotControlComp_EnterMapGroup ── */
void load_robot_control_comp_bg_anim(void);
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void spawn_map_objects_for_map_RobotControlComp_SpawnMapObjectsForMap(u32 r5);
void try_start_cutscene_on_map_enter_after_jack_in(void);

/* Set up everything for the map group/number held in the game state: warp data,
 * background animation, tiles, coordinate events, camera, map sprites, text,
 * map objects, and any cutscene that starts on entering after a jack-in.
 * (uintptr_t)game_state is the same game state as an address, for the loaders and the object spawner. */
void enter_map_group(GameState *game_state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 map_number = game_state->MapNumber;

    /* Warp data table: a table of u32 entries at A_asm10, indexed by map number
     * (off_8066020 in the disassembly). */
    warp->WarpDataPtr = asm10[map_number];

    load_robot_control_comp_bg_anim();

    /* The map ids are re-read before each loader, as the original does. */
    u32 map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    init_map_tiles_state(map_group, map_number);

    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    decompress_coord_event(map_group, map_number);

    /* Place the camera on the player. */
    u32 player_x = game_state->PlayerX;
    u32 player_y = game_state->PlayerY;
    u32 player_z = game_state->PlayerZ;
    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    camera_init(player_x, player_y, player_z, map_group, map_number);

    decomp_and_copy_map_tiles();

    /* Load the sprites listed for this map number (unk_2037800 is the state buffer). */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    map_number = game_state->MapNumber;
    /* Sprite list table: a table of u32 entries at A_off_8066434, indexed by map number. */
    uncomp_sprite_list(off_8066434[map_number]);

    chatbox_uncomp_map_text_archives(game_state);
    spawn_map_objects_for_map_RobotControlComp_SpawnMapObjectsForMap((uintptr_t)game_state);
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* RobotControlComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next RobotControlComp_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_RobotControlComp_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Load the GFX animation scripts for one robot control computer:
 * look up its script table in off_8066464 (one pointer per computer)
 * and hand it to LoadGFXAnims. */
void load_robot_control_gfx_anims(u32 map_index) {
    u32 *animScripts = off_8066464[map_index];
    call_LoadGFXAnims_RobotControlComp_LoadGFXAnims(animScripts);
}

/* RobotControlComp_LoadGFXAnims(r1 = robot control computer index) */
Next RobotControlComp_LoadGFXAnims(void) {
    u32 map_index = R1;
    /* register form: the original scales r1 in place before calling LoadGFXAnims,
     * which can return without writing r1, so callers then see index * 4 in r1;
     * the LoadGFXAnims wrapper does not set r1, so it must be written here. */
    R1 = map_index << 2;
    load_robot_control_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_RobotControlComp_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the Robot Control Comp's animated background for the current map:
 * install its scroll callbacks, turn on the LCD control bits it needs and
 * load its background animation. The two extra values are handed through
 * the callback installation, and what comes back goes on to the loader. */
BGAnimLoadResult load_map_bg_anim_RobotControlComp_LoadBGAnim(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;

    /* Per-map table of scroll callbacks and LCD control flags */
    const Rec_off_80664D4 *scroll_data = &off_80664D4[game_state->MapNumber];

    BGScrollResult scroll = set_bg_scroll_callbacks(scroll_data->Callback0, scroll_data->Callback1,
                                                    scroll_data->HBlankCallback, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_RobotControlComp_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_data->LCDControlFlags);

    /* Per-map table of BG animation data addresses; the loader also takes the
     * table offset of the entry */
    u32 map = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_80664F8[map], map * sizeof(off_80664F8[0]), scroll.previous_handler,
                                            scroll.extra_a);
}

void load_robot_control_comp_bg_anim(void) {
    load_map_bg_anim_RobotControlComp_LoadBGAnim(0, 0);
}

/* RobotControlComp_LoadBGAnim(r10 = toolkit); r1-r3 are left as LoadBGAnimData leaves them */
Next RobotControlComp_LoadBGAnim(void) {
    BGAnimLoadResult result = load_map_bg_anim_RobotControlComp_LoadBGAnim(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_UnkFunction_806651c ── */
void do_nothing_nullsub_29(void);
void loader_null_callback(void);

/* Byte offsets into the robot control computer's per-map handler table. */
enum { MAP_HANDLER_EMPTY = 0, MAP_HANDLER_NULL_CALLBACK = 4 };

/* Run the robot-control handler for the current map (both entries are empty routines). */
void robot_control_run_map_handler(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableOffset = gameState->MapNumber << 2;

    switch (tableOffset) {
    case MAP_HANDLER_EMPTY:
        do_nothing_nullsub_29();
        break;
    case MAP_HANDLER_NULL_CALLBACK:
        loader_null_callback();
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* RobotControlComp_UnkFunction_806651c() */
Next RobotControlComp_UnkFunction_806651c(void) {
    robot_control_run_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_29 ── */
/* Empty subroutine: the original does nothing but return to its caller. */
void do_nothing_nullsub_29(void) {
}

/* nullsub_29() */
Next nullsub_29(void) {
    do_nothing_nullsub_29();
    RETURN_TO_CALLER();
}

/* ── nullsub_30 ── */
/* nullsub_30: an empty callback in the loader. It does nothing and returns at once. */
void loader_null_callback(void) {
}

/* nullsub_30() -> (nothing) */
Next nullsub_30(void) {
    loader_null_callback();
    RETURN_TO_CALLER();
}

/* ── RobotControlComp_SpawnMapObjectsForMap ── */

u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects listed for the current map number. */
void spawn_map_objects_for_map_RobotControlComp_SpawnMapObjectsForMap(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_8066558[map_number]; /* per-map MapObjectSpawnData list */

    spawn_objects_from_list(spawn_list, object);
}

/* RobotControlComp_SpawnMapObjectsForMap(r5) */
Next RobotControlComp_SpawnMapObjectsForMap(void) {
    spawn_map_objects_for_map_RobotControlComp_SpawnMapObjectsForMap(R5);
    /* The object spawner finishes holding the list's end marker here. */
    RETURN_TO_CALLER();
}

/* ── AquariumComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* The result structs hold registers that the callees leave behind. This caller reads none of them. */
void aquarium_comp_load_bg_anim(void);
/* generated wrapper: AquariumComp_LoadBGAnim calls its typed function aquarium_comp_load_bg_anim directly (C values, no guest registers) */
static inline void call_AquariumComp_LoadBGAnim(void) {
    aquarium_comp_load_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_AquariumComp_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_AquariumComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_AquariumComp_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_aquarium_comp_objects(u32 game_state);
/* generated wrapper: AquariumComp_SpawnMapObjectsForMap calls its typed function spawn_aquarium_comp_objects directly (C values, no guest registers) */
static inline void call_AquariumComp_SpawnMapObjectsForMap(u32 game_state) {
    spawn_aquarium_comp_objects(game_state);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Run all the setup needed when entering an Aquarium Comp map: warp data, BG
 * animation, tiles, coord events, camera, sprites, map text, map objects, and
 * any jack-in cutscene. */
void aquarium_comp_enter_map_group(GameState *state) {
    u32 map_number = state->MapNumber;

    /* Point the warp state at this map's warp data */
    Warp2011bb0 *warp_state = eToolkit.Warp2011bb0_Ptr;
    /* byte offset of this map's entry in the warp-data table, also handed to the coord-event setup */
    /* no struct: map warp-data pointer table, indexed by map number */
    WarpDataEntry *warp_data = off_80676E8[map_number];
    warp_state->WarpDataPtr = warp_data;

    call_AquariumComp_LoadBGAnim();

    call_initMapTilesState_803037c_AquariumComp_EnterMapGroup(state->MapGroup, state->MapNumber);
    decompress_coord_event(state->MapGroup, state->MapNumber);

    camera_init(state->PlayerX, state->PlayerY, state->PlayerZ, state->MapGroup, state->MapNumber);
    call_decompAndCopyMapTiles_8030472_AquariumComp_EnterMapGroup();

    /* Load this map's uncompressed sprite set */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    map_number = state->MapNumber;
    /* no struct: sprite-set pointer table, indexed by map number */
    call_uncompSprite_8002906_AquariumComp_EnterMapGroup(off_8067BC0[map_number]);

    state = chatbox_uncomp_map_text_archives(state);
    call_AquariumComp_SpawnMapObjectsForMap((uintptr_t)state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8();
}

/* AquariumComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next AquariumComp_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    aquarium_comp_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── AquariumComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly.
 * The argument is the guest address of the script list; the wrapper converts it to the
 * pointer that the callee takes. */
static inline void call_LoadGFXAnims_AquariumComp_LoadGFXAnims(u32 *gfxAnimListAddr) {
    load_gfx_anim_list(gfxAnimListAddr);
}

/* Start the background tile animations for one of the three Aquarium Comp areas.
 * area_offset is the area index times 4 (an offset into the table of script lists).
 * All three areas currently use the same list of animation scripts. */
void load_aquarium_comp_gfx_anims(u32 map_index) {
    u32 *anim_script_list = off_8067BF8[map_index];

    call_LoadGFXAnims_AquariumComp_LoadGFXAnims(anim_script_list);
}

/* AquariumComp_LoadGFXAnims(area index within the comp)
 * The index is turned into the table offset before the call. If LoadGFXAnims
 * does not overwrite that register, the offset is what the caller gets back.
 * The other output registers are the ones LoadGFXAnims leaves behind. */
Next AquariumComp_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2;
    load_aquarium_comp_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── AquariumComp_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Install the current map's BG scroll callbacks, enable its extra LCD control
 * bits, then load the map's BG animation data. The two extra values are passed
 * through the scroll callback setup. */
BGAnimLoadResult load_aquarium_map_background(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    /* Per map: three scroll callbacks, then the LCD control bits to OR in. */
    const Rec_off_8067CC0 *scroll_entry = &off_8067CC0[map_number];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(scroll_entry->unk_00, scroll_entry->unk_04, scroll_entry->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_entry->unk_0C);

    /* The map number is re-read here, as the original does. */
    map_number = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_8067CF4[map_number], map_number << 2, scroll.previous_handler,
                                            scroll.extra_a);
}

/* Set up the current Aquarium Comp map's background. */
void aquarium_comp_load_bg_anim(void) {
    load_aquarium_map_background(0, 0);
}

/* AquariumComp_LoadBGAnim(r10 = toolkit) -> r1-r3 as left by LoadBGAnimData */
Next AquariumComp_LoadBGAnim(void) {
    BGAnimLoadResult result = load_aquarium_map_background(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── AquariumComp_UnkFunction_8067d1c ── */
/* the handlers of off_8067D34 (typed functions, called directly) */
void nullsub_64_body(void);
void do_nothing_65(void);
void nullsub_66_body(void);
/* Selectors of off_8067D34 (an index; the ROM words, in order: 0x08067d41, 0x08067d43, 0x08067d45). */
enum {
    RUN_NULLSUB_64 = 0,
    RUN_NULLSUB_65 = 1,
    RUN_NULLSUB_66 = 2,
};

/* Run the Aquarium Comp handler for the current map.
 * The map number indexes a table of code pointers (all three entries are empty stubs). */
void aquarium_comp_run_map_handler(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    /* ROM table of per-map handler code pointers */

    switch (map_number) {
    case RUN_NULLSUB_64:
        nullsub_64_body();
        break;
    case RUN_NULLSUB_65:
        do_nothing_65();
        break;
    case RUN_NULLSUB_66:
        nullsub_66_body();
        break;
    default: /* out of domain: index 3 or more would jump through the code that follows the table (ROM word 0x46f746f7) */
        break;
    }
}

/* AquariumComp_UnkFunction_8067d1c() */
Next AquariumComp_UnkFunction_8067d1c(void) {
    aquarium_comp_run_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_64 ── */
/* nullsub_64: an empty routine in the game; it does nothing and returns. */
void nullsub_64_body(void) {
}

/* nullsub_64() -> nothing */
Next nullsub_64(void) {
    nullsub_64_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_65 ── */
/* Empty stub: does nothing. */
void do_nothing_65(void) {
}

/* nullsub_65: no arguments, no results */
Next nullsub_65(void) {
    do_nothing_65();
    RETURN_TO_CALLER();
}

/* ── nullsub_66 ── */
/* nullsub_66: empty placeholder routine; it has no effect and returns immediately. */
void nullsub_66_body(void) {
    /* intentionally empty */
}

/* nullsub_66() -- no arguments, no results */
Next nullsub_66(void) {
    nullsub_66_body();
    RETURN_TO_CALLER();
}

/* ── AquariumComp_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects of the current Aquarium Comp map, picked by map number
 * from the table of spawn lists. */
void spawn_aquarium_comp_objects(u32 caller_object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = pt_8067D60[map_number];

    spawn_objects_from_list(spawn_list, caller_object);
}

/* AquariumComp_SpawnMapObjectsForMap(r5) */
Next AquariumComp_SpawnMapObjectsForMap(void) {
    spawn_aquarium_comp_objects(R5);
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void judge_tree_comp_load_bg_anim(void);
/* generated wrapper: JudgeTreeComp_LoadBGAnim calls its typed function judge_tree_comp_load_bg_anim directly (C values, no guest registers) */
static inline void call_JudgeTreeComp_LoadBGAnim(void) {
    judge_tree_comp_load_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_JudgeTreeComp_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_JudgeTreeComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_JudgeTreeComp_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_judge_tree_map_objects(u32 r5);
/* generated wrapper: JudgeTreeComp_SpawnMapObjectsForMap calls its typed function spawn_judge_tree_map_objects directly (C values, no guest registers) */
static inline void call_JudgeTreeComp_SpawnMapObjectsForMap(u32 r5) {
    spawn_judge_tree_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_JudgeTreeComp_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Enter a map of the Judge Tree Comp map group.
 * Sets the warp data for the map, loads the background animation, map tiles,
 * coordinate events, camera, map sprites, text archives and map objects, then
 * starts the map's jack-in cutscene if one applies. */
void judge_tree_comp_enter_map_group(GameState *gameState) {
    u32 mapNumber = gameState->MapNumber;

    /* Per-map warp data table */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    warp->WarpDataPtr = off_8068CCC[mapNumber];

    call_JudgeTreeComp_LoadBGAnim();

    call_initMapTilesState_803037c_JudgeTreeComp_EnterMapGroup(gameState->MapGroup, gameState->MapNumber);
    decompress_coord_event(gameState->MapGroup, gameState->MapNumber);

    /* Place the camera on the player */
    camera_init(gameState->PlayerX, gameState->PlayerY, gameState->PlayerZ, gameState->MapGroup, gameState->MapNumber);
    call_decompAndCopyMapTiles_8030472_JudgeTreeComp_EnterMapGroup();

    /* Map-specific sprites */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = gameState->MapNumber;
    call_uncompSprite_8002906_JudgeTreeComp_EnterMapGroup(off_806909C[mapNumber]);

    chatbox_uncomp_map_text_archives(gameState);
    call_JudgeTreeComp_SpawnMapObjectsForMap((uintptr_t)gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_JudgeTreeComp_EnterMapGroup();
}

/* JudgeTreeComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next JudgeTreeComp_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    judge_tree_comp_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims takes the guest address of its script list in r0 and
 * calls its typed function load_gfx_anim_list with that address as a guest pointer */
static inline void call_LoadGFXAnims_JudgeTreeComp_LoadGFXAnims(u32 *anim_list_addr) {
    load_gfx_anim_list(anim_list_addr);
}

/* Start the GFX animations for one Judge Tree computer map.
 * off_80690D4 is a table of GFX animation script lists, one 32-bit guest pointer per map.
 * map_index is the map's place in that table. */
void load_judge_tree_comp_gfx_anims(u32 map_index) {
    u32 *anim_list_addr = off_80690D4[map_index];

    call_LoadGFXAnims_JudgeTreeComp_LoadGFXAnims(anim_list_addr);
}

/* JudgeTreeComp_LoadGFXAnims(r1 = map index); the output registers are those LoadGFXAnims leaves.
 * r1 becomes the table offset before the call, and stays that way if LoadGFXAnims does not write it. */
Next JudgeTreeComp_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2;
    load_judge_tree_comp_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_LoadBGAnim ── */
BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);

u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_JudgeTreeComp_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the Judge Tree computer area's background for the current map:
 * install that map's BG scroll callbacks, OR its extra bits into the LCD
 * control value, then load its BG animation data. The two extra values are
 * handed on to the scroll callback setup. Returns what the BG animation load
 * leaves behind. */
BGAnimLoadResult load_judge_tree_bg(u32 scroll_extra_a, u32 scroll_extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;

    /* Per-map entry: { scroll cb 0, scroll cb 1, scroll cb 2, LCD control bits } */
    const Rec_off_8069178 *entry = &off_8069178[map_number];
    BGScrollResult scroll =
        set_bg_scroll_callbacks(entry->unk_00, entry->unk_04, entry->unk_08, scroll_extra_a, scroll_extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_JudgeTreeComp_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | entry->unk_0C);

    /* Per-map BG animation data pointer table (off_80691AC).
     * Map number is re-read, as the original does. */
    map_number = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_80691AC[map_number], map_number << 2, /* table byte offset */
                                            scroll.previous_handler, scroll.extra_a);
}

void judge_tree_comp_load_bg_anim(void) {
    load_judge_tree_bg(0, 0);
}

/* JudgeTreeComp_LoadBGAnim(r10 = toolkit) */
Next JudgeTreeComp_LoadBGAnim(void) {
    BGAnimLoadResult result = load_judge_tree_bg(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_UnkFunction_80691d4 ── */
/* the handlers of off_80691EC (typed functions, called directly) */
void nullsub_31_body(void);
void do_nothing_nullsub_32(void);
void nullsub_33_body(void);
/* Size in bytes of one entry of the per-map handler table. */
enum { MAP_HANDLER_ENTRY_SIZE = 4 };

/* Selectors of off_80691EC (a byte offset; the ROM words, in order: 0x080691f9, 0x080691fb, 0x080691fd). */
enum {
    RUN_NULLSUB_31 = 0,
    RUN_NULLSUB_32 = 4,
    RUN_NULLSUB_33 = 8,
};

/* Run the JudgeTree comp routine that belongs to the current map number. */
void run_judge_tree_comp_map_handler(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 table_offset = game_state->MapNumber * MAP_HANDLER_ENTRY_SIZE;

    switch (table_offset) {
    case RUN_NULLSUB_31:
        nullsub_31_body();
        break;
    case RUN_NULLSUB_32:
        do_nothing_nullsub_32();
        break;
    case RUN_NULLSUB_33:
        nullsub_33_body();
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x46f746f7) */
        break;
    }
}

/* JudgeTreeComp_UnkFunction_80691d4(); the output registers are left as the handler sets them */
Next JudgeTreeComp_UnkFunction_80691d4(void) {
    run_judge_tree_comp_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_31 ── */
/* Empty handler: the original returns immediately and changes nothing.
 * Kept as a typed function so the adapter has the usual shape. */
void nullsub_31_body(void) {
}

/* nullsub_31() -> nothing */
Next nullsub_31(void) {
    nullsub_31_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_32 ── */
/* Empty placeholder routine: does nothing and returns immediately. */
void do_nothing_nullsub_32(void) {
}

Next nullsub_32(void) {
    do_nothing_nullsub_32();
    RETURN_TO_CALLER();
}

/* ── nullsub_33 ── */
/* nullsub_33: an empty routine in the game's code. It does nothing and returns at once. */
void nullsub_33_body(void) {
}

/* nullsub_33() -> nothing */
Next nullsub_33(void) {
    nullsub_33_body();
    RETURN_TO_CALLER();
}

/* ── JudgeTreeComp_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects listed for the current map number
 * (off_8069218 holds one spawn-list pointer per map). The object is handed
 * through to the spawner unchanged. */
void spawn_judge_tree_map_objects(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_8069218[map_number];

    spawn_objects_from_list(spawn_list, object);
}

/* JudgeTreeComp_SpawnMapObjectsForMap(r5 = object handed to the spawner) */
Next JudgeTreeComp_SpawnMapObjectsForMap(void) {
    spawn_judge_tree_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── ow_copyPlayerCoordsAndClearByte19_806957C ── */
OWPlayerCoords read_ow_player_coords(void);
u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* The NPC's position as full words, starting at its Coords member; layout as this function uses it. */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} NpcPosition;

/* Move the NPC to the overworld player's position, then clear the NPC's byte 0x19. */
static u32 store_player_coords_and_update(OverworldNPCObject *npc) {
    OWPlayerCoords coords = read_ow_player_coords();
    NpcPosition *position = (NpcPosition *)&npc->Coords;
    position->x = coords.x;
    position->y = coords.y;
    position->z = coords.z;

    u32 out;
    clear_npc_byte_19(npc);
    out = coords.z;
    return out;
}

Next ow_copyPlayerCoordsAndClearByte19_806957C(void) {
    u32 res = store_player_coords_and_update(G(OverworldNPCObject, R5));
    R2 = res;
    RETURN_TO_CALLER();
}

/* ── ow_copyPlayerCoordsAndClearByte19_8069634 ── */
OWPlayerCoords read_ow_player_coords(void);
u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* Copy the player's overworld coordinates into the NPC object, then clear its byte at offset 0x19.
 * Returns the result of the clear together with the coordinates that were read. */
static OWPlayerCoords store_player_coords_and_clear_byte_19(OverworldNPCObject *npc) {
    OWPlayerCoords result;

    result = read_ow_player_coords();

    /* each coordinate is stored as a full word, wider than the header's halfword member */
    *(u32 *)&npc->X = result.x;
    *(u32 *)&npc->Y = result.y;
    *(u32 *)&npc->Z = result.z;

    clear_npc_byte_19(npc);
    return result;
}

Next ow_copyPlayerCoordsAndClearByte19_8069634(void) {
    OWPlayerCoords result = store_player_coords_and_clear_byte_19(G(OverworldNPCObject, R5));
    R2 = result.z;
    RETURN_TO_CALLER();
}

/* ── ow_copyPlayerCoordsAndClearByte19_806971C ── */
OWPlayerCoords read_ow_player_coords(void);
u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* Copy the player's overworld position into the NPC object, then clear the
 * NPC's byte at offset 0x19. */
static u32 copy_player_coords_to_npc(OverworldNPCObject *npc) {
    OWPlayerCoords coords = read_ow_player_coords();
    /* each coordinate is stored as a full word, wider than the u16 member */
    *(u32 *)&npc->X = coords.x;
    *(u32 *)&npc->Y = coords.y;
    *(u32 *)&npc->Z = coords.z;

    u32 result;
    clear_npc_byte_19(npc);
    result = coords.z;
    return result;
}

Next ow_copyPlayerCoordsAndClearByte19_806971C(void) {
    u32 result = copy_player_coords_to_npc(G(OverworldNPCObject, R5));
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void mr_weather_comp_load_bg_anim(void);
/* generated wrapper: MrWeatherComp_LoadBGAnim calls its typed function mr_weather_comp_load_bg_anim directly (C values, no guest registers) */
static inline void call_MrWeatherComp_LoadBGAnim(void) {
    mr_weather_comp_load_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_MrWeatherComp_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_MrWeatherComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_MrWeatherComp_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_weather_comp_map_objects(u32 r5);
/* generated wrapper: MrWeatherComp_SpawnMapObjectsForMap calls its typed function spawn_weather_comp_map_objects directly (C values, no guest registers) */
static inline void call_MrWeatherComp_SpawnMapObjectsForMap(u32 r5) {
    spawn_weather_comp_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_MrWeatherComp_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Per-map warp data table and per-map sprite load data table for this map group. */
#define MRWEATHER_WARP_DATA_TABLE   off_80698DC
#define MRWEATHER_SPRITE_LOAD_TABLE off_806A04C
#define MRWEATHER_SPRITE_STATE_BUF  A_eT4BattleObject20_LinkedList_Prev

/* Enter a map of the Mr. Weather computer group: set the warp data, load the BG
 * animation, map tiles, coord events, camera, sprites, text archives and map
 * objects, then try to start the cutscene for entering after a jack-in. */
void mrweather_enter_map_group(GameState *game_state) {
    u32 map_number = game_state->MapNumber;

    /* Point the warp state at this map's warp data */
    eToolkit.Warp2011bb0_Ptr->WarpDataPtr = MRWEATHER_WARP_DATA_TABLE[map_number];

    call_MrWeatherComp_LoadBGAnim();

    call_initMapTilesState_803037c_MrWeatherComp_EnterMapGroup(game_state->MapGroup, game_state->MapNumber);
    decompress_coord_event(game_state->MapGroup, game_state->MapNumber);

    camera_init(game_state->PlayerX, game_state->PlayerY, game_state->PlayerZ, game_state->MapGroup,
                game_state->MapNumber);
    call_decompAndCopyMapTiles_8030472_MrWeatherComp_EnterMapGroup();

    /* Load this map's sprites */
    init_uncomp_sprite_state(MRWEATHER_SPRITE_STATE_BUF);
    call_uncompSprite_8002906_MrWeatherComp_EnterMapGroup(MRWEATHER_SPRITE_LOAD_TABLE[game_state->MapNumber]);

    game_state = chatbox_uncomp_map_text_archives(game_state);
    call_MrWeatherComp_SpawnMapObjectsForMap((uintptr_t)game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_MrWeatherComp_EnterMapGroup();
}

/* MrWeatherComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next MrWeatherComp_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    mrweather_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims takes a guest address, so the conversion to a host pointer happens here, at the call boundary */
static inline void call_LoadGFXAnims_MrWeatherComp_LoadGFXAnims(u32 *anim_script_list_addr) {
    load_gfx_anim_list(anim_script_list_addr);
}

/* Load the graphics animations for one of Mr. Weather's weather types.
 * off_806A084 is a table of guest pointers to GFX anim script lists, one word per type;
 * map_index is the place of the map's entry. */
void load_weather_gfx_anims(u32 map_index) {
    u32 *anim_script_list = off_806A084[map_index];

    call_LoadGFXAnims_MrWeatherComp_LoadGFXAnims(anim_script_list);
}

/* MrWeatherComp_LoadGFXAnims(r1 = weather type); the other outputs are what LoadGFXAnims leaves */
Next MrWeatherComp_LoadGFXAnims(void) {
    /* r1 holds the table offset going into LoadGFXAnims, and callers see that
     * value if LoadGFXAnims does not change r1 */
    u32 map_index = R1;
    R1 = map_index * 4;
    load_weather_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_MrWeatherComp_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Per-map background setup for Mr. Weather's computer area.
 * Each map has an entry in off_806A158: the three SetBGScrollCallbacks arguments,
 * then the bits to OR into the LCD control value.
 * off_806A18C holds one BG animation data address per map.
 * The extra values are handed through the scroll callback setup; the result is
 * what the animation load hands back. */
BGAnimLoadResult load_map_background(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    const Rec_off_806A158 *setup = &off_806A158[map_number];

    /* Install this map's background scroll callbacks */
    BGScrollResult scroll = set_bg_scroll_callbacks(setup->unk_00, setup->unk_04, setup->unk_08, extra_a, extra_b);

    /* Enable this map's extra display-control bits */
    u32 lcd_control = call_GetRenderInfoLCDControl_MrWeatherComp_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | setup->unk_0C);

    /* Start this map's background animation */
    map_number = game_state->MapNumber;
    u32 table_offset = map_number << 2;

    return load_bg_anim_data_LoadBGAnimData(off_806A18C[map_number], table_offset, scroll.previous_handler,
                                            scroll.extra_a);
}

void mr_weather_comp_load_bg_anim(void) {
    load_map_background(0, 0);
}

/* MrWeatherComp_LoadBGAnim(r10 = toolkit) -> r1..r3 as left by LoadBGAnimData */
Next MrWeatherComp_LoadBGAnim(void) {
    BGAnimLoadResult result = load_map_background(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_UnkFunction_806a1b4 ── */
/* the handlers of off_806A1CC (typed functions, called directly) */
void nullsub_67_body(void);
void nullsub_68_body(void);
void do_nothing_nullsub_69(void);
enum {
    HANDLER_TABLE_ENTRY_SIZE = 4 /* size of one code pointer in the per-map handler table */
};

/* Selectors of off_806A1CC (a byte offset; the ROM words, in order: 0x0806a1d9, 0x0806a1db, 0x0806a1dd). */
enum {
    RUN_NULLSUB_67 = 0,
    RUN_NULLSUB_68 = 4,
    RUN_NULLSUB_69 = 8,
};

/* Run the Mr. Weather's comp routine that belongs to the current map. */
void run_mr_weather_comp_map_handler(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 table_offset = game_state->MapNumber * HANDLER_TABLE_ENTRY_SIZE;

    switch (table_offset) {
    case RUN_NULLSUB_67:
        nullsub_67_body();
        break;
    case RUN_NULLSUB_68:
        nullsub_68_body();
        break;
    case RUN_NULLSUB_69:
        do_nothing_nullsub_69();
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x46f746f7) */
        break;
    }
}

Next MrWeatherComp_UnkFunction_806a1b4(void) {
    run_mr_weather_comp_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_67 ── */
/* Placeholder routine: the game calls it as a no-op hook and it does nothing. */
void nullsub_67_body(void) {
}

/* nullsub_67() -- returns immediately, touches no registers or memory */
Next nullsub_67(void) {
    nullsub_67_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_68 ── */
/* An empty stub in the original game: it does nothing. */
void nullsub_68_body(void) {
}

Next nullsub_68(void) {
    nullsub_68_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_69 ── */
/* Does nothing: an intentionally empty routine in the original game. */
void do_nothing_nullsub_69(void) {
}

/* nullsub_69() */
Next nullsub_69(void) {
    do_nothing_nullsub_69();
    RETURN_TO_CALLER();
}

/* ── MrWeatherComp_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects of the current map, using the per-map spawn list table
 * (indexed by map number). */
void spawn_weather_comp_map_objects(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_806A1F8[map_number];

    spawn_objects_from_list(spawn_list, object);
}

/* MrWeatherComp_SpawnMapObjectsForMap(r5) */
Next MrWeatherComp_SpawnMapObjectsForMap(void) {
    spawn_weather_comp_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── PavilionComp_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_pavilion_comp_bg_anim(void);
/* generated wrapper: PavilionComp_LoadBGAnim calls its typed function load_pavilion_comp_bg_anim directly (C values, no guest registers) */
static inline void call_PavilionComp_LoadBGAnim(void) {
    load_pavilion_comp_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_PavilionComp_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_PavilionComp_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_PavilionComp_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_pavilion_comp_map_objects(u32 r5);
/* generated wrapper: PavilionComp_SpawnMapObjectsForMap calls its typed function spawn_pavilion_comp_map_objects directly (C values, no guest registers) */
static inline void call_PavilionComp_SpawnMapObjectsForMap(u32 r5) {
    spawn_pavilion_comp_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_PavilionComp_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Load everything for the current map in the Pavilion/computer map groups: warp data,
 * BG animation, tile and event data, camera, sprites, text archives and map objects,
 * then start any cutscene that triggers on entering the map after jacking in. */
void pavilion_comp_enter_map_group(GameState *game_state) {
    GameState *current_state;

    /* Point the warp state at this map's warp table. */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 warp_map_number = game_state->MapNumber;
    warp->WarpDataPtr = off_806A7AC[warp_map_number];

    call_PavilionComp_LoadBGAnim();

    {
        u32 group = game_state->MapGroup;
        u32 number = game_state->MapNumber;
        call_initMapTilesState_803037c_PavilionComp_EnterMapGroup(group, number);
    }
    {
        u32 group = game_state->MapGroup;
        u32 number = game_state->MapNumber;
        decompress_coord_event(group, number);
    }

    /* Centre the camera on the player, then draw the map. */
    {
        u32 x = game_state->PlayerX;
        u32 y = game_state->PlayerY;
        u32 z = game_state->PlayerZ;
        u32 group = game_state->MapGroup;
        u32 number = game_state->MapNumber;
        camera_init(x, y, z, group, number);
    }
    call_decompAndCopyMapTiles_8030472_PavilionComp_EnterMapGroup();

    /* Decompress the sprites this map needs. */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    {
        u32 number = game_state->MapNumber;
        call_uncompSprite_8002906_PavilionComp_EnterMapGroup(off_806AA64[number]);
    }

    current_state = chatbox_uncomp_map_text_archives(game_state);
    call_PavilionComp_SpawnMapObjectsForMap((uintptr_t)current_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_PavilionComp_EnterMapGroup();
}

/* PavilionComp_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next PavilionComp_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    pavilion_comp_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── PavilionComp_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_PavilionComp_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Load the GFX animation scripts for one Pavilion Comp area.
 * The table at off_806AABC holds one guest address per area, each pointing to a
 * 0xFFFFFFFF-terminated script list; table_offset is the area's byte offset into that table. */
void load_pavilion_comp_gfx_anims(u32 map_index) {
    u32 *anim_script_list = off_806AABC[map_index];
    /* LoadGFXAnims takes the guest address of the list in r0 and leaves its own
     * results in the registers, so nothing is returned here. */
    call_LoadGFXAnims_PavilionComp_LoadGFXAnims(anim_script_list);
}

/* PavilionComp_LoadGFXAnims(r1 = area index) */
Next PavilionComp_LoadGFXAnims(void) {
    /* r1 holds the table offset (index << 2) for the call; it stays that value
     * unless LoadGFXAnims overwrites it, so it is set before the call. */
    u32 map_index = R1;
    R1 = map_index << 2;
    load_pavilion_comp_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── PavilionComp_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_PavilionComp_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the animated, scrolling background for the current Pavilion comp map:
 * install its BG scroll callbacks, enable its LCD control bits and load its BG animation.
 * The two extra values are handed on to the callback installer. Returns what the BG animation load leaves. */
BGAnimLoadResult load_current_pavilion_bg(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    const Rec_off_806ABCC *scroll_entry = &off_806ABCC[game_state->MapNumber];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(scroll_entry->unk_00, scroll_entry->unk_04, scroll_entry->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_PavilionComp_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_entry->unk_0C);

    /* The map number is read again for the BG animation table */
    u32 map_number = game_state->MapNumber;
    u32 table_offset = map_number * sizeof(off_806AC20[0]);

    return load_bg_anim_data_LoadBGAnimData(off_806AC20[map_number], table_offset, scroll.previous_handler,
                                            scroll.extra_a);
}

void load_pavilion_comp_bg_anim(void) {
    load_current_pavilion_bg(0, 0);
}

/* PavilionComp_LoadBGAnim(r10 = toolkit); r1-r3 are left as LoadBGAnimData leaves them */
Next PavilionComp_LoadBGAnim(void) {
    u32 saved_r4 = R4; /* this function preserves r4 */
    BGAnimLoadResult result = load_current_pavilion_bg(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── PavilionComp_UnkFunction_806acc0 ── */
/* the handlers of off_806ACD8 (typed functions, called directly) */
void sub_806ACEC_stub(void);
void sub_806ACF0_stub(void);
void sub_806ACF4_stub(void);
void sub_806ACF8_stub(void);
void stub_806ACFC(void);
/* Selectors of off_806ACD8 (an index; the ROM words, in order: 0x0806aced, 0x0806acf1, 0x0806acf5, 0x0806acf9, 0x0806acfd). */
enum {
    RUN_SUB_806ACEC = 0,
    RUN_SUB_806ACF0 = 1,
    RUN_SUB_806ACF4 = 2,
    RUN_PAVILION_COMP_MAP_HOOK_NOOP_806ACF8 = 3,
    RUN_PAVILION_COMP_MAP_HOOK_NOOP_806ACFC = 4,
};

/* Run the Pavilion Comp handler for the current map number (one table entry per map).
 * Whatever the handler leaves in the result and scratch registers is passed on to the caller. */
static void run_pavilion_comp_map_handler(void) {
    u32 map_number = eToolkit.GameStatePtr->MapNumber;
    switch (map_number) {
    case RUN_SUB_806ACEC:
        sub_806ACEC_stub();
        break;
    case RUN_SUB_806ACF0:
        sub_806ACF0_stub();
        break;
    case RUN_SUB_806ACF4:
        sub_806ACF4_stub();
        break;
    case RUN_PAVILION_COMP_MAP_HOOK_NOOP_806ACF8:
        sub_806ACF8_stub();
        break;
    case RUN_PAVILION_COMP_MAP_HOOK_NOOP_806ACFC:
        stub_806ACFC();
        break;
    default: /* out of domain: index 5 or more would jump through the code that follows the table (ROM word 0xbd00b500) */
        break;
    }
}

/* Runs the map-specific Pavilion Comp handler. */
Next PavilionComp_UnkFunction_806acc0(void) {
    /* The saved registers survive this function even if the map handler changes them. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_pavilion_comp_map_handler();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_806ACEC ── */
/* Empty stub: the original only saves lr and returns, changing no game state. */
void sub_806ACEC_stub(void) {
}

/* sub_806ACEC() */
Next sub_806ACEC(void) {
    sub_806ACEC_stub();
    RETURN_TO_CALLER();
}

/* ── sub_806ACF0 ── */
/* An empty game routine: it has no effect and just returns. */
void sub_806ACF0_stub(void) {
}

/* sub_806ACF0() */
Next sub_806ACF0(void) {
    sub_806ACF0_stub();
    RETURN_TO_CALLER();
}

/* ── sub_806ACF4 ── */
/* Empty stub: does nothing in game terms and returns straight to the caller. */
void sub_806ACF4_stub(void) {
}

/* sub_806ACF4() */
Next sub_806ACF4(void) {
    sub_806ACF4_stub();
    RETURN_TO_CALLER();
}

/* ── pavilionComp_mapHookNoop_806ACF8 ── */
/* Empty hook: the original returns immediately and changes nothing. */
void sub_806ACF8_stub(void) {
}

/* pavilionComp_mapHookNoop_806ACF8() */
Next pavilionComp_mapHookNoop_806ACF8(void) {
    sub_806ACF8_stub();
    RETURN_TO_CALLER();
}

/* ── pavilionComp_mapHookNoop_806ACFC ── */
/* Empty stub: does nothing and returns to its caller. */
void stub_806ACFC(void) {
}

/* pavilionComp_mapHookNoop_806ACFC() */
Next pavilionComp_mapHookNoop_806ACFC(void) {
    stub_806ACFC();
    RETURN_TO_CALLER();
}

/* ── PavilionComp_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects of the current Pavilion comp map: the map number picks
 * one of the object spawn lists in the table. */
void spawn_pavilion_comp_map_objects(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_806AD18[map_number];

    /* the object is only handed through to the spawner */
    spawn_objects_from_list(spawn_list, object);
}

/* PavilionComp_SpawnMapObjectsForMap(r5) */
Next PavilionComp_SpawnMapObjectsForMap(void) {
    spawn_pavilion_comp_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── ow_snapObjectToPlayerPos_806B828 ── */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
OWPlayerCoords read_ow_player_coords(void);

/* Move an overworld object to the player's position, then clear its byte at 0x19.
 * Returns the player's Z coordinate, which the original leaves behind for its caller. */
static u32 snap_object_to_player(OverworldNPCObject *object) {
    OWPlayerCoords player = read_ow_player_coords();

    /* each coordinate is stored as a full word starting at its halfword member */
    *(u32 *)&object->X = player.x;
    *(u32 *)&object->Y = player.y;
    *(u32 *)&object->Z = player.z;

    clear_npc_byte_19(object);
    return player.z;
}

/* ow_snapObjectToPlayerPos_806B828(r5 = overworld object) -> r2 = player Z */
Next ow_snapObjectToPlayerPos_806B828(void) {
    R2 = snap_object_to_player(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── HomePages_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void homepages_load_bg_anim(void);
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void spawn_home_page_map_objects(u32 object_context);
void try_start_cutscene_on_map_enter_after_jack_in(void);

/* Per-map tables of the HomePages map group, indexed by map number. */
#define HOMEPAGES_WARP_DATA_TABLE   off_806BFF8                         /* warp data pointer per map */
#define HOMEPAGES_SPRITE_LOAD_TABLE off_806C2A0                         /* SpriteLoadData pointer per map */
#define HOMEPAGES_SPRITE_STATE_BUF  A_eT4BattleObject20_LinkedList_Prev /* unk_2037800 */

/* Set up a HomePages map: warp data, BG animation, tiles, coord events, camera,
 * sprites, map text, map objects, and any jack-in cutscene for the map.
 * Map group and number are re-read from the game state before each use, as the
 * original does. */
void homepages_enter_map_group(GameState *game_state) {
    /* Point the warp state at this map's warp data */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 map_number = game_state->MapNumber;
    warp->WarpDataPtr = HOMEPAGES_WARP_DATA_TABLE[map_number];

    homepages_load_bg_anim();

    init_map_tiles_state(game_state->MapGroup, game_state->MapNumber);

    decompress_coord_event(game_state->MapGroup, game_state->MapNumber);

    /* Place the camera on the player */
    u32 player_x = game_state->PlayerX;
    u32 player_y = game_state->PlayerY;
    u32 player_z = game_state->PlayerZ;
    u32 map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    camera_init(player_x, player_y, player_z, map_group, map_number);

    decomp_and_copy_map_tiles();

    /* Load this map's sprites */
    init_uncomp_sprite_state(HOMEPAGES_SPRITE_STATE_BUF);
    map_number = game_state->MapNumber;
    uncomp_sprite_list(HOMEPAGES_SPRITE_LOAD_TABLE[map_number]);

    game_state = chatbox_uncomp_map_text_archives(game_state);

    spawn_home_page_map_objects((uintptr_t)game_state);

    try_start_cutscene_on_map_enter_after_jack_in();
}

/* HomePages_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next HomePages_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    homepages_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── HomePages_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_HomePages_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Start the background/tile animations of one HomePage.
 * table_offset is the byte offset of the HomePage's entry in the table (HomePage index * 4).
 * The table holds, per HomePage, a 0xFFFFFFFF-terminated list of GFX anim scripts (entry 4 is null). */
void load_home_page_gfx_anims(u32 map_index) {
    /* off_806C2F4 is still an untyped table: its entries need a pointer type before this cast can go */
    u32 *anim_script_list = off_806C2F4[map_index];

    call_LoadGFXAnims_HomePages_LoadGFXAnims(anim_script_list);
}

/* HomePages_LoadGFXAnims(r1 = HomePage index).
 * r1 is left as the table offset unless LoadGFXAnims overwrites it, so it must be
 * set before the call; the other output registers are those LoadGFXAnims leaves. */
Next HomePages_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2;
    load_home_page_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── HomePages_LoadBGAnim ── */
BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_HomePages_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

/* Set up the animated background of the current home page map: install its
 * BG scroll callbacks, enable the BG layers it uses in the LCD control
 * register, and start its BG animation data. The two extra values are handed
 * through the scroll callback installer; the result is that of the animation
 * loader. */
BGAnimLoadResult load_home_page_bg_anim(u32 extraA, u32 extraB) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapNumber = gameState->MapNumber;
    /* Per map: three BG scroll callbacks and the extra LCD control bits. */
    const Rec_JumpTable806C394 *entry = &JumpTable806C394[mapNumber];

    BGScrollResult scroll = set_bg_scroll_callbacks(entry->unk_00, entry->unk_04, entry->unk_08, extraA, extraB);

    u32 lcdControl = call_GetRenderInfoLCDControl_HomePages_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcdControl | entry->unk_0C);

    /* Map number is reread, as the original does. */
    mapNumber = gameState->MapNumber;
    u32 tableOffset = mapNumber << 2;

    return load_bg_anim_data_LoadBGAnimData(off_806C408[mapNumber], tableOffset, scroll.previous_handler,
                                            scroll.extra_a);
}

void homepages_load_bg_anim(void) {
    load_home_page_bg_anim(0, 0);
}

/* HomePages_LoadBGAnim(r10 = toolkit) -> r1-r3 as left by LoadBGAnimData */
Next HomePages_LoadBGAnim(void) {
    BGAnimLoadResult result = load_home_page_bg_anim(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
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

typedef struct {
    u32 r3;
    bool v;
} call_ClearEventFlagFromImmediate_result_HomePages_UnkFunction_806c4b0;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_HomePages_UnkFunction_806c4b0
call_ClearEventFlagFromImmediate_HomePages_UnkFunction_806c4b0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_HomePages_UnkFunction_806c4b0){R3, OVERFLOW_FLAG()};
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
static void run_home_page_map_handler(u32 arg0, u32 arg1) {
    call_SetEventFlagFromImmediate_HomePages_UnkFunction_806c4b0(0, 0x8E);   /* EVENT_8E */
    call_ClearEventFlagFromImmediate_HomePages_UnkFunction_806c4b0(0, 0x8F); /* EVENT_8F */

    GameState *gameState = eToolkit.GameStatePtr;
    u32 tableOffset = (u32)gameState->MapNumber * 4;
    u32 handler = off_806C4DC[tableOffset / sizeof(*off_806C4DC)];

    call_home_page_handler(handler, arg0, arg1, (u32)(uintptr_t)gameState, tableOffset);
}

/* HomePages_UnkFunction_806c4b0(r0, r1 = passed through to the map handler, r10 = toolkit) */
Next HomePages_UnkFunction_806c4b0(void) {
    run_home_page_map_handler(R0, R1);
    RETURN_TO_CALLER();
}

/* ── homePages_loadGfxAnimAndSetFlag16F1_806C4F8 ── */
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    /* The caller mode and step that skip the whole load. */
    SKIP_LOAD_MODE = 1,
    SKIP_LOAD_STEP = 2,
    /* Event flag 0x16F1, as its two bytes. */
    EVENT_16F1_GROUP = 0x16,
    EVENT_16F1_INDEX = 0xF1
};

/* The values the caller finds after the call. */

/* Load the home page GFX animation script and set event flag 0x16F1,
 * unless the caller passes (SKIP_LOAD_MODE, SKIP_LOAD_STEP), in which case nothing happens
 * and the values passed in come back unchanged. */
HomePageLoadResult load_anim_and_set_flag_16F1(u32 mode, u32 step, u32 skipped_value, u32 spare_value, u32 loaded_value,
                                               Rec_load_gfx_anim_script *script) {
    if (mode == SKIP_LOAD_MODE && step == SKIP_LOAD_STEP) {
        return (HomePageLoadResult){step, skipped_value, spare_value};
    }

    load_gfx_anim(script);
    EventFlagByte flag = story_flag_set_from_immediate(EVENT_16F1_GROUP, EVENT_16F1_INDEX);
    return (HomePageLoadResult){flag.mask, loaded_value, flag.address};
}

/* homePages_loadGfxAnimAndSetFlag16F1_806C4F8(mode, step) */
Next homePages_loadGfxAnimAndSetFlag16F1_806C4F8(void) {
    HomePageLoadResult result =
        load_anim_and_set_flag_16F1(R0, R1, R2, R3, R9, G(Rec_load_gfx_anim_script, A_off_806C1C4));
    R1 = result.step_or_flag_mask;
    R2 = result.carried_value;
    R3 = result.spare_or_flag_address;
    RETURN_TO_CALLER();
}

/* ── homePages_swapStoryFlags8E8F_806C514 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* What the swap hands back: the set flag's bit mask and byte address, or the
 * caller's own values when no flag was touched. */

/* If either value is non-zero, swap the story flags: clear EVENT_8E and set EVENT_8F. */
StoryFlagSwapResult_homePages_swapStoryFlags8E8F_806C514 update_event_flags_8e_8f_sub_806C514(u32 first, u32 second,
                                                                                              u32 untouched) {
    if (first == 0 && second == 0) {
        return (StoryFlagSwapResult_homePages_swapStoryFlags8E8F_806C514){second, untouched};
    }

    /* each flag number is passed split into high and low bytes */
    story_flag_clear_from_immediate(EVENT_8E >> 8, EVENT_8E & 0xFF);
    EventFlagByte flag = story_flag_set_from_immediate(EVENT_8F >> 8, EVENT_8F & 0xFF);
    return (StoryFlagSwapResult_homePages_swapStoryFlags8E8F_806C514){flag.mask, flag.address};
}

/* homePages_swapStoryFlags8E8F_806C514(r0, r1) -> r1, r3: the set flag's mask and byte address,
 * or unchanged when both arguments are zero. */
Next homePages_swapStoryFlags8E8F_806C514(void) {
    StoryFlagSwapResult_homePages_swapStoryFlags8E8F_806C514 result = update_event_flags_8e_8f_sub_806C514(R0, R1, R3);
    R1 = result.mask;
    R3 = result.address;
    RETURN_TO_CALLER();
}

/* ── homePages_updateEventFlags8E8F_806C532 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* The one map where the two flags are left alone while the saved real-world Z is 0. */
enum { EXEMPT_MAP_GROUP = 3, EXEMPT_MAP_NUMBER = 2 };

typedef struct {
    u32 flagMaskOrGameState; /* the set flag's bit mask, or the game state's address when skipped */
    u32 flagByteAddress;     /* the address of the set flag's byte, or the incoming value when skipped */
} EventFlagUpdate;

/* Clear event flag 8E and set event flag 8F. The exception is map (3, 2) with a
 * saved real-world Z of 0, where both flags are left alone. */
static EventFlagUpdate update_event_flags_8e_8f(u32 mapGroup, u32 mapNumber, u32 incomingByteAddress) {
    if (mapGroup == EXEMPT_MAP_GROUP && mapNumber == EXEMPT_MAP_NUMBER) {
        GameState *gameState = eToolkit.GameStatePtr;
        if (gameState->SavedRealWorldZ == 0) {
            return (EventFlagUpdate){(uintptr_t)gameState, incomingByteAddress};
        }
    }

    story_flag_clear_from_immediate(EVENT_8E >> 8, EVENT_8E & 0xFF);
    EventFlagByte setFlag = story_flag_set_from_immediate(EVENT_8F >> 8, EVENT_8F & 0xFF);
    return (EventFlagUpdate){setFlag.mask, setFlag.address};
}

/* homePages_updateEventFlags8E8F_806C532(r0 = map group, r1 = map number, r10 = toolkit) -> r1, r3 */
Next homePages_updateEventFlags8E8F_806C532(void) {
    EventFlagUpdate update = update_event_flags_8e_8f(R0, R1, R3);
    R1 = update.flagMaskOrGameState;
    R3 = update.flagByteAddress;
    RETURN_TO_CALLER();
}

/* ── storyProgress_advance8Eto8F_806C55A ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    EVENT_8E_HI = 0x00,
    EVENT_8E_LO = 0x8E, /* event flag 0x8E */
    EVENT_8F_HI = 0x00,
    EVENT_8F_LO = 0x8F, /* event flag 0x8F */
    SKIP_ADVANCE_FIRST_ARG = 4,
    SKIP_ADVANCE_SECOND_ARG = 1
};

typedef struct {
    u32 flagMask;    /* bit of the flag that was set, or the second argument if skipped */
    u32 flagAddress; /* byte holding that flag, or the incoming value if skipped */
} StoryAdvanceResult;

/* Advance story progress unless the arguments match the excluded pair. */
static StoryAdvanceResult switch_event_8E_to_8F(u32 firstArg, u32 secondArg, u32 flagAddress) {
    if (firstArg == SKIP_ADVANCE_FIRST_ARG && secondArg == SKIP_ADVANCE_SECOND_ARG) {
        return (StoryAdvanceResult){secondArg, flagAddress};
    }

    story_flag_clear_from_immediate(EVENT_8E_HI, EVENT_8E_LO);
    EventFlagByte flag = story_flag_set_from_immediate(EVENT_8F_HI, EVENT_8F_LO);
    return (StoryAdvanceResult){flag.mask, flag.address};
}

/* storyProgress_advance8Eto8F_806C55A(r0, r1) -> r1, r3 (as left by SetEventFlagFromImmediate, or unchanged) */
Next storyProgress_advance8Eto8F_806C55A(void) {
    StoryAdvanceResult result = switch_event_8E_to_8F(R0, R1, R3);
    R1 = result.flagMask;
    R3 = result.flagAddress;
    RETURN_TO_CALLER();
}

/* ── storyProgress_advance8Eto8F_806C578 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* Event flag ids, passed to the *FromImmediate routines as high byte and low byte. */
enum {
    FLAG_HIGH_BYTE = 0x00,
    FLAG_8E_LOW_BYTE = 0x8E,
    FLAG_8F_LOW_BYTE = 0x8F,

    /* The argument pair that leaves both event flags alone. */
    SKIP_PAIR_FIRST = 5,
    SKIP_PAIR_SECOND = 1
};

typedef struct {
    u32 flag_mask;    /* the bit of flag 0x8F, or the second argument when skipped */
    u32 flag_address; /* the address of the byte of flag 0x8F, or the value from before when skipped */
} StoryFlagSwapResult_storyProgress_advance8Eto8F_806C578;

/* Swap event flag 0x8E off and 0x8F on, except for the skip pair,
 * which leaves both flags alone. */
static StoryFlagSwapResult_storyProgress_advance8Eto8F_806C578 update_event_flags_8e_8f_sub_806C578(
    u32 first, u32 second, u32 unchanged_value) {
    if (first == SKIP_PAIR_FIRST && second == SKIP_PAIR_SECOND) {
        return (StoryFlagSwapResult_storyProgress_advance8Eto8F_806C578){second, unchanged_value};
    }

    story_flag_clear_from_immediate(FLAG_HIGH_BYTE, FLAG_8E_LOW_BYTE);
    EventFlagByte set_flag = story_flag_set_from_immediate(FLAG_HIGH_BYTE, FLAG_8F_LOW_BYTE);
    return (StoryFlagSwapResult_storyProgress_advance8Eto8F_806C578){set_flag.mask, set_flag.address};
}

/* Adapter: passes the two story progress arguments on. The output values are
 * those of the flag being set, or the entry values when nothing changes. */
Next storyProgress_advance8Eto8F_806C578(void) {
    StoryFlagSwapResult_storyProgress_advance8Eto8F_806C578 result = update_event_flags_8e_8f_sub_806C578(R0, R1, R3);
    R1 = result.flag_mask;
    R3 = result.flag_address;
    RETURN_TO_CALLER();
}

/* ── HomePages_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects of the current home-page map: look up the map's
 * spawn list in pt_806C5B4 (indexed by map number) and hand it to
 * SpawnObjectsFromList. Some maps have a NULL entry; it is passed on as is. */
void spawn_home_page_map_objects(u32 object_context) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = pt_806C5B4[map_number];

    spawn_objects_from_list(spawn_list, object_context);
}

/* HomePages_SpawnMapObjectsForMap(r5 = object context) */
Next HomePages_SpawnMapObjectsForMap(void) {

    spawn_home_page_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── Comps1_EnterMapGroup ── */
void load_comps1_bg_anim(void);
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void comps1_spawn_map_objects_for_map(u32 object);
void try_start_cutscene_on_map_enter_after_jack_in(void);

/* Set up everything needed on entering a map: warp data, BG animation, map tiles,
 * coordinate events, camera, sprites, text archives, map objects and any on-enter
 * cutscene. */
void enter_map_group_Comps1_EnterMapGroup(GameState *game_state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 map_number = game_state->MapNumber;

    /* The warp data table is indexed by map number. */
    warp->WarpDataPtr = off_806D6B0[map_number];

    load_comps1_bg_anim();

    u32 map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    init_map_tiles_state(map_group, map_number);

    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    decompress_coord_event(map_group, map_number);

    u32 player_x = game_state->PlayerX;
    u32 player_y = game_state->PlayerY;
    u32 player_z = game_state->PlayerZ;
    map_group = game_state->MapGroup;
    map_number = game_state->MapNumber;
    camera_init(player_x, player_y, player_z, map_group, map_number);

    decomp_and_copy_map_tiles();

    /* Load this map's uncompressed sprites. */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    map_number = game_state->MapNumber;
    uncomp_sprite_list(off_806D95C[map_number]);

    game_state = chatbox_uncomp_map_text_archives(game_state);
    comps1_spawn_map_objects_for_map((uintptr_t)game_state);
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Comps1_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next Comps1_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    enter_map_group_Comps1_EnterMapGroup(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── Comps1_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly.
 * Takes the guest address of the script list and makes the pointer here. */
static inline void call_LoadGFXAnims_Comps1_LoadGFXAnims(u32 *scriptListAddr) {
    load_gfx_anim_list(scriptListAddr);
}

/* Look up the GFX animation script list for this Comps1 map variant and load it.
 * table_offset is the variant index already scaled to a word offset.
 * Every entry of the 16-entry table points to the same list (off_806DA50). */
void comps1_load_gfx_anims(u32 map_index) {
    /* no struct: table entry holding the address of a GFX animation script list */
    u32 *script_list_addr = off_806DA10[map_index];
    call_LoadGFXAnims_Comps1_LoadGFXAnims(script_list_addr);
}

/* Comps1_LoadGFXAnims(r1 = map variant index)
 * The original scales r1 in place (lsl r1, r1, #2), and LoadGFXAnims may hand
 * that value back untouched in r1, so the scaled offset must be in r1 at the call. */
Next Comps1_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2;
    comps1_load_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── Comps1_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_Comps1_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the background scrolling and animation for the current Comps1 map.
 * The two extra values are passed through the scroll callback setup to the
 * animation loader, whose result is returned. */
BGAnimLoadResult load_map_bg_anim_Comps1_LoadBGAnim(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    /* Per-map entry: three scroll callbacks, then the bits to turn on in the LCD control value. */
    const Rec_off_806DA90 *scroll_entry = &off_806DA90[map_number];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(scroll_entry->unk_00, scroll_entry->unk_04, scroll_entry->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_Comps1_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_entry->unk_0C);

    /* The map number is read again, then used to pick the map's animation list. */
    map_number = game_state->MapNumber;
    u32 anim_table_offset = map_number << 2;

    return load_bg_anim_data_LoadBGAnimData(off_806DB94[map_number], anim_table_offset, scroll.previous_handler,
                                            scroll.extra_a);
}

void load_comps1_bg_anim(void) {
    load_map_bg_anim_Comps1_LoadBGAnim(0, 0);
}

/* Comps1_LoadBGAnim(r10 = toolkit); r1-r3 are left as LoadBGAnimData sets them. */
Next Comps1_LoadBGAnim(void) {
    BGAnimLoadResult result = load_map_bg_anim_Comps1_LoadBGAnim(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── Comps1_UnkFunction_806dc0c ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
void do_nothing_nullsub_70(void);
StoryAdvanceResult_storyProgress_advance8Eto8F_806DC7A update_events_8e_8f(u32 mode, u32 sub_mode,
                                                                           u32 unchanged_address);
StoryFlagSwapResult swap_story_flags_8e_8f(u32 kind, u32 param, u32 incomingAddress);
FlagSwitchResult switch_event_8e_to_8f(u32 first, u32 second, u32 unchanged);

/* Comps1 maps whose entry in the handler table is not the empty routine. */
enum { MAP_ADVANCES_STORY_FLAGS = 1, MAP_SWAPS_STORY_FLAGS = 10, MAP_SWITCHES_STORY_FLAGS = 15 };

/* Set event flag 0x8E, clear event flag 0x8F, then run the current map's handler.
 * Returns the flag bit and flag byte address the handler leaves; a handler that
 * changes nothing leaves `arg1` and the address of the cleared flag's byte. */
static FlagSwitchResult comps1_run_map_handler(u32 arg0, u32 arg1) {
    story_flag_set_from_immediate(0, EVENT_8E);
    EventFlagByte cleared = story_flag_clear_from_immediate(0, EVENT_8F);

    FlagSwitchResult result = {arg1, cleared.address};

    switch (eToolkit.GameStatePtr->MapNumber) {
    case MAP_ADVANCES_STORY_FLAGS: {
        StoryAdvanceResult_storyProgress_advance8Eto8F_806DC7A advanced =
            update_events_8e_8f(arg0, arg1, cleared.address);
        result.flagMask = advanced.flag_mask;
        result.flagByteAddress = advanced.flag_address;
        break;
    }
    case MAP_SWAPS_STORY_FLAGS: {
        StoryFlagSwapResult swapped = swap_story_flags_8e_8f(arg0, arg1, cleared.address);
        result.flagMask = swapped.flagMask;
        result.flagByteAddress = swapped.flagAddress;
        break;
    }
    case MAP_SWITCHES_STORY_FLAGS:
        result = switch_event_8e_to_8f(arg0, arg1, cleared.address);
        break;
    default:
        /* every other map in the table has the empty handler; maps past the table do not occur */
        do_nothing_nullsub_70();
        break;
    }

    return result;
}

/* Comps1_UnkFunction_806dc0c(r0, r1, r10 = toolkit) -> r1 = flag bit, r3 = flag byte address */
Next Comps1_UnkFunction_806dc0c(void) {
    FlagSwitchResult result = comps1_run_map_handler(R0, R1);
    R1 = result.flagMask;
    R3 = result.flagByteAddress;
    RETURN_TO_CALLER();
}

/* ── nullsub_70 ── */
/* Empty stub: does nothing. */
void do_nothing_nullsub_70(void) {
}

/* nullsub_70() */
Next nullsub_70(void) {
    do_nothing_nullsub_70();
    RETURN_TO_CALLER();
}

/* ── storyProgress_advance8Eto8F_806DC7A ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

#define EVENT_8E 0x8E
#define EVENT_8F 0x8F

enum { STORY_PROGRESS_SKIP_MODE = 2, STORY_PROGRESS_SKIP_SUBMODE = 9 };

/* Advance story progress from event 0x8E to 0x8F unless the mode pair prevents it.
 * Returns the new event's flag bit and where it lives; when skipped, both values passed in come back unchanged. */
StoryAdvanceResult_storyProgress_advance8Eto8F_806DC7A update_events_8e_8f(u32 mode, u32 sub_mode,
                                                                           u32 unchanged_address) {
    if (mode == STORY_PROGRESS_SKIP_MODE && sub_mode == STORY_PROGRESS_SKIP_SUBMODE) {
        return (StoryAdvanceResult_storyProgress_advance8Eto8F_806DC7A){sub_mode, unchanged_address};
    }

    story_flag_clear_from_immediate(EVENT_8E >> 8, EVENT_8E & 0xFF);
    EventFlagByte flag = story_flag_set_from_immediate(EVENT_8F >> 8, EVENT_8F & 0xFF);
    return (StoryAdvanceResult_storyProgress_advance8Eto8F_806DC7A){flag.mask, flag.address};
}

Next storyProgress_advance8Eto8F_806DC7A(void) {
    StoryAdvanceResult_storyProgress_advance8Eto8F_806DC7A result = update_events_8e_8f(R0, R1, R3);
    R1 = result.flag_mask;
    R3 = result.flag_address;
    RETURN_TO_CALLER();
}

/* ── comps1_swapStoryFlags8E8FUnlessKind4_806DC98 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum { COMPS1_PRESERVE_STORY_FLAGS_KIND = 4, COMPS1_PRESERVE_STORY_FLAGS_PARAM = 0 };

/* Swap story flag 0x8E for 0x8F, except for the exempt kind and parameter pair. */
StoryFlagSwapResult swap_story_flags_8e_8f(u32 kind, u32 param, u32 incomingAddress) {
    if (kind == COMPS1_PRESERVE_STORY_FLAGS_KIND && param == COMPS1_PRESERVE_STORY_FLAGS_PARAM) {
        return (StoryFlagSwapResult){param, incomingAddress};
    }

    story_flag_clear_from_immediate(EVENT_8E >> 8, EVENT_8E & 0xFF);
    EventFlagByte setFlag = story_flag_set_from_immediate(EVENT_8F >> 8, EVENT_8F & 0xFF);
    return (StoryFlagSwapResult){setFlag.mask, setFlag.address};
}

Next comps1_swapStoryFlags8E8FUnlessKind4_806DC98(void) {
    StoryFlagSwapResult result = swap_story_flags_8e_8f(R0, R1, R3);
    R1 = result.flagMask;
    R3 = result.flagAddress;
    RETURN_TO_CALLER();
}

/* ── event_switchFlag8EToFlag8F_806DCB6 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum { SKIP_FLAG_SWITCH_FIRST_ARG = 5, SKIP_FLAG_SWITCH_SECOND_ARG = 0 };

/* Advance the story from EVENT_8E to EVENT_8F unless the arguments
 * match the exception that leaves both flags unchanged.
 * Returns the mask and byte address of the flag that was set; when nothing
 * is switched, the two values passed in come back unchanged. */
FlagSwitchResult switch_event_8e_to_8f(u32 first, u32 second, u32 unchanged) {
    if (first == SKIP_FLAG_SWITCH_FIRST_ARG && second == SKIP_FLAG_SWITCH_SECOND_ARG) {
        return (FlagSwitchResult){second, unchanged};
    }

    story_flag_clear_from_immediate(EVENT_8E >> 8, EVENT_8E & 0xFF);
    EventFlagByte set = story_flag_set_from_immediate(EVENT_8F >> 8, EVENT_8F & 0xFF);
    return (FlagSwitchResult){set.mask, set.address};
}

Next event_switchFlag8EToFlag8F_806DCB6(void) {
    FlagSwitchResult result = switch_event_8e_to_8f(R0, R1, R3);
    R1 = result.flagMask;
    R3 = result.flagByteAddress;
    RETURN_TO_CALLER();
}

/* ── Comps1_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Comps1 area: table of MapObjectSpawnData lists, one per map number. */
#define COMPS1_SPAWN_LIST_TABLE pt_806DCEC

/* Spawn the map objects for the current Comps1 map.
 * Looks up the spawn list for GameState.MapNumber and hands it to
 * SpawnObjectsFromList. */
void comps1_spawn_map_objects_for_map(u32 object) {
    GameState *gameState = eToolkit.GameStatePtr;
    u8 mapNumber = gameState->MapNumber;
    Rec_spawner_entry *spawnList = COMPS1_SPAWN_LIST_TABLE[mapNumber];

    spawn_objects_from_list(spawnList, object);
}

Next Comps1_SpawnMapObjectsForMap(void) {
    comps1_spawn_map_objects_for_map(R5);
    RETURN_TO_CALLER();
}

/* ── Comps2_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_comps2_bg_anim(void);
/* generated wrapper: Comps2_LoadBGAnim calls its typed function load_comps2_bg_anim directly (C values, no guest registers) */
static inline void call_Comps2_LoadBGAnim(void) {
    load_comps2_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_Comps2_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_Comps2_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_Comps2_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(u32 r5);
/* generated wrapper: Comps2_SpawnMapObjectsForMap calls its typed function spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap directly (C values, no guest registers) */
static inline void call_Comps2_SpawnMapObjectsForMap(u32 r5) {
    spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Comps2_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

void init_uncomp_sprite_state(u32 slot_value);

/* Load everything for the map named in the game state: warp data, BG animation, tiles,
 * coordinate events, camera, sprites, text archives and map objects. */
void enter_map_group_Comps2_EnterMapGroup(GameState *game_state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;

    /* Point the warp state at this map's warp data. */
    u32 warp_map_number = game_state->MapNumber;
    warp->WarpDataPtr = off_806FA98[warp_map_number];
    call_Comps2_LoadBGAnim();

    /* The map IDs are re-read from the game state before each use. */
    u32 group = game_state->MapGroup;
    u32 number = game_state->MapNumber;
    call_initMapTilesState_803037c_Comps2_EnterMapGroup(group, number);

    group = game_state->MapGroup;
    number = game_state->MapNumber;
    /* The warp table byte offset and the toolkit address are handed on too. */
    decompress_coord_event(group, number);

    u32 player_x = game_state->PlayerX;
    u32 player_y = game_state->PlayerY;
    u32 player_z = game_state->PlayerZ;
    group = game_state->MapGroup;
    number = game_state->MapNumber;
    camera_init(player_x, player_y, player_z, group, number);
    call_decompAndCopyMapTiles_8030472_Comps2_EnterMapGroup();

    /* Set up the sprite decompression buffer (unk_2037800), then load this map's sprites. */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    number = game_state->MapNumber;
    call_uncompSprite_8002906_Comps2_EnterMapGroup(off_806FC6C[number]);

    GameState *current_state = chatbox_uncomp_map_text_archives(game_state);
    call_Comps2_SpawnMapObjectsForMap((uintptr_t)current_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Comps2_EnterMapGroup();
}

/* Comps2_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next Comps2_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    enter_map_group_Comps2_EnterMapGroup(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── Comps2_LoadGFXAnims ── */
u32 load_gfx_anim_list(u32 *gfxAnimList);

#define Comps2GfxAnimLists ((u32 *const *)(uintptr_t)A_off_806FD0C) /* one animation script list per variant */

/* Start the GFX animation scripts of one Comps2 component. All entries name the same list. */
void comps2_load_gfx_anims(u32 variant) {
    load_gfx_anim_list(Comps2GfxAnimLists[variant]);
}

/* Comps2_LoadGFXAnims(r1 = variant); loading an animation leaves the caller's r8, r9 and r12 in r1 to r3 */
Next Comps2_LoadGFXAnims(void) {
    comps2_load_gfx_anims(R1);
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── Comps2_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_Comps2_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the current Comps2 (computer area) map's background: install its BG
 * scroll callbacks, enable its extra LCD control bits and load its BG animation.
 * The two extra values are handed through the scroll callback installation. */
BGAnimLoadResult setup_comps2_background(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    /* Per-map entry: three BG scroll callbacks and LCD control bits. */
    const Rec_off_806FD8C *scroll_entry = &off_806FD8C[game_state->MapNumber];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(scroll_entry->unk_00, scroll_entry->unk_04, scroll_entry->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_Comps2_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_entry->unk_0C);

    /* The map number is read again to pick the animation data. */
    u32 map = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_806FE90[map], map * sizeof(u32), scroll.previous_handler,
                                            scroll.extra_a);
}

/* Set up the current Comps2 map's background, for callers that use none of the leftover values. */
void load_comps2_bg_anim(void) {
    setup_comps2_background(0, 0);
}

/* Comps2_LoadBGAnim(r10 = toolkit) -> r1-r3 as LoadBGAnimData returns them. */
Next Comps2_LoadBGAnim(void) {
    BGAnimLoadResult result = setup_comps2_background(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── Comps2_UnkFunction_806ff08 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
StoryFlagSwapResult_ow_swapStoryFlags swap_story_flags(u32 area, u32 sub_area, u32 untouched_value);
StoryFlagSwapResult_comps2_swapStoryFlags8E8FUnlessSaved_806FF94 update_event_flags_8e_8f_sub_806FF94(u32 mode,
                                                                                                      u32 submode,
                                                                                                      u32 flag_address);
void do_nothing_nullsub_27(void);
FlagSwapResult swap_event_8e_for_8f(u32 mapGroup, u32 mapNumber, u32 unchangedAddress);

enum {
    /* story flags (low byte; the high byte is 0) put in their default state before the map's handler */
    ENTRY_SET_STORY_FLAG = 0x8E,
    ENTRY_CLEARED_STORY_FLAG = 0x8F,
    /* byte offsets of the handler table entries that do real work */
    HANDLER_SWAP_STORY_FLAGS = 0,
    HANDLER_SWAP_UNLESS_SAVED = 4,
    HANDLER_SWAP_8E_FOR_8F = 32
};

typedef struct {
    u32 flag_mask;    /* what the handler leaves; the incoming map number if it does nothing */
    u32 flag_address; /* the set flag's byte; the cleared flag's byte if the handler sets none */
} MapStoryFlagsResult;

/* Set story flag 0x8E, clear 0x8F, then run this area's handler for the
 * current map (only maps 0, 1 and 8 do real work, the rest are empty). */
static MapStoryFlagsResult update_map_story_flags(u32 map_group, u32 map_number) {
    story_flag_set_from_immediate(0, ENTRY_SET_STORY_FLAG);
    EventFlagByte cleared = story_flag_clear_from_immediate(0, ENTRY_CLEARED_STORY_FLAG);

    MapStoryFlagsResult result = {map_number, cleared.address};
    u32 table_offset = eToolkit.GameStatePtr->MapNumber << 2;
    switch (table_offset) {
    case HANDLER_SWAP_STORY_FLAGS: {
        StoryFlagSwapResult_ow_swapStoryFlags swapped = swap_story_flags(map_group, map_number, result.flag_address);
        result.flag_mask = swapped.flag_mask;
        result.flag_address = swapped.flag_address;
        break;
    }
    case HANDLER_SWAP_UNLESS_SAVED: {
        StoryFlagSwapResult_comps2_swapStoryFlags8E8FUnlessSaved_806FF94 swapped =
            update_event_flags_8e_8f_sub_806FF94(map_group, map_number, result.flag_address);
        result.flag_mask = swapped.value;
        result.flag_address = swapped.flag_address;
        break;
    }
    case HANDLER_SWAP_8E_FOR_8F: {
        FlagSwapResult swapped = swap_event_8e_for_8f(map_group, map_number, result.flag_address);
        result.flag_mask = swapped.flagMask;
        result.flag_address = swapped.flagAddress;
        break;
    }
    default:
        /* every other entry of the 16 is the empty routine; past the table is out of domain */
        do_nothing_nullsub_27();
        break;
    }
    return result;
}

/* Comps2_UnkFunction_806ff08(r0, r1 = handler args, r10 = toolkit) -> r1, r3 */
Next Comps2_UnkFunction_806ff08(void) {
    MapStoryFlagsResult result = update_map_story_flags(R0, R1);
    R1 = result.flag_mask;
    R3 = result.flag_address;
    RETURN_TO_CALLER();
}

/* ── nullsub_27 ── */
/* An empty routine in the original game: does nothing. */
void do_nothing_nullsub_27(void) {
}

/* nullsub_27() */
Next nullsub_27(void) {
    do_nothing_nullsub_27();
    RETURN_TO_CALLER();
}

/* ── ow_swapStoryFlags ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum { STORY_FLAG_SWAP_EXCLUDED_AREA = 2, STORY_FLAG_SWAP_EXCLUDED_SUB_AREA = 0xA };

/* Advance story progress except on the map that preserves the current flags. */
StoryFlagSwapResult_ow_swapStoryFlags swap_story_flags(u32 area, u32 sub_area, u32 untouched_value) {
    StoryFlagSwapResult_ow_swapStoryFlags result = {sub_area, untouched_value};

    if (area == STORY_FLAG_SWAP_EXCLUDED_AREA && sub_area == STORY_FLAG_SWAP_EXCLUDED_SUB_AREA) {
        return result;
    }

    story_flag_clear_from_immediate(0, EVENT_8E);
    EventFlagByte set_flag = story_flag_set_from_immediate(0, EVENT_8F);
    result.flag_mask = set_flag.mask;
    result.flag_address = set_flag.address;
    return result;
}

Next ow_swapStoryFlags(void) {
    StoryFlagSwapResult_ow_swapStoryFlags result = swap_story_flags(R0, R1, R3);
    R1 = result.flag_mask;
    R3 = result.flag_address;
    RETURN_TO_CALLER();
}

/* ── comps2_swapStoryFlags8E8FUnlessSaved_806FF94 ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

/* The (mode, submode) pair in which a saved real-world position keeps the flags as they are. */
enum { KEEP_FLAGS_MODE = 3, KEEP_FLAGS_SUBMODE = 2 };

/* What the flag swap leaves for its caller. */

/* Clear story flag 8E and set story flag 8F.
 * Skipped in the keep-flags (mode, submode) when a real-world Z position is saved. */
StoryFlagSwapResult_comps2_swapStoryFlags8E8FUnlessSaved_806FF94 update_event_flags_8e_8f_sub_806FF94(
    u32 mode, u32 submode, u32 flag_address) {
    if (mode == KEEP_FLAGS_MODE && submode == KEEP_FLAGS_SUBMODE) {
        GameState *state = eToolkit.GameStatePtr;

        if (state->SavedRealWorldZ != 0) {
            return (StoryFlagSwapResult_comps2_swapStoryFlags8E8FUnlessSaved_806FF94){(uintptr_t)state, flag_address};
        }
    }

    story_flag_clear_from_immediate(EVENT_8E >> 8, EVENT_8E & 0xFF);
    EventFlagByte set_flag = story_flag_set_from_immediate(EVENT_8F >> 8, EVENT_8F & 0xFF);
    return (StoryFlagSwapResult_comps2_swapStoryFlags8E8FUnlessSaved_806FF94){set_flag.mask, set_flag.address};
}

/* comps2_swapStoryFlags8E8FUnlessSaved_806FF94(r0 = mode, r1 = submode, r10 = toolkit) -> r1, r3 */
Next comps2_swapStoryFlags8E8FUnlessSaved_806FF94(void) {
    StoryFlagSwapResult_comps2_swapStoryFlags8E8FUnlessSaved_806FF94 result =
        update_event_flags_8e_8f_sub_806FF94(R0, R1, R3);
    R1 = result.value;
    R3 = result.flag_address;
    RETURN_TO_CALLER();
}

/* ── story_swapFlag8EFor8F_806FFBC ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum { STORY_FLAG_SWAP_EXCLUDED_MAP_GROUP = 3, STORY_FLAG_SWAP_EXCLUDED_MAP_NUMBER = 4 };

/* Swap story flag 0x8E for 0x8F, leaving both unchanged on the excluded map. */
FlagSwapResult swap_event_8e_for_8f(u32 mapGroup, u32 mapNumber, u32 unchangedAddress) {
    if (mapGroup == STORY_FLAG_SWAP_EXCLUDED_MAP_GROUP && mapNumber == STORY_FLAG_SWAP_EXCLUDED_MAP_NUMBER) {
        return (FlagSwapResult){mapNumber, unchangedAddress};
    }

    story_flag_clear_from_immediate(EVENT_8E >> 8, EVENT_8E & 0xFF);
    EventFlagByte setFlag = story_flag_set_from_immediate(EVENT_8F >> 8, EVENT_8F & 0xFF);
    return (FlagSwapResult){setFlag.mask, setFlag.address};
}

Next story_swapFlag8EFor8F_806FFBC(void) {
    FlagSwapResult result = swap_event_8e_for_8f(R0, R1, R3);
    R1 = result.flagMask;
    R3 = result.flagAddress;
    RETURN_TO_CALLER();
}

/* ── Comps2_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects listed for the current map number.
 * The table is indexed by map number only, not by map group. */
void spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = pt_806FFF4[map_number];

    spawn_objects_from_list(spawn_list, object);
}

/* Comps2_SpawnMapObjectsForMap(r5) */
Next Comps2_SpawnMapObjectsForMap(void) {
    spawn_map_objects_for_map_Comps2_SpawnMapObjectsForMap(R5);
    RETURN_TO_CALLER();
}
