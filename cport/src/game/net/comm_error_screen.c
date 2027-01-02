/*
 * net/comm_error_screen.c
 * The two screens that report a communication error.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── cb_803CBA6 ── */
/* the handlers of off_803CBC0 (typed functions, called directly) */
void init_scene(u8 *scene_state);
void wait_fade_then_show_comm_error(u32 screen_address, u8 *screen_state);
void advance_chatbox_fade(u8 *state);
void screen_fade_blank_and_dispatch(void);

/* Selectors of off_803CBC0 (a byte offset; the ROM words, in order: 0x0803cbd1, 0x0803cc15, 0x0803cc29, 0x0803cc41). */
enum {
    RUN_SCREEN_RESET_GRAPHICS_AND_START_FADE_STATE_803CBD0 = 0,
    RUN_SCREEN_WAIT_FADE_THEN_SHOW_COMM_ERROR_803CC14 = 4,
    RUN_SCREEN_START_FADE_ON_FLAG_803CC28 = 8,
    RUN_T1_SCREEN_FADE_BLANK_AND_DISPATCH = 12,
};

static void update_comm_error_screen(void) {
    /* The screen state is a byte offset into the handler table. */
    u8 stateOffset = byte_2008978;
    switch (stateOffset) {
    case RUN_SCREEN_RESET_GRAPHICS_AND_START_FADE_STATE_803CBD0:
        init_scene(&byte_2008978);
        break;
    case RUN_SCREEN_WAIT_FADE_THEN_SHOW_COMM_ERROR_803CC14:
        wait_fade_then_show_comm_error(A_byte_2008978, &byte_2008978);
        break;
    case RUN_SCREEN_START_FADE_ON_FLAG_803CC28:
        advance_chatbox_fade(&byte_2008978);
        break;
    case RUN_T1_SCREEN_FADE_BLANK_AND_DISPATCH:
        screen_fade_blank_and_dispatch();
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf003b5f0) */
        break;
    }
}

Next cb_803CBA6(void) {
    update_comm_error_screen();
    RETURN_TO_CALLER();
}

/* ── screen_resetGraphicsAndStartFadeState_803CBD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_sub_803CBD0(void) {
    hide_chatbox_visible();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_sub_803CBD0(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_803CBD0(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_sub_803CBD0(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_sub_803CBD0(void) {
    clear_render_mosaic_size();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_sub_803CBD0(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_sub_803CBD0(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_sub_803CBD0(void) {
    init_battle_fade_gfx_state();
}

u32 load_background_graphics(void);

SoundQueueFlags set_bg_music(u32 indicator, u32 request_arg);
/* generated wrapper: music_80005F2 calls its typed function set_bg_music directly (C values, no guest registers) */
static inline void call_music_80005F2_sub_803CBD0(u32 indicator, u32 request_arg) {
    set_bg_music(indicator, request_arg);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    SCENE_OVERLAY_PALETTE = 0x15,
    SCENE_LCD_CONTROL = 0x1F40,
    SCENE_BG_MUSIC = 0x63,
    SCENE_FADE_ID = 8,
    SCENE_FADE_TIMER = 8,
    SCENE_STATE_AFTER_SETUP = 4
};

/* Set up the display, load the graphics, and start the music and screen fade. */
void init_scene(u8 *scene_state) {
    call_chatbox_8040818_sub_803CBD0();
    call_toolkit_applyOverlayPalette_80015FC_sub_803CBD0(SCENE_OVERLAY_PALETTE);
    call_SetRenderInfoLCDControl_sub_803CBD0(SCENE_LCD_CONTROL);
    call_renderInfo_8001788_sub_803CBD0();
    call_renderInfo_80017A0_sub_803CBD0();

    call_resetAllGraphicsState_8005F40_sub_803CBD0();
    call_runSetupStepAndClearWorkArea_8005F6C_sub_803CBD0();
    call_sprite_initBattleFadeGfxState_80027C4_sub_803CBD0();
    u32 load_result = load_background_graphics();

    call_music_80005F2_sub_803CBD0(SCENE_BG_MUSIC, load_result);
    /* A new fade is always started here, so there is no earlier slot offset to hand on. */
    set_screen_fade(SCENE_FADE_ID, SCENE_FADE_TIMER, 0);

    /* Advance to the next scene state. */
    *scene_state = SCENE_STATE_AFTER_SETUP;
}

