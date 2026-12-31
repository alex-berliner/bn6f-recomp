/*
 * asm03_1_1.c: readable functions of bn6f asm03_1_1.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_80385F0_clearByte2011E40AndSetMainIndexC_80385F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_80385F0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    SCRATCH_BUFFER_SIZE = 0x10,
    SCENE_RESET_MAIN_INDEX = 0x0C /* main jumptable index selected after the scratch buffer is cleared */
};

/* Zero the 16-byte scratch buffer at byte_2011E40, then set the main
 * jumptable index (via the toolkit). */
void reset_scratch_and_set_main_state(void) {
    call_ZeroFillByWord_sub_80385F0(A_byte_2011E40, SCRATCH_BUFFER_SIZE);
    *eToolkit.MainJumptableIndexPtr = SCENE_RESET_MAIN_INDEX;
}

/* sub_80385F0_clearByte2011E40AndSetMainIndexC_80385F0: takes no arguments and returns nothing. */
Next sub_80385F0_clearByte2011E40AndSetMainIndexC_80385F0(void) {
    reset_scratch_and_set_main_state();
    RETURN_TO_CALLER();
}

/* ── battle_runState ── */
/* battle_runState: 08038606-08038630 THUMB, bn6f asm03_1_1.s:25
 *
 * The battle state byte at byte_2011E40 is a byte offset (0, 4, 8, 12) into the
 * handler table at off_8038620. Call the selected handler and return to our caller.
 */

/* register form: the handler expects r0 = its address, r1 = the state offset and
 * r5 = byte_2011E40, exactly as the original dispatch leaves them. The original's
 * pop {r4-r7,pc} restores r4-r7 from the entry state and returns through the
 * caller's saved lr, so this helper restores r4-r7 and lr the same way. */
static void call_battle_handler(u32 handler_addr, u32 state_offset, u32 caller_lr) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R1 = state_offset;
    R5 = A_byte_2011E40;
    GUEST_CALL_ADDR(handler_addr);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = caller_lr;
}

/* Look up the handler for the current battle state and run it. */
static void run_battle_state(u32 caller_lr) {
    u32 state_offset = byte_2011E40;
    u32 handler_addr = off_8038620[state_offset / sizeof(*off_8038620)];
    call_battle_handler(handler_addr, state_offset, caller_lr);
}

Next battle_runState(void) {
    run_battle_state(LR);
    RETURN_TO_CALLER();
}

/* ── init_battleScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_battleScene(void) {
    hide_chatbox_visible();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_init_battleScene(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_battleScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_init_battleScene(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_init_battleScene(void) {
    clear_render_mosaic_size();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_init_battleScene(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_init_battleScene(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_init_battleScene(void) {
    init_battle_fade_gfx_state();
}

void init_graphics(void);

SoundQueueFlags set_bg_music(u32 indicator, u32 request_arg);
/* generated wrapper: music_80005F2 calls its typed function set_bg_music directly (C values, no guest registers) */
static inline void call_music_80005F2_init_battleScene(u32 indicator, u32 request_arg) {
    set_bg_music(indicator, request_arg);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    BATTLE_OVERLAY_PALETTE = 0xD, /* overlay palette entry used by the battle scene */
    BATTLE_LCD_CONTROL = 0x1340,  /* display control value for the battle scene */
    BATTLE_SCENE_MUSIC = 0x63,    /* music indicator requested when the scene starts */
    BATTLE_SCENE_FADE_TYPE = 8,   /* screen fade that opens the scene */
    BATTLE_SCENE_FADE_STEP = 8,   /* step value of that fade */
    BATTLE_SCENE_STATE_READY = 4  /* scene state once setup is finished */
};

/* First half of the battle scene setup: chatbox, palette, LCD, render and graphics state. */
static void init_battle_scene_graphics(void) {
    call_chatbox_8040818_init_battleScene();
    call_toolkit_applyOverlayPalette_80015FC_init_battleScene(BATTLE_OVERLAY_PALETTE);
    call_SetRenderInfoLCDControl_init_battleScene(BATTLE_LCD_CONTROL);
    call_renderInfo_8001788_init_battleScene();
    call_renderInfo_80017A0_init_battleScene();
    call_resetAllGraphicsState_8005F40_init_battleScene();
    call_runSetupStepAndClearWorkArea_8005F6C_init_battleScene();
    call_sprite_initBattleFadeGfxState_80027C4_init_battleScene();
    init_graphics();
}

/* Second half: starts the music and the screen fade, then marks the scene ready.
 * The music request takes a value that the graphics loading leaves behind. */
static void start_battle_scene_music_and_fade(u32 music_request_arg, SubMenu *scene_state) {
    call_music_80005F2_init_battleScene(BATTLE_SCENE_MUSIC, music_request_arg);

    /* the last three arguments only feed result fields, which are not used here */
    set_screen_fade(BATTLE_SCENE_FADE_TYPE, BATTLE_SCENE_FADE_STEP, 0);

    scene_state->idx_00 = BATTLE_SCENE_STATE_READY;
}

Next init_battleScene(void) {
    init_battle_scene_graphics();
    /* two stages: the music request argument is only known after the graphics are loaded */
    start_battle_scene_music_and_fade(R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_fadeDoneStartWaitTimer_8038674 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    bool z;
} call_IsScreenFadeActive_result_battle_fadeDoneStartWaitTimer_8038674;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_battle_fadeDoneStartWaitTimer_8038674
call_IsScreenFadeActive_battle_fadeDoneStartWaitTimer_8038674(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_battle_fadeDoneStartWaitTimer_8038674){result, (u32)result == (u32)1};
}

enum {
    FADE_DONE_WAIT_FRAMES = 180, /* length of the wait that follows the fade */
    STATE_FADE_DONE_WAIT = 8     /* battle state that runs the wait */
};

/* Once the screen fade has finished, arm the battle object's wait timer and
 * switch it to the waiting state. While the fade is still running, nothing is
 * written. */
static void fade_done_start_wait_timer(Rec_fade_done_start_wait_timer_battle_obj *battle_obj) {
    call_IsScreenFadeActive_result_battle_fadeDoneStartWaitTimer_8038674 fade =
        call_IsScreenFadeActive_battle_fadeDoneStartWaitTimer_8038674();

    /* Z is set while the fade is still active. */
    if (fade.z) {
        return;
    }

    battle_obj->unk_04 = FADE_DONE_WAIT_FRAMES;
    battle_obj->unk_00 = STATE_FADE_DONE_WAIT;
}

Next battle_fadeDoneStartWaitTimer_8038674(void) {
    fade_done_start_wait_timer(G(Rec_fade_done_start_wait_timer_battle_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitTimerThenAdvanceState ── */
/* battle_waitTimerThenAdvanceState (0803868C): count down the state timer (halfword at +4).
 * When it is already 0 and A, B or Start is pressed, fade the screen out and move the
 * state byte on. */

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    WAIT_ADVANCE_KEYS = 0x0B, /* A | B | Start */
    ADVANCE_FADE_ID = 0x0C,   /* screen fade started when a key is pressed */
    ADVANCE_FADE_TIMER = 8,   /* timer argument of that fade */
    STATE_AFTER_WAIT = 0x0C   /* caller's state once the wait is over */
};

static void wait_timer_then_advance(Rec_wait_timer_then_advance_state *state) {
    u16 timer = state->unk_04;

    /* Timer still running: count it down. */
    if (timer != 0) {
        state->unk_04 = timer - 1;
        return;
    }

    /* Timer expired: wait for one of the advance keys. */
    if ((eToolkit.JoypadPtr->Pressed & WAIT_ADVANCE_KEYS) == 0) {
        return;
    }

    /* The fade id is a real one, so the last three arguments (values only handed back
     * or replaced by the fade) do not matter here. */
    set_screen_fade(ADVANCE_FADE_ID, ADVANCE_FADE_TIMER, 0);

    /* The state byte is the first byte of the record, which the header leaves as padding. */
    *(u8 *)state = STATE_AFTER_WAIT;
}

Next battle_waitTimerThenAdvanceState(void) {
    wait_timer_then_advance(G(Rec_wait_timer_then_advance_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setLcdControl40WhenFadeDone_80386B2 ── */
u32 screen_fade_active_flag(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
LogoInitResult logo_screen_begin(u8 state);

enum { SCREEN_FADE_RUNNING_sub_80386B2 = 1, LCD_CONTROL_OBJ_1D_MAPPING_sub_80386B2 = 0x40 };

/* Once the screen fade is no longer running, set the LCD control value and
 * begin the logo screen from its first state. */
static void update_display_after_fade(void) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING_sub_80386B2) {
        set_render_info_lcd_control_SetRenderInfoLCDControl(LCD_CONTROL_OBJ_1D_MAPPING_sub_80386B2);
        logo_screen_begin(0);
    }
}

/* battle_setLcdControl40WhenFadeDone_80386B2() */
Next battle_setLcdControl40WhenFadeDone_80386B2(void) {
    update_display_after_fade();
    RETURN_TO_CALLER();
}

/* ── initGfx_80386CC ── */
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_bg_tile_id_blocks(void);
CopyListResult process_copy_list(u32 entry);

/* Clears VRAM and the BG tile ID blocks, then loads the graphics listed in the
 * init reference table (initRefs_80386E4). */
void init_graphics(void) {
    zero_fill_vram_zeroFillVRAM();
    zero_fill_bg_tile_id_blocks();

    /* The table starts with its null terminator, so no entry is loaded. The
     * other two arguments only pass through to the unused result. */
    process_copy_list(A_initRefs_80386E4);
}

/* initGfx_80386CC: no arguments and no computed results; the output registers
 * are left as the callees leave them. */
Next initGfx_80386CC(void) {
    init_graphics();
    RETURN_TO_CALLER();
}

/* ── title_checkIconsAndAdvanceState_8038A9C ── */
TitleScreenIcons count_title_screen_icons(void);
void zero_fill_by_word(u32 dest, u32 size);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
LogoInitResult logo_screen_begin(u8 state);

enum {
    TITLE_ICON_ALL_MASK = 0xF6,    /* icon bits that must all be set */
    TITLE_ICON_BUFFER_SIZE = 0x10, /* bytes cleared at byte_2011E40 */
    TITLE_STATE_ALL_ICONS = 0xC,   /* main jumptable state once every icon is earned */
    TITLE_LCD_CONTROL = 0x40       /* LCD control value while icons are missing */
};

/* With every masked title screen icon earned, clear the buffer at byte_2011E40 and move the
 * main jumptable on. Otherwise set the LCD control and begin the logo screen. */
static void check_title_screen_icons(void) {
    u32 earned_icons = count_title_screen_icons().bitmask;

    if ((earned_icons & TITLE_ICON_ALL_MASK) == TITLE_ICON_ALL_MASK) {
        zero_fill_by_word(A_byte_2011E40, TITLE_ICON_BUFFER_SIZE);
        *eToolkit.MainJumptableIndexPtr = TITLE_STATE_ALL_ICONS;
    } else {
        set_render_info_lcd_control_SetRenderInfoLCDControl(TITLE_LCD_CONTROL);
        logo_screen_begin(0); /* the logo screen starts in its first state */
    }
}

/* title_checkIconsAndAdvanceState_8038A9C(r10 = toolkit) */
Next title_checkIconsAndAdvanceState_8038A9C(void) {
    check_title_screen_icons();
    RETURN_TO_CALLER();
}

/* ── cb_8038AD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_callAIDispatch_8046818_result;
/* register form: generated wrapper: battle_callAIDispatch_8046818 has no typed C interface yet */
static inline call_battle_callAIDispatch_8046818_result call_battle_callAIDispatch_8046818(void) {
    GUEST_CALL(battle_callAIDispatch_8046818);
    return (call_battle_callAIDispatch_8046818_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battleObject_updateSpriteGfxForAll_8046854_result;
/* register form: generated wrapper: battleObject_updateSpriteGfxForAll_8046854 has no typed C interface yet */
static inline call_battleObject_updateSpriteGfxForAll_8046854_result call_battleObject_updateSpriteGfxForAll_8046854(
    void) {
    GUEST_CALL(battleObject_updateSpriteGfxForAll_8046854);
    return (call_battleObject_updateSpriteGfxForAll_8046854_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){R0,
                                                             R1,
                                                             R2,
                                                             R3,
                                                             R4,
                                                             R5,
                                                             R6,
                                                             R7,
                                                             R8,
                                                             R9,
                                                             R10,
                                                             R11,
                                                             R12,
                                                             ZERO_FLAG(),
                                                             NEGATIVE_FLAG(),
                                                             CARRY_FLAG(),
                                                             OVERFLOW_FLAG()};
}

/* cb_8038AD0: battle frame update. Runs the scene handler selected by the
 * byte at 0x02011E40, then the four battle update passes in order. */

/* register form: the handler is entered through a code address, so the
 * guest r0/r1/r5 must hold its arguments: r0 = handler, r1 = table index,
 * r5 = address of the scene-index byte. */
static void call_scene_handler(u32 handler_addr, u32 table_index, u32 scene_index_addr) {
    R0 = handler_addr;
    R1 = table_index;
    R5 = scene_index_addr;
    GUEST_CALL_ADDR(handler_addr);
}

/* Looks up the scene handler from the table indexed by the current scene
 * byte (byte offsets into the table), runs it, then runs the battle updates. */
static void update_battle_frame_cb_8038AD0(void) {
    u32 scene_index = byte_2011E40;
    u32 handler_addr = off_8038AF4[scene_index / sizeof(*off_8038AF4)];

    call_scene_handler(handler_addr, scene_index, A_byte_2011E40);

    call_battle_callAIDispatch_8046818();
    call_battleObject_updateSpriteGfxForAll_8046854();
    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8();
}

Next cb_8038AD0(void) {
    /* The callees overwrite LR, so keep the caller's return address. */
    u32 return_lr = LR;
    update_battle_frame_cb_8038AD0();
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── battle_initReturnSceneGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_battle_initReturnSceneGfx(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_battle_initReturnSceneGfx(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_initReturnSceneGfx(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void reset_frame_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function reset_frame_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_battle_initReturnSceneGfx(void) {
    reset_frame_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_battle_initReturnSceneGfx(void) {
    clear_render_mosaic_size();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_battle_initReturnSceneGfx(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4(void) {
    init_battle_fade_gfx_state();
}

void load_init_graphics_decomp_initGfx_8038F30(void);
/* generated wrapper: decomp_initGfx_8038F30 calls its typed function load_init_graphics_decomp_initGfx_8038F30 directly (C values, no guest registers) */
static inline void call_decomp_initGfx_8038F30(void) {
    load_init_graphics_decomp_initGfx_8038F30();
}

void render_comm_error_text(void);

work_area_init_result do_work_area_init(void);

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_battle_initReturnSceneGfx(void) {
    reset_entity_records();
}

u32 init_ai_chip_queue_list(const AiChipQueueEntry *list, u32 last_data);

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_battle_initReturnSceneGfx(void) {
    hide_chatbox_visible();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* layout as this function uses it: the state byte of the scene being returned to */
typedef struct {
    u8 State;
} ReturnSceneState;

enum {
    RETURN_SCENE_OVERLAY_PALETTE = 0x14,
    RETURN_SCENE_LCD_CONTROL = 0x1F40,
    RETURN_SCENE_FADE_TYPE = 8,
    RETURN_SCENE_FADE_STEP = 8,
    FIRST_FADE_SLOT_OFFSET = 0,
    RETURN_SCENE_STATE_READY = 4
};

/* Rebuild the graphics state when returning to the battle scene: clear VRAM and
 * work areas, set up the renderer and fades, reset the chip and chat state, then
 * mark the return scene as ready. */
static ScreenFadeResult init_return_scene_graphics(ReturnSceneState *scene, const AiChipQueueEntry *chip_queue_list) {
    call_zeroFillVRAM_battle_initReturnSceneGfx();
    call_ZeroFill_byte_3001960();
    call_ZeroFillGFX30025c0_battle_initReturnSceneGfx();

    apply_overlay_palette(RETURN_SCENE_OVERLAY_PALETTE);
    call_SetRenderInfoLCDControl_battle_initReturnSceneGfx(RETURN_SCENE_LCD_CONTROL);
    call_renderInfo_8001788_battle_initReturnSceneGfx();
    call_renderInfo_80017A0_battle_initReturnSceneGfx();

    reset_all_graphics_state_resetAllGraphicsState_8005F40();
    call_runSetupStepAndClearWorkArea_8005F6C_battle_initReturnSceneGfx();
    call_sprite_initBattleFadeGfxState_80027C4();
    call_decomp_initGfx_8038F30();
    render_comm_error_text();
    work_area_init_result work_area = do_work_area_init();
    call_battle_resetEStructRecords_8046664_battle_initReturnSceneGfx();

    u32 last_queue_data = init_ai_chip_queue_list(chip_queue_list, work_area.third);
    call_chatbox_8040818_battle_initReturnSceneGfx();

    ScreenFadeResult fade = set_screen_fade(RETURN_SCENE_FADE_TYPE, RETURN_SCENE_FADE_STEP, FIRST_FADE_SLOT_OFFSET);
    scene->State = RETURN_SCENE_STATE_READY;
    return fade;
}

/* battle_initReturnSceneGfx(r5 = scene state) */
Next battle_initReturnSceneGfx(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    ScreenFadeResult fade = init_return_scene_graphics(G(ReturnSceneState, R5), G(AiChipQueueEntry, A_byte_80386E8));
    R2 = fade.fade_params;
    R4 = entry_r4, R5 = entry_r5;
    R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByR5Byte1_8038B64 ── */
/* the handlers of off_8038B78 (typed functions, called directly) */
void begin_fade_wait_state(Rec_begin_fade_wait_state_obj *obj);
void dispatch_exit_transition_state(Rec_dispatch_exit_transition_state_object *object);
/* Handler table: the state byte at [r5+1] is used directly as a byte offset,
 * so only entries 0 and 4 (the two Thumb code pointers) are valid. */

/* Selectors of off_8038B78 (a byte offset; the ROM words, in order: 0x08038b81, 0x08038b9d). */
enum {
    RUN_BATTLE_ADVANCE_TO_STATE4_WHEN_FADE_DONE_8038B80 = 0,
    RUN_BATTLE_DISPATCH_EXIT_TRANSITION_STATE_8038B9C = 4,
};

/* Pick and run the exit-transition handler for the state byte at state_ptr+1.
 */
static void dispatch_exit_state(Rec_dispatch_exit_state_state_ptr *state_ptr) {
    u32 state_index = state_ptr->unk_01;
    switch (state_index) {
    case RUN_BATTLE_ADVANCE_TO_STATE4_WHEN_FADE_DONE_8038B80:
        begin_fade_wait_state((Rec_begin_fade_wait_state_obj *)state_ptr);
        break;
    case RUN_BATTLE_DISPATCH_EXIT_TRANSITION_STATE_8038B9C:
        dispatch_exit_transition_state((Rec_dispatch_exit_transition_state_object *)state_ptr);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf7cdb500) */
        break;
    }
}

/* battle_dispatchByR5Byte1_8038B64(r5 = state pointer) */
Next battle_dispatchByR5Byte1_8038B64(void) {
    dispatch_exit_state(G(Rec_dispatch_exit_state_state_ptr, R5));
    RETURN_TO_CALLER();
}

/* ── battle_advanceToState4WhenFadeDone_8038B80 ── */
u32 screen_fade_active_flag(void);

enum {
    FADE_STILL_ACTIVE = 1,            /* active flag of the first screen fade slot */
    STATE_AFTER_FADE_sub_8038B80 = 4, /* offset of the second state handler */
    AFTER_FADE_TIMER_FRAMES = 120
};

/* Once the screen fade is no longer running, advance the object to its next state
 * and start that state's 120-frame timer. */
void begin_fade_wait_state(Rec_begin_fade_wait_state_obj *obj) {
    if (screen_fade_active_flag() == FADE_STILL_ACTIVE) {
        return;
    }
    obj->unk_01 = STATE_AFTER_FADE_sub_8038B80;
    obj->unk_02 = 0;
    obj->unk_04 = AFTER_FADE_TIMER_FRAMES;
    obj->unk_06 = 0;
}

Next battle_advanceToState4WhenFadeDone_8038B80(void) {
    begin_fade_wait_state(G(Rec_begin_fade_wait_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchExitTransitionState_8038B9C ── */
/* Calls one guest exit-transition handler by its code address. The call
 * overwrites LR (mov lr, pc), so the adapter restores it afterwards. */
static void call_exit_state_handler(
    u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Runs the exit-transition handler selected by the object's state byte
 * (offset 2). The state byte is used as a raw byte offset into the handler
 * table, as the original does, so states are multiples of 4. */
void dispatch_exit_transition_state(Rec_dispatch_exit_transition_state_object *object) {
    u32 state = object->unk_02;
    u32 handler = off_8038BB0[state / sizeof(*off_8038BB0)];
    call_exit_state_handler(handler);
}

/* battle_dispatchExitTransitionState_8038B9C: r5 = battle object.
 * Returns to the caller; LR is restored to its entry value as the original's
 * push {lr} / pop {pc} would do. */
Next battle_dispatchExitTransitionState_8038B9C(void) {
    u32 return_addr = LR;
    dispatch_exit_transition_state(G(Rec_dispatch_exit_transition_state_object, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_exitTimerThenSetState4_8038BEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_slot_emotion_entries(u32 slot);
/* generated wrapper: battle_initThreeEmotionEntriesByIndex_8038FB4 calls its typed function init_slot_emotion_entries directly (C values, no guest registers) */
static inline void call_sub_8038FB4(u32 slot) {
    init_slot_emotion_entries(slot);
}

enum {
    EXIT_STATE_INIT_EMOTIONS = 4,
    EXIT_TIMER_RELOAD_FRAMES_battle_exitTimerThenSetState4_8038BEC = 10,
    EXIT_EMOTION_INITIAL_VALUE = 0x700
};

/* When the exit timer expires, advance the state and initialize the
 * three emotion entries for the selected slot. */
static void tick_state_timer_sub_8038BEC(Rec_tick_state_timer_sub_8038BEC_state *state) {
    if (--state->unk_04 != 0) {
        return;
    }

    state->unk_02 = EXIT_STATE_INIT_EMOTIONS;
    state->unk_04 = EXIT_TIMER_RELOAD_FRAMES_battle_exitTimerThenSetState4_8038BEC;
    call_sub_8038FB4(state->unk_06);
    state->unk_08 = EXIT_EMOTION_INITIAL_VALUE;
}

/* battle_exitTimerThenSetState4_8038BEC(r5 = state pointer, lr = return address) */
Next battle_exitTimerThenSetState4_8038BEC(void) {
    u32 caller_lr = LR;
    tick_state_timer_sub_8038BEC(G(Rec_tick_state_timer_sub_8038BEC_state, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_exitStateMoveThreeObjects_8038C10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScaleStoreResult scale_and_store_value(s32 value, u32 index);
typedef struct {
    u32 value;
    u32 value2;
} call_sub_811D66C_result;
/* generated wrapper: object_setSignedHalfword14ByIndex_811D66C calls its typed function scale_and_store_value directly (C values, no guest registers) */
static inline call_sub_811D66C_result call_sub_811D66C(u32 r0, u32 index) {
    ScaleStoreResult result = scale_and_store_value((s32)r0, index);
    return (call_sub_811D66C_result){result.r0, result.r1};
}

void update_object_by_index(u32 index, u32 *status, u32 *entry, u32 *offset_or_move);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8038C10(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void init_default_emotion_entry(void);
/* generated wrapper: battle_initEmotionEntryWith3A_3_2_8039074 calls its typed function init_default_emotion_entry directly (C values, no guest registers) */
static inline void call_sub_8039074(void) {
    init_default_emotion_entry();
}

void load_gfx_anim(Rec_load_gfx_anim_script *script);
/* generated wrapper: LoadGFXAnim calls its typed function load_gfx_anim directly (C values, no guest registers) */
static inline void call_LoadGFXAnim_sub_8038C10(u32 script) {
    load_gfx_anim(G(Rec_load_gfx_anim_script, script));
}

enum {
    POSITION_STEP = 0x80, /* distance moved each tick */
    FIRST_MOVED_OBJECT = 0,
    SECOND_MOVED_OBJECT = 1,
    THIRD_MOVED_OBJECT = 2,
    MOVED_OBJECT_COUNT = 3,
    WARNING_SOUND_TIMER = 9,   /* timer value at which the sound plays */
    EXIT_WARNING_SOUND = 0x8C, /* sound effect played during the exit */
    STATE_AFTER_EXIT_MOVE = 8,
    TIMER_REARM_FRAMES = 4
};

/* Advance the exit transition by one tick and return the new position.
 * Every tick the position moves on and the three objects are refreshed and repositioned.
 * A sound plays when the timer reads 9. When the timer runs out, the state changes,
 * the default emotion entry is set up, a GFX animation is loaded and the timer is re-armed. */
static u32 advance_object_frame(Rec_advance_object_frame_obj *obj) {
    u32 pos = obj->unk_08 + POSITION_STEP;
    obj->unk_08 = pos;

    /* Give the new position to each of the three objects. */
    call_sub_811D66C(pos, FIRST_MOVED_OBJECT);
    call_sub_811D66C(pos, SECOND_MOVED_OBJECT);
    call_sub_811D66C_result last = call_sub_811D66C(pos, THIRD_MOVED_OBJECT);

    /* Reposition the three objects; each update continues from what the previous one left. */
    u32 status = last.value;
    u32 entry = last.value2;
    u32 move;
    for (u32 index = FIRST_MOVED_OBJECT; index < MOVED_OBJECT_COUNT; index++) {
        move = index;
        update_object_by_index(index, &status, &entry, &move);
    }

    u16 timer = obj->unk_04;
    if (timer == WARNING_SOUND_TIMER) {
        call_PlaySoundEffect_sub_8038C10(EXIT_WARNING_SOUND, move);
    }

    /* Count the timer down. Keep going while it is still non-zero. */
    timer--;
    obj->unk_04 = timer;
    if (timer != 0) {
        return pos;
    }

    /* Timer expired: switch state, set up the emotion entry, load the animation. */
    obj->unk_02 = STATE_AFTER_EXIT_MOVE;
    call_sub_8039074();
    call_LoadGFXAnim_sub_8038C10(A_byte_803875C);

    obj->unk_04 = TIMER_REARM_FRAMES;
    return pos;
}

/* battle_exitStateMoveThreeObjects_8038C10: r5 = object pointer. Returns the new position in r4. */
Next battle_exitStateMoveThreeObjects_8038C10(void) {
    u32 object = R5;
    R4 = advance_object_frame(G(Rec_advance_object_frame_obj, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTickSettleAndEmote_8038C78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_struct_state_if_found(u32 key);
/* generated wrapper: battle_setStruct2008450ByteCIfInUse_811DBF0 calls its typed function set_struct_state_if_found directly (C values, no guest registers) */
static inline void call_sub_811DBF0(u32 key) {
    set_struct_state_if_found(key);
}

SetEntryField14Result set_entry_field14_signed(u32 offset, u32 index, u32 previousMagnitude);
typedef struct {
    u32 value;
    u32 value2;
} call_e_setEntryField14Signed_result;
/* generated wrapper: e_setEntryField14Signed calls its typed function set_entry_field14_signed directly (C values, no guest registers) */
static inline call_e_setEntryField14Signed_result call_e_setEntryField14Signed(u32 offset, u32 index) {
    SetEntryField14Result result = set_entry_field14_signed(offset, index, 0);
    return (call_e_setEntryField14Signed_result){result.r0, result.r1};
}

void update_object_by_index(u32 index, u32 *status, u32 *entry, u32 *offset_or_move);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_beastOutTickSettleAndEmote_8038C78(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void init_beast_out_emotion_entries(u32 beast_index);
/* generated wrapper: battle_initBeastOutEmotionEntries calls its typed function init_beast_out_emotion_entries directly (C values, no guest registers) */
static inline void call_battle_initBeastOutEmotionEntries(u32 beast_index) {
    init_beast_out_emotion_entries(beast_index);
}

/* Per-frame tick of a Beast Out object: counts the settle phase down by 0xC0 while
 * it is positive, sets the three entries and positions from the remaining offset
 * (0 once settled), then runs the short stage timer. When the timer expires it
 * moves the object to the emote state, plays the log-in sound, starts the emotion
 * entries, and reloads the timer. */

enum {
    BEASTOUT_ENTRY_FIRST = 0, /* the three objects that settle together */
    BEASTOUT_ENTRY_SECOND = 1,
    BEASTOUT_ENTRY_THIRD = 2,
    BEASTOUT_PHASE_STEP = 0xC0,   /* settle countdown decrement per frame */
    BEASTOUT_TIMER_RELOAD = 0x95, /* timer value after the emote starts */
    BEASTOUT_STATE_EMOTE = 0xC    /* stage number for the emote stage */
};

static void beast_out_tick_settle_and_emote(Rec_beast_out_tick_settle_and_emote_obj *obj) {
    u32 phase = obj->unk_08;
    u32 offset;

    /* Settle phase: count down while positive, otherwise clear the offset. */
    if ((s32)phase > 0) {
        offset = phase - BEASTOUT_PHASE_STEP;
        obj->unk_08 = offset;
    } else {
        call_sub_811DBF0(BEASTOUT_ENTRY_FIRST);
        call_sub_811DBF0(BEASTOUT_ENTRY_SECOND);
        call_sub_811DBF0(BEASTOUT_ENTRY_THIRD);
        offset = 0;
    }

    /* Apply the offset to the three entries, then position the three objects. */
    call_e_setEntryField14Signed(offset, BEASTOUT_ENTRY_FIRST);
    call_e_setEntryField14Signed(offset, BEASTOUT_ENTRY_SECOND);
    call_e_setEntryField14Signed_result entry = call_e_setEntryField14Signed(offset, BEASTOUT_ENTRY_THIRD);

    /* Each position update takes the coordinates the previous one left behind. */
    u32 x = entry.value;
    u32 y = entry.value2;
    u32 move = BEASTOUT_ENTRY_FIRST;
    update_object_by_index(move, &x, &y, &move);
    move = BEASTOUT_ENTRY_SECOND;
    update_object_by_index(move, &x, &y, &move);
    move = BEASTOUT_ENTRY_THIRD;
    update_object_by_index(move, &x, &y, &move);

    /* Stage timer: keep ticking until it reaches zero. */
    if (--obj->unk_04 != 0) {
        return;
    }

    /* Timer expired: enter the emote stage and start the emotion sequence. */
    obj->unk_02 = BEASTOUT_STATE_EMOTE;
    /* The sound parameter is what the last position update left behind. */
    call_PlaySoundEffect_battle_beastOutTickSettleAndEmote_8038C78(SOUND_LOG_IN_77, move);
    call_battle_initBeastOutEmotionEntries(obj->unk_06);
    obj->unk_04 = BEASTOUT_TIMER_RELOAD;
}

/* battle_beastOutTickSettleAndEmote_8038C78(r5 = beast out object) */
Next battle_beastOutTickSettleAndEmote_8038C78(void) {
    u32 object = R5;
    beast_out_tick_settle_and_emote(G(Rec_beast_out_tick_settle_and_emote_obj, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_scrollLayersTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_struct_state_if_found(u32 key);
/* generated wrapper: battle_setStruct2008450ByteCIfInUse_811DBF0 calls its typed function set_struct_state_if_found directly (C values, no guest registers) */
static inline void call_sub_811DBF0_battle_scrollLayersTick(u32 key) {
    set_struct_state_if_found(key);
}

SetEntryField14Result set_entry_field14_signed(u32 offset, u32 index, u32 previousMagnitude);
typedef struct {
    u32 value;
    u32 value2;
} call_e_setEntryField14Signed_result_battle_scrollLayersTick;
/* generated wrapper: e_setEntryField14Signed calls its typed function set_entry_field14_signed directly (C values, no guest registers) */
static inline call_e_setEntryField14Signed_result_battle_scrollLayersTick
call_e_setEntryField14Signed_battle_scrollLayersTick(u32 offset, u32 index) {
    SetEntryField14Result result = set_entry_field14_signed(offset, index, 0);
    return (call_e_setEntryField14Signed_result_battle_scrollLayersTick){result.r0, result.r1};
}

void update_object_by_index(u32 index, u32 *status, u32 *entry, u32 *offset_or_move);

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_battle_scrollLayersTick(void) {
    reset_entity_records();
}

/* battle_scrollLayersTick (0x08038CF4): advance the three-layer background scroll.
 * While the scroll position is positive, it moves left by SCROLL_STEP; otherwise the
 * layers are reset and the scroll stays at 0. Each layer's entry and position are then
 * updated. When the phase timer runs out, the phase advances, and after 5 phases the
 * E-structure records are reset. Returns the scroll value. */

enum {
    SCROLL_STEP = 0xC0,     /* scroll distance removed per tick */
    SCROLL_LAYER_COUNT = 3, /* background layers 0..2 */
    SCROLL_LAST_LAYER = SCROLL_LAYER_COUNT - 1,
    SCROLL_PHASE_LIMIT = 5,   /* phases before the records are reset */
    PHASE_FLAG_RESET = 0x10,  /* phase flag once the records have been reset */
    PHASE_FRAMES = 10,        /* length of an ordinary phase */
    RESET_PHASE_FRAMES = 0x14 /* length of the phase after the record reset */
};

static u32 scroll_layers_step(Rec_scroll_layers_step_state *state) {
    u32 scroll = state->unk_08;

    if ((s32)scroll > 0) {
        scroll -= SCROLL_STEP;
        state->unk_08 = scroll;
    } else {
        for (u32 layer = 0; layer < SCROLL_LAYER_COUNT; layer++) {
            call_sub_811DBF0_battle_scrollLayersTick(layer);
        }
        scroll = 0;
    }

    /* Apply the scroll to each layer's entry. */
    call_e_setEntryField14Signed_battle_scrollLayersTick(scroll, 0);
    call_e_setEntryField14Signed_battle_scrollLayersTick(scroll, 1);
    call_e_setEntryField14Signed_result_battle_scrollLayersTick last =
        call_e_setEntryField14Signed_battle_scrollLayersTick(scroll, SCROLL_LAST_LAYER);

    /* Update each layer's position; each update takes the x/y left by the one before. */
    u32 x = last.value;
    u32 y = last.value2;
    for (u32 layer = 0; layer < SCROLL_LAYER_COUNT; layer++) {
        u32 move = layer;
        update_object_by_index(layer, &x, &y, &move);
    }

    /* Count down the phase timer; keep going until it reaches zero. */
    if (--state->unk_04 != 0) {
        return scroll;
    }

    /* Timer expired: advance to the next phase. */
    u32 phase = state->unk_06 + 1;
    if (phase < SCROLL_PHASE_LIMIT) {
        state->unk_06 = phase;
        state->unk_02 = 0;
        state->unk_04 = PHASE_FRAMES;
    } else {
        call_battle_resetEStructRecords_8046664_battle_scrollLayersTick();
        state->unk_02 = PHASE_FLAG_RESET;
        state->unk_04 = RESET_PHASE_FRAMES;
    }
    return scroll;
}

/* battle_scrollLayersTick: r5 = state pointer; r4 = scroll value on return. */
Next battle_scrollLayersTick(void) {
    u32 state_address = R5;
    R4 = scroll_layers_step(G(Rec_scroll_layers_step_state, R5));
    R5 = state_address;
    RETURN_TO_CALLER();
}

/* ── object_stateTimerExpire ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_emotion_slots_and_unpack_gfx(void);
/* generated wrapper: battle_initEmotionSlotsAndUnpackGfx_8039024 calls its typed function init_emotion_slots_and_unpack_gfx directly (C values, no guest registers) */
static inline void call_battle_initEmotionSlotsAndUnpackGfx_8039024(void) {
    init_emotion_slots_and_unpack_gfx();
}

/* layout as this function uses it: a state byte and a countdown timer */
typedef struct {
    u8 pad_00[2];
    u8 State;
    u8 pad_03[1];
    u16 Timer;
} StateTimerRecord;

enum {
    STATE_AFTER_TIMER = 0x14, /* state entered when the timer runs out */
    TIMER_RELOAD = 0x2E       /* timer value for that state */
};

/* Ticks the object's state timer. When it runs out, switches the object to the
 * next state, reloads the timer, and re-initializes the emotion slots.
 * Otherwise only the decremented timer is stored. */
static void tick_state_timer(StateTimerRecord *object) {
    if (--object->Timer != 0) {
        return;
    }

    object->State = STATE_AFTER_TIMER;
    object->Timer = TIMER_RELOAD;
    call_battle_initEmotionSlotsAndUnpackGfx_8039024();
}

/* object_stateTimerExpire: r5 = object pointer. */
Next object_stateTimerExpire(void) {
    tick_state_timer(G(StateTimerRecord, R5));
    RETURN_TO_CALLER();
}

/* ── battle_exitStateDelayThenInitWorkArea5_8038D94 ── */
work_area_init_result do_work_area_init(void);

enum {
    EXIT_TIMER_RELOAD_FRAMES_sub_8038D94 = 0x99,
    STATE_AFTER_EXIT_DELAY = 0x18,
};

/* The two values the work area initialisation hands on to this step's caller. */

/* Exit transition delay: count down the work area's timer by one. When it runs
 * out, reload it, advance the state and initialise work area 5.
 * While the timer is still running, the passed-in values are returned unchanged. */
static u32 tick_work_timer(Rec_tick_work_timer_work *work, u32 init_third) {
    u32 result = init_third;

    if (--work->unk_04 != 0) {
        return result;
    }

    work->unk_04 = EXIT_TIMER_RELOAD_FRAMES_sub_8038D94;
    work->unk_02 = STATE_AFTER_EXIT_DELAY;

    work_area_init_result init = do_work_area_init();
    result = init.third;
    return result;
}

Next battle_exitStateDelayThenInitWorkArea5_8038D94(void) {
    u32 kept_r5 = R5;
    u32 result = tick_work_timer(G(Rec_tick_work_timer_work, R5), R2);
    R2 = result;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── battle_tickExitCountdownToState1C_8038DB0 ── */
EmotionEntryResult init_emotion_table_entry_3A_6_B(void);

/* Battle exit countdown: the object's timer and state byte. */
enum {
    EXIT_HEAD_RELOAD_FRAMES = 0xF, /* timer reload when the first countdown ends */
    EXIT_HEAD_NEXT_STATE = 0x1C,
    EXIT_SECOND_RELOAD_FRAMES = 0x32, /* timer reload when the second countdown ends */
    EXIT_SECOND_NEXT_STATE = 0x20,
    EXIT_EMOTION_ENTRY_FLAGS = 0xB /* flags of the emotion entry set up after the second countdown */
};

typedef struct {
    u32 value;     /* the counted-down timer, or the incoming value when the countdown ended */
    u32 nz_source; /* value whose sign and zeroness give the N and Z flags */
    bool carry;
    bool overflow;
    u32 emotion_flags; /* changed only when the emotion entry is set up */
} ExitCountdownResult;

/* Counts the exit timer down; when it ends, reloads it and advances the state. */
static void tick_exit_countdown(Rec_tick_timer_object *object) {
    if (--object->unk_04 == 0) {
        object->unk_04 = EXIT_HEAD_RELOAD_FRAMES;
        object->unk_02 = EXIT_HEAD_NEXT_STATE;
    }
}

/* Second countdown: when it ends, reloads the timer, advances the state and sets up the
 * emotion entry. */
static ExitCountdownResult tick_second_exit_countdown(Rec_tick_timer_object *object, u32 value, u32 emotion_flags,
                                                      bool zero, bool negative, bool carry, bool overflow) {
    ExitCountdownResult result;
    u32 old_timer = object->unk_04;

    object->unk_04 = old_timer - 1;
    if (old_timer != 1) {
        result.value = old_timer - 1;
        result.nz_source = old_timer - 1;
        result.carry = old_timer != 0;
        result.overflow = false;
        result.emotion_flags = emotion_flags;
        return result;
    }

    object->unk_04 = EXIT_SECOND_RELOAD_FRAMES;
    object->unk_02 = EXIT_SECOND_NEXT_STATE;
    init_emotion_table_entry_3A_6_B();

    /* The flags stay as they were on entry. */
    result.value = value;
    if (zero) {
        result.nz_source = 0;
    } else if (negative) {
        result.nz_source = 1 << 31;
    } else {
        result.nz_source = 1;
    }
    result.carry = carry;
    result.overflow = overflow;
    result.emotion_flags = EXIT_EMOTION_ENTRY_FLAGS;
    return result;
}

/* Entry battle_tickExitCountdownToState1C_8038DB0: thin adapter around the first countdown. */
Next battle_tickExitCountdownToState1C_8038DB0(void) {
    tick_exit_countdown(G(Rec_tick_timer_object, R5));
    RETURN_TO_CALLER();
}

/* Entry loc_8038DC8: its push and pop of lr are balanced inside the code, so the
 * return is an ordinary return to the caller. */
Next loc_8038DC8(void) {
    ExitCountdownResult result = tick_second_exit_countdown(G(Rec_tick_timer_object, R5), R0, R2, ZERO_FLAG(),
                                                            NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value;
    R2 = result.emotion_flags;
    SET_FLAGS_NZ(result.nz_source);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_delayedSoundAndAnims ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void load_gfx_anim(Rec_load_gfx_anim_script *script);

enum {
    CUE_SOUND_ID = 0x100,     /* sound played when the countdown expires */
    CUE_TIMER_RESTART = 0x2E, /* countdown for the next stage */
    CUE_STATE_NEXT = 0x24     /* state byte of the next stage */
};

/* The two extra values a tick hands back to the caller besides its memory writes. */

/* Count down the object's frame timer. On the tick that reaches zero, play the cue,
 * load the two GFX animation scripts, restart the timer and move to the next state.
 * The leftover values stay as they came in while counting; once the cue fires they
 * become the ones the animation load leaves behind. */
static u32 tick_delayed_sound_and_anims(Rec_tick_delayed_sound_and_anims_obj *obj, u32 sound_param, u32 loaded_second,
                                        Rec_load_gfx_anim_script *first_anim, Rec_load_gfx_anim_script *second_anim) {
    u32 leftovers = sound_param;

    /* Still counting down: nothing else happens this frame. */
    if (--obj->unk_04 != 0) {
        return leftovers;
    }

    play_sound_effect(CUE_SOUND_ID, sound_param);
    load_gfx_anim(first_anim);
    load_gfx_anim(second_anim);

    /* Arm the next stage. */
    obj->unk_04 = CUE_TIMER_RESTART;
    obj->unk_02 = CUE_STATE_NEXT;

    leftovers = loaded_second;
    return leftovers;
}

/* object_delayedSoundAndAnims: r5 = object, r2 = passed through to PlaySoundEffect. */
Next object_delayedSoundAndAnims(void) {
    u32 leftovers = tick_delayed_sound_and_anims(G(Rec_tick_delayed_sound_and_anims_obj, R5), R2, R9,
                                                 G(Rec_load_gfx_anim_script, A_byte_803891C),
                                                 G(Rec_load_gfx_anim_script, A_byte_80389AC));
    R2 = leftovers;
    RETURN_TO_CALLER();
}

/* ── battle_exitTransitionLoadGfxAnimsAfterWait_8038E14 ── */
void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_8038E14(void) {
    reset_entity_records();
}

void init_emotion_entries_type3A(void);
/* generated wrapper: battle_initEmotionEntriesType3A calls its typed function init_emotion_entries_type3A directly (C values, no guest registers) */
static inline void call_battle_initEmotionEntriesType3A(void) {
    init_emotion_entries_type3A();
}

void load_gfx_anim(Rec_load_gfx_anim_script *script);

enum {
    STATE_AFTER_WAIT_battle_exitTransitionLoadGfxAnimsAfterWait_8038E14 =
        0x28,               /* exit transition state that follows the wait */
    NEXT_WAIT_FRAMES = 0xD6 /* timer value for that state */
};

/* Count the transition's wait timer down by one frame. When it reaches zero, load the two battle GFX
 * animations, reset the scene records, set up the emotion entries, and move to the next state with the
 * timer reloaded. */
static void tick_gfx_timer(Rec_tick_gfx_timer_obj *obj, Rec_load_gfx_anim_script *first_script,
                           Rec_load_gfx_anim_script *second_script) {
    if (--obj->unk_04 != 0) {
        return;
    }

    load_gfx_anim(first_script);
    load_gfx_anim(second_script);
    call_battle_resetEStructRecords_8046664_sub_8038E14();
    call_battle_initEmotionEntriesType3A();

    obj->unk_02 = STATE_AFTER_WAIT_battle_exitTransitionLoadGfxAnimsAfterWait_8038E14;
    obj->unk_04 = NEXT_WAIT_FRAMES;
}

Next battle_exitTransitionLoadGfxAnimsAfterWait_8038E14(void) {
    tick_gfx_timer(G(Rec_tick_gfx_timer_obj, R5), G(Rec_load_gfx_anim_script, A_byte_80387FC),
                   G(Rec_load_gfx_anim_script, A_byte_803888C));
    RETURN_TO_CALLER();
}

/* ── battle_tickExitTimerThenSetState2C_8038E48 ── */
enum {
    EXIT_TIMER_RELOAD_FRAMES = 4,
    EXIT_STATE_AFTER_COUNTDOWN = 0x2C,
};

/* Battle exit transition step: counts down the 16-bit timer. When it reaches zero,
 * reloads it and sets the transition's state byte to the next exit step. */
static void tick_countdown_timer(S2008450 *obj) {
    /* S2008450 does not name the timer halfword; Joypad's LowSensitivityHeld
     * lies at the same offset and width, and is used only to reach it. */
    Joypad *timer_view = (Joypad *)obj;

    if (--timer_view->LowSensitivityHeld != 0) {
        return;
    }
    timer_view->LowSensitivityHeld = EXIT_TIMER_RELOAD_FRAMES;
    obj->SpriteOffset = EXIT_STATE_AFTER_COUNTDOWN; /* the state byte in this use */
}

/* battle_tickExitTimerThenSetState2C_8038E48(r5 = object) */
Next battle_tickExitTimerThenSetState2C_8038E48(void) {
    tick_countdown_timer(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_emotionWindowSetupOnTimer_8038E5C ── */
u32 init_emotion_window_pairs(u32 *last_value);

/* Emotion window countdown: the timer drops by one each frame. When it reaches
 * zero, the emotion window entries are rebuilt, the timer is reloaded and the
 * window moves to its next state. */
enum { EMOTION_WINDOW_TIMER_RELOAD = 0x2D, EMOTION_WINDOW_STATE_AFTER_SETUP = 0x30 };

/* last_value and pair_result receive what the entry setup produces; they are
 * left as they were while the timer is still running. */
static void emotion_window_tick(Rec_emotion_window_tick_window *window, u32 *last_value, u32 *pair_result) {
    if (--window->unk_04 != 0) {
        return;
    }

    *last_value = 0;
    *pair_result = init_emotion_window_pairs(last_value);
    window->unk_04 = EMOTION_WINDOW_TIMER_RELOAD;
    window->unk_02 = EMOTION_WINDOW_STATE_AFTER_SETUP;
}

Next battle_emotionWindowSetupOnTimer_8038E5C(void) {
    u32 last_value = R2;
    u32 pair_result = R3;
    emotion_window_tick(G(Rec_emotion_window_tick_window, R5), &last_value, &pair_result);
    R2 = last_value;
    RETURN_TO_CALLER();
}

/* ── battle_exitTimerThenLoadGfxAnims_8038E78 ── */
void copy_background_tile_block2(void);
void load_gfx_anim(Rec_load_gfx_anim_script *script);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { EXIT_STATE_GFX_LOADED = 0x34, EXIT_TIMER_RESTART_FRAMES = 6, SFX_EXIT_GFX_LOADED = 0xD7 };

/* Values that loading a GFX anim script leaves behind for the caller;
 * the first one is also handed on to the sound effect request. */
typedef struct {
    u32 sound_param;
    u32 unk_value;
} LoadLeftovers;

/* Exit transition step: counts the timer down by one frame. When it reaches
 * zero, copies the background tile block, loads the two GFX anim scripts,
 * moves to the next state, restarts the timer and plays a sound effect.
 * The record has the Joypad layout: LowSensitivityHeld serves as the timer and
 * the low byte of Pressed as the state.
 * Returns the leftover values: unchanged while the timer is still running. */
static LoadLeftovers tick_gfx_anim_timer(Joypad *exit_record, Rec_load_gfx_anim_script *first_script,
                                         Rec_load_gfx_anim_script *second_script, LoadLeftovers unchanged,
                                         LoadLeftovers after_load) {
    if (--exit_record->LowSensitivityHeld != 0) {
        return unchanged;
    }

    copy_background_tile_block2();
    load_gfx_anim(first_script);
    load_gfx_anim(second_script);

    *(u8 *)&exit_record->Pressed = EXIT_STATE_GFX_LOADED; /* byte-wide state write */
    exit_record->LowSensitivityHeld = EXIT_TIMER_RESTART_FRAMES;
    play_sound_effect(SFX_EXIT_GFX_LOADED, after_load.sound_param);
    return after_load;
}

/* battle_exitTimerThenLoadGfxAnims_8038E78(r5 = exit transition record) */
Next battle_exitTimerThenLoadGfxAnims_8038E78(void) {
    LoadLeftovers leftovers = tick_gfx_anim_timer(G(Joypad, R5), G(Rec_load_gfx_anim_script, A_byte_80389AC),
                                                  G(Rec_load_gfx_anim_script, A_byte_8038A3C), (LoadLeftovers){R2, R3},
                                                  (LoadLeftovers){R9, R12});
    R2 = leftovers.sound_param;
    R3 = leftovers.unk_value;
    RETURN_TO_CALLER();
}

/* ── battle_commErrorGfxReloadTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void render_comm_error_text(void);
/* generated wrapper: battle_renderCommErrorTextGfx calls its typed function render_comm_error_text directly (C values, no guest registers) */
static inline void call_battle_renderCommErrorTextGfx(void) {
    render_comm_error_text();
}

void load_gfx_anim(Rec_load_gfx_anim_script *script);
RenderInfoDecrementResult decrement_render_info_counter(void);

enum {
    COMM_ERROR_STATE_RELOADED = 0x38, /* state byte written once the graphics are reloaded */
    COMM_ERROR_RELOAD_FRAMES = 6      /* countdown restart value */
};

/* Count down the comm-error timer. When it reaches zero, reload the error
 * text and animation graphics and restart the countdown. Either way, run the
 * render-info counter decrement.
 * The block uses the Joypad layout: LowSensitivityHeld serves as the frame
 * countdown, and the low byte of Pressed as the state byte. */
static u32 comm_error_gfx_reload_tick(Joypad *block, Rec_load_gfx_anim_script *first_script,
                                      Rec_load_gfx_anim_script *second_script, u32 leftover, u32 reload_leftover) {
    u32 result;

    if (--block->LowSensitivityHeld == 0) {
        call_battle_renderCommErrorTextGfx();
        load_gfx_anim(first_script);
        load_gfx_anim(second_script);
        leftover = reload_leftover;
        *(u8 *)&block->Pressed = COMM_ERROR_STATE_RELOADED;
        block->LowSensitivityHeld = COMM_ERROR_RELOAD_FRAMES;
    }

    decrement_render_info_counter();
    result = leftover;
    return result;
}

/* battle_commErrorGfxReloadTick(r5 = comm-error countdown block) */
Next battle_commErrorGfxReloadTick(void) {
    u32 res = comm_error_gfx_reload_tick(G(Joypad, R5), G(Rec_load_gfx_anim_script, A_byte_8038A6C),
                                         G(Rec_load_gfx_anim_script, A_byte_8038A84), R2, R9);
    R2 = res;
    RETURN_TO_CALLER();
}

/* ── t3_waitForAnyKeyStartFade ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 load_background_tiles(void);
/* generated wrapper: t3_loadBackgroundTiles calls its typed function load_background_tiles directly (C values, no guest registers) */
static inline void call_t3_loadBackgroundTiles(void) {
    load_background_tiles();
}

RenderInfoDecrementResult decrement_render_info_counter(void);
/* generated wrapper: t3_decrementRenderInfo14 calls its typed function decrement_render_info_counter directly (C values, no guest registers) */
static inline void call_t3_decrementRenderInfo14(void) {
    decrement_render_info_counter();
}

enum {
    ANY_BUTTON_MASK = 0x3FF,
    START_FADE_TYPE = 0xC,
    START_FADE_STEP = 8,
    STATE_FADING_OUT = 8,
};

/* Counts down the start-screen timer. When any button is pressed, starts the screen fade
 * and moves the object to its fade-out state. Then runs the per-frame background and
 * render-info updates. */
static void wait_for_any_key_start_fade(Rec_wait_for_any_key_start_fade_obj *obj) {
    /* Count the timer down, stopping at zero. */
    u16 timer = obj->unk_04;
    if (timer != 0) {
        obj->unk_04 = timer - 1;
    }

    /* Any button press starts the fade-out. */
    if (eToolkit.JoypadPtr->Pressed & ANY_BUTTON_MASK) {
        set_screen_fade(START_FADE_TYPE, START_FADE_STEP, 0);
        /* The state byte is the first byte of the object. */
        ((SubMenu *)obj)->idx_00 = STATE_FADING_OUT;
    }

    call_t3_loadBackgroundTiles();
    call_t3_decrementRenderInfo14();
}

/* t3_waitForAnyKeyStartFade: r5 = object */
Next t3_waitForAnyKeyStartFade(void) {
    u32 saved_r5 = R5;
    wait_for_any_key_start_fade(G(Rec_wait_for_any_key_start_fade_obj, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── startScreen_update ── */
/* Start screen per-frame update: advance the render timer and, unless the screen
 * fade's active flag is set, restart the logo screen, reset the start screen's
 * animation and switch the LCD control over. */

RenderInfoDecrementResult decrement_render_info_counter(void);
u32 screen_fade_active_flag(void);
void clear_word_200AD04(void);
u32 init_start_screen_animation_control(void);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
LogoInitResult logo_screen_begin(u8 state);

enum {
    START_SCREEN_LCD_CONTROL_startScreen_update = 0x40 /* DISPCNT value: no layers enabled, 1D object tile mapping */
};

static void update_start_screen(void) {
    decrement_render_info_counter();

    u32 fade_active = screen_fade_active_flag();
    if (fade_active == 1) {
        return;
    }

    logo_screen_begin(fade_active);
    clear_word_200AD04();
    init_start_screen_animation_control();
    set_render_info_lcd_control_SetRenderInfoLCDControl(START_SCREEN_LCD_CONTROL_startScreen_update);
}

/* startScreen_update: 08038F0C-08038F30 THUMB */
Next startScreen_update(void) {
    u32 saved_r2 = R2, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_start_screen();
    R2 = saved_r2;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── decomp_initGfx_8038F30 ── */
CopyListResult process_copy_list(u32 entry);

/* Loads the initial graphics data (map name palette, compressed tile sets, and
 * shared load tables) by decompressing the init reference table into VRAM/WRAM. */
void load_init_graphics_decomp_initGfx_8038F30(void) {
    /* The last two arguments are only carried through for an empty list; this
     * table has entries, and nothing here uses the result. */
    process_copy_list(A_initRefs_8038F40);
}

/* decomp_initGfx_8038F30: no arguments and no computed results. */
Next decomp_initGfx_8038F30(void) {
    load_init_graphics_decomp_initGfx_8038F30();
    RETURN_TO_CALLER();
}

/* ── battle_renderCommErrorTextGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C(u32 text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width,
                                              u32 lines, u32 glyph_tiles, u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum {
    COMM_ERROR_TEXT_ENTRY = 0x28,     /* entry of the comm-error message in its text script */
    COMM_ERROR_TEXT_VRAM = 0x6005000, /* VRAM destination of the rendered glyphs */
    COMM_ERROR_TEXT_WIDTH = 0x20,
    COMM_ERROR_TEXT_LINES = 2,
};

/* Render the comm-error message text into VRAM, using the decompression buffer as work space. */
void render_comm_error_text(void) {
    call_renderTextGfx_8045F8C(A_TextScriptCommError873B9E0, COMM_ERROR_TEXT_ENTRY, A_eDecompBuffer2013A00,
                               COMM_ERROR_TEXT_VRAM, COMM_ERROR_TEXT_WIDTH, COMM_ERROR_TEXT_LINES,
                               A_dword_86B7AE0, /* glyph tiles */
                               0);              /* palette offset */
}

/* sub_8038F74 (battle_renderCommErrorTextGfx): the original pushes and pops r4-r7,
 * so they are unchanged on return. */
Next battle_renderCommErrorTextGfx(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    render_comm_error_text();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t3_loadBackgroundTiles ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Where the strip of background tiles goes and how big it is. */
enum {
    STRIP_START_COLUMN = 3,
    STRIP_START_ROW = 8,
    STRIP_TILE_BLOCK = 2 + 1, /* 32x32 tile block index */
    STRIP_WIDTH = 0x17,
    STRIP_HEIGHT = 2
};

/* Load the background tile strip for this screen from the tile ids at byte_8038700.
 * Returns the offset of the last cell the copy visited. */
u32 load_background_tiles(void) {
    CopyTilesResult copy = copy_background_tile_block(STRIP_START_COLUMN, STRIP_START_ROW, STRIP_TILE_BLOCK,
                                                      byte_8038700, STRIP_WIDTH, STRIP_HEIGHT);
    return copy.offset;
}

/* t3_loadBackgroundTiles() -> r2 = last cell offset of the copy. Restores r4-r7 as the original's pop does. */
Next t3_loadBackgroundTiles(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    R2 = load_background_tiles();
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── battle_initThreeEmotionEntriesByIndex_8038FB4 ── */
/* Table-driven setup of the three emotion-table entries of one battle slot.
 * Entries 1 and 0 come from the slot's row of the first table (two words per
 * row), entry 2 from the slot's word in the second table. */
enum {
    EMOTION_ENTRY_KIND_battle_initThreeEmotionEntriesByIndex_8038FB4 = 0x3A, /* kind given to all three entries */
    FIRST_TABLE_ROW_ENTRIES = 2,                                             /* entries per slot in the first table */
    SECOND_TABLE_ENTRY = 2                                                   /* entry filled from the second table */
};

EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

/* Returns the parameters word of the last entry, which the original leaves
 * behind for its caller. */
static u32 load_slot_emotion_entries(u32 slot) {
    /* Entries 1 then 0, counting down. */
    for (s32 entry = FIRST_TABLE_ROW_ENTRIES - 1; entry >= 0; entry--) {
        u32 value = byte_8038FE4[slot * FIRST_TABLE_ROW_ENTRIES + entry];
        init_emotion_table_entry(EMOTION_ENTRY_KIND_battle_initThreeEmotionEntriesByIndex_8038FB4, entry, value);
    }

    u32 value = byte_8039010[slot];
    init_emotion_table_entry(EMOTION_ENTRY_KIND_battle_initThreeEmotionEntriesByIndex_8038FB4, SECOND_TABLE_ENTRY,
                             value);
    return value;
}

void init_slot_emotion_entries(u32 slot) {
    load_slot_emotion_entries(slot);
}

/* battle_initThreeEmotionEntriesByIndex_8038FB4(r0 = slot) -> r2 = parameters word of the last entry */
Next battle_initThreeEmotionEntriesByIndex_8038FB4(void) {
    R2 = load_slot_emotion_entries(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initEmotionSlotsAndUnpackGfx_8039024 ── */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

enum {
    EMOTION_ENTRY_ID = 0x3A, /* entry type used for every slot */
    EMOTION_SLOT0_VALUE = 0x607,
    EMOTION_LAST_SLOT = 4
};

/* Set up the battle's five emotion table slots (0, then 4 down to 1),
 * then unpack their graphics. Returns the value given to the last slot set up. */
static u32 init_emotion_slots(void) {
    u32 value = EMOTION_SLOT0_VALUE;
    s32 slot;

    init_emotion_table_entry(EMOTION_ENTRY_ID, 0, value);

    /* byte_8039058 holds one word for each of slots 1..4 */
    for (slot = EMOTION_LAST_SLOT; slot != 0; slot--) {
        value = byte_8039058[(slot - 1)];
        init_emotion_table_entry(EMOTION_ENTRY_ID, slot, value);
    }

    bios_lz77_unpack((const void *)(uintptr_t)A_comp_82E8470, A_unk_201AA00);
    return value;
}

void init_emotion_slots_and_unpack_gfx(void) {
    init_emotion_slots();
}

Next battle_initEmotionSlotsAndUnpackGfx_8039024(void) {
    R2 = init_emotion_slots();
    RETURN_TO_CALLER();
}

/* ── battle_initEmotionEntryWith3A_3_2_8039074 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline void call_battle_initEmotionTableEntry_8046670_sub_8039074(u32 kind, u32 index, u32 value) {
    init_emotion_table_entry((u8)kind, index, value);
}

/* Arguments of the emotion-table entry this function sets up. */
enum { DEFAULT_EMOTION_KIND = 0x3A, DEFAULT_EMOTION_INDEX = 3, DEFAULT_EMOTION_VALUE = 2 };

/* Set up the default emotion-table entry. */
void init_default_emotion_entry(void) {
    call_battle_initEmotionTableEntry_8046670_sub_8039074(DEFAULT_EMOTION_KIND, DEFAULT_EMOTION_INDEX,
                                                          DEFAULT_EMOTION_VALUE);
}

/* battle_initEmotionEntryWith3A_3_2_8039074: initializes the default emotion entry, then returns. */
Next battle_initEmotionEntryWith3A_3_2_8039074(void) {
    init_default_emotion_entry();
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutEmotionEntries ── */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

enum {
    BEAST_OUT_ENTRY_KIND = 0x3A, /* kind byte stored in both beast-out emotion entries */
    BEAST_OUT_SLOT_FIRST = 4,
    BEAST_OUT_SLOT_SECOND = 5
};

/* Initialise both emotion slots for one beast-out entry.
 * Each beast index selects a 32-bit value from each of the two tables.
 * Returns the value given to the second slot. */
static u32 register_beast_out_emotion_entries(u32 beast_index) {
    u32 offset = beast_index << 2;

    u32 first_value = byte_80390AC[offset / sizeof(*byte_80390AC)];
    init_emotion_table_entry(BEAST_OUT_ENTRY_KIND, BEAST_OUT_SLOT_FIRST, first_value);

    u32 second_value = byte_80390C4[offset / sizeof(*byte_80390C4)];
    init_emotion_table_entry(BEAST_OUT_ENTRY_KIND, BEAST_OUT_SLOT_SECOND, second_value);

    return second_value;
}

void init_beast_out_emotion_entries(u32 beast_index) {
    register_beast_out_emotion_entries(beast_index);
}

/* battle_initBeastOutEmotionEntries(r0 = beast index) -> r2 = second slot's value */
Next battle_initBeastOutEmotionEntries(void) {
    R2 = register_beast_out_emotion_entries(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initEmotionEntriesType3A ── */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

enum {
    EXIT_TRANSITION_EMOTION_KIND = 0x3A, /* kind of both entries set up when leaving the battle transition */
    FIRST_EMOTION_ENTRY_PARAMS = 0x8,    /* parameter word of the entry in slot 0 */
    SECOND_EMOTION_ENTRY_PARAMS = 0x108  /* parameter word of the entry in slot 1 */
};

/* Initialize the two emotion table entries (slots 0 and 1) of the same kind,
 * each with its own parameter word. */
void init_emotion_entries_type3A(void) {
    init_emotion_table_entry(EXIT_TRANSITION_EMOTION_KIND, 0, FIRST_EMOTION_ENTRY_PARAMS);
    init_emotion_table_entry(EXIT_TRANSITION_EMOTION_KIND, 1, SECOND_EMOTION_ENTRY_PARAMS);
}

/* battle_initEmotionEntriesType3A (080390D8): no results, no flags; the second
 * entry's parameter word is left behind as in the original. */
Next battle_initEmotionEntriesType3A(void) {
    init_emotion_entries_type3A();
    R2 = SECOND_EMOTION_ENTRY_PARAMS;
    RETURN_TO_CALLER();
}

/* ── battle_setupEmotionWindowEntries ── */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

enum {
    LAST_EMOTION_SLOT = 4, /* slots are set up from this one down to 0 */
    ENTRIES_PER_SLOT = 2,
    FIRST_PAIR_ENTRY_INDEX = 3,                                 /* table index of slot 0's first entry */
    EMOTION_ENTRY_KIND_battle_setupEmotionWindowEntries = 0x3A, /* type byte of every entry set up here */
    EXTRA_ENTRY_SLOT = 1,                                       /* the slot that also gets the extra entry */
    EXTRA_ENTRY_INDEX = 0xC,
    EXTRA_ENTRY_VALUE = 0x50D
};

/* For each emotion slot 4..0, initialize the two window entries of its pair from the ROM tables;
 * slot 1 also gets one extra entry. Returns the second entry's index offset of the last pass
 * (slot 0), and stores that pass's table B value in *last_value. */
u32 init_emotion_window_pairs(u32 *last_value) {
    u32 final_offset = 0;

    for (s32 slot = LAST_EMOTION_SLOT; slot >= 0; slot--) {
        u32 slot_offset = slot * ENTRIES_PER_SLOT;

        /* First entry of the pair, from table A. */
        u32 entry_a = byte_803913C[slot];
        init_emotion_table_entry(EMOTION_ENTRY_KIND_battle_setupEmotionWindowEntries,
                                 FIRST_PAIR_ENTRY_INDEX + slot_offset, entry_a);

        /* Second entry of the pair: one index lower, from table B. */
        u32 offset_b = slot_offset - 1;
        final_offset = offset_b;
        u32 entry_b = byte_8039154[slot];
        *last_value = entry_b;
        init_emotion_table_entry(EMOTION_ENTRY_KIND_battle_setupEmotionWindowEntries, FIRST_PAIR_ENTRY_INDEX + offset_b,
                                 entry_b);

        if (slot == EXTRA_ENTRY_SLOT) {
            init_emotion_table_entry(EMOTION_ENTRY_KIND_battle_setupEmotionWindowEntries, EXTRA_ENTRY_INDEX,
                                     EXTRA_ENTRY_VALUE);
        }
    }

    return final_offset;
}

/* battle_setupEmotionWindowEntries: no arguments; leaves the last table value and the final loop offset. */
Next battle_setupEmotionWindowEntries(void) {
    u32 last_value = 0;
    init_emotion_window_pairs(&last_value);
    R2 = last_value;
    RETURN_TO_CALLER();
}

/* ── battle_initEmotionEntryArgs3A_6_B_803916C ── */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

/* The emotion-table entry this function sets up. */
enum { EMOTION_ENTRY_INDEX = 6, EMOTION_ENTRY_KIND = 0x3A, EMOTION_ENTRY_FLAGS = 0xB };

/* Initialise emotion-table entry 6 with its type byte and flags value. */
EmotionEntryResult init_emotion_table_entry_3A_6_B(void) {
    return init_emotion_table_entry(EMOTION_ENTRY_KIND, EMOTION_ENTRY_INDEX, EMOTION_ENTRY_FLAGS);
}

Next battle_initEmotionEntryArgs3A_6_B_803916C(void) {
    EmotionEntryResult entry = init_emotion_table_entry_3A_6_B();
    R2 = EMOTION_ENTRY_FLAGS;
    RETURN_TO_CALLER();
}

/* ── bg_copyBlock2Rows15To19_8039180 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_sub_8039180(u32 start_col, u32 start_row, u32 block_index,
                                                        u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* The rectangle of background tiles this part copies. */
enum {
    COPY_START_COLUMN = 0,
    COPY_START_ROW = 15,
    COPY_BG_BLOCK = 2,
    COPY_WIDTH_TILES = 32,
    COPY_HEIGHT_TILES = 5,
};

/* Copy a 32x5 rectangle of tile IDs (buffer at unk_2018A00) into background
 * tile block 2, starting at column 0, row 15. */
void copy_background_tile_block2(void) {
    call_CopyBackgroundTiles_sub_8039180(COPY_START_COLUMN, COPY_START_ROW, COPY_BG_BLOCK, A_unk_2018A00,
                                         COPY_WIDTH_TILES, COPY_HEIGHT_TILES);
}

/* bg_copyBlock2Rows15To19_8039180(): no arguments. The callee's wrapper changes r4 and r5, so the
 * adapter saves them on entry and restores them on return, as the original's
 * push/pop does. */
Next bg_copyBlock2Rows15To19_8039180(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_background_tile_block2();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t3_decrementRenderInfo14 ── */
/* t3_decrementRenderInfo14: 08039198-08039570 THUMB, bn6f asm03_1_1.s:1275 Decrements the 16-bit
 * counter at +0x14 of the render info block by 9. */
#define RENDER_INFO_COUNTER_OFFSET 0x14
#define RENDER_INFO_COUNTER_STEP   9

RenderInfoDecrementResult decrement_render_info_counter(void) {
    RenderInfoDecrementResult out;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 before = render_info->BG1ScrollXAlt;
    u32 after = before - RENDER_INFO_COUNTER_STEP;

    render_info->BG1ScrollXAlt = after;

    out.result = after;
    out.render_info = (uintptr_t)render_info;
    out.before = before;
    return out;
}

Next t3_decrementRenderInfo14(void) {
    RenderInfoDecrementResult res = decrement_render_info_counter();
    RETURN_TO_CALLER();
}

/* ── game_resetStateAndSetMode_8039570 ── */
void zero_fill_by_word(u32 dest, u32 size);

enum {
    STATE_BLOCK_SIZE_game_resetStateAndSetMode_8039570 = 0x1B0, /* bytes cleared at eS200A290 */
    MAIN_JUMPTABLE_AFTER_RESET = 0x18,                          /* main jumptable entry selected by the reset */
    INITIAL_WORD_200A2B4 = 8,
    INITIAL_WORD_200A2B6 = 0xB
};

/* Start of the state block at eS200A290, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u8 ResetParam;
    u8 pad_15[2];
    u8 FromAltEntry;
} ResetStateBlock;

/* Clear the game state block, select the main jumptable entry that follows a reset,
 * store the two parameters in the state block, and initialise its two 16-bit mode fields. */
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry) {
    zero_fill_by_word(A_eS200A290, STATE_BLOCK_SIZE_game_resetStateAndSetMode_8039570);

    u8 *jumptable_index = eToolkit.MainJumptableIndexPtr;
    *jumptable_index = MAIN_JUMPTABLE_AFTER_RESET;

    ResetStateBlock *state = (ResetStateBlock *)&eS200A290;
    state->ResetParam = reset_param;
    state->FromAltEntry = from_alt_entry;
    word_200A2B4 = INITIAL_WORD_200A2B4;
    word_200A2B6 = INITIAL_WORD_200A2B6;

    /* callers of the alternate entry get the last mode value and the jumptable index address */
    ResetStateResult result = {INITIAL_WORD_200A2B6, (uintptr_t)jumptable_index};
    return result;
}

/* game_resetStateAndSetMode_8039570: normal call, reset param 0, not the alt entry. */
Next game_resetStateAndSetMode_8039570(void) {
    reset_state_and_set_mode(0, 0);
    RETURN_TO_CALLER();
}

/* The original pushes {r4-r7,lr} at this label and its own final pop returns to the entry lr, so the
 * return goes through RETURN_TO_CALLER and the caller's frame is left alone. */
Next loc_8039578(void) {
    ResetStateResult result = reset_state_and_set_mode((u8)R0, 1);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── cb_80395A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2;
    bool z, n;
} call_IsCurSubsystemInUse_result;
/* register form: generated wrapper: IsCurSubsystemInUse has no typed C interface yet */
static inline call_IsCurSubsystemInUse_result call_IsCurSubsystemInUse(void) {
    GUEST_CALL(IsCurSubsystemInUse);
    return (call_IsCurSubsystemInUse_result){R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline void call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
}

/* Calls a guest state handler through its code address (the original's mov lr, pc; bx r0).
 * register form: the handler is reached only by its code address and reads the dispatcher's
 * register state (r1 = state index, r5 = eS200A290). The original's push/pop restores r4-r7
 * afterwards, so they are saved on entry and written back after the call. */
static void call_state_handler_cb_80395A4(u32 handler_addr, u32 state_index) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = state_index;
    R5 = A_eS200A290;
    GUEST_CALL_ADDR(handler_addr);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Runs the current battle subsystem state's handler, then, if the subsystem is idle,
 * starts the custom chip cursor (0xDA, mode 2). */
static void run_subsystem_callback(void) {
    u32 state_index = LD8(A_eS200A290 + oS200A290_StateOffset);
    u32 handler_addr = off_80395C8[state_index / sizeof(*off_80395C8)];

    call_state_handler_cb_80395A4(handler_addr, state_index);

    /* IsCurSubsystemInUse: Z clear while a subsystem is busy (the original's bne skips the cursor then). */
    if (call_IsCurSubsystemInUse().z) {
        call_battleObject_setupCustomChipCursorState_803C59C(0xDA, 2);
    }
}

/* cb_80395A4: 080395A4-080395E4 THUMB, bn6f asm03_1_1.s:1421 */
Next cb_80395A4(void) {
    run_subsystem_callback();
    RETURN_TO_CALLER();
}

/* ── init_textScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: save_validateInfoBlockFromSram_803FA42 has no typed C interface yet */
static inline void call_save_validateInfoBlockFromSram_803FA42(void) {
    GUEST_CALL(save_validateInfoBlockFromSram_803FA42);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_textScene(void) {
    hide_chatbox_visible();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_textScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_init_textScene(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_init_textScene(void) {
    clear_render_mosaic_size();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_init_textScene(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_init_textScene(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void load_initial_graphics(void);
/* generated wrapper: copyData_803B216 calls its typed function load_initial_graphics directly (C values, no guest registers) */
static inline void call_copyData_803B216_init_textScene(void) {
    load_initial_graphics();
}

typedef struct {
    u32 r5;
} call_chatbox_buildTextRecordTable_803BEC0_result_init_textScene;
/* register form: generated wrapper: chatbox_buildTextRecordTable_803BEC0 has no typed C interface yet */
static inline call_chatbox_buildTextRecordTable_803BEC0_result_init_textScene
call_chatbox_buildTextRecordTable_803BEC0_init_textScene(void) {
    GUEST_CALL(chatbox_buildTextRecordTable_803BEC0);
    return (call_chatbox_buildTextRecordTable_803BEC0_result_init_textScene){R5};
}

ListRefreshResult load_two_lists(ListRecord *address);
/* generated wrapper: list_loadTwoListsAndCounts_803BA28 calls its typed function load_two_lists directly (C values, no guest registers) */
static inline u32 call_sub_803BA28_init_textScene(ListRecord *address) {
    return load_two_lists(address).bytes_left;
}

typedef struct {
    u32 r1, r2, r3;
    Rec_init_text_scene_storeBase *r5;
    u32 r10;
    bool c, v;
} call_music_80005F2_result_init_textScene;
/* register form: generated wrapper: music_80005F2 has no typed C interface yet */
static inline call_music_80005F2_result_init_textScene call_music_80005F2_init_textScene(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(music_80005F2);
    return (call_music_80005F2_result_init_textScene){
        R1, R2, R3, G(Rec_init_text_scene_storeBase, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 read_status_byte(void);
typedef struct {
    bool z;
    bool n;
} call_submenu_readResultFlagByte_803C3E0_result_init_textScene;
/* generated wrapper: submenu_readResultFlagByte_803C3E0 calls its typed function read_status_byte directly (C values, no guest registers) */
static inline call_submenu_readResultFlagByte_803C3E0_result_init_textScene
call_submenu_readResultFlagByte_803C3E0_init_textScene(void) {
    u32 result = read_status_byte();
    return (call_submenu_readResultFlagByte_803C3E0_result_init_textScene){result == 0, (s32)result < 0};
}

/* init_textScene: 080395E4-08039630 THUMB, bn6f asm03_1_1.s:1463. Brings up the text scene: runs the
 * setup calls, then writes a two-byte mode record to the pointer left in r5 by the music call. */
u32 init_text_scene(void) {
    call_save_validateInfoBlockFromSram_803FA42();
    call_chatbox_8040818_init_textScene();

    call_SetRenderInfoLCDControl_init_textScene(0x40);
    call_renderInfo_8001788_init_textScene();
    call_renderInfo_80017A0_init_textScene();

    call_toolkit_applyOverlayPalette_80015FC_init_textScene(0x11);
    call_resetAllGraphicsState_8005F40_init_textScene();
    call_copyData_803B216_init_textScene();

    /* The text record table's r5 is the input to list_loadTwoListsAndCounts_803BA28. */
    u32 recordTable = call_chatbox_buildTextRecordTable_803BEC0_init_textScene().r5;
    u32 sceneR2 = call_sub_803BA28_init_textScene(G(ListRecord, recordTable));

    /* The music call leaves its r5 result as the store base. */
    Rec_init_text_scene_storeBase *storeBase = call_music_80005F2_init_textScene(0x22, sceneR2).r5;

    /* Menu result selects the mode byte: 8 normally, 0x10 when Z is set. */
    call_submenu_readResultFlagByte_803C3E0_result_init_textScene submenu =
        call_submenu_readResultFlagByte_803C3E0_init_textScene();
    u32 modeByte = 8;
    if (submenu.z) {
        modeByte = 0x10;
    }

    storeBase->unk_00 = modeByte;
    storeBase->unk_01 = 0;

    /* Flags the adapter must reproduce:
     * taken branch (Z clear): Z=0, N from the submenu result;
     * fall-through (Z set): Z=1, N=0, from mov r7,#0. */
    if (submenu.z) {
        return 0;
    }
    return submenu.n ? 0x80000000u : 1u;
}

/* init_textScene(void): r7 r8 r9 r11 r12 in; nz set from the flag value. */
Next init_textScene(void) {
    u32 flagValue = init_text_scene();
    RETURN_TO_CALLER();
}

/* ── init_videoSystemsReset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_init_videoSystemsReset(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_init_videoSystemsReset(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_init_videoSystemsReset(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_init_videoSystemsReset(void) {
    copy_init_data_blocks();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_videoSystemsReset(void) {
    hide_chatbox_visible();
}

void startScreen_clear_and_reset_index(void);
/* generated wrapper: startScreen_init_802F530 calls its typed function startScreen_clear_and_reset_index directly (C values, no guest registers) */
static inline void call_startScreen_init_802F530_init_videoSystemsReset(void) {
    startScreen_clear_and_reset_index();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_videoSystemsReset(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

enum {
    LCD_CONTROL_OBJ_1D_MAPPING = 0x40 /* DISPCNT value: 1D sprite tile mapping, all layers off */
};

/* Reset the video systems: clear VRAM and the GFX buffer, copy the default
 * memory tables, set up the chatbox and start screen, then blank the display
 * through the LCD control value. Does nothing while a screen fade is running. */
void reset_video_systems(void) {
    if (call_IsScreenFadeActive_init_videoSystemsReset()) { /* a fade is still running: skip the reset */
        return;
    }
    call_zeroFillVRAM_init_videoSystemsReset();
    call_ZeroFillGFX30025c0_init_videoSystemsReset();
    call_copyMemory_8001850_init_videoSystemsReset();
    call_chatbox_8040818_init_videoSystemsReset();
    call_startScreen_init_802F530_init_videoSystemsReset();
    call_SetRenderInfoLCDControl_init_videoSystemsReset(LCD_CONTROL_OBJ_1D_MAPPING);
}

/* init_videoSystemsReset: nothing to read in or pass back. */
Next init_videoSystemsReset(void) {
    reset_video_systems();
    RETURN_TO_CALLER();
}

/* ── battle_dispatchModeAndRunUpdates ── */
void reset_gfx_and_branch_state(Rec_reset_gfx_and_branch_state_state *state, u32 script_context);
RenderInfoAdvance advance_script_after_fade(u32 dispatch_context, NetworkScriptState *state);
CmpOperands_sub_8039734 menu_fade_step(u32 r2, u32 r4, u32 r5);
void submenu_fade_wait_step(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenuState);
void battle_submenu_waitFadeThenDraw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu);
void submenu_update_fade_and_draw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu);
void battle_submenuWaitFadeSetMode4(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu_state);
void run_object_state_handler_dispatchByStateByte2_8039846(Rec_run_object_state_handler_object_5 *object);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);

/* Battle modes: the mode byte of the battle state is a byte offset into the
 * handler table (bn6f off_8039674). */
enum {
    MODE_RESET_GFX = 0x0,
    MODE_ADVANCE_SCRIPT = 0x4,
    MODE_CHOICE_INPUT = 0x8,
    MODE_WAIT_FADE_SET_MODE_0C = 0xC,
    MODE_WAIT_FADE_SET_MODE_10 = 0x10,
    MODE_UPDATE_FADE_AND_DRAW = 0x14,
    MODE_WAIT_FADE_SET_MODE_4 = 0x18,
    MODE_DISPATCH_BY_STATE_BYTE = 0x1C
};

/* Run the current battle mode's handler, then the per-frame entity and
 * E-structure sprite updates. The handlers each view the same state record
 * through their own layout. */
void run_battle_mode_and_updates(Rec_run_battle_mode_and_updates_battle_state *battle_state,
                                 Rec_reset_gfx_and_branch_state_state *reset_state, NetworkScriptState *script_state,
                                 Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu_state,
                                 Rec_run_object_state_handler_object_5 *object_state, u32 menu_step_value,
                                 u32 script_context, u32 state_address) {
    switch (battle_state->unk_01) {
    case MODE_RESET_GFX:
        reset_gfx_and_branch_state(reset_state, script_context);
        break;
    case MODE_ADVANCE_SCRIPT:
        advance_script_after_fade(script_context, script_state);
        break;
    case MODE_CHOICE_INPUT:
        menu_fade_step(menu_step_value, script_context, state_address);
        break;
    case MODE_WAIT_FADE_SET_MODE_0C:
        submenu_fade_wait_step(submenu_state);
        break;
    case MODE_WAIT_FADE_SET_MODE_10:
        battle_submenu_waitFadeThenDraw(submenu_state);
        break;
    case MODE_UPDATE_FADE_AND_DRAW:
        submenu_update_fade_and_draw(submenu_state);
        break;
    case MODE_WAIT_FADE_SET_MODE_4:
        battle_submenuWaitFadeSetMode4(submenu_state);
        break;
    case MODE_DISPATCH_BY_STATE_BYTE:
        run_object_state_handler_dispatchByStateByte2_8039846(object_state);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    run_all_update_handlers();
    update_estruct_sprites();
}

/* battle_dispatchModeAndRunUpdates: 08039658-0803966C THUMB, bn6f asm03_1_1.s:1521 */
Next battle_dispatchModeAndRunUpdates(void) {
    /* The original saves r4-r7 with push/pop; the sprite pass also leaves
     * r8, r9 and r12 to its caller to keep. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    run_battle_mode_and_updates(G(Rec_run_battle_mode_and_updates_battle_state, R5),
                                G(Rec_reset_gfx_and_branch_state_state, R5), G(NetworkScriptState, R5),
                                G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5),
                                G(Rec_run_object_state_handler_object_5, R5), R2, R4, R5);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── init_resetGfxAndBranchState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_init_resetGfxAndBranchState(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_init_resetGfxAndBranchState(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_resetGfxAndBranchState(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_init_resetGfxAndBranchState(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_init_resetGfxAndBranchState(void) {
    clear_render_mosaic_size();
}

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C_init_resetGfxAndBranchState(void) {
    clear_work_buffers();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_init_resetGfxAndBranchState(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_init_resetGfxAndBranchState(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

void load_initial_graphics(void);
/* generated wrapper: copyData_803B216 calls its typed function load_initial_graphics directly (C values, no guest registers) */
static inline void call_copyData_803B216(void) {
    load_initial_graphics();
}

void stub_return_to_caller(void);
/* generated wrapper: nullsub_803C2EC calls its typed function stub_return_to_caller directly (C values, no guest registers) */
static inline void call_sub_803C2EC(void) {
    stub_return_to_caller();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_init_resetGfxAndBranchState(void) {
    reset_entity_records();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_init_resetGfxAndBranchState(void) {
    hide_chatbox_visible();
}

u32 load_emotion_table(u32 last_value);

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);
/* generated wrapper: chatbox_dispatchNetworkScript_803BB2C calls its typed function run_chatbox_script_for_state directly (C values, no guest registers) */
static inline void call_chatbox_dispatchNetworkScript_803BB2C_init_resetGfxAndBranchState(u32 scriptIdx, u32 r4) {
    run_chatbox_script_for_state(scriptIdx, r4);
}

enum {
    INIT_LCD_CONTROL = 0x1F40,    /* display control value for the fresh scene */
    INIT_OVERLAY_PALETTE = 0x11,  /* overlay palette entry applied at init */
    INIT_FADE_TYPE = 8,           /* screen fade type started at init */
    INIT_FADE_STEP = 0x10,        /* step value of that fade */
    INIT_MODE = 3,                /* mode byte set by every init */
    STEP_AFTER_LINK_SCRIPT = 4,   /* next step after the link script */
    STEP_AFTER_REMOTE_SCRIPT = 8, /* next step after the remote script */
    STEP_LOCAL = 0x1C             /* next step when no script is dispatched */
};

/* Reset graphics, screen and battle records, then choose the next battle step
 * from the link and remote flags (unk_14 and unk_17). */
void reset_gfx_and_branch_state(Rec_reset_gfx_and_branch_state_state *state, u32 script_context) {
    call_resetAllGraphicsState_8005F40_init_resetGfxAndBranchState();
    call_ZeroFillGFX30025c0_init_resetGfxAndBranchState();
    call_SetRenderInfoLCDControl_init_resetGfxAndBranchState(INIT_LCD_CONTROL);
    call_renderInfo_8001788_init_resetGfxAndBranchState();
    call_renderInfo_80017A0_init_resetGfxAndBranchState();
    call_cleareMemory_802FF2C_init_resetGfxAndBranchState();
    call_toolkit_applyOverlayPalette_80015FC_init_resetGfxAndBranchState(INIT_OVERLAY_PALETTE);
    call_SetScreenFade_init_resetGfxAndBranchState(INIT_FADE_TYPE, INIT_FADE_STEP);
    call_copyData_803B216();
    call_sub_803C2EC();
    call_battle_resetEStructRecords_8046664_init_resetGfxAndBranchState();
    call_chatbox_8040818_init_resetGfxAndBranchState();

    state->unk_05 = INIT_MODE;

    if (state->unk_14 != 0) {
        /* Network session: load the emotion table and dispatch the link script. */
        load_emotion_table(0);
        call_chatbox_dispatchNetworkScript_803BB2C_init_resetGfxAndBranchState(state->unk_14, script_context);
        state->unk_01 = STEP_AFTER_LINK_SCRIPT;
    } else if (state->unk_17 != 0) {
        /* Remote side ready: load the emotion table and dispatch the stored script. */
        load_emotion_table(0);
        call_chatbox_dispatchNetworkScript_803BB2C_init_resetGfxAndBranchState(state->unk_04, script_context);
        state->unk_01 = STEP_AFTER_REMOTE_SCRIPT;
    } else {
        /* Local-only path: no script. */
        state->unk_01 = STEP_LOCAL;
        state->unk_02 = 0;
    }
}

/* The original leaves C and V from its last callee (the chatbox call or the
 * dispatch call), so the adapter does not set flags. Result registers and
 * r4-r7 are left as the callees and the epilogue leave them. */
Next init_resetGfxAndBranchState(void) {
    reset_gfx_and_branch_state(G(Rec_reset_gfx_and_branch_state_state, R5), R4);
    RETURN_TO_CALLER();
}

/* ── network_advanceScriptAfterFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_network_advanceScriptAfterFade(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 r4);

void draw_counter_pair(void);
/* generated wrapper: sprite_drawTwoBcdNumbers3Digit calls its typed function draw_counter_pair directly (C values, no guest registers) */
static inline void call_sprite_drawTwoBcdNumbers3Digit(void) {
    draw_counter_pair();
}

RenderInfoAdvance advance_field14_by_10(void);

/* Network screen state, layout as this function uses it. */

enum {
    NETWORK_SCRIPT_GATE_FLAG = 8,     /* chatbox event flag needed before the script runs */
    NETWORK_STATE_SCRIPT_STARTED = 8, /* state entered once the script is dispatched */
    FADE_ACTIVE = 1,                  /* screen fade slot still running */
    RENDER_INFO_FIELD14_STEP = 0x10   /* amount the render info field advances each update */
};

/* Once the screen fade is over and the chatbox flag is set, start the network
 * chatbox script and move to the next state. Every update then draws the two
 * BCD counters and advances the render info field. */
RenderInfoAdvance advance_script_after_fade(u32 dispatch_context, NetworkScriptState *state) {
    if (screen_fade_active_flag() != FADE_ACTIVE) {
        if (!call_chatbox_mask_eFlags2009F38_network_advanceScriptAfterFade(NETWORK_SCRIPT_GATE_FLAG)) {
            state->unk_14 = 0;
            run_chatbox_script_for_state(0, dispatch_context);
            state->State = NETWORK_STATE_SCRIPT_STARTED;
        }
    }

    call_sprite_drawTwoBcdNumbers3Digit();
    return advance_field14_by_10();
}

/* sub_803970C: the pop restores r4-r7 to their entry values, so the adapter writes those back. */
Next network_advanceScriptAfterFade(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    RenderInfoAdvance advance = advance_script_after_fade(entry_r4, G(NetworkScriptState, entry_r5));
    R4 = entry_r4, R5 = entry_r5;
    R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_handleChoiceInput_8039734 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_8039734(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct {
    u32 r0, r2, r4, r5, r10;
} call_sub_803995C_result;
/* register form: generated wrapper: menu_readChoiceCursorInput_803995C has no typed C interface yet */
static inline call_sub_803995C_result call_sub_803995C(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(menu_readChoiceCursorInput_803995C);
    return (call_sub_803995C_result){R0, R2, R4, R5, R10};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_sub_8039734;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8039734 call_PlaySoundEffect_sub_8039734(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8039734){R1, R2, R3, R4, R5, R6, R7, R10};
}

typedef struct {
    SubMenu *r5;
} call_SetScreenFade_result_sub_8039734;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8039734 call_SetScreenFade_sub_8039734(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8039734){G(SubMenu, R5)};
}

typedef struct {
    u32 r2, r3, r4, r5;
} call_submenu_drawNumbersAndCursor_result_sub_8039734;
/* register form: generated wrapper: submenu_drawNumbersAndCursor has no typed C interface yet */
static inline call_submenu_drawNumbersAndCursor_result_sub_8039734 call_submenu_drawNumbersAndCursor_sub_8039734(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_drawNumbersAndCursor);
    return (call_submenu_drawNumbersAndCursor_result_sub_8039734){R2, R3, R4, R5};
}

typedef struct {
    u32 r1, r2, r3;
    bool z, n, c, v;
} call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039734;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039734
call_chatbox_dispatchNetworkScript_803BB2C_sub_8039734(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039734){
        R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Menu bytes in the struct at r5 (offsets from the original [r5+n] accesses). */
#define MENU_PHASE_BYTE      1 /* [r5+1]: phase this step moves the menu to */
#define MENU_SELECTION_BYTE  4 /* [r5+4]: current menu choice */
#define MENU_LAST_DRAWN_BYTE 6 /* [r5+6]: choice drawn last time */

#define FADE_OUT_FROM 0x0C
#define FADE_OUT_TO   0x10

/* Callees can change r2, r4 and r5, so the values are threaded through this struct. */
typedef struct {
    u32 r2;
    u32 r4;
    u32 r5;
} MenuRegs;

/* Operands of a CMP that leaves C and V as requested (N and Z are clobbered). */

static CmpOperands_sub_8039734 cmp_operands_for_cv_sub_8039734(bool carry, bool overflow) {
    CmpOperands_sub_8039734 ops;
    if (carry) {
        ops.lhs = overflow ? 0x80000000u : 0u;
        ops.rhs = overflow ? 1u : 0u;
    } else {
        ops.lhs = overflow ? 0x7FFFFFFFu : 0u;
        ops.rhs = overflow ? 0x80000000u : 1u;
    }
    return ops;
}

/* Play a menu sound effect. */
static void play_menu_sound(MenuRegs *g, u32 sound) {
    call_PlaySoundEffect_result_sub_8039734 snd = call_PlaySoundEffect_sub_8039734(sound, g->r2);
    g->r2 = snd.r2;
    g->r4 = snd.r4;
    g->r5 = snd.r5;
}

/* Start the screen fade-out. */
static void start_menu_fade(MenuRegs *g) {
    g->r5 = (u32)(uintptr_t)call_SetScreenFade_sub_8039734(FADE_OUT_FROM, FADE_OUT_TO).r5;
}

/* A choice was confirmed: play the select sound, fade out and set the next phase.
 * A second select sound plays when the selection is 1. */
static void confirm_selection(MenuRegs *g) {
    play_menu_sound(g, SOUND_SELECT_67);

    u8 selection = LD8(g->r5 + MENU_SELECTION_BYTE);
    if (selection == 1) {
        play_menu_sound(g, SOUND_SELECT_67);
        start_menu_fade(g);
        ST8(g->r5 + MENU_PHASE_BYTE, 0x10);
    } else if (selection == 2) {
        play_menu_sound(g, SOUND_SELECT_67);
        start_menu_fade(g);
        ST8(g->r5 + MENU_PHASE_BYTE, 0x14);
    } else {
        start_menu_fade(g);
        ST8(g->r5 + MENU_PHASE_BYTE, 0x0C);
    }
}

/* One step of the menu: handle a fade-related result, redraw, and dispatch
 * the network script when the selection changed. Returns the CMP operands
 * that reproduce the flags left by the original's final compare. */
CmpOperands_sub_8039734 menu_fade_step(u32 r2, u32 r4, u32 r5) {
    MenuRegs g = {r2, r4, r5};
    CmpOperands_sub_8039734 equal_flags = {0, 0}; /* equal CMP: C=1, V=0 */

    /* Only act while the screen fade is active. */
    if (!call_IsScreenFadeActive_sub_8039734()) {
        call_sub_803995C_result fade = call_sub_803995C(g.r2, g.r5);
        g.r2 = fade.r2;
        g.r4 = fade.r4;
        g.r5 = fade.r5;

        if (fade.r0 == 1) {
            /* Unselect: play the sound, fade out and set phase 0x18. */
            play_menu_sound(&g, SOUND_UNSELECT_68);
            start_menu_fade(&g);
            ST8(g.r5 + MENU_PHASE_BYTE, 0x18);
        } else if (fade.r0 == 2 || fade.r0 == 3) {
            confirm_selection(&g);
        }
    }

    call_submenu_drawNumbersAndCursor_result_sub_8039734 draw = call_submenu_drawNumbersAndCursor_sub_8039734(g.r5);
    g.r2 = draw.r2;
    g.r4 = draw.r4;
    g.r5 = draw.r5;

    u8 selection = LD8(g.r5 + MENU_SELECTION_BYTE);
    u8 last_drawn = LD8(g.r5 + MENU_LAST_DRAWN_BYTE);
    if (selection == last_drawn) {
        return equal_flags;
    }

    /* Selection changed: the network script's flags are the ones left behind. */
    call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039734 chat =
        call_chatbox_dispatchNetworkScript_803BB2C_sub_8039734(selection, g.r4, g.r5);
    return cmp_operands_for_cv_sub_8039734(chat.c, chat.v);
}

/* submenu_handleChoiceInput_8039734(r2, r4, r5) -> flags C and V */
Next submenu_handleChoiceInput_8039734(void) {
    CmpOperands_sub_8039734 flags = menu_fade_step(R2, R4, R5);
    SET_FLAGS_CMP(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── submenu_drawNumbersAndCursor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_counter_pair(void);
/* generated wrapper: sprite_drawTwoBcdNumbers3Digit calls its typed function draw_counter_pair directly (C values, no guest registers) */
static inline void call_sprite_drawTwoBcdNumbers3Digit_submenu_drawNumbersAndCursor(void) {
    draw_counter_pair();
}

/* register form: generated wrapper: renderInfo_advanceField14By10 has no typed C interface yet */
static inline void call_renderInfo_advanceField14By10_submenu_drawNumbersAndCursor(void) {
    GUEST_CALL(renderInfo_advanceField14By10);
}

u32 draw_animated_cursor_frame(u32 x_pos, u32 base_bits, u32 frame_step, u32 layer, u32 attr2_bits,
                               Rec_draw_animated_cursor_frame_cursor_addr *cursor);
/* generated wrapper: submenu_drawAnimatedCursorFrame_803BC02 calls its typed function draw_animated_cursor_frame directly (C values, no guest registers) */
static inline void call_submenu_drawAnimatedCursorFrame_803BC02(u32 x_pos, u32 base_bits, u32 frame_step, u32 layer,
                                                                u32 attr2_bits,
                                                                Rec_draw_animated_cursor_frame_cursor_addr *cursor) {
    draw_animated_cursor_frame(x_pos, base_bits, frame_step, layer, attr2_bits, cursor);
}

/* Draws the two BCD numbers, then the animated cursor for the currently selected row of the submenu. */
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu) {
    call_sprite_drawTwoBcdNumbers3Digit_submenu_drawNumbersAndCursor();

    call_renderInfo_advanceField14By10_submenu_drawNumbersAndCursor();

    u8 row = LD8((u32)(uintptr_t)submenu + 4);
    u32 cursor_y = (u32)row * 0x10 + 0x1C;

    /* Last call of the function, so its flags (c, v) are the function's flags. */
    call_submenu_drawAnimatedCursorFrame_803BC02(0x38, cursor_y, 1, 0, 0, submenu);
}

/* submenu_drawNumbersAndCursor(r5 = submenu) */
Next submenu_drawNumbersAndCursor(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    draw_numbers_and_cursor(G(Rec_draw_animated_cursor_frame_cursor_addr, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_submenuWaitFadeSetMode0C_80397DC ── */
u32 screen_fade_active_flag(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C(void) {
    clear_work_buffers();
}

enum {
    SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode0C_80397DC =
        0x0C /* submenu mode entered once the screen fade is over */
};

/* Once the screen fade has finished, clear the shared work buffers and set the
 * submenu to its next mode with the following byte zeroed. The numbers and
 * cursor are drawn every frame, fading or not. */
void submenu_fade_wait_step(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenuState) {
    if (screen_fade_active_flag() != 1) { /* 1 means the fade is still running */
        call_cleareMemory_802FF2C();
        submenuState->unk_00 = SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode0C_80397DC;
        submenuState->unk_01 = 0;
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenuState);
}

/* battle_submenuWaitFadeSetMode0C_80397DC: r5 = submenu state pointer.
 * The final flags and r2/r3 come from the draw routine, which runs last. */
Next battle_submenuWaitFadeSetMode0C_80397DC(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    submenu_fade_wait_step(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_submenuWaitFadeSetMode10_80397F6 ── */
u32 screen_fade_active_flag(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

enum {
    SCREEN_FADE_RUNNING_battle_submenuWaitFadeSetMode10_80397F6 = 1,
    SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode10_80397F6 = 0x10
};

void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C_battle_submenuWaitFadeSetMode10_80397F6(void) {
    clear_work_buffers();
}

/* Clears the shared work buffers and puts the submenu in its start-up mode. */
static void battle_submenu_resetState(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu) {
    call_cleareMemory_802FF2C_battle_submenuWaitFadeSetMode10_80397F6();
    submenu->unk_08 = 0;
    submenu->unk_0A = 0;
    submenu->unk_00 = SUBMENU_MODE_AFTER_FADE_battle_submenuWaitFadeSetMode10_80397F6;
    submenu->unk_01 = 0;
}

/* While the screen fade is running, do nothing but draw.
 * Once it has finished, reset the submenu state first, then draw. */
void battle_submenu_waitFadeThenDraw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING_battle_submenuWaitFadeSetMode10_80397F6) {
        battle_submenu_resetState(submenu);
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenu);
}

/* battle_submenuWaitFadeSetMode10_80397F6: r5 = submenu -> (flags and registers left by the draw call) */
Next battle_submenuWaitFadeSetMode10_80397F6(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    battle_submenu_waitFadeThenDraw(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_updateFadeAndDraw ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_work_buffers(void);
/* generated wrapper: cleareMemory_802FF2C calls its typed function clear_work_buffers directly (C values, no guest registers) */
static inline void call_cleareMemory_802FF2C_submenu_updateFadeAndDraw(void) {
    clear_work_buffers();
}

u32 screen_fade_active_flag(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

/* submenu_updateFadeAndDraw: 08039816-08039830 THUMB, bn6f asm03_1_1.s:1756
 * Unless the screen fade flag reads 1, clear the work buffers and reset the
 * submenu's two state bytes (0x14 and 0). Then redraw the submenu numbers and
 * cursor. */
#define SUBMENU_STATE_RESET 0x14

void submenu_update_fade_and_draw(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu) {
    if (screen_fade_active_flag() != 1) {
        call_cleareMemory_802FF2C_submenu_updateFadeAndDraw();
        submenu->unk_00 = SUBMENU_STATE_RESET;
        submenu->unk_01 = 0;
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenu);
}

/* submenu_updateFadeAndDraw: r5 = submenu state pointer. r4 and r5 are kept across the draw. */
Next submenu_updateFadeAndDraw(void) {
    u32 saved_r4 = R4;
    u32 saved_submenu = R5;
    submenu_update_fade_and_draw(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = saved_r4;
    R5 = saved_submenu;
    RETURN_TO_CALLER();
}

/* ── battle_submenuWaitFadeSetMode4_8039830 ── */
u32 screen_fade_active_flag(void);
void clear_work_buffers(void);
void draw_numbers_and_cursor(Rec_draw_animated_cursor_frame_cursor_addr *submenu);

/* Battle submenu, fade-wait step: once no screen fade is running, clear the
 * shared work buffers and set the submenu's mode byte to 4. The numbers and
 * cursor are drawn every time. */
enum { SCREEN_FADE_RUNNING = 1, SUBMENU_MODE_AFTER_FADE = 4 };

void battle_submenuWaitFadeSetMode4(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr *submenu_state) {
    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING) {
        clear_work_buffers();
        submenu_state->unk_00 = SUBMENU_MODE_AFTER_FADE;
    }
    draw_numbers_and_cursor((Rec_draw_animated_cursor_frame_cursor_addr *)submenu_state);
}

/* battle_submenuWaitFadeSetMode4_8039830(r5 = submenu state ptr) */
Next battle_submenuWaitFadeSetMode4_8039830(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    battle_submenuWaitFadeSetMode4(G(Rec_battle_submenuWaitFadeSetMode4_submenu_state_ptr, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── dispatchByStateByte2_8039846 ── */
/* Object state handler dispatch: the object's state byte is a byte offset into
 * the three-entry handler table. */

void init_obj_bg2_display_mode(ObjBg2Object *obj, BattleObject *obj_address);
SelectFadeResult select_fade_to_state8(u32 eventSoundArg, SelectFadeObject *object);
void reset_battle_display(u32 scriptContext, DisplaySetupRecord *record);

enum {
    STATE_INIT_DISPLAY = 0,
    STATE_WAIT_SELECT_FADE = 4,
    STATE_RESET_DISPLAY = 8,
};

/* Values handed to the handlers when the dispatcher is called from C. */
#define DEFAULT_SELECT_SOUND_ARG 0
#define DEFAULT_SCRIPT_CONTEXT   0xFFFF0000

/* Run the handler for the object's current state. */
static void dispatch_object_state(Rec_run_object_state_handler_object_5 *object, u32 select_sound_arg,
                                  u32 script_context) {
    switch (object->unk_02) {
    case STATE_INIT_DISPLAY:
        init_obj_bg2_display_mode((ObjBg2Object *)object, (BattleObject *)object);
        break;
    case STATE_WAIT_SELECT_FADE:
        select_fade_to_state8(select_sound_arg, (SelectFadeObject *)object);
        break;
    case STATE_RESET_DISPLAY:
        reset_battle_display(script_context, (DisplaySetupRecord *)object);
        break;
    default: /* past the handler table: not a valid state */
        break;
    }
}

/* Look up the state handler for the object at 'object' and run it. */
void run_object_state_handler_dispatchByStateByte2_8039846(Rec_run_object_state_handler_object_5 *object) {
    dispatch_object_state(object, DEFAULT_SELECT_SOUND_ARG, DEFAULT_SCRIPT_CONTEXT);
}

/* dispatchByStateByte2_8039846(r5 = object) -> no results; r4-r7 are preserved */
Next dispatchByStateByte2_8039846(void) {
    u32 script_context = R4, object = R5, saved_r6 = R6, saved_r7 = R7, return_address = LR;
    dispatch_object_state(G(Rec_run_object_state_handler_object_5, object), R2, script_context);
    R4 = script_context;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── init_objBg2DisplayMode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_init_objBg2DisplayMode(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void store_object_field_28(BattleObject *object, u32 value);
/* generated wrapper: battleObject_setUseCounter_803BB7C calls its typed function store_object_field_28 directly (C values, no guest registers) */
static inline void call_battleObject_setUseCounter_803BB7C_init_objBg2DisplayMode(u32 value, BattleObject *object) {
    store_object_field_28(object, value);
}

/* layout as this function uses it */
enum {
    LCD_CONTROL_OBJ_BG1_1D = 0x1240, /* OBJ and BG1 shown, 1D object tile mapping */
    OBJ_BG2_INITIAL_STATE = 4
};

/* Sets up the OBJ/BG display mode for an object: applies the LCD control value,
 * raises its flag, clears its use counter, points it at its data and sets its
 * initial state. */
void init_obj_bg2_display_mode(ObjBg2Object *obj, BattleObject *obj_address) {
    call_SetRenderInfoLCDControl_init_objBg2DisplayMode(LCD_CONTROL_OBJ_BG1_1D);
    obj->unk_17 = 1;
    call_battleObject_setUseCounter_803BB7C_init_objBg2DisplayMode(0, obj_address);
    obj->Data = A_byte_80393A4;
    obj->State = OBJ_BG2_INITIAL_STATE;
}

/* init_objBg2DisplayMode: 08039864-08039888 THUMB
 * inputs: r5 (the object), r10 (toolkit, implicit)
 * outputs: r4-r7 and lr are preserved; r0/r1 are clobbered */
Next init_objBg2DisplayMode(void) {
    init_obj_bg2_display_mode(G(ObjBg2Object, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_selectFadeToState8 ── */
bool step_event_script(EventScriptObject *state, u32 soundArg);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SELECT_BUTTON_MASK = 1 << 2,
    SKIP_FADE_TYPE = 4,
    SKIP_FADE_STEP = 0xFF,
    FIRST_FADE_SLOT = 0,
    SKIP_SOUND_EFFECT = 0xD7,
    STATE_AFTER_SKIP_FADE = 8
};

/* The object that runs the event script; layout as this function uses it. */

/* Open the screen fade to state 8 when the Select button is pressed or when the
 * event script has finished running. Otherwise leave the object alone. */
SelectFadeResult select_fade_to_state8(u32 eventSoundArg, SelectFadeObject *object) {
    SelectFadeResult outcome = {0};

    /* Select skips the event script step and goes straight to the fade. */
    if ((eToolkit.JoypadPtr->Pressed & SELECT_BUTTON_MASK) == 0) {
        bool running = step_event_script((EventScriptObject *)object, eventSoundArg);
        if (running) {
            outcome.flags.lhs = running;
            outcome.flags.rhs = 0;
            return outcome;
        }
    }

    /* Fade the screen out; the sound effect is given the fade's parameter address. */
    outcome.fade = set_screen_fade(SKIP_FADE_TYPE, SKIP_FADE_STEP, FIRST_FADE_SLOT);
    outcome.flags = play_sound_effect(SKIP_SOUND_EFFECT, outcome.fade.fade_params);

    object->State = STATE_AFTER_SKIP_FADE;

    return outcome;
}

Next object_selectFadeToState8(void) {
    SelectFadeResult result = select_fade_to_state8(R2, G(SelectFadeObject, R5));
    R2 = result.fade.fade_params | (R2 & ~result.fade.done_mask);
    RETURN_TO_CALLER();
}

/* ── screen_setupDisplayAndStartFade_80398B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_80398B0(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl(lcd_control);
}

u32 run_chatbox_script_for_state(u32 scriptIdx, u32 scriptContext);
/* generated wrapper: chatbox_dispatchNetworkScript_803BB2C calls its typed function run_chatbox_script_for_state directly (C values, no guest registers) */
static inline void call_chatbox_dispatchNetworkScript_803BB2C_sub_80398B0(u32 scriptIdx, u32 scriptContext) {
    run_chatbox_script_for_state(scriptIdx, scriptContext);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_80398B0(void) {
    reset_entity_records();
}

void init_emotion_table(void);
/* generated wrapper: battle_initEStructRecordsFromList_803993A calls its typed function init_emotion_table directly (C values, no guest registers) */
static inline void call_sub_803993A_sub_80398B0(void) {
    init_emotion_table();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    BATTLE_DISPLAY_LCD_CONTROL = 0x1F40,
    BATTLE_FADE_TYPE = 0,
    BATTLE_FADE_STEP = 0x10,
    STATE_AFTER_FADE_START_screen_setupDisplayAndStartFade_80398B0 = 8,
};

/* layout as this function uses it */

/* Reset the battle display: set the LCD control, dispatch the record's chatbox
 * script, reset the E-structure records, then start the screen fade and move the
 * record to its next state with the sub-state cleared. */
void reset_battle_display(u32 scriptContext, DisplaySetupRecord *record) {
    call_SetRenderInfoLCDControl_sub_80398B0(BATTLE_DISPLAY_LCD_CONTROL);
    call_chatbox_dispatchNetworkScript_803BB2C_sub_80398B0(record->ScriptIndex, scriptContext);
    call_battle_resetEStructRecords_8046664_sub_80398B0();
    call_sub_803993A_sub_80398B0();
    /* The fade's scratch inputs and its result are not used here. */
    set_screen_fade(BATTLE_FADE_TYPE, BATTLE_FADE_STEP, 0);
    record->State = STATE_AFTER_FADE_START_screen_setupDisplayAndStartFade_80398B0;
    record->SubState = 0;
}

/* screen_setupDisplayAndStartFade_80398B0: the entry values the original saves and restores
 * are put back after the call. */
Next screen_setupDisplayAndStartFade_80398B0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    reset_battle_display(saved_r4, G(DisplaySetupRecord, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_stepEventScript ── */
DecResult decrement_use_counter(u32 *counter_addr);
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
void store_object_field_28(BattleObject *object, u32 value);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Commands of a battle event script. Any other value ends the script. */
enum {
    EVENT_CMD_INIT_EMOTION = 0,  /* 3 arguments */
    EVENT_CMD_SET_USE_COUNT = 1, /* 1 argument, then pauses the script */
    EVENT_CMD_END = 2,
    EVENT_CMD_SCREEN_FADE = 3, /* 2 arguments */
    EVENT_CMD_PLAY_SOUND = 4   /* 1 argument */
};

/* Word positions in a command, and the length of each command in words. */
enum {
    EVENT_WORD_COMMAND = 0,
    EVENT_WORD_ARG_1 = 1,
    EVENT_WORD_ARG_2 = 2,
    EVENT_WORD_ARG_3 = 3,

    INIT_EMOTION_WORDS = 4,
    SET_USE_COUNT_WORDS = 2,
    SCREEN_FADE_WORDS = 3,
    PLAY_SOUND_WORDS = 2
};

/* Run event script commands once the object's use counter allows it.
 * Returns false when the script has reached its end, true otherwise.
 * soundArg is the second value PlaySoundEffect takes; earlier commands replace it. */
bool step_event_script(EventScriptObject *state, u32 soundArg) {
    EventScriptObject *object = state;
    const u32 *cursor = object->cursor;
    bool running = true;

    if (decrement_use_counter(&object->useCounter).result != 0) {
        for (;;) {
            u32 command = cursor[EVENT_WORD_COMMAND];

            if (command == EVENT_CMD_INIT_EMOTION) {
                u32 kind = cursor[EVENT_WORD_ARG_1];
                u32 index = cursor[EVENT_WORD_ARG_2];

                soundArg = cursor[EVENT_WORD_ARG_3];
                init_emotion_table_entry(kind, index, soundArg);
                cursor += INIT_EMOTION_WORDS;
            } else if (command == EVENT_CMD_SET_USE_COUNT) {
                store_object_field_28((BattleObject *)object, cursor[EVENT_WORD_ARG_1]);
                cursor += SET_USE_COUNT_WORDS;
                break;
            } else if (command == EVENT_CMD_SCREEN_FADE) {
                /* the fade starts in the first slot (offset 0) */
                {
                    ScreenFadeResult fade = set_screen_fade(cursor[EVENT_WORD_ARG_1], cursor[EVENT_WORD_ARG_2], 0);
                    if (cursor[EVENT_WORD_ARG_1] != SCREEN_FADE_NONE) {
                        soundArg = fade.fade_params;
                    }
                }
                cursor += SCREEN_FADE_WORDS;
            } else if (command == EVENT_CMD_PLAY_SOUND) {
                play_sound_effect(cursor[EVENT_WORD_ARG_1], soundArg);
                cursor += PLAY_SOUND_WORDS;
            } else {
                /* end command: leave the cursor on it */
                running = false;
                break;
            }
        }
    }

    object->cursor = cursor;
    return running;
}

/* battle_stepEventScript(r5 = event state, r2) -> flags: Z set when the script has ended */
Next battle_stepEventScript(void) {
    bool running = step_event_script(G(EventScriptObject, R5), R2);
    SET_FLAGS_ADD((u32)running, 0); /* N/Z of the result, C and V clear */
    RETURN_TO_CALLER();
}

/* ── battle_initEStructRecordsFromList_803993A ── */
void reset_entity_records(void);
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

/* Table of emotion-table entries at dword_80394CC, 16 bytes each:
 *   word 0: type (2 terminates the table)
 *   word 1..3: kind, slot index and flags value of the entry to initialise */
enum { EMOTION_TABLE_END = 2 };

/* Reset the emotion records, then initialise each table entry up to the terminator.
 * Returns the flags value of the last entry, or last_value if the table has no entries. */
u32 load_emotion_table(u32 last_value) {
    const Rec_dword_80394CC *entry = dword_80394CC;

    reset_entity_records();

    while (entry->unk_00 != EMOTION_TABLE_END) {
        init_emotion_table_entry(entry->unk_04, entry->unk_08, entry->unk_0C);
        last_value = entry->unk_0C;
        entry++;
    }
    return last_value;
}

void init_emotion_table(void) {
    load_emotion_table(0);
}

/* battle_initEStructRecordsFromList_803993A -> r2 = flags value of the last table entry */
Next battle_initEStructRecordsFromList_803993A(void) {
    R2 = load_emotion_table(R2);
    RETURN_TO_CALLER();
}

/* ── menu_readChoiceCursorInput_803995C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_803995C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* The cursor bytes of a vertical menu, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 Cursor;     /* selected entry */
    u8 EntryCount; /* number of entries */
    u8 PrevCursor; /* cursor as it was before this frame's input */
} MenuChoiceState;

enum {
    MENU_KEY_A = 0x01,
    MENU_KEY_B = 0x02,
    MENU_KEY_START = 0x08,
    MENU_KEY_UP = 0x40,
    MENU_KEY_DOWN = 0x80,

    MENU_INPUT_NONE = 0,
    MENU_INPUT_B = 1,
    MENU_INPUT_A = 2,
    MENU_INPUT_START = 3
};

/* Handle one frame of input for a vertical menu: report a B/A/Start press, or
 * move the cursor with Up/Down, wrapping around at both ends.
 * sound_param is only handed on to PlaySoundEffect. */
u32 handle_menu_input_sub_803995C(SubMenu *menu, u32 sound_param) {
    MenuChoiceState *choice = (MenuChoiceState *)menu;

    choice->PrevCursor = choice->Cursor;

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    if (pressed & MENU_KEY_B) {
        return MENU_INPUT_B;
    }
    if (pressed & MENU_KEY_A) {
        return MENU_INPUT_A;
    }
    if (pressed & MENU_KEY_START) {
        return MENU_INPUT_START;
    }

    u32 repeated = eToolkit.JoypadPtr->LowSensitivityHeld;
    if (repeated & MENU_KEY_UP) {
        call_PlaySoundEffect_sub_803995C(SOUND_UNK_66, sound_param);
        s32 cursor = choice->Cursor - 1;
        choice->Cursor = cursor;
        if (cursor < 0) { /* wrap to the last entry */
            choice->Cursor = choice->EntryCount - 1;
        }
    } else if (repeated & MENU_KEY_DOWN) {
        call_PlaySoundEffect_sub_803995C(SOUND_UNK_66, sound_param);
        u32 cursor = choice->Cursor + 1;
        choice->Cursor = cursor;
        if (cursor >= choice->EntryCount) { /* wrap to the first entry */
            choice->Cursor = 0;
        }
    }
    return MENU_INPUT_NONE;
}

/* menu_readChoiceCursorInput_803995C(r2 = passed to the sound call, r5 = menu state) -> r0 = MENU_INPUT_* */
Next menu_readChoiceCursorInput_803995C(void) {
    R0 = handle_menu_input_sub_803995C(G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSubStateStep_80399CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2;
    bool c, v;
} call_sub_803CB78_result;
/* register form: generated wrapper: ow_syncJackInPairTableIfByteIs7_803CB78 has no typed C interface yet */
static inline call_sub_803CB78_result call_sub_803CB78(void) {
    GUEST_CALL(ow_syncJackInPairTableIfByteIs7_803CB78);
    return (call_sub_803CB78_result){R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_sprite_tryLoadGFXAnim_result;
/* register form: generated wrapper: sprite_tryLoadGFXAnim has no typed C interface yet */
static inline call_sprite_tryLoadGFXAnim_result call_sprite_tryLoadGFXAnim(void) {
    GUEST_CALL(sprite_tryLoadGFXAnim);
    return (call_sprite_tryLoadGFXAnim_result){
        R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Per-object state machine step. The byte at object+1 is a byte offset into a
 * table of Thumb handler addresses (entries at 0x00, 0x04, ..., 0x6C). Runs the
 * selected handler, then the two shared follow-up steps. */

/* Calls a handler by address (the original's `mov lr, pc; bx r0`). The handler
 * gets the state index in r1 and the object in r5, as in the original.
 * register form: the handler may clobber r4-r7, but the original pushes and
 * pops them around the call, so they are restored here. */
static void call_state_handler_sub_80399CE(u32 handler, u32 state_index) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R1 = state_index;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

void step_object_state(Rec_step_object_state_object *object) {
    u32 state_index = object->unk_01;
    u32 handler = off_80399E8[state_index / sizeof(*off_80399E8)];

    call_state_handler_sub_80399CE(handler, state_index);
    call_sub_803CB78();
    call_sprite_tryLoadGFXAnim();
}

Next battle_dispatchSubStateStep_80399CE(void) {
    step_object_state(G(Rec_step_object_state_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_initScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_battle_initScene(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_battle_initScene(void) {
    clear_render_mosaic_size();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(EmotionRecord *record) {
    spawn_emotion_records(record);
}

u32 apply_overlay_palette(u32 entry_index);
Rec_copy_init_data_obj *copy_init_data_copyData_803B2E4(Rec_copy_init_data_obj *obj);
u32 hide_chatbox_visible(void);
void queue_sprite_frames_and_gfx(u32 table_index);
void cache_random_halfword(void);
u32 call_pair_803C1BC(u32 r0, u32 r1, u32 r2, u32 r3, Rec_pair_803C1BC_entry_r5 *entry_r5);
u32 clear_state_fields_s200A290(void);
void clear_struct_buffer_pair(SubMenu *base);

enum {
    BATTLE_LCD_CONTROL_battle_initScene = 0x1F40,
    BATTLE_OVERLAY_PALETTE_ENTRY = 0x12,
    BATTLE_SPRITE_LIST_INDEX = 2,
    SCENE_STATE_INITIALIZED = 4,
    CODE_LIST_LENGTH = 48,
    INDEX_LIST_LENGTH = 16
};

/* The battle scene's work block; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[0x2E];
    u16 FirstCodes[CODE_LIST_LENGTH];    /* 0x30 */
    u16 SecondCodes[CODE_LIST_LENGTH];   /* 0x90 */
    u8 FirstIndices[INDEX_LIST_LENGTH];  /* 0xF0 */
    u8 SecondIndices[INDEX_LIST_LENGTH]; /* 0x100 */
} BattleSceneBlock;

typedef struct {
    u32 cleared_state;  /* left by the state field clear */
    u32 convert_result; /* left by the code list conversion */
} BattleInitSceneResult;

/* Set up the battle scene: LCD control, render setup, overlay palette, chatbox, sprite animations,
 * E-struct records, the code list conversion and the two struct buffers. */
static BattleInitSceneResult init_battle_scene(BattleSceneBlock *scene, EmotionRecord *emotion_table) {
    BattleInitSceneResult result;

    call_SetRenderInfoLCDControl_battle_initScene(BATTLE_LCD_CONTROL_battle_initScene);
    call_renderInfo_8001788_battle_initScene();
    call_renderInfo_80017A0_battle_initScene();

    apply_overlay_palette(BATTLE_OVERLAY_PALETTE_ENTRY);
    scene = (BattleSceneBlock *)copy_init_data_copyData_803B2E4((Rec_copy_init_data_obj *)scene);
    hide_chatbox_visible();

    queue_sprite_frames_and_gfx(BATTLE_SPRITE_LIST_INDEX);
    call_battle_resetEStructRecords_8046664();
    call_battle_spawnEStructRecordsFromTable_80465A0(emotion_table);
    cache_random_halfword();

    result.convert_result =
        call_pair_803C1BC((uintptr_t)scene->FirstIndices, (uintptr_t)scene->FirstCodes, (uintptr_t)scene->SecondIndices,
                          (uintptr_t)scene->SecondCodes, (Rec_pair_803C1BC_entry_r5 *)scene);
    result.cleared_state = clear_state_fields_s200A290();
    clear_struct_buffer_pair((SubMenu *)scene);

    scene->State = SCENE_STATE_INITIALIZED;
    return result;
}

Next battle_initScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    BattleInitSceneResult result = init_battle_scene(G(BattleSceneBlock, R5), G(EmotionRecord, A_byte_8039390));
    R2 = result.cleared_state;
    R3 = result.convert_result;
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_linkSessionStep ── */
u32 init_link_session(u32 *interrupt_master_enable_register_address);
u32 clear_state_fields_s200A290(void);
void show_network_script(u32 script_index);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

/* Start the link session. When that fails, fade the screen and show the failure script.
 * Then run one frame of the menu. */
static void link_session_step(SubMenu *menu) {
    u32 interrupt_enable_register;

    if (init_link_session(&interrupt_enable_register) == 0) {
        clear_state_fields_s200A290();
        set_screen_fade(LINK_FADE_FAILED, LINK_FADE_TIMER, 0);
        show_network_script(LINK_SCRIPT_START_FAILED);
        menu->JumpOffset01 = LINK_MENU_START_FAILED;
    } else {
        menu->JumpOffset01 = LINK_MENU_CHECK_ADAPTER;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

/* rfu_linkSessionStep: 08039AB8-08039AE4 THUMB, bn6f asm03_1_1.s:2149 */
Next rfu_linkSessionStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    link_session_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_checkLinkIdAndStepFrame_8039AE4 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void show_network_script(u32 scriptIdx);
void battle_stepFrame_body(u32 menu_address);
bool rfu_adapter_responds(void);

/* Look for the wireless adapter. When it does not answer with its ID, fade the screen and show
 * the failure script. Then run one frame of the menu. */
static void check_link_and_step_frame(SubMenu *menu) {
    if (rfu_adapter_responds()) {
        menu->JumpOffset01 = LINK_MENU_ADAPTER_READY;
    } else {
        set_screen_fade(LINK_FADE_FAILED, LINK_FADE_TIMER, 0);
        show_network_script(LINK_SCRIPT_START_FAILED);
        menu->JumpOffset01 = LINK_MENU_START_FAILED;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_checkLinkIdAndStepFrame_8039AE4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    check_link_and_step_frame(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_tryStartLinkSession ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 init_link_session(u32 *interrupt_master_enable_register_address);
void show_network_script(u32 scriptIdx);
u32 clear_state_fields_s200A290(void);
void battle_stepFrame_body(u32 menu_address);
void init_link_session_state_vars(void);
void receive_peer_string(u8 *source);
void store_value_bytes(u8 *callee_r0, u32 value);
u32 run_leaf_unless_jumptable_18(void);

/* the two texts at the end of the menu's work area that a new link session sends */
typedef struct {
    u8 pad_00[0xF0];
    u8 unk_F0[0x10];
    u8 unk_100[0x10];
} LinkMenuTexts;

/* Start a link session with the player's texts and move the menu on to the step for the result. */
void begin_link_session(SubMenu *menu, bool fades_screen) {
    LinkMenuTexts *texts = (LinkMenuTexts *)menu;
    u32 script = LINK_SCRIPT_STARTED;
    u32 next_step = LINK_MENU_SESSION_STARTED;
    u32 interrupt_enable_register;

    init_link_session_state_vars();
    receive_peer_string(texts->unk_F0);
    store_value_bytes(texts->unk_100, run_leaf_unless_jumptable_18());
    if (init_link_session(&interrupt_enable_register) == 0) {
        clear_state_fields_s200A290();
        script = LINK_SCRIPT_START_FAILED;
        next_step = LINK_MENU_START_FAILED;
    }
    if (fades_screen) {
        set_screen_fade(LINK_FADE_FAILED, LINK_FADE_TIMER, 0);
    }
    show_network_script(script);
    menu->JumpOffset01 = next_step;
}

/* Start the link session with a screen fade, then run one frame of the menu. */
static void try_start_link_session(SubMenu *menu) {
    begin_link_session(menu, true);
    battle_stepFrame_body((uintptr_t)menu);
}

Next rfu_tryStartLinkSession(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    try_start_link_session(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startFadeOnEventFlagStepFrame_8039B60 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8039B60(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_GATE_EVENT_MASK = 8, /* eFlags2009F38 bit that asks for this fade */
    EVENT_FADE_TYPE = 0xC,    /* screen fade type started here */
    EVENT_FADE_STEP = 0x10,   /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_battle_startFadeOnEventFlagStepFrame_8039B60 = 0,
    STATE_FADE_STARTED = 0x14 /* object state byte once the fade is running */
};

/* If no screen fade is running and the event flag is set, start a fade and advance the object's state.
 * Then run the battle frame step and return what it leaves behind. */
static void fade_then_step_frame(u32 fade_params, SubMenu *menu) {
    u32 fade_active = screen_fade_active_flag();
    u32 slot_offset = FIRST_FADE_SLOT_OFFSET_battle_startFadeOnEventFlagStepFrame_8039B60;

    if (fade_active != 1 && !call_chatbox_mask_eFlags2009F38_sub_8039B60(FADE_GATE_EVENT_MASK)) {
        ScreenFadeResult fade;
        fade = set_screen_fade(EVENT_FADE_TYPE, EVENT_FADE_STEP,
                               FIRST_FADE_SLOT_OFFSET_battle_startFadeOnEventFlagStepFrame_8039B60);
        fade_params = fade.fade_params;
        slot_offset = fade.slot_offset;
        menu->JumpOffset01 = STATE_FADE_STARTED;
    }

    battle_stepFrame_body((uintptr_t)menu);
}

/* battle_startFadeOnEventFlagStepFrame_8039B60: thin adapter, arguments taken from the registers the caller set up. */
Next battle_startFadeOnEventFlagStepFrame_8039B60(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    fade_then_step_frame(R2, G(SubMenu, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setStateAfterFadeStepFrame_8039B82 ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    STATE_ON_FADE_CHECK = 8, /* state byte written when the fade check does not report 1 */
};

/* Unless the first screen fade slot's flag is 1, set the state to STATE_ON_FADE_CHECK and
 * clear the byte after it. Then always advance the battle by one frame. The carried values
 * are handed on unchanged to the frame step. */
static void battle_step_frame_with_fade_guard(Rec_battle_step_frame_with_fade_guard_r5 *state) {
    if (screen_fade_active_flag() != 1) {
        state->unk_00 = STATE_ON_FADE_CHECK;
        state->unk_01 = 0;
    }

    /* The second argument of the frame step is always 0 after the fade check. */
    battle_stepFrame_body((uintptr_t)state);
}

/* battle_setStateAfterFadeStepFrame_8039B82(r2, r4-r9, r10 = toolkit, r11, r12, lr) -> same registers */
Next battle_setStateAfterFadeStepFrame_8039B82(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    battle_step_frame_with_fade_guard(G(Rec_battle_step_frame_with_fade_guard_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeAndLinkPollStepFrame_8039B98 ── */
u32 clear_state_fields_s200A290(void);
void battle_stepFrame_body(u32 menu_address);
u32 screen_fade_active_flag(void);
u32 poll_link_step_and_store_value(u32 r4, Rec_poll_link_step_and_store_value_r5 *r5);
void store_object_field_28(BattleObject *object_addr, u32 value);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);

enum { FADE_ACTIVE_WHILE_POLLING = 1 };

/* Once the screen fade is over, poll the link. While it reports no new step, go on to wait for
 * other players with a fresh timeout. Then run one frame of the menu. */
static void update_battle_frame(SubMenu *menu, u32 poll_context) {
    if (screen_fade_active_flag() != FADE_ACTIVE_WHILE_POLLING &&
        poll_link_step_and_store_value(poll_context, (Rec_poll_link_step_and_store_value_r5 *)menu) == 0) {
        clear_state_fields_s200A290();
        menu->JumpOffset01 = LINK_MENU_WAIT_PLAYERS;
        store_object_field_28((BattleObject *)menu, LINK_NO_PLAYERS_TIMEOUT);
        set_object_net_script_timer((NetScriptObject *)menu, 0);
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_waitFadeAndLinkPollStepFrame_8039B98(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    update_battle_frame(G(SubMenu, R5), R4);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── object_chatboxStep ── */
void show_network_script(u32 scriptIdx);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);
void battle_stepFrame_body(u32 menu_address);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
DecResult decrement_use_counter(u32 *counter_addr);
void end_link_state_and_play_sfx(u32 sfxId);
u32 chatbox_mask_eFlags(u32 flag_mask);
TimerTickResult_t3_timerElapsed tick_timer_t3_timerElapsed(Rec_tick_timer_t3_timerElapsed_timer *timer);
PeerRefreshEnd clear_text_buffers(SubMenu *chatbox);
u32 read_jack_in_flag(void);

enum {
    LINK_MENU_CANCEL_BUTTON = 2, /* B button */
    TEXT_REFRESH_FRAMES = 0x1E
};

/* Wait for the first other player to show up. B leaves the menu. When the text timer runs out,
 * the texts are refreshed, and the list opens as soon as a player is there. */
static void wait_for_players(SubMenu *menu) {
    if (decrement_use_counter((u32 *)&menu->PieceXOrCount).result == 0) {
        return;
    }
    if (eToolkit.JoypadPtr->Pressed & LINK_MENU_CANCEL_BUTTON) {
        end_link_state_and_play_sfx(SOUND_UNSELECT_68);
        menu->JumpOffset01 = LINK_MENU_LEFT;
        return;
    }
    if (chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) == 0 ||
        tick_timer_t3_timerElapsed((Rec_tick_timer_t3_timerElapsed_timer *)menu).elapsed == 0) {
        return;
    }
    clear_text_buffers(menu);
    set_object_net_script_timer((NetScriptObject *)menu, TEXT_REFRESH_FRAMES);
    if (read_jack_in_flag() != 0) {
        show_network_script(LINK_SCRIPT_PLAYER_LIST);
        menu->JumpOffset01 = LINK_MENU_PLAYER_LIST;
    }
}

/* One frame of the wait for other players, unless the link reported a new step. */
static void chatbox_step(SubMenu *menu) {
    if (!run_state_handler_t3_runStateHandler(menu).new_step) {
        wait_for_players(menu);
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next object_chatboxStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    chatbox_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_gateFlagResetAndStepFrame_8039C14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_gateFlagResetAndStepFrame_8039C14(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void battle_stepFrame_body(u32 menu_address);

enum {
    CHATBOX_FLAG_SKIP_RESET = 0x80, /* chatbox event flag that leaves the object as it is */
    RESET_TIMER_VALUE = 4,          /* new value of the timer at 0x0C */
    RESET_STATE = 0x24              /* new value of the state at 0x01 */
};

/* If the chatbox gate flag is clear, reset the object's timers and state. Then step one battle frame.
 * The carried values are only handed on to the frame step, whose results are returned. */
static void chatbox_gate_flag_reset_and_step_frame(Rec_chatbox_gate_flag_reset_and_step_frame_r5 *object) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_gateFlagResetAndStepFrame_8039C14(CHATBOX_FLAG_SKIP_RESET)) {
        object->unk_0E = 0;
        object->unk_0B = 0;
        object->unk_0C = RESET_TIMER_VALUE;
        object->unk_01 = RESET_STATE;
    }
    battle_stepFrame_body((uintptr_t)object);
}

/* chatbox_gateFlagResetAndStepFrame_8039C14: thin adapter for the original entry point. */
Next chatbox_gateFlagResetAndStepFrame_8039C14(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    chatbox_gate_flag_reset_and_step_frame(G(Rec_chatbox_gate_flag_reset_and_step_frame_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_advanceNetDialogue ── */
u32 read_jack_in_flag(void);
void store_object_field_28(BattleObject *object_addr, u32 value);
void show_network_script(u32 scriptIdx);
void set_object_net_script_timer(NetScriptObject *object, u32 timer);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
u32 clear_state_fields_s200A290(void);
u32 rfu_or_flags(u32 mask);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
u32 read_list_action(u32 move_sound, u32 sound_param, Rec_list_cursor_down_list *list);
void end_link_state_if_status_clear(Rec_end_link_state_if_status_clear_object *object);
void try_jack_in_sub_8039CB4(Rec_try_jack_in_sub_8039CB4_slot *slot);
u32 clear_status_bits(u32 mask, u32 *statusBase);
void draw_connected_player_entries(SubMenu *menu);

enum { RFU_STATUS_LIST_SHOWN = 1, RFU_STATUS_LIST_BUSY = 2, LIST_MOVE_SOUND = 0x66 };

/* What read_list_action reports. */
enum { LIST_CANCEL_PRESSED = 1, LIST_SELECT_PRESSED = 2, LIST_START_PRESSED = 3 };

/* Handle the player list for one frame: go back to waiting when nobody is left, else move the
 * cursor and act on the buttons. sound_param is the word that a cursor sound is queued with. */
static void update_player_list(SubMenu *menu, u32 sound_param) {
    if (read_jack_in_flag() == 0) {
        clear_state_fields_s200A290();
        menu->JumpOffset01 = LINK_MENU_WAIT_PLAYERS;
        store_object_field_28((BattleObject *)menu, LINK_NO_PLAYERS_TIMEOUT);
        set_object_net_script_timer((NetScriptObject *)menu, 0);
        show_network_script(LINK_SCRIPT_NO_PLAYERS);
        return;
    }
    switch (read_list_action(LIST_MOVE_SOUND, sound_param, (Rec_list_cursor_down_list *)menu)) {
    case LIST_CANCEL_PRESSED:
        end_link_state_if_status_clear((Rec_end_link_state_if_status_clear_object *)menu);
        break;
    case LIST_SELECT_PRESSED:
    case LIST_START_PRESSED:
        try_jack_in_sub_8039CB4((Rec_try_jack_in_sub_8039CB4_slot *)menu);
        break;
    }
}

/* One frame of the player list, then the drawing of its rows.
 * Returns the address of the link status block that the last step clears a flag in. */
static u32 advance_net_dialogue_frame(SubMenu *menu) {
    u32 status, status_block;

    rfu_or_flags(RFU_STATUS_LIST_SHOWN);
    LinkRequestStep link = run_state_handler_t3_runStateHandler(menu);
    if (!link.new_step && test_rfu_status_flags(RFU_STATUS_LIST_BUSY, &status, &status_block) == 0) {
        update_player_list(menu, link.sound_param);
    }
    draw_connected_player_entries(menu);
    clear_status_bits(RFU_STATUS_LIST_SHOWN, &status_block);
    return status_block;
}

Next object_advanceNetDialogue(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R3 = advance_net_dialogue_frame(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_endLinkIfStatusFlag2Clear_8039C9C ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void end_link_state_and_play_sfx(u32 sfxId);

enum {
    END_LINK_BLOCKING_STATUS_MASK = 2, /* RFU status flag that keeps the link up while set */
    LINK_ENDED_SFX = 0x68,             /* sound effect played when the link is ended */
    LINK_ENDED_OBJECT_VALUE = 0x60     /* written to the object's byte once the link is ended */
};

/* If the tested RFU status flag is clear, end the wireless link with its sound
 * effect and mark the object. Otherwise nothing changes. */
void end_link_state_if_status_clear(Rec_end_link_state_if_status_clear_object *object) {
    u32 status, state;

    if (test_rfu_status_flags(END_LINK_BLOCKING_STATUS_MASK, &status, &state) == 0) {
        end_link_state_and_play_sfx(LINK_ENDED_SFX);
        object->unk_01 = LINK_ENDED_OBJECT_VALUE;
    }
}

/* rfu_endLinkIfStatusFlag2Clear_8039C9C(r5 = object, lr = return address) -> flags, r2, r4-r7, r10, lr */
Next rfu_endLinkIfStatusFlag2Clear_8039C9C(void) {
    end_link_state_if_status_clear(G(Rec_end_link_state_if_status_clear_object, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_trySelectSlotEntry_8039CB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0;
} call_ow_checkJackInFlag_result_sub_8039CB4;
/* register form: generated wrapper: ow_checkJackInFlag has no typed C interface yet */
static inline call_ow_checkJackInFlag_result_sub_8039CB4 call_ow_checkJackInFlag_sub_8039CB4(void) {
    GUEST_CALL(ow_checkJackInFlag);
    return (call_ow_checkJackInFlag_result_sub_8039CB4){R0};
}

SlotDataPointers lookup_slot_data_pointers(u32 slot);
typedef struct {
    u32 first;
    u32 second;
} call_rfu_lookupSlotDataPointers_803C440_result_sub_8039CB4;
/* generated wrapper: rfu_lookupSlotDataPointers_803C440 calls its typed function lookup_slot_data_pointers directly (C values, no guest registers) */
static inline call_rfu_lookupSlotDataPointers_803C440_result_sub_8039CB4
call_rfu_lookupSlotDataPointers_803C440_sub_8039CB4(u32 slot) {
    SlotDataPointers result = lookup_slot_data_pointers(slot);
    return (call_rfu_lookupSlotDataPointers_803C440_result_sub_8039CB4){(u32)(uintptr_t)result.first,
                                                                        (u32)(uintptr_t)result.second};
}

/* register form: generated wrapper: ow_convertPairOfNameStrings_803C150 has no typed C interface yet */
static inline void call_ow_convertPairOfNameStrings_803C150(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(ow_convertPairOfNameStrings_803C150);
}

typedef struct {
    u32 r4, r5;
} call_ow_saveJackInState_result;
/* register form: generated wrapper: ow_saveJackInState has no typed C interface yet */
static inline call_ow_saveJackInState_result call_ow_saveJackInState(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(ow_saveJackInState);
    return (call_ow_saveJackInState_result){R4, R5};
}

typedef struct {
    u32 r1, r2, r3, r4;
    Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039CB4_r5 *r5;
    u32 r6, r7;
} call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039CB4;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039CB4
call_chatbox_dispatchNetworkScript_803BB2C_sub_8039CB4(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039CB4){
        R1, R2, R3, R4, G(Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039CB4_r5, R5), R6, R7};
}

/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline void call_PlaySoundEffect_sub_8039CB4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
}

/* Try to jack the player in using the slot record at `slot` (r5). The jack-in is refused when the
 * record's two counters reach the limit from ow_checkJackInFlag. */
void try_jack_in_sub_8039CB4(Rec_try_jack_in_sub_8039CB4_slot *slot) {
    u32 limit = call_ow_checkJackInFlag_sub_8039CB4().r0;
    u32 count = (u32)slot->unk_0E + (u32)slot->unk_0B;

    if ((s32)count >= (s32)limit) {
        /* Refused: play the "can't jack in" cue and leave the slot as it is. */
        call_PlaySoundEffect_sub_8039CB4(SOUND_CANT_JACK_IN, limit);
        return;
    }

    /* Look up the slot's name data, then pack it into the two save buffers. */
    call_rfu_lookupSlotDataPointers_803C440_result_sub_8039CB4 lookup =
        call_rfu_lookupSlotDataPointers_803C440_sub_8039CB4(count);
    call_ow_convertPairOfNameStrings_803C150(lookup.first, A_byte_202AB00, lookup.second, A_byte_202AF00,
                                             (u32)(uintptr_t)slot);
    call_ow_saveJackInState_result saved =
        call_ow_saveJackInState(A_byte_202AB00, A_byte_202AF00, lookup.first, lookup.second);

    /* Announce the jack-in in the chat box, mark the slot, and play the select cue. */
    call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8039CB4 chat =
        call_chatbox_dispatchNetworkScript_803BB2C_sub_8039CB4(0xC, saved.r4, saved.r5);
    chat.r5->unk_01 = 0x28;
    call_PlaySoundEffect_sub_8039CB4(SOUND_SELECT_67, chat.r2);
}

Next rfu_trySelectSlotEntry_8039CB4(void) {
    try_jack_in_sub_8039CB4(G(Rec_try_jack_in_sub_8039CB4_slot, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_confirmSlotEntryStep_8039D08 ── */
u32 read_jack_in_flag(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
void show_network_script(u32 scriptIdx);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
u32 rfu_or_flags(u32 mask);
void draw_connected_player_entries(SubMenu *menu);
u32 chatbox_get_state(void);
void set_rfu_chosen_slot(u32 slot);

/* After the question about the chosen player: send the choice when the chatbox ended in state 0 and
 * the player is still in the list, else go back. */
static void confirm_slot(SubMenu *menu) {
    Rec_try_jack_in_sub_8039CB4_slot *list = (Rec_try_jack_in_sub_8039CB4_slot *)menu;
    s32 slot = list->unk_0E + list->unk_0B;

    if (chatbox_get_state() != 0 || slot >= read_jack_in_flag()) {
        show_network_script(LINK_SCRIPT_PLAYER_LIST);
        menu->JumpOffset01 = LINK_MENU_SLOT_GONE;
        return;
    }
    set_rfu_chosen_slot(slot);
    menu->Unk_16 = slot;
    rfu_or_flags(LINK_STATUS_CONFIRMED);
    rfu_or_flags(LINK_STATUS_SLOT_CONFIRMED);
    show_network_script(LINK_SCRIPT_SLOT_CONFIRMED);
    menu->JumpOffset01 = LINK_MENU_SLOT_CONFIRMED;
}

/* Handle the answer once the chatbox flag is set, unless the link reported a new step.
 * Then draw the list. */
static void confirm_slot_step(SubMenu *menu) {
    if (!run_state_handler_t3_runStateHandler(menu).new_step && chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        confirm_slot(menu);
    }
    draw_connected_player_entries(menu);
}

Next rfu_confirmSlotEntryStep_8039D08(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    confirm_slot_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_stepWaitStatusFlags_8039D66 ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void show_network_script(u32 scriptIdx);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
void draw_connected_player_entries(SubMenu *menu);
void mark_object_flagged_clear_byte2(Rec_mark_object_flagged_clear_byte2_object *object);

/* Wait for the answer of the chosen player: stay while the wait flag is set, leave when the link is
 * cancelled, else go back to the list. Then draw the list. */
static void wait_for_answer_step(SubMenu *menu) {
    u32 status, status_block;

    if (!run_state_handler_t3_runStateHandler(menu).new_step &&
        test_rfu_status_flags(LINK_STATUS_WAIT, &status, &status_block) == 0) {
        if (test_rfu_status_flags(LINK_STATUS_CANCELLED, &status, &status_block) != 0) {
            menu->JumpOffset01 = LINK_MENU_CANCELLED;
        } else {
            mark_object_flagged_clear_byte2((Rec_mark_object_flagged_clear_byte2_object *)menu);
            show_network_script(LINK_SCRIPT_PLAYER_LIST);
            menu->JumpOffset01 = LINK_MENU_BACK_TO_LIST;
        }
    }
    draw_connected_player_entries(menu);
}

Next rfu_stepWaitStatusFlags_8039D66(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_for_answer_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t3_runConnectIdleOrAdvance ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
void draw_connected_player_entries(SubMenu *menu);

/* Unless the link reported a new step, move on once chatbox flag 0x80 is clear. Then draw the list. */
static void connect_idle_step(SubMenu *menu) {
    if (!run_state_handler_t3_runStateHandler(menu).new_step && chatbox_mask_eFlags(LINK_CHATBOX_FLAG_80) == 0) {
        menu->JumpOffset01 = LINK_MENU_AFTER_CHATBOX_FLAG_80;
    }
    draw_connected_player_entries(menu);
}

Next t3_runConnectIdleOrAdvance(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    connect_idle_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_transitionToStart ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void show_network_script(u32 scriptIdx);
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu);
u32 rfu_or_flags(u32 mask);
void draw_connected_player_entries(SubMenu *menu);
u32 clear_status_bits(u32 mask, u32 *statusBase);
RfuConnectionCheck check_rfu_connection(void);
u32 rfu_cancel_pressed(void);
void rfu_set_flag_08(void);
u32 reset_render_and_reload_tiles(Rec_reset_render_and_reload_tiles_owner *owner);
void zero_fill_shared_state_block(void);
Table32Entry table32_entry_address(u32 index);
void zero_fill_by_word(u32 dest, u32 size);
void init_rfu_comm_state(void);
u32 music_game_state_tick(u32 entry_word0, u32 entry_word2);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* layout of a table entry as init_tableEntry (asm03_0.s) resets it */
typedef struct {
    u8 pad_00[0x0D];
    u8 unk_0D;
    u8 pad_0E;
    u8 unk_0F;
    u8 unk_10;
    u8 pad_11[0x0F];
} LinkTableEntry;

enum { LINK_TABLE_ENTRY_START_VALUE = 100 };

/* What init_tableEntry (asm03_0.s) does: clear one table entry and set its two start values. */
static void reset_table_entry(u32 index) {
    LinkTableEntry *entry = (LinkTableEntry *)table32_entry_address(index).entry;

    zero_fill_by_word((uintptr_t)entry, sizeof(LinkTableEntry));
    entry->unk_10 = 0;
    entry->unk_0D = LINK_TABLE_ENTRY_START_VALUE;
    entry->unk_0F = LINK_TABLE_ENTRY_START_VALUE;
}

/* Reset the shared link data and start the battle with its fade and sound. The two sound requests
 * are queued with the words that the screen fade ends with, as in the original. */
void start_link_battle(SubMenu *menu) {
    u32 status_block;

    clear_status_bits(LINK_STATUS_SLOT_CONFIRMED, &status_block);
    zero_fill_shared_state_block();
    reset_table_entry(0);
    init_rfu_comm_state();
    ScreenFadeResult fade = set_screen_fade(LINK_FADE_BATTLE, LINK_FADE_TIMER, 0);
    music_game_state_tick(fade.fade_index, fade.fade_params);
    play_sound_effect(SOUND_BATTLE_START, fade.fade_params);
    menu->JumpOffset01 = LINK_MENU_BATTLE_START;
}

/* True when the link reports a cancel or the player asks for one now. */
static bool link_cancelled(void) {
    u32 status, status_block;

    if (test_rfu_status_flags(LINK_STATUS_CANCELLED, &status, &status_block) != 0) {
        return true;
    }
    if (rfu_cancel_pressed() == 0) {
        return false;
    }
    rfu_set_flag_08();
    rfu_or_flags(LINK_STATUS_20);
    return true;
}

/* One frame of the wait for the other player's battle. A new link step while the link is down shows
 * the disconnect script. Otherwise the player can cancel, and a ready link starts the battle. */
static void transition_to_start(SubMenu *menu) {
    u32 status, status_block;

    if (run_state_handler_t3_runStateHandler(menu).new_step) {
        if (check_rfu_connection().notConnected == 0) {
            reset_render_and_reload_tiles((Rec_reset_render_and_reload_tiles_owner *)menu);
            show_network_script(LINK_SCRIPT_DISCONNECTED);
            menu->JumpOffset01 = LINK_MENU_DISCONNECTED;
        }
    } else if (link_cancelled()) {
        menu->JumpOffset01 = LINK_MENU_CANCELLED;
    } else if (test_rfu_status_flags(LINK_STATUS_BATTLE_READY, &status, &status_block) != 0) {
        start_link_battle(menu);
    }
    draw_connected_player_entries(menu);
}

Next battle_transitionToStart(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    transition_to_start(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── start_wirelessLinkSession ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void draw_connected_player_entries(SubMenu *menu);
void begin_link_session(SubMenu *menu, bool fades_screen);
bool dispatch_wait_step(SubMenu *menu);

/* Start a new session once the old link is finished and the chatbox flag is set. Then draw the list. */
static void restart_link_session_step(SubMenu *menu) {
    if (dispatch_wait_step(menu) && chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        begin_link_session(menu, false);
    }
    draw_connected_player_entries(menu);
}

Next start_wirelessLinkSession(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    restart_link_session_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_runBattleBootState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r4, r5, r6;
    Rec_read_u16_le_at_offset_0B_base *r7;
    u32 r8, r9, r10, r11, r12;
} call_dispatch_803C620_result;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result call_dispatch_803C620(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9,
                                                                 u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result){R2, R4, R5,  R6,  G(Rec_read_u16_le_at_offset_0B_base, R7),
                                          R8, R9, R10, R11, R12};
}

u32 screen_fade_active_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_IsScreenFadeActive_result_battle_runBattleBootState;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_battle_runBattleBootState
call_IsScreenFadeActive_battle_runBattleBootState(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_battle_runBattleBootState){0, (u32)result == (u32)1};
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_battle_runBattleBootState(void) {
    hide_chatbox_visible();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_battle_runBattleBootState(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

void run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C(void);
/* generated wrapper: runSetupStepAndClearWorkArea_8005F6C calls its typed function run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C directly (C values, no guest registers) */
static inline void call_runSetupStepAndClearWorkArea_8005F6C_battle_runBattleBootState(void) {
    run_setup_step_and_clear_work_area_runSetupStepAndClearWorkArea_8005F6C();
}

void init_battle_fade_gfx_state(void);
/* generated wrapper: sprite_initBattleFadeGfxState_80027C4 calls its typed function init_battle_fade_gfx_state directly (C values, no guest registers) */
static inline void call_sprite_initBattleFadeGfxState_80027C4_battle_runBattleBootState(void) {
    init_battle_fade_gfx_state();
}

u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
/* generated wrapper: RandomizeExtraToolkitPointers calls its typed function randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers directly (C values, no guest registers) */
static inline void call_RandomizeExtraToolkitPointers_battle_runBattleBootState(void) {
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
}

Rec_get_battle_effects_from_settings_settings *battle_settings_list0_entry(u32 index);
/* generated wrapper: getBattleSettingsFromList0 calls its typed function battle_settings_list0_entry directly (C values, no guest registers) */
static inline u32 call_getBattleSettingsFromList0(u32 index) {
    return (u32)(uintptr_t)battle_settings_list0_entry(index);
}

typedef struct {
    u32 r1, r2, r3;
    Rec_battle_run_boot_state_battle *r5;
    u32 r8, r9, r10, r11, r12;
    bool c, v;
} call_initBattleStructsAndVram_80071D4_result;
/* register form: generated wrapper: initBattleStructsAndVram_80071D4 has no typed C interface yet */
static inline call_initBattleStructsAndVram_80071D4_result call_initBattleStructsAndVram_80071D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(initBattleStructsAndVram_80071D4);
    return (call_initBattleStructsAndVram_80071D4_result){
        R1, R2, R3, G(Rec_battle_run_boot_state_battle, R5), R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline void call_rfu_drawConnectedPlayerEntries_battle_runBattleBootState(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                                                                 Rec_read_u16_le_at_offset_0B_base *r7,
                                                                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
}

/* battle_runBattleBootState (08039E80). Once the screen fade has finished,
 * set up the battle and mark it booted. While the fade is still running,
 * draw the connected-player entries instead. */

#define BATTLE_BOOT_FLAG_BYTE_OFFSET 1 /* byte written at battle struct + 1 */
#define BATTLE_BOOT_FLAG_VALUE       0x40

static void battle_run_boot_state(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_dispatch_803C620_result dispatch = call_dispatch_803C620(r2, r4, r5, r6, r8, r9, r11, r12);
    call_IsScreenFadeActive_result_battle_runBattleBootState fade = call_IsScreenFadeActive_battle_runBattleBootState();

    if (fade.z) {
        /* No fade running: keep showing the connected-player list. */
        call_rfu_drawConnectedPlayerEntries_battle_runBattleBootState(dispatch.r2, fade.value, dispatch.r4, dispatch.r5,
                                                                      dispatch.r6, dispatch.r7, dispatch.r8,
                                                                      dispatch.r9, dispatch.r11, dispatch.r12);
        return;
    }

    /* Fade is running: reset graphics and set up the battle. */
    call_chatbox_8040818_battle_runBattleBootState();
    call_copyMemory_8001850();
    call_resetAllGraphicsState_8005F40_battle_runBattleBootState();
    call_runSetupStepAndClearWorkArea_8005F6C_battle_runBattleBootState();
    call_sprite_initBattleFadeGfxState_80027C4_battle_runBattleBootState();
    call_RandomizeExtraToolkitPointers_battle_runBattleBootState();

    /* Battle settings from list 0, then build the battle structs and VRAM. */
    u32 settings = call_getBattleSettingsFromList0(0);
    Rec_battle_run_boot_state_battle *battle = call_initBattleStructsAndVram_80071D4(settings).r5;

    /* Mark the battle as booted. */
    battle->unk_01 = BATTLE_BOOT_FLAG_VALUE;
}

Next battle_runBattleBootState(void) {
    battle_run_boot_state(R2, R4, R5, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_runMainAndSetStateOnZ_8039EBA ── */
BattleMainResult battle_main(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12, u32 entry_r2, u32 entry_r4, u32 entry_r6,
                             u32 entry_r7);

/* The record that drives the battle run, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 State;
    u8 pad_02[0x12];
    u8 StateNibbleLo;
    u8 StateNibbleHi;
} BattleRunRecord;

enum {
    STATE_AFTER_BATTLE_TICK = 0x44 /* state entered once the battle tick reports zero */
};

/* Run one battle tick. If it reports zero, keep the two state nibbles it returned
 * in the record and move the record to its next state; the new state then takes
 * the place of the tick's first result. Otherwise the tick's results are returned
 * as they are. The carried values are only handed on to the tick. */
static BattleMainResult run_battle_tick_and_advance(BattleRunRecord *record, u32 recordAddr, u32 carriedA, u32 carriedB,
                                                    u32 carriedC, u32 carriedD, u32 carriedE, u32 carriedF,
                                                    u32 carriedG, u32 carriedH) {
    BattleMainResult tick =
        battle_main(recordAddr, carriedA, carriedB, carriedC, carriedD, carriedE, carriedF, carriedG, carriedH);

    if (tick.pauseFlag == 0) {
        record->StateNibbleLo = tick.nibbleLo;
        record->StateNibbleHi = tick.nibbleHi;
        record->State = STATE_AFTER_BATTLE_TICK;
        tick.pauseFlag = STATE_AFTER_BATTLE_TICK;
    }
    return tick;
}

/* battle_runMainAndSetStateOnZ_8039EBA: returns the tick's results and N/Z/C/V, and restores r4-r7 as the original's pop does. */
Next battle_runMainAndSetStateOnZ_8039EBA(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    BattleMainResult result = run_battle_tick_and_advance(G(BattleRunRecord, R5), R5, R8, R9, R11, R12, R2, R4, R6, R7);
    R0 = result.pauseFlag, R1 = result.nibbleLo, R2 = result.nibbleHi, R3 = result.effectsCount;
    SET_FLAGS_ADD(R0, 0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8039ECC ── */
/* Entity state handler table (dword_8039EE4): index 0 is unused, indices 1..n are Thumb handler addresses. */

/* register form: the state handler is picked at runtime from a table and called by address, and the
 * common tail save_writeInfoTextBlock_803F9E4 must run with whatever r8, r9, r11 and r12 the handler left behind. C cannot
 * read those guest registers back between the two calls, so both calls run on the guest registers:
 * the handler through its address, then the tail by name. The tail's results stay in the registers. */
static void run_state_handler_then_tail(Chatbox *entity) {
    u32 state_index = LD8((u32)(uintptr_t)entity + 0x14);
    u32 handler_addr = LD32(A_dword_8039EE4 + (state_index << 2));

    GUEST_CALL_ADDR(handler_addr);
    GUEST_CALL(save_writeInfoTextBlock_803F9E4);
}

/* sub_8039ECC: state dispatch for the entity in r5. The handler and tail run through the guest
 * registers, so r8-r12 and the flags reach the caller exactly as the original leaves them. */
Next sub_8039ECC(void) {
    run_state_handler_then_tail(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── counter_addOneThenCall8039578_8039F10 ── */
u32 advance_counters(u32 delta);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    RESET_PARAM_BASE = 0x50, /* the object's byte is added to this to form the reset parameter */
    RESET_FROM_ALT_ENTRY = 1 /* the reset is entered through its second entry point */
};

/* Advances the pair of capped counters by one, then resets the state with a
 * parameter chosen by the object. */
static ResetStateResult start_object_sequence(const Rec_start_object_sequence_object *object, u32 *second_counter) {
    *second_counter = advance_counters(1);
    return reset_state_and_set_mode(RESET_PARAM_BASE + object->unk_15, RESET_FROM_ALT_ENTRY);
}

/* counter_addOneThenCall8039578_8039F10(r5 = object) */
Next counter_addOneThenCall8039578_8039F10(void) {
    u32 second_counter;
    ResetStateResult result = start_object_sequence(G(Rec_start_object_sequence_object, R5), &second_counter);
    R2 = second_counter;
    R3 = A_word_2006770;
    RETURN_TO_CALLER();
}

/* ── battle_bumpCounterAndCall8039578_8039F24 ── */
u32 advance_counters(u32 delta);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    RESET_PARAM_BASE_battle_bumpCounterAndCall8039578_8039F24 =
        0x52 /* the object's byte is added to this to form the reset parameter */
};

/* Advances the first of the capped counter pair (nothing is added to the second), then resets the
 * state with a parameter chosen by the object's byte, read after the first call.
 * Returns the second counter's value. */
static u32 run_object_tail(Rec_run_object_tail_object *object) {
    u32 second_counter = advance_counters(0);
    reset_state_and_set_mode(RESET_PARAM_BASE_battle_bumpCounterAndCall8039578_8039F24 + object->unk_15,
                             1); /* entered at the alternate entry */
    return second_counter;
}

/* battle_bumpCounterAndCall8039578_8039F24(r5 = object) -> r2 = second counter, r3 = address of the counter block,
 * r4..r7 preserved, lr returned */
Next battle_bumpCounterAndCall8039578_8039F24(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    u32 second_counter = run_object_tail(G(Rec_run_object_tail_object, R5));
    R2 = second_counter;
    R3 = A_word_2006770;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_addCounters0ThenCall54_8039F38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3;
} call_sub_803C3B6_result_sub_8039F38;
/* register form: generated wrapper: addToCappedCounterPair2006774_803C3B6 has no typed C interface yet */
static inline call_sub_803C3B6_result_sub_8039F38 call_sub_803C3B6_sub_8039F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(addToCappedCounterPair2006774_803C3B6);
    return (call_sub_803C3B6_result_sub_8039F38){R2, R3};
}

/* register form: loc_8039578 has no typed wrapper, and r4-r7 must survive both calls
 * (the original saves them around the pair). r0-r3 are left as the callees set them. */
static void run_sub_803C3B6_then_loc_8039578(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    call_sub_803C3B6_sub_8039F38(0);

    R0 = 0x54;
    GUEST_CALL(loc_8039578);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* battle_addCounters0ThenCall54_8039F38() -> r0-r3 as left by the callees */
Next battle_addCounters0ThenCall54_8039F38(void) {
    run_sub_803C3B6_then_loc_8039578();
    RETURN_TO_CALLER();
}

/* ── battle_incCounterAndCall8039578With55_8039F48 ── */
u32 advance_counters(u32 delta);
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    SECOND_COUNTER_DELTA = 0,   /* only the first counter advances */
    COUNTED_RESET_PARAM = 0x55, /* reset parameter used after counting */
    ENTERED_AT_LOC_8039578 = 1, /* the reset is entered through its alternate label */
};

/* Add 1 to the first capped counter, then reset the state and set the mode.
 * Also hands back the second counter's value, which the adapter leaves for the caller. */
static ResetStateResult count_and_reset_state(u32 *second_counter) {
    *second_counter = advance_counters(SECOND_COUNTER_DELTA);
    return reset_state_and_set_mode(COUNTED_RESET_PARAM, ENTERED_AT_LOC_8039578);
}

Next battle_incCounterAndCall8039578With55_8039F48(void) {
    u32 second_counter;
    ResetStateResult result = count_and_reset_state(&second_counter);
    R2 = second_counter;
    R3 = A_word_2006770;
    RETURN_TO_CALLER();
}

/* ── battle_callLoc8039578With56_8039F58 ── */
ResetStateResult reset_state_and_set_mode(u8 reset_param, u8 from_alt_entry);

enum {
    BATTLE_RESET_PARAM = 0x56, /* reset parameter this entry point passes on */
    VIA_ALT_ENTRY = 1,         /* assumed from loc_8039578 being an inner label; its adapter was not available */
};

/* Reset the state and set the mode, using this entry point's reset parameter. */
static ResetStateResult reset_state_for_battle(void) {
    return reset_state_and_set_mode(BATTLE_RESET_PARAM, VIA_ALT_ENTRY);
}

/* battle_callLoc8039578With56_8039F58() -> r0, r1; r4-r7 are kept across the call, as the original does. */
Next battle_callLoc8039578With56_8039F58(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ResetStateResult result = reset_state_for_battle();
    R0 = result.r0, R1 = result.r1;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_callResetStateAndSetMainJump_8039F62 ── */
u32 battle_resetStateAndSetMainJump(void);

enum {
    MAIN_JUMP_AFTER_RESET = 0x20 /* main jumptable index the reset switches the game to */
};

/* Reset the battle state block and switch the game to another main mode. */
static void forward_to_reset_state_and_set_main_jump(void) {
    battle_resetStateAndSetMainJump();
}

Next battle_callResetStateAndSetMainJump_8039F62(void) {
    forward_to_reset_state_and_set_main_jump();
    RETURN_TO_CALLER();
}

/* ── t1_deferToState1c ── */
u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr);

/* Hands the main loop over to state 0x1C, with the Thumb entry address of the state-reset routine as
 * that state's deferred callback. */
static void defer_to_state_1c(u32 *state_index_ptr) {
    set_main_state_1c_with_arg(A_game_resetStateAndSetMode_8039570 + 1, state_index_ptr);
}

/* t1_deferToState1c: no arguments; passes on the state setter's two results. */
Next t1_deferToState1c(void) {
    u32 state_index_ptr;
    defer_to_state_1c(&state_index_ptr);
    RETURN_TO_CALLER();
}

/* ── battle_linkWaitStep_8039F78 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void start_link_battle(SubMenu *menu);
void show_network_script(u32 scriptIdx);
u32 reset_render_and_reload_tiles(Rec_reset_render_and_reload_tiles_owner *owner);
void draw_connected_player_entries(SubMenu *menu);
bool dispatch_wait_step(SubMenu *menu);

/* The script for the reason the link ended. */
static u32 link_ended_script(void) {
    u32 status, status_block;

    if (test_rfu_status_flags(LINK_STATUS_80, &status, &status_block) != 0) {
        return LINK_SCRIPT_DISCONNECTED;
    }
    if (test_rfu_status_flags(LINK_STATUS_20, &status, &status_block) != 0) {
        return LINK_SCRIPT_ENDED_FLAG_20;
    }
    return LINK_SCRIPT_ENDED;
}

/* Wait until the link is ready for the battle or finished. Then draw the list. */
static void link_wait_step(SubMenu *menu) {
    u32 status, status_block;
    bool link_finished = dispatch_wait_step(menu);

    if (test_rfu_status_flags(LINK_STATUS_BATTLE_READY, &status, &status_block) != 0) {
        start_link_battle(menu);
    } else if (link_finished) {
        u32 copied_size = reset_render_and_reload_tiles((Rec_reset_render_and_reload_tiles_owner *)menu);
        play_sound_effect(SOUND_UNSELECT_68, copied_size);
        show_network_script(link_ended_script());
        menu->JumpOffset01 = LINK_MENU_LINK_ENDED;
    }
    draw_connected_player_entries(menu);
}

Next battle_linkWaitStep_8039F78(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    link_wait_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_startLinkSessionStep_8039FEC ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
void draw_connected_player_entries(SubMenu *menu);
void begin_link_session(SubMenu *menu, bool fades_screen);

/* Start the link session once the chatbox flag is set, then draw the player list. */
static void start_link_session_step(SubMenu *menu) {
    if (chatbox_mask_eFlags(LINK_CHATBOX_FLAG_08) != 0) {
        begin_link_session(menu, false);
    }
    draw_connected_player_entries(menu);
}

Next rfu_startLinkSessionStep_8039FEC(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    start_link_session_step(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitSubStateFadeOutStep_803A03A ── */
connection_check_result_t check_connection_and_tick(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                    u32 r12);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_OUT_TYPE = 0xC,  /* screen fade type started by this step */
    FADE_OUT_STEP = 0x10, /* step value of that fade */
    FIRST_FADE_SLOT_OFFSET_battle_waitSubStateFadeOutStep_803A03A = 0,
    SUB_STATE_FADING_OUT = 0x54 /* sub-state entered once the fade has started */
};

/* battle_waitSubStateFadeOutStep_803A03A: run the link check; if it reports a non-zero result, start the
 * screen fade and move to the fading-out sub-state. Either way, finish by stepping the battle frame.
 * The other arguments are the caller's values, handed on to the callees. */

typedef struct {
    u32 r4, r5, r6, r7;
} PreservedRegs;

static void wait_sub_state_fade_out_step(SubMenu *menu, u32 menu_address, u32 fade_params, u32 fade_slot, u32 saved_a,
                                         u32 saved_c, u32 saved_d, u32 high_a, u32 high_b, u32 high_d, u32 high_e) {
    connection_check_result_t check;
    check =
        check_connection_and_tick(fade_params, saved_a, menu_address, saved_c, saved_d, high_a, high_b, high_d, high_e);

    if (check.connection_ready != 0) {
        ScreenFadeResult fade;
        fade = set_screen_fade(FADE_OUT_TYPE, FADE_OUT_STEP,
                               FIRST_FADE_SLOT_OFFSET_battle_waitSubStateFadeOutStep_803A03A);
        menu->JumpOffset01 = SUB_STATE_FADING_OUT;

        /* the battle frame step receives what the fade setup left behind */
        fade_params = fade.fade_params;
        fade_slot = fade.slot_offset;
    }

    battle_stepFrame_body(menu_address);
}

/* 0803A03A: push {r4-r7,lr} ... pop {r4-r7,pc} */
Next battle_waitSubStateFadeOutStep_803A03A(void) {
    PreservedRegs saved = {R4, R5, R6, R7};
    wait_sub_state_fade_out_step(G(SubMenu, R5), R5, R2, R3, R4, R6, R7, R8, R9, R11, R12);
    (R4 = saved.r4, R5 = saved.r5, R6 = saved.r6, R7 = saved.r7);
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeLoadGfxStep_803A054 ── */
u32 screen_fade_active_flag(void);
u32 load_init_data_blocks(u32 stack_word);
u32 battle_resetStateAndSetMainJump(void);
void battle_stepFrame_body(u32 menu_address);

enum { FADE_STILL_ACTIVE_battle_waitFadeLoadGfxStep_803A054 = 1 };

/* While the first screen fade is active, keep running the battle frame. Once it has
 * finished, load the graphics blocks, then reset the battle state and switch the
 * main mode.
 * The carried values are handed to the battle frame step, and what it leaves behind
 * is returned; they are not otherwise interpreted here.
 * init_data_blocks is set from the last copy_init_data_blocks call; it stays as it is when there is none. */
static void battle_waitFadeLoadGfxStep(u32 passedB, u32 *init_data_blocks) {
    if (screen_fade_active_flag() == FADE_STILL_ACTIVE_battle_waitFadeLoadGfxStep_803A054) {
        battle_stepFrame_body(passedB);
        return;
    }

    *init_data_blocks = load_init_data_blocks(0);
    battle_resetStateAndSetMainJump();
}

/* 0803A054: push {r4-r7,lr} ... pop {r4-r7,pc} */
Next battle_waitFadeLoadGfxStep_803A054(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    R3 = 0;
    battle_waitFadeLoadGfxStep(R5, &R2);
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStepFadeSet5C_803A06C ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void battle_stepFrame_body(u32 menu_address);
bool dispatch_wait_step(SubMenu *menu);

/* Poll the wait step. When the wait is over, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
static void wait_then_fade_5c(SubMenu *menu) {
    if (dispatch_wait_step(menu)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LINK_MENU_FADE_5C;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_dispatchStepFadeSet5C_803A06C(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_then_fade_5c(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenSwitchState_803A086 ── */
u32 screen_fade_active_flag(void);

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_battle_waitFadeThenSwitchState_803A086(void) {
    copy_init_data_blocks();
}

u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr);
/* generated wrapper: t1_setMainState1cWithArg calls its typed function set_main_state_1c_with_arg directly (C values, no guest registers) */
static inline void call_t1_setMainState1cWithArg(u32 argument) {
    u32 state_index_ptr;
    set_main_state_1c_with_arg(argument, &state_index_ptr);
}

void battle_stepFrame_body(u32 menu_address);

enum { INIT_IWRAM_BLOCK_SIZE = 0x20 }; /* bytes in the last block the graphics load copies */

/* battle_waitFadeThenSwitchState: while the first screen fade is still active, only run one
 * battle frame. Once it is done, load the graphics blocks and switch the main state to the
 * reset routine's Thumb entry.
 * Returns whether the graphics were loaded. */
static bool battle_waitFadeThenSwitchState(u32 battle_context) {
    enum { SCREEN_FADE_ACTIVE = 1 };

    if (screen_fade_active_flag() == SCREEN_FADE_ACTIVE) {
        battle_stepFrame_body(battle_context);
        return false;
    }
    call_copyMemory_8001850_battle_waitFadeThenSwitchState_803A086();
    call_t1_setMainState1cWithArg(A_game_resetStateAndSetMode_8039570 + 1);
    return true;
}

/* battle_waitFadeThenSwitchState_803A086 */
Next battle_waitFadeThenSwitchState_803A086(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    R3 = 0;
    bool loaded = battle_waitFadeThenSwitchState(R5);
    R2 = set_or_kept(loaded, INIT_IWRAM_BLOCK_SIZE, R2);
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStepFadeSet64_803A0A4 ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
bool dispatch_wait_step(SubMenu *menu);
void battle_stepFrame_body(u32 menu_address);

/* Poll the wait step. When the wait is over, start a screen fade and move the menu on.
 * Then run one frame of the menu. */
static void wait_then_fade_64(SubMenu *menu) {
    if (dispatch_wait_step(menu)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        menu->JumpOffset01 = LINK_MENU_FADE_64;
    }
    battle_stepFrame_body((uintptr_t)menu);
}

Next battle_dispatchStepFadeSet64_803A0A4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    wait_then_fade_64(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenAdvanceStage_803A0BE ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    FADE_RUNNING = 1,           /* active flag of a fade that is still running */
    STAGE_STATE_AFTER_FADE = 8, /* stage state entered once no fade is running */
};

/* Battle stage state, layout as this function uses it. */
typedef struct {
    u8 State;
    u8 SubStep;
} BattleStageRecord;

/* Once no screen fade is running, move the battle stage to its next state and restart
 * its sub-step. A battle frame is run every time. The inherited values are only handed
 * on to the frame step. */
static void wait_fade_then_advance_stage(BattleStageRecord *stage) {
    if (screen_fade_active_flag() != FADE_RUNNING) {
        stage->State = STAGE_STATE_AFTER_FADE;
        stage->SubStep = 0;
    }
    /* The second argument of the frame step is the 0 that the fade check leaves behind. */
    battle_stepFrame_body((uintptr_t)stage);
}

/* battle_waitFadeThenAdvanceStage_803A0BE: 0803A0BE-0803A0D4 THUMB */
Next battle_waitFadeThenAdvanceStage_803A0BE(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    wait_fade_then_advance_stage(G(BattleStageRecord, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_t4FadeWaitStep ── */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
bool dispatch_wait_step(SubMenu *menu);
void battle_stepFrame_body(u32 menu_address);

enum { TASK_JUMP_AFTER_WAIT = 0x6C /* jump offset the task takes once the fade has started */ };

/* battle_t4FadeWaitStep (0803A0D4): poll the wait step. Once nothing is left to wait on, start a
 * screen fade and move the task on. The battle frame is stepped either way. */
static void fade_wait_step_frame(SubMenu *task) {
    if (dispatch_wait_step(task)) {
        set_screen_fade(LINK_FADE_WAIT_OVER, LINK_FADE_TIMER, 0);
        task->JumpOffset01 = TASK_JUMP_AFTER_WAIT;
    }
    battle_stepFrame_body((uintptr_t)task);
}

Next battle_t4FadeWaitStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    fade_wait_step_frame(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_fadeCheckSetState8_803A0EE ── */
u32 screen_fade_active_flag(void);
void battle_stepFrame_body(u32 menu_address);

enum {
    STATE_DURING_FADE = 8 /* value of the first state byte while the fade check fails */
};

/* While a screen fade is running, set the battle state bytes (state 8, step 0),
 * then run one battle frame. The values besides the state record are only carried into the frame step. */
static void step_frame_after_fade_check(Rec_step_frame_after_fade_check_r5 *state) {
    if (screen_fade_active_flag() != 1) {
        state->unk_00 = STATE_DURING_FADE;
        state->unk_01 = 0;
    }
    /* the fade check leaves 0 as the frame step's second value */
    battle_stepFrame_body((uintptr_t)state);
}

/* Thin adapter: writes the frame step's results back and keeps R6 as it was on entry. */
Next battle_fadeCheckSetState8_803A0EE(void) {
    u32 entry_r6 = R6, saved_r5 = R5;
    step_frame_after_fade_check(G(Rec_step_frame_after_fade_check_r5, R5));
    R6 = entry_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_drawConnectedPlayerEntries ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_dispatchTransitionPhase_803A2A4 has no typed C interface yet */
static inline bool call_battle_dispatchTransitionPhase_803A2A4_rfu_drawConnectedPlayerEntries(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchTransitionPhase_803A2A4);
    return ZERO_FLAG();
}

Rec_draw_join_code_header_base *draw_join_code_header(Rec_draw_join_code_header_base *base);
/* generated wrapper: rfu_drawJoinCodeHeader calls its typed function draw_join_code_header directly (C values, no guest registers) */
static inline Rec_draw_join_code_header_base *call_rfu_drawJoinCodeHeader_rfu_drawConnectedPlayerEntries(
    Rec_draw_join_code_header_base *base) {
    return draw_join_code_header(base);
}

u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_rfu_drawConnectedPlayerEntries(void) {
    return read_jack_in_flag();
}

SlotDataPointers lookup_slot_data_pointers(u32 slot);
typedef struct {
    u32 first;
    Rec_read_u16_le_at_offset_0B_base *second;
} call_rfu_lookupSlotDataPointers_803C440_result;
/* generated wrapper: rfu_lookupSlotDataPointers_803C440 calls its typed function lookup_slot_data_pointers directly (C values, no guest registers) */
static inline call_rfu_lookupSlotDataPointers_803C440_result call_rfu_lookupSlotDataPointers_803C440(u32 slot) {
    SlotDataPointers result = lookup_slot_data_pointers(slot);
    return (call_rfu_lookupSlotDataPointers_803C440_result){(u32)(uintptr_t)result.first,
                                                            (Rec_read_u16_le_at_offset_0B_base *)result.second};
}

/* register form: generated wrapper: sprite_drawGlyphString has no typed C interface yet */
static inline void call_sprite_drawGlyphString(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sprite_drawGlyphString);
}

u32 read_u16_le_at_offset_0B(Rec_read_u16_le_at_offset_0B_base *base);
/* generated wrapper: sub_8146728 calls its typed function read_u16_le_at_offset_0B directly (C values, no guest registers) */
static inline u32 call_sub_8146728(Rec_read_u16_le_at_offset_0B_base *base) {
    return read_u16_le_at_offset_0B(base);
}

SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 entry_r5, u32 entry_r6);
/* generated wrapper: sprite_drawFiveDigitNumber_803B9C0 calls its typed function draw_bcd_number directly (C values, no guest registers) */
static inline void call_sub_803B9C0(u32 posHi, u32 posLo, u32 tileHi, u32 value) {
    draw_bcd_number(posHi, posLo, tileHi, value, 0, 0);
}

void set_row_style_flag(u32 row_bit, u32 clear_mode);
/* generated wrapper: submenu_setRowStyleFlag calls its typed function set_row_style_flag directly (C values, no guest registers) */
static inline void call_submenu_setRowStyleFlag(u32 row_bit, u32 clear_mode) {
    set_row_style_flag(row_bit, clear_mode);
}

void draw_connected_player_row(Rec_draw_connected_player_row_player *player, u32 row);

/* register form: generated wrapper: chatbox_waitStepUpdateEntities has no typed C interface yet */
static inline void call_chatbox_waitStepUpdateEntities_rfu_drawConnectedPlayerEntries(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_waitStepUpdateEntities);
}

enum { CONNECTED_PLAYER_ROWS = 4, ROW_HEIGHT = 0x20 };

/* Draw one row: an occupied slot gets its name, code, status icon and row style, an empty row
 * gets the empty-row drawing. */
static void draw_player_row(SubMenu *menu, u32 row) {
    if ((s32)row >= (s32)call_ow_checkJackInFlag_rfu_drawConnectedPlayerEntries()) {
        draw_connected_player_row((Rec_draw_connected_player_row_player *)menu, row);
        return;
    }
    u32 first_slot = ((Rec_try_jack_in_sub_8039CB4_slot *)menu)->unk_0B;
    call_rfu_lookupSlotDataPointers_803C440_result slot = call_rfu_lookupSlotDataPointers_803C440(first_slot + row);

    /* Name glyphs (x 0x27) and code glyphs (x 0x7B). */
    call_sprite_drawGlyphString(0x27, 0x23 + ROW_HEIGHT * row, 6, slot.first, menu->CursorB);
    call_sprite_drawGlyphString(0x7B, 0x23 + ROW_HEIGHT * row, 7, (u32)(uintptr_t)slot.second, menu->CursorBPrev);

    call_sub_803B9C0(0x21, 0x1A + ROW_HEIGHT * row, 4, call_sub_8146728(slot.second));
    call_submenu_setRowStyleFlag(row, 1);
}

/* rfu_drawConnectedPlayerEntries (0803A104): draws the connected-player list. While the byte at
 * +0x18 is set, the transition phase runs first and can end the call early. Otherwise the join-code
 * header and the four rows are drawn, and the chatbox entities are updated.
 *
 * register form: the transition phase and the chatbox update still run on the guest registers. They
 * leave r2, r3 and r8 to r12 there, as the original does. r4 to r7 are kept, as its push and pop do. */
void draw_connected_player_entries(SubMenu *menu) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    u32 menu_address = (uintptr_t)menu;
    bool transition_running = (menu->ScrollX & 0xFF) != 0 &&
                              call_battle_dispatchTransitionPhase_803A2A4_rfu_drawConnectedPlayerEntries(menu_address);

    if (!transition_running) {
        call_rfu_drawJoinCodeHeader_rfu_drawConnectedPlayerEntries((Rec_draw_join_code_header_base *)menu);
        for (u32 row = 0; row < CONNECTED_PLAYER_ROWS; row++) {
            draw_player_row(menu, row);
        }
        call_chatbox_waitStepUpdateEntities_rfu_drawConnectedPlayerEntries(menu_address);
    }
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7;
}

/* The same, for callers that queue sprites next: returns the order word that the drawing leaves in r3.
 * register form: the chatbox update has no typed C interface yet */
u32 draw_player_entries_and_order(SubMenu *menu) {
    draw_connected_player_entries(menu);
    return R3;
}

Next rfu_drawConnectedPlayerEntries(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_connected_player_entries(G(SubMenu, R5));
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_waitStepUpdateEntities ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
CursorOamQueuePosition queue_cursor_oam_and_advance(u32 attr1_bits, u32 attr0_bits, s32 step,
                                                    Rec_chatbox_wait_step_update_entities_chatbox *chatbox);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word);

/* chatbox_waitStepUpdateEntities: 0803A186-0803A1B0 THUMB, bn6f.
 * One frame of a chatbox wait step: queues the blinking wait cursor, then
 * updates all entities and sprites so the world keeps animating. */
enum {
    CHATBOX_WAIT_FLAG = 0x80, /* chatbox event flag that holds the cursor animation */
    CHATBOX_CURSOR_ATTR1_BITS = 4,
    CHATBOX_CURSOR_ATTR0_BASE = 0x21,
    CHATBOX_CURSOR_ATTR0_STRIDE = 0x20 /* per step of the chatbox's byte at unk_0E */
};

/* queue_word is set by the last of these calls: queue_cursor_oam_and_advance, update_estruct_sprites. */
void chatbox_wait_step_update_entities_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word) {
    /* The cursor animation advances only while the wait flag is clear. */
    s32 cursor_step = chatbox_mask_eFlags(CHATBOX_WAIT_FLAG) == 0 ? 1 : 0;
    u32 cursor_attr0 = CHATBOX_CURSOR_ATTR0_BASE + CHATBOX_CURSOR_ATTR0_STRIDE * chatbox->unk_0E;

    *queue_word = queue_cursor_oam_and_advance(CHATBOX_CURSOR_ATTR1_BITS, cursor_attr0, cursor_step, chatbox).order;
    run_all_update_handlers();
    update_estruct_sprites_with_queue_word(queue_word);
}

/* The same for callers that do not need queue_word. */
void chatbox_wait_step_update_entities(Rec_chatbox_wait_step_update_entities_chatbox *chatbox) {
    u32 queue_word = 0;
    chatbox_wait_step_update_entities_with_queue_word(chatbox, &queue_word);
}

/* Thin adapter: r5 is the chatbox pointer. The sprite update can leave saved registers changed. */
Next chatbox_waitStepUpdateEntities(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    chatbox_wait_step_update_entities_with_queue_word(G(Rec_chatbox_wait_step_update_entities_chatbox, R5), &R3);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_stepFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r5, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battle_dispatchTransitionPhase_803A2A4_result;
/* register form: generated wrapper: battle_dispatchTransitionPhase_803A2A4 has no typed C interface yet */
static inline call_battle_dispatchTransitionPhase_803A2A4_result call_battle_dispatchTransitionPhase_803A2A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchTransitionPhase_803A2A4);
    return (call_battle_dispatchTransitionPhase_803A2A4_result){
        R0, R1, R2, R3, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r5;
} call_rfu_drawJoinCodeHeader_result;
/* register form: generated wrapper: rfu_drawJoinCodeHeader has no typed C interface yet */
static inline call_rfu_drawJoinCodeHeader_result call_rfu_drawJoinCodeHeader(u32 r5) {
    R5 = r5;
    GUEST_CALL(rfu_drawJoinCodeHeader);
    return (call_rfu_drawJoinCodeHeader_result){R5};
}

typedef struct {
    u32 r2, r3, r5, r6;
} call_rfu_drawConnectedPlayerRow_803A1D8_result;
/* register form: generated wrapper: rfu_drawConnectedPlayerRow_803A1D8 has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerRow_803A1D8_result call_rfu_drawConnectedPlayerRow_803A1D8(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(rfu_drawConnectedPlayerRow_803A1D8);
    return (call_rfu_drawConnectedPlayerRow_803A1D8_result){R2, R3, R5, R6};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_entity_runAllUpdateHandlers_80465BC_result_battle_stepFrame;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_stepFrame
call_entity_runAllUpdateHandlers_80465BC_battle_stepFrame(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_stepFrame){R2, R3, R4,  R5,  R6, R7,
                                                                              R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r3, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_battle_updateEStructSprites_80465F8_result_battle_stepFrame;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_stepFrame
call_battle_updateEStructSprites_80465F8_battle_stepFrame(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_stepFrame){
        R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_stepFrame: 0803A1B0-0803A1D8 THUMB, bn6f asm03_1_1.s:3130
 * Per frame: if the object's phase byte (+0x18) is set, run the transition phase.
 * If that reports done (Z set), stop there. Otherwise draw the join-code header,
 * draw the four connected-player rows, then run the entity and sprite updates.
 * The toolkit (r10) is not passed; it is pinned to A_eToolkit.
 *
 * Flags: the adapter does not write N/Z/C/V. The last callee (battle_updateEStructSprites,
 * or battle_dispatchTransitionPhase on the early exit) leaves its flags in place, as the
 * original's final pop does. No SET_FLAGS_* form can encode arbitrary N/Z/C/V.
 * r6 is saved on entry and restored on the single return path, as the original does.
 */

void battle_stepFrame_body(u32 menu_address) {
    u32 obj = menu_address;

    /* Phase byte at +0x18: when set, run the transition phase first. */
    if (LD8(obj + 0x18) != 0) {
        call_battle_dispatchTransitionPhase_803A2A4_result phase = call_battle_dispatchTransitionPhase_803A2A4(obj);
        if (phase.z) {
            /* Transition still running: this frame ends here. */
            return;
        }
        obj = phase.r5;
    }

    /* Draw the join-code header, then the four connected-player rows. */
    obj = call_rfu_drawJoinCodeHeader(obj).r5;

    u32 row = 0;
    do {
        call_rfu_drawConnectedPlayerRow_803A1D8_result row_result = call_rfu_drawConnectedPlayerRow_803A1D8(obj, row);
        obj = row_result.r5;
        row = row_result.r6 + 1;
    } while ((s32)row < 4);

    /* Entity updates, then sprite updates. */
    call_entity_runAllUpdateHandlers_80465BC_battle_stepFrame();
    call_battle_updateEStructSprites_80465F8_battle_stepFrame();
}

Next battle_stepFrame(void) {
    u32 entry_r6 = R6;
    battle_stepFrame_body(R5);
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_drawConnectedPlayerRow_803A1D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TablePair get_table_addresses(void);
typedef struct {
    u32 first_table;
    u32 second_table;
} call_sub_803C458_result;
/* generated wrapper: rfu_getByteTables_803C458 calls its typed function get_table_addresses directly (C values, no guest registers) */
static inline call_sub_803C458_result call_sub_803C458(void) {
    TablePair result = get_table_addresses();
    return (call_sub_803C458_result){result.first_table, result.second_table};
}

void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr);

void set_row_style_flag(u32 row_bit, u32 clear_mode);
/* generated wrapper: submenu_setRowStyleFlag calls its typed function set_row_style_flag directly (C values, no guest registers) */
static inline void call_submenu_setRowStyleFlag_rfu_drawConnectedPlayerRow_803A1D8(u32 row_bit, u32 clear_mode) {
    set_row_style_flag(row_bit, clear_mode);
}

/* Draw one connected player's row: a glyph string on the left, a second
 * glyph string on the right, then update the row's style flag.
 * player: the player's connection record (the two strings' lengths at +0x24 and +0x26).
 * row: the row index on screen. */
enum {
    PLAYER_ROW_ORIGIN_Y = 0x23,
    PLAYER_ROW_STRIDE = 0x20,
    LEFT_COLUMN_X = 0x27,
    RIGHT_COLUMN_X = 0x7B,
    LEFT_COLUMN_PALETTE = 6,
    RIGHT_COLUMN_PALETTE = 7
};

void draw_connected_player_row(Rec_draw_connected_player_row_player *player, u32 row) {
    call_sub_803C458_result texts = call_sub_803C458();
    u32 row_y = PLAYER_ROW_ORIGIN_Y + PLAYER_ROW_STRIDE * row;

    /* Left column: the first table is the text, limited to the player's first length. */
    draw_glyph_string(LEFT_COLUMN_X, row_y, LEFT_COLUMN_PALETTE, texts.first_table, player->unk_24, (uintptr_t)player,
                      row, texts.second_table, 0);

    /* Right column: the second table is the text, limited to the player's second length. */
    draw_glyph_string(RIGHT_COLUMN_X, row_y, RIGHT_COLUMN_PALETTE, texts.second_table, player->unk_26,
                      (uintptr_t)player, row, texts.second_table, 0);

    call_submenu_setRowStyleFlag_rfu_drawConnectedPlayerRow_803A1D8(row, 0);
}

/* The text position left behind by the row: an empty right column never
 * advances it, so it stays at the start of the right column's text. */
static u32 row_end_text_position(const Rec_draw_connected_player_row_player *player, u32 drawn_position) {
    if (player->unk_26 == 0) {
        return call_sub_803C458().second_table;
    }
    return drawn_position;
}

/* rfu_drawConnectedPlayerRow_803A1D8: r5 = player record, r6 = row index.
 * The original pushes and pops r4, so r4 is restored to its entry value. */
Next rfu_drawConnectedPlayerRow_803A1D8(void) {
    u32 saved_r4 = R4;
    draw_connected_player_row(G(Rec_draw_connected_player_row_player, R5), R6);
    R2 = A_eS200A290; /* what the call leaves there */
    R3 = row_end_text_position(G(Rec_draw_connected_player_row_player, R5), R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_drawJoinCodeHeader ── */
u32 run_leaf_unless_jumptable_18(void);
/* generated wrapper: rfu_call8049D7CUnlessMainIndex18_803C418 calls its typed function run_leaf_unless_jumptable_18 directly (C values, no guest registers) */
static inline u32 call_sub_803C418(void) {
    return run_leaf_unless_jumptable_18();
}

SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 entry_r5, u32 entry_r6);
/* generated wrapper: sprite_drawFiveDigitNumber_803B9C0 calls its typed function draw_bcd_number directly (C values, no guest registers) */
static inline void call_sub_803B9C0_rfu_drawJoinCodeHeader(u32 posHi, u32 posLo, u32 tileHi, u32 value) {
    draw_bcd_number(posHi, posLo, tileHi, value, 0, 0);
}

void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr);

enum {
    TITLE_X = 0x43,
    TITLE_Y = 2,
    TITLE_PALETTE = 0xA,
    CODE_NUMBER_X = 0x1A,
    CODE_NUMBER_Y = 7,
    CODE_NUMBER_TILE_HIGH = 4
};

/* The header block as this function uses it: the title string lies past the end of the header record. */
typedef struct {
    u8 pad_00[0xF0];
    u8 text[];
} JoinCodeTitle;

/* Draws the "join code" header: the title glyph string held in the block at
 * `base` (limited to the block's character count), then the join code number
 * below the call that fetches it. Returns base unchanged. */
Rec_draw_join_code_header_base *draw_join_code_header(Rec_draw_join_code_header_base *base) {
    const JoinCodeTitle *title = (const JoinCodeTitle *)base;
    u16 title_max_chars = base->unk_24;

    draw_glyph_string(TITLE_X, TITLE_Y, TITLE_PALETTE, (uintptr_t)title->text, title_max_chars, (uintptr_t)base, 0, 0,
                      0);

    u32 join_code = call_sub_803C418();
    call_sub_803B9C0_rfu_drawJoinCodeHeader(CODE_NUMBER_X, CODE_NUMBER_Y, CODE_NUMBER_TILE_HIGH, join_code);
    return base;
}

/* rfu_drawJoinCodeHeader(r5 = base) -> r5 (unchanged); r4, r6 and r7 are restored as the original's pop does. */
Next rfu_drawJoinCodeHeader(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = (u32)(uintptr_t)draw_join_code_header(G(Rec_draw_join_code_header_base, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_setRowStyleFlag ── */
void clear_status_flags(u32 mask);
u32 set_status_bits(u32 bits);

enum {
    SHIFT_OUT_AMOUNT = 32 /* shifting a word by this much or more leaves nothing */
};

/* Left shift by a variable amount: only the low byte of the amount is used,
 * and shifts of 32 or more give 0. */
static u32 lsl_by_register(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= SHIFT_OUT_AMOUNT) {
        return 0;
    }
    return value << amount;
}

/* Set or clear one row-style bit of the menu status flags, selected by 'row_bit'.
 * A 'clear_mode' of zero clears the bit; any other value sets it. */
void set_row_style_flag(u32 row_bit, u32 clear_mode) {
    u32 flag_mask = lsl_by_register(1, row_bit);

    if (clear_mode == 0) {
        clear_status_flags(flag_mask);
    } else {
        set_status_bits(flag_mask);
    }
}

/* submenu_setRowStyleFlag: 0803A238-0803A252 THUMB, bn6f asm03_1_1.s:3210
 * r0 = row bit number, r1 = clear-mode selector. Output r2 = the status struct's address. */
Next submenu_setRowStyleFlag(void) {
    set_row_style_flag(R0, R1);
    R2 = A_eS200A290;
    RETURN_TO_CALLER();
}

/* ── rfu_setByte18ClearByte2_803A252 ── */
/* Mark an object as flagged (byte +0x18 = 1) and clear its byte at +2. */
void mark_object_flagged_clear_byte2(Rec_mark_object_flagged_clear_byte2_object *object) {
    object->unk_18 = 1;
    object->unk_02 = 0;
}

/* rfu_setByte18ClearByte2_803A252(r5 = object) */
Next rfu_setByte18ClearByte2_803A252(void) {
    mark_object_flagged_clear_byte2(G(Rec_mark_object_flagged_clear_byte2_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_transitionResetScreenLayers_803A25C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_803A25C(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

void blit_tile_table_entry(u32 index);

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline u32 call_CopyByEightWords_sub_803A25C(u32 src, u32 dest, u32 size) {
    return copy_by_eight_words_CopyByEightWords(src, dest, size, 0).size;
}

enum {
    RESET_LCD_CONTROL = 0x1F40,  /* all four BG layers and sprites on, 1D sprite tile mapping */
    FIRST_RELOAD_TILE_ENTRY = 4, /* BG tile table entries blitted by the reset */
    SECOND_RELOAD_TILE_ENTRY = 5,
    TILE_DATA_COPY_SIZE = 0x20 /* bytes of tile data copied into the work area */
};

/* Reset the render state and reload the tile data for one owner object.
 * Clears the owner's flag byte, resets the LCD control, terminates two
 * GFX animations, blits two BG tile table entries, zeroes two render-info
 * halfwords, and copies the tile data into the work area.
 * Returns the size value left by the copy. */
u32 reset_render_and_reload_tiles(Rec_reset_render_and_reload_tiles_owner *owner) {
    owner->unk_18 = 0;

    call_SetRenderInfoLCDControl_sub_803A25C(RESET_LCD_CONTROL);

    call_TerminateGFXAnim(0);
    call_TerminateGFXAnim(1);

    blit_tile_table_entry(FIRST_RELOAD_TILE_ENTRY);
    blit_tile_table_entry(SECOND_RELOAD_TILE_ENTRY);

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollXAlt = 0;
    renderInfo->BG2ScrollX = 0;

    return call_CopyByEightWords_sub_803A25C(A_byte_87E672C, A_unk_3001AE0, TILE_DATA_COPY_SIZE);
}

/* battle_transitionResetScreenLayers_803A25C: r5 = owner object -> r2 = size value left by the copy.
 * The tile blit can change r4 and r5, so they are put back as the original's pop does. */
Next battle_transitionResetScreenLayers_803A25C(void) {
    u32 saved_r4 = R4;
    u32 owner = R5;
    R2 = reset_render_and_reload_tiles(G(Rec_reset_render_and_reload_tiles_owner, owner));
    R4 = saved_r4;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchTransitionPhase_803A2A4 ── */
/* Dispatches the battle's split-screen transition to the handler of its current phase.
 * The phase byte of the transition state is a byte offset into the handler table. */

enum {
    PHASE_WAIT_THEN_SETUP_WIPE = 0,
    PHASE_SCREEN_WIPE = 4,
    PHASE_TIMER = 8,
    PHASE_SPLIT_SCROLL_INTRO = 12,
    PHASE_SPLIT_SCROLL_DRAW = 16
};

void chatbox_wait_then_setup_wipe(Rec_chatbox_wait_step_update_entities_chatbox *chatbox);
ScreenWipeStepResult run_screen_wipe_step(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in);
TimerTransitionStep step_timer_transition(Rec_draw_split_strip_scroll_obj *object, u32 sound_param);
BgRowWrite run_split_scroll_intro_step(Rec_draw_split_strip_scroll_obj *task);
SplitScreenFrame draw_split_screen_frame(SubMenu *submenu);

/* Run the handler for the current transition phase and return its result.
 * layer_offset and src_end are set by the phase handlers that draw; the others leave them as they are. */
u32 dispatch_transition_phase(SubMenu *state, u32 *layer_offset, u32 *src_end) {
    u32 result = 0;

    switch (state->JumpOffset02) {
    case PHASE_WAIT_THEN_SETUP_WIPE:
        chatbox_wait_then_setup_wipe((Rec_chatbox_wait_step_update_entities_chatbox *)state);
        result = 1;
        break;
    case PHASE_SCREEN_WIPE:
        ScreenWipeStepResult step_result = run_screen_wipe_step((Rec_chatbox_wait_step_update_entities_chatbox *)state);
        *src_end = ((*src_end) & step_result.keptMask) | step_result.srcEnd;
        *layer_offset = ((*layer_offset) & step_result.keptMask) | step_result.layerOffset;
        result = 0;
        break;
    case PHASE_TIMER:
        TimerTransitionStep transition_step = step_timer_transition((Rec_draw_split_strip_scroll_obj *)state, 0);
        *src_end = transition_step.srcEnd;
        *layer_offset = transition_step.layerOffset;
        result = transition_step.status;
        break;
    case PHASE_SPLIT_SCROLL_INTRO:
        BgRowWrite row_write = run_split_scroll_intro_step((Rec_draw_split_strip_scroll_obj *)state);
        *src_end = row_write.srcEnd;
        *layer_offset = row_write.layerOffset;
        result = 0;
        break;
    case PHASE_SPLIT_SCROLL_DRAW:
        SplitScreenFrame screen_frame = draw_split_screen_frame(state);
        *src_end = screen_frame.valueSprite.order;
        *layer_offset = screen_frame.valueSprite.layer;
        result = 0;
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* battle_dispatchTransitionPhase_803A2A4: r5 = transition state; returns handler result in r0. */
Next battle_dispatchTransitionPhase_803A2A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = dispatch_transition_phase(G(SubMenu, saved_r5), &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_waitFlagThenSetupWipe_803A2CC ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void load_gfx_anim(Rec_load_gfx_anim_script *script);

void chatbox_wait_step_update_entities_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word);
/* generated wrapper: chatbox_waitStepUpdateEntities calls its typed function chatbox_wait_step_update_entities directly (C values, no guest registers) */
static inline void call_chatbox_waitStepUpdateEntities_chatbox_waitFlagThenSetupWipe_803A2CC(
    Rec_chatbox_wait_step_update_entities_chatbox *chatbox, u32 *queue_word) {
    chatbox_wait_step_update_entities_with_queue_word(chatbox, queue_word);
}

enum {
    CHATBOX_WAIT_FLAG_chatbox_waitFlagThenSetupWipe_803A2CC = 0x80, /* chatbox event flag this step tests */
    WIPE_LCD_CONTROL = 0x7F40,                                      /* display control value used for the wipe */
    WIPE_WIN0_LEFT = 0,
    WIPE_WIN0_RIGHT = 0xF0,
    WIPE_WIN0_TOP = 0,
    WIPE_WIN0_BOTTOM = 0xF0,
    WIPE_WIN1_LEFT = 0,
    WIPE_WIN1_RIGHT = 0x61,
    WIPE_WIN1_TOP = 0x40,
    WIPE_WIN1_BOTTOM = 0xA1,
    WIPE_WINDOW_INSIDE_LAYERS = 0x1F,
    WIPE_OUTSIDE_WINDOW_LAYERS = 0x11,
    CHATBOX_STATE_WIPE_STARTED = 4
};

/* Horizontal window edges at the start of the wipe block, layout as this function uses it. */
typedef struct {
    u8 Win0Right;
    u8 Win0Left;
    u8 pad_02[2];
    u8 Win1Right;
    u8 Win1Left;
} WipeWindowEdges;

/* Chatbox wait-then-wipe step. When the chatbox event flag is clear, set the LCD control,
 * write the window parameters of the wipe, load the wipe animation, copy the palette word
 * and move the chatbox to its next state. Every call then runs one wait/update step. */
void chatbox_wait_then_setup_wipe_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                  u32 *queue_word) {
    if (chatbox_mask_eFlags(CHATBOX_WAIT_FLAG_chatbox_waitFlagThenSetupWipe_803A2CC) == 0) {
        set_render_info_lcd_control_SetRenderInfoLCDControl(WIPE_LCD_CONTROL);

        S200F3A0 *wipe = eToolkit.Unk200f3a0_Ptr;
        WipeWindowEdges *edges = (WipeWindowEdges *)wipe;
        edges->Win0Left = WIPE_WIN0_LEFT;
        edges->Win1Left = WIPE_WIN1_LEFT;
        edges->Win0Right = WIPE_WIN0_RIGHT;
        edges->Win1Right = WIPE_WIN1_RIGHT;
        wipe->Unk_03 = WIPE_WIN0_TOP;
        wipe->Win1Top = WIPE_WIN1_TOP;
        wipe->Unk_02 = WIPE_WIN0_BOTTOM;
        wipe->Win1Bottom = WIPE_WIN1_BOTTOM;
        wipe->Window0InsideLayers = WIPE_WINDOW_INSIDE_LAYERS;
        wipe->Win1InsideLayers = WIPE_WINDOW_INSIDE_LAYERS;
        wipe->OutsideWindowLayers = WIPE_OUTSIDE_WINDOW_LAYERS;

        /* wipe animation script in ROM; no typed global is declared for it */
        load_gfx_anim(byte_80392A8);

        u16 paletteWord = word_87E672E;
        palette_3001960 = paletteWord;

        chatbox->unk_02 = CHATBOX_STATE_WIPE_STARTED;
    }

    call_chatbox_waitStepUpdateEntities_chatbox_waitFlagThenSetupWipe_803A2CC(chatbox, queue_word);
}

/* The same for callers that do not need queue_word. */
void chatbox_wait_then_setup_wipe(Rec_chatbox_wait_step_update_entities_chatbox *chatbox) {
    u32 queue_word = 0;
    chatbox_wait_then_setup_wipe_with_queue_word(chatbox, &queue_word);
}

/* chatbox_waitFlagThenSetupWipe_803A2CC: always returns 1. */
Next chatbox_waitFlagThenSetupWipe_803A2CC(void) {
    chatbox_wait_then_setup_wipe_with_queue_word(G(Rec_chatbox_wait_step_update_entities_chatbox, R5), &R3);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_screenWipeStep ── */
void chatbox_wait_step_update_entities_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word);
/* generated wrapper: chatbox_waitStepUpdateEntities calls its typed function chatbox_wait_step_update_entities directly (C values, no guest registers) */
static inline void call_chatbox_waitStepUpdateEntities(Rec_chatbox_wait_step_update_entities_chatbox *chatbox,
                                                       u32 *queue_word) {
    chatbox_wait_step_update_entities_with_queue_word(chatbox, queue_word);
}

BgCopyResult blit_table_entry_tiles(u32 index);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
BgRowWrite draw_split_strip_scroll(SubMenu *obj);

enum {
    WINDOW_EDGE_STEP = 0x30, /* how far each window edge moves per frame */
    WIPE_END_EDGE = 0x71,    /* window 1 bottom edge value that ends the wipe */
    WIPE_TILE_TABLE_ENTRY = 6,
    WIPE_FIRST_BACKGROUND = 2,
    WIPE_SECOND_BACKGROUND = 3,
    WIPE_WIDTH_TILES = 30,
    WIPE_HEIGHT_TILES = 20,
    POST_WIPE_UNK_1A = 15,
    POST_WIPE_JUMP_OFFSET = 8 /* menu step that follows the wipe */
};

/* layout as this function uses it: the window 0 vertical edges in the toolkit's window block */
typedef struct {
    u8 pad_00[4];
    u8 Win0Bottom;
    u8 Win0Top;
} ScreenWipeWindow0Edges;

/* What the step leaves for its caller besides the memory writes. */

/* Advance the screen-wipe effect by one step: the window edges move in opposite
 * directions. When the window 1 bottom edge lands on its end value the wipe is
 * finished: blit the final tiles, fill both backgrounds, draw the split scroll
 * strips and reset the menu's wipe fields. Otherwise run the normal wait-step
 * update.
 * queue_word is set by the last of these calls: draw_split_strip_scroll, chatbox_wait_step_update_entities; it stays as it is when there is none. */
ScreenWipeStepResult run_screen_wipe_step_with_queue_word(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in,
                                                          u32 *queue_word) {
    ScreenWipeStepResult result = {~0u, 0, 0, true, false, false};
    S200F3A0 *wipe = eToolkit.Unk200f3a0_Ptr;
    ScreenWipeWindow0Edges *window0 = (ScreenWipeWindow0Edges *)eToolkit.Unk200f3a0_Ptr;

    window0->Win0Top += WINDOW_EDGE_STEP;
    window0->Win0Bottom -= WINDOW_EDGE_STEP;
    wipe->Win1Top += WINDOW_EDGE_STEP;
    u32 bottomEdge = wipe->Win1Bottom - WINDOW_EDGE_STEP; /* compared before truncation to a byte */
    wipe->Win1Bottom = bottomEdge;

    if (bottomEdge == WIPE_END_EDGE) {
        SubMenu *menu = (SubMenu *)chatbox_in;

        blit_table_entry_tiles(WIPE_TILE_TABLE_ENTRY);
        fill_background_rect(0, 0, WIPE_FIRST_BACKGROUND, 0, WIPE_WIDTH_TILES, WIPE_HEIGHT_TILES);
        fill_background_rect(0, 0, WIPE_SECOND_BACKGROUND, 0, WIPE_WIDTH_TILES, WIPE_HEIGHT_TILES);
        BgRowWrite lastWrite = draw_split_strip_scroll(menu);
        *queue_word = lastWrite.srcEnd;

        ((Rec_draw_split_strip_scroll_obj *)menu)->unk_19 = 0;
        menu->MenuFlags = 0;
        menu->Unk_1a = POST_WIPE_UNK_1A;
        menu->JumpOffset02 = POST_WIPE_JUMP_OFFSET;

        result.keptMask = 0;
        result.layerOffset = lastWrite.layerOffset;
        result.srcEnd = lastWrite.srcEnd;
        result.keptFlags = false;
        result.carry = true; /* the strip loop ends on an equal compare */
    } else {
        call_chatbox_waitStepUpdateEntities(chatbox_in, queue_word);
    }
    return result;
}

/* The same for callers that do not need queue_word. */
ScreenWipeStepResult run_screen_wipe_step(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in) {
    u32 queue_word = 0;
    return run_screen_wipe_step_with_queue_word(chatbox_in, &queue_word);
}

void advance_screen_wipe_step(Rec_chatbox_wait_step_update_entities_chatbox *chatbox_in) {
    u32 queue_word = 0;
    run_screen_wipe_step_with_queue_word(chatbox_in, &queue_word);
}

/* chatbox_screenWipeStep(r5 = chatbox) -> r0 = 0. */
Next chatbox_screenWipeStep(void) {
    ScreenWipeStepResult result =
        run_screen_wipe_step_with_queue_word(G(Rec_chatbox_wait_step_update_entities_chatbox, R5), &R3);
    R0 = 0;
    R2 = (R2 & result.keptMask) | result.layerOffset;
    R3 = (R3 & result.keptMask) | result.srcEnd;
    cpu.c = (CARRY_FLAG() & result.keptFlags) | result.carry;
    cpu.v = (OVERFLOW_FLAG() & result.keptFlags) | result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_timerTransition ── */
void load_gfx_anim(Rec_load_gfx_anim_script *script);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BgRowWrite draw_split_strip_scroll(SubMenu *obj);

enum { TRANSITION_SOUND = 0xB7, STATE_TIMER_EXPIRED = 0x0C };

/* object_timerTransition: 0803A39C-0803A3C4
 * Counts the object's transition timer down by one. When the timer is already
 * at zero or has just reached zero, it loads the transition animation script,
 * plays the transition sound and moves the object to its timer-expired state.
 * Then it updates the split-strip scroll. */
TimerTransitionStep step_timer_transition(Rec_draw_split_strip_scroll_obj *object, u32 sound_param) {
    s32 timer = object->unk_1A - 1;
    object->unk_1A = timer;

    if (timer <= 0) {
        load_gfx_anim(byte_80392D8);
        play_sound_effect(TRANSITION_SOUND, sound_param);
        object->unk_02 = STATE_TIMER_EXPIRED;
    }

    BgRowWrite lastWrite = draw_split_strip_scroll((SubMenu *)object);
    return (TimerTransitionStep){0, lastWrite.layerOffset, lastWrite.srcEnd};
}

/* The same step for C callers, which have no sound parameter to hand on. Returns 0. */
u32 update_timer_transition(Rec_draw_split_strip_scroll_obj *object) {
    return step_timer_transition(object, 0).status;
}

Next object_timerTransition(void) {
    TimerTransitionStep step = step_timer_transition(G(Rec_draw_split_strip_scroll_obj, R5), R9);
    R0 = step.status;
    R2 = step.layerOffset;
    R3 = step.srcEnd;
    RETURN_TO_CALLER();
}

/* ── battle_splitScrollIntroStep_803A3C4 ── */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
void load_gfx_anim(Rec_load_gfx_anim_script *script);
BgRowWrite draw_split_strip_scroll(SubMenu *obj);

enum {
    SPLIT_SCROLL_SPEED = 8,            /* window edge movement per frame */
    SPLIT_SCROLL_END_BOTTOM = 0x91,    /* window 1 bottom edge at which the split is complete */
    SPLIT_SCROLL_LCD_CONTROL = 0x1F40, /* display control once the split is complete */
    PHASE_AFTER_SPLIT = 0x10           /* task phase offset that follows the split */
};

/* Window 0 edges in the toolkit's scroll record, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 Win0Bottom;
    u8 Win0Top;
} SplitScrollWindow0;

/* Move the two window strips apart, switch over to the next phase when they are fully open,
 * then draw the scrolling strips. */
BgRowWrite run_split_scroll_intro_step(Rec_draw_split_strip_scroll_obj *task) {
    SplitScrollWindow0 *window0 = (SplitScrollWindow0 *)eToolkit.Unk200f3a0_Ptr;
    S200F3A0 *scroll = eToolkit.Unk200f3a0_Ptr;

    window0->Win0Top -= SPLIT_SCROLL_SPEED;
    window0->Win0Bottom += SPLIT_SCROLL_SPEED;
    scroll->Win1Top -= SPLIT_SCROLL_SPEED;

    /* compared as the untruncated sum */
    u32 bottom = scroll->Win1Bottom + SPLIT_SCROLL_SPEED;
    scroll->Win1Bottom = bottom;

    if (bottom == SPLIT_SCROLL_END_BOTTOM) {
        set_render_info_lcd_control_SetRenderInfoLCDControl(SPLIT_SCROLL_LCD_CONTROL);
        /* the animation scripts are ROM data known only by their addresses */
        load_gfx_anim(off_8039308);
        load_gfx_anim(byte_8039350);
        task->unk_02 = PHASE_AFTER_SPLIT;
    }

    return draw_split_strip_scroll((SubMenu *)task);
}

/* Split-screen strip scroll step, called once per frame. Always returns 0. */
u32 step_split_strip_scroll(Rec_draw_split_strip_scroll_obj *task) {
    run_split_scroll_intro_step(task);
    return 0;
}

/* battle_splitScrollIntroStep_803A3C4(r5 = task) -> r0 = 0 */
Next battle_splitScrollIntroStep_803A3C4(void) {
    BgRowWrite last_write = run_split_scroll_intro_step(G(Rec_draw_split_strip_scroll_obj, R5));
    R0 = 0;
    R2 = last_write.layerOffset;
    R3 = last_write.srcEnd;
    RETURN_TO_CALLER();
}

/* ── battle_splitScrollDrawAndQueueOam_803A410 ── */
BgRowWrite draw_split_strip_scroll(SubMenu *obj);
SubMenu *scroll_background_columns(SubMenu *obj);
call_sprite_queueOamEntryAt_result draw_value_pair_and_queue_oam(Rec_draw_value_pair_and_queue_oam_object *object);

/* Draw one frame of the split screen: the scrolling strips, the background column
 * scroll, then the value pair and its OAM sprites. */
SplitScreenFrame draw_split_screen_frame(SubMenu *submenu) {
    SplitScreenFrame frame;

    draw_split_strip_scroll(submenu);
    frame.submenu = scroll_background_columns(submenu);
    frame.valueSprite = draw_value_pair_and_queue_oam((Rec_draw_value_pair_and_queue_oam_object *)frame.submenu);
    return frame;
}

/* Draw one split-screen frame and return the submenu's address. */
u32 battle_splitScrollDrawAndQueueOam(SubMenu *submenu) {
    return (uintptr_t)draw_split_screen_frame(submenu).submenu;
}

/* battle_splitScrollDrawAndQueueOam_803A410: draws one frame for the submenu; r0 = 0 on return.
 * r1-r3, carry and overflow are those of the value sprite drawing; r4-r7 are kept. */
Next battle_splitScrollDrawAndQueueOam_803A410(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SplitScreenFrame frame = draw_split_screen_frame(G(SubMenu, R5));
    R0 = 0;
    R1 = frame.valueSprite.attr2, R2 = frame.valueSprite.layer, R3 = frame.valueSprite.order;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    cpu.c = frame.valueSprite.carry, cpu.v = frame.valueSprite.overflow;
    RETURN_TO_CALLER();
}

/* ── drawSplitStripScroll ── */
BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u16 *src, s32 count);

enum {
    SPLIT_STRIP_ROWS = 4,     /* each strip is four BG tile rows */
    SPLIT_ROW_STRIDE = 0x40,  /* bytes per row in a tile-ID buffer */
    SPLIT_ROW_WIDTH = 0x20,   /* tiles per row */
    UPPER_STRIP_BG_ROW = 4,   /* first BG map row of the upper strip */
    LOWER_STRIP_BG_ROW = 0xC, /* first BG map row of the lower strip */
};

/* Layout as this function uses it: a byte counter that ticks down once per call. */
typedef struct {
    u8 pad_00[0x19];
    u8 ScrollCounter;
} SplitScrollRecord;

/* Redraws four BG rows of one strip from a tile-ID buffer. Each row starts at the
 * scroll counter's column (or its mirror image, row width - counter, when `mirrored`).
 * Returns what the last row write reported. */
static BgRowWrite draw_strip_rows(SubMenu *obj, u32 firstBgRow, const u8 *buffer, bool mirrored) {
    SplitScrollRecord *scroll = (SplitScrollRecord *)obj;
    BgRowWrite lastWrite = {0};

    for (u32 row = 0; row < SPLIT_STRIP_ROWS; row++) {
        u32 counter = scroll->ScrollCounter;
        u32 startColumn = mirrored ? SPLIT_ROW_WIDTH - counter : counter;
        lastWrite = bg_write_tile_row(startColumn, firstBgRow + row, 1, (u16 *)(buffer + row * SPLIT_ROW_STRIDE),
                                      SPLIT_ROW_WIDTH);
    }
    return lastWrite;
}

/* Tick the scroll counter down, then redraw the upper strip (straight) and
 * the lower strip (mirrored, scrolling the other way).
 * Returns what the last row write of the lower strip reported. */
BgRowWrite draw_split_strip_scroll(SubMenu *obj) {
    SplitScrollRecord *scroll = (SplitScrollRecord *)obj;

    scroll->ScrollCounter--;
    draw_strip_rows(obj, UPPER_STRIP_BG_ROW, (const u8 *)split_scroll_upper_tiles, false);
    return draw_strip_rows(obj, LOWER_STRIP_BG_ROW, (const u8 *)split_scroll_lower_tiles, true);
}

Next drawSplitStripScroll(void) {
    BgRowWrite lastWrite = draw_split_strip_scroll(G(SubMenu, R5));
    R2 = lastWrite.layerOffset;
    R3 = lastWrite.srcEnd;
    RETURN_TO_CALLER();
}

/* ── battle_stepScrollAndCopyTwoTileRects_803A470 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r6;
    Rec_CopyBackgroundTiles_result_sub_803A470_r7 *r7;
} call_CopyBackgroundTiles_result_sub_803A470;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_803A470 call_CopyBackgroundTiles_sub_803A470(u32 r0, u32 r1, u32 r2,
                                                                                               u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_803A470){R6, G(Rec_CopyBackgroundTiles_result_sub_803A470_r7, R7)};
}

/* Scrolls the background column counter at obj+0x1B by 12 (capped at 0x78) and
 * redraws the two tile strips of the scrolling background. Each strip gets a
 * fine X offset in RenderInfo and a coarse tile column derived from the counter.
 * Returns obj unchanged. */
SubMenu *scroll_background_columns(SubMenu *obj) {
    Rec_scroll_background_columns_render_info *render_info =
        G(Rec_scroll_background_columns_render_info, LD32(A_eToolkit + oToolkit_RenderInfoPtr));

    /* Advance the scroll counter, clamped to 0x78. */
    u32 scroll = LD8((u32)(uintptr_t)obj + 0x1B) + 0xC;
    if ((s32)scroll > 0x78) {
        scroll = 0x78;
    }
    ST8((u32)(uintptr_t)obj + 0x1B, scroll);

    /* Fine X offset of the first strip: 8 - (scroll & 7). */
    ST16((u32)(uintptr_t)render_info + 0x14, 8 - (scroll & 7));

    /* register form: CopyBackgroundTiles reads the render-info pointer from r7 on entry,
     * and the generated wrapper has no r7 argument, so r7 is set here as the original does. */
    R7 = (u32)(uintptr_t)render_info;

    /* Redraw the first strip, starting at column (scroll - 0x70) / 8 (arithmetic shift). */
    call_CopyBackgroundTiles_result_sub_803A470 first = call_CopyBackgroundTiles_sub_803A470(
        (u32)(((s32)scroll - 0x70) >> 3), 4, 2, A_reqBBS_requestInfo_textOffsets, 0xE, 4);

    /* The original continues with the r7 the callee returned. */
    /* The second strip runs the other way: phase = 0x70 - scroll + 0x90 = 0x100 - scroll.
     * The original re-reads the counter from memory here. */
    u32 phase = (0x70 - LD8((u32)(uintptr_t)obj + 0x1B)) + 0x90;
    ST16((u32)(uintptr_t)first.r7 + 0x18, 8 - (phase & 7));

    /* Redraw the second strip from its column. */
    call_CopyBackgroundTiles_sub_803A470((u32)((s32)phase >> 3), 0xC, 3, A_unk_2029E04, 0xE, 4);

    return obj;
}

/* battle_stepScrollAndCopyTwoTileRects_803A470: scrolls the background columns of the object in r5. r5 is returned unchanged.
 * r4, r6 and r7 are restored to their entry values, as the original's pop does. */
Next battle_stepScrollAndCopyTwoTileRects_803A470(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = (u32)(uintptr_t)scroll_background_columns(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_drawValuePairAndQueueOam ── */
u32 run_leaf_unless_jumptable_18(void);
u32 read_u16_le_at_offset_0B(Rec_read_u16_le_at_offset_0B_base *base);
void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr);
QueuedIcon queue_oam_entry_at(u32 x, u32 y, u32 digit_tile_hi, u32 number, u32 saved_first, u32 saved_second);

enum {
    FIRST_TEXT_X = 8,
    FIRST_TEXT_Y = 0x13,
    SECOND_TEXT_X = 0xA8,
    SECOND_TEXT_Y = 0x83,
    TEXT_PALETTE = 6,
    FIRST_ICON_X = 0x58,
    FIRST_ICON_Y = 0x18,
    SECOND_ICON_X = 0x80,
    SECOND_ICON_Y = 0x88,
    ICON_DIGIT_TILE_HI = 4,
    FIRST_TEXT_SIZE = 0x20,
    SECOND_TEXT_SIZE = 0x10
};

/* The submenu's readout buffers; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xF0];
    u8 FirstText[FIRST_TEXT_SIZE];
    u8 SecondText[SECOND_TEXT_SIZE];
    Rec_read_u16_le_at_offset_0B_base SecondNumber;
} SubMenuReadout;

/* Draws the two text readouts of the submenu and queues an icon with a number for each.
 * The object's halfword unk_24 limits the characters drawn per string.
 * The saved values are the ones the callees keep in their stack frames. */
static call_sprite_queueOamEntryAt_result draw_readouts(Rec_draw_value_pair_and_queue_oam_object *object,
                                                        u32 saved_second, u32 return_address) {
    SubMenuReadout *readout = (SubMenuReadout *)object;
    u32 object_address = (uintptr_t)object;

    /* First readout and its icon. The third saved value of this draw is stack scratch
     * that the second draw overwrites. */
    draw_glyph_string(FIRST_TEXT_X, FIRST_TEXT_Y, TEXT_PALETTE, (uintptr_t)readout->FirstText, object->unk_24,
                      object_address, saved_second, 0, return_address);
    u32 first_number = run_leaf_unless_jumptable_18();
    queue_oam_entry_at(FIRST_ICON_X, FIRST_ICON_Y, ICON_DIGIT_TILE_HI, first_number, object_address, saved_second);

    /* Second readout and its icon. */
    u32 second_text = (uintptr_t)readout->SecondText;
    draw_glyph_string(SECOND_TEXT_X, SECOND_TEXT_Y, TEXT_PALETTE, second_text, object->unk_24, object_address,
                      saved_second, second_text, return_address);
    u32 second_number = read_u16_le_at_offset_0B(&readout->SecondNumber);
    QueuedIcon icon = queue_oam_entry_at(SECOND_ICON_X, SECOND_ICON_Y, ICON_DIGIT_TILE_HI, second_number,
                                         object_address, saved_second);

    /* The carry and overflow flags stay as the last queue call left them; it does not report them. */
    return (call_sprite_queueOamEntryAt_result){icon.attr2, icon.layer, icon.order, object_address, false, false};
}

call_sprite_queueOamEntryAt_result draw_value_pair_and_queue_oam(Rec_draw_value_pair_and_queue_oam_object *object) {
    return draw_readouts(object, 0, 0);
}

/* The original pushes and pops r4, so the entry value is restored on return. */
Next sprite_drawValuePairAndQueueOam(void) {
    u32 saved_r4 = R4;
    call_sprite_queueOamEntryAt_result last = draw_readouts(G(Rec_draw_value_pair_and_queue_oam_object, R5), R6, LR);
    R2 = last.layer;
    R3 = last.order;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── rfu_pollLinkStepAndStoreValue_803A524 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3, r7, r10;
} call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524
call_dispatch_803C620_rfu_pollLinkStepAndStoreValue_803A524(void) {
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524){R0, R1, R3, R7, R10};
}

void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_pollLinkStepAndStoreValue_803A524(void) {
    set_rfu_state_ended();
}

void init_link_hardware(void);
/* generated wrapper: rfu_initLinkSession_8147F98 calls its typed function init_link_hardware directly (C values, no guest registers) */
static inline void call_sub_8147F98(void) {
    init_link_hardware();
}

/* Poll the RFU link step. When dispatch reports a valid step (no error and a
 * nonzero value), end the RFU state, store the step's table byte at out+1,
 * and return 1. Otherwise return 0. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static u32 poll_link_step_and_store_value_inner(Rec_poll_link_step_and_store_value_r5 *r5) {
    call_dispatch_803C620_result_rfu_pollLinkStepAndStoreValue_803A524 dispatch =
        call_dispatch_803C620_rfu_pollLinkStepAndStoreValue_803A524();
    u32 step = dispatch.r0;

    if (dispatch.r1 != 0 || step == 0) {
        call_sub_8147F98();
        return 0;
    }

    call_rfu_setStateEnded_rfu_pollLinkStepAndStoreValue_803A524();
    u32 table_value = dword_803A554[step];
    r5->unk_01 = table_value;
    call_sub_8147F98();
    return 1;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 poll_link_step_and_store_value(u32 r4, Rec_poll_link_step_and_store_value_r5 *r5) {
    u32 kept_r4 = R4;
    /* the guest calls below take these registers from here */
    R4 = r4;
    u32 closed_result = poll_link_step_and_store_value_inner(r5);
    R4 = kept_r4;
    return closed_result;
}

/* rfu_pollLinkStepAndStoreValue_803A524: r0 = result (1 or 0); r4..r7 are restored by the original's pop. */
Next rfu_pollLinkStepAndStoreValue_803A524(void) {
    R0 = poll_link_step_and_store_value(R4, G(Rec_poll_link_step_and_store_value_r5, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── t3_runStateHandler ── */
LinkStateResult step_link_state(void);
void set_rfu_state_ended(void);
void set_rfu_state_after_request(void);
u32 rfu_tick_connection_word(void);

/* Run one step of the link and tick the connection. When the link step reports a request, end the
 * link state and send the menu to the step for that request.
 * sound_param is the word the connection tick leaves for the next sound the caller queues. */
LinkRequestStep run_state_handler_t3_runStateHandler(SubMenu *menu) {
    LinkRequestStep step = {false, 0};
    LinkStateResult link = step_link_state();

    if (link.busy == FALSE && link.request != 0) {
        step.new_step = true;
        set_rfu_state_ended();
        switch (link.request) {
        case LINK_REQUEST_1:
            menu->JumpOffset01 = LINK_MENU_REQUEST_1;
            set_rfu_state_after_request();
            break;
        case LINK_REQUEST_2:
            menu->JumpOffset01 = LINK_MENU_REQUEST_2;
            break;
        }
    }
    step.sound_param = rfu_tick_connection_word();
    return step;
}

/* t3_runStateHandler: only the Z flag is read by its callers */
Next t3_runStateHandler(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = run_state_handler_t3_runStateHandler(G(SubMenu, R5)).new_step;
    SET_FLAGS_NZ(R0);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── t4_dispatchWaitStep ── */
void set_rfu_state_after_request(void);
LinkStateResult step_link_state(void);
FlagByteRead read_eS200BC50_flag_byte(void);
void rfu_tick_connection_context(void);

/* Advance the wait for the link by one frame. Returns true when the wait is over: the link step
 * is not busy and the link's flag byte is clear. Until then the connection is ticked. */
bool dispatch_wait_step(SubMenu *menu) {
    LinkStateResult link = step_link_state();

    if (link.busy == FALSE) {
        if (link.request == LINK_REQUEST_1) {
            menu->JumpOffset01 = LINK_MENU_REQUEST_1;
            set_rfu_state_after_request();
        } else if (read_eS200BC50_flag_byte().value == 0) {
            return true;
        }
    }
    rfu_tick_connection_context();
    return false;
}

/* t4_dispatchWaitStep() -> r0 = finished, flags */
Next t4_dispatchWaitStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = dispatch_wait_step(G(SubMenu, R5));
    SET_FLAGS_NZ(R0);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkAndCheckFlagClear_803A5DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_dispatch_803C620_result_sub_803A5DC;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_sub_803A5DC call_dispatch_803C620_sub_803A5DC(u32 r2, u32 r4, u32 r5, u32 r6,
                                                                                         u32 r8, u32 r9, u32 r11,
                                                                                         u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_sub_803A5DC){R3, R4,  R5,  R6,  R7,           R8,
                                                      R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline bool call_test0x200bc50_0x5_813D60C_sub_803A5DC(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return result.value == 0;
}

/* register form: generated wrapper: rfu_tickConnectionContext_8148214 has no typed C interface yet */
static inline void call_rfu_tickConnectionContext_8148214(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                          u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_tickConnectionContext_8148214);
}

/* Registers the adapter must restore: the original pushes and pops r4-r7 around its calls. */

/* Check the connection state and, if the test reports it is not ready, tick the RFU
 * connection context. Returns 1 when the test flag is set (no tick), else 0.
 * dispatch_803C620 and test0x200bc50_0x5_813D60C are called in that order, as the original does. */
connection_check_result_t check_connection_and_tick(u32 r2, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                    u32 r12) {
    call_dispatch_803C620_result_sub_803A5DC dispatch =
        call_dispatch_803C620_sub_803A5DC(r2, r4, r5, r6, r8, r9, r11, r12);
    bool test = call_test0x200bc50_0x5_813D60C_sub_803A5DC();

    connection_check_result_t result;
    result.r4 = r4;
    result.r5 = r5;
    result.r6 = r6;
    result.r7 = r7;

    if (test) {
        result.connection_ready = 1;
        return result;
    }

    /* Pass on the register values that dispatch_803C620 left behind, as the original does. */
    call_rfu_tickConnectionContext_8148214(dispatch.r4, dispatch.r5, dispatch.r6, dispatch.r7, dispatch.r8, dispatch.r9,
                                           dispatch.r11, dispatch.r12);
    result.connection_ready = 0;
    return result;
}

/* rfu_stepLinkAndCheckFlagClear_803A5DC(r2, r4..r7, r8, r9, r11, r12) -> r0 = 1 if the test passed, else 0 */
Next rfu_stepLinkAndCheckFlagClear_803A5DC(void) {
    connection_check_result_t res = check_connection_and_tick(R2, R4, R5, R6, R7, R8, R9, R11, R12);
    R0 = res.connection_ready;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── menu_tickScrollListInput_803A5F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_sub_803A5F4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

enum { LIST_ACTION_NONE = 0, LIST_ACTION_B = 1, LIST_ACTION_A = 2, LIST_ACTION_START = 3 };

/* joypad button bits */
#define LIST_KEY_A     0x01
#define LIST_KEY_B     0x02
#define LIST_KEY_START 0x08
#define LIST_KEY_UP    0x40
#define LIST_KEY_DOWN  0x80

#define LIST_VISIBLE_ROWS 4
#define LIST_BOTTOM_ROW   (LIST_VISIBLE_ROWS - 1)

typedef struct {
    u32 action;
    u32 soundParam; /* sound parameter as left behind for the caller */
} ListInputResult;

/* Cursor up: move up a row, or scroll up once already on the top row. */
static void list_cursor_up(Rec_list_cursor_down_list *list) {
    s32 row = list->unk_0E - 1;
    list->unk_0E = row;
    if (row >= 0) {
        return;
    }
    list->unk_0E = 0;

    s32 scroll = list->unk_0B - 1;
    list->unk_0B = scroll;
    if (scroll < 0) {
        list->unk_0B = 0;
    }
}

/* Cursor down: move down a row, or scroll down once already on the bottom row.
 * Returns the new sound parameter: unchanged unless the list tried to scroll,
 * in which case it is the scroll limit that was worked out. */
static u32 list_cursor_down(Rec_list_cursor_down_list *list, u32 soundParam) {
    s32 row = list->unk_0E + 1;
    list->unk_0E = row;
    if (row < LIST_VISIBLE_ROWS) {
        return soundParam;
    }

    list->unk_0E = LIST_BOTTOM_ROW;

    s32 scroll = list->unk_0B + 1;
    list->unk_0B = scroll;

    /* clamp so the window does not run past the last entry */
    s32 scrollLimit = list->unk_0C - LIST_BOTTOM_ROW;
    if (scroll >= scrollLimit) {
        scrollLimit -= 1;
        list->unk_0B = scrollLimit;
    }
    return scrollLimit;
}

/* Handle one frame of input for a scrolling list, playing moveSound if the cursor moved. */
static ListInputResult update_list_input(u32 moveSound, u32 soundParam, Rec_list_cursor_down_list *list) {
    ListInputResult result;
    result.action = LIST_ACTION_NONE;
    result.soundParam = soundParam;

    /* remember the old position to detect movement */
    list->unk_0D = list->unk_0B;
    list->unk_0F = list->unk_0E;

    u32 pressed = eToolkit.JoypadPtr->Pressed;
    if (pressed & LIST_KEY_B) {
        result.action = LIST_ACTION_B;
    } else if (pressed & LIST_KEY_A) {
        result.action = LIST_ACTION_A;
    } else if (pressed & LIST_KEY_START) {
        result.action = LIST_ACTION_START;
    } else {
        /* directions use the key-repeat state */
        u32 repeated = eToolkit.JoypadPtr->LowSensitivityHeld;
        if (repeated & LIST_KEY_UP) {
            list_cursor_up(list);
        } else if (repeated & LIST_KEY_DOWN) {
            result.soundParam = list_cursor_down(list, result.soundParam);
        }
    }

    if (list->unk_0E != list->unk_0F || list->unk_0B != list->unk_0D) {
        result.soundParam = call_PlaySoundEffect_sub_803A5F4(moveSound, result.soundParam);
    }

    return result;
}

/* The same, for callers that only need to know which button was pressed. */
u32 read_list_action(u32 move_sound, u32 sound_param, Rec_list_cursor_down_list *list) {
    return update_list_input(move_sound, sound_param, list).action;
}

Next menu_tickScrollListInput_803A5F4(void) {
    ListInputResult result = update_list_input(R0, R2, G(Rec_list_cursor_down_list, R5));
    R0 = result.action;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_runStateHandler_803A690 ── */
/* battle_runStateHandler_803A690: scene-state dispatcher. Reads a selector byte from the state struct
 * at r5 + 1 and calls the matching handler from the table at off_803A6A4.
 * The table is indexed by the raw byte value, not by byte * 4. */

/* Calls the handler at `handler` with r0 = handler address, r1 = selector. */
static void call_guest_handler(
    u32 handler, u32 selector) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

void dispatch_scene_handler(Rec_dispatch_scene_handler_state *state) {
    u8 selector = state->unk_01;
    u32 handler = off_803A6A4[selector / sizeof(*off_803A6A4)];
    call_guest_handler(handler, selector);
}

/* battle_runStateHandler_803A690(r5 = state) -> returns to the caller with the handler's registers left as they are */
Next battle_runStateHandler_803A690(void) {
    dispatch_scene_handler(G(Rec_dispatch_scene_handler_state, R5));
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

void call_entries_4_to_9(u32 arg1, u32 arg2, u32 arg3);
/* generated wrapper: sub_803A740 calls its typed function call_entries_4_to_9 directly (C values, no guest registers) */
static inline void call_sub_803A740(u32 arg1, u32 arg2, u32 arg3) {
    call_entries_4_to_9(arg1, arg2, arg3);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void build_text_records(void);
void refresh_record_lists(ListRecord *record);
CallerRegs_sub_803A752 process_entries_4_to_15(CallerRegs_sub_803A752 saved);
u32 call_each_slot(u32 saved_r5);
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
static void battle_initSceneAndAssetsState(SubMenu *scene, u32 caller_value) {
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
    call_sub_803A740(0, 0, 0);

    /* Load background tiles and queue the two sprite animation passes. */
    process_entries_4_to_15(tile_block_context);
    call_each_slot(scene_address);
    queue_sprite_frames_and_gfx(0);
    queue_sprite_frames_and_gfx(1);

    /* Finish the chatbox and mark the scene as ready. */
    hide_chatbox_visible();
    scene->JumpOffset01 = SCENE_STATE_READY;
}

/* sub_803A6E4(r5 = scene state); r4 to r7 are kept as on entry */
Next battle_initSceneAndAssetsState_803A6E4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_initSceneAndAssetsState(G(SubMenu, R5), R4);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_803A740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r5, r8, r9, r10, r11, r12;
} call_sub_803B522_result_sub_803A740;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result_sub_803A740 call_sub_803B522_sub_803A740(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result_sub_803A740){R1, R2, R3, R4, R5, R8, R9, R10, R11, R12};
}

/* Calls sub_803B522 for entry indices 4 through 9, as the original loop does.
 * The counter is kept here rather than read back from the callee's r4: the
 * original only works because the callee leaves r4 as the loop counter, and
 * the counter is what the next call's r0 must be. The callee's r1-r3 results
 * feed the next call's arguments, as in the original. */
void call_entries_4_to_9(u32 arg1, u32 arg2, u32 arg3) {
    s32 entry;
    for (entry = 4; entry <= 9; entry++) {
        call_sub_803B522_result_sub_803A740 res = call_sub_803B522_sub_803A740((u32)entry, arg1, arg2, arg3);
        arg1 = res.r1;
        arg2 = res.r2;
        arg3 = res.r3;
    }
}

/* sub_803A740(r1, r2, r3, r10 implicit): calls sub_803B522 for entries 4..9.
 * r5 and r8-r12 are left as the last callee call set them. */
Next sub_803A740(void) {
    call_entries_4_to_9(R1, R2, R3);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline void call_sub_803B674_sub_803A764(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
}

/* Calls battle_loadBackgroundTileBlockByIndex_803B674 once for each slot index 0x1D..0x20 (inclusive).
 * battle_loadBackgroundTileBlockByIndex_803B674 clobbers r5, and the original restores it from the stack,
 * so the entry value is passed in and returned unchanged. */
u32 call_each_slot(u32 saved_r5) {
    for (u32 slot = 0x1D; slot <= 0x20; slot++) {
        call_sub_803B674_sub_803A764(slot);
    }
    return saved_r5;
}

/* battle_loadBackgroundTileRange_803A764(r5 preserved) -> r0 r1 r2 r3 from the last callee, flags from the loop's final cmp */
Next battle_loadBackgroundTileRange_803A764(void) {
    R5 = call_each_slot(R5);
    /* The original's last flag-setting instruction is "cmp r4, #0x20" after r4 was
     * incremented to 0x21, so the flags come from comparing 0x21 with 0x20. */
    RETURN_TO_CALLER();
}

/* ── battle_loadBackgroundTileBlockRange_803A776 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5;
} call_battle_loadBackgroundTileBlockByIndex_803B674_result;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_battle_loadBackgroundTileBlockByIndex_803B674_result
call_battle_loadBackgroundTileBlockByIndex_803B674(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_battle_loadBackgroundTileBlockByIndex_803B674_result){R4, R5};
}

/* Battle tile-block range loader. Loads background tile blocks
 * FIRST_TILE_BLOCK_INDEX..LAST_TILE_BLOCK_INDEX (inclusive) by index.
 * The loop counter is the r4 value the callee leaves behind, plus one, as in the original. */
#define FIRST_TILE_BLOCK_INDEX 0x10
#define LAST_TILE_BLOCK_INDEX  0x1B

/* Loads one tile block and returns the r4 the callee leaves behind.
 * register form: the callee reads the block index from r4 as well as r0, and the generated
 * wrapper only sets r0, so r4 is set here before the call. */
static u32 load_tile_block_returning_r4(u32 index) {
    R4 = index;
    return call_battle_loadBackgroundTileBlockByIndex_803B674(index).r4;
}

/* register form: the callee overwrites r4 and r5, but the original restores both from the
 * stack on return, so their entry values are saved here and written back at the end. */
void load_background_tile_block_range(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 index = FIRST_TILE_BLOCK_INDEX;

    do {
        index = load_tile_block_returning_r4(index) + 1;
    } while ((s32)index <= LAST_TILE_BLOCK_INDEX);

    R4 = saved_r4;
    R5 = saved_r5;
}

/* battle_loadBackgroundTileBlockRange_803A776(void): no arguments, no results. */
Next battle_loadBackgroundTileBlockRange_803A776(void) {
    load_background_tile_block_range();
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
static void battle_setup_after_fade(u32 network_context, BattleObject *battle_object) {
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
sub_803BA64_result copy_chatbox_script_standard_frame(u8 *r5_in);
u32 copy_chatbox_script_end_markers(u8 *chatbox_buffer);
u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj_addr);
void run_script_entry(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 caller_r8);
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
static void battle_setup_sequence(u8 *chatbox_buffer, u32 script_param) {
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
void run_script_entry(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 caller_r8);
u32 draw_object_tiles(u32 row_offset, Rec_draw_object_tiles_sub_803A8E2_obj *object);
CopyTilesResult draw_object_tiles_sub_803A8E2(Rec_draw_object_tiles_sub_803A8E2_obj *obj);

CopyTilesResult build_and_copy_background_tile_block(u32 index);

/* sub_803A7EC: scene setup. Copies the two chatbox scripts, steps the sprite
 * animation phase, runs two script entries with their background tile blocks,
 * then draws the object's 2x2 tiles. */
static void run_sub_803A7EC(u8 *chatbox_buffer, BattleObject *obj, Rec_draw_object_tiles_sub_803A8E2_obj *tile_object,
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
static void update_object_use_state(SubMenu *module_state) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3, r4, r5, r6, r7, r10;
    bool z, n, v;
} call_submenu_chipSelectCursorMove_result;
/* register form: generated wrapper: submenu_chipSelectCursorMove has no typed C interface yet */
static inline call_submenu_chipSelectCursorMove_result call_submenu_chipSelectCursorMove(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_chipSelectCursorMove);
    return (call_submenu_chipSelectCursorMove_result){
        R0, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} call_sub_803A7B8_result;
/* register form: generated wrapper: sub_803A7B8 has no typed C interface yet */
static inline call_sub_803A7B8_result call_sub_803A7B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803A7B8);
    return (call_sub_803A7B8_result){R5, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: submenu_drawOverlayFrameTiles_803BC7C has no typed C interface yet */
static inline void call_submenu_drawOverlayFrameTiles_803BC7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_drawOverlayFrameTiles_803BC7C);
}

/* Table of chip-select cursor handlers, indexed by the cursor-move result (A_dword_803AA0C).
 * The handler runs through a register-form helper because it is reached by a table
 * address, not a fixed function. It may change any guest register, so the helper returns
 * the r5 the handler leaves behind. */
static u32 call_chip_select_handler(
    u32 handler_addr, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler_addr;
    R1 = table_base;
    GUEST_CALL_ADDR(handler_addr);
    return R5;
}

/* submenu_chipSelectFrameUpdate (0803A9E6): move the cursor, run the handler the move
 * selected (if any), then redraw the overlay frame tiles. */
static void chip_select_frame_update(u32 cursor_r5) {
    call_submenu_chipSelectCursorMove_result move = call_submenu_chipSelectCursorMove(0, cursor_r5);

    u32 r5 = move.r5;
    if (!move.z) {
        /* A nonzero move result selects a handler from the table. */
        u32 handler_addr = LD32(A_dword_803AA0C + (move.r0 * 4));
        r5 = call_chip_select_handler(handler_addr, A_dword_803AA0C);
    }

    call_sub_803A7B8_result frame = call_sub_803A7B8(r5);
    call_submenu_drawOverlayFrameTiles_803BC7C(0, frame.r5);
}

/* submenu_chipSelectFrameUpdate: r2 = cursor arg, r5 = cursor arg */
Next submenu_chipSelectFrameUpdate(void) {
    chip_select_frame_update(R5);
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
static void exit_submenu_after_stack_pop(Rec_reset_object_state_sub_803A86A_object *battler, u32 sound_param) {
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
static void dispatch_substate(u32 sound_arg, Rec_dispatch_substate_battle_obj *battle_obj) {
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
u32 call_each_slot(u32 saved_r5);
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
        call_each_slot((uintptr_t)submenuObj);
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
static void play_cursor_move_sfx_and_mark_slot(BattleObject *slot, u32 sound_param) {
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
static void battle_startTransitionStep_body(SubMenu *module_state) {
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
static void write_menu_result(Rec_write_menu_result_record *record, bool result_flag_set) {
    record->unk_00 = result_flag_set ? MENU_STATE_RESULT_FLAG_SET : MENU_STATE_RESULT_FLAG_CLEAR;
    record->unk_01 = 0;
}

/* Fade check, then (if the check passes) reload the record's lists and set its
 * result state. The battle module init runs with the record on every path. */
static void run_battle_menu_init(Rec_write_menu_result_record *record) {
    if (!call_IsScreenFadeActive_sub_803AC2C()) {
        refresh_record_lists((ListRecord *)record);
        bool result_flag_set = !call_submenu_readResultFlagByte_803C3E0_sub_803AC2C();
        write_menu_result(record, result_flag_set);
    }
    battle_module_init((SubMenu *)record);
}

/* submenu_setStateAfterFade_803AC2C(r5 = record, r10 = toolkit) */
Next submenu_setStateAfterFade_803AC2C(void) {
    u32 record = R5;
    run_battle_menu_init(G(Rec_write_menu_result_record, record));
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
static void start_battle_init(BattleObject *battle_object) {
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
static Joypad *battle_initStateAndModule_impl(Joypad *state) {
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
static void reset_and_init_module(BattleObject *module) {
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
static void battle_moduleSetStep28IfFlagClear(BattleObject *module) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r3, r4, r5, r6, r7, r10;
    bool z, n, v;
} call_submenu_chipSelectCursorMove_result_submenu_guestLibraryFrameUpdate;
/* register form: generated wrapper: submenu_chipSelectCursorMove has no typed C interface yet */
static inline call_submenu_chipSelectCursorMove_result_submenu_guestLibraryFrameUpdate
call_submenu_chipSelectCursorMove_submenu_guestLibraryFrameUpdate(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_chipSelectCursorMove);
    return (call_submenu_chipSelectCursorMove_result_submenu_guestLibraryFrameUpdate){
        R0, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} call_sub_803A7EC_result;
/* register form: generated wrapper: sub_803A7EC has no typed C interface yet */
static inline call_sub_803A7EC_result call_sub_803A7EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803A7EC);
    return (call_sub_803A7EC_result){R5, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: submenu_drawOverlayFrameTiles_803BC7C has no typed C interface yet */
static inline void call_submenu_drawOverlayFrameTiles_803BC7C_submenu_guestLibraryFrameUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_drawOverlayFrameTiles_803BC7C);
}

/* Jump-table call: runs a menu-state handler through its code address.
 * The handler reads r0..r3 as the original leaves them (r0 = handler, r1 = table base). */
static void call_chip_select_handler_submenu_guestLibraryFrameUpdate(
    u32 handler, u32 table_base, u32 r2,
    u32 r3) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_base;
    R2 = r2;
    R3 = r3;
    GUEST_CALL_ADDR(handler);
}

/* Run the menu action chosen by the cursor (index into the handler table, entry 0 unused). */
static void run_chip_select_action(u32 action, u32 r2, u32 r3) {
    u32 handler = LD32(A_dword_803ACEC + action * 4);
    call_chip_select_handler_submenu_guestLibraryFrameUpdate(handler, A_dword_803ACEC, r2, r3);
}

/* Per-frame update of the guest library screen: move the cursor, run the chosen
 * action if the cursor reports one, then refresh the overlay frame tiles. */
static void update_guest_library_frame(u32 r2, u32 r5) {
    call_submenu_chipSelectCursorMove_result_submenu_guestLibraryFrameUpdate cursor =
        call_submenu_chipSelectCursorMove_submenu_guestLibraryFrameUpdate(0, r2, r5);
    if (!cursor.z) {
        run_chip_select_action(cursor.r0, cursor.r2, cursor.r3);
    }

    call_sub_803A7EC_result frame = call_sub_803A7EC(cursor.r5);
    call_submenu_drawOverlayFrameTiles_803BC7C_submenu_guestLibraryFrameUpdate(0, frame.r5);
}

/* submenu_guestLibraryFrameUpdate: 0803ACC6-0803AD04 THUMB, bn6f asm03_1_1.s:4783 */
Next submenu_guestLibraryFrameUpdate(void) {
    update_guest_library_frame(R2, R5);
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

static void submenu_try_exit(Rec_reset_object_state_sub_803A86A_object *menu, u32 end_marker) {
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
static void dispatch_chip_state(Rec_dispatch_chip_state_battle_object *battle_object, ChipSelectMenu *object_address,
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
u32 call_each_slot(u32 saved_r5);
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
        call_each_slot(object_address);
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
static void play_cursor_move_and_mark(u32 sound_arg, BattleObject *object) {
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
static void battle_start_fade_in(SubMenu *module_state) {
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
static void record_result_and_init_module(SubMenu *module_state) {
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
static void chatbox_wait_and_fade(SubMenu *chatbox) {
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
static void battle_condInitModule_body(Joypad *object) {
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
 * the save info block, then run module init. Module init runs on every call.
 * The values after the state are handed on to the save-info write, whose outcome is
 * stored in save_result only when it runs. */
static void battle_waitFadeThenInit_typed(Rec_battle_waitFadeThenInit_typed_state *state, u32 incoming_scratch,
                                          u32 incoming_saved, u32 carried_first, u32 carried_second, u32 carried_third,
                                          u32 carried_fourth, struct SaveVerifyResult *save_result) {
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
        /* the 1 and 0 are what the fade check leaves behind for the save-info write */
        *save_result = save_info_and_verify(1, incoming_scratch, 0, incoming_saved, carried_first, carried_second,
                                            carried_third, carried_fourth);

        state->unk_00 = BATTLE_PHASE_INIT;
        state->unk_01 = 0; /* phase step */
    }
    battle_module_init((SubMenu *)state);
}

Next battle_waitFadeThenInit(void) {
    u32 saved_r5 = R5;
    struct SaveVerifyResult save = {.r8 = R8, .r9 = R9, .r12 = R12};
    u32 caller_value = R7;
    battle_waitFadeThenInit_typed(G(Rec_battle_waitFadeThenInit_typed_state, R5), R2, R7, R8, R9, R11, R12, &save);
    R7 = caller_value, R8 = save.r8, R9 = save.r9;
    R12 = save.r12;
    R5 = saved_r5;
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
static u32 chip_select_cursor_move(u32 layout, u32 sound_param, Rec_chip_select_cursor_move_menu *menu) {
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
void battle_phaseLoadAndFadeIn(void);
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
        battle_phaseLoadAndFadeIn();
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_initPhaseLoadAndFadeIn_803B184(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_battle_initPhaseLoadAndFadeIn_803B184(void) {
    clear_render_info();
}

void clear_render_mosaic_size(void);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_battle_initPhaseLoadAndFadeIn_803B184(void) {
    clear_render_mosaic_size();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_battle_initPhaseLoadAndFadeIn_803B184(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct {
    u32 r4, r5;
} call_copyData_803B45C_result;
/* register form: generated wrapper: copyData_803B45C has no typed C interface yet */
static inline call_copyData_803B45C_result call_copyData_803B45C(void) {
    GUEST_CALL(copyData_803B45C);
    return (call_copyData_803B45C_result){R4, R5};
}

typedef struct {
    u32 r2, r5;
} call_SetScreenFade_result_battle_initPhaseLoadAndFadeIn_803B184;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_initPhaseLoadAndFadeIn_803B184
call_SetScreenFade_battle_initPhaseLoadAndFadeIn_803B184(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_initPhaseLoadAndFadeIn_803B184){R2, R5};
}

typedef struct {
    u32 r1, r2, r3;
    Rec_chatbox_dispatchNetworkScript_803BB2C_result_battle_initPhaseLoadAndFadeIn_803B184_r5 *r5;
    bool c, v;
} call_chatbox_dispatchNetworkScript_803BB2C_result_battle_initPhaseLoadAndFadeIn_803B184;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_battle_initPhaseLoadAndFadeIn_803B184
call_chatbox_dispatchNetworkScript_803BB2C_battle_initPhaseLoadAndFadeIn_803B184(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_battle_initPhaseLoadAndFadeIn_803B184){
        R1,           R2,
        R3,           G(Rec_chatbox_dispatchNetworkScript_803BB2C_result_battle_initPhaseLoadAndFadeIn_803B184_r5, R5),
        CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Phase load: set LCD control, reset the render layers, then fade in and
 * dispatch the opening chatbox script. */
void battle_phaseLoadAndFadeIn(void) {
    call_SetRenderInfoLCDControl_battle_initPhaseLoadAndFadeIn_803B184(0x1F40);
    call_renderInfo_8001788_battle_initPhaseLoadAndFadeIn_803B184();
    call_renderInfo_80017A0_battle_initPhaseLoadAndFadeIn_803B184();
    call_toolkit_applyOverlayPalette_80015FC_battle_initPhaseLoadAndFadeIn_803B184(0x14);

    /* Three render layers get the same setting (4) in their halfword fields. */
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollY = 4;
    renderInfo->BGScrollY2 = 4;
    renderInfo->BG3ScrollY = 4;

    call_copyData_803B45C_result copied = call_copyData_803B45C();
    call_SetScreenFade_result_battle_initPhaseLoadAndFadeIn_803B184 fade =
        call_SetScreenFade_battle_initPhaseLoadAndFadeIn_803B184(8, 0x10);

    call_chatbox_dispatchNetworkScript_803BB2C_result_battle_initPhaseLoadAndFadeIn_803B184 chat =
        call_chatbox_dispatchNetworkScript_803BB2C_battle_initPhaseLoadAndFadeIn_803B184(0x5A, copied.r4, fade.r5);

    /* Mark the chatbox's state byte (offset 1) as 4. */
    chat.r5->unk_01 = 4;
}

/* battle_initPhaseLoadAndFadeIn_803B184: no arguments, no results.
 * The original pops r4-r5 back to their entry values, so restore them after the calls. */
Next battle_initPhaseLoadAndFadeIn_803B184(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    battle_phaseLoadAndFadeIn();
    R4 = entry_r4;
    R5 = entry_r5;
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

/* ── copyData_803B216 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B216(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B216(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B216(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(u32 entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B216(u32 entry) {
    process_copy_list(entry);
}

void blit_tile_table_entry(u32 index);

enum { INITIAL_BG_TILE_ENTRY_COUNT = 3 };

/* Clear VRAM and the GFX buffers, copy the init reference table into place,
 * then blit background tile table entries 0 through 2. */
void load_initial_graphics(void) {
    call_zeroFillVRAM_copyData_803B216();
    call_ZeroFillGFX30025c0_copyData_803B216();
    call_copyMemory_8001850_copyData_803B216();

    /* initRefs table: pairs of (source, destination, size) read by the decompressor */
    call_decompAndCopyData_copyData_803B216(A_initRefs_803B244);

    for (u32 entry = 0; entry < INITIAL_BG_TILE_ENTRY_COUNT; entry++) {
        blit_tile_table_entry(entry);
    }
}

/* copyData_803B216(r10 = toolkit) -> r4 r5 (preserved) */
Next copyData_803B216(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_lr = LR;
    load_initial_graphics();
    R4 = saved_r4;
    R5 = saved_r5;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── copyData_803B2E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B2E4(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B2E4(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B2E4(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(u32 entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B2E4(u32 entry) {
    process_copy_list(entry);
}

void blit_tile_table_entry(u32 index);

/* BG tile-table entries blitted during this initialisation. */
enum { INIT_TILE_TABLE_ENTRY_FIRST = 4, INIT_TILE_TABLE_ENTRY_SECOND = 5 };

/* Reset the display and graphics memory, then load the init data table
 * and blit two BG tile-table entries. Clears the byte at obj+0x18.
 * Returns obj unchanged. */
Rec_copy_init_data_obj *copy_init_data_copyData_803B2E4(Rec_copy_init_data_obj *obj) {
    call_zeroFillVRAM_copyData_803B2E4();
    call_ZeroFillGFX30025c0_copyData_803B2E4();
    call_copyMemory_8001850_copyData_803B2E4();

    /* Decompress and copy each entry of the init reference table. */
    call_decompAndCopyData_copyData_803B2E4(A_initRefs_803B310);

    blit_tile_table_entry(INIT_TILE_TABLE_ENTRY_FIRST);
    blit_tile_table_entry(INIT_TILE_TABLE_ENTRY_SECOND);

    obj->unk_18 = 0;
    return obj;
}

/* copyData_803B2E4(r5 = obj) -> r5 */
Next copyData_803B2E4(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    R5 = (u32)(uintptr_t)copy_init_data_copyData_803B2E4(G(Rec_copy_init_data_obj, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── copyData_803B3C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B3C8(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B3C8(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B3C8(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(u32 entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B3C8(u32 entry) {
    process_copy_list(entry);
}

BgCopyResult blit_table_entry_tiles(u32 index);
/* generated wrapper: toolkit_blitBgTileTableEntry_803B91C calls its typed function blit_table_entry_tiles directly (C values, no guest registers) */
static inline void call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B3C8(u32 index) {
    blit_table_entry_tiles(index);
}

enum {
    BG1_SCROLL_X_ALT_DECREASE = 2,
    BG_SCROLL_Y2_DECREASE = 4,
    BG2_SCROLL_X_DECREASE = 4,
    BG3_SCROLL_Y_DECREASE = 2,
    INIT_BG_TILE_ENTRY = 3 /* background tile table entry blitted after loading */
};

/* Reset the VRAM/GFX state, load the initial graphics set, then move back four
 * render-info scroll fields and blit the initial background tile table entry. */
void copy_init_data_copyData_803B3C8(void) {
    call_zeroFillVRAM_copyData_803B3C8();
    call_ZeroFillGFX30025c0_copyData_803B3C8();
    call_copyMemory_8001850_copyData_803B3C8();

    call_decompAndCopyData_copyData_803B3C8(A_initRefs_803B404);

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BGScrollY2 -= BG_SCROLL_Y2_DECREASE;
    renderInfo->BG1ScrollXAlt -= BG1_SCROLL_X_ALT_DECREASE;
    renderInfo->BG3ScrollY -= BG3_SCROLL_Y_DECREASE;
    renderInfo->BG2ScrollX -= BG2_SCROLL_X_DECREASE;

    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B3C8(INIT_BG_TILE_ENTRY);
}

/* copyData_803B3C8: reload the initial graphics; it produces no results of its own. */
Next copyData_803B3C8(void) {
    copy_init_data_copyData_803B3C8();
    RETURN_TO_CALLER();
}

/* ── copyData_803B45C ── */
/* BG tile-table entries blitted once the UI graphics are loaded. */
enum { UI_BG_TILE_ENTRY_FIRST = 7, UI_BG_TILE_ENTRY_SECOND, UI_BG_TILE_ENTRY_THIRD, UI_BG_TILE_ENTRY_LAST };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B45C(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B45C(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B45C(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(u32 entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B45C(u32 entry) {
    process_copy_list(entry);
}

void blit_tile_table_entry(u32 index);
/* generated wrapper: toolkit_blitBgTileTableEntry_803B91C calls its typed function blit_tile_table_entry directly (C values, no guest registers) */
static inline void call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(u32 index) {
    blit_tile_table_entry(index);
}

/* Reset VRAM and graphics buffers, then load the title/UI tile and sprite data
 * and blit the four UI background tile-table entries. */
void load_ui_graphics_data(void) {
    call_zeroFillVRAM_copyData_803B45C();
    call_ZeroFillGFX30025c0_copyData_803B45C();
    call_copyMemory_8001850_copyData_803B45C();

    /* Init table: { source, VRAM/WRAM destination, size } records */
    call_decompAndCopyData_copyData_803B45C(A_initRefs_803B490);

    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_FIRST);
    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_SECOND);
    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_THIRD);
    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_LAST);
}

/* copyData_803B45C(): the original pushes r4-r7 and pops them back on return,
 * so the caller sees those registers unchanged. */
Next copyData_803B45C(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    load_ui_graphics_data();
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── t3_loadToolkitBgTile10 ── */
void blit_tile_table_entry(u32 index);

enum {
    TOOLKIT_BG_TILE_ENTRY = 10, /* BG tile table entry this loader copies */
};

/* t3_loadToolkitBgTile10: 0803B518-0803B522 THUMB, bn6f asm03_1_1.s:5767.
 * Loads BG tile table entry 10 into the toolkit's BG tile ID blit buffer. */
void load_toolkit_bg_tile_entry_10(void) {
    blit_tile_table_entry(TOOLKIT_BG_TILE_ENTRY);
}

/* t3_loadToolkitBgTile10(void) -> returns to LR. */
Next t3_loadToolkitBgTile10(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_lr = LR;
    load_toolkit_bg_tile_entry_10();
    R4 = saved_r4;
    R5 = saved_r5;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── sub_803B522 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8045FC6 has no typed C interface yet */
static inline void call_sub_8045FC6(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_8045FC6);
}

/* sub_803B522: stores three arguments and the caller's r8 into the toolkit state, then calls
 * one of two callees with values from a 16-byte script table entry chosen by index. */

#define SCRIPT_ENTRY_SIZE 0x10
#define SCRIPT_FAST_LIMIT 0xA /* indices at or above this use the loc_8045FE4 path */

/* register form: loc_8045FE4 has no generated wrapper, so the arguments are placed in the
 * registers and the call is made directly. Its results stay in the registers. */
static void call_loc_8045FE4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    GUEST_CALL(loc_8045FE4);
}

/* Stores the toolkit state fields, then calls one of the two callees with the fields of the
 * table entry selected by index. */
void run_script_entry(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 caller_r8) {
    S200A220 *state = eToolkit.Unk200a220_Ptr;
    state->Unk_08 = arg1;
    state->Unk_0c = arg2;
    state->Unk_10 = arg3;
    state->Unk_14 = caller_r8;

    /* Table entry: flags = byte0 | (byte3 << 16); byte1 and byte2 are passed as-is. */
    const Rec_byte_803B574 *entry = &byte_803B574[index];
    u32 flags = entry->unk_00 | (entry->unk_03 << 16);
    u32 byte1 = entry->unk_01;
    u32 byte2 = entry->unk_02;
    u32 word_04 = entry->unk_04;
    u32 word_08 = entry->unk_08;
    u32 word_0C = entry->unk_0C;

    if ((s32)index < SCRIPT_FAST_LIMIT) {
        call_sub_8045FC6(A_TextScript87E36F8, flags, word_04, word_0C, byte1, byte2, A_chatboxFontGlyphTiles_86ACD60,
                         word_08);
    } else {
        call_loc_8045FE4(A_TextScript87E36F8, flags, word_04, word_0C, byte1, byte2, A_chatboxFontGlyphTiles_86ACD60,
                         word_08);
    }
}

Next sub_803B522(void) {
    /* The callees overwrite r4..r8 with their own values, so save the entry values and
     * restore them after the call, as the original's pops do. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    run_script_entry(R0, R1, R2, R3, saved_r8);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── battle_loadBackgroundTileBlockByIndex_803B674 ── */
void fill_oam_tile_stripes(u16 *dest, u32 tile, u32 palette, u32 pairs, u32 rows);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    /* each pair and each row index of the stripe fill covers two tiles of the background */
    TILES_PER_STRIPE_STEP = 2
};

/* Build the tile-id list of one background in unk_2030A00, then copy it into
 * the background's 32x32 tile block. Returns what the copy reports. */
CopyTilesResult build_and_copy_background_tile_block(u32 index) {
    /* descriptor: first tile id, palette, size in stripe steps, position and target tile block */
    const Rec_byte_803B6AC *desc = &byte_803B6AC[index];
    /* tile id buffer in RAM */
    u16 *tile_ids = unk_2030A00;

    fill_oam_tile_stripes(tile_ids, desc->unk_00, desc->unk_02, desc->unk_03, desc->unk_04);

    u32 start_col = desc->unk_05;
    u32 start_row = desc->unk_06;
    u32 tile_block = desc->unk_07;

    /* the size is read from the table again, after the tile ids were built */
    u32 width = desc->unk_03 * TILES_PER_STRIPE_STEP;
    u32 height = desc->unk_04 * TILES_PER_STRIPE_STEP;

    return copy_background_tile_block(start_col, start_row, tile_block, tile_ids, width, height);
}

/* Load the 32x32 background tile block of one background descriptor. */
void load_background_tile_block(u32 index) {
    build_and_copy_background_tile_block(index);
}

/* battle_loadBackgroundTileBlockByIndex_803B674(r0 = background descriptor index)
 * r1-r3 are left as the tile copy leaves them; r4 and r5 keep the caller's values. */
Next battle_loadBackgroundTileBlockByIndex_803B674(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = build_and_copy_background_tile_block(R0);
    R1 = copy.row;
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_drawGlyphString ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_lookup_byte(u32 index);
/* generated wrapper: chatbox_8045ED0 calls its typed function chatbox_lookup_byte directly (C values, no guest registers) */
static inline u32 call_chatbox_8045ED0(u32 index) {
    return chatbox_lookup_byte(index);
}

/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline void call_sprite_queueOamEntryThunk_802FE28_sprite_drawGlyphString(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* sprite_drawGlyphString(r0 = start x, r1 = y, r2 = palette bank, r3 = text pointer,
 * r4 = max characters). Draws a zero-terminated string of font glyphs as OAM entries,
 * advancing the pen x by each glyph's width.
 *
 * register form: the original saves r4-r7 and lr in a 20-byte block, then keeps its
 * arguments in a 12-byte frame below that. The callees push their own scratch data
 * below SP, so the frame has to sit at the same addresses and hold the same words for
 * guest memory to match. This function therefore moves SP itself. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr) {
    u32 kept_r4 = R4;
    const u32 oam_base = 0x40001000;
    const u32 attr2_base = (palette << 12) | 0x420;
    u32 pen_x = start_x;

    /* push {r4-r7,lr}: save the caller's registers at the top of the frame. */
    SP -= 20;
    ST32(SP, max_chars);
    ST32(SP + 4, saved_r5);
    ST32(SP + 8, saved_r6);
    ST32(SP + 12, saved_r7);
    ST32(SP + 16, saved_lr);

    /* sub sp, #12: the frame holds the pen x, the y coordinate and the attr2 base. */
    SP -= 12;
    ST32(SP, start_x);
    ST32(SP + 4, y);
    ST32(SP + 8, attr2_base);

    for (s32 left = (s32)max_chars; left >= 1; left--) {
        u32 ch = LD8(text_ptr);
        if (ch == 0) {
            break;
        }

        /* Font index for this character, and the width of that glyph's cell. */
        u32 glyph = LD8(A_byte_80391A8 + ch);
        u32 width = LD8(A_byte_2027200 + 2 + (glyph << 3));

        /* Place the glyph at the current pen position, then advance the pen by its width. */
        u32 cell_x = pen_x;
        u32 advance = call_chatbox_8045ED0(width);
        pen_x += advance;
        ST32(SP, pen_x);

        u32 attr0 = (cell_x << 16) | y | oam_base;
        u32 attr2 = attr2_base + (glyph << 2);
        call_sprite_queueOamEntryThunk_802FE28_sprite_drawGlyphString(attr0, attr2, 2, 7);

        text_ptr++;
    }

    /* add sp, #12 and pop {r4-r7,pc}: drop the frame and the saved registers. */
    SP += 32;
    R4 = kept_r4;
}

/* sprite_drawGlyphString: no results written. The original's pop restores r4-r7, and
 * r3 is left by the last callee, so the adapter writes no outputs. */
Next sprite_drawGlyphString(void) {
    draw_glyph_string(R0, R1, R2, R3, R4, R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── sprite_drawTwoBcdNumbers3Digit ── */
CounterPair clamp_counter_pair_999(void);
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
void queue_oam_entry_hflip_pal12(u32 xHalf, u32 attrLow, u32 tileIndex);

enum {
    BCD_DIGIT_MASK = 0xF,
    COUNTER_DIGITS_Y = 0x50,
    COUNTER_DIGIT_SPACING = 8,
    TENS_X_OFFSET = COUNTER_DIGIT_SPACING,
    ONES_X_OFFSET = COUNTER_DIGIT_SPACING + COUNTER_DIGIT_SPACING,
    FIRST_COUNTER_X = 0x68,
    SECOND_COUNTER_X = 0x94,
};

/* Draw a 3-digit BCD number starting at screen x. Leading zeros are skipped;
 * the ones digit is always drawn. */
static void draw_bcd_3_digits(u32 bcd, u32 x) {
    u32 hundreds = (bcd >> 8) & BCD_DIGIT_MASK;
    u32 tens = (bcd >> 4) & BCD_DIGIT_MASK;
    u32 ones = bcd & BCD_DIGIT_MASK;

    if (hundreds != 0) {
        queue_oam_entry_hflip_pal12(x, COUNTER_DIGITS_Y, hundreds);
    }
    if (hundreds + tens != 0) {
        queue_oam_entry_hflip_pal12(x + TENS_X_OFFSET, COUNTER_DIGITS_Y, tens);
    }
    queue_oam_entry_hflip_pal12(x + ONES_X_OFFSET, COUNTER_DIGITS_Y, ones);
}

/* Draw both counters of the clamped (max 999) counter pair side by side.
 * The pair is re-read before drawing the second one, as the original does.
 * Only the packed digits of the BCD conversion are used, so its two
 * pass-through arguments are zero. */
void draw_counter_pair(void) {
    u32 first = clamp_counter_pair_999().first;
    draw_bcd_3_digits(bcd_convert_memory_bcdConvert(first, 0, 0).packed_digits, FIRST_COUNTER_X);

    u32 second = clamp_counter_pair_999().second;
    draw_bcd_3_digits(bcd_convert_memory_bcdConvert(second, 0, 0).packed_digits, SECOND_COUNTER_X);
}

/* sprite_drawTwoBcdNumbers3Digit: draw the two counters as digit sprites on one row. */
Next sprite_drawTwoBcdNumbers3Digit(void) {
    draw_counter_pair();
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryHflipPal12 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    HFLIP_PAL12_ATTR_FLAGS = 0x9000, /* flag bits merged into the low half of the attribute word */
    PAL12_BASE_ATTR2 = 0xC080,       /* palette 12, first tile of the set */
};

/* sprite_queueOamEntryHflipPal12: queues one OAM entry with horizontal flip and palette 12.
 * The X position goes in the high half of the attribute word, the other attributes in the low half.
 * Each tile index step advances two tiles from the base. */
void queue_oam_entry_hflip_pal12(u32 xHalf, u32 attrLow, u32 tileIndex) {
    u32 attr01 = (xHalf << 16) | attrLow | HFLIP_PAL12_ATTR_FLAGS;
    u32 attr2 = PAL12_BASE_ATTR2 + (tileIndex << 1);
    queue_sprite_oam_entry(attr01, attr2, 0, 0);
}

/* sprite_queueOamEntryHflipPal12(r0 = xHalf, r1 = attrLow, r2 = tileIndex) */
Next sprite_queueOamEntryHflipPal12(void) {
    queue_oam_entry_hflip_pal12(R0, R1, R2);
    R2 = 0; /* the original leaves the layer argument here */
    RETURN_TO_CALLER();
}

/* ── toolkit_blitBgTileTableEntry_803B91C ── */
BgCopyResult copy_tile_block(u32 tileX, u32 tileY, u32 layer, u16 *src, u32 width, u32 rows);

/* Look up the table entry for `index` and blit its rectangle of BG tile ids into one of
 * the toolkit's BG tile-id blocks. Returns what the blit leaves behind. */
BgCopyResult blit_table_entry_tiles(u32 index) {
    const Rec_off_803B93C *entry = &off_803B93C[index];

    u32 tileX = entry->unk_05;
    u32 tileY = entry->unk_06;
    u32 layer = entry->unk_04;
    u32 width = entry->unk_07;
    u32 rows = entry->unk_08;
    u16 *tileIds = entry->unk_00;

    return copy_tile_block(tileX, tileY, layer, tileIds, width, rows);
}

/* The same blit for callers that do not use its result. */
void blit_tile_table_entry(u32 index) {
    blit_table_entry_tiles(index);
}

Next toolkit_blitBgTileTableEntry_803B91C(void) {
    BgCopyResult res = blit_table_entry_tiles(R0);
    R2 = res.col_reset;
    RETURN_TO_CALLER();
}

/* ── sprite_drawFiveDigitNumber_803B9C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert_sub_803B9C0(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sub_803B9C0(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    DIGIT_ATTR0_FLAGS = 0x1000, /* added to the packed position: OBJ mosaic bit */
    DIGIT_ATTR2_BASE = 0x414,   /* tile of digit 0, with priority 1 */
    PALETTE_SHIFT = 12,
    DIGIT_COUNT = 5,
    DIGIT_SPACING = 7, /* pixels between neighbouring digits */
    DIGIT_BITS = 4,    /* one packed BCD digit */
    DIGIT_MASK = 0xF,
    DIGIT_OAM_LAYER = 2,
    DIGIT_OAM_ORDER = 7
};

/* draw_bcd_number: draws the low five decimal digits of a number (leading zeros included)
 * as one OAM sprite each, least significant digit first, from right to left.
 * The two saved values are handed back unchanged. */
SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 saved_first, u32 saved_second) {
    /* posHi is the x of the leftmost digit (top half), posLo is the y. */
    u32 position_base = DIGIT_ATTR0_FLAGS + ((posHi << 16) | posLo);
    /* tileHi is the palette bank. */
    u32 tile_base = DIGIT_ATTR2_BASE | (tileHi << PALETTE_SHIFT);
    u32 digits = call_memory_bcdConvert_sub_803B9C0(value);
    s32 x_offset = (DIGIT_COUNT - 1) * DIGIT_SPACING;

    do {
        u32 digit = digits & DIGIT_MASK;
        call_sprite_queueOamEntryThunk_802FE28_sub_803B9C0(position_base + (x_offset << 16), tile_base + digit,
                                                           DIGIT_OAM_LAYER, DIGIT_OAM_ORDER);
        digits >>= DIGIT_BITS;
        x_offset -= DIGIT_SPACING;
    } while (x_offset >= 0);

    SavedRegs_sub_803B9C0 out = {saved_first, saved_second};
    return out;
}

/* sprite_drawFiveDigitNumber_803B9C0(r0 = pos hi, r1 = pos lo, r2 = tile hi, r3 = value) -> r5, r6 unchanged */
Next sprite_drawFiveDigitNumber_803B9C0(void) {
    SavedRegs_sub_803B9C0 out = draw_bcd_number(R0, R1, R2, R3, R5, R6);
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryAt ── */
SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 saved_first, u32 saved_second);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* sprite_queueOamEntryAt: 0803BA00-0803BA28 THUMB */

enum {
    ICON_OFFSET_X = 12,        /* the icon sits this far left of the number */
    ICON_ATTR01_BITS = 0x5000, /* fixed attribute bits of the icon */
    ICON_ATTR2 = 0x41E,        /* fixed tile and priority of the icon */
    ICON_LAYER = 2,
    ICON_LIST_POSITION = 7
};

/* The arguments the icon's OAM entry was queued with, apart from its position. */

/* Draw a five-digit number at (x, y), then queue its icon 12 pixels to the left.
 * The X position goes in the high half-word of the entry and Y in the low half. */
QueuedIcon queue_oam_entry_at(u32 x, u32 y, u32 digit_tile_hi, u32 number, u32 saved_first, u32 saved_second) {
    draw_bcd_number(x, y, digit_tile_hi, number, saved_first, saved_second);

    u32 attr01 = ((x - ICON_OFFSET_X) << 16) | y | ICON_ATTR01_BITS;
    queue_sprite_oam_entry(attr01, ICON_ATTR2, ICON_LAYER, ICON_LIST_POSITION);

    return (QueuedIcon){ICON_ATTR2, ICON_LAYER, ICON_LIST_POSITION};
}

Next sprite_queueOamEntryAt(void) {
    u32 saved_first = R5, saved_second = R6;
    QueuedIcon icon = queue_oam_entry_at(R0, R1, R2, R3, saved_first, saved_second);
    R2 = icon.layer;
    R3 = icon.order;
    R5 = saved_first;
    R6 = saved_second;
    RETURN_TO_CALLER();
}

/* ── list_loadTwoListsAndCounts_803BA28 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
u32 count_entries_to_end_marker(const u8 *entry);

enum {
    LIST_BYTES = 0x20,   /* size of each copied list */
    LIST_ENTRY_SIZE = 2, /* the lists hold halfword entries */
    LIST_B_OFFSET = 0x90 /* position of the second list in the record */
};

/* layout of the shared buffer as this function uses it */
typedef struct {
    u8 pad_00[8];
    u8 ListA[LIST_BYTES];
    u8 ListB[LIST_BYTES];
} SharedListBuffer;

/* what the list refresh leaves behind for the adapter */

/* Copy two lists from the shared buffer into the record, then store the number
 * of entries before each list's end marker in the record's count bytes. */
ListRefreshResult load_two_lists(ListRecord *address) {
    const SharedListBuffer *shared = (const SharedListBuffer *)&word_2006770;
    ListRecord *record = address; /* the exported interface passes a number */

    copy_bytes_backward(shared->ListA, record->ListA, LIST_BYTES);
    copy_bytes_backward(shared->ListB, record->ListB, LIST_BYTES);

    record->ListACount = count_entries_to_end_marker(record->ListA);

    u32 list_b_count = count_entries_to_end_marker(record->ListB);
    record->ListBCount = list_b_count;

    /* the copy counts its length down to zero */
    return (ListRefreshResult){LIST_B_OFFSET, 0, (uintptr_t)address + LIST_B_OFFSET + list_b_count * LIST_ENTRY_SIZE};
}

void refresh_record_lists(ListRecord *record) {
    load_two_lists(record);
}

/* list_loadTwoListsAndCounts_803BA28(r5 = record) -> r1 r2 r3 r5 */
Next list_loadTwoListsAndCounts_803BA28(void) {
    ListRefreshResult result = load_two_lists(G(ListRecord, R5));
    R1 = result.last_list_offset;
    R2 = result.bytes_left;
    R3 = result.end_marker_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_copyScriptExpandEndMarkersSet30_803BA64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
} call_chatbox_copyScriptExpandEndMarkers_result;
/* register form: generated wrapper: chatbox_copyScriptExpandEndMarkers has no typed C interface yet */
static inline call_chatbox_copyScriptExpandEndMarkers_result call_chatbox_copyScriptExpandEndMarkers(u32 r0, u32 r1,
                                                                                                     u32 r2, u32 r3,
                                                                                                     u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(chatbox_copyScriptExpandEndMarkers);
    return (call_chatbox_copyScriptExpandEndMarkers_result){R1, R2, R3};
}

/* Calls chatbox_copyScriptExpandEndMarkers with the fixed frame arguments
 * (0x30, 0x50, 0x20, 0x10). r5 is passed through untouched, since the
 * original restores it on return. */
sub_803BA64_result copy_chatbox_script_standard_frame(u8 *r5_in) {
    call_chatbox_copyScriptExpandEndMarkers_result res =
        call_chatbox_copyScriptExpandEndMarkers(0x30, 0x50, 0x20, 0x10, (uintptr_t)r5_in);
    sub_803BA64_result out = {res.r1, res.r2, res.r3, (uintptr_t)r5_in};
    return out;
}

/* chatbox_copyScriptExpandEndMarkersSet30_803BA64(r5 = r5) -> r1 r2 r3 r5 */
Next chatbox_copyScriptExpandEndMarkersSet30_803BA64(void) {
    sub_803BA64_result res = copy_chatbox_script_standard_frame(G(u8, R5));
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_copyScriptExpandEndMarkersSet90_803BA74 ── */
/* The fixed offsets and size this script copy uses, relative to the chatbox buffer. */
enum {
    END_MARKER_SCRIPT_SRC_OFFSET = 0x90,
    END_MARKER_SCRIPT_DEST_OFFSET = 0xB0,
    END_MARKER_SCRIPT_BYTE_COUNT = 0x20,
    END_MARKER_SCRIPT_COUNT_OFFSET = 0x11 /* where the buffer keeps the count that bounds the expansion */
};

ExpandMarkersResult copy_and_expand_markers(u8 *base, u32 srcOffset, u32 destOffset, u32 byteCount, u32 countOffset);

/* Copy the chatbox's fixed script block and expand its end markers.
 * Returns the callee's result.
 * copy_result is set from the last expand_script_end_markers call. */
u32 copy_chatbox_script_end_markers_with_copy_result(u8 *chatbox_buffer, u32 *copy_result) {
    ExpandMarkersResult markers_result =
        copy_and_expand_markers(chatbox_buffer, END_MARKER_SCRIPT_SRC_OFFSET, END_MARKER_SCRIPT_DEST_OFFSET,
                                END_MARKER_SCRIPT_BYTE_COUNT, END_MARKER_SCRIPT_COUNT_OFFSET);
    *copy_result = markers_result.copyResult;
    return markers_result.lastExpanded;
}

/* The same for callers that do not need copy_result. */
u32 copy_chatbox_script_end_markers(u8 *chatbox_buffer) {
    u32 copy_result = 0;
    return copy_chatbox_script_end_markers_with_copy_result(chatbox_buffer, &copy_result);
}

/* chatbox_copyScriptExpandEndMarkersSet90_803BA74(r5 = chatbox buffer) -> r1 = copy result, r2 = byte count, r3 = count offset */
Next chatbox_copyScriptExpandEndMarkersSet90_803BA74(void) {
    /* set ahead of the call, so they end as the call leaves them */
    R2 = END_MARKER_SCRIPT_BYTE_COUNT;
    R3 = END_MARKER_SCRIPT_COUNT_OFFSET;
    R1 = copy_chatbox_script_end_markers_with_copy_result(G(u8, R5), &R3);
    R2 = 0; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── chatbox_copyScriptExpandEndMarkers ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* Constants of the script text format used by the chatbox. */
enum {
    SCRIPT_TERMINATOR = 0xE6,                                /* ends the expandable run */
    SCRIPT_END_MARK = 0xE5,                                  /* end marker that gets expanded */
    SCRIPT_EXPAND_LEAD = 0xB2,                               /* byte written before the end marker */
    SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers = 2 /* the text is scanned in 2-byte entries */
};

/* Rewrite the E5 end marker as the pair B2 E5. */
static void expand_end_marker(u8 *marker) {
    marker[0] = SCRIPT_EXPAND_LEAD;
    marker[1] = SCRIPT_END_MARK;
}

/* Copy the script text, then expand the end markers in the copy. */
ExpandMarkersResult copy_and_expand_markers(u8 *base, u32 srcOffset, u32 destOffset, u32 byteCount, u32 countOffset) {
    u8 *dst = base + destOffset;
    ExpandMarkersResult result;
    s32 pos;
    s32 limit;

    result.lastExpanded = (uintptr_t)dst;
    result.copyResult = copy_bytes_backward(base + srcOffset, dst, byteCount);

    /* Find the terminator, one entry at a time. */
    pos = 0;
    while (dst[pos] != SCRIPT_TERMINATOR) {
        pos += SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;
    }

    /* The limit is the size of the number of entries stored at base + countOffset. */
    limit = base[countOffset] * SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;

    /* Walk back from the terminator, expanding the run of markers above the limit. */
    while (pos > limit) {
        s32 prev = pos;
        pos -= SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;
        if (prev < SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers) {
            break;
        }
        if (dst[pos] != SCRIPT_END_MARK) {
            break;
        }
        expand_end_marker(&dst[pos]);
        result.lastExpanded = (uintptr_t)&dst[pos];
    }

    /* Keep walking back to the start of the text, expanding remaining markers. */
    for (;;) {
        s32 prev = pos;
        pos -= SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;
        if (prev < SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers) {
            return result;
        }
        if (dst[pos] != SCRIPT_END_MARK) {
            continue;
        }
        expand_end_marker(&dst[pos]);
        result.lastExpanded = (uintptr_t)&dst[pos];
    }
}

/* Copy and expand the script text. Returns only the address of the last marker
 * expanded (or of the copy); direct callers do not receive the byte copy's result. */
u32 expand_script_end_markers(u8 *base, u32 srcOffset, u32 destOffset, u32 byteCount, u32 countOffset) {
    return copy_and_expand_markers(base, srcOffset, destOffset, byteCount, countOffset).lastExpanded;
}

/* chatbox_copyScriptExpandEndMarkers(r0 = srcOffset, r1 = destOffset,
 *                                    r2 = byteCount, r3 = countOffset, r5 = base) */
Next chatbox_copyScriptExpandEndMarkers(void) {
    ExpandMarkersResult result = copy_and_expand_markers(G(u8, R5), R0, R1, R2, R3);
    R1 = result.lastExpanded;
    R2 = 0; /* the byte copy's count, used up */
    R3 = result.copyResult;
    RETURN_TO_CALLER();
}

/* ── sub_803BAE2 ── */
/* sub_803BAE2: 0803BAE2-0803BB2C THUMB
 * Animation-phase step for a battle object.
 * Advances the object's phase counter; when its low 6 bits fall in the
 * "transition" window [0,0x1F], looks up a {base,subIdx} pair from a 2-byte
 * table and rewrites the two-byte sprite record it points to:
 *   record starts with 0xE6 -> {0x25,0xE6}  (stay active)
 *   otherwise               -> {0x9F,0xE5}  (go idle)
 * Outside the window nothing is written and the result is 0x3F.
 *
 * inputs:  table index, battle object pointer
 * outputs: result (record address, sub index, or 0x3F), object pointer unchanged
 */

enum {
    PHASE_CYCLE_MASK = 0x3F,
    TRANSITION_WINDOW_FRAMES = 0x20,
    RECORD_ACTIVE_MARKER = 0xE6,
    ACTIVE_RECORD_BYTE_0 = 0x25,
    ACTIVE_RECORD_BYTE_1 = 0xE6,
    IDLE_RECORD_BYTE_0 = 0x9F,
    IDLE_RECORD_BYTE_1 = 0xE5
};

/* Two-byte sprite record inside the object's memory, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
} AnimPhaseSpriteRecord;

u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj) {
    /* Table of 2-byte {base_offset, sub_index} pairs in RAM. */
    const Rec_dword_803BB28 *entry = &dword_803BB28[table_index];

    /* Advance the phase counter (PanelY is the animation phase in this object)
     * and check its low 6 bits against the window. */
    if ((++obj->PanelY & PHASE_CYCLE_MASK) >= TRANSITION_WINDOW_FRAMES) {
        return PHASE_CYCLE_MASK; /* outside the transition window */
    }

    /* The table pair says where the object's records start and which of its
     * bytes selects one of them. */
    u32 base = entry->unk_00;
    u32 sub_idx = entry->unk_01;
    u8 *obj_bytes = (u8 *)obj;
    AnimPhaseSpriteRecord *records = (AnimPhaseSpriteRecord *)(obj_bytes + base);
    AnimPhaseSpriteRecord *record = &records[obj_bytes[sub_idx]];

    if (record->unk_00 == RECORD_ACTIVE_MARKER) {
        /* Still active: the result is the sub index. */
        record->unk_00 = ACTIVE_RECORD_BYTE_0;
        record->unk_01 = ACTIVE_RECORD_BYTE_1;
        return sub_idx;
    }

    /* Idle: the result is the record address. */
    record->unk_00 = IDLE_RECORD_BYTE_0;
    record->unk_01 = IDLE_RECORD_BYTE_1;
    return (uintptr_t)record;
}

Next sub_803BAE2(void) {
    R1 = sub_803BAE2_logic(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchNetworkScript_803BB2C ── */
u16 *chatbox_script_archive_unused_guard(void);

/* Main jumptable states that select a network script other than the default one */
enum {
    STATE_REQUEST_CONNECTION = 0x28,
    STATE_REQUEST_CONNECTION_2 = 0x30,
    STATE_ENTER_FOLDER_NAME = 0x4C,
};

WhiteDotLoadResult run_script_and_load_white_dot(u16 *archive, u32 script_index);
void run_script_from_top(u32 archive, u32 script_index);
bool pet_navi_active(void);

/* Run the network chatbox script for the current state, chosen by the main jumptable index. */
void show_network_script(u32 scriptIdx) {
    u8 state = *eToolkit.MainJumptableIndexPtr;

    if (state == STATE_REQUEST_CONNECTION || state == STATE_REQUEST_CONNECTION_2) {
        run_script_from_top(A_TextScriptNetworkRequestConnection87F2A1C, scriptIdx);
    } else if (state == STATE_ENTER_FOLDER_NAME) {
        /* the script depends on whether the PET navi is present */
        u32 script_archive = TextScriptNetworkEnterFolderNamePtrs[pet_navi_active()];
        run_script_from_top(script_archive, scriptIdx);
    } else {
        run_script_and_load_white_dot(TextScript87E36F8, scriptIdx);
    }
}

/* The same, for callers that hand on a value: it comes back unchanged. */
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context) {
    show_network_script(scriptIdx);
    return dispatch_context;
}

/* chatbox_dispatchNetworkScript_803BB2C: picks and runs the chatbox script. The script runners can
 * change r4 and r5, which the original restores, so both are written back. */
Next chatbox_dispatchNetworkScript_803BB2C(void) {
    u32 saved_r5 = R5;
    R4 = run_chatbox_script_for_state(R0, R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_setUseCounter_803BB7C ── */
/* Set the object's use counter: one 32-bit write to the word the header calls NameIDAndChip.
 * Nothing else is written. */
void store_object_field_28(BattleObject *object_addr, u32 value) {
    BattleObject *object = object_addr;
    object->NameIDAndChip = value;
}

/* battleObject_setUseCounter_803BB7C(r0 = value, r5 = object base) -> nothing */
Next battleObject_setUseCounter_803BB7C(void) {
    store_object_field_28(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── object_consumeUseCounter_803BB80 ── */
/* Decrement the 32-bit use counter at [r5 + 0x28]. If the counter is still positive it is decremented
 * in memory and the function returns 0 ("a use was consumed"); if it is already zero or negative
 * nothing is written back and the function returns 1 ("none left"). */

DecResult decrement_use_counter(u32 *counter_addr) {
    DecResult r;
    u32 counter = *counter_addr;

    r.old = counter;
    if ((s32)counter <= 0) {
        /* Nothing left to consume: leave the counter untouched. */
        r.result = 1;
    } else {
        *counter_addr = counter - 1;
        r.result = 0;
    }
    return r;
}

Next object_consumeUseCounter_803BB80(void) {
    DecResult r = decrement_use_counter(G(u32, R5 + 0x28));
    SET_FLAGS_CMP(r.old, 1);
    SET_FLAGS_NZ(r.result);
    RETURN_TO_CALLER();
}

/* ── object_setNetScriptTimer ── */

/* Set the delay of the object's net-script timer. */
void set_object_net_script_timer(NetScriptObject *object, u32 timer) {

    object->TimerDelay = timer;
}

/* object_setNetScriptTimer(r0 = timer, r5 = net-script object) */
Next object_setNetScriptTimer(void) {
    set_object_net_script_timer(G(NetScriptObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── t3_timerElapsed ── */
/* t3_timerElapsed: 0803BB94-0803BBA4 THUMB, bn6f asm03_1_1.s:6453
 *
 * Counts down the timer object's countdown field by one. Returns 1 and leaves
 * the field alone once it has run out, otherwise stores the decremented value
 * and returns 0. */

/* The result holds the verdict (0 = still running, 1 = elapsed) and `compared`,
 * the countdown before this tick, which is checked against 1. */
TimerTickResult_t3_timerElapsed tick_timer_t3_timerElapsed(Rec_tick_timer_t3_timerElapsed_timer *timer) {
    u32 before = timer->unk_2C;
    bool elapsed = (s32)before < 1;

    /* A countdown that has run out is left unchanged. */
    if (!elapsed) {
        timer->unk_2C = before - 1;
    }

    /* Both members start as the verdict; `compared` is then given its own value. */
    TimerTickResult_t3_timerElapsed out = {elapsed, elapsed};
    out.compared = before;
    return out;
}

/* Flags: N/Z come from the returned value (MOVS in the original), C/V from the
 * countdown comparison (SUBS in the original). */
Next t3_timerElapsed(void) {
    TimerTickResult_t3_timerElapsed t = tick_timer_t3_timerElapsed(G(Rec_tick_timer_t3_timerElapsed_timer, R5));
    SET_FLAGS_CMP(t.compared, 1);
    R0 = t.elapsed;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_waitStepQueueCursorOam ── */
/* chatbox_waitStepQueueCursorOam (0x0803BBA4): queue the cursor's OAM entry, then advance
 * the cursor by `step` and wrap it to 0 once it reaches CURSOR_WRAP_LIMIT. */
#define CURSOR_WRAP_LIMIT    0x12        /* cursor returns to 0 once it reaches this value */
#define OAM_DEST_BASE        0x40001000u /* fixed bits of the sprite's first two OAM attributes */
#define OAM_CURSOR_ATTR_BITS 0xB5F00800u /* fixed attribute bits for the cursor sprite */

enum {
    CURSOR_OAM_LAYER = 2, /* sprite layer the cursor is queued on */
    CURSOR_OAM_ORDER = 7  /* list position of the cursor within the queue */
};

/* The queue position the cursor was put at; this function's callers receive it. */

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

CursorOamQueuePosition queue_cursor_oam_and_advance(u32 attr1_bits, u32 attr0_bits, s32 step,
                                                    Rec_chatbox_wait_step_update_entities_chatbox *chatbox) {
    /* Read the cursor before queueing: its frame tile comes from a table indexed by it. */
    u32 cursor = chatbox->unk_07;
    u32 attr01 = OAM_DEST_BASE | attr0_bits | (attr1_bits << 16);
    u32 frame_word = byte_803BBDC[cursor] | OAM_CURSOR_ATTR_BITS;
    CursorOamQueuePosition position = {CURSOR_OAM_LAYER, CURSOR_OAM_ORDER};

    queue_sprite_oam_entry(attr01, frame_word, position.layer, position.order);

    /* Advance from the cursor as it is now in memory, then wrap at the limit. */
    u32 next = chatbox->unk_07 + step;
    if ((s32)next >= CURSOR_WRAP_LIMIT) {
        next = 0;
    }
    chatbox->unk_07 = next;

    return position;
}

/* Thin adapter: r0/r1 = packed OAM halves, r2 = cursor step, r5 = chatbox object;
 * returns the queue layer and order in r2/r3. */
Next chatbox_waitStepQueueCursorOam(void) {
    CursorOamQueuePosition position =
        queue_cursor_oam_and_advance(R0, R1, (s32)R2, G(Rec_chatbox_wait_step_update_entities_chatbox, R5));
    R2 = position.layer;
    R3 = position.order;
    RETURN_TO_CALLER();
}

/* ── submenu_drawAnimatedCursorFrame_803BC02 ── */
/* Layout of the two OAM entries that make up the animated cursor, and its animation cycle. */
enum {
    CURSOR_LEFT_ATTR01 = 0x40001000,                              /* attribute 0/1 bits of the left half */
    CURSOR_RIGHT_ATTR01 = 0x9000,                                 /* attribute 0/1 bits of the right half */
    CURSOR_RIGHT_X_OFFSET = 0x10 << 16,                           /* right half sits 16 pixels further along X */
    CURSOR_LEFT_TILES = 4,                                        /* the right half's tiles follow the left half's */
    CURSOR_OAM_ORDER_submenu_drawAnimatedCursorFrame_803BC02 = 0, /* list position passed to the OAM queue */
    CURSOR_FRAME_COUNT = 0x12                                     /* frame index wraps to 0 once it reaches this */
};

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Tile for one animation frame, read from the ROM table at A_byte_803BC58 (halfword per frame). */
static u32 cursor_frame_tile(u32 frame) {
    return byte_803BC58[frame];
}

/* Draws both sprite halves of the animated cursor for its current frame, then advances
 * the frame index by frame_step, wrapping to 0 once it reaches CURSOR_FRAME_COUNT.
 * Returns the unwrapped sum (old frame + step), which the original compares for its flags. */
u32 draw_animated_cursor_frame(u32 x_pos, u32 base_bits, u32 frame_step, u32 layer, u32 attr2_bits,
                               Rec_draw_animated_cursor_frame_cursor_addr *cursor) {
    u32 position_bits = base_bits | (x_pos << 16);
    u32 frame = cursor->unk_07;
    u32 attr2 = cursor_frame_tile(frame) | (attr2_bits << 10);

    /* Left half, then right half. */
    queue_sprite_oam_entry(CURSOR_LEFT_ATTR01 | position_bits, attr2, layer,
                           CURSOR_OAM_ORDER_submenu_drawAnimatedCursorFrame_803BC02);
    queue_sprite_oam_entry((CURSOR_RIGHT_ATTR01 | position_bits) + CURSOR_RIGHT_X_OFFSET, attr2 + CURSOR_LEFT_TILES,
                           layer, CURSOR_OAM_ORDER_submenu_drawAnimatedCursorFrame_803BC02);

    /* Advance the frame index, wrapping at the end of the cycle. */
    u32 sum = cursor->unk_07 + frame_step;
    if ((s32)sum < CURSOR_FRAME_COUNT) {
        cursor->unk_07 = sum;
    } else {
        cursor->unk_07 = 0;
    }
    return sum;
}

Next submenu_drawAnimatedCursorFrame_803BC02(void) {
    u32 frame_step = R2;
    u32 sum = draw_animated_cursor_frame(R0, R1, R2, R3, R4, G(Rec_draw_animated_cursor_frame_cursor_addr, R5));
    R2 = frame_step;
    RETURN_TO_CALLER();
}

/* ── submenu_drawOverlayFrameTiles_803BC7C ── */
/* sprite_queueOamEntryThunk_802FE28 */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    ALTERNATE_FIRST_POSITION = 60, /* first position that has a variant in the alternate style */
    ALTERNATE_POSITION_OFFSET = 5, /* distance from a position to its alternate variant */
    OVERLAY_ATTR_BASE = 0x9000,    /* OAM attribute bits shared by both halves */
    RIGHT_HALF_TILE_OFFSET = 2,    /* the right half's tiles follow the left half's */
    OVERLAY_ANIMATION_STEPS = 24,  /* the animation counter wraps here */
    OVERLAY_LAYER = 0,
    OVERLAY_ORDER = 0
};

/* Result of drawing the overlay and advancing its animation counter. */

/* Queue the left and right halves of the overlay at its current position, then advance the
 * animation counter (wraps at 24). state: overlay block with the position index and the counter. */
static u32 draw_overlay_tiles(u32 style, Rec_draw_overlay_tiles_state *state) {
    u32 position = state->unk_08;

    /* A nonzero style moves the later positions to their alternate variants. */
    if (style != 0 && position >= ALTERNATE_FIRST_POSITION) {
        position += ALTERNATE_POSITION_OFFSET;
    }

    /* Per position: screen X, screen Y and the right half's X distance from the left half. */
    const Rec_byte_803BD18 *desc = &byte_803BD18[position];
    u32 left_attr01 = OVERLAY_ATTR_BASE | desc->unk_01 | (desc->unk_00 << 16);

    /* The animation counter selects the tiles. */
    queue_sprite_oam_entry(left_attr01, byte_803BCE4[state->unk_0A], OVERLAY_LAYER, OVERLAY_ORDER);

    u32 right_attr01 = left_attr01 + (desc->unk_02 << 16);
    queue_sprite_oam_entry(right_attr01, byte_803BCE4[state->unk_0A] + RIGHT_HALF_TILE_OFFSET, OVERLAY_LAYER,
                           OVERLAY_ORDER);

    u32 next_step = state->unk_0A + 1;
    state->unk_0A = next_step < OVERLAY_ANIMATION_STEPS ? next_step : 0;

    u32 res = OVERLAY_ORDER;
    return res;
}

Next submenu_drawOverlayFrameTiles_803BC7C(void) {
    u32 res = draw_overlay_tiles(R0, G(Rec_draw_overlay_tiles_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runSpriteAnimsAndQueueGfx_803BE30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r8, r9, r10, r11, r12;
} call_sprite_runAnimationScript_result;
/* register form: generated wrapper: sprite_runAnimationScript has no typed C interface yet */
static inline call_sprite_runAnimationScript_result call_sprite_runAnimationScript(u32 r0, u32 r1, u32 r2, u32 r3,
                                                                                   u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sprite_runAnimationScript);
    return (call_sprite_runAnimationScript_result){R8, R9, R10, R11, R12};
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sub_803BE30(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Each 16-byte entry in the table at off_803BE8C is:
 *   +0    first sprite of the animation list
 *   +4    GFX destination (VRAM) base
 *   +8    aux value: r3 for every sprite call, r1 for the GFX transfer
 *   +0xC  GFX transfer size */
#define GFX_TABLE_ENTRY_SIZE   0x10
#define SPRITE_ENTRY_STRIDE    8      /* bytes per sprite in the animation list */
#define SPRITE_FRAME_VRAM_STEP 0x80   /* VRAM advance per sprite */
#define SPRITE_SECOND_BANK     0x2000 /* offset added to the VRAM base for each sprite call */
#define SPRITE_LIST_END_TYPE   0xE6   /* byte at sprite+2 that terminates the list */

/* Runs the animation script of every sprite in the selected list, then queues
 * the GFX transfer for the whole block. */
void queue_sprite_frames_and_gfx(u32 table_index) {
    const Rec_off_803BE8C *entry = &off_803BE8C[table_index];
    u32 sprite = (uintptr_t)entry->unk_00;
    u32 gfx_dest = entry->unk_04;
    u32 aux = entry->unk_08;
    u32 gfx_size = entry->unk_0C;
    u32 frame_vram = gfx_dest;

    while (LD8(sprite + 2) != SPRITE_LIST_END_TYPE) {
        call_sprite_runAnimationScript(sprite, 0, frame_vram + SPRITE_SECOND_BANK, aux, 1, 1,
                                       A_chatboxFontGlyphTiles_86ACD60, frame_vram);
        sprite += SPRITE_ENTRY_STRIDE;
        frame_vram += SPRITE_FRAME_VRAM_STEP;
    }

    /* The GFX call's r1-r3 and C/V results are left in the guest registers. */
    call_QueueEightWordAlignedGFXTransfer_sub_803BE30(gfx_dest, aux, gfx_size);
}

/* battle_runSpriteAnimsAndQueueGfx_803BE30(r0 = table index) -> r1 r2 r3 r5 r8-r12, C, V (left by the callees) */
Next battle_runSpriteAnimsAndQueueGfx_803BE30(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    queue_sprite_frames_and_gfx(R0);
    /* register form: the sprite wrapper overwrites r4-r7 with its arguments and the
     * callee's leftovers; the original saves them with push/pop around each call and
     * returns them unchanged, so they are restored here. */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_buildTextRecordTable_803BEC0 ── */
/* Byte codes of the text scripts and of the expanded slots. */
enum {
    TEXT_CODE_WITH_OPERAND = 0xE4, /* script code followed by one operand byte */
    TEXT_CODE_NO_OPERAND = 0xE5,   /* fills the operand of a single-byte code */
    TEXT_CODE_END = 0xE6,          /* end of a script or of a slot */
    TEXT_SLOT_HEADER = 2           /* first halfword of every filled slot */
};

/* Fills the text-record table at off_803BF18. Each 8-byte record holds an
 * output pointer and a script index. The script's byte codes are expanded
 * into 8-byte output slots until an end marker. A zero output pointer ends
 * the table. */
void build_text_records(void) {
    const Rec_off_803BF18 *record;

    for (record = off_803BF18; record->unk_00 != 0; record++) {
        TextSlot *slot = record->unk_00;
        /* Script start = base + byte offset from the halfword offset table. */
        const u8 *cursor = (const u8 *)TextScript87E36F8 + TextScript87E36F8[record->unk_04];

        for (;;) {
            u8 code = *cursor;

            if (code == TEXT_CODE_END) {
                slot->Code = TEXT_CODE_END;
                break;
            }

            if (code == TEXT_CODE_WITH_OPERAND) { /* two-byte code */
                u8 operand;

                slot->Header = TEXT_SLOT_HEADER;
                operand = cursor[1];
                slot->Code = code;
                slot->Operand = operand;
                slot->End = TEXT_CODE_END;
                cursor += sizeof(code) + sizeof(operand);
            } else { /* single-byte code */
                slot->Header = TEXT_SLOT_HEADER;
                slot->Code = code;
                slot->Operand = TEXT_CODE_NO_OPERAND;
                slot->End = TEXT_CODE_END;
                cursor++;
            }
            slot++;
        }
    }
}

/* Thin adapter: the function takes no arguments and returns nothing. */
Next chatbox_buildTextRecordTable_803BEC0(void) {
    build_text_records();
    RETURN_TO_CALLER();
}

/* ── sub_803BF70 ── */

enum {
    TABLE_ROW_WORDS = 4,   /* words per row of off_803C208 */
    BUS_REGION_SHIFT = 24, /* the top byte of an address selects the memory region */
    BUS_REGION_VIDEO_RAM = 6
};

/* Halfword store as the GBA bus does it: the lowest address bit is ignored. */
static void store_bus_halfword(u8 *target, u16 value) {
    *(u16 *)(target - ((uintptr_t)target & 1)) = value;
}

/* Byte store as the GBA bus does it: video memory takes the byte in both halves of the halfword. */
static void store_bus_byte(u8 *target, u8 value) {
    if (((uintptr_t)target >> BUS_REGION_SHIFT) == BUS_REGION_VIDEO_RAM) {
        store_bus_halfword(target, value | (value << 8));
    } else {
        *target = value;
    }
}

/* Append one halfword to a list inside the menu structure. The value comes from the
 * table that the menu's table and entry indices select. The list starts at list_offset
 * and its length is the byte at count_offset. */
void store_table_value_sub_803BF70(MenuScriptState *base, u32 count_offset, u32 list_offset) {
    MenuScriptState *menu = base;
    /* The table rows hold the addresses as plain words. */
    const Rec_store_table_value_sub_803BF70_row *entries =
        (const Rec_store_table_value_sub_803BF70_row *)off_803C208[menu->TableIndex * TABLE_ROW_WORDS];
    u16 value = entries[menu->EntryIndex].unk_02;
    u8 *count = (u8 *)menu + count_offset;
    u8 *list = (u8 *)menu + list_offset;

    store_bus_halfword(list + *count * sizeof(u16), value);
    /* The count is read again: the halfword store may have overwritten it. */
    store_bus_byte(count, (*count + 1));
}

/* sub_803BF70(r0 = count offset, r1 = list offset, r5 = menu structure) -> r5 unchanged.
 * r0 and r1 are clobbered; flags are clobbered. */
Next sub_803BF70(void) {
    store_table_value_sub_803BF70(G(MenuScriptState, R5), R0, R1);
    RETURN_TO_CALLER();
}

/* ── list_applyTableOpToIndexedEntry_803BFA0 ── */
u32 dispatch_table_ops(u16 *key_ptr, TableOpPair *op_list, u32 r2_in);

/* First bytes of a list entry that hold nothing to operate on. */
enum { ENTRY_EMPTY = 0, ENTRY_TERMINATOR = 0xE5, ENTRY_END_OF_LIST = 0xE6 };

/* One 2-byte list entry, layout as this function uses it: read whole, or only its first byte. */
typedef union {
    u16 value;
    u8 firstByte;
} ListEntry;

/* The halfword of the edited entry after and before the operation.
 * Both are 0 if no entry was available, which reads as "unchanged". */

/* Run table operation set `opSet` on the current 2-byte entry of the list at
 * object + listOffset. The current index is the byte at object + indexOffset.
 * On an empty or terminator entry, the previous entry is operated on instead.
 * `opResult` receives the dispatcher's result and is left alone if it is not run. */
EntryChange edit_current_entry(u32 opSet, u32 listOffset, u32 indexOffset, u8 *object, u32 *opResult) {
    ListEntry *list = (ListEntry *)(object + listOffset);
    ListEntry *entry = &list[object[indexOffset]];
    u8 firstByte = entry->firstByte;
    EntryChange change = {0, 0};

    if (firstByte == ENTRY_TERMINATOR || firstByte == ENTRY_EMPTY || firstByte == ENTRY_END_OF_LIST) {
        u32 index = object[indexOffset];
        if (index == 0) {
            return change; /* nothing before the start of the list */
        }
        entry = &list[index - 1];
    }

    change.before = entry->value;
    *opResult = dispatch_table_ops(&entry->value, off_803BFE0[opSet], indexOffset);
    change.after = entry->value;
    return change;
}

/* list_applyTableOpToIndexedEntry_803BFA0(r0 = operation set, r1 = list offset, r2 = index offset, r5 = object)
 * -> N/Z: Z set if the entry did not change; r2 = dispatcher's result if it ran */
Next list_applyTableOpToIndexedEntry_803BFA0(void) {
    u32 opResult = R2;
    EntryChange change = edit_current_entry(R0, R1, R2, G(u8, R5), &opResult);
    R2 = opResult;
    SET_FLAGS_CMP(change.after, change.before);
    RETURN_TO_CALLER();
}

/* ── dispatchTableOp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableLookupResult_get_tableEntryIndexByKey find_table_entry_index_by_key(KeyedTableEntry *table, u32 key);
typedef struct {
    u32 index;
    u32 lastValue;
} call_get_tableEntryIndexByKey_result;
/* generated wrapper: get_tableEntryIndexByKey calls its typed function find_table_entry_index_by_key directly (C values, no guest registers) */
static inline call_get_tableEntryIndexByKey_result call_get_tableEntryIndexByKey(u32 table, u32 key) {
    TableLookupResult_get_tableEntryIndexByKey result = find_table_entry_index_by_key(G(KeyedTableEntry, table), key);
    return (call_get_tableEntryIndexByKey_result){result.index, result.lastValue};
}

void copy_table_entry_halfword(u32 index, Rec_copy_table_entry_halfword_entry_addr *table_base, u16 *dest_addr);
/* generated wrapper: copy_tableEntryHalfword calls its typed function copy_table_entry_halfword directly (C values, no guest registers) */
static inline void call_copy_tableEntryHalfword(u32 index, Rec_copy_table_entry_halfword_entry_addr *table_base,
                                                u16 *dest_addr) {
    copy_table_entry_halfword(index, table_base, dest_addr);
}

enum {
    OP_LIST_END = 0xFF,    /* lookup op that terminates an op list */
    ENTRY_NOT_FOUND = 0xFF /* lookup result when no entry has the key */
};

/* layout as this function uses it: both ops are byte offsets into off_803C208 */
typedef struct {
    u8 lookupOp;
    u8 applyOp;
} DispatchOpPair;

/* Walks the op-pair list at op_list until the terminator. The lookup op of each
 * pair picks a table to search for the halfword key at key_ptr. If an entry is
 * found, the apply op picks the table whose entry at that index is copied over
 * the key, and the walk stops. Returns the key pointer after a copy, else the
 * last lookup's last value (or the passed-in one if no lookup ran). */
u32 dispatch_table_ops(u16 *key_ptr, TableOpPair *op_list, u32 last_value) {
    const DispatchOpPair *pair = (const DispatchOpPair *)op_list;

    while (pair->lookupOp != OP_LIST_END) {
        call_get_tableEntryIndexByKey_result found =
            call_get_tableEntryIndexByKey((uintptr_t)off_803C208[pair->lookupOp / sizeof(u32)], *key_ptr);
        last_value = found.lastValue;

        if (found.index != ENTRY_NOT_FOUND) {
            call_copy_tableEntryHalfword(found.index, off_803C208[pair->applyOp / sizeof(u32)], key_ptr);
            return (uintptr_t)key_ptr;
        }
        pair++;
    }
    return last_value;
}

/* dispatchTableOp: r0 = key pointer, r1 = op list pointer, r2 = entry r2.
 * Writes only r2; r4 and r7 are left as on entry. */
Next dispatchTableOp(void) {
    R2 = dispatch_table_ops(G(u16, R0), G(TableOpPair, R1), R2);
    RETURN_TO_CALLER();
}

/* ── get_tableEntryIndexByKey ── */
/* Result of a table lookup:
 *   index     : entry index, or TABLE_NOT_FOUND if no entry matched
 *   lastValue : the last value read from the table (the matching key, or the end marker) */

enum { TABLE_END_MARKER = 0xE6, TABLE_NOT_FOUND = 0xFF };

TableLookupResult_get_tableEntryIndexByKey find_table_entry_index_by_key(KeyedTableEntry *table, u32 key) {
    TableLookupResult_get_tableEntryIndexByKey result;
    const KeyedTableEntry *entry = table;
    u32 index = 0;

    for (;;) {
        u8 marker = entry->Marker;
        if (marker == TABLE_END_MARKER) {
            result.index = TABLE_NOT_FOUND;
            result.lastValue = marker;
            return result;
        }

        u32 entryKey = entry->Key;
        if (key == entryKey) {
            result.index = index;
            result.lastValue = entryKey;
            return result;
        }

        index++;
        entry++;
    }
}

/* get_tableEntryIndexByKey: 0803C018-0803C034 THUMB, bn6f
 *   inputs:  r0 (table) r1 (key) lr
 *   outputs: r0 (index or 0xFF) r2 (last value read)
 *   clobbers: nz c v r3
 *   preserved: - */
Next get_tableEntryIndexByKey(void) {
    TableLookupResult_get_tableEntryIndexByKey found = find_table_entry_index_by_key(G(KeyedTableEntry, R0), R1);
    R0 = found.index;
    R2 = found.lastValue;
    RETURN_TO_CALLER();
}

/* ── copy_tableEntryHalfword ── */
/* copy_tableEntryHalfword(r0 = entry index, r1 = table base, r2 = destination address)
 * Table entries are 8 bytes each. Copies the halfword at offset 2 of the
 * selected entry to the destination address. Leaves no result registers. */
void copy_table_entry_halfword(u32 index, Rec_copy_table_entry_halfword_entry_addr *table_base, u16 *dest_addr) {
    *dest_addr = table_base[index].unk_02;
}

Next copy_tableEntryHalfword(void) {
    copy_table_entry_halfword(R0, G(Rec_copy_table_entry_halfword_entry_addr, R1), G(u16, R2));
    RETURN_TO_CALLER();
}

/* ── list_moveE5MarkToSecondByte_803C040 ── */
/* Walk a list of 2-byte entries whose count is a byte at base + countOffset.
 * Stop at a 0xE6 terminator or when the count runs out. Each 0xE5 entry is
 * rewritten to 00 E5. Returns the address where the walk stopped.
 * (Original: list_moveE5MarkToSecondByte_803C040 with r0 = countOffset, r1 = listOffset, r5 = base.) */
u32 scan_entry_list(u8 *base, u32 countOffset, u32 listOffset) {
    s32 limit = LD8((u32)(uintptr_t)base + countOffset) << 1; /* two bytes per entry */
    u32 entry = (u32)(uintptr_t)base + listOffset;

    for (s32 done = 0; done < limit; done += 2, entry += 2) {
        u8 kind = LD8(entry);
        if (kind == 0xE6) { /* terminator: stop without advancing */
            break;
        }
        if (kind == 0xE5) { /* marked entry: clear it and tag it */
            ST8(entry, 0);
            ST8(entry + 1, 0xE5);
        }
    }
    return entry;
}

Next list_moveE5MarkToSecondByte_803C040(void) {
    scan_entry_list(G(u8, R5), R0, R1);
    RETURN_TO_CALLER();
}

/* ── chatbox_stackPop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u32 call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(u32 count_index, u32 list_offset,
                                                                            u8 *chatbox) {
    return reclaim_free_list_tail(chatbox, count_index, G(u8, (u32)(uintptr_t)chatbox + list_offset),
                                  (u32)(uintptr_t)chatbox + list_offset, list_offset)
        .last_cell;
}

/* Script bytes that can sit at the top of a chatbox stack entry. */
enum {
    CHATBOX_ENTRY_EMPTY = 0x00,
    CHATBOX_ENTRY_END_E5 = 0xE5,
    CHATBOX_ENTRY_END_E6 = 0xE6,
    PALETTE_MEMORY_REGION = 0x05,
    VIDEO_MEMORY_REGION = 0x06,
    OAM_MEMORY_REGION = 0x07
};

/* Palette and video memory duplicate byte writes across the halfword.
 * OAM ignores byte writes. */
static void chatbox_store_byte(u8 *destination, u8 value) {
    u32 region = (uintptr_t)destination >> 24;

    if (region == PALETTE_MEMORY_REGION || region == VIDEO_MEMORY_REGION) {
        u8 *pair = destination - ((uintptr_t)destination & 1);
        pair[0] = value;
        pair[1] = value;
    } else if (region != OAM_MEMORY_REGION) {
        *destination = value;
    }
}

/* Lower a stack's depth by one, stopping at 0. Returns false if it was already 0. */
static bool chatbox_stack_drop(u8 *depthAddr) {
    u8 depth = *depthAddr;

    if (depth == 0) {
        chatbox_store_byte(depthAddr, 0);
        return false;
    }

    chatbox_store_byte(depthAddr, depth - 1);
    return true;
}

/* Pop one of the chatbox's stacks.
 * depthOffset selects its depth byte and stackOffset selects its entry array. */
ChatboxStackPopResult chatbox_stack_pop(u32 depthOffset, u32 stackOffset, u8 *chatbox, u32 endByte) {
    u8 *depthAddr = &chatbox[depthOffset];
    Rec_chatbox_stack_pop_topEntry *entries = (Rec_chatbox_stack_pop_topEntry *)&chatbox[stackOffset];
    Rec_chatbox_stack_pop_topEntry *topEntry = &entries[*depthAddr];
    u8 topByte = topEntry->unk_00;
    bool popped = true;

    if (topByte == CHATBOX_ENTRY_END_E5 || topByte == CHATBOX_ENTRY_EMPTY || topByte == CHATBOX_ENTRY_END_E6) {
        /* Drop an already finished entry before reclaiming the free tail. */
        popped = chatbox_stack_drop(depthAddr);
        call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(depthOffset, stackOffset, chatbox);
    } else {
        /* Mark the entry free and reclaim the tail before lowering the depth. */
        chatbox_store_byte(&topEntry->unk_00, CHATBOX_ENTRY_EMPTY);
        chatbox_store_byte(&topEntry->unk_01, CHATBOX_ENTRY_END_E5);
        endByte = CHATBOX_ENTRY_END_E5;
        call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(depthOffset, stackOffset, chatbox);
        chatbox_stack_drop(depthAddr);
    }

    return (ChatboxStackPopResult){popped, endByte};
}

Next chatbox_stackPop(void) {
    ChatboxStackPopResult result = chatbox_stack_pop(R0, R1, G(u8, R5), R2);
    R2 = result.end_byte;
    SET_FLAGS_ADD(result.popped, 0);
    RETURN_TO_CALLER();
}

/* ── chatbox_reclaimFreeListTail_803C0BE ── */
#define CHATBOX_END_MARK  0xE6 /* ends the used part of the list */
#define CHATBOX_FREE_MARK 0xE5 /* marks a reclaimed (free) cell */

enum {
    CHATBOX_CELL_BYTES = 2 /* size of one list cell */
};

/* last_cell: the last reclaimed cell's address, or the list offset if none were reclaimed.
 * list_address: the game address of the list. */

/* Mark the unused cells at the tail of a chatbox list as free, down to the stored entry count. */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset) {
    ChatboxTailResult res;
    s32 limit = chatbox[count_index] << 1; /* entry count, in bytes */
    s32 pos = 0;
    u32 last_cell = list_offset;

    /* Find the end marker, stepping one cell at a time. */
    while (list[pos] != CHATBOX_END_MARK) {
        pos += CHATBOX_CELL_BYTES;
    }

    /* Walk back from the end marker toward the limit. Empty (0x00) and
     * already-free cells are marked free; any other byte stops the walk. */
    while (pos >= limit) {
        u8 byte = list[pos];
        if (byte == CHATBOX_END_MARK) {
            pos -= CHATBOX_CELL_BYTES;
        } else if (byte == 0 || byte == CHATBOX_FREE_MARK) {
            list[pos] = CHATBOX_FREE_MARK;
            list[pos + 1] = CHATBOX_FREE_MARK;
            last_cell = list_address + pos;
            pos -= CHATBOX_CELL_BYTES;
        } else {
            break;
        }
    }

    res.last_cell = last_cell;
    res.list_address = list_address;
    return res;
}

/* r4 and r6 are internal; the original's pop restores them on return, so the adapter leaves them
 * untouched. */
Next chatbox_reclaimFreeListTail_803C0BE(void) {
    ChatboxTailResult res = reclaim_free_list_tail(G(u8, R5), R0, G(u8, R5 + R1), R5 + R1, R1);
    RETURN_TO_CALLER();
}

/* ── sub_803C0F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

#define TEXT_END_MARKER 0xE6 /* end-of-string byte, skipped by the trim pass */
#define TEXT_BLANK      0xE5 /* blank filler byte */

enum {
    TEXT_UNIT_BYTES = 2 /* the text is scanned one two-byte unit at a time */
};

/* Copies byte_count bytes from base+src_offset to base+dest_offset, then scans
 * the copied text at base+dest_offset. It finds the first end marker, then walks
 * backwards in steps of two. Each 0x00 or blank byte pair is overwritten with blanks,
 * and the walk stops at the first byte that is neither a marker, 0x00, nor blank. */
void copy_and_blank_trailing(Rec_sub_803BB2C_result_r5 *base, u32 src_offset, u32 dest_offset, u32 byte_count) {
    /* the offsets count bytes from the start of the base record */
    u8 *bytes = (u8 *)base;

    call_CopyBytes(bytes + src_offset, bytes + dest_offset, byte_count);

    u8 *text = bytes + dest_offset;

    /* Find the end marker, scanning forward in steps of two */
    u32 scan = 0;
    while (text[scan] != TEXT_END_MARKER) {
        scan += TEXT_UNIT_BYTES;
    }

    /* Walk back from the marker while the position is still non-negative */
    s32 pos = scan;
    while (pos >= 0) {
        u8 byte = text[pos];
        if (byte == TEXT_END_MARKER) {
            /* Marker: keep it and look further back */
        } else if (byte == 0 || byte == TEXT_BLANK) {
            text[pos] = TEXT_BLANK;
            text[pos + 1] = TEXT_BLANK;
        } else {
            break;
        }
        pos -= TEXT_UNIT_BYTES;
    }
}

/* sub_803C0F6(r0 = src offset, r1 = dest offset, r2 = byte count, r5 = base) -> r5 unchanged */
Next sub_803C0F6(void) {
    copy_and_blank_trailing(G(Rec_sub_803BB2C_result_r5, R5), R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── list_countEntriesToEndMarker_803C132 ── */
enum {
    LIST_ENTRY_BYTES = 2,   /* each table entry is two bytes wide */
    LIST_END_MARKER = 0xE5, /* either marker in an entry's first byte ends the list */
    LIST_END_MARKER_ALT = 0xE6
};

/* Count the entries of a list that come before its end marker. */
u32 count_entries_to_end_marker(const u8 *entry) {
    u32 count = 0;
    for (;;) {
        u8 value = *entry;
        if (value == LIST_END_MARKER_ALT || value == LIST_END_MARKER) {
            break;
        }
        count++;
        entry += LIST_ENTRY_BYTES;
    }
    return count;
}

/* list_countEntriesToEndMarker_803C132(r0 unused, r1 = start offset, r5 = table base) -> r0 = count,
 * r3 = address of the terminating entry. r0 is not read: the original's only use of it is a load into
 * r6, which the original restores on return, so that load is omitted. */
Next list_countEntriesToEndMarker_803C132(void) {
    u32 count = count_entries_to_end_marker(G(u8, R5 + R1));
    R0 = count;
    R3 = R5 + R1 + count * LIST_ENTRY_BYTES;
    RETURN_TO_CALLER();
}

/* ── ow_convertPairOfNameStrings_803C150 ── */
void convert_byte_string_to_char_codes(u8 *src, u16 *dst, u32 count, u32 fill_value);

/* layout as this function uses it: two 16-bit name fields of a record */
typedef struct {
    u8 pad_00[36];
    u16 unk_24;
    u16 unk_26;
} NamePairRecord;

enum {
    NAME_LENGTH = 0x20 /* length used for each of the two name strings */
};

/* Convert the two name strings of a record into character codes, each with its own
 * source and destination and the record's matching 16-bit name field. */
void convert_name_pair(u8 *first_src, u16 *first_dst, u8 *second_src, u16 *second_dst, NamePairRecord *names) {
    convert_byte_string_to_char_codes(first_src, first_dst, names->unk_24, NAME_LENGTH);
    convert_byte_string_to_char_codes(second_src, second_dst, names->unk_26, NAME_LENGTH);
}

/* convert_name_pair: r0 r1 r2 r3 r5 (r4 and r5 preserved) */
Next ow_convertPairOfNameStrings_803C150(void) {
    convert_name_pair(G(u8, R0), G(u16, R1), G(u8, R2), G(u16, R3), G(NamePairRecord, R5));
    RETURN_TO_CALLER();
}

/* ── convertByteStringToCharCodes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value) {
    fill_halfwords_HalfwordFill(dest, halfword_count, fill_value);
}

/* Halfword the destination is pre-filled with. */
#define CHAR_CODE_FILL_VALUE 0xE5E5u
/* End-of-string marker written just past the converted characters. */
#define CHAR_CODE_TERMINATOR 0xE6u

enum {
    /* Which halfword of a character's table entry holds its char code. */
    CHAR_CODE_HALFWORD = 1
};

/* Converts a zero-terminated byte string at src into halfword char codes at dst.
 * The destination is first filled over fill_size, then the end marker is written just past
 * count halfwords, and source bytes are converted until a zero byte is read or count
 * halfwords are written. A non-empty string has at least one byte converted. */
void convert_byte_string_to_char_codes(u8 *src, u16 *dst, u32 count, u32 fill_size) {
    u32 remaining = count;

    call_HalfwordFill((uintptr_t)dst, fill_size, CHAR_CODE_FILL_VALUE);
    *(u8 *)&dst[count] = CHAR_CODE_TERMINATOR;

    for (;;) {
        u8 character = *src;
        if (character == 0) {
            break;
        }

        /* each source byte selects one table entry */
        *dst = ((const u16 *)&eCharCodeBuffer[character])[CHAR_CODE_HALFWORD];
        src++;
        dst++;

        if ((s32)remaining <= 1) {
            break;
        }
        remaining--;
    }
}

/* convertByteStringToCharCodes: source string, destination, character count, fill size. */
Next convertByteStringToCharCodes(void) {
    convert_byte_string_to_char_codes(G(u8, R0), G(u16, R1), R2, R3);
    RETURN_TO_CALLER();
}

/* ── text_convertTwoCodeListsToIndices_803C1A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3;
    Rec_sub_803C1BC_result_r5 *r5;
} call_sub_803C1BC_result;
/* register form: generated wrapper: text_charCodesToTableIndices_803C1BC has no typed C interface yet */
static inline call_sub_803C1BC_result call_sub_803C1BC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(text_charCodesToTableIndices_803C1BC);
    return (call_sub_803C1BC_result){R3, G(Rec_sub_803C1BC_result_r5, R5)};
}

/* text_convertTwoCodeListsToIndices_803C1A8 calls text_charCodesToTableIndices_803C1BC twice:
 *   1st call: r0, r1 as passed in, r2 = halfword at [r5 + 0x24] (r5 as on entry).
 *   2nd call: r0, r1 = the entry r2, r3 (the original code saves them on the stack and pops
 *             them back), r2 = halfword at [r5 + 0x26], where r5 is whatever the 1st call returned.
 * Returns r3 from the 2nd call. */
u32 call_pair_803C1BC(u32 r0, u32 r1, u32 r2, u32 r3, Rec_pair_803C1BC_entry_r5 *entry_r5) {
    u16 first_halfword = LD16((u32)(uintptr_t)entry_r5 + 0x24);
    call_sub_803C1BC_result first = call_sub_803C1BC(r0, r1, first_halfword);

    u16 second_halfword = LD16((u32)(uintptr_t)first.r5 + 0x26);
    call_sub_803C1BC_result second = call_sub_803C1BC(r2, r3, second_halfword);
    return second.r3;
}

/* text_convertTwoCodeListsToIndices_803C1A8: r0 r1 r2 r3 r5 -> r3 r5. r5 is restored to its entry value on return. */
Next text_convertTwoCodeListsToIndices_803C1A8(void) {
    u32 entry_r5 = R5;
    R3 = call_pair_803C1BC(R0, R1, R2, R3, G(Rec_pair_803C1BC_entry_r5, entry_r5));
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── text_charCodesToTableIndices_803C1BC ── */
/* Char-code lookup for the name buffer. Each table entry is 8 bytes; its 16-bit
 * character code sits at the start of the entry. A lead byte of 0xE5 or 0xE6
 * ends the string. Unknown or empty characters map to index 0x20. */
enum {
    CHAR_CODE_END_A = 0xE6,
    CHAR_CODE_END_B = 0xE5,
    CHAR_CODE_NOT_FOUND = 0x20,  /* index written for an empty or unlisted character */
    CHAR_TABLE_START_OFFSET = 2, /* the first entry's offset into eCharCodeBuffer */
    CHAR_INDEX_BUFFER_WORDS = 4  /* size of the result buffer that gets cleared */
};

/* A 16-bit character code, whose first byte is also tested as a terminator;
 * layout as this function uses it. */
typedef union {
    u8 lead_byte;
    u16 code;
} CharSlot;

/* One entry of the char-code table; layout as this function uses it. */
typedef struct {
    CharSlot character;
    u8 pad_02[6];
} CharTableEntry;

/* Returns the index of `code` in the char-code table, or CHAR_CODE_NOT_FOUND
 * if it is not listed. */
static u32 lookup_char_index(u32 code) {
    const CharTableEntry *entry = (const CharTableEntry *)((const u8 *)eCharCodeBuffer + CHAR_TABLE_START_OFFSET);
    u32 index = 0;

    while (entry->character.lead_byte != CHAR_CODE_END_A) {
        if (entry->character.code == code) {
            return index;
        }
        entry++;
        index++;
    }
    return CHAR_CODE_NOT_FOUND;
}

/* Clears the four result words at dst, then writes one index byte per
 * character read from src (2 bytes each), for up to `count` characters.
 * Stops early on a terminator byte without writing it. The loop always runs
 * at least once, as in the original. Returns the last character code read
 * (or the terminator byte if the string ended there). */
u32 write_char_indices(CharIndexWords *dst, CharCode *src, s32 count) {
    u32 *words = (u32 *)dst;
    u8 *out = (u8 *)dst;
    const CharSlot *in = (const CharSlot *)src;
    u32 code = 0;
    s32 i;

    for (i = 0; i < CHAR_INDEX_BUFFER_WORDS; i++) {
        words[i] = 0;
    }

    do {
        u8 lead = in->lead_byte;
        u32 index;

        if (lead == CHAR_CODE_END_A || lead == CHAR_CODE_END_B) {
            return lead;
        }

        if (lead == 0) {
            /* Empty slot: no lookup, write the "unknown" index */
            code = 0;
            index = CHAR_CODE_NOT_FOUND;
        } else {
            code = in->code;
            index = lookup_char_index(code);
        }

        *out++ = index;
        in++;
    } while (--count > 0);

    return code;
}

/* text_charCodesToTableIndices_803C1BC(dst, src, count) -> last character code read */
Next text_charCodesToTableIndices_803C1BC(void) {
    R3 = write_char_indices(G(CharIndexWords, R0), G(CharCode, R1), (s32)R2);
    RETURN_TO_CALLER();
}

/* ── sub_803C248 ── */
enum {
    SLOT_STRIDE = 2, /* bytes from one table slot to the next */
    SLOT_PLACEHOLDER = 0xE5,
    SLOT_RANGE_END = 0xE6
};

/* Returns 1 if every slot from base + offset up to the range end is empty (0 or the
 * placeholder), and 0 at the first slot holding anything else.
 * The exported interface takes the table base as a plain u32 address, with no struct or
 * pointer type for it, so the slot read remains an LD8 until the callers pass a typed pointer. */
u32 scan_list_terminator(u8 *base, u32 offset) {
    const u8 *next_slot = base + offset;
    for (;;) {
        u8 slot = *next_slot;
        next_slot += SLOT_STRIDE;
        if (slot == SLOT_RANGE_END) {
            return 1;
        }
        if (slot != SLOT_PLACEHOLDER && slot != 0) {
            return 0;
        }
    }
}

/* sub_803C248(r0 = offset, r5 = list base) -> r0 = 1 or 0, with N/Z set from it.
 * The original's pop restores r4 and r5 to their entry values, so the adapter
 * leaves them untouched. */
Next sub_803C248(void) {
    R0 = scan_list_terminator(G(u8, R5), R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── clearStructBufferPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_clearStructBufferPair(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

enum { STRUCT_BUFFER_SIZE = 16 };

/* The two buffers inside the menu structure; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x130];
    u8 BufferA[STRUCT_BUFFER_SIZE];
    u8 pad_140[0x10];
    u8 BufferB[STRUCT_BUFFER_SIZE];
} StructBufferPair;

/* Zero-fill the two 16-byte buffers embedded in the structure at base. */
void clear_struct_buffer_pair(SubMenu *base) {
    StructBufferPair *buffers = (StructBufferPair *)base;

    call_ZeroFillByByte_clearStructBufferPair(buffers->BufferA, STRUCT_BUFFER_SIZE);
    call_ZeroFillByByte_clearStructBufferPair(buffers->BufferB, STRUCT_BUFFER_SIZE);
}

/* clearStructBufferPair: r5 = struct base. Outputs r2, r5 and lr are left as the
 * callee and the original's epilogue leave them, so the adapter writes no registers. */
Next clearStructBufferPair(void) {
    clear_struct_buffer_pair(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_endLinkStateAndPlaySfx_803C28A ── */
void set_rfu_state_ended(void);
u32 rfu_or_flags(u32 mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    RFU_FLAG_LINK_ENDED_object_endLinkStateAndPlaySfx_803C28A =
        0x8,              /* bit set in the RFU flags word once the link state has ended */
    SFX_DEFAULT_PARAM = 0 /* second argument of the sound effect call */
};

/* Ends the RFU link state, flags it as ended, then plays the sound effect. */
EndLinkSfxResult end_link_state_then_play(u32 sfxId) {
    EndLinkSfxResult result;

    set_rfu_state_ended();
    result.rfuFlags = rfu_or_flags(RFU_FLAG_LINK_ENDED_object_endLinkStateAndPlaySfx_803C28A);
    result.sound = play_sound_effect(sfxId, SFX_DEFAULT_PARAM);
    return result;
}

void end_link_state_and_play_sfx(u32 sfxId) {
    end_link_state_then_play(sfxId);
}

Next object_endLinkStateAndPlaySfx_803C28A(void) {
    EndLinkSfxResult result = end_link_state_then_play(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setFlag8_803C2A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_sub_803C2A0(u32 mask) {
    rfu_or_flags(mask);
}

enum {
    /* bit of the RFU status flags raised when a wireless session or link battle is being set up */
    RFU_FLAG_SESSION_BEGIN = 0x08
};

/* Raises the session-begin bit in the RFU status flags. No arguments, no results. */
void rfu_set_flag_08(void) {
    call_rfu_orFlags_sub_803C2A0(RFU_FLAG_SESSION_BEGIN);
}

/* rfu_setFlag8_803C2A0: no arguments and nothing is returned. */
Next rfu_setFlag8_803C2A0(void) {
    rfu_set_flag_08();
    RETURN_TO_CALLER();
}

/* ── ow_saveJackInState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_ow_saveJackInState(u8 *src, u32 dst, u32 count) {
    copy_bytes_backward(src, G(u8, dst), count);
}

enum {
    SAVED_JACK_IN_LARGE_SIZE = 0x20, /* bytes in each of the first two blocks */
    SAVED_JACK_IN_SMALL_SIZE = 0x10  /* bytes in each of the last two blocks */
};

/* Back up the overworld state at jack-in: copy the four source blocks
 * into their fixed save buffers. */
void save_jack_in_state(u8 *src_a, u8 *src_b, u8 *src_c, u8 *src_d) {
    call_CopyBytes_ow_saveJackInState(src_a, A_unk_200A400, SAVED_JACK_IN_LARGE_SIZE);
    call_CopyBytes_ow_saveJackInState(src_b, A_unk_200A420, SAVED_JACK_IN_LARGE_SIZE);
    call_CopyBytes_ow_saveJackInState(src_c, A_eOverworldSavedJackInBufferC, SAVED_JACK_IN_SMALL_SIZE);
    call_CopyBytes_ow_saveJackInState(src_d, A_unk_200A3B0, SAVED_JACK_IN_SMALL_SIZE);
}

/* ow_saveJackInState(r0..r3 = source blocks); r4 and r5 are left as on entry */
Next ow_saveJackInState(void) {
    save_jack_in_state(G(u8, R0), G(u8, R1), G(u8, R2), G(u8, R3));
    RETURN_TO_CALLER();
}

/* ── nullsub_803C2EC ── */
/* nullsub_803C2EC: a stub that only saves and restores r4-r7 and lr, then returns.
 * Since the saved registers are restored unchanged, nothing needs to be done
 * beyond returning to the caller. The callers rely on r4-r7 being preserved,
 * which is guaranteed here. */
void stub_return_to_caller(void) {
    /* Intentionally empty: the original's push/pop pair leaves all state unchanged. */
}

/* nullsub_803C2EC(lr = return address) -> r4 r5 (both unchanged) */
Next nullsub_803C2EC(void) {
    stub_return_to_caller();
    RETURN_TO_CALLER();
}

/* ── renderInfo_advanceField14By10 ── */
/* Field 14 of the render info struct is a 16-bit counter that the game advances in steps of 10. */
enum { FIELD14_STEP = 10 };

/* Result of advancing the counter: the render info pointer, and the counter's value before the add. */

/* Advance the toolkit's render info field 14 by one step (stored as 16 bits). */
RenderInfoAdvance advance_field14_by_10(void) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    u32 oldField14 = renderInfo->BG1ScrollXAlt;
    renderInfo->BG1ScrollXAlt = oldField14 + FIELD14_STEP;
    return (RenderInfoAdvance){(uintptr_t)renderInfo, oldField14};
}

Next renderInfo_advanceField14By10(void) {
    RenderInfoAdvance advance = advance_field14_by_10();
    RETURN_TO_CALLER();
}

/* ── nullsub_803C2FE ── */
/* nullsub_803C2FE: a bare register save/restore with no body. The push {r4-r7,lr}
 * and pop {r4-r7,pc} cancel out: r4-r7 are unchanged and SP is back where it
 * started, so the function only returns to its caller via LR. The saved
 * copies on the stack are not reproduced. */
static void return_to_caller_after_saved_regs(void) {
    /* Nothing to do: the saved registers are restored unchanged. */
}

/* nullsub_803C2FE: push {r4-r7,lr} / pop {r4-r7,pc}. No inputs or outputs. */
Next nullsub_803C2FE(void) {
    return_to_caller_after_saved_regs();
    RETURN_TO_CALLER();
}

/* ── submenu_setBitsIn200A2B0_803C302 ── */
/* Set bits in the row style flags halfword (word_200A2B0).
 * Returns the eS200A290 base address, which the original leaves in r2. */
u32 set_status_bits(u32 bits) {
    word_200A2B0 |= bits;
    return A_eS200A290;
}

/* submenu_setBitsIn200A2B0_803C302(r0 = bits) -> r2 */
Next submenu_setBitsIn200A2B0_803C302(void) {
    R2 = set_status_bits(R0);
    RETURN_TO_CALLER();
}

/* ── e_clearStatusFlags ── */
/* Clear the status flag bits in `mask` in the 16-bit status word at word_200A2B0.
 * Other bits are left unchanged. */
void clear_status_flags(u32 mask) {
    u16 status = word_200A2B0;
    word_200A2B0 = status & ~mask;
}

/* e_clearStatusFlags(r0 = mask): clears the bits in r0 from the status word.
 * Outputs r2 = &eS200A290, the base address the original leaves behind. */
Next e_clearStatusFlags(void) {
    clear_status_flags(R0);
    R2 = A_eS200A290;
    RETURN_TO_CALLER();
}

/* ── t1_testFlagBit ── */

/* Test the bits in `mask` against the 16-bit flag word at word_200A2B0.
 * The original's TST sets N/Z from the AND of the two values. */
struct FlagTestResult_t1_testFlagBit t1_test_flag_bit(u32 mask) {
    struct FlagTestResult_t1_testFlagBit res;
    res.flagBase = A_eS200A290;
    res.flagWord = word_200A2B0;
    res.masked = res.flagWord & mask;
    return res;
}

Next t1_testFlagBit(void) {
    struct FlagTestResult_t1_testFlagBit res = t1_test_flag_bit(R0);
    R2 = res.flagBase;
    SET_FLAGS_NZ(res.masked);
    RETURN_TO_CALLER();
}

/* ── eS200A290_clearHalf20AndByte16_803C320 ── */
/* Clears two state fields in the battle-state block at eS200A290:
 * the halfword word_200A2B0 and the byte byte_200A2A6.
 * Returns the block's base address. */
u32 clear_state_fields_s200A290(void) {
    word_200A2B0 = 0;
    byte_200A2A6 = 0;
    return A_eS200A290;
}

/* eS200A290_clearHalf20AndByte16_803C320(lr = return address) -> r2 = eS200A290 (r0 is clobbered) */
Next eS200A290_clearHalf20AndByte16_803C320(void) {
    R2 = clear_state_fields_s200A290();
    RETURN_TO_CALLER();
}

/* ── rfu_checkLinkCancelPressed_803C330 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline bool call_rfu_testStatusFlags_rfu_checkLinkCancelPressed_803C330(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return result == 0;
}

/* Joypad bit for the B button, which cancels a link-up attempt. */
#define CANCEL_BUTTON_MASK 0x2
/* Link status flag that blocks cancelling while it is set. */
#define LINK_STATUS_NO_CANCEL_MASK 0x2

/* Returns 1 if the link is in the state where cancel is allowed and B was pressed, else 0. */
u32 rfu_cancel_pressed(void) {
    /* The blocking status flag must be clear (the test reports zero) for cancel to apply. */
    if (!call_rfu_testStatusFlags_rfu_checkLinkCancelPressed_803C330(LINK_STATUS_NO_CANCEL_MASK)) {
        return 0;
    }

    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;
    return (pressed & CANCEL_BUTTON_MASK) ? 1 : 0;
}

/* rfu_checkLinkCancelPressed_803C330: returns 1 if cancel was pressed, else 0. Sets N/Z from the result. */
Next rfu_checkLinkCancelPressed_803C330(void) {
    R0 = rfu_cancel_pressed();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── nullsub_803C34E ── */
/* Empty routine: the original only saves some registers and restores them again,
 * with no other effect on the game. */
static void do_nothing(void) {
}

/* nullsub_803C34E: the preserved registers are never touched, so they return as they came in. */
Next nullsub_803C34E(void) {
    do_nothing();
    RETURN_TO_CALLER();
}

/* ── initStateBlock_803C352 ── */
/* Clear the state block at word_2006770, fill its two name-sized regions with
 * 0xE5E5 halfwords, write the terminator byte 0xE6 inside each region, then call
 * clearWord2006740_802D150. */

enum {
    REGION_SIZE = 0x20, /* bytes in each prefilled region */
    REGION_A_TERMINATOR_INDEX = 0x10,
    REGION_B_TERMINATOR_INDEX = 0x16,
    REGION_FILL_PATTERN = 0xE5E5,
    REGION_TERMINATOR = 0xE6
};

/* layout of the block at word_2006770 as this function uses it */
typedef struct {
    u8 unk_00[8];
    u8 region_a[REGION_SIZE];
    u8 region_b[REGION_SIZE];
} StateBlock;

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_initStateBlock_803C352(void *dst, u32 num_bytes) {
    zero_fill_by_word((u32)dst, num_bytes);
}

u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_halfword_fill(void *dst, u32 num_halfwords, u32 pattern) {
    fill_halfwords_HalfwordFill((u32)dst, num_halfwords, pattern & 0xFFFF);
}

void clear_dword_2006740(void);
/* generated wrapper: clearWord2006740_802D150 calls its typed function clear_dword_2006740 directly (C values, no guest registers) */
static inline void call_sub_802D150(void) {
    clear_dword_2006740();
}

/* Initialize the state block: zero it, fill both regions, write their terminator
 * bytes, then clear the word at dword_2006740. */
void init_state_block(void) {
    StateBlock *block = (StateBlock *)&word_2006770;

    call_zero_fill_by_word_initStateBlock_803C352(block, sizeof(StateBlock));
    call_halfword_fill(block->region_a, sizeof(block->region_a), REGION_FILL_PATTERN);
    block->region_a[REGION_A_TERMINATOR_INDEX] = REGION_TERMINATOR;
    call_halfword_fill(block->region_b, sizeof(block->region_b), REGION_FILL_PATTERN);
    block->region_b[REGION_B_TERMINATOR_INDEX] = REGION_TERMINATOR;

    call_sub_802D150();
}

/* initStateBlock_803C352: clear & prefill the state block at word_2006770, then call clearWord2006740_802D150.
 * The original's pop {pc} returns directly to the caller, so the C/V outputs are
 * whatever clearWord2006740_802D150 leaves behind. */
Next initStateBlock_803C352(void) {
    init_state_block();
    RETURN_TO_CALLER();
}

/* ── get_clampedCounterPair999 ── */
/* Cap the two u16 counters at 0x2006774 and 0x2006776 at 999, store the capped
 * values back, and return them. */
#define COUNTER_MAX 999

/* Clamp the counter at 'address' to COUNTER_MAX, always writing the result back. */
static u16 clamp_counter_to_max(u16 *address) {
    u16 value = *address;
    if (value > COUNTER_MAX) {
        value = COUNTER_MAX;
    }
    *address = value;
    return value;
}

CounterPair clamp_counter_pair_999(void) {
    CounterPair pair;
    pair.first = clamp_counter_to_max(word_2006774);
    pair.second = clamp_counter_to_max(word_2006776);
    return pair;
}

/* get_clampedCounterPair999: returns the two clamped counters in r0 and r1. */
Next get_clampedCounterPair999(void) {
    CounterPair pair = clamp_counter_pair_999();
    R0 = pair.first;
    R1 = pair.second;
    RETURN_TO_CALLER();
}

/* ── addToCappedCounterPair2006774_803C3B6 ── */
/* Clamp a counter value to the 0..999 display cap (signed compare, as the original's cmp/ble). */
#define COUNTER_CAP 0x3E7

static u32 clamp_to_cap(u32 value) {
    if ((s32)value > COUNTER_CAP) {
        return COUNTER_CAP;
    }
    return value;
}

/* Advance two 16-bit counters in the block at word_2006770, each capped at COUNTER_CAP:
 * the first counter gains 1 per call, the second gains delta.
 * Returns the new value of the second counter. */
u32 advance_counters(u32 delta) {
    Rec_word_2006770 *base = &word_2006770;
    u16 *first_addr = &base->unk_04;
    u16 *second_addr = &base->unk_06;

    u32 first = clamp_to_cap((u32)*first_addr + 1);
    *first_addr = first;

    u32 second = clamp_to_cap(*second_addr + delta);
    *second_addr = second;

    return second;
}

/* addToCappedCounterPair2006774_803C3B6(r0 = delta) -> r2 = new second counter, r3 = counter block base */
Next addToCappedCounterPair2006774_803C3B6(void) {
    R2 = advance_counters(R0);
    R3 = A_word_2006770;
    RETURN_TO_CALLER();
}

/* ── battle_setByte2006772_803C3D8 ── */
/* battle_setByte2006772_803C3D8: sets the byte at 0x02006772 to 1 (a one-byte flag in the word at 0x02006770). */
void set_flag_byte_2006772(void) {
    byte_2006772 = 1;
}

/* battle_setByte2006772_803C3D8(lr = return address) -> nothing (r0 and r1 are clobbered) */
Next battle_setByte2006772_803C3D8(void) {
    set_flag_byte_2006772();
    RETURN_TO_CALLER();
}

/* ── submenu_readResultFlagByte_803C3E0 ── */
/* Read the flag byte at the end of the word at 0x2006770 (offset +2).
 * Callers test the returned value for zero. */
u32 read_status_byte(void) {
    /* No header global or member covers byte_2006772 */
    return byte_2006772;
}

/* submenu_readResultFlagByte_803C3E0(-> r0 = status byte, N/Z set from it) */
Next submenu_readResultFlagByte_803C3E0(void) {
    R0 = read_status_byte();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_copyInitTablesToWorkBuffer_803C3E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_battle_copyInitTablesToWorkBuffer_803C3E8(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

enum { INIT_TABLE_SIZE = 0x20 };

/* The eS200A290 data block, layout as this function uses it: two init tables. */
typedef struct {
    u8 pad_00[0x70];
    u8 FirstInitTable[INIT_TABLE_SIZE];
    u8 pad_90[0x40];
    u8 SecondInitTable[INIT_TABLE_SIZE];
} InitTablesBlock;

/* Copy the two init tables from the eS200A290 data block into the
 * battle work buffer at word_2006770. */
void copy_init_tables_to_work_buffer(void) {
    InitTablesBlock *block = (InitTablesBlock *)&eS200A290;

    call_CopyBytes_battle_copyInitTablesToWorkBuffer_803C3E8(block->FirstInitTable, &word_2006770.unk_08,
                                                             INIT_TABLE_SIZE);
    call_CopyBytes_battle_copyInitTablesToWorkBuffer_803C3E8(block->SecondInitTable, &word_2006770.unk_28,
                                                             INIT_TABLE_SIZE);
}

/* battle_copyInitTablesToWorkBuffer_803C3E8: no inputs beyond the return
 * address, no outputs. */
Next battle_copyInitTablesToWorkBuffer_803C3E8(void) {
    copy_init_tables_to_work_buffer();
    RETURN_TO_CALLER();
}

/* ── battle_cacheRandomSessionToken_803C40C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_803C40C(void) {
    return advance_rng_GetRNG().result;
}

/* Draw a fresh random number and cache its low 16 bits at word_2006770. */
void cache_random_halfword(void) {
    u32 random = call_GetRNG_sub_803C40C();
    word_2006770.unk_00 = random;
}

/* battle_cacheRandomSessionToken_803C40C(): no register outputs (r5 is preserved), so the adapter only runs the typed function. */
Next battle_cacheRandomSessionToken_803C40C(void) {
    cache_random_halfword();
    RETURN_TO_CALLER();
}

/* ── rfu_call8049D7CUnlessMainIndex18_803C418 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 read_word_2001800_halfword(void);
/* generated wrapper: getHalfword2001800_8049D7C calls its typed function read_word_2001800_halfword directly (C values, no guest registers) */
static inline u32 call_sub_8049D7C(void) {
    return read_word_2001800_halfword();
}

enum {
    /* main jumptable index during which the halfword at word_2006770 is used instead */
    MAIN_INDEX_USING_2006770 = 0x18
};

/* Returns the halfword at word_2006770 when the main jumptable index is 0x18.
 * Otherwise calls getHalfword2001800_8049D7C and returns its result. */
u32 run_leaf_unless_jumptable_18(void) {
    u32 halfword = word_2006770.unk_00;

    if (*eToolkit.MainJumptableIndexPtr == MAIN_INDEX_USING_2006770) {
        return halfword;
    }
    return call_sub_8049D7C();
}

/* rfu_call8049D7CUnlessMainIndex18_803C418(r10 = toolkit) -> r0 */
Next rfu_call8049D7CUnlessMainIndex18_803C418(void) {
    R0 = run_leaf_unless_jumptable_18();
    RETURN_TO_CALLER();
}

/* ── storeIndexedPair ── */
/* Store a pair of words into two parallel tables, both indexed by slot.
 * The slot index is scaled by 4 (one u32 per entry).
 * Table A is at A_unk_200A3C0 and table B is at A_unk_200A3E0. */
void store_indexed_pair(u32 slot, u8 *value_a, u8 *value_b) {
    u32 byte_offset = slot << 2;
    unk_200A3C0[byte_offset / sizeof(*unk_200A3C0)] = value_a;
    unk_200A3E0[byte_offset / sizeof(*unk_200A3E0)] = value_b;
}

/* storeIndexedPair: 0803C434-0803C440 THUMB
 *   inputs:  r0 = slot, r1 = value for table A, r2 = value for table B, lr
 *   outputs: -
 *   clobbers: nz c r0 r3
 *   preserved: - */
Next storeIndexedPair(void) {
    store_indexed_pair(R0, G(u8, R1), G(u8, R2));
    RETURN_TO_CALLER();
}

/* ── rfu_lookupSlotDataPointers_803C440 ── */
/* Slot data pointers for one RFU link slot. Each slot has two table entries:
 * a data pointer (table at 0x0200A3C0) and a second pointer (table at 0x0200A3E0).
 * A null entry is replaced by a fallback buffer: the first by byte_803C46C,
 * the second by byte_803C47C. */

SlotDataPointers lookup_slot_data_pointers(u32 slot) {
    u32 offset = slot << 2; /* each table entry is one word */
    SlotDataPointers pointers;

    pointers.second = unk_200A3E0[offset / sizeof(*unk_200A3E0)];
    pointers.first = unk_200A3C0[offset / sizeof(*unk_200A3C0)];

    /* Fall back to the placeholder buffer when the slot has no first pointer. */
    if (pointers.first == 0) {
        pointers.first = byte_803C46C;
    }

    /* Fall back to the second placeholder buffer when the slot has no second pointer. */
    if (pointers.second == 0) {
        pointers.second = byte_803C47C;
    }

    return pointers;
}

/* rfu_lookupSlotDataPointers_803C440(r0 = slot) -> r0, r1 */
Next rfu_lookupSlotDataPointers_803C440(void) {
    SlotDataPointers pointers = lookup_slot_data_pointers(R0);
    R0 = (u32)(uintptr_t)pointers.first;
    R1 = (u32)(uintptr_t)pointers.second;
    RETURN_TO_CALLER();
}

/* ── rfu_getByteTables_803C458 ── */
/* Addresses of the two constant byte tables used by the caller (both 0x05-filled,
 * ending in zeros). The original loads each table address from a literal pool. */

TablePair get_table_addresses(void) {
    TablePair tables;
    tables.first_table = A_byte_803C46C;  /* 12-byte table: eight 0x05, then four 0x00 */
    tables.second_table = A_byte_803C47C; /* 16-byte table: eleven 0x05, then five 0x00 */
    return tables;
}

/* rfu_getByteTables_803C458(void) -> r0 = first table address, r1 = second table address */
Next rfu_getByteTables_803C458(void) {
    TablePair tables = get_table_addresses();
    R0 = tables.first_table;
    R1 = tables.second_table;
    RETURN_TO_CALLER();
}

/* ── rfu_getLinkStateByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline bool call_rfu_testStatusFlags_rfu_getLinkStateByte(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return result == 0;
}

enum {
    RFU_STATUS_STATE_BLOCKED = 0x8, /* while set, the link state is not reported */
    RFU_STATUS_STATE_VALID = 0x4,   /* must be set for the state byte to be reported */
    LINK_STATE_BLOCKED = 0xFE,
    LINK_STATE_INVALID = 0xFF
};

/* Returns the wireless link-state byte, or a code saying why it is not
 * reported: blocked by the status flags, or not yet valid. */
static u32 get_link_state_byte(void) {
    if (!call_rfu_testStatusFlags_rfu_getLinkStateByte(RFU_STATUS_STATE_BLOCKED)) {
        return LINK_STATE_BLOCKED;
    }
    if (call_rfu_testStatusFlags_rfu_getLinkStateByte(RFU_STATUS_STATE_VALID)) {
        return LINK_STATE_INVALID;
    }
    return byte_200A2A6;
}

/* rfu_getLinkStateByte: no inputs; r0 and the flags are clobbered, so the
 * adapter writes no outputs. */
Next rfu_getLinkStateByte(void) {
    get_link_state_byte();
    RETURN_TO_CALLER();
}

/* ── rfu_setStateFlag10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_setStateFlag10(u32 mask) {
    rfu_or_flags(mask);
}

/* rfu_setStateFlag10 (0x0803C4B0): sets state flag 0x10 in the RFU state word
 * by calling rfu_orFlags. The original's r5 load is undone by its pop, so it
 * has no effect here. */
#define RFU_STATE_FLAG_10 0x10u

static void set_rfu_state_flag_10(void) {
    call_rfu_orFlags_rfu_setStateFlag10(RFU_STATE_FLAG_10);
}

/* rfu_setStateFlag10: no inputs used, no outputs. */
Next rfu_setStateFlag10(void) {
    set_rfu_state_flag_10();
    RETURN_TO_CALLER();
}

/* ── getFourRamAddresses_803C4C0 ── */
/* The four work-buffer addresses that getFourRamAddresses_803C4C0 leaves in r0-r3. */
typedef struct {
    u32 buf0;
    u32 buf1;
    u32 buf2;
    u32 buf3;
} WorkBufferPtrs;

/* Returns the addresses of the four work buffers. The original only loads
 * constants, so this makes no memory accesses. */
static WorkBufferPtrs work_buffer_pointers(void) {
    WorkBufferPtrs ptrs;
    ptrs.buf0 = A_unk_2006778;
    ptrs.buf1 = A_unk_2006798;
    ptrs.buf2 = A_unk_200A400;
    ptrs.buf3 = A_unk_200A420;
    return ptrs;
}

/* getFourRamAddresses_803C4C0(-> r0, r1, r2, r3 = work buffer pointers); returns to LR. */
Next getFourRamAddresses_803C4C0(void) {
    WorkBufferPtrs ptrs = work_buffer_pointers();
    R0 = ptrs.buf0;
    R1 = ptrs.buf1;
    R2 = ptrs.buf2;
    R3 = ptrs.buf3;
    RETURN_TO_CALLER();
}

/* ── rfu_endSession ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_endSession(void) {
    set_rfu_state_ended();
}

u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_endSession(u32 mask) {
    rfu_or_flags(mask);
}

/* Flag bit set by rfu_orFlags to mark the RFU session as ended. */
#define RFU_FLAG_SESSION_ENDED 0x8u

/* End the current RFU (wireless link) session: mark the link state as ended,
 * then set the session-ended flag. Returns nothing. */
static void end_rfu_session(void) {
    call_rfu_setStateEnded_rfu_endSession();
    call_rfu_orFlags_rfu_endSession(RFU_FLAG_SESSION_ENDED);
}

/* rfu_endSession: 0803C4DC-0803C4EC THUMB, bn6f asm03_1_1.s:7785 */
Next rfu_endSession(void) {
    end_rfu_session();
    RETURN_TO_CALLER();
}

/* ── rfu_shutdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_shutdown(void) {
    set_rfu_state_ended();
}

u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_shutdown(u32 mask) {
    rfu_or_flags(mask);
}

/* bits of the RFU shared state flags word that the shutdown sequence sets */
enum {
    RFU_FLAG_SHUTDOWN_FIRST = 0x08,
    RFU_FLAG_SHUTDOWN_SECOND = 0x80,
};

/* Shutdown sequence for the RFU (wireless adapter) link: end the current RFU
 * state, then set the two shutdown flags one at a time. */
static void shutdown_rfu(void) {
    call_rfu_setStateEnded_rfu_shutdown(); /* end the current RFU state */
    call_rfu_orFlags_rfu_shutdown(RFU_FLAG_SHUTDOWN_FIRST);
    call_rfu_orFlags_rfu_shutdown(RFU_FLAG_SHUTDOWN_SECOND);
}

/* rfu_shutdown(lr) -> no outputs. Preserves r4-r7 as the original does.
 * rfu_setStateEnded needs r5 to hold the S200A290 state block, which the
 * original loads before the call. The caller's r5 is restored on return. */
Next rfu_shutdown(void) {
    u32 saved_r5 = R5;
    R5 = A_eS200A290;
    shutdown_rfu();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── rfu_testStatusFlagMask8_803C502 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline void call_rfu_testStatusFlags_sub_803C502(u32 mask) {
    u32 status;
    u32 state;
    test_rfu_status_flags(mask, &status, &state);
}

enum {
    RFU_STATUS_CHECK_MASK = 1 << 3 /* the RFU status flag this function tests */
};

/* Test the RFU status flags for bit 3. Returns nothing.
 * The original also loads the address of eS200A290 into a saved register that
 * it restores on return, so the port has no use for it. */
static void rfu_test_status_flags_bit8(void) {
    call_rfu_testStatusFlags_sub_803C502(RFU_STATUS_CHECK_MASK);
}

/* rfu_testStatusFlagMask8_803C502(void) -> void */
Next rfu_testStatusFlagMask8_803C502(void) {
    rfu_test_status_flags_bit8();
    RETURN_TO_CALLER();
}

/* ── rfu_isStatus100Set ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);

enum {
    QUERIED_STATUS_FLAG = 0x100 /* the RFU status word bit this query is about */
};

/* Return 1 if the queried RFU status flag is set, else 0.
 * Also passes on the two values that the flag test hands back. */
static u32 is_status_100_set(u32 *status, u32 *state) {
    if (test_rfu_status_flags(QUERIED_STATUS_FLAG, status, state) == 0) {
        return 0;
    }
    return 1;
}

/* rfu_isStatus100Set: r0 = 1 if status flag 0x100 is set, else 0. */
Next rfu_isStatus100Set(void) {
    u32 status, state;
    R0 = is_status_100_set(&status, &state);
    RETURN_TO_CALLER();
}

/* ── sprite_tryLoadGFXAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
/* generated wrapper: rfu_testStatusFlags calls its typed function test_rfu_status_flags directly (C values, no guest registers) */
static inline bool call_rfu_testStatusFlags_sprite_tryLoadGFXAnim(u32 mask) {
    u32 status;
    u32 state;
    u32 result = test_rfu_status_flags(mask, &status, &state);
    return result == 0;
}

void load_gfx_anim(Rec_load_gfx_anim_script *script);
/* generated wrapper: LoadGFXAnim calls its typed function load_gfx_anim directly (C values, no guest registers) */
static inline void call_LoadGFXAnim_sprite_tryLoadGFXAnim(u32 script) {
    load_gfx_anim(G(Rec_load_gfx_anim_script, script));
}

enum {
    RFU_STATUS_LOAD_GFX_ANIM = 0x200 /* RFU status flag that gates loading this animation */
};

/* Load the GFX animation script at off_8039370 when the gating RFU status flag is set. */
static void try_load_gfx_anim(void) {
    if (call_rfu_testStatusFlags_sprite_tryLoadGFXAnim(RFU_STATUS_LOAD_GFX_ANIM)) {
        return;
    }
    call_LoadGFXAnim_sprite_tryLoadGFXAnim(A_off_8039370);
}

Next sprite_tryLoadGFXAnim(void) {
    try_load_gfx_anim();
    RETURN_TO_CALLER();
}

/* ── chatbox_clearTextBuffers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_struct_buffer_pair(SubMenu *base);
PeerRefreshEnd refresh_peer_buffers(void);
/* generated wrapper: clearStructBufferPair calls its typed function clear_struct_buffer_pair directly (C values, no guest registers) */
static inline void call_clearStructBufferPair_chatbox_clearTextBuffers(SubMenu *base) {
    clear_struct_buffer_pair(base);
}

/* Clear the chatbox text buffers: zero the dialog struct's buffer pair, then refresh the
 * RFU peer buffers. Returns where the peer refresh ended. */
PeerRefreshEnd clear_text_buffers(SubMenu *chatbox) {
    call_clearStructBufferPair_chatbox_clearTextBuffers(chatbox);
    return refresh_peer_buffers();
}

/* chatbox_clearTextBuffers: r5 = struct buffer pair; flags as the peer refresh's final compare. */
Next chatbox_clearTextBuffers(void) {
    PeerRefreshEnd end = clear_text_buffers(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_orFlags2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_orFlags2(u32 mask) {
    rfu_or_flags(mask);
}

enum {
    RFU_SHARED_FLAG_SIGNAL = 1 << 1, /* bit of the RFU/wireless shared flags word that this function raises */
};

/* Raise the signal bit in the flags word of the RFU/wireless shared state. */
static void rfu_set_flag_2(void) {
    call_rfu_orFlags_rfu_orFlags2(RFU_SHARED_FLAG_SIGNAL);
}

/* rfu_orFlags2(void) */
Next rfu_orFlags2(void) {
    u32 saved_r5 = R5; /* r5 is callee-saved: restore it on return */
    R5 = A_eS200A290;  /* value the original sets before the call */
    rfu_set_flag_2();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── clearStatusBit1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_status_bits(u32 mask, u32 *statusBase);
/* generated wrapper: clearStatusBits calls its typed function clear_status_bits directly (C values, no guest registers) */
static inline void call_clearStatusBits_clearStatusBit1(u32 mask) {
    u32 statusBase;
    clear_status_bits(mask, &statusBase);
}

/* Clears status bit 1 by calling clearStatusBits with argument 2.
 * The original's r5 load is dead: the pop restores r5 before return. */
#define STATUS_BIT_1_ARG 2

static void clear_status_bit_1(void) {
    call_clearStatusBits_clearStatusBit1(STATUS_BIT_1_ARG);
}

/* clearStatusBit1: no inputs beyond lr, no outputs. */
Next clearStatusBit1(void) {
    clear_status_bit_1();
    RETURN_TO_CALLER();
}

/* ── rfu_setFlag40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_or_flags(u32 mask);
/* generated wrapper: rfu_orFlags calls its typed function rfu_or_flags directly (C values, no guest registers) */
static inline void call_rfu_orFlags_rfu_setFlag40(u32 mask) {
    rfu_or_flags(mask);
}

enum {
    /* bit 6 of the RFU shared-state flags word; likely signals a wireless condition */
    RFU_FLAG_CONDITION_SIGNAL = 1 << 6
};

/* Raise the condition signal in the RFU flags. */
static void set_rfu_flag_40(void) {
    call_rfu_orFlags_rfu_setFlag40(RFU_FLAG_CONDITION_SIGNAL);
}

Next rfu_setFlag40(void) {
    set_rfu_flag_40();
    RETURN_TO_CALLER();
}

/* ── battle_clearPlayerStatusFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_status_bits(u32 mask, u32 *statusBase);
/* generated wrapper: clearStatusBits calls its typed function clear_status_bits directly (C values, no guest registers) */
static inline void call_clearStatusBits(u32 mask) {
    u32 statusBase;
    clear_status_bits(mask, &statusBase);
}

enum {
    /* bit of the player's status word that this function clears */
    PLAYER_STATUS_CLEARED_FLAG = 0x40
};

/* Clear one flag in the player's status word. */
static void clear_player_status_flags(void) {
    call_clearStatusBits(PLAYER_STATUS_CLEARED_FLAG);
}

Next battle_clearPlayerStatusFlags(void) {
    clear_player_status_flags();
    RETURN_TO_CALLER();
}

/* ── battleObject_setupCustomChipCursorState_803C59C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_comms_busy(void);
/* generated wrapper: library_isCommsBusy_8146BF4 calls its typed function is_comms_busy directly (C values, no guest registers) */
static inline bool call_library_isCommsBusy_8146BF4(void) {
    u32 result = is_comms_busy();
    return result == 0;
}

u32 classify_slot_entry(void);
/* generated wrapper: getIndexedByteRangeClass_8146BB8 calls its typed function classify_slot_entry directly (C values, no guest registers) */
static inline u32 call_sub_8146BB8(void) {
    return classify_slot_entry();
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

#define CUSTOM_CURSOR_OAM_ATTR01 0x40000000u /* OAM size bits OR'd onto the cursor position */
#define CUSTOM_CURSOR_OAM_ATTR2  0xE3F4u     /* tile, priority and palette of the cursor */
#define CUSTOM_CURSOR_VRAM_DEST  0x6017E80u  /* object VRAM slot for the cursor tiles */
#define CUSTOM_CURSOR_FRAME_SIZE 0x80u       /* bytes of tile graphics per animation frame */

enum {
    CURSOR_TICKS_PER_FRAME_SHIFT = 4, /* 16 ticks per animation frame */
    CURSOR_FRAME_INDEX_MASK = 3
};

typedef struct {
    CustomCursorRegs cursor;
    u32 transfer_size; /* bytes of the tile upload */
    u32 queue_word;    /* what the tile upload's queueing left behind */
} CustomCursorDraw;

/* Draw and animate the custom screen's chip cursor at (x, y) for one frame.
 * Does nothing if the comms check returns Z set; the transfer size and queue word
 * then stay as passed in. */
static CustomCursorDraw draw_custom_chip_cursor(u32 x, u32 y, u32 transfer_size, u32 queue_word) {
    if (call_library_isCommsBusy_8146BF4()) {
        return (CustomCursorDraw){{x, y}, transfer_size, queue_word};
    }

    /* Index of the last animation frame to use. */
    byte_200BC61 = call_sub_8146BB8() - 1;

    u32 attr01 = CUSTOM_CURSOR_OAM_ATTR01 | (x << 16) | y;
    queue_sprite_oam_entry(attr01, CUSTOM_CURSOR_OAM_ATTR2, 0, 0);

    /* The animation advances one frame every 16 ticks, wrapping past the last frame. */
    u32 timer = byte_200BC60 + 1;
    byte_200BC60 = timer;

    u32 frame = (timer >> CURSOR_TICKS_PER_FRAME_SHIFT) & CURSOR_FRAME_INDEX_MASK;
    if (frame > byte_200BC61) {
        frame = 0;
        byte_200BC60 = 0;
    }

    u32 frame_tiles = A_CustomChipCursorTileGraphicsTable + frame * CUSTOM_CURSOR_FRAME_SIZE;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer upload =
        queue_eight_word_transfer(frame_tiles, CUSTOM_CURSOR_VRAM_DEST, CUSTOM_CURSOR_FRAME_SIZE);

    return (CustomCursorDraw){
        {frame_tiles, CUSTOM_CURSOR_VRAM_DEST}, CUSTOM_CURSOR_FRAME_SIZE, upload.count_address_or_queue_word};
}

/* Draw and animate the chip cursor for callers that only need the cursor result. */
CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y) {
    return draw_custom_chip_cursor(x, y, 0, 0).cursor;
}

Next battleObject_setupCustomChipCursorState_803C59C(void) {
    CustomCursorDraw draw = draw_custom_chip_cursor(R0, R1, R2, R3);
    R2 = draw.transfer_size;
    R3 = draw.queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_drawBattleBottomBar ── */
void draw_connected_player_entries(SubMenu *menu);
void queue_all_slot_icons(void);

/* Draw the connected-player entries of the shared menu record, then queue the slot icons. */
void draw_battle_bottom_bar(void) {
    SubMenu *menu = (SubMenu *)&eS200A290;
    draw_connected_player_entries(menu);
    queue_all_slot_icons();
}

Next battle_drawBattleBottomBar(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_battle_bottom_bar();
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_stepFrameWithS200A290_803C612 ── */
void battle_stepFrame_body(u32 menu_address);

/* Run one battle frame with eS200A290 as the battle state block.
 * The other arguments are not used here; they are handed on to battle_stepFrame,
 * whose leftover values are returned to this function's caller. */
void step_battle_frame_sub_803C612(void) {
    battle_stepFrame_body(A_eS200A290);
}

/* battle_stepFrameWithS200A290_803C612: thin adapter. r5 and r6 are restored to the caller's values, as the original's pop does. */
Next battle_stepFrameWithS200A290_803C612(void) {
    u32 caller_r5 = R5;
    u32 caller_r6 = R6;
    step_battle_frame_sub_803C612();
    R5 = caller_r5;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── dispatch_803C620 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3;
} call_clearStatusBits_result_dispatch_803C620;
/* register form: generated wrapper: clearStatusBits has no typed C interface yet */
static inline call_clearStatusBits_result_dispatch_803C620 call_clearStatusBits_dispatch_803C620(u32 r0) {
    R0 = r0;
    GUEST_CALL(clearStatusBits);
    return (call_clearStatusBits_result_dispatch_803C620){R3};
}

/* register form: the link state handlers take the link struct in r7 and the table address is
 * left in r1. The dispatcher keeps r4-r7 intact across whatever the handler does with them,
 * and r1 is handed back as the handler leaves it. */
static LinkStateResult run_link_state_handler(u32 handler, u32 table, u32 link) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    LinkStateResult result;

    R0 = handler;
    R1 = table;
    R7 = link;
    /* The original enters the handler with carry clear (from scaling the state index)
     * and V as it already was. Each addition below carries nothing out and
     * reproduces the current V. */
    if (OVERFLOW_FLAG()) {
        SET_FLAGS_ADD(0x7FFFFFFF, 1);
    } else {
        SET_FLAGS_ADD(0, 0);
    }
    GUEST_CALL_ADDR(handler);
    result.request = R0;
    result.busy = R1;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return result;
}

/* Per-frame step of the wireless link state machine: clear status bits 0x2 and 0x40, then run
 * the handler for the current state. State 0 is idle and returns zero in r0 and r1. */
LinkStateResult step_link_state(void) {
    LinkStateResult idle = {0, FALSE};
    u32 state;

    call_clearStatusBits_dispatch_803C620(0x2);
    call_clearStatusBits_dispatch_803C620(0x40);

    state = eS200BC50.LinkStep;
    if (state == 0) {
        return idle;
    }

    return run_link_state_handler(LD32(A_dword_803C650 + state * 4), A_dword_803C650, A_eS200BC50);
}

/* dispatch_803C620() -> r0, r1 */
Next dispatch_803C620(void) {
    LinkStateResult result = step_link_state();
    R0 = result.request;
    R1 = result.busy;
    RETURN_TO_CALLER();
}

/* ── rfu_disconnectLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_disconnectLink(u32 phase) {
    set_link_phase((u16)phase);
}

LinkCommandChange set_link_command(u32 command);

enum { LINK_PHASE_DISCONNECT = 0x34, LINK_COMMAND_NONE = 0 };

typedef struct {
    u32 status;
    bool pending;
    u32 previous_command;
} RfuDisconnectResult;

/* Enter the disconnect phase and clear the current link command. */
static RfuDisconnectResult disconnect_link(void) {
    call_rfu_setLinkPhase_rfu_disconnectLink(LINK_PHASE_DISCONNECT);
    LinkCommandChange change = set_link_command(LINK_COMMAND_NONE);
    return (RfuDisconnectResult){1, false, change.previous_command};
}

Next rfu_disconnectLink(void) {
    RfuDisconnectResult result = disconnect_link();
    R0 = result.status;
    R1 = result.pending;
    R2 = result.previous_command;
    RETURN_TO_CALLER();
}

/* ── rfu_setWirelessFlags ── */
LinkCommandChange end_rfu_link_state(void);
u32 rfu_or_flags(u32 mask);

/* Bits of the RFU shared state's flags word that mark wireless as active. */
enum { RFU_FLAG_WIRELESS_ACTIVE_LOW = 0x08, RFU_FLAG_WIRELESS_ACTIVE_HIGH = 0x80 };

/* End the current RFU state and set both wireless flags; reports success.
 * previous_command is set from the last set_rfu_state_ended call. */
static u32 set_wireless_flags(u32 *previous_command) {
    *previous_command = end_rfu_link_state().previous_command;
    rfu_or_flags(RFU_FLAG_WIRELESS_ACTIVE_LOW);
    rfu_or_flags(RFU_FLAG_WIRELESS_ACTIVE_HIGH);
    return 1;
}

Next rfu_setWirelessFlags(void) {
    R0 = set_wireless_flags(&R2);
    R1 = R0;
    R3 = A_eS200BC50;
    RETURN_TO_CALLER();
}

/* ── rfu_resetSlotsAndReportOffline ── */
u32 rfu_clear_all_slots_rfu_clearAllSlot(void);

LinkCommandChange end_rfu_link_state(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_resetSlotsAndReportOffline(u32 *previous_command) {
    *previous_command = end_rfu_link_state().previous_command;
}

u32 rfu_or_flags(u32 mask);

/* Bits this reset ORs into the flags word of the wireless shared state. */
enum { RFU_FLAG_SLOTS_RESET = 0x08, RFU_FLAG_REPORTED_OFFLINE = 0x80 };

/* Clear all wireless slots, end the session and flag the link as offline.
 * previous_command is set from the last set_rfu_state_ended call. */
static void reset_slots_and_report_offline(u32 *previous_command) {
    rfu_clear_all_slots_rfu_clearAllSlot();
    call_rfu_setStateEnded_rfu_resetSlotsAndReportOffline(previous_command);
    rfu_or_flags(RFU_FLAG_SLOTS_RESET);
    rfu_or_flags(RFU_FLAG_REPORTED_OFFLINE);
}

Next rfu_resetSlotsAndReportOffline(void) {
    reset_slots_and_report_offline(&R2);
    R3 = A_eS200BC50;
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_setIdleLinkPhase ── */
enum {
    LINK_PHASE_IDLE = 0x33, /* RFU link phase set for the idle state */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_setIdleLinkPhase(u32 phase) {
    set_link_phase((u16)phase);
}

typedef struct {
    u32 status;
    bool busy;
} IdleLinkResult;

/* Put the wireless link into its idle phase. */
static IdleLinkResult set_idle_link_phase(void) {
    call_rfu_setLinkPhase_rfu_setIdleLinkPhase(LINK_PHASE_IDLE);
    return (IdleLinkResult){1, false};
}

Next rfu_setIdleLinkPhase(void) {
    IdleLinkResult result = set_idle_link_phase();
    R0 = result.status;
    R1 = result.busy;
    RETURN_TO_CALLER();
}

/* ── dispatch_803C702 ── */
/* Run the handler for the object's current state (byte +2), picked from the
 * two-entry table at off_803C718. */
enum { oS200BC50_State = 0x02 };

/* register form: calls a state handler through its code address.
 * The handler takes the object in r7, which is already in place. It is entered
 * with its own address in r0 and the table address in r1, as in the original.
 * C is clear on entry (the original's shift of the state byte clears it) and V
 * is unchanged; a handler that leaves them alone returns them that way.
 * r1-r3 and C/V are otherwise whatever the handler leaves. */
static u32 call_state_handler_dispatch_803C702(u32 handler, u32 table) {
    R0 = handler;
    R1 = table;
    if (OVERFLOW_FLAG()) {
        SET_FLAGS_ADD(0x7FFFFFFF, 1); /* C = 0, V = 1 */
    } else {
        SET_FLAGS_ADD(0, 0); /* C = 0, V = 0 */
    }
    GUEST_CALL_ADDR(handler);
    return R0;
}

static u32 run_link_state(Rec_run_link_state_self *self) {
    u32 state = self->unk_02;
    u32 handler = off_803C718[state];

    return call_state_handler_dispatch_803C702(handler, A_off_803C718);
}

/* dispatch_803C702(r7 = self) -> r0 = handler result, Z set if it is zero */
Next dispatch_803C702(void) {
    R0 = run_link_state(G(Rec_run_link_state_self, R7));
    RETURN_TO_CALLER();
}

/* ── rfu_setHalfwordA200AndStep1_803C720 ── */
/* layout as this function uses it (over the padding of S200BC50) */
typedef struct {
    u8 pad_00[2];
    u8 Step;
    u8 pad_03[7];
    u16 Timer;
} RfuTimerRecord;

enum { RFU_TIMER_START = 200, RFU_STEP_FIRST = 1 };

/* Start the timer and move to the first step. Always returns 0. */
u32 initialize_state(S200BC50 *state) {
    RfuTimerRecord *record = (RfuTimerRecord *)state;

    record->Timer = RFU_TIMER_START;
    record->Step = RFU_STEP_FIRST;
    return 0;
}

Next rfu_setHalfwordA200AndStep1_803C720(void) {
    R0 = initialize_state(G(S200BC50, R7));
    R1 = R0;
    RETURN_TO_CALLER();
}

/* ── rfu_countdownToLinkPhase9 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_countdownToLinkPhase9(u32 phase) {
    set_link_phase((u16)phase);
}

enum { LINK_PHASE_AFTER_COUNTDOWN = 9 };

/* RFU link work, layout as this function uses it: the countdown lies in a gap of S200BC50. */
typedef struct {
    u8 pad_00[0xA];
    u16 Countdown;
} RfuLinkCountdownRecord;

/* Tick the link countdown; when it expires, switch to link phase 9, clear the work's first byte
 * and report completion. The count before the tick is returned through previousCount. */
bool countdown_to_link_phase9(S200BC50 *link, u32 *previousCount) {
    RfuLinkCountdownRecord *work = (RfuLinkCountdownRecord *)link;
    u32 count = work->Countdown;
    *previousCount = count;
    work->Countdown = count - 1;

    if (count != 1) {
        return false;
    }

    call_rfu_setLinkPhase_rfu_countdownToLinkPhase9(LINK_PHASE_AFTER_COUNTDOWN);
    link->LinkStep = 0;
    return true;
}

Next rfu_countdownToLinkPhase9(void) {
    u32 previousCount;
    R0 = countdown_to_link_phase9(G(S200BC50, R7), &previousCount);
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── battle_initWaitTimer ── */
enum {
    LINK_PHASE_INIT_WAIT_TIMER = 0x32 /* wireless-link phase set when a wait on the timer starts */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase(u32 phase) {
    set_link_phase((u16)phase);
}

/* Always returns 1. */
u32 init_wait_timer(S200BC50 *self, u32 *status) {
    call_rfu_setLinkPhase(LINK_PHASE_INIT_WAIT_TIMER);

    /* Request a stop on the next dispatch. */
    self->LinkStep = 0;

    *status = 0;
    return 1;
}

Next battle_initWaitTimer(void) {
    u32 status;
    R0 = init_wait_timer(G(S200BC50, R7), &status);
    R1 = status;
    RETURN_TO_CALLER();
}

/* ── rfu_collectPeersAndSetTimer300_803C76C ── */
u32 rfu_or_flags(u32 mask);
u32 collect_active_peer_slots(void);
LookupCopyResult copy_lookup_entries_from_staging(u8 *name_dst, u8 *field_dst, u32 *lastCopyCount,
                                                  u32 *lastCopyCountMirror);

enum {
    RFU_FLAG_COLLECT_PEERS = 2,    /* bit set in the RFU flags word when the peers are collected */
    PEER_LOOKUP_TIMER_FRAMES = 300 /* timeout started after the lookup entries are filled */
};

typedef struct {
    u32 status;
    u32 result;
    u32 lastCopyCount;
    u32 lastCopyCountMirror;
} PeerLookupResult;

static PeerLookupResult refresh_peer_lookup(Rec_refresh_peer_lookup_self *self, u8 *name_staging, u8 *field_staging) {
    rfu_or_flags(RFU_FLAG_COLLECT_PEERS);

    /* The entry copy starts from what the peer collection leaves behind and may update both values. */
    u32 lastCopyCount = collect_active_peer_slots();
    u32 lastCopyCountMirror = A_dword_2010CC0;
    copy_lookup_entries_from_staging(name_staging, field_staging, &lastCopyCount, &lastCopyCountMirror);

    /* Reset the peer lookup state and start the timeout. */
    self->unk_03 = 0;
    self->unk_0A = PEER_LOOKUP_TIMER_FRAMES;

    return (PeerLookupResult){0, 0, lastCopyCount, lastCopyCountMirror};
}

Next rfu_collectPeersAndSetTimer300_803C76C(void) {
    PeerLookupResult result =
        refresh_peer_lookup(G(Rec_refresh_peer_lookup_self, R7), G(u8, A_unk_20098B0), G(u8, A_unk_2009750));
    R0 = result.status;
    R1 = result.result;
    R2 = result.lastCopyCount;
    R3 = result.lastCopyCountMirror;
    RETURN_TO_CALLER();
}

/* ── rfu_runLinkSubstepReturnZero_803C790 ── */
LinkStateComparison advance_link_state(Rec_advance_link_state_link *link);
LinkComparison maintain_link(Rec_advance_link_state_link *link);

/* Link steps, as byte offsets into the handler table. */
enum { LINK_STEP_ADVANCE = 0, LINK_STEP_MAINTAIN = 4 };

/* Run one wireless-link substep, chosen by the link state byte.
 * Returns the last comparison of the handler, whose carry and overflow the caller sees. */
static LinkStateComparison update_link_state_sub_803C790(Rec_update_link_state_sub_803C790_self *self) {
    Rec_advance_link_state_link *link = (Rec_advance_link_state_link *)self;
    LinkStateComparison comparison = {0, 0};

    switch (self->unk_03) {
    case LINK_STEP_ADVANCE:
        comparison = advance_link_state(link);
        break;
    case LINK_STEP_MAINTAIN: {
        LinkComparison maintained = maintain_link(link);
        comparison.lhs = maintained.lhs;
        comparison.rhs = maintained.rhs;
        break;
    }
    default:
        /* past the two-entry table: does not occur */
        break;
    }

    return comparison;
}

Next rfu_runLinkSubstepReturnZero_803C790(void) {
    u32 saved_r7 = R7;
    LinkStateComparison comparison = update_link_state_sub_803C790(G(Rec_update_link_state_sub_803C790_self, R7));
    R0 = 0;
    R1 = 0;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_advanceLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool poll_dismiss_with_state(u32 *stateAddress);
typedef struct {
    bool z;
    bool c;
    bool v;
} call_chatbox_pollDismiss_result;
/* generated wrapper: chatbox_pollDismiss calls its typed function poll_dismiss_with_state directly (C values, no guest registers) */
static inline call_chatbox_pollDismiss_result call_chatbox_pollDismiss(u32 *rfu_state) {
    bool result = poll_dismiss_with_state(rfu_state);
    return (call_chatbox_pollDismiss_result){result == 0, false, false};
}

PeerRefreshEnd refresh_peer_buffers(void);
typedef struct {
    bool c;
    bool v;
} call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState;
/* generated wrapper: rfu_refreshPeerBuffers calls its typed function refresh_peer_buffers directly (C values, no guest registers) */
static inline call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState call_rfu_refreshPeerBuffers_rfu_advanceLinkState(
    void) {
    PeerRefreshEnd result = refresh_peer_buffers();
    return (call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState){
        (u32)result.slot >= (u32)result.count,
        ((((u32)result.slot ^ (u32)result.count) & ((u32)result.slot ^ ((u32)result.slot - (u32)result.count))) >>
         31) != 0};
}

u32 get_rfu_link_state(Rec_advance_link_state_link *link, u32 *rfu_state);
u32 rfu_or_flags(u32 mask);

/* Only the sign bit set: an operand that makes the returned comparison signal signed overflow. */
#define S32_SIGN_BIT 0x80000000u

enum {
    RFU_LINK_CODE_NONE = 0xFF, /* no valid link state to advance from */
    LINK_STATE_STARTED = 4,
    LINK_START_TIMER_FRAMES = 180,
    RFU_SHARED_FLAG_LINK_STARTED = 0x40
};

/* Advance the wireless link once a valid link code is reported. Returns the operands of the
 * comparison that gives the final carry and overflow; rfu_state gets the address of the
 * link state that the last status routine worked on. */
static LinkStateComparison run_link_state_step(Rec_advance_link_state_link *link, u32 *rfu_state) {
    call_chatbox_pollDismiss_result dismiss = call_chatbox_pollDismiss(rfu_state);
    bool carry = dismiss.c;
    bool overflow = dismiss.v;

    if (!dismiss.z) {
        call_rfu_refreshPeerBuffers_result_rfu_advanceLinkState refresh =
            call_rfu_refreshPeerBuffers_rfu_advanceLinkState();
        carry = refresh.c;
        overflow = refresh.v;
    }

    if (!byte_2010288) {
        /* The link gate test preserves carry and overflow from the last call. */
        if (overflow) {
            if (carry) {
                return (LinkStateComparison){S32_SIGN_BIT, 1};
            }
            return (LinkStateComparison){0, S32_SIGN_BIT};
        }
        return (LinkStateComparison){0, carry ? 0u : 1u};
    }

    u32 queried_state = 0;
    u32 link_code = get_rfu_link_state(link, &queried_state);
    *rfu_state = queried_state;
    if (link_code != RFU_LINK_CODE_NONE) {
        /* Enter the started link state and run its timer. */
        link->unk_03 = LINK_STATE_STARTED;
        link->unk_0A = LINK_START_TIMER_FRAMES;
        rfu_or_flags(RFU_SHARED_FLAG_LINK_STARTED);
        *rfu_state = A_eS200BC50;
    }

    return (LinkStateComparison){link_code, RFU_LINK_CODE_NONE};
}

LinkStateComparison advance_link_state(Rec_advance_link_state_link *link) {
    u32 unused_rfu_state = 0;
    return run_link_state_step(link, &unused_rfu_state);
}

Next rfu_advanceLinkState(void) {
    LinkStateComparison comparison = run_link_state_step(G(Rec_advance_link_state_link, R7), &R3);
    RETURN_TO_CALLER();
}

/* ── rfu_maintainLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3, r4;
} call_rfu_getLinkState_result_rfu_maintainLink;
/* register form: generated wrapper: rfu_getLinkState has no typed C interface yet */
static inline call_rfu_getLinkState_result_rfu_maintainLink call_rfu_getLinkState_rfu_maintainLink(u32 r7) {
    R7 = r7;
    GUEST_CALL(rfu_getLinkState);
    return (call_rfu_getLinkState_result_rfu_maintainLink){R0, R1, R3, R4};
}

typedef struct {
    u32 r0, r2, r3, r4, r5, r6, r7;
} call_rfu_findMatchingPeerSlot_result;
/* register form: generated wrapper: rfu_findMatchingPeerSlot has no typed C interface yet */
static inline call_rfu_findMatchingPeerSlot_result call_rfu_findMatchingPeerSlot(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_findMatchingPeerSlot);
    return (call_rfu_findMatchingPeerSlot_result){R0, R2, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r1, r3;
    bool z, n;
} call_rfu_orFlags_result_rfu_maintainLink;
/* register form: generated wrapper: rfu_orFlags has no typed C interface yet */
static inline call_rfu_orFlags_result_rfu_maintainLink call_rfu_orFlags_rfu_maintainLink(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_orFlags);
    return (call_rfu_orFlags_result_rfu_maintainLink){R1, R3, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r2;
    bool c, v;
} call_rfu_setStateEnded_result_rfu_maintainLink;
/* register form: generated wrapper: rfu_setStateEnded has no typed C interface yet */
static inline call_rfu_setStateEnded_result_rfu_maintainLink call_rfu_setStateEnded_rfu_maintainLink(void) {
    GUEST_CALL(rfu_setStateEnded);
    return (call_rfu_setStateEnded_result_rfu_maintainLink){R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2;
    bool c, v;
} call_sub_8146888_result;
/* register form: generated wrapper: rfu_trySetByte20103E4_8146888 has no typed C interface yet */
static inline call_sub_8146888_result call_sub_8146888(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_trySetByte20103E4_8146888);
    return (call_sub_8146888_result){R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    bool c, v;
} call_rfu_setLinkCommand_result_rfu_maintainLink;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_maintainLink call_rfu_setLinkCommand_rfu_maintainLink(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_maintainLink){CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3;
} call_mem_fillZeroSharedStateBlock_8146CFC_result_rfu_maintainLink;
/* register form: generated wrapper: mem_fillZeroSharedStateBlock_8146CFC has no typed C interface yet */
static inline call_mem_fillZeroSharedStateBlock_8146CFC_result_rfu_maintainLink
call_mem_fillZeroSharedStateBlock_8146CFC_rfu_maintainLink(void) {
    GUEST_CALL(mem_fillZeroSharedStateBlock_8146CFC);
    return (call_mem_fillZeroSharedStateBlock_8146CFC_result_rfu_maintainLink){R2, R3};
}

void clear_link_packet_queue(void);
typedef struct {
    bool c;
    bool v;
} call_rfu_clearLinkPacketQueue_result;
/* generated wrapper: rfu_clearLinkPacketQueue calls its typed function clear_link_packet_queue directly (C values, no guest registers) */
static inline call_rfu_clearLinkPacketQueue_result call_rfu_clearLinkPacketQueue(void) {
    clear_link_packet_queue();
    return (call_rfu_clearLinkPacketQueue_result){false, false};
}

/* Reproduce the carry and overflow left by a link operation. */
static LinkComparison link_operation_flags(bool carry, bool overflow) {
    if (overflow) {
        if (carry) {
            return (LinkComparison){0x80000000u, 1};
        }
        return (LinkComparison){0, 0x80000000u};
    }
    return (LinkComparison){carry ? 1u : 0u, 1};
}

LinkComparison maintain_link(Rec_advance_link_state_link *link) {
    u32 state = call_rfu_getLinkState_rfu_maintainLink((u32)(uintptr_t)link).r0;

    if (state == 0xFF) {
        return (LinkComparison){state, 0xFF};
    }

    if (state != 0xFE) {
        u32 slot = call_rfu_findMatchingPeerSlot(state).r0;

        if (slot != 4) {
            call_sub_8146888_result peer = call_sub_8146888(slot);
            if (peer.r0 != 0) {
                return link_operation_flags(peer.c, peer.v);
            }

            /* Reset the link command and discard pending packets. */
            call_rfu_setLinkCommand_rfu_maintainLink(0);
            link->unk_03 = 0;
            call_mem_fillZeroSharedStateBlock_8146CFC_rfu_maintainLink();
            call_rfu_clearLinkPacketQueue_result cleared = call_rfu_clearLinkPacketQueue();
            return link_operation_flags(cleared.c, cleared.v);
        }
    }

    /* Count down the timeout while no matching peer is available. */
    call_rfu_orFlags_rfu_maintainLink(0x40);
    u32 timeout = link->unk_0A;
    link->unk_0A = timeout - 1;
    if (timeout != 1) {
        return (LinkComparison){timeout, 1};
    }

    /* The peer timed out. End the link and signal the disconnect. */
    call_rfu_setStateEnded_result_rfu_maintainLink ended = call_rfu_setStateEnded_rfu_maintainLink();
    call_rfu_orFlags_rfu_maintainLink(8);
    call_rfu_orFlags_rfu_maintainLink(0x80);
    return link_operation_flags(ended.c, ended.v);
}

Next rfu_maintainLink(void) {
    LinkComparison result = maintain_link(G(Rec_advance_link_state_link, R7));
    RETURN_TO_CALLER();
}

/* ── rfu_linkHandlerReturnOne_803C83A ── */
typedef struct {
    u32 value;
    bool flag;
} Sub803C83AResult;

static Sub803C83AResult get_default_result(void) {
    return (Sub803C83AResult){1, false};
}

Next rfu_linkHandlerReturnOne_803C83A(void) {
    Sub803C83AResult result = get_default_result();
    R0 = result.value;
    R1 = result.flag;
    RETURN_TO_CALLER();
}

/* ── rfu_linkStepReturnZero_803C842 ── */
typedef struct {
    u32 value;
    bool success;
} Sub803C842Result;

static Sub803C842Result get_empty_result(void) {
    return (Sub803C842Result){0, false};
}

Next rfu_linkStepReturnZero_803C842(void) {
    Sub803C842Result result = get_empty_result();
    R0 = result.value;
    R1 = result.success;
    RETURN_TO_CALLER();
}

/* ── rfu_stepSampleSlotLinkState_803C84A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_slot_link_state(void);
/* generated wrapper: rfu_getSlotLinkState calls its typed function get_slot_link_state directly (C values, no guest registers) */
static inline u32 call_rfu_getSlotLinkState(void) {
    return get_slot_link_state();
}

u16 rfu_connected_player_count(void);
/* generated wrapper: rfu_getConnectedPlayerCount calls its typed function rfu_connected_player_count directly (C values, no guest registers) */
static inline void call_rfu_getConnectedPlayerCount_rfu_stepSampleSlotLinkState_803C84A(void) {
    rfu_connected_player_count();
}

/* Sample the RFU slot state and connected player count. */
static void sample_slot_link_state(void) {
    call_rfu_getSlotLinkState();
    call_rfu_getConnectedPlayerCount_rfu_stepSampleSlotLinkState_803C84A();
}

Next rfu_stepSampleSlotLinkState_803C84A(void) {
    sample_slot_link_state();
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_setFlag2 ── */
u32 rfu_or_flags(u32 mask);

enum {
    RFU_FLAG_SET_BY_SET_FLAG2 = 2 /* bit 1 of the RFU shared state's flags word */
};

/* Set RFU flag 2 and clear both return values. */
static u32 set_rfu_flag2(void) {
    rfu_or_flags(RFU_FLAG_SET_BY_SET_FLAG2);
    return 0;
}

Next rfu_setFlag2(void) {
    R0 = set_rfu_flag2();
    R1 = R0;
    R3 = A_eS200BC50; /* address of the RFU shared state */
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkState ── */
/* rfu_stepLinkState: 0803C86A-0803C888 THUMB, bn6f asm03_1_1.s:8413 */

void step_link_setup_state(Rec_poll_link_state_link *linkState);
void update_link_manager(void);
void rfu_link_dispatch_with_command_left(u32 *command_left, u32 *e_s200_bc50_address, u32 *previous_command);

/* Link state steps: byte offsets into the handler table off_803C87C. */
enum { LINK_STEP_SETUP = 0, LINK_STEP_MANAGER = 4, LINK_STEP_DISPATCH = 8 };

/* Run the handler for the current link state.
 * command_left is set from the last rfu_link_dispatch call; it stays as it is when there is none.
 * e_s200_bc50_address_value is set from the last rfu_link_dispatch_with_command_left call; it stays as it is when there is none.
 * previous_command_value is set from the last rfu_link_dispatch_with_command_left call; it stays as it is when there is none. */
static void step_link_state_rfu_stepLinkState(const Rec_step_link_state_rfu_stepLinkState_link_state *link_state,
                                              Rec_poll_link_state_link *setup_link, u32 *command_left,
                                              u32 *e_s200_bc50_address_value, u32 *previous_command_value) {
    switch (link_state->unk_03) {
    case LINK_STEP_SETUP:
        step_link_setup_state(setup_link);
        break;
    case LINK_STEP_MANAGER:
        update_link_manager();
        break;
    case LINK_STEP_DISPATCH:
        u32 e_s200_bc50_address = 0;
        u32 previous_command = 0;
        rfu_link_dispatch_with_command_left(command_left, e_s200_bc50_address_value, previous_command_value);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* Inputs: r7 = link state pointer. Outputs: what the handler leaves,
 * lr restored to the caller's return address. */
Next rfu_stepLinkState(void) {
    u32 return_address = LR;
    step_link_state_rfu_stepLinkState(G(Rec_step_link_state_rfu_stepLinkState_link_state, R7),
                                      G(Rec_poll_link_state_link, R7), &R0, &R1, &R2);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkSetupState_803C888 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10;
    bool c, v;
} call_sub_8146D40_result;
/* register form: generated wrapper: rfu_setSlotRecvBuffers_8146D40 has no typed C interface yet */
static inline call_sub_8146D40_result call_sub_8146D40(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setSlotRecvBuffers_8146D40);
    return (call_sub_8146D40_result){R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: rfu_orFlags has no typed C interface yet */
static inline void call_rfu_orFlags_rfu_stepLinkSetupState_803C888(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_orFlags);
}

typedef struct {
    u32 r3;
} call_clearStatusBits_result_rfu_stepLinkSetupState_803C888;
/* register form: generated wrapper: clearStatusBits has no typed C interface yet */
static inline call_clearStatusBits_result_rfu_stepLinkSetupState_803C888
call_clearStatusBits_rfu_stepLinkSetupState_803C888(u32 r0) {
    R0 = r0;
    GUEST_CALL(clearStatusBits);
    return (call_clearStatusBits_result_rfu_stepLinkSetupState_803C888){R3};
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_rfu_pollLinkState_result_rfu_stepLinkSetupState_803C888;
/* register form: generated wrapper: rfu_pollLinkState has no typed C interface yet */
static inline call_rfu_pollLinkState_result_rfu_stepLinkSetupState_803C888
call_rfu_pollLinkState_rfu_stepLinkSetupState_803C888(u32 r7) {
    R7 = r7;
    GUEST_CALL(rfu_pollLinkState);
    return (call_rfu_pollLinkState_result_rfu_stepLinkSetupState_803C888){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

void step_link_setup_state(Rec_poll_link_state_link *linkState) {
    /* Prepare the link setup request. */
    dword_200AF94 = 4;
    dword_200AF8C = G(u8, A_unk_200FE70);

    if (call_sub_8146D40(A_byte_200AF80).r0 == 0) {
        /* Setup succeeded. Advance to link state 4. */
        call_rfu_orFlags_rfu_stepLinkSetupState_803C888(0x40);
        call_clearStatusBits_rfu_stepLinkSetupState_803C888(2);
        linkState->unk_03 = 4;
    }

    /* Poll on both paths, leaving its results and flags intact. */
    call_rfu_pollLinkState_rfu_stepLinkSetupState_803C888((u32)(uintptr_t)linkState);
}

Next rfu_stepLinkSetupState_803C888(void) {
    step_link_setup_state(G(Rec_poll_link_state_link, R7));
    RETURN_TO_CALLER();
}

/* ── rfu_updateLinkManager ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager;
/* register form: generated wrapper: rfu_clearDisconnectedSlots has no typed C interface yet */
static inline call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager
call_rfu_clearDisconnectedSlots_rfu_updateLinkManager(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearDisconnectedSlots);
    return (call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager){R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

/* register form: generated wrapper: rfu_setLinkState has no typed C interface yet */
static inline void call_rfu_setLinkState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_setLinkState);
}

/* register form: generated wrapper: rfu_setLinkPhase has no typed C interface yet */
static inline void call_rfu_setLinkPhase_rfu_updateLinkManager(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkPhase);
}

typedef struct {
    u32 r2;
    bool c, v;
} call_rfu_setLinkCommand_result_rfu_updateLinkManager;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_updateLinkManager call_rfu_setLinkCommand_rfu_updateLinkManager(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_updateLinkManager){R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_rfu_pollLinkState_result_rfu_updateLinkManager;
/* register form: generated wrapper: rfu_pollLinkState has no typed C interface yet */
static inline call_rfu_pollLinkState_result_rfu_updateLinkManager call_rfu_pollLinkState_rfu_updateLinkManager(u32 r7) {
    R7 = r7;
    GUEST_CALL(rfu_pollLinkState);
    return (call_rfu_pollLinkState_result_rfu_updateLinkManager){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: rfu_pollLinkState can hand the incoming C/V flags back to the
 * caller, so they must be what the mode check left (no wrapper takes flags).
 * Also matches the flags of the original's `tst` when mode is 1 and the
 * watched byte is 0. */
static void leave_mode_check_flags(u32 mode) {
    SET_FLAGS_CMP(mode, 1);
}

/* Per-frame update of the RFU (wireless adapter) link manager at byte_200AF80:
 * drop disconnected slots, start the new link phase if one is pending, then poll.
 * r7 is handed through to the poll. The results and flags of the poll are what
 * the caller sees. */
void update_link_manager(void) {
    u32 manager = A_byte_200AF80;
    call_rfu_clearDisconnectedSlots_result_rfu_updateLinkManager cleared =
        call_rfu_clearDisconnectedSlots_rfu_updateLinkManager(manager);
    u32 mode = byte_200AF81;

    /* mode is 1 and the byte it watches (through the pointer) is set */
    if (mode == 1 && LD8((u32)(uintptr_t)dword_200AF8C) != 0) {
        call_rfu_setLinkState(manager, 1);
        call_rfu_setLinkPhase_rfu_updateLinkManager(0x22);
        call_rfu_setLinkCommand_rfu_updateLinkManager(0); /* its C/V go on into the poll */
    } else {
        leave_mode_check_flags(mode);
    }

    call_rfu_pollLinkState_rfu_updateLinkManager(cleared.r7);
}

/* rfu_updateLinkManager(r7) -> r0-r3 and flags as left by rfu_pollLinkState */
Next rfu_updateLinkManager(void) {
    update_link_manager();
    RETURN_TO_CALLER();
}

/* ── rfu_linkDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10;
} call_rfu_clearDisconnectedSlots_result;
/* register form: generated wrapper: rfu_clearDisconnectedSlots has no typed C interface yet */
static inline call_rfu_clearDisconnectedSlots_result call_rfu_clearDisconnectedSlots(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_clearDisconnectedSlots);
    return (call_rfu_clearDisconnectedSlots_result){R2, R3, R4, R5, R6, R7, R8, R9, R10};
}

LinkCommandChange end_rfu_link_state(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_linkDispatch(u32 *command_left, u32 *e_s200_bc50_address,
                                                           u32 *previous_command) {
    LinkCommandChange command_change = end_rfu_link_state();
    *previous_command = command_change.previous_command;
    *command_left = command_change.command_left;
    *e_s200_bc50_address = A_eS200BC50;
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_rfu_pollLinkState_result;
/* register form: generated wrapper: rfu_pollLinkState has no typed C interface yet */
static inline call_rfu_pollLinkState_result call_rfu_pollLinkState(u32 r7) {
    R7 = r7;
    GUEST_CALL(rfu_pollLinkState);
    return (call_rfu_pollLinkState_result){R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* byte_200AF80: wireless-adapter link state block */
#define RFU_LINK_STATE   A_byte_200AF80
#define RFU_LINK_MODE    byte_200AF81  /* +0x1 */
#define RFU_LINK_END_PTR dword_200AF8C /* +0xC: pointer to an "end requested" byte */

/* register form: the flags of the mode/end-byte tests are live into the next callee, which can
 * return without writing C/V, so they reach our caller; a typed wrapper cannot pass flags in. */
static void rfu_set_mode_test_flags(u32 mode) {
    SET_FLAGS_CMP(mode, 1);
}

/* register form: the end-byte test changes only N/Z (C/V stay from the mode compare) and is
 * likewise live into rfu_setStateEnded. */
static void rfu_set_end_test_flags(u32 end_requested) {
    SET_FLAGS_NZ(end_requested);
}

/* Per-update wireless link step: drop disconnected slots, then either mark the
 * state as ended (mode 1 with the end byte set) or poll the link.
 * r0-r3 and the flags are left as the last callee leaves them.
 * command_left is set from the last set_rfu_state_ended call; it stays as it is when there is none.
 * e_s200_bc50_address is set from the last end_rfu_link_state call; it stays as it is when there is none.
 * previous_command is set from the last end_rfu_link_state call; it stays as it is when there is none. */
void rfu_link_dispatch_with_command_left(u32 *command_left, u32 *e_s200_bc50_address, u32 *previous_command) {
    call_rfu_clearDisconnectedSlots_result slots = call_rfu_clearDisconnectedSlots(RFU_LINK_STATE);

    u32 mode = RFU_LINK_MODE;
    rfu_set_mode_test_flags(mode);

    if (mode == 1) {
        u32 end_requested = LD8(RFU_LINK_END_PTR);
        rfu_set_end_test_flags(end_requested);
        if (end_requested != 0) {
            call_rfu_setStateEnded_rfu_linkDispatch(command_left, e_s200_bc50_address, previous_command);
            return;
        }
    }

    call_rfu_pollLinkState(slots.r7);
}

/* The same for callers that do not need command_left. */
void rfu_link_dispatch(void) {
    u32 previous_command = 0;
    u32 e_s200_bc50_address = 0;
    u32 command_left = 0;
    rfu_link_dispatch_with_command_left(&command_left, &e_s200_bc50_address, &previous_command);
}

/* rfu_linkDispatch(r7) */
Next rfu_linkDispatch(void) {
    rfu_link_dispatch_with_command_left(&R0, &R1, &R2);
    RETURN_TO_CALLER();
}

/* ── rfu_pollLinkState ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
RfuStateBytes read_rfu_state_bytes(const RfuSavedRecord *saved);
void set_link_phase(u16 phase);

enum {
    POLL_LINK_OK = 0,
    POLL_LINK_ABORT = 2,   /* no link, or the link state changed */
    STATUS_LINK_UP = 0x04, /* RFU status flag: the link is established */
    LINK_PHASE_CONNECTED = 0x22,
    LINK_STEP_CONNECTED = 8 /* caller's state byte once the link is up */
};

/* A missing link or a change in link state aborts the poll.
 * Otherwise, advance the link phase once the link is up.
 * The values passed in are returned unchanged on paths that do not replace them. */
LinkPollResult poll_link_state(Rec_poll_link_state_link *link, const RfuSavedRecord *saved, u32 link_flag_address,
                               u32 status_state, bool carry, bool overflow) {
    LinkPollResult result = {POLL_LINK_ABORT, link_flag_address, status_state, carry, overflow};

    if (!byte_2010280) {
        return result;
    }

    RfuStateBytes state = read_rfu_state_bytes(saved);
    result.link_flag_address = A_byte_2010280;
    result.carry = state.current_state >= state.saved_state;
    result.overflow = false; /* comparing two bytes cannot overflow */
    if (state.current_state != state.saved_state) {
        return result;
    }

    u32 status_flags;
    if (test_rfu_status_flags(STATUS_LINK_UP, &status_flags, &result.status_state)) {
        set_link_phase(LINK_PHASE_CONNECTED);
        link->unk_03 = LINK_STEP_CONNECTED;
    }

    result.status = POLL_LINK_OK;
    return result;
}

Next rfu_pollLinkState(void) {
    LinkPollResult result = poll_link_state(G(Rec_poll_link_state_link, R7), G(RfuSavedRecord, A_dword_2010CC0), R2, R3,
                                            CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.status;
    R1 = 0;
    R2 = result.link_flag_address;
    R3 = result.status_state;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_finishLink ── */
void set_link_phase(u16 phase);
/* generated wrapper: rfu_setLinkPhase calls its typed function set_link_phase directly (C values, no guest registers) */
static inline void call_rfu_setLinkPhase_rfu_finishLink(u32 phase) {
    set_link_phase((u16)phase);
}

void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_finishLink(void) {
    set_rfu_state_ended();
}

CurSubsystemResult check_cur_subsystem_in_use(void);
LinkCommandChange set_link_command(u32 command);

enum {
    LINK_PHASE_AFTER_FINISH = 1,         /* link phase entered when no subsystem is in use */
    LINK_COMMAND_NONE_rfu_finishLink = 0 /* no link command pending */
};

typedef struct {
    u32 success;
    u32 status;
    u32 previous_command;
} FinishLinkResult;

/* Tear down the wireless link and drop any pending link command. */
static FinishLinkResult finish_link(void) {
    if (!check_cur_subsystem_in_use().is_in_use) {
        call_rfu_setLinkPhase_rfu_finishLink(LINK_PHASE_AFTER_FINISH);
    } else {
        call_rfu_setStateEnded_rfu_finishLink();
    }

    /* Clear the pending link command. */
    LinkCommandChange change = set_link_command(LINK_COMMAND_NONE_rfu_finishLink);
    return (FinishLinkResult){1, 0, change.previous_command};
}

Next rfu_finishLink(void) {
    FinishLinkResult result = finish_link();
    R0 = result.success;
    R1 = result.status;
    R2 = result.previous_command;
    /* c and v come from the link command change: new command compared with the previous one */
    RETURN_TO_CALLER();
}

/* ── rfu_checkAllPlayersConnected_803C97C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_slot_player_count(u32 slot_index);
/* generated wrapper: rfu_getSlotPlayerCount calls its typed function get_slot_player_count directly (C values, no guest registers) */
static inline u32 call_rfu_getSlotPlayerCount(u32 slot_index) {
    return get_slot_player_count(slot_index);
}

u16 rfu_connected_player_count(void);
/* generated wrapper: rfu_getConnectedPlayerCount calls its typed function rfu_connected_player_count directly (C values, no guest registers) */
static inline u32 call_rfu_getConnectedPlayerCount(void) {
    return rfu_connected_player_count();
}

LinkCommandChange end_rfu_link_state(void);

enum { CONNECTION_WAITING = 0, CONNECTION_COMPLETE = 2, SIGN_BIT_SHIFT = 31 };

typedef struct {
    u32 status;
    bool stateEnded;
    bool carry;    /* from the player count compare; false once the state is ended */
    bool overflow; /* from the player count compare; false once the state is ended */
} RfuConnectionResult;

/* End the RFU state once the connected player count reaches the slot's player count.
 * previous_command is set from the last set_rfu_state_ended call; it stays as it is when there is none. */
static RfuConnectionResult check_all_players_connected(u32 *previous_command) {
    u8 slot = byte_200AF84;
    u32 slotPlayers = call_rfu_getSlotPlayerCount(slot);
    u32 connectedPlayers = call_rfu_getConnectedPlayerCount();

    if ((s32)slotPlayers < (s32)connectedPlayers) {
        u32 difference = slotPlayers - connectedPlayers;
        bool carry = slotPlayers >= connectedPlayers;
        bool overflow = (((slotPlayers ^ connectedPlayers) & (slotPlayers ^ difference)) >> SIGN_BIT_SHIFT) != 0;

        return (RfuConnectionResult){CONNECTION_WAITING, false, carry, overflow};
    }

    *previous_command = end_rfu_link_state().previous_command;
    return (RfuConnectionResult){CONNECTION_COMPLETE, true, false, false};
}

Next rfu_checkAllPlayersConnected_803C97C(void) {
    u32 caller_lr = LR;
    RfuConnectionResult result = check_all_players_connected(&R2);
    R0 = result.status;
    R1 = 0;
    /* When the state was ended, carry and overflow stay as that call left them. */
    cpu.c = result.carry | (result.stateEnded & CARRY_FLAG());
    cpu.v = result.overflow | (result.stateEnded & OVERFLOW_FLAG());
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── rfu_endLinkSessionStep_803C9A4 ── */
void set_rfu_state_ended(void);
LinkCommandChange set_link_command(u32 command);

enum { LINK_COMMAND_NONE_rfu_endLinkSessionStep_803C9A4 = 0 };

typedef struct {
    u32 complete;
    u32 status;
    u32 previous_command;
} EndLinkSessionResult;

/* Mark the link session as ended and clear the pending command. */
static EndLinkSessionResult end_link_session_step(void) {
    set_rfu_state_ended();
    LinkCommandChange change = set_link_command(LINK_COMMAND_NONE_rfu_endLinkSessionStep_803C9A4);
    return (EndLinkSessionResult){1, 0, change.previous_command};
}

Next rfu_endLinkSessionStep_803C9A4(void) {
    EndLinkSessionResult result = end_link_session_step();
    R0 = result.complete;
    R1 = result.status;
    R2 = result.previous_command;
    RETURN_TO_CALLER();
}

/* ── rfu_returnZeroPair_803C9B6 ── */
typedef struct {
    u32 value;
    bool active;
} StatusResult;

/* This stub always reports an inactive state. */
static StatusResult get_inactive_status(void) {
    return (StatusResult){0, false};
}

Next rfu_returnZeroPair_803C9B6(void) {
    StatusResult result = get_inactive_status();
    R0 = result.value;
    R1 = result.active;
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchLinkSubstep_803C9BE ── */
SetupRfuTransferResult setup_rfu_transfer(Rec_setup_rfu_transfer_state *state, bool carry, bool overflow);
CmpOperands_sub_8146C20 update_state_flag(u32 step_context, u32 step_extra, u32 step_buffer);

/* Link substeps, as byte offsets into the handler table. */
enum { SUBSTEP_INIT_BLOCK = 0, SUBSTEP_RUN_LINK_STEP = 4 };

/* Run the current link substep. Only the block init step produces a transfer status; the other
 * step leaves *transfer_status to whatever it did itself. */
static void update_state(Rec_update_state_self *self, u32 step_extra, u32 step_buffer, bool carry, bool overflow,
                         u32 *transfer_status) {
    switch (self->unk_03) {
    case SUBSTEP_INIT_BLOCK: {
        SetupRfuTransferResult result = setup_rfu_transfer((Rec_setup_rfu_transfer_state *)self, carry, overflow);
        *transfer_status = result.status_state;
        break;
    }
    case SUBSTEP_RUN_LINK_STEP:
        update_state_flag((uintptr_t)self, step_extra, step_buffer);
        break;
    default:
        break; /* past the two-entry table: out of domain */
    }
}

Next rfu_dispatchLinkSubstep_803C9BE(void) {
    update_state(G(Rec_update_state_self, R7), R8, R9, CARRY_FLAG(), OVERFLOW_FLAG(), &R3);
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_linkStepInitBlock_803C9DC ── */

u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
void zero_fill_by_word(u32 dest, u32 size);
u8 claim_flag(void);

enum {
    INIT_BLOCK_STATUS_FLAG = 8, /* status flag that lets the init block be set up */
    INIT_BLOCK_SIZE = 0x10,
    INIT_BLOCK_HEADER = 1,        /* first byte of the init block */
    INIT_BLOCK_TRANSFER_MODE = 4, /* stored next to the block's address */
    STATE_AFTER_INIT_BLOCK = 4
};

/* Set up the RFU transfer buffer once the init block status flag is set.
 * The carry and overflow passed in are returned unchanged while the flag is clear. */
SetupRfuTransferResult setup_rfu_transfer(Rec_setup_rfu_transfer_state *state, bool carry, bool overflow) {
    SetupRfuTransferResult result;
    u32 status;

    result.carry = carry;
    result.overflow = overflow;
    if (test_rfu_status_flags(INIT_BLOCK_STATUS_FLAG, &status, &result.status_state) == 0) {
        return result;
    }

    zero_fill_by_word(A_byte_2010144, INIT_BLOCK_SIZE);
    byte_2010144 = INIT_BLOCK_HEADER;

    byte_200AF90 = INIT_BLOCK_TRANSFER_MODE;
    dword_200AF88 = A_byte_2010144;
    claim_flag();
    /* the claim ends in a compare of the old flag byte with 0: no borrow, no overflow */
    result.carry = true;
    result.overflow = false;

    state->unk_03 = STATE_AFTER_INIT_BLOCK;
    return result;
}

Next rfu_linkStepInitBlock_803C9DC(void) {
    SetupRfuTransferResult result =
        setup_rfu_transfer(G(Rec_setup_rfu_transfer_state, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    R3 = result.status_state;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_runLinkStepAndSetByte5IfByte2Clear_803CA10 ── */
CmpOperands_sub_8146C20 link_state_step_sub_8146C20(Rec_copy_words_from_request_request *state_addr, u32 r7, u32 r8,
                                                    u32 r9);

/* RFU link work block, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 unk_02;
    u8 pad_03[2];
    u8 unk_05;
} RfuLinkStatusRecord;

/* Run one send-state step on the RFU link work block, then set the block's byte +5 if its byte +2 is
 * zero. */
CmpOperands_sub_8146C20 update_state_flag(u32 step_context, u32 step_extra, u32 step_buffer) {
    CmpOperands_sub_8146C20 step_flags = link_state_step_sub_8146C20(
        (Rec_copy_words_from_request_request *)&byte_200AF80, step_context, step_extra, step_buffer);
    RfuLinkStatusRecord *work = (RfuLinkStatusRecord *)&byte_200AF80;

    if (work->unk_02 == 0) {
        work->unk_05 = 1;
    }

    return step_flags;
}

Next rfu_runLinkStepAndSetByte5IfByte2Clear_803CA10(void) {
    CmpOperands_sub_8146C20 flags = update_state_flag(R7, R8, R9);
    RETURN_TO_CALLER();
}

/* ── rfu_stateStep ── */
LinkCommandChange end_rfu_link_state(void);
u32 rfu_or_flags(u32 mask);
void reset_link_state_sub_803CA64(Rec_reset_link_state_sub_803CA64_state *state, u32 linkArg8, u32 linkArg9);
CmpOperands_sub_8146C20 step_and_end_link(u32 arg7, u32 arg8, u32 arg9, u32 *shared_state_addr, u32 *previous_command);

enum {
    RFU_FLAG_STATE_ENDED = 8,
    /* handler selectors: byte offsets into the handler table */
    RFU_STATE_RESET_LINK = 0,
    RFU_STATE_END_CONNECTION = 4
};

/* Per-frame step of the wireless link: if the status byte is set, end the RFU state and raise its flag
 * (also reporting the address of the RFU flags block); otherwise run the handler the link state selects.
 * previous_command is set from the last set_rfu_state_ended call; it stays as it is when there is none. */
static void step_rfu_state(const Rec_step_rfu_state_self *self, Rec_reset_link_state_sub_803CA64_state *resetState,
                           u32 linkStateAddress, u32 linkArg8, u32 linkArg9, u32 *flagsBlockAddress,
                           u32 *previous_command) {
    if (byte_200AF85) {
        LinkCommandChange command_change = end_rfu_link_state();
        *previous_command = command_change.previous_command;
        rfu_or_flags(RFU_FLAG_STATE_ENDED);
        *flagsBlockAddress = A_eS200BC50;
    } else {
        /* The state stores a byte offset into the handler table. */
        switch (self->unk_03) {
        case RFU_STATE_RESET_LINK:
            reset_link_state_sub_803CA64(resetState, linkArg8, linkArg9);
            break;
        case RFU_STATE_END_CONNECTION:
            step_and_end_link(linkStateAddress, linkArg8, linkArg9, flagsBlockAddress, previous_command);
            break;
        default: /* past the table: out of domain */
            break;
        }
    }
}

Next rfu_stateStep(void) {
    step_rfu_state(G(Rec_step_rfu_state_self, R7), G(Rec_reset_link_state_sub_803CA64_state, R7), R7, R8, R9, &R3, &R2);
    R0 = 0;
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_initLinkBufferAndSetState4_803CA64 ── */
void zero_fill_by_word(u32 dest, u32 size);
u8 claim_flag(void);
void end_link_connection(u32 arg7, u32 arg8, u32 arg9);

enum {
    LINK_DATA_SIZE = 0x10,
    LINK_BLOCK_STATE_STARTED = 4, /* state stored in the link block once the buffer is registered */
    CALLER_STATE_STARTED = 4      /* next state of the caller's object */
};

void reset_link_state_sub_803CA64(Rec_reset_link_state_sub_803CA64_state *state, u32 linkArg8, u32 linkArg9) {
    const u32 linkData = A_byte_2010144;

    /* Initialize the link data and register it with the link manager. */
    zero_fill_by_word(linkData, LINK_DATA_SIZE);
    byte_2010144 = 1;
    byte_200AF90 = LINK_BLOCK_STATE_STARTED;
    dword_200AF88 = linkData;

    if (claim_flag() != 0) {
        end_link_connection((uintptr_t)state, linkArg8, linkArg9);
    }

    state->unk_03 = CALLER_STATE_STARTED;
}

Next rfu_initLinkBufferAndSetState4_803CA64(void) {
    reset_link_state_sub_803CA64(G(Rec_reset_link_state_sub_803CA64_state, R7), R8, R9);
    RETURN_TO_CALLER();
}

/* ── rfu_endLinkConnection ── */
CmpOperands_sub_8146C20 link_state_step_sub_8146C20(Rec_copy_words_from_request_request *state_addr, u32 r7, u32 r8,
                                                    u32 r9);
LinkCommandChange end_rfu_link_state(void);
u32 rfu_or_flags(u32 mask);

enum { RFU_FLAG_LINK_ENDED = 0x08 };

/* Step the link state machine, then mark the link as ended once the RFU status byte is clear.
 * Returns the operands of the state step's last compare. When the link is ended, the address of
 * the RFU shared state (whose flags were updated) is stored in *shared_state_addr.
 * previous_command is set from the last set_rfu_state_ended call; it stays as it is when there is none. */
CmpOperands_sub_8146C20 step_and_end_link(u32 arg7, u32 arg8, u32 arg9, u32 *shared_state_addr, u32 *previous_command) {
    CmpOperands_sub_8146C20 compare =
        link_state_step_sub_8146C20((Rec_copy_words_from_request_request *)&byte_200AF80, arg7, arg8, arg9);

    if (byte_200AF82 == 0) {
        *previous_command = end_rfu_link_state().previous_command;
        rfu_or_flags(RFU_FLAG_LINK_ENDED);
        *shared_state_addr = A_eS200BC50;
    }
    return compare;
}

/* Mark the link as ended once the RFU status byte clears. */
void end_link_connection(u32 arg7, u32 arg8, u32 arg9) {
    u32 previous_command = 0;
    u32 unused_shared_state_addr;

    step_and_end_link(arg7, arg8, arg9, &unused_shared_state_addr, &previous_command);
}

Next rfu_endLinkConnection(void) {
    CmpOperands_sub_8146C20 compare = step_and_end_link(R7, R8, R9, &R3, &R2);
    RETURN_TO_CALLER();
}

/* ── ow_syncJackInPairTableFromOverworld ── */
u8 *table_entry_address_sub_81466E4(u32 index);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_ow_syncJackInPairTableFromOverworld(void) {
    return read_jack_in_flag();
}

u8 *ow_entry_address(u32 index);
/* generated wrapper: ow_getOverworldEntry calls its typed function ow_entry_address directly (C values, no guest registers) */
static inline u8 *call_ow_getOverworldEntry(u32 index) {
    return ow_entry_address(index);
}

void store_indexed_pair(u32 slot, u8 *value_a, u8 *value_b);
/* generated wrapper: storeIndexedPair calls its typed function store_indexed_pair directly (C values, no guest registers) */
static inline void call_storeIndexedPair(u32 slot, u8 *value_a, u8 *value_b) {
    store_indexed_pair(slot, value_a, value_b);
}

/* While the jack-in flag is set, fill each pair-table slot with the addresses of its
 * jack-in table entry and its overworld entry. Returns whether the flag was set. */
bool sync_jack_in_pair_table(void) {
    u32 count = call_ow_checkJackInFlag_ow_syncJackInPairTableFromOverworld();

    for (u32 index = 0; index < count; ++index) {
        u8 *jack_in_entry = table_entry_address_sub_81466E4(index);
        u8 *overworld_entry = call_ow_getOverworldEntry(index);
        call_storeIndexedPair(index, jack_in_entry, overworld_entry);
    }

    return count != 0;
}

Next ow_syncJackInPairTableFromOverworld(void) {
    u32 saved_r2 = R2, saved_r3 = R3;
    bool synced = sync_jack_in_pair_table();
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── get_globalState ── */
/* The eS200BC50 structure, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 GlobalState;
} GlobalStateRecord;

/* Read the global state and return the address of its containing structure. */
u32 get_global_state(u32 *state_base) {
    *state_base = A_eS200BC50;
    return ((GlobalStateRecord *)&eS200BC50)->GlobalState;
}

Next get_globalState(void) {
    u32 state_base;
    R0 = get_global_state(&state_base);
    RETURN_TO_CALLER();
}

/* ── rfu_orFlags ── */
/* RFU/wireless shared state, layout as this function uses it (the header struct has padding here). */
typedef struct {
    u8 pad_00[0xC];
    u32 Flags;
} RfuStateFlags;

/* Set the requested RFU flags without clearing existing ones; returns the new flags. */
u32 rfu_or_flags(u32 mask) {
    RfuStateFlags *state = (RfuStateFlags *)&eS200BC50;

    return state->Flags |= mask;
}

Next rfu_orFlags(void) {
    rfu_or_flags(R0);
    R3 = A_eS200BC50;
    RETURN_TO_CALLER();
}

/* ── clearStatusBits ── */
/* The status flag block, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u32 StatusFlags;
} StatusFlagsRecord;

/* Clear the selected status bits and return the remaining flags.
 * Also hands back the address of the status block. */
u32 clear_status_bits(u32 mask, u32 *statusBase) {
    StatusFlagsRecord *status = (StatusFlagsRecord *)&eS200BC50;
    *statusBase = A_eS200BC50;
    u32 flags = status->StatusFlags & ~mask;
    status->StatusFlags = flags;
    return flags;
}

Next clearStatusBits(void) {
    u32 statusBase;
    clear_status_bits(R0, &statusBase);
    R3 = statusBase;
    RETURN_TO_CALLER();
}

/* ── rfu_testStatusFlags ── */
/* Layout of eS200BC50 as this function uses it: the header struct has only padding over the status word. */
typedef struct {
    u8 unk_00;
    u8 pad_01[0xB];
    u32 StatusFlags;
} RfuStatusRecord;

/* Test the requested RFU status flags: returns the matching bits, and hands back the full
 * status word and the address of the RFU state it was read from. */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state) {
    const RfuStatusRecord *record = (const RfuStatusRecord *)&eS200BC50;

    *state = A_eS200BC50;
    *status = record->StatusFlags;
    return *status & mask;
}

Next rfu_testStatusFlags(void) {
    u32 status, state;
    u32 matched = test_rfu_status_flags(R0, &status, &state);
    R3 = state;
    SET_FLAGS_NZ(matched);
    RETURN_TO_CALLER();
}

/* ── rfu_getLinkState ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);

enum {
    RFU_STATUS_OVERRIDE_FLAG = 8,    /* when set, it takes priority over the stored state */
    RFU_STATUS_STATE_VALID_FLAG = 4, /* when set, the stored state byte is reported */
    LINK_STATE_OVERRIDDEN = 0xFE,
    LINK_STATE_UNAVAILABLE = 0xFF
};

/* Report the wireless link state: a fixed code chosen by the RFU status flags,
 * or else the state byte stored in the link record. Also hands back the state
 * word of the last status flag test. */
u32 get_rfu_link_state(Rec_advance_link_state_link *link, u32 *rfu_state) {
    u32 status;

    if (test_rfu_status_flags(RFU_STATUS_OVERRIDE_FLAG, &status, rfu_state) != 0) {
        return LINK_STATE_OVERRIDDEN;
    }

    if (test_rfu_status_flags(RFU_STATUS_STATE_VALID_FLAG, &status, rfu_state) == 0) {
        return LINK_STATE_UNAVAILABLE;
    }

    return link->unk_06;
}

Next rfu_getLinkState(void) {
    u32 rfu_state;
    R0 = get_rfu_link_state(G(Rec_advance_link_state_link, R7), &rfu_state);
    R3 = rfu_state;
    RETURN_TO_CALLER();
}

/* ── chatbox_pollDismiss ── */
u32 clear_status_bits(u32 mask, u32 *statusBase);
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);
u32 rfu_or_flags(u32 mask);

/* Poll for the chatbox being dismissed with L or R. Returns true and sets the
 * dismiss status bit again when it is. stateAddress receives the address of the
 * link state that the last status routine worked on. */
bool poll_dismiss_with_state(u32 *stateAddress) {
    enum { DISMISS_FLAG = 0x200, SHOULDER_BUTTONS = 0x300 };

    u32 statusBase;
    clear_status_bits(DISMISS_FLAG, &statusBase);

    u32 status;
    if (test_rfu_status_flags(1, &status, stateAddress) == 0) {
        return false;
    }

    /* Request dismissal when either shoulder button is newly pressed. */
    Joypad *joypad = eToolkit.JoypadPtr;
    if (!(joypad->Pressed & SHOULDER_BUTTONS)) {
        return false;
    }

    rfu_or_flags(DISMISS_FLAG);
    *stateAddress = A_eS200BC50;
    return true;
}

bool poll_chatbox_dismiss(void) {
    u32 stateAddress;
    return poll_dismiss_with_state(&stateAddress);
}

Next chatbox_pollDismiss(void) {
    u32 stateAddress;
    R0 = poll_dismiss_with_state(&stateAddress);
    R3 = stateAddress;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_syncJackInPairTableIfByteIs7_803CB78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool sync_jack_in_pair_table(void);
typedef struct {
    bool c;
    bool v;
} call_ow_syncJackInPairTableFromOverworld_result;
/* generated wrapper: ow_syncJackInPairTableFromOverworld calls its typed function sync_jack_in_pair_table directly (C values, no guest registers) */
static inline call_ow_syncJackInPairTableFromOverworld_result call_ow_syncJackInPairTableFromOverworld(void) {
    bool result = sync_jack_in_pair_table();
    return (call_ow_syncJackInPairTableFromOverworld_result){
        (u32)((u32)result) >= (u32)1u,
        ((((u32)((u32)result) ^ (u32)1u) & ((u32)((u32)result) ^ ((u32)((u32)result) - (u32)1u))) >> 31) != 0};
}

enum {
    STAGE_SYNC_JACK_IN_PAIRS = 7, /* stage value at which the Jack-In pair table is synced */
};

/* The carry and overflow flags left for the caller. */

/* If the stage byte at eS200BC50 asks for it, sync the Jack-In pair table from
 * the overworld. The flags come from the sync when it runs, else from the
 * comparison of the stage. */
JackInSyncFlags sync_jack_in_pairs_if_stage_matches(void) {
    u8 stage = eS200BC50.LinkStep;
    JackInSyncFlags flags;

    if (stage == STAGE_SYNC_JACK_IN_PAIRS) {
        call_ow_syncJackInPairTableFromOverworld_result sync = call_ow_syncJackInPairTableFromOverworld();
        flags.carry = sync.c;
        flags.overflow = sync.v;
    } else {
        flags.carry = stage >= STAGE_SYNC_JACK_IN_PAIRS;
        flags.overflow = false; /* a byte minus a small stage number cannot overflow */
    }
    return flags;
}

/* ow_syncJackInPairTableIfByteIs7_803CB78(void) -> c, v */
Next ow_syncJackInPairTableIfByteIs7_803CB78(void) {
    JackInSyncFlags flags = sync_jack_in_pairs_if_stage_matches();

    cpu.c = flags.carry;
    cpu.v = flags.overflow;
    RETURN_TO_CALLER();
}

/* ── t1_setMainState1cWithArg ── */
enum {
    STATE_BLOCK_SIZE = 8,           /* bytes of state data cleared before the request */
    MAIN_STATE_DEFERRED_CALL = 0x1C /* main jumptable state that uses the saved argument */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_t1_setMainState1cWithArg(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Reset the state data, save the argument, and switch to the deferred-call main state.
 * Returns the new state and hands back the address of the main state index. */
u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr) {
    u8 *main_state_index;

    call_ZeroFillByWord_t1_setMainState1cWithArg(A_byte_2008978, STATE_BLOCK_SIZE);
    dword_200897C = argument;

    main_state_index = eToolkit.MainJumptableIndexPtr;
    *state_index_ptr = (uintptr_t)main_state_index;
    *main_state_index = MAIN_STATE_DEFERRED_CALL;
    return MAIN_STATE_DEFERRED_CALL;
}

Next t1_setMainState1cWithArg(void) {
    u32 state_index_ptr;
    set_main_state_1c_with_arg(R0, &state_index_ptr);
    RETURN_TO_CALLER();
}

/* ── cb_803CBA6 ── */

/* the handlers of off_803CBC0 (typed functions, called directly) */
void init_scene(u8 *scene_state);
void wait_fade_then_show_comm_error(u32 screen_address, u8 *screen_state);
void advance_chatbox_fade(u8 *state);
void screen_fade_blank_and_dispatch(Rec_screen_fade_blank_and_dispatch_state *state);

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
        screen_fade_blank_and_dispatch((Rec_screen_fade_blank_and_dispatch_state *)&byte_2008978);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3;
    bool z, n, c, v;
} call_IsScreenFadeActive_result_t1_screenFadeBlankAndDispatch;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_t1_screenFadeBlankAndDispatch
call_IsScreenFadeActive_t1_screenFadeBlankAndDispatch(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_t1_screenFadeBlankAndDispatch){
        R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r5;
    bool z, n;
} call_chatbox_8040818_result_t1_screenFadeBlankAndDispatch;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_t1_screenFadeBlankAndDispatch
call_chatbox_8040818_t1_screenFadeBlankAndDispatch(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_t1_screenFadeBlankAndDispatch){R2, R5, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r1;
} call_SetRenderInfoLCDControl_result_t1_screenFadeBlankAndDispatch;
/* register form: generated wrapper: SetRenderInfoLCDControl has no typed C interface yet */
static inline call_SetRenderInfoLCDControl_result_t1_screenFadeBlankAndDispatch
call_SetRenderInfoLCDControl_t1_screenFadeBlankAndDispatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetRenderInfoLCDControl);
    return (call_SetRenderInfoLCDControl_result_t1_screenFadeBlankAndDispatch){R1};
}

static void call_screen_fade_handler(
    u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Blank the display and dispatch the next handler once the fade check passes. */
void screen_fade_blank_and_dispatch(Rec_screen_fade_blank_and_dispatch_state *state) {
    if (call_IsScreenFadeActive_t1_screenFadeBlankAndDispatch().z) {
        return;
    }

    call_chatbox_8040818_t1_screenFadeBlankAndDispatch();
    call_SetRenderInfoLCDControl_t1_screenFadeBlankAndDispatch(0x40);
    call_screen_fade_handler(state->unk_04);
}

Next t1_screenFadeBlankAndDispatch(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    screen_fade_blank_and_dispatch(G(Rec_screen_fade_blank_and_dispatch_state, saved5));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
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

CopyListResult process_copy_list(u32 entry);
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
    process_copy_list(A_initRefs803CC88);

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
void run_script_from_top(u32 archive, u32 script_index);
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
void chatbox_runScript_impl(u16 *archive, u32 script_idx);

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

/* ── keyItems_ResetInventoryAndGrantScenarioItems_803CD74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_keyItems_ResetInventoryAndGrantScenarioItems_803CD74(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void remove_key_item_and_give(u32 item_index, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12);

/* keyItems_ResetInventoryAndGrantScenarioItems_803CD74: 0803CD74-0803CD98 THUMB, bn6f asm03_1_1.s:8931
 *
 * Clears the key item inventory, then grants two scenario items:
 * the scenario starter item x4, then key item 0 x1.
 *
 * The first two working values leave the function with their entry values.
 */

#define KEY_ITEMS_BUFFER_BYTES 0x190

enum {
    KEY_ITEM_SCENARIO_STARTER = 0x75,
    STARTER_KEY_ITEM_COUNT = 4,
    SECOND_KEY_ITEM_COUNT = 1,
};

KeyItemsResetResult keyItems_ResetAndGrantScenarioItems(u32 workPtr, u32 workIndex, u32 auxPtr, u32 listPtr,
                                                        u32 listEnd) {
    /* Clear the whole key item inventory buffer. */
    u32 keyItemsBuffer = (uintptr_t)eToolkit.KeyItemsPtr;
    call_ZeroFillByWord_keyItems_ResetInventoryAndGrantScenarioItems_803CD74(keyItemsBuffer, KEY_ITEMS_BUFFER_BYTES);

    /* Grant the scenario starter key item, quantity 4. */
    remove_key_item_and_give(KEY_ITEM_SCENARIO_STARTER, STARTER_KEY_ITEM_COUNT, workPtr, workIndex, auxPtr, listPtr,
                             listEnd);

    /* Grant key item 0, quantity 1. */
    remove_key_item_and_give(0, SECOND_KEY_ITEM_COUNT, workPtr, workIndex, auxPtr, listPtr, listEnd);

    /* The first two working values are restored to their entry values by the original. */
    KeyItemsResetResult out = {
        .workPtr = workPtr,
        .workIndex = workIndex,
        .auxPtr = auxPtr,
        .toolkit = A_eToolkit,
        .listPtr = listPtr,
        .listEnd = listEnd,
    };
    return out;
}

/* keyItems_ResetInventoryAndGrantScenarioItems_803CD74 (THUMB entry point) */
Next keyItems_ResetInventoryAndGrantScenarioItems_803CD74(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    KeyItemsResetResult res = keyItems_ResetAndGrantScenarioItems(R5, R7, R9, R11, R12);
    /* The other outputs stay as the item grants left them. */
    R5 = res.workPtr, R7 = res.workIndex;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── GiveItem ── */
/* register form: callee may modify R6/R7/LR; preserved regs save/restored via guest stack */
static void call_encryption_copy(u32 item_id, u32 quantity) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    R0 = item_id;
    R1 = quantity;
    GUEST_CALL(encryption_copyByteXor6fToToolkitBuffer_8006e3c);
    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP = sp;
}

/* register form: reload callee needs R4/R6 as inputs and may clobber preserved regs */
static void call_reload_navi(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP = sp;
}

/* register form: pet_add callee needs R4/R6 as inputs and may clobber preserved regs */
static void call_pet_add(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(pet_addCurNaviStat0x3ECapped_803CF3C);
    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP = sp;
}

/* register form: pet_updateNaviStatByte9FromKeyItems callee may clobber preserved regs */
static void call_post_item_hook(void) {
    u32 sp = SP;
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);
    GUEST_CALL(pet_updateNaviStatByte9FromKeyItems);
    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP = sp;
}

/* Add quantity of a key item to inventory, clamping to per-item maximum.
 * Returns: 0 = normal add, 1 = already at max (no change), 2 = capped at max. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 give_item_GiveItem(u32 item_id, u32 quantity, u32 entry_r5, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                       u32 entry_r12) {
    u32 kept_r5 = R5, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    R7 = entry_r7;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    /* Copy/decrypt item data into toolkit working buffer (side-effect; R0/R1 restored after) */
    call_encryption_copy(item_id, quantity);

    u8 *key_ptr = eToolkit.KeyItemsPtr;

    /* Determine maximum stack size for this item slot */
    u32 max_count = 0xFF;
    if (item_id >= 0x80 && item_id <= 0x85) {
        max_count = key_ptr[117];
    } else if (item_id == 0x71) {
        max_count = 2;
    } else if ((s32)item_id >= 0x90) {
        max_count = 9;
    }

    /* Read current count and compute new count + result code */
    u32 current = key_ptr[item_id];
    u32 result;

    if (current == max_count) {
        result = 1;
    } else {
        result = 0;
        u32 added = current + quantity;
        if ((s32)added > (s32)max_count) {
            result = 2;
            added = max_count;
        }
        current = added;
    }

    key_ptr[item_id] = current;

    /* Reload Navi stat boosts when item 0x71 (the Navi) changes */
    if (item_id == 0x71) {
        call_reload_navi(item_id, quantity, (u32)(uintptr_t)key_ptr, result, current, max_count);
    }

    /* Update PET stat tracking and fire post-item hook */
    call_pet_add(result, quantity, (u32)(uintptr_t)key_ptr, result, item_id, max_count);
    call_post_item_hook();
    u32 closed_result = result;
    R5 = kept_r5;
    R7 = kept_r7;
    return closed_result;
}

/* GiveItem(r0 = item_id, r1 = quantity, r10 = toolkit_ptr) -> r0 = result_code */
Next GiveItem(void) {
    R0 = give_item_GiveItem(R0, R1, R5, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── keyItems_RemoveFromInventoryAndGive_803CDF8 ── */
u32 give_item_GiveItem(u32 item_id, u32 quantity, u32 entry_r5, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                       u32 entry_r12);

/* Clears the key item's slot in the toolkit's key-item table, then hands the item
 * over to GiveItem. The last five values are the caller's context, passed through
 * to GiveItem. Returns GiveItem's add status. */
u32 clear_key_item_slot_and_give(u32 item_index, u32 quantity, u32 caller_object, u32 caller_input, u32 caller_context,
                                 u32 caller_state, u32 caller_data) {
    u8 *key_items = eToolkit.KeyItemsPtr;
    key_items[item_index] = 0;
    return give_item_GiveItem(item_index, quantity, caller_object, caller_input, caller_context, caller_state,
                              caller_data);
}

/* The same operation for callers that do not use the add status. */
void remove_key_item_and_give(u32 item_index, u32 quantity, u32 caller_object, u32 caller_input, u32 caller_context,
                              u32 caller_state, u32 caller_data) {
    clear_key_item_slot_and_give(item_index, quantity, caller_object, caller_input, caller_context, caller_state,
                                 caller_data);
}

/* keyItems_RemoveFromInventoryAndGive_803CDF8 (0803CDF8, bn6f asm03_1_1.s:9012)
 * inputs:  r0 r1 r5 r7 r9 r10 r11 r12 lr
 * outputs: r0 r2 r3 r5-r12 (as left by GiveItem) */
Next keyItems_RemoveFromInventoryAndGive_803CDF8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R0 = clear_key_item_slot_and_give(R0, R1, R5, R7, R9, R11, R12);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── TakeItem ── */
/* TakeItem result codes. */
enum {
    TAKE_ITEM_OK = 0,         /* count was enough; amount was subtracted */
    TAKE_ITEM_NONE_HELD = 1,  /* the slot was empty; nothing changed */
    TAKE_ITEM_NOT_ENOUGH = 2, /* fewer than amount held; count left as it was */
};

/* Try to take `amount` items from the key item slot `index` of the toolkit.
 * The count is always written back, as the original does.
 * Also returns the address of the key item array. */
TakeItemResult take_item(u32 index, u32 amount) {
    u8 *keyItems = eToolkit.KeyItemsPtr;
    u32 count = keyItems[index];
    u32 result;
    u32 newCount;

    if (count == 0) {
        result = TAKE_ITEM_NONE_HELD;
        newCount = 0;
    } else if ((s32)count >= (s32)amount) {
        result = TAKE_ITEM_OK;
        newCount = count - amount;
    } else {
        result = TAKE_ITEM_NOT_ENOUGH;
        newCount = count;
    }

    keyItems[index] = newCount;

    TakeItemResult out = {result, (uintptr_t)keyItems};
    return out;
}

/* TakeItem(r0 = index, r1 = amount, r10 = toolkit) -> r0 = result code */
Next TakeItem(void) {
    TakeItemResult out = take_item(R0, R1);
    R0 = out.result;
    R3 = out.result;
    R2 = out.keyItems;
    RETURN_TO_CALLER();
}

/* ── CheckKeyItem ── */
u32 navicust_check_byte(u32 index);

/* Returns the owned flag byte of key item 'keyIndex' from the toolkit's key-item table, along with
 * the table's address. If the integrity check reports a mismatch, the byte is 0 and the second
 * value is 'valueOnMismatch', passed through unchanged. */
CheckKeyItemResult lookup_key_item(u32 keyIndex, u32 valueOnMismatch) {
    if (navicust_check_byte(keyIndex) != 0) {
        return (CheckKeyItemResult){0, valueOnMismatch};
    }

    u8 *keyItems = eToolkit.KeyItemsPtr;
    return (CheckKeyItemResult){keyItems[keyIndex], (uintptr_t)keyItems};
}

/* Entry point for C callers, which have no earlier table address to keep: on a mismatch the
 * second value is 0. */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex) {
    return lookup_key_item(keyIndex, 0);
}

/* CheckKeyItem(r0 = key index, r10 = toolkit) -> r0 = flag byte or 0; Z/N from r0 */
Next CheckKeyItem(void) {
    CheckKeyItemResult result = lookup_key_item(R0, R1);
    R0 = result.item_count;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_syncNaviActiveNaviMaxHP_803CE44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pet_syncNaviActiveNaviMaxHP_803CE44(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    return read_cur_pet_navi().navi;
}

/* Stat slots of the PET navi stats table (GetCurPETNaviStatsHword / SetCurPETNaviStatsHword). */
#define NAVI_STAT_HP_BONUS 0x3E /* base value added to the navi's max HP */
#define NAVI_STAT_CUR_HP   0x40 /* current HP */
#define NAVI_STAT_MAX_HP   0x42 /* max HP */

/* Event flag EVENT_PET_NAVI_ACTIVE, as the two bytes TestEventFlagFromImmediate takes. */
#define EVENT_PET_NAVI_ACTIVE_HIGH 0x17
#define EVENT_PET_NAVI_ACTIVE_LOW  0x1D

/* Skipped unless the map group is below 0x80. Recomputes the max HP of PET navi 0 from the
 * HP bonus stat plus the base HP read through the toolkit. While the PET navi is active, refills
 * its current HP and then syncs the max and current HP of the active navi.
 * Returns the last HP value written to the navi stats, or lastHp unchanged if nothing was written. */
static u32 sync_navi_max_hp(u32 lastHp) {
    GameState *gameState = eToolkit.GameStatePtr;
    u8 mapGroup = gameState->MapGroup;
    if (mapGroup >= MAP_GROUP_REAL_WORLD_START) {
        return lastHp;
    }

    u32 hpBonus = call_GetCurPETNaviStatsHword(0, NAVI_STAT_HP_BONUS);
    u16 *statsBlock = eToolkit.Unk2004334_Ptr;
    u32 baseHp = *statsBlock;
    u32 newMaxHp = baseHp + hpBonus;
    set_cur_pet_navi_stats_hword(0, NAVI_STAT_MAX_HP, newMaxHp);

    /* Only continue while EVENT_PET_NAVI_ACTIVE is set. */
    if (call_TestEventFlagFromImmediate_pet_syncNaviActiveNaviMaxHP_803CE44(EVENT_PET_NAVI_ACTIVE_HIGH,
                                                                            EVENT_PET_NAVI_ACTIVE_LOW)) {
        return newMaxHp;
    }

    set_cur_pet_navi_stats_hword(0, NAVI_STAT_CUR_HP, newMaxHp);

    /* Active navi index 0 means no navi is out, so nothing more to sync. */
    if (call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44() == 0) {
        return newMaxHp;
    }

    u32 activeNavi = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    u32 activeHpBonus = call_GetCurPETNaviStatsHword(activeNavi, NAVI_STAT_HP_BONUS);

    u32 activeForMaxHp = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    set_cur_pet_navi_stats_hword(activeForMaxHp, NAVI_STAT_MAX_HP, activeHpBonus);

    u32 activeForCurHp = call_GetCurPETNavi_pet_syncNaviActiveNaviMaxHP_803CE44();
    set_cur_pet_navi_stats_hword(activeForCurHp, NAVI_STAT_CUR_HP, activeHpBonus);
    return activeHpBonus;
}

/* Sync the PET navi's max HP (and the active navi's HP) for callers that need no result. */
void sync_active_navi_max_hp(void) {
    sync_navi_max_hp(0);
}

/* pet_syncNaviActiveNaviMaxHP_803CE44 (0x0803CE44) */
Next pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    R2 = sync_navi_max_hp(R2);
    RETURN_TO_CALLER();
}

/* ── SetCurNaviHPToFull ── */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

/* What the heal leaves for the caller: the stat written, the HP value and where the navi's stats entry is. */

/* SetCurNaviHPToFull: set the current navi's current HP to its max HP. */
NaviHealResult set_cur_navi_hp_to_full_SetCurNaviHPToFull(void) {
    u32 navi = read_cur_pet_navi().navi;
    u32 max_hp = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, MaxHP)).value;
    u32 current_hp_stat = offsetof(NaviStats, CurHP);
    NaviStatsEntryAddr entry = set_cur_pet_navi_stats_hword(navi, current_hp_stat, max_hp);
    return (NaviHealResult){current_hp_stat, max_hp, entry.entry_addr};
}

Next SetCurNaviHPToFull(void) {
    NaviHealResult heal = set_cur_navi_hp_to_full_SetCurNaviHPToFull();
    R2 = heal.max_hp;
    R3 = heal.stats_entry_addr;
    RETURN_TO_CALLER();
}

/* ── petnavi_setStat42ToStat3EPlusCounter_803CED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_petnavi_setStat42ToStat3EPlusCounter_803CED4(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(u32 which_navi,
                                                                                            u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

/* Offsets of the navi stats fields used here. */
enum {
    NAVI_STAT_COUNTER_BASE = 0x3E,     /* stat the toolkit counter is added to */
    NAVI_STAT_BASE_PLUS_COUNTER = 0x42 /* stat that receives the sum */
};

/* Adds the toolkit's 16-bit counter to the current navi's base stat, stores
 * the sum in the target stat of the same navi and returns that sum. */
u32 store_base_stat_plus_counter(void) {
    u32 navi = call_GetCurPETNavi_petnavi_setStat42ToStat3EPlusCounter_803CED4();
    u32 base_stat =
        call_GetCurPETNaviStatsHword_petnavi_setStat42ToStat3EPlusCounter_803CED4(navi, NAVI_STAT_COUNTER_BASE);
    u16 *counter_ptr = eToolkit.Unk2004334_Ptr;
    u32 counter = *counter_ptr;
    u32 sum = counter + base_stat;
    set_cur_pet_navi_stats_hword(navi, NAVI_STAT_BASE_PLUS_COUNTER, sum);
    return sum;
}

void set_stat42_to_stat3e_plus_counter(void) {
    store_base_stat_plus_counter();
}

/* petnavi_setStat42ToStat3EPlusCounter_803CED4 -> r2 = the value stored in the target stat */
Next petnavi_setStat42ToStat3EPlusCounter_803CED4(void) {
    R2 = store_base_stat_plus_counter();
    RETURN_TO_CALLER();
}

/* ── pet_copyCurNaviStat42To40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

/* NaviStats halfword fields, by offset in the entry */
enum { NAVI_STAT_CUR_HP_pet_copyCurNaviStat42To40 = 0x40, NAVI_STAT_MAX_HP_pet_copyCurNaviStat42To40 = 0x42 };

/* Restore the selected Navi to full health: copy its max HP into its current HP. */
static void copy_cur_navi_stat42_to40(u32 navi) {
    u32 max_hp =
        call_GetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(navi, NAVI_STAT_MAX_HP_pet_copyCurNaviStat42To40);
    call_SetCurPETNaviStatsHword_pet_copyCurNaviStat42To40(navi, NAVI_STAT_CUR_HP_pet_copyCurNaviStat42To40, max_hp);
}

Next pet_copyCurNaviStat42To40(void) {
    copy_cur_navi_stat42_to40(R0);
    RETURN_TO_CALLER();
}

/* ── pet_recalcCurrentNaviHp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_recalcCurrentNaviHp(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(u32 navi, u32 field_offset, u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

/* NaviStats fields this function reads and writes */
enum { NAVI_STAT_BASE_HP = 0x3E, NAVI_STAT_TOTAL_HP = 0x42 };

/* Set the current Navi's total HP to its base HP plus the global HP modifier. */
static void recalc_current_navi_hp(void) {
    u32 navi = call_GetCurPETNavi_pet_recalcCurrentNaviHp();
    u32 base_hp = call_GetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(navi, NAVI_STAT_BASE_HP);
    u32 hp_bonus = *eToolkit.Unk2004334_Ptr;
    s32 hp = base_hp + hp_bonus;

    /* Keep the current Navi at a minimum of 1 HP. */
    if (hp < 1) {
        hp = 1;
    }

    call_SetCurPETNaviStatsHword_pet_recalcCurrentNaviHp(navi, NAVI_STAT_TOTAL_HP, hp);
}

Next pet_recalcCurrentNaviHp(void) {
    recalc_current_navi_hp();
    RETURN_TO_CALLER();
}

/* ── pet_addCurNaviStat0x3ECapped_803CF3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(u32 navi, u32 field_offset,
                                                                                     u32 value) {
    set_cur_pet_navi_stats_hword(navi, field_offset, value);
}

/* register form: generated wrapper: pet_addCurNaviHPCapped has no typed C interface yet */
static inline void call_pet_addCurNaviHPCapped(u32 r0, u32 r1, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(pet_addCurNaviHPCapped);
}

/* Stat index and cap for the Navi HP stat that this function adds to. */
#define NAVI_STAT_CUR_HP_pet_addCurNaviStat0x3ECapped_803CF3C 0x3E
#define NAVI_HP_CAP                                           0x3E8 /* 1000 */
#define NAVI_HP_PER_UNIT                                      0x14  /* 20 HP per unit of amount */
#define NAVI_ID_GATE                                          0x70  /* only this navi id gets the bump */
#define PLAYER_NAVI                                           0     /* the wrappers always act on navi 0 */

/* Adds amount * 20 to the player navi's current HP, capped at 1000, then runs the
 * follow-up HP routine. If navi_id is not the gate id, nothing changes. The follow-up
 * routine leaves its results in the CPU state itself, so nothing is returned here. */
void add_navi_hp_stat(u32 amount, u32 navi_id) {
    u32 hp_gain;
    u32 current_hp;
    u32 new_hp;

    if (navi_id != NAVI_ID_GATE) {
        return;
    }

    hp_gain = NAVI_HP_PER_UNIT * amount;
    current_hp = call_GetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(
        PLAYER_NAVI, NAVI_STAT_CUR_HP_pet_addCurNaviStat0x3ECapped_803CF3C);
    new_hp = current_hp + hp_gain;
    if ((s32)new_hp > NAVI_HP_CAP) {
        new_hp = NAVI_HP_CAP;
    }

    call_SetCurPETNaviStatsHword_pet_addCurNaviStat0x3ECapped_803CF3C(
        PLAYER_NAVI, NAVI_STAT_CUR_HP_pet_addCurNaviStat0x3ECapped_803CF3C, new_hp);

    call_pet_addCurNaviHPCapped(new_hp, hp_gain, PLAYER_NAVI, new_hp, hp_gain);
}

/* pet_addCurNaviStat0x3ECapped_803CF3C: amount and navi id come in, the pass-through
 * values are handed on unchanged. Nothing is returned; the follow-up routine leaves
 * the outputs in the CPU state. */
Next pet_addCurNaviStat0x3ECapped_803CF3C(void) {
    add_navi_hp_stat(R1, R4);
    RETURN_TO_CALLER();
}

/* ── pet_addCurNaviHPCapped ── */
CurPETNaviInfo read_cur_pet_navi(void);
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);

/* Add `amount` to the active Navi's current HP, capped at its max HP. */
void add_curnavi_hp_capped(u32 amount) {
    u32 navi = read_cur_pet_navi().navi;

    /* Reload the Navi's stat boosts before reading or writing HP. */
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();

    /* Add the amount to current HP. */
    s32 new_hp = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, CurHP)).value + amount;
    set_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, CurHP), new_hp);

    /* Clamp to max HP (signed comparison). */
    s32 max_hp = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, MaxHP)).value;
    if (new_hp > max_hp) {
        set_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, CurHP), max_hp);
    }
}

/* Shared exit of pet_addCurNaviHPCapped. The clamp decision is already made
 * by the time control gets here, so there is no typed work left to do. */
static void pet_addCurNaviHPCapped_exit(void) {
}

/* pet_addCurNaviHPCapped: r1 = HP amount to add.
 * The callees can leave r4-r7 different, but the original pushes and pops
 * them, so the adapter writes the entry values back before returning. */
Next pet_addCurNaviHPCapped(void) {
    u32 entry_regs[4] = {R4, R5, R6, R7};
    add_curnavi_hp_capped(R1);
    R4 = entry_regs[0];
    R5 = entry_regs[1];
    R6 = entry_regs[2];
    R7 = entry_regs[3];
    RETURN_TO_CALLER();
}

/* locret_803CFAE is the final pop of pet_addCurNaviHPCapped. Its typed tail does
 * nothing, and the pop restores r4-r7 and the return address from the frame
 * that the jumping function pushed. */
Next locret_803CFAE(void) {
    pet_addCurNaviHPCapped_exit();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── pet_updateNaviStatByte9FromKeyItems ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
CurPETNaviInfo read_cur_pet_navi(void);

enum {
    NAVI_STAT_BYTE9 = 9,    /* NaviStats byte that holds the key-item total */
    NAVI_STAT_MAX = 0x63,   /* the total is clamped to this */
    NAVI_STAT_BASE = 4,     /* total with none of the three key items */
    KEY_ITEM_73_WEIGHT = 2, /* points per count of the second key item */
    KEY_ITEM_74_WEIGHT = 3  /* points per count of the third key item */
};

typedef struct {
    u32 offset; /* NaviStats byte that was written */
    u32 stat;   /* value written to it */
    u8 *entry;  /* stats record of the last write */
} KeyItemStatUpdate;

/* Recomputes NaviStats byte 9 from three key-item counts: a weighted sum plus a base,
 * clamped to NAVI_STAT_MAX. It is written for navi 0 and then for the current PET navi. */
static KeyItemStatUpdate update_navi_stat_byte9_from_key_items(void) {

    Rec_update_navi_stat_byte9_from_key_items_key_items *key_items =
        ((Rec_update_navi_stat_byte9_from_key_items_key_items *)eToolkit.KeyItemsPtr);

    u32 count_a = key_items->unk_72;
    u32 count_b = key_items->unk_73;
    u32 count_c = key_items->unk_74;

    s32 stat = count_a + count_b * KEY_ITEM_73_WEIGHT + count_c * KEY_ITEM_74_WEIGHT + NAVI_STAT_BASE;
    if (stat > NAVI_STAT_MAX) {
        stat = NAVI_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, NAVI_STAT_BYTE9, stat);

    CurPETNaviInfo current = read_cur_pet_navi();
    NaviStatsSlot slot = store_cur_pet_navi_stats_byte(current.navi, NAVI_STAT_BYTE9, stat);

    return (KeyItemStatUpdate){NAVI_STAT_BYTE9, stat, slot.entry};
}

/* pet_updateNaviStatByte9FromKeyItems: -> r1 = stat offset, r2 = stat value, r3 = stats record */
Next pet_updateNaviStatByte9FromKeyItems(void) {
    KeyItemStatUpdate update = update_navi_stat_byte9_from_key_items();
    R1 = update.offset;
    R2 = update.stat;
    R3 = (u32)(uintptr_t)update.entry;
    RETURN_TO_CALLER();
}

/* ── GiveZenny ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_zenny_encryption(void);
/* generated wrapper: encryption_zenny_8006f78 calls its typed function check_zenny_encryption directly (C values, no guest registers) */
static inline bool call_encryption_zenny_8006f78_GiveZenny(void) {
    u32 result = check_zenny_encryption();
    return result == 0;
}

void update_zenny_checksum_encryption_zenny_8006f54(void);
/* generated wrapper: encryption_zenny_8006f54 calls its typed function update_zenny_checksum_encryption_zenny_8006f54 directly (C values, no guest registers) */
static inline void call_encryption_zenny_8006f54(void) {
    update_zenny_checksum_encryption_zenny_8006f54();
}

#define MAX_ZENNY 999999

/* Result of a deposit. */
enum {
    ZENNY_ADDED = 0,
    ZENNY_ALREADY_MAX = 1,
    ZENNY_CAPPED = 2,
    ZENNY_CHECK_FAILED = 1,
};

/* Add `amount` zenny to the player's wallet, capped at MAX_ZENNY.
 * Nothing is changed if the wallet fails its integrity check: the caller gets
 * its other three values back. */
GiveZennyResult give_zenny(u32 amount, u32 kept1, u32 kept2, u32 kept3) {
    /* Z is clear if the protected zenny value does not check out. */
    if (!call_encryption_zenny_8006f78_GiveZenny()) {
        return (GiveZennyResult){ZENNY_CHECK_FAILED, kept1, kept2, kept3};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 zenny = game_state->ProtectedZenny;
    u32 status;

    if (zenny == MAX_ZENNY) {
        status = ZENNY_ALREADY_MAX;
    } else {
        status = ZENNY_ADDED;
        zenny += amount;
        if ((s32)zenny > MAX_ZENNY) {
            status = ZENNY_CAPPED;
            zenny = MAX_ZENNY;
        }
    }
    game_state->ProtectedZenny = zenny;

    /* Re-encrypt the new balance. */
    call_encryption_zenny_8006f54();

    return (GiveZennyResult){status, zenny, (uintptr_t)game_state, status};
}

Next GiveZenny(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    GiveZennyResult result = give_zenny(R0, R1, R2, R3);
    R0 = result.status;
    R2 = result.game_state_address;
    R3 = result.deposit_status;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── protectZenny_803D02C ── */
u32 check_zenny_encryption(void);
void update_zenny_checksum_encryption_zenny_8006f54(void);

/* Store a zenny amount in the protected zenny slot and re-encrypt it, but only
 * when the zenny integrity check passes (it returns 0). */
void protect_zenny(u32 zenny) {
    if (check_zenny_encryption() != 0) {
        return;
    }

    eToolkit.GameStatePtr->ProtectedZenny = zenny;
    update_zenny_checksum_encryption_zenny_8006f54();
}

/* protectZenny_803D02C(r0 = zenny amount) */
Next protectZenny_803D02C(void) {
    protect_zenny(R0);
    RETURN_TO_CALLER();
}

/* ── TakeZenny ── */
u32 check_zenny_encryption(void);
void update_zenny_checksum_encryption_zenny_8006f54(void);

/* TakeZenny result codes */
enum {
    TAKE_ZENNY_OK = 0,
    TAKE_ZENNY_NONE_OWNED = 1,
    TAKE_ZENNY_FAILED = 2 /* not enough zenny, or the protection check failed */
};

/* The result code, plus the other values TakeZenny hands back to its caller: the
 * new balance, the game state address and a second copy of the result code. */

/* Spend `amount` zenny. The balance is left unchanged if the player cannot afford it.
 * The other three arguments come back unchanged if the protection check fails. */
TakeZennyResult take_zenny(u32 amount, u32 entry_zenny, u32 entry_state_address, u32 entry_status_copy) {
    /* nonzero: the protected zenny value failed its check */
    if (check_zenny_encryption() != 0) {
        return (TakeZennyResult){TAKE_ZENNY_FAILED, entry_zenny, entry_state_address, entry_status_copy};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 zenny = game_state->ProtectedZenny;
    u32 status;

    if (zenny == 0) {
        status = TAKE_ZENNY_NONE_OWNED;
    } else if ((s32)zenny >= (s32)amount) {
        zenny -= amount;
        status = TAKE_ZENNY_OK;
    } else {
        status = TAKE_ZENNY_FAILED;
    }

    game_state->ProtectedZenny = zenny;
    update_zenny_checksum_encryption_zenny_8006f54();
    return (TakeZennyResult){status, zenny, (uintptr_t)game_state, status};
}

/* TakeZenny(r0 = amount) -> r0 = result code */
Next TakeZenny(void) {
    TakeZennyResult result = take_zenny(R0, R1, R2, R3);
    R0 = result.status;
    R2 = result.game_state_address;
    R3 = result.status_copy;
    RETURN_TO_CALLER();
}

/* ── protectedZennyOrZero_803D06C ── */
u32 check_zenny_encryption(void);
/* generated wrapper: encryption_zenny_8006f78 calls its typed function check_zenny_encryption directly (C values, no guest registers) */
static inline bool call_encrypted_zenny_check_failed(void) {
    u32 result = check_zenny_encryption();
    return !(result == 0);
}

/* Return the protected zenny (via toolkit → game state) when the encryption
 * check passes, or 0 when it fails.  Overwrites R1 with the game-state pointer
 * on the success path, matching the original's MOV/LDR sequence. */
u32 protected_zenny_or_zero(void) {
    if (call_encrypted_zenny_check_failed()) {
        return 0;
    }
    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));
    /* register form: the original overwrites r1 with the game-state pointer
       before using it to load the protected zenny */
    R1 = (u32)(uintptr_t)game_state;
    return LD32((u32)(uintptr_t)game_state + oGameState_ProtectedZenny);
}

/* protectedZennyOrZero_803D06C(r0 = zenny, r1 = arg1, r10 = toolkit) -> r0 = protected zenny or 0 */
Next protectedZennyOrZero_803D06C(void) {
    R0 = protected_zenny_or_zero();
    RETURN_TO_CALLER();
}

/* ── GiveBugfrags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BugfragCheck verify_protected_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fd0 calls its typed function verify_protected_bugfrags directly (C values, no guest registers) */
static inline bool call_encryption_bugfrags_8006fd0_GiveBugfrags(void) {
    BugfragCheck result = verify_protected_bugfrags();
    return result.mismatch == 0;
}

void encryption_bugfrags(void);

#define BUGFRAGS_MAX 9999 /* 0x270F, the most BugFrags the player can hold */

enum {
    BUGFRAGS_ADDED = 0,        /* the whole amount was added */
    BUGFRAGS_ALREADY_FULL = 1, /* the counter was already at the cap */
    BUGFRAGS_CAPPED = 2,       /* the new total was clamped to the cap */
    BUGFRAGS_TAMPERED = 1      /* the counter failed its integrity check */
};

/* Add BugFrags to the protected counter, capping it at 9999, then re-encrypt it.
 * If the integrity check fails, the counter is not touched and the two
 * previous values are passed back unchanged. */
BugfragGrant grant_bugfrags(u32 amount, u32 previous_state_address, u32 previous_grant_status) {
    BugfragGrant grant;

    if (!call_encryption_bugfrags_8006fd0_GiveBugfrags()) {
        grant.outcome = BUGFRAGS_TAMPERED;
        grant.game_state_address = previous_state_address;
        grant.grant_status = previous_grant_status;
        return grant;
    }

    GameState *game_state = eToolkit.GameStatePtr;
    u32 count = game_state->ProtectedBugfrags;
    u32 status = BUGFRAGS_ALREADY_FULL;

    if (count != BUGFRAGS_MAX) {
        status = BUGFRAGS_ADDED;
        count += amount;
        if ((s32)count > BUGFRAGS_MAX) {
            status = BUGFRAGS_CAPPED;
            count = BUGFRAGS_MAX;
        }
    }
    game_state->ProtectedBugfrags = count;
    encryption_bugfrags();

    grant.outcome = status;
    grant.game_state_address = (uintptr_t)game_state;
    grant.grant_status = status;
    return grant;
}

/* Give the player BugFrags; returns one of the BUGFRAGS_ results. */
u32 give_bugfrags(u32 amount) {
    return grant_bugfrags(amount, 0, 0).outcome;
}

/* GiveBugfrags(r0 = amount) -> r0, r2, r3 */
Next GiveBugfrags(void) {
    BugfragGrant grant = grant_bugfrags(R0, R2, R3);
    R0 = grant.outcome;
    R2 = grant.game_state_address;
    R3 = grant.grant_status;
    RETURN_TO_CALLER();
}

/* ── bugfrags_syncProtectedCounters ── */
/* The anti-tamper check of the protected BugFrag counter, as a typed function. */
BugfragCheck verify_protected_bugfrags(void);

void encryption_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fac calls its typed function encryption_bugfrags directly (C values, no guest registers) */
static inline void call_encryption_bugfrags_8006fac(void) {
    encryption_bugfrags();
}

/* If the protected BugFrag counter passes its integrity check, store the new
 * count in the game state, then recompute the counter's obfuscated copies. */
void sync_protected_bugfrags(u32 bugfrags) {
    BugfragCheck check = verify_protected_bugfrags();

    if (check.mismatch != 0) { /* tampered: leave the saved value alone */
        return;
    }

    GameState *state = eToolkit.GameStatePtr;
    state->ProtectedBugfrags = bugfrags;
    call_encryption_bugfrags_8006fac();
}

Next bugfrags_syncProtectedCounters(void) {
    sync_protected_bugfrags(R0);
    RETURN_TO_CALLER();
}

/* ── TakeBugfrags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BugfragCheck verify_protected_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fd0 calls its typed function verify_protected_bugfrags directly (C values, no guest registers) */
static inline bool call_encryption_bugfrags_8006fd0_TakeBugfrags(void) {
    BugfragCheck result = verify_protected_bugfrags();
    return result.mismatch == 0;
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
} call_encryption_bugfrags_8006fac_result;
/* register form: generated wrapper: encryption_bugfrags_8006fac has no typed C interface yet */
static inline call_encryption_bugfrags_8006fac_result call_encryption_bugfrags_8006fac_TakeBugfrags(void) {
    GUEST_CALL(encryption_bugfrags_8006fac);
    return (call_encryption_bugfrags_8006fac_result){R0, R1, R2, R3, R4, R5, R6, R7};
}

enum {
    BUGFRAGS_TAKEN = 0,
    BUGFRAGS_EMPTY = 1,
    BUGFRAGS_FAILED = 2,
};

u32 take_bugfrags(u32 amount) {
    bool check = call_encryption_bugfrags_8006fd0_TakeBugfrags();

    if (!check) {
        return BUGFRAGS_FAILED;
    }

    GameState *gameState = G(GameState, LD32(A_eToolkit + oToolkit_GameStatePtr));
    u32 balance = LD32((u32)(uintptr_t)gameState + oGameState_ProtectedBugfrags);
    u32 status;

    if (balance == 0) {
        status = BUGFRAGS_EMPTY;
    } else if ((s32)balance >= (s32)amount) {
        balance -= amount;
        status = BUGFRAGS_TAKEN;
    } else {
        status = BUGFRAGS_FAILED;
    }

    ST32((u32)(uintptr_t)gameState + oGameState_ProtectedBugfrags, balance);

    /* register form: The encryption wrapper takes no explicit arguments,
     * but must preserve the transaction results and the flags from MOV. */
    R0 = status;
    R1 = balance;
    R2 = (u32)(uintptr_t)gameState;
    R3 = status;
    SET_FLAGS_ADD(status, 0);
    return call_encryption_bugfrags_8006fac_TakeBugfrags().r0;
}

Next TakeBugfrags(void) {
    R0 = take_bugfrags(R0);
    RETURN_TO_CALLER();
}

/* ── gameState_getProtectedBugfrags_803D0F4 ── */
BugfragCheck verify_protected_bugfrags(void);
/* generated wrapper: encryption_bugfrags_8006fd0 calls its typed function verify_protected_bugfrags directly (C values, no guest registers) */
static inline bool call_encryption_bugfrags_succeeded(void) {
    BugfragCheck result = verify_protected_bugfrags();
    return !(result.mismatch == 0);
}

/* Return the protected-bugfrags value from the game state, or 0 if encryption is active. */
BugfragsCheck get_protected_bugfrags(u32 arg1) {
    if (call_encryption_bugfrags_succeeded()) {
        return (BugfragsCheck){0, arg1};
    }

    GameState *game_state = eToolkit.GameStatePtr;
    return (BugfragsCheck){game_state->ProtectedBugfrags, (uintptr_t)game_state};
}

Next gameState_getProtectedBugfrags_803D0F4(void) {
    BugfragsCheck check = get_protected_bugfrags(R1);
    R0 = check.bugfrags;
    RETURN_TO_CALLER();
}

/* ── GiveNaviCustPrograms ── */
/* GiveNaviCustPrograms: resolves the NaviCust program awarded for the current event
 * and passes it to GiveItem. */

u32 find_battle_object_by_alliance(u32 table, u32 alliance);
u32 give_item_GiveItem(u32 item_id, u32 quantity, u32 entry_r5, u32 entry_r7, u32 entry_r9, u32 entry_r11,
                       u32 entry_r12);

/* Look up the program's item id from the award's table position and variant, then
 * give the player that many of it. The caller's chatbox, joypad and other context
 * values are handed on to GiveItem. Returns GiveItem's status. */
u32 give_program_with_context(u32 lookup_key, u32 lookup_ctx, u32 quantity, u32 caller_chatbox, u32 caller_joypad,
                              u32 ctx9, u32 ctx11, u32 ctx12) {
    u32 item_id = find_battle_object_by_alliance(lookup_key, lookup_ctx);
    return give_item_GiveItem(item_id, quantity, caller_chatbox, caller_joypad, ctx9, ctx11, ctx12);
}

/* Entry for callers that supply no chatbox or joypad context. */
u32 give_navi_cust_programs(u32 lookup_key, u32 lookup_ctx, u32 quantity, u32 ctx9, u32 ctx11,
                            u32 ctx12) { /* GiveItem takes no such value */

    return give_program_with_context(lookup_key, lookup_ctx, quantity, 0, 0, ctx9, ctx11, ctx12);
}

Next GiveNaviCustPrograms(void) {
    u32 saved_r4 = R4, saved_r6 = R6;

    R0 = give_program_with_context(R0, R1, R2, R5, R7, R9, R11, R12);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── keyItems_removeAndGiveByAllianceSlot_803D118 ── */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
void remove_key_item_and_give(u32 item_index, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12);

/* Find the battle slot matching the alliance, then clear that key item slot and give the item.
 * The last five values are only handed on to the item transfer. */
void give_key_item_by_alliance(u32 table, u32 alliance, u32 item, u32 caller_object, u32 caller_input, u32 context,
                               u32 state, u32 data) {
    u32 slot = find_battle_object_by_alliance(table, alliance);

    remove_key_item_and_give(slot, item, caller_object, caller_input, context, state, data);
}

Next keyItems_removeAndGiveByAllianceSlot_803D118(void) {
    u32 savedR4 = R4, saved_r6 = R6;
    give_key_item_by_alliance(R0, R1, R2, R5, R7, R9, R11, R12);
    R4 = savedR4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── TakeNaviCustPrograms ── */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
TakeItemResult take_item(u32 index, u32 amount);

/* Take `count` NaviCust programs from the player's inventory.
 * The (program, variant) pair is looked up to get the key item slot, and `count` items are removed from it.
 * Returns what the removal reports: its result code and the key item table. */
TakeItemResult remove_program_items(u32 program, u32 variant, u32 count) {
    u32 item = find_battle_object_by_alliance(program, variant);
    return take_item(item, count);
}

/* Take `count` NaviCust programs, for callers that ignore the result. */
void take_navicust_programs(u32 program, u32 variant, u32 count) {
    remove_program_items(program, variant, count);
}

Next TakeNaviCustPrograms(void) {
    u32 count = R2;
    TakeItemResult taken = remove_program_items(R0, R1, count);
    R2 = taken.keyItems;
    R3 = taken.result;
    RETURN_TO_CALLER();
}

/* ── npc_checkKeyItemTrampoline_803D138 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_battle_object_by_alliance(u32 table, u32 alliance);
/* generated wrapper: battleObject_findSlotByAlliance_803D148 calls its typed function find_battle_object_by_alliance directly (C values, no guest registers) */
static inline u32 call_sub_803D148(u32 table, u32 alliance) {
    return find_battle_object_by_alliance(table, alliance);
}

typedef struct {
    u32 owned_flag, aux_1, aux_2, aux_3, aux_5, aux_6, aux_7;
} call_CheckKeyItem_result;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result call_CheckKeyItem(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result){R0, R1, R2, R3, R5, R6, R7};
}

/* Result of the key-item check sequence: only owned_flag and aux_2 are used by the caller.
 * The other values are left as the callees return them and are not read here. */

/* Finds the first battle object slot matching the alliance, then checks whether the
 * player owns the key item stored in that slot. */
sub_803D138_out do_key_item_sequence(u32 alliance, u32 search_arg) {
    u32 slot = call_sub_803D148(alliance, search_arg);
    call_CheckKeyItem_result key_item = call_CheckKeyItem(slot);

    sub_803D138_out out;
    out.owned_flag = key_item.owned_flag;
    out.aux_2 = key_item.aux_2;
    return out;
}

/* npc_checkKeyItemTrampoline_803D138(r0 = id, r1 = ?, r2 = pointer, r10 = toolkit, lr)
 * -> r0, r2  (the other registers are preserved via pop {r4} and callee behaviour) */
Next npc_checkKeyItemTrampoline_803D138(void) {
    u32 saved_r4 = R4;
    R4 = R2; /* original: mov r4, r2 – stash pointer for callee sequence */
    sub_803D138_out out = do_key_item_sequence(R0, R1);
    R0 = out.owned_flag;
    R2 = out.aux_2;
    R4 = saved_r4; /* original: pop {r4, pc} – restore callee-saved r4 */
    RETURN_TO_CALLER();
}

/* ── battleObject_findSlotByAlliance_803D148 ── */
u8 *battle_object_slot_address(u32 index);

enum {
    FIRST_SLOT_POSITION = 0x90, /* a table position is this far above its slot index */
    ALLIANCE_SLOT_COUNT = 4,    /* battle object slots scanned */
    SLOT_DESCRIPTOR_SIZE = 0x10 /* size of one battle object descriptor slot */
};

/* Returns the table position of the first of the four battle object slots whose
 * alliance byte equals alliance, or 0 if none match. */
u32 find_battle_object_by_alliance(u32 table, u32 alliance) {
    u32 first_slot = table - FIRST_SLOT_POSITION;
    u32 slot;

    for (slot = 0; slot < ALLIANCE_SLOT_COUNT; slot++) {

        Rec_find_battle_object_by_alliance_object *object =
            (Rec_find_battle_object_by_alliance_object *)battle_object_slot_address(first_slot + slot);
        if (object->unk_03 == alliance) {
            return table + slot;
        }
    }
    return 0;
}

/* battleObject_findSlotByAlliance_803D148(r0 = table, r1 = alliance) -> r0; r2 is the slot size
 * that the slot address lookup leaves behind. */
Next battleObject_findSlotByAlliance_803D148(void) {
    R0 = find_battle_object_by_alliance(R0, R1);
    R2 = SLOT_DESCRIPTOR_SIZE;
    RETURN_TO_CALLER();
}

/* ── keyItem_checkFromQuadSlotResult_803D170 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_active_quad_slot(u32 firstSlot);
/* generated wrapper: battleObject_findActiveQuadSlot calls its typed function find_active_quad_slot directly (C values, no guest registers) */
static inline u32 call_battleObject_findActiveQuadSlot(u32 firstSlot) {
    return find_active_quad_slot(firstSlot);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline void call_CheckKeyItem_sub_803D170(u32 keyIndex) {
    check_key_item_CheckKeyItem(keyIndex);
}

static void check_active_quad_key_item(u32 object) {
    u32 slot = call_battleObject_findActiveQuadSlot(object);
    call_CheckKeyItem_sub_803D170(slot);
}

Next keyItem_checkFromQuadSlotResult_803D170(void) {
    check_active_quad_key_item(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_findActiveQuadSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_battleObject_findActiveQuadSlot(u32 index) {
    return battle_object_slot_address(index);
}

enum {
    SLOT_NUMBER_BASE = 0x90, /* slot number that corresponds to descriptor index 0 */
    SLOTS_PER_GROUP = 4
};

/* Return the first active slot in a group of four, or 0 if all are inactive. */
u32 find_active_quad_slot(u32 firstSlot) {
    u32 firstIndex = firstSlot - SLOT_NUMBER_BASE;

    for (u32 offset = 0; offset < SLOTS_PER_GROUP; ++offset) {
        ObjectHeader *slotAddress =
            (ObjectHeader *)call_battleObject_getByIndex_813B780_battleObject_findActiveQuadSlot(firstIndex + offset);

        ObjectHeader *slot = slotAddress;
        if (slot->ListIndex != 0) {
            return firstSlot + offset;
        }
    }

    return 0;
}

Next battleObject_findActiveQuadSlot(void) {
    R0 = find_active_quad_slot(R0);
    RETURN_TO_CALLER();
}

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
void animate_press_start_startScreen_AnimatePressStart_803E938(u32 screen, u32 arg8, u32 arg9, u32 arg11, u32 arg12);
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

static void logoScreen_dispatch(u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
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
    animate_press_start_startScreen_AnimatePressStart_803E938(A_eLogoScreenState, arg8, arg9, arg11, arg12);
}

Next logoScreen_dispatch_803D1CA(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R4 = A_eStartScreenAnimationControl200B1A0;
    R5 = A_eLogoScreenState;
    logoScreen_dispatch(R8, R9, R11, R12);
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

CopyListResult process_copy_list(u32 entry);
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
    process_copy_list(A_initRefs803D2F0);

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

/* ── setLinkStateFields_803DCD8 ── */
/* Store the three link-state fields used by the link code.
 * Offsets into eLinkState: +0x1C word, +0xA halfword, +0xE halfword. */
void store_link_state_fields(u32 word_1C, u16 half_0A, u16 half_0E) {
    eLinkState.Unk_1c = word_1C;
    eLinkState.LinkModeId = half_0A;
    eLinkState.Unk_0e = half_0E;
}

/* setLinkStateFields_803DCD8(r0 = word, r1 = halfword, r2 = halfword): no results; r4-r7 preserved. */
Next setLinkStateFields_803DCD8(void) {
    store_link_state_fields(R0, (u16)R1, (u16)R2);
    RETURN_TO_CALLER();
}

/* ── link_initStateFromRecord_803DCE8 ── */
/* Parts of eLinkState that the header struct leaves as padding; layout as this function uses it. */
typedef struct {
    u8 pad_00;
    u8 unk_01;
    u8 Mode;
    u8 Setting;
    u8 pad_04[4];
    u8 unk_08;
    u8 pad_09[7];
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u16 unk_16;
    u16 unk_18;
    u8 pad_1A[6];
    u32 unk_20;
    u32 ClearBytes;
    u8 pad_28[0x10];
    u8 *FirstBuffer;
    u8 *SecondBuffer;
} LinkStateGaps;

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_by_byte(void *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(G(u8, (u32)dst), num_bytes);
}

/* Initialise eLinkState from one record of off_803DC78.
 * The record supplies the block source, the two buffers and the starting state;
 * clear_bytes bytes of each buffer are then zeroed. */
void camera_init_sub_803DCE8(u32 clear_bytes, u32 record_index, u32 setting, u32 mode) {
    LinkStateGaps *link = (LinkStateGaps *)&eLinkState;

    link->unk_20 = clear_bytes;
    link->ClearBytes = clear_bytes;
    link->Setting = setting;
    link->Mode = mode;

    {
        const Rec_off_803DC78 *record = &off_803DC78[record_index];
        u8 state;

        eLinkState.BlockSourcePtr = record->unk_00;
        link->FirstBuffer = record->unk_04;
        link->SecondBuffer = record->unk_08;
        state = record->unk_0C;
        eLinkState.State = state;
        link->unk_01 = state;
    }

    eLinkState.Unk_05 = 0;
    link->unk_08 = 0;
    link->unk_18 = 0;

    /* all bits set in each of these four halfwords */
    link->unk_10 = -1;
    link->unk_12 = -1;
    link->unk_14 = -1;
    link->unk_16 = -1;

    call_zero_fill_by_byte(link->FirstBuffer, link->ClearBytes);
    call_zero_fill_by_byte(link->SecondBuffer, link->ClearBytes);
}

Next link_initStateFromRecord_803DCE8(void) {
    camera_init_sub_803DCE8(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── link_getModeSelector_803DD30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_link_getModeSelector_803DD30(void) {
    return read_jump_offset00().offset_byte;
}

/* Jump-offset values that select a fixed mode, and the mask that keeps the
 * two low bits of the stored selector. */
enum {
    JUMP_OFFSET_SELECTS_MODE_0 = 4,
    JUMP_OFFSET_SELECTS_MODE_1 = 8,
    LINK_MODE_SELECTOR_MASK = 3,
};

/* Chooses the link mode selector from the jump offset. Offset 4 gives 0 and
 * offset 8 gives 1. Any other offset, including 0, uses the low two bits of
 * eLinkState.Unk_48. */
u32 select_link_mode(void) {
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_link_getModeSelector_803DD30();

    if (jumpOffset == JUMP_OFFSET_SELECTS_MODE_0) {
        return 0;
    }
    if (jumpOffset == JUMP_OFFSET_SELECTS_MODE_1) {
        return 1;
    }
    return eLinkState.Unk_48 & LINK_MODE_SELECTOR_MASK;
}

/* link_getModeSelector_803DD30: -> r0 (selector), nz from r0 */
Next link_getModeSelector_803DD30(void) {
    R0 = select_link_mode();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── link_checkModeByteOrStateBits_803DD60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_803DD60(void) {
    return read_jump_offset00().offset_byte;
}

enum {
    MODE_BYTE_ALWAYS_CLEAR = 4, /* mode byte that answers "no" without looking at the link state */
    MODE_BYTE_ALWAYS_SET = 8,   /* mode byte that answers "yes" without looking at the link state */
    LINK_STATE_CHECK_BITS = 3   /* low two bits of the link state word */
};

/* The yes/no answer of the check, and the value it was decided with: the mode
 * byte, or the tested bit mask when the link state was consulted. */

/* Decide from the mode byte of the record at 0x200BC30; for any other mode
 * byte (including 0), answer from the link state bits. */
ModeCheckResult check_mode_or_link_state(void) {
    ModeCheckResult result;
    u32 mode_byte = call_eStruct200BC30_getJumpOffset00_sub_803DD60();
    result.is_set = 0;
    result.decided_by = mode_byte;

    if (mode_byte == MODE_BYTE_ALWAYS_CLEAR) {
        return result;
    }
    if (mode_byte == MODE_BYTE_ALWAYS_SET) {
        result.is_set = 1;
        return result;
    }

    result.decided_by = LINK_STATE_CHECK_BITS;
    result.is_set = (eLinkState.Unk_48 & LINK_STATE_CHECK_BITS) != 0;
    return result;
}

Next link_checkModeByteOrStateBits_803DD60(void) {
    ModeCheckResult result = check_mode_or_link_state();
    R0 = result.is_set;
    RETURN_TO_CALLER();
}

/* ── init_linkState ── */
/* Initial values of the link state; their individual meanings are not known from this code. */
enum { LINK_INITIAL_UNK_00 = 8, LINK_INITIAL_UNK_01 = 8, LINK_INITIAL_UNK_0C = 0x10 };

/* Layout of the link state as this function uses it, covering bytes the header leaves as padding. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[6];
    u8 unk_08;
    u8 pad_09[3];
    u16 unk_0c;
} LinkStateResetFields;

/* Restore the initial link state. */
static void reset_link_state(void) {
    LinkStateResetFields *fields = (LinkStateResetFields *)&eLinkState;

    eLinkState.State = LINK_INITIAL_UNK_00;
    fields->unk_01 = LINK_INITIAL_UNK_01;
    fields->unk_0c = LINK_INITIAL_UNK_0C;
    fields->unk_08 = 0;
}

Next init_linkState(void) {
    reset_link_state();
    RETURN_TO_CALLER();
}

/* ── initLinkState ── */
/* Link state block, layout as this function uses it (the fields that are padding in LinkState). */
typedef struct {
    u8 pad_00[1];
    u8 unk_01;
    u8 pad_02[6];
    u8 unk_08;
    u8 pad_09[3];
    u16 unk_0C;
} LinkStateInitFields;

/* Starting values of the link state block. */
enum { LINK_STATE_INITIAL_UNK_00 = 0x10, LINK_STATE_INITIAL_UNK_01 = 0x0C, LINK_STATE_INITIAL_UNK_0C = 0x10 };

/* Reset the link state block: set the bytes at +0x0 and +0x1 and the halfword
 * at +0xC to their starting values, and clear the byte at +0x8. */
void init_link_state(void) {
    LinkStateInitFields *fields = (LinkStateInitFields *)&eLinkState;

    eLinkState.State = LINK_STATE_INITIAL_UNK_00;
    fields->unk_01 = LINK_STATE_INITIAL_UNK_01;
    fields->unk_0C = LINK_STATE_INITIAL_UNK_0C;
    fields->unk_08 = 0;
}

/* initLinkState: 0803DDA4. */
Next initLinkState(void) {
    init_link_state();
    RETURN_TO_CALLER();
}

/* ── link_setByte0To8AndHalfwordCTo0x10_803DDC0 ── */
/* eLinkState, layout as this function uses it: the halfword lies in a gap of LinkState. */
typedef struct {
    u8 Unk_00;
    u8 pad_01[0xB];
    u16 unk_0C;
} LinkStateRecord;

enum {
    LINK_ENTERED_STATE = 8,          /* written to the first byte of the link state */
    LINK_ENTERED_STATE_UNK_0C = 0x10 /* starting value of the halfword that goes with that state */
};

/* Put the link state into its new state and set the accompanying halfword. */
static void enter_link_state_8(void) {
    eLinkState.State = LINK_ENTERED_STATE;
    ((LinkStateRecord *)&eLinkState)->unk_0C = LINK_ENTERED_STATE_UNK_0C;
}

Next link_setByte0To8AndHalfwordCTo0x10_803DDC0(void) {
    enter_link_state_8();
    RETURN_TO_CALLER();
}

/* ── sub_803DDD4 ── */
enum {
    LINK_UNK_0E_LOW_LIMIT = 2 /* first value of eLinkState.Unk_0e outside the low range */
};

/* True while the halfword at offset 0xE of the link state is still in its low range. */
static bool is_link_state_below_two(void) {
    return eLinkState.Unk_0e < LINK_UNK_0E_LOW_LIMIT;
}

Next sub_803DDD4(void) {
    R0 = is_link_state_below_two();
    R1 = R0;
    RETURN_TO_CALLER();
}

/* ── link_checkState8AndHalfCBySlotMask_803DDEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask_sub_803DDEC(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

/* eLinkState bytes the header leaves as padding, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1];
    u8 unk_01;
    u8 pad_02[0xA];
    u16 counter;
} LinkCounterRecord;

enum {
    LINK_STATE_COUNTING = 8,          /* value both state bytes must hold for the counter to be checked */
    LINK_COUNTER_LIMIT = 8,           /* with connected slots, the counter must stay below this */
    LINK_SLOT_BITS_sub_803DDEC = 0x7F /* bits of the connected-slot mask that are considered */
};

/* Check the link counter against the limit for the active RFU slots.
 * Returns 0 if both state bytes match and the counter is in range, else 1. */
static u32 check_link_counter(void) {
    LinkCounterRecord *link = (LinkCounterRecord *)&eLinkState;

    if (link->unk_01 != LINK_STATE_COUNTING || eLinkState.State != LINK_STATE_COUNTING) {
        return 1;
    }

    u32 slotMask = call_rfu_getLinkSlotMask_sub_803DDEC(eLinkState.Unk_48) & LINK_SLOT_BITS_sub_803DDEC;
    u16 counter = link->counter;

    /* with no slot connected, only a zero counter passes */
    if (slotMask != 0) {
        return counter >= LINK_COUNTER_LIMIT;
    }

    return counter != 0;
}

Next link_checkState8AndHalfCBySlotMask_803DDEC(void) {
    u32 savedR4 = R4, savedR7 = R7;
    R0 = check_link_counter();
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── rfu_isLinkBusy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

/* eLinkState fields in the gaps of LinkState, layout as this function uses it */
typedef struct {
    u8 pad_00[0x1];
    u8 Phase;
    u8 pad_02[0xA];
    u16 QueueCount;
} LinkBusyFields;

enum { LINK_PHASE_ACTIVE = 0x0C, LINK_MODE_ACTIVE = 0x10, LINK_SLOT_BITS = 0x7F, LINK_QUEUE_LIMIT = 8 };

/* Is the wireless link unable to take more work? Returns 1 if busy, 0 if free.
 * The link only counts as free in the active mode and phase:
 *  - with a linked slot, while fewer than LINK_QUEUE_LIMIT entries are queued;
 *  - with no linked slot, only when the queue is empty.
 * *slot_bits receives the linked slot bits if they were looked up, and is
 * otherwise left unchanged. */
u32 link_is_busy(u32 *slot_bits) {
    LinkBusyFields *link = (LinkBusyFields *)&eLinkState;
    u32 queued;

    if (link->Phase != LINK_PHASE_ACTIVE) {
        return 1;
    }
    if (eLinkState.State != LINK_MODE_ACTIVE) {
        return 1;
    }

    *slot_bits = call_rfu_getLinkSlotMask(eLinkState.Unk_48) & LINK_SLOT_BITS;
    queued = link->QueueCount;

    if (*slot_bits != 0) {
        return queued < LINK_QUEUE_LIMIT ? 0 : 1;
    }
    return queued == 0 ? 0 : 1;
}

Next rfu_isLinkBusy(void) {
    u32 slot_bits = R1;
    R0 = link_is_busy(&slot_bits);
    RETURN_TO_CALLER();
}

/* ── setFlag_200A284_803DE5C ── */
/* Sets the 32-bit flag word at unk_200A284 to 1. The original's push/pop of the
 * return address is replaced by the adapter's RETURN_TO_CALLER(). */
void set_unk_200A284_to_one(void) {
    /* Bare EWRAM flag word, no bn6f global */
    unk_200A284 = 1;
}

/* setFlag_200A284_803DE5C: no register inputs or outputs. */
Next setFlag_200A284_803DE5C(void) {
    set_unk_200A284_to_one();
    RETURN_TO_CALLER();
}

/* ── clearWord200A284_803DE68 ── */
static void clear_state_200A284(void) {
    unk_200A284 = 0;
}

Next clearWord200A284_803DE68(void) {
    clear_state_200A284();
    RETURN_TO_CALLER();
}

/* ── battle_pollSIOLinkIfActive_803DE72 ── */
/* register form: calls libSIOControlPoll_81445F8 outside this file, which has no typed C interface yet;
   the game function reads r0 (handler pointer) and writes back r0–r3 plus condition flags. */
static void check_and_call_handler(void) {
    u32 handler = LD32(A_unk_200A284);
    R0 = handler;
    if (handler != 0) {
        GUEST_CALL(libSIOControlPoll_81445F8);
    } else {
        SET_FLAGS_NZ(0); /* replicates tst r0,r0 with r0==0: Z set, N/C/V clear */
    }
}

/* battle_pollSIOLinkIfActive_803DE72: if the global handler at unk_200A284 is non-null, invoke libSIOControlPoll_81445F8
 * (which reads r0 = that handler); otherwise return with r0 = 0 and flags from tst. */
Next battle_pollSIOLinkIfActive_803DE72(void) {
    check_and_call_handler();
    RETURN_TO_CALLER();
}

/* ── eLinkState_ResetForNewUse_803DE88 ── */
void zero_fill_halfwords(u32 dest, u32 size);

/* Clear lengths in bytes for each work buffer. */
enum {
    LINK_STATE_CLEAR_LENGTH = 0x58,
    SIDE_BUFFER_A_CLEAR_LENGTH = 0x10,
    SIDE_BUFFER_B_CLEAR_LENGTH = 0x40,
};

/* Clears three work buffers for a fresh link session, then stores the caller's
 * state pointer in eLinkState.Unk_58. The fills run first, in the original order. */
void reset_link_state_for_new_use(u32 state_ptr) {
    zero_fill_halfwords(A_eLinkState, LINK_STATE_CLEAR_LENGTH);
    zero_fill_halfwords(A_byte_200DD10, SIDE_BUFFER_A_CLEAR_LENGTH);
    zero_fill_halfwords(A_unk_2009480, SIDE_BUFFER_B_CLEAR_LENGTH);
    eLinkState.Unk_58 = state_ptr;
}

/* eLinkState_ResetForNewUse_803DE88(r0 = state pointer) -> nothing.
 * c and v end as the last buffer fill leaves them in the original. */
Next eLinkState_ResetForNewUse_803DE88(void) {
    reset_link_state_for_new_use(R0);
    RETURN_TO_CALLER();
}

/* ── link_initAndResetKeepRegs_803DEAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void link_init_and_reset(void);
/* generated wrapper: link_initAndReset_8144240 calls its typed function link_init_and_reset directly (C values, no guest registers) */
static inline void call_link_initAndReset_8144240(void) {
    link_init_and_reset();
}

/* Reset the link state, then return to the caller.
 * The original pushes and pops r4-r7 around the call, so the
 * adapter restores them after the call. */
void link_reset_and_return(void) {
    call_link_initAndReset_8144240();
}

/* link_initAndResetKeepRegs_803DEAC(lr = return address) -> r4-r7 unchanged, returns to lr */
Next link_initAndResetKeepRegs_803DEAC(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    link_reset_and_return();
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateLinkState_803DEB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6;
    Rec_update_link_state_link *r7;
    u32 r8, r9, r10, r11, r12;
} call_link_stateMachineRunStep_8144250_result;
/* register form: generated wrapper: link_stateMachineRunStep_8144250 has no typed C interface yet */
static inline call_link_stateMachineRunStep_8144250_result call_link_stateMachineRunStep_8144250(u8 *r0, u32 r1,
                                                                                                 u16 *r2, u32 r4,
                                                                                                 u32 r5, u32 r6,
                                                                                                 u32 r7) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(link_stateMachineRunStep_8144250);
    return (call_link_stateMachineRunStep_8144250_result){
        R0, R1, R2, R3, R4, R5, R6, G(Rec_update_link_state_link, R7), R8, R9, R10, R11, R12};
}

u32 timer_is_enabled(void);
/* generated wrapper: timer_IsEnabled_8144CE0 calls its typed function timer_is_enabled directly (C values, no guest registers) */
static inline u32 call_timer_IsEnabled_8144CE0(void) {
    return timer_is_enabled();
}

typedef struct {
    u32 r3;
    bool z, n, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r8, r9, r10, r11, r12;
} call_sub_803E018_result;
/* register form: generated wrapper: link_runStateHandlerAndGetSlotCode_803E018 has no typed C interface yet */
static inline call_sub_803E018_result call_sub_803E018(u32 r0, u32 r2, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                       u32 r12) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_runStateHandlerAndGetSlotCode_803E018);
    return (call_sub_803E018_result){R0, R1, R2, R3, R4, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r6, r10;
} call_sub_803E200_result;
/* register form: generated wrapper: battle_linkStateDispatch_803E200 has no typed C interface yet */
static inline call_sub_803E200_result call_sub_803E200(u32 r2, u32 r3, u32 r4, u32 r7, u32 r8, u32 r9, u32 r11,
                                                       u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_linkStateDispatch_803E200);
    return (call_sub_803E200_result){R0, R1, R2, R6, R10};
}

/* Result of one link-battle update. */

/* Fields of the received link word */
#define LINK_MSG_LOW_BITS    0x3
#define LINK_MSG_STATE_MASK  0x1C
#define LINK_MSG_STATE_SHIFT 2
#define LINK_MSG_FLAG_20     0x20
#define LINK_MSG_FLAG_40     0x40
#define LINK_MSG_FLAG_200000 0x200000

/* The generated wrapper's placeholder return address is translated back to the address following the
 * original call. */
#define WRAPPER_RETURN_ADDRESS    0xFFFFFFF1u
#define STATE_STEP_RETURN_ADDRESS 0x0803DEC5u

/* Run one step of the link state machine during a battle and work out the
 * resulting link status (1 by default; 4, 8 or 0x20 for special outcomes). */
LinkUpdateResult_battle_updateLinkState_803DEB4 update_link_state_battle_updateLinkState_803DEB4(u32 r4, u32 r5) {
    LinkUpdateResult_battle_updateLinkState_803DEB4 result;
    call_link_stateMachineRunStep_8144250_result step = call_link_stateMachineRunStep_8144250(
        G(u8, A_eLinkState + 6), A_byte_200DD10, unk_2009480, r4, r5, 1, A_eLinkState);
    Rec_update_link_state_link *link = step.r7;
    u32 message = step.r0;
    u32 status = step.r6;

    result.r1 = step.r1 == WRAPPER_RETURN_ADDRESS ? STATE_STEP_RETURN_ADDRESS : step.r1;
    result.r2 = step.r2;
    link->unk_48 = message;

    if (call_timer_IsEnabled_8144CE0() == 5) {
        result.status = 4;
        return result;
    }

    u32 timer_state = call_timer_IsEnabled_8144CE0();
    if (timer_state == 1) {
        /* with the event flag set, count down before raising the byte at +6 */
        bool flag_set = !call_TestEventFlagFromImmediate(EVENT_172F >> 8, EVENT_172F & 0xFF).z;
        u32 countdown = flag_set ? link->unk_0C : 0;
        if (countdown != 0) {
            link->unk_0C = countdown - 1;
        } else {
            link->unk_06 = 1;
        }
    } else if (timer_state == 2) {
        result.r2 = link->unk_07;
        if (result.r2 == 2) {
            link->unk_07 = 0xFF;
        } else {
            link->unk_07 = timer_state;
            link->unk_06 = 1;
        }
    }

    u32 low_bits = message & LINK_MSG_LOW_BITS;
    u32 state = (message & LINK_MSG_STATE_MASK) >> LINK_MSG_STATE_SHIFT;
    link->unk_04 = state;

    bool run_handler;
    if (message & LINK_MSG_FLAG_20) {
        result.r1 = LINK_MSG_FLAG_40;
        run_handler = state >= 2 && (message & LINK_MSG_FLAG_40) != 0;
        if (!run_handler) {
            result.r1 = LINK_MSG_FLAG_200000;
            if (message & LINK_MSG_FLAG_200000) {
                status = 4;
            }
        }
    } else {
        result.r1 = LINK_MSG_FLAG_40;
        run_handler = (message & LINK_MSG_FLAG_40) != 0;
    }

    if (run_handler) {
        result.r1 = low_bits;
        call_sub_803E018_result handled = call_sub_803E018(message, state, step.r4, step.r6, (u32)(uintptr_t)link,
                                                           step.r8, step.r9, step.r11, step.r12);
        status = handled.r0;
        result.r1 = handled.r1;
        result.r2 = handled.r2;

        if (status == 2) {
            call_sub_803E200_result check = call_sub_803E200(handled.r2, handled.r3, handled.r4, state, handled.r8,
                                                             handled.r9, handled.r11, handled.r12);
            result.r1 = check.r1;
            result.r2 = check.r2;
            if (check.r0 == 2) {
                status = 0x20;
            } else if (check.r0 == 0x20) {
                status = 4;
            } else if (check.r0 != 0) {
                status = 8;
            }
        }
    }

    if (status == 4) {
        /* status stays 4 whatever the byte at +5 holds */
        result.r1 = eLinkState.Unk_05;
    }

    result.status = status;
    return result;
}

Next battle_updateLinkState_803DEB4(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkUpdateResult_battle_updateLinkState_803DEB4 result = update_link_state_battle_updateLinkState_803DEB4(R4, R5);
    R0 = result.status;
    R2 = result.r2;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── rfu_getLinkSlotMask ── */
/* Link-slot bits of the slot mask: bit N of the mask is link slot N. */
enum {
    LINK_SLOT_0_MASK = 0x01,
    LINK_SLOT_1_MASK = 0x02,
    LINK_SLOT_2_MASK = 0x04,
    LINK_SLOT_3_MASK = 0x08,
    LINK_SLOT_4_MASK = 0x10,
    LINK_SLOT_5_MASK = 0x20,
    LINK_SLOT_6_MASK = 0x40,
    LINK_SLOT_7_MASK = 0x80,
};

/* Map the link-slot bits of a flag word to the slot mask the link code expects.
 * Bits 16..21 and 22 and bit 8 of the input each set one slot bit in the result. */
u32 link_slot_mask_from_flags(u32 flags) {
    u32 mask = 0;

    if (flags & (1u << 8)) {
        mask |= LINK_SLOT_7_MASK;
    }
    if (flags & (1u << 22)) {
        mask |= LINK_SLOT_6_MASK;
    }
    if (flags & (1u << 17)) {
        mask |= LINK_SLOT_1_MASK;
    }
    if (flags & (1u << 16)) {
        mask |= LINK_SLOT_0_MASK;
    }
    if (flags & (1u << 18)) {
        mask |= LINK_SLOT_2_MASK;
    }
    if (flags & (1u << 19)) {
        mask |= LINK_SLOT_3_MASK;
    }
    if (flags & (1u << 20)) {
        mask |= LINK_SLOT_4_MASK;
    }
    if (flags & (1u << 21)) {
        mask |= LINK_SLOT_5_MASK;
    }

    return mask;
}

/* rfu_getLinkSlotMask(r0 = flags) -> r0 = slot mask.
 * The original preserves r4..r7 (its pop restores them), so only r0 is written. */
Next rfu_getLinkSlotMask(void) {
    R0 = link_slot_mask_from_flags(R0);
    RETURN_TO_CALLER();
}

/* ── link_runStateHandlerAndGetSlotCode_803E018 ── */
u32 update_link_state_ho_803E114(u32 caller_r9);
SlotHalfwordResult slot_halfword_for_mode(u32 slot);

u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask_sub_803E018(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

u32 debounce_input_value(u32 input, Rec_debounce_input_value_state *state);
/* generated wrapper: t3_debounceInputValue calls its typed function debounce_input_value directly (C values, no guest registers) */
static inline u32 call_t3_debounceInputValue(u32 input, Rec_debounce_input_value_state *state) {
    return debounce_input_value(input, state);
}

enum {
    LOW_SLOTS_MASK = 0x7F, /* link slot mask bits 0-6 */
    HIGH_SLOT_BIT = 0x80,  /* link slot mask bit 7 */
    SLOT_CODE_NO_SLOTS = 2,
    SLOT_CODE_LOW_SLOTS = 4,
    SLOT_CODE_HIGH_SLOT = 8,
    QUERIED_HALFWORD_SLOT = 4 /* slot whose half-word is read when no slot bit is set */
};

/* Runs the current link state handler, then picks the slot code from the RFU
 * link slot mask. The handler's result is handed back through link_state_result. */
SlotModeResult probe_slot_mode(u32 rfu_status, u32 handler_context, Rec_debounce_input_value_state *debounce_state,
                               u32 *link_state_result) {
    *link_state_result = update_link_state_ho_803E114(handler_context);

    u32 slot_mask = call_rfu_getLinkSlotMask_sub_803E018(rfu_status);

    u32 low_slots = slot_mask & LOW_SLOTS_MASK;
    if (low_slots != 0) {
        return (SlotModeResult){SLOT_CODE_LOW_SLOTS, low_slots};
    }

    u32 high_slot = slot_mask & HIGH_SLOT_BIT;
    if (high_slot != 0) {
        return (SlotModeResult){SLOT_CODE_HIGH_SLOT, high_slot};
    }

    /* No slot bits: query the slot half-word. */
    SlotHalfwordResult halfword = slot_halfword_for_mode(QUERIED_HALFWORD_SLOT);
    if (halfword.not_found != 0) {
        return (SlotModeResult){SLOT_CODE_NO_SLOTS, halfword.not_found};
    }

    /* The half-word was found: debounce it as an input value. */
    u32 debounced = call_t3_debounceInputValue(halfword.value, debounce_state);
    return (SlotModeResult){SLOT_CODE_NO_SLOTS, debounced};
}

Next link_runStateHandlerAndGetSlotCode_803E018(void) {
    u32 link_state_result;
    SlotModeResult res = probe_slot_mode(R0, R9, G(Rec_debounce_input_value_state, R7), &link_state_result);
    R0 = res.mode;
    R3 = link_state_result;
    RETURN_TO_CALLER();
}

/* ── ho_803E114 ── */
/* register form: the handler is reached through a jump-table address, takes its
 * work-area and state pointers in r5/r7, and may trash r4-r9, which this
 * dispatcher must hand back to its caller unchanged. */
static void call_link_state_handler(u32 handler) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;

    R0 = handler;
    R1 = A_jt_803E138;
    R3 = saved_r9;
    R5 = A_byte_200DD10;
    R7 = A_eLinkState;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
}

/* Run the handler for the current link state.
 * Returns the caller's r9, which the original leaves behind in r3. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 update_link_state_ho_803E114(u32 caller_r9) {
    u32 kept_r9 = R9;
    /* the guest calls below take these registers from here */
    R9 = caller_r9;
    /* The first byte of eLinkState is a byte offset into the handler table. */
    u32 state_offset = eLinkState.State;
    u32 handler = jt_803E138[state_offset / sizeof(*jt_803E138)];

    call_link_state_handler(handler);
    u32 closed_result = caller_r9;
    R9 = kept_r9;
    return closed_result;
}

Next ho_803E114(void) {
    R3 = update_link_state_ho_803E114(R9);
    RETURN_TO_CALLER();
}

/* ── link_copyFieldsToRecord60_803E154 ── */
/* Record type tag stored at offset 0 of a link record (halfword 0x60). */
enum { LINK_RECORD_TYPE = 0x60 };

/* Copies four fields from the source record into the destination record, then writes the link record
 * type tag at offset 0. */
void copy_record_fields(Rec_copy_record_fields_dst *dst, Rec_copy_record_fields_src *src) {
    dst->unk_04 = src->unk_1C;
    dst->unk_02 = src->unk_0A;
    dst->unk_0C = src->unk_44;
    dst->unk_08 = src->unk_20;
    dst->unk_00 = LINK_RECORD_TYPE;
}

Next link_copyFieldsToRecord60_803E154(void) {
    copy_record_fields(G(Rec_copy_record_fields_dst, R5), G(Rec_copy_record_fields_src, R7));
    RETURN_TO_CALLER();
}

/* ── link_dispatchCopyByStateByte2_803E16C ── */
BlockCopy copy_block_16(u16 *dst, LinkState *obj);
u32 copy_eight_halfwords(LinkState *base, u16 *dst);

/* Entries of the handler table, by the link state's type byte. */
enum {
    TYPE_BLOCK_COPY_LOW = 0,
    TYPE_HALFWORD_COPY_A = 1,
    TYPE_HALFWORD_COPY_B = 2,
    TYPE_HALFWORD_COPY_C = 3,
    TYPE_HALFWORD_COPY_D = 4,
    TYPE_BLOCK_COPY_HIGH = 5,
    LINK_COPY_SIZE_BYTES = 16
};

/* Start of the link state, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[1];
    u8 copyType;
} LinkCopyTypeRecord;

/* Copy the link state's 16-byte block to dst with the handler for its type byte.
 * Types 0 and 5 use one copy routine, types 1-4 the other.
 * Returns what the chosen handler leaves as its second result. */
u32 run_type_handler_sub_803E16C(LinkState *link, u16 *dst, u32 unhandled_result) {
    u32 result = unhandled_result;

    switch (((LinkCopyTypeRecord *)link)->copyType) {
    case TYPE_BLOCK_COPY_LOW:
    case TYPE_BLOCK_COPY_HIGH:
        copy_block_16(dst, link);
        result = LINK_COPY_SIZE_BYTES;
        break;
    case TYPE_HALFWORD_COPY_A:
    case TYPE_HALFWORD_COPY_B:
    case TYPE_HALFWORD_COPY_C:
    case TYPE_HALFWORD_COPY_D:
        result = copy_eight_halfwords(link, dst);
        break;
    default:
        break; /* past the table: out of domain */
    }
    return result;
}

/* link_dispatchCopyByStateByte2_803E16C(r7 = link state, r5 = destination buffer) -> r2 as the handler leaves it */
Next link_dispatchCopyByStateByte2_803E16C(void) {
    R2 = run_type_handler_sub_803E16C(G(LinkState, R7), G(u16, R5), R2);
    RETURN_TO_CALLER();
}

/* ── link_copy16BytesFromPtr34_803E198 ── */
/* link_copy16BytesFromPtr34_803E198: copies the link state's 16-byte source block, halfword by halfword, to dst. */
#define BLOCK_COPY_BYTES     0x10
#define BLOCK_COPY_HALFWORDS (BLOCK_COPY_BYTES / sizeof(u16))

BlockCopy copy_block_16(u16 *dst, LinkState *obj) {
    BlockCopy result;
    u16 *dest = dst;
    u16 *source;
    u32 i;

    result.source = (u16 *)obj->BlockSourcePtr;
    source = result.source;
    result.last_halfword = 0;
    for (i = 0; i < BLOCK_COPY_HALFWORDS; i++) {
        result.last_halfword = source[i];
        dest[i] = result.last_halfword;
    }
    return result;
}

Next link_copy16BytesFromPtr34_803E198(void) {
    copy_block_16(G(u16, R5), G(LinkState, R7));
    R2 = BLOCK_COPY_BYTES;
    RETURN_TO_CALLER();
}

/* ── link_copy16BytesFromPtr34_803E1AC ── */
/* Copies eight halfwords (0x10 bytes) from the link state's block source buffer to dst. */

enum { BLOCK_HALFWORDS = 8 };

/* Returns the number of bytes copied. */
u32 copy_eight_halfwords(LinkState *base, u16 *dst) {
    const u16 *src = ((u16 *)base->BlockSourcePtr);
    u16 *out = dst;
    u32 count = 0;

    /* Always runs at least once; the length is fixed. */
    do {
        out[count] = src[count];
        count++;
    } while (count < BLOCK_HALFWORDS);

    return count * sizeof(u16);
}

Next link_copy16BytesFromPtr34_803E1AC(void) {
    u32 res = copy_eight_halfwords(G(LinkState, R7), G(u16, R5));
    R2 = res;
    RETURN_TO_CALLER();
}

/* ── linkState_write0x62Record_803E1C0 ── */
enum {
    LINK_ENTRY_TYPE = 0x62 /* type halfword heading the entry built from the link state */
};

/* Copy the link state's parameters into the entry, then set the entry's type. */
void init_entry_62(Rec_init_entry_62_entry *entry, LinkState *source) {
    entry->unk_02 = source->LinkModeId;
    entry->unk_04 = source->Unk_1c;
    entry->unk_00 = LINK_ENTRY_TYPE;
}

Next linkState_write0x62Record_803E1C0(void) {
    init_entry_62(G(Rec_init_entry_62_entry, R5), G(LinkState, R7));
    RETURN_TO_CALLER();
}

/* ── linkState_write62At8_803E1D0 ── */
/* Tag written at dst+8 by linkState_write62At8_803E1D0. */
enum { LINK_STATE_RECORD_TAG = 0x62 };

/* Copies a 16-bit field from src+0xA to dst+2 and a 32-bit field from src+0x1C to dst+4, then writes
 * the record tag to dst+8. */
void copy_entry_fields(Rec_copy_entry_fields_dst *dst, LinkState *src) {
    dst->unk_02 = src->LinkModeId;
    dst->unk_04 = src->Unk_1c;
    dst->unk_08 = LINK_STATE_RECORD_TAG;
}

Next linkState_write62At8_803E1D0(void) {
    copy_entry_fields(G(Rec_copy_entry_fields_dst, R5), G(LinkState, R7));
    RETURN_TO_CALLER();
}

/* ── linkState_countdownAndClearBuffer_803E1E0 ── */
enum {
    LINK_STATE_COUNTDOWN_DONE = 4, /* link state entered when the countdown expires */
    CLEARED_HALFWORDS = 8          /* length of the buffer that is zeroed each call */
};

/* Tick the link countdown, advancing the link state when it expires, then clear the buffer.
 * Returns the number of bytes cleared. */
u32 tick_countdown_and_clear(u16 *buffer, LinkState *state) {
    if (--state->StateCountdown == 0) {
        state->State = LINK_STATE_COUNTDOWN_DONE;
    }

    u32 index;
    for (index = 0; index < CLEARED_HALFWORDS; index++) {
        buffer[index] = 0;
    }
    return index * sizeof(*buffer);
}

Next linkState_countdownAndClearBuffer_803E1E0(void) {
    R2 = tick_countdown_and_clear(G(u16, R5), G(LinkState, R7));
    RETURN_TO_CALLER();
}

/* ── battle_linkStateDispatch_803E200 ── */
/* battle_linkStateDispatch_803E200: flag the link state active, then call the handler table entry
 * selected by the state byte. The original indexes the table with the raw byte
 * (ldr r0, [r1, r0]), not byte * 4, so the port reads LD32(table + index) too.
 * r4-r7 and lr are restored after the handler returns, as the original's pop does. */

#define LINK_STATE_ACTIVE_OFF 0x5 /* eLinkState+0x5: active flag (eCamera.unk_55) */
#define LINK_STATE_INDEX_OFF  0x1 /* eLinkState+0x1: handler table index (eCamera.unk_51) */

/* register form: the handler is entered with r1 = handler table, r5 = unk_2009480
 * and r6 = eLinkState, as the original sets them. r4 and r7 reach the handler
 * unchanged. Afterwards r4-r7 and lr are written back to their entry values,
 * because the original's pop restores them. */
static u32 call_link_state_handler_sub_803E200(u32 handler, u32 return_lr, u32 entry_r4, u32 entry_r5, u32 entry_r6) {
    R1 = A_off_803E21C;
    R5 = A_unk_2009480;
    R6 = A_eLinkState;
    GUEST_CALL_ADDR(handler);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    LR = return_lr;
    return R0;
}

/* Set the active flag, pick the handler by the state byte, and call it.
 * Returns the handler's R0. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 dispatch_link_state(u32 return_lr, u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    u32 kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R7 = entry_r7;
    eLinkState.Unk_05 = 1;
    u32 index = LD8(A_eLinkState + LINK_STATE_INDEX_OFF);
    u32 handler = off_803E21C[index / sizeof(*off_803E21C)];
    u32 closed_result = call_link_state_handler_sub_803E200(handler, return_lr, entry_r4, entry_r5, entry_r6);
    R7 = kept_r7;
    return closed_result;
}

/* battle_linkStateDispatch_803E200(): no arguments; outputs are the handler's registers, left in place. */
Next battle_linkStateDispatch_803E200(void) {
    R0 = dispatch_link_state(LR, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_linkStateSubDispatch_803E234 ── */
/* Byte of the record in r6 that selects which handler to run. */
#define HANDLER_INDEX_OFFSET 2

/* register form: the handler is reached through a code address and must receive the
 * guest state the original sets up: r0 = handler, r1 = table, N/Z from the scaled index,
 * C cleared by the index shift and V as it was on entry. A handler may leave any of
 * these untouched and so pass them back to our caller. */
static void call_handler_sub_803E234(u32 handler, u32 table, u32 table_offset) {
    u32 overflow = OVERFLOW_FLAG() ? 1 : 0;

    R0 = handler;
    R1 = table;
    /* This addition never carries and reproduces the old V: 0 + 0, or 0x7FFFFFFF + 1. */
    SET_FLAGS_ADD(overflow * 0x7FFFFFFFu, overflow);
    SET_FLAGS_NZ(table_offset);
    GUEST_CALL_ADDR(handler);
}

/* Run the handler selected by the record's index byte. */
static void dispatch_by_index(Rec_dispatch_by_index_record *record) {
    u32 table_offset = record->unk_02 * 4;
    u32 handler = off_803E248[table_offset / sizeof(*off_803E248)];

    call_handler_sub_803E234(handler, A_off_803E248, table_offset);
}

/* battle_linkStateSubDispatch_803E234(r6 = record); all results are whatever the chosen handler leaves behind. */
Next battle_linkStateSubDispatch_803E234(void) {
    dispatch_by_index(G(Rec_dispatch_by_index_record, R6));
    RETURN_TO_CALLER();
}

/* ── battle_linkStateReturnZero_803E260 ── */
/* battle_linkStateReturnZero_803E260: returns 0 to its caller. */
u32 return_zero(void) {
    return 0;
}

/* battle_linkStateReturnZero_803E260(lr) -> r0 = 0, flags nz from r0 */
Next battle_linkStateReturnZero_803E260(void) {
    R0 = return_zero();
    RETURN_TO_CALLER();
}

/* ── link_dispatchRecordCheck_803E268 ── */
/* register form: The state handler takes its context in r4 and may change r4-r7. */
static u32 call_state_handler_sub_803E268(u32 handler, u32 table, u32 context) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 savedLR = LR;

    R0 = handler;
    R1 = table;
    R4 = context;
    LR = 0x0803E276;
    GUEST_CALL_ADDR(handler);

    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    LR = savedLR;
    return R0;
}

u32 run_current_state(void) {
    /* The state byte is a byte offset into the handler table. */
    u8 stateOffset = byte_200F361;
    u32 handler = off_803E280[stateOffset / sizeof(*off_803E280)];
    return call_state_handler_sub_803E268(handler, A_off_803E280, A_eStruct200F360);
}

Next link_dispatchRecordCheck_803E268(void) {
    R0 = run_current_state();
    RETURN_TO_CALLER();
}

/* ── link_checkRecordStage0_803E288 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkStateByteCompare read_link_state_bytes(void);
typedef struct {
    u32 b;
    u32 base;
    bool z;
    bool n;
    bool v;
} call_link_compareStateBytes_result;
/* generated wrapper: link_compareStateBytes calls its typed function read_link_state_bytes directly (C values, no guest registers) */
static inline call_link_compareStateBytes_result call_link_compareStateBytes(void) {
    LinkStateByteCompare result = read_link_state_bytes();
    return (call_link_compareStateBytes_result){
        result.b, result.base, (u32)result.a == (u32)result.b, (s32)((u32)result.a - (u32)result.b) < 0,
        ((((u32)result.a ^ (u32)result.b) & ((u32)result.a ^ ((u32)result.a - (u32)result.b))) >> 31) != 0};
}

u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState);
/* generated wrapper: link_resetStateAndInit_803E89C calls its typed function link_reset_state_and_init directly (C values, no guest registers) */
static inline u32 call_link_resetStateAndInit_803E89C_sub_803E288(void) {
    return link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
}

enum {
    PACKET_ROW_BYTES = 8,
    PACKET_COLUMNS = 4,
    LINK_COMMAND_HANDSHAKE = 0x60,
    LINK_COMMAND_RESET = 0x62,
    LINK_STATE_AFTER_RESET_REQUEST = 8,
    HANDSHAKE_FIRST_PLAYER_BIT = 0x2000,
    HANDSHAKE_SECOND_PLAYER_BIT = 0x1000,
    ALTERNATE_GAME_ID = 0x4252424A
};

/* layout as this function uses it: rows of one halfword per player */
typedef struct {
    u16 Command[PACKET_COLUMNS];
    u16 Handshake[PACKET_COLUMNS];
    u16 GameIdLow[PACKET_COLUMNS];
    u16 GameIdHigh[PACKET_COLUMNS];
} LinkHandshakePackets;

typedef struct {
    u32 status;
    u32 remaining;
    u32 maskOrStride;
} LinkHandshakeResult;

/* Check the players' handshake packets; status is 0 on success or after a reset request, else 1. */
static LinkHandshakeResult check_link_handshake(Rec_check_link_handshake_destination *destination,
                                                const LinkHandshakePackets *packets, LinkState *linkState,
                                                u32 playerCount) {
    call_link_compareStateBytes_result comparison = call_link_compareStateBytes();

    /* Fail at once if the first link state byte compares greater than the second. */
    if (!comparison.z && comparison.n == comparison.v) {
        return (LinkHandshakeResult){1, comparison.base, PACKET_ROW_BYTES};
    }

    /* Every player must send the handshake command; a reset request restarts the link. */
    s32 remaining = playerCount;
    u32 column = 0;
    do {
        u16 command = packets->Command[column];
        if (command == LINK_COMMAND_RESET) {
            linkState->State = LINK_STATE_AFTER_RESET_REQUEST;
            call_link_resetStateAndInit_803E89C_sub_803E288();
            return (LinkHandshakeResult){0, remaining, PACKET_ROW_BYTES};
        }
        if (command != LINK_COMMAND_HANDSHAKE) {
            return (LinkHandshakeResult){1, remaining, PACKET_ROW_BYTES};
        }
        column++;
    } while (remaining-- > 1);

    /* Validate the player-specific handshake bits. */
    u16 handshake;
    remaining = playerCount;
    column = 0;
    do {
        handshake = packets->Handshake[column];
        u32 playerBits = dword_803E344[column] & handshake;
        if (playerBits != HANDSHAKE_FIRST_PLAYER_BIT && playerBits != HANDSHAKE_SECOND_PLAYER_BIT) {
            return (LinkHandshakeResult){1, remaining, playerBits};
        }
        column++;
    } while (remaining-- > 1);

    /* Keep the last player's handshake halfword. */
    destination->unk_04 = handshake;

    /* Each player's game ID is split across the low and high rows. */
    remaining = playerCount;
    column = 0;
    do {
        u32 gameId = packets->GameIdLow[column];
        u32 gameIdHigh = packets->GameIdHigh[column];
        gameId |= gameIdHigh << 16;
        if (gameId != linkState->Unk_1c && gameId != ALTERNATE_GAME_ID) {
            return (LinkHandshakeResult){1, remaining, PACKET_ROW_BYTES};
        }
        column++;
    } while (remaining-- > 1);

    linkState->Unk_0e = 1;
    return (LinkHandshakeResult){0, remaining, PACKET_ROW_BYTES};
}

Next link_checkRecordStage0_803E288(void) {
    LinkHandshakeResult result = check_link_handshake(G(Rec_check_link_handshake_destination, R4),
                                                      G(LinkHandshakePackets, R5), G(LinkState, R6), R7);
    R0 = result.status;
    R2 = result.remaining;
    R3 = result.maskOrStride;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordStage4_803E34C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState);
typedef struct {
    u32 result;
    u32 value;
    bool c;
    bool v;
} call_link_resetStateAndInit_803E89C_result_sub_803E34C;
/* generated wrapper: link_resetStateAndInit_803E89C calls its typed function link_reset_state_and_init directly (C values, no guest registers) */
static inline call_link_resetStateAndInit_803E89C_result_sub_803E34C call_link_resetStateAndInit_803E89C_sub_803E34C(
    void) {
    u32 result = link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
    return (call_link_resetStateAndInit_803E89C_result_sub_803E34C){result, A_eLinkState, false, false};
}

/* link_checkRecordStage4_803E34C: 0803E34C-0803E40C THUMB, bn6f asm03_1_1.s:11405
 * Checks a received record, a table of halfword columns in rows 8 bytes apart, against the
 * link state block. Returns 0 on success or after a reset marker, and 1 when a check fails.
 *
 * Known gap: the original's bl to link_resetStateAndInit leaves its own return address
 * (0x0803E3FD) as the link address on the reset path, but the function then pops the saved
 * entry address and returns there. This port reports the entry address for that path. */

enum {
    ROW_BYTES = 8, /* distance between two rows of the record */
    ROW_HALFWORDS = ROW_BYTES / 2,

    MARKER_ROW = 0,
    FLAG_ROW = 1,
    KEY_ROW = 2,          /* rows 2 and 3 hold the low and high key halves */
    FIRST_SAVED_ROW = 4,  /* rows 4 and 5 */
    SECOND_SAVED_ROW = 6, /* rows 6 and 7 */
    SAVED_COLUMN = 1,

    MARK_NORMAL = 0x60,          /* per-column marker that lets the scan continue */
    MARK_RESET = 0x62,           /* marker that resets the link */
    REQUIRED_FLAG_BITS = 0x1010, /* each flag entry needs at least one of these bits */
    MATCH_WORD = 0x4252424A,     /* key accepted in place of the link's own */
    UPPER_HALF_MASK = 0xFFFF0000,

    LINK_STATE_RESET_link_checkRecordStage4_803E34C = 8,
    LINK_STATE_STEP_link_checkRecordStage4_803E34C = 4,
    RECORD_PASSED_MARK = 2,

    CHECK_PASSED = 0,
    CHECK_FAILED = 1
};

/* The halfwords of one column in two adjacent rows form a 32-bit value, low half first. */
static u32 read_column_word(const u16 *upper) {
    return upper[0] | (upper[ROW_HALFWORDS] << 16);
}

RecordCheck check_link_record(const u16 *record, u32 column_count, LinkState *link) {
    const u16 *column;
    u32 remaining, key, second_word, state;

    /* Pass 1: each marker must be MARK_NORMAL; MARK_RESET resets the link. */
    column = record;
    remaining = column_count;
    do {
        u32 mark = column[MARKER_ROW * ROW_HALFWORDS];
        if (mark == MARK_RESET) {
            link->State = LINK_STATE_RESET_link_checkRecordStage4_803E34C;
            call_link_resetStateAndInit_803E89C_sub_803E34C();
            return (RecordCheck){CHECK_PASSED, remaining, ROW_BYTES};
        }
        if (mark != MARK_NORMAL) {
            return (RecordCheck){CHECK_FAILED, remaining, ROW_BYTES};
        }
        column++;
    } while ((s32)remaining-- > 1);

    /* Pass 2: each entry of the flag row must have a required bit. */
    column = record;
    remaining = column_count;
    do {
        if ((column[FLAG_ROW * ROW_HALFWORDS] & REQUIRED_FLAG_BITS) == 0) {
            return (RecordCheck){CHECK_FAILED, remaining, REQUIRED_FLAG_BITS};
        }
        column++;
    } while ((s32)remaining-- > 1);

    /* Pass 3: each key word must equal the link's word or MATCH_WORD. */
    column = record;
    remaining = column_count;
    do {
        key = read_column_word(&column[KEY_ROW * ROW_HALFWORDS]);
        if (key != link->Unk_1c && key != MATCH_WORD) {
            return (RecordCheck){CHECK_FAILED, remaining, ROW_BYTES};
        }
        column++;
    } while ((s32)remaining-- > 1);

    /* Success: keep two words of the record, advance the link state and mark it passed. */
    column = &record[SAVED_COLUMN];
    ((Rec_sync_battle_object_obj *)link)->unk_20 = read_column_word(&column[FIRST_SAVED_ROW * ROW_HALFWORDS]);
    second_word = read_column_word(&column[SECOND_SAVED_ROW * ROW_HALFWORDS]);
    link->Unk_40 = second_word;
    state = ((Rec_sync_battle_object_obj *)link)->unk_01 + LINK_STATE_STEP_link_checkRecordStage4_803E34C;
    ((Rec_sync_battle_object_obj *)link)->unk_01 = state;
    link->State = state;
    link->Unk_0e = RECORD_PASSED_MARK;

    return (RecordCheck){CHECK_PASSED, remaining, ROW_BYTES};
}

/* link_checkRecordStage4_803E34C(r5 = record, r6 = link state, r7 = column count) -> r0..r3 */
Next link_checkRecordStage4_803E34C(void) {
    RecordCheck check = check_link_record(G(u16, R5), R7, G(LinkState, R6));
    R0 = check.status;
    R2 = check.columns_left;
    R3 = check.row_step_or_mask;
    RETURN_TO_CALLER();
}

/* ── link_dispatchByByte1_803E40C ── */
/* register form: calls a code address read from a table, so the target is only known at run time.
 * Sets the registers the original sets before its `mov lr, pc; bx r0`. The original pushes r4 on
 * entry and pops it on return, so the caller's r4 is saved here and written back after the call. */
static void call_status_handler(u32 handler, u32 table_base, u32 struct_ptr) {
    u32 saved_r4 = R4;
    R0 = handler;
    R1 = table_base;
    R4 = struct_ptr;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* Calls the handler selected by byte_200F361: the table at off_803E424 is indexed by the
 * raw byte (not scaled by 4), as the original's `ldr r0, [r1, r0]` does. */
void call_selected_handler_link_dispatchByByte1_803E40C(void) {
    u32 index = LD8(A_byte_200F361);
    u32 handler = LD32(A_off_803E424 + index);
    call_status_handler(handler, A_off_803E424, A_eStruct200F360);
}

/* link_dispatchByByte1_803E40C: 0803E40C-0803E428 THUMB, bn6f asm03_1_1.s:11514
 *   inputs:  nz c v r2 r3 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers: -
 *   preserved: r4 r5 r6 r7 */
Next link_dispatchByByte1_803E40C(void) {
    call_selected_handler_link_dispatchByByte1_803E40C();
    RETURN_TO_CALLER();
}

/* ── link_checkSlotDataAndAdvance_803E428 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
typedef struct {
    u32 flag_value;
    u32 table_address;
} call_battle_getTimerEnableFlag_result_sub_803E428;
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline call_battle_getTimerEnableFlag_result_sub_803E428 call_battle_getTimerEnableFlag_sub_803E428(u32 index) {
    TimerEnableRead result = read_timer_enable_flag((u8)index);
    return (call_battle_getTimerEnableFlag_result_sub_803E428){result.flag_value, result.table_address};
}

u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C_sub_803E428(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

u32 scan_enabled_slots(u32 base);

u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState);
typedef struct {
    u32 result;
    LinkState *value;
} call_link_resetStateAndInit_803E89C_result_sub_803E428;
/* generated wrapper: link_resetStateAndInit_803E89C calls its typed function link_reset_state_and_init directly (C values, no guest registers) */
static inline call_link_resetStateAndInit_803E89C_result_sub_803E428 call_link_resetStateAndInit_803E89C_sub_803E428(
    void) {
    u32 result = link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
    return (call_link_resetStateAndInit_803E89C_result_sub_803E428){result, &eLinkState};
}

/* Check the link data received from every player slot and, if consistent, latch it.
 * The buffer holds rows of one u16 per slot. */
enum {
    LINK_CHECK_OK = 0,
    LINK_CHECK_NOT_READY = 1,
    LINK_CHECK_DESYNC = 2,

    LINK_ROW_SLOTS = 4,
    LINK_ROW_COUNT = 8,
    LINK_ROW_BYTES = LINK_ROW_SLOTS * sizeof(u16),

    ROW_COMMAND = 0,
    ROW_MODE_ID = 1,
    ROW_WORD_LOW = 2,
    ROW_WORD_HIGH = 3,
    ROW_FIRST_LATCH_LOW = 4,
    ROW_FIRST_LATCH_HIGH = 5,
    ROW_SECOND_LATCH_LOW = 6,
    ROW_SECOND_LATCH_HIGH = 7,

    REQUIRED_READY_SLOTS = 2,
    COMMAND_DATA = 0x60,
    COMMAND_RESET = 0x62,
    LINK_STATE_RESET = 8,
    LINK_STATE_STEP = 4,
    LINK_LATCHED_UNK_0E = 2
};

/* layout as this function uses it */
typedef struct {
    u16 rows[LINK_ROW_COUNT][LINK_ROW_SLOTS];
} LinkReceiveBuffer;

/* layout as this function uses it: the gap of LinkState that starts at its pad_20 */
typedef struct {
    u32 FirstLatchedWord;
    u8 pad_04[0xC];
    u32 unk_10;
} LinkLatchGap;

static LinkCheckResult_sub_803E428 link_check_result(u32 status, u32 detail, u32 slot, u32 compared) {
    LinkCheckResult_sub_803E428 result = {status, detail, slot, compared};
    return result;
}

static LinkCheckResult_sub_803E428 link_check_received_data(u32 bufferAddress, const LinkReceiveBuffer *buffer,
                                                            LinkState *linkState, u32 slotCount, u32 entrySlot) {
    u32 slot = 0;
    u32 readyCount = 0;
    u32 timerTableAddress;
    u32 rowOffset;
    bool resetRequested = false;

    /* every slot must have a nonzero timer flag, and exactly two must be 1 */
    do {
        call_battle_getTimerEnableFlag_result_sub_803E428 timer = call_battle_getTimerEnableFlag_sub_803E428(slot);
        timerTableAddress = timer.table_address;
        if (timer.flag_value == 1) {
            readyCount++;
        }
        if (timer.flag_value == 0) {
            return link_check_result(LINK_CHECK_NOT_READY, timerTableAddress, entrySlot, LINK_ROW_BYTES);
        }
        slot++;
    } while ((s32)slot < (s32)slotCount);

    if (readyCount != REQUIRED_READY_SLOTS) {
        return link_check_result(LINK_CHECK_NOT_READY, timerTableAddress, entrySlot, LINK_ROW_BYTES);
    }

    /* command row: each enabled slot sends the data command, or the reset command to request a reset */
    slot = 0;
    rowOffset = ROW_COMMAND * LINK_ROW_BYTES;
    do {
        if (!call_link_isSlotTimerEnabled_803E78C_sub_803E428(slot + 1)) {
            u32 command = buffer->rows[ROW_COMMAND][slot];
            if (command == COMMAND_RESET) {
                resetRequested = true;
                break;
            }
            if (command != COMMAND_DATA) {
                return link_check_result(LINK_CHECK_NOT_READY, rowOffset, slot, LINK_ROW_BYTES);
            }
        }
        slot++;
    } while ((s32)slot < (s32)slotCount);

    if (resetRequested) {
        /* reset the link, then carry on with the mode id check from this slot */
        call_link_resetStateAndInit_803E89C_result_sub_803E428 reset;
        linkState->State = LINK_STATE_RESET;
        reset = call_link_resetStateAndInit_803E89C_sub_803E428();
        rowOffset = reset.result;
        linkState = reset.value;
    } else {
        /* word rows: each enabled slot's word must match ours */
        slot = 0;
        rowOffset = ROW_WORD_LOW * LINK_ROW_BYTES;
        do {
            if (!call_link_isSlotTimerEnabled_803E78C_sub_803E428(slot + 1)) {
                u32 low = buffer->rows[ROW_WORD_LOW][slot];
                u32 high = buffer->rows[ROW_WORD_HIGH][slot];
                u32 received = low | (high << 16);
                if (received != linkState->Unk_1c) {
                    return link_check_result(LINK_CHECK_NOT_READY, rowOffset, slot, LINK_ROW_BYTES);
                }
            }
            slot++;
        } while ((s32)slot < (s32)slotCount);

        slot = 0;
        rowOffset = ROW_MODE_ID * LINK_ROW_BYTES;
    }

    /* mode id row: each enabled slot's halfword must match ours */
    do {
        if (!call_link_isSlotTimerEnabled_803E78C_sub_803E428(slot + 1)) {
            /* counted in halfwords from the start of the buffer, so it may run into later rows */
            u32 index = rowOffset / sizeof(u16) + slot;
            u32 received = buffer->rows[index / LINK_ROW_SLOTS][index % LINK_ROW_SLOTS];
            u32 expected = linkState->LinkModeId;
            if (received != expected) {
                return link_check_result(LINK_CHECK_DESYNC, rowOffset, slot, expected);
            }
        }
        slot++;
    } while ((s32)slot < (s32)slotCount);

    /* latch the two words sent by the other enabled slot */
    LinkLatchGap *latch = (LinkLatchGap *)linkState->pad_20;
    u32 column = (scan_enabled_slots(bufferAddress) - bufferAddress) / sizeof(u16);
    u32 low = buffer->rows[ROW_FIRST_LATCH_LOW][column];
    u32 high = buffer->rows[ROW_FIRST_LATCH_HIGH][column];
    latch->FirstLatchedWord = low | (high << 16);

    column = (scan_enabled_slots(bufferAddress) - bufferAddress) / sizeof(u16);
    low = buffer->rows[ROW_SECOND_LATCH_LOW][column];
    high = buffer->rows[ROW_SECOND_LATCH_HIGH][column];
    linkState->Unk_40 = low | (high << 16);

    /* advance the state */
    Rec_init_link_state_link_initState_obj *initView = (Rec_init_link_state_link_initState_obj *)linkState;
    u32 nextState = initView->unk_01 + LINK_STATE_STEP;
    initView->unk_01 = nextState;
    linkState->State = nextState;
    linkState->Unk_0e = LINK_LATCHED_UNK_0E;
    *(u16 *)&linkState->Unk_1c = 0; /* only the low halfword is cleared */
    latch->unk_10 = 0;

    return link_check_result(LINK_CHECK_OK, high << 16, slot, LINK_ROW_BYTES);
}

/* link_checkSlotDataAndAdvance_803E428(r5 = receive buffer, r6 = link state, r7 = slot count) -> r0 = status */
Next link_checkSlotDataAndAdvance_803E428(void) {
    u32 entryR6 = R6;
    LinkCheckResult_sub_803E428 result =
        link_check_received_data(R5, G(LinkReceiveBuffer, R5), G(LinkState, R6), R7, R2);
    R0 = result.status;
    R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── link_dispatchByByte1_803E548 ── */
/* Call the handler at `handler` through a code address, as the original's `mov lr, pc; bx r0` does.
 * The handler is entered with r0 = its address, r1 = the table base and r4 = the struct base.
 * register form: the handler reads these registers directly. r4 is restored afterwards because the
 * original's `pop {r4-r7,pc}` gives back the caller's r4. */
static void call_handler_at(u32 handler, u32 table_base, u32 struct_base) {
    u32 saved_r4 = R4;
    R0 = handler;
    R1 = table_base;
    R4 = struct_base;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* Run the handler selected by the byte at eStruct200F360+1. That byte is used as a raw
 * byte offset into the handler table at off_803E560 (the original's ldr [r1,r0] does not scale it). */
void run_selected_handler_link_dispatchByByte1_803E548(void) {
    u32 selector = LD8(A_eStruct200F360 + 1);
    u32 handler = off_803E560[selector / sizeof(*off_803E560)];
    call_handler_at(handler, A_off_803E560, A_eStruct200F360);
}

/* link_dispatchByByte1_803E548: calls the selected handler and returns to the caller.
 * Outputs are whatever the handler leaves; r4-r7 are restored as the original does on return. */
Next link_dispatchByByte1_803E548(void) {
    run_selected_handler_link_dispatchByByte1_803E548();
    RETURN_TO_CALLER();
}

/* ── link_dispatchStateByte2_803E564 ── */
/* register form: the state handler is called through a table address and receives
 * what the dispatch leaves behind: r0 = its own address, r1 = the table, and the
 * flags of `lsl r0, r0, #2` (N/Z of the offset, C clear, V as on entry). A handler
 * may leave any of these untouched for this function's callers. */
static void call_state_handler_sub_803E564(u32 handler, u32 table, u32 tableOffset) {
    /* Clear C while keeping V: 0x7FFFFFFF + 1 overflows without carry, 0 + 0 does neither. */
    u32 addend = OVERFLOW_FLAG() ? 1 : 0;

    SET_FLAGS_ADD(addend * 0x7FFFFFFF, addend);
    SET_FLAGS_NZ(tableOffset);
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state (byte at +2). */
static void run_object_state(Rec_run_object_state_object *object) {
    u32 tableOffset = object->unk_02 * 4;
    u32 handler = off_803E578[tableOffset / sizeof(*off_803E578)];

    call_state_handler_sub_803E564(handler, A_off_803E578, tableOffset);
}

/* link_dispatchStateByte2_803E564(r6 = object): all results are whatever the state handler leaves. */
Next link_dispatchStateByte2_803E564(void) {
    run_object_state(G(Rec_run_object_state_object, R6));
    RETURN_TO_CALLER();
}

/* ── link_returnZeroHandler_803E590 ── */
/* Returns 0. The original pushes r4-r7 and lr, sets r0 = 0, then pops r4-r7 and
 * returns through lr, so r4-r7 end unchanged and the only result is r0 = 0. */
static u32 zero_result(void) {
    return 0;
}

Next link_returnZeroHandler_803E590(void) {
    R0 = zero_result();
    RETURN_TO_CALLER();
}

/* ── link_receiveChecksummedBlock_803E598 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_and_checksum_bytes(u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base,
                             u32 dst_offset);
typedef struct {
    u32 dst_base;
    Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr;
    u32 src_base;
    LinkState *link;
    u32 dst_offset;
} call_e_updateChecksumCopy2_result;
/* generated wrapper: e_updateChecksumCopy2 calls its typed function copy_and_checksum_bytes directly (C values, no guest registers) */
static inline call_e_updateChecksumCopy2_result call_e_updateChecksumCopy2(
    u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base, LinkState *r6, u32 dst_offset) {
    copy_and_checksum_bytes(dst_base, checksum_ptr, src_base, dst_offset);
    return (call_e_updateChecksumCopy2_result){(u32)(uintptr_t)dst_base, checksum_ptr, (u32)(uintptr_t)src_base, r6,
                                               dst_offset};
}

enum {
    PACKET_START_MARKER = 0x61,
    CHUNK_BYTES = 0xE, /* bytes taken from each packet */
    BYTES_PER_COPY = 2,
    SOURCE_STRIDE = 8, /* distance between the byte pairs in a packet */
    BLOCK_DONE_STATUS = 8,
    BLOCK_DONE_UNK_0E = 4,
    CHECKSUM_MISMATCH = 0x20
};

/* layout as this function uses it: an incoming packet */
typedef struct {
    u8 pad_00[2];
    u16 Marker; /* 0x02: start marker of a transfer */
    u8 pad_04[6];
    u8 Data[]; /* 0x0A: first byte pair of the chunk */
} LinkBlockPacket;

/* layout as this function uses it: the block receive fields in gaps of LinkState */
typedef struct {
    u8 pad_00[1];
    u8 Status; /* 0x01 */
    u8 pad_02[0x1E];
    u32 BlockSize; /* 0x20 */
    u8 pad_24[4];
    u32 ReceivedBytes; /* 0x28 */
    u8 pad_2C[0xC];
    u8 *DestBuffer; /* 0x38 */
} LinkBlockFields;

typedef struct {
    u32 status;
    u32 markerOrBuffer;
    u32 stride;
} ReceiveResult;

/* Receive one chunk of a block transfer into the destination buffer and add it to the checksum.
 * The status is CHECKSUM_MISMATCH if the finished transfer fails its checksum, else 0. */
static ReceiveResult receive_transfer_chunk(u32 marker, u32 stride, LinkBlockPacket *packet, LinkState *link) {
    LinkBlockFields *block = (LinkBlockFields *)link;
    Rec_copy_and_checksum_bytes_checksum_ptr *checksum = (Rec_copy_and_checksum_bytes_checksum_ptr *)&eStruct200F360;
    ReceiveResult result;
    u8 *source;
    u32 offset, total, expected, actual;
    s32 remaining;

    result.status = 0;
    result.markerOrBuffer = marker;
    result.stride = stride;

    if (eStruct200F360 != 0) {
        return result;
    }

    if (byte_200F362 == 0) {
        /* wait for the start marker, then reset the checksum and write offset */
        result.markerOrBuffer = packet->Marker;
        if (result.markerOrBuffer != PACKET_START_MARKER) {
            return result;
        }
        byte_200F362 = 1;
        dword_200F368 = 0;
        block->ReceivedBytes = 0;
    }

    u8 *buffer = block->DestBuffer;
    result.markerOrBuffer = (uintptr_t)buffer;
    offset = block->ReceivedBytes;
    source = packet->Data;
    remaining = CHUNK_BYTES;
    do {
        call_e_updateChecksumCopy2(buffer, checksum, source, link, offset);
        source += SOURCE_STRIDE;
        offset += BYTES_PER_COPY;
        remaining -= BYTES_PER_COPY;
    } while (remaining != 0);
    result.stride = SOURCE_STRIDE;

    block->ReceivedBytes = offset;
    total = block->BlockSize;
    if ((s32)offset < (s32)total) {
        return result;
    }

    /* whole transfer received: verify the checksum */
    expected = link->Unk_40;
    actual = dword_200F368;
    block->Status = BLOCK_DONE_STATUS;
    link->Unk_0e = BLOCK_DONE_UNK_0E;
    if (expected != actual) {
        result.status = CHECKSUM_MISMATCH;
    }
    return result;
}

/* link_receiveChecksummedBlock_803E598(r5 = packet, r6 = link state) -> r0-r3 */
Next link_receiveChecksummedBlock_803E598(void) {
    ReceiveResult result = receive_transfer_chunk(R2, R3, G(LinkBlockPacket, R5), G(LinkState, R6));
    R0 = result.status;
    R2 = result.markerOrBuffer;
    R3 = result.stride;
    RETURN_TO_CALLER();
}

/* ── e_updateChecksumCopy2 ── */
/* Copies the two bytes at src_base[0..1] into dst_base[dst_offset..] and adds each
 * byte into the running 32-bit checksum stored at checksum_ptr + 8.
 * The original's first load of [r6,#0x28] and its tst are dead: r0 is overwritten
 * before use, and the struct pointer in r6 is not needed. */
#define CHECKSUM_COPY_BYTES 2

void copy_and_checksum_bytes(u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base,
                             u32 dst_offset) {
    for (u32 i = 0; i < CHECKSUM_COPY_BYTES; i++) {
        u8 byte = src_base[i];
        ST8((u32)(uintptr_t)dst_base + dst_offset + i, byte);
        checksum_ptr->unk_08 = checksum_ptr->unk_08 + byte;
    }
}

/* Register-level entry point: the original restores r0-r7 with its pop, so only
 * memory changes are visible to callers. */
Next e_updateChecksumCopy2(void) {
    copy_and_checksum_bytes(G(u8, R2), G(Rec_copy_and_checksum_bytes_checksum_ptr, R4), G(u8, R5), R7);
    RETURN_TO_CALLER();
}

/* ── link_receiveChecksummedBlock_803E628 ── */
u32 scan_enabled_slots(u32 base);
u32 select_link_mode(void);
void copy_and_checksum_bytes(u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base,
                             u32 dst_offset);

enum {
    TRANSFER_START_COMMAND = 0x61,
    PACKET_HEADER_SIZE = 8,
    PACKET_GROUP_SIZE = 8,
    PACKET_PAYLOAD_SIZE = 14,
    BYTES_PER_COPY_link_receiveChecksummedBlock_803E628 = 2,
    CHECKSUM_ERROR = 0x20,
    STATE_BLOCK_RECEIVED = 8,
    BLOCK_RECEIVED_TIMER = 4
};

/* Block transfer fields that lie in the padding of LinkState; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1];
    u8 TaskState; /* 0x01 */
    u8 pad_02[0x1E];
    u32 Size; /* 0x20: total bytes to receive */
    u8 pad_24[0x4];
    u32 Received; /* 0x28: bytes received so far */
    u8 pad_2C[0xC];
    u8 *DestMode0;     /* 0x38: destination address when the link mode selector is 0 */
    u8 *DestOtherMode; /* 0x3C: destination address otherwise */
} LinkBlockTransfer;

typedef struct {
    u32 status;
    u32 count_or_checksum; /* payload counter, or the running checksum once the transfer is complete */
    u32 command_or_status; /* the ignored command, or the status */
    u32 source_stride;     /* unchanged if the packet was ignored */
} ReceiveStepResult;

/* Receive one packet of a link data transfer.
 * Returns status 0x20 if the finished transfer fails its checksum, else 0.
 * The previous count and stride are handed back unchanged when the packet is ignored. */
static ReceiveStepResult receive_transfer_packet(u16 *buffer, LinkState *link, u32 previousCount, u32 previousStride) {
    ReceiveStepResult result;
    u32 bufferAddress = (uintptr_t)buffer;
    /* the halfword of the other player's slot within the buffer */
    u16 *packet = buffer + (scan_enabled_slots(bufferAddress) - bufferAddress) / sizeof(u16);
    Rec_copy_and_checksum_bytes_checksum_ptr *checksum = (Rec_copy_and_checksum_bytes_checksum_ptr *)&eStruct200F360;
    LinkBlockTransfer *block = (LinkBlockTransfer *)link;
    u32 offset, status, countOrChecksum;
    u8 *dest, *source;
    s32 bytesLeft;

    if (byte_200F362 == 0) {
        /* Not receiving yet: ignore everything but the start packet. */
        u32 command = *packet;
        if (command != TRANSFER_START_COMMAND) {
            result.status = 0;
            result.count_or_checksum = previousCount;
            result.command_or_status = command;
            result.source_stride = previousStride;
            return result;
        }
        byte_200F362 = 1;
        dword_200F368 = 0; /* running checksum */
        block->Received = 0;
    }

    if (select_link_mode() != 0) {
        dest = block->DestOtherMode;
    } else {
        dest = block->DestMode0;
    }

    offset = block->Received;
    source = (u8 *)packet + PACKET_HEADER_SIZE;

    /* Copy the payload a halfword at a time, updating the checksum. */
    for (bytesLeft = PACKET_PAYLOAD_SIZE; bytesLeft != 0;
         bytesLeft -= BYTES_PER_COPY_link_receiveChecksummedBlock_803E628) {
        copy_and_checksum_bytes(dest, checksum, source, offset);
        source += PACKET_GROUP_SIZE; /* same halfword slot of the next group */
        offset += BYTES_PER_COPY_link_receiveChecksummedBlock_803E628;
    }
    block->Received = offset;

    status = 0;
    countOrChecksum = bytesLeft;
    if ((s32)offset >= (s32)block->Size) {
        /* Transfer complete: verify it and move the task on. */
        u32 expected = link->Unk_40;
        countOrChecksum = checksum->unk_08;
        if (expected != countOrChecksum) {
            status = CHECKSUM_ERROR;
        }
        block->TaskState = STATE_BLOCK_RECEIVED;
        link->Unk_0e = BLOCK_RECEIVED_TIMER;
    }

    result.status = status;
    result.count_or_checksum = countOrChecksum;
    result.command_or_status = status;
    result.source_stride = PACKET_GROUP_SIZE;
    return result;
}

/* link_receiveChecksummedBlock_803E628(r5 = packet buffer, r6 = transfer task) -> r0 = status */
Next link_receiveChecksummedBlock_803E628(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    ReceiveStepResult result = receive_transfer_packet(G(u16, R5), G(LinkState, R6), R1, R3);
    R0 = result.status, R1 = result.count_or_checksum;
    R2 = result.command_or_status, R3 = result.source_stride;
    R4 = savedR4, R5 = savedR5, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── link_enterLoc803E6A4_803E69C ── */
/* link_enterLoc803E6A4_803E69C: push {r4-r7,lr}; nop; b loc_803E6A4
 *
 * A tail branch into loc_803E6A4. The push builds the frame that the target pops
 * on return, so the target's return goes straight to the original caller. The nop
 * does nothing and is dropped.
 *
 * Open problems:
 * - loc_803E6A4 has no A_ macro in this port, so its address is written as a literal.
 *   Confirm the Thumb address and bit convention against GUEST_CALL_ADDR.
 * - The branch is made through a call helper, which the checker treats as clobbering
 *   r8-r12. The original's target may change those too, but this port cannot restore
 *   them after a jump that never returns. The checker will likely still flag r8-r12
 *   until loc_803E6A4 is ported and its effects are known.
 * - The frame layout assumes the target pops {r4-r7,pc} exactly as the push left it. */

/* Push r4-r7 and lr onto the guest stack for loc_803E6A4 to pop.
 * register form: the frame is written to the guest stack at SP, so SP is moved directly. */
static void push_tail_frame(u32 r4, u32 r5, u32 r6, u32 r7, u32 lr) {
    SP -= 20;
    ST32(SP, r4);
    ST32(SP + 4, r5);
    ST32(SP + 8, r6);
    ST32(SP + 12, r7);
    ST32(SP + 16, lr);
}

/* Jump to loc_803E6A4 by address. The target returns to the caller through the pushed frame,
 * so control does not come back here.
 * register form: a Thumb tail jump with no C equivalent until loc_803E6A4 is ported. */
static void tail_jump_to_loc_803E6A4(void) {
    GUEST_CALL(loc_803E6A4);
}

/* r4-r8 and lr are inputs. The frame is pushed, then control moves to loc_803E6A4. */
Next link_enterLoc803E6A4_803E69C(void) {
    push_tail_frame(R4, R5, R6, R7, LR);
    tail_jump_to_loc_803E6A4();
    RETURN_TO_CALLER();
}

/* ── link_splitSlotHalfwords_803E6A2 ── */
enum {
    LINK_SLOTS = 4,
};

/* One record of the interleaved source: a halfword for each link slot.
 * Layout as this function uses it. */
typedef struct {
    u16 halfword[LINK_SLOTS];
} LinkSlotRecord;

/* Transfer control, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x20];
    u32 ByteCount; /* bytes to write to each destination */
    u8 pad_24[0x14];
    u16 *FirstDest;
    u16 *SecondDest;
} LinkSlotTransfer;

u32 slot_timer_enabled(u32 slot);

typedef struct {
    u32 secondOffset;  /* byte offset of the second slot within a record */
    u32 lastHalfword;  /* last halfword copied */
    u16 *firstDestEnd; /* end of the first destination buffer */
    u32 lastRemaining; /* byte count before the final subtraction (for C/V) */
} LinkSlotCopyResult;

/* Pick two link slots with an enabled timer, then split their halfwords out of
 * the interleaved source into the two destination buffers of the transfer. */
static LinkSlotCopyResult copy_enabled_link_slots(const LinkSlotRecord *src, LinkSlotTransfer *transfer) {
    LinkSlotCopyResult result;
    u32 firstSlot = 0;
    u32 secondSlot = 0;
    bool foundFirst = false;

    /* The first enabled slot feeds buffer 1; the last of any others feeds buffer 2. */
    for (u32 slot = 0; slot < LINK_SLOTS; slot++) {
        if (slot_timer_enabled(slot + 1) == 0) { /* slot numbers are 1-based */
            continue;
        }
        if (!foundFirst) {
            firstSlot = slot;
            foundFirst = true;
        } else {
            secondSlot = slot;
        }
    }

    u16 *firstDest = transfer->FirstDest;
    u16 *secondDest = transfer->SecondDest;
    u32 remaining = transfer->ByteCount;
    u32 halfword;
    u32 before;

    /* Always copies at least one halfword to each buffer. */
    do {
        *firstDest = src->halfword[firstSlot];
        halfword = src->halfword[secondSlot];
        *secondDest = halfword;
        src++;
        firstDest++;
        secondDest++;
        before = remaining;
        remaining -= sizeof(u16);
    } while ((s32)before > (s32)sizeof(u16));

    result.secondOffset = secondSlot * sizeof(u16);
    result.lastHalfword = halfword;
    result.firstDestEnd = firstDest;
    result.lastRemaining = before;
    return result;
}

/* link_splitSlotHalfwords_803E6A2(r5 = interleaved source, r6 = transfer control) -> r0 = 0 */
Next link_splitSlotHalfwords_803E6A2(void) {
    LinkSlotCopyResult result = copy_enabled_link_slots(G(LinkSlotRecord, R5), G(LinkSlotTransfer, R6));
    R0 = 0;
    R2 = result.lastHalfword;
    R3 = (u32)(uintptr_t)result.firstDestEnd;
    RETURN_TO_CALLER();
}

/* Entry after the push: the jumping function already saved r4-r7 and lr. */
Next loc_803E6A4(void) {
    LinkSlotCopyResult result = copy_enabled_link_slots(G(LinkSlotRecord, R5), G(LinkSlotTransfer, R6));
    R0 = 0;
    R1 = result.secondOffset;
    R2 = result.lastHalfword;
    R3 = (u32)(uintptr_t)result.firstDestEnd;
    SET_FLAGS_CMP(result.lastRemaining, 2);
    SET_FLAGS_NZ(0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── link_waitSlotsMarker62ThenCountdown_803E6F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C_sub_803E6F8(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

#define SLOT_WAIT_VALUE             0x62 /* an enabled slot must hold this to count as ready */
#define SLOT_VALUE_SIZE             2    /* bytes per slot value (u16) */
#define LINK_SLOT_COUNT_sub_803E6F8 4

/* The part of the link state used by the slot wait, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x8];
    u8 AllReady; /* set once every slot has passed the check */
    u8 pad_09[0x3];
    u16 Timer; /* counts down after all slots are ready */
} LinkSlotWait_sub_803E6F8;

/* Check the link slots (once, until they have all passed), then tick the delay timer.
 * A slot passes if its timer is disabled or its value is SLOT_WAIT_VALUE.
 * The three "left" out-parameters receive what the check loop leaves behind for the
 * caller; they are not touched if the slots had already passed. */
static void wait_for_link_slots(const u16 *values, u32 valuesAddr, LinkState *state, u32 remaining, u32 *leftEntryCount,
                                u32 *leftValueAddr, u32 *leftTableSize) {
    LinkSlotWait_sub_803E6F8 *wait = (LinkSlotWait_sub_803E6F8 *)state;

    if (wait->AllReady == 0) {
        u32 slot = 1;

        *leftTableSize = SLOT_VALUE_SIZE * LINK_SLOT_COUNT_sub_803E6F8;
        *leftEntryCount = LINK_SLOT_COUNT_sub_803E6F8;

        do {
            /* address of this slot's value, left behind for the caller */
            *leftValueAddr = valuesAddr;

            if (!call_link_isSlotTimerEnabled_803E78C_sub_803E6F8(slot)) {
                if (values[slot - 1] != SLOT_WAIT_VALUE) {
                    /* not ready yet: try again next time, without ticking the timer */
                    return;
                }
            }

            slot++;
            valuesAddr += SLOT_VALUE_SIZE;
        } while ((s32)remaining-- > 1);

        wait->AllReady = 1;
    }

    if (wait->Timer != 0) {
        wait->Timer--;
    }
}

Next link_waitSlotsMarker62ThenCountdown_803E6F8(void) {
    wait_for_link_slots(G(u16, R5), R5, G(LinkState, R6), R7, &R1, &R2, &R3);
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── link_waitSlotsMarker62At20ThenCountdown_803E740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);

enum {
    LINK_OFFSET_SCALE = 4, /* factor the marker offset is built with */
    LINK_OFFSET_BASE = 8,  /* scaled by the factor above to give the marker offset */
    LINK_SLOT_DATA = 0x20, /* offset of the checked halfword from the slot data pointer */
    LINK_SLOT_READY = 0x62 /* marker value of a ready slot */
};

typedef struct {
    u32 offsetScale; /* LINK_OFFSET_SCALE once the loop is entered, LINK_SLOT_DATA once a marker was read */
    Rec_LinkSlotWait_checkedData *checkedData; /* slot data of the last slot looked at */
    u32 offsetBase;                            /* LINK_OFFSET_BASE once the loop has been entered */
    u16 *slotData;                             /* advanced by one halfword per slot passed */
    u32 slotsLeft;
    bool carry;    /* of the last comparison made, else as on entry */
    bool overflow; /* of the last comparison made, else as on entry */
} LinkSlotWait;

/* Keep the carry and overflow of the comparison of a with b. */
static void record_compare(LinkSlotWait *result, u32 a, u32 b) {
    result->carry = a >= b;
    result->overflow = (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
}

/* Check the link slots in turn: each one with its slot timer enabled must report ready.
 * Once all have passed, latch that in the state. After that, run down the wait timer.
 * Stops early, without touching the timer, at the first slot that is not ready.
 * The values the slot loop would set are only passed through when it is skipped. */
static LinkSlotWait wait_for_link_slots_sub_803E740(u32 offsetScale, Rec_LinkSlotWait_checkedData *checkedData,
                                                    u32 offsetBase, u16 *slotData,
                                                    Rec_wait_for_link_slots_sub_803E740_state *state, u32 slotsLeft,
                                                    bool carry, bool overflow) {
    LinkSlotWait result = {offsetScale, checkedData, offsetBase, slotData, slotsLeft, carry, overflow};

    if (state->unk_08 == 0) {
        u32 slot = 0;
        bool more;

        result.offsetScale = LINK_OFFSET_SCALE;
        result.offsetBase = LINK_OFFSET_BASE;

        do {
            result.checkedData = (Rec_LinkSlotWait_checkedData *)result.slotData;

            /* slot timers are numbered from 1 */
            if (slot_timer_enabled(slot + 1) != 0) {
                u32 marker = result.checkedData->unk_20;
                result.offsetScale = LINK_SLOT_DATA;
                if (marker != LINK_SLOT_READY) {
                    record_compare(&result, marker, LINK_SLOT_READY);
                    return result;
                }
            }

            slot++;
            result.slotData++;
            more = (s32)result.slotsLeft > 1;
            record_compare(&result, result.slotsLeft, 1);
            result.slotsLeft--;
        } while (more);

        state->unk_08 = 1;
    }

    u32 waitTimer = state->unk_0C;
    if (waitTimer != 0) {
        record_compare(&result, waitTimer, 1);
        state->unk_0C = waitTimer - 1;
    }
    return result;
}

/* link_waitSlotsMarker62At20ThenCountdown_803E740(r5 = slot data, r6 = link state, r7 = slot count) -> r0 = 0, r1-r3, r5, r7, flags */
Next link_waitSlotsMarker62At20ThenCountdown_803E740(void) {
    LinkSlotWait result = wait_for_link_slots_sub_803E740(R1, G(Rec_LinkSlotWait_checkedData, R2), R3, G(u16, R5),
                                                          G(Rec_wait_for_link_slots_sub_803E740_state, R6), R7,
                                                          CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.offsetScale, R3 = result.offsetBase;
    R2 = (u32)(uintptr_t)result.checkedData, R5 = (u32)(uintptr_t)result.slotData;
    R7 = result.slotsLeft;
    SET_FLAGS_NZ(R0 = 0);
    cpu.c = result.carry, cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── link_isSlotTimerEnabled_803E78C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline u32 call_battle_getTimerEnableFlag(u32 index) {
    return read_timer_enable_flag((u8)index).flag_value;
}

enum { SLOT_TIMER_DISABLED = 2, SLOT_TIMER_UNSET = 0xFF };

/* Link slots are numbered from 1, but timer flags are indexed from 0. */
u32 slot_timer_enabled(u32 slot) {
    u32 timerState = call_battle_getTimerEnableFlag(slot - 1);
    if (timerState == SLOT_TIMER_DISABLED || timerState == SLOT_TIMER_UNSET) {
        return 0;
    }
    return 1;
}

/* Report timer status through the condition flags, preserving all arguments. */
Next link_isSlotTimerEnabled_803E78C(void) {
    u32 entryR0 = R0, entryR1 = R1, entryR2 = R2, entryR3 = R3;
    u32 enabled = slot_timer_enabled(entryR0);
    R0 = entryR0;
    R1 = entryR1;
    R2 = entryR2;
    R3 = entryR3;
    SET_FLAGS_NZ(enabled);
    RETURN_TO_CALLER();
}

/* ── link_getSlotHalfwordByMode ── */
u32 select_link_mode(void);

/* link_getSlotHalfwordByMode: look up a slot's halfword in the link slot table
 * for the current link mode. Modes without an entry report "not found". */

enum {
    SLOT_NOT_FOUND = 0xFF, /* mode table entry of an unsupported mode */
    HALFWORDS_PER_SLOT = 4
};

SlotHalfwordResult slot_halfword_for_mode(u32 slot) {
    u32 mode = select_link_mode();
    u8 byte_offset_in_slot = dword_803E7D4[mode];

    SlotHalfwordResult result;
    if (byte_offset_in_slot == SLOT_NOT_FOUND) {
        result.value = 0;
        result.not_found = 1;
        return result;
    }

    result.value = byte_2009940[slot * HALFWORDS_PER_SLOT + byte_offset_in_slot / sizeof(u16)];
    result.not_found = 0;
    return result;
}

Next link_getSlotHalfwordByMode(void) {
    SlotHalfwordResult result = slot_halfword_for_mode(R0);
    R0 = result.value;
    R1 = result.not_found;
    RETURN_TO_CALLER();
}

/* ── t3_debounceInputValue ── */
/* Input debounce state block (r7). Offsets are the halfwords the original reads and writes. */
#define oDebounce_Stable   0x10 /* debounced input value */
#define oDebounce_Previous 0x12 /* debounced value before the last change */
#define oDebounce_Raw      0x14 /* raw input sampled last frame */
#define oDebounce_Edge     0x16 /* newly pressed inputs */
#define oDebounce_Frames   0x18 /* frames the raw input has been unchanged */

#define DEBOUNCE_STABLE_FRAMES 8

/* Feed one raw input sample through the debouncer.
 * Returns the frame count while the input is settling, or the value that
 * the stable slot held before this change (0 when nothing was held before). */
u32 debounce_input_value(u32 input, Rec_debounce_input_value_state *state) {
    u32 frames;

    /* A changed raw value restarts the settle count. */
    if (input != state->unk_14) {
        state->unk_14 = input;
        state->unk_18 = 0;
    }

    frames = state->unk_18;
    if (frames != DEBOUNCE_STABLE_FRAMES) {
        /* Still settling: count this frame and report the count. */
        frames = frames + 1;
        state->unk_18 = frames;
        return frames;
    }

    /* Input has been stable long enough: commit it. */
    if (state->unk_12 == 0) {
        state->unk_16 = input;
        state->unk_10 = input;
        state->unk_12 = input;
        return 0;
    }

    {
        u32 old_stable = state->unk_10;
        state->unk_12 = old_stable;
        state->unk_10 = input;
        state->unk_16 = 0;
        return old_stable;
    }
}

Next t3_debounceInputValue(void) {
    debounce_input_value(R0, G(Rec_debounce_input_value_state, R7));
    RETURN_TO_CALLER();
}

/* ── battle_writeCToR6IfInUseAndState4_803E80C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurSubsystemResult check_cur_subsystem_in_use(void);
typedef struct {
    u32 in_use_bit;
    bool z;
} call_IsCurSubsystemInUse_result_sub_803E80C;
/* generated wrapper: IsCurSubsystemInUse calls its typed function check_cur_subsystem_in_use directly (C values, no guest registers) */
static inline call_IsCurSubsystemInUse_result_sub_803E80C call_IsCurSubsystemInUse_sub_803E80C(void) {
    CurSubsystemResult result = check_cur_subsystem_in_use();
    return (call_IsCurSubsystemInUse_result_sub_803E80C){result.in_use_bit, result.is_in_use == 0};
}

enum {
    BATTLE_STATE_INDEX_AWAITING_SUBSYSTEM = 4, /* battle state index at which this check acts */
    DST_STATE_SUBSYSTEM_BUSY = 0xC             /* value written to the caller's state byte */
};

/* If the current subsystem is in use, the battle state index is the awaited one
 * and the returned in-use bit is 0, write the busy state to the byte at dst.
 * Otherwise leave memory alone. */
static void set_state_if_idle(u8 *dst) {
    call_IsCurSubsystemInUse_result_sub_803E80C subsystem = call_IsCurSubsystemInUse_sub_803E80C();
    if (subsystem.z) { /* subsystem not in use: nothing to do */
        return;
    }

    BattleState *battle_state_ptr = eToolkit.BattleStatePtr;
    if (battle_state_ptr->StateIndex != BATTLE_STATE_INDEX_AWAITING_SUBSYSTEM) {
        return;
    }
    if (subsystem.in_use_bit != 0) {
        return;
    }

    *dst = DST_STATE_SUBSYSTEM_BUSY;
}

/* battle_writeCToR6IfInUseAndState4_803E80C(r6 = dst address) -> nothing. The original pushes and pops r0-r7,
 * so the callee's changes to r0-r2 are undone before returning. */
Next battle_writeCToR6IfInUseAndState4_803E80C(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2;
    set_state_if_idle(G(u8, R6));
    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    RETURN_TO_CALLER();
}

/* ── link_setStateFromObjectCoords ── */
/* Coordinates at or below this value do not start a link state. */
enum {
    LINK_COORD_THRESHOLD = 5,
    LINK_TARGET_OFFSET = 8,  /* added to the larger coordinate for the link target */
    LINK_STATE_TARGET = 0xC, /* link state id: target state */
};

/* Set the link state's target from the larger of two coordinates: the object's
 * Element and ContactState bytes, or the incoming coordinate when Element is small.
 * Does nothing if both coordinates are at or below the threshold. */
void set_link_state_from_coords(BattleObject *obj, s32 incoming_coord) {
    s32 first_coord = obj->Element;
    s32 second_coord = incoming_coord;

    if (first_coord <= LINK_COORD_THRESHOLD) {
        second_coord = obj->ContactState;
        if (second_coord <= LINK_COORD_THRESHOLD) {
            return;
        }
    }

    /* Use the larger coordinate, offset, as the link state's target. */
    s32 larger = first_coord;
    if (first_coord < second_coord) {
        larger = second_coord;
    }

    eLinkState.StateCountdown = larger + LINK_TARGET_OFFSET;
    eLinkState.State = LINK_STATE_TARGET;
}

/* Entry: the incoming coordinate and the object come in through the registers. */
Next link_setStateFromObjectCoords(void) {
    set_link_state_from_coords(G(BattleObject, R5), (s32)R2);
    RETURN_TO_CALLER();
}

/* ── eLinkState_setWaitTimeout ── */
/* The wait timeout (eLinkState.Unk_54) is raised to at least
 * max(record->unk_0E, other) + 8, where `other` is record->unk_0F if unk_0E <= 5,
 * or the caller's fallback value otherwise (unk_0F is not loaded on that path).
 * Nothing happens when unk_0E and unk_0F are both <= 5. */
enum {
    WAIT_BYTE_SMALL_MAX = 5, /* both record bytes at or below this: no wait update */
    WAIT_TIMEOUT_MARGIN = 8, /* added on top of the larger value */
    LINK_STATE_WAIT = 0x0C   /* link state entered after setting the timeout */
};

void set_wait_timeout(Rec_set_wait_timeout_record *record, u32 fallback_value) {
    s32 first = record->unk_0E;
    s32 second = fallback_value; /* used as-is when the first byte is not small */

    if (first <= WAIT_BYTE_SMALL_MAX) {
        second = record->unk_0F;
        if (second <= WAIT_BYTE_SMALL_MAX) {
            return; /* both small: nothing to do */
        }
    }

    s32 timeout = first;
    if (first < second) {
        timeout = second;
    }
    timeout += WAIT_TIMEOUT_MARGIN;

    /* Never go below the stored timeout (signed comparison). */
    s32 stored_timeout = eLinkState.StateCountdown;
    if (timeout < stored_timeout) {
        timeout = stored_timeout;
    }

    eLinkState.StateCountdown = timeout;
    eLinkState.State = LINK_STATE_WAIT;
}

/* eLinkState_setWaitTimeout: r5 = link record, r2 = fallback value. r2 is left unchanged. */
Next eLinkState_setWaitTimeout(void) {
    set_wait_timeout(G(Rec_set_wait_timeout_record, R5), R2);
    RETURN_TO_CALLER();
}

/* ── link_initState ── */
enum {
    LINK_STATE_INITIAL = 8,    /* state byte of a freshly set up link object */
    LINK_UNK_0C_INITIAL = 0x10 /* starting value of the halfword at unk_0C */
};

/* Set up a link object's starting state: the state byte and the halfword at unk_0C.
 * Returns the value stored in unk_0C, which the original also hands back. */
u32 init_link_state_link_initState(Rec_init_link_state_link_initState_obj *obj) {
    obj->unk_00 = LINK_STATE_INITIAL;
    obj->unk_0C = LINK_UNK_0C_INITIAL;
    return LINK_UNK_0C_INITIAL;
}

/* link_initState(r0 = object) -> r1 */
Next link_initState(void) {
    R1 = init_link_state_link_initState(G(Rec_init_link_state_link_initState_obj, R0));
    RETURN_TO_CALLER();
}

/* ── link_compareStateBytes ── */
/* Compare two bytes of eLinkState: the byte at 0x04 against the byte at 0x03.
 * The result is returned so the adapter can set the flags from the comparison. */

/* layout as this function uses it: two bytes in a gap of LinkState */
typedef struct {
    u8 pad_00[0x3];
    u8 unk_03;
    u8 unk_04;
} LinkStateComparedBytes;

LinkStateByteCompare read_link_state_bytes(void) {
    const LinkStateComparedBytes *bytes = (const LinkStateComparedBytes *)&eLinkState;
    LinkStateByteCompare cmp;
    cmp.base = A_eLinkState;
    cmp.a = bytes->unk_04;
    cmp.b = bytes->unk_03;
    return cmp;
}

/* link_compareStateBytes: inputs lr; clobbers r0 */
Next link_compareStateBytes(void) {
    LinkStateByteCompare cmp = read_link_state_bytes();
    R2 = cmp.base;
    SET_FLAGS_CMP(cmp.a, cmp.b);
    RETURN_TO_CALLER();
}

/* ── link_resetStateAndInit_803E89C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 init_link_state_link_initState(Rec_init_link_state_link_initState_obj *obj);
/* generated wrapper: link_initState calls its typed function init_link_state_link_initState directly (C values, no guest registers) */
static inline u32 call_link_initState(Rec_init_link_state_link_initState_obj *obj) {
    return init_link_state_link_initState(obj);
}

/* Field offsets within eLinkState (purpose not identified from this function) */
#define LINK_STATE_BYTE_01 0x1
#define LINK_STATE_HALF_0E 0xE

#define LINK_STATE_BYTE_01_RESET 8

/* Reset the link state's fields at +0x0E and +0x01, then run the common link
 * state initialisation. Returns what link_initState leaves in r1. */
u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState) {
    linkState->unk_0E = 0;
    linkState->unk_01 = LINK_STATE_BYTE_01_RESET;
    return call_link_initState(linkState);
}

/* link_resetStateAndInit_803E89C() -> r1, r6 = eLinkState, c, v */
Next link_resetStateAndInit_803E89C(void) {
    R6 = A_eLinkState;
    R1 = link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
    RETURN_TO_CALLER();
}

/* ── link_findOtherEnabledSlotHalfwordAddr_803E8B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C_sub_803E8B4(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

u32 select_link_mode(void);
/* generated wrapper: link_getModeSelector_803DD30 calls its typed function select_link_mode directly (C values, no guest registers) */
static inline u32 call_link_getModeSelector_803DD30_sub_803E8B4(void) {
    return select_link_mode();
}

enum { LINK_TIMER_SLOT_COUNT = 4 };

/* Find the halfword for the first enabled slot other than the selected mode. */
u32 scan_enabled_slots(u32 base) {
    for (u32 slot = 1; slot <= LINK_TIMER_SLOT_COUNT; ++slot) {
        /* The timer wrapper returns true when the timer is disabled. */
        if (call_link_isSlotTimerEnabled_803E78C_sub_803E8B4(slot)) {
            continue;
        }

        u32 mode = call_link_getModeSelector_803DD30_sub_803E8B4();
        u32 index = slot - 1;
        if (mode != index) {
            return base + (index << 1);
        }
    }

    return base;
}

/* link_findOtherEnabledSlotHalfwordAddr_803E8B4(r0 = base) -> r0 */
Next link_findOtherEnabledSlotHalfwordAddr_803E8B4(void) {
    R0 = scan_enabled_slots(R0);
    RETURN_TO_CALLER();
}

/* ── get_eLinkStateUnk24 ── */
/* LinkState layout as this function uses it: the word the camera code knows as unk_74. */
typedef struct {
    u8 pad_00[0x24];
    u32 CameraUnk74;
} LinkStateCameraView;

/* Return the value of eLinkState's camera unk_74 field. */
u32 read_eLinkState_CameraUnk74(void) {
    return ((LinkStateCameraView *)&eLinkState)->CameraUnk74;
}

/* get_eLinkStateUnk24(lr) -> r0 */
Next get_eLinkStateUnk24(void) {
    R0 = read_eLinkState_CameraUnk74();
    RETURN_TO_CALLER();
}

/* ── getLinkState ── */
/* Current link-cable connection state (eLinkState is a single byte). */
u8 read_link_state(void) {
    return eLinkState.State;
}

/* getLinkState: 0803E8E4-0803E8F0 THUMB
 * inputs: lr; outputs: r0 = link state byte (zero-extended); no flags. */
Next getLinkState(void) {
    R0 = read_link_state();
    RETURN_TO_CALLER();
}

/* ── sub_returnZero_803E8F0 ── */
/* sub_returnZero_803E8F0: empty stub. The original saves LR, sets r0 = 0, sets flags from
 * that scratch value, and returns. r0 and the flags are clobbers and the caller
 * ignores them, so the typed function has nothing to do. */
static void stub_803E8F0_body(void) {
}

/* sub_returnZero_803E8F0(lr) -> returns to caller */
Next sub_returnZero_803E8F0(void) {
    stub_803E8F0_body();
    RETURN_TO_CALLER();
}

/* ── link_getELinkStateAddress_803E8F8 ── */
/* link_getELinkStateAddress_803E8F8: 0803E8F8-0803E900 THUMB, bn6f asm03_1_1.s:11956
 * Returns the address of the eLinkState struct in r0. Nothing else is touched. */
LinkState *eLinkState_address(void) {
    return &eLinkState;
}

/* link_getELinkStateAddress_803E8F8(lr = return address) -> r0 = &eLinkState */
Next link_getELinkStateAddress_803E8F8(void) {
    R0 = (u32)(uintptr_t)eLinkState_address();
    RETURN_TO_CALLER();
}

/* ── init_eStartScreenAnimationControl200B1A0_1 ── */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);

/* Start-screen animation control block, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 State;
    u8 pad_04[4];
} StartScreenAnimationControl;

enum { START_SCREEN_ANIMATION_ACTIVE = 0xB4 };

/* Clears the start-screen animation control block, then marks it active.
 * Returns the state it stored, which the adapter uses for the flag update. */
u32 init_start_screen_animation_control(void) {
    StartScreenAnimationControl *control = (StartScreenAnimationControl *)&eStartScreenAnimationControl200B1A0;

    zero_fill_bytes_ZeroFillByByte(&eStartScreenAnimationControl200B1A0, sizeof(StartScreenAnimationControl));
    control->State = START_SCREEN_ANIMATION_ACTIVE;
    return START_SCREEN_ANIMATION_ACTIVE;
}

Next init_eStartScreenAnimationControl200B1A0_1(void) {
    init_start_screen_animation_control();
    RETURN_TO_CALLER();
}

/* ── init_eStartScreenAnimationControl200B1A0_2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_2(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

enum { START_SCREEN_ANIMATION_CONTROL_SIZE = 8, START_SCREEN_ANIMATION_ACTIVE_INDEX = 3 };

/* Reset the start-screen animation controller and mark it active. */
void init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2(void) {
    u8 *state = &eStartScreenAnimationControl200B1A0;

    call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_2(state, START_SCREEN_ANIMATION_CONTROL_SIZE);
    state[START_SCREEN_ANIMATION_ACTIVE_INDEX] = 1;
}

/* init_eStartScreenAnimationControl200B1A0_2 (0803E914): no inputs used, no outputs. */
Next init_eStartScreenAnimationControl200B1A0_2(void) {
    init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2();
    RETURN_TO_CALLER();
}

/* ── startScreen_IsTitleAnimationFinished_803E928 ── */
/* State value at which the title animation counts as finished. */
enum { TITLE_ANIMATION_FINISHED_STATE = 2 };

/* Title animation state byte, read from the start screen control block. */
u32 read_title_animation_state(void) {
    /* Start screen animation control state byte */
    return eStartScreenAnimationControl200B1A0;
}

/* startScreen_IsTitleAnimationFinished_803E928: compares the title animation state with the
 * finished state. Sets N/Z as the comparison would. Returns to the caller. */
Next startScreen_IsTitleAnimationFinished_803E928(void) {
    R0 = read_title_animation_state();
    SET_FLAGS_CMP(R0, TITLE_ANIMATION_FINISHED_STATE);
    RETURN_TO_CALLER();
}

/* ── startScreen_TstZero ── */
/* startScreen_TstZero: 0803E930-0803E938 THUMB.
 * Sets r0 to 0 and tests it against itself, so the result is always zero
 * and the Z flag is set. Callers branch on Z after the call. */
u32 start_screen_zero_value(void) {
    return 0;
}

/* startScreen_TstZero() -> nz (r0 is clobbered; set to 0 by the call) */
Next startScreen_TstZero(void) {
    R0 = start_screen_zero_value();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── startScreen_AnimatePressStart_803E938 ── */
u32 decrement_press_start_timer(void);
u32 animate_press_start(void);
void run_pending_work_if_flagged(u32 input_a, u32 input_b, u32 input_c, u32 input_d, u32 input_e, u32 input_f);

enum {
    PRESS_START_NONBLINKING = 1,
    PRESS_START_BLINKING = 2,
};

/* Per-frame state machine of the "Press Start" prompt. The values after `screen` are only
 * handed on to the pending-work routine. */
void animate_press_start_startScreen_AnimatePressStart_803E938(u32 screen, u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    switch (eStartScreenAnimationControl200B1A0) {
    case PRESS_START_NONBLINKING:
        /* Start blinking when the initial animation finishes. */
        if (animate_press_start() == 0) {
            eStartScreenAnimationControl200B1A0 = PRESS_START_BLINKING;
        }
        break;

    case PRESS_START_BLINKING:
        run_pending_work_if_flagged(A_eStartScreenAnimationControl200B1A0, screen, arg8, arg9, arg11, arg12);
        break;

    default:
        /* Wait for the Press Start animation pause to expire. */
        decrement_press_start_timer();
        break;
    }
}

Next startScreen_AnimatePressStart_803E938(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R4 = A_eStartScreenAnimationControl200B1A0;
    animate_press_start_startScreen_AnimatePressStart_803E938(R5, R8, R9, R11, R12);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── startScreen_DecrementPressStartPauseAnimationTimer ── */
enum { PRESS_START_TIMER_INDEX = 3 };

/* Advance the PRESS START animation when its frame delay expires. */
u32 decrement_press_start_timer(void) {
    u8 *control = &eStartScreenAnimationControl200B1A0;
    u32 remaining = control[PRESS_START_TIMER_INDEX] - 1;
    control[PRESS_START_TIMER_INDEX] = remaining;
    if (remaining == 0) {
        *control = 1;
    }
    return remaining;
}

Next startScreen_DecrementPressStartPauseAnimationTimer(void) {
    decrement_press_start_timer();
    RETURN_TO_CALLER();
}

/* ── startScreen_AnimatePressStart_803E978 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_screen_zero_value(void);
/* generated wrapper: startScreen_TstZero calls its typed function start_screen_zero_value directly (C values, no guest registers) */
static inline bool call_startScreen_TstZero(void) {
    u32 result = start_screen_zero_value();
    return result == 0;
}

typedef struct {
    u32 r0, r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_startScreen_runJumpTable_813DA94_result;
/* register form: generated wrapper: startScreen_runJumpTable_813DA94 has no typed C interface yet */
static inline call_startScreen_runJumpTable_813DA94_result call_startScreen_runJumpTable_813DA94(void) {
    GUEST_CALL(startScreen_runJumpTable_813DA94);
    return (call_startScreen_runJumpTable_813DA94_result){R0, R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

FlagByteRead read_eS200BC50_flag_byte(void);
typedef struct {
    u32 value;
    bool z;
} call_test0x200bc50_0x5_813D60C_result;
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return (call_test0x200bc50_0x5_813D60C_result){result.value, result.value == 0};
}

typedef struct {
    u32 r2, r4, r5, r8, r9, r10, r11, r12;
} call_rfu_REQ_stopMode_result;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result call_rfu_REQ_stopMode(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result){R2, R4, R5, R8, R9, R10, R11, R12};
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

void clear_word_200AD04(void);
/* generated wrapper: clear_e200AD04 calls its typed function clear_word_200AD04 directly (C values, no guest registers) */
static inline void call_clear_e200AD04_startScreen_AnimatePressStart_803E978(void) {
    clear_word_200AD04();
}

void reset_state_for_new_battle(u32 battleType);
/* generated wrapper: battle_resetStateForNewBattle_803F6B0 calls its typed function reset_state_for_new_battle directly (C values, no guest registers) */
static inline void call_battle_resetStateForNewBattle_803F6B0(u32 battleType) {
    reset_state_for_new_battle(battleType);
}

u32 store_second_halfword(u16 value);
/* generated wrapper: startScreen_set200AD06To120_803F50C calls its typed function store_second_halfword directly (C values, no guest registers) */
static inline void call_sub_803F50C(void) {
    store_second_halfword(0x78);
}

typedef struct {
    u32 r2, r3, r6, r7, r10;
    bool z, n;
} call_battle_getLinkStateCode_803F560_result;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result call_battle_getLinkStateCode_803F560(u32 r4, u32 r5, u32 r8,
                                                                                               u32 r9, u32 r11,
                                                                                               u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result){R2, R3, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG()};
}

u32 store_byte_word_200AD04(u8 value);
/* generated wrapper: setByte_200AD04_803F4EC calls its typed function store_byte_word_200AD04 directly (C values, no guest registers) */
static inline void call_setByte_200AD04_803F4EC(u32 value) {
    store_byte_word_200AD04((u8)value);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Offsets into eStartScreenAnimationControl200B1A0 */
#define START_ANIM_LINK_INIT_DONE 1 /* set once the link battle state has been reset */
#define START_ANIM_STOP_FLAG      2 /* set when the wireless check reports 1 */

#define LINK_COUNTDOWN word_200AD06

/* Per-frame link/wireless handling while "PRESS START" is animating.
 * Returns 1 or 0; the caller branches on whether it is zero. */
u32 animate_press_start(void) {
    const u32 control = A_eStartScreenAnimationControl200B1A0;

    if (!call_startScreen_TstZero()) {
        return 1;
    }

    call_startScreen_runJumpTable_813DA94_result jump = call_startScreen_runJumpTable_813DA94();
    u32 r8 = jump.r8, r9 = jump.r9, r11 = jump.r11, r12 = jump.r12;

    if (jump.r0 == 0) {
        call_test0x200bc50_0x5_813D60C_result wireless = call_test0x200bc50_0x5_813D60C();
        if (wireless.z) {
            return 1;
        }

        call_rfu_REQ_stopMode_result stop = call_rfu_REQ_stopMode(jump.r6, jump.r7, r8, r9, r11, r12);
        if (wireless.value == 1) {
            ST8(control + START_ANIM_STOP_FLAG, 1);
            return 0;
        }
        r8 = stop.r8;
        r9 = stop.r9;
        r11 = stop.r11;
        r12 = stop.r12;
    }

    /* first time through with nothing pending: reset the link battle state */
    if (call_notZero_eByte200AD04() && LD8(control + START_ANIM_LINK_INIT_DONE) == 0) {
        ST8(control + START_ANIM_LINK_INIT_DONE, 1);
        call_clear_e200AD04_startScreen_AnimatePressStart_803E978();
        call_battle_resetStateForNewBattle_803F6B0(0);
        call_sub_803F50C();
        return 1;
    }

    u32 link_ready = 1;
    if (!call_battle_getLinkStateCode_803F560(link_ready, control, r8, r9, r11, r12).z) {
        /* link state code is nonzero: wait out the countdown first */
        u32 countdown = LINK_COUNTDOWN;
        link_ready = 0;
        if (countdown != 0) {
            LINK_COUNTDOWN = countdown - 1;
            return 1;
        }
    }

    call_setByte_200AD04_803F4EC(link_ready);

    /* EVENT_1E3 set: set EVENT_7A and clear EVENT_7B */
    if (link_ready && !call_TestEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(1, 0xE3)) {
        call_SetEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(0, 0x7A);
        call_ClearEventFlagFromImmediate(0, EVENT_FLAG_PRESS_START_BLINK);
    }
    return 0;
}

/* startScreen_AnimatePressStart_803E978() -> nz; r4-r7 are preserved */
Next startScreen_AnimatePressStart_803E978(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SET_FLAGS_NZ(animate_press_start());
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── runPendingWorkIfFlagged_803EA1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_runPendingWorkIfFlagged_803EA1C(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

struct sub_803F560_result probe_link_state(u32 entry_slot_base, u32 entry_code_arg, u32 entry_loop_arg, u32 entry_r5,
                                           u32 entry_r8, u32 entry_r9, u32 entry_r11, u32 entry_r12);

/* Services the pending link-battle work (probes the link state) only when the
 * event byte at 0x200AD04 is non-zero. The link state code is not used here. */
void run_pending_work_if_flagged(u32 input_a, u32 input_b, u32 input_c, u32 input_d, u32 input_e, u32 input_f) {
    if (call_notZero_eByte200AD04_runPendingWorkIfFlagged_803EA1C()) {
        return;
    }
    /* The code and loop arguments are only handed back in the result, which is dropped. */
    probe_link_state(input_a, 0, 0, input_b, input_c, input_d, input_e, input_f);
}

/* runPendingWorkIfFlagged_803EA1C: no results of its own; the caller's values
 * that the link probe may disturb are put back. */
Next runPendingWorkIfFlagged_803EA1C(void) {
    u32 kept_r6 = R6;
    u32 kept_r7 = R7;
    run_pending_work_if_flagged(R4, R5, R8, R9, R11, R12);
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── net_isLinkConnected_803EA2C ── */
/* eLinkState.Unk_00 holds the link state; this value means the link is fully up. */
enum {
    LINK_STATE_CONNECTED = 0x0C,
};

/* Returns 1 if the link is fully connected, else 0. */
u32 link_is_connected(void) {
    u8 link_state = eLinkState.State;
    if (link_state == LINK_STATE_CONNECTED) {
        return 1;
    }
    return 0;
}

/* net_isLinkConnected_803EA2C(-> return value = 1 if link connected, else 0) */
Next net_isLinkConnected_803EA2C(void) {
    R0 = link_is_connected();
    RETURN_TO_CALLER();
}

/* ── e_getStruct200BC30Byte2 ── */
/* eStruct200BC30, layout as this function uses it: one byte of unknown meaning at offset 0x2. */
typedef struct {
    u8 pad_00[2];
    u8 unk_02;
} Struct200BC30View_e_getStruct200BC30Byte2;

/* Returns the byte at offset 0x2 of the eStruct200BC30 block; its game meaning is not yet known. */
static u8 get_struct200BC30_byte2(void) {
    return ((const Struct200BC30View_e_getStruct200BC30Byte2 *)&eStruct200BC30)->unk_02;
}

/* e_getStruct200BC30Byte2() -> the byte at offset 0x2 of eStruct200BC30. */
Next e_getStruct200BC30Byte2(void) {
    R0 = get_struct200BC30_byte2();
    RETURN_TO_CALLER();
}

/* ── e_setLinkResult ── */
/* eStruct200BC30, layout as this function uses it: the link result/error code is the third byte. */
typedef struct {
    u8 pad_00[2];
    u8 LinkResult;
} LinkResultRecord;

/* Stores the low byte of result as the link result/error code.
 * Returns the address of the record holding it, which the original also leaves for the caller. */
u32 store_link_result(u32 result) {
    ((LinkResultRecord *)&eStruct200BC30)->LinkResult = result;
    return A_eStruct200BC30;
}

Next e_setLinkResult(void) {
    store_link_result(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_shouldRestartWirelessLink ── */
/* Start of eStruct200BC30, layout as this function uses it: the header record has no member at offset 1. */
typedef struct {
    u8 unk_00;
    u8 RestartRequest;
} WirelessLinkState;

/* rfu_shouldRestartWirelessLink: 0803EA50-0803EA58
 * Returns the wireless link's restart-request byte from eStruct200BC30.
 * Non-zero means the wireless link should be restarted. */
u8 rfu_should_restart_wireless_link(void) {
    return ((WirelessLinkState *)&eStruct200BC30)->RestartRequest;
}

/* rfu_shouldRestartWirelessLink(): no arguments; returns the restart flag */
Next rfu_shouldRestartWirelessLink(void) {
    R0 = rfu_should_restart_wireless_link();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_setByte01 ── */
/* Start of eStruct200BC30, layout as this function uses it: the byte after the first is set at battle entry. */
typedef struct {
    u8 unk_00;
    u8 EntryFlag;
} Struct200BC30Head;

/* Store the battle-entry flag byte in eStruct200BC30; returns the struct's address. */
u32 set_struct_byte_01(u8 value) {
    ((Struct200BC30Head *)&eStruct200BC30)->EntryFlag = value;
    return A_eStruct200BC30;
}

Next eStruct200BC30_setByte01(void) {
    set_struct_byte_01((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getJumpOffset00 ── */
/* eStruct200BC30_getJumpOffset00: reads the first byte of the jump-offset record at eStruct200BC30.
 * Returns the byte and the record's address. */

JumpOffsetResult read_jump_offset00(void) {
    JumpOffsetResult result;
    result.table_base = A_eStruct200BC30;
    result.offset_byte = eStruct200BC30.unk_00;
    return result;
}

/* eStruct200BC30_getJumpOffset00(-> r0 = offset byte, r1 = table base) */
Next eStruct200BC30_getJumpOffset00(void) {
    JumpOffsetResult result = read_jump_offset00();
    R0 = result.offset_byte;
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getJumpOffset00_pushpop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
typedef struct {
    u32 jump_offset;
    u32 aux_value;
} call_eStruct200BC30_getJumpOffset00_result;
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    JumpOffsetResult result = read_jump_offset00();
    return (call_eStruct200BC30_getJumpOffset00_result){result.offset_byte, result.table_base};
}

/* eStruct200BC30_getJumpOffset00_pushpop: calls eStruct200BC30_getJumpOffset00 and
 * returns to our caller. The original saves the return address, makes the call, then
 * restores the saved address as the return target, so the callee's return address
 * must not leak back to our caller. */
typedef struct {
    u32 jump_offset;
    u32 return_address; /* return address restored after the call */
} JumpOffsetPushPopResult;

static JumpOffsetPushPopResult eStruct200BC30_jump_offset_pushpop(u32 return_address) {
    call_eStruct200BC30_getJumpOffset00_result jump = call_eStruct200BC30_getJumpOffset00();
    JumpOffsetPushPopResult result = {jump.jump_offset, return_address};
    return result;
}

/* eStruct200BC30_getJumpOffset00_pushpop: inputs lr */
Next eStruct200BC30_getJumpOffset00_pushpop(void) {
    JumpOffsetPushPopResult result = eStruct200BC30_jump_offset_pushpop(LR);
    R0 = result.jump_offset;
    LR = result.return_address;
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_setJumpOffset00 ── */
/* Store the low byte of value into the eStruct200BC30 jump-offset byte. */
void eStruct200BC30_store_jump_offset00(u8 offset) {
    eStruct200BC30.unk_00 = offset;
}

/* eStruct200BC30_setJumpOffset00(r0 = offset). Takes no results; r1 is clobbered. */
Next eStruct200BC30_setJumpOffset00(void) {
    eStruct200BC30_store_jump_offset00((u8)R0);
    RETURN_TO_CALLER();
}

/* ── link_dispatchModeHandlerByByte_803EA78 ── */
void init_battle_scratch_state(void);
u32 clear_state_and_set_byte01(void);
u32 reset_battle_scratch_state(void);

/* Mode byte values: byte offsets into the handler table. */
enum {
    MODE_INIT_SCRATCH = 0,
    MODE_CLEAR_STATE = 4,
    MODE_RESET_SCRATCH = 8,
};

/* Run the handler selected by the mode byte of eStruct200BC30. */
void mode_dispatch(void) {
    switch (eStruct200BC30.unk_00) {
    case MODE_INIT_SCRATCH:
        init_battle_scratch_state();
        break;
    case MODE_CLEAR_STATE:
        clear_state_and_set_byte01();
        break;
    case MODE_RESET_SCRATCH:
        reset_battle_scratch_state();
        break;
    default:
        break; /* past the handler table: never happens */
    }
}

/* link_dispatchModeHandlerByByte_803EA78() -> r4 r5 r6 r7 r8 r9 r10 r11 r12 */
Next link_dispatchModeHandlerByByte_803EA78(void) {
    u32 return_addr = LR;
    mode_dispatch();
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_resetScratchBuffersAndState_803EA98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scratch_buffers(void);
/* generated wrapper: battle_clearScratchBuffers_803EFCC calls its typed function clear_scratch_buffers directly (C values, no guest registers) */
static inline void call_battle_clearScratchBuffers_803EFCC(void) {
    clear_scratch_buffers();
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_sub_803EA98(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clear the battle scratch buffers, zero-fill the 0x20-halfword struct at
 * eStruct200F360, then store 0xA6C0 into dword_200F444. */
#define SCRATCH_STRUCT_HALFWORDS 0x20u
#define DWORD_200F444_INIT_VALUE 0xA6C0u

void init_battle_scratch_state(void) {
    call_battle_clearScratchBuffers_803EFCC();
    call_ZeroFillByHalfword_sub_803EA98(A_eStruct200F360, SCRATCH_STRUCT_HALFWORDS);
    /* Dword_200F444 has no declared global in the header */
    dword_200F444 = DWORD_200F444_INIT_VALUE;
}

/* battle_resetScratchBuffersAndState_803EA98: no arguments, no results. */
Next battle_resetScratchBuffersAndState_803EA98(void) {
    init_battle_scratch_state();
    RETURN_TO_CALLER();
}

/* ── link_clearStateAndSetByte1_803EABC ── */
void zero_fill_shared_state_block(void);
void clear_scratch_buffers(void);
u32 set_struct_byte_01(u8 value);

/* Clear the shared state block and the battle scratch buffers, then set byte 1 of eStruct200BC30 to 1.
 * Returns that same 1. */
u32 clear_state_and_set_byte01(void) {
    zero_fill_shared_state_block();
    clear_scratch_buffers();
    set_struct_byte_01(1);
    return 1;
}

/* link_clearStateAndSetByte1_803EABC(lr) -> returns to the caller's lr (the original's push {lr} / pop {pc}). */
Next link_clearStateAndSetByte1_803EABC(void) {
    u32 return_addr = LR; /* saved on entry, as push {lr} does */
    clear_state_and_set_byte01();
    LR = return_addr; /* restore the return address */
    RETURN_TO_CALLER();
}

/* ── link_clearBuffersAndSetByte1_803EAD0 ── */
void zero_fill_shared_state_block(void);
void clear_scratch_buffers(void);
u32 set_struct_byte_01(u8 value);

enum { STRUCT_200BC30_BYTE_01_SET = 1 }; /* value of byte 01 of eStruct200BC30 after the reset */

/* Clears the shared state block and the scratch buffers, then sets byte 01 of eStruct200BC30.
 * Returns what that last setter returns. */
u32 reset_battle_scratch_state(void) {
    zero_fill_shared_state_block();
    clear_scratch_buffers();
    return set_struct_byte_01(STRUCT_200BC30_BYTE_01_SET);
}

/* link_clearBuffersAndSetByte1_803EAD0: reset the battle scratch state. */
Next link_clearBuffersAndSetByte1_803EAD0(void) {
    reset_battle_scratch_state();
    RETURN_TO_CALLER();
}

/* ── link_dispatchModeHandler_803EAE4 ── */
/* link_dispatchModeHandler_803EAE4: runs one frame of the link in the mode that the first byte of eStruct200BC30 holds, and
 * returns what its handler gives. The callers compare the status with 1, 2 and 4. */

/* the handlers of off_803EAF8 (typed functions, called directly) */
LinkFrameResult update_link_state_and_dispatch(void);
LinkFrameResult tick_link_variant_a(Rec_link_tick_state *link);
LinkFrameResult tick_link_variant_b(Rec_link_tick_state *link);

/* Selectors of off_803EAF8 (a byte offset; the ROM words, in order: 0x0803eb05, 0x0803eb15, 0x0803eb61). */
enum {
    RUN_LINK_UPDATE_STATE_AND_DISPATCH = 0,
    RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_A = 4,
    RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_B = 8,
};

LinkFrameResult link_dispatch_mode_handler(void) {
    LinkFrameResult frame = {0, 0};

    switch (eStruct200BC30.unk_00) {
    case RUN_LINK_UPDATE_STATE_AND_DISPATCH:
        frame = update_link_state_and_dispatch();
        break;
    case RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_A:
        frame = tick_link_variant_a((Rec_link_tick_state *)&eStruct200BC30);
        break;
    case RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_B:
        frame = tick_link_variant_b((Rec_link_tick_state *)&eStruct200BC30);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table */
        break;
    }
    return frame;
}

Next link_dispatchModeHandler_803EAE4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    LinkFrameResult frame = link_dispatch_mode_handler();
    R0 = frame.status;
    R2 = frame.sound_param;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_updateStateAndDispatch_803EB04 ── */
/* register form: generated wrapper: battle_updateLinkState_803DEB4 has no typed C interface yet */
static inline LinkFrameResult call_battle_updateLinkState_803DEB4(void) {
    GUEST_CALL(battle_updateLinkState_803DEB4);
    return (LinkFrameResult){R0, R2};
}

/* register form: generated wrapper: e_dispatchStateHandler has no typed C interface yet */
static inline LinkFrameResult call_e_dispatchStateHandler(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_dispatchStateHandler);
    return (LinkFrameResult){R0, R2};
}

/* The link status that means the state handler must also run. */
enum { LINK_STATUS_NEEDS_DISPATCH = 2 };

/* link_updateStateAndDispatch_803EB04: updates the link state and, when the status asks for it, runs the state handler,
 * which can replace the status. */
LinkFrameResult update_link_state_and_dispatch(void) {
    LinkFrameResult frame = call_battle_updateLinkState_803DEB4();

    if (frame.status == LINK_STATUS_NEEDS_DISPATCH) {
        frame = call_e_dispatchStateHandler(frame.status);
    }
    return frame;
}

Next link_updateStateAndDispatch_803EB04(void) {
    LinkFrameResult frame = update_link_state_and_dispatch();
    R0 = frame.status;
    R2 = frame.sound_param;
    RETURN_TO_CALLER();
}

/* ── link_tickRfuAndRunStepVariantA_803EB14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 status;
    u32 running;
} call_dispatch_803C620_result_sub_803EB14;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_sub_803EB14 call_dispatch_803C620_sub_803EB14(void) {
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_sub_803EB14){R0, R1};
}

/* register form: generated wrapper: rfu_callSub8146F90WithFixedArgs_8146E78 has no typed C interface yet */
static inline void call_rfu_callSub8146F90WithFixedArgs_8146E78(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_callSub8146F90WithFixedArgs_8146E78);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
}

/* register form: generated wrapper: rfu_linkStateMachineTick_8148884 has no typed C interface yet */
static inline u32 call_rfu_linkStateMachineTick_8148884(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_linkStateMachineTick_8148884);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    return R2;
}

/* register form: generated wrapper: eStruct200BC30_runStep has no typed C interface yet */
static inline u32 call_eStruct200BC30_runStep(void) {
    GUEST_CALL(eStruct200BC30_runStep);
    return R0;
}

CounterScan find_counter_at_limit(void);

enum {
    LINK_STATUS_STOPPED = 4, /* returned when a stop code was stored, and after a state handler that gave a status */
    STATE_HANDLER_STORED_CODE = 2, /* state handler status: the stop code is left as it is */
    STOP_CODE_STATE_HANDLER = 2,
    COUNTER_LIMIT_FRAMES = 360,  /* what the counters are compared with; the original leaves it in r2 */
    STOP_CODE_COUNTER_LIMIT = 8, /* one of the four link counters has reached its limit */
};

/* Run the state handler of the wireless link. Returns LINK_STATUS_STOPPED when it is no longer running and gave a
 * status, else 0. */
u32 run_link_state_handler_checked(Rec_link_tick_state *link) {
    call_dispatch_803C620_result_sub_803EB14 handled = call_dispatch_803C620_sub_803EB14();

    if (handled.running != 0 || handled.status == 0) {
        return 0;
    }
    if (handled.status != STATE_HANDLER_STORED_CODE) {
        link->StopCode = STOP_CODE_STATE_HANDLER;
    }
    return LINK_STATUS_STOPPED;
}

/* Run the current link step and return its status; when a link counter has reached its limit, the link stops instead. */
LinkFrameResult run_link_step_checked(Rec_link_tick_state *link) {
    LinkFrameResult frame = {call_eStruct200BC30_runStep(), COUNTER_LIMIT_FRAMES};

    if (find_counter_at_limit().reached) {
        link->StopCode = STOP_CODE_COUNTER_LIMIT;
        frame.status = LINK_STATUS_STOPPED;
    }
    return frame;
}

/* link_tickRfuAndRunStepVariantA_803EB14: one frame of the wireless link. */
LinkFrameResult tick_link_variant_a(Rec_link_tick_state *link) {
    u32 status = run_link_state_handler_checked(link);

    if (link->unk_01 == 0) {
        call_rfu_callSub8146F90WithFixedArgs_8146E78();
    } else {
        u32 left_over = call_rfu_linkStateMachineTick_8148884();
        if (status == LINK_STATUS_STOPPED) {
            return (LinkFrameResult){status, left_over};
        }
    }
    return run_link_step_checked(link);
}

Next link_tickRfuAndRunStepVariantA_803EB14(void) {
    LinkFrameResult frame = tick_link_variant_a(G(Rec_link_tick_state, R5));
    R0 = frame.status;
    R2 = frame.sound_param;
    RETURN_TO_CALLER();
}

/* ── link_tickRfuAndRunStepVariantB_803EB60 ── */
/* register form: generated wrapper: rfu_tickLinkStateWithBuffers_8147B3C has no typed C interface yet */
static inline void call_rfu_tickLinkStateWithBuffers_8147B3C(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_tickLinkStateWithBuffers_8147B3C);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
}

/* register form: generated wrapper: rfu_tickLinkStepStates_8148FC0 has no typed C interface yet */
static inline u32 call_rfu_tickLinkStepStates_8148FC0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_tickLinkStepStates_8148FC0);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    return R2;
}

u32 run_link_state_handler_checked(Rec_link_tick_state *link);
LinkFrameResult run_link_step_checked(Rec_link_tick_state *link);

/* link_tickRfuAndRunStepVariantB_803EB60: one frame of the wireless link, with the other pair of receive routines. */
LinkFrameResult tick_link_variant_b(Rec_link_tick_state *link) {
    u32 stopped = run_link_state_handler_checked(link);

    if (link->unk_01 == 0) {
        call_rfu_tickLinkStateWithBuffers_8147B3C();
    } else {
        u32 left_over = call_rfu_tickLinkStepStates_8148FC0();
        if (stopped != 0) {
            return (LinkFrameResult){stopped, left_over};
        }
    }
    return run_link_step_checked(link);
}

Next link_tickRfuAndRunStepVariantB_803EB60(void) {
    LinkFrameResult frame = tick_link_variant_b(G(Rec_link_tick_state, R5));
    R0 = frame.status;
    R2 = frame.sound_param;
    RETURN_TO_CALLER();
}

/* ── clearStruct200BC30_803EBAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearStruct200BC30_803EBAC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size in bytes of the eStruct200BC30 work struct. */
enum { ESTRUCT200BC30_SIZE = 0x20 };

/* Zero the 0x20-byte eStruct200BC30 block. ZeroFillByWord leaves r2 and r3 as they are
 * after the call, so the adapter below has nothing more to write. */
void clear_eStruct200BC30(void) {
    call_ZeroFillByWord_clearStruct200BC30_803EBAC(A_eStruct200BC30, ESTRUCT200BC30_SIZE);
}

/* clearStruct200BC30_803EBAC(lr) -> r2 (r2 and r3 are left as ZeroFillByWord returns them) */
Next clearStruct200BC30_803EBAC(void) {
    clear_eStruct200BC30();
    RETURN_TO_CALLER();
}

/* ── sub_803EBB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Length in bytes of the block cleared inside eStruct200BC30. */
enum {
    ESTRUCT200BC30_CLEAR_SIZE = 0x20,
};

/* Layout of eStruct200BC30 as this function uses it: a 32-byte block at offset 0x02. */
typedef struct {
    u8 pad_00[2];
    u8 Block[ESTRUCT200BC30_CLEAR_SIZE];
} ClearEStruct200BC30Record;

/* Zero the 32-byte block of eStruct200BC30. */
void clear_eStruct200BC30_block(void) {
    ClearEStruct200BC30Record *record = (ClearEStruct200BC30Record *)&eStruct200BC30;

    call_ZeroFillByByte(record->Block, ESTRUCT200BC30_CLEAR_SIZE);
}

/* sub_803EBB8: no inputs used, no outputs; returns to the caller. */
Next sub_803EBB8(void) {
    clear_eStruct200BC30_block();
    RETURN_TO_CALLER();
}

/* ── resetAndInitStruct200BC30_803EBC8 ── */
/* Size in bytes of the eStruct200BC30 state block cleared on reset. */
enum { ESTRUCT200BC30_SIZE_resetAndInitStruct200BC30_803EBC8 = 0x20 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_link_state_34(u8 *value);
/* generated wrapper: linkState_setWord34_803EF84 calls its typed function store_link_state_34 directly (C values, no guest registers) */
static inline void call_sub_803EF84(u32 value) {
    store_link_state_34(G(u8, value));
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_resetAndInitStruct200BC30_803EBC8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void zero_fill_after_setup(void);
/* generated wrapper: link_clearBuffer_803EF60 calls its typed function zero_fill_after_setup directly (C values, no guest registers) */
static inline void call_sub_803EF60(void) {
    zero_fill_after_setup();
}

/* Reset the eStruct200BC30 block: clear its 0x20 bytes, after first running
 * linkState_setWord34_803EF84 on dword_200B1B0 and then link_clearBuffer_803EF60. */
void reset_and_init_struct200BC30(void) {
    call_sub_803EF84(A_dword_200B1B0);
    call_ZeroFillByWord_resetAndInitStruct200BC30_803EBC8(A_eStruct200BC30,
                                                          ESTRUCT200BC30_SIZE_resetAndInitStruct200BC30_803EBC8);
    call_sub_803EF60();
}

/* resetAndInitStruct200BC30_803EBC8: no inputs beyond LR, no outputs. */
Next resetAndInitStruct200BC30_803EBC8(void) {
    reset_and_init_struct200BC30();
    RETURN_TO_CALLER();
}

/* ── e_setJumpOffset ── */
/* Store the jump offset (low byte of the argument) in eStruct200BC30. */
u32 store_jump_offset(u8 offset) {
    eStruct200BC30_JumpOffset05 = offset;
    return A_eStruct200BC30;
}

Next e_setJumpOffset(void) {
    store_jump_offset((u8)R0);
    RETURN_TO_CALLER();
}

/* ── e_getJumpOffset05 ── */
/* Returns the jump offset byte (offset 5) of the eStruct200BC30 block, zero-extended. */
static u32 get_jump_offset_05(void) {
    return eStruct200BC30_JumpOffset05;
}

/* e_getJumpOffset05(void) -> r0 = jump offset 05 */
Next e_getJumpOffset05(void) {
    R0 = get_jump_offset_05();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getRef ── */
/* eStruct200BC30_getRef: returns the address of the eStruct200BC30 object. */
Rec_eStruct200BC30 *eStruct200BC30_address(void) {
    return &eStruct200BC30;
}

/* eStruct200BC30_getRef() -> r0 = &eStruct200BC30 */
Next eStruct200BC30_getRef(void) {
    R0 = (u32)(uintptr_t)eStruct200BC30_address();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_runStep ── */
/* eStruct200BC30_runStep (0803EBFC): run the handler for the current step of the
 * eStruct200BC30 link sequence and return the handler's result (nonzero means the
 * step has finished). */

u32 rfu_service_recv_queue(Rec_rfu_service_recv_queue_entry *entry, u32 *rfu_state);
u32 link_state_step_sub_803EC54(void);

/* Byte offsets into the two-entry step handler table, as kept in JumpOffset05. */
enum { STEP_SERVICE_RECV_QUEUE = 0, STEP_QUEUE_TRANSFER_BUFFER = 4 };

/* rfu_state receives the RFU state from the receive-queue step; the transfer
 * buffer step does not write it. */
static u32 run_step_handler(u32 *rfu_state) {
    u32 step_result = 0;

    switch (eStruct200BC30_JumpOffset05) {
    case STEP_SERVICE_RECV_QUEUE: {
        u32 queue_rfu_state;
        step_result = rfu_service_recv_queue((Rec_rfu_service_recv_queue_entry *)&eStruct200BC30, &queue_rfu_state);
        *rfu_state = queue_rfu_state;
        break;
    }
    case STEP_QUEUE_TRANSFER_BUFFER:
        step_result = link_state_step_sub_803EC54();
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return step_result;
}

/* eStruct200BC30_runStep(void) */
Next eStruct200BC30_runStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R5 = A_eStruct200BC30;
    R0 = run_step_handler(&R3);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── link_queue0xfePacketIfStatus0x10_803EC1C ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);

u32 check_entry_pair_empty(void);
/* generated wrapper: rfu_checkEntryPairEmpty calls its typed function check_entry_pair_empty directly (C values, no guest registers) */
static inline u32 call_rfu_checkEntryPairEmpty(void) {
    return check_entry_pair_empty();
}

u32 recv_queue_fill_state(void);

u8 *read_link_state_word_34(void);
/* generated wrapper: link_getBufferPtr_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u32 call_sub_803EF7C_sub_803EC1C(void) {
    return (u32)(uintptr_t)read_link_state_word_34();
}

void copy_into_ring_slot(u32 src, u32 size);
/* generated wrapper: copyIntoRingSlot calls its typed function copy_into_ring_slot directly (C values, no guest registers) */
static inline void call_copyIntoRingSlot_sub_803EC1C(u32 src, u32 size) {
    copy_into_ring_slot(src, size);
}

/* Status flag polled before servicing the receive queue. */
#define RFU_STATUS_FLAG_RECV 0x10
/* Value stored in the entry's state byte when the entry pair is empty. */
#define RFU_ENTRY_STATE_PAIR_EMPTY 4
/* Marker halfword written at the start of the link buffer. */
#define RFU_SLOT_MARKER 0xFE
/* Number of bytes copied from the link buffer into the ring slot. */
#define RFU_RING_COPY_LEN 0x10
/* Result the routine always returns. */
#define RFU_SERVICE_RESULT 1

/* Service the RFU receive queue for one entry. Always returns RFU_SERVICE_RESULT.
 * Does nothing when the receive status flag is clear.
 * rfu_state receives the state from the status test, or the receive queue's fill state
 * when the queue is serviced. */
u32 rfu_service_recv_queue(Rec_rfu_service_recv_queue_entry *entry, u32 *rfu_state) {
    u32 status;

    if (!test_rfu_status_flags(RFU_STATUS_FLAG_RECV, &status, rfu_state)) {
        return RFU_SERVICE_RESULT;
    }

    /* Mark the entry when the entry pair has no pending data. */
    if (call_rfu_checkEntryPairEmpty() == 0) {
        entry->unk_05 = RFU_ENTRY_STATE_PAIR_EMPTY;
    }

    *rfu_state = recv_queue_fill_state();

    /* Write the marker into the link buffer, then copy that buffer into a ring slot. */
    u16 *marker = (u16 *)read_link_state_word_34();
    *marker = RFU_SLOT_MARKER;

    u32 copy_source = call_sub_803EF7C_sub_803EC1C();
    call_copyIntoRingSlot_sub_803EC1C(copy_source, RFU_RING_COPY_LEN);

    return RFU_SERVICE_RESULT;
}

Next link_queue0xfePacketIfStatus0x10_803EC1C(void) {
    u32 rfu_state;
    R0 = rfu_service_recv_queue(G(Rec_rfu_service_recv_queue_entry, R5), &rfu_state);
    R3 = rfu_state;
    RETURN_TO_CALLER();
}

/* ── link_buildAndQueueTransferBuffer_803EC54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r3;
    Rec_get_eLinkDiffState_result_r5 *r5;
} call_get_eLinkDiffState_result;
/* register form: generated wrapper: get_eLinkDiffState has no typed C interface yet */
static inline call_get_eLinkDiffState_result call_get_eLinkDiffState(void) {
    GUEST_CALL(get_eLinkDiffState);
    return (call_get_eLinkDiffState_result){R1, R3, G(Rec_get_eLinkDiffState_result_r5, R5)};
}

u32 read_eLinkState_CameraUnk74(void);
/* generated wrapper: get_eLinkStateUnk24 calls its typed function read_eLinkState_CameraUnk74 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk24(void) {
    return read_eLinkState_CameraUnk74();
}

u32 get_link_state_unk38(void);
/* generated wrapper: get_eLinkStateUnk38 calls its typed function get_link_state_unk38 directly (C values, no guest registers) */
static inline u32 call_get_eLinkStateUnk38(void) {
    return get_link_state_unk38();
}

CopyWordsFlags read_ring_slot(u32 dest, u32 size);
/* generated wrapper: link_readRingSlotAndAdvance_803F118 calls its typed function read_ring_slot directly (C values, no guest registers) */
static inline void call_sub_803F118(u32 dest, u32 size) {
    read_ring_slot(dest, size);
}

void set_byte_200AC27_flag(void);
/* generated wrapper: link_setByte200AC27_803EFFC calls its typed function set_byte_200AC27_flag directly (C values, no guest registers) */
static inline void call_sub_803EFFC(void) {
    set_byte_200AC27_flag();
}

typedef struct {
    u32 r0, r2, r3, r5, r7;
} call_sub_803F3D8_result;
/* register form: generated wrapper: link_getRingState_803F3D8 has no typed C interface yet */
static inline call_sub_803F3D8_result call_sub_803F3D8(void) {
    GUEST_CALL(link_getRingState_803F3D8);
    return (call_sub_803F3D8_result){R0, R2, R3, R5, R7};
}

JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_803EC54(void) {
    return read_jump_offset00().offset_byte;
}

typedef struct {
    u32 r1, r3;
    Rec_record_outgoing_entry_state *r5;
} call_rfu_getRecvQueueFillState_result_sub_803EC54;
/* register form: generated wrapper: rfu_getRecvQueueFillState has no typed C interface yet */
static inline call_rfu_getRecvQueueFillState_result_sub_803EC54 call_rfu_getRecvQueueFillState_sub_803EC54(void) {
    GUEST_CALL(rfu_getRecvQueueFillState);
    return (call_rfu_getRecvQueueFillState_result_sub_803EC54){R1, R3, G(Rec_record_outgoing_entry_state, R5)};
}

u8 *read_link_state_word_34(void);
/* generated wrapper: link_getBufferPtr_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u32 call_sub_803EF7C_sub_803EC54(void) {
    return (u32)(uintptr_t)read_link_state_word_34();
}

/* register form: generated wrapper: sub_813D91C has no typed C interface yet */
static inline u32 call_sub_813D91C(void) {
    GUEST_CALL(sub_813D91C);
    return R0;
}

void copy_into_ring_slot(u32 src, u32 size);
/* generated wrapper: copyIntoRingSlot calls its typed function copy_into_ring_slot directly (C values, no guest registers) */
static inline void call_copyIntoRingSlot_sub_803EC54(u32 src, u32 size) {
    copy_into_ring_slot(src, size);
}

/* Link-state byte offsets and constants (state block at r5 in the original). */
#define LINK_DIFF_OFF      9    /* last diff-state value, stored by the step */
#define LINK_COUNTER_A_OFF 7    /* outgoing-packet counter A */
#define LINK_COUNTER_B_OFF 8    /* outgoing-packet counter B */
#define LINK_RESULT_BIT_10 0x10 /* status bit: entry was sent directly or skipped */
#define LINK_RING_ARG      0x10 /* argument passed to copyIntoRingSlot */
#define LINK_RECORD_MARK   0xFC /* header byte written to the new ring slot */

/* Records one outgoing packet: bumps one of the two counters in the link
 * state and stamps the slot header. */
static void record_outgoing_entry(Rec_record_outgoing_entry_state *state) {
    u32 slot = call_sub_803EF7C_sub_803EC54();
    bool use_counter_b = call_sub_813D91C() != 0;
    u32 count;

    if (!use_counter_b) {
        count = (u32)state->unk_07 + 1;
        state->unk_07 = count;
    } else {
        count = (u32)state->unk_08 + 1;
        state->unk_08 = count;
    }
    ST8(slot + 1, count);
    ST8(slot, LINK_RECORD_MARK);
    /* The original's dead load of the toolkit joypad pointer is dropped. */
}

/* Runs one link-state step and returns the status word (the original's r0). */
u32 link_state_step_sub_803EC54(void) {
    /* The original's r7 is tracked in a local: it starts at 8 and becomes 2
     * when the diff state is not 2. The callees leave it unchanged. */
    u32 status = 8;

    call_get_eLinkDiffState_result diff = call_get_eLinkDiffState();
    diff.r5->unk_09 = diff.r1;

    /* A diff state of 2 skips the setup block; any other value runs it. */
    if (diff.r1 != 2) {
        status = 2;
        u32 unk24 = call_get_eLinkStateUnk24();
        u32 unk38 = call_get_eLinkStateUnk38();
        call_sub_803F118(unk38, unk24);
        call_sub_803EFFC();
    }

    /* Probe the link. Only a probe result of 2 can send immediately. */
    call_sub_803F3D8_result probe = call_sub_803F3D8();
    bool send_now = false;
    if (probe.r0 == 2) {
        bool pointer_clear = (probe.r2 == 0);
        u32 jump_offset = call_eStruct200BC30_getJumpOffset00_sub_803EC54();
        /* Jump offset 4 sends when the pointer is set; any other offset
         * sends when it is clear. Sending skips the record step. */
        if (jump_offset == 4) {
            send_now = !pointer_clear;
        } else {
            send_now = pointer_clear;
        }
    }

    if (send_now) {
        status |= LINK_RESULT_BIT_10;
    } else {
        call_rfu_getRecvQueueFillState_result_sub_803EC54 rfu = call_rfu_getRecvQueueFillState_sub_803EC54();
        u32 state = (u32)(uintptr_t)rfu.r5;
        bool record = (rfu.r1 == 2) || (rfu.r1 == 0 && LD8(state + LINK_DIFF_OFF) != 1);
        if (!record) {
            return status | LINK_RESULT_BIT_10; /* skipped: no copy to the ring */
        }
        record_outgoing_entry(G(Rec_record_outgoing_entry_state, state));
    }

    /* Copy the slot to the ring. The callee leaves r7 unchanged, so the
     * status word is the result. */
    u32 ring_slot_sub_803EC54 = call_sub_803EF7C_sub_803EC54();
    call_copyIntoRingSlot_sub_803EC54(ring_slot_sub_803EC54, LINK_RING_ARG);
    return status;
}

/* link_buildAndQueueTransferBuffer_803EC54: r0 = status; r4-r7 are restored to their entry values. */
Next link_buildAndQueueTransferBuffer_803EC54(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = link_state_step_sub_803EC54();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_queueMarkedBlockToRing_803ECFC ── */
u8 *read_link_state_word_34(void);
void copy_into_ring_slot(u32 src, u32 size);

enum {
    QUEUED_BLOCK_MARKER = 0xFE, /* first halfword of a block that is being queued */
    LINK_BLOCK_SIZE = 0x10      /* bytes of the block copied into the send ring */
};

/* The link send block, layout as this function uses it: a marker halfword at the start of 16 bytes. */
typedef struct {
    u16 Marker;
    u8 pad_02[14];
} LinkSendBlock;

/* Mark the link send block as queued, then copy it into the current slot of the send ring.
 * The function computes no result of its own; its callers do not use the returned struct. */
call_copyIntoRingSlot_result queue_marked_block_to_ring(void) {
    LinkSendBlock *markedBlock = (LinkSendBlock *)read_link_state_word_34();
    markedBlock->Marker = QUEUED_BLOCK_MARKER;

    /* the block pointer is read again for the copy */
    u8 *ringBlock = read_link_state_word_34();
    copy_into_ring_slot((uintptr_t)ringBlock, LINK_BLOCK_SIZE);

    return (call_copyIntoRingSlot_result){0};
}

/* rfu_queueMarkedBlockToRing_803ECFC: no register inputs beyond lr. */
Next rfu_queueMarkedBlockToRing_803ECFC(void) {
    queue_marked_block_to_ring();
    RETURN_TO_CALLER();
}

/* ── e_dispatchStateHandler ── */
/* Byte offset into the handler table; it is also the current link state (0 = check state). */
#define STATE_OFFSET (A_eStruct200BC30_JumpOffset05 - A_eStruct200BC30)

/* register form: the handler is reached through a jump table and runs with r5 = the link
 * state struct and r7 = the dispatcher's argument; r4-r7 are kept for our caller. */
static u32 call_state_handler_e_dispatchStateHandler(u32 handler, u32 offset, u32 arg) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 status;

    R0 = handler;
    R1 = offset;
    R5 = A_eStruct200BC30;
    R7 = arg;
    GUEST_CALL_ADDR(handler);
    status = R0;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return status;
}

/* Run the handler for the current link state (check state table, or sync inputs).
 * Passes `arg` back, except that a handler status of 4 is returned when the state
 * is (back) at 0 afterwards. */
DispatchResult_e_dispatchStateHandler dispatch_state_handler_e_dispatchStateHandler(u32 arg) {
    u32 offset = LD8(A_eStruct200BC30 + STATE_OFFSET);
    u32 handler = off_803ED40[offset / sizeof(*off_803ED40)];
    u32 status = call_state_handler_e_dispatchStateHandler(handler, offset, arg);
    DispatchResult_e_dispatchStateHandler result;

    result.state = LD8(A_eStruct200BC30 + STATE_OFFSET);
    result.value = arg;
    if (result.state == 0 && status == 4) {
        result.value = status;
    }
    return result;
}

Next e_dispatchStateHandler(void) {
    DispatchResult_e_dispatchStateHandler result = dispatch_state_handler_e_dispatchStateHandler(R0);
    R0 = result.value;
    RETURN_TO_CALLER();
}

/* ── e_checkLinkStateTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0;
} call_battle_getTimerEnableFlag_result;
/* register form: generated wrapper: battle_getTimerEnableFlag has no typed C interface yet */
static inline call_battle_getTimerEnableFlag_result call_battle_getTimerEnableFlag_e_checkLinkStateTable(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getTimerEnableFlag);
    return (call_battle_getTimerEnableFlag_result){R0};
}

typedef struct {
    u32 r1, r2, r3;
    bool z, n;
} call_link_isSlotTimerEnabled_803E78C_result;
/* register form: generated wrapper: link_isSlotTimerEnabled_803E78C has no typed C interface yet */
static inline call_link_isSlotTimerEnabled_803E78C_result call_link_isSlotTimerEnabled_803E78C_e_checkLinkStateTable(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(link_isSlotTimerEnabled_803E78C);
    return (call_link_isSlotTimerEnabled_803E78C_result){R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r5, r6;
} call_sub_803E8B4_result;
/* register form: generated wrapper: link_findOtherEnabledSlotHalfwordAddr_803E8B4 has no typed C interface yet */
static inline call_sub_803E8B4_result call_sub_803E8B4(u16 *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(link_findOtherEnabledSlotHalfwordAddr_803E8B4);
    return (call_sub_803E8B4_result){R0, R1, R2, R3, R5, R6};
}

typedef struct {
    u32 r1;
} call_e_setJumpOffset_result;
/* register form: generated wrapper: e_setJumpOffset has no typed C interface yet */
static inline call_e_setJumpOffset_result call_e_setJumpOffset(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_setJumpOffset);
    return (call_e_setJumpOffset_result){R1};
}

typedef struct {
    u32 r1;
    LinkState *r6;
} call_link_resetStateAndInit_803E89C_result;
/* register form: generated wrapper: link_resetStateAndInit_803E89C has no typed C interface yet */
static inline call_link_resetStateAndInit_803E89C_result call_link_resetStateAndInit_803E89C(void) {
    GUEST_CALL(link_resetStateAndInit_803E89C);
    return (call_link_resetStateAndInit_803E89C_result){R1, G(LinkState, R6)};
}

typedef struct {
    u32 r1;
} call_e_setLinkResult_result;
/* register form: generated wrapper: e_setLinkResult has no typed C interface yet */
static inline call_e_setLinkResult_result call_e_setLinkResult(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_setLinkResult);
    return (call_e_setLinkResult_result){R1};
}

enum { LINK_ROW_SIZE = 8, LINK_READY = 0x60, LINK_RESET = 0x62, LINK_SUBMENU = 0x0C };

/* Each slot's 32-bit value spans two consecutive rows. */
static u32 read_link_word(u32 cursor, u32 offset, u32 stride) {
    u32 low = LD16(cursor + offset);
    u32 high = LD16(cursor + offset + stride);
    return low | (high << 16);
}

/* register form: The result setter preserves the comparison's carry and
 * overflow and the live slot index and row stride in r2 and r3. */
static u32 reject_link_state(u32 actual, u32 expected, u32 slot, u32 stride) {
    R2 = slot;
    R3 = stride;
    SET_FLAGS_CMP(actual, expected);
    call_e_setLinkResult(2);
    return 4;
}

/* register form: The generated wrappers omit the live table registers
 * preserved by the slot and player selection routines. */
static u32 check_link_slots(u32 cursor, u16 *table, u32 state, u32 count, u32 offset, u32 stride, u32 rowSize) {
    u32 slot = 0;
    bool reset = false;

    /* Check the ready status of every enabled slot. */
    do {
        R1 = offset;
        R2 = slot;
        R3 = stride;
        if (!call_link_isSlotTimerEnabled_803E78C_e_checkLinkStateTable(slot + 1).z) {
            u32 status = LD16(cursor + offset);
            if (status == LINK_RESET) {
                ST8(state, 8);
                R6 = state;
                call_link_resetStateAndInit_803E89C_result init = call_link_resetStateAndInit_803E89C();
                offset = init.r1;
                state = (u32)(uintptr_t)init.r6;
                reset = true;
                break;
            }
            if (status != LINK_READY) {
                return reject_link_state(status, LINK_READY, slot, stride);
            }
        }
        cursor += 2;
        ++slot;
    } while ((s32)slot < (s32)count);

    /* A reset resumes the comparison at the current slot. */
    if (!reset) {
        cursor = (u32)(uintptr_t)table;
        offset = 2 * rowSize;
        stride = rowSize;
        slot = 0;
    }

    do {
        R1 = offset;
        R2 = slot;
        R3 = stride;
        if (!call_link_isSlotTimerEnabled_803E78C_e_checkLinkStateTable(slot + 1).z) {
            u32 received = read_link_word(cursor, offset, stride);
            u32 expected = LD32(state + 0x1C);
            if (received != expected) {
                return reject_link_state(received, expected, slot, stride);
            }
        }
        cursor += 2;
        ++slot;
    } while ((s32)slot < (s32)count);

    /* Read the selected player's data and check submenu restrictions. */
    R1 = 4 * rowSize;
    R2 = slot;
    R3 = rowSize;
    R4 = (u32)(uintptr_t)table;
    R5 = (u32)(uintptr_t)table;
    R6 = state;
    R7 = count;
    call_sub_803E8B4_result player = call_sub_803E8B4(table);
    u32 value = read_link_word(player.r0, 4 * rowSize, rowSize);
    table = G(u16, player.r5);
    state = player.r6;
    ST32(state + 0x20, value);

    if (value == 0x800) {
        u32 submenu = LD8(A_sSubmenu);
        if (submenu != LINK_SUBMENU) {
            return reject_link_state(submenu, LINK_SUBMENU, slot, rowSize);
        }
    }

    R1 = rowSize;
    R3 = rowSize;
    R4 = (u32)(uintptr_t)table;
    player = call_sub_803E8B4(table);
    u32 options = LD16(player.r0 + rowSize);
    if (options & 0x1000) {
        u32 submenu = LD8(A_sSubmenu);
        if (submenu != LINK_SUBMENU) {
            return reject_link_state(submenu, LINK_SUBMENU, slot, rowSize);
        }
    }

    R1 = 6 * rowSize;
    R3 = rowSize;
    R4 = (u32)(uintptr_t)table;
    player = call_sub_803E8B4(table);
    value = read_link_word(player.r0, 6 * rowSize, rowSize);
    ST32(state + (A_dword_2009A10 - 0x20099D0), value);

    /* Advance the link state and clear the pending value. */
    u32 previousState = LD8(state + 1);
    u32 nextState = previousState + 4;
    ST8(state + 1, nextState);
    ST8(state, nextState);
    ST16(state + 0xE, 2);
    ST32(state + 0x30, 0);

    SET_FLAGS_ADD(previousState, 4);
    call_e_setJumpOffset(4);
    return 2;
}

/* register form: Restore the caller's r4-r7 after supplying the live table
 * registers to the shared body. Early failures preserve the incoming r2. */
u32 check_link_state_table(u32 saved4, u32 saved5, u32 saved6, u32 saved7, u32 initialSlot) {
    u32 count = LD8(A_eLinkState + 4);
    u32 enabled = 0;
    u32 slot = 0;

    /* Exactly two timers must be enabled, with no empty slots. */
    do {
        u32 timer = call_battle_getTimerEnableFlag_e_checkLinkStateTable(slot).r0;
        if (timer == 0) {
            return reject_link_state(timer, 0, initialSlot, LINK_ROW_SIZE);
        }
        if (timer == 1) {
            ++enabled;
        }
        ++slot;
    } while (slot < count);

    if (enabled != 2) {
        return reject_link_state(enabled, 2, initialSlot, LINK_ROW_SIZE);
    }

    u32 result = check_link_slots(A_unk_2009480, unk_2009480, A_eLinkState, count, 0, LINK_ROW_SIZE, LINK_ROW_SIZE);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    return result;
}

/* register form: This entry inherits five words of guest stack locals
 * above the saved r4-r7 and return address. Recover the saved row size
 * and discard the locals before RETURN_POP_FRAME restores the caller. */
static u32 resume_link_state_table(u32 cursor, u16 *table, LinkState *state, u32 count, u32 offset, u32 stride) {
    u32 rowSize = LD32(SP + 0x10);
    u32 result = check_link_slots(cursor, table, (u32)(uintptr_t)state, count, offset, stride, rowSize);
    SP += 0x14;
    return result;
}

Next e_checkLinkStateTable(void) {
    R0 = check_link_state_table(R4, R5, R6, R7, R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

Next loc_803ED90(void) {
    R0 = resume_link_state_table(R4, G(u16, R5), G(LinkState, R6), R7, R1, R3);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(0xF0);
}

/* ── link_syncInputs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

void set_link_state_from_coords(BattleObject *obj, s32 incoming_coord);
/* generated wrapper: link_setStateFromObjectCoords calls its typed function set_link_state_from_coords directly (C values, no guest registers) */
static inline u32 call_link_setStateFromObjectCoords(u32 r2, BattleObject *obj) {
    set_link_state_from_coords(obj, (s32)r2);
    return r2;
}

void set_wait_timeout(Rec_set_wait_timeout_record *record, u32 entry_r2);
/* generated wrapper: eLinkState_setWaitTimeout calls its typed function set_wait_timeout directly (C values, no guest registers) */
static inline u32 call_eLinkState_setWaitTimeout(u32 entry_r2, Rec_set_wait_timeout_record *record) {
    set_wait_timeout(record, entry_r2);
    return entry_r2;
}

u8 *read_link_state_word_34(void);
/* generated wrapper: link_getBufferPtr_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u8 *call_sub_803EF7C_link_syncInputs(void) {
    return read_link_state_word_34();
}

u32 read_link_state_byte(void);
/* generated wrapper: link_getByte200F440_8144D18 calls its typed function read_link_state_byte directly (C values, no guest registers) */
static inline u32 call_sub_8144D18(void) {
    return read_link_state_byte();
}

u32 read_link_state_byte_sub_8144D24(void);
/* generated wrapper: link_getByte200F448_8144D24 calls its typed function read_link_state_byte_sub_8144D24 directly (C values, no guest registers) */
static inline u32 call_sub_8144D24(void) {
    return read_link_state_byte_sub_8144D24();
}

Rec_eStruct200BC30 *eStruct200BC30_address(void);
/* generated wrapper: eStruct200BC30_getRef calls its typed function eStruct200BC30_address directly (C values, no guest registers) */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef(void) {
    return eStruct200BC30_address();
}

enum {
    LINK_SLOT_COUNT_link_syncInputs = 4, /* one halfword per slot in each received frame */
    LINK_HALFWORD_BYTES = 2,             /* stream bytes each player gets per frame */
    LINK_HEADER_MASK = 0xFC              /* a first byte of 0xFC..0xFF marks a command */
};

/* eLinkState, layout as this function uses it */
typedef struct {
    u8 pad_00[0x20];
    s32 StreamSize; /* bytes to unpack into each player's buffer */
    u8 pad_24[0x14];
    u16 *FirstBuffer;  /* first active player's data */
    u16 *SecondBuffer; /* second active player's data */
} LinkStreamState;

/* outgoing packet, layout as this function uses it */
typedef struct {
    u8 HeldButtons; /* high byte of the held joypad bits */
    u8 Sequence;
    u8 pad_02[0xC];
    u8 unk_0E;
    u8 unk_0F;
} LinkPacket;

/* eStruct200BC30, layout as this function uses it */
typedef struct {
    u8 pad_00[7];
    u8 PacketSequence;
} LinkSequenceRecord;

/* Split the received link data into the two active players' buffers, handle
 * any command header in them, then fill in this frame's outgoing packet. */
LinkSyncOutput link_sync_inputs(void) {
    LinkSyncOutput result;
    u32 firstColumn = 0;
    u32 secondColumn = 0;
    bool foundFirst = false;

    /* Find which halfword of each received frame belongs to each active player. */
    for (u32 slot = 0; slot < LINK_SLOT_COUNT_link_syncInputs; slot++) {
        if (call_link_isSlotTimerEnabled_803E78C(slot + 1)) {
            continue;
        }
        if (!foundFirst) {
            firstColumn = slot;
            foundFirst = true;
        } else {
            secondColumn = slot;
        }
    }

    LinkStreamState *link = (LinkStreamState *)&eLinkState;
    u16 *first = link->FirstBuffer;
    u16 *second = link->SecondBuffer;
    s32 remaining = link->StreamSize;
    u16 *frame = unk_2009480;
    u32 halfword;
    bool more;

    /* De-interleave the received frames (always at least one halfword each). */
    do {
        *first = frame[firstColumn];
        halfword = frame[secondColumn];
        *second = halfword;
        frame += LINK_SLOT_COUNT_link_syncInputs;
        first++;
        second++;
        more = remaining > LINK_HALFWORD_BYTES;
        remaining -= LINK_HALFWORD_BYTES;
    } while (more);

    result.lastReceived = halfword;
    result.firstEnd = first;

    /* Handle a command header at the start of either buffer. */
    const u8 *header = (const u8 *)link->FirstBuffer;
    if ((*header & LINK_HEADER_MASK) == LINK_HEADER_MASK) {
        BattleObject *data = (BattleObject *)link->FirstBuffer;
        result.lastReceived = call_link_setStateFromObjectCoords(result.lastReceived, data);
    }

    header = (const u8 *)link->SecondBuffer;
    if ((*header & LINK_HEADER_MASK) == LINK_HEADER_MASK) {
        Rec_set_wait_timeout_record *data = (Rec_set_wait_timeout_record *)link->SecondBuffer;
        result.lastReceived = call_eLinkState_setWaitTimeout(result.lastReceived, data);
    }

    /* Build the outgoing packet: held buttons (high byte), sequence, status. */

    LinkPacket *packet = (LinkPacket *)call_sub_803EF7C_link_syncInputs();
    packet->unk_0E = call_sub_8144D18();
    packet->unk_0F = call_sub_8144D24();

    LinkSequenceRecord *record = (LinkSequenceRecord *)call_eStruct200BC30_getRef();
    Joypad *joypad = eToolkit.JoypadPtr;
    packet->HeldButtons = joypad->Held >> 8;

    u32 sequence = record->PacketSequence + 1;
    record->PacketSequence = sequence;
    packet->Sequence = sequence;

    result.sequence = sequence;
    return result;
}

Next link_syncInputs(void) {
    LinkSyncOutput result = link_sync_inputs();
    R0 = result.sequence;
    R2 = result.lastReceived;
    R3 = (u32)(uintptr_t)result.firstEnd;
    RETURN_TO_CALLER();
}

/* ── e_setFlagBits ── */
enum {
    FLAG_BITS_OFFSET = 0xD /* position of the flag byte from the start of eStruct200BC30 */
};

/* Layout as this function uses it: the flag byte lies past the last field of the header's record. */
typedef struct {
    u8 pad_00[FLAG_BITS_OFFSET];
    u8 FlagBits;
} SetFlagBitsRecord;

/* OR the given bits into the flag byte. Only the low byte is stored. */
void set_flag_bits_e_setFlagBits(u32 bits) {
    SetFlagBitsRecord *block = (SetFlagBitsRecord *)&eStruct200BC30;
    block->FlagBits |= bits;
}

/* e_setFlagBits: sets the given bits in the flag byte. No results, flags, or other registers change. */
Next e_setFlagBits(void) {
    set_flag_bits_e_setFlagBits(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getByte0D_803EF54 ── */
/* eStruct200BC30, layout as this function uses it: only the byte at offset 0x0D is read. */
typedef struct {
    u8 pad_00[0x0D];
    u8 unk_0D;
} Struct200BC30View;

/* Returns the byte at offset 0x0D of eStruct200BC30. The game's meaning for this field is not known yet. */
static u8 read_eStruct200BC30_byte_0D(void) {
    return ((const Struct200BC30View *)&eStruct200BC30)->unk_0D;
}

/* eStruct200BC30_getByte0D_803EF54: returns byte_200BC3D and also leaves the address of eStruct200BC30 behind. */
Next eStruct200BC30_getByte0D_803EF54(void) {
    R0 = read_eStruct200BC30_byte_0D();
    R1 = A_eStruct200BC30;
    RETURN_TO_CALLER();
}

/* ── link_clearBuffer_803EF60 ── */
/* Byte size of the link state buffer that gets cleared. */
enum { STATE_BUFFER_BYTES = 0x100 };

u8 *read_link_state_word_34(void);
void zero_fill_by_eight_words(u32 dest, u32 size);

/* Clear the link buffer whose address is held in the link state. */
void zero_fill_after_setup(void) {
    u32 state_buffer = (uintptr_t)read_link_state_word_34();
    zero_fill_by_eight_words(state_buffer, STATE_BUFFER_BYTES);
}

Next link_clearBuffer_803EF60(void) {
    zero_fill_after_setup();
    RETURN_TO_CALLER();
}

/* ── get_eLinkStateUnk38 ── */
/* The link state block, layout as this function uses it: one word inside a gap of LinkState. */
typedef struct {
    u8 pad_00[0x38];
    u32 unk_38;
} LinkStateWordRecord;

/* get_eLinkStateUnk38 (0803EF74): returns the word at offset 0x38 of the link state block.
 * The disassembly also labels this address eCamera.unk_88. */
u32 get_link_state_unk38(void) {
    return ((LinkStateWordRecord *)&eLinkState)->unk_38;
}

/* get_eLinkStateUnk38() -> r0 */
Next get_eLinkStateUnk38(void) {
    R0 = get_link_state_unk38();
    RETURN_TO_CALLER();
}

/* ── link_getBufferPtr_803EF7C ── */
/* Returns the 32-bit word at offset 0x34 of the link state (eLinkState.Unk_34).
 * The symbols database labels it the camera's "end" value (eCamera.unk_84). */
u8 *read_link_state_word_34(void) {
    return eLinkState.BlockSourcePtr;
}

/* link_getBufferPtr_803EF7C(lr) -> r0 = eLinkState.Unk_34 */
Next link_getBufferPtr_803EF7C(void) {
    R0 = (u32)(uintptr_t)read_link_state_word_34();
    RETURN_TO_CALLER();
}

/* ── linkState_setWord34_803EF84 ── */
/* Store the value in eLinkState.Unk_34 (eCamera.unk_84 in the camera view of the same address). */
void store_link_state_34(u8 *value) {
    eLinkState.BlockSourcePtr = value;
}

/* linkState_setWord34_803EF84(r0 = value) -> nothing; r1 is clobbered (scratch, as in the original). */
Next linkState_setWord34_803EF84(void) {
    store_link_state_34(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── sub_803EF90_clearWord200F380_803EF90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_803EF90(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero the one-word block at unk_200F380.
 * Called as a plain void routine; the caller sees no results. */
static void clear_unk_200F380_word(void) {
    call_ZeroFillByWord_sub_803EF90(A_unk_200F380, sizeof(u32));
}

/* sub_803EF90_clearWord200F380_803EF90(void): no inputs or outputs beyond the return address. */
Next sub_803EF90_clearWord200F380_803EF90(void) {
    clear_unk_200F380_word();
    RETURN_TO_CALLER();
}

/* ── checkAnyCounterReached360 ── */
enum { COUNTER_COUNT = 4, COUNTER_LIMIT = 360 };

/* Scan the four counters, stopping at the first one that has reached 360. */
CounterScan find_counter_at_limit(void) {
    CounterScan scan;
    u32 index;

    scan.reached = 0;
    for (index = 0; index < COUNTER_COUNT; index++) {
        scan.last_address = A_word_2010420 + index * sizeof(word_2010420[0]);
        if (word_2010420[index] >= COUNTER_LIMIT) {
            scan.reached = 1;
            break;
        }
    }
    return scan;
}

Next checkAnyCounterReached360(void) {
    CounterScan scan = find_counter_at_limit();
    R2 = COUNTER_LIMIT;
    SET_FLAGS_ADD(scan.reached, 0); /* N/Z from the result, C and V clear */
    RETURN_TO_CALLER();
}

/* ── battle_clearScratchBuffers_803EFCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero-fill the four scratch buffers (byte_200AC20 and unk_2009AC0 for 0x20 and
 * 0x40 bytes, byte_200BC70 and word_200A010 for 0x200 bytes each).
 * The last ZeroFillByWord call leaves r2, r3, C and V behind, as the original does. */
void clear_scratch_buffers(void) {
    call_ZeroFillByWord(A_byte_200AC20, ZERO_FILL_SMALL_BUFFER);
    call_ZeroFillByWord(A_unk_2009AC0, ZERO_FILL_MEDIUM_SCRATCH_BUFFER);
    call_ZeroFillByWord(A_byte_200BC70, ZERO_FILL_LARGE_SCRATCH_BUFFER);
    call_ZeroFillByWord(A_word_200A010, ZERO_FILL_LARGE_SCRATCH_BUFFER);
}

/* battle_clearScratchBuffers_803EFCC: no arguments; returns with the flags and
 * r2/r3 left by the final ZeroFillByWord call. */
Next battle_clearScratchBuffers_803EFCC(void) {
    clear_scratch_buffers();
    RETURN_TO_CALLER();
}

/* ── link_setByte200AC27_803EFFC ── */
/* Set the byte at 0x0200AC27 to 1 (the original goes through the 0x0200AC20 base in a literal pool). */
void set_byte_200AC27_flag(void) {
    byte_200AC27 = 1;
}

/* link_setByte200AC27_803EFFC: no inputs or outputs; the original only clobbers r0 and r1. */
Next link_setByte200AC27_803EFFC(void) {
    set_byte_200AC27_flag();
    RETURN_TO_CALLER();
}

/* ── testByte200AC27_803F004 ── */
/* Returns the status byte at byte_200AC27 (the byte at offset 7 from byte_200AC20).
 * Callers test it for zero. */
static u32 read_status_byte_200AC27(void) {
    return byte_200AC27;
}

/* testByte200AC27_803F004(): sets the N/Z flags from the status byte at byte_200AC27, as the original's
 * TST r0, r0 does. r0 is the byte, and r1 is left holding a scratch pointer (clobbered). */
Next testByte200AC27_803F004(void) {
    R0 = read_status_byte_200AC27();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── copyIntoRingSlot ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* Ring buffer of 8 slots, 0x40 bytes each, starting at unk_2009AC0.
 * byte_200AC20 holds the index of the next slot to fill. */
#define RING_BASE       A_unk_2009AC0
#define RING_NEXT_INDEX byte_200AC20
#define RING_SLOT_BYTES 0x40u
#define RING_SLOT_COUNT 8u

/* Copy `size` bytes from `src` into the next ring slot, then advance the slot index. */
void copy_into_ring_slot(u32 src, u32 size) {
    u32 slot = RING_NEXT_INDEX.unk_00;
    u32 dest = RING_BASE + slot * RING_SLOT_BYTES;

    copy_words_CopyWords(src, dest, size);

    RING_NEXT_INDEX.unk_00 = (slot + 1) & (RING_SLOT_COUNT - 1);
}

/* copyIntoRingSlot(r0 = src, r1 = size) */
Next copyIntoRingSlot(void) {
    copy_into_ring_slot(R0, R1);
    RETURN_TO_CALLER();
}

/* ── rfu_queuePushEntry ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* The RFU queue header is byte_200AC20: unk_00 is the head index, unk_02 the tail index.
 * The queue's slots start at unk_2009AC0. */
enum {
    RFU_QUEUE_ENTRY_SIZE = 0x40,
};

/* Returns 1 and copies nothing when the head and tail indices are equal. Otherwise copies
 * `size` bytes from the slot at the tail index into the caller's block and returns 0. */
u32 rfu_queue_push_entry(u32 block, u32 size) {
    u32 head = byte_200AC20.unk_00;
    u32 tail = byte_200AC20.unk_02;

    if (head == tail) {
        return 1;
    }

    u32 slot = A_unk_2009AC0 + RFU_QUEUE_ENTRY_SIZE * tail;
    copy_words_CopyWords(slot, block, size);
    return 0;
}

/* rfu_queuePushEntry: r0 = caller's block, r1 = size -> r0 = result.
 * r3 is left holding the queue header address on both paths, as in the original;
 * it is written after the call because the copy does not preserve it. */
Next rfu_queuePushEntry(void) {
    R0 = rfu_queue_push_entry(R0, R1);
    R3 = A_byte_200AC20;
    RETURN_TO_CALLER();
}

/* ── rfu_advanceTickCounter ── */
/* Advance the RFU tick counter, a 3-bit value (0..7) kept in byte 2 of the
 * RFU state block at byte_200AC20. The counter wraps back to 0 after 7. */
#define RFU_TICK_COUNTER_ADDR byte_200AC22
#define RFU_TICK_COUNTER_MASK 7

void advance_tick_counter(void) {
    u8 tick = RFU_TICK_COUNTER_ADDR;
    tick = (tick + 1) & RFU_TICK_COUNTER_MASK;
    RFU_TICK_COUNTER_ADDR = tick;
}

/* rfu_advanceTickCounter: 0803F05C-0803F06C THUMB, bn6f asm03_1_1.s:13661.
 * No inputs or outputs; r0, r1 and the flags are clobbered; r5 is preserved. */
Next rfu_advanceTickCounter(void) {
    advance_tick_counter();
    RETURN_TO_CALLER();
}

/* ── rfu_getRecvQueueFillState ── */
/* Receive-queue ring indices at byte_200AC20 (head) and byte_200AC22 (tail).
 * The ring has 8 slots. Returns one of the RECV_FILL_* states below. */
enum {
    RECV_FILL_BELOW_TWO = 0,    /* head - tail (mod 8) is 0 or 1 */
    RECV_FILL_AT_LEAST_TWO = 1, /* head - tail (mod 8) is 2 or more */
    RECV_FILL_INDICES_EQUAL = 2 /* head == tail */
};

#define RECV_QUEUE_SLOTS           8
#define RECV_QUEUE_BACKLOG_ENTRIES 2 /* pending entries that count as a backlog */

u32 recv_queue_fill_state(void) {
    s32 pending = byte_200AC20.unk_00 - byte_200AC22;

    if (pending == 0) {
        return RECV_FILL_INDICES_EQUAL;
    }
    if (pending < 0) {
        pending += RECV_QUEUE_SLOTS; /* wrap around the ring */
    }
    return pending >= RECV_QUEUE_BACKLOG_ENTRIES ? RECV_FILL_AT_LEAST_TWO : RECV_FILL_BELOW_TWO;
}

/* rfu_getRecvQueueFillState(lr) -> r1 = r3 = fill state; r5 is restored by the original's pop. */
Next rfu_getRecvQueueFillState(void) {
    u32 state = recv_queue_fill_state();
    R1 = state;
    R3 = state;
    RETURN_TO_CALLER();
}

/* ── decByte200AC22Mod8_803F090 ── */
/* decByte200AC22Mod8_803F090: 0803F090-0803F0A4 THUMB, bn6f asm03_1_1.s:13704.
 * Steps the 3-bit ring index at byte_200AC22 back by one, wrapping from 0 to 7. */
enum { RING_INDEX_MASK = 7 };

static void step_back_ring_index(void) {
    byte_200AC22 = (byte_200AC22 - 1) & RING_INDEX_MASK;
}

/* decByte200AC22Mod8_803F090: inputs lr, outputs none, clobbers nz c v r0 r1 r2, preserves r5. */
Next decByte200AC22Mod8_803F090(void) {
    step_back_ring_index();
    RETURN_TO_CALLER();
}

/* ── copyAdvanceAnimTileFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_flag_bits_e_setFlagBits(u32 bits);
/* generated wrapper: e_setFlagBits calls its typed function set_flag_bits_e_setFlagBits directly (C values, no guest registers) */
static inline void call_e_setFlagBits(u32 bits) {
    set_flag_bits_e_setFlagBits(bits);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum {
    ANIM_TILE_FRAME_BYTES = 0x40, /* spacing of the frames in the ring */
    ANIM_TILE_FRAME_COUNT = 8     /* frames in the ring (a power of two) */
};

/* layout as this function uses it: the start of the tile data being copied */

/* Copy animation tile data into the current frame of the ring at dest_base,
 * then advance the frame index (wrapping) and count the copy.
 * If either of the two checked source bytes is zero, set flag bit 1 first. */
void copy_advance_anim_tile_frame(AnimTileSource *src, u32 size, Rec_copy_advance_anim_tile_frame_state *state,
                                  u32 dest_base) {
    if (src->unk_00 == 0 || src->unk_0C == 0) {
        call_e_setFlagBits(1);
    }

    /* Read the current frame index before the copy, as the original does. */
    u8 frame = state->unk_03;
    u32 dest = dest_base + ANIM_TILE_FRAME_BYTES * frame;
    copy_by_eight_words_CopyByEightWords((uintptr_t)src, dest, size, dest_base);

    state->unk_03 = (frame + 1) & (ANIM_TILE_FRAME_COUNT - 1);
    state->unk_08++;
}

/* copyAdvanceAnimTileFrame(r0 = src, r1 = size, r2 = state, r3 = dest base)
 * r3 still holds the dest base on return; r6 and r7 are left as they were on entry. */
Next copyAdvanceAnimTileFrame(void) {
    u32 dest_base = R3;
    copy_advance_anim_tile_frame(G(AnimTileSource, R0), R1, G(Rec_copy_advance_anim_tile_frame_state, R2), dest_base);
    R3 = dest_base;
    RETURN_TO_CALLER();
}

/* ── queue_pushRingEntry ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

#define RING_SLOT_COUNT_queue_pushRingEntry 8
#define RING_BLOCK_BYTES                    0xC

/* Write both 12-byte blocks into the ring slot at the write index, then advance the index. */
void push_ring_entry(u32 first_block, u32 second_block) {
    u32 index = byte_200AC23;
    u32 slot = (uintptr_t)&byte_200BC70[index];

    copy_words_CopyWords(first_block, slot, RING_BLOCK_BYTES);
    /* the second block follows the first one in the slot */
    copy_words_CopyWords(second_block, slot + RING_BLOCK_BYTES, RING_BLOCK_BYTES);

    byte_200AC23 = (index + 1) & (RING_SLOT_COUNT_queue_pushRingEntry - 1);
}

/* queue_pushRingEntry: r0 = first block source, r1 = second block source.
 * r5 and r7 are pushed and popped by the original, so they are left unchanged.
 * The copy routine does not keep r3, which the original preserves, so it is restored here. */
Next queue_pushRingEntry(void) {
    u32 saved_r3 = R3;
    push_ring_entry(R0, R1);
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── link_readRingSlotAndAdvance_803F118 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline CopyWordsFlags call_CopyWords_sub_803F118(u32 src, u32 dest, u32 size) {
    return copy_words_CopyWords(src, dest, size);
}

enum {
    RING_SLOT_COUNT_sub_803F118 = 8,
    RING_SLOT_SIZE = 0x40,
    SLOT_SECOND_PART = 0xC, /* offset of the second block within a slot */
    DEST_SECOND_PART = 0x10 /* offset of the second block within the destination */
};

/* Copy the current slot of the 8-entry ring at byte_200BC70 out to dest (two
 * blocks of `size` bytes each), then advance the ring's read index. */
CopyWordsFlags read_ring_slot(u32 dest, u32 size) {
    u32 index = byte_200AC21;
    call_CopyWords_sub_803F118(A_byte_200BC70 + index * RING_SLOT_SIZE, dest, size);

    /* The original reloads the index before the second copy. */
    index = byte_200AC21;
    CopyWordsFlags result = call_CopyWords_sub_803F118(A_byte_200BC70 + index * RING_SLOT_SIZE + SLOT_SECOND_PART,
                                                       dest + DEST_SECOND_PART, size);

    byte_200AC21 = (index + 1) & (RING_SLOT_COUNT_sub_803F118 - 1);
    return result;
}

/* link_readRingSlotAndAdvance_803F118(r0 = destination, r1 = size of each block)
 * r2/r3 are left as the last CopyWords leaves them; r5/r7 are unchanged. */
Next link_readRingSlotAndAdvance_803F118(void) {
    u32 size = R1, saved_r3 = R3;
    read_ring_slot(R0, size);
    R2 = size, R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── get_eLinkDiffState ── */
enum {
    LINK_DIFF_EQUAL = 2,    /* status: the two bytes match */
    LINK_DIFF_WRAP = 8,     /* added to a negative difference to wrap it around */
    LINK_DIFF_LARGE_MIN = 6 /* smallest wrapped difference that gives status 1 */
};

/* Classify the link difficulty from the two bytes at 0x0200AC21 and 0x0200AC23.
 * Returns 2 when the bytes are equal, 1 when the adjusted difference is at least 6, else 0. */
u32 classify_link_diff(void) {
    s32 diff = byte_200AC23 - byte_200AC21;
    s32 adjusted;

    if (diff == 0) {
        return LINK_DIFF_EQUAL;
    }
    if (diff > 0) {
        adjusted = diff;
    } else {
        adjusted = diff + LINK_DIFF_WRAP;
    }

    return adjusted >= LINK_DIFF_LARGE_MIN ? 1 : 0;
}

/* get_eLinkDiffState: 0803F158-0803F17C THUMB, bn6f asm03_1_1.s:13829
 * The status is returned twice over, as the original leaves it. */
Next get_eLinkDiffState(void) {
    R3 = classify_link_diff();
    R1 = R3;
    RETURN_TO_CALLER();
}

/* ── link_compareWithPreviousSlot_803F17C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 compare_record_fields(u8 *current, u8 *previous);
typedef struct {
    u32 result;
    u32 value;
} call_sub_803F1C0_result;
/* generated wrapper: link_getSequenceByteFlags_803F1C0 calls its typed function compare_record_fields directly (C values, no guest registers) */
static inline call_sub_803F1C0_result call_sub_803F1C0(u8 *previous, u32 current) {
    u32 result = compare_record_fields(G(u8, current), previous);
    return (call_sub_803F1C0_result){result, 13};
}

/* Scan result: the comparison result, plus the scan offset or the comparison's second value. */

#define SCAN_END_TAG    0x00 /* a zero tag ends the scan */
#define SCAN_SKIP_TAG   0xFE /* a 0xFE tag means "skip this entry" */
#define SCAN_STRIDE     12   /* entries are 12 bytes apart */
#define SCAN_DEFAULT_R0 0x20 /* result when nothing is handed out */
#define SCAN_SLOT_BYTES 0x40 /* size of one slot in the pool */
#define SCAN_SLOT_MASK  7    /* the slot number wraps within 0..7 */

/* Look at the 12-byte entries starting at base. A zero tag ends the list. A
 * 0xFE tag skips to the next entry, and if the second entry is also skipped
 * the default is returned. Otherwise compare the entries at base with the
 * slot picked from the current index byte (link_getSequenceByteFlags_803F1C0). */
ScanResult_sub_803F17C scan_entries_and_call(u8 *base) {
    u32 offset = 0;

    for (;;) {
        u8 tag = base[offset];
        if (tag == SCAN_END_TAG) {
            return (ScanResult_sub_803F17C){SCAN_DEFAULT_R0, offset};
        }
        if (tag != SCAN_SKIP_TAG) {
            break;
        }
        offset += SCAN_STRIDE;
        if (offset > SCAN_STRIDE) {
            return (ScanResult_sub_803F17C){SCAN_DEFAULT_R0, offset};
        }
    }

    /* Slot = (current index - 1) wrapped to 0..7. */
    u32 current = unk_200AC30.unk_03;
    u32 slot = (current - 1) & SCAN_SLOT_MASK;
    u32 slot_addr = A_word_200A010 + slot * SCAN_SLOT_BYTES;

    call_sub_803F1C0_result called = call_sub_803F1C0(base, slot_addr);
    return (ScanResult_sub_803F17C){called.result, called.value};
}

/* link_compareWithPreviousSlot_803F17C(r0 = base) -> r0 = result, r2 = scan offset or callee r2 */
Next link_compareWithPreviousSlot_803F17C(void) {
    ScanResult_sub_803F17C result = scan_entries_and_call(G(u8, R0));
    R0 = result.r0;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── link_getSequenceByteFlags_803F1C0 ── */
/* Layout as this function uses it: a buffer holds two entries, each with a
 * counter byte. */
typedef struct {
    u8 unk_00;
    u8 Counter;
    u8 pad_02[0xA];
} LinkEntry;

enum {
    COUNTER_JUMPED_FLAG = 1,         /* shifted left by the entry number */
    COUNTER_UNCHANGED_FLAG = 1 << 2, /* shifted left by the entry number */
    NEW_COUNTERS_DIFFER_FLAG = 1 << 4
};

/* Flag for how one entry's counter moved between the old and new buffer:
 * none if it advanced by one (mod 256), the "unchanged" flag if it stayed the
 * same, else the "jumped" flag. */
static u32 field_change_bits(u8 old_counter, u8 new_counter, u32 index) {
    u8 expected_counter = old_counter + 1;
    if (new_counter == expected_counter) {
        return 0;
    }
    if (new_counter == old_counter) {
        return COUNTER_UNCHANGED_FLAG << index;
    }
    return COUNTER_JUMPED_FLAG << index;
}

/* Compare the counters of both entries in the old and new buffers, and also
 * flag when the two new counters differ from each other. */
u32 compare_record_fields(u8 *old_buffer, u8 *new_buffer) {
    LinkEntry *old_entries = (LinkEntry *)old_buffer;
    LinkEntry *new_entries = (LinkEntry *)new_buffer;
    u32 flags = 0;
    flags |= field_change_bits(old_entries[0].Counter, new_entries[0].Counter, 0);
    flags |= field_change_bits(old_entries[1].Counter, new_entries[1].Counter, 1);
    if (new_entries[0].Counter != new_entries[1].Counter) {
        flags |= NEW_COUNTERS_DIFFER_FLAG;
    }
    return flags;
}

/* link_getSequenceByteFlags_803F1C0(r0 = new buffer, r1 = old buffer) -> r0 = flags, r2 = 13 */
Next link_getSequenceByteFlags_803F1C0(void) {
    R0 = compare_record_fields(G(u8, R1), G(u8, R0));
    R2 = 13;
    RETURN_TO_CALLER();
}

/* ── compareEntryBytesWithWrap_803F214 ── */
/* Results of comparing two ring entries' sequence bytes, and the low-byte limit under
 * which a negative difference still counts as ahead (the sequence wrapped around). */
enum { SEQ_SAME = 0, SEQ_AHEAD = 1, SEQ_BEHIND = 2, SEQ_WRAP_LIMIT = 7 };

/* Compares one sequence byte of each ring entry, returning SEQ_SAME if the values are equal,
 * SEQ_AHEAD if the difference is positive, and for a negative difference SEQ_AHEAD when its
 * low byte is below the wrap limit, else SEQ_BEHIND. When `swapped` is nonzero, the fields are
 * taken from the opposite entries (entry B offset 13 against entry A offset 1, instead of
 * B offset 1 against A offset 13). */
u32 compare_record_bytes(u8 *recA, Rec_compare_record_bytes_recB *recB, u32 swapped) {
    /* the first entry has the same layout as the second */
    Rec_compare_record_bytes_recB *entryA = (Rec_compare_record_bytes_recB *)recA;
    s32 diff;

    if (swapped != 0) {
        diff = recB->unk_0D - entryA->unk_01;
    } else {
        diff = recB->unk_01 - entryA->unk_0D;
    }

    if (diff == 0) {
        return SEQ_SAME;
    }
    if (diff > 0) {
        return SEQ_AHEAD;
    }
    if ((diff & 0xFF) < SEQ_WRAP_LIMIT) {
        return SEQ_AHEAD;
    }
    return SEQ_BEHIND;
}

/* compareEntryBytesWithWrap_803F214(r0 = recA, r1 = recB, r2 = swapped flag) -> r0.
 * Only r0 is written; r4-r7 are restored by the original's pop and are left alone. */
Next compareEntryBytesWithWrap_803F214(void) {
    R0 = compare_record_bytes(G(u8, R0), G(Rec_compare_record_bytes_recB, R1), R2);
    RETURN_TO_CALLER();
}

/* ── rfu_stepRingEntryMatch_803F26C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 advance_entry_cursor(Rec_advance_entry_cursor_entry *entry);
/* generated wrapper: ring_findSlotWithSuccessorByte_803F460 calls its typed function advance_entry_cursor directly (C values, no guest registers) */
static inline u32 call_sub_803F460(Rec_advance_entry_cursor_entry *entry) {
    return advance_entry_cursor(entry);
}

u32 compare_record_fields(u8 *current, u8 *previous);
/* generated wrapper: link_getSequenceByteFlags_803F1C0 calls its typed function compare_record_fields directly (C values, no guest registers) */
static inline u32 call_sub_803F1C0_sub_803F26C(u8 *previous, u8 *current) {
    return compare_record_fields(current, previous);
}

u32 compare_record_bytes(u8 *recA, Rec_compare_record_bytes_recB *recB, u32 swapped);
/* generated wrapper: compareEntryBytesWithWrap_803F214 calls its typed function compare_record_bytes directly (C values, no guest registers) */
static inline u32 call_sub_803F214(u8 *recA, Rec_compare_record_bytes_recB *recB, u32 swapped) {
    return compare_record_bytes(recA, recB, swapped);
}

void push_ring_entry(u32 first_block, u32 second_block);
/* generated wrapper: queue_pushRingEntry calls its typed function push_ring_entry directly (C values, no guest registers) */
static inline void call_queue_pushRingEntry(u32 first_block, u32 second_block) {
    push_ring_entry(first_block, second_block);
}

void test_and_clear_work_flag(void);
/* generated wrapper: testAndClearWorkFlag calls its typed function test_and_clear_work_flag directly (C values, no guest registers) */
static inline void call_testAndClearWorkFlag_sub_803F26C(void) {
    test_and_clear_work_flag();
}

#define RING_SLOTS      8
#define RING_ENTRY_SIZE 0x40

/* Result bits of the sequence byte comparison. */
enum { FIRST_SEQUENCE_DIFFERS = 1 << 0, FIRST_SEQUENCE_EQUAL = 1 << 2, SECOND_SEQUENCE_EQUAL = 1 << 3 };

/* Check the incoming packet against the ring slot awaiting it.
 * - On the first call, just start the read index at the current write index.
 * - If the packet is accepted for the read slot, queue a payload copy and advance the read index.
 * - Otherwise, the write index may be stepped back one slot. */
void process_incoming_packet(RingEntry *packet) {
    if (byte_200AC34[0] == 0) {
        byte_200AC35 = byte_200AC33;
        byte_200AC34[0] = 1;
        return;
    }

    if (call_sub_803F460((Rec_advance_entry_cursor_entry *)&unk_200AC30) != 0) {
        return;
    }

    RingEntry *ring = word_200A010;
    RingEntry *slot = &ring[byte_200AC35];
    u32 other_index = (byte_200AC23 - 1) & (RING_SLOTS - 1);

    /* The first sequence byte's result selects which way the payload is copied. */
    u32 from_packet = 0;
    if (call_sub_803F1C0_sub_803F26C((u8 *)slot, (u8 *)&byte_200BC70[other_index]) &
        (FIRST_SEQUENCE_DIFFERS | FIRST_SEQUENCE_EQUAL)) {
        from_packet = 1;
    }

    if (call_sub_803F214((u8 *)packet, (Rec_compare_record_bytes_recB *)slot, from_packet) == 0) {
        if (from_packet) {
            call_queue_pushRingEntry((uintptr_t)packet, (uintptr_t)&slot->PayloadStart);
        } else {
            call_queue_pushRingEntry((uintptr_t)slot, (uintptr_t)&packet->PayloadStart);
        }

        if (packet->HeaderSequence == packet->PayloadSequence) {
            call_testAndClearWorkFlag_sub_803F26C();
        }

        byte_200AC35 = (byte_200AC35 + 1) & (RING_SLOTS - 1);
    } else {
        u32 previous = (byte_200AC33 - 1) & (RING_SLOTS - 1);
        u32 flags = call_sub_803F1C0_sub_803F26C((u8 *)&ring[previous], (u8 *)packet);

        if ((flags & (FIRST_SEQUENCE_EQUAL | SECOND_SEQUENCE_EQUAL)) ==
            (FIRST_SEQUENCE_EQUAL | SECOND_SEQUENCE_EQUAL)) {
            byte_200AC33 = previous;
        }
    }
}

/* rfu_stepRingEntryMatch_803F26C(r0 = incoming packet); r4-r7 are preserved */
Next rfu_stepRingEntryMatch_803F26C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    process_incoming_packet(G(RingEntry, R0));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── testAndClearWorkFlag ── */
/* Clears the work flag byte at 0x0200AC34 if it is set; leaves it alone otherwise. */
void test_and_clear_work_flag(void) {
    u8 *flag_addr = byte_200AC34;
    if (*flag_addr != 0) {
        *flag_addr = 0;
    }
}

/* testAndClearWorkFlag (0803F324): no register inputs beyond lr, no outputs. */
Next testAndClearWorkFlag(void) {
    test_and_clear_work_flag();
    RETURN_TO_CALLER();
}

/* ── rfu_prepareLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScanResult_sub_803F17C scan_entries_and_call(u8 *base);
typedef struct {
    u32 status;
    u32 leftover;
} call_sub_803F17C_result;
/* generated wrapper: sub_803F17C calls its typed function scan_entries_and_call directly (C values, no guest registers) */
static inline call_sub_803F17C_result call_sub_803F17C(u8 *base) {
    ScanResult_sub_803F17C result = scan_entries_and_call(base);
    return (call_sub_803F17C_result){result.r0, result.r2};
}

void copy_advance_anim_tile_frame(AnimTileSource *src, u32 size, Rec_copy_advance_anim_tile_frame_state *state,
                                  u32 dest_base);

void test_and_clear_work_flag(void);
/* generated wrapper: testAndClearWorkFlag calls its typed function test_and_clear_work_flag directly (C values, no guest registers) */
static inline void call_testAndClearWorkFlag(void) {
    test_and_clear_work_flag();
}

void process_incoming_packet(RingEntry *packet);

void set_flag_bits_e_setFlagBits(u32 bits);
/* generated wrapper: e_setFlagBits calls its typed function set_flag_bits_e_setFlagBits directly (C values, no guest registers) */
static inline void call_e_setFlagBits_rfu_prepareLinkState(u32 bits) {
    set_flag_bits_e_setFlagBits(bits);
}

#define LINK_STATUS_RESYNC_MASK 0x1C /* these status bits process the incoming packet before the copy */
#define LINK_STATUS_FLAG_MASK   0x03 /* these status bits raise flag bit 1 before the copy */
#define LINK_FLAG_BITS          2

/* Copy the current frame of the main link buffer. */
static void copy_main_link_frame(u8 *packet, u32 size) {
    copy_advance_anim_tile_frame((AnimTileSource *)packet, size, (Rec_copy_advance_anim_tile_frame_state *)&unk_200AC30,
                                 A_word_200A010);
}

/* Check the link status and copy this frame's link data accordingly. */
void prepare_link_state(u8 *arg0, u32 arg1) {
    call_sub_803F17C_result link = call_sub_803F17C(arg0);

    if (link.status == 0) {
        /* Clean status: copy both buffer pairs, then clear the work flag. */
        copy_advance_anim_tile_frame((AnimTileSource *)arg0, arg1,
                                     (Rec_copy_advance_anim_tile_frame_state *)&byte_200AC20, A_byte_200BC70);
        copy_main_link_frame(arg0, arg1);
        call_testAndClearWorkFlag();
        return;
    }

    if (link.status & LINK_STATUS_RESYNC_MASK) {
        process_incoming_packet((RingEntry *)arg0);
    } else if (link.status & LINK_STATUS_FLAG_MASK) {
        call_e_setFlagBits_rfu_prepareLinkState(LINK_FLAG_BITS);
    }

    copy_main_link_frame(arg0, arg1);
}

/* rfu_prepareLinkState(r0, r1); r4-r7 are left as the caller had them */
Next rfu_prepareLinkState(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    prepare_link_state(G(u8, R0), R1);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_checkEntryPairEmpty ── */
/* Entry table layout: 0x40 bytes per table index, with 12-byte entries.
 * An unused entry holds the 16-bit value 0xFE. */
#define RFU_ENTRY_EMPTY_VALUE 0xFE
#define RFU_ENTRY_PAIR_SIZE   2

/* One entry of a block, layout as this function uses it. */
typedef struct {
    u16 Value;
    u8 pad_02[10];
} RfuPairEntry;

/* One 0x40-byte block of the table; only its first two entries are checked here. */
typedef struct {
    RfuPairEntry Entries[RFU_ENTRY_PAIR_SIZE];
    u8 pad_18[0x28];
} RfuEntryBlock;

/* Checks the first two entries of the table selected by the byte at byte_200AC33.
 * Returns 0 if both entries are empty, otherwise 1. */
u32 check_entry_pair_empty(void) {
    const RfuEntryBlock *block = &((const RfuEntryBlock *)word_200A010)[byte_200AC33];

    for (u32 i = 0; i < RFU_ENTRY_PAIR_SIZE; i++) {
        if (block->Entries[i].Value != RFU_ENTRY_EMPTY_VALUE) {
            return 1;
        }
    }
    return 0;
}

/* rfu_checkEntryPairEmpty: result is 0 if the entry pair is empty, else 1. */
Next rfu_checkEntryPairEmpty(void) {
    R0 = check_entry_pair_empty();
    RETURN_TO_CALLER();
}

/* ── link_getRingState_803F3D8 ── */
/* Ring of 8 records (0x40 bytes each) starting at 0x200A010, directly after the
 * halfword word_200A00E. The control block unk_200AC30 holds an enable flag
 * and the write and read indices. */
enum {
    RING_STATE_DISABLED = 0,
    RING_STATE_NORMAL = 1, /* few records pending, or newest check gap is 1 */
    RING_STATE_GAP = 2,    /* newest record's check gap is not 1 */
    RING_COUNT = 8,
    RING_INDEX_MASK_link_getRingState_803F3D8 = RING_COUNT - 1,
    RING_MIN_PENDING = 3, /* records must pile up this far before checking */
    REC_CHECK_OFS = 0xD   /* offset of a record's check byte */
};

/* One ring record; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 seq; /* sequence byte */
    u8 pad_02[11];
    u8 check; /* at REC_CHECK_OFS */
    u8 pad_0E[50];
} RingRecord;

/* State: 0 = ring disabled; 1 = enabled but fewer than 3 pending records,
 * or the newest record's check gap is 1; 2 = otherwise.
 * The sequence-match flag and check offset are returned as passed in on the
 * early exits. */
RingCheck check_ring_state(u32 sequence_matches, u32 check_offset) {
    Rec_unk_200AC30 *ctrl = &unk_200AC30;
    /* the records follow word_200A00E in memory */
    const RingRecord *ring = (const RingRecord *)(&word_200A00E + 1);
    u32 write_idx, read_idx, prev_idx;
    const RingRecord *oldest, *newest;
    s32 pending, gap;
    u8 expected_seq;

    if (ctrl->unk_04 == 0) {
        return (RingCheck){RING_STATE_DISABLED, sequence_matches, check_offset};
    }

    /* Number of pending records = (write - read) modulo the ring size. */
    write_idx = ctrl->unk_03;
    read_idx = ctrl->unk_05;
    pending = write_idx - read_idx;
    if (pending < 0) {
        pending += RING_COUNT;
    }
    if (pending < RING_MIN_PENDING) {
        return (RingCheck){RING_STATE_NORMAL, sequence_matches, check_offset};
    }

    /* Compare the oldest record's sequence byte with the successor of the
     * sequence byte in the slot named by the latest-slot counter. */
    oldest = &ring[read_idx];
    prev_idx = (byte_200AC21 - 1) & RING_INDEX_MASK_link_getRingState_803F3D8;
    expected_seq = byte_200BC70[prev_idx].unk_01 + 1;
    sequence_matches = expected_seq == oldest->seq;

    /* Check the most recently written record: the gap between its two bytes. */
    check_offset = REC_CHECK_OFS;
    newest = &ring[(write_idx - 1) & RING_INDEX_MASK_link_getRingState_803F3D8];
    gap = newest->seq - newest->check;
    if (gap < 0) {
        gap = -gap;
    }
    return (RingCheck){gap == 1 ? RING_STATE_NORMAL : RING_STATE_GAP, sequence_matches, check_offset};
}

Next link_getRingState_803F3D8(void) {
    RingCheck result = check_ring_state(R2, R3);
    R0 = result.state;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── ring_findSlotWithSuccessorByte_803F460 ── */
enum {
    RING_SLOTS_ring_findSlotWithSuccessorByte_803F460 = 8 /* slots in the entry ring, a power of two */
};

/* Search the entry ring from the cursor slot for an entry whose byte 1 or byte 0xD is one
 * more (with 8-bit wrap-around) than the same byte of the reference entry. The reference
 * entry is the one before the index held in byte_200AC20.unk_03.
 * Returns 0 with the cursor left on the matching slot, or 1 when the next slot would be
 * the limit slot (the cursor then stays on the last slot checked). */
u32 advance_entry_cursor(Rec_advance_entry_cursor_entry *entry) {
    /* The ring entries have the same layout as the reference entries. */
    /* word_200A010 has no typed global yet */
    const Rec_byte_200BC70 *ring = (Rec_byte_200BC70 *)word_200A010;

    for (;;) {
        u32 cursor = entry->unk_05;
        const Rec_byte_200BC70 *slot = &ring[cursor];

        u32 ref_index = (byte_200AC20.unk_03 - 1) & (RING_SLOTS_ring_findSlotWithSuccessorByte_803F460 - 1);
        const Rec_byte_200BC70 *ref = &byte_200BC70[ref_index];

        if (slot->unk_01 == (u8)(ref->unk_01 + 1)) {
            return 0;
        }
        if (slot->unk_0D == (u8)(ref->unk_0D + 1)) {
            return 0;
        }

        /* Step the cursor forward within the ring; stop at the limit. */
        u32 next_cursor = (cursor + 1) & (RING_SLOTS_ring_findSlotWithSuccessorByte_803F460 - 1);
        if (next_cursor == entry->unk_03) {
            return 1;
        }
        entry->unk_05 = next_cursor;
    }
}

Next ring_findSlotWithSuccessorByte_803F460(void) {
    R0 = advance_entry_cursor(G(Rec_advance_entry_cursor_entry, R5));
    RETURN_TO_CALLER();
}

/* ── clear_e200AD04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_clear_e200AD04(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Size of the field being cleared, in bytes. */
enum { WORD_SIZE_BYTES = 4 };

/* Zero the 4-byte word at word_200AD04 by filling it with zero bytes.
 * The ZeroFillByByte wrapper leaves its loop cursor as the original does, so nothing is returned. */
void clear_word_200AD04(void) {
    call_ZeroFillByByte_clear_e200AD04(&word_200AD04, WORD_SIZE_BYTES);
}

/* clear_e200AD04() -> () ; r2 is left by the ZeroFillByByte call */
Next clear_e200AD04(void) {
    clear_word_200AD04();
    RETURN_TO_CALLER();
}

/* ── sub_803F4D4 ── */
/* Returns 1 when either of the two flag bytes at word_200AD04 is zero, else 0.
 * Byte 1 is checked first; byte 0 is read only when byte 1 is nonzero. */
static u32 flag_pair_has_clear_byte(void) {
    u8 *base = &word_200AD04;
    if (base[1] == 0) {
        return 1;
    }
    if (*base == 0) {
        return 1;
    }
    return 0;
}

/* sub_803F4D4: r2 = 1 if a flag byte is clear, else 0. Clobbers r0-r2 only. */
Next sub_803F4D4(void) {
    R2 = flag_pair_has_clear_byte();
    RETURN_TO_CALLER();
}

/* ── setByte_200AD04_803F4EC ── */
/* Store the low byte of the value into the global byte variable word_200AD04.
 * Returns the address written, which the original leaves in the output register. */
u32 store_byte_word_200AD04(u8 value) {
    word_200AD04 = value; /* Single global byte in IWRAM */
    return A_word_200AD04;
}

Next setByte_200AD04_803F4EC(void) {
    store_byte_word_200AD04((u8)R0);
    RETURN_TO_CALLER();
}

/* ── setByte200AD05_803F4F4 ── */
/* setByte200AD05_803F4F4: set the byte at 0x200AD05 (word 0x200AD04 + 1) to 1. */
static void set_byte_200AD05_flag(void) {
    byte_200AD05 = 1;
}

/* setByte200AD05_803F4F4: no inputs or outputs beyond the return address. */
Next setByte200AD05_803F4F4(void) {
    set_byte_200AD05_flag();
    RETURN_TO_CALLER();
}

/* ── setHalfword200AD06To180_803F500 ── */
/* Frames the timer is set to: 3 seconds at 60 fps. */
enum { TIMER_RESET_FRAMES = 180 };

/* Sets the timer halfword at word_200AD06 (word_200AD04 + 2) to 3 seconds.
 * Takes no arguments and returns nothing. */
void reset_timer_to_180_frames(void) {
    /* The header declares no variable or member for this timer halfword */
    word_200AD06 = TIMER_RESET_FRAMES;
}

/* setHalfword200AD06To180_803F500: no inputs or outputs; clobbers the flags and two scratch registers. */
Next setHalfword200AD06To180_803F500(void) {
    reset_timer_to_180_frames();
    RETURN_TO_CALLER();
}

/* ── startScreen_set200AD06To120_803F50C ── */
/* Values the two entry points put in the start screen's halfword. */
enum { START_SCREEN_MAIN_ENTRY_VALUE = 0x78, START_SCREEN_SECOND_ENTRY_VALUE = 0xF0 };

/* The start screen's word at word_200AD04, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 unk_02;
} StartScreenWord;

/* Stores value in the second halfword of the start screen's word and returns the word's address. */
u32 store_second_halfword(u16 value) {
    ((StartScreenWord *)&word_200AD04)->unk_02 = value;
    return A_word_200AD04;
}

/* startScreen_set200AD06To120_803F50C: stores 120 into the second halfword of word_200AD04. */
Next startScreen_set200AD06To120_803F50C(void) {
    store_second_halfword(START_SCREEN_MAIN_ENTRY_VALUE);
    RETURN_TO_CALLER();
}

/* loc_803F512: the second entry point, which stores 240 there instead and also
 * hands the word's address back to the caller. */
Next loc_803F512(void) {
    R1 = store_second_halfword(START_SCREEN_SECOND_ENTRY_VALUE);
    RETURN_TO_CALLER();
}

/* ── notZero_eByte200AD04 ── */
/* Returns the byte at word_200AD04 (the caller branches on it being zero or not). */
u32 read_event_byte_200AD04(void) {
    return word_200AD04; /* Event/state byte at 0x200AD04 */
}

/* notZero_eByte200AD04: leaves the address of word_200AD04 in R1, the byte there in R0,
 * and sets the N/Z flags from that byte. */
Next notZero_eByte200AD04(void) {
    R0 = read_event_byte_200AD04();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── tickCountdownGate_803F530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_tickCountdownGate_803F530(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

typedef struct {
    u32 out2, out3, flushValue, out5, gateResult, out7, out8, out9, out10, out11, out12;
    bool z, n;
} call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530
call_battle_getLinkStateCode_803F560_tickCountdownGate_803F530(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG()};
}

u32 store_byte_word_200AD04(u8 value);
/* generated wrapper: setByte_200AD04_803F4EC calls its typed function store_byte_word_200AD04 directly (C values, no guest registers) */
static inline void call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(u32 value) {
    store_byte_word_200AD04((u8)value);
}

/* tickCountdownGate_803F530 (0x0803F530): decrements a countdown while the
 * link state is non-zero. Returns the value the original's final test
 * examines (0 sets Z, nonzero sets N/NZ). */
u32 tick_countdown_gate(u32 contextA, u32 contextB, u32 contextC, u32 contextD, u32 contextE) {
    /* Nothing to do while the gate byte at 200AD04 is zero. */
    if (call_notZero_eByte200AD04_tickCountdownGate_803F530()) {
        return 0;
    }

    /* Query the link state code with mode 1. */
    call_battle_getLinkStateCode_803F560_result_tickCountdownGate_803F530 link =
        call_battle_getLinkStateCode_803F560_tickCountdownGate_803F530(1, contextA, contextB, contextC, contextD,
                                                                       contextE);
    if (link.z) {
        /* Link state code is zero: flush the byte with the value the link query left. */
        call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(link.flushValue);
        return link.gateResult;
    }

    /* Otherwise count the halfword at 200AD06 down by one. */
    /* Gate countdown halfword */
    u32 remaining = word_200AD06 - 1;
    word_200AD06 = remaining;
    if (remaining != 0) {
        return 1; /* Still counting. */
    }

    /* Countdown finished: clear the gate byte. */
    call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(0);
    return 0;
}

/* Thin adapter: the original pops r4 and r6 on return, so they are restored
 * to their entry values after the calls. The flags come from the typed
 * function's result. */
Next tickCountdownGate_803F530(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 flags = tick_countdown_gate(R5, R8, R9, R11, R12);
    R4 = savedR4;
    R6 = savedR6;
    SET_FLAGS_NZ(flags);
    RETURN_TO_CALLER();
}

/* ── battle_getLinkStateCode_803F560 ── */
/* Battle-mode, link-slot and link-code values used by the state-code logic. */
enum {
    LINK_MODE_POLL = 2,          /* battle mode: poll the link partner */
    LINK_MODE_KEEP = 4,          /* battle mode: keep the 0xFF code */
    LINK_SLOT_COUNT = 4,         /* number of link slots scanned */
    LINK_SLOT_DROP_STATE = 2,    /* slot state that drops the code to 0 */
    LINK_CODE_KEEP = 0xFF,       /* state code: keep the current link state */
    LINK_CODE_OTHER_MODE = 0x80, /* state code: any battle mode other than poll or keep */
    LINK_CODE_DROPPED = 0,       /* state code: a link slot dropped out */
    LINK_POLL_NO_DATA = 0xFF,    /* partner poll result: no data arrived */
};

/* Result of battle_getLinkStateCode_803F560: the state code, the auxiliary value left
 * by the last callee, and the entry values of the preserved registers (which the
 * original pushes and pops, so they end unchanged). */

/* register form: calls battle_updateLinkState_803DEB4 outside this file, which has no typed C interface yet */
static u32 current_battle_mode(u32 *r1_out) {
    R6 = LINK_CODE_KEEP; /* the caller always passes 0xFF in r6 */
    GUEST_CALL(battle_updateLinkState_803DEB4);
    *r1_out = R1; /* r1 leftover: becomes the final r1 unless overwritten later */
    return R0;
}

/* register form: calls e_pickBre5TagBlock outside this file, which has no typed C interface yet */
static u32 poll_link_partner(u32 *r2_out) {
    R0 = 0;
    R1 = 1;
    R6 = LINK_CODE_KEEP; /* r6 still holds 0xFF at this point */
    GUEST_CALL(e_pickBre5TagBlock);
    *r2_out = R2; /* the answer also arrives in r2; the caller moves it into r1 */
    return R0;
}

/* register form: calls battle_getTimerEnableFlag outside this file, which has no typed C interface yet */
static u32 link_player_state(u32 slot, u32 running_result, u32 entry_r4) {
    R0 = slot;
    R7 = slot;            /* r7 is the loop counter here */
    R4 = entry_r4 + slot; /* the original bumps r4 once per earlier iteration */
    R6 = running_result;  /* the running 0xFF/0 result is live in r6 */
    GUEST_CALL(battle_getTimerEnableFlag);
    return R0;
}

/* Work out a link-related state code.  Ask the battle mode first: the keep mode
 * keeps 0xFF, any other mode but the poll mode gives 0x80, and the poll mode asks
 * the link partner.  If the poll returns no data its auxiliary value becomes the
 * output's auxiliary value and the code stays 0xFF; otherwise scan the link slots
 * and drop the code to 0 when slot 1 or 3 is in the drop state (with the
 * auxiliary value cleared). */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
struct sub_803F560_result probe_link_state(u32 entry_slot_base, u32 entry_code_arg, u32 entry_loop_arg, u32 entry_r5,
                                           u32 entry_r8, u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    u32 kept_r4 = R4, kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R4 = entry_slot_base;
    R5 = entry_r5;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    struct sub_803F560_result out;
    u32 mode_aux;

    u32 mode = current_battle_mode(&mode_aux);
    if (mode == LINK_MODE_POLL) {
        u32 poll_aux;
        u32 poll = poll_link_partner(&poll_aux);
        if (poll == LINK_POLL_NO_DATA) {
            /* No data: the partner's auxiliary value is passed on; the code stays 0xFF. */
            out.code = LINK_CODE_KEEP;
            out.aux_value = poll_aux;
        } else {
            u32 result = LINK_CODE_KEEP;
            for (u32 slot = 0; slot < LINK_SLOT_COUNT; slot++) {
                /* slots 1 and 3 are the odd slots */
                if (link_player_state(slot, result, entry_slot_base) == LINK_SLOT_DROP_STATE && (slot & 1)) {
                    result = LINK_CODE_DROPPED;
                }
            }
            out.code = result;
            out.aux_value = 0;
        }
    } else if (mode == LINK_MODE_KEEP) {
        out.code = LINK_CODE_KEEP;
        out.aux_value = mode_aux;
    } else {
        out.code = LINK_CODE_OTHER_MODE;
        out.aux_value = mode_aux;
    }

    out.saved_slot_base = entry_slot_base;
    out.saved_code_arg = entry_code_arg;
    out.saved_loop_arg = entry_loop_arg;
    struct sub_803F560_result closed_result = out;
    R4 = kept_r4;
    R5 = kept_r5;
    return closed_result;
}

/* battle_getLinkStateCode_803F560: returns a link-state code in r0 (0xFF, 0x80 or 0).
 * N/Z come from the code; C/V are clear, as the original's trailing
 * "mov r0,r6" (a flag-setting ADDS with 0) plus TST leave them.
 * The auxiliary value varies by path; the other registers keep whatever the callees
 * left, and the preserved registers are restored to their entry values. */
Next battle_getLinkStateCode_803F560(void) {
    struct sub_803F560_result out = probe_link_state(R4, R6, R7, R5, R8, R9, R11, R12);
    R0 = out.code;
    R1 = out.aux_value;
    R4 = out.saved_slot_base;
    R6 = out.saved_code_arg;
    R7 = out.saved_loop_arg;
    SET_FLAGS_ADD(out.code, 0); /* ADDS code,#0 then TST: N/Z from code, C=V=0 */
    RETURN_TO_CALLER();
}

/* ── sub_803F5B0 ── */
enum {
    LATCH_FLAG_ACTIVE = 0x08,  /* latch is live */
    LATCH_FLAG_PENDING = 0x10, /* selection changed, update still pending */
    SELECTION_TIMER = 30,      /* frames to arm the timer with */
    CODE_TABLE_COUNT = 13,     /* table entries that are scanned */
    CODE_BASE = 0x127          /* table entry minus this gives the selection */
};

/* If the latch is live and not already pending, find its code in the table.
 * A new selection is stored, the pending flag is set and the timer is armed.
 * As used here: BoxY is the flag byte, flags_3E the selection index, the halfword
 * at Und_3C the timer and the low halfword of MugshotColorFilter_40 the code. */
static void update_selection_from_code(Chatbox *chatbox) {
    if (!(chatbox->BoxY & LATCH_FLAG_ACTIVE)) {
        return;
    }
    if (chatbox->BoxY & LATCH_FLAG_PENDING) {
        return;
    }

    u16 code = *(u16 *)&chatbox->MugshotColorFilter_40;
    for (u32 i = 0; i < CODE_TABLE_COUNT; i++) {
        u16 entry = byte_803F5FC[i];
        if (entry != code) {
            continue;
        }

        u32 selection = entry - CODE_BASE;
        if (selection == chatbox->flags_3E) {
            return; /* unchanged: nothing to do */
        }

        chatbox->flags_3E = selection;
        chatbox->BoxY |= LATCH_FLAG_PENDING;
        *(u16 *)&chatbox->Und_3C = SELECTION_TIMER;
        return;
    }
    /* Code not in the table: nothing changes. */
}

Next sub_803F5B0(void) {
    update_selection_from_code(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── copy_storeHalfwordRecord ── */
/* copy_storeHalfwordRecord: 0803F618-0803F62C THUMB, bn6f asm03_1_1.s:14602
 *
 * Stores the low halfword of value at A_byte_2009940 + 2*index + 8*stride_count
 * (index = r1, stride_count = r2). The original saves r0-r7 and lr on entry and
 * pops them on return, so r4 and r5 end up with their entry values. The adapter
 * therefore writes no output registers, even though the contract lists r4 and r5.
 */

/* One record is 4 halfwords, so each stride unit is 8 bytes. */
enum { RECORD_STRIDE_BYTES = 8 };

void store_halfword_record(u32 value, u32 index, u32 stride_count) {
    u32 record_stride = RECORD_STRIDE_BYTES; /* 8 bytes per stride unit */
    u32 offset = (index << 1) + stride_count * record_stride;
    byte_2009940[offset / sizeof(*byte_2009940)] = value;
}

Next copy_storeHalfwordRecord(void) {
    store_halfword_record(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── sub_803F62C ── */
enum {
    FLAG_BYTES_COUNT = 4,
};

/* Layout as this function uses it: four flag bytes starting at 0x0D of whatever record the caller passes. */
typedef struct {
    u8 pad_00[0x0D];
    u8 Flags_0D[FLAG_BYTES_COUNT];
} FlagBytesRecord;

/* Count how many of the record's four flag bytes equal 1.
 * Returns the count, which callers don't read. */
static u32 count_set_flag_bytes(FlagBytesRecord *record) {
    u32 count = 0;
    for (u32 i = 0; i < FLAG_BYTES_COUNT; i++) {
        if (record->Flags_0D[i] == 1) {
            count++;
        }
    }
    return count;
}

/* sub_803F62C(r5 = record) -> no outputs */
Next sub_803F62C(void) {
    (void)count_set_flag_bytes(G(FlagBytesRecord, R5));
    RETURN_TO_CALLER();
}

/* ── link_checkSlotWordsForA6C0_803F644 ── */
LinkSlotWords read_link_slot_words(void);

/* link_checkSlotWordsForA6C0_803F644: reads the four link slot words and checks
 * each against the sentinel 0xA6C0. The check stops at the first match, so the
 * returned value is the sentinel if any slot held it, else the last slot's word.
 * The words themselves are handed back through `words`. */
#define LINK_SLOT_SENTINEL 0xA6C0

u32 last_compared_result(LinkSlotWords *words) {
    *words = read_link_slot_words();
    if (words->Slot0 == LINK_SLOT_SENTINEL) {
        return words->Slot0;
    }
    if (words->Slot1 == LINK_SLOT_SENTINEL) {
        return words->Slot1;
    }
    if (words->Slot2 == LINK_SLOT_SENTINEL) {
        return words->Slot2;
    }
    return words->Slot3;
}

/* link_checkSlotWordsForA6C0_803F644: returns to the caller with the four slot
 * words, with Z set if any of them equals 0xA6C0, else with flags from comparing
 * the last slot's word against it. */
Next link_checkSlotWordsForA6C0_803F644(void) {
    LinkSlotWords words;
    u32 last = last_compared_result(&words);
    R2 = words.Slot2;
    SET_FLAGS_CMP(last, LINK_SLOT_SENTINEL);
    RETURN_TO_CALLER();
}

/* ── sub_803F664_readFourHalfwords2009940_803F664 ── */
/* The four consecutive link slot halfwords at 0x02009940; layout as this function uses it. */

/* Returns a copy of all four link slot words, read in slot order. */
LinkSlotWords read_link_slot_words(void) {
    const LinkSlotWords *slots = (const LinkSlotWords *)byte_2009940;
    LinkSlotWords words;
    words.Slot0 = slots->Slot0;
    words.Slot1 = slots->Slot1;
    words.Slot2 = slots->Slot2;
    words.Slot3 = slots->Slot3;
    return words;
}

/* sub_803F664_readFourHalfwords2009940_803F664(void) -> r0, r1, r2, r3 */
Next sub_803F664_readFourHalfwords2009940_803F664(void) {
    LinkSlotWords words = read_link_slot_words();
    R0 = words.Slot0;
    R1 = words.Slot1;
    R2 = words.Slot2;
    R3 = words.Slot3;
    RETURN_TO_CALLER();
}

/* ── rfu_countPlayersByStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline u32 call_battle_getTimerEnableFlag_rfu_countPlayersByStatus(u32 index) {
    return read_timer_enable_flag((u8)index).flag_value;
}

/* Status values returned by battle_getTimerEnableFlag that rfu_countPlayersByStatus counts. */
enum {
    PLAYER_STATUS_COUNTED_AS_FIRST = 1,
    PLAYER_STATUS_COUNTED_AS_SECOND = 2,
};

/* Per-status player counts for rfu_countPlayersByStatus.
 * count_status1: slots whose battle_getTimerEnableFlag returned PLAYER_STATUS_COUNTED_AS_FIRST.
 * count_status2: slots whose battle_getTimerEnableFlag returned PLAYER_STATUS_COUNTED_AS_SECOND. */
/* Bits 2..4 of eLinkState.Unk_48 hold the number of player slots. */
#define LINK_PLAYER_COUNT_MASK 0x1C

PlayerStatusCounts count_players_by_status(void) {
    PlayerStatusCounts counts = {0, 0};
    u32 link_flags = eLinkState.Unk_48;
    u32 player_count = (link_flags & LINK_PLAYER_COUNT_MASK) >> 2;

    for (u32 slot = 0; slot < player_count; slot++) {
        u32 status = call_battle_getTimerEnableFlag_rfu_countPlayersByStatus(slot);
        if (status == PLAYER_STATUS_COUNTED_AS_SECOND) {
            counts.count_status2++;
        } else if (status == PLAYER_STATUS_COUNTED_AS_FIRST) {
            counts.count_status1++;
        }
    }
    return counts;
}

/* rfu_countPlayersByStatus: r0 = count_status1, r1 = count_status2.
 * r4-r6 are restored by the original's pop, so the adapter leaves them alone. */
Next rfu_countPlayersByStatus(void) {
    PlayerStatusCounts counts = count_players_by_status();
    R0 = counts.count_status1;
    R1 = counts.count_status2;
    RETURN_TO_CALLER();
}

/* ── battle_resetStateForNewBattle_803F6B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

typedef struct {
    u32 r4;
} call_crt0_entry_trampoline_8000288_result;
/* register form: generated wrapper: crt0_entry_trampoline_8000288 has no typed C interface yet */
static inline call_crt0_entry_trampoline_8000288_result call_crt0_entry_trampoline_8000288(void) {
    GUEST_CALL(crt0_entry_trampoline_8000288);
    return (call_crt0_entry_trampoline_8000288_result){R4};
}

void reset_link_state_for_new_use(u32 state_ptr);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88(u32 state_ptr) {
    reset_link_state_for_new_use(state_ptr);
}

void link_reset_and_return(void);
/* generated wrapper: link_initAndResetKeepRegs_803DEAC calls its typed function link_reset_and_return directly (C values, no guest registers) */
static inline void call_sub_803DEAC(void) {
    link_reset_and_return();
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_sub_803DCE8_result;
/* register form: generated wrapper: link_initStateFromRecord_803DCE8 has no typed C interface yet */
static inline call_sub_803DCE8_result call_sub_803DCE8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(link_initStateFromRecord_803DCE8);
    return (call_sub_803DCE8_result){R4, R5, R6, R7};
}

/* register form: generated wrapper: battle_writeTagBlock200B1B0_813DBC0 has no typed C interface yet */
static inline void call_sub_813DBC0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_writeTagBlock200B1B0_813DBC0);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define LINK_STATE_TIMER_OFFSET  0x0C /* halfword in eLinkState */
#define LINK_STATE_TIMER_INITIAL 0x3C

/* Reset the battle and link state ahead of a new battle.
 * battleType selects the word from the table at dword_803F734 that is passed to battle_writeTagBlock200B1B0_813DBC0. */
void reset_state_for_new_battle(u32 battleType) {
    call_ZeroFillByHalfword(A_eStruct200F360, 0x20);
    call_crt0_entry_trampoline_8000288();

    /* reset the link state */
    call_eLinkState_ResetForNewUse_803DE88(0);
    call_sub_803DEAC();
    call_sub_803DCE8(0x10, 2, 4, 4);

    u32 typeParam = dword_803F734[battleType];
    call_sub_813DBC0(0, 0, typeParam);

    ST16(A_eLinkState + LINK_STATE_TIMER_OFFSET, LINK_STATE_TIMER_INITIAL);

    /* set event flag 0x172F (group 0x17, index 0x2F) */
    call_SetEventFlagFromImmediate(0x17, 0x2F);
}

/* battle_resetStateForNewBattle_803F6B0(r0 = battle type)
 * r2, r3, C and V are left as the final calls leave them. */
Next battle_resetStateForNewBattle_803F6B0(void) {
    reset_state_for_new_battle(R0);
    RETURN_TO_CALLER();
}

/* ── link_resetStateAndSetFlag172F_803F6F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_sub_803F6F4(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

void reset_link_state_for_new_use(u32 state_ptr);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88_sub_803F6F4(u32 state_ptr) {
    reset_link_state_for_new_use(state_ptr);
}

void camera_init_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3);
/* generated wrapper: link_initStateFromRecord_803DCE8 calls its typed function camera_init_sub_803DCE8 directly (C values, no guest registers) */
static inline void call_sub_803DCE8_sub_803F6F4(u32 ptr, u32 layout_ix, u32 r2, u32 r3) {
    camera_init_sub_803DCE8(ptr, layout_ix, r2, r3);
}

void init_record(u16 value8, u16 value6, u16 value4);
/* generated wrapper: battle_writeTagBlock200B1B0_813DBC0 calls its typed function init_record directly (C values, no guest registers) */
static inline void call_sub_813DBC0_sub_803F6F4(u32 value8, u32 value6, u32 value4) {
    init_record((u16)value8, (u16)value6, (u16)value4);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803F6F4(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

enum {
    LINK_BUFFER_SIZE = 0x20,     /* bytes cleared at eStruct200F360 */
    LINK_INIT_CLEAR_SIZE = 0x10, /* bytes cleared at each address of the init record */
    LINK_INIT_RECORD = 2,        /* init record used for this reset */
    LINK_INIT_THIRD_ARG = 4,
    LINK_INIT_FOURTH_ARG = 4,
    LINK_TIMER_FRAMES = 0x3C
};

/* layout as this function uses it: the link timer inside eLinkState */
typedef struct {
    u8 pad_00[0xC];
    u16 Timer;
} LinkStateTimerRecord;

/* Resets the link state for one slot: clears the link buffer, resets the link
 * state, sets up the link parameters, then starts the link timer and sets EVENT_172F. */
static void reset_link_slot(u32 slot_index) {
    call_ZeroFillByHalfword_sub_803F6F4(A_eStruct200F360, LINK_BUFFER_SIZE);
    call_eLinkState_ResetForNewUse_803DE88_sub_803F6F4(0);
    call_sub_803DCE8_sub_803F6F4(LINK_INIT_CLEAR_SIZE, LINK_INIT_RECORD, LINK_INIT_THIRD_ARG, LINK_INIT_FOURTH_ARG);

    /* Write the tag block with this slot's table entry. */
    u32 table_entry = dword_803F734[slot_index];
    call_sub_813DBC0_sub_803F6F4(0, 0, table_entry);

    ((LinkStateTimerRecord *)&eLinkState)->Timer = LINK_TIMER_FRAMES;

    call_SetEventFlagFromImmediate_sub_803F6F4(EVENT_172F >> 8, EVENT_172F & 0xFF);
}

/* Thin adapter: the argument is the slot index. */
Next link_resetStateAndSetFlag172F_803F6F4(void) {
    reset_link_slot(R0);
    RETURN_TO_CALLER();
}

/* ── link_getSlotState_803F740 ── */
/* Table byte that marks a link slot as empty. */
enum { EMPTY_SLOT_ENTRY = 0xFF };

/* The two link-state halfwords, seen from the start of the camera block; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x60];
    u16 unk_60;
    u8 pad_62[4];
    u16 unk_66;
} CameraLinkRecord;

u32 select_link_mode(void);

/* Look up the table byte for the current link mode.
 * An empty slot gives value 0 with the empty mark set, and leaves the second value as it was passed in.
 * Otherwise both values are read from the link state.
 * The shared result type is filled in member order: value, empty mark, second value, table byte. */
ModeLookupResult lookup_slot_state(u32 previous_second_value) {
    u8 entry = byte_803F774[select_link_mode()];

    if (entry == EMPTY_SLOT_ENTRY) {
        return (ModeLookupResult){0, 1, previous_second_value, entry};
    }

    const CameraLinkRecord *link = (const CameraLinkRecord *)&eCamera;
    u16 second_value = link->unk_60;
    u16 value = link->unk_66;

    return (ModeLookupResult){value, 0, second_value, entry};
}

/* Query a link-player slot's state. The slot index does not affect the result. */
ModeLookupResult mode_table_lookup(void) {
    return lookup_slot_state(0);
}

/* link_getSlotState_803F740(r0 = link index) -> r0, r1, r2, c, v */
Next link_getSlotState_803F740(void) {
    ModeLookupResult res = lookup_slot_state(R2);
    R0 = res.state;
    R1 = res.is_empty;
    R2 = res.partner_slot_value;
    RETURN_TO_CALLER();
}

/* ── enterLoc803F7A2WithR4Zero_803F798 ── */
/* Entry into the loop shared with loc_803F7A2, starting at index 0.
 *
 * register form: loc_803F7A2 is the rest of this function's body. It runs on the
 * frame pushed here (r1-r7, lr) and pops that frame itself when it finishes, so
 * the frame must be on the guest stack and the start index must be in r4. */
void start_at_first_index(void) {
    SP -= 32;
    ST32(SP, R1);
    ST32(SP + 4, R2);
    ST32(SP + 8, R3);
    ST32(SP + 12, R4);
    ST32(SP + 16, R5);
    ST32(SP + 20, R6);
    ST32(SP + 24, R7);
    ST32(SP + 28, LR);

    R4 = 0; /* start index */
    GUEST_CALL(loc_803F7A2);
}

/* enterLoc803F7A2WithR4Zero_803F798: results and flags are those left by loc_803F7A2 */
Next enterLoc803F7A2WithR4Zero_803F798(void) {
    start_at_first_index();
    RETURN_TO_CALLER();
}

/* ── save_writeAndVerifyEWRAMToSRAM_803F79E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r8, r9, r10, r11, r12;
    bool z, n;
} call_save_BackupToGamePakWithRetry_803FAB4_result;
/* register form: generated wrapper: save_BackupToGamePakWithRetry_803FAB4 has no typed C interface yet */
static inline call_save_BackupToGamePakWithRetry_803FAB4_result call_save_BackupToGamePakWithRetry_803FAB4(u32 r8,
                                                                                                           u32 r9,
                                                                                                           u32 r11,
                                                                                                           u32 r12) {
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_BackupToGamePakWithRetry_803FAB4);
    return (call_save_BackupToGamePakWithRetry_803FAB4_result){R4, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: rollRngSeedIntoExtraToolkitPtrs_8006e26 has no typed C interface yet */
static inline void call_rollRngSeedIntoExtraToolkitPtrs_8006e26(void) {
    GUEST_CALL(rollRngSeedIntoExtraToolkitPtrs_8006e26);
}

/* register form: generated wrapper: info_copyTimestampToWorkArea_803F8B2 has no typed C interface yet */
static inline void call_info_copyTimestampToWorkArea_803F8B2(void) {
    GUEST_CALL(info_copyTimestampToWorkArea_803F8B2);
}

typedef struct {
    u32 r0, r4;
} call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result;
/* register form: generated wrapper: s2001c04_ComputeChecksumOfEwramRegion_803F894 has no typed C interface yet */
static inline call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result
call_s2001c04_ComputeChecksumOfEwramRegion_803F894(void) {
    GUEST_CALL(s2001c04_ComputeChecksumOfEwramRegion_803F894);
    return (call_s2001c04_ComputeChecksumOfEwramRegion_803F894_result){R0, R4};
}

/* register form: generated wrapper: save_CommitWorkBufferToGamePak_803FB04 has no typed C interface yet */
static inline void call_save_CommitWorkBufferToGamePak_803FB04(u32 r0) {
    R0 = r0;
    GUEST_CALL(save_CommitWorkBufferToGamePak_803FB04);
}

/* register form: generated wrapper: encryption_xorBufferWithKey_8006df6 has no typed C interface yet */
static inline void call_encryption_xorBufferWithKey_8006df6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(encryption_xorBufferWithKey_8006df6);
}

typedef struct {
    u32 r3, r4, r5;
} call_libSave_CopyToGamePak_result;
/* register form: generated wrapper: libSave_CopyToGamePak has no typed C interface yet */
static inline call_libSave_CopyToGamePak_result call_libSave_CopyToGamePak_save_writeAndVerifyEWRAMToSRAM_803F79E(
    u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(libSave_CopyToGamePak);
    return (call_libSave_CopyToGamePak_result){R3, R4, R5};
}

typedef struct {
    u32 r0, r5, r6, r8, r9, r10, r11, r12;
} call_save_runCompareRoutineFromStack_814D9C4_result;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result call_save_runCompareRoutineFromStack_814D9C4(
    u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result){R0, R5, R6, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: encryption_save_memSetFlags_8006E0E has no typed C interface yet */
static inline void call_encryption_save_memSetFlags_8006E0E_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(encryption_save_memSetFlags_8006E0E);
}

typedef struct {
    bool c, v;
} call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E
call_ClearEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E){CARRY_FLAG(),
                                                                                            OVERFLOW_FLAG()};
}

typedef struct {
    bool c, v;
} call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E
call_SetEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_save_writeAndVerifyEWRAMToSRAM_803F79E){CARRY_FLAG(),
                                                                                          OVERFLOW_FLAG()};
}

#define SAVE_BUFFER_SIZE     0x6710
#define SAVE_SRAM_ADDRESS    0x0E000100
#define SAVE_VERIFY_ATTEMPTS 3
#define S2001C04_CHECKSUM    0x68
/* EVENT_1704, split into the two immediates the flag routines take */
#define SAVE_FAILED_FLAG_LO 0x17
#define SAVE_FAILED_FLAG_HI 4

/* Record where the overworld player is standing, so loading the save puts them back there. */
static void store_player_position_in_game_state(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;

    gameState->PlayerX = player->X;
    gameState->PlayerY = player->Y;
    gameState->PlayerZ = player->Z;
    gameState->PlayerFacingDirection = player->FacingDirection;
}

/* Write the save to the cartridge and read it back to verify it.
 * keepStoredPosition == 0 first stores the player's current position in the save.
 * r8/r9/r11/r12 are only handed on to the callees.
 * Returns 0 on success, 1 on failure (and clears EVENT_1704). */
u32 write_and_verify_save(u32 keepStoredPosition, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_save_BackupToGamePakWithRetry_803FAB4_result backup =
        call_save_BackupToGamePakWithRetry_803FAB4(r8, r9, r11, r12);
    r8 = backup.r8;
    r9 = backup.r9;
    r11 = backup.r11;
    r12 = backup.r12;

    if (backup.z) {
        if (keepStoredPosition == 0) {
            store_player_position_in_game_state();
        }

        /* The whole write is redone if the buffer's checksum no longer matches afterwards. */
        for (;;) {
            u32 attempt;
            bool verified = false;

            call_rollRngSeedIntoExtraToolkitPtrs_8006e26();
            call_info_copyTimestampToWorkArea_803F8B2();
            call_save_CommitWorkBufferToGamePak_803FB04(call_s2001c04_ComputeChecksumOfEwramRegion_803F894().r0);
            call_encryption_xorBufferWithKey_8006df6(A_timer_2000000, SAVE_BUFFER_SIZE);

            for (attempt = 0; attempt < SAVE_VERIFY_ATTEMPTS; attempt++) {
                call_save_runCompareRoutineFromStack_814D9C4_result compare;

                call_libSave_CopyToGamePak_save_writeAndVerifyEWRAMToSRAM_803F79E(A_timer_2000000, SAVE_SRAM_ADDRESS,
                                                                                  SAVE_BUFFER_SIZE);
                compare = call_save_runCompareRoutineFromStack_814D9C4(A_timer_2000000, SAVE_SRAM_ADDRESS,
                                                                       SAVE_BUFFER_SIZE, attempt, r8, r9, r11, r12);
                r8 = compare.r8;
                r9 = compare.r9;
                r11 = compare.r11;
                r12 = compare.r12;

                if (compare.r0 == 0) {
                    verified = true;
                    break;
                }
            }

            call_encryption_save_memSetFlags_8006E0E_save_writeAndVerifyEWRAMToSRAM_803F79E(A_timer_2000000,
                                                                                            SAVE_BUFFER_SIZE);
            if (!verified) {
                break;
            }

            u32 savedChecksum = LD32((uintptr_t)eToolkit.S2001c04_Ptr + S2001C04_CHECKSUM);
            if (call_s2001c04_ComputeChecksumOfEwramRegion_803F894().r0 == savedChecksum) {
                call_SetEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(SAVE_FAILED_FLAG_LO,
                                                                                      SAVE_FAILED_FLAG_HI);
                return 0;
            }
        }
    }

    call_ClearEventFlagFromImmediate_save_writeAndVerifyEWRAMToSRAM_803F79E(SAVE_FAILED_FLAG_LO, SAVE_FAILED_FLAG_HI);
    return 1;
}

/* save_writeAndVerifyEWRAMToSRAM_803F79E() -> r0; r1-r7 preserved. Keeps the stored position. */
Next save_writeAndVerifyEWRAMToSRAM_803F79E(void) {
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    R0 = write_and_verify_save(1, R8, R9, R11, R12);
    R1 = r1, R2 = r2, R3 = r3;
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    RETURN_TO_CALLER();
}

/* Shared entry: r4 = keep-stored-position flag, {r1-r7,lr} already pushed by the jumper. */
Next loc_803F7A2(void) {
    R0 = write_and_verify_save(R4, R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 1 | 1u << 2 | 1u << 3 | 1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── toolkit_initAndVerifyWorkArea_0803F838 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: save_readSramViaStackCopy_814D8F0 has no typed C interface yet */
static inline void call_sub_814D8F0_toolkit_initAndVerifyWorkArea_0803F838(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(save_readSramViaStackCopy_814D8F0);
}

void xor_buffer_with_key(u8 *base, u32 size);
/* generated wrapper: encryption_save_memSetFlags_8006E0E calls its typed function xor_buffer_with_key directly (C values, no guest registers) */
static inline void call_encryption_save_memSetFlags_8006E0E(u8 *base, u32 size) {
    xor_buffer_with_key(base, size);
}

void set_extra_toolkit_pointers(void);
/* generated wrapper: SetExtraToolkitPointers calls its typed function set_extra_toolkit_pointers directly (C values, no guest registers) */
static inline void call_SetExtraToolkitPointers(void) {
    set_extra_toolkit_pointers();
}

u32 verify_ewram_work_area_checksum(void);
/* generated wrapper: verifyEwramWorkAreaChecksum_803F8C4 calls its typed function verify_ewram_work_area_checksum directly (C values, no guest registers) */
static inline bool call_verifyEwramWorkAreaChecksum_803F8C4(void) {
    u32 result = verify_ewram_work_area_checksum();
    return result == 0;
}

u32 info_text_timestamp_mismatch(void);
/* generated wrapper: infoText_IsTimestampUnchanged_803F8F4 calls its typed function info_text_timestamp_mismatch directly (C values, no guest registers) */
static inline bool call_infoText_IsTimestampUnchanged_803F8F4(void) {
    u32 result = info_text_timestamp_mismatch();
    return result == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void seed_primary_rng(void);
/* generated wrapper: SeedRNG calls its typed function seed_primary_rng directly (C values, no guest registers) */
static inline void call_SeedRNG(void) {
    seed_primary_rng();
}

u32 randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers(void);
/* generated wrapper: RandomizeExtraToolkitPointers calls its typed function randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers directly (C values, no guest registers) */
static inline void call_RandomizeExtraToolkitPointers(void) {
    randomize_extra_toolkit_pointers_RandomizeExtraToolkitPointers();
}

/* Restore the saved work area. Return TRUE if either verification fails. */
bool init_and_verify_work_area(void) {
    const u32 saveAddress = 0x0E000100;
    const u32 workArea = A_timer_2000000;
    const u32 workAreaSize = 0x6710;

    call_sub_814D8F0_toolkit_initAndVerifyWorkArea_0803F838(saveAddress, workArea, workAreaSize);
    call_encryption_save_memSetFlags_8006E0E(G(u8, workArea), workAreaSize);
    call_SetExtraToolkitPointers();

    bool valid = call_verifyEwramWorkAreaChecksum_803F8C4() && call_infoText_IsTimestampUnchanged_803F8F4();

    if (valid) {
        call_SetEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(EVENT_1704 >> 8, EVENT_1704 & 0xFF);
    } else {
        /* Reset the RNG when the saved work area cannot be trusted. */
        call_ClearEventFlagFromImmediate_toolkit_initAndVerifyWorkArea_0803F838(EVENT_1704 >> 8, EVENT_1704 & 0xFF);
        call_SeedRNG();
    }

    call_RandomizeExtraToolkitPointers();
    return !valid;
}

Next toolkit_initAndVerifyWorkArea_0803F838(void) {
    u32 saved1 = R1, saved2 = R2, saved3 = R3, saved4 = R4;
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = init_and_verify_work_area();
    R1 = saved1, R2 = saved2, R3 = saved3;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── s2001c04_ComputeChecksumOfEwramRegion_803F894 ── */
enum {
    CHECKSUMMED_BYTES = 0x6710, /* length of the EWRAM region covered by the checksum */
    CHECKSUM_BIAS = 0x18        /* added to the byte sum before it is stored */
};

/* S2001c04 work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x68];
    u32 Checksum;
} ChecksumWorkArea;

/* Sums the bytes of the EWRAM region from the last one down to the first, adds the bias,
 * then stores the checksum in the S2001c04 work area and returns it. */
u32 s2001c04_checksum_ewram(const u8 *region) {
    ChecksumWorkArea *work = (ChecksumWorkArea *)eToolkit.S2001c04_Ptr;
    u32 sum = 0;

    /* The stored checksum lies inside the summed region, so it is cleared first. */
    work->Checksum = 0;

    for (s32 offset = CHECKSUMMED_BYTES - 1; offset >= 0; offset--) {
        sum += region[offset];
    }

    sum += CHECKSUM_BIAS;
    work->Checksum = sum;
    return sum;
}

/* s2001c04_ComputeChecksumOfEwramRegion_803F894() -> r0 = checksum */
Next s2001c04_ComputeChecksumOfEwramRegion_803F894(void) {
    R0 = s2001c04_checksum_ewram(G(u8, A_timer_2000000));
    RETURN_TO_CALLER();
}

/* ── info_copyTimestampToWorkArea_803F8B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 remaining_count; /* count left over after the copy */
    u32 last_value;      /* value left behind after the copy */
} call_CopyBytes_result_info_copyTimestampToWorkArea_803F8B2;
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_info_copyTimestampToWorkArea_803F8B2(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Copy the 20-byte timestamp text into the toolkit's work area.
 * The destination is the S2001c04 buffer plus the timestamp slot position.
 * bn6f has no member for the S2001c04 field at this position, so the
 * destination is computed from the struct pointer as an address. */
#define TIMESTAMP_BUFFER_POS 0x6C /* position of the timestamp slot inside S2001c04 */
#define TIMESTAMP_BYTES      0x14 /* length of the timestamp text */

void copy_timestamp_to_work_area(void) {
    u8 *work_area = &eToolkit.S2001c04_Ptr->BuildString[0];
    call_CopyBytes_info_copyTimestampToWorkArea_803F8B2(EXE6_InfoText_timestamp, work_area, TIMESTAMP_BYTES);
}

/* info_copyTimestampToWorkArea_803F8B2 -> nothing; the toolkit is the global eToolkit */
Next info_copyTimestampToWorkArea_803F8B2(void) {
    copy_timestamp_to_work_area();
    RETURN_TO_CALLER();
}

/* ── verifyEwramWorkAreaChecksum_803F8C4 ── */
enum { EWRAM_WORK_AREA_SIZE = 0x6710, EWRAM_CHECKSUM_BIAS = 0x18 };

/* Layout of the checksum storage in S2001c04 as this function uses it. */
typedef struct {
    u8 pad_00[0x68];
    u32 StoredChecksum;
} EwramChecksumState;

/* Clear the stored checksum before summing the work area in reverse order.
 * Returns 0 if the checksums match, else 1. */
u32 verify_ewram_work_area_checksum(void) {
    EwramChecksumState *state = (EwramChecksumState *)eToolkit.S2001c04_Ptr;
    const u8 *work_area = (const u8 *)timer_2000000;
    u32 stored_checksum = state->StoredChecksum;
    u32 sum = 0;

    state->StoredChecksum = 0;

    for (s32 offset = EWRAM_WORK_AREA_SIZE - 1; offset >= 0; --offset) {
        sum += work_area[offset];
    }

    sum += EWRAM_CHECKSUM_BIAS;
    return sum != stored_checksum;
}

/* Set the zero flag when the work area checksum matches. */
Next verifyEwramWorkAreaChecksum_803F8C4(void) {
    R0 = verify_ewram_work_area_checksum();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── infoText_IsTimestampUnchanged_803F8F4 ── */
/* Timestamp block: 20 bytes at toolkit->S2001c04 + 0x6C, compared against
 * EXE6_InfoText_timestamp from the last byte (index 0x13) down to index 0. */
#define INFO_TEXT_TIMESTAMP_LAST_INDEX 0x13
#define INFO_TEXT_TIMESTAMP_OFFSET     0x6C

/* Returns 1 as soon as a byte differs, or 0 if every byte matches. */
u32 info_text_timestamp_mismatch(void) {
    u8 *block = &eToolkit.S2001c04_Ptr->BuildString[0];
    const u8 *expected = EXE6_InfoText_timestamp;

    for (s32 i = INFO_TEXT_TIMESTAMP_LAST_INDEX; i >= 0; i--) {
        if (block[i] != expected[i]) {
            return 1;
        }
    }
    return 0;
}

/* infoText_IsTimestampUnchanged_803F8F4(r10 = toolkit) -> r0; sets N/Z from r0.
 * Z is set when the timestamp is unchanged (result 0). */
Next infoText_IsTimestampUnchanged_803F8F4(void) {
    R0 = info_text_timestamp_mismatch();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── saveInfoTextBlockToSram ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_saveInfoTextBlockToSram(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak_saveInfoTextBlockToSram(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

typedef struct {
    u32 r0, r5, r6, r10;
} call_save_runCompareRoutineFromStack_814D9C4_result_saveInfoTextBlockToSram;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result_saveInfoTextBlockToSram
call_save_runCompareRoutineFromStack_814D9C4_saveInfoTextBlockToSram(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result_saveInfoTextBlockToSram){R0, R5, R6, R10};
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_saveInfoTextBlockToSram(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_saveInfoTextBlockToSram(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

#define INFO_TEXT_TIMESTAMP_SIZE 0x14
#define INFO_TEXT_BLOCK_SIZE     0x28
#define INFO_TEXT_SAVE_ATTEMPTS  3
#define INFO_TEXT_GAMEPAK_ADDR   0x0E007E00
#define EVENT_172E_ARG0          0x17 /* first immediate passed to the flag routines */
#define EVENT_172E_ARG1          0x2E /* second immediate */

/* Byte sum of the 40-byte info-text block, as a 32-bit word. */
static u32 info_text_block_checksum(void) {
    u32 sum = 0;
    for (u32 i = 0; i < INFO_TEXT_BLOCK_SIZE; i++) {
        sum += byte_2006710[i];
    }
    return sum;
}

/* Copies the info-text timestamp and block to save memory, then writes the block to the
 * Game Pak and verifies it up to INFO_TEXT_SAVE_ATTEMPTS times.
 * EVENT_172E is set when the save verifies and cleared when every attempt fails.
 * Returns 0 on success, 1 on failure. */
static u32 save_info_text_block_to_sram(void) {
    call_CopyBytes_saveInfoTextBlockToSram(EXE6_InfoText_timestamp, eInfoTextSavedTimestamp, INFO_TEXT_TIMESTAMP_SIZE);

    /* The original zeroes the checksum word, then stores the computed sum. */
    eInfoTextSaveChecksum = 0;
    eInfoTextSaveChecksum = info_text_block_checksum();

    for (u32 attempt = 0; attempt < INFO_TEXT_SAVE_ATTEMPTS; attempt++) {
        call_libSave_CopyToGamePak_saveInfoTextBlockToSram(byte_2006710, G(u8, INFO_TEXT_GAMEPAK_ADDR),
                                                           INFO_TEXT_BLOCK_SIZE);

        /* Nonzero mismatch means the Game Pak copy did not verify; retry. */
        u32 mismatch = call_save_runCompareRoutineFromStack_814D9C4_saveInfoTextBlockToSram(
                           A_byte_2006710, INFO_TEXT_GAMEPAK_ADDR, INFO_TEXT_BLOCK_SIZE, attempt)
                           .r0;

        if (mismatch == 0) {
            call_SetEventFlagFromImmediate_saveInfoTextBlockToSram(EVENT_172E_ARG0, EVENT_172E_ARG1);
            return 0;
        }
    }

    call_ClearEventFlagFromImmediate_saveInfoTextBlockToSram(EVENT_172E_ARG0, EVENT_172E_ARG1);
    return 1;
}

/* saveInfoTextBlockToSram (0803F918): the result goes in r0. The original saves r1-r7 on
 * entry and pops them on return, so the guest registers the callees clobber are restored. */
Next saveInfoTextBlockToSram(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = save_info_text_block_to_sram();
    R1 = saved_r1, R2 = saved_r2, R3 = saved_r3, R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── save_verifyInfoTextBlock_803F976 ── */
DispatchResult_sub_814D8F0 dispatch_with_copied_code(u32 r0, u32 r1, u32 r2, u32 saved_r4, u32 saved_r5, u32 saved_r6,
                                                     u32 saved_lr);

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803F976(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_803F976(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Event flag set when the info-text save verifies (movflag EVENT_172E). */
#define EVENT_172E_ARG0_sub_803F976 0x17
#define EVENT_172E_ARG1_sub_803F976 0x2E

/* Number of timestamp bytes compared, and size of the save block. */
#define INFO_TEXT_TIMESTAMP_LEN 0x14
#define INFO_TEXT_SAVE_LEN      0x28

/* Where the info-text save block lives in SRAM. */
#define INFO_TEXT_SAVE_SRAM_ADDR 0xE007E00

/* Code address following the SRAM read call, handed to the reader as its return address. */
#define SRAM_READ_RETURN_ADDR 0x803F985

/* True when the saved timestamp matches the one in ROM. */
static bool info_text_timestamp_matches(void) {
    for (u32 i = 0; i < INFO_TEXT_TIMESTAMP_LEN; i++) {
        if (EXE6_InfoText_timestamp[i] != eInfoTextSavedTimestamp[i]) {
            return false;
        }
    }
    return true;
}

/* Reload the info-text save block from SRAM, then check it against the timestamp
 * and the stored checksum. Sets or clears EVENT_172E to match the result.
 * Returns 0 if the save is valid, 1 otherwise. */
static u32 verify_info_text_save(u32 saved_second, u32 saved_third) {
    /* The first preserved value is only handed back by the reader, and not used here. */
    dispatch_with_copied_code(INFO_TEXT_SAVE_SRAM_ADDR, A_byte_2006710, INFO_TEXT_SAVE_LEN, 0, saved_second,
                              saved_third, SRAM_READ_RETURN_ADDR);

    if (!info_text_timestamp_matches()) {
        call_ClearEventFlagFromImmediate_sub_803F976(EVENT_172E_ARG0_sub_803F976, EVENT_172E_ARG1_sub_803F976);
        return 1;
    }

    /* Take the stored checksum, then reset it to zero. */
    u32 stored_checksum = eInfoTextSaveChecksum;
    eInfoTextSaveChecksum = 0;

    /* Sum the save block bytes. */
    u32 checksum = 0;
    for (u32 i = 0; i < INFO_TEXT_SAVE_LEN; i++) {
        checksum += byte_2006710[i];
    }

    if (checksum == stored_checksum) {
        call_SetEventFlagFromImmediate_sub_803F976(EVENT_172E_ARG0_sub_803F976, EVENT_172E_ARG1_sub_803F976);
        return 0;
    }
    call_ClearEventFlagFromImmediate_sub_803F976(EVENT_172E_ARG0_sub_803F976, EVENT_172E_ARG1_sub_803F976);
    return 1;
}

/* save_verifyInfoTextBlock_803F976: verify the info-text save; the result is 0 if valid, 1 if not.
 * The helper calls may clobber registers the original preserves, so the entry
 * values are written back before returning. */
Next save_verifyInfoTextBlock_803F976(void) {
    u32 entry_r1 = R1, entry_r2 = R2, entry_r3 = R3, entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = verify_info_text_save(R5, R6);
    R1 = entry_r1, R2 = entry_r2, R3 = entry_r3, R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── save_writeInfoTextBlock_803F9E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_sub_803F9E4(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak_sub_803F9E4(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

typedef struct {
    u32 r0, r5, r6, r8, r9, r10, r11, r12;
} call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4
call_save_runCompareRoutineFromStack_814D9C4_sub_803F9E4(u32 r0, u32 r1, u32 r2, u32 r7, u32 r8, u32 r9, u32 r11,
                                                         u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4){R0, R5, R6, R8, R9, R10, R11, R12};
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_803F9E4(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803F9E4(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Constants of the save routine */
#define SAVE_TIMESTAMP_SIZE        0x14       /* bytes of EXE6 info text copied to byte_2006750 */
#define SAVE_INFO_SIZE_sub_803F9E4 0x78       /* bytes of the save info block, also the checksum span */
#define SAVE_SRAM_DEST             0x0E007E80 /* SRAM address the info block is written to */
#define SAVE_VERIFY_TRIES          3
/* EVENT_1737 is passed to the flag helpers as two immediates (r0 = 0x17, r1 = 0x37) */
#define EVENT_1737_R0 0x17
#define EVENT_1737_R1 0x37

/* Results of save_info_and_verify: the verdict in result, and the guest registers
 * the adapter writes back (r1, r2, r3, r7 are returned unchanged, as the original pops them). */

/* Sums the save info block into the word at dword_2006744.
 * That word lies inside the summed block, so it is zeroed first and its bytes count as 0. */
static void store_info_checksum(void) {
    u32 sum = 0;
    u32 i;

    dword_2006744 = 0;
    for (i = SAVE_INFO_SIZE_sub_803F9E4; i > 0; i--) {
        sum += LD8(A_dword_2006740 + i - 1);
    }
    dword_2006744 = sum;
}

/* Writes the info block to SRAM and reads it back to compare, up to three times.
 * Sets EVENT_1737 to match the result. The verdict is 1 if all attempts verified, else 0.
 * r8, r9, r11 and r12 are carried from one compare call to the next, as the original does. */
struct SaveVerifyResult save_info_and_verify(u32 r1, u32 r2, u32 r3, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    struct SaveVerifyResult out;
    bool all_verified = true;
    u32 attempt;

    call_CopyBytes_sub_803F9E4(G(u8, A_EXE6_InfoText_timestamp), G(u8, A_byte_2006750), SAVE_TIMESTAMP_SIZE);
    store_info_checksum();

    for (attempt = 0; attempt < SAVE_VERIFY_TRIES; attempt++) {
        call_libSave_CopyToGamePak_sub_803F9E4(&dword_2006740.unk_00_u8[0], G(u8, SAVE_SRAM_DEST),
                                               SAVE_INFO_SIZE_sub_803F9E4);

        call_save_runCompareRoutineFromStack_814D9C4_result_sub_803F9E4 cmp =
            call_save_runCompareRoutineFromStack_814D9C4_sub_803F9E4(
                A_dword_2006740, SAVE_SRAM_DEST, SAVE_INFO_SIZE_sub_803F9E4, attempt, r8, r9, r11, r12);
        r8 = cmp.r8;
        r9 = cmp.r9;
        r11 = cmp.r11;
        r12 = cmp.r12;

        if (cmp.r0 == 0) {
            all_verified = false;
            break;
        }
    }

    if (all_verified) {
        /* Every attempt verified: clear the flag */
        call_ClearEventFlagFromImmediate_sub_803F9E4(EVENT_1737_R0, EVENT_1737_R1);
    } else {
        /* Verification failed: set the flag */
        call_SetEventFlagFromImmediate_sub_803F9E4(EVENT_1737_R0, EVENT_1737_R1);
    }

    out.result = 0;
    if (all_verified) {
        out.result = 1;
    }
    out.r1 = r1;
    out.r2 = r2;
    out.r3 = r3;
    out.r7 = r7;
    out.r8 = r8;
    out.r9 = r9;
    out.r11 = r11;
    out.r12 = r12;
    return out;
}

/* save_writeInfoTextBlock_803F9E4: copies the info text, checksums it, and saves and verifies it. Returns 1 or 0 in r0. */
Next save_writeInfoTextBlock_803F9E4(void) {
    struct SaveVerifyResult out = save_info_and_verify(R1, R2, R3, R7, R8, R9, R11, R12);
    R0 = out.result, R1 = out.r1, R2 = out.r2, R3 = out.r3, R7 = out.r7;
    R8 = out.r8, R9 = out.r9, R11 = out.r11, R12 = out.r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── save_validateInfoBlockFromSram_803FA42 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803FA42(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_sub_803FA42(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void init_state_block(void);
/* generated wrapper: initStateBlock_803C352 calls its typed function init_state_block directly (C values, no guest registers) */
static inline void call_initStateBlock_803C352(void) {
    init_state_block();
}

DispatchResult_sub_814D8F0 dispatch_with_copied_code(u32 r0, u32 r1, u32 r2, u32 saved_r4, u32 saved_r5, u32 saved_r6,
                                                     u32 saved_lr);

#define SRAM_SAVE_INFO      0x0E007E80 /* SRAM source of the save info block */
#define SAVE_INFO_SIZE      0x78
#define SAVE_INFO_CHECKSUM  dword_2006744 /* checksum word inside the RAM copy */
#define SAVE_INFO_TIMESTAMP byte_2006750  /* timestamp inside the RAM copy */
#define TIMESTAMP_LENGTH    0x14

/* Event flag 0x1737 (save info is valid), as the two bytes the flag functions take. */
enum { SAVE_INFO_VALID_FLAG_HIGH = 0x17, SAVE_INFO_VALID_FLAG_LOW = 0x37 };

/* True if the loaded block carries this game's InfoText timestamp. */
static bool save_info_timestamp_matches(void) {
    for (u32 i = 0; i < TIMESTAMP_LENGTH; i++) {
        if (EXE6_InfoText_timestamp[i] != SAVE_INFO_TIMESTAMP[i]) {
            return false;
        }
    }
    return true;
}

/* True if the byte sum of the loaded block equals its stored checksum.
 * The checksum word is zeroed first (and left zeroed), so it is not part of the sum. */
static bool save_info_checksum_matches(void) {
    u32 expected = SAVE_INFO_CHECKSUM;
    SAVE_INFO_CHECKSUM = 0;

    u32 sum = 0;
    for (s32 i = SAVE_INFO_SIZE - 1; i >= 0; i--) {
        sum += dword_2006740.unk_00_u8[i];
    }
    return sum == expected;
}

/* Read the save info block from SRAM and validate it, recording the result in
 * event flag 0x1737. Returns 0 if valid; otherwise resets the state block and returns 1.
 * The caller's values are only handed through to the SRAM read. */
u32 load_and_check_save_info(u32 kept_second, u32 kept_third, u32 caller_return) {
    /* The copy routine only saves and restores its first kept value, so none is needed here. */
    dispatch_with_copied_code(SRAM_SAVE_INFO, A_dword_2006740, SAVE_INFO_SIZE, 0, kept_second, kept_third,
                              caller_return);

    if (save_info_timestamp_matches() && save_info_checksum_matches()) {
        call_SetEventFlagFromImmediate_sub_803FA42(SAVE_INFO_VALID_FLAG_HIGH, SAVE_INFO_VALID_FLAG_LOW);
        return 0;
    }

    call_ClearEventFlagFromImmediate_sub_803FA42(SAVE_INFO_VALID_FLAG_HIGH, SAVE_INFO_VALID_FLAG_LOW);
    call_initStateBlock_803C352();
    return 1;
}

Next save_validateInfoBlockFromSram_803FA42(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    load_and_check_save_info(R5, R6, LR);
    R1 = saved_r1, R2 = saved_r2, R3 = saved_r3;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── save_BackupToGamePakWithRetry_803FAB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r7;
} call_rng_FillSeedBuffer_803FAEE_result;
/* register form: generated wrapper: rng_FillSeedBuffer_803FAEE has no typed C interface yet */
static inline call_rng_FillSeedBuffer_803FAEE_result call_rng_FillSeedBuffer_803FAEE(void) {
    GUEST_CALL(rng_FillSeedBuffer_803FAEE);
    return (call_rng_FillSeedBuffer_803FAEE_result){R7};
}

u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak_save_BackupToGamePakWithRetry_803FAB4(u32 src, u32 dst, u32 count) {
    copy_to_gamepak((u8 *)(uintptr_t)src, (u8 *)(uintptr_t)dst, count);
}

typedef struct {
    u32 r0, r5, r8, r9, r10, r11, r12;
} call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4;
/* register form: generated wrapper: save_runCompareRoutineFromStack_814D9C4 has no typed C interface yet */
static inline call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4
call_save_runCompareRoutineFromStack_814D9C4_save_BackupToGamePakWithRetry_803FAB4(u32 r0, u32 r1, u32 r2, u32 r7,
                                                                                   u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_runCompareRoutineFromStack_814D9C4);
    return (call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4){R0,  R5,  R8, R9,
                                                                                                       R10, R11, R12};
}

#define SAVE_BACKUP_GAMEPAK_ADDR 0xE007F80
#define SAVE_BACKUP_SIZE         0x80
#define SAVE_BACKUP_ATTEMPTS     3

/* Back up the save work buffer to the game pak and verify it, three times over.
 * Every attempt runs, even after an earlier one has verified.
 * Returns 1 if at least one attempt verified, 0 if all of them failed.
 * r8, r9, r11 and r12 are passed through the verify routine from one attempt to the next. */
u32 backup_save_to_gamepak(u32 r8, u32 r9, u32 r11, u32 r12) {
    s32 failures = 0;

    for (s32 attempt = 0; attempt < SAVE_BACKUP_ATTEMPTS; attempt++) {
        /* Refill the RNG seed buffer before each attempt. */
        call_rng_FillSeedBuffer_803FAEE();

        call_libSave_CopyToGamePak_save_BackupToGamePakWithRetry_803FAB4(A_eSaveWorkBuffer, SAVE_BACKUP_GAMEPAK_ADDR,
                                                                         SAVE_BACKUP_SIZE);

        call_save_runCompareRoutineFromStack_814D9C4_result_save_BackupToGamePakWithRetry_803FAB4 verify =
            call_save_runCompareRoutineFromStack_814D9C4_save_BackupToGamePakWithRetry_803FAB4(
                A_eSaveWorkBuffer, SAVE_BACKUP_GAMEPAK_ADDR, SAVE_BACKUP_SIZE, attempt, r8, r9, r11, r12);

        if (verify.r0 == 0) {
            failures++;
        }

        r8 = verify.r8;
        r9 = verify.r9;
        r11 = verify.r11;
        r12 = verify.r12;
    }

    return failures < SAVE_BACKUP_ATTEMPTS ? 1 : 0;
}

/* save_BackupToGamePakWithRetry_803FAB4() -> r0 = success, nz set from it.
 * r4, r5 and r7 are written by the callees, so they are restored for the caller. */
Next save_BackupToGamePakWithRetry_803FAB4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    R0 = backup_save_to_gamepak(R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rng_FillSeedBuffer_803FAEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

#define SEED_BUFFER_SIZE 0x80

/* Fill the first 0x80 bytes of the save work buffer with random words.
 * The caller's value is handed back unchanged: the original saves and restores it,
 * while GetRNG also reports that value as one of its results. */
u32 fill_seed_buffer(u32 caller_value) {
    for (s32 offset = 0; offset < SEED_BUFFER_SIZE; offset += sizeof(u32)) {
        u32 random = call_GetRNG();
        eSaveWorkBuffer[offset / sizeof(*eSaveWorkBuffer)] = random;
    }
    return caller_value;
}

/* rng_FillSeedBuffer_803FAEE() -> r7 (unchanged) */
Next rng_FillSeedBuffer_803FAEE(void) {
    R7 = fill_seed_buffer(R7);
    RETURN_TO_CALLER();
}

/* ── save_CommitWorkBufferToGamePak_803FB04 ── */
/* Size of the save work buffer, and the Game Pak save area it is copied to. */
#define SAVE_WORK_BUFFER_BYTES 0x80
#define GAMEPAK_SAVE_AREA_ADDR 0x0E007F80

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_to_gamepak(u8 *src, u8 *dst, u32 count);
/* generated wrapper: libSave_CopyToGamePak calls its typed function copy_to_gamepak directly (C values, no guest registers) */
static inline void call_libSave_CopyToGamePak(u8 *src, u8 *dst, u32 count) {
    copy_to_gamepak(src, dst, count);
}

/* Stores the caller's value in the first word of the save work buffer, then
 * copies the whole buffer to the Game Pak save area. */
void commit_work_buffer_to_game_pak(u32 value, u8 *save_area) {
    eSaveWorkBuffer[0] = value;
    call_libSave_CopyToGamePak((u8 *)eSaveWorkBuffer, save_area, SAVE_WORK_BUFFER_BYTES);
}

/* Supplies the fixed Game Pak save area as the destination. The original leaves
 * the argument registers as they were on entry. */
Next save_CommitWorkBufferToGamePak_803FB04(void) {
    u32 value = R0, arg1 = R1, arg2 = R2, arg3 = R3;
    commit_work_buffer_to_game_pak(value, G(u8, GAMEPAK_SAVE_AREA_ADDR));
    R0 = value;
    R1 = arg1;
    R2 = arg2;
    R3 = arg3;
    RETURN_TO_CALLER();
}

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
static void trigger_s200f348_state(void) {
    call_ZeroFillByWord_sub_803FB28(A_eS200F348, sizeof(eS200F348));
    *eToolkit.MainJumptableIndexPtr = MAIN_JUMPTABLE_S200F348_DISPATCH;
}

/* battle_resetS200F348StateAndDispatch_803FB28: no register results. */
Next battle_resetS200F348StateAndDispatch_803FB28(void) {
    trigger_s200f348_state();
    RETURN_TO_CALLER();
}

/* ── cb_dispatchS200F348State_803FB3C ── */
/* cb_dispatchS200F348State_803FB3C: Dispatch the S200F348 game-state callback.
 * Reads the state index from the first byte of eS200F348, jumps to the
 * matching handler (index 0 = init, 4 = playGameOver, 8 = update), then
 * runs the common post-handler renderInfo_applyScrollDelta_803FC14.  r4-r7 are preserved (the
 * original uses push/pop). */

/* register form: calls scene_gameOverSetup_803FB64 outside this file, which has no typed C interface yet */
static void call_state_init(u32 self) {
    R5 = self;
    GUEST_CALL(scene_gameOverSetup_803FB64);
}

void play_game_over(S200F348 *self, u32 music_context);
/* generated wrapper: playGameOver_803FB9C calls its typed function play_game_over directly (C values, no guest registers) */
static inline void call_play_game_over(S200F348 *self) {
    play_game_over(self, 0);
}

void maybe_reset_start_screen(void);
/* generated wrapper: maybeResetStartScreen_803FBC2 calls its typed function maybe_reset_start_screen directly (C values, no guest registers) */
static inline void call_state_update(void) {
    maybe_reset_start_screen();
}

void apply_vram_offset(void);
/* generated wrapper: renderInfo_applyScrollDelta_803FC14 calls its typed function apply_vram_offset directly (C values, no guest registers) */
static inline void call_post_dispatch(void) {
    apply_vram_offset();
}

/* register form: GUEST_CALL callees modify preserved registers as side effects;
 * the original's push {r4-r7} / pop {r4-r7} guarantees restoration, which plain
 * C cannot express without reading/writing the register file directly. */
static void dispatch_s200f348(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    S200F348 *self = &eS200F348;
    u8 index = LD8((u32)(uintptr_t)self + oS200F348_State);

    switch (index) {
    case 0:
        call_state_init((u32)(uintptr_t)self);
        break;
    case 4:
        call_play_game_over(self);
        break;
    case 8:
        call_state_update();
        break;
    default:
        break;
    }

    call_post_dispatch();

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

Next cb_dispatchS200F348State_803FB3C(void) {
    dispatch_s200f348();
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
static void game_over_setup(S200F348 *scene) {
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
CopyListResult process_copy_list(u32 entry);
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
    process_copy_list(A_initRefs803FCA4);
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
