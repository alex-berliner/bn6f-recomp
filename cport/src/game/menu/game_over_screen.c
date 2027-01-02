/*
 * menu/game_over_screen.c
 * The game over screen and the return to the title.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_resetS200F348StateAndDispatch_803FB28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_803FB28(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    /* main jumptable entry that dispatches to cb_dispatchS200F348State_803FB3C */
    MAIN_JUMPTABLE_S200F348_DISPATCH = 0x14
};

/* Clear the state buffer at eS200F348, then set the main jumptable index so
 * the game dispatches to cb_dispatchS200F348State_803FB3C. */
void trigger_s200f348_state(void) {
    call_ZeroFillByWord_sub_803FB28(A_eS200F348, sizeof(eS200F348));
    *eToolkit.MainJumptableIndexPtr = MAIN_JUMPTABLE_S200F348_DISPATCH;
}

/* battle_resetS200F348StateAndDispatch_803FB28: no register results. */
Next battle_resetS200F348StateAndDispatch_803FB28(void) {
    trigger_s200f348_state();
    RETURN_TO_CALLER();
}

/* ── cb_dispatchS200F348State_803FB3C ── */
void game_over_setup(S200F348 *scene);
void play_game_over(S200F348 *self, u32 music_context);
void maybe_reset_start_screen(void);
void apply_vram_offset(void);

/* States of the game over scene. */
enum { GAME_OVER_SETUP = 0, GAME_OVER_PLAY = 4, GAME_OVER_UPDATE = 8 };

/* Run the game over scene's current state, then apply the scroll offsets. */
static void dispatch_s200f348(void) {
    switch (eS200F348.State) {
    case GAME_OVER_SETUP:
        game_over_setup(&eS200F348);
        break;
    case GAME_OVER_PLAY:
        play_game_over(&eS200F348, 0);
        break;
    case GAME_OVER_UPDATE:
        maybe_reset_start_screen();
        break;
    default: /* past the table: never stored */
        break;
    }
    apply_vram_offset();
}

/* cb_dispatchS200F348State_803FB3C(); r4-r7 are preserved */
Next cb_dispatchS200F348State_803FB3C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_s200f348();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── scene_gameOverSetup_803FB64 ── */
u32 hide_chatbox_visible(void);
u32 apply_overlay_palette(u32 entry_index);
void copy_tile_data(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void reset_frame_render_info(void);
void clear_render_mosaic_size(void);
void run_shutdown_decomp_job(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* Constants for the game-over sequence. */
enum {
    GAME_OVER_PALETTE_SLOT = 0xF,                      /* overlay palette slot used by the game-over screen */
    GAME_OVER_LCD_CONTROL = 0x1F40,                    /* DISPCNT: BG0-3 and OBJ enabled, 1D object mapping */
    GAME_OVER_FADE_ID_scene_gameOverSetup_803FB64 = 8, /* fade-to-black entry of the screen fade table */
    GAME_OVER_FADE_TIMER = 0x20,                       /* timer value of the fade */
    STATE_PLAY_GAME_OVER = 4,                          /* scene state that plays the game over */
    GAME_OVER_COUNTDOWN_FRAMES = 0xB4,                 /* 180 frames, about 3 seconds */
};

/* Trigger the game-over sequence: hide the chatbox, reset rendering, fade to black, then mark the
 * scene as game-over and start the countdown timer. */
void game_over_setup(S200F348 *scene) {
    hide_chatbox_visible();
    apply_overlay_palette(GAME_OVER_PALETTE_SLOT);
    copy_tile_data();
    set_render_info_lcd_control_SetRenderInfoLCDControl(GAME_OVER_LCD_CONTROL);
    reset_frame_render_info();
    clear_render_mosaic_size();
    run_shutdown_decomp_job();
    /* The zeros are pass-through values of the fade's result, which is not used here */
    set_screen_fade(GAME_OVER_FADE_ID_scene_gameOverSetup_803FB64, GAME_OVER_FADE_TIMER, 0);

    /* Mark this scene as "game over" */
    scene->State = STATE_PLAY_GAME_OVER;
    /* Start the post-game-over countdown */
    scene->DownCounter = GAME_OVER_COUNTDOWN_FRAMES;
}

Next scene_gameOverSetup_803FB64(void) {
    u32 scene_addr = R5;
    game_over_setup(G(S200F348, scene_addr));
    R5 = scene_addr;
    RETURN_TO_CALLER();
}

/* ── playGameOver_803FB9C ── */
/*
 * playGameOver_803FB9C: per-frame update of the game-over sequence state.
 * Each call decrements the state's DownCounter:
 *   - when it reaches 0, start the screen fade and switch the state's Index
 *     to the next cutscene step;
 *   - when it reaches GAME_OVER_JINGLE_COUNTDOWN, play the game-over jingle.
 */

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);

enum {
    GAME_OVER_FADE_ID = 0xC,           /* fade slot id for the game-over fade */
    GAME_OVER_FADE_SPEED = 8,          /* fade speed for the game-over fade */
    GAME_OVER_NEXT_STATE = 8,          /* sequence Index of the next cutscene step */
    GAME_OVER_JINGLE_COUNTDOWN = 0xAF, /* DownCounter value at which the jingle starts */
};

/* Switch the background music to the given song. */
void play_music(u32 song) {
    play_music_PlayMusic(song, 0, 0, 0, 0);
}

/* music_context is handed on to the music routine. */
void play_game_over(S200F348 *self, u32 music_context) {
    u32 counter = self->DownCounter - 1;
    self->DownCounter = counter;

    if (counter == 0) {
        /* Counter expired: fade the screen out, then advance to the next state. */
        set_screen_fade(GAME_OVER_FADE_ID, GAME_OVER_FADE_SPEED, 0);
        self->State = GAME_OVER_NEXT_STATE;
    } else if (counter == GAME_OVER_JINGLE_COUNTDOWN) {
        /* Point in the countdown where the game-over jingle starts. */
        play_music_PlayMusic(SONG_GAME_OVER, music_context, 0, 0, 0);
    }
}

Next playGameOver_803FB9C(void) {
    play_game_over(G(S200F348, R5), R2);
    RETURN_TO_CALLER();
}

/* ── maybeResetStartScreen_803FBC2 ── */
u32 screen_fade_active_flag(void);
u32 set_busy_flag_byte(u32 *flag_address);
void startScreen_clear_and_reset_index(void);
void clear_word_200AD04(void);
void init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);