Next screen_resetGraphicsAndStartFadeState_803CBD0(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    init_scene(G(u8, R5));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── screen_waitFadeThenShowCommError_803CC14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_screen_waitFadeThenShowCommError_803CC14(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 run_comm_error_script_RunTextScriptCommError_803CCB0(u32 scriptIdx, u32 r5);

enum {
    FADE_DONE_COMM_ERROR_SCRIPT = 0xB, /* script number in the comm error text archive */
    SCREEN_STATE_AFTER_COMM_ERROR = 8, /* screen state entered once the error is shown */
};

/* Once the screen fade has finished, show the communication error and advance the screen state. */
void wait_fade_then_show_comm_error(u32 screen_address, u8 *screen_state) {
    if (call_IsScreenFadeActive_screen_waitFadeThenShowCommError_803CC14()) {
        return;
    }

    run_comm_error_script_RunTextScriptCommError_803CCB0(FADE_DONE_COMM_ERROR_SCRIPT, screen_address);
    *screen_state = SCREEN_STATE_AFTER_COMM_ERROR;
}

Next screen_waitFadeThenShowCommError_803CC14(void) {
    u32 screen = R5;
    wait_fade_then_show_comm_error(screen, G(u8, screen));
    R5 = screen;
    RETURN_TO_CALLER();
}

/* ── screen_startFadeOnFlag_803CC28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_803CC28(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    CHATBOX_FLAG_START_FADE = 8,  /* eFlags2009F38 bit this state waits for */
    CHATBOX_SCREEN_FADE = 0xC,    /* fade id started once the flag is set */
    CHATBOX_FADE_TIMER = 8,       /* timer argument of that fade */
    STATE_AFTER_FADE_START = 0xC, /* state entered once the fade has started */
};

/* Start the screen fade and advance the state when the chatbox flag is set. */
void advance_chatbox_fade(u8 *state) {
    if (!call_chatbox_mask_eFlags2009F38_sub_803CC28(CHATBOX_FLAG_START_FADE)) {
        /* the state address is only handed through to the fade's result, which is not used */
        set_screen_fade(CHATBOX_SCREEN_FADE, CHATBOX_FADE_TIMER, 0);
        *state = STATE_AFTER_FADE_START;
    }
}

Next screen_startFadeOnFlag_803CC28(void) {
    advance_chatbox_fade(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── t1_screenFadeBlankAndDispatch ── */
u32 screen_fade_active_flag(void);
u32 hide_chatbox_visible(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    COMM_ERROR_FADE_RUNNING = 1,
    LCD_CONTROL_BLANK = 0x40 /* only the setting of one-dimensional OBJ tiles */
};

/* Once the comm error screen has faded out, blank the display and go back to the start of the game. The original calls
 * the function stored at byte_2008978 + 4: every caller of t1_setMainState1cWithArg stores game_resetStateAndSetMode_8039570. */
void screen_fade_blank_and_dispatch(void) {
    if (screen_fade_active_flag() == COMM_ERROR_FADE_RUNNING) {
        return;
    }

    hide_chatbox_visible();
    set_render_info_lcd_control_SetRenderInfoLCDControl(LCD_CONTROL_BLANK);
    reset_state_and_set_mode(0, 0);
}

Next t1_screenFadeBlankAndDispatch(void) {
    screen_fade_blank_and_dispatch();
    RETURN_TO_CALLER();
}

/* ── copyData_803CC60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803CC60(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803CC60(void) {
    zero_fill_bg_tile_id_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    TILEMAP_HEADER_BYTES_copyData_803CC60 = 4,
    BACKGROUND_BLOCK_INDEX = 1,
    VISIBLE_WIDTH_TILES = 30,
    VISIBLE_HEIGHT_TILES = 20,
};

/* Reset video memory, load the background's graphics and draw its tilemap.
 * Returns the offset of the last tile cell the copy visited. */
u32 load_background_graphics(void) {
    call_zeroFillVRAM_copyData_803CC60();
    call_ZeroFillGFX30025c0_copyData_803CC60();
    /* the list has entries, so the initial values of the two pass-through results are unused */
    process_copy_list(initRefs803CC88);

    /* Skip the tilemap header and fill the visible screen area. */
    CopyTilesResult copy = copy_background_tile_block(
        0, 0, BACKGROUND_BLOCK_INDEX, (u16 *)((u8 *)byte_2017A00 + TILEMAP_HEADER_BYTES_copyData_803CC60),
        VISIBLE_WIDTH_TILES, VISIBLE_HEIGHT_TILES);
    return copy.offset;
}

Next copyData_803CC60(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R2 = load_background_graphics();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── RunTextScriptCommError_803CCB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_from_top(u32 archive, u32 script_index);
/* generated wrapper: chatbox_runScript_803FD9C calls its typed function run_script_from_top directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD9C_RunTextScriptCommError_803CCB0(u32 archive, u32 script_index) {
    run_script_from_top(archive, script_index);
}

/* Open the chatbox on one of the communication error messages.
 * The caller's context and screen address are handed on to the script runner,
 * and the screen address is returned so that the caller keeps it. */
u32 run_comm_error_script_RunTextScriptCommError_803CCB0(u32 scriptIdx, u32 screen_address) {
    call_chatbox_runScript_803FD9C_RunTextScriptCommError_803CCB0(A_TextScriptCommError873B9E0, scriptIdx);
    return screen_address;
}

/* RunTextScriptCommError_803CCB0(r0 = script index, r4, r5) -> r5 (unchanged) */
Next RunTextScriptCommError_803CCB0(void) {
    R5 = run_comm_error_script_RunTextScriptCommError_803CCB0(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_resetStateAndSetMainJump_803CCC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_resetStateAndSetMainJump_803CCC0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    BATTLE_STATE_BLOCK_SIZE = 8,        /* bytes cleared at byte_2009790 */
    MAIN_JUMP_AFTER_BATTLE_RESET = 0x20 /* main jumptable index requested after the reset */
};

/* Clear the battle state block at byte_2009790, then request the next main mode by
 * writing the main jumptable index through the toolkit's pointer. Returns the address
 * of that index. */
u32 battle_resetStateAndSetMainJump(void) {
    call_ZeroFillByWord_battle_resetStateAndSetMainJump_803CCC0(A_byte_2009790, BATTLE_STATE_BLOCK_SIZE);
    u8 *mainJumpIndexPtr = eToolkit.MainJumptableIndexPtr;
    *mainJumpIndexPtr = MAIN_JUMP_AFTER_BATTLE_RESET;
    return (uintptr_t)mainJumpIndexPtr;
}

Next battle_resetStateAndSetMainJump_803CCC0(void) {
    battle_resetStateAndSetMainJump();
    RETURN_TO_CALLER();
}

/* ── cb_803CCD6 ── */

/* the handlers of off_803CCF0 (typed functions, called directly) */
void init_battle_scene_start_initBattleScene(u8 *scene);
void try_show_comm_error_and_set_state(u8 *state);
void noop_803CD54(void);

/* Selectors of off_803CCF0 (a byte offset; the ROM words, in order: 0x0803ccfd, 0x0803cd41, 0x0803cd55). */
enum {
    RUN_START_INIT_BATTLE_SCENE = 0,
    RUN_TRY_SHOW_COMM_ERROR_AND_SET_STATE = 4,
    RUN_CB803CCD6_EMPTY_HANDLER_803CD54 = 8,
};

static void update_battle_scene(void) {
    u8 *context = byte_2009790;
    u8 state = *context;

    /* The scene state is a byte offset into the handler table. */
    switch (state) {
    case RUN_START_INIT_BATTLE_SCENE:
        init_battle_scene_start_initBattleScene(context);
        break;
    case RUN_TRY_SHOW_COMM_ERROR_AND_SET_STATE:
        try_show_comm_error_and_set_state(context);
        break;
    case RUN_CB803CCD6_EMPTY_HANDLER_803CD54:
        noop_803CD54();
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf003b5f0) */
        break;
    }
}

Next cb_803CCD6(void) {
    update_battle_scene();
    RETURN_TO_CALLER();
}

/* ── start_initBattleScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_start_initBattleScene(void) {
    hide_chatbox_visible();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_start_initBattleScene(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_start_initBattleScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_start_initBattleScene(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_start_initBattleScene(void) {
    clear_render_mosaic_size();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_start_initBattleScene(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_start_initBattleScene(void) {
    init_battle_fade_gfx_state();
}

void clear_vram_and_tilemap(void);
/* generated wrapper: clearVramAndTilemap calls its typed function clear_vram_and_tilemap directly (C values, no guest registers) */
static inline void call_clearVramAndTilemap(void) {
    clear_vram_and_tilemap();
}

SoundQueueFlags set_bg_music(u32 indicator, u32 request_arg);
/* generated wrapper: music_80005F2 calls its typed function set_bg_music directly (C values, no guest registers) */
static inline void call_music_80005F2_start_initBattleScene(u32 indicator, u32 request_arg) {
    set_bg_music(indicator, request_arg);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_start_initBattleScene(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

enum {
    BATTLE_OVERLAY_PALETTE_start_initBattleScene = 0x16,
    BATTLE_LCD_CONTROL_start_initBattleScene = 0x1F40,
    BATTLE_SCENE_BGM = 0x63,
    /* The original passes a value left over from the setup steps; 0 stands in for it
     * here, and it is not confirmed that the music request ignores it. */
    BGM_REQUEST_ARG = 0,
    BATTLE_FADE_IN_TYPE = 8,
    BATTLE_FADE_IN_STEP = 8,
    SCENE_STATE_AFTER_INIT = 4
};

/* Prepare the battle display, start the music and fade, then advance the scene. */
void init_battle_scene_start_initBattleScene(u8 *scene) {
    call_chatbox_8040818_start_initBattleScene();
    call_toolkit_applyOverlayPalette_80015FC_start_initBattleScene(BATTLE_OVERLAY_PALETTE_start_initBattleScene);
    call_SetRenderInfoLCDControl_start_initBattleScene(BATTLE_LCD_CONTROL_start_initBattleScene);
    call_renderInfo_8001788_start_initBattleScene();
    call_renderInfo_80017A0_start_initBattleScene();

    call_resetAllGraphicsState_8005F40_start_initBattleScene();
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
    call_sprite_initBattleFadeGfxState_80027C4_start_initBattleScene();
    call_clearVramAndTilemap();

    call_music_80005F2_start_initBattleScene(BATTLE_SCENE_BGM, BGM_REQUEST_ARG);
    call_SetScreenFade_start_initBattleScene(BATTLE_FADE_IN_TYPE, BATTLE_FADE_IN_STEP);
    *scene = SCENE_STATE_AFTER_INIT;
}

Next start_initBattleScene(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    init_battle_scene_start_initBattleScene(G(u8, saved5));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── tryShowCommErrorAndSetState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void run_comm_error_script(u32 script_index);
/* generated wrapper: RunTextScriptCommError_803CD64 calls its typed function run_comm_error_script directly (C values, no guest registers) */
static inline void call_RunTextScriptCommError_803CD64(u32 script_index) {
    run_comm_error_script(script_index);
}

enum {
    COMM_ERROR_MESSAGE_SCRIPT = 0xA, /* script in the comm error text archive */
    STATE_COMM_ERROR_SHOWN = 8       /* caller's state once the message has been started */
};

/* Once no screen fade is running, show the communication error message and advance the caller's state. */
void try_show_comm_error_and_set_state(u8 *state) {
    if (call_IsScreenFadeActive()) {
        return;
    }

    call_RunTextScriptCommError_803CD64(COMM_ERROR_MESSAGE_SCRIPT);
    *state = STATE_COMM_ERROR_SHOWN;
}

Next tryShowCommErrorAndSetState(void) {
    u32 state = R5;
    u32 returnAddress = LR;
    try_show_comm_error_and_set_state(G(u8, state));
    R5 = state;
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── cb803CCD6_emptyHandler_803CD54 ── */
/* Empty stub. All saved registers are restored unchanged. */
void noop_803CD54(void) {
}

Next cb803CCD6_emptyHandler_803CD54(void) {
    noop_803CD54();
    RETURN_TO_CALLER();
}

/* ── clearVramAndTilemap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_clearVramAndTilemap(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_clearVramAndTilemap(void) {
    zero_fill_bg_tile_id_blocks();
}

void clear_vram_and_tilemap(void) {
    call_zeroFillVRAM_clearVramAndTilemap();
    call_ZeroFillGFX30025c0_clearVramAndTilemap();
}

Next clearVramAndTilemap(void) {
    clear_vram_and_tilemap();
    RETURN_TO_CALLER();
}

/* ── RunTextScriptCommError_803CD64 ── */

/* Run the selected communication error message in the chatbox. */
void run_comm_error_script(u32 script_index) {
    chatbox_runScript_impl(TextScriptCommError873B9E0, script_index);
}

Next RunTextScriptCommError_803CD64(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_comm_error_script(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
