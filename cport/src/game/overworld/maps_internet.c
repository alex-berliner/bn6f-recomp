/*
 * overworld/maps_internet.c
 * Entry code of the internet areas.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── CentralArea_EnterMapGroup ── */
void central_area_load_bg_anim(void);
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);
void spawn_central_area_map_objects(u32 game_state);
void try_start_cutscene_on_map_enter_after_jack_in(void);

/* Enter one of the Central Area maps: point the warp data at this map's entry,
 * load the BG animation, map tiles, coordinate events, camera, map sprites,
 * text archives and map objects, then start a jack-in cutscene if one is due.
 * The values carried through the camera setup are returned to the caller. */

/* Per-map pointers to this group's warp data (indexed by map number). */
#define CENTRAL_AREA_WARP_DATA_TABLE off_8071584
/* Per-map SpriteLoadData lists (byte_8071BC0, byte_8071BCA, byte_8071BD2). */
#define CENTRAL_AREA_SPRITE_LOAD_TABLE off_8071BB4
/* Uncompressed-sprite state buffer (unk_2037800). */
#define UNCOMP_SPRITE_STATE_BUFFER A_eT4BattleObject20_LinkedList_Prev

void central_area_enter_map_group(GameState *game_state) {
    WarpDataEntry *const *warp_data_table = CENTRAL_AREA_WARP_DATA_TABLE;
    const u32 *sprite_load_table = CENTRAL_AREA_SPRITE_LOAD_TABLE;
    u32 map_number = game_state->MapNumber;
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;

    /* Select the warp data for the current map. */
    warp->WarpDataPtr = warp_data_table[map_number];

    central_area_load_bg_anim();

    init_map_tiles_state(game_state->MapGroup, game_state->MapNumber);
    decompress_coord_event(game_state->MapGroup, game_state->MapNumber);

    /* Centre the camera on the player. */
    camera_init(game_state->PlayerX, game_state->PlayerY, game_state->PlayerZ, game_state->MapGroup,
                game_state->MapNumber);
    decomp_and_copy_map_tiles();

    /* Load this map's sprites (NetCafe sign and similar). */
    init_uncomp_sprite_state(UNCOMP_SPRITE_STATE_BUFFER);
    map_number = game_state->MapNumber;
    uncomp_sprite_list(sprite_load_table[map_number]);

    chatbox_uncomp_map_text_archives(game_state);
    spawn_central_area_map_objects((uintptr_t)game_state);
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* CentralArea_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next CentralArea_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    central_area_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── CentralArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_CentralArea_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* The generated wrapper call_LoadGFXAnims_CentralArea_LoadGFXAnims(u32 r0) comes from the tool and is not defined here.
 * It runs LoadGFXAnims with r0 = the guest address of an animation script list. */

/* Start the background/tile animations for one Central Area map.
 * map_index selects that map's list of GFX anim scripts (terminated by -1)
 * from the per-map pointer table. The table holds guest addresses, which
 * LoadGFXAnims takes directly, so no address conversion is needed here. */
void load_central_area_gfx_anims(u32 map_index) {
    u32 *anim_script_list = off_8071BF8[map_index];

    call_LoadGFXAnims_CentralArea_LoadGFXAnims(anim_script_list);
}

/* CentralArea_LoadGFXAnims(r1 = map index within Central Area) */
Next CentralArea_LoadGFXAnims(void) {
    u32 map_index = R1;

    /* r1 is an output: it holds the table offset going into LoadGFXAnims,
     * and stays that way if LoadGFXAnims does not overwrite it. */
    R1 = map_index * sizeof(u32);
    load_central_area_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── CentralArea_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_CentralArea_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Install the current Central Area map's background scroll callbacks,
 * enable its extra LCD control bits and load its animated-background data.
 * The two extra values are only handed through the scroll callback setup;
 * the result is that of the background animation load. */
BGAnimLoadResult load_central_area_bg(u32 extraA, u32 extraB) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapNumber = gameState->MapNumber;

    /* Per-map entry: two scroll callbacks, the HBlank callback and the LCD control bits. */
    const Rec_off_8071C68 *scrollEntry = &off_8071C68[mapNumber];
    BGScrollResult scroll =
        set_bg_scroll_callbacks(scrollEntry->unk_00, scrollEntry->unk_04, scrollEntry->unk_08, extraA, extraB);

    u32 lcdControl = call_GetRenderInfoLCDControl_CentralArea_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcdControl | scrollEntry->unk_0C);

    /* The map number is re-read, as the original does. */
    mapNumber = gameState->MapNumber;
    /* The animation table holds plain u32 addresses. */
    Rec_load_bg_anim_data_anim *anim = off_8071C9C[mapNumber];
    return load_bg_anim_data_LoadBGAnimData(anim, mapNumber << 2, /* byte offset into the animation table */
                                            scroll.previous_handler, scroll.extra_a);
}

void central_area_load_bg_anim(void) {
    load_central_area_bg(0, 0);
}

