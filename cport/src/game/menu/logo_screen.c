/*
 * menu/logo_screen.c
 * Shows the company logo and the licence text at power-on.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── logoScreen_init_803D1A8 ── */
/* logoScreen_init_803D1A8: 0803D1A8-0803D1CA THUMB, bn6f asm03_1_1.s:9946 Entry
 * logoScreen_init_803D1A8 starts the logo screen with state 1. Entry call_803D1AC starts it with state
 * 0. Both share this body. Records the new logo state, then asks the main loop to switch to the logo
 * dispatcher (main state 0x10). */

void zero_fill_by_word(u32 dest, u32 size);

#define MAIN_STATE_LOGO_DISPATCH 0x10

LogoInitResult logo_screen_begin(u8 state) {
    /* Clear the logo screen state block. */
    zero_fill_by_word(A_eLogoScreenState, sizeof eLogoScreenState);

    /* Store the requested state into the cleared block. */
    eLogoScreenState.AltFadeFlag = state;

    /* Ask the main loop to switch to the logo dispatcher. */
    u8 *main_jumptable_index = eToolkit.MainJumptableIndexPtr;
    *main_jumptable_index = MAIN_STATE_LOGO_DISPATCH;

    LogoInitResult result = {MAIN_STATE_LOGO_DISPATCH, (uintptr_t)main_jumptable_index};
    return result;
}

Next logoScreen_init_803D1A8(void) {
    logo_screen_begin(1);
    RETURN_TO_CALLER();
}