enum {
    /* Start-screen LCD control value, written to the render info by the reset. */
    START_SCREEN_LCD_CONTROL = 0x40,
    /* Active flag of the screen fade slot while the fade is still running. */
    SCREEN_FADE_RUNNING_maybeResetStartScreen_803FBC2 = 1
};

/* True while a screen fade is still running. */
bool screen_fade_active(void) {
    return screen_fade_active_flag() == SCREEN_FADE_RUNNING_maybeResetStartScreen_803FBC2;
}

/* Set the byte at byte_20081B0 to 0x80. */
void call_sub_8006910(void) {
    u32 flag_address = 0;

    set_busy_flag_byte(&flag_address);
}

/* Zero the word at 0x200AD04. */
void call_clear_e200AD04(void) {
    clear_word_200AD04();
}

/* Write the LCD control value into the current frame's render info. */
void set_render_info_lcd_control(u16 val) {
    set_render_info_lcd_control_SetRenderInfoLCDControl(val);
}

/* If a screen fade is in progress, do nothing. Otherwise run the start-screen reset
 * sequence (subsystem reinit, clear start-screen control, init animation control)
 * and set the LCD control to START_SCREEN_LCD_CONTROL. */
void maybe_reset_start_screen(void) {
    if (screen_fade_active()) {
        return;
    }
    call_sub_8006910();
    startScreen_clear_and_reset_index();
    call_clear_e200AD04();
    init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2();
    set_render_info_lcd_control(START_SCREEN_LCD_CONTROL);
}

/* maybeResetStartScreen_803FBC2: THUMB, 0803FBC2 */
Next maybeResetStartScreen_803FBC2(void) {
    maybe_reset_start_screen();
    RETURN_TO_CALLER();
}

/* ── req_runShutdownDecompJob ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EnqueuedTask enqueue_task_req_enqueueTask(u32 arg0, u32 arg1, u32 type, u32 packedParam);
/* generated wrapper: req_enqueueTask calls its typed function enqueue_task_req_enqueueTask directly (C values, no guest registers) */
static inline void call_req_enqueueTask(u32 arg0, u32 arg1, u32 type, u32 packedParam) {
    enqueue_task_req_enqueueTask(arg0, arg1, type, packedParam);
}

enum {
    SHUTDOWN_TASK_TYPE = 1,
    /* DMA control word: enabled, every HBlank, repeating, fixed destination, 16-bit units */
    SCROLL_DMA_CONTROL = 0xA2400000,
    DECOMP_BUFFER_CLEAR_BYTES = 0x140
};

/* Start the shutdown decompression job: queue the task that feeds the decompression buffer
 * to the BG1 X scroll register, then zero the buffer's first 0x140 bytes, word by word. */
void run_shutdown_decomp_job(void) {
    /* the wrapper ignores its last four arguments */
    call_req_enqueueTask(A_eDecompBuffer2013A00, (uintptr_t)&REG_BG1HOFS, SHUTDOWN_TASK_TYPE, SCROLL_DMA_CONTROL);

    u32 *words = (u32 *)eDecompBuffer2013A00;
    for (u32 i = 0; i < DECOMP_BUFFER_CLEAR_BYTES / sizeof(u32); i++) {
        words[i] = 0;
    }
}

