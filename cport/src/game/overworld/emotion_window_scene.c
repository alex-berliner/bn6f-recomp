/*
 * overworld/emotion_window_scene.c
 * UNSURE: A story scene of its own subsystem that moves three objects past a set of emotion windows.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Clears VRAM and the BG tile ID blocks, then loads the graphics listed in the
 * init reference table (initRefs_80386E4). */
void init_graphics(void) {
    zero_fill_vram_zeroFillVRAM();
    zero_fill_bg_tile_id_blocks();

    /* The table starts with its null terminator, so no entry is loaded. The
     * other two arguments only pass through to the unused result. */
    process_copy_list(initRefs_80386E4);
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
void check_title_screen_icons(void) {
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
void begin_fade_wait_state(ExitTransition *obj);
void dispatch_exit_transition_state(ExitTransition *state, u32 sound_param, u32 loaded_second);
/* Handler table: the state byte at [r5+1] is used directly as a byte offset,
 * so only entries 0 and 4 (the two Thumb code pointers) are valid. */

/* Selectors of off_8038B78 (a byte offset; the ROM words, in order: 0x08038b81, 0x08038b9d). */
enum {
    RUN_BATTLE_ADVANCE_TO_STATE4_WHEN_FADE_DONE_8038B80 = 0,
    RUN_BATTLE_DISPATCH_EXIT_TRANSITION_STATE_8038B9C = 4,
};

/* Pick and run the exit-transition handler for the state byte at state_ptr+1.
 */
static void dispatch_exit_state(ExitTransition *state_ptr, u32 sound_param, u32 loaded_second) {
    u32 state_index = state_ptr->Phase;
    switch (state_index) {
    case RUN_BATTLE_ADVANCE_TO_STATE4_WHEN_FADE_DONE_8038B80:
        begin_fade_wait_state(state_ptr);
        break;
    case RUN_BATTLE_DISPATCH_EXIT_TRANSITION_STATE_8038B9C:
        dispatch_exit_transition_state(state_ptr, sound_param, loaded_second);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf7cdb500) */
        break;
    }
}

/* battle_dispatchByR5Byte1_8038B64(r5 = state pointer) */
Next battle_dispatchByR5Byte1_8038B64(void) {
    dispatch_exit_state(G(ExitTransition, R5), R2, R9);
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
void begin_fade_wait_state(ExitTransition *obj) {
    if (screen_fade_active_flag() == FADE_STILL_ACTIVE) {
        return;
    }
    obj->Phase = STATE_AFTER_FADE_sub_8038B80;
    obj->Step = 0;
    obj->Timer = AFTER_FADE_TIMER_FRAMES;
    obj->Round = 0;
}

Next battle_advanceToState4WhenFadeDone_8038B80(void) {
    begin_fade_wait_state(G(ExitTransition, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchExitTransitionState_8038B9C ── */
void tick_state_timer_sub_8038BEC(ExitTransition *state);
u32 advance_object_frame(ExitTransition *obj);
void beast_out_tick_settle_and_emote(ExitTransition *obj);
u32 scroll_layers_step(ExitTransition *state);
void tick_state_timer(ExitTransition *object);
void tick_work_timer(ExitTransition *work);
void tick_exit_countdown(ExitTransition *object);
u32 tick_delayed_sound_and_anims(ExitTransition *obj, u32 sound_param, u32 loaded_second,
                                 Rec_load_gfx_anim_script *first_anim, Rec_load_gfx_anim_script *second_anim);
void tick_gfx_timer(ExitTransition *obj, Rec_load_gfx_anim_script *first_script,
                    Rec_load_gfx_anim_script *second_script);
void tick_countdown_timer_battle_tickExitTimerThenSetState2C_8038E48(S2008450 *obj);
void emotion_window_tick(ExitTransition *window, u32 *last_value, u32 *pair_result);
LoadLeftovers tick_gfx_anim_timer(Joypad *exit_record, Rec_load_gfx_anim_script *first_script,
                                  Rec_load_gfx_anim_script *second_script, LoadLeftovers unchanged,
                                  LoadLeftovers after_load);
u32 comm_error_gfx_reload_tick(Joypad *block, Rec_load_gfx_anim_script *first_script,
                               Rec_load_gfx_anim_script *second_script, u32 leftover, u32 reload_leftover);
void wait_for_any_key_start_fade(ExitTransition *obj);
void tick_work_timer(ExitTransition *work);
ExitCountdownResult tick_second_exit_countdown(ExitTransition *object, u32 value, u32 emotion_flags, bool zero,
                                               bool negative, bool carry, bool overflow);

/* Selectors of off_8038BB0 (a byte offset; the ROM words, in order: 0x08038bed, 0x08038c11, 0x08038c79, 0x08038cf5, 0x08038d7d, 0x08038d95, 0x08038db1, 0x08038dc9, 0x08038de1, 0x08038e15, 0x08038e49, 0x08038e5d, 0x08038e79, 0x08038ead, 0x08038edd). */
enum {
    RUN_BATTLE_EXIT_TIMER_THEN_SET_STATE4 = 0,
    RUN_BATTLE_EXIT_STATE_MOVE_THREE_OBJECTS = 4,
    RUN_BATTLE_BEAST_OUT_TICK_SETTLE_AND_EMOTE = 8,
    RUN_BATTLE_SCROLL_LAYERS_TICK = 12,
    RUN_OBJECT_STATE_TIMER_EXPIRE = 16,
    RUN_BATTLE_EXIT_STATE_DELAY_THEN_INIT_WORK_AREA5 = 20,
    RUN_BATTLE_TICK_EXIT_COUNTDOWN_TO_STATE1_C = 24,
    RUN_SECOND_EXIT_COUNTDOWN = 28,
    RUN_OBJECT_DELAYED_SOUND_AND_ANIMS = 32,
    RUN_BATTLE_EXIT_TRANSITION_LOAD_GFX_ANIMS_AFTER_WAIT = 36,
    RUN_BATTLE_TICK_EXIT_TIMER_THEN_SET_STATE2_C = 40,
    RUN_BATTLE_EMOTION_WINDOW_SETUP_ON_TIMER = 44,
    RUN_BATTLE_EXIT_TIMER_THEN_LOAD_GFX_ANIMS = 48,
    RUN_BATTLE_COMM_ERROR_GFX_RELOAD_TICK = 52,
    RUN_T3_WAIT_FOR_ANY_KEY_START_FADE = 56,
};

/* Run the current step of the exit transition. */
void dispatch_exit_transition_state(ExitTransition *state, u32 sound_param, u32 loaded_second) {
    /* what the handlers leave in these is not read after the call */
    u32 last_value = sound_param;
    u32 pair_result = 0;
    switch (state->Step) {
    case RUN_BATTLE_EXIT_TIMER_THEN_SET_STATE4:
        tick_state_timer_sub_8038BEC(state);
        break;
    case RUN_BATTLE_EXIT_STATE_MOVE_THREE_OBJECTS:
        advance_object_frame(state);
        break;
    case RUN_BATTLE_BEAST_OUT_TICK_SETTLE_AND_EMOTE:
        beast_out_tick_settle_and_emote(state);
        break;
    case RUN_BATTLE_SCROLL_LAYERS_TICK:
        scroll_layers_step(state);
        break;
    case RUN_OBJECT_STATE_TIMER_EXPIRE:
        tick_state_timer(state);
        break;
    case RUN_BATTLE_EXIT_STATE_DELAY_THEN_INIT_WORK_AREA5:
        tick_work_timer(state);
        break;
    case RUN_BATTLE_TICK_EXIT_COUNTDOWN_TO_STATE1_C:
        tick_exit_countdown(state);
        break;
    case RUN_SECOND_EXIT_COUNTDOWN:
        tick_second_exit_countdown(state, 0, 0, false, false, false, false);
        break;
    case RUN_OBJECT_DELAYED_SOUND_AND_ANIMS:
        tick_delayed_sound_and_anims(state, sound_param, loaded_second,
                                     (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_803891C,
                                     (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_80389AC);
        break;
    case RUN_BATTLE_EXIT_TRANSITION_LOAD_GFX_ANIMS_AFTER_WAIT:
        tick_gfx_timer(state, (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_80387FC,
                       (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_803888C);
        break;
    case RUN_BATTLE_TICK_EXIT_TIMER_THEN_SET_STATE2_C:
        tick_countdown_timer_battle_tickExitTimerThenSetState2C_8038E48((S2008450 *)state);
        break;
    case RUN_BATTLE_EMOTION_WINDOW_SETUP_ON_TIMER:
        emotion_window_tick(state, &last_value, &pair_result);
        break;
    case RUN_BATTLE_EXIT_TIMER_THEN_LOAD_GFX_ANIMS:
        tick_gfx_anim_timer((Joypad *)state, (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_80389AC,
                            (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_8038A3C, (LoadLeftovers){sound_param, 0},
                            (LoadLeftovers){loaded_second, 0});
        break;
    case RUN_BATTLE_COMM_ERROR_GFX_RELOAD_TICK:
        comm_error_gfx_reload_tick((Joypad *)state, (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_8038A6C,
                                   (Rec_load_gfx_anim_script *)(uintptr_t)A_byte_8038A84, sound_param, loaded_second);
        break;
    case RUN_T3_WAIT_FOR_ANY_KEY_START_FADE:
        wait_for_any_key_start_fade(state);
        break;
    default: /* past the handler table */
        break;
    }
}

/* battle_dispatchExitTransitionState_8038B9C(r5 = the transition; what the steps leave in r2 and r4 is not handed on: no caller reads it) */
Next battle_dispatchExitTransitionState_8038B9C(void) {
    u32 saved_r5 = R5;
    dispatch_exit_transition_state(G(ExitTransition, R5), R2, R9);
    R5 = saved_r5;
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
void tick_state_timer_sub_8038BEC(ExitTransition *state) {
    if (--state->Timer != 0) {
        return;
    }

    state->Step = EXIT_STATE_INIT_EMOTIONS;
    state->Timer = EXIT_TIMER_RELOAD_FRAMES_battle_exitTimerThenSetState4_8038BEC;
    call_sub_8038FB4(state->Round);
    state->Position = EXIT_EMOTION_INITIAL_VALUE;
}

/* battle_exitTimerThenSetState4_8038BEC(r5 = state pointer, lr = return address) */
Next battle_exitTimerThenSetState4_8038BEC(void) {
    u32 caller_lr = LR;
    tick_state_timer_sub_8038BEC(G(ExitTransition, R5));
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

void load_gfx_anim(const Rec_load_gfx_anim_script *script);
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
u32 advance_object_frame(ExitTransition *obj) {
    u32 pos = obj->Position + POSITION_STEP;
    obj->Position = pos;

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

    u16 timer = obj->Timer;
    if (timer == WARNING_SOUND_TIMER) {
        call_PlaySoundEffect_sub_8038C10(EXIT_WARNING_SOUND, move);
    }

    /* Count the timer down. Keep going while it is still non-zero. */
    timer--;
    obj->Timer = timer;
    if (timer != 0) {
        return pos;
    }

    /* Timer expired: switch state, set up the emotion entry, load the animation. */
    obj->Step = STATE_AFTER_EXIT_MOVE;
    call_sub_8039074();
    call_LoadGFXAnim_sub_8038C10(A_byte_803875C);

    obj->Timer = TIMER_REARM_FRAMES;
    return pos;
}

/* battle_exitStateMoveThreeObjects_8038C10: r5 = object pointer. Returns the new position in r4. */
Next battle_exitStateMoveThreeObjects_8038C10(void) {
    u32 object = R5;
    R4 = advance_object_frame(G(ExitTransition, object));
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

void beast_out_tick_settle_and_emote(ExitTransition *obj) {
    u32 phase = obj->Position;
    u32 offset;

    /* Settle phase: count down while positive, otherwise clear the offset. */
    if ((s32)phase > 0) {
        offset = phase - BEASTOUT_PHASE_STEP;
        obj->Position = offset;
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
    if (--obj->Timer != 0) {
        return;
    }

    /* Timer expired: enter the emote stage and start the emotion sequence. */
    obj->Step = BEASTOUT_STATE_EMOTE;
    /* The sound parameter is what the last position update left behind. */
    call_PlaySoundEffect_battle_beastOutTickSettleAndEmote_8038C78(SOUND_LOG_IN_77, move);
    call_battle_initBeastOutEmotionEntries(obj->Round);
    obj->Timer = BEASTOUT_TIMER_RELOAD;
}

/* battle_beastOutTickSettleAndEmote_8038C78(r5 = beast out object) */
Next battle_beastOutTickSettleAndEmote_8038C78(void) {
    u32 object = R5;
    beast_out_tick_settle_and_emote(G(ExitTransition, R5));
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

u32 scroll_layers_step(ExitTransition *state) {
    u32 scroll = state->Position;

    if ((s32)scroll > 0) {
        scroll -= SCROLL_STEP;
        state->Position = scroll;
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
    if (--state->Timer != 0) {
        return scroll;
    }

    /* Timer expired: advance to the next phase. */
    u32 phase = state->Round + 1;
    if (phase < SCROLL_PHASE_LIMIT) {
        state->Round = phase;
        state->Step = 0;
        state->Timer = PHASE_FRAMES;
    } else {
        call_battle_resetEStructRecords_8046664_battle_scrollLayersTick();
        state->Step = PHASE_FLAG_RESET;
        state->Timer = RESET_PHASE_FRAMES;
    }
    return scroll;
}

/* battle_scrollLayersTick: r5 = state pointer; r4 = scroll value on return. */
Next battle_scrollLayersTick(void) {
    u32 state_address = R5;
    R4 = scroll_layers_step(G(ExitTransition, R5));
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

enum {
    STATE_AFTER_TIMER = 0x14, /* state entered when the timer runs out */
    TIMER_RELOAD = 0x2E       /* timer value for that state */
};

/* Ticks the object's state timer. When it runs out, switches the object to the
 * next state, reloads the timer, and re-initializes the emotion slots.
 * Otherwise only the decremented timer is stored. */
void tick_state_timer(ExitTransition *object) {
    if (--object->Timer != 0) {
        return;
    }

    object->Step = STATE_AFTER_TIMER;
    object->Timer = TIMER_RELOAD;
    call_battle_initEmotionSlotsAndUnpackGfx_8039024();
}

/* object_stateTimerExpire: r5 = object pointer. */
Next object_stateTimerExpire(void) {
    tick_state_timer(G(ExitTransition, R5));
    RETURN_TO_CALLER();
}

/* ── battle_exitStateDelayThenInitWorkArea5_8038D94 ── */
work_area_init_result do_work_area_init(void);

enum {
    EXIT_TIMER_RELOAD_FRAMES_sub_8038D94 = 0x99,
    STATE_AFTER_EXIT_DELAY = 0x18,
};

/* Exit transition delay: count down the work area's timer by one. When it runs
 * out, reload it, advance the state and initialise work area 5.
 */
void tick_work_timer(ExitTransition *work) {
    if (--work->Timer != 0) {
        return;
    }
    work->Timer = EXIT_TIMER_RELOAD_FRAMES_sub_8038D94;
    work->Step = STATE_AFTER_EXIT_DELAY;
    do_work_area_init();
}

Next battle_exitStateDelayThenInitWorkArea5_8038D94(void) {
    u32 kept_r5 = R5;
    tick_work_timer(G(ExitTransition, R5));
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

/* Counts the exit timer down; when it ends, reloads it and advances the state. */
void tick_exit_countdown(ExitTransition *object) {
    if (--object->Timer == 0) {
        object->Timer = EXIT_HEAD_RELOAD_FRAMES;
        object->Step = EXIT_HEAD_NEXT_STATE;
    }
}

/* Second countdown: when it ends, reloads the timer, advances the state and sets up the
 * emotion entry. */
ExitCountdownResult tick_second_exit_countdown(ExitTransition *object, u32 value, u32 emotion_flags, bool zero,
                                               bool negative, bool carry, bool overflow) {
    ExitCountdownResult result;
    u32 old_timer = object->Timer;

    object->Timer = old_timer - 1;
    if (old_timer != 1) {
        result.value = old_timer - 1;
        result.nz_source = old_timer - 1;
        result.carry = old_timer != 0;
        result.overflow = false;
        result.emotion_flags = emotion_flags;
        return result;
    }

    object->Timer = EXIT_SECOND_RELOAD_FRAMES;
    object->Step = EXIT_SECOND_NEXT_STATE;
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
    tick_exit_countdown(G(ExitTransition, R5));
    RETURN_TO_CALLER();
}

/* Entry loc_8038DC8: its push and pop of lr are balanced inside the code, so the
 * return is an ordinary return to the caller. */
Next loc_8038DC8(void) {
    ExitCountdownResult result = tick_second_exit_countdown(G(ExitTransition, R5), R0, R2, ZERO_FLAG(), NEGATIVE_FLAG(),
                                                            CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value;
    R2 = result.emotion_flags;
    SET_FLAGS_NZ(result.nz_source);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_delayedSoundAndAnims ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);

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
u32 tick_delayed_sound_and_anims(ExitTransition *obj, u32 sound_param, u32 loaded_second,
                                 Rec_load_gfx_anim_script *first_anim, Rec_load_gfx_anim_script *second_anim) {
    u32 leftovers = sound_param;

    /* Still counting down: nothing else happens this frame. */
    if (--obj->Timer != 0) {
        return leftovers;
    }

    play_sound_effect(CUE_SOUND_ID, sound_param);
    load_gfx_anim(first_anim);
    load_gfx_anim(second_anim);

    /* Arm the next stage. */
    obj->Timer = CUE_TIMER_RESTART;
    obj->Step = CUE_STATE_NEXT;

    leftovers = loaded_second;
    return leftovers;
}

/* object_delayedSoundAndAnims: r5 = object, r2 = passed through to PlaySoundEffect. */
Next object_delayedSoundAndAnims(void) {
    u32 leftovers =
        tick_delayed_sound_and_anims(G(ExitTransition, R5), R2, R9, G(Rec_load_gfx_anim_script, A_byte_803891C),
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

void load_gfx_anim(const Rec_load_gfx_anim_script *script);

enum {
    STATE_AFTER_WAIT_battle_exitTransitionLoadGfxAnimsAfterWait_8038E14 =
        0x28,               /* exit transition state that follows the wait */
    NEXT_WAIT_FRAMES = 0xD6 /* timer value for that state */
};

/* Count the transition's wait timer down by one frame. When it reaches zero, load the two battle GFX
 * animations, reset the scene records, set up the emotion entries, and move to the next state with the
 * timer reloaded. */
void tick_gfx_timer(ExitTransition *obj, Rec_load_gfx_anim_script *first_script,
                    Rec_load_gfx_anim_script *second_script) {
    if (--obj->Timer != 0) {
        return;
    }

    load_gfx_anim(first_script);
    load_gfx_anim(second_script);
    call_battle_resetEStructRecords_8046664_sub_8038E14();
    call_battle_initEmotionEntriesType3A();

    obj->Step = STATE_AFTER_WAIT_battle_exitTransitionLoadGfxAnimsAfterWait_8038E14;
    obj->Timer = NEXT_WAIT_FRAMES;
}

Next battle_exitTransitionLoadGfxAnimsAfterWait_8038E14(void) {
    tick_gfx_timer(G(ExitTransition, R5), G(Rec_load_gfx_anim_script, A_byte_80387FC),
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
void tick_countdown_timer_battle_tickExitTimerThenSetState2C_8038E48(S2008450 *obj) {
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
    tick_countdown_timer_battle_tickExitTimerThenSetState2C_8038E48(G(S2008450, R5));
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
void emotion_window_tick(ExitTransition *window, u32 *last_value, u32 *pair_result) {
    if (--window->Timer != 0) {
        return;
    }

    *last_value = 0;
    *pair_result = init_emotion_window_pairs(last_value);
    window->Timer = EMOTION_WINDOW_TIMER_RELOAD;
    window->Step = EMOTION_WINDOW_STATE_AFTER_SETUP;
}

Next battle_emotionWindowSetupOnTimer_8038E5C(void) {
    u32 last_value = R2;
    u32 pair_result = R3;
    emotion_window_tick(G(ExitTransition, R5), &last_value, &pair_result);
    R2 = last_value;
    RETURN_TO_CALLER();
}

/* ── battle_exitTimerThenLoadGfxAnims_8038E78 ── */
void copy_background_tile_block2(void);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { EXIT_STATE_GFX_LOADED = 0x34, EXIT_TIMER_RESTART_FRAMES = 6, SFX_EXIT_GFX_LOADED = 0xD7 };

/* Exit transition step: counts the timer down by one frame. When it reaches
 * zero, copies the background tile block, loads the two GFX anim scripts,
 * moves to the next state, restarts the timer and plays a sound effect.
 * The record has the Joypad layout: LowSensitivityHeld serves as the timer and
 * the low byte of Pressed as the state.
 * Returns the leftover values: unchanged while the timer is still running. */
LoadLeftovers tick_gfx_anim_timer(Joypad *exit_record, Rec_load_gfx_anim_script *first_script,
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

void load_gfx_anim(const Rec_load_gfx_anim_script *script);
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
u32 comm_error_gfx_reload_tick(Joypad *block, Rec_load_gfx_anim_script *first_script,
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
void wait_for_any_key_start_fade(ExitTransition *obj) {
    /* Count the timer down, stopping at zero. */
    u16 timer = obj->Timer;
    if (timer != 0) {
        obj->Timer = timer - 1;
    }

    /* Any button press starts the fade-out. */
    if (eToolkit.JoypadPtr->Pressed & ANY_BUTTON_MASK) {
        set_screen_fade(START_FADE_TYPE, START_FADE_STEP, 0);
        /* The state byte is the first byte of the object. */
        (obj)->idx_00 = STATE_FADING_OUT;
    }

    call_t3_loadBackgroundTiles();
    call_t3_decrementRenderInfo14();
}

/* t3_waitForAnyKeyStartFade: r5 = object */
Next t3_waitForAnyKeyStartFade(void) {
    u32 saved_r5 = R5;
    wait_for_any_key_start_fade(G(ExitTransition, R5));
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
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Loads the initial graphics data (map name palette, compressed tile sets, and
 * shared load tables) by decompressing the init reference table into VRAM/WRAM. */
void load_init_graphics_decomp_initGfx_8038F30(void) {
    /* The last two arguments are only carried through for an empty list; this
     * table has entries, and nothing here uses the result. */
    process_copy_list(initRefs_8038F40);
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

/* battle_renderCommErrorTextGfx (battle_renderCommErrorTextGfx): the original pushes and pops r4-r7,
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
#define RENDER_INFO_COUNTER_STEP 9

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