/* CentralArea_LoadBGAnim(r10 = toolkit) -> r1-r3 as left by LoadBGAnimData */
Next CentralArea_LoadBGAnim(void) {
    BGAnimLoadResult result = load_central_area_bg(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── CentralArea_UnkFunction_8071cc4 ── */
void nullsub_71_body(void);
void do_nothing_nullsub_72(void);
void nullsub_73_body(void);

/* Map numbers that have an entry in the Central Area hook table. */
enum { CENTRAL_AREA_MAP_1 = 0, CENTRAL_AREA_MAP_2 = 1, CENTRAL_AREA_MAP_3 = 2 };

/* Run the Central Area hook for the current map, chosen by map number.
 * All three hooks are empty routines in this version. */
static void run_central_area_map_hook(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    switch (game_state->MapNumber) {
    case CENTRAL_AREA_MAP_1:
        nullsub_71_body();
        break;
    case CENTRAL_AREA_MAP_2:
        do_nothing_nullsub_72();
        break;
    case CENTRAL_AREA_MAP_3:
        nullsub_73_body();
        break;
    default:
        break; /* past the end of the hook table: not a valid map here */
    }
}

/* CentralArea_UnkFunction_8071cc4() */
Next CentralArea_UnkFunction_8071cc4(void) {
    run_central_area_map_hook();
    RETURN_TO_CALLER();
}

/* ── nullsub_71 ── */
/* nullsub_71: an empty handler that does nothing and returns. */
void nullsub_71_body(void) {
}

/* nullsub_71() -> nothing */
Next nullsub_71(void) {
    nullsub_71_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_72 ── */
/* Intentionally does nothing: an empty stub left in the original game. */
void do_nothing_nullsub_72(void) {
}

/* nullsub_72() */
Next nullsub_72(void) {
    do_nothing_nullsub_72();
    RETURN_TO_CALLER();
}

/* ── nullsub_73 ── */
/* Empty stub: the original returns immediately without reading or writing anything. */
void nullsub_73_body(void) {
}

/* nullsub_73() -> nothing */
Next nullsub_73(void) {
    nullsub_73_body();
    RETURN_TO_CALLER();
}

/* ── CentralArea_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects belonging to the current Central Area map.
 * off_8071D08 holds one MapObjectSpawnData list pointer per map number. */
void spawn_central_area_map_objects(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = off_8071D08[map_number];

    spawn_objects_from_list(spawn_list, object);
}

Next CentralArea_SpawnMapObjectsForMap(void) {
    spawn_central_area_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── camera_tickRaiseTimer_8072B54 ── */
CameraRaiseResult camera_raiseYWithLimit_core(u32 candidateY, u32 companionValue);

enum {
    CAMERA_RAISE_INTERVAL = 10, /* frames between camera raises */
    CAMERA_RAISE_CANDIDATE_Y = 0,
    CAMERA_RAISE_COMPANION_VALUE = 4 /* stored along with the Y limit when it is updated */
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[0x38];
    u32 CameraRaiseTimer;
} CameraRaiseState;

/* What the camera raise leaves behind; unchanged on frames without a raise. */
typedef struct {
    u32 companionValue;
    u32 cameraPtr;
    u32 previousLimitY;
} CameraTimerResult;

/* Count frames on the camera raise timer; every CAMERA_RAISE_INTERVAL frames
 * raise the camera Y (within its limit) and restart the count. */
static CameraTimerResult tick_camera_raise_timer(u32 companionValue, u32 cameraPtr, u32 previousLimitY) {
    CameraRaiseState *state = (CameraRaiseState *)eToolkit.S2001c04_Ptr;
    CameraTimerResult result = {companionValue, cameraPtr, previousLimitY};
    s32 timer = state->CameraRaiseTimer + 1;

    if (timer >= CAMERA_RAISE_INTERVAL) {
        CameraRaiseResult raise = camera_raiseYWithLimit_core(CAMERA_RAISE_CANDIDATE_Y, CAMERA_RAISE_COMPANION_VALUE);
        result.companionValue = CAMERA_RAISE_COMPANION_VALUE;
        result.cameraPtr = raise.cameraPtr;
        result.previousLimitY = raise.previousLimitY;
        timer = 0;
    }
    state->CameraRaiseTimer = timer;
    return result;
}

/* camera_tickRaiseTimer_8072B54(r10 = toolkit) */
Next camera_tickRaiseTimer_8072B54(void) {
    CameraTimerResult result = tick_camera_raise_timer(R1, R2, R3);
    R1 = result.companionValue;
    R2 = result.cameraPtr;
    R3 = result.previousLimitY;
    RETURN_TO_CALLER();
}

/* ── ow_tickAdvanceSoundEffect_8072B70 ── */
PlayerAdvanceCheck check_player_advance(void);
RngStep advance_rng_GetRNG(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* A new countdown is 0x258..0x457 frames */
enum { SOUND_TIMER_MIN = 0x258, SOUND_TIMER_SPREAD = 0x1FF };

/* S2001c04 layout as this function uses it: frames until the next sound effect */
typedef struct {
    u8 pad_00[0x3C];
    s32 SoundTimer;
} SoundTimerState;

/* While the player can advance forward, tick the sound timer down. Once it runs
 * out, restart it with a random delay and play entry `soundIndex` of the sound
 * effect table. The outputs are the minimum delay
 * and the two intermediate values of the RNG step after a restart, else what the advance check worked with. */
static void tick_advance_sound(u32 soundIndex, u32 *delayMin, u32 *rngShifted, u32 *rngSignBit) {
    SoundTimerState *state = (SoundTimerState *)eToolkit.S2001c04_Ptr;

    PlayerAdvanceCheck advance = check_player_advance();
    *delayMin = advance.compared_with;
    *rngSignBit = advance.flag_address;
    if (!advance.allowed) {
        return;
    }

    if (state->SoundTimer > 0) {
        state->SoundTimer--;
        return;
    }

    RngStep rng = advance_rng_GetRNG();
    state->SoundTimer = (rng.result & SOUND_TIMER_SPREAD) + SOUND_TIMER_MIN;

    /* the shifted old seed from the RNG step is passed on as the sound parameter */
    play_sound_effect(byte_8072BC0[soundIndex], rng.shifted);

    *delayMin = SOUND_TIMER_MIN;
    *rngShifted = rng.shifted;
    *rngSignBit = rng.signBit;
}

/* ow_tickAdvanceSoundEffect_8072B70(r0 = sound table index, r10 = toolkit) -> r1, r2, r3 */
Next ow_tickAdvanceSoundEffect_8072B70(void) {
    /* the callees overwrite r4, r5 and r7, which the original saves and restores */
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    tick_advance_sound(R0, &R1, &R2, &R3);
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_8072BA4 ── */
/* The work struct behind the toolkit's S2001c04 pointer; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x38];
    u32 unk_38;
    u32 unk_3C;
} S2001c04ResetRecord;

enum { UNK_38_RESET_VALUE = 0, UNK_3C_RESET_VALUE = 0x10 };

/* Reset two words of the S2001c04 work struct. */
static void reset_s2001c04_fields(void) {
    S2001c04ResetRecord *work = (S2001c04ResetRecord *)eToolkit.S2001c04_Ptr;
    work->unk_3C = UNK_3C_RESET_VALUE;
    work->unk_38 = UNK_38_RESET_VALUE;
}

/* Entry point: takes no arguments and returns no result. */
Next sub_8072BA4(void) {
    reset_s2001c04_fields();
    RETURN_TO_CALLER();
}

/* ── toolkit_setPtr10Words74And78_8073EE4 ── */
/* layout as this function uses it: two mask words in the cutscene state block */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
    u32 unk_78;
} CutsceneStateMaskWords;

enum { CUTSCENE_INITIAL_MASK_74 = 2 << 16, CUTSCENE_INITIAL_MASK_78 = 1 << 13 };

u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* Sets the two mask words of the cutscene state block, then clears byte 0x19 of the NPC. */
static void set_cutscene_masks_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneStateMaskWords *state = (CutsceneStateMaskWords *)eToolkit.CutsceneStatePtr;
    state->unk_74 = CUTSCENE_INITIAL_MASK_74;
    state->unk_78 = CUTSCENE_INITIAL_MASK_78;
    clear_npc_byte_19(npc);
}

Next toolkit_setPtr10Words74And78_8073EE4(void) {
    cpu.c = 0;
    set_cutscene_masks_and_clear_npc_byte(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── npc_applyDecreasingStepToField2C_8073EFC ── */
/* Cutscene state, layout as this function uses it: the per-frame amount added to an NPC's Z
 * and how much that amount drops on each call. */
typedef struct {
    u8 pad_00[0x74];
    u32 ZSpeed;
    u32 ZDecel;
} CutsceneZMotion;

u32 clear_npc_byte_19(OverworldNPCObject *npc);

typedef struct {
    u32 value; /* new Z word, or the result of clearing the NPC's byte once the speed runs out */
    u32 speed; /* speed after deceleration */
    u32 decel; /* amount subtracted from the speed */
} DecelStepResult;

/* Slow the speed down, move the NPC's Z by it, and once the speed is no
 * longer positive clear the NPC's byte at 0x19. */
static DecelStepResult step_decelerating_value(OverworldNPCObject *npc) {
    CutsceneZMotion *motion = (CutsceneZMotion *)eToolkit.CutsceneStatePtr;
    u32 *zWord = (u32 *)&npc->Z; /* the whole word starting at Z is advanced */
    u32 z = *zWord;
    DecelStepResult result;

    result.speed = motion->ZSpeed;
    result.decel = motion->ZDecel;
    result.speed -= result.decel;
    motion->ZSpeed = result.speed;

    z += result.speed;
    *zWord = z;

    if ((s32)result.speed > 0) {
        result.value = z;
    } else {
        result.value = clear_npc_byte_19(npc);
    }
    return result;
}

Next npc_applyDecreasingStepToField2C_8073EFC(void) {
    DecelStepResult result = step_decelerating_value(G(OverworldNPCObject, R5));
    R2 = result.decel;
    RETURN_TO_CALLER();
}

/* ── SeasideArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_seaside_area_bg_anim(void);
/* generated wrapper: SeasideArea_LoadBGAnim calls its typed function load_seaside_area_bg_anim directly (C values, no guest registers) */
static inline void call_SeasideArea_LoadBGAnim(void) {
    load_seaside_area_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_SeasideArea_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_SeasideArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_SeasideArea_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void seaside_area_spawn_map_objects(u32 r5);
/* generated wrapper: SeasideArea_SpawnMapObjectsForMap calls its typed function seaside_area_spawn_map_objects directly (C values, no guest registers) */
static inline void call_SeasideArea_SpawnMapObjectsForMap(u32 r5) {
    seaside_area_spawn_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SeasideArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Load everything for the Seaside Area map the player is entering: warp data,
 * background animation, map tiles, coordinate events, camera, sprites, text
 * and map objects, then start any post-jack-in cutscene. */
void enter_seaside_map_group(GameState *game_state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 map_number = game_state->MapNumber;

    /* per-map warp table */
    warp->WarpDataPtr = off_8074F30[map_number];

    call_SeasideArea_LoadBGAnim();
    call_initMapTilesState_803037c_SeasideArea_EnterMapGroup(game_state->MapGroup, game_state->MapNumber);
    decompress_coord_event(game_state->MapGroup, game_state->MapNumber);
    camera_init(game_state->PlayerX, game_state->PlayerY, game_state->PlayerZ, game_state->MapGroup,
                game_state->MapNumber);
    call_decompAndCopyMapTiles_8030472_SeasideArea_EnterMapGroup();

    /* load the sprite list for this map */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    u32 sprite_list = off_80754B0[game_state->MapNumber];
    call_uncompSprite_8002906_SeasideArea_EnterMapGroup(sprite_list);

    game_state = chatbox_uncomp_map_text_archives(game_state);
    call_SeasideArea_SpawnMapObjectsForMap((uintptr_t)game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SeasideArea_EnterMapGroup();
}

/* SeasideArea_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next SeasideArea_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    enter_seaside_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── SeasideArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_SeasideArea_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Load the animated-tile script list for one Seaside area variant.
 * off_80754F4 is a table of three script-list pointers; each list is an
 * 0xFFFFFFFF-terminated array of GFXAnimScript pointers. variant_offset
 * (variant * 4) selects the list. */
void load_seaside_gfx_anims(u32 map_index) {
    u32 *script_list = off_80754F4[map_index];
    call_LoadGFXAnims_SeasideArea_LoadGFXAnims(script_list);
}

/* SeasideArea_LoadGFXAnims(variant): the variant index is scaled by 4 before the
 * call, and LoadGFXAnims can leave it unchanged, so the scaled value must be in
 * the register when LoadGFXAnims runs. */
Next SeasideArea_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 =
        map_index
        << 2; /* register form: the scaled variant offset stays in the register because LoadGFXAnims can leave it unchanged */
    load_seaside_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── SeasideArea_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_SeasideArea_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the background of the current Seaside Area map: install its scroll callbacks,
 * enable its LCD control bits and load its BG tile animation.
 * The two extra values are handed through the callees and come back in the result when unchanged. */
BGAnimLoadResult setup_seaside_area_bg(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    Rec_off_8075568 *setup = &off_8075568[game_state->MapNumber];

    BGScrollResult scroll = set_bg_scroll_callbacks(setup->unk_00, setup->unk_04, setup->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_SeasideArea_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | setup->unk_0C);

    /* The map number is read again to pick the animation data. */
    u32 map = game_state->MapNumber;
    u32 table_offset = map << 2;
    /* one animation data pointer per map */
    Rec_load_bg_anim_data_anim *const *anim_table = (Rec_load_bg_anim_data_anim *const *)off_807559C;
    return load_bg_anim_data_LoadBGAnimData(anim_table[map], table_offset, scroll.previous_handler, scroll.extra_a);
}

/* Background setup for callers that need none of the handed-through values. */
void load_seaside_area_bg_anim(void) {
    setup_seaside_area_bg(0, 0);
}

/* SeasideArea_LoadBGAnim(r10 = toolkit) */
Next SeasideArea_LoadBGAnim(void) {
    BGAnimLoadResult loaded = setup_seaside_area_bg(R3, R4);
    R1 = loaded.load_word;
    R2 = loaded.load_address;
    R3 = loaded.anim_result;
    RETURN_TO_CALLER();
}

/* ── SeasideArea_UnkFunction_80755c4 ── */
void nullsub_74_noop(void);
void do_nothing_75(void);
void do_nothing_nullsub_76(void);

/* Map numbers within Seaside Area, one per handler. */
enum { SEASIDE_AREA_1, SEASIDE_AREA_2, SEASIDE_AREA_3 };

/* Run the Seaside Area handler for the current map number.
 * All three handlers do nothing. */
static void run_seaside_map_handler(void) {
    switch (eToolkit.GameStatePtr->MapNumber) {
    case SEASIDE_AREA_1:
        nullsub_74_noop();
        break;
    case SEASIDE_AREA_2:
        do_nothing_75();
        break;
    case SEASIDE_AREA_3:
        do_nothing_nullsub_76();
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* SeasideArea_UnkFunction_80755c4() */
Next SeasideArea_UnkFunction_80755c4(void) {
    run_seaside_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_74 ── */
/* Empty stub: does nothing in game terms. */
void nullsub_74_noop(void) {
}

/* nullsub_74() -> nothing */
Next nullsub_74(void) {
    nullsub_74_noop();
    RETURN_TO_CALLER();
}

/* ── nullsub_75 ── */
/* Empty hook: the game calls this where it has nothing to do, and it returns at once. */
void do_nothing_75(void) {
}

/* nullsub_75() */
Next nullsub_75(void) {
    do_nothing_75();
    RETURN_TO_CALLER();
}

/* ── nullsub_76 ── */
/* Empty stub: the game calls it, but it has no effect. */
void do_nothing_nullsub_76(void) {
}

/* nullsub_76() */
Next nullsub_76(void) {
    do_nothing_nullsub_76();
    RETURN_TO_CALLER();
}

/* ── SeasideArea_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Per-map spawn lists for the Seaside area, indexed by map number. */
#define SEASIDE_AREA_MAP_SPAWN_LISTS off_8075608

/* Spawn the map objects for the current Seaside map. The pointer table is read with
 * the raw map number, as the original does (no bounds check). */
void seaside_area_spawn_map_objects(u32 object) {
    GameState *gameState = eToolkit.GameStatePtr;
    u8 mapNumber = gameState->MapNumber;
    Rec_spawner_entry *spawnList = SEASIDE_AREA_MAP_SPAWN_LISTS[mapNumber];
    spawn_objects_from_list(spawnList, object);
}

/* SeasideArea_SpawnMapObjectsForMap(r5 = object passed through to the spawner) */
Next SeasideArea_SpawnMapObjectsForMap(void) {
    seaside_area_spawn_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── GreenArea_EnterMapGroup ── */
void green_area_load_bg_anim(void);
void init_map_tiles_state(u32 map_group, u32 map_number);
void decomp_and_copy_map_tiles(void);
void init_uncomp_sprite_state(u32 slot_value);
u32 uncomp_sprite_list(u32 sprite_load);
GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_green_area_map_objects(u32 r5);
/* generated wrapper: GreenArea_SpawnMapObjectsForMap calls its typed function spawn_green_area_map_objects directly (C values, no guest registers) */
static inline void call_GreenArea_SpawnMapObjectsForMap(u32 r5) {
    spawn_green_area_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GreenArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Set up a Green Area map on entry: remember its warp data, load its graphics,
 * collision/event data, camera, sprites, text and map objects, then start any
 * cutscene that should play after jacking in. */
void green_area_enter_map_group(GameState *game_state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 map_number = game_state->MapNumber;

    /* per-map warp data table */
    warp->WarpDataPtr = off_8077618[map_number];

    green_area_load_bg_anim();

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

    /* map sprites: state buffer, then this map's sprite load list */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    map_number = game_state->MapNumber;
    uncomp_sprite_list(off_8077D64[map_number]);

    game_state = chatbox_uncomp_map_text_archives(game_state);
    call_GreenArea_SpawnMapObjectsForMap((uintptr_t)game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GreenArea_EnterMapGroup();
}

/* GreenArea_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next GreenArea_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    green_area_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── GreenArea_LoadGFXAnims ── */
u32 load_gfx_anim_list(u32 *gfxAnimList);

#define GreenAreaGfxAnimLists ((u32 *const *)(uintptr_t)A_off_8077D9C) /* one animation script list per variant */

/* Start the animated tile graphics for one Green Area map: each list ends with a negative entry. */
void green_area_load_gfx_anims(u32 variant) {
    load_gfx_anim_list(GreenAreaGfxAnimLists[variant]);
}

/* GreenArea_LoadGFXAnims(r1 = variant); loading an animation leaves the caller's r8, r9 and r12 in r1 to r3 */
Next GreenArea_LoadGFXAnims(void) {
    green_area_load_gfx_anims(R1);
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── GreenArea_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_GreenArea_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up a Green Area map's background: install its BG scroll callbacks,
 * turn on its extra LCD control bits and start its background tile animation.
 * The two extra values are handed through the callback installation; the result
 * is what loading the animation leaves behind. */
BGAnimLoadResult load_green_area_background(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    const Rec_off_8077E18 *scroll_setup = &off_8077E18[game_state->MapNumber];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(scroll_setup->unk_00, scroll_setup->unk_04, scroll_setup->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_GreenArea_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_setup->unk_0C);

    /* The map number is read again to pick the map's animation list. */
    u32 map_number = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_8077E3C[map_number], map_number * sizeof(off_8077E3C[0]),
                                            scroll.previous_handler, scroll.extra_a);
}

/* Set up the current Green Area map's background. */
void green_area_load_bg_anim(void) {
    load_green_area_background(0, 0);
}

/* GreenArea_LoadBGAnim(r10 = toolkit). r1-r3 are left as LoadBGAnimData sets them. */
Next GreenArea_LoadBGAnim(void) {
    BGAnimLoadResult result = load_green_area_background(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── GreenArea_UnkFunction_8077e60 ── */
/* the handlers of off_8077E78 (typed functions, called directly) */
void do_nothing_nullsub_77(void);
void do_nothing_nullsub_78(void);
/* Selectors of off_8077E78 (an index; the ROM words, in order: 0x08077e81, 0x08077e83). */
enum {
    RUN_NULLSUB_77 = 0,
    RUN_NULLSUB_78 = 1,
};

/* Run the per-map handler for the current Green Area map: the table at off_8077E78 holds one handler
 * per map number. */
static void run_green_area_map_handler(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapNumber = gameState->MapNumber;
    switch (mapNumber) {
    case RUN_NULLSUB_77:
        do_nothing_nullsub_77();
        break;
    case RUN_NULLSUB_78:
        do_nothing_nullsub_78();
        break;
    default: /* out of domain: index 2 or more would jump through the code that follows the table (ROM word 0x46f746f7) */
        break;
    }
}

/* GreenArea_UnkFunction_8077e60() */
Next GreenArea_UnkFunction_8077e60(void) {
    run_green_area_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_77 ── */
/* Placeholder routine that does nothing (an empty slot in the game code). */
void do_nothing_nullsub_77(void) {
}

/* nullsub_77() */
Next nullsub_77(void) {
    do_nothing_nullsub_77();
    RETURN_TO_CALLER();
}

/* ── nullsub_78 ── */
/* nullsub_78: an empty handler that does nothing and returns straight away.
 * It fills a slot in a callback table where no action is needed. */
void do_nothing_nullsub_78(void) {
}

/* nullsub_78() -> nothing */
Next nullsub_78(void) {
    do_nothing_nullsub_78();
    RETURN_TO_CALLER();
}

/* ── GreenArea_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects of the current Green Area map, using the spawn list
 * that pt_8077E9C holds for this map number. The object is handed on to the spawner. */
void spawn_green_area_map_objects(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = pt_8077E9C[map_number];

    spawn_objects_from_list(spawn_list, object);
}

/* GreenArea_SpawnMapObjectsForMap(r5 = object handed to the spawner) */
Next GreenArea_SpawnMapObjectsForMap(void) {
    spawn_green_area_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── Underground_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_underground_bg_anim(void);
/* generated wrapper: Underground_LoadBGAnim calls its typed function load_underground_bg_anim directly (C values, no guest registers) */
static inline void call_Underground_LoadBGAnim(void) {
    load_underground_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_Underground_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_Underground_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_Underground_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_underground_map_objects(u32 r5_context);
/* generated wrapper: Underground_SpawnMapObjectsForMap calls its typed function spawn_underground_map_objects directly (C values, no guest registers) */
static inline void call_Underground_SpawnMapObjectsForMap(u32 r5_context) {
    spawn_underground_map_objects(r5_context);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Underground_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Load everything for the map named in the game state: warp data, background
 * animation, tiles, coordinate events, camera, sprites, text and map objects. */
void enter_underground_map_group(GameState *gameState) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 mapNumber = gameState->MapNumber;

    /* Warp data table, indexed by map number */
    warp->WarpDataPtr = off_80790A4[mapNumber];

    call_Underground_LoadBGAnim();

    call_initMapTilesState_803037c_Underground_EnterMapGroup(gameState->MapGroup, gameState->MapNumber);
    decompress_coord_event(gameState->MapGroup, gameState->MapNumber);

    /* Place the camera on the player */
    camera_init(gameState->PlayerX, gameState->PlayerY, gameState->PlayerZ, gameState->MapGroup, gameState->MapNumber);
    call_decompAndCopyMapTiles_8030472_Underground_EnterMapGroup();

    /* Reset the uncompressed sprite buffer (0x02037800), then load this map's sprites */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    mapNumber = gameState->MapNumber;
    call_uncompSprite_8002906_Underground_EnterMapGroup(off_8079380[mapNumber]);

    gameState = chatbox_uncomp_map_text_archives(gameState);
    call_Underground_SpawnMapObjectsForMap((uintptr_t)gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Underground_EnterMapGroup();
}

/* Underground_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next Underground_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    enter_underground_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── Underground_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_Underground_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Start the background/tile graphics animations for an Underground map.
 * `map` picks that map's GFX animation script list from the table. */
void load_underground_gfx_anims(u32 map) {
    u32 *anim_script_list = off_80793AC[map];

    call_LoadGFXAnims_Underground_LoadGFXAnims(anim_script_list);
}

/* Underground_LoadGFXAnims(r1 = map index) */
Next Underground_LoadGFXAnims(void) {
    u32 map = R1;

    /* r1 holds the table offset going into LoadGFXAnims, and callers see it
     * if LoadGFXAnims leaves r1 alone. */
    R1 = map * 4;
    load_underground_gfx_anims(map);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── Underground_LoadBGAnim ── */
BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u16 get_render_info_lcd_control(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 incoming_dest,
                                                  u32 incoming_size, u32 incoming_height);

/* Set up the background of the current Underground map: install its scroll
 * callbacks, enable its LCD control bits and load its BG tile animation.
 * The incoming extra values are only handed on to the callees. */
BGAnimLoadResult setup_underground_background(u32 extra_in_a, u32 extra_in_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    Rec_off_8079420 *bg_entry = &off_8079420[game_state->MapNumber];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(bg_entry->unk_00, bg_entry->unk_04, bg_entry->unk_08, extra_in_a, extra_in_b);

    u32 lcd_control = get_render_info_lcd_control();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | bg_entry->unk_0C);

    u32 map_number = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_8079444[map_number], map_number * sizeof(u32), scroll.previous_handler,
                                            scroll.extra_a);
}

void load_underground_bg_anim(void) {
    setup_underground_background(0, 0);
}

Next Underground_LoadBGAnim(void) {
    /* r4 must be preserved; r1-r3 are left as the animation load returns them. */
    u32 saved_r4 = R4;
    BGAnimLoadResult result = setup_underground_background(R3, saved_r4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── Underground_UnkFunction_8079468 ── */
void do_nothing_79(void);
void do_nothing_nullsub_80(void);

/* Run the Underground handler for the current map.
 * Both handlers are currently empty stubs. */
static void run_underground_map_handler(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    switch (game_state->MapNumber) {
    case 0:
        do_nothing_79();
        break;
    case 1:
        do_nothing_nullsub_80();
        break;
    default:
        /* out of domain: the handler table has only two entries */
        break;
    }
}

/* Underground_UnkFunction_8079468() */
Next Underground_UnkFunction_8079468(void) {
    run_underground_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_79 ── */
/* Empty stub: does nothing in the game. */
void do_nothing_79(void) {
}

/* nullsub_79() */
Next nullsub_79(void) {
    do_nothing_79();
    RETURN_TO_CALLER();
}

/* ── nullsub_80 ── */
/* Empty stub: does nothing. */
void do_nothing_nullsub_80(void) {
}

/* nullsub_80() */
Next nullsub_80(void) {
    do_nothing_nullsub_80();
    RETURN_TO_CALLER();
}

/* ── Underground_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the overworld map objects listed for the current map of the Underground area.
 * The per-map pointer table holds one spawn list for each map number.
 * `spawn_context` is not used here; it is handed on to the spawner as it arrived. */
void spawn_underground_map_objects(u32 spawn_context) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = pt_80794A4[map_number];

    spawn_objects_from_list(spawn_list, spawn_context);
}

Next Underground_SpawnMapObjectsForMap(void) {
    spawn_underground_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void skyacdc_area_load_bg_anim(void);
/* generated wrapper: SkyACDCArea_LoadBGAnim calls its typed function skyacdc_area_load_bg_anim directly (C values, no guest registers) */
static inline void call_SkyACDCArea_LoadBGAnim(void) {
    skyacdc_area_load_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_SkyACDCArea_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_SkyACDCArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_SkyACDCArea_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void sky_acdc_spawn_map_objects(u32 r5);
/* generated wrapper: SkyACDCArea_SpawnMapObjectsForMap calls its typed function sky_acdc_spawn_map_objects directly (C values, no guest registers) */
static inline void call_SkyACDCArea_SpawnMapObjectsForMap(u32 r5) {
    sky_acdc_spawn_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SkyACDCArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Enter a map of the Sky / ACDC area group: set the warp table, load the BG
 * animation, map tiles, coordinate events, camera, sprites, text archives and
 * map objects, then start any jack-in cutscene for this map. */
void sky_acdc_area_enter_map_group(GameState *gameState) {
    /* Point the warp state at this map's warp data */
    u32 warpMapNumber = gameState->MapNumber;
    eToolkit.Warp2011bb0_Ptr->WarpDataPtr = off_8079F74[warpMapNumber];

    call_SkyACDCArea_LoadBGAnim();

    u32 tilesMapGroup = gameState->MapGroup;
    u32 tilesMapNumber = gameState->MapNumber;
    call_initMapTilesState_803037c_SkyACDCArea_EnterMapGroup(tilesMapGroup, tilesMapNumber);

    u32 eventMapGroup = gameState->MapGroup;
    u32 eventMapNumber = gameState->MapNumber;
    decompress_coord_event(eventMapGroup, eventMapNumber);

    /* Center the camera on the player */
    u32 playerX = gameState->PlayerX;
    u32 playerY = gameState->PlayerY;
    u32 playerZ = gameState->PlayerZ;
    u32 cameraMapGroup = gameState->MapGroup;
    u32 cameraMapNumber = gameState->MapNumber;
    camera_init(playerX, playerY, playerZ, cameraMapGroup, cameraMapNumber);

    call_decompAndCopyMapTiles_8030472_SkyACDCArea_EnterMapGroup();

    /* Load this map's sprite set */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    u32 spriteMapNumber = gameState->MapNumber;
    call_uncompSprite_8002906_SkyACDCArea_EnterMapGroup(off_807A944[spriteMapNumber]);

    GameState *mapState = chatbox_uncomp_map_text_archives(gameState);
    call_SkyACDCArea_SpawnMapObjectsForMap((uintptr_t)mapState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_SkyACDCArea_EnterMapGroup();
}

/* SkyACDCArea_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next SkyACDCArea_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    sky_acdc_area_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_SkyACDCArea_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Start the background tile animations for a Sky/ACDC area map.
 * `list_offset` is the byte offset (map index * 4) into the area's table of
 * 0xFFFFFFFF-terminated GFX anim script lists.
 * The registers callers read afterwards are the ones LoadGFXAnims leaves behind. */
void load_sky_acdc_gfx_anims(u32 map_index) {
    u32 *anim_list = off_807A988[map_index];

    call_LoadGFXAnims_SkyACDCArea_LoadGFXAnims(anim_list);
}

/* SkyACDCArea_LoadGFXAnims(r1 = map index within the area) */
Next SkyACDCArea_LoadGFXAnims(void) {
    u32 map_index = R1;
    R1 = map_index << 2; /* callers see the table offset in r1 unless LoadGFXAnims changes it */
    load_sky_acdc_gfx_anims(map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_SkyACDCArea_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the BG scroll callbacks and LCD control bits for the current Sky/ACDC
 * area map, then load its BG animation data. The extra values are handed through
 * the callback setup; the result is what the animation loader leaves. */
BGAnimLoadResult load_map_bg_effects(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;

    /* Scroll callbacks and extra LCD control bits for this map */
    const Rec_off_807AA34 *entry = &off_807AA34[map_number];
    BGScrollResult scroll = set_bg_scroll_callbacks(entry->unk_00, entry->unk_04, entry->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_SkyACDCArea_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | entry->unk_0C);

    /* BG animation data for this map. The loader may leave the table offset
     * and the callback setup's values as they are, so they are passed on. */
    map_number = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_807AA68[map_number], map_number << 2, scroll.previous_handler,
                                            scroll.extra_a);
}

void skyacdc_area_load_bg_anim(void) {
    load_map_bg_effects(0, 0);
}

/* SkyACDCArea_LoadBGAnim(r10 = toolkit) -> r1-r3 as left by LoadBGAnimData */
Next SkyACDCArea_LoadBGAnim(void) {
    BGAnimLoadResult result = load_map_bg_effects(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── sub_807A9FE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
/* generated wrapper: SetBGScrollCallbacks calls its typed function set_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetBGScrollCallbacks_sub_807A9FE(u32 callback0, u32 callback1, u32 hblank_callback) {
    set_bg_scroll_callbacks(callback0, callback1, hblank_callback, 0, 0);
}

u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_sub_807A9FE(void) {
    return get_render_info_lcd_control();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_807A9FE(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void bg_decompressAndQueueTiles_typed(u32 tileset_descriptor_struct);
/* generated wrapper: bg_decompressAndQueueTiles calls its typed function bg_decompressAndQueueTiles_typed directly (C values, no guest registers) */
static inline void call_bg_decompressAndQueueTiles(u32 tileset_descriptor_struct) {
    bg_decompressAndQueueTiles_typed(tileset_descriptor_struct);
}

/* Per-map background setup: install the map's scroll callbacks, OR its LCD
 * control bits into the render info, then queue the map's background tiles.
 * Each map has a 16-byte scroll entry (callback, callback, callback, LCD bits)
 * and a 4-byte pointer to its tile data. */
static void setup_map_background(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    const Rec_off_807AA34 *scroll_entry = &off_807AA34[map_number];

    call_SetBGScrollCallbacks_sub_807A9FE(scroll_entry->unk_00, scroll_entry->unk_04, scroll_entry->unk_08);

    u32 lcd_control = call_GetRenderInfoLCDControl_sub_807A9FE();
    call_SetRenderInfoLCDControl_sub_807A9FE(lcd_control | scroll_entry->unk_0C);

    /* The original re-reads the map number for the tile table lookup. */
    map_number = game_state->MapNumber;
    u32 tile_data = (uintptr_t)off_807AA68[map_number];
    call_bg_decompressAndQueueTiles(tile_data);
}

/* sub_807A9FE: thin adapter. No inputs read, no outputs, flags clobbered. */
Next sub_807A9FE(void) {
    setup_map_background();
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_UnkFunction_807aaac ── */
/* the handlers of off_807AAC4 (typed functions, called directly) */
void nullsub_81_body(void);
void do_nothing_nullsub_82(void);
void do_nothing_nullsub_83(void);
/* Selectors of off_807AAC4 (an index; the ROM words, in order: 0x0807aad1, 0x0807aad3, 0x0807aad5). */
enum {
    RUN_NULLSUB_81 = 0,
    RUN_NULLSUB_82 = 1,
    RUN_NULLSUB_83 = 2,
};

/* Run the Sky ACDC Area routine for the current map, chosen from a table indexed by map number.
 * All three entries are empty stubs. */
static void run_sky_acdc_area_map_routine(void) {
    u32 map_number = eToolkit.GameStatePtr->MapNumber;

    /* Table of per-map routine addresses */
    switch (map_number) {
    case RUN_NULLSUB_81:
        nullsub_81_body();
        break;
    case RUN_NULLSUB_82:
        do_nothing_nullsub_82();
        break;
    case RUN_NULLSUB_83:
        do_nothing_nullsub_83();
        break;
    default: /* out of domain: index 3 or more would jump through the code that follows the table (ROM word 0x46f746f7) */
        break;
    }
}

/* SkyACDCArea_UnkFunction_807aaac() */
Next SkyACDCArea_UnkFunction_807aaac(void) {
    run_sky_acdc_area_map_routine();
    RETURN_TO_CALLER();
}

/* ── nullsub_81 ── */
/* Empty placeholder routine of the game: it has no effect and returns at once. */
void nullsub_81_body(void) {
}

/* nullsub_81() -> nothing */
Next nullsub_81(void) {
    nullsub_81_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_82 ── */
/* Intentionally does nothing: an empty stub in the original game. */
void do_nothing_nullsub_82(void) {
}

/* nullsub_82() */
Next nullsub_82(void) {
    do_nothing_nullsub_82();
    RETURN_TO_CALLER();
}

/* ── nullsub_83 ── */
/* An empty stub in the original game: it has no effect. */
void do_nothing_nullsub_83(void) {
}

/* nullsub_83() */
Next nullsub_83(void) {
    do_nothing_nullsub_83();
    RETURN_TO_CALLER();
}

/* ── SkyACDCArea_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn lists of the Sky/ACDC area, one per map number. */
#define SKY_ACDC_SPAWN_LISTS pt_807AAF0

/* Spawn the map objects of the current Sky/ACDC area map.
 * Picks this map's spawn list from the table and hands it to the generic spawner,
 * along with the object the caller was working on. */
void sky_acdc_spawn_map_objects(u32 object) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapNumber = gameState->MapNumber;
    Rec_spawner_entry *spawnList = SKY_ACDC_SPAWN_LISTS[mapNumber];
    spawn_objects_from_list(spawnList, object);
}

Next SkyACDCArea_SpawnMapObjectsForMap(void) {
    sky_acdc_spawn_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── Undernet_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_undernet_bg_anim(void);
/* generated wrapper: Undernet_LoadBGAnim calls its typed function load_undernet_bg_anim directly (C values, no guest registers) */
static inline void call_Undernet_LoadBGAnim(void) {
    load_undernet_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_Undernet_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_Undernet_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_Undernet_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void undernet_spawn_map_objects(u32 r5);
/* generated wrapper: Undernet_SpawnMapObjectsForMap calls its typed function undernet_spawn_map_objects directly (C values, no guest registers) */
static inline void call_Undernet_SpawnMapObjectsForMap(u32 r5) {
    undernet_spawn_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Undernet_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Set up an Undernet map on entry: warp data, BG animation, map tiles and coord events,
 * camera, map sprites, text archives, map objects and any post-jack-in cutscene. */
void undernet_enter_map_group(GameState *gameState) {
    /* point the warp state at this map's warp data */
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    WarpDataEntry *const *warpDataByMap = off_807C82C;
    u32 mapIndex = gameState->MapNumber;
    warp->WarpDataPtr = warpDataByMap[mapIndex];

    call_Undernet_LoadBGAnim();

    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;
    call_initMapTilesState_803037c_Undernet_EnterMapGroup(mapGroup, mapNumber);

    mapGroup = gameState->MapGroup;
    mapNumber = gameState->MapNumber;
    decompress_coord_event(mapGroup, mapNumber);

    /* centre the camera on the player */
    u32 playerX = gameState->PlayerX;
    u32 playerY = gameState->PlayerY;
    u32 playerZ = gameState->PlayerZ;
    mapGroup = gameState->MapGroup;
    mapNumber = gameState->MapNumber;
    camera_init(playerX, playerY, playerZ, mapGroup, mapNumber);

    call_decompAndCopyMapTiles_8030472_Undernet_EnterMapGroup();

    /* load this map's list of sprites */
    init_uncomp_sprite_state(A_unk_2037800);
    mapNumber = gameState->MapNumber;
    const u32 *spriteListByMap = off_807CE50;
    call_uncompSprite_8002906_Undernet_EnterMapGroup(spriteListByMap[mapNumber]);

    gameState = chatbox_uncomp_map_text_archives(gameState);
    call_Undernet_SpawnMapObjectsForMap((uintptr_t)gameState);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_Undernet_EnterMapGroup();
}

/* Undernet_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next Undernet_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    undernet_enter_map_group(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── Undernet_LoadGFXAnims ── */
u32 load_gfx_anim_list(u32 *gfxAnimList);

#define UndernetGfxAnimLists ((u32 *const *)(uintptr_t)A_off_807CEA4) /* one animation script list per variant */

/* Load the GFX animation scripts for one Undernet area variant: each list ends with a negative entry. */
void load_undernet_gfx_anims(u32 variant) {
    load_gfx_anim_list(UndernetGfxAnimLists[variant]);
}

/* Undernet_LoadGFXAnims(r1 = variant); loading an animation leaves the caller's r8, r9 and r12 in r1 to r3 */
Next Undernet_LoadGFXAnims(void) {
    load_undernet_gfx_anims(R1);
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── Undernet_LoadBGAnim ── */
BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_Undernet_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

/* Set up the animated background of the current Undernet map: install its BG
 * scroll callbacks, enable its extra LCD control bits and load its BG animations.
 * The two extra values are handed through the scroll callback installation. */
BGAnimLoadResult install_undernet_bg_anim(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    const Rec_off_807CF5C *scroll_entry = &off_807CF5C[game_state->MapNumber];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(scroll_entry->unk_00, scroll_entry->unk_04, scroll_entry->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_Undernet_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_entry->unk_0C);

    /* One BG animation list pointer per map. */
    u32 map = game_state->MapNumber;

    return load_bg_anim_data_LoadBGAnimData(off_807CFA0[map], map * sizeof(off_807CFA0[0]), scroll.previous_handler,
                                            scroll.extra_a);
}

void load_undernet_bg_anim(void) {
    install_undernet_bg_anim(0, 0);
}

Next Undernet_LoadBGAnim(void) {
    BGAnimLoadResult result = install_undernet_bg_anim(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── Undernet_UnkFunction_807cfcc ── */
/* the handlers of off_807CFE4 (typed functions, called directly) */
void do_nothing_nullsub_84(void);
void do_nothing_85(void);
void do_nothing_nullsub_86(void);
void do_nothing_nullsub_87(void);

/* Selectors of off_807CFE4 (an index; the ROM words, in order: 0x0807cff5, 0x0807cff7, 0x0807cff9, 0x0807cffb). */
enum {
    RUN_NULLSUB_84 = 0,
    RUN_NULLSUB_85 = 1,
    RUN_NULLSUB_86 = 2,
    RUN_NULLSUB_87 = 3,
};

/* Run the Undernet handler for the current map: look up the map number in the
 * game state and call the handler from the table (all are nullsubs in BN6F).
 * Whatever the handler leaves behind is passed on to the caller. */
static void run_undernet_map_handler(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    /* ROM table of handler code addresses. */
    switch (map_number) {
    case RUN_NULLSUB_84:
        do_nothing_nullsub_84();
        break;
    case RUN_NULLSUB_85:
        do_nothing_85();
        break;
    case RUN_NULLSUB_86:
        do_nothing_nullsub_86();
        break;
    case RUN_NULLSUB_87:
        do_nothing_nullsub_87();
        break;
    default: /* out of domain: index 4 or more would jump through the code that follows the table (ROM word 0x46f746f7) */
        break;
    }
}

/* Undernet_UnkFunction_807cfcc() */
Next Undernet_UnkFunction_807cfcc(void) {
    run_undernet_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_84 ── */
/* Empty hook: does nothing. */
void do_nothing_nullsub_84(void) {
}

/* nullsub_84() */
Next nullsub_84(void) {
    do_nothing_nullsub_84();
    RETURN_TO_CALLER();
}

/* ── nullsub_85 ── */
/* Empty routine: does nothing in game terms. */
void do_nothing_85(void) {
}

/* nullsub_85() */
Next nullsub_85(void) {
    do_nothing_85();
    RETURN_TO_CALLER();
}

/* ── nullsub_86 ── */
/* Intentionally does nothing: a placeholder routine in the original game. */
void do_nothing_nullsub_86(void) {
}

/* nullsub_86() */
Next nullsub_86(void) {
    do_nothing_nullsub_86();
    RETURN_TO_CALLER();
}

/* ── nullsub_87 ── */
/* nullsub_87 (0807CFFA, THUMB): a placeholder that does nothing and returns to its caller.
 * Callers pass it where a callback is required but no work is needed. */
void do_nothing_nullsub_87(void) {
}

/* nullsub_87(lr) -> (none): returns straight to the caller. */
Next nullsub_87(void) {
    do_nothing_nullsub_87();
    RETURN_TO_CALLER();
}

/* ── Undernet_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Table of per-map spawn lists for the Undernet maps (one pointer per map number). */
#define UNDERNET_SPAWN_LIST_TABLE pt_807D014

/* Spawn the map objects of the current Undernet map: look up the spawn list
 * for the map number in the game state and create every object on it. */
void undernet_spawn_map_objects(u32 object) {
    GameState *gameState = eToolkit.GameStatePtr;
    u8 mapNumber = gameState->MapNumber;
    Rec_spawner_entry *spawnList = UNDERNET_SPAWN_LIST_TABLE[mapNumber];

    spawn_objects_from_list(spawnList, object);
}

Next Undernet_SpawnMapObjectsForMap(void) {
    undernet_spawn_map_objects(R5);
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_EnterMapGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_graveyard_bg_anim(void);
/* generated wrapper: GraveyardImmortalArea_LoadBGAnim calls its typed function load_graveyard_bg_anim directly (C values, no guest registers) */
static inline void call_GraveyardImmortalArea_LoadBGAnim(void) {
    load_graveyard_bg_anim();
}

void init_map_tiles_state(u32 map_group, u32 map_number);
/* generated wrapper: initMapTilesState_803037c calls its typed function init_map_tiles_state directly (C values, no guest registers) */
static inline void call_initMapTilesState_803037c_GraveyardImmortalArea_EnterMapGroup(u32 map_group, u32 map_number) {
    init_map_tiles_state(map_group, map_number);
}

void decomp_and_copy_map_tiles(void);
/* generated wrapper: decompAndCopyMapTiles_8030472 calls its typed function decomp_and_copy_map_tiles directly (C values, no guest registers) */
static inline void call_decompAndCopyMapTiles_8030472_GraveyardImmortalArea_EnterMapGroup(void) {
    decomp_and_copy_map_tiles();
}

void init_uncomp_sprite_state(u32 slot_value);

u32 uncomp_sprite_list(u32 sprite_load);
/* generated wrapper: uncompSprite_8002906 calls its typed function uncomp_sprite_list directly (C values, no guest registers) */
static inline void call_uncompSprite_8002906_GraveyardImmortalArea_EnterMapGroup(u32 sprite_load) {
    uncomp_sprite_list(sprite_load);
}

GameState *chatbox_uncomp_map_text_archives(GameState *unchanged_value);

void spawn_graveyard_map_objects(u32 r5);
/* generated wrapper: GraveyardImmortalArea_SpawnMapObjectsForMap calls its typed function spawn_graveyard_map_objects directly (C values, no guest registers) */
static inline void call_GraveyardImmortalArea_SpawnMapObjectsForMap(u32 r5) {
    spawn_graveyard_map_objects(r5);
}

void try_start_cutscene_on_map_enter_after_jack_in(void);
/* generated wrapper: cutscene_TryStartOnMapEnterAfterJackIn_8034FB8 calls its typed function try_start_cutscene_on_map_enter_after_jack_in directly (C values, no guest registers) */
static inline void call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GraveyardImmortalArea_EnterMapGroup(void) {
    try_start_cutscene_on_map_enter_after_jack_in();
}

/* Set up everything for entering a map of the Graveyard / Immortal Area map group:
 * warp data, background animation, tiles, coordinate events, camera, sprites,
 * text archives, map objects, and any cutscene that starts on entry. */
void enter_graveyard_immortal_area(GameState *game_state) {
    Warp2011bb0 *warp = eToolkit.Warp2011bb0_Ptr;
    u32 map_number = game_state->MapNumber;

    /* per-map warp data table */
    warp->WarpDataPtr = off_807EA6C[map_number];

    call_GraveyardImmortalArea_LoadBGAnim();

    call_initMapTilesState_803037c_GraveyardImmortalArea_EnterMapGroup(game_state->MapGroup, game_state->MapNumber);
    decompress_coord_event(game_state->MapGroup, game_state->MapNumber);

    camera_init(game_state->PlayerX, game_state->PlayerY, game_state->PlayerZ, game_state->MapGroup,
                game_state->MapNumber);
    call_decompAndCopyMapTiles_8030472_GraveyardImmortalArea_EnterMapGroup();

    /* load this map's sprites */
    init_uncomp_sprite_state(A_eT4BattleObject20_LinkedList_Prev);
    call_uncompSprite_8002906_GraveyardImmortalArea_EnterMapGroup(off_807ED34[game_state->MapNumber]);

    game_state = chatbox_uncomp_map_text_archives(game_state);
    call_GraveyardImmortalArea_SpawnMapObjectsForMap((uintptr_t)game_state);
    call_cutscene_TryStartOnMapEnterAfterJackIn_8034FB8_GraveyardImmortalArea_EnterMapGroup();
}

/* GraveyardImmortalArea_EnterMapGroup(r5 = game state, r10 = toolkit) */
Next GraveyardImmortalArea_EnterMapGroup(void) {
    /* some loaders still work in these registers */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    enter_graveyard_immortal_area(G(GameState, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_LoadGFXAnims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_gfx_anim_list(u32 *gfxAnimList);
/* generated wrapper: LoadGFXAnims calls its typed function load_gfx_anim_list directly (C values, no guest registers) */
static inline void call_LoadGFXAnims_GraveyardImmortalArea_LoadGFXAnims(u32 *gfxAnimList) {
    load_gfx_anim_list(gfxAnimList);
}

/* Start the background tile animations for one map of the Graveyard / Immortal Area.
 * The table holds one pointer per map to that map's list of GFX animation scripts. */
void load_graveyard_immortal_area_gfx_anims(u32 *const *map_anim_script_lists, u32 map_index) {
    u32 *anim_script_list = map_anim_script_lists[map_index];

    call_LoadGFXAnims_GraveyardImmortalArea_LoadGFXAnims(anim_script_list);
}

/* GraveyardImmortalArea_LoadGFXAnims(r1 = map index within the area) */
/* register form: r1 is also an output. The original leaves the table offset (index * 4) in it
 * going into LoadGFXAnims, and it stays there if LoadGFXAnims does not overwrite r1. */
Next GraveyardImmortalArea_LoadGFXAnims(void) {
    u32 map_index = R1;

    R1 = map_index << 2;
    load_graveyard_immortal_area_gfx_anims(G(u32 *, A_off_807ED80), map_index);
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_LoadBGAnim ── */
u16 get_render_info_lcd_control(void);
/* generated wrapper: GetRenderInfoLCDControl calls its typed function get_render_info_lcd_control directly (C values, no guest registers) */
static inline u32 call_GetRenderInfoLCDControl_GraveyardImmortalArea_LoadBGAnim(void) {
    return get_render_info_lcd_control();
}

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 r1, u32 r2, u32 r3);

/* Set up the animated background of the current Graveyard / Immortal Area map:
 * install its BG scroll callbacks, enable its LCD control bits and load its BG animation.
 * The two extra values are handed to the callback installer, which may give them back. */
BGAnimLoadResult load_map_bg_anim(u32 extra_a, u32 extra_b) {
    GameState *game_state = eToolkit.GameStatePtr;
    const Rec_off_807EE0C *scroll_entry = &off_807EE0C[game_state->MapNumber];

    BGScrollResult scroll =
        set_bg_scroll_callbacks(scroll_entry->unk_00, scroll_entry->unk_04, scroll_entry->unk_08, extra_a, extra_b);

    u32 lcd_control = call_GetRenderInfoLCDControl_GraveyardImmortalArea_LoadBGAnim();
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control | scroll_entry->unk_0C);

    /* The map number is read again to pick this map's animation data. */
    u32 map_number = game_state->MapNumber;
    /* The loader can hand the table offset and the callback installer's values back to the caller. */
    u32 table_offset = map_number << 2;

    return load_bg_anim_data_LoadBGAnimData(off_807EE40[map_number], table_offset, scroll.previous_handler,
                                            scroll.extra_a);
}

/* Load the current map's animated background when no leftover values are needed. */
void load_graveyard_bg_anim(void) {
    load_map_bg_anim(0, 0);
}

/* GraveyardImmortalArea_LoadBGAnim(r10 = toolkit)
 * r1-r3 are left as LoadBGAnimData returns them. */
Next GraveyardImmortalArea_LoadBGAnim(void) {
    u32 caller_r4 = R4; /* the original restores r4 */
    BGAnimLoadResult result = load_map_bg_anim(R3, R4);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_UnkFunction_807ee68 ── */
void do_nothing_nullsub_88(void);
void do_nothing_89(void);
void nullsub_90_body(void);

/* The maps of the Graveyard / Immortal Area group, by map number. */
enum { AREA_MAP_FIRST, AREA_MAP_SECOND, AREA_MAP_THIRD };

/* Run the per-map handler for the current map of the Graveyard / Immortal Area group.
 * All three handlers are empty stubs. */
static void run_graveyard_immortal_area_map_handler(void) {
    switch (eToolkit.GameStatePtr->MapNumber) {
    case AREA_MAP_FIRST:
        do_nothing_nullsub_88();
        break;
    case AREA_MAP_SECOND:
        do_nothing_89();
        break;
    case AREA_MAP_THIRD:
        nullsub_90_body();
        break;
    default:
        /* the handler table has only three entries: out of domain */
        break;
    }
}

/* GraveyardImmortalArea_UnkFunction_807ee68() */
Next GraveyardImmortalArea_UnkFunction_807ee68(void) {
    run_graveyard_immortal_area_map_handler();
    RETURN_TO_CALLER();
}

/* ── nullsub_88 ── */
/* nullsub_88 (0807EE8C): an empty stub. Callers use it as a no-op hook,
 * so it does nothing and returns straight to the caller. */
void do_nothing_nullsub_88(void) {
}

/* nullsub_88(lr = return address): no inputs or outputs, returns to LR. */
Next nullsub_88(void) {
    do_nothing_nullsub_88();
    RETURN_TO_CALLER();
}

/* ── nullsub_89 ── */
/* Empty stub in the original game: does nothing. */
void do_nothing_89(void) {
}

/* nullsub_89() */
Next nullsub_89(void) {
    do_nothing_89();
    RETURN_TO_CALLER();
}

/* ── nullsub_90 ── */
/* nullsub_90 (0807EE90): empty stub. It does nothing and returns to its caller. */
void nullsub_90_body(void) {
    /* No work: the original is just `mov pc, lr`. */
}

/* nullsub_90: inputs lr; outputs none. */
Next nullsub_90(void) {
    nullsub_90_body();
    RETURN_TO_CALLER();
}

/* ── GraveyardImmortalArea_SpawnMapObjectsForMap ── */
u32 spawn_objects_from_list(Rec_spawner_entry *entry, u32 object);

/* Spawn the map objects for the current Graveyard / Immortal Area map.
 * pt_807EEAC holds one MapObjectSpawnData list per map number. */
void spawn_graveyard_map_objects(u32 object) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_number = game_state->MapNumber;
    Rec_spawner_entry *spawn_list = pt_807EEAC[map_number];

    spawn_objects_from_list(spawn_list, object);
}

Next GraveyardImmortalArea_SpawnMapObjectsForMap(void) {
    spawn_graveyard_map_objects(R5);
    RETURN_TO_CALLER();
}