Next call_803D1AC(void) {
    LogoInitResult result = logo_screen_begin(0);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── logoScreen_dispatch_803D1CA ── */
void animate_press_start_startScreen_AnimatePressStart_803E938(u32 screen);
void logoScreen_init(LogoScreenState *state);
void setup_logo_fade_wait(LogoScreenState *state);
void logo_fade_tick(LogoScreenState *state);
void logo_screen_update(LogoScreenState *self);
void logoScreen_finish(void);

/* logoScreen_dispatch_803D1CA: 0803D1CA-0803D1FC THUMB, bn6f asm03_1_1.s:9662
 *
 * Runs the current logo-screen state handler, chosen by the state's index
 * byte, then runs the press-start animation step.
 */

/* The state index is the byte offset of the handler in the game's table of 32-bit entries. */
enum {
    LOGO_STATE_INIT = 0x0,
    LOGO_STATE_SETUP_FADE_WAIT = 0x4,
    LOGO_STATE_FADE_TICK = 0x8,
    LOGO_STATE_HANDLE_FADE_logoScreen_dispatch_803D1CA = 0xC,
    LOGO_STATE_FINISH = 0x10
};

static void logoScreen_dispatch(void) {
    switch (eLogoScreenState.StateIndex) {
    case LOGO_STATE_INIT:
        logoScreen_init(&eLogoScreenState);
        break;
    case LOGO_STATE_SETUP_FADE_WAIT:
        setup_logo_fade_wait(&eLogoScreenState);
        break;
    case LOGO_STATE_FADE_TICK:
        logo_fade_tick(&eLogoScreenState);
        break;
    case LOGO_STATE_HANDLE_FADE_logoScreen_dispatch_803D1CA:
        logo_screen_update(&eLogoScreenState);
        break;
    case LOGO_STATE_FINISH:
        logoScreen_finish();
        break;
    default:
        break; /* past the end of the table: never a valid state */
    }

    /* Blink the "PRESS START" prompt. */
    animate_press_start_startScreen_AnimatePressStart_803E938(A_eLogoScreenState);
}

Next logoScreen_dispatch_803D1CA(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R4 = A_eStartScreenAnimationControl200B1A0;
    R5 = A_eLogoScreenState;
    logoScreen_dispatch();
    /* The original saves and restores these around the whole dispatch. */
    (R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7);
    RETURN_TO_CALLER();
}

/* ── logoScreen_init_803D1FC ── */
u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_sub_80015FC(u32 arg) {
    apply_overlay_palette(arg);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl(u16 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void reset_frame_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function reset_frame_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788(void) {
    reset_frame_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade(s32 fade_mode, s32 level) {
    set_screen_fade(fade_mode, level, 0);
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40(u32 fade_mode) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sub_80027C4(void) {
    init_battle_fade_gfx_state();
}

u32 draw_logo_screen(void);
/* generated wrapper: logoScreen_loadLogoTiles_803D2B8 calls its typed function draw_logo_screen directly (C values, no guest registers) */
static inline void call_logoScreen_loadLogoTiles_803D2B8(void) {
    draw_logo_screen();
}

SoundQueueFlags set_bg_music(u32 indicator, u32 request_arg);
/* generated wrapper: music_80005F2 calls its typed function set_bg_music directly (C values, no guest registers) */
static inline void call_music_80005F2(u8 bg_music_indicator) {
    set_bg_music(bg_music_indicator, 0);
}

enum {
    LOGO_OVERLAY_PALETTE_ENTRY = 0xE,
    LOGO_FADE_MODE = 0xC,
    LOGO_ALT_FADE_MODE = 4,
    LOGO_LCD_CONTROL = 0x40,
    LOGO_ALT_LCD_CONTROL = 0xC0,
    LOGO_FADE_STEP = 0xFF,
    LOGO_BGM_ID = 0x63,
    LOGO_STATE_AFTER_INIT = 4
};

/* Initialise the logo/title screen: configure LCD control, fade in, reset graphics, load logo tiles,
 * start BGM, and advance the state machine. */
void logoScreen_init(LogoScreenState *state) {
    call_sub_80015FC(LOGO_OVERLAY_PALETTE_ENTRY);

    /* the alternate-fade flag selects both the fade mode and the LCD bits */
    bool use_alt_fade = state->AltFadeFlag != 0;
    u32 fade_mode = use_alt_fade ? LOGO_ALT_FADE_MODE : LOGO_FADE_MODE;
    u16 lcd_control = use_alt_fade ? LOGO_ALT_LCD_CONTROL : LOGO_LCD_CONTROL;

    call_SetRenderInfoLCDControl(lcd_control);
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    call_SetScreenFade(fade_mode, LOGO_FADE_STEP);
    call_resetAllGraphicsState_8005F40(fade_mode);
    call_runSetupStepAndClearWorkArea_8005F6C();
    call_sub_80027C4();
    call_logoScreen_loadLogoTiles_803D2B8();

    call_music_80005F2(LOGO_BGM_ID);

    /* advance so logoScreen_dispatch_803D1CA runs the next step */
    state->StateIndex = LOGO_STATE_AFTER_INIT;
}

Next logoScreen_init_803D1FC(void) {
    logoScreen_init(G(LogoScreenState, R5));
    RETURN_TO_CALLER();
}

/* ── logoScreen_setupFadeWait ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_logoScreen_setupFadeWait(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    LOGO_DISPLAY_CONTROL = 0x1F40,
    LOGO_FADE_ID = 8,
    LOGO_FADE_SPEED = 8,
    LOGO_WAIT_FRAMES = 180,
    LOGO_WAIT_TIMER_BYTE = 3,
    LOGO_WAIT_STATE = 8
};

/* Enable the display, start the logo fade and arm the wait timer. */
void setup_logo_fade_wait(LogoScreenState *state) {
    call_SetRenderInfoLCDControl_logoScreen_setupFadeWait(LOGO_DISPLAY_CONTROL);

    u32 fadeId = state->AltFadeFlag != 0 ? 0 : LOGO_FADE_ID;
    /* The fade id is always valid, so the zeros passed for the leftover values are never used. */
    set_screen_fade(fadeId, LOGO_FADE_SPEED, 0);

    state->pad_01[LOGO_WAIT_TIMER_BYTE] = LOGO_WAIT_FRAMES;
    state->StateIndex = LOGO_WAIT_STATE;
}

Next logoScreen_setupFadeWait(void) {
    setup_logo_fade_wait(G(LogoScreenState, R5));
    RETURN_TO_CALLER();
}

/* ── tickLogoScreenFade_803D274 ── */
u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    LOGO_NEXT_FADE_ID = 0xC,     /* fade started when the countdown expires */
    LOGO_NEXT_FADE_TIMER = 0x10, /* timer value of that fade */
    LOGO_STATE_HANDLE_FADE = 0xC /* logo screen dispatch index of the fade handler */
};

/*
 * Tick the logo screen's fade countdown.
 *
 * Nothing happens while the screen fade is still running.  Once it has
 * finished, the countdown is decremented; when it expires, the next fade is
 * started and the logo screen moves on to its fade handler.
 */
void logo_fade_tick(LogoScreenState *state) {
    if (screen_fade_active_flag() == 1) {
        return;
    }

    /* The countdown lies in a gap of LogoScreenState. */
    Rec_logo_fade_tick_state *countdown = (Rec_logo_fade_tick_state *)state;
    s32 remaining = countdown->unk_04 - 1;
    countdown->unk_04 = remaining;
    if (remaining > 0) {
        return;
    }

    /* The fade id is valid, so the pass-through values are never used. */
    set_screen_fade(LOGO_NEXT_FADE_ID, LOGO_NEXT_FADE_TIMER, 0);
    state->StateIndex = LOGO_STATE_HANDLE_FADE;
}

/* tickLogoScreenFade_803D274(r5 = LogoScreenState*) */
Next tickLogoScreenFade_803D274(void) {
    logo_fade_tick(G(LogoScreenState, R5));
    RETURN_TO_CALLER();
}

/* ── logoScreen_handleFade_803D298 ── */
/* Logo state index that queues logoScreen_finish. */
enum { LOGO_STATE_QUEUE_FINISH = 0x10 };

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline u32 call_is_screen_fade_active_sub_803D298(bool *fade_active) {
    u32 result = screen_fade_active_flag();
    *fade_active = ((u32)result == (u32)1);
    return result;
}

/* Skip the logo-finish trigger while a screen fade is running. Otherwise set the logo state index to
 * LOGO_STATE_QUEUE_FINISH, which queues logoScreen_finish. */
void logo_screen_update(LogoScreenState *self) {
    bool fade_active;
    call_is_screen_fade_active_sub_803D298(&fade_active);
    if (fade_active) {
        return;
    }
    self->StateIndex = LOGO_STATE_QUEUE_FINISH;
}

/* Logo screen step: passes the logo screen state object to logo_screen_update. */
Next logoScreen_handleFade_803D298(void) {
    logo_screen_update(G(LogoScreenState, R5));
    RETURN_TO_CALLER();
}

/* ── logoScreen_finish_803D2A6 ── */
/* LCD control value that restores normal rendering after the logo screen. */
enum { LCD_CONTROL_NORMAL_MODE = 0x40 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_logoScreen_finish_803D2A6(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void startScreen_clear_and_reset_index(void);
/* generated wrapper: startScreen_init_802F530 calls its typed function startScreen_clear_and_reset_index directly (C values, no guest registers) */
static inline void call_startScreen_init_802F530(void) {
    startScreen_clear_and_reset_index();
}

/* Set the LCD control to normal rendering, then reset the start-screen state.
 * Called as the last step of the logo screen. */
void logoScreen_finish(void) {
    call_SetRenderInfoLCDControl_logoScreen_finish_803D2A6(LCD_CONTROL_NORMAL_MODE);
    call_startScreen_init_802F530();
}

/* logoScreen_finish_803D2A6: inputs r10, lr; no outputs. */
Next logoScreen_finish_803D2A6(void) {
    logoScreen_finish();
    RETURN_TO_CALLER();
}

/* ── logoScreen_loadLogoTiles_803D2B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_logoScreen_loadLogoTiles_803D2B8(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    TILEMAP_HEADER_BYTES = 4,

    CAPCOM_LOGO_TILE_BLOCK = 1,
    CAPCOM_LOGO_WIDTH = 32,
    CAPCOM_LOGO_HEIGHT = 20,

    LICENSE_TILE_BLOCK = 2,
    LICENSE_COLUMN = 8,
    LICENSE_ROW = 17,
    LICENSE_WIDTH = 14,
    LICENSE_HEIGHT = 1
};

/* Load the Capcom logo and license message graphics and place both tilemaps.
 * Returns the offset of the last tile cell written for the license message. */
u32 draw_logo_screen(void) {
    call_zeroFillVRAM_logoScreen_loadLogoTiles_803D2B8();
    call_ZeroFillGFX30025c0();
    /* Load tilesets, palettes and the logo tilemap; the carried values are unused here. */
    process_copy_list(initRefs803D2F0);

    /* Draw the Capcom logo, skipping the tilemap header. */
    copy_background_tile_block(0, 0, CAPCOM_LOGO_TILE_BLOCK, (u16 *)((u8 *)eDecompBuffer2013A00 + TILEMAP_HEADER_BYTES),
                               CAPCOM_LOGO_WIDTH, CAPCOM_LOGO_HEIGHT);

    /* Draw the license message below the logo. */
    CopyTilesResult license =
        copy_background_tile_block(LICENSE_COLUMN, LICENSE_ROW, LICENSE_TILE_BLOCK, CapcomLogoLicenseTilemap_86C41B4,
                                   LICENSE_WIDTH, LICENSE_HEIGHT);
    return license.offset;
}

Next logoScreen_loadLogoTiles_803D2B8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = draw_logo_screen();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
