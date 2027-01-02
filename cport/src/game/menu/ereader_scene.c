/*
 * menu/ereader_scene.c
 * The scene that reads e-Reader cards.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── cb_8049E04 ── */
void init_chatbox_new_screen(ScreenStateRecord *screen);
void reset_video_during_fade(void);
void dispatch_chatbox_substate(ChatboxSequenceRecord *record, u32 record_address, u32 script_context, u32 sound_param,
                               u32 script_extra);

/* Selectors of off_8049E18 (a byte offset; the ROM words, in order: 0x08049e29, 0x08049e5d, 0x08049e85). */
enum {
    RUN_CHATBOX_INIT_NEW_SCREEN = 0,
    RUN_SUBMENU_RESET_VIDEO_DURING_FADE = 4,
    RUN_CHATBOX_DISPATCH_SUBSTATE_STEP = 8,
};

/* Run the handler of the current step of the chatbox screen; the step is a byte offset. */
static void cb_8049E04_body(u32 sound_param, u32 script_context, u32 script_extra) {
    ScreenStateRecord *record = (ScreenStateRecord *)&eS200A290;
    switch (eS200A290) {
    case RUN_CHATBOX_INIT_NEW_SCREEN:
        init_chatbox_new_screen(record);
        break;
    case RUN_SUBMENU_RESET_VIDEO_DURING_FADE:
        reset_video_during_fade();
        break;
    case RUN_CHATBOX_DISPATCH_SUBSTATE_STEP:
        dispatch_chatbox_substate((ChatboxSequenceRecord *)record, (uintptr_t)record, script_context, sound_param,
                                  script_extra);
        break;
    default: /* past the handler table */
        break;
    }
}

