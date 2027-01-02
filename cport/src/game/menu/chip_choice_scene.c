/*
 * menu/chip_choice_scene.c
 * UNSURE: A scene with 16 states in which a chip is picked from the folder or pack, with its own fades.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_runStateHandler_803A690 ── */
void battle_initSceneAndAssetsState(SubMenu *scene, u32 caller_value, u32 text_param);
void battle_setup_after_fade(u32 network_context, BattleObject *battle_object);
void update_object_use_state(SubMenu *module_state);
void chip_select_frame_update(Rec_chip_select_cursor_move_menu *menu, u32 sound_param, u32 script_param);
void battle_startTransitionStep_body(SubMenu *module_state);
void run_battle_menu_init(SubMenu *record);
void start_battle_init(BattleObject *battle_object);
Joypad *battle_initStateAndModule_impl(Joypad *state);
void reset_and_init_module(BattleObject *module);
void battle_moduleSetStep28IfFlagClear(BattleObject *module);
void update_guest_library_frame(ChipSelectMenu *menu, u32 sound_param, u32 chatbox_value, u32 script_extra_arg);
void battle_start_fade_in(SubMenu *module_state);
void record_result_and_init_module(SubMenu *module_state);
void chatbox_wait_and_fade(SubMenu *chatbox);
void battle_condInitModule_body(Joypad *object);
void battle_waitFadeThenInit_typed(Rec_battle_waitFadeThenInit_typed_state *state);

/* Selectors of off_803A6A4 (a byte offset; the ROM words, in order: 0x0803a6e5, 0x0803a79b, 0x0803a9cd, 0x0803a9e7, 0x0803ac03, 0x0803ac2d, 0x0803ac57, 0x0803ac79, 0x0803aca3, 0x0803acb3, 0x0803acc7, 0x0803aee7, 0x0803af1d, 0x0803af47, 0x0803af71, 0x0803af91). */
enum {
    RUN_BATTLE_INIT_SCENE_AND_ASSETS_STATE = 0,
    RUN_SUBMENU_UPDATE_FADE_WAIT_STATE = 4,
    RUN_BATTLE_TICK_USE_COUNTER_AND_RUN_MODULE_INIT = 8,
    RUN_SUBMENU_CHIP_SELECT_FRAME_UPDATE = 12,
    RUN_BATTLE_START_TRANSITION_STEP = 16,
    RUN_SUBMENU_SET_STATE_AFTER_FADE = 20,
    RUN_BATTLE_START_INIT = 24,
    RUN_BATTLE_INIT_STATE_AND_MODULE = 28,
    RUN_SUBMENU_SET_STATE24_AND_CALL803_A820 = 32,
    RUN_BATTLE_MODULE_SET_STEP28_IF_FLAG_CLEAR = 36,
    RUN_SUBMENU_GUEST_LIBRARY_FRAME_UPDATE = 40,
    RUN_BATTLE_START_FADE_IN = 44,
    RUN_BATTLE_WAIT_FADE_THEN_SET_STATE = 48,
    RUN_BATTLE_CHATBOX_WAIT_AND_FADE = 52,
    RUN_BATTLE_COND_INIT_MODULE = 56,
    RUN_BATTLE_WAIT_FADE_THEN_INIT = 60,
};

/* Run the handler of the current scene state. JumpOffset01 is a byte offset into the handler table. The values after
 * the scene are words that the sound, text and network script requests of some handlers carry. */