/* req_runShutdownDecompJob: inputs r4 r5 r6 r7 lr, outputs r5 */
Next req_runShutdownDecompJob(void) {
    run_shutdown_decomp_job();
    RETURN_TO_CALLER();
}

/* ── renderInfo_applyScrollDelta_803FC14 ── */

/* Advance the BG1 horizontal scroll by one step and refill the per-scanline
 * scroll values in the decompression buffer. The screen is split into bands:
 * a short first band takes the new BG1 scroll value. Each later band takes the
 * value already in the buffer at its first line, minus that band's speed from
 * byte_803FC50, and uses it for all of its lines. Stops after the last
 * scanline or the last band. */
void apply_vram_offset(void) {
    enum {
        SCROLL_STEP_renderInfo_applyScrollDelta_803FC14 = 4, /* BG1 scroll change per call */
        SCANLINE_COUNT = 160,                                /* buffer entries to fill, one per screen line */
        FIRST_BAND_LINES = 4,
        BAND_LINES = 8,
        LAST_BAND = 20
    };
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 scroll = render_info->BG1ScrollX - SCROLL_STEP_renderInfo_applyScrollDelta_803FC14;
    u32 lines_left = FIRST_BAND_LINES;
    u32 line = 0;
    u32 band = 0;

    render_info->BG1ScrollX = scroll;

    for (;;) {
        do {
            eDecompBuffer2013A00[line] = scroll;
            line++;
            if (line >= SCANLINE_COUNT) {
                return;
            }
            lines_left--;
        } while (lines_left != 0);

        /* Start the next band from its first line's current value. */
        scroll = eDecompBuffer2013A00[line] - byte_803FC50[band];
        lines_left = BAND_LINES;
        band++;
        if (band > LAST_BAND) {
            return;
        }
    }
}

Next renderInfo_applyScrollDelta_803FC14(void) {
    apply_vram_offset();

    RETURN_TO_CALLER();
}

/* ── copyTileData_803FC64 ── */
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
void init_battle_fade_gfx_state(void);
CopyListResult process_copy_list(const CopyListEntry *entry);
void zero_fill_bg_tile_id_blocks(void);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Clear VRAM, work buffers, palettes and render info for a fresh scene. */
void reset_all_graphics_state(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

/* Run the setup step, then wipe the work memory it used. */
void run_setup_step_and_clear_work_area(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

/* Destination tile blocks and sizes (in tiles) of the two background maps. */
enum {
    FIRST_MAP_TILE_BLOCK = 1,
    SECOND_MAP_TILE_BLOCK = 2,
    FIRST_MAP_WIDTH_TILES = 32,
    SECOND_MAP_WIDTH_TILES = 30,
    MAP_HEIGHT_TILES = 20
};

/* One-time graphics setup: restore default graphics state, decompress the
 * shared font/palette data listed in the init table, clear the tile GFX
 * area, then blit the two background tile maps into their VRAM tile blocks. */
void copy_tile_data(void) {
    reset_all_graphics_state();
    run_setup_step_and_clear_work_area();
    init_battle_fade_gfx_state();

    /* The other two arguments only seed the loader's leftover values, which
     * nothing here uses: the init table is not empty. */
    process_copy_list(initRefs803FCA4);
    zero_fill_bg_tile_id_blocks();

    copy_background_tile_block(0, 0, FIRST_MAP_TILE_BLOCK, eTileIds2018A04, FIRST_MAP_WIDTH_TILES, MAP_HEIGHT_TILES);
    copy_background_tile_block(0, 0, SECOND_MAP_TILE_BLOCK, eTileIds2017A04, SECOND_MAP_WIDTH_TILES, MAP_HEIGHT_TILES);
}

/* copyTileData_803FC64: no arguments; r5 to r7 are preserved. */
Next copyTileData_803FC64(void) {
    u32 saved_r5 = R5;
    copy_tile_data();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── clearChatboxAndEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearChatboxAndEvent(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38(u32 mask) {
    clear_eflags_bits(mask);
}

/* Size in bytes of the chatbox buffer to zero (word-aligned). Stored as a literal in the original. */
#define CHATBOX_BUFFER_BYTES 0x230

/* Argument passed to chatbox_clear_eFlags2009F38 to clear the chatbox event. */
#define CHATBOX_CLEAR_EVENT_ID 0xC8

/* Zero the chatbox buffer of the toolkit, then clear the chatbox event. */
void clear_chatbox_and_event(void) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    call_ZeroFillByWord_clearChatboxAndEvent((uintptr_t)chatbox, CHATBOX_BUFFER_BYTES);
    call_chatbox_clear_eFlags2009F38(CHATBOX_CLEAR_EVENT_ID);
}

/* clearChatboxAndEvent(r10 = toolkit) -> nothing */
Next clearChatboxAndEvent(void) {
    clear_chatbox_and_event();
    RETURN_TO_CALLER();
}