/* cb_8049E04(no arguments) */
Next cb_8049E04(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    cb_8049E04_body(R2, R4, R8);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_initNewScreen_8049E28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_chatbox_initNewScreen_8049E28(void) {
    hide_chatbox_visible();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_chatbox_initNewScreen_8049E28(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void reset_frame_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function reset_frame_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_chatbox_initNewScreen_8049E28(void) {
    reset_frame_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_chatbox_initNewScreen_8049E28(void) {
    clear_render_mosaic_size();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_chatbox_initNewScreen_8049E28(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_chatbox_initNewScreen_8049E28(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void build_text_records(void);
u32 load_sprite_block_and_count(SpriteBlockObject *object);

enum {
    NEW_SCREEN_LCD_CONTROL = 0x40,
    NEW_SCREEN_OVERLAY_PALETTE = 0x11,
    NEW_SCREEN_CHATBOX_STATE = 8,
};

/* Set up the chatbox for a new screen: reset the display and graphics, rebuild the
 * text record table and load the sprite tiles, then restart the chatbox state. */
void init_chatbox_new_screen(ScreenStateRecord *screen) {
    call_chatbox_8040818_chatbox_initNewScreen_8049E28();

    call_SetRenderInfoLCDControl_chatbox_initNewScreen_8049E28(NEW_SCREEN_LCD_CONTROL);
    call_renderInfo_8001788_chatbox_initNewScreen_8049E28();
    call_renderInfo_80017A0_chatbox_initNewScreen_8049E28();
    call_toolkit_applyOverlayPalette_80015FC_chatbox_initNewScreen_8049E28(NEW_SCREEN_OVERLAY_PALETTE);
    call_resetAllGraphicsState_8005F40_chatbox_initNewScreen_8049E28();

    build_text_records();
    load_sprite_block_and_count((SpriteBlockObject *)screen);

    screen->State = NEW_SCREEN_CHATBOX_STATE;
    screen->SubState = 0;
}

/* chatbox_initNewScreen_8049E28() */
Next chatbox_initNewScreen_8049E28(void) {
    /* The callees change r4-r7; the caller gets its own values back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_chatbox_new_screen(G(ScreenStateRecord, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_resetVideoDuringFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_submenu_resetVideoDuringFade(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_submenu_resetVideoDuringFade(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_submenu_resetVideoDuringFade(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_submenu_resetVideoDuringFade(void) {
    copy_init_data_blocks();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_submenu_resetVideoDuringFade(void) {
    hide_chatbox_visible();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_submenu_resetVideoDuringFade(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

bool restore_submenu_snapshot(void);
/* generated wrapper: submenu_restoreSnapshot calls its typed function restore_submenu_snapshot directly (C values, no guest registers) */
static inline void call_submenu_restoreSnapshot(void) {
    restore_submenu_snapshot();
}

/* DISPCNT value for the reset: 1D OBJ tile mapping only, with no layers enabled. */
#define RESET_LCD_CONTROL 0x40

/* Clear the submenu's video state and restore the saved snapshot.
 * Does nothing if IsScreenFadeActive returns with Z set.
 * The result registers and flags are whatever the last callee left behind. */
void reset_video_during_fade(void) {
    if (call_IsScreenFadeActive_submenu_resetVideoDuringFade()) {
        return;
    }

    /* wipe VRAM and the graphics buffers */
    call_zeroFillVRAM_submenu_resetVideoDuringFade();
    call_ZeroFillGFX30025c0_submenu_resetVideoDuringFade();
    call_copyMemory_8001850_submenu_resetVideoDuringFade();
    call_chatbox_8040818_submenu_resetVideoDuringFade();

    call_SetRenderInfoLCDControl_submenu_resetVideoDuringFade(RESET_LCD_CONTROL);
    call_submenu_restoreSnapshot();
}

/* submenu_resetVideoDuringFade() */
Next submenu_resetVideoDuringFade(void) {
    reset_video_during_fade();
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchSubstateStep_8049E84 ── */
/* Byte offsets into the handler table off_8049E98, one per step of the sequence. */
enum {
    STEP_INIT_OVERLAY_SCENE = 0x00,
    STEP_SCREEN_FADE_TICK = 0x04,
    STEP_CONSUME_USE = 0x08,
    STEP_CHIP_SELECT_SUBMENU = 0x0C,
    STEP_WAIT_CHATBOX_THEN_FADEOUT = 0x10,
    STEP_UPDATE_FADE_SPRITE = 0x14,
    STEP_ADVANCE_CHATBOX = 0x18,
    STEP_INIT_SCENE_LIST = 0x1C,
    STEP_UPDATE_SCENE = 0x20
};

void init_overlay_scene(SubMenu *menu, u32 text_param);
void screen_fade_update_tick(u32 script_context, u32 work_address, ScreenFadeWork *work, u32 text_param);
void consume_use_then_run_8049F70(ChatboxStepRecord *object, u8 *object_addr, u32 text_param);
void update_chip_select_submenu(Rec_chip_select_cursor_move_menu *menu, u32 sound_param, u32 script_extra);
void t3_wait_chatbox_then_fadeout(SubMenu *menu, u32 text_param);
void update_fade_sprite(Rec_update_fade_sprite_state *state, u32 text_param);
void chatbox_advance_step(ChatboxScript *chatbox, u32 text_param);
void init_scene_list_setup(SceneListObject *scene, u32 text_param);
void update_scene_804A078(const SceneUpdateRecord *scene, u8 *scene_addr, u32 text_param);

/* Run the current step of the chatbox / scene / fade sequence.
 * Each handler views the same record through its own layout. */
void dispatch_chatbox_substate(ChatboxSequenceRecord *record, u32 record_address, u32 script_context, u32 sound_param,
                               u32 script_extra) {
    switch (record->Substate) {
    case STEP_INIT_OVERLAY_SCENE:
        init_overlay_scene((SubMenu *)record, script_extra);
        break;
    case STEP_SCREEN_FADE_TICK:
        screen_fade_update_tick(script_context, record_address, (ScreenFadeWork *)record, script_extra);
        break;
    case STEP_CONSUME_USE:
        consume_use_then_run_8049F70((ChatboxStepRecord *)record, (u8 *)record, script_extra);
        break;
    case STEP_CHIP_SELECT_SUBMENU:
        update_chip_select_submenu((Rec_chip_select_cursor_move_menu *)record, sound_param, script_extra);
        break;
    case STEP_WAIT_CHATBOX_THEN_FADEOUT:
        t3_wait_chatbox_then_fadeout((SubMenu *)record, script_extra);
        break;
    case STEP_UPDATE_FADE_SPRITE:
        update_fade_sprite((Rec_update_fade_sprite_state *)record, script_extra);
        break;
    case STEP_ADVANCE_CHATBOX:
        chatbox_advance_step((ChatboxScript *)record, script_extra);
        break;
    case STEP_INIT_SCENE_LIST:
        init_scene_list_setup((SceneListObject *)record, script_extra);
        break;
    case STEP_UPDATE_SCENE:
        update_scene_804A078((SceneUpdateRecord *)record, (u8 *)record, script_extra);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* chatbox_dispatchSubstateStep_8049E84(r5 = sequence record); r2, r4 and r8 are handed on to the handlers.
 * r4-r7 come back unchanged whatever the handler does. */
Next chatbox_dispatchSubstateStep_8049E84(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_chatbox_substate(G(ChatboxSequenceRecord, saved_r5), saved_r5, saved_r4, R2, R8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initOverlayScene_8049EBC ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void reset_frame_render_info(void);
void clear_render_mosaic_size(void);
u32 apply_overlay_palette(u32 entry_index);
void reset_records(u32 *flag_word);
void load_screen_graphics_copyData_804A0AC(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void build_text_records(void);
u32 load_sprite_block_and_count(SpriteBlockObject *object);
TextDrawn call_entries_4_to_9(u32 param_0, u32 param_1, u32 param_2, u32 param_3);
CallerRegs_sub_803A752 process_entries_4_to_15(CallerRegs_sub_803A752 saved);
void load_overlay_tile_blocks(void);
void queue_sprite_frames_and_gfx(u32 table_index);
u32 hide_chatbox_visible(void);

enum {
    OVERLAY_LCD_CONTROL = 0x1F40, /* all four backgrounds and sprites on, 1D sprite mapping */
    OVERLAY_PALETTE_ENTRY = 0x13,
    OVERLAY_FADE_TYPE = 8,
    OVERLAY_FADE_STEP = 0x10,
    OVERLAY_STEP_SETUP_DONE = 4
};

/* Set up the overlay scene: display registers, graphics, screen fade, text records, sprite block,
 * tile blocks and the first sprite frames, with the chatbox hidden. */
void init_overlay_scene(SubMenu *menu, u32 text_param) {
    Rec_battle_initOverlayScene_8049EBC_state *state = (Rec_battle_initOverlayScene_8049EBC_state *)menu;

    set_render_info_lcd_control_SetRenderInfoLCDControl(OVERLAY_LCD_CONTROL);
    reset_frame_render_info();
    clear_render_mosaic_size();
    u32 flag_word = apply_overlay_palette(OVERLAY_PALETTE_ENTRY);

    reset_records(&flag_word);
    load_screen_graphics_copyData_804A0AC();
    set_screen_fade(OVERLAY_FADE_TYPE, OVERLAY_FADE_STEP, 0);

    state->unk_08 = 0;
    state->unk_1C = 0;
    menu->AnimArg = 0;
    menu->RowIndexPrev = 0;
    menu->RowIndex = 0;

    build_text_records();
    load_sprite_block_and_count((SpriteBlockObject *)menu);
    call_entries_4_to_9(0, 0, 0, text_param);
    process_entries_4_to_15((CallerRegs_sub_803A752){0, 0});
    load_overlay_tile_blocks();

    queue_sprite_frames_and_gfx(0);
    queue_sprite_frames_and_gfx(1);
    hide_chatbox_visible();

    menu->JumpOffset01 = OVERLAY_STEP_SETUP_DONE;
}

/* battle_initOverlayScene_8049EBC(r5 = menu state) */
Next battle_initOverlayScene_8049EBC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_overlay_scene(G(SubMenu, R5), R8);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_loadBgTileBlocks29To2C_8049F20 ── */
CopyTilesResult build_and_copy_background_tile_block(u32 index);

enum { OVERLAY_FIRST_TILE_BLOCK = 0x29, OVERLAY_LAST_TILE_BLOCK = 0x2C };

/* Draw the overlay scene's four background tile blocks. */
void load_overlay_tile_blocks(void) {
    for (u32 block = OVERLAY_FIRST_TILE_BLOCK; block <= OVERLAY_LAST_TILE_BLOCK; block++) {
        build_and_copy_background_tile_block(block);
    }
}

Next battle_loadBgTileBlocks29To2C_8049F20(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    load_overlay_tile_blocks();
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── screenFadeUpdateTick_8049F32 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_screenFadeUpdateTick_8049F32(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);

void store_object_field_28(BattleObject *object, u32 value);
/* generated wrapper: battleObject_setUseCounter_803BB7C calls its typed function store_object_field_28 directly (C values, no guest registers) */
static inline void call_battleObject_setUseCounter_803BB7C_screenFadeUpdateTick_8049F32(u32 value, u32 object) {
    store_object_field_28(G(BattleObject, object), value);
}

void setup_background_tile_block(u8 *state, u32 text_param);
/* generated wrapper: sub_8049F70 calls its typed function setup_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_8049F70_screenFadeUpdateTick_8049F32(u32 r5, u32 text_param) {
    setup_background_tile_block(G(u8, r5), text_param);
}

enum { NETWORK_SCRIPT_AFTER_FADE = 0x14, USE_COUNTER_AFTER_FADE = 0xF, STEP_AFTER_FADE = 8 };

/* Once the screen fade is no longer active, run the network script, set the use counter
 * and move the controlling work struct to its next step. Then always continue with the
 * background drawing steps. */
void screen_fade_update_tick(u32 script_context, u32 work_address, ScreenFadeWork *work, u32 text_param) {
    if (!call_IsScreenFadeActive_screenFadeUpdateTick_8049F32()) {
        run_chatbox_script_for_state(NETWORK_SCRIPT_AFTER_FADE, script_context);
        call_battleObject_setUseCounter_803BB7C_screenFadeUpdateTick_8049F32(USE_COUNTER_AFTER_FADE, work_address);
        work->Step = STEP_AFTER_FADE;
    }

    call_sub_8049F70_screenFadeUpdateTick_8049F32(work_address, text_param);
}

/* screenFadeUpdateTick_8049F32(r4, r5 = state struct); r8-r12 are left as sub_8049F70 sets them */
Next screenFadeUpdateTick_8049F32(void) {
    /* r4-r7 are preserved for the caller, though the callees may change them */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    screen_fade_update_tick(saved_r4, saved_r5, G(ScreenFadeWork, saved_r5), R8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8049F50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
sub_803BA64_result copy_chatbox_script_standard_frame(u8 *r5_in);
typedef struct {
    u32 script_arg2;
    u32 script_arg3;
    u32 context;
} call_sub_803BA64_result;
/* generated wrapper: chatbox_copyScriptExpandEndMarkersSet30_803BA64 calls its typed function copy_chatbox_script_standard_frame directly (C values, no guest registers) */
static inline call_sub_803BA64_result call_sub_803BA64(u8 *r5_in) {
    sub_803BA64_result result = copy_chatbox_script_standard_frame(r5_in);
    return (call_sub_803BA64_result){result.second_left, result.third_left, result.object};
}

u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj);
void load_background_tile_block(u32 index);
u32 draw_object_tiles(u32 row_offset, Rec_draw_object_tiles_sub_803A8E2_obj *object);

enum {
    SCRIPT_ENTRY_INDEX = 0x0A,               /* table entry run with the font */
    BACKGROUND_TILE_BLOCK_sub_8049F50 = 0x28 /* background tile block loaded before drawing */
};

/* Run the battle background setup steps in order, then load the background tile block and
 * do its first step-and-draw. Returns what the draw leaves behind. */
u32 load_battle_background(u8 *chatbox, BattleObject *obj, Rec_draw_object_tiles_sub_803A8E2_obj *tile_object,
                           u32 script_extra) {
    call_sub_803BA64_result frame = call_sub_803BA64(chatbox);
    u32 sprite_value = sub_803BAE2_logic(0, obj);

    run_script_entry(SCRIPT_ENTRY_INDEX, sprite_value, frame.script_arg2, frame.script_arg3, script_extra);

    load_background_tile_block(BACKGROUND_TILE_BLOCK_sub_8049F50);
    return draw_object_tiles(1, tile_object);
}

/* sub_8049F50(r5, r10) -> r0 (left by the last callee); r4 to r8 are kept */
Next sub_8049F50(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    R0 = load_battle_background(G(u8, saved_r5), G(BattleObject, saved_r5),
                                G(Rec_draw_object_tiles_sub_803A8E2_obj, saved_r5), saved_r8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── sub_8049F70 ── */
sub_803BA64_result copy_chatbox_script_standard_frame(u8 *r5_in);
TextDrawn run_script_entry(u32 index, u32 param_0, u32 param_1, u32 param_2, u32 param_3);
CopyTilesResult build_and_copy_background_tile_block(u32 index);
u32 draw_object_tiles(u32 row_offset, Rec_draw_object_tiles_sub_803A8E2_obj *object);

enum { SETUP_SCRIPT_ENTRY_INDEX = 0xA, SETUP_TILE_BLOCK_INDEX = 0x28, SETUP_TILE_BLOCK_ROW = 1 };

/* Set up a battle background: copy the chatbox script frame, draw the setup text with what the
 * copy left and text_param as its parameters, load the background tile block, then step and
 * draw it one row down. */
void setup_background_tile_block(u8 *state, u32 text_param) {
    sub_803BA64_result frame = copy_chatbox_script_standard_frame(state);

    run_script_entry(SETUP_SCRIPT_ENTRY_INDEX, frame.first_left, frame.second_left, frame.third_left, text_param);
    build_and_copy_background_tile_block(SETUP_TILE_BLOCK_INDEX);
    draw_object_tiles(SETUP_TILE_BLOCK_ROW, (Rec_draw_object_tiles_sub_803A8E2_obj *)state);
}

/* sub_8049F70(r5 = state, r8 = parameter of the text) */
Next sub_8049F70(void) {
    u32 saved_r4 = R4, state = R5;
    setup_background_tile_block(G(u8, state), R8);
    R4 = saved_r4;
    R5 = state;
    RETURN_TO_CALLER();
}

/* ── sub_8049F8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8049F8A(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

DecResult decrement_use_counter(u32 *counter_addr);
/* generated wrapper: object_consumeUseCounter_803BB80 calls its typed function decrement_use_counter directly (C values, no guest registers) */
static inline bool call_object_consumeUseCounter_803BB80_sub_8049F8A(u32 r5) {
    DecResult result = decrement_use_counter(G(u32, r5 + 0x28));
    return result.result == 0;
}

void setup_background_tile_block(u8 *state, u32 text_param);
/* generated wrapper: sub_8049F70 calls its typed function setup_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_8049F70_sub_8049F8A(u8 *r5, u32 text_param) {
    setup_background_tile_block(r5, text_param);
}

enum {
    CHATBOX_FLAG_SKIP_USE_COUNT = 0x80, /* while set, no use is consumed */
    STATE_USES_EXHAUSTED = 0x0C         /* state entered when no uses are left */
};

/* Unless the chatbox flag says to skip it, consume one use from the object's
 * use counter, and change the object's state if the counter was already
 * exhausted. The draw steps then run in every case. */
void consume_use_then_run_8049F70(ChatboxStepRecord *object, u8 *object_addr, u32 text_param) {
    if (call_chatbox_mask_eFlags2009F38_sub_8049F8A(CHATBOX_FLAG_SKIP_USE_COUNT)) {
        if (!call_object_consumeUseCounter_803BB80_sub_8049F8A((uintptr_t)object_addr)) {
            object->State = STATE_USES_EXHAUSTED;
        }
    }
    call_sub_8049F70_sub_8049F8A(object_addr, text_param);
}

/* sub_8049F8A(r5 = object) */
Next sub_8049F8A(void) {
    u32 saved_r5 = R5;
    consume_use_then_run_8049F70(G(ChatboxStepRecord, R5), G(u8, R5), R8);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObj_dispatchSubstateAndRefresh_8049FA4 ── */
u32 chip_select_cursor_move(u32 layout, u32 sound_param, Rec_chip_select_cursor_move_menu *menu);
void exit_submenu_after_stack_pop(Rec_reset_object_state_sub_803A86A_object *battler, u32 sound_param);
void dispatch_substate(u32 sound_arg, Rec_dispatch_substate_battle_obj *battle_obj);
void play_cursor_move_sfx_and_mark_slot(BattleObject *slot, u32 sound_param);
void advance_move_step(u32 sfxArg, BattleObject *battleObj);
void remove_last_entry(EntryListRecord *record, u32 sound_param);
u32 load_battle_background(u8 *chatbox, BattleObject *obj, Rec_draw_object_tiles_sub_803A8E2_obj *tile_object,
                           u32 script_extra);
u32 draw_overlay_tiles(u32 style, Rec_draw_overlay_tiles_state *state);

enum {
    CHIP_SELECT_CURSOR_LAYOUT = 1,

    /* actions reported by the cursor input; 0 means there is nothing to run */
    ACTION_EXIT_SUBMENU = 1,
    ACTION_DISPATCH_SUBSTATE = 2,
    ACTION_MARK_SLOT = 3,
    ACTION_ADVANCE_STEP = 4,
    ACTION_REMOVE_LAST_ENTRY = 5
};

/* Per-frame submenu update: handle the chip-select cursor input, run the handler
 * for the resulting action (if any), then refresh the submenu and its overlay frame. */
void update_chip_select_submenu(Rec_chip_select_cursor_move_menu *menu, u32 sound_param, u32 script_extra) {
    u32 action = chip_select_cursor_move(CHIP_SELECT_CURSOR_LAYOUT, sound_param, menu);

    switch (action) {
    case ACTION_EXIT_SUBMENU:
        exit_submenu_after_stack_pop((Rec_reset_object_state_sub_803A86A_object *)menu, sound_param);
        break;
    case ACTION_DISPATCH_SUBSTATE:
        dispatch_substate(sound_param, (Rec_dispatch_substate_battle_obj *)menu);
        break;
    case ACTION_MARK_SLOT:
        play_cursor_move_sfx_and_mark_slot((BattleObject *)menu, sound_param);
        break;
    case ACTION_ADVANCE_STEP:
        advance_move_step(sound_param, (BattleObject *)menu);
        break;
    case ACTION_REMOVE_LAST_ENTRY:
        remove_last_entry((EntryListRecord *)menu, sound_param);
        break;
    default:
        /* no action; indices past the handler table are out of domain */
        break;
    }

    u32 overlay_style = load_battle_background((u8 *)menu, (BattleObject *)menu,
                                               (Rec_draw_object_tiles_sub_803A8E2_obj *)menu, script_extra);
    draw_overlay_tiles(overlay_style, (Rec_draw_overlay_tiles_state *)menu);
}

/* battleObj_dispatchSubstateAndRefresh_8049FA4(r2, r5 = submenu state)
 * r8-r12 are left as the callees set them. */
Next battleObj_dispatchSubstateAndRefresh_8049FA4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_chip_select_submenu(G(Rec_chip_select_cursor_move_menu, saved_r5), R2, R8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_waitChatboxThenFadeout ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_t3_waitChatboxThenFadeout(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void setup_background_tile_block(u8 *state, u32 text_param);

enum {
    CHATBOX_FLAG_MASK = 0x80,   /* chatbox event flag that is waited on */
    FADE_OUT_TYPE = 0x0C,       /* screen fade type of the fade-out */
    FADE_OUT_STEP = 0x10,       /* step value of the fade-out */
    FIRST_FADE_SLOT = 0,        /* offset of the fade slot used */
    STATE_CHATBOX_CLOSE = 0x0C, /* next state while the chatbox is not idle */
    STATE_FADE_DONE = 0x14      /* next state once the fade-out has started */
};

/* Wait while the chatbox flag is set. Once it clears and the chatbox reports
 * idle, start the fade-out and move the state byte on. Otherwise close the chatbox
 * state. Always ends by running the chatbox draw steps for this menu. */
void t3_wait_chatbox_then_fadeout(SubMenu *menu, u32 text_param) {

    if (call_chatbox_mask_eFlags2009F38_t3_waitChatboxThenFadeout(CHATBOX_FLAG_MASK)) {
        if (chatbox_get_state() != 0) {
            menu->JumpOffset01 = STATE_CHATBOX_CLOSE;
        } else {
            /* the third argument only feeds a result that is not used here */
            set_screen_fade(FADE_OUT_TYPE, FADE_OUT_STEP, FIRST_FADE_SLOT);
            menu->JumpOffset01 = STATE_FADE_DONE;
        }
    }
    setup_background_tile_block((u8 *)menu, text_param);
}

/* t3_waitChatboxThenFadeout (0x08049FE0): r5 = state pointer. */
Next t3_waitChatboxThenFadeout(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    t3_wait_chatbox_then_fadeout(G(SubMenu, entry_r5), R8);
    R4 = entry_r4; /* the original's pop restores r4 and r5 */
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── scene_onFadeDoneSetState4_804A00A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_804A00A(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    Rec_update_fade_sprite_state *state;
} call_sprite_loadTilesAndPlaySfx_804A14C_result;
u32 load_sprite_block_and_count(SpriteBlockObject *object);
/* generated wrapper: sprite_loadTilesAndPlaySfx_804A14C calls its typed function load_sprite_block_and_count directly (C values, no guest registers) */
static inline call_sprite_loadTilesAndPlaySfx_804A14C_result call_sprite_loadTilesAndPlaySfx_804A14C(
    Rec_update_fade_sprite_state *r5) {
    u32 result = load_sprite_block_and_count((SpriteBlockObject *)r5);
    return (call_sprite_loadTilesAndPlaySfx_804A14C_result){G(Rec_update_fade_sprite_state, result)};
}

void setup_background_tile_block(u8 *state, u32 text_param);

enum {
    SPRITE_STATE_AFTER_FADE = 4, /* state entered once the screen fade is no longer active */
};

/* Fade-aware sprite update: once the screen fade is no longer active, load the
 * sprite's tile block with its sound effect and move the sprite to the
 * after-fade state. Then always set up and draw the background tile block. */
void update_fade_sprite(Rec_update_fade_sprite_state *state, u32 text_param) {
    if (!call_IsScreenFadeActive_sub_804A00A()) {
        state = call_sprite_loadTilesAndPlaySfx_804A14C(state).state;
        state->unk_00 = SPRITE_STATE_AFTER_FADE;
        state->unk_01 = 0;
    }
    setup_background_tile_block((u8 *)state, text_param);
}

/* scene_onFadeDoneSetState4_804A00A(r5 = sprite state) */
Next scene_onFadeDoneSetState4_804A00A(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    u32 saved_r6 = R6, saved_r7 = R7;
    update_fade_sprite(G(Rec_update_fade_sprite_state, R5), R8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_stateStep_804A024 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_stateStep_804A024(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void setup_background_tile_block(u8 *state, u32 text_param);

enum {
    CHATBOX_STEP_STILL_BUSY = 0x0C,
    CHATBOX_STEP_FADE_STARTED = 0x20,
    CHATBOX_FLAG_HOLD_STEP = 0x80,
    CHATBOX_IDLE_FADE_TYPE = 0x0C,
    CHATBOX_IDLE_FADE_SPEED = 0x10,
    FIRST_FADE_SLOT_OFFSET_chatbox_stateStep_804A024 = 0
};

/* Advance the chatbox script's step, then run the common chatbox update.
 * While chatbox flag 0x80 is set, the step is left alone. */
void chatbox_advance_step(ChatboxScript *chatbox, u32 text_param) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_stateStep_804A024(CHATBOX_FLAG_HOLD_STEP)) {
        if (chatbox_get_state() != 0) {
            chatbox->Step = CHATBOX_STEP_STILL_BUSY;
        } else {
            /* Chatbox idle: start the screen fade and move on. */
            set_screen_fade(CHATBOX_IDLE_FADE_TYPE, CHATBOX_IDLE_FADE_SPEED,
                            FIRST_FADE_SLOT_OFFSET_chatbox_stateStep_804A024);
            chatbox->Step = CHATBOX_STEP_FADE_STARTED;
        }
    }

    setup_background_tile_block((u8 *)chatbox, text_param);
}

/* chatbox_stateStep_804A024(r5 = chatbox state); r8-r12 are left as sub_8049F70 sets them */
Next chatbox_stateStep_804A024(void) {
    u32 saved_r5 = R5;
    chatbox_advance_step(G(ChatboxScript, R5), R8);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── e_condInitSceneListSetup ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
u32 count_entries_to_end_marker(const u8 *entry);
void setup_background_tile_block(u8 *state, u32 text_param);

enum {
    SCENE_LIST_GATE_FLAG = 0x80,  /* chatbox event flag that skips the list setup */
    ENTRY_COUNT_OFFSET = 0x10,    /* position of EntryCount in the object */
    ENTRY_LIST_OFFSET = 0x30,     /* position of Entries in the object */
    SCENE_STATE_LIST_READY = 0x0C /* state set once the list has been counted */
};

/* Scene-list setup: while the gate flag is not yet set, clear the byte unk_13,
 * reclaim the free slots at the list's tail, store the entry count and advance the state.
 * Then always run the shared background tile block setup. */
void init_scene_list_setup(SceneListObject *scene, u32 text_param) {
    if (chatbox_mask_eFlags(SCENE_LIST_GATE_FLAG) == 0) {
        scene->unk_13 = 0;
        reclaim_free_list_tail((u8 *)scene, ENTRY_COUNT_OFFSET, scene->Entries, (uintptr_t)scene->Entries,
                               ENTRY_LIST_OFFSET);
        scene->EntryCount = count_entries_to_end_marker(scene->Entries);
        scene->State = SCENE_STATE_LIST_READY;
    }
    setup_background_tile_block((u8 *)scene, text_param);
}

/* Thin adapter: r5 = scene-list object. r4 and r5 are kept across the setup. */
Next e_condInitSceneListSetup(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    init_scene_list_setup(G(SceneListObject, object), R8);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sceneUpdate_804A078 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sceneUpdate_804A078(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void copy_chip_data_to_queue_slot(u32 index);
/* generated wrapper: battle_copyChipDataToQueueSlot_804A230 calls its typed function copy_chip_data_to_queue_slot directly (C values, no guest registers) */
static inline void call_battle_copyChipDataToQueueSlot_804A230(u32 index) {
    copy_chip_data_to_queue_slot(index);
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_sceneUpdate_804A078(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_sceneUpdate_804A078(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_sceneUpdate_804A078(void) {
    copy_init_data_blocks();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sceneUpdate_804A078(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_sceneUpdate_804A078(void) {
    hide_chatbox_visible();
}

bool restore_submenu_snapshot(void);
/* generated wrapper: submenu_restoreSnapshot calls its typed function restore_submenu_snapshot directly (C values, no guest registers) */
static inline void call_submenu_restoreSnapshot_sceneUpdate_804A078(void) {
    restore_submenu_snapshot();
}

void setup_background_tile_block(u8 *state, u32 text_param);
/* generated wrapper: sub_8049F70 calls its typed function setup_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_8049F70_sceneUpdate_804A078(u8 *r5, u32 text_param) {
    setup_background_tile_block(r5, text_param);
}

/* LCD control value used after teardown: only 1D OBJ tile mapping is enabled. */
#define SCENE_TEARDOWN_LCD_CONTROL 0x40

/* Scene-update hook. While a screen fade is active, run the normal scene
 * handler. Once no fade is active, queue the scene's chip data, clear its
 * graphics, reset the LCD and chatbox, and restore the submenu snapshot. */
void update_scene_804A078(const SceneUpdateRecord *scene, u8 *scene_addr, u32 text_param) {
    if (call_IsScreenFadeActive_sceneUpdate_804A078()) {
        call_sub_8049F70_sceneUpdate_804A078(scene_addr, text_param);
        return;
    }

    call_battle_copyChipDataToQueueSlot_804A230(scene->ChipId);
    call_zeroFillVRAM_sceneUpdate_804A078();
    call_ZeroFillGFX30025c0_sceneUpdate_804A078();
    call_copyMemory_8001850_sceneUpdate_804A078();
    call_SetRenderInfoLCDControl_sceneUpdate_804A078(SCENE_TEARDOWN_LCD_CONTROL);
    call_chatbox_8040818_sceneUpdate_804A078();
    call_submenu_restoreSnapshot_sceneUpdate_804A078();
}

/* sceneUpdate_804A078(r5 = scene state); r8-r12 are left as the callees set them. */
Next sceneUpdate_804A078(void) {
    u32 scene_addr = R5;
    update_scene_804A078(G(SceneUpdateRecord, scene_addr), G(u8, scene_addr), R8);
    R5 = scene_addr; /* chatbox_8040818 changes r5; the original restores it */
    RETURN_TO_CALLER();
}

/* ── copyData_804A0AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_804A0AC(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_804A0AC(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_804A0AC(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_804A0AC(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

void blit_tile_table_entry(u32 index);
/* generated wrapper: toolkit_blitBgTileTableEntry_803B91C calls its typed function blit_tile_table_entry directly (C values, no guest registers) */
static inline void call_toolkit_blitBgTileTableEntry_803B91C_copyData_804A0AC(u32 index) {
    blit_tile_table_entry(index);
}

enum {
    BG1_SCROLL_NUDGE_X = 2,
    BG1_SCROLL_NUDGE_Y = 4,
    BG2_SCROLL_NUDGE_X = 4,
    BG2_SCROLL_NUDGE_Y = 2,
    SCREEN_BG_TILE_TABLE_ENTRY = 3
};

/* Set up this screen's graphics: clear the old ones, load the new set,
 * offset two background layers and draw one BG tile table entry. */
void load_screen_graphics_copyData_804A0AC(void) {
    call_zeroFillVRAM_copyData_804A0AC();
    call_ZeroFillGFX30025c0_copyData_804A0AC();
    call_copyMemory_8001850_copyData_804A0AC();

    /* Decompress or copy every entry of the graphics list. */
    call_decompAndCopyData_copyData_804A0AC(A_byte_804A0E8);

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BGScrollY2 -= BG1_SCROLL_NUDGE_Y;
    render_info->BG1ScrollXAlt -= BG1_SCROLL_NUDGE_X;
    render_info->BG3ScrollY -= BG2_SCROLL_NUDGE_Y;
    render_info->BG2ScrollX -= BG2_SCROLL_NUDGE_X;

    call_toolkit_blitBgTileTableEntry_803B91C_copyData_804A0AC(SCREEN_BG_TILE_TABLE_ENTRY);
}

/* copyData_804A0AC(r10 = toolkit); r4-r7 are preserved */
Next copyData_804A0AC(void) {
    /* decompAndCopyData changes r4-r7, so they are restored as the original's pop does. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    load_screen_graphics_copyData_804A0AC();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_loadTilesAndPlaySfx_804A14C ── */

enum {
    TILES_OFFSET = 0x30,       /* position of Tiles in the object */
    END_MARKER_ENTRY_BYTES = 2 /* the counted list is halfword-strided */
};

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
u32 count_entries_to_end_marker(const u8 *entry);

/* Copy the block chosen by the sprite id into the object, then store how many
 * entries it holds before the end marker. Returns the full entry count. */
static u32 copy_sprite_block_and_count(SpriteBlockObject *sprite) {
    /* byte_804A178 maps the sprite id to the block's offset in unk_2001850 */
    u32 block_offset = byte_804A178[sprite->SpriteId];

    copy_bytes_backward(&unk_2001850[block_offset], sprite->Tiles, sizeof(sprite->Tiles));

    u32 entry_count = count_entries_to_end_marker(sprite->Tiles);
    sprite->EntryCount = entry_count;

    return entry_count;
}

/* Load the sprite block into the object and return the object's address. */
u32 load_sprite_block_and_count(SpriteBlockObject *object) {
    copy_sprite_block_and_count(object);
    return (uintptr_t)object;
}

/* sprite_loadTilesAndPlaySfx_804A14C(r5 = object) -> r1 (list offset), r2 (bytes left to copy),
 * r3 (address of the end marker), r5 (unchanged) */
Next sprite_loadTilesAndPlaySfx_804A14C(void) {
    u32 entry_count = copy_sprite_block_and_count(G(SpriteBlockObject, R5));
    R1 = TILES_OFFSET;
    R2 = 0;
    R3 = R5 + TILES_OFFSET + entry_count * END_MARKER_ENTRY_BYTES;
    RETURN_TO_CALLER();
}

/* ── textScript_buildFolderNameBuffers_804A17A ── */
/* textScript_buildFolderNameBuffers_804A17A: build the two text-script folder name buffers at unk_2001850.
 *
 * The block is zeroed, then each buffer is filled with 0xE5E5, gets its folder's
 * name in wide chars and a 0xE6 byte at offset 0x10. The first buffer is for
 * folder index 0, the second (0x20 bytes further on) for folder index 1.
 */

enum {
    FOLDER_NAME_BLOCK_SIZE = 0x60,  /* bytes zeroed before the buffers are built */
    FOLDER_NAME_BUFFER_SIZE = 0x20, /* bytes filled per buffer, also the distance between the two */
    FOLDER_NAME_FILL = 0xE5E5,      /* halfword the buffers are filled with */
    FOLDER_NAME_TERMINATOR_OFFSET = 0x10,
    FOLDER_NAME_TERMINATOR = 0xE6 /* text-script end marker */
};

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_sub_804A17A(void *dst, u32 num_bytes) {
    zero_fill_by_word((u32)dst, num_bytes);
}

u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_halfword_fill(void *dst, u32 count, u32 halfword_value) {
    fill_halfwords_HalfwordFill((u32)dst, count, halfword_value);
}

void copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u8 *dest);
/* generated wrapper: textScript_copyFolderNameToWide_804A1FC calls its typed function copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC directly (C values, no guest registers) */
static inline void call_copy_folder_name_to_wide(u32 folder_index, void *dst) {
    copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(folder_index, (u8 *)dst);
}

void build_folder_name_buffers_typed(void) {
    u8 *first_buffer = unk_2001850;
    u8 *second_buffer;

    /* Clear the whole block. */
    call_zero_fill_by_word_sub_804A17A(first_buffer, FOLDER_NAME_BLOCK_SIZE);

    /* Folder index 0: fill, copy the folder name, then terminate. */
    call_halfword_fill(first_buffer, FOLDER_NAME_BUFFER_SIZE, FOLDER_NAME_FILL);
    call_copy_folder_name_to_wide(0, first_buffer);
    first_buffer[FOLDER_NAME_TERMINATOR_OFFSET] = FOLDER_NAME_TERMINATOR;

    /* Folder index 1: same layout in the second buffer. */
    second_buffer = first_buffer + FOLDER_NAME_BUFFER_SIZE;
    call_halfword_fill(second_buffer, FOLDER_NAME_BUFFER_SIZE, FOLDER_NAME_FILL);
    call_copy_folder_name_to_wide(1, second_buffer);
    second_buffer[FOLDER_NAME_TERMINATOR_OFFSET] = FOLDER_NAME_TERMINATOR;
}

Next textScript_buildFolderNameBuffers_804A17A(void) {
    build_folder_name_buffers_typed();
    RETURN_TO_CALLER();
}

/* ── folder_fillNameWindow_804A1D0 ── */
u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);

void copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u8 *dest);
/* generated wrapper: textScript_copyFolderNameToWide_804A1FC calls its typed function copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC directly (C values, no guest registers) */
static inline void call_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u8 *dest) {
    copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(folder_index, dest);
}

/* The folder name text window: a buffer with no struct, inside unk_2001850. */
#define FOLDER_NAME_WINDOW (A_unk_2001850 + FOLDER_NAME_WINDOW_OFFSET)

enum {
    FOLDER_NAME_WINDOW_OFFSET = 0x40,
    FOLDER_NAME_WINDOW_BYTES = 0x20,
    FOLDER_NAME_WINDOW_BLANK = 0xE5E5, /* blank text, two bytes at a time */
    FOLDER_NAME_END_MARKER = 0xE6      /* text script end marker */
};

/* Blank the folder name window, write the folder's name into it, then place
 * the end marker at its fixed position within the window.
 * Returns the value the blank fill hands back. */
u32 write_folder_name_window(u32 folderIndex) {
    u32 fillLeftover =
        fill_halfwords_HalfwordFill(FOLDER_NAME_WINDOW, FOLDER_NAME_WINDOW_BYTES, FOLDER_NAME_WINDOW_BLANK);
    call_textScript_copyFolderNameToWide_804A1FC(folderIndex, folder_name_window);

    byte_20018A0 = FOLDER_NAME_END_MARKER;
    return fillLeftover;
}

/* Fill the folder name window with the name of the given folder. */
void fill_folder_name_window(u32 folderIndex) {
    write_folder_name_window(folderIndex);
}

/* folder_fillNameWindow_804A1D0(r0 = folder name) -> r2 as left by the blank fill, r6 preserved */
Next folder_fillNameWindow_804A1D0(void) {
    R2 = write_folder_name_window(R0);
    RETURN_TO_CALLER();
}

/* ── textScript_copyFolderNameToWide_804A1FC ── */
/* Text-script tokens and sizes used by the folder-name strings. */
enum {
    TEXT_TWO_BYTE_PREFIX = 0xE4, /* first byte of a two-byte character; lower bytes are whole characters */
    TEXT_END_OF_STRING = 0xE6,
    TWO_BYTE_CHAR_LENGTH = 2, /* source bytes taken by a two-byte character */
    WIDE_SLOT_SIZE = 2        /* destination bytes per character */
};

/* Copy the folder name selected by folder_index into dest_record as a wide (16-bit) string.
 * A single-byte character fills the low byte of its slot. The two-byte prefix takes the
 * following byte as the slot's second byte, and the end marker stops the copy. Other tokens
 * above the prefix advance the destination without consuming source, so the loop never
 * ends on them, as in the original. */
void copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u8 *dest_record) {
    u8 *dest = dest_record;
    /* each table entry is the byte offset of a name from the start of the table */
    const u8 *src = (const u8 *)TextScriptFolderNames + TextScriptFolderNames[folder_index];

    for (;;) {
        u8 ch = *src;

        if (ch < TEXT_TWO_BYTE_PREFIX) {
            *dest = ch;
            src++;
        } else if (ch == TEXT_TWO_BYTE_PREFIX) {
            dest[0] = ch;
            dest[1] = src[1];
            src += TWO_BYTE_CHAR_LENGTH;
        } else if (ch == TEXT_END_OF_STRING) {
            return;
        }

        dest += WIDE_SLOT_SIZE;
    }
}

/* textScript_copyFolderNameToWide_804A1FC(r0 = folder index, r1 = dest) */
Next textScript_copyFolderNameToWide_804A1FC(void) {
    copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(R0, G(u8, R1));
    RETURN_TO_CALLER();
}

/* ── battle_copyChipDataToQueueSlot_804A230 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_battle_copyChipDataToQueueSlot_804A230(u32 src, u32 dst, u32 count) {
    copy_bytes_backward(G(u8, src), G(u8, dst), count);
}

enum {
    QUEUE_SOURCE_OFFSET = 0x70, /* start of the block within eS200A290 */
    QUEUE_SLOT_SIZE = 0x20
};

/* Copy the chip data block in eS200A290 into the queue slot of unk_2001850
 * selected by `index` (the ROM table holds each slot's byte offset). */
void copy_chip_data_to_queue_slot(u32 index) {
    u32 slot_offset = dword_804A25C[index];
    u32 src = A_eS200A290 + QUEUE_SOURCE_OFFSET;
    u32 dest = A_unk_2001850 + slot_offset;

    call_CopyBytes_battle_copyChipDataToQueueSlot_804A230(src, dest, QUEUE_SLOT_SIZE);
}

/* battle_copyChipDataToQueueSlot_804A230(r0 = slot index) */
Next battle_copyChipDataToQueueSlot_804A230(void) {
    copy_chip_data_to_queue_slot(R0);
    RETURN_TO_CALLER();
}