void dispatch_scene_handler(SubMenu *scene, u32 sound_param, u32 network_context, u32 script_param) {
    switch (scene->JumpOffset01) {
    case RUN_BATTLE_INIT_SCENE_AND_ASSETS_STATE:
        battle_initSceneAndAssetsState(scene, network_context, script_param);
        break;
    case RUN_SUBMENU_UPDATE_FADE_WAIT_STATE:
        battle_setup_after_fade(network_context, (BattleObject *)scene);
        break;
    case RUN_BATTLE_TICK_USE_COUNTER_AND_RUN_MODULE_INIT:
        update_object_use_state(scene);
        break;
    case RUN_SUBMENU_CHIP_SELECT_FRAME_UPDATE:
        chip_select_frame_update((Rec_chip_select_cursor_move_menu *)scene, sound_param, script_param);
        break;
    case RUN_BATTLE_START_TRANSITION_STEP:
        battle_startTransitionStep_body(scene);
        break;
    case RUN_SUBMENU_SET_STATE_AFTER_FADE:
        run_battle_menu_init(scene);
        break;
    case RUN_BATTLE_START_INIT:
        start_battle_init((BattleObject *)scene);
        break;
    case RUN_BATTLE_INIT_STATE_AND_MODULE:
        battle_initStateAndModule_impl((Joypad *)scene);
        break;
    case RUN_SUBMENU_SET_STATE24_AND_CALL803_A820:
        reset_and_init_module((BattleObject *)scene);
        break;
    case RUN_BATTLE_MODULE_SET_STEP28_IF_FLAG_CLEAR:
        battle_moduleSetStep28IfFlagClear((BattleObject *)scene);
        break;
    case RUN_SUBMENU_GUEST_LIBRARY_FRAME_UPDATE:
        update_guest_library_frame((ChipSelectMenu *)scene, sound_param, network_context, script_param);
        break;
    case RUN_BATTLE_START_FADE_IN:
        battle_start_fade_in(scene);
        break;
    case RUN_BATTLE_WAIT_FADE_THEN_SET_STATE:
        record_result_and_init_module(scene);
        break;
    case RUN_BATTLE_CHATBOX_WAIT_AND_FADE:
        chatbox_wait_and_fade(scene);
        break;
    case RUN_BATTLE_COND_INIT_MODULE:
        battle_condInitModule_body((Joypad *)scene);
        break;
    case RUN_BATTLE_WAIT_FADE_THEN_INIT:
        battle_waitFadeThenInit_typed((Rec_battle_waitFadeThenInit_typed_state *)scene);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_runStateHandler_803A690(r5 = the object) */
Next battle_runStateHandler_803A690(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_scene_handler(G(SubMenu, R5), R2, R4, R8);
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneAndAssetsState_803A6E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_initSceneAndAssetsState_803A6E4(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_battle_initSceneAndAssetsState_803A6E4(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_battle_initSceneAndAssetsState_803A6E4(void) {
    clear_render_mosaic_size();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_battle_initSceneAndAssetsState_803A6E4(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void copy_init_data_copyData_803B3C8(void);
/* generated wrapper: copyData_803B3C8 calls its typed function copy_init_data_copyData_803B3C8 directly (C values, no guest registers) */
static inline void call_copyData_803B3C8(void) {
    copy_init_data_copyData_803B3C8();
}

TextDrawn call_entries_4_to_9(u32 param_0, u32 param_1, u32 param_2, u32 param_3);

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void build_text_records(void);
void refresh_record_lists(ListRecord *record);
CallerRegs_sub_803A752 process_entries_4_to_15(CallerRegs_sub_803A752 saved);
CopyTilesResult load_background_tile_range(void);
void queue_sprite_frames_and_gfx(u32 table_index);
u32 hide_chatbox_visible(void);

enum {
    SCENE_LCD_CONTROL_battle_initSceneAndAssetsState_803A6E4 = 0x1F40,
    SCENE_OVERLAY_PALETTE_ENTRY = 0x13,
    SCENE_FADE_TYPE = 8,
    SCENE_FADE_STEP = 0x10,
    SCENE_STATE_READY = 4
};

/* Scene flags in the gaps of SubMenu, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u8 unk_08;
    u8 pad_09[19];
    u8 unk_1C;
} SceneGapFlags;

/* Initialise the battle scene: reset the render and LCD state, load the overlay
 * palette and background tiles, clear the scene flags and start the sprite
 * animations. */
void battle_initSceneAndAssetsState(SubMenu *scene, u32 caller_value, u32 text_param) {
    u32 scene_address = (uintptr_t)scene;
    CallerRegs_sub_803A752 tile_block_context = {caller_value, scene_address};

    call_SetRenderInfoLCDControl_battle_initSceneAndAssetsState_803A6E4(
        SCENE_LCD_CONTROL_battle_initSceneAndAssetsState_803A6E4);
    call_renderInfo_8001788_battle_initSceneAndAssetsState_803A6E4();
    call_renderInfo_80017A0_battle_initSceneAndAssetsState_803A6E4();
    call_toolkit_applyOverlayPalette_80015FC_battle_initSceneAndAssetsState_803A6E4(SCENE_OVERLAY_PALETTE_ENTRY);
    call_copyData_803B3C8();

    /* Fade in, then clear the scene flags. */
    set_screen_fade(SCENE_FADE_TYPE, SCENE_FADE_STEP, 0);
    ((SceneGapFlags *)scene)->unk_08 = 0;
    scene->RowIndex = 0;
    ((SceneGapFlags *)scene)->unk_1C = 0;
    scene->AnimArg = 0;
    scene->RowIndexPrev = 0;

    /* Build the chatbox text tables, load the two record lists and set up slots 4 to 9. */
    build_text_records();
    refresh_record_lists((ListRecord *)scene);
    /* the scripts of slots 4 to 9 are plain glyphs and never read these three text parameters */
    call_entries_4_to_9(0, 0, 0, text_param);

    /* Load background tiles and queue the two sprite animation passes. */
    process_entries_4_to_15(tile_block_context);
    load_background_tile_range();
    queue_sprite_frames_and_gfx(0);
    queue_sprite_frames_and_gfx(1);

    /* Finish the chatbox and mark the scene as ready. */
    hide_chatbox_visible();
    scene->JumpOffset01 = SCENE_STATE_READY;
}

/* battle_initSceneAndAssetsState_803A6E4(r5 = scene state); r4 to r7 are kept as on entry */
Next battle_initSceneAndAssetsState_803A6E4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_initSceneAndAssetsState(G(SubMenu, R5), R4, R8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_803A740 ── */
TextDrawn run_script_entry(u32 index, u32 param_0, u32 param_1, u32 param_2, u32 param_3);

enum { FIRST_DRAWN_TEXT = 4, LAST_DRAWN_TEXT = 9 };

/* Draw the texts 4 to 9. The first gets the given parameters; each later one gets what the
 * one before it left: the text state's address, its tile bytes and its queue word. */
TextDrawn call_entries_4_to_9(u32 param_0, u32 param_1, u32 param_2, u32 param_3) {
    TextDrawn drawn = run_script_entry(FIRST_DRAWN_TEXT, param_0, param_1, param_2, param_3);

    for (u32 text = FIRST_DRAWN_TEXT + 1; text <= LAST_DRAWN_TEXT; text++) {
        drawn = run_script_entry(text, A_byte_200A220, drawn.tile_bytes, drawn.queue_word, param_3);
    }
    return drawn;
}

/* sub_803A740(r1, r2, r3, r8 = parameters of the first text) -> r1 to r3 = what the last one leaves */
Next sub_803A740(void) {
    TextDrawn drawn = call_entries_4_to_9(R1, R2, R3, R8);
    R1 = A_byte_200A220;
    R2 = drawn.tile_bytes;
    R3 = drawn.queue_word;
    RETURN_TO_CALLER();
}

/* ── sub_803A752 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_background_tile_block(u32 index);
/* generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 calls its typed function load_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_803B674_sub_803A752(u32 index) {
    load_background_tile_block(index);
}

enum { FIRST_ENTRY = 4, LAST_ENTRY = 15 };

/* Run battle_loadBackgroundTileBlockByIndex_803B674 on each of entries 4 through 15.
 * The callee overwrites r4 and r5, so the caller's values are handed back unchanged. */
CallerRegs_sub_803A752 process_entries_4_to_15(CallerRegs_sub_803A752 saved) {
    for (u32 entry = FIRST_ENTRY; entry <= LAST_ENTRY; entry++) {
        call_sub_803B674_sub_803A752(entry);
    }
    return saved;
}

/* sub_803A752() -> r5 (r4 and r5 keep the caller's values) */
Next sub_803A752(void) {
    CallerRegs_sub_803A752 regs = process_entries_4_to_15((CallerRegs_sub_803A752){R4, R5});
    R4 = regs.r4;
    R5 = regs.r5;
    RETURN_TO_CALLER();
}

/* ── battle_loadBackgroundTileRange_803A764 ── */
CopyTilesResult build_and_copy_background_tile_block(u32 index);

enum { FIRST_TILE_BLOCK = 0x1D, LAST_TILE_BLOCK = 0x20 };

/* Load the background tile blocks 0x1D to 0x20. Hands back the last block's copy. */
CopyTilesResult load_background_tile_range(void) {
    CopyTilesResult copy;
    u32 block = FIRST_TILE_BLOCK;

    do {
        copy = build_and_copy_background_tile_block(block++);
    } while (block <= LAST_TILE_BLOCK);
    return copy;
}

/* battle_loadBackgroundTileRange_803A764(r5 preserved) -> r1 r2 r3 from the last callee */
Next battle_loadBackgroundTileRange_803A764(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = load_background_tile_range();
    R1 = copy.row;
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_loadBackgroundTileBlockRange_803A776 ── */
CopyTilesResult build_and_copy_background_tile_block(u32 index);

#define FIRST_TILE_BLOCK_INDEX 0x10
#define LAST_TILE_BLOCK_INDEX  0x1B

/* Load the background tile blocks 0x10 to 0x1B. */
void load_background_tile_block_range(void) {
    for (u32 block = FIRST_TILE_BLOCK_INDEX; block <= LAST_TILE_BLOCK_INDEX; block++) {
        build_and_copy_background_tile_block(block);
    }
}

/* battle_loadBackgroundTileBlockRange_803A776(void): no arguments, no results. */
Next battle_loadBackgroundTileBlockRange_803A776(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    load_background_tile_block_range();
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_loadBackgroundTileBlocks_803A788 ── */
void load_background_tile_block(u32 index);

/* The run of background tile blocks the submenu uses. */
enum { FIRST_SUBMENU_TILE_BLOCK = 0x21, LAST_SUBMENU_TILE_BLOCK = 0x25 };

/* Load the submenu's five background tile blocks.
 * Each block is loaded by index, in ascending order. */
void load_submenu_background_tile_blocks(void) {
    for (u32 block_index = FIRST_SUBMENU_TILE_BLOCK; block_index <= LAST_SUBMENU_TILE_BLOCK; block_index++) {
        load_background_tile_block(block_index);
    }
}

/* submenu_loadBackgroundTileBlocks_803A788(void): no arguments, no results.
 * The tile block loader's register code may change r4 and r5, so they are kept here. */
Next submenu_loadBackgroundTileBlocks_803A788(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    load_submenu_background_tile_blocks();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_updateFadeWaitState_803A79A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_803A79A(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);
/* generated wrapper: chatbox_dispatchNetworkScript_803BB2C calls its typed function run_chatbox_script_for_state directly (C values, no guest registers) */
static inline void call_chatbox_dispatchNetworkScript_803BB2C_sub_803A79A(u32 scriptIdx, u32 r4) {
    run_chatbox_script_for_state(scriptIdx, r4);
}

void store_object_field_28(BattleObject *object, u32 value);
/* generated wrapper: battleObject_setUseCounter_803BB7C calls its typed function store_object_field_28 directly (C values, no guest registers) */
static inline void call_battleObject_setUseCounter_803BB7C_sub_803A79A(u32 value, BattleObject *object) {
    store_object_field_28(object, value);
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_sub_803A79A(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

enum {
    FADE_DONE_NETWORK_TEXT_SCRIPT = 0x14, /* script run once the fade is over */
    FADE_DONE_USE_COUNTER = 0xF,          /* use counter set once the fade is over */
    STATE_AFTER_FADE = 8                  /* state entered once the fade is over */
};

/* Battle-module setup step. Once the screen fade is no longer active, dispatch
 * the network chatbox script, set the object's use counter and advance its
 * state byte. Then always run battle module init.
 * submenu_updateFadeWaitState_803A79A */
void battle_setup_after_fade(u32 network_context, BattleObject *battle_object) {
    if (!call_IsScreenFadeActive_sub_803A79A()) {
        call_chatbox_dispatchNetworkScript_803BB2C_sub_803A79A(FADE_DONE_NETWORK_TEXT_SCRIPT, network_context);
        call_battleObject_setUseCounter_803BB7C_sub_803A79A(FADE_DONE_USE_COUNTER, battle_object);
        battle_object->Index = STATE_AFTER_FADE; /* the state byte of this object */
    }
    call_battle_moduleInit_803A820_sub_803A79A((uintptr_t)battle_object);
}

Next submenu_updateFadeWaitState_803A79A(void) {
    u32 saved_r5 = R5;
    battle_setup_after_fade(R4, G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_803A7B8 ── */
TextDrawn run_script_entry(u32 index, u32 param_0, u32 param_1, u32 param_2, u32 param_3);
sub_803BA64_result copy_chatbox_script_standard_frame(u8 *r5_in);
u32 copy_chatbox_script_end_markers(u8 *chatbox_buffer);
u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj_addr);
CopyTilesResult build_and_copy_background_tile_block(u32 index);
u32 draw_object_tiles(u32 row_offset, Rec_draw_object_tiles_sub_803A8E2_obj *object);
CopyTilesResult draw_object_tiles_sub_803A8E2(Rec_draw_object_tiles_sub_803A8E2_obj *obj);

enum {
    /* copy_chatbox_script_end_markers copies the script at this offset; its byte copy runs backwards and leaves
     * the used-up count and the first byte as arguments of the first script entry */
    END_MARKERS_SCRIPT_OFFSET = 0x90,
    COPY_COUNT_LEFT = 0,
    /* script table entries run while setting up the scene */
    SCENE_SCRIPT_ENTRY_FIRST = 0xA,
    SCENE_SCRIPT_ENTRY_SECOND = 0xB,
    /* background tile blocks of the scene */
    SCENE_TILE_BLOCK_FIRST = 0x26,
    SCENE_TILE_BLOCK_SECOND = 0x27,
};

/* Set up the scene's background: copy the chatbox scripts, run two script entries, load the two
 * background tile blocks and draw the object's tile block. */
void battle_setup_sequence(u8 *chatbox_buffer, u32 script_param) {
    copy_chatbox_script_standard_frame(chatbox_buffer);
    copy_chatbox_script_end_markers(chatbox_buffer);

    u32 first_byte = chatbox_buffer[END_MARKERS_SCRIPT_OFFSET];
    u32 phase_result = sub_803BAE2_logic(0, (BattleObject *)chatbox_buffer);

    run_script_entry(SCENE_SCRIPT_ENTRY_FIRST, phase_result, COPY_COUNT_LEFT, first_byte, script_param);

    CopyTilesResult first_block = build_and_copy_background_tile_block(SCENE_TILE_BLOCK_FIRST);

    /* the second script entry takes its arguments from where the first tile copy ended */
    run_script_entry(SCENE_SCRIPT_ENTRY_SECOND, first_block.row, first_block.offset, first_block.tile_ptr,
                     script_param);

    build_and_copy_background_tile_block(SCENE_TILE_BLOCK_SECOND);

    Rec_draw_object_tiles_sub_803A8E2_obj *tile_object = (Rec_draw_object_tiles_sub_803A8E2_obj *)chatbox_buffer;
    draw_object_tiles(0, tile_object);
    draw_object_tiles_sub_803A8E2(tile_object);
}

/* sub_803A7B8(r5 = chatbox buffer) -> none; r4-r8 are kept, r9-r12 are left as the callees set them. */
Next sub_803A7B8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    battle_setup_sequence(G(u8, R5), saved_r8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── sub_803A7EC ── */
TextDrawn run_script_entry(u32 index, u32 param_0, u32 param_1, u32 param_2, u32 param_3);

/* Script table entries and background tile blocks used by this setup sequence,
 * named by their position in it. */
enum {
    SCRIPT_ENTRY_FIRST = 0x0A,
    SCRIPT_ENTRY_SECOND = 0x0B,
    TILE_BLOCK_FIRST = 0x26,
    TILE_BLOCK_SECOND = 0x27,
    SPRITE_RECORD_INDEX = 1,
    /* copy_chatbox_script_end_markers copies the script at this offset; its byte copy runs backwards and leaves
     * the used-up count and the first byte as arguments of the first script entry */
    END_MARKERS_SOURCE_OFFSET = 0x90,
    END_MARKERS_COUNT_LEFT = 0,
};

sub_803BA64_result copy_chatbox_script_standard_frame(u8 *r5_in);
u32 copy_chatbox_script_end_markers(u8 *chatbox_buffer);
u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj_addr);
u32 draw_object_tiles(u32 row_offset, Rec_draw_object_tiles_sub_803A8E2_obj *object);
CopyTilesResult draw_object_tiles_sub_803A8E2(Rec_draw_object_tiles_sub_803A8E2_obj *obj);

CopyTilesResult build_and_copy_background_tile_block(u32 index);

/* sub_803A7EC: scene setup. Copies the two chatbox scripts, steps the sprite
 * animation phase, runs two script entries with their background tile blocks,
 * then draws the object's 2x2 tiles. */
void run_sub_803A7EC(u8 *chatbox_buffer, BattleObject *obj, Rec_draw_object_tiles_sub_803A8E2_obj *tile_object,
                     u32 script_extra_arg) {
    copy_chatbox_script_standard_frame(chatbox_buffer);
    copy_chatbox_script_end_markers(chatbox_buffer);

    u32 first_byte = chatbox_buffer[END_MARKERS_SOURCE_OFFSET];
    u32 anim_phase = sub_803BAE2_logic(SPRITE_RECORD_INDEX, obj);
    run_script_entry(SCRIPT_ENTRY_FIRST, anim_phase, END_MARKERS_COUNT_LEFT, first_byte, script_extra_arg);

    CopyTilesResult first_block = build_and_copy_background_tile_block(TILE_BLOCK_FIRST);
    run_script_entry(SCRIPT_ENTRY_SECOND, first_block.row, first_block.offset, first_block.tile_ptr, script_extra_arg);

    build_and_copy_background_tile_block(TILE_BLOCK_SECOND);
    draw_object_tiles(0, tile_object);
    draw_object_tiles_sub_803A8E2(tile_object);
}

/* Thin adapter: the object in, the saved registers put back. */
Next sub_803A7EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    run_sub_803A7EC(G(u8, R5), G(BattleObject, R5), G(Rec_draw_object_tiles_sub_803A8E2_obj, R5), saved_r8);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── battle_moduleInit_803A820 ── */
/* Tutorial step IDs and background tile block indices used by this init. */
static const u32 BATTLE_TUTORIAL_STEP_A = 0xA;
static const u32 BATTLE_TUTORIAL_STEP_B = 0xB;
static const u32 BATTLE_TILE_BLOCK_A = 0x26;
static const u32 BATTLE_TILE_BLOCK_B = 0x27;

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 module_state;
} call_sub_803BA64_result;
/* register form: generated wrapper: chatbox_copyScriptExpandEndMarkersSet30_803BA64 has no typed C interface yet */
static inline call_sub_803BA64_result call_sub_803BA64(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(chatbox_copyScriptExpandEndMarkersSet30_803BA64);
    return (call_sub_803BA64_result){R5};
}

u32 copy_chatbox_script_end_markers(u8 *chatbox_buffer);
typedef struct {
    u32 effect_arg_a;
    u32 effect_arg_b;
    u32 effect_arg_c;
} call_sub_803BA74_result;
/* generated wrapper: chatbox_copyScriptExpandEndMarkersSet90_803BA74 calls its typed function copy_chatbox_script_end_markers directly (C values, no guest registers) */
static inline call_sub_803BA74_result call_sub_803BA74(u32 chatbox_buffer) {
    u32 result = copy_chatbox_script_end_markers(G(u8, chatbox_buffer));
    return (call_sub_803BA74_result){result, 0x20, 0x11};
}

typedef struct {
    u32 entry_ptr, script_state, tile_row_a, tile_row_b, toolkit, script_arg, script_flags;
} call_sub_803B522_result;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result call_sub_803B522(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result){R4, R5, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 block_arg_a, block_arg_b, block_arg_c, block_ptr, module_state;
} call_sub_803B674_result;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_sub_803B674_result call_sub_803B674(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_sub_803B674_result){R1, R2, R3, R4, R5};
}

typedef struct {
    u32 module_state;
} call_sub_803A8B4_result;
/* register form: generated wrapper: battleObject_stepAndDrawTileBlockAtRow_803A8B4 has no typed C interface yet */
static inline call_sub_803A8B4_result call_sub_803A8B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stepAndDrawTileBlockAtRow_803A8B4);
    return (call_sub_803A8B4_result){R5};
}

CopyTilesResult draw_object_tiles_sub_803A8E2(Rec_draw_object_tiles_sub_803A8E2_obj *obj);
/* generated wrapper: sub_803A8E2 calls its typed function draw_object_tiles_sub_803A8E2 directly (C values, no guest registers) */
static inline u32 call_sub_803A8E2(u32 obj) {
    draw_object_tiles_sub_803A8E2(G(Rec_draw_object_tiles_sub_803A8E2_obj, obj));
    return 1;
}

/* battle_moduleInit_803A820: sets up the battle module from its state. Runs the
 * two tutorial entries and loads the two background tile blocks in between, then
 * redraws the stepped object's tiles and returns that redraw's result. Each call
 * passes its screen arguments on to the next, so nothing is copied here. */
u32 battle_module_init(SubMenu *module_state) {
    call_sub_803BA64_result standard_frame = call_sub_803BA64(module_state);
    call_sub_803BA74_result end_markers = call_sub_803BA74(standard_frame.module_state);

    /* Each tutorial call takes the screen arguments left by the previous call. */
    call_sub_803B522(BATTLE_TUTORIAL_STEP_A, end_markers.effect_arg_a, end_markers.effect_arg_b,
                     end_markers.effect_arg_c);

    call_sub_803B674_result tile_block_a = call_sub_803B674(BATTLE_TILE_BLOCK_A);
    call_sub_803B522(BATTLE_TUTORIAL_STEP_B, tile_block_a.block_arg_a, tile_block_a.block_arg_b,
                     tile_block_a.block_arg_c);
    call_sub_803B674_result tile_block_b = call_sub_803B674(BATTLE_TILE_BLOCK_B);

    call_sub_803A8B4_result stepped_object = call_sub_803A8B4(0, tile_block_b.module_state);
    u32 redraw = call_sub_803A8E2(stepped_object.module_state);
    return redraw;
}

/* battle_moduleInit_803A820 (0x0803A820): thin adapter. */
Next battle_moduleInit_803A820(void) {
    battle_module_init(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battlerFinishAction_803A84E ── */
/* battlerFinishAction_803A84E: marks the battler's main action as performed
 * and resets its sub-state and state bytes. Nothing is returned. */
void battler_finish_action(Rec_battler_finish_action_battler *battler) {
    battler->unk_1E = 1; /* finish flag: the action has been performed */
    battler->unk_1C = 0; /* clear the action's state */
    battler->unk_02 = 0; /* clear the sub-state */
}

/* battlerFinishAction_803A84E(r5 = battler) */
Next battlerFinishAction_803A84E(void) {
    battler_finish_action(G(Rec_battler_finish_action_battler, R5));
    RETURN_TO_CALLER();
}

/* ── sub_803A85C ── */
enum {
    RESET_ANIM_STEP = 4 /* anim step a reset object is forced to */
};

/* Reset a battle object: enable it, clear its pending state byte, and set its anim step to the reset step. */
u32 reset_battle_object(BattleObject *battle_object) {
    battle_object->MoveToFuturePanelStepTimer = 1; /* enable flag */
    battle_object->ContactPanelOffsetX = 0;        /* pending state byte: cleared */
    battle_object->Type = RESET_ANIM_STEP;
    return RESET_ANIM_STEP;
}

Next sub_803A85C(void) {
    reset_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_resetStateBytes_803A86A ── */
/* Clear the object's three state bytes: +0x1F gets 1, +0x1D and +2 get 0. */
u32 reset_object_state_sub_803A86A(Rec_reset_object_state_sub_803A86A_object *object) {
    object->unk_1F = 1;
    object->unk_1D = 0;
    object->unk_02 = 0;
    return 0;
}

Next submenu_resetStateBytes_803A86A(void) {
    reset_object_state_sub_803A86A(G(Rec_reset_object_state_sub_803A86A_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_markTurnCompleted_803A878 ── */
enum {
    TURN_COMPLETED_OBJECT_TYPE = 4 /* object Type once its turn is completed */
};

/* Marks a battle object's turn as completed: sets its AI type to 1, clears its contact offset Y, and
 * sets its type to the turn-completed type, which it also returns. */
u32 mark_turn_completed(BattleObject *object) {
    object->AIType = 1;
    object->ContactOffsetY = 0;
    object->Type = TURN_COMPLETED_OBJECT_TYPE;
    return TURN_COMPLETED_OBJECT_TYPE;
}

Next battle_markTurnCompleted_803A878(void) {
    mark_turn_completed(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── objectStepTable_803A886 ── */
enum { PALETTE_REGION = 0x05, VRAM_REGION = 0x06, OAM_REGION = 0x07 };

/* Palette and video RAM duplicate byte writes across the addressed halfword.
 * OAM ignores byte writes. */
static void store_step_byte(u8 *slot, u8 value) {
    uintptr_t address = (uintptr_t)slot;

    switch (address >> 24) {
    case PALETTE_REGION:
    case VRAM_REGION:
        slot -= address & 1;
        slot[0] = value;
        slot[1] = value;
        break;
    case OAM_REGION:
        break;
    default:
        *slot = value;
        break;
    }
}

/* Advance a table-driven step using the object's step and countdown bytes.
 * A zero step is inactive. A null table entry ends the sequence. */
void advance_object_step(u8 *object, u32 stepOffset, u32 timerOffset) {
    u8 *stepSlot = &object[stepOffset];
    u8 *timerSlot = &object[timerOffset];

    if (*stepSlot == 0) {
        return;
    }

    /* Keep ticking while the countdown is positive. */
    s32 timer = *timerSlot - 1;
    store_step_byte(timerSlot, timer);
    if (timer > 0) {
        return;
    }

    /* Use the full step index for the lookup even if the stored byte wraps. */
    u32 step = *stepSlot + 1;
    store_step_byte(stepSlot, step);
    const Rec_off_803A910 *entry = &off_803A910[step];

    if (entry->unk_00 == NULL) {
        /* End the sequence and clear its countdown. */
        store_step_byte(stepSlot, 0);
        store_step_byte(timerSlot, 0);
        return;
    }

    /* Load the next step's duration. */
    store_step_byte(timerSlot, entry->unk_04);
}

Next objectStepTable_803A886(void) {
    advance_object_step(G(u8, R5), R0, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepAndDrawTileBlockAtRow_803A8B4 ── */
void advance_object_step(u8 *base, u32 stepOffset, u32 timerOffset);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    STEP_INDEX_OFFSET = 0x1E, /* object byte holding the current step */
    STEP_TIMER_OFFSET = 0x1C, /* object field counting down the current step */
    TILE_BLOCK_COLUMN = 1,
    TILE_BLOCK_BASE_ROW = 1,
    TILE_BLOCK_SIZE = 2 /* width and height of the stamped block */
};

/* Advance the object's table-driven step, then stamp the step's 2x2 tile graphic onto
 * background tile block 0. Byte 2 of the object picks the step table (nonzero:
 * off_803A910, zero: off_803A960). row_offset is added to the base row.
 * Returns the column the block was drawn at. */
u32 draw_object_tiles(u32 row_offset, Rec_draw_object_tiles_sub_803A8E2_obj *object) {
    advance_object_step((u8 *)object, STEP_INDEX_OFFSET, STEP_TIMER_OFFSET);

    u8 step = object->unk_1E;
    u16 *tile_ids = object->unk_02 != 0 ? off_803A910[step].unk_00 : off_803A960[step].unk_00;

    copy_background_tile_block(TILE_BLOCK_COLUMN, TILE_BLOCK_BASE_ROW + row_offset, 0, tile_ids, TILE_BLOCK_SIZE,
                               TILE_BLOCK_SIZE);
    return TILE_BLOCK_COLUMN;
}

/* battleObject_stepAndDrawTileBlockAtRow_803A8B4(r0 = row offset, r5 = object) -> r0, r5 */
Next battleObject_stepAndDrawTileBlockAtRow_803A8B4(void) {
    /* The original's pop restores r4 and r5, so hold the entry values across the calls. */
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    R0 = draw_object_tiles(R0, G(Rec_draw_object_tiles_sub_803A8E2_obj, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sub_803A8E2 ── */
void advance_object_step(u8 *base, u32 stepOffset, u32 timerOffset);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    OBJECT_STEP_OFFSET = 0x1F,       /* byte of the object holding its current step */
    OBJECT_STEP_TIMER_OFFSET = 0x1D, /* byte of the object counting down the step */
    TILES_START_COLUMN = 1,
    TILES_START_ROW = 4,
    TILES_BLOCK_INDEX = 0, /* 32x32 background tile block */
    TILES_WIDTH = 2,
    TILES_HEIGHT = 2
};

/* Sub-routine of the object's step update: runs the object's step, then draws its
 * 2x2 block of background tiles. The tile set is chosen by the current step
 * (one entry per step in a per-variant table). Variant 0 selects the second
 * table. Returns the state the tile copy ends in. */
CopyTilesResult draw_object_tiles_sub_803A8E2(Rec_draw_object_tiles_sub_803A8E2_obj *obj) {
    advance_object_step((u8 *)obj, OBJECT_STEP_OFFSET, OBJECT_STEP_TIMER_OFFSET);

    u32 tile_set = obj->unk_1F;
    u16 *tile_ids;
    if (obj->unk_02 == 0) {
        tile_ids = off_803A960[tile_set].unk_00;
    } else {
        tile_ids = off_803A910[tile_set].unk_00;
    }

    return copy_background_tile_block(TILES_START_COLUMN, TILES_START_ROW, TILES_BLOCK_INDEX, tile_ids, TILES_WIDTH,
                                      TILES_HEIGHT);
}

/* sub_803A8E2: inputs r5 (object pointer); outputs nz c v r0 r1 r2 r3 lr.
 * The original's pop restores r4 and r5 to their entry values after the
 * tile copy, so the adapter restores them the same way. The result registers
 * and flags are left as the tile copy leaves them. */
Next sub_803A8E2(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    CopyTilesResult copy = draw_object_tiles_sub_803A8E2(G(Rec_draw_object_tiles_sub_803A8E2_obj, R5));
    R4 = entry_r4, R5 = entry_r5;
    R0 = TILES_START_COLUMN, R1 = copy.row;
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    SET_FLAGS_CMP(copy.row, copy.end_row);
    RETURN_TO_CALLER();
}

/* ── battle_tickUseCounterAndRunModuleInit_803A9CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_803A9CC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

DecResult decrement_use_counter(u32 *counter_addr);
/* generated wrapper: object_consumeUseCounter_803BB80 calls its typed function decrement_use_counter directly (C values, no guest registers) */
static inline bool call_object_consumeUseCounter_803BB80_sub_803A9CC(u32 *uses_remaining) {
    DecResult result = decrement_use_counter(uses_remaining);
    return result.result == 0;
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_sub_803A9CC(SubMenu *module_state) {
    battle_module_init(module_state);
}

enum {
    /* Chatbox flag that, while set, keeps the use counter from being consumed. */
    CHATBOX_FLAG_HOLD_USE_COUNTER = 0x80,
    /* Jump offset written when there was no use left to consume. */
    MODULE_STATE_USES_EXHAUSTED = 0xC
};

/* The use counter kept in the module state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x28];
    u32 UsesRemaining;
} UseCounterRecord;

/* Unless the chatbox hold flag is set, consume one use and mark the module state if none was left.
 * Then always run battle module init. */
void update_object_use_state(SubMenu *module_state) {
    UseCounterRecord *record = (UseCounterRecord *)module_state;

    if (call_chatbox_mask_eFlags2009F38_sub_803A9CC(CHATBOX_FLAG_HOLD_USE_COUNTER)) {
        if (!call_object_consumeUseCounter_803BB80_sub_803A9CC(&record->UsesRemaining)) {
            module_state->JumpOffset01 = MODULE_STATE_USES_EXHAUSTED;
        }
    }
    call_battle_moduleInit_803A820_sub_803A9CC(module_state);
}

/* battle_tickUseCounterAndRunModuleInit_803A9CC(r5 = module state) */
Next battle_tickUseCounterAndRunModuleInit_803A9CC(void) {
    u32 saved_r5 = R5;
    update_object_use_state(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_chipSelectFrameUpdate ── */
u32 chip_select_cursor_move(u32 layout, u32 sound_param, Rec_chip_select_cursor_move_menu *menu);
void exit_submenu_after_stack_pop(Rec_reset_object_state_sub_803A86A_object *battler, u32 sound_param);
void dispatch_substate(u32 sound_arg, Rec_dispatch_substate_battle_obj *battle_obj);
void play_cursor_move_sfx_and_mark_slot(BattleObject *slot, u32 sound_param);
void advance_move_step(u32 sfxArg, BattleObject *battleObj);
void remove_last_entry(EntryListRecord *record, u32 sound_param);
void battle_setup_sequence(u8 *chatbox_buffer, u32 script_param);
u32 draw_overlay_tiles(u32 style, Rec_draw_overlay_tiles_state *state);

/* Results of the cursor move that select a button handler; 0 means no button action. */
enum {
    ACTION_EXIT_SUBMENU = 1,
    ACTION_DISPATCH_SUBSTATE = 2,
    ACTION_CURSOR_SFX_AND_MARK = 3,
    ACTION_ADVANCE_MOVE_STEP = 4,
    ACTION_REMOVE_LAST_ENTRY = 5
};

/* submenu_chipSelectFrameUpdate (0803A9E6): move the cursor, run the handler the move
 * selected (if any), then set up the scene display and redraw the overlay frame tiles.
 * All of these work on the same chip-select menu memory. */
void chip_select_frame_update(Rec_chip_select_cursor_move_menu *menu, u32 sound_param, u32 script_param) {
    u32 action = chip_select_cursor_move(0, sound_param, menu);

    if (action != 0) {
        switch (action) {
        case ACTION_EXIT_SUBMENU:
            exit_submenu_after_stack_pop((Rec_reset_object_state_sub_803A86A_object *)menu, sound_param);
            break;
        case ACTION_DISPATCH_SUBSTATE:
            dispatch_substate(sound_param, (Rec_dispatch_substate_battle_obj *)menu);
            break;
        case ACTION_CURSOR_SFX_AND_MARK:
            play_cursor_move_sfx_and_mark_slot((BattleObject *)menu, sound_param);
            break;
        case ACTION_ADVANCE_MOVE_STEP:
            advance_move_step(sound_param, (BattleObject *)menu);
            break;
        case ACTION_REMOVE_LAST_ENTRY:
            remove_last_entry((EntryListRecord *)menu, sound_param);
            break;
        default:
            break; /* past the handler table: out of domain */
        }
    }

    battle_setup_sequence((u8 *)menu, script_param);
    draw_overlay_tiles(0, (Rec_draw_overlay_tiles_state *)menu);
}

/* submenu_chipSelectFrameUpdate: r5 = chip-select menu, r2 = sound argument, r8 = script argument */
Next submenu_chipSelectFrameUpdate(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_r8 = R8;
    chip_select_frame_update(G(Rec_chip_select_cursor_move_menu, entry_r5), R2, entry_r8);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R8 = entry_r8;
    RETURN_TO_CALLER();
}

/* ── handleExitSubmenu_803AA24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxStackPopResult chatbox_stack_pop(u32 depthOffset, u32 stackOffset, u8 *chatbox, u32 r2);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void battler_finish_action(Rec_battler_finish_action_battler *battler);
/* generated wrapper: battlerFinishAction_803A84E calls its typed function battler_finish_action directly (C values, no guest registers) */
static inline void call_battlerFinishAction_803A84E(Rec_battler_finish_action_battler *battler) {
    battler_finish_action(battler);
}

enum {
    SUBMENU_STACK_DEPTH_OFFSET = 0x10, /* where the submenu stack's depth sits in the object */
    SUBMENU_STACK_OFFSET = 0x30        /* where the submenu stack's entries sit in the object */
};

/* Exit the submenu: pop the submenu stack, and if that succeeded, clear the
 * submenu-open byte in the battler object, play the exit sound, and finish
 * the battler's action. */
void exit_submenu_after_stack_pop(Rec_reset_object_state_sub_803A86A_object *battler, u32 sound_param) {
    ChatboxStackPopResult pop;
    pop = chatbox_stack_pop(SUBMENU_STACK_DEPTH_OFFSET, SUBMENU_STACK_OFFSET, (u8 *)battler, sound_param);
    if (pop.popped == 0) {
        return; /* stack pop failed: nothing to exit */
    }

    battler->unk_13 = 0;                                 /* clear the submenu-open flag */
    play_sound_effect(SOUND_EXIT_SUBMENU, pop.end_byte); /* the pop may have replaced the sound parameter */
    call_battlerFinishAction_803A84E((Rec_battler_finish_action_battler *)battler);
}

/* handleExitSubmenu_803AA24: r5 = battler, r2 = sound parameter; the original's push/pop restores r4-r7. */
Next handleExitSubmenu_803AA24(void) {
    exit_submenu_after_stack_pop(G(Rec_reset_object_state_sub_803A86A_object, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObj_dispatchSubstate_803AA40 ── */
/* Substate handler dispatch for a battle object.
 * The substate byte of the object selects one of seven handlers; any other value
 * uses the eighth handler (the table's last entry). */

void jack_in_pet_menu_select(u32 entry_r2, Rec_sub_803BB2C_result_r5 *menu);
void show_network_result_text(u32 sound_param, Rec_show_network_result_text_menu_state *menu_state);
void toggle_submenu_mode(u32 soundArg, SubmenuState *submenuObj);
void battleObject_attemptJackIn(BattleObject *battleObject);
void try_jack_in_battle_tryJackIn(BattleObject *object);
void advance_move_step(u32 sfxArg, BattleObject *battleObj);
void remove_last_entry(EntryListRecord *record, u32 sound_param);
BattleObject *shop_buy_menu_confirm(u32 menu_arg, BattleObject *obj);

/* Substate codes that have their own handler. */
enum {
    SUBSTATE_PET_MENU_JACK_IN = 0x3F,
    SUBSTATE_NETWORK_RESULT_TEXT = 0x40,
    SUBSTATE_TOGGLE_MODE = 0x3C,
    SUBSTATE_ATTEMPT_JACK_IN = 0x3A,
    SUBSTATE_TRY_JACK_IN = 0x3B,
    SUBSTATE_ADVANCE_MOVE = 0x3D,
    SUBSTATE_REMOVE_LAST_ENTRY = 0x3E,
    HANDLED_SUBSTATE_COUNT = 7
};

/* Byte offsets of the handlers in the jump table. */
enum {
    HANDLER_ENTRY_SIZE = 4,
    HANDLER_PET_MENU_JACK_IN = 0,
    HANDLER_NETWORK_RESULT_TEXT = 4,
    HANDLER_TOGGLE_MODE = 8,
    HANDLER_ATTEMPT_JACK_IN = 12,
    HANDLER_TRY_JACK_IN = 16,
    HANDLER_ADVANCE_MOVE = 20,
    HANDLER_REMOVE_LAST_ENTRY = 24,
    HANDLER_SHOP_CONFIRM = 28 /* default handler */
};

/* Table offset of the handler for a substate code. */
static u32 substate_table_offset(u8 state) {
    static const u8 handled_states[HANDLED_SUBSTATE_COUNT] = {
        SUBSTATE_PET_MENU_JACK_IN, SUBSTATE_NETWORK_RESULT_TEXT, SUBSTATE_TOGGLE_MODE,      SUBSTATE_ATTEMPT_JACK_IN,
        SUBSTATE_TRY_JACK_IN,      SUBSTATE_ADVANCE_MOVE,        SUBSTATE_REMOVE_LAST_ENTRY};
    for (u32 i = 0; i < HANDLED_SUBSTATE_COUNT; i++) {
        if (state == handled_states[i]) {
            return i * HANDLER_ENTRY_SIZE;
        }
    }
    return HANDLER_SHOP_CONFIRM;
}

/* Run the handler for the object's substate. */
void dispatch_substate(u32 sound_arg, Rec_dispatch_substate_battle_obj *battle_obj) {
    SubmenuState *object = (SubmenuState *)battle_obj;

    switch (substate_table_offset(battle_obj->unk_08)) {
    case HANDLER_PET_MENU_JACK_IN:
        jack_in_pet_menu_select(sound_arg, (Rec_sub_803BB2C_result_r5 *)object);
        break;
    case HANDLER_NETWORK_RESULT_TEXT:
        show_network_result_text(sound_arg, (Rec_show_network_result_text_menu_state *)battle_obj);
        break;
    case HANDLER_TOGGLE_MODE:
        toggle_submenu_mode(sound_arg, object);
        break;
    case HANDLER_ATTEMPT_JACK_IN:
        battleObject_attemptJackIn((BattleObject *)object);
        break;
    case HANDLER_TRY_JACK_IN:
        try_jack_in_battle_tryJackIn((BattleObject *)battle_obj);
        break;
    case HANDLER_ADVANCE_MOVE:
        advance_move_step(sound_arg, (BattleObject *)battle_obj);
        break;
    case HANDLER_REMOVE_LAST_ENTRY:
        remove_last_entry((EntryListRecord *)battle_obj, sound_arg);
        break;
    case HANDLER_SHOP_CONFIRM:
        shop_buy_menu_confirm(sound_arg, (BattleObject *)battle_obj);
        break;
    default:
        break; /* the offset is always one of the table's entries */
    }
}

/* battleObj_dispatchSubstate_803AA40 (0803AA40): r5 = battle object */
Next battleObj_dispatchSubstate_803AA40(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    dispatch_substate(R2, G(Rec_dispatch_substate_battle_obj, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── jackInPetMenuSelectState_803AAA0 ── */
u32 scan_list_terminator(u8 *base, u32 offset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context);
void copy_and_blank_trailing(Rec_sub_803BB2C_result_r5 *base, u32 src_offset, u32 dest_offset, u32 byte_count);

enum {
    JACK_IN_TEXT_OFFSET_jackInPetMenuSelectState_803AAA0 =
        0x30,                        /* text slots that must be empty to jack in, and the copy source */
    JACK_IN_TEXT_COPY_OFFSET = 0x70, /* where that text region is copied to */
    JACK_IN_TEXT_COPY_BYTES = 0x20,
    JACK_IN_ALLOWED_SCRIPT = 0x16, /* network text script for a successful jack-in */
    JACK_IN_BLOCKED_SCRIPT = 0x14, /* network text script for a refused jack-in */
    MENU_STATE_JACK_IN_ALLOWED = 0x18,
    MENU_STATE_JACK_IN_BLOCKED = 0x1C
};

/* Pet menu "jack in" selection.
 * If the checked text slots are empty, jacking in is allowed: play the select sound, run the
 * matching network script, copy the text region and advance the menu sub-state.
 * Otherwise play the can't-jack-in sound, run the refusal script and set the blocked sub-state.
 * sound_param is handed to the sound effect call unchanged.
 * The script runner's context value is not used here, so 0 is passed.
 * The menu record's address arrives as a u32, the type the callers of this function pass. */
void jack_in_pet_menu_select(u32 sound_param, Rec_sub_803BB2C_result_r5 *menu) {
    Rec_sub_803BB2C_result_r5 *menu_record = menu;

    if (scan_list_terminator((u8 *)menu, JACK_IN_TEXT_OFFSET_jackInPetMenuSelectState_803AAA0) == 0) {
        /* Jack-in allowed */
        play_sound_effect(SOUND_MENU_SELECT, sound_param);
        run_chatbox_script_for_state(JACK_IN_ALLOWED_SCRIPT, 0);
        copy_and_blank_trailing(menu_record, JACK_IN_TEXT_OFFSET_jackInPetMenuSelectState_803AAA0,
                                JACK_IN_TEXT_COPY_OFFSET, JACK_IN_TEXT_COPY_BYTES);
        menu_record->unk_01 = MENU_STATE_JACK_IN_ALLOWED;
    } else {
        /* Jack-in blocked */
        play_sound_effect(SOUND_CANT_JACK_IN, sound_param);
        run_chatbox_script_for_state(JACK_IN_BLOCKED_SCRIPT, 0);
        menu_record->unk_01 = MENU_STATE_JACK_IN_BLOCKED;
    }
}

/* jackInPetMenuSelectState_803AAA0: r2 and r5 in, r10 unchanged, no flag outputs. */
Next jackInPetMenuSelectState_803AAA0(void) {
    jack_in_pet_menu_select(R2, G(Rec_sub_803BB2C_result_r5, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_showNetworkResultText ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);

enum {
    /* text scripts shown for the network result, picked by the result flag byte */
    RESULT_TEXT_SCRIPT_FLAG_CLEAR = 0x1A,
    RESULT_TEXT_SCRIPT_FLAG_SET = 0x18,
    /* stored into the menu state once the result text has been started */
    MENU_STATE_RESULT_TEXT_SHOWN = 0x10,
};

u32 read_status_byte(void);
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline bool call_submenu_readResultFlagByte_803C3E0_submenu_showNetworkResultText(void) {
    u32 result = read_status_byte();
    return result == 0;
}

/* Plays the menu select sound, then shows the network result text in the chatbox.
 * The text script depends on whether the result flag reads zero.
 * Afterwards the menu state is advanced. */
void show_network_result_text(u32 sound_param, Rec_show_network_result_text_menu_state *menu_state) {
    play_sound_effect(SOUND_MENU_SELECT, sound_param);

    bool result_flag_zero = call_submenu_readResultFlagByte_803C3E0_submenu_showNetworkResultText();
    u32 script = result_flag_zero ? RESULT_TEXT_SCRIPT_FLAG_CLEAR : RESULT_TEXT_SCRIPT_FLAG_SET;

    run_chatbox_script_for_state(script, script);
    menu_state->unk_01 = MENU_STATE_RESULT_TEXT_SHOWN;
}

Next submenu_showNetworkResultText(void) {
    /* The original pops r4-r7 from its stack, so every one of them ends as it began. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_network_result_text(R2, G(Rec_show_network_result_text_menu_state, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_toggleMode ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CallerRegs_sub_803A752 process_entries_4_to_15(CallerRegs_sub_803A752 saved);
CopyTilesResult load_background_tile_range(void);
void load_submenu_background_tile_blocks(void);

void load_background_tile_block_range(void);
/* generated wrapper: battle_loadBackgroundTileBlockRange_803A776 calls its typed function load_background_tile_block_range directly (C values, no guest registers) */
static inline void call_battle_loadBackgroundTileBlockRange_803A776_submenu_toggleMode(void) {
    load_background_tile_block_range();
}

/* Flip the submenu's mode flag and reload the background tiles for the new mode:
 * flag 0 loads the tile range, flag 1 loads the tile block range. */
void toggle_submenu_mode(u32 soundArg, SubmenuState *submenuObj) {
    play_sound_effect(SOUND_CUR_MOVE_80, soundArg);

    SubmenuState *submenu = submenuObj;
    u8 mode = submenu->Mode ^ 1;
    submenu->Mode = mode;

    if (mode == 0) {
        process_entries_4_to_15((CallerRegs_sub_803A752){0, (uintptr_t)submenuObj});
        load_background_tile_range();
    } else {
        call_battle_loadBackgroundTileBlockRange_803A776_submenu_toggleMode();
        load_submenu_background_tile_blocks();
    }
}

/* submenu_toggleMode: 0803AAF6-0803AB20 THUMB
 * inputs: r2 r5 r10 lr; r4-r7 and r10 are restored on return. Flags are clobbered. */
Next submenu_toggleMode(void) {
    u32 saved_r4 = R4, object = R5;
    toggle_submenu_mode(R2, G(SubmenuState, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_attemptJackIn_803AB20 ── */
u32 reset_battle_object(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
EntryChange edit_current_entry(u32 opSet, u32 listOffset, u32 indexOffset, u8 *object, u32 *opResult);

enum {
    JACK_IN_ENTRY_OP_SET = 0,
    JACK_IN_LIST_START = 0x30,   /* where the object's list of 2-byte entries begins */
    JACK_IN_LIST_CURSOR = 0x10,  /* where the object keeps the index into that list */
    JACK_IN_STARTED_STATE = 0x20 /* stored in the object once the jack-in starts */
};

/* Start a jack-in if the object's current list entry can be changed: mark the object,
 * play the cursor-move sound and reset the object. Otherwise only play the can't-jack-in sound. */
void battleObject_attemptJackIn(BattleObject *battleObject) {
    BattleObject *object = battleObject;
    /* the entry edit may replace this; it is handed on to the sound call */
    u32 soundParam = JACK_IN_LIST_CURSOR;
    EntryChange change =
        edit_current_entry(JACK_IN_ENTRY_OP_SET, JACK_IN_LIST_START, JACK_IN_LIST_CURSOR, (u8 *)object, &soundParam);

    if (change.after == change.before) {
        play_sound_effect(SOUND_CANT_JACK_IN, soundParam);
        return;
    }

    object->PanelY = JACK_IN_STARTED_STATE;
    play_sound_effect(SOUND_CUR_MOVE_80, soundParam);
    reset_battle_object(object);
}

/* battleObject_attemptJackIn_803AB20(r5 = battle object) */
Next battleObject_attemptJackIn_803AB20(void) {
    battleObject_attemptJackIn(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tryJackIn ── */
u32 reset_battle_object(BattleObject *battle_object);
/* generated wrapper: sub_803A85C calls its typed function reset_battle_object directly (C values, no guest registers) */
static inline void call_sub_803A85C_battle_tryJackIn(BattleObject *battle_object) {
    reset_battle_object(battle_object);
}

EntryChange edit_current_entry(u32 opSet, u32 listOffset, u32 indexOffset, u8 *object, u32 *opResult);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    JACK_IN_TABLE_OP_SET = 1,    /* table operation set used to check the jack-in spot */
    JACK_IN_LIST_OFFSET = 0x30,  /* where the object's list of 2-byte entries starts */
    JACK_IN_INDEX_OFFSET = 0x10, /* where the object's current entry index is */
    PENDING_STATE_JACK_IN = 0x20 /* pending state of an object that is jacking in */
};

/* battle_tryJackIn (0803AB46): if editing the current list entry changes it, mark the object as jacking in,
 * play the move sound and reset the object.
 * Otherwise play the "can't jack in" sound. */
void try_jack_in_battle_tryJackIn(BattleObject *object) {

    BattleObject *jackingObject = object;
    u32 opResult = JACK_IN_INDEX_OFFSET;
    EntryChange change = edit_current_entry(JACK_IN_TABLE_OP_SET, JACK_IN_LIST_OFFSET, JACK_IN_INDEX_OFFSET,
                                            (u8 *)jackingObject, &opResult);
    if (change.after == change.before) {
        play_sound_effect(SOUND_CANT_JACK_IN, opResult);
        return;
    }
    jackingObject->PanelY = PENDING_STATE_JACK_IN; /* this byte holds the pending state here */
    play_sound_effect(SOUND_CUR_MOVE_80, opResult);
    call_sub_803A85C_battle_tryJackIn(jackingObject);
}

Next battle_tryJackIn(void) {
    try_jack_in_battle_tryJackIn(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_advanceMoveStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_entry_list(u8 *base, u32 countOffset, u32 listOffset);
/* generated wrapper: list_moveE5MarkToSecondByte_803C040 calls its typed function scan_entry_list directly (C values, no guest registers) */
static inline void call_sub_803C040(u32 countOffset, u32 listOffset, BattleObject *base) {
    scan_entry_list((u8 *)base, countOffset, listOffset);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_advanceMoveStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CurDoneResult mark_battle_obj_cur_done(BattleObject *obj, u32 sound_arg);
/* generated wrapper: markBattleObjCurDone_803ABDC calls its typed function mark_battle_obj_cur_done directly (C values, no guest registers) */
static inline void call_markBattleObjCurDone_803ABDC_battle_advanceMoveStep(u32 sound_arg, BattleObject *obj) {
    mark_battle_obj_cur_done(obj, sound_arg);
}

/* Offsets passed to the list scanner: the byte count sits at the move step counter (+0x10),
 * and the entry list starts at +0x30. */
enum { MOVE_STEP_COUNT_OFFSET = 0x10, MOVE_ENTRY_LIST_OFFSET = 0x30 };

/* Advance a battle object's move step (u8 at +0x10) while steps remain (u16 at +0x24).
 * Then clear the flag at +0x13 and play the move sound. Past the last step, mark the
 * current move done instead. Other files call this function directly, so it is not static. */
void advance_move_step(u32 sfxArg, BattleObject *battleObj) {
    u32 step = battleObj->CurAnim + 1;
    u32 stepCount = battleObj->HP;

    if ((s32)step > (s32)stepCount) {
        call_markBattleObjCurDone_803ABDC_battle_advanceMoveStep(sfxArg, battleObj);
        return;
    }

    battleObj->CurAnim = step;
    call_sub_803C040(MOVE_STEP_COUNT_OFFSET, MOVE_ENTRY_LIST_OFFSET, battleObj);
    battleObj->PanelY = 0;
    call_PlaySoundEffect_battle_advanceMoveStep(SOUND_CUR_MOVE_80, sfxArg);
}

/* battle_advanceMoveStep: 0803AB6C-0803AB94 THUMB, bn6f asm03_1_1.s:4544
 *   inputs:  r2 r5 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r10 lr
 *   preserved: r2 r4 r5 r6 r7 r10 */
Next battle_advanceMoveStep(void) {
    advance_move_step(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_decrementByte10_803AB94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u8 *call_chatbox_reclaimFreeListTail_803C0BE_sub_803AB94(u32 count_index, u32 list_offset, u8 *chatbox) {
    reclaim_free_list_tail(chatbox, count_index, G(u8, (u32)(uintptr_t)chatbox + list_offset),
                           (u32)(uintptr_t)chatbox + list_offset, list_offset);
    return chatbox;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* layout as this function uses it: a list of entries with its entry count */

enum {
    ENTRY_COUNT_INDEX = 0x10, /* where the entry count lies in the record */
    ENTRY_LIST_OFFSET = 0x30  /* where the entry list starts in the record */
};

/* Remove the last entry, if there is one: lower the count, reclaim the free tail
 * of the list and play the cursor move sound. */
void remove_last_entry(EntryListRecord *record, u32 sound_param) {
    if (record->EntryCount == 0) {
        return;
    }

    record->EntryCount--;
    call_chatbox_reclaimFreeListTail_803C0BE_sub_803AB94(ENTRY_COUNT_INDEX, ENTRY_LIST_OFFSET, (u8 *)record);
    record->unk_13 = 0;
    play_sound_effect(SOUND_CUR_MOVE_80, sound_param);
}

/* submenu_decrementByte10_803AB94: adapter. r4-r7 end with their entry values, as the original's push/pop leaves them. */
Next submenu_decrementByte10_803AB94(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    remove_last_entry(G(EntryListRecord, entry_r5), R2);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_confirm_803ABB4 ── */
/* Shop buy menu: the entry script lookup row and column (sub_803BF70). */
enum {
    SHOP_CONFIRM_SCRIPT_ROW = 0x10,
    SHOP_CONFIRM_SCRIPT_COL = 0x30,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_shopBuyMenu_confirm_803ABB4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void store_table_value_sub_803BF70(MenuScriptState *base, u32 slot, u32 dest_offset);
/* generated wrapper: sub_803BF70 calls its typed function store_table_value_sub_803BF70 directly (C values, no guest registers) */
static inline BattleObject *call_sub_803BF70_shopBuyMenu_confirm_803ABB4(u32 slot, u32 dest_offset,
                                                                         BattleObject *base) {
    store_table_value_sub_803BF70((MenuScriptState *)base, slot, dest_offset);
    return base;
}

u32 reset_battle_object(BattleObject *battle_object_addr);
/* generated wrapper: sub_803A85C calls its typed function reset_battle_object directly (C values, no guest registers) */
static inline void call_sub_803A85C(BattleObject *battle_object_addr) {
    reset_battle_object(battle_object_addr);
}

CurDoneResult mark_battle_obj_cur_done(BattleObject *obj, u32 sound_arg);
/* generated wrapper: markBattleObjCurDone_803ABDC calls its typed function mark_battle_obj_cur_done directly (C values, no guest registers) */
static inline void call_markBattleObjCurDone_803ABDC(u32 sound_arg, BattleObject *obj) {
    mark_battle_obj_cur_done(obj, sound_arg);
}

/* Shop buy menu confirm on a battle object. If the buy count (the CurAnim byte
 * in this object's data) is below the limit (the HP halfword), play the menu
 * select sound, clear the panel flag, append the shop script entry and reset
 * the object's pose. Otherwise mark the object's current action done.
 * Returns the object, which is left as it was on entry. */
BattleObject *shop_buy_menu_confirm(u32 menu_arg, BattleObject *obj) {
    u8 count = obj->CurAnim;
    u16 limit = obj->HP;

    if (count < limit) {
        call_PlaySoundEffect_shopBuyMenu_confirm_803ABB4(SOUND_MENU_SELECT, menu_arg);
        obj->PanelY = 0;
        BattleObject *obj_addr =
            call_sub_803BF70_shopBuyMenu_confirm_803ABB4(SHOP_CONFIRM_SCRIPT_ROW, SHOP_CONFIRM_SCRIPT_COL, obj);
        call_sub_803A85C(obj_addr);
    } else {
        call_markBattleObjCurDone_803ABDC(menu_arg, obj);
    }
    return obj;
}

/* shopBuyMenu_confirm_803ABB4(r2, r5) -> r5 (r10 is left by the callees) */
Next shopBuyMenu_confirm_803ABB4(void) {
    R5 = (u32)(uintptr_t)shop_buy_menu_confirm(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── markBattleObjCurDone_803ABDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC
call_PlaySoundEffect_markBattleObjCurDone_803ABDC(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

/* markBattleObjCurDone_803ABDC: 0803ABDC-0803ABF4 THUMB, bn6f asm03_1_1.s:4451
 * Marks a battle object's current move as done. If the object is not already
 * marked (state byte is not the "done" state), it plays the cursor-move sound,
 * clears the panel Y byte, and sets the state to "done".
 * Returns the "done" state value on both paths. */

enum {
    BATTLE_OBJ_STATE_CUR_DONE = 0x3F,
};

#define FLAG_OPERAND_SIGN_BIT 0x80000000u

CurDoneResult mark_battle_obj_cur_done(BattleObject *obj, u32 sound_arg) {
    CurDoneResult out;
    out.doneState = BATTLE_OBJ_STATE_CUR_DONE;

    if (obj->CurState == BATTLE_OBJ_STATE_CUR_DONE) {
        out.flagOperandA = BATTLE_OBJ_STATE_CUR_DONE;
        out.flagOperandB = BATTLE_OBJ_STATE_CUR_DONE;
        return out;
    }

    call_PlaySoundEffect_result_markBattleObjCurDone_803ABDC snd =
        call_PlaySoundEffect_markBattleObjCurDone_803ABDC(SOUND_CUR_MOVE_80, sound_arg);

    obj->PanelY = 0;
    obj->CurState = BATTLE_OBJ_STATE_CUR_DONE;

    if (snd.c) {
        if (snd.v) {
            out.flagOperandA = FLAG_OPERAND_SIGN_BIT; /* C=1, V=1 */
            out.flagOperandB = 1;
        } else {
            out.flagOperandA = 1; /* C=1, V=0 */
            out.flagOperandB = 0;
        }
    } else {
        if (snd.v) {
            /* Falls back to C=1, V=1. Verify that PlaySoundEffect never ends in this state. */
            out.flagOperandA = FLAG_OPERAND_SIGN_BIT;
            out.flagOperandB = 1;
        } else {
            out.flagOperandA = 0; /* C=0, V=0 */
            out.flagOperandB = FLAG_OPERAND_SIGN_BIT + 1;
        }
    }
    return out;
}

Next markBattleObjCurDone_803ABDC(void) {
    CurDoneResult res = mark_battle_obj_cur_done(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_playCursorMoveSfxAndMarkSlot_803ABF4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { SLOT_MARK_FILLED = 0x3F };

/* Play the cursor-move sound, then mark the panel slot as filled. */
void play_cursor_move_sfx_and_mark_slot(BattleObject *slot, u32 sound_param) {
    play_sound_effect(SOUND_CUR_MOVE_80, sound_param);
    slot->CurState = SLOT_MARK_FILLED;
}

/* battle_playCursorMoveSfxAndMarkSlot_803ABF4(r2 = sound parameter, r5 = slot object) */
Next battle_playCursorMoveSfxAndMarkSlot_803ABF4(void) {
    play_cursor_move_sfx_and_mark_slot(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_startTransitionStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_startTransitionStep(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_battle_startTransitionStep(void) {
    return chatbox_get_state();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_startTransitionStep(SubMenu *module_state) {
    battle_module_init(module_state);
}

enum {
    CHATBOX_HOLD_FLAG = 0x80,            /* chatbox flag that skips the chatbox check and fade */
    TRANSITION_STEP_CHATBOX_BUSY = 0x0C, /* next step while the chatbox is still busy */
    TRANSITION_STEP_FADE_STARTED = 0x14, /* next step once the screen fade has started */
    BATTLE_START_FADE_ID = 0x0C,
    BATTLE_START_FADE_TIMER = 0x10
};

/* battle_startTransitionStep (0803AC02): if the chatbox mask flag is clear, either start
 * the battle-start screen fade (chatbox idle) or record that the chatbox is busy. Then run
 * the battle module init step. */
void battle_startTransitionStep_body(SubMenu *module_state) {
    if (call_chatbox_mask_eFlags2009F38_battle_startTransitionStep(CHATBOX_HOLD_FLAG)) {
        if (call_chatbox_GetState_8045F4C_battle_startTransitionStep() != 0) {
            module_state->JumpOffset01 = TRANSITION_STEP_CHATBOX_BUSY;
        } else {
            /* The two zeros only matter when no fade is started, which cannot happen
             * with this fade id. */
            set_screen_fade(BATTLE_START_FADE_ID, BATTLE_START_FADE_TIMER, 0);
            module_state->JumpOffset01 = TRANSITION_STEP_FADE_STARTED;
        }
    }

    call_battle_moduleInit_803A820_battle_startTransitionStep(module_state);
}

/* battle_startTransitionStep(r5 = battle module state) */
Next battle_startTransitionStep(void) {
    u32 saved_r5 = R5;
    battle_startTransitionStep_body(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_setStateAfterFade_803AC2C ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_803AC2C(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 read_status_byte(void);
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline bool call_submenu_readResultFlagByte_803C3E0_sub_803AC2C(void) {
    u32 result = read_status_byte();
    return result == 0;
}

void refresh_record_lists(ListRecord *record);
u32 battle_module_init(SubMenu *module_state);

enum { MENU_STATE_RESULT_FLAG_CLEAR = 4, MENU_STATE_RESULT_FLAG_SET = 8 };

/* Pick the submenu's next state from the result flag and clear the byte after it. */
static void write_menu_result(SubMenu *record, bool result_flag_set) {
    record->idx_00 = result_flag_set ? MENU_STATE_RESULT_FLAG_SET : MENU_STATE_RESULT_FLAG_CLEAR;
    record->JumpOffset01 = 0;
}

/* Fade check, then (if the check passes) reload the record's lists and set its
 * result state. The battle module init runs with the record on every path. */
void run_battle_menu_init(SubMenu *record) {
    if (!call_IsScreenFadeActive_sub_803AC2C()) {
        refresh_record_lists((ListRecord *)record);
        bool result_flag_set = !call_submenu_readResultFlagByte_803C3E0_sub_803AC2C();
        write_menu_result(record, result_flag_set);
    }
    battle_module_init(record);
}

/* submenu_setStateAfterFade_803AC2C(r5 = record, r10 = toolkit) */
Next submenu_setStateAfterFade_803AC2C(void) {
    u32 record = R5;
    run_battle_menu_init(G(SubMenu, record));
    R5 = record;
    RETURN_TO_CALLER();
}

/* ── battle_startInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_startInit(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_battle_startInit(void) {
    return chatbox_get_state();
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_startInit(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

enum {
    CHATBOX_FLAG_KEEP_LAUNCH_CONTEXT = 0x80, /* while set, the launch-context byte is left as it is */
    LAUNCH_CONTEXT_CHATBOX = 0x0C,           /* battle started with the chatbox state nonzero */
    LAUNCH_CONTEXT_NORMAL = 0x20             /* battle started with the chatbox state zero */
};

/* battle_startInit (0803AC56): unless the chatbox flag is set, record the launch context
 * (chosen by the chatbox state) in the battle struct. Then always initialize the battle module. */
void start_battle_init(BattleObject *battle_object) {
    if (call_chatbox_mask_eFlags2009F38_battle_startInit(CHATBOX_FLAG_KEEP_LAUNCH_CONTEXT)) {
        if (call_chatbox_GetState_8045F4C_battle_startInit() == 0) {
            battle_object->Index = LAUNCH_CONTEXT_NORMAL;
        } else {
            battle_object->Index = LAUNCH_CONTEXT_CHATBOX;
        }
    }
    call_battle_moduleInit_803A820_battle_startInit((uintptr_t)battle_object);
}

/* battle_startInit: r5 = battle object. Results are left in registers by the callee. */
Next battle_startInit(void) {
    u32 saved_r5 = R5;
    start_battle_init(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initStateAndModule ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_initStateAndModule(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u8 *call_chatbox_reclaimFreeListTail_803C0BE_battle_initStateAndModule(u32 count_index, u32 list_offset,
                                                                                     u8 *chatbox) {
    reclaim_free_list_tail(chatbox, count_index, G(u8, (u32)(uintptr_t)chatbox + list_offset),
                           (u32)(uintptr_t)chatbox + list_offset, list_offset);
    return chatbox;
}

u32 count_entries_to_end_marker(const u8 *entry);
typedef struct {
    u32 result;
    u8 *value;
} call_list_countEntriesToEndMarker_803C132_result;
/* generated wrapper: list_countEntriesToEndMarker_803C132 calls its typed function count_entries_to_end_marker directly (C values, no guest registers) */
static inline call_list_countEntriesToEndMarker_803C132_result call_list_countEntriesToEndMarker_803C132(u32 r1,
                                                                                                         u8 *r5) {
    u32 result = count_entries_to_end_marker(G(u8, (u32)(uintptr_t)r5 + r1));
    return (call_list_countEntriesToEndMarker_803C132_result){result, r5};
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_initStateAndModule(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* The state byte of the block, which the Joypad layout has no member for; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State; /* 0x01 */
} BattleModuleStateByte;

enum {
    RESET_CHATBOX_FLAG = 0x80,                          /* chatbox event flag tested before the reset */
    ENTRY_COUNT_OFFSET = 0x10,                          /* where the block keeps its list entry count */
    ENTRY_LIST_OFFSET_battle_initStateAndModule = 0x30, /* where the block's entry list starts */
    STATE_AFTER_RESET = 0x0C
};

/* battle_initStateAndModule (0803AC78): if chatbox flag 0x80 is clear, reset
 * the battle state block (clear byte 0x13, reclaim the free-list tail, store
 * the entry count, set the state byte), then always initialise the battle
 * module. Returns the state block pointer. */
Joypad *battle_initStateAndModule_impl(Joypad *state) {
    /* The wrapper returns true when the flag is clear. */
    if (call_chatbox_mask_eFlags2009F38_battle_initStateAndModule(RESET_CHATBOX_FLAG)) {
        state->LowSensitivityTimer = 0;

        /* The reclaim call hands back the state block used from here on. */
        u8 *block = call_chatbox_reclaimFreeListTail_803C0BE_battle_initStateAndModule(
            ENTRY_COUNT_OFFSET, ENTRY_LIST_OFFSET_battle_initStateAndModule, (u8 *)state);

        call_list_countEntriesToEndMarker_803C132_result count =
            call_list_countEntriesToEndMarker_803C132(ENTRY_LIST_OFFSET_battle_initStateAndModule, block);
        state = (Joypad *)count.value;
        state->RHeldTimer = count.result;
        ((BattleModuleStateByte *)state)->State = STATE_AFTER_RESET;
    }

    call_battle_moduleInit_803A820_battle_initStateAndModule((uintptr_t)state);
    return state;
}

/* battle_initStateAndModule: r5 = state pointer; r10 (toolkit) is not passed. */
Next battle_initStateAndModule(void) {
    R5 = (u32)(uintptr_t)battle_initStateAndModule_impl(G(Joypad, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_setState24AndCall803A820_803ACA2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_sub_803ACA2(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

enum {
    /* value of the module's state byte at offset 1 when its init is started */
    MODULE_STATE_BATTLE_INIT = 0x24
};

/* Reset the module's current state, select its battle init state, then run its init.
 * The results of the init are left in place for the caller. */
void reset_and_init_module(BattleObject *module) {
    module->CurState = CUR_STATE_INITIALIZE;
    module->Index = MODULE_STATE_BATTLE_INIT;
    call_battle_moduleInit_803A820_sub_803ACA2((uintptr_t)module);
}

/* submenu_setState24AndCall803A820_803ACA2(r5 = module) -> results of battle_moduleInit_803A820 */
Next submenu_setState24AndCall803A820_803ACA2(void) {
    u32 saved_r5 = R5;
    reset_and_init_module(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_moduleSetStep28IfFlagClear_803ACB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_moduleSetStep28IfFlagClear_803ACB2(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_moduleSetStep28IfFlagClear_803ACB2(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

enum {
    CHATBOX_KEEP_STEP_FLAG = 0x80, /* chatbox/cutscene event flag: when set, the step is left as it is */
    MODULE_STEP_FLAG_CLEAR = 0x28  /* step the module is put on when that flag is clear */
};

/* battle_moduleSetStep28IfFlagClear_803ACB2: 0803ACB2-0803ACC6 THUMB, bn6f asm03_1_1.s:4766
 *
 * If the chatbox flag is clear, move the battle module to its flag-clear step
 * (the step byte is the object's Index). Then run battle_moduleInit either way.
 * The final flags are the ones left by battle_moduleInit, which the wrapper
 * call leaves in place. */
void battle_moduleSetStep28IfFlagClear(BattleObject *module) {
    /* The wrapper returns true when the flag is clear. */
    if (call_chatbox_mask_eFlags2009F38_battle_moduleSetStep28IfFlagClear_803ACB2(CHATBOX_KEEP_STEP_FLAG)) {
        module->Index = MODULE_STEP_FLAG_CLEAR;
    }

    call_battle_moduleInit_803A820_battle_moduleSetStep28IfFlagClear_803ACB2((uintptr_t)module);
}

Next battle_moduleSetStep28IfFlagClear_803ACB2(void) {
    u32 saved_r5 = R5;
    battle_moduleSetStep28IfFlagClear(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_guestLibraryFrameUpdate ── */
u32 chip_select_cursor_move(u32 layout, u32 sound_param, Rec_chip_select_cursor_move_menu *menu);
void run_sub_803A7EC(u8 *chatbox_buffer, BattleObject *obj, Rec_draw_object_tiles_sub_803A8E2_obj *tile_object,
                     u32 script_extra_arg);
u32 draw_overlay_tiles(u32 style, Rec_draw_overlay_tiles_state *state);
void submenu_try_exit(Rec_reset_object_state_sub_803A86A_object *menu, u32 end_marker);
void dispatch_chip_state(Rec_dispatch_chip_state_battle_object *battle_object, ChipSelectMenu *object_address,
                         u32 sound_param, u32 chatbox_value);
void play_cursor_move_and_mark(u32 sound_arg, BattleObject *object);
void menu_select_next_element(u32 sound_param, Rec_clear_element_selection_menu *menu);
void submenu_move_cursor_back(Joypad *menu, u32 sound_param);

/* Actions the cursor can report (0 means no action). */
enum {
    ACTION_TRY_EXIT = 1,
    ACTION_DISPATCH_CHIP_STATE = 2,
    ACTION_CURSOR_MOVE_SOUND = 3,
    ACTION_SELECT_NEXT_ELEMENT = 4,
    ACTION_MOVE_CURSOR_BACK = 5,

    GUEST_LIBRARY_CURSOR_LAYOUT = 0,
    GUEST_LIBRARY_OVERLAY_STYLE = 0
};

/* Run the menu action chosen by the cursor. */
static void run_chip_select_action(u32 action, ChipSelectMenu *menu, u32 sound_param, u32 chatbox_value) {
    switch (action) {
    case ACTION_TRY_EXIT:
        submenu_try_exit((Rec_reset_object_state_sub_803A86A_object *)menu, sound_param);
        break;
    case ACTION_DISPATCH_CHIP_STATE:
        dispatch_chip_state((Rec_dispatch_chip_state_battle_object *)menu, menu, sound_param, chatbox_value);
        break;
    case ACTION_CURSOR_MOVE_SOUND:
        play_cursor_move_and_mark(sound_param, (BattleObject *)menu);
        break;
    case ACTION_SELECT_NEXT_ELEMENT:
        menu_select_next_element(sound_param, (Rec_clear_element_selection_menu *)menu);
        break;
    case ACTION_MOVE_CURSOR_BACK:
        submenu_move_cursor_back((Joypad *)menu, sound_param);
        break;
    default:
        break; /* no such action in the handler table */
    }
}

/* Per-frame update of the guest library screen: move the cursor, run the chosen
 * action if the cursor reports one, then refresh the overlay frame tiles. */
void update_guest_library_frame(ChipSelectMenu *menu, u32 sound_param, u32 chatbox_value, u32 script_extra_arg) {
    u32 action =
        chip_select_cursor_move(GUEST_LIBRARY_CURSOR_LAYOUT, sound_param, (Rec_chip_select_cursor_move_menu *)menu);
    if (action != 0) {
        run_chip_select_action(action, menu, sound_param, chatbox_value);
    }

    run_sub_803A7EC((u8 *)menu, (BattleObject *)menu, (Rec_draw_object_tiles_sub_803A8E2_obj *)menu, script_extra_arg);
    draw_overlay_tiles(GUEST_LIBRARY_OVERLAY_STYLE, (Rec_draw_overlay_tiles_state *)menu);
}

/* submenu_guestLibraryFrameUpdate: 0803ACC6-0803AD04 THUMB, bn6f asm03_1_1.s:4783 */
Next submenu_guestLibraryFrameUpdate(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    update_guest_library_frame(G(ChipSelectMenu, R5), R2, R4, R8);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── submenu_tryExit ── */
ChatboxStackPopResult chatbox_stack_pop(u32 depthOffset, u32 stackOffset, u8 *chatbox, u32 r2);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 reset_object_state_sub_803A86A(Rec_reset_object_state_sub_803A86A_object *object);

/* submenu_tryExit: 0803AD04-0803AD20 THUMB, bn6f asm03_1_1.s:4811. Pops the menu's chatbox stack; if there
 * was an entry to pop, clears the menu's flag byte at +0x13, plays the exit sound and resets the
 * submenu's state bytes. */

enum {
    MENU_STACK_DEPTH_OFFSET = 0x11, /* where the menu keeps the depth of its chatbox stack */
    MENU_STACK_OFFSET = 0x90        /* where the menu keeps the stack entries */
};

void submenu_try_exit(Rec_reset_object_state_sub_803A86A_object *menu, u32 end_marker) {
    ChatboxStackPopResult pop;
    pop = chatbox_stack_pop(MENU_STACK_DEPTH_OFFSET, MENU_STACK_OFFSET, (u8 *)menu, end_marker);
    if (pop.popped == 0) {
        return;
    }

    menu->unk_13 = 0;
    /* The sound's second argument is the marker the stack pop left behind. */
    play_sound_effect(SOUND_EXIT_SUBMENU, pop.end_byte);
    reset_object_state_sub_803A86A(menu);
}

Next submenu_tryExit(void) {
    submenu_try_exit(G(Rec_reset_object_state_sub_803A86A_object, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chipSelect_dispatchState_803AD20 ── */
void handle_menu_action_90(u32 sound_param, u32 chatbox_value, Rec_sub_803BB2C_result_r5 *menu);
void show_script_and_set_phase_2C(u32 sound_param, Rec_show_script_and_set_phase_2C_menu *menu);
void toggle_background_page(Rec_toggle_background_page_obj *obj, u32 sound_param, u32 saved_word, u32 object_address);
void try_confirm_action(ChipSelectMenu *battle);
u32 try_jack_in_sub_803AE2A(ChipSelectMenu *battle_object);
void menu_select_next_element(u32 sound_param, Rec_clear_element_selection_menu *menu);
void submenu_move_cursor_back(Joypad *menu, u32 sound_param);
u32 select_menu_element(u32 sound_param, Rec_clear_element_selection_menu *menu, MenuScriptState *menu_addr);

/* Chip-select screen states (byte at +8), named for what their handler does.
 * Every other state selects the current list element. */
enum {
    STATE_CONFIRM_ACTION = 0x3A,
    STATE_TRY_JACK_IN = 0x3B,
    STATE_TOGGLE_BACKGROUND_PAGE = 0x3C,
    STATE_NEXT_ELEMENT = 0x3D,
    STATE_CURSOR_BACK = 0x3E,
    STATE_MENU_ACTION_90 = 0x3F,
    STATE_SHOW_SCRIPT = 0x40
};

/* Runs the chip-select handler for the current state. The handlers view the
 * same object through their own layouts. */
void dispatch_chip_state(Rec_dispatch_chip_state_battle_object *battle_object, ChipSelectMenu *object_address,
                         u32 sound_param, u32 chatbox_value) {
    switch (battle_object->unk_08) {
    case STATE_MENU_ACTION_90:
        handle_menu_action_90(sound_param, chatbox_value, (Rec_sub_803BB2C_result_r5 *)battle_object);
        break;
    case STATE_SHOW_SCRIPT:
        show_script_and_set_phase_2C(sound_param, (Rec_show_script_and_set_phase_2C_menu *)battle_object);
        break;
    case STATE_TOGGLE_BACKGROUND_PAGE:
        toggle_background_page((Rec_toggle_background_page_obj *)battle_object, sound_param, chatbox_value,
                               (uintptr_t)object_address);
        break;
    case STATE_CONFIRM_ACTION:
        try_confirm_action(object_address);
        break;
    case STATE_TRY_JACK_IN:
        try_jack_in_sub_803AE2A(object_address);
        break;
    case STATE_NEXT_ELEMENT:
        menu_select_next_element(sound_param, (Rec_clear_element_selection_menu *)battle_object);
        break;
    case STATE_CURSOR_BACK:
        submenu_move_cursor_back((Joypad *)battle_object, sound_param);
        break;
    default:
        select_menu_element(sound_param, (Rec_clear_element_selection_menu *)battle_object,
                            (MenuScriptState *)object_address);
        break;
    }
}

/* chipSelect_dispatchState_803AD20(r5 = battle object) */
Next chipSelect_dispatchState_803AD20(void) {
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;
    dispatch_chip_state(G(Rec_dispatch_chip_state_battle_object, R5), G(ChipSelectMenu, R5), R2, R4);
    R4 = r4_in, R5 = r5_in, R6 = r6_in, R7 = r7_in;
    RETURN_TO_CALLER();
}

/* ── handleMenuAction90_803AD80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_list_terminator(u8 *base, u32 offset);
/* generated wrapper: sub_803C248 calls its typed function scan_list_terminator directly (C values, no guest registers) */
static inline bool call_sub_803C248_handleMenuAction90_803AD80(u32 offset, u8 *base) {
    u32 result = scan_list_terminator(base, offset);
    return result == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);

void copy_and_blank_trailing(Rec_sub_803BB2C_result_r5 *base, u32 src_offset, u32 dest_offset, u32 byte_count);
/* generated wrapper: sub_803C0F6 calls its typed function copy_and_blank_trailing directly (C values, no guest registers) */
static inline Rec_sub_803BB2C_result_r5 *call_sub_803C0F6_handleMenuAction90_803AD80(u32 src_offset, u32 dest_offset,
                                                                                     u32 byte_count,
                                                                                     Rec_sub_803BB2C_result_r5 *base) {
    copy_and_blank_trailing(base, src_offset, dest_offset, byte_count);
    return base;
}

enum {
    JACK_IN_TEXT_OFFSET = 0x90,      /* offset of the text that is checked, then copied */
    JACK_IN_TEXT_DEST_OFFSET = 0xD0, /* where the accepted text is copied to */
    JACK_IN_TEXT_BYTES = 0x20,
    JACK_IN_REFUSED_SCRIPT = 0x15,
    JACK_IN_ACCEPTED_SCRIPT = 0x17,
    MENU_STATE_JACK_IN_ACCEPTED = 0x34,
    MENU_STATE_JACK_IN_REFUSED = 0x38
};

/* Menu action 0x90 (jack in). If the check passes, play the select sound, run the
 * accept script, copy the text, and set the menu to the accepted state. Otherwise
 * play the refusal sound, run the refusal script, and set the refused state. */
void handle_menu_action_90(u32 sound_param, u32 chatbox_value, Rec_sub_803BB2C_result_r5 *menu) {
    bool check = call_sub_803C248_handleMenuAction90_803AD80(JACK_IN_TEXT_OFFSET, (u8 *)menu);

    if (!check) {
        /* Jack-in refused: play the error sound and mark the menu entry */
        play_sound_effect(SOUND_CANT_JACK_IN, sound_param);
        run_chatbox_script_for_state(JACK_IN_REFUSED_SCRIPT, chatbox_value);
        menu->unk_01 = MENU_STATE_JACK_IN_REFUSED;
        return;
    }

    /* Jack-in accepted: play the select sound and mark the menu entry */
    play_sound_effect(SOUND_MENU_SELECT, sound_param);
    run_chatbox_script_for_state(JACK_IN_ACCEPTED_SCRIPT, chatbox_value);
    Rec_sub_803BB2C_result_r5 *entry = call_sub_803C0F6_handleMenuAction90_803AD80(
        JACK_IN_TEXT_OFFSET, JACK_IN_TEXT_DEST_OFFSET, JACK_IN_TEXT_BYTES, menu);
    entry->unk_01 = MENU_STATE_JACK_IN_ACCEPTED;
}

/* handleMenuAction90_803AD80: inputs r2 r4 r5, no register results. */
Next handleMenuAction90_803AD80(void) {
    handle_menu_action_90(R2, R4, G(Rec_sub_803BB2C_result_r5, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_showScriptAndSetPhase2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_showScriptAndSetPhase2C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 read_status_byte(void);
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline bool call_submenu_readResultFlagByte_803C3E0(void) {
    u32 result = read_status_byte();
    return result == 0;
}

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);

enum {
    SCRIPT_RESULT_FLAG_CLEAR = 0x1B, /* text script shown when the result flag is zero */
    SCRIPT_RESULT_FLAG_SET = 0x19,   /* text script shown when the result flag is not zero */
    MENU_PHASE_AFTER_SCRIPT = 0x2C   /* menu phase entered once the script is dispatched */
};

/* Menu action: play the select sound, pick a network script from the result flag, dispatch it, then
 * clear the menu byte at +3 and set the phase byte at +1. */
void show_script_and_set_phase_2C(u32 sound_param, Rec_show_script_and_set_phase_2C_menu *menu) {
    call_PlaySoundEffect_submenu_showScriptAndSetPhase2C(SOUND_MENU_SELECT, sound_param);

    u32 script_id = SCRIPT_RESULT_FLAG_CLEAR;
    if (!call_submenu_readResultFlagByte_803C3E0()) {
        script_id = SCRIPT_RESULT_FLAG_SET;
    }

    /* The chatbox dispatch is also handed the script id and the menu's address. */
    run_chatbox_script_for_state(script_id, script_id);

    menu->unk_03 = 0;
    menu->unk_01 = MENU_PHASE_AFTER_SCRIPT;
}

Next submenu_showScriptAndSetPhase2C(void) {
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7, lr_in = LR;
    show_script_and_set_phase_2C(R2, G(Rec_show_script_and_set_phase_2C_menu, r5_in));
    R4 = r4_in, R5 = r5_in, R6 = r6_in, R7 = r7_in, LR = lr_in; /* restore what the original pops */
    RETURN_TO_CALLER();
}

/* ── chipSelect_toggleTileBlockSet_803ADDA ── */
void load_background_tile_block_range(void);
/* generated wrapper: battle_loadBackgroundTileBlockRange_803A776 calls its typed function load_background_tile_block_range directly (C values, no guest registers) */
static inline void call_battle_loadBackgroundTileBlockRange_803A776(void) {
    load_background_tile_block_range();
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CallerRegs_sub_803A752 process_entries_4_to_15(CallerRegs_sub_803A752 saved);
CopyTilesResult load_background_tile_range(void);
void load_submenu_background_tile_blocks(void);

/* Play the move sound, flip bit 0 of the object's background page byte, and reload the matching
 * background tiles: the tile range when the byte becomes 0, the tile-block range otherwise.
 * The tile loaders are handed the caller's saved word and the object's address to preserve. */
void toggle_background_page(Rec_toggle_background_page_obj *obj, u32 sound_param, u32 saved_word, u32 object_address) {
    play_sound_effect(SOUND_CUR_MOVE_80, sound_param);
    u8 toggled = obj->unk_12 ^ 1;
    obj->unk_12 = toggled;

    if (toggled == 0) {
        process_entries_4_to_15((CallerRegs_sub_803A752){saved_word, object_address});
        load_background_tile_range();
    } else {
        call_battle_loadBackgroundTileBlockRange_803A776();
        load_submenu_background_tile_blocks();
    }
}

/* chipSelect_toggleTileBlockSet_803ADDA(r2 = sound argument, r5 = battle object) */
Next chipSelect_toggleTileBlockSet_803ADDA(void) {
    u32 saved_word = R4;
    u32 object_address = R5;
    toggle_background_page(G(Rec_toggle_background_page_obj, object_address), R2, saved_word, object_address);
    R4 = saved_word;
    R5 = object_address;
    RETURN_TO_CALLER();
}

/* ── battle_tryConfirmAction ── */
u32 mark_turn_completed(BattleObject *object);
EntryChange edit_current_entry(u32 opSet, u32 listOffset, u32 indexOffset, u8 *object, u32 *opResult);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CONFIRM_CHECK_OP_SET = 0,    /* table operation set used by the check */
    CONFIRM_LIST_OFFSET = 0x90,  /* where the object's list of 2-byte entries starts */
    CONFIRM_INDEX_OFFSET = 0x11, /* where the object's current list index is */
    COMMAND_CONFIRMED = 0x20
};

/* Battle action confirmation. Runs a table operation on the object's current list
 * entry. If the entry changes, stamps the confirmed command on the object, plays
 * the current-move sound and completes the turn. Otherwise plays the
 * "can't jack in" sound. */
void try_confirm_action(ChipSelectMenu *battle) {
    ChipSelectMenu *record = battle;
    u32 opResult = CONFIRM_INDEX_OFFSET; /* also handed on to the sound call */
    EntryChange change =
        edit_current_entry(CONFIRM_CHECK_OP_SET, CONFIRM_LIST_OFFSET, CONFIRM_INDEX_OFFSET, (u8 *)record, &opResult);

    if (change.after == change.before) { /* nothing changed: the action is not allowed */
        play_sound_effect(SOUND_CANT_JACK_IN, opResult);
        return;
    }

    record->State = COMMAND_CONFIRMED;
    play_sound_effect(SOUND_CUR_MOVE_80, opResult);
    mark_turn_completed((BattleObject *)record);
}

/* battle_tryConfirmAction: r5 = battle object. */
Next battle_tryConfirmAction(void) {
    try_confirm_action(G(ChipSelectMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chipSelect_tryApplyListEntryOp_803AE2A ── */

enum {
    ENTRY_OP_SET = 1,                                                /* table op set run on the current list entry */
    ENTRY_LIST_OFFSET_chipSelect_tryApplyListEntryOp_803AE2A = 0x90, /* where the list of 2-byte entries starts */
    ENTRY_INDEX_OFFSET = 0x11,                                       /* where the index of the current entry is */
    STATE_ENTRY_APPLIED = 0x20
};

EntryChange edit_current_entry(u32 opSet, u32 listOffset, u32 indexOffset, u8 *object, u32 *opResult);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 mark_turn_completed(BattleObject *object);

/* Try to apply the table op to the current list entry and return the menu's address unchanged.
 * If the entry does not change, plays the "can't jack in" sound. Otherwise moves the menu to its
 * next state, plays the cursor move sound and marks the turn completed. */
u32 try_jack_in_sub_803AE2A(ChipSelectMenu *battle_object) {
    ChipSelectMenu *menu = battle_object;
    u32 op_result = ENTRY_INDEX_OFFSET; /* the sound call receives whatever the op leaves here */
    EntryChange change = edit_current_entry(ENTRY_OP_SET, ENTRY_LIST_OFFSET_chipSelect_tryApplyListEntryOp_803AE2A,
                                            ENTRY_INDEX_OFFSET, (u8 *)menu, &op_result);

    if (change.after == change.before) {
        play_sound_effect(SOUND_CANT_JACK_IN, op_result);
        return (uintptr_t)battle_object;
    }

    menu->State = STATE_ENTRY_APPLIED;
    play_sound_effect(SOUND_CUR_MOVE_80, op_result);
    mark_turn_completed((BattleObject *)menu);
    return (uintptr_t)battle_object;
}

/* chipSelect_tryApplyListEntryOp_803AE2A(r5 = chip select menu) -> r5 */
Next chipSelect_tryApplyListEntryOp_803AE2A(void) {
    R5 = try_jack_in_sub_803AE2A(G(ChipSelectMenu, R5));
    RETURN_TO_CALLER();
}

/* ── menuSelectNextElement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scan_entry_list(u8 *base, u32 countOffset, u32 listOffset);
/* generated wrapper: list_moveE5MarkToSecondByte_803C040 calls its typed function scan_entry_list directly (C values, no guest registers) */
static inline Rec_clear_element_selection_menu *call_sub_803C040_menuSelectNextElement(
    u32 countOffset, u32 listOffset, Rec_clear_element_selection_menu *base) {
    scan_entry_list((u8 *)base, countOffset, listOffset);
    return base;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_menuSelectNextElement(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ClearSelectionResult clear_element_selection(Rec_clear_element_selection_menu *menu, u32 r2);
/* generated wrapper: menuClearElementSelection calls its typed function clear_element_selection directly (C values, no guest registers) */
static inline u32 call_menuClearElementSelection_menuSelectNextElement(u32 r2, Rec_clear_element_selection_menu *menu) {
    return clear_element_selection(menu, r2).selection;
}

enum {
    CURSOR_INDEX_POSITION = 0x11, /* where in the menu the number of entries to walk is kept: the cursor index */
    ELEMENT_LIST_START = 0x90     /* where in the menu the list of two-byte entries begins */
};

/* menuSelectNextElement: move the menu cursor to the next element. If that would step past the last
 * element, clear the selection instead. */
void menu_select_next_element(u32 sound_param, Rec_clear_element_selection_menu *menu) {
    s32 next_index = menu->unk_11 + 1;
    s32 last_index = menu->unk_26;

    if (next_index > last_index) {
        call_menuClearElementSelection_menuSelectNextElement(sound_param, menu);
        return;
    }

    menu->unk_11 = next_index;

    /* Update the list marks up to the new cursor position; the call hands the menu back. */
    Rec_clear_element_selection_menu *menu_after_move =
        call_sub_803C040_menuSelectNextElement(CURSOR_INDEX_POSITION, ELEMENT_LIST_START, menu);
    menu_after_move->unk_13 = 0;

    call_PlaySoundEffect_menuSelectNextElement(SOUND_CUR_MOVE_80, sound_param);
}

/* Flags and the other scratch values are left as the last callee set them. */
Next menuSelectNextElement(void) {
    menu_select_next_element(R2, G(Rec_clear_element_selection_menu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_moveCursorBack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u8 *call_chatbox_reclaimFreeListTail_803C0BE_submenu_moveCursorBack(u32 count_index, u32 list_offset,
                                                                                  u8 *chatbox) {
    reclaim_free_list_tail(chatbox, count_index, G(u8, (u32)(uintptr_t)chatbox + list_offset),
                           (u32)(uintptr_t)chatbox + list_offset, list_offset);
    return chatbox;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_PlaySoundEffect_result_submenu_moveCursorBack;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_submenu_moveCursorBack call_PlaySoundEffect_submenu_moveCursorBack(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_submenu_moveCursorBack){
        (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0,
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    CURSOR_FIELD_OFFSET_submenu_moveCursorBack = 0x11, /* where the entry list cleanup finds the cursor */
    ENTRY_LIST_OFFSET_submenu_moveCursorBack = 0x90    /* where the submenu's entry list starts */
};

/* Moves the submenu cursor up one row unless it is already on the top row,
 * cleans up the tail of the entry list and plays the cursor-move sound.
 * The submenu state is accessed through the Joypad layout: LHeldTimer holds
 * the selected row (0 is the top one) and LowSensitivityTimer is cleared
 * whenever the cursor moves back.
 * sound_param is passed on to PlaySoundEffect. */
void submenu_move_cursor_back(Joypad *menu, u32 sound_param) {
    s32 new_cursor = menu->LHeldTimer - 1;

    if (new_cursor < 0) {
        return;
    }

    menu->LHeldTimer = new_cursor;

    call_chatbox_reclaimFreeListTail_803C0BE_submenu_moveCursorBack(
        CURSOR_FIELD_OFFSET_submenu_moveCursorBack, ENTRY_LIST_OFFSET_submenu_moveCursorBack, (u8 *)menu);
    menu->LowSensitivityTimer = 0;

    call_PlaySoundEffect_submenu_moveCursorBack(SOUND_CUR_MOVE_80, sound_param);
}

Next submenu_moveCursorBack(void) {
    submenu_move_cursor_back(G(Joypad, R5), R2);
    RETURN_TO_CALLER();
}

/* ── menuSelectElement_803AE98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_menuSelectElement_803AE98(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void store_table_value_sub_803BF70(MenuScriptState *base, u32 slot, u32 dest_offset);
/* generated wrapper: sub_803BF70 calls its typed function store_table_value_sub_803BF70 directly (C values, no guest registers) */
static inline MenuScriptState *call_sub_803BF70(u32 slot, u32 dest_offset, MenuScriptState *base) {
    store_table_value_sub_803BF70(base, slot, dest_offset);
    return base;
}

u32 mark_turn_completed(BattleObject *object_addr);
/* generated wrapper: battle_markTurnCompleted_803A878 calls its typed function mark_turn_completed directly (C values, no guest registers) */
static inline void call_sub_803A878(BattleObject *object_addr) {
    mark_turn_completed(object_addr);
}

ClearSelectionResult clear_element_selection(Rec_clear_element_selection_menu *menu, u32 r2);
/* generated wrapper: menuClearElementSelection calls its typed function clear_element_selection directly (C values, no guest registers) */
static inline void call_menuClearElementSelection(u32 r2, Rec_clear_element_selection_menu *menu) {
    clear_element_selection(menu, r2);
}

enum { MENU_SELECT_SUBWINDOW = 0x11, MENU_SELECT_SUBWINDOW_ENTRY_ID = 0x90 };

/* menuSelectElement_803AE98: select action for a menu element.
 * If the element's index is still below its count, play the select sound,
 * clear the flag, then run the two follow-up steps on the element.
 * Otherwise clear the element's selection instead.
 * menu_addr is the guest address of menu; returns the element address
 * the caller is left with. */
u32 select_menu_element(u32 sound_param, Rec_clear_element_selection_menu *menu, MenuScriptState *list_menu) {
    u8 index = menu->unk_11;
    u16 count = menu->unk_26;

    if (index >= count) {
        call_menuClearElementSelection(sound_param, menu);
        return (uintptr_t)list_menu;
    }

    call_PlaySoundEffect_menuSelectElement_803AE98(SOUND_MENU_SELECT, sound_param);
    menu->unk_13 = 0;
    list_menu = call_sub_803BF70(MENU_SELECT_SUBWINDOW, MENU_SELECT_SUBWINDOW_ENTRY_ID, list_menu);
    call_sub_803A878((BattleObject *)menu);
    return (uintptr_t)list_menu;
}

/* menuSelectElement_803AE98(r2 = sound parameter, r5 = element) -> r5 */
Next menuSelectElement_803AE98(void) {
    R5 = select_menu_element(R2, G(Rec_clear_element_selection_menu, R5), G(MenuScriptState, R5));
    RETURN_TO_CALLER();
}

/* ── menuClearElementSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_menuClearElementSelection;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_menuClearElementSelection call_PlaySoundEffect_menuClearElementSelection(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_menuClearElementSelection){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

/* Element index meaning "nothing selected" (stored in the menu's selection byte). */
enum { MENU_ELEMENT_NONE = 0x3F };

/* Encode a C/V flag pair as an operand: adding it to itself yields exactly those flags. */
u32 carry_overflow_operand(bool c, bool v) {
    return (c << 31) | ((c ^ v) << 30);
}

/* Cancel the menu's current element selection, with a cursor sound.
 * Does nothing if no element is selected. */
ClearSelectionResult clear_element_selection(Rec_clear_element_selection_menu *menu, u32 sound_param) {
    ClearSelectionResult result;
    result.selection = MENU_ELEMENT_NONE;

    if (menu->unk_08 == MENU_ELEMENT_NONE) {
        result.nzValue = 0;
        result.carryOverflow = carry_overflow_operand(true, false);
        return result;
    }

    call_PlaySoundEffect_result_menuClearElementSelection sound =
        call_PlaySoundEffect_menuClearElementSelection(SOUND_CUR_MOVE_80, sound_param);

    menu->unk_13 = 0;
    menu->unk_08 = MENU_ELEMENT_NONE;

    result.nzValue = MENU_ELEMENT_NONE;
    result.carryOverflow = carry_overflow_operand(sound.c, sound.v);
    return result;
}

/* menuClearElementSelection(r5 = menu state, r2 = passed to PlaySoundEffect) */
Next menuClearElementSelection(void) {
    ClearSelectionResult result = clear_element_selection(G(Rec_clear_element_selection_menu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── playCurMoveSfxAndMarkObject_803AED8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_803AED8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Value written to the object's byte flag: the cursor-move SFX has already played for this step. */
#define CURSOR_MOVE_SFX_PLAYED_MARK 0x3F

/* playCurMoveSfxAndMarkObject_803AED8: play the cursor-move sound effect, then mark the object
 * so the sound is not repeated this step. sound_arg is forwarded to PlaySoundEffect. */
void play_cursor_move_and_mark(u32 sound_arg, BattleObject *object) {
    call_PlaySoundEffect_sub_803AED8(SOUND_CUR_MOVE_80, sound_arg);
    /* Single byte at +8 only: the field is written as one byte so the neighbouring bytes stay untouched. */
    object->CurState = CURSOR_MOVE_SFX_PLAYED_MARK;
}

/* playCurMoveSfxAndMarkObject_803AED8(r2 = sound arg, r5 = object) */
Next playCurMoveSfxAndMarkObject_803AED8(void) {
    play_cursor_move_and_mark(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_startFadeIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_startFadeIn(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_battle_startFadeIn(void) {
    return chatbox_get_state();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 battle_module_init(SubMenu *module_state);

enum {
    CHATBOX_FADE_BLOCK_FLAG = 0x80, /* chatbox event flag that holds the fade-in back */
    FADE_MODE_INSTANT = 1,          /* no screen fade is needed */
    FADE_STATE_DONE = 0x0C,
    FADE_STATE_WAIT_CHATBOX = 0x28,
    FADE_STATE_FADING = 0x30,
    BATTLE_FADE_IN_ID = 0x0C,   /* fade id given to the screen fade */
    BATTLE_FADE_IN_TIMER = 0x10 /* timer given to the screen fade */
};

/* Battle fade-in step: unless the chatbox flag blocks it, pick the next fade
 * state (starting the screen fade if needed), then run the battle module init. */
void battle_start_fade_in(SubMenu *module_state) {
    /* The wrapper is true when the flag is clear. */
    if (call_chatbox_mask_eFlags2009F38_battle_startFadeIn(CHATBOX_FADE_BLOCK_FLAG)) {
        if (module_state->JumpOffset03 == FADE_MODE_INSTANT) {
            /* Instant mode: go straight to done. */
            module_state->JumpOffset01 = FADE_STATE_DONE;
        } else if (call_chatbox_GetState_8045F4C_battle_startFadeIn() != 0) {
            /* Chatbox is busy: wait for it before fading. */
            module_state->JumpOffset01 = FADE_STATE_WAIT_CHATBOX;
        } else {
            /* Start the screen fade. The two zero arguments are pass-through
             * values that a real fade id replaces. */
            set_screen_fade(BATTLE_FADE_IN_ID, BATTLE_FADE_IN_TIMER, 0);
            module_state->JumpOffset01 = FADE_STATE_FADING;
        }
    }
    /* Common tail: run the battle module init. */
    battle_module_init(module_state);
}

/* battle_startFadeIn: 0803AEE6-0803AF1C, r5 = battle object */
Next battle_startFadeIn(void) {
    u32 saved_r5 = R5;
    battle_start_fade_in(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenSetState_803AF1C ── */
u32 screen_fade_active_flag(void);
void refresh_record_lists(ListRecord *record);
u32 read_status_byte(void);
u32 battle_module_init(SubMenu *module_state);

/* Result code written to the battle result record. */
#define RESULT_CODE_NO_FLAG 0x04 /* submenu result flag clear */
#define RESULT_CODE_FLAGGED 0x08 /* submenu result flag set */

/* Once the screen fade is done, reload the record's lists, record the battle
 * result in it and start the battle module. While a fade is still running, the
 * record is left alone and only the module init is called. */
void record_result_and_init_module(SubMenu *module_state) {
    if (screen_fade_active_flag() != 1) {
        refresh_record_lists((ListRecord *)module_state);

        if (read_status_byte() == 0) {
            module_state->idx_00 = RESULT_CODE_NO_FLAG;
        } else {
            module_state->idx_00 = RESULT_CODE_FLAGGED;
        }
        module_state->JumpOffset01 = 0;
    }

    battle_module_init(module_state);
}

/* battle_waitFadeThenSetState_803AF1C(r5 = result record pointer, r10 = toolkit) -> (nothing kept) */
Next battle_waitFadeThenSetState_803AF1C(void) {
    u32 saved_r5 = R5;
    record_result_and_init_module(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_chatboxWaitAndFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820(SubMenu *module_state) {
    battle_module_init(module_state);
}

enum {
    CHATBOX_WAIT_FLAG_battle_chatboxWaitAndFade = 0x80, /* chatbox event bit that holds this step back */
    STEP_CHATBOX_ACTIVE = 0x28,                         /* next step while the chatbox state is nonzero */
    STEP_SCREEN_FADE = 0x3C,                            /* next step once the screen fade has been started */
    CHATBOX_DONE_FADE = 0xC,                            /* fade id started when the chatbox is done */
    CHATBOX_DONE_FADE_TIMER = 0x10,                     /* timer of that fade */
    PRIMARY_FADE_SLOT_OFFSET = 0                        /* SetScreenFade works on the first fade slot */
};

/* battle_chatboxWaitAndFade (0803AF46): while the chatbox flag is clear, set the chatbox
 * phase byte at +1 (the active-chatbox step if the chatbox state is nonzero, else start a
 * screen fade and set the fade step).
 * Always finishes by calling battle_moduleInit_803A820 with the chatbox pointer. */
void chatbox_wait_and_fade(SubMenu *chatbox) {
    /* Z set means the wait flag is clear, so the chatbox may proceed. */
    if (call_chatbox_mask_eFlags2009F38(CHATBOX_WAIT_FLAG_battle_chatboxWaitAndFade)) {
        if (call_chatbox_GetState_8045F4C() != 0) {
            chatbox->JumpOffset01 = STEP_CHATBOX_ACTIVE;
        } else {
            set_screen_fade(CHATBOX_DONE_FADE, CHATBOX_DONE_FADE_TIMER, PRIMARY_FADE_SLOT_OFFSET);
            chatbox->JumpOffset01 = STEP_SCREEN_FADE;
        }
    }
    call_battle_moduleInit_803A820(chatbox);
}

Next battle_chatboxWaitAndFade(void) {
    u32 saved_r5 = R5;
    chatbox_wait_and_fade(G(SubMenu, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_condInitModule ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_condInitModule(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u8 *call_chatbox_reclaimFreeListTail_803C0BE(u32 count_index, u32 list_offset, u8 *chatbox) {
    reclaim_free_list_tail(chatbox, count_index, G(u8, (u32)(uintptr_t)chatbox + list_offset),
                           (u32)(uintptr_t)chatbox + list_offset, list_offset);
    return chatbox;
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_condInitModule(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* layout as this function uses it: only the second byte of the object */
typedef struct {
    u8 pad_00[1];
    u8 unk_01;
} BattleCondInitRecord;

enum {
    CHATBOX_SKIP_RESET_FLAG = 0x80, /* chatbox event flag that skips the reset */
    TAIL_COUNT_INDEX = 0x11,        /* where the free list's entry count is */
    TAIL_LIST_OFFSET = 0x90,        /* where the free list starts in the object */
    STATE_AFTER_RECLAIM = 0x28
};

/* battle_condInitModule (0803AF70): if chatbox flag 0x80 is clear, clear the
 * byte at +0x13, reclaim the chatbox free-list tail, and set the byte at +1 of
 * the object the reclaim returns. Then always run battle_moduleInit on that
 * object. */
void battle_condInitModule_body(Joypad *object) {
    if (call_chatbox_mask_eFlags2009F38_battle_condInitModule(CHATBOX_SKIP_RESET_FLAG)) {
        object->LowSensitivityTimer = 0;
        object = (Joypad *)call_chatbox_reclaimFreeListTail_803C0BE(TAIL_COUNT_INDEX, TAIL_LIST_OFFSET, (u8 *)object);
        ((BattleCondInitRecord *)object)->unk_01 = STATE_AFTER_RECLAIM;
    }
    call_battle_moduleInit_803A820_battle_condInitModule((uintptr_t)object);
}

/* battle_condInitModule(r5 = object, r10 = toolkit) */
Next battle_condInitModule(void) {
    u32 saved_r5 = R5;
    battle_condInitModule_body(G(Joypad, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenInit ── */
u32 screen_fade_active_flag(void);
u32 read_status_byte(void);
struct SaveVerifyResult save_info_and_verify(u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
u32 battle_module_init(SubMenu *module_state);

enum { BATTLE_PHASE_INIT = 8 };

void cache_random_halfword(void);
/* generated wrapper: battle_cacheRandomSessionToken_803C40C calls its typed function cache_random_halfword directly (C values, no guest registers) */
static inline void call_sub_803C40C_battle_waitFadeThenInit(void) {
    cache_random_halfword();
}

void copy_init_tables_to_work_buffer(void);
/* generated wrapper: battle_copyInitTablesToWorkBuffer_803C3E8 calls its typed function copy_init_tables_to_work_buffer directly (C values, no guest registers) */
static inline void call_battle_copyInitTablesToWorkBuffer_803C3E8(void) {
    copy_init_tables_to_work_buffer();
}

void set_flag_byte_2006772(void);
/* generated wrapper: battle_setByte2006772_803C3D8 calls its typed function set_flag_byte_2006772 directly (C values, no guest registers) */
static inline void call_sub_803C3D8(void) {
    set_flag_byte_2006772();
}

/* battle_waitFadeThenInit: once the screen fade has finished, record whether a battle
 * result is pending, reset the battle phase to init, build the init tables and write
 * the save info block, then run module init. Module init runs on every call. */
void battle_waitFadeThenInit_typed(Rec_battle_waitFadeThenInit_typed_state *state) {
    if (screen_fade_active_flag() != 1) {
        /* Result pending flag: 1 if the result-flag byte is non-zero, else 0. */
        u8 result_pending = 0;
        if (read_status_byte() != 0) {
            result_pending = 1;
        }
        state->unk_04 = result_pending;

        call_sub_803C40C_battle_waitFadeThenInit();
        call_battle_copyInitTablesToWorkBuffer_803C3E8();
        call_sub_803C3D8();
        save_info_and_verify(1, 0, 0, 0, 0, 0, 0, 0);

        state->unk_00 = BATTLE_PHASE_INIT;
        state->unk_01 = 0; /* phase step */
    }
    battle_module_init((SubMenu *)state);
}

Next battle_waitFadeThenInit(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r11 = R11,
        saved_r12 = R12;
    battle_waitFadeThenInit_typed(G(Rec_battle_waitFadeThenInit_typed_state, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R11 = saved_r11,
    R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── submenu_chipSelectCursorMove ── */
/* GBA key bits as they appear in the joypad words */
#define KEY_A     0x001
#define KEY_B     0x002
#define KEY_START 0x008
#define KEY_RIGHT 0x010
#define KEY_LEFT  0x020
#define KEY_UP    0x040
#define KEY_DOWN  0x080
#define KEY_R     0x100
#define KEY_L     0x200
#define KEY_DPAD  (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN)

/* Action reported to the caller */
enum {
    CHIPSEL_ACTION_NONE = 0,
    CHIPSEL_ACTION_B = 1,
    CHIPSEL_ACTION_A = 2,
    CHIPSEL_ACTION_START = 3,
    CHIPSEL_ACTION_R = 4,
    CHIPSEL_ACTION_L = 5,
};

/* Navigation table column per direction; each cursor slot has one entry per direction */
enum { DIR_UP = 0, DIR_DOWN = 1, DIR_LEFT = 2, DIR_RIGHT = 3, DIR_COUNT = 4 };

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Process one frame of chip select input.
 * Remembers the current cursor, then checks B, A, START, R, L in that order
 * and reports the first one found. With none of those, a d-pad press moves the
 * cursor through the navigation table chosen by layout. A move plays the
 * cursor sound. */
u32 chip_select_cursor_move(u32 layout, u32 sound_param, Rec_chip_select_cursor_move_menu *menu) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 start_word = joypad->Pressed;
    u32 pressed = joypad->LowSensitivityHeld;
    u32 action = CHIPSEL_ACTION_NONE;

    menu->unk_09 = menu->unk_08;

    if (pressed & KEY_B) {
        action = CHIPSEL_ACTION_B;
    } else if (pressed & KEY_A) {
        action = CHIPSEL_ACTION_A;
    } else if (start_word & KEY_START) {
        action = CHIPSEL_ACTION_START;
    } else if (pressed & KEY_R) {
        action = CHIPSEL_ACTION_R;
    } else if (pressed & KEY_L) {
        action = CHIPSEL_ACTION_L;
    } else if (pressed & KEY_DPAD) {
        u32 dir;
        if (pressed & KEY_UP) {
            dir = DIR_UP;
        } else if (pressed & KEY_DOWN) {
            dir = DIR_DOWN;
        } else if (pressed & KEY_LEFT) {
            dir = DIR_LEFT;
        } else {
            dir = DIR_RIGHT;
        }
        const u8 *neighbours = off_803B054[layout];
        menu->unk_08 = neighbours[menu->unk_08 * DIR_COUNT + dir];
    }

    if (menu->unk_08 != menu->unk_09) {
        play_sound_effect(SOUND_MENU_CUR_MOVE, sound_param);
    }

    return action;
}

/* submenu_chipSelectCursorMove(r0 = layout, r2 = sound parameter, r5 = menu)
 *   -> r0 = action, N/Z from testing it */
Next submenu_chipSelectCursorMove(void) {
    R0 = chip_select_cursor_move(R0, R2, G(Rec_chip_select_cursor_move_menu, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSubstate_803B160 ── */
void battle_phaseLoadAndFadeIn(Rec_run_battle_phase_handler_battle_obj *battle_obj);
void battle_waitForFadeTick(Rec_battle_waitForFadeTick_state *state);
void unselect_chatbox_feedback(SubMenu *submenu, u32 sound_param);
void update_chatbox_during_fade(Rec_update_chatbox_during_fade_chatbox *menu);

/* Battle phase values: byte offsets into the phase handler table. */
enum {
    PHASE_LOAD_AND_FADE_IN = 0,
    PHASE_WAIT_FOR_FADE = 4,
    PHASE_FADE_ON_CHATBOX_FLAG = 8,
    PHASE_HIDE_CHATBOX_AFTER_FADE = 0xC
};

/* Battle phase dispatcher: runs the handler selected by byte 1 of the battle object.
 * chatbox_arg is handed through unchanged to the chatbox flag handler. */
void run_battle_phase_handler_battle_dispatchSubstate_803B160(Rec_run_battle_phase_handler_battle_obj *battle_obj,
                                                              u32 chatbox_arg) {
    switch (battle_obj->unk_01) {
    case PHASE_LOAD_AND_FADE_IN:
        battle_phaseLoadAndFadeIn(battle_obj);
        break;
    case PHASE_WAIT_FOR_FADE:
        battle_waitForFadeTick((Rec_battle_waitForFadeTick_state *)battle_obj);
        break;
    case PHASE_FADE_ON_CHATBOX_FLAG:
        unselect_chatbox_feedback((SubMenu *)battle_obj, chatbox_arg);
        break;
    case PHASE_HIDE_CHATBOX_AFTER_FADE:
        update_chatbox_during_fade((Rec_update_chatbox_during_fade_chatbox *)battle_obj);
        break;
    default:
        break; /* past the handler table: never used by the game */
    }
}

/* battle_dispatchSubstate_803B160(r5 = battle object) -> returns to the caller's LR.
 * The return address and r4/r5 are held across the handler, which may change them. */
Next battle_dispatchSubstate_803B160(void) {
    u32 return_addr = LR;
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    run_battle_phase_handler_battle_dispatchSubstate_803B160(G(Rec_run_battle_phase_handler_battle_obj, R5), R2);
    LR = return_addr;
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_initPhaseLoadAndFadeIn_803B184 ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void reset_frame_render_info(void);
void clear_render_mosaic_size(void);
u32 apply_overlay_palette(u32 entry_index);
void load_ui_graphics_data(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context);

enum {
    LOAD_PHASE_LCD_CONTROL = 0x1F40,
    LOAD_PHASE_OVERLAY_PALETTE = 0x14,
    LOAD_PHASE_SCROLL_Y = 4,
    LOAD_PHASE_FADE = 8,
    LOAD_PHASE_FADE_TIMER = 0x10,
    LOAD_PHASE_SCRIPT = 0x5A,
    LOAD_PHASE_NEXT = 4 /* wait for the fade */
};

/* Load the screen: set up the display and its backgrounds, load the graphics, start the fade in and the opening
 * chatbox script, then wait for the fade. */
void battle_phaseLoadAndFadeIn(Rec_run_battle_phase_handler_battle_obj *battle_obj) {
    set_render_info_lcd_control_SetRenderInfoLCDControl(LOAD_PHASE_LCD_CONTROL);
    reset_frame_render_info();
    clear_render_mosaic_size();
    apply_overlay_palette(LOAD_PHASE_OVERLAY_PALETTE);

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollY = LOAD_PHASE_SCROLL_Y;
    renderInfo->BGScrollY2 = LOAD_PHASE_SCROLL_Y;
    renderInfo->BG3ScrollY = LOAD_PHASE_SCROLL_Y;

    load_ui_graphics_data();
    set_screen_fade(LOAD_PHASE_FADE, LOAD_PHASE_FADE_TIMER, 0);
    run_chatbox_script_for_state(LOAD_PHASE_SCRIPT, 0);
    battle_obj->unk_01 = LOAD_PHASE_NEXT;
}

/* battle_initPhaseLoadAndFadeIn_803B184(r5 = battle object) */
Next battle_initPhaseLoadAndFadeIn_803B184(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_phaseLoadAndFadeIn(G(Rec_run_battle_phase_handler_battle_obj, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitForFadeTick_803B1C4 ── */
u32 screen_fade_active_flag(void);
void load_toolkit_bg_tile_entry_10(void);

/* Stage value the fade-wait step writes once no screen fade is running. */
#define BATTLE_FADE_ACTIVE_STAGE 8

/* Wait for a screen fade: once the first fade is no longer active, set the stage
 * byte of the state to BATTLE_FADE_ACTIVE_STAGE. Then reload toolkit BG tile
 * table entry 10. */
void battle_waitForFadeTick(Rec_battle_waitForFadeTick_state *state) {
    if (screen_fade_active_flag() != 1) {
        state->unk_01 = BATTLE_FADE_ACTIVE_STAGE;
    }
    load_toolkit_bg_tile_entry_10();
}

/* battle_waitForFadeTick_803B1C4: inputs r5 (state pointer); outputs none beyond preserved regs and lr. */
Next battle_waitForFadeTick_803B1C4(void) {
    battle_waitForFadeTick(G(Rec_battle_waitForFadeTick_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_startFadeOnChatboxFlag_803B1D6 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void load_toolkit_bg_tile_entry_10(void);

enum {
    CHATBOX_UNSELECT_FLAG = 0x8, /* chatbox event flag that triggers this feedback */
    UNSELECT_FADE_TYPE = 0xC,
    UNSELECT_FADE_STEP = 0x10,
    UNSELECT_FADE_SLOT_OFFSET = 0,  /* first fade slot */
    UNSELECT_NEXT_JUMP_OFFSET = 0xC /* submenu step that follows the fade */
};

/* If the chatbox flag is set, play the unselect sound, start a screen fade and
 * advance the submenu. Then always load the toolkit's BG tile entry 10. */
void unselect_chatbox_feedback(SubMenu *submenu, u32 sound_param) {
    if (chatbox_mask_eFlags(CHATBOX_UNSELECT_FLAG) != 0) {
        play_sound_effect(SOUND_UNSELECT_68, sound_param);
        set_screen_fade(UNSELECT_FADE_TYPE, UNSELECT_FADE_STEP, UNSELECT_FADE_SLOT_OFFSET);
        submenu->JumpOffset01 = UNSELECT_NEXT_JUMP_OFFSET;
    }
    load_toolkit_bg_tile_entry_10();
}

/* battle_startFadeOnChatboxFlag_803B1D6(r2 = sound parameter, r5 = submenu object, r10 = toolkit) -> nothing; r4-r7 and r10 preserved */
Next battle_startFadeOnChatboxFlag_803B1D6(void) {
    unselect_chatbox_feedback(G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_hideAfterFade_803B1F8 ── */
u32 screen_fade_active_flag(void);
u32 hide_chatbox_visible(void);
void load_toolkit_bg_tile_entry_10(void);

enum {
    SCREEN_FADE_RUNNING_chatbox_hideAfterFade_803B1F8 = 1, /* screen_fade_active_flag while the fade is in progress */
    MENU_STATE_AFTER_FADE = 8,                             /* written to the caller's record at offset 0 */
    MENU_MODE_AFTER_FADE = 2                               /* written to the caller's record at offset 4 */
};

/* Once the screen fade is no longer running, hide the chatbox and move the caller's record on
 * to its next state. The toolkit's BG tile 10 is reloaded on every call. */
void update_chatbox_during_fade(Rec_update_chatbox_during_fade_chatbox *menu) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING_chatbox_hideAfterFade_803B1F8) {
        hide_chatbox_visible();

        menu->unk_04 = MENU_MODE_AFTER_FADE;
        menu->unk_00 = MENU_STATE_AFTER_FADE;
        menu->unk_01 = 0;
    }
    load_toolkit_bg_tile_entry_10();
}

/* chatbox_hideAfterFade_803B1F8: no outputs to write back. */
Next chatbox_hideAfterFade_803B1F8(void) {
    update_chatbox_during_fade(G(Rec_update_chatbox_during_fade_chatbox, R5));
    RETURN_TO_CALLER();
}
