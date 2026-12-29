/*
 * asm03_0_802F2C8.c: readable functions of bn6f asm03_0.s, from 0x0802F2C8, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── resetPaletteScratch_802F2C8 ── */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_byte_fill(u8 *mem, u32 byteCount, u32 fillValue) {
    fill_bytes_down(mem, byteCount, (u8)fillValue);
}

enum {
    PALETTE_SCRATCH_SIZE = 0x80, /* bytes in the palette scratch buffer */
    PALETTE_BLANK_VALUE = 0x80,  /* fill value: blank palette entry */
};

/* Fill the palette scratch buffer with blank entries and clear dword_2001140. */
void reset_palette_scratch(void) {
    call_byte_fill(byte_2006530, PALETTE_SCRATCH_SIZE, PALETTE_BLANK_VALUE);
    dword_2001140.unk_00 = 0;
}

/* resetPaletteScratch_802F2C8() -> c/v left by ByteFill */
Next resetPaletteScratch_802F2C8(void) {
    reset_palette_scratch();
    RETURN_TO_CALLER();
}

/* ── startScreen_init_802F530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clears the start screen's state block and resets the toolkit's main jump-table
 * index to 0, which makes the game run startscreen_render_802F544 next. */
void startScreen_clear_and_reset_index(void) {
    /* eStartScreen is 0x20 bytes, zero-filled by words */
    call_ZeroFillByWord(A_eStartScreen, ZERO_FILL_SMALL_BUFFER);

    /* select the first entry of the main jump table: the render step */
    *eToolkit.MainJumptableIndexPtr = 0;
}

/* startScreen_init_802F530: initializes the start screen. */
Next startScreen_init_802F530(void) {
    startScreen_clear_and_reset_index();
    RETURN_TO_CALLER();
}

/* ── startScreen_initGfx_802F574 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl(u32 lcd_control) {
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

void init_start_screen_gfx_startScreen_initGfx_802FCC0(void);
/* generated wrapper: startScreen_initGfx_802FCC0 calls its typed function init_start_screen_gfx_startScreen_initGfx_802FCC0 directly (C values, no guest registers) */
static inline void call_startScreen_initGfx_802FCC0(void) {
    init_start_screen_gfx_startScreen_initGfx_802FCC0();
}

typedef struct {
    u32 r0, r2, r5;
} call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){R0, R2, R5};
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12;
} call_LoadGFXAnims_result;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result call_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result){R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r5, r7, r8, r9, r10, r11, r12;
} call_save_validateInfoBlockFromSram_803FA42_result;
/* register form: generated wrapper: save_validateInfoBlockFromSram_803FA42 has no typed C interface yet */
static inline call_save_validateInfoBlockFromSram_803FA42_result call_save_validateInfoBlockFromSram_803FA42(
    u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_validateInfoBlockFromSram_803FA42);
    return (call_save_validateInfoBlockFromSram_803FA42_result){R5, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n;
} call_toolkit_initAndVerifyWorkArea_0803F838_result;
/* register form: generated wrapper: toolkit_initAndVerifyWorkArea_0803F838 has no typed C interface yet */
static inline call_toolkit_initAndVerifyWorkArea_0803F838_result call_toolkit_initAndVerifyWorkArea_0803F838(
    u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(toolkit_initAndVerifyWorkArea_0803F838);
    return (call_toolkit_initAndVerifyWorkArea_0803F838_result){R2, R4,  R5,  R6,  R7,          R8,
                                                                R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG()};
}

TitleScreenIcons count_title_screen_icons(void);
typedef struct {
    u32 count;
    u32 bitmask;
} call_GetTitleScreenIconCount_result;
/* generated wrapper: GetTitleScreenIconCount calls its typed function count_title_screen_icons directly (C values, no guest registers) */
static inline call_GetTitleScreenIconCount_result call_GetTitleScreenIconCount(void) {
    TitleScreenIcons result = count_title_screen_icons();
    return (call_GetTitleScreenIconCount_result){result.count, result.bitmask};
}

u32 start_screen_zero_value(void);
/* generated wrapper: startScreen_TstZero calls its typed function start_screen_zero_value directly (C values, no guest registers) */
static inline bool call_startScreen_TstZero(void) {
    u32 result = start_screen_zero_value();
    return result == 0;
}

static void init_start_screen_gfx(u32 screen) {
    call_toolkit_applyOverlayPalette_80015FC(0xB);
    call_SetRenderInfoLCDControl(0x1140);
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    call_startScreen_initGfx_802FCC0();

    call_SetScreenFade_result fade = call_SetScreenFade(0xC, 0xFF);
    call_musicGameState_8000784(fade.r0, fade.r2);
    call_LoadGFXAnims_result anims = call_LoadGFXAnims(A_pt_802F5F0);

    /* Advance to the start menu with no saved game selected yet. */
    ST8(screen + oStartScreen_State, 4);
    ST8(screen + oStartScreen_HasSaveData, 0);

    call_save_validateInfoBlockFromSram_803FA42_result save =
        call_save_validateInfoBlockFromSram_803FA42(anims.r7, anims.r8, anims.r9, anims.r11, anims.r12);

    if (call_toolkit_initAndVerifyWorkArea_0803F838(save.r7, save.r8, save.r9, save.r11, save.r12).z) {
        /* Enable Continue and load the saved achievement icons. */
        ST8(screen + oStartScreen_HasSaveData, 1);

        call_GetTitleScreenIconCount_result icons = call_GetTitleScreenIconCount();
        ST8(screen + oStartScreen_NumIcons, icons.count);
        ST16(screen + oStartScreen_AchievmentFlags, icons.bitmask);
    }

    /* Default to Continue when available, otherwise New Game. */
    u8 cursor = LD8(screen + oStartScreen_HasSaveData) != 0;
    u8 numChoices = 1 + cursor;
    if (!call_startScreen_TstZero()) {
        numChoices++;
    }

    ST8(screen + oStartScreen_CurrCursorPos, cursor);
    ST8(screen + oStartScreen_NumChoices, numChoices);
    ST8(screen + oStartScreen_SpriteIndex, 0);
}

Next startScreen_initGfx_802F574(void) {
    init_start_screen_gfx(R5);
    RETURN_TO_CALLER();
}

/* ── startscreen_802F60C ── */
static void call_start_screen_handler_startscreen_802F60C(
    u32 address, u32 offset, u32 self) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = address;
    R1 = offset;
    R5 = self;
    GUEST_CALL_ADDR(address);
}

static void dispatch_start_screen(u32 self) {
    /* The only valid entry triggers start screen rendering. */
    u8 offset = LD8(self + oStartScreen_JumpTableOff_01);
    u32 handler = LD32(A_off_802F620 + offset);
    call_start_screen_handler_startscreen_802F60C(handler, offset, self);
}

Next startscreen_802F60C(void) {
    dispatch_start_screen(R5);
    RETURN_TO_CALLER();
}

/* ── startscreen_render_trigger_802F624 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_startscreen_render_trigger_802F624(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

enum {
    TITLE_SCREEN_LCD_CONTROL = 0x1741, /* DISPCNT value of the title screen */
    START_SCREEN_STATE_TITLE_MENU = 8
};

/* Start screen state bytes, layout as this function uses it. */
typedef struct {
    u8 State;    /* 0x00: selects the start screen state handler */
    u8 Substate; /* 0x01: step within that state */
} StartScreenStateRecord;

void trigger_start_screen_render(StartScreenStateRecord *start_screen) {
    call_SetRenderInfoLCDControl_startscreen_render_trigger_802F624(TITLE_SCREEN_LCD_CONTROL);

    /* Switch to the title menu state handler and reset its substate. */
    start_screen->State = START_SCREEN_STATE_TITLE_MENU;
    start_screen->Substate = 0;
}

Next startscreen_render_trigger_802F624(void) {
    trigger_start_screen_render(G(StartScreenStateRecord, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_RunStateHandler_802F63C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: loadTitleBlob_802FB10 has no typed C interface yet */
static inline void call_loadTitleBlob_802FB10(void) {
    GUEST_CALL(loadTitleBlob_802FB10);
}

static void call_start_screen_handler(
    u32 handler, u32 stateOffset,
    u32 self) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = stateOffset;
    R5 = self;
    GUEST_CALL_ADDR(handler);
}

static void run_start_screen_state(u32 self) {
    /* The current state is a byte offset into the handler table. */
    u8 stateOffset = LD8(self + oStartScreen_JumpTableOff_01);
    u32 handler = LD32(A_jt_802F654 + stateOffset);

    call_start_screen_handler(handler, stateOffset, self);
    call_loadTitleBlob_802FB10();
}

Next startScreen_RunStateHandler_802F63C(void) {
    run_start_screen_state(R5);
    RETURN_TO_CALLER();
}

/* ── sub_802F6A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_802F6A4(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

enum {
    TITLE_MENU_SUBSTATE_FADE_DONE = 8, /* jump table offset of the substate that follows the fade wait */
};

/* Title menu state, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Substate; /* 0x01: offset into the substate jump table */
} TitleMenuState;

/* Title menu substate 4: once the screen fade has finished, move on to the next substate. */
static void update_start_screen_fade(TitleMenuState *menu) {
    if (!call_IsScreenFadeActive_sub_802F6A4()) {
        menu->Substate = TITLE_MENU_SUBSTATE_FADE_DONE;
    }
}

Next sub_802F6A4(void) {
    update_start_screen_fade(G(TitleMenuState, R5));
    RETURN_TO_CALLER();
}

/* ── sub_802F6B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_802F6B2(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
}

u32 dispatch_cue(u32 cueIndex, u32 r1Arg, u32 r10Value);
/* generated wrapper: sound_dispatchCueHandler_800068A calls its typed function dispatch_cue directly (C values, no guest registers) */
static inline void call_sound_dispatchCueHandler_800068A(u32 cueIndex, u32 r1Arg) {
    dispatch_cue(cueIndex, r1Arg, A_eToolkit);
}

u32 read_title_animation_state(void);
/* generated wrapper: startScreen_IsTitleAnimationFinished_803E928 calls its typed function read_title_animation_state directly (C values, no guest registers) */
static inline bool call_startScreen_IsTitleAnimationFinished_803E928(void) {
    u32 result = read_title_animation_state();
    return (u32)result == (u32)2;
}

u32 update_start_screen_state(StartScreen *start_screen);
/* generated wrapper: sub_802FD54 calls its typed function update_start_screen_state directly (C values, no guest registers) */
static inline void call_sub_802FD54(StartScreen *start_screen) {
    update_start_screen_state(start_screen);
}

typedef struct {
    u32 r8, r9, r10, r11, r12;
} call_menu_onStartPressBeginTransition_802F7E8_result;
/* register form: generated wrapper: menu_onStartPressBeginTransition_802F7E8 has no typed C interface yet */
static inline call_menu_onStartPressBeginTransition_802F7E8_result call_menu_onStartPressBeginTransition_802F7E8(
    u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(menu_onStartPressBeginTransition_802F7E8);
    return (call_menu_onStartPressBeginTransition_802F7E8_result){R8, R9, R10, R11, R12};
}

void run_periodic_script_list(void);
/* generated wrapper: sub_802F88E calls its typed function run_periodic_script_list directly (C values, no guest registers) */
static inline void call_sub_802F88E(void) {
    run_periodic_script_list();
}

static void update_start_screen_countdown(u32 transitionArg, StartScreen *screen) {
    u16 timer = LD16((u32)(uintptr_t)screen + 4);

    /* Advance to the fade state when the countdown expires. */
    if (timer == 0) {
        ST8((u32)(uintptr_t)screen + oStartScreen_JumpTableOff_01, 0x10);
        call_SetScreenFade_sub_802F6B2(0xC, 0x10);
        return;
    }

    --timer;
    ST16((u32)(uintptr_t)screen + 4, timer);

    /* Play the sound cue with 300 frames remaining. */
    if (timer == 0x12C) {
        call_sound_dispatchCueHandler_800068A(0x1F, 0x10);
        return;
    }

    /* Wait for the title animation before handling Start. */
    if (timer >= 0xA0A) {
        return;
    }
    if (!call_startScreen_IsTitleAnimationFinished_803E928()) {
        return;
    }

    call_sub_802FD54(screen);
    call_menu_onStartPressBeginTransition_802F7E8(transitionArg, (u32)(uintptr_t)screen);
    call_sub_802F88E();
}

Next sub_802F6B2(void) {
    update_start_screen_countdown(R2, G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_UpdateAndRenderFrame_802F704 ── */
void handle_menu_selection(StartScreen *menu, u32 soundArg);
u32 update_start_screen_frame(StartScreenFrameState *screen);

/* Advance the start screen by one frame: handle the menu input, then redraw the screen. */
static void update_and_render_start_screen(u32 sound_arg, StartScreen *screen) {
    handle_menu_selection(screen, sound_arg);
    update_start_screen_frame((StartScreenFrameState *)screen);
}

Next startScreen_UpdateAndRenderFrame_802F704(void) {
    update_and_render_start_screen(R2, G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_update_802F710 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r5;
} call_startScreen_updateFrame_802F8D8_result_startScreen_update_802F710;
/* register form: generated wrapper: startScreen_updateFrame_802F8D8 has no typed C interface yet */
static inline call_startScreen_updateFrame_802F8D8_result_startScreen_update_802F710
call_startScreen_updateFrame_802F8D8_startScreen_update_802F710(u32 r5) {
    R5 = r5;
    GUEST_CALL(startScreen_updateFrame_802F8D8);
    return (call_startScreen_updateFrame_802F8D8_result_startScreen_update_802F710){R5};
}

typedef struct {
    u32 r0, r1, r3;
    bool z, n, c, v;
} call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: zeroFill_e20094C0 has no typed C interface yet */
static inline void call_zeroFill_e20094C0(void) {
    GUEST_CALL(zeroFill_e20094C0);
}

/* register form: generated wrapper: palette_clearEPalette20097a0_80023A8 has no typed C interface yet */
static inline void call_palette_clearEPalette20097a0_80023A8(void) {
    GUEST_CALL(palette_clearEPalette20097a0_80023A8);
}

typedef struct {
    u32 r2, r3, r4, r5;
} call_link_resetHardwareAndClearLinkBuffers_81440D8_result;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result
call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result){R2, R3, R4, R5};
}

typedef struct {
    u32 r2, r4, r7;
} call_zeroFill_813D960_result;
/* register form: generated wrapper: zeroFill_813D960 has no typed C interface yet */
static inline call_zeroFill_813D960_result call_zeroFill_813D960(void) {
    GUEST_CALL(zeroFill_813D960);
    return (call_zeroFill_813D960_result){R2, R4, R7};
}

typedef struct {
    u32 r2;
} call_clear_e200AD04_result;
/* register form: generated wrapper: clear_e200AD04 has no typed C interface yet */
static inline call_clear_e200AD04_result call_clear_e200AD04(void) {
    GUEST_CALL(clear_e200AD04);
    return (call_clear_e200AD04_result){R2};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_battle_resetStateForNewBattle_803F6B0_result;
/* register form: generated wrapper: battle_resetStateForNewBattle_803F6B0 has no typed C interface yet */
static inline call_battle_resetStateForNewBattle_803F6B0_result call_battle_resetStateForNewBattle_803F6B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetStateForNewBattle_803F6B0);
    return (call_battle_resetStateForNewBattle_803F6B0_result){R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r4;
    bool z, n, c, v;
} call_init_eStartScreenAnimationControl200B1A0_1_result;
/* register form: generated wrapper: init_eStartScreenAnimationControl200B1A0_1 has no typed C interface yet */
static inline call_init_eStartScreenAnimationControl200B1A0_1_result call_init_eStartScreenAnimationControl200B1A0_1(
    void) {
    GUEST_CALL(init_eStartScreenAnimationControl200B1A0_1);
    return (call_init_eStartScreenAnimationControl200B1A0_1_result){
        R2, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: No generated wrapper for call_803D1AC. */
static void reset_start_screen_data(void) {
    GUEST_CALL(call_803D1AC);
}

/* register form: No generated wrapper for loc_803F512. */
static void finish_battle_reset(void) {
    GUEST_CALL(loc_803F512);
}

static void update_start_screen(u32 screen) {
    if (LD16(screen + 4) != 0) {
        screen = call_startScreen_updateFrame_802F8D8_startScreen_update_802F710(screen).r5;
    }

    if (call_IsScreenFadeActive().z) {
        return;
    }

    if (LD16(screen + 4) != 0) {
        /* Select the load-game state and clear its substate. */
        ST16(screen + oStartScreen_State, 0x0C);
        return;
    }

    /* Reset game state and initialize the start screen animation. */
    call_zeroFill_e20094C0();
    call_palette_clearEPalette20097a0_80023A8();
    reset_start_screen_data();
    call_link_resetHardwareAndClearLinkBuffers_81440D8();
    call_zeroFill_813D960();
    call_clear_e200AD04();
    call_battle_resetStateForNewBattle_803F6B0(0);
    finish_battle_reset();
    call_init_eStartScreenAnimationControl200B1A0_1();
}

Next startScreen_update_802F710(void) {
    update_start_screen(R5);
    RETURN_TO_CALLER();
}

/* ── sub_802F81C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
typedef struct {
    u32 result;
    bool z;
} call_IsScreenFadeActive_result_sub_802F81C;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_802F81C call_IsScreenFadeActive_sub_802F81C(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_802F81C){result, (u32)result == (u32)1};
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784_sub_802F81C(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 callerR2, u32 callerR5, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_802F81C(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0, 0, 0);
}

enum {
    MENU_CONFIRM_KEYS = 0x09, /* A or Start */
    MENU_UP_KEY = 0x40,
    MENU_DOWN_KEY = 0x80,
    MENU_CONFIRM_SOUND = 0x9D,
    MENU_STATE_CONFIRMED = 0x10,
    MENU_CONFIRM_FADE_TYPE = 0x0C,
    MENU_CONFIRM_FADE_STEP = 0x10
};

/* Confirm the selection with A or Start, or move the cursor with Up/Down. */
void handle_menu_selection(StartScreen *menu, u32 soundArg) {
    /* The callers share this signature and pass the menu's address as a number. */
    StartScreen *screen = menu;
    Joypad *joypad = eToolkit.JoypadPtr;

    if (joypad->Pressed & MENU_CONFIRM_KEYS) {
        call_IsScreenFadeActive_result_sub_802F81C fade = call_IsScreenFadeActive_sub_802F81C();
        if (fade.z) {
            return;
        }

        call_musicGameState_8000784_sub_802F81C(fade.result, soundArg);
        call_PlaySoundEffect(MENU_CONFIRM_SOUND, soundArg);
        screen->JumpTableOff_01 = MENU_STATE_CONFIRMED;
        call_SetScreenFade_sub_802F81C(MENU_CONFIRM_FADE_TYPE, MENU_CONFIRM_FADE_STEP);
        return;
    }

    u32 previous, selection;
    if (joypad->LowSensitivityHeld & MENU_UP_KEY) {
        /* Wrap upward from the first entry to the last. */
        previous = screen->CurrCursorPos;
        selection = previous ? previous - 1 : screen->NumChoices - 1;
    } else if (joypad->LowSensitivityHeld & MENU_DOWN_KEY) {
        /* Wrap downward from the last entry to the first. */
        previous = screen->CurrCursorPos;
        u32 count = screen->NumChoices;
        selection = previous + 1;
        if (selection >= count) {
            selection = 0;
        }
        soundArg = count;
    } else {
        return;
    }

    screen->CurrCursorPos = selection;
    if (selection != previous) {
        call_PlaySoundEffect(SOUND_UNK_66, soundArg);
    }
}

Next sub_802F81C(void) {
    handle_menu_selection(G(StartScreen, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sub_802F88E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_sub_802F88E(u32 list) {
    run_script_list(G(u32, list));
}

enum {
    FRAME_CYCLE_MASK = 0x3F,      /* the cycle is 64 frames long */
    LAST_SCRIPT_LIST_FRAME = 0x20 /* last frame of the cycle that runs the list */
};

/* Run the script list on frames 0 through 32 of each 64-frame cycle. */
void run_periodic_script_list(void) {
    u16 frame = *eToolkit.CurFramePtr;

    if ((frame & FRAME_CYCLE_MASK) <= LAST_SCRIPT_LIST_FRAME) {
        call_scriptListRun_8001158_sub_802F88E(A_byte_802F8AC);
    }
}

Next sub_802F88E(void) {
    run_periodic_script_list();
    RETURN_TO_CALLER();
}

/* ── startScreen_updateFrame_802F8D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

void submit_oam_set(u32 set_index);
/* generated wrapper: sprite_submitOamSet_802F994 calls its typed function submit_oam_set directly (C values, no guest registers) */
static inline void call_sprite_submitOamSet_802F994(u32 set_index) {
    submit_oam_set(set_index);
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

u32 start_screen_zero_value(void);
/* generated wrapper: startScreen_TstZero calls its typed function start_screen_zero_value directly (C values, no guest registers) */
static inline void call_startScreen_TstZero_startScreen_updateFrame_802F8D8(void) {
    start_screen_zero_value();
}

void play_oam_sequence(u32 sequence);
/* generated wrapper: playOamSeq_802F9EC calls its typed function play_oam_sequence directly (C values, no guest registers) */
static inline void call_playOamSeq_802F9EC(u32 sequence) {
    play_oam_sequence(sequence);
}

void run_start_screen_trigger(const StartScreen_startScreen_runTriggerHandler_802FC9C *startScreen);
/* generated wrapper: startScreen_runTriggerHandler_802FC9C calls its typed function run_start_screen_trigger directly (C values, no guest registers) */
static inline void call_startScreen_runTriggerHandler_802FC9C(u32 startScreen) {
    run_start_screen_trigger(G(StartScreen_startScreen_runTriggerHandler_802FC9C, startScreen));
}

void play_flagged_start_screen_sfx(StartScreen *startScreen);
/* generated wrapper: startScreen_playFlaggedSfx_802FC70 calls its typed function play_flagged_start_screen_sfx directly (C values, no guest registers) */
static inline void call_startScreen_playFlaggedSfx_802FC70(u32 startScreen) {
    play_flagged_start_screen_sfx(G(StartScreen, startScreen));
}

void start_screen_play_sound_if_flag_set(StartScreen *self);
/* generated wrapper: startScreen_playSoundIfFlagSet_802FB64 calls its typed function start_screen_play_sound_if_flag_set directly (C values, no guest registers) */
static inline void call_startScreen_playSoundIfFlagSet_802FB64(u32 self) {
    start_screen_play_sound_if_flag_set(G(StartScreen, self));
}

void update_start_screen_fade_out(StartScreen *startScreen);
/* generated wrapper: startScreen_fadeOutUpdateIfFlag40_802FB90 calls its typed function update_start_screen_fade_out directly (C values, no guest registers) */
static inline void call_startScreen_fadeOutUpdateIfFlag40_802FB90(u32 startScreen) {
    update_start_screen_fade_out(G(StartScreen, startScreen));
}

void dispatch_start_screen_script(StartScreen *startScreen);
/* generated wrapper: startScreen_dispatchIfFlag20_802FBB4 calls its typed function dispatch_start_screen_script directly (C values, no guest registers) */
static inline void call_startScreen_dispatchIfFlag20_802FBB4(u32 startScreen) {
    dispatch_start_screen_script(G(StartScreen, startScreen));
}

void play_start_screen_sound_if_flag_set(StartScreen *startScreen);
/* generated wrapper: startScreen_playSoundIfFlagSet_802FBD8 calls its typed function play_start_screen_sound_if_flag_set directly (C values, no guest registers) */
static inline void call_startScreen_playSoundIfFlagSet_802FBD8(u32 startScreen) {
    play_start_screen_sound_if_flag_set(G(StartScreen, startScreen));
}

void start_screen_print_text_if_flag3(StartScreen *startScreen);
/* generated wrapper: startScreen_printTextIfFlag3_802FBFC calls its typed function start_screen_print_text_if_flag3 directly (C values, no guest registers) */
static inline void call_startScreen_printTextIfFlag3_802FBFC(u32 startScreen) {
    start_screen_print_text_if_flag3(G(StartScreen, startScreen));
}

void run_start_screen_status_script(StartScreen *startScreen);
/* generated wrapper: startScreen_onStatusBit2_802FC28 calls its typed function run_start_screen_status_script directly (C values, no guest registers) */
static inline void call_startScreen_onStatusBit2_802FC28(u32 startScreen) {
    run_start_screen_status_script(G(StartScreen, startScreen));
}

void start_screen_play_sfx_if_flag_set(StartScreen *self);
/* generated wrapper: startScreen_playSfxIfFlagSet_802FC4C calls its typed function start_screen_play_sfx_if_flag_set directly (C values, no guest registers) */
static inline void call_startScreen_playSfxIfFlagSet_802FC4C(u32 self) {
    start_screen_play_sfx_if_flag_set(G(StartScreen, self));
}

u32 update_start_screen_frame(StartScreenFrameState *screen) {
    /* Advance the sprite animation and the 64-frame timer. */
    u32 frame = LD8((u32)(uintptr_t)screen + 6) + 1;
    if (frame >= 18) {
        frame = 0;
    }
    ST8((u32)(uintptr_t)screen + 6, frame);

    u32 timer = LD8((u32)(uintptr_t)screen + 7) + 1;
    if (timer >= 64) {
        timer = 0;
    }
    ST8((u32)(uintptr_t)screen + 7, timer);

    /* Queue the animated sprite and submit the current OAM set. */
    u16 attr2 = LD16(A_byte_802F970 + 2 * LD8((u32)(uintptr_t)screen + 6));
    u32 attr01 = LD32(A_byte_802F960 + 4 * LD8((u32)(uintptr_t)screen + 8));
    call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, 0, 0);
    call_sprite_submitOamSet_802F994(LD8((u32)(uintptr_t)screen + 8));

    if (LD8((u32)(uintptr_t)screen + 2) != 0) {
        call_playOamSeq_802F9EC(LD8((u32)(uintptr_t)screen + 8));
    }

    if (call_notZero_eByte200AD04()) {
        call_startScreen_TstZero_startScreen_updateFrame_802F8D8();
    }

    /* Process start screen triggers and flagged effects in order. */
    call_startScreen_runTriggerHandler_802FC9C((u32)(uintptr_t)screen);
    call_startScreen_playFlaggedSfx_802FC70((u32)(uintptr_t)screen);
    call_startScreen_playSoundIfFlagSet_802FB64((u32)(uintptr_t)screen);
    call_startScreen_fadeOutUpdateIfFlag40_802FB90((u32)(uintptr_t)screen);
    call_startScreen_dispatchIfFlag20_802FBB4((u32)(uintptr_t)screen);
    call_startScreen_playSoundIfFlagSet_802FBD8((u32)(uintptr_t)screen);
    call_startScreen_printTextIfFlag3_802FBFC((u32)(uintptr_t)screen);
    call_startScreen_onStatusBit2_802FC28((u32)(uintptr_t)screen);
    call_startScreen_playSfxIfFlagSet_802FC4C((u32)(uintptr_t)screen);

    return (u32)(uintptr_t)screen;
}

Next startScreen_updateFrame_802F8D8(void) {
    R5 = update_start_screen_frame(G(StartScreenFrameState, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_submitOamSet_802F994 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_sprite_submitOamSet_802F994(u32 list) {
    run_script_list(G(u32, list));
}

/* Submit the sprite OAM list selected by the set index. */
void submit_oam_set(u32 set_index) {
    call_scriptListRun_8001158_sprite_submitOamSet_802F994(off_802F9A8[set_index]);
}

Next sprite_submitOamSet_802F994(void) {
    submit_oam_set(R0);
    RETURN_TO_CALLER();
}

/* ── playOamSeq_802F9EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_playOamSeq_802F9EC(u32 list) {
    run_script_list(G(u32, list));
}

/* Run the OAM script list for the selected sequence. */
void play_oam_sequence(u32 sequence) {
    call_scriptListRun_8001158_playOamSeq_802F9EC(off_802FA00[sequence]);
}

Next playOamSeq_802F9EC(void) {
    play_oam_sequence(R0);
    RETURN_TO_CALLER();
}

/* ── dead_802FA44 ── */
/*
 * dead_802FA44: Picks one of several data blocks by the index in r0 and runs it through the script list runner.
 * The block set depends on a byte at offset 9 of r5.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802FA44-0802FB10 THUMB, bn6f asm03_0.s:21701). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_802FA44_typed) */
static Next L_dead_802FA44(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0802FA44: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0802FA46: ldrb r1, [r5,#9] */
    r1 = LD8(r5 + 9);
    /* 0802FA48: cmp r1, #3 */
    if ((s32)r1 < (s32)3) {
        goto L_0802FA58;
    }
    /* 0802FA4A: blt loc_802FA58 */
    /* 0802FA4C: ldr r1, off_802FA70 // =off_802FA74 */
    r1 = A_off_802FA74;
    /* 0802FA4E: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0802FA50: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0802FA52: bl scriptListRun_8001158 // () -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802FA56 | 1u;
        CALL_LEAF(scriptListRun_8001158, 0x802FA56);
        SYNC_CHECK(0x802FA56, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x802FA56);
    }
    /* 0802FA56: b locret_802FA62 */
    goto L_0802FA62;
L_0802FA58:;
    /* 0802FA58: ldr r1, off_802FA64 // =off_802FA68 */
    r1 = A_off_802FA68;
    /* 0802FA5A: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0802FA5C: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0802FA5E: bl scriptListRun_8001158 // () -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802FA62 | 1u;
        CALL_LEAF(scriptListRun_8001158, 0x802FA62);
        SYNC_CHECK(0x802FA62, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x802FA62);
    }
L_0802FA62:;
    /* 0802FA62: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void dead_802FA44_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_dead_802FA44);
    LR = return_address;
}

/*
 * dead_802FA44(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_802FA44(void) {
    dead_802FA44_typed(R0, R5);
    return DONE;
}

/* ── loadTitleBlob_802FB10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158(u32 list) {
    run_script_list(G(u32, list));
}

/* Run the title screen's resource loading script. */
static void load_title_blob(void) {
    call_scriptListRun_8001158(A_byte_802FB20);
}

Next loadTitleBlob_802FB10(void) {
    load_title_blob();
    RETURN_TO_CALLER();
}

/* ── startScreen_playSoundIfFlagSet_802FB64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FB64(u32 *list) {
    run_script_list(list);
}

enum {
    START_SCREEN_FLAG_PLAY_SOUND = 0x80,
};

/* Run the start screen sound script when its flag is set. */
void start_screen_play_sound_if_flag_set(StartScreen *self) {

    const StartScreen *screen = self;
    if (screen->AchievmentFlags & START_SCREEN_FLAG_PLAY_SOUND) {
        call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FB64(byte_802FB7C);
    }
}

Next startScreen_playSoundIfFlagSet_802FB64(void) {
    start_screen_play_sound_if_flag_set(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_fadeOutUpdateIfFlag40_802FB90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_fadeOutUpdateIfFlag40_802FB90(u32 *list) {
    run_script_list(list);
}

enum { START_SCREEN_FLAG_FADE_OUT = 0x40 };

/* Run the start screen fade-out script when its fade-out flag is set. */
void update_start_screen_fade_out(StartScreen *startScreen) {
    /* The exported interface takes the start screen as a u32 address, so it is converted here;
     * a StartScreen * parameter requires changing the callers too. */
    const StartScreen *screen = startScreen;

    if (screen->AchievmentFlags & START_SCREEN_FLAG_FADE_OUT) {
        call_scriptListRun_8001158_startScreen_fadeOutUpdateIfFlag40_802FB90(byte_802FBA8);
    }
}

Next startScreen_fadeOutUpdateIfFlag40_802FB90(void) {
    update_start_screen_fade_out(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_dispatchIfFlag20_802FBB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_dispatchIfFlag20_802FBB4(u32 *list) {
    run_script_list(list);
}

enum { START_SCREEN_FLAG_RUN_SCRIPT = 0x20 };

/* Run the start screen script list when the screen's script flag is set. */
void dispatch_start_screen_script(StartScreen *startScreen) {
    /* other files pass the start screen object as a u32 address */
    const StartScreen *screen = startScreen;

    if (screen->AchievmentFlags & START_SCREEN_FLAG_RUN_SCRIPT) {
        call_scriptListRun_8001158_startScreen_dispatchIfFlag20_802FBB4(byte_802FBCC);
    }
}

Next startScreen_dispatchIfFlag20_802FBB4(void) {
    dispatch_start_screen_script(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_playSoundIfFlagSet_802FBD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FBD8(u32 *list) {
    run_script_list(list);
}

enum {
    START_SCREEN_SPRITE_VISIBLE = 0x10, /* flag bit: queue the start screen's sprite list */
};

/* Queue the start screen's sprite list (OAM entries) when its flag is set. */
void play_start_screen_sound_if_flag_set(StartScreen *startScreen) {

    const StartScreen *screen = startScreen;

    if (screen->AchievmentFlags & START_SCREEN_SPRITE_VISIBLE) {
        call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FBD8(byte_802FBF0);
    }
}

Next startScreen_playSoundIfFlagSet_802FBD8(void) {
    play_start_screen_sound_if_flag_set(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_printTextIfFlag3_802FBFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_printTextIfFlag3_802FBFC(u32 *list) {
    run_script_list(list);
}

enum { START_SCREEN_FLAG_PRINT_TEXT = 1 << 3 };

/* Queue the start screen's two-entry sprite list while its print-text flag is set. */
void start_screen_print_text_if_flag3(StartScreen *startScreen) {
    const StartScreen *screen = startScreen;

    if (screen->AchievmentFlags & START_SCREEN_FLAG_PRINT_TEXT) {
        call_scriptListRun_8001158_startScreen_printTextIfFlag3_802FBFC(byte_802FC14);
    }
}

Next startScreen_printTextIfFlag3_802FBFC(void) {
    start_screen_print_text_if_flag3(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_onStatusBit2_802FC28 ── */

enum { START_SCREEN_STATUS_RUN_SCRIPT = 0x04 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_onStatusBit2_802FC28(u32 *list) {
    run_script_list(list);
}

/* Run the start screen script list when status bit 2 is set. */
void run_start_screen_status_script(StartScreen *startScreen) {

    const StartScreen *screen = startScreen;

    if (screen->AchievmentFlags & START_SCREEN_STATUS_RUN_SCRIPT) {
        call_scriptListRun_8001158_startScreen_onStatusBit2_802FC28(byte_802FC40);
    }
}

Next startScreen_onStatusBit2_802FC28(void) {
    run_start_screen_status_script(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_playSfxIfFlagSet_802FC4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_playSfxIfFlagSet_802FC4C(u32 *list) {
    run_script_list(list);
}

enum { START_SCREEN_FLAG_PLAY_SFX = 0x02 };

/* Run the start screen sound script when the SFX flag is set. */
void start_screen_play_sfx_if_flag_set(StartScreen *self) {

    const StartScreen *screen = self;

    if (screen->AchievmentFlags & START_SCREEN_FLAG_PLAY_SFX) {
        call_scriptListRun_8001158_startScreen_playSfxIfFlagSet_802FC4C(byte_802FC64);
    }
}

Next startScreen_playSfxIfFlagSet_802FC4C(void) {
    start_screen_play_sfx_if_flag_set(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_playFlaggedSfx_802FC70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_playFlaggedSfx_802FC70(u32 *list) {
    run_script_list(list);
}

enum {
    START_SCREEN_FLAG_PLAY_SFX_startScreen_playFlaggedSfx_802FC70 = 0x100,
};

/* Run the start screen sound script when its playback flag is set. */
void play_flagged_start_screen_sfx(StartScreen *startScreen) {

    const StartScreen *screen = startScreen;

    if (screen->AchievmentFlags & START_SCREEN_FLAG_PLAY_SFX_startScreen_playFlaggedSfx_802FC70) {
        call_scriptListRun_8001158_startScreen_playFlaggedSfx_802FC70(byte_802FC88);
    }
}

Next startScreen_playFlaggedSfx_802FC70(void) {
    play_flagged_start_screen_sfx(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_runTriggerHandler_802FC9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 run_script_list(const u32 *list);
/* generated wrapper: scriptListRun_8001158 calls its typed function run_script_list directly (C values, no guest registers) */
static inline void call_scriptListRun_8001158_startScreen_runTriggerHandler_802FC9C(u32 list) {
    run_script_list(G(u32, list));
}

/* Start screen state, layout as this function uses it. */

enum { START_SCREEN_FLAG_RUN_TRIGGER = 0x200 };

/* Run the start screen's trigger script when its trigger flag is set. */
void run_start_screen_trigger(const StartScreen_startScreen_runTriggerHandler_802FC9C *startScreen) {
    if (startScreen->StateFlags & START_SCREEN_FLAG_RUN_TRIGGER) {
        call_scriptListRun_8001158_startScreen_runTriggerHandler_802FC9C(A_byte_802FCB4);
    }
}

Next startScreen_runTriggerHandler_802FC9C(void) {
    run_start_screen_trigger(G(StartScreen_startScreen_runTriggerHandler_802FC9C, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_initGfx_802FCC0 ── */
void zero_fill_vram_zeroFillVRAM(void);
CopyListResult process_copy_list(u32 entry, u32 r1, u32 r3);
void zero_fill_bg_tile_id_blocks(void);

/* Clear VRAM, load the start screen graphics and palettes, then zero the BG tile ID blocks. */
void init_start_screen_gfx_startScreen_initGfx_802FCC0(void) {
    zero_fill_vram_zeroFillVRAM();
    /* The asset list is not empty, so the two carry-over values are never passed through. */
    process_copy_list(A_initRefs_802FCD8, 0, 0);
    zero_fill_bg_tile_id_blocks();
}

Next startScreen_initGfx_802FCC0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_start_screen_gfx_startScreen_initGfx_802FCC0();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── copyBGTiles_802FD3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    START_SCREEN_BG_BLOCK = 1, /* 32x32 background tile block that receives the map */
    START_SCREEN_MAP_WIDTH_TILES = 32,
    START_SCREEN_MAP_HEIGHT_TILES = 20,
};

/* Copy the 32x20 start screen tilemap to the top-left of background block 1. */
static void copy_start_screen_bg_tiles(void) {
    call_CopyBackgroundTiles(0, 0, START_SCREEN_BG_BLOCK, A_startScreenBgTileMap_87F8EB0, START_SCREEN_MAP_WIDTH_TILES,
                             START_SCREEN_MAP_HEIGHT_TILES);
}

Next copyBGTiles_802FD3C(void) {
    u32 saved_r5 = R5;
    copy_start_screen_bg_tiles();
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_802FD54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_screen_zero_value(void);
/* generated wrapper: startScreen_TstZero calls its typed function start_screen_zero_value directly (C values, no guest registers) */
static inline bool call_startScreen_TstZero_sub_802FD54(void) {
    u32 result = start_screen_zero_value();
    return result == 0;
}

enum { MENU_CHOICES_BASE = 2, MENU_CHOICES_WITH_EXTRA = 3 };

/* Set how many choices the start screen menu offers, unless the precondition test reports zero. */
u32 update_start_screen_state(StartScreen *start_screen) {
    if (!call_startScreen_TstZero_sub_802FD54()) {

        StartScreen *screen = start_screen;

        screen->NumChoices = screen->Unk_02 ? MENU_CHOICES_WITH_EXTRA : MENU_CHOICES_BASE;
    }

    return (uintptr_t)start_screen;
}

Next sub_802FD54(void) {
    R5 = update_start_screen_state(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryThunk_802FE28 ── */
/* sprite_queueOamEntryThunk_802FE28 (0802FE28): forwards every argument and the
 * return address to sprite_queueOamEntry. The original pushes r4/lr, calls the
 * target through a literal-pool pointer (sprite_queueOamEntry+1, Thumb bit set),
 * then pops and returns. The callee's results and flags pass straight through. */

/* Queue one hardware sprite: the two attribute words, the layer list it belongs to and its place in that list. */
/* register form: the routine runs from IWRAM and is reached through its code address */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order) {
    R0 = attr01;
    R1 = attr2;
    R2 = layer;
    R3 = order;
    GUEST_CALL_ADDR(A_sprite_queueOamEntry + 1);
}

/* sprite_queueOamEntryThunk_802FE28(r0 = attributes 0 and 1, r1 = attribute 2, r2 = layer, r3 = place in the layer) */
Next sprite_queueOamEntryThunk_802FE28(void) {
    queue_sprite_oam_entry(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntriesThunk ── */
/*
 * sprite_queueOamEntriesThunk: Pass-through veneer that long-calls sprite_queueOamEntries with all arguments
 * untouched.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802FE38-0802FE48
 * THUMB, bn6f asm03_0.s:22193). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_queueOamEntriesThunk_typed) */
static Next L_sprite_queueOamEntriesThunk(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, lr = LR;
    /* 0802FE38: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0802FE3A: ldr r4, off_802FE44 // =sprite_queueOamEntries+1 */
    r4 = (A_sprite_queueOamEntries + 1);
    /* 0802FE3C: mov lr, pc */
    lr = 0x802FE40;
    /* 0802FE3E: bx r4 */
    {
        R4 = r4;
        LR = (u32)0x802FE40;
        CALL_LEAF(sprite_queueOamEntries, 0x802FE40);
        lr = LR;
        RET_ASSERT(0x802FE40);
    }
    /* 0802FE40: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sprite_queueOamEntriesThunk_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_sprite_queueOamEntriesThunk);
    LR = return_address;
}

/*
 * sprite_queueOamEntriesThunk(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sprite_queueOamEntriesThunk(void) {
    sprite_queueOamEntriesThunk_typed(R0, R1);
    return DONE;
}

/* ── battle_allocateActorIndex_802FE48 ── */
/* Actor-slot bitmap: bit 31 is slot 0, bit 16 is slot 15.
 * A slot is free when its bit is clear. Claim the first free slot, set its bit,
 * and store the bitmap back. If all slots are taken, nothing is written. */
enum { ACTOR_SLOT_COUNT = 16, ACTOR_SLOT_NONE = 0xFF, ACTOR_FIRST_SLOT_BIT = 0x80000000u };

ActorIndexResult allocate_actor_index(void) {
    ActorIndexResult out;
    u32 bitmap = dword_2009A2C;
    u32 bit = ACTOR_FIRST_SLOT_BIT;
    u32 slot = 0;

    while (slot < ACTOR_SLOT_COUNT) {
        if ((bitmap & bit) == 0) {
            bitmap |= bit;
            dword_2009A2C = bitmap; /* Actor-slot bitmap */
            out.slot = slot;
            out.bitmap = bitmap;
            out.bit = bit;
            return out;
        }
        bit >>= 1;
        slot++;
    }

    /* All slots are in use. */
    out.slot = ACTOR_SLOT_NONE;
    out.bitmap = bitmap;
    out.bit = bit;
    return out;
}

/* battle_allocateActorIndex_802FE48() -> r0 = slot, r1 = bitmap, r2 = bit, r3 = bitmap address */
Next battle_allocateActorIndex_802FE48(void) {
    ActorIndexResult res = allocate_actor_index();
    R0 = res.slot;
    R1 = res.bitmap;
    R2 = res.bit;
    R3 = A_dword_2009A2C;
    RETURN_TO_CALLER();
}

/* ── flags_clearFlagWordBit_802FE6A ── */
#define FLAG_WORD_BITS    32          /* width of the flag word */
#define FLAG_WORD_TOP_BIT 0x80000000u /* the bit that index 0 selects */

/* Clear one bit of the 32-bit flag word at dword_2009A2C.
 * Bits are numbered from the top: index 0 is 0x80000000, index 31 is 1.
 * Only the low byte of the index counts; 32 or more leaves the word as it was. */
ClearFlagBitResult clear_flag_word_bit(u32 bit_index) {
    ClearFlagBitResult result;
    u32 shift = bit_index & 0xFF;

    result.mask = 0;
    if (shift < FLAG_WORD_BITS) {
        result.mask = FLAG_WORD_TOP_BIT >> shift;
    }

    /* only a shift of exactly the word width moves the set top bit into carry */
    result.carry = (shift == FLAG_WORD_BITS);

    result.flags = dword_2009A2C & ~result.mask;
    dword_2009A2C = result.flags;
    return result;
}

/* flags_clearFlagWordBit_802FE6A(r0 = bit index) -> r1 = flag word, r2 = mask,
 * r3 = address of the flag word, NZ from the flag word, C from the mask shift */
Next flags_clearFlagWordBit_802FE6A(void) {
    ClearFlagBitResult r = clear_flag_word_bit(R0);
    R1 = r.flags;
    R2 = r.mask;
    R3 = A_dword_2009A2C;
    SET_FLAGS_NZ(r.flags);
    cpu.c = r.carry;
    RETURN_TO_CALLER();
}

/* ── sprite_setAffineTransform_802FE7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_aiDivMod_quotient(u32 divisor);
/* generated wrapper: battle_aiDivMod_802FF10 calls its typed function battle_aiDivMod_quotient directly (C values, no guest registers) */
static inline u32 call_battle_aiDivMod_802FF10(u32 divisor) {
    return battle_aiDivMod_quotient(divisor);
}

enum {
    SECOND_MATRIX_OFFSET = 16 /* entries between the two matrices built by one call */
};

/* Entry `index` gets the matrix rotated by `tag`, and entry
 * `index + SECOND_MATRIX_OFFSET` gets the unrotated one (table sample 0).
 *
 * The same `tag` picks the sample for both scales and both divisions. */

/* Signed table sample, optionally negated, times scale.
 * Returns the low 32 bits of the product. */
static u32 scaled_sample(s32 sample, u32 scale, bool negate) {
    if (negate) {
        sample = -sample;
    }
    return sample * scale;
}

AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y) {
    u32 scale_x = raw_x >> 2;
    u32 scale_y = raw_y >> 2;
    u32 table_index = tag << 1;
    S200A6F0 *entries = &word_200A6F0;
    S200A6F0 *entry_a = &entries[index];
    S200A6F0 *entry_b = &entries[index + SECOND_MATRIX_OFFSET];
    u32 last_product;
    AffineSetup out;

    entry_b->RotationAngle = 0;
    entry_a->RotationAngle = tag;

    /* First pair: rotation values scaled by scale_x. */
    u32 quotient_x = call_battle_aiDivMod_802FF10(scale_x);
    entry_a->ScreenScaleX = quotient_x;
    entry_b->MatrixPA = scaled_sample(math_cosTable[0], scale_x, false) >> 4;
    entry_a->MatrixPA = scaled_sample(math_cosTable[tag], scale_x, false) >> 4;
    entry_b->MatrixPB = scaled_sample((s16)math_sinTable[0], scale_x, false) >> 4;
    entry_a->MatrixPB = scaled_sample((s16)math_sinTable[tag], scale_x, false) >> 4;

    /* Second pair: scale_y, with the negated sine. */
    u32 quotient_y = call_battle_aiDivMod_802FF10(scale_y);
    entry_a->ScreenScaleY = quotient_y;
    entry_b->MatrixPD = scaled_sample(math_cosTable[0], scale_y, false) >> 4;
    entry_a->MatrixPD = scaled_sample(math_cosTable[tag], scale_y, false) >> 4;
    entry_b->MatrixPC = scaled_sample((s16)math_sinTable[0], scale_y, true) >> 4;

    last_product = scaled_sample((s16)math_sinTable[tag], scale_y, true);
    entry_a->MatrixPC = last_product >> 4;

    out.entry = (uintptr_t)entry_a;
    out.table_index = table_index;
    out.scale_y = scale_y;
    out.result = last_product >> 4;
    out.carry = ((last_product >> 3) & 1) != 0;
    return out;
}

/* sprite_setAffineTransform_802FE7A(r0 = tag, r1 = x, r2 = y, r3 = index) */
Next sprite_setAffineTransform_802FE7A(void) {
    AffineSetup s = set_affine_entries(R0, R1, R3, R2);
    R0 = s.entry;
    R1 = A_math_sinTable;
    R2 = s.table_index;
    R3 = s.scale_y;
    RETURN_TO_CALLER();
}

/* ── battle_aiDivMod_802FF10 ── */
/* battle_aiDivMod_802FF10: 0802FF10-0802FF2C THUMB, bn6f asm03_0.s:21923
 * Division by repeated subtraction of the divisor from a fixed dividend of 0x100.
 * Returns the quotient; returns 0 when the divisor is 0. Compares are signed, as in the original.
 *
 * Adapter: the divisor arrives in the third argument register and the quotient returns there.
 * The other registers are left unchanged (the original pops them).
 */

/* Fixed dividend the AI divides by the divisor. */
enum { AI_DIVMOD_DIVIDEND = 0x100 };

u32 battle_aiDivMod_quotient(u32 divisor) {
    u32 remainder = AI_DIVMOD_DIVIDEND;
    u32 quotient = 0;

    if (divisor == 0) {
        return quotient;
    }

    /* Subtract the divisor while the remainder is not signed-less-than it. */
    while (!((s32)remainder < (s32)divisor)) {
        remainder -= divisor;
        quotient++;
    }
    return quotient;
}

/* battle_aiDivMod_802FF10(divisor) -> quotient */
Next battle_aiDivMod_802FF10(void) {
    R3 = battle_aiDivMod_quotient(R3);
    RETURN_TO_CALLER();
}

/* ── cleareMemory_802FF2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Size of the scratch work buffer that gets cleared, as ZeroFillByEightWords takes it. */
enum { WORK_BUFFER_SIZE = 0x180 };

/* Clear the global state word, then zero-fill the work buffer.
 * Results: none. The two scratch outputs are left as the zero-fill leaves them. */
void clear_work_buffers(void) {
    dword_2009A2C = 0; /* Global state word has no typed variable in the header */
    call_ZeroFillByEightWords(A_word_200A6F0, WORK_BUFFER_SIZE);
}

/* cleareMemory_802FF2C() -> two scratch outputs (from the zero-fill call) */
Next cleareMemory_802FF2C(void) {
    clear_work_buffers();
    RETURN_TO_CALLER();
}

/* ── camera_init_802FF4C ── */
/* Saved high registers that the original pushes on entry and pops back before
 * returning, so the caller sees them unchanged. */

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word_camera_init_802FF4C(u32 mem, u32 num_bytes) {
    R0 = mem;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: camera_doShakeEffect_80301e8 reads the camera pointer from r5 and
 * pass-through values from r6/r7; it has no typed C interface yet */
static void camera_do_shake_effect(u32 camera, u32 saved_r9, u32 saved_r12) {
    R5 = camera;
    R6 = saved_r9;
    R7 = saved_r12;
    GUEST_CALL(camera_doShakeEffect_80301e8);
}

/* register form: calls camera_dispatchUpdate_8030054 outside this file, which has no typed C interface yet */
static void camera_dispatch_update(void) {
    GUEST_CALL(camera_dispatchUpdate_8030054);
}

/* register form: calls camera_callModeHandler outside this file, which has no typed C interface yet */
static void run_camera_post_update(void) {
    GUEST_CALL(camera_callModeHandler);
}

/* register form: calls camera_SavePosition_803011A outside this file, which has no typed C interface yet */
static void camera_save_position(void) {
    GUEST_CALL(camera_SavePosition_803011A);
}

/* Reset the camera for a newly entered map: zero its state (keeping the mode
 * byte and one live field), derive its movement limits from the map size,
 * move it to the player, pick the shake setting for the map group, and run
 * the camera update chain. Returns the saved high registers unchanged, since
 * the original pops them back before returning. */
CameraSavedRegisters camera_init(u32 x, u32 y, u32 z, u32 map_group, u32 map_number, CameraSavedRegisters saved) {
    Camera *camera = eToolkit.CameraPtr;

    /* Clear the camera block, preserving Unk_03 and Unk_14 across the fill. */
    u32 mode = camera->PositionUpdateMode;
    u32 unk14 = camera->PositionSrcPtr;
    zero_fill_by_word_camera_init_802FF4C((uintptr_t)camera, 0x4C);
    camera->PositionUpdateMode = mode;
    camera->PositionSrcPtr = unk14;

    /* Movement limits from the map dimensions, in 1/4-tile fixed point (<< 18):
     * Unk_1c/Unk_20 hold the maxima, Unk_18/Unk_24 the negated minima. */
    u32 x_limit = (eMapTilesState200be70.MapWidth - 0x1E) << 18;
    camera->MaxScrollX = x_limit;
    camera->MinX16_16 = 0 - x_limit;
    u32 y_limit = (eMapTilesState200be70.MapHeight - 0x14) << 18;
    camera->CameraMinZ = y_limit;
    camera->MinY = 0 - y_limit;

    /* Place the camera at the player's position and clear the scroll state. */
    camera->X = x;
    camera->Y = y;
    camera->Z = z;
    camera->ScrollX = 0;
    camera->CameraYInt = 0;

    /* Shake strength for this map: fixed values for groups >= 0xD0, otherwise
     * a per-group table of byte arrays indexed by the map number. */
    u32 shake;
    if ((s32)map_group >= 0xF0) {
        shake = 8;
    } else if ((s32)map_group >= 0xE0) {
        shake = 0xC;
    } else if ((s32)map_group >= 0xD0) {
        shake = 0x10;
    } else {
        const u32 *table;
        u32 index;
        if ((s32)map_group >= 0x80) {
            table = off_803378C;
            index = map_group - 0x80;
        } else {
            table = off_8033770;
            index = map_group;
        }
        shake = LD32(table[index] + map_number);
    }
    camera->Mode = shake;

    camera_do_shake_effect((uintptr_t)camera, saved.r9, saved.r12);
    camera_dispatch_update();
    run_camera_post_update();
    camera_save_position();
    return saved;
}

/* camera_init_802FF4C(r0 = player_x, r1 = player_y, r2 = player_z,
 *                     r3 = map_group, r4 = map_number, r10 = toolkit) -> ()
 * Leaves c/v and r1/r3/r4 as camera_SavePosition_803011A left them, and
 * restores r5-r9/r12 exactly as the original's epilogue does. */
Next camera_init_802FF4C(void) {
    CameraSavedRegisters saved =
        camera_init(R0, R1, R2, R3, R4, (CameraSavedRegisters){G(GameState, R5), R6, R7, R8, R9, R12});
    R5 = (u32)(uintptr_t)saved.game_state;
    R6 = saved.r6;
    R7 = saved.r7;
    R8 = saved.r8;
    R9 = saved.r9;
    R12 = saved.r12;
    RETURN_TO_CALLER();
}

/* ── camera_802FFF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 work_c;
} call_camera_doShakeEffect_80301e8_result;
/* register form: generated wrapper: camera_doShakeEffect_80301e8 has no typed C interface yet */
static inline call_camera_doShakeEffect_80301e8_result call_camera_doShakeEffect_80301e8(u32 r5) {
    R5 = r5;
    GUEST_CALL(camera_doShakeEffect_80301e8);
    return (call_camera_doShakeEffect_80301e8_result){R4};
}

typedef struct {
    u32 work_a, work_b, work_c, camera, work_d, work_e, work_f, work_g, work_h, work_i, work_j;
    bool z, n, c, v;
} call_camera_dispatchUpdate_8030054_result;
/* register form: generated wrapper: camera_dispatchUpdate_8030054 has no typed C interface yet */
static inline call_camera_dispatchUpdate_8030054_result call_camera_dispatchUpdate_8030054(u32 r5) {
    R5 = r5;
    GUEST_CALL(camera_dispatchUpdate_8030054);
    return (call_camera_dispatchUpdate_8030054_result){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

u32 camera_save_position_camera_SavePosition_803011A(Camera *camera);
/* generated wrapper: camera_SavePosition_803011A calls its typed function camera_save_position_camera_SavePosition_803011A directly (C values, no guest registers) */
static inline void call_camera_SavePosition_803011A(Camera *camera) {
    camera_save_position_camera_SavePosition_803011A(camera);
}

/* camera_802FFF4: 0802FFF4-08030054 THUMB, bn6f asm03_0.s:22086
 * Runs the camera's shake-effect handler, the shake update, the dispatch update,
 * the mode handler, and then saves the position. Keeps r4-r9 and r12 as they were on entry.
 * Leaves r10 and r11 as the dispatch update left them. */

typedef struct {
    u32 r4;
    GameState *r5;
    u32 r6, r7, r8, r9, r12;
} camera_saved_regs_t;

/* register form: the handler is called through a code address (`mov lr, pc; bx r0`)
 * with r0 = handler, r1 = table offset and r5 = camera. The handler may change r5,
 * so the camera pointer it leaves in r5 is returned. */
static u32 call_camera_handler(u32 camera, u32 handler, u32 offset) {
    R5 = camera;
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
    return R5;
}

static void camera_update(void) {
    Camera *camera = eToolkit.CameraPtr;

    /* Shake-effect handler, picked by the shake index (word table, index scaled by 4). */
    u32 shake_offset = (u32)camera->PositionUpdateMode << 2;
    /* Shake-effect handler table */
    u32 camera_addr =
        call_camera_handler((u32)(uintptr_t)camera, off_8030034[shake_offset / sizeof(*off_8030034)], shake_offset);

    call_camera_doShakeEffect_80301e8(camera_addr);

    /* The dispatch update can move the camera pointer, so use the one it returns. */
    camera_addr = call_camera_dispatchUpdate_8030054(camera_addr).camera;
    camera = (Camera *)(uintptr_t)camera_addr;

    /* Mode handler. The table offset is the raw mode byte, not scaled, as in the original. */
    u32 mode = camera->Mode;
    /* Camera mode handler table */
    camera_addr = call_camera_handler(camera_addr, off_8030040[mode / sizeof(*off_8030040)], mode);

    call_camera_SavePosition_803011A(G(Camera, camera_addr));
}

/* Entry point: the callee calls above clobber r4-r9 and r12, so the values from entry
 * are kept and written back, as the original's push/pop does. */
Next camera_802FFF4(void) {
    camera_saved_regs_t saved = {R4, G(GameState, R5), R6, R7, R8, R9, R12};
    camera_update();
    R4 = saved.r4, R5 = (u32)(uintptr_t)saved.r5, R6 = saved.r6, R7 = saved.r7, R8 = saved.r8, R9 = saved.r9,
    R12 = saved.r12;
    RETURN_TO_CALLER();
}

/* ── camera_dispatchUpdate_8030054 ── */
/* Call the camera update handler selected by the current mode. */
static void call_camera_mode_handler(
    u32 handler, u32 mode) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = mode;
    GUEST_CALL_ADDR(handler);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void dispatch_camera_update(Camera *camera, const u32 *handlers) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)camera;
    /* The camera mode is a byte offset into the handler table. */
    u32 mode = camera->Mode;
    u32 handler = handlers[mode / sizeof(*handlers)];

    call_camera_mode_handler(handler, mode);
}

Next camera_dispatchUpdate_8030054(void) {
    dispatch_camera_update(G(Camera, R5), G(u32, A_off_8030068));
    RETURN_TO_CALLER();
}

/* ── camera_updateDerivedOffsets_803007C ── */
/* Scroll offsets derived from the camera's pending target position, one field
 * per output register, plus the value the final NEG compares against for the flags. */

/* Recompute the camera's scroll offsets from its next-position targets and
 * store them as 16-bit values in the camera struct. */
CameraOffsets camera_update_derived_offsets(Camera *camera) {
    CameraOffsets out;

    /* Negate the next X and Y targets. */
    u32 neg_next_x = 0 - camera->nextX_3c;
    u32 neg_next_y = 0 - camera->nextY_40;

    /* ScrollX = -((neg_x + neg_y) >> 16), arithmetic shift. */
    u32 sum = neg_next_x + neg_next_y;
    u32 scroll_x = 0 - ((s32)sum >> 16);
    camera->ScrollX = scroll_x;

    /* CameraYInt = -((half of (neg_y - neg_x) + nextZ) >> 16). */
    u32 half_diff = (s32)(neg_next_y - neg_next_x) >> 1;
    u32 next_z = camera->nextZ_44;
    u32 y_int = (s32)(half_diff + next_z) >> 16;
    u32 camera_y = 0 - y_int;
    camera->CameraYInt = camera_y;

    out.scroll_x = scroll_x;
    out.next_z = next_z;
    out.zero = 0;
    out.camera_y = camera_y;
    out.neg_next_y = neg_next_y;
    out.neg_next_x = neg_next_x;
    out.y_int = y_int;
    return out;
}

/* camera_updateDerivedOffsets_803007C(camera = R5) -> R1, R2, R4, R6, R7, R8, nz, c, v */
Next camera_updateDerivedOffsets_803007C(void) {
    CameraOffsets res = camera_update_derived_offsets(G(Camera, R5));
    R1 = res.scroll_x, R2 = res.next_z, R4 = res.zero, R6 = res.camera_y, R7 = res.neg_next_y, R8 = res.neg_next_x;
    SET_FLAGS_CMP(0, res.y_int);
    RETURN_TO_CALLER();
}

/* ── battle_clampCameraToBounds_80300AC ── */
/* battle_clampCameraToBounds_80300AC: keep the battle camera's X, Y and Z scroll inside the stage
 * bounds. C is bit 15 of the unshifted difference, and V is the signed overflow of that subtraction. */

static void set_carry_overflow_operands(CameraClampResult *out, bool carry, bool overflow) {
    if (carry && !overflow) {
        out->flags_cmp_a = 0;
        out->flags_cmp_b = 0;
    } else if (!carry && !overflow) {
        out->flags_cmp_a = 0;
        out->flags_cmp_b = 1;
    } else if (carry && overflow) {
        out->flags_cmp_a = 0x80000000u;
        out->flags_cmp_b = 1;
    } else {
        out->flags_cmp_a = 0x7FFFFFFFu;
        out->flags_cmp_b = 0xFFFFFFFFu;
    }
}

CameraClampResult clamp_camera_to_bounds(Rec_clamp_camera_to_bounds_camera *camera) {
    CameraClampResult out;

    /* Horizontal: clamp nextX to [MinX16, MaxScrollX], then store the integer part. */
    s32 scrollX = camera->nextX_3c;
    s32 minX = camera->MinX16_16;
    if (scrollX < minX) {
        scrollX = minX;
    }
    s32 maxX = camera->MaxScrollX;
    if (scrollX > maxX) {
        scrollX = maxX;
    }
    camera->nextX_3c = scrollX;
    out.r1 = scrollX >> 16;
    camera->ScrollX = out.r1;

    /* Vertical: clamp nextY against bounds that depend on nextZ. */
    u32 nextZ = camera->nextZ_44;
    u32 nextY = camera->nextY_40;
    u32 lowY = camera->MinY + nextZ;
    if ((s32)nextY < (s32)lowY) {
        nextY = lowY;
    }
    u32 highY = camera->CameraMinZ + nextZ;
    if ((s32)nextY > (s32)highY) {
        nextY = highY;
    }
    camera->nextY_40 = nextY;
    u32 clampedY = nextY;

    /* Depth: clamp nextZ against bounds that depend on the clamped Y, recording both bounds. */
    u32 z = camera->nextZ_44;
    u32 lowZ = camera->MinY + clampedY;
    camera->Unk_2c = lowZ;
    if ((s32)z < (s32)lowZ) {
        z = lowZ;
    }
    u32 highZ = camera->CameraMinZ + clampedY;
    camera->Unk_28 = highZ;
    if ((s32)z > (s32)highZ) {
        z = highZ;
    }
    camera->nextZ_44 = z;

    /* Y integer offset: (clampedY - z) >> 16. The subtraction sets the flags. */
    u32 diff = clampedY - z;
    out.r6 = (s32)diff >> 16;
    camera->CameraYInt = out.r6;

    out.r2 = highZ;
    out.r4 = z;

    bool carry = ((diff >> 15) & 1) != 0; /* ASRS #16 carry-out */
    bool overflow = (((clampedY ^ z) & (clampedY ^ diff)) >> 31) != 0;
    set_carry_overflow_operands(&out, carry, overflow);
    return out;
}

/* The bare return at the end of the routine. It has no work of its own, so callers that
 * jump here keep the registers and flags they already had. */
static void camera_clamp_exit(void) {
    /* nothing left to do: the routine returns here */
}

/* battle_clampCameraToBounds_80300AC: entry used by the game. r5 = camera object. */
Next battle_clampCameraToBounds_80300AC(void) {
    CameraClampResult result = clamp_camera_to_bounds(G(Rec_clamp_camera_to_bounds_camera, R5));
    R1 = result.r1;
    R4 = result.r4;
    R6 = result.r6;
    RETURN_TO_CALLER();
}

/* locret_8030102: entry into the shared tail. Makes its one typed call, writes no
 * registers, and returns with the caller's registers and flags unchanged. */
Next locret_8030102(void) {
    camera_clamp_exit();
    RETURN_TO_CALLER();
}

/* ── camera_applyNextPosToScroll ── */
enum {
    SCROLL_BASE_OFFSET = 0x80, /* added to both axes of the integer camera position */
    SCROLL_X_ADJUST = 8,       /* further X offset (+0x88 in total) */
    SCROLL_Y_ADJUST = 0x30     /* further Y offset (+0xB0 in total) */
};

/* Convert the camera's fixed-point next position to pixel scroll values.
 * Writes ScrollX and CameraYInt. Returns the Y base before the final Y adjustment,
 * so the adapter can set the flags from the final add. */
u32 apply_next_pos_to_scroll(Camera *camera) {
    s32 nextX = camera->nextX_3c;
    u32 scrollX = (nextX >> 16) + SCROLL_BASE_OFFSET + SCROLL_X_ADJUST;
    camera->ScrollX = scrollX;

    s32 nextY = camera->nextY_40;
    u32 scrollYBase = (nextY >> 16) + SCROLL_BASE_OFFSET;
    camera->CameraYInt = scrollYBase + SCROLL_Y_ADJUST;
    return scrollYBase;
}

/* camera_applyNextPosToScroll: r5 = camera; returns r4 = Y scroll, flags from the final add */
Next camera_applyNextPosToScroll(void) {
    u32 scrollYBase = apply_next_pos_to_scroll(G(Camera, R5));
    R4 = scrollYBase + SCROLL_Y_ADJUST;
    RETURN_TO_CALLER();
}

/* ── camera_SavePosition_803011A ── */
/* Copy the camera's current scroll position into its saved slots.
 * Returns the saved Y value, which the original leaves in r1. */
u32 camera_save_position_camera_SavePosition_803011A(Camera *camera) {
    u16 scroll_x = camera->ScrollX;
    camera->SavedScrollX = scroll_x;

    u16 camera_y = camera->CameraYInt;
    camera->SavedCameraYInt = camera_y;
    return camera_y;
}

/* camera_SavePosition_803011A(r5 = camera) -> r1 */
Next camera_SavePosition_803011A(void) {
    R1 = camera_save_position_camera_SavePosition_803011A(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── nullsub_7 ── */
/* nullsub_7 (0x08030124): a no-op stub. The original is just `mov pc, lr`,
 * so it does nothing and returns to its caller. */
void nullsub_7_body(void) {
}

/* nullsub_7: no inputs, no outputs, no flags. */
Next nullsub_7(void) {
    nullsub_7_body();
    RETURN_TO_CALLER();
}

/* ── camera_LoadPositionFromSource_8030126 ── */
/* Copy the camera position (X, Y, Z words) from the struct that
 * camera->PositionSrcPtr points to into the camera's own fields.
 * The source pointer is read once, before any field is written, as the
 * original does. */
void camera_load_position_from_source(Camera *camera) {

    Rec_camera_load_position_from_source_source *source = camera->PositionSrc;

    camera->X = source->unk_00;
    camera->Y = source->unk_04;
    camera->Z = source->unk_08;
}

/* camera_LoadPositionFromSource_8030126(r5 = camera) -> no results.
 * r2 and r7 are scratch and are not preserved. */
Next camera_LoadPositionFromSource_8030126(void) {
    camera_load_position_from_source(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_applyDeltaToRenderInfoScroll_8030136 ── */
/* Shift the BG scroll by how far the camera moved since the last frame.
 * camera: the camera struct. The render info is the one the battle toolkit points to. */
void camera_apply_delta_to_render_info_scroll(Camera *camera) {
    u32 delta_x = camera->ScrollX - camera->SavedScrollX;
    u32 delta_y = camera->CameraYInt - camera->SavedCameraYInt;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Add the camera movement to the current background scroll (16-bit wrap). */
    u16 scroll_x = render_info->BG1ScrollX + delta_x;
    u16 scroll_y = render_info->BG1ScrollY + delta_y;

    /* Write the new scroll to the primary and alternate background registers. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollY = scroll_y;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BGScrollY2 = scroll_y;
}

/* camera_applyDeltaToRenderInfoScroll_8030136: 08030136-08030158 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: -
 *   clobbers: nz c v r0 r1 r2 r4 r6 r7 */
Next camera_applyDeltaToRenderInfoScroll_8030136(void) {
    camera_apply_delta_to_render_info_scroll(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_applyScrollToBgLayers_8030158 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipSelectCheck check_chip_select_offsets(void);
/* generated wrapper: camera_shouldApplyBgScrollToBothLayerPairs_80269E2 calls its typed function check_chip_select_offsets directly (C values, no guest registers) */
static inline u32 call_camera_shouldApplyBgScrollToBothLayerPairs_80269E2(void) {
    return check_chip_select_offsets().allowed;
}

/* Scroll the BG layers by how far the camera moved since the last frame.
 * The BG1 pair always follows the camera. The BG2/BG3 pair follows only
 * when the camera helper says it should. */
void camera_applyScrollToBgLayers(Camera *camera) {
    u16 deltaX = camera->ScrollX - camera->SavedScrollX;
    u16 deltaY = camera->CameraYInt - camera->SavedCameraYInt;

    /* BG1 pair always follows the camera. */
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollXAlt += deltaX;
    renderInfo->BGScrollY2 += deltaY;

    /* BG2/BG3 pair follows only when the helper returns zero. */
    if (call_camera_shouldApplyBgScrollToBothLayerPairs_80269E2() != 0) {
        return;
    }

    renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG2ScrollX += deltaX;
    renderInfo->BG3ScrollY += deltaY;
}

/* camera_applyScrollToBgLayers_8030158: the camera object is the first argument,
 * the toolkit is the global eToolkit. The camera argument is unchanged on return. */
Next camera_applyScrollToBgLayers_8030158(void) {
    camera_applyScrollToBgLayers(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_applyScrollDeltaToBgScroll ── */

/* Adds the camera's scroll movement since the last frame to the BG scroll registers of the render
 * info. */
void apply_scroll_delta_to_bg_scroll(Rec_apply_scroll_delta_to_bg_scroll_camera *camera) {
    u32 delta_x = camera->ScrollX - (u32)camera->SavedScrollX;
    u32 delta_y = camera->CameraYInt - camera->SavedCameraYInt;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    u32 bg_scroll_x = render_info->BG1ScrollX + delta_x;
    u32 bg_scroll_y_before = render_info->BG1ScrollY;
    u32 bg_scroll_y = bg_scroll_y_before + delta_y;

    render_info->BG1ScrollX = bg_scroll_x;
    render_info->BG1ScrollY = bg_scroll_y;
}

/* camera_applyScrollDeltaToBgScroll: inputs r5 (camera), outputs c v */
Next camera_applyScrollDeltaToBgScroll(void) {
    apply_scroll_delta_to_bg_scroll(G(Rec_apply_scroll_delta_to_bg_scroll_camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_writeUnk03_14_80301b2 ── */
/* Point the camera at a new shake effect and position source. Returns the
 * camera object so the caller can keep using it. */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr) {
    Camera *camera = eToolkit.CameraPtr;
    camera->PositionUpdateMode = shakeEffectIndex;
    camera->PositionSrcPtr = positionSrcPtr;
    return camera;
}

/* Adapter: shake effect index, position source pointer and the camera object's
 * address are passed through the registers. */
Next camera_writeUnk03_14_80301b2(void) {
    R2 = (u32)set_camera_shake_and_source((u8)R0, R1);
    RETURN_TO_CALLER();
}

/* ── camera_targetPlayer ── */
/* Point the camera at the overworld player: set the camera's follow flag and
 * store the player's position block as its target.
 * Returns the camera pointer. */
u32 camera_follow_player(void) {
    Camera *camera = eToolkit.CameraPtr;
    camera->PositionUpdateMode = 1;

    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    camera->PositionSrcPtr = (uintptr_t)&player->X;

    return (uintptr_t)camera;
}

/* camera_targetPlayer(r10 = toolkit, lr) -> r2 = camera pointer */
Next camera_targetPlayer(void) {
    R2 = camera_follow_player();
    RETURN_TO_CALLER();
}

/* ── GetCameraXYZ ── */
/* Read the current camera position (X/Y/Z) from the toolkit's active camera object.
 * The toolkit is the global eToolkit; its CameraPtr is the active camera. */
void get_camera_xyz(u32 *out_x, u32 *out_y, u32 *out_z) {
    Camera *camera = eToolkit.CameraPtr;
    *out_x = camera->X;
    *out_y = camera->Y;
    *out_z = camera->Z;
}

/* GetCameraXYZ(inputs: lr; outputs: r0 r1 r2; clobbers: r3) */
Next GetCameraXYZ(void) {
    u32 x, y, z;
    get_camera_xyz(&x, &y, &z);
    R0 = x;
    R1 = y;
    R2 = z;
    RETURN_TO_CALLER();
}

/* ── SetCameraXYZ ── */
/* Store a new X/Y/Z camera position into the camera object that the
 * active toolkit points to. Returns the camera object pointer. */
u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z) {
    Camera *camera = eToolkit.CameraPtr;

    camera->X = camera_x;
    camera->Y = camera_y;
    camera->Z = camera_z;
    return (uintptr_t)camera;
}

/* SetCameraXYZ: x, y, z in; the camera object pointer is returned in the output. */
Next SetCameraXYZ(void) {
    set_camera_xyz(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── camera_doShakeEffect_80301e8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_isInFrontOfCamera(void);
/* generated wrapper: camera_isObjectInFrontOfCamera_80269D0 calls its typed function object_isInFrontOfCamera directly (C values, no guest registers) */
static inline u32 call_camera_isObjectInFrontOfCamera_80269D0(void) {
    return object_isInFrontOfCamera();
}

CurSubsystemResult check_cur_subsystem_in_use(void);
/* generated wrapper: IsCurSubsystemInUse calls its typed function check_cur_subsystem_in_use directly (C values, no guest registers) */
static inline bool call_IsCurSubsystemInUse(void) {
    CurSubsystemResult result = check_cur_subsystem_in_use();
    return result.is_in_use == 0;
}

PauseFlagCheckResult battle_pause_flag_check(void);
/* generated wrapper: battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 calls its typed function battle_pause_flag_check directly (C values, no guest registers) */
static inline u32 call_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    return battle_pause_flag_check().blocked;
}

RngStepResult advance_secondary_rng_GetRNGSecondary(void);
/* generated wrapper: GetRNGSecondary calls its typed function advance_secondary_rng_GetRNGSecondary directly (C values, no guest registers) */
static inline u32 call_GetRNGSecondary(void) {
    return advance_secondary_rng_GetRNGSecondary().new_seed;
}

/* Camera shake: table of 8-byte entries (random mask, bias), indexed by magnitude or shake index.
 * The adapter passes its address in; the typed code indexes it. */
#define SHAKE_TABLE A_byte_8030284

/* Random offset for one axis: (rng & mask) << 16, minus the entry's bias. */
static u32 random_shake_offset(Rec_random_shake_offset_entry *entry) {
    u32 random = call_GetRNGSecondary();
    u32 masked = (random & entry->unk_00) << 16;
    return masked - entry->unk_04;
}

/* Apply one frame of shake using the given table entry. */
static u32 shake_camera_frame(Rec_camera_doShakeEffect_cam *cam, Rec_random_shake_offset_entry *entry) {
    u32 offset_x = random_shake_offset(entry);
    cam->nextX_3c = cam->X + offset_x;
    cam->ShakeOffsetX = 0;

    /* eCamera byte at 0x4C: when nonzero, the X shake offset is mirrored
     * (the header has no named field there yet, so it is read from the padding). */
    u32 mirror = eCamera.pad_4C[0];
    if (mirror != 0) {
        cam->ShakeOffsetX = (0 - offset_x) << 1;
    }

    u32 offset_y = random_shake_offset(entry);
    cam->nextY_40 = cam->Y + offset_y;
    cam->nextZ_44 = cam->Z;
    return mirror;
}

/* The duration counter is used while an object is in front of the camera,
 * or while the subsystem is busy, or while time is stopped/paused. */
static bool use_duration_shake(void) {
    if (call_camera_isObjectInFrontOfCamera_80269D0() != 0) {
        return true;
    }
    if (call_IsCurSubsystemInUse()) {
        return true;
    }
    return call_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4() != 0;
}

/* Advance the camera shake by one frame and set the next camera position. */
u32 camera_doShakeEffect(Rec_camera_doShakeEffect_cam *cam, Rec_random_shake_offset_entry *shake_table,
                         u32 value_if_idle) {
    if (use_duration_shake()) {
        u16 duration = cam->ShakeDuration;
        if (duration != 0) {
            u32 magnitude = cam->ShakeMagnitude;
            cam->ShakeDuration = duration - 1;
            return shake_camera_frame(cam, &shake_table[magnitude]);
        }
    }

    u16 frames = cam->ShakeFrames;
    if (frames == 0) {
        /* Shake finished: reset magnitude and snap to the base position. */
        cam->ShakeMagnitude = 0;
        cam->nextX_3c = cam->X;
        cam->nextY_40 = cam->Y;
        cam->nextZ_44 = cam->Z;
        cam->ShakeOffsetX = 0;
        return value_if_idle;
    }

    u32 index = cam->ShakeIndex;
    cam->ShakeFrames = frames - 1;
    return shake_camera_frame(cam, &shake_table[index]);
}

Next camera_doShakeEffect_80301e8(void) {
    camera_doShakeEffect(G(Rec_camera_doShakeEffect_cam, R5), G(Rec_random_shake_offset_entry, SHAKE_TABLE), R4);
    RETURN_TO_CALLER();
}

/* ── camera_initShakeEffect_80302a8 ── */
/* Start a camera shake: the camera is reached through the toolkit.
 * Stores the shake magnitude and duration into the camera struct.
 * Returns the camera's address. */
u32 camera_initShakeEffect(u16 magnitude, u16 duration) {
    Camera *camera = eToolkit.CameraPtr;
    camera->ShakeMagnitude = magnitude;
    camera->ShakeDuration = duration;
    return (uintptr_t)camera;
}

/* camera_initShakeEffect_80302a8(r0 = magnitude, r1 = duration) -> r2 */
Next camera_initShakeEffect_80302a8(void) {
    R2 = camera_initShakeEffect((u16)R0, (u16)R1);
    RETURN_TO_CALLER();
}

/* ── cameraSetShake ── */
/* cameraSetShake: store the shake index and frame count in the camera object.
 * Returns the camera pointer, which the original leaves in r2. */
u32 camera_set_shake(u32 shake_index, u32 shake_frames) {
    Camera *camera = eToolkit.CameraPtr;
    camera->ShakeIndex = shake_index;
    camera->ShakeFrames = shake_frames;
    return (uintptr_t)camera;
}

/* cameraSetShake(shake index, shake frames) -> camera pointer */
Next cameraSetShake(void) {
    R2 = camera_set_shake(R0, R1);
    RETURN_TO_CALLER();
}

/* ── camera_raiseYWithLimit ── */
/* camera_raiseYWithLimit: 080302C0-080302D0 THUMB, bn6f asm03_0.s:22561
 * Stores newY (and companion) into the camera only when newY is not below
 * the camera's current Y limit (signed compare). Returns the camera pointer
 * and the limit value that was read, which the original leaves in r2 and r3.
 */

CameraRaiseResult camera_raiseYWithLimit_core(u32 candidateY, u32 companionValue) {
    CameraRaiseResult result;
    Camera *cameraPtr = eToolkit.CameraPtr;
    /* The summary calls the 0xE slot the camera's Y limit; the field name is the struct's name at that offset */
    u16 currentLimitY = cameraPtr->ShakeMagnitude;

    result.cameraPtr = (uintptr_t)cameraPtr;
    result.previousLimitY = currentLimitY;

    /* Only raise the limit when the new value is not below the current one */
    if ((s32)candidateY >= currentLimitY) {
        /* Y limit, and the companion value written alongside it */
        cameraPtr->ShakeMagnitude = candidateY;
        cameraPtr->ShakeDuration = companionValue;
    }
    return result;
}

/* camera_raiseYWithLimit(r0 = newY, r1 = companion) -> r2, r3 */
Next camera_raiseYWithLimit(void) {
    CameraRaiseResult result = camera_raiseYWithLimit_core(R0, R1);
    R2 = result.cameraPtr;
    R3 = result.previousLimitY;
    RETURN_TO_CALLER();
}

/* ── camera_callModeHandler ── */
ScrollCopyResult copy_scroll_to_render_layers(void);
SnapScrollResult snap_scroll_to_camera(void);
ScrollClearResult clear_scroll_offsets(void);
BgScrollSyncResult sync_camera_bg_scroll(void);
void do_nothing_nullsub_60(void);

/* Camera modes are byte offsets into the game's handler table. */
enum {
    CAMERA_MODE_COPY_TO_LAYERS = 0x0,
    CAMERA_MODE_SNAP_SCROLL = 0x4,
    CAMERA_MODE_CLEAR_SCROLL = 0x8,
    CAMERA_MODE_SYNC_BG_SCROLL = 0xC,
    CAMERA_MODE_IDLE = 0x10
};

/* Run the per-frame update for the camera's current mode.
 * The result has the layout of the background sync's result: render info pointer (not used by
 * callers), then the scroll mask and camera address that the mode's handler leaves behind. */
BgScrollSyncResult camera_runModeHandler(const Camera *camera, u32 camera_addr, u32 scroll_mask) {
    BgScrollSyncResult result = {0, scroll_mask, camera_addr};

    switch (camera->Mode) {
    case CAMERA_MODE_COPY_TO_LAYERS: {
        ScrollCopyResult copied = copy_scroll_to_render_layers();
        result = (BgScrollSyncResult){0, copied.mask, (uintptr_t)copied.camera};
        break;
    }
    case CAMERA_MODE_SNAP_SCROLL: {
        SnapScrollResult snapped = snap_scroll_to_camera();
        result = (BgScrollSyncResult){0, snapped.mask, (uintptr_t)snapped.camera};
        break;
    }
    case CAMERA_MODE_CLEAR_SCROLL: {
        ScrollClearResult cleared = clear_scroll_offsets();
        result = (BgScrollSyncResult){0, cleared.mask, (uintptr_t)cleared.camera};
        break;
    }
    case CAMERA_MODE_SYNC_BG_SCROLL:
        result = sync_camera_bg_scroll();
        break;
    case CAMERA_MODE_IDLE:
        do_nothing_nullsub_60();
        break;
    default:
        /* Past the end of the handler table: not a valid camera mode. */
        break;
    }

    return result;
}

Next camera_callModeHandler(void) {
    BgScrollSyncResult result = camera_runModeHandler(G(Camera, R5), R5, R4);
    R4 = result.r4;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── camera_CopyScrollToRenderLayers_80302F8 ── */
/* Mask for the 8-bit scroll offsets the render layers take. */
#define SCROLL_OFFSET_MASK 0xFF

/* Result of copying scroll: the camera and the scroll mask. */

/* Copy the camera's scroll position into the render info block.
 * Each scroll value is truncated to 8 bits and written to the
 * X and Y scroll registers of the background layers. */
ScrollCopyResult copy_scroll_to_render_layers(void) {
    ScrollCopyResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_OFFSET_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_OFFSET_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* X scroll goes to the three horizontal background offsets. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;

    /* Y scroll goes to the three vertical background offsets. */
    render_info->BG1ScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;
    render_info->BG3ScrollY = scroll_y;

    result.camera = camera;
    result.mask = SCROLL_OFFSET_MASK;
    return result;
}

/* camera_CopyScrollToRenderLayers_80302F8() -> r4 = mask, r5 = camera */
Next camera_CopyScrollToRenderLayers_80302F8(void) {
    ScrollCopyResult result = copy_scroll_to_render_layers();
    R5 = (u32)result.camera;
    R4 = result.mask;
    RETURN_TO_CALLER();
}

/* ── renderInfo_SnapScrollToCamera_8030316 ── */
/* renderInfo_SnapScrollToCamera_8030316: 08030316-08030336 THUMB
 * Copies the camera's scroll position into the BG scroll registers, masked to 8 bits,
 * and zeroes BG2 X and BG3 Y.
 * Returns the mask in r4 and the camera pointer in r5. */

#define SCROLL_MASK 0xFF

/* Snap the render-info background scroll to the camera's scroll position,
 * then reset BG2 X and BG3 Y to zero. */
SnapScrollResult snap_scroll_to_camera(void) {
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Snap the background scroll to the camera, both X copies and both Y copies. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG1ScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;

    /* BG2 X and BG3 Y are reset to zero. */
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    return (SnapScrollResult){SCROLL_MASK, camera};
}

/* renderInfo_SnapScrollToCamera_8030316() -> r4 = mask, r5 = camera */
Next renderInfo_SnapScrollToCamera_8030316(void) {
    SnapScrollResult result = snap_scroll_to_camera();
    R4 = result.mask;
    R5 = (u32)(uintptr_t)result.camera;
    RETURN_TO_CALLER();
}

/* ── render_ClearScrollOffsets_8030336 ── */
/* 8-bit mask applied to the camera scroll values. */
enum { SCROLL_LOW_BYTE_MASK = 0xFF };

/* Result of clearing scroll offsets: the camera and the 8-bit scroll mask. */

/* Copy the low 8 bits of the camera scroll into the render info, then zero the
 * fields that the render info also keeps separately. The write order matches the
 * original, so the later zero writes win where the fields overlap. */
ScrollClearResult clear_scroll_offsets(void) {
    ScrollClearResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_LOW_BYTE_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_LOW_BYTE_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Mirror the camera's low byte into the horizontal and vertical scroll fields. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;
    render_info->BG1ScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;
    render_info->BG3ScrollY = scroll_y;

    /* Then zero the main offsets; these overwrite some of the values written above. */
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    result.camera = camera;
    result.mask = SCROLL_LOW_BYTE_MASK;
    return result;
}

/* render_ClearScrollOffsets_8030336() -> r4 = 0xFF, r5 = camera pointer */
Next render_ClearScrollOffsets_8030336(void) {
    ScrollClearResult result = clear_scroll_offsets();
    R4 = result.mask;
    R5 = (u32)(uintptr_t)result.camera;
    RETURN_TO_CALLER();
}

/* ── camera_syncBgScroll ── */
/* Mask for the BG scroll registers: the 9-bit scroll range of the BG layer. */
#define BG_SCROLL_MASK 0x1FF

enum {
    /* The BG layer's vertical scroll is this many pixels less than the camera's integer Y. */
    BG_SCROLL_Y_LIFT_PIXELS = 8
};

/* Results of camera_syncBgScroll that the adapter must hand back. */

/* Copy the camera scroll into the BG scroll offsets of the render info.
 * X is stored masked; Y is offset up by 8 pixels, then masked. */
BgScrollSyncResult sync_camera_bg_scroll(void) {
    Camera *camera = eToolkit.CameraPtr;
    u32 scroll_x = camera->ScrollX;
    u32 camera_y = camera->CameraYInt;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 mask = BG_SCROLL_MASK;

    render_info->BG1ScrollX = scroll_x & mask;

    u32 bg_y = (camera_y - BG_SCROLL_Y_LIFT_PIXELS) & mask;
    render_info->BG1ScrollY = bg_y;

    BgScrollSyncResult result = {(uintptr_t)render_info, mask, (uintptr_t)camera};
    return result;
}

/* camera_syncBgScroll: 0803035E-0803037A THUMB, bn6f asm03_0.s:23116 inputs: r10 lr; clobbers: r1 r7 */
Next camera_syncBgScroll(void) {
    BgScrollSyncResult res = sync_camera_bg_scroll();
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── nullsub_60 ── */
/* Empty stub: does nothing. */
void do_nothing_nullsub_60(void) {
}

/* nullsub_60() */
Next nullsub_60(void) {
    do_nothing_nullsub_60();
    RETURN_TO_CALLER();
}

/* ── initMapTilesState_803037c ── */
/* Tables used to look up a map's data, split by world:
 *  - descriptor tables: [map_group][map_number] -> MapBGDescriptor
 *  - callback tables:   [map_group][map_number] -> 3 function pointers   */

/* Set up eMapTilesState200be70 for the given map: resolve the map's BG
 * descriptor (from the real-world or internet table, depending on the map
 * group) and its three per-map callbacks, then record the tilemap's width and
 * height, the palette and tileset pointers, and the address of the buffer the
 * tilemap will be decompressed into. */
void init_map_tiles_state(u32 map_group, u32 map_number) {
    Rec_init_map_tiles_state_descriptor *const *descriptor_table;
    const MapCallbacks *const *callback_table;

    if (map_group < INTERNET_MAP_GROUP_START) {
        /* Real-world maps: both tables are always present. */
        descriptor_table = realWorldMapBgDescriptors_80329A8;
        callback_table = realWorldMapCallbackTable;
    } else {
        /* Internet maps use their own table set, indexed from 0. */
        descriptor_table = internetMapBgDescriptors_80329C4;
        callback_table = internetMapCallbackTable;
        map_group -= INTERNET_MAP_GROUP_START;
    }

    Rec_init_map_tiles_state_descriptor *descriptor = &descriptor_table[map_group][map_number];
    eMapTilesState200be70.MapBGDescriptorPtr = (uintptr_t)descriptor;

    /* Copy the map's three callbacks into the state, in order. */
    const MapCallbacks *callbacks = &callback_table[map_group][map_number];
    eMapTilesState200be70.PutTileCallback = callbacks->PutTile;
    eMapTilesState200be70.MapLoadCallback = callbacks->MapLoad;
    eMapTilesState200be70.RedrawWindowCallback = callbacks->RedrawWindow;

    Rec_init_map_tiles_state_tilemap *tilemap = descriptor->unk_08;

    eMapTilesState200be70.MapWidth = tilemap->unk_00;
    eMapTilesState200be70.MapHeight = tilemap->unk_01;
    eMapTilesState200be70.PalettePtr = descriptor->unk_04;
    eMapTilesState200be70.TilesetPtr = descriptor->unk_00;
    eMapTilesState200be70.TilemapPtr = (TilemapHeader *)eDecompBuffer2013A00;
}

/* initMapTilesState_803037c(r0 = map_group, r1 = map_number) -> ()
 * r4-r9/r12 are saved and restored by the original, so they end unchanged. */
Next initMapTilesState_803037c(void) {
    init_map_tiles_state(R0, R1);
    RETURN_TO_CALLER();
}

/* ── mapTiles_ResetDimensionsToDefault_80303E8 ── */
/* mapTiles_ResetDimensionsToDefault_80303E8: sets the map width and height
 * in the MapTiles state to the default size of 0x20 tiles. */
#define DEFAULT_MAP_DIMENSION 0x20

void map_tiles_reset_dimensions_to_default(void) {
    eMapTilesState200be70.MapWidth = DEFAULT_MAP_DIMENSION;
    eMapTilesState200be70.MapHeight = DEFAULT_MAP_DIMENSION;
}

/* mapTiles_ResetDimensionsToDefault_80303E8(lr) -> - */
Next mapTiles_ResetDimensionsToDefault_80303E8(void) {
    map_tiles_reset_dimensions_to_default();
    RETURN_TO_CALLER();
}

/* ── t3_setMapTilesSize64 ── */
/* Map tile grid side length in tiles: 64 (64x64 map). */
#define MAP_TILES_SIDE_64 0x40

/* Set the map's tile dimensions to 64x64. */
void set_map_tiles_size_64(void) {
    eMapTilesState200be70.MapWidth = MAP_TILES_SIDE_64;
    eMapTilesState200be70.MapHeight = MAP_TILES_SIDE_64;
}

Next t3_setMapTilesSize64(void) {
    set_map_tiles_size_64();
    RETURN_TO_CALLER();
}

/* ── sub_80303FC ── */
/* Projects a 16.16 world position (x at +0, y at +4, height term at +8) to a tile
 * of the current map. Returns 0 if that tile is inside the map, 1 if it is outside. */
u32 position_outside_map(Rec_position_outside_map_pos *pos) {
    u32 x = pos->unk_00;
    u32 y = pos->unk_04;
    u32 h = pos->unk_08;

    /* Isometric projection: tile column and row from the 16.16 position. */
    s32 col_world = (s32)(0u - x - y) >> 16;
    s32 col = (s32)(0u - col_world) >> 3;
    s32 row_world = (s32)(((s32)(x - y) >> 1) + h) >> 16;
    s32 row = (s32)(0u - row_world) >> 3;

    /* Shift the origin by half the map size (the map is centred on the origin). */
    s32 width = eMapTilesState200be70.MapWidth;
    s32 height = eMapTilesState200be70.MapHeight;
    col += width >> 1;
    row += height >> 1;

    if (col < 0 || col >= width) {
        return 1;
    }
    if (row < 0 || row >= height) {
        return 1;
    }
    return 0;
}

/* sub_80303FC(r0 = position pointer) -> r0 (0 = inside the map, 1 = outside), NZ from r0 */
Next sub_80303FC(void) {
    R0 = position_outside_map(G(Rec_position_outside_map_pos, R0));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── decompAndCopyMapTiles_8030472 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3;
} call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){R2, R3};
}

typedef struct {
    u32 r1, r2, r3;
} call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){R1, R2, R3};
}

typedef struct {
    u32 r2, r3;
} call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){R2, R3};
}

/* Decompresses and installs the current overworld map's graphics:
 *   1. copies the BG palette (0x1A0 bytes past its 4-byte header) to work RAM,
 *   2. LZ77-decompresses both BG tilesets into the scratch buffer and copies
 *      them to their VRAM offsets,
 *   3. copies the BG tilemap header, then decompresses the tile entries
 *      behind it into the same buffer,
 * and finally dispatches the map state's post-load callback. */

#define BG_VRAM_BASE     0x6000000u
#define BG_TILESET_COUNT 2
#define PALETTE_BYTES    (13u << 5) /* 0x1A0 */

/* register form: the callback is dispatched with `mov lr, pc; bx r0` and takes
 * its arguments from registers plain C cannot reach: the map state pointer in
 * r5, the tileset list base in r6, its end in r7, and the leftovers of the
 * last LZ77 SWI in r1-r3 (the original even passes the callback its own
 * address in r0). Right after it returns, the original pops r4-r7 and
 * r8/r9/r12; restoring guest registers around an opaque call cannot be
 * expressed in typed C, so the helper saves and restores them itself. */
static void run_map_load_callback(u32 callback, u32 state, u32 tileset_base, u32 tileset_end, u32 swi_r1, u32 swi_r2,
                                  u32 swi_r3) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = callback; /* the original branches to r0 holding its own address */
    R1 = swi_r1;
    R2 = swi_r2;
    R3 = swi_r3;
    R5 = state;
    R6 = tileset_base;
    R7 = tileset_end;
    GUEST_CALL_ADDR(callback);

    /* the original's pop {r4-r7} / pop {r1-r3} into r8/r9/r12 */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

void decomp_and_copy_map_tiles(void) {

    /* BG palette: skip the 4-byte header, copy 0x1A0 bytes to work RAM. */
    u32 palette_src = eMapTilesState200be70.PalettePtr + 4;
    call_CopyByEightWords(palette_src, A_palette_3001960, PALETTE_BYTES);

    /* Two BG tilesets (BG1, BG2): LZ77-decompress each into the scratch
     * buffer, then copy the uncompressed data to its VRAM offset. */
    u32 tileset_base = eMapTilesState200be70.TilesetPtr;
    u32 tileset = tileset_base;
    for (u32 i = 0; i < BG_TILESET_COUNT; i++) {
        u32 comp_src = LD32(tileset + oMapBGTilesetHeader_CompressedDataOffset) + tileset_base;
        call_SWI_LZ77UnCompReadNormalWrite8bit(comp_src, A_eDecompBuffer2013A00);

        u32 vram_dest = LD32(tileset + oMapBGTilesetHeader_VRAMOffset) + BG_VRAM_BASE;
        u32 copy_bytes = LD32(tileset + oMapBGTilesetHeader_WordCount) << 2;
        call_CopyByEightWords(A_eDecompBuffer2013A00, vram_dest, copy_bytes);

        tileset += oMapBGTilesetHeader_Size;
    }

    /* BG tilemap: copy the plain header with CopyWords, then LZ77-decompress
     * the tile entries following it into the buffer behind that header. */
    Rec_decomp_and_copy_map_tiles_bg_desc *bg_desc =
        G(Rec_decomp_and_copy_map_tiles_bg_desc, eMapTilesState200be70.MapBGDescriptorPtr);
    u32 tilemap = bg_desc->unk_08;
    call_CopyWords(tilemap, A_eDecompBuffer2013A00, oMapBGTilemapHeader_Size);
    call_SWI_LZ77UnCompReadNormalWrite8bit_result decomp = call_SWI_LZ77UnCompReadNormalWrite8bit(
        tilemap + oMapBGTilemapHeader_Size, A_eDecompBuffer2013A00 + oMapBGTilemapHeader_Size);

    /* Hand control to the map's post-load callback. */
    run_map_load_callback(eMapTilesState200be70.MapLoadCallback, A_eMapTilesState200be70, tileset_base, tileset,
                          decomp.r1, decomp.r2, decomp.r3);
}

Next decompAndCopyMapTiles_8030472(void) {
    decomp_and_copy_map_tiles();
    RETURN_TO_CALLER();
}

/* ── LoadBGAnimData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
typedef struct {
    u32 value;
    bool c;
    bool v;
} call_QueueEightWordAlignedGFXTransfer_result;
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest,
                                                                                                 u32 size) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer result = queue_eight_word_transfer(src, dest, size);
    return (call_QueueEightWordAlignedGFXTransfer_result){
        result.count_address_or_queue_word, (u32)result.flag_a + (u32)result.flag_b < (u32)result.flag_a,
        ((~((u32)result.flag_a ^ (u32)result.flag_b) &
          ((u32)result.flag_a ^ ((u32)result.flag_a + (u32)result.flag_b))) >>
         31) != 0};
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
typedef struct {
    u32 src;
    u32 dest;
    u32 size;
    bool z;
    bool n;
    bool c;
} call_CopyByEightWords_result_LoadBGAnimData;
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline call_CopyByEightWords_result_LoadBGAnimData call_CopyByEightWords_LoadBGAnimData(u32 src, u32 dest,
                                                                                               u32 size) {
    CopyByEightWordsResult result = copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
    return (call_CopyByEightWords_result_LoadBGAnimData){
        result.src, result.dest, result.size, result.num_words == 0, (s32)result.num_words < 0, result.carry != 0};
}

#define SIGN_BIT_LoadBGAnimData 0x80000000u
#define ALL_BITS                0xFFFFFFFFu
#define LARGEST_POSITIVE        0x7FFFFFFFu

enum { PALETTE_HEADER_SIZE = 4, TILEMAP_LZ77_OFFSET = 0xC };

/* Final values and flags of LoadBGAnimData. */

/* Pick addition operands that leave exactly this carry and overflow. */
static void set_carry_overflow(BGAnimLoadResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->cv_lhs = SIGN_BIT_LoadBGAnimData;
        result->cv_rhs = SIGN_BIT_LoadBGAnimData;
    } else if (carry) {
        result->cv_lhs = ALL_BITS;
        result->cv_rhs = 1;
    } else if (overflow) {
        result->cv_lhs = LARGEST_POSITIVE;
        result->cv_rhs = 1;
    } else {
        result->cv_lhs = 0;
        result->cv_rhs = 0;
    }
}

/* Load one background animation frame: queue its palette, then decompress its
 * tile graphics and tilemap and copy them into place. Both parts are optional.
 * The three incoming values are returned unchanged if there is nothing to load.
 * The result starts with source, destination, size and last value, in that order. */
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 incoming_dest,
                                                  u32 incoming_size, u32 incoming_height) {
    bool carry = false;
    bool overflow = false;

    u32 source = anim->PaletteSrc;
    u32 dest = incoming_dest;
    u32 size = incoming_size;
    u32 last_value = incoming_height;

    if (source != 0) {
        source += PALETTE_HEADER_SIZE;
        dest = anim->PaletteDest;
        size = anim->PaletteSize;
        call_QueueEightWordAlignedGFXTransfer_result queued = call_QueueEightWordAlignedGFXTransfer(source, dest, size);
        last_value = queued.value;
        carry = queued.c;
        overflow = queued.v;
    }

    Rec_load_bg_anim_data_gfx *gfx = anim->GFXSrc;
    if (gfx == 0) {
        BGAnimLoadResult unchanged = {source, dest, size, last_value};
        set_carry_overflow(&unchanged, carry, overflow);
        unchanged.nz_value = 0;
        return unchanged;
    }

    /* Tile graphics: word 0 gives the size, word 1 the offset of the LZ77 data. */
    call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData((uintptr_t)gfx + gfx->unk_04, A_eDecompressionBuf2034A00);
    u32 gfx_dest = anim->GFXDest;
    u32 gfx_size = gfx->unk_00 << 2;
    call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, gfx_dest, gfx_size);

    /* Tilemap: width and height bytes, followed further on by the LZ77 data. */
    call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData((uintptr_t)anim->TilemapSrc + TILEMAP_LZ77_OFFSET,
                                                          A_eDecompressionBuf2034A00);
    u32 dest_offset = anim->TilemapDestOffset;
    u32 tilemap_base = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr;
    u32 tilemap_dest = dest_offset + tilemap_base;
    Rec_load_bg_anim_data_tilemap *tilemap = anim->TilemapSrc;
    u32 width = tilemap->unk_00;
    u32 height = tilemap->unk_01;
    call_CopyByEightWords_result_LoadBGAnimData copied =
        call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, tilemap_dest, (width * height) << 1);

    /* the copy preserves the last value, so the height is left there */
    BGAnimLoadResult loaded = {copied.src, copied.dest, copied.size, height};
    /* Overflow is left over from the addition that formed the tilemap address. */
    overflow = ((~(dest_offset ^ tilemap_base) & (dest_offset ^ tilemap_dest)) >> 31) != 0;
    set_carry_overflow(&loaded, copied.c, overflow);
    loaded.nz_value = copied.z ? 0 : (copied.n ? SIGN_BIT_LoadBGAnimData : 1);
    return loaded;
}

/* LoadBGAnimData(r0 = BGAnimData pointer, r10 = toolkit) */
Next LoadBGAnimData(void) {
    BGAnimLoadResult result = load_bg_anim_data_LoadBGAnimData(G(Rec_load_bg_anim_data_anim, R0), R1, R2, R3);
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── bg_decompressAndQueueTiles ── */
/*
 * bg_decompressAndQueueTiles: Given a BG tileset descriptor, optionally queues a raw GFX block (from
 * descriptor+0x14→descriptor+0x18, size descriptor+0x18), then LZ77-decompresses the sub-struct at +0x8 (+0xC
 * src) into eDecompressionBuf2034A00, and queues width*height*2 bytes from there into
 * iBGTileIdBlocks+descriptor+0xC.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08030540-08030580 THUMB, bn6f asm03_0.s:23442). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is bg_decompressAndQueueTiles_typed) */
static Next L_bg_decompressAndQueueTiles(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz,
        c = cpu.c, v = cpu.v;
    /* 08030540: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08030542: mov r5, r0 */
    r5 = r0;
    /* 08030544: ldr r0, [r5,#0x10] */
    r0 = LD32(r5 + 0x10);
    /* 08030546: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08030554;
    }
    /* 08030548: beq loc_8030554 */
    /* 0803054A: add r0, #4 */
    r0 = r0 + 4;
    /* 0803054C: ldr r1, [r5,#0x14] */
    r1 = LD32(r5 + 0x14);
    /* 0803054E: ldr r2, [r5,#0x18] */
    r2 = LD32(r5 + 0x18);
    /* 08030550: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8030554 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x8030554);
        SYNC_CHECK(0x8030554, R4, R6, R7, R10);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8030554);
    }
L_08030554:;
    /* 08030554: ldr r0, [r5,#8] */
    r0 = LD32(r5 + 8);
    /* 08030556: ldr r1, off_8030578 // =eDecompressionBuf2034A00 */
    r1 = A_eDecompressionBuf2034A00;
    /* 08030558: add r0, #0xc */
    r0 = ADDS(r0, 0xC);
    nz = r0;
    /* 0803055A: bl SWI_LZ77UnCompReadNormalWrite8bit // (src: *const LZ77Compressed<T>, mut_dest: *mut T -> () */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x803055E | 1u;
        CALL_LEAF(SWI_LZ77UnCompReadNormalWrite8bit, 0x803055E);
        SYNC_CHECK(0x803055E, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x803055E);
    }
    /* 0803055E: ldr r0, off_8030578 // =eDecompressionBuf2034A00 */
    r0 = A_eDecompressionBuf2034A00;
    /* 08030560: ldr r1, [r5,#0xc] */
    r1 = LD32(r5 + 0xC);
    /* 08030562: mov r2, r10 */
    r2 = r10;
    /* 08030564: ldr r2, [r2,#oToolkit_iBGTileIdBlocks_Ptr] */
    r2 = LD32(r2 + oToolkit_iBGTileIdBlocks_Ptr);
    /* 08030566: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 08030568: ldr r3, [r5,#8] */
    r3 = LD32(r5 + 8);
    /* 0803056A: ldrb r2, [r3] */
    r2 = LD8(r3);
    /* 0803056C: ldrb r3, [r3,#1] */
    r3 = LD8(r3 + 1);
    /* 0803056E: mul r2, r3 */
    r2 = r2 * r3;
    /* 08030570: lsl r2, r2, #1 */
    r2 = (r2 << 1);
    /* 08030572: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8030576 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x8030576);
        SYNC_CHECK(0x8030576, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8030576);
    }
    /* 08030576: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
void bg_decompressAndQueueTiles_typed(u32 tileset_descriptor_struct) {
    R0 = tileset_descriptor_struct;
    u32 return_address = LR;
    run(L_bg_decompressAndQueueTiles);
    LR = return_address;
}

/*
 * bg_decompressAndQueueTiles(r0 = tileset_descriptor_struct) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next bg_decompressAndQueueTiles(void) {
    bg_decompressAndQueueTiles_typed(R0);
    return DONE;
}

/* ── getMapCellTileIds_80305E4 ── */

typedef struct {
    u32 first;              /* first layer's tile id */
    u32 second;             /* second layer's tile id */
    TilemapHeader *tilemap; /* tilemap the ids were read from */
    u32 row_offset;         /* byte offset of the cell's row within a layer */
    u32 row_bytes;          /* size of one row of a layer */
} CellTileIds;

/* Read one tile id from a tilemap layer (rows of u16 ids). */
static u32 layer_tile_id(const TilemapHeader *tilemap, u32 layer_offset, u32 x, u32 row_offset) {
    const u16 *ids = (const u16 *)((const u8 *)tilemap + layer_offset);
    return ids[x + row_offset / sizeof(u16)];
}

/* The tile ids of both layers at map cell (x, y).
 * A position off the map reads cell (0, 0) instead. */
static CellTileIds map_cell_tile_ids_at(const MapTilesState200be70 *map_state, s32 x, s32 y) {
    CellTileIds cell;
    const TilemapHeader *tilemap;

    if (x < 0 || x >= map_state->MapWidth || y < 0 || y >= map_state->MapHeight) {
        x = 0;
        y = 0;
    }

    cell.tilemap = map_state->TilemapPtr;
    cell.row_bytes = map_state->MapWidth * sizeof(u16);
    cell.row_offset = y * cell.row_bytes;

    tilemap = cell.tilemap;
    cell.second = layer_tile_id(tilemap, tilemap->SecondLayerOffset, x, cell.row_offset);
    cell.first = layer_tile_id(tilemap, tilemap->FirstLayerOffset, x, cell.row_offset);
    return cell;
}

/* getMapCellTileIds_80305E4(r0 = map x, r1 = map y, r5 = map tiles state)
 * -> r0 = first layer's tile id (also left in r2), r1 = second layer's tile id.
 * r3, r4, r6 and r7 are left as the original's two-layer loop leaves them. */
Next getMapCellTileIds_80305E4(void) {
    CellTileIds cell = map_cell_tile_ids_at(G(MapTilesState200be70, R5), (s32)R0, (s32)R1);
    R0 = R2 = cell.first, R1 = cell.second;
    R3 = (u32)(uintptr_t)cell.tilemap, R6 = cell.row_offset, R7 = cell.row_bytes;
    R4 = 0;              /* the layer loop's counter, run down */
    SET_FLAGS_CMP(0, 0); /* its last compare */
    RETURN_TO_CALLER();
}

/* ── setBGTileIdsBlocks1And2_8030628 ── */
enum { BG_TILE_ID_ROWS = 32, BG_TILE_ID_COLUMNS = 32, FIRST_WRITTEN_BLOCK = 1, LAST_WRITTEN_BLOCK = 2 };

/* One BG tile id block (a screen of tile ids), layout as this function uses it. */
typedef struct {
    u16 TileIds[BG_TILE_ID_ROWS][BG_TILE_ID_COLUMNS];
} BGTileIdBlock;

typedef struct {
    u32 endBlock;  /* block index after the last one written */
    u32 rowOffset; /* byte offset of the written row within a block */
} SetBGTileIdsResult;

/* Write the tile id at (col, row) of BG tile id blocks 1 and 2:
 * tileId1 goes to block 1 and tileId2 to block 2. */
static SetBGTileIdsResult set_bg_tile_ids_blocks_1_and_2(u32 tileId1, u32 tileId2, u32 col, u32 row) {
    u32 rowOffset = row << 6; /* 32 u16 entries per row */
    u32 block;

    for (block = FIRST_WRITTEN_BLOCK; block <= LAST_WRITTEN_BLOCK; block++) {

        BGTileIdBlock *blocks = ((BGTileIdBlock *)eToolkit.iBGTileIdBlocks_Ptr);

        blocks[block].TileIds[row][col] = block == FIRST_WRITTEN_BLOCK ? tileId1 : tileId2;
    }

    return (SetBGTileIdsResult){block, rowOffset};
}

/* setBGTileIdsBlocks1And2_8030628(r0 = tileId1, r1 = tileId2, r3 = col, r4 = row) -> r2, r6 */
Next setBGTileIdsBlocks1And2_8030628(void) {
    SetBGTileIdsResult r = set_bg_tile_ids_blocks_1_and_2(R0, R1, R3, R4);
    R2 = r.endBlock;
    R6 = r.rowOffset;
    RETURN_TO_CALLER();
}

/* ── bg_setTileIdInBlock2_8030646 ── */
/*
 * bg_setTileIdInBlock2_8030646: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08030646-0803065A
 * THUMB, bn6f asm03_0.s:23622). Contract: inputs r1 r3 r4 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8030646_typed) */
static Next L_bg_setTileIdInBlock2_8030646(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08030646: mov r2, #2 */
    r2 = 2;
    /* 08030648: mov r7, r10 */
    r7 = r10;
    /* 0803064A: ldr r7, [r7,#oToolkit_iBGTileIdBlocks_Ptr] */
    r7 = LD32(r7 + oToolkit_iBGTileIdBlocks_Ptr);
    /* 0803064C: lsl r6, r2, #0xb */
    r6 = (r2 << 11);
    /* 0803064E: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030650: lsl r6, r3, #1 */
    r6 = (r3 << 1);
    /* 08030652: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030654: lsl r6, r4, #6 */
    r6 = (r4 << 6);
    /* 08030656: strh r1, [r7,r6] */
    ST16(r7 + r6, r1);
    /* 08030658: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r3,
 * r4, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8030646_typed(u32 a1, u32 a3, u32 a4) {
    R1 = a1;
    R3 = a3;
    R4 = a4;
    u32 return_address = LR;
    run(L_bg_setTileIdInBlock2_8030646);
    LR = return_address;
}

/*
 * bg_setTileIdInBlock2_8030646(r1 = a1, r3 = a3, r4 = a4) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next bg_setTileIdInBlock2_8030646(void) {
    sub_8030646_typed(R1, R3, R4);
    return DONE;
}

/* ── chatbox_setBgTile ── */
/*
 * chatbox_setBgTile: Stores one halfword tile entry into row/column of BG tilemap block 1 in the toolkit's
 * iBGTileIdBlocks.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0803065A-0803066E
 * THUMB, bn6f asm03_0.s:23640). Contract: inputs r1 r3 r4 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is chatbox_setBgTile_typed) */
static Next L_chatbox_setBgTile(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 0803065A: mov r2, #1 */
    r2 = 1;
    /* 0803065C: mov r7, r10 */
    r7 = r10;
    /* 0803065E: ldr r7, [r7,#oToolkit_iBGTileIdBlocks_Ptr] */
    r7 = LD32(r7 + oToolkit_iBGTileIdBlocks_Ptr);
    /* 08030660: lsl r6, r2, #0xb */
    r6 = (r2 << 11);
    /* 08030662: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030664: lsl r6, r3, #1 */
    r6 = (r3 << 1);
    /* 08030666: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030668: lsl r6, r4, #6 */
    r6 = (r4 << 6);
    /* 0803066A: strh r1, [r7,r6] */
    ST16(r7 + r6, r1);
    /* 0803066C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r3,
 * r4, and LR is kept as GUEST_CALL keeps it
 */
static void chatbox_setBgTile_typed(u32 tile_id_halfword, u32 column_index, u32 row_index) {
    R1 = tile_id_halfword;
    R3 = column_index;
    R4 = row_index;
    u32 return_address = LR;
    run(L_chatbox_setBgTile);
    LR = return_address;
}

/*
 * chatbox_setBgTile(r1 = tile_id_halfword, r3 = column_index, r4 = row_index) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next chatbox_setBgTile(void) {
    chatbox_setBgTile_typed(R1, R3, R4);
    return DONE;
}

/* ── ow_redrawTilemapAtCamera ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3;
    bool c, v;
} call_redrawBGTileMapWholeWindow_803086C_result;
/* register form: generated wrapper: redrawBGTileMapWholeWindow_803086C has no typed C interface yet */
static inline call_redrawBGTileMapWholeWindow_803086C_result call_redrawBGTileMapWholeWindow_803086C(
    u32 r0, u32 r1, MapTilesState200be70 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(redrawBGTileMapWholeWindow_803086C);
    return (call_redrawBGTileMapWholeWindow_803086C_result){R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Redraw the overworld BG tilemap for the whole window, centered on the camera.
 * The camera's X/Y (signed 16-bit pixels at +4/+6) are converted to tile units. */
static void redraw_tilemap_at_camera(void) {
    Camera *camera = eToolkit.CameraPtr;
    s32 camera_x = (s16)camera->ScrollX;
    s32 camera_y = (s16)camera->CameraYInt;

    call_redrawBGTileMapWholeWindow_803086C(camera_x >> 3, camera_y >> 3, &eMapTilesState200be70);
}

/* register form: the original pushes r4-r7, r8, r9 and r12 and pops them after the
 * call, but the callee (and the wrapper, which loads r5) changes them. Restoring
 * them here keeps them as on entry. r1/r2/r3/c/v stay as the callee left them. */
void redraw_tilemap_at_camera_preserving(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    u32 saved_r12 = R12;

    redraw_tilemap_at_camera();

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* ow_redrawTilemapAtCamera(r10 = toolkit pointer) */
Next ow_redrawTilemapAtCamera(void) {
    redraw_tilemap_at_camera_preserving();
    RETURN_TO_CALLER();
}

/* ── redrawBGTileIdsWindowCellByCell_8030808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2;
} call_getMapCellTileIds_80305E4_result;
/* register form: generated wrapper: getMapCellTileIds_80305E4 has no typed C interface yet */
static inline call_getMapCellTileIds_80305E4_result call_getMapCellTileIds_80305E4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(getMapCellTileIds_80305E4);
    return (call_getMapCellTileIds_80305E4_result){R0, R2};
}

enum {
    WINDOW_TILES = 32,  /* the BG window is 32x32 cells */
    WINDOW_HALF_X = 15, /* cells from the camera cell to the window's left edge */
    WINDOW_HALF_Y = 10  /* cells from the camera cell to the window's top edge */
};

/* Hand one looked-up cell to the window's cell-drawing callback.
 * r0/r2 = tile ids, r3/r4 = position in the 32x32 BG map; r8/r9 carry the
 * unwrapped camera-relative cell, which is also left behind on return. */
static void draw_window_cell(u32 tile_ids0, u32 tile_ids1, u32 bg_x, u32 bg_y, u32 cell_x, u32 cell_y,
                             u32 callback) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = tile_ids0;
    R2 = tile_ids1;
    R3 = bg_x;
    R4 = bg_y;
    R6 = callback;
    R8 = cell_x;
    R9 = cell_y;
    GUEST_CALL_ADDR(callback);
}

/* Redraw every cell of the BG window around the camera.
 * Returns the camera's cell x, where each row starts. */
static u32 redraw_window_cells(u32 map_state) {
    u32 camera = LD32(A_eToolkit + oToolkit_CameraPtr);
    /* camera position in pixels is signed: the division by 8 keeps the sign */
    u32 camera_cell_x = (s32)LDS16(camera + 4) >> 3;
    u32 camera_cell_y = (s32)LDS16(camera + 6) >> 3;

    ST16(map_state + 4, camera_cell_x);
    ST16(map_state + 6, camera_cell_y);

    for (u32 row = 0; row < WINDOW_TILES; row++) {
        u32 cell_y = camera_cell_y + row;

        for (u32 column = 0; column < WINDOW_TILES; column++) {
            u32 cell_x = camera_cell_x + column;
            /* bytes 0 and 1 of the map state are the map's width and height in cells */
            u32 map_x = cell_x - WINDOW_HALF_X + (LD8(map_state) >> 1);
            u32 map_y = cell_y - WINDOW_HALF_Y + (LD8(map_state + 1) >> 1);
            call_getMapCellTileIds_80305E4_result tiles = call_getMapCellTileIds_80305E4(map_x, map_y, map_state);

            draw_window_cell(tiles.r0, tiles.r2, cell_x & (WINDOW_TILES - 1), cell_y & (WINDOW_TILES - 1), cell_x,
                             cell_y, LD32(map_state + 0x18));
        }
    }
    return camera_cell_x;
}

/* redrawBGTileIdsWindowCellByCell_8030808(r5 = map tiles state) */
Next redrawBGTileIdsWindowCellByCell_8030808(void) {
    R3 = redraw_window_cells(R5);
    R1 = WINDOW_TILES;
    SET_FLAGS_CMP(WINDOW_TILES, WINDOW_TILES);
    RETURN_TO_CALLER();
}

/* ── redrawBGTileMapWholeWindow_803086C ── */
void copy_layer_rows(u32 layer_data, u32 layer, u32 map_width, u32 map_height, u32 window_x, u32 window_y);

/* Start of the map's tilemap header, layout as this function uses it:
 * each layer's tilemap is stored as an offset from the header. */
typedef struct {
    u8 pad_00[4];
    u32 Layer1Offset;
    u32 Layer2Offset;
} TilemapLayerOffsets;

enum {
    MAP_LAYER_1 = 1,
    MAP_LAYER_2 = 2,
};

/* Redraw the whole visible window of both map layers, starting at the window origin. */
void redraw_whole_window(u32 window_x, u32 window_y, MapTilesState200be70 *map_state) {
    const TilemapLayerOffsets *header = (const TilemapLayerOffsets *)map_state->TilemapPtr;

    copy_layer_rows((uintptr_t)header + header->Layer1Offset, MAP_LAYER_1, map_state->MapWidth, map_state->MapHeight,
                    window_x, window_y);

    copy_layer_rows((uintptr_t)header + header->Layer2Offset, MAP_LAYER_2, map_state->MapWidth, map_state->MapHeight,
                    window_x, window_y);
}

/* redrawBGTileMapWholeWindow_803086C(r0 = window x, r1 = window y, r5 = map tiles state) */
Next redrawBGTileMapWholeWindow_803086C(void) {
    const u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    /* the window origin stays in r8/r9 on return */
    R8 = R0;
    R9 = R1;
    redraw_whole_window(R0, R1, G(MapTilesState200be70, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    /* the row copier ends on an equal compare */
    RETURN_TO_CALLER();
}

/* ── nullsub_61 ── */
/* nullsub_61 (080309FC): an empty stub. The original is just "mov pc, lr"
 * and does nothing else, so there is nothing to compute. */
static void nullsub_61_body(void) {
}

/* nullsub_61(lr) -> nothing. Returns straight to the caller. */
Next nullsub_61(void) {
    nullsub_61_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_62 ── */
/* nullsub_62 (0x080309FE): an empty placeholder routine. Callers invoke it
 * for its side effects, and there are none. Nothing to compute or write. */
static void nullsub_62_body(void) {
}

/* nullsub_62(r14 = return address): returns immediately, no registers changed. */
Next nullsub_62(void) {
    nullsub_62_body();
    RETURN_TO_CALLER();
}

/* ── EnterMap_RunMapGroupAsmFunction_8030A00 ── */
/* Calls a map-group handler through its code address, as the original does with
 * `mov lr, pc; bx r0`. r0 = handler address, r1 = jump table base. */
static void call_map_group_handler(u32 handler, u32 table_base) {
    /* register form: the handler's inputs are r0 (its address) and r1 (the table base) */
    R0 = handler;
    R1 = table_base;
    GUEST_CALL_ADDR(handler);
}

/* Picks the jump table for a map group and runs the handler stored at its entry.
 * Groups from UNKNOWN_MAP_GROUP_START up use the unknown-group table, groups from
 * INTERNET_MAP_GROUP_START up use the internet table, and the rest use the real-world table. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void run_map_group_function(u32 map_group, u32 entry_r5) {
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    const u32 *table_base;
    u32 index;
    u32 handler;

    if ((s32)map_group >= (s32)UNKNOWN_MAP_GROUP_START) {
        table_base = EnterMap_UnkMapGroupJumptable;
        index = map_group - UNKNOWN_MAP_GROUP_START;
    } else if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table_base = EnterMap_InternetMapGroupJumptable;
        index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        table_base = EnterMap_RealWorldMapGroupJumptable;
        index = map_group;
    }

    handler = table_base[index];
    call_map_group_handler(handler, (uintptr_t)table_base);
}

/* EnterMap_RunMapGroupAsmFunction_8030A00: r0 = map group.
 * Outputs (r5 r8 r9 r10 r11 r12) come from the handler it runs. */
Next EnterMap_RunMapGroupAsmFunction_8030A00(void) {
    run_map_group_function(R0, R5);
    RETURN_TO_CALLER();
}

/* ── LoadGFXAnimsForMapGroup ── */
/* Calls the map group's loader through a code address (register form).
 * r0 = shifted table index, r1 = map_number exactly as the caller passed it,
 * r2 = loader address. The loader's own results in r1, r2 and r4-r12 are left alone. */
/* register form: call through a code address (mov lr, pc; bx rN) */
static void call_map_group_loader(u32 loader_addr, u32 shifted_index, u32 map_number) {
    R0 = shifted_index;
    R1 = map_number;
    R2 = loader_addr;
    GUEST_CALL_ADDR(loader_addr);
}

/* Picks the jump table for map_group (unknown range, internet, or real world)
 * and runs that group's loader. Values are full 32-bit, with signed range checks
 * as in the original cmp/bge sequence. */
void load_gfx_anims_for_map_group_LoadGFXAnimsForMapGroup(u32 map_group, u32 map_number) {
    u32 table;
    u32 index;
    u32 shifted_index;

    if ((s32)map_group >= (s32)UNKNOWN_MAP_GROUP_START) {
        table = A_UnkMapGroupRangeLoadGFXAnimsJumptable;
        index = map_group - UNKNOWN_MAP_GROUP_START;
    } else if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table = A_InternetMapGroupLoadGFXAnimsJumptable;
        index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        table = A_RealWorldMapGroupLoadGFXAnimsJumptable;
        index = map_group;
    }

    shifted_index = index << 2;
    call_map_group_loader(LD32(table + shifted_index), shifted_index, map_number);
}

/* LoadGFXAnimsForMapGroup(r0 = map_group, r1 = map_number).
 * The loader clobbers LR, so the caller's return address is saved first and
 * restored before returning (the original's push {lr} / pop {pc}). */
Next LoadGFXAnimsForMapGroup(void) {
    u32 return_addr = LR;
    load_gfx_anims_for_map_group_LoadGFXAnimsForMapGroup(R0, R1);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── npc_freeAllObjectsThenSpawnObjectsFromList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 spawn_carry_first, spawn_carry_second, leftover_a, leftover_b, leftover_c, leftover_d, leftover_e, leftover_f,
        leftover_g;
} call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0, u32 r4, u32 r5,
                                                                                             u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){R3, R4, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 object, script_selector, spawn_carry_first, spawn_carry_second;
} call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result;
/* register form: generated wrapper: npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c has no typed C interface yet */
static inline call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result
call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c);
    return (call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result){R0, R1, R3, R4};
}

#define NPC_LIST_END 0xFF

/* Where the list walk ended: the list cursor, the NPC index (or the current
 * list pointer if nothing was done) and the last list entry read. */

/* Switch the overworld to a new NPC script list: free every NPC object, then
 * spawn one for each script in the 0xFF-terminated list. Does nothing if the
 * list is already the current one. The three free_context values are only
 * forwarded to the object freeing routine; entry_script is returned unchanged
 * when nothing is done. */
NpcListResult load_npc_list(const u32 *list, u32 entry_script, u32 free_context_a, u32 free_context_b,
                            u32 free_context_c) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 list_address = (uintptr_t)list;
    u32 current_list = game_state->Ptr_20;
    NpcListResult result;

    if (list_address == current_list) {
        result.cursor = list_address;
        result.index = current_list;
        result.script = entry_script;
        return result;
    }
    game_state->Ptr_20 = list_address;

    call_FreeAllObjectsOfSpecifiedTypes_result freed = call_FreeAllObjectsOfSpecifiedTypes(
        OVERWORLD_NPC_OBJECT_F, (uintptr_t)game_state, free_context_a, free_context_b, free_context_c);

    u32 carry_first = freed.spawn_carry_first;
    u32 carry_second = freed.spawn_carry_second;
    const u32 *entry = list;
    u32 index = 0;
    u32 script;
    while ((script = *entry) != NPC_LIST_END) {
        call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result spawned =
            call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(index, script, carry_first, carry_second);
        carry_first = spawned.spawn_carry_first;
        carry_second = spawned.spawn_carry_second;
        index = spawned.script_selector + 1;
        entry++;
    }

    result.cursor = (uintptr_t)entry;
    result.index = index;
    result.script = script;
    return result;
}

/* npc_freeAllObjectsThenSpawnObjectsFromList(r0 = NPC script list) */
Next npc_freeAllObjectsThenSpawnObjectsFromList(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    NpcListResult result = load_npc_list(G(u32, R0), R2, R5, R6, R7);
    R2 = result.script;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c ── */
OverworldNPCObject *spawn_overworld_npc(u32 index, u32 x, u32 y, u32 z, u32 movement);

/* The caller's values that are handed back unchanged after the spawn. */

/* Spawn an overworld NPC object with index 0, then record which NPC script it
 * runs and stash the animation script pointer in its UnkFlags_60 field (temp
 * storage, overwritten later by npc_init_809E590). Nothing is written if the
 * spawn failed. */
npc_spawn_caller_values spawn_npc_with_anim_script(u32 first_value, u32 which_script, u32 anim_script, u32 position,
                                                   u32 movement) {
    npc_spawn_caller_values caller_values = {first_value, which_script, anim_script};
    /* The script selector and script pointer fill the x and y arguments; the NPC script
     * overwrites the coordinates later. */
    OverworldNPCObject *npc = spawn_overworld_npc(0, which_script, anim_script, position, movement);

    if (npc != NULL) {
        npc->WhichNPCScript = which_script;
        npc->UnkFlags_60 = anim_script;
    }
    return caller_values;
}

/* sub_8030A8C(r1 = which script, r2 = animation script, r3, r4 passed through) */
Next npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(void) {
    u32 r0 = R0, r1 = R1, r2 = R2; /* the original pushes and pops them */
    spawn_npc_with_anim_script(r0, r1, r2, R3, R4);
    R0 = r0;
    R1 = r1;
    R2 = r2;
    RETURN_TO_CALLER();
}

/* ── decompressCoordEventData_8030aa4 ── */
/*
 * Coordinate-event record layout (per map):
 *   u32 section_offset[4];   -- offsets into the decompression buffer, filled
 *                               in below once the payload is unpacked
 *   u8  lz77_data[];         -- compressed payload, at record + 0x10
 * The four sections are handed to the map-script / object stream handlers
 * after decompression into the shared scratch buffer DecompBuf_2027A00.
 */

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_lz77_uncompress(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

void coordEvent_initTableHeader(u32 *dataPtr);
/* generated wrapper: coordEvent_initTableHeader_8030B0C calls its typed function coordEvent_initTableHeader directly (C values, no guest registers) */
static inline void call_sub_8030B0C(u32 *arg) {
    coordEvent_initTableHeader(arg);
}

void text_printer_queue_end_command(const u32 *command, u32 cursor, u16 *operand, u32 *next_cursor, u8 *first_marker,
                                    u8 *second_marker);
/* generated wrapper: coordEvent_setHalfwordAndDataPointer_8031600 calls its typed function text_printer_queue_end_command directly (C values, no guest registers) */
static inline void call_sub_8031600(u32 *arg) {
    text_printer_queue_end_command(arg, (u32)(uintptr_t)arg, G(u16, A_word_2011A24), G(u32, A_dword_2011A20),
                                   G(u8, A_byte_2011A26), G(u8, A_byte_2011A27));
}

void chatbox_loadScriptWordAndResetScroll(const u32 *scriptWord, u32 scriptPtr, u8 *secondScrollPosition);
/* generated wrapper: chatbox_loadScriptWordAndResetScroll_803189C calls its typed function chatbox_loadScriptWordAndResetScroll directly (C values, no guest registers) */
static inline void call_chatbox_loadScriptWordAndResetScroll_803189C(u32 *arg) {
    chatbox_loadScriptWordAndResetScroll(arg, (u32)(uintptr_t)arg, G(u8, A_byte_2013947));
}

void read_stream_entry(u32 stream_addr, const u32 *stream, u16 *last_value, u8 *first_marker, u8 *second_marker);
/* generated wrapper: overworldObject55_ReadStreamEntry_8031A68 calls its typed function read_stream_entry directly (C values, no guest registers) */
static inline void call_overworldObject55_ReadStreamEntry_8031A68(u32 *arg) {
    read_stream_entry((u32)(uintptr_t)arg, arg, G(u16, A_word_2013924), G(u8, A_byte_2013926), G(u8, A_byte_2013927));
}

/*
 * Decompress the coordinate-event data for (map_group, map_number) into the
 * shared LZ77 scratch buffer and feed the four resulting sections (object
 * table, ..., chatbox script, object stream) to their consumers.
 *
 * in_r4..in_r12 are the entry values of the callee-saved registers: the
 * original pushes/pops them around the guest calls, and the guest callees
 * really do trash some of them, so they must be written back on exit.
 */
void decompress_coord_event(s32 map_group, u32 map_number, u32 in_r4, u32 in_r5, u32 in_r6, u32 in_r7, u32 in_r8,
                            u32 in_r9, u32 in_r12) {
    u32 *table;
    u32 group;
    u32 *map_entries;
    Rec_decompress_coord_event_record *record;
    u32 buf;

    /* Internet maps live in a separate table, indexed from the first
     * internet group; everything below that is a real-world group. */
    if (map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table = G(u32, A_pt_803354C);
        group = (u32)map_group - INTERNET_MAP_GROUP_START;
    } else {
        table = G(u32, A_pt_8033530);
        group = (u32)map_group;
    }

    /* table[group] -> per-map array of record pointers, then [map_number]. */
    map_entries = G(u32, LD32((u32)(uintptr_t)table + group * 4));
    record = G(Rec_decompress_coord_event_record, LD32((u32)(uintptr_t)map_entries + map_number * 4));

    buf = A_DecompBuf_2027A00;

    /* Compressed payload sits after the four section offsets. */
    call_lz77_uncompress((u32)(uintptr_t)record + 0x10, buf);

    call_sub_8030B0C(G(u32, LD32((u32)(uintptr_t)record + 0x00) + buf));
    call_sub_8031600(G(u32, LD32((u32)(uintptr_t)record + 0x04) + buf));
    call_chatbox_loadScriptWordAndResetScroll_803189C(G(u32, LD32((u32)(uintptr_t)record + 0x08) + buf));
    call_overworldObject55_ReadStreamEntry_8031A68(G(u32, LD32((u32)(uintptr_t)record + 0xC) + buf));

    /* register form: the guest callees leave clobbered values in r5/r12 (and
     * may clobber the other callee-saved registers too); the original caller
     * preserves r4-r9/r12 with its push/pop, so the entry values must be
     * written back into the guest registers before returning. */
    R4 = in_r4;
    R5 = in_r5;
    R6 = in_r6;
    R7 = in_r7;
    R8 = in_r8;
    R9 = in_r9;
    R12 = in_r12;
}

/*
 * decompressCoordEventData_8030aa4(r0 = map_group, r1 = map_number) -> ()
 * The original restores r4-r9/r12 from its push/pop, so the typed function
 * receives their entry values and hands them back unchanged.
 */
Next decompressCoordEventData_8030aa4(void) {
    decompress_coord_event((s32)R0, R1, R4, R5, R6, R7, R8, R9, R12);
    RETURN_TO_CALLER();
}

/* ── coordEvent_initTableHeader_8030B0C ── */
/* Size in bytes of the count word that starts a coord-event data block. */
enum { COORD_TABLE_COUNT_WORD_BYTES = 4 };

/* End-of-entry marker written into the two header bytes. */
enum { COORD_EVENT_END_MARKER = 0xFE };

/* Start a coord-event table. The table header at dword_2011D10 gets:
 *   - the read pointer, advanced past the count word at the start of the data,
 *   - the low halfword of the data's first word, stored at word_2011D14,
 *   - the end-of-entry marker at byte_2011D18 and byte_2011D19. */
void coordEvent_initTableHeader(u32 *dataPtr) {
    u32 firstWord = *dataPtr;

    word_2011D14 = firstWord;
    dword_2011D10 = (uintptr_t)dataPtr + COORD_TABLE_COUNT_WORD_BYTES;
    byte_2011D18 = COORD_EVENT_END_MARKER;
    byte_2011D19 = COORD_EVENT_END_MARKER;
}

/* coordEvent_initTableHeader_8030B0C: r0 = pointer to table data; no outputs. */
Next coordEvent_initTableHeader_8030B0C(void) {
    coordEvent_initTableHeader(G(u32, R0));
    RETURN_TO_CALLER();
}

/* ── findFirstEntryWithId_8030B1E ── */
/* Table header and its entries, sorted by id; layout as this function uses it. */
typedef struct {
    u16 id;
    u16 offset;
} IdEntry;

typedef struct {
    IdEntry *entries;
    u16 count;
} IdTable;

typedef struct {
    IdEntry *first;  /* first entry with the id, or NULL if absent */
    u32 upper_bound; /* where the binary search's upper bound ended up */
} EntrySearch;

/* Find the first entry with the given id in a sorted table.
 * `upper_bound` is returned unchanged when the table is empty. */
static EntrySearch find_first_entry_with_id(u32 id, const IdTable *table, u32 upper_bound) {
    EntrySearch result = {NULL, upper_bound};

    if (table->count == 0) {
        return result;
    }

    u32 low = 0;
    u32 high = table->count;
    IdEntry *entries = table->entries;
    IdEntry *entry;
    u16 entry_id;

    /* binary search over [low, high) */
    do {
        u32 mid = (low + high) >> 1;
        entry = &entries[mid];
        entry_id = entry->id;
        if (id == entry_id) {
            break;
        }
        if ((s32)id > entry_id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    } while (low < high);

    result.upper_bound = high;
    if (id != entry_id) {
        return result;
    }

    /* step back over duplicates to the first one */
    IdEntry *table_start = table->entries;
    do {
        entry--;
    } while (entry >= table_start && id == entry->id);

    result.first = entry + 1;
    return result;
}

/* findFirstEntryWithId_8030B1E(r1 = id, r5 = table header) -> r2 = first entry or NULL,
 * r3 = final search upper bound */
Next findFirstEntryWithId_8030B1E(void) {
    EntrySearch result = find_first_entry_with_id(R1, G(IdTable, R5), R3);
    R2 = (u32)(uintptr_t)result.first;
    R3 = result.upper_bound;
    RETURN_TO_CALLER();
}

/* ── checkCollision_8030b6a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    Rec_ow_line_draw_obj *r0;
    Rec_dword_2011A20 *r5;
} call_owObject_lineDraw_8030CAC_result;
/* register form: generated wrapper: owObject_lineDraw_8030CAC has no typed C interface yet */
static inline call_owObject_lineDraw_8030CAC_result call_owObject_lineDraw_8030CAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owObject_lineDraw_8030CAC);
    return (call_owObject_lineDraw_8030CAC_result){G(Rec_ow_line_draw_obj, R0), G(Rec_dword_2011A20, R5)};
}

typedef struct {
    u32 r2, r3;
} call_findFirstEntryWithId_8030B1E_result;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result call_findFirstEntryWithId_8030B1E(u32 r1,
                                                                                         Rec_dword_2011A20 *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result){R2, R3};
}

typedef struct {
    u32 r3;
    bool z, n;
} call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){R3, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* checkCollision_8030b6a: 08030B6A-08030CAC THUMB, bn6f asm03_0.s:24014
 * Scans the id list in the collision state block for the object in r0. Each record whose
 * id matches is tested against the object's position (signed 16-bit field at +0xA). An
 * event flag may veto the record, and otherwise its handler runs. Handler results add to
 * the hit total. A handler that reports zero with a total below 4 moves on to the next
 * record; a non-zero result restarts the pass. Returns the r12 accumulator when the list is
 * exhausted, or 0 after the object-stack copy. The entry values of r4-r9 and r12 are
 * written back on exit, as the original's pops do. */

#define COLL_BASE_ADDR       A_dword_2011D10 /* collision state block */
#define COLL_OFF_DATA        0x00            /* u32: pointer to the record data */
#define COLL_OFF_PASS_HALF   0x06            /* u16: zeroed at the start of each pass */
#define COLL_OFF_PASS_BYTE   0x0A            /* u8: zeroed at the start of each pass */
#define COLL_OFF_HIT_TOTAL   0x0B            /* u8: running total of handler results */
#define COLL_OFF_FLAG_BYTE   0x0C            /* u8: flag byte of the last matched record */
#define COLL_OFF_CURSOR      0x10            /* u32: scan position in the id list */
#define COLL_OFF_SCAN_END    0x14            /* u32: end of the id list */
#define COLL_OFF_SCAN_START  0x18            /* u32: first id-list entry */
#define COLL_CURSOR_STEP     0x10            /* size of one id-list entry */
#define COLL_RECORD_STEP     4               /* size of one record: u16 id, u16 data offset */
#define COLL_OBJ_POS         0x0A            /* signed 16-bit object field tested against the record range */
#define COLL_EVENT_FLAG_BASE 0x1640          /* first event flag used by record flag bytes */
#define COLL_OBJECT_PTR      dword_200F3D0   /* holds the current object pointer */
#define COLL_HANDLER_TABLE   A_dword_8030C40 /* table of handler code addresses */

typedef struct {
    Rec_ow_line_draw_obj *r0;
    u32 r1, r2, r3, r12;
} CollisionHandlerRegs;

/* register form: GUEST_CALL_ADDR returns only R0, but the handler's r1, r2, r3 and r12
 * results are read here after the call. The handler is reached through a table, so no
 * wrapper covers it. */
static CollisionHandlerRegs call_collision_handler(u32 handler, u32 obj, u32 id, u32 record, u32 arg3, u32 base,
                                                   u32 rec, u32 idx4, u32 acc) {
    R0 = obj;
    R1 = id;
    R2 = record;
    R3 = arg3;
    R5 = base;
    R6 = idx4;
    R7 = rec;
    R12 = acc;
    GUEST_CALL_ADDR(handler);
    return (CollisionHandlerRegs){G(Rec_ow_line_draw_obj, R0), R1, R2, R3, R12};
}

/* One full scan. Returns the accumulator, or 0 if a handler result pushed the hit total to 4
 * or more (after copying the object's words, as the original does). */
static u32 scan_collision_list(u32 obj) {
    Rec_dword_2011A20 *base = G(Rec_dword_2011A20, COLL_BASE_ADDR);
    u32 acc = 0; /* the r12 accumulator, updated by handler calls */

    COLL_OBJECT_PTR = G(Rec_camera_move_by_delta_camera, obj);
    base->unk_0B = 0;

    for (;;) { /* one pass over the id list; a handler result may restart it */
        base->unk_14 = (u32)(uintptr_t)base + COLL_OFF_SCAN_START;
        base->unk_0A = 0;
        base->unk_06 = 0;

        call_owObject_lineDraw_8030CAC_result ld = call_owObject_lineDraw_8030CAC(obj, (u32)(uintptr_t)base);
        obj = (u32)(uintptr_t)ld.r0;
        base = ld.r5;

        u16 *cursor = G(u16, (u32)(uintptr_t)base + COLL_OFF_SCAN_START);
        base->unk_10 = (u32)(uintptr_t)cursor;

        bool restart = false;
        while ((u32)(uintptr_t)cursor != base->unk_14) {
            u32 id = *cursor;
            call_findFirstEntryWithId_8030B1E_result found = call_findFirstEntryWithId_8030B1E(id, base);

            u32 record = found.r2;
            while (record != 0 && LD16(record) == id) {
                /* record: data pointer + offset gives min, range, flag byte, handler index */
                Rec_scan_collision_list_rec *rec = G(Rec_scan_collision_list_rec, base->unk_00 + LD16(record + 2));
                s32 min = rec->unk_00;
                s32 max = min + (u32)rec->unk_02;
                s32 pos = LDS16(obj + COLL_OBJ_POS);

                if (pos < min || pos > max) { /* outside the range: next record */
                    record += COLL_RECORD_STEP;
                    continue;
                }

                u8 flags = rec->unk_01;
                base->unk_0C_u8 = flags;

                u32 arg3 = pos;
                if (flags & 0x80) {
                    /* the high bit gates the record on an event flag */
                    call_TestEventFlag_result te = call_TestEventFlag(COLL_EVENT_FLAG_BASE + (flags & 0x7F));
                    if (!te.z) { /* flag already set: skip this record */
                        record += COLL_RECORD_STEP;
                        continue;
                    }
                    arg3 = te.r3;
                }

                u32 idx4 = (u32)rec->unk_03 << 2;
                u32 handler = LD32(COLL_HANDLER_TABLE + idx4);
                CollisionHandlerRegs h = call_collision_handler(handler, obj, id, record, arg3, (u32)(uintptr_t)base,
                                                                (u32)(uintptr_t)rec, idx4, acc);
                obj = (u32)(uintptr_t)h.r0;
                id = h.r1;
                acc = h.r12;

                s32 hits = (u32)base->unk_0B + h.r3;
                base->unk_0B = hits;

                if (hits >= 4) {
                    /* enough hits: copy the words at +0x0C..+0x14 over the first three
                     * words of the object pointer saved at entry, then finish with 0 */
                    Rec_scan_collision_list_p *p = G(Rec_scan_collision_list_p, COLL_OBJECT_PTR);
                    p->unk_00 = p->unk_0C;
                    p->unk_04 = p->unk_10;
                    p->unk_08 = p->unk_14;
                    return 0;
                }
                if (h.r3 != 0) { /* handler asked for a rescan */
                    restart = true;
                    break;
                }
                record = h.r2 + COLL_RECORD_STEP; /* continue with the next record */
            }

            if (restart) {
                break;
            }

            /* no more matching records for this id: advance the cursor */
            cursor = G(u16, base->unk_10 + COLL_CURSOR_STEP);
            base->unk_10 = (u32)(uintptr_t)cursor;
        }

        if (!restart) {
            return acc;
        }
    }
}

/* register form: the original pushes r4-r9 and r12 on entry and pops them back on every
 * exit. The callees it reaches may leave these changed, so their entry values are kept
 * here and written back once the scan has finished. */
static u32 check_collision(Rec_ow_line_draw_obj *obj) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    u32 result = scan_collision_list((u32)(uintptr_t)obj);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    return result;
}

Next checkCollision_8030b6a(void) {
    R0 = check_collision(G(Rec_ow_line_draw_obj, R0));
    RETURN_TO_CALLER();
}

/* ── owObject_lineDraw_8030CAC ── */
void trail_add_tile(s32 x, s32 y);
/* generated wrapper: owObject_trailAddTile_8030DA2 calls its typed function trail_add_tile directly (C values, no guest registers) */
static inline void call_draw_tile(u32 obj, u32 dx_abs, u32 dy_abs, u32 step_x, u32 tile_x, u32 aux, u32 end_pos,
                                  u32 tile_y) {
    trail_add_tile((s32)tile_x, (s32)tile_y);
}

/* Bresenham error term: each step adds this multiple of the minor-axis distance. */
enum { BRESENHAM_ERR_SCALE = 2 };

/* Bresenham line-draw on OWObjectCoords: draws from target to current position. */
static void ow_line_draw(Rec_ow_line_draw_obj *obj, u32 ctx) {
    /* First draw at the "next" position. */
    s32 next_x = obj->NextX;
    s32 next_y = obj->NextY;
    call_draw_tile((uintptr_t)obj, 0, 0, 0, next_x, ctx, 0, next_y);

    /* Deltas from current (offset 2/6) to target (offset 0xE/0x12). */
    s32 dx = obj->unk_02 - (u32)obj->NextX;
    s32 dy = obj->unk_06 - (u32)obj->NextY;

    s32 adx = dx < 0 ? -dx : dx;
    s32 ady = dy < 0 ? -dy : dy;

    if (adx > ady) {
        /* X-dominant: step along x, conditionally adjust y. */
        s32 x = obj->NextX;
        s32 end_x = obj->unk_02;
        s32 y = obj->NextY;
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;
        s32 err = -adx - 1;

        for (;;) {
            x += sx;
            if (x == end_x) {
                break;
            }
            err += BRESENHAM_ERR_SCALE * ady;
            if (err >= adx) {
                y += sy;
                err -= BRESENHAM_ERR_SCALE * adx;
            }
            call_draw_tile(sy, adx, ady, sx, x, err, end_x, y);
        }

        /* Final draw at cur position. */
        call_draw_tile((uintptr_t)obj, adx, ady, sx, end_x, ctx, end_x, obj->unk_06);
        return;
    } else if (adx < ady) {
        /* Y-dominant: step along y, conditionally adjust x. */
        s32 x = obj->NextX;
        s32 y = obj->NextY;
        s32 end_y = obj->unk_06;
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;
        s32 err = -ady - 1;

        for (;;) {
            y += sy;
            if (y == end_y) {
                break;
            }
            err += BRESENHAM_ERR_SCALE * adx;
            if (err >= ady) {
                x += sx;
                err -= BRESENHAM_ERR_SCALE * ady;
            }
            call_draw_tile(sy, adx, ady, sx, x, err, end_y, y);
        }

        call_draw_tile((uintptr_t)obj, adx, ady, sx, obj->unk_02, ctx, end_y, obj->unk_06);
        return;
    } else if (dx != 0) {
        /* |dx| == |dy|, diagonal: step both axes every iteration. */
        s32 x = obj->NextX;
        s32 y = obj->NextY;
        s32 end_y = obj->unk_06;
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;

        for (;;) {
            y += sy;
            if (y == end_y) {
                break;
            }
            x += sx;
            call_draw_tile(sy, adx, ady, sx, x, ctx, end_y, y);
        }

        call_draw_tile((uintptr_t)obj, adx, ady, sx, obj->unk_02, ctx, end_y, obj->unk_06);
        return;
    } else {
        /* Degenerate: dx == 0 and dy == 0, no line to draw. */
        s32 tgt_y = obj->NextY;
        call_draw_tile((uintptr_t)obj, 0, 0, tgt_y, obj->unk_02, ctx, 0, obj->unk_06);
        return;
    }
}

/* owObject_lineDraw_8030CAC(obj = OWObjectCoords*, ctx = draw context) -> step direction */
Next owObject_lineDraw_8030CAC(void) {
    ow_line_draw(G(Rec_ow_line_draw_obj, R0), R5);
    RETURN_TO_CALLER();
}

/* ── owObject_trailAddTile_8030DA2 ── */
enum {
    TILE_SHIFT = 3,                /* pixel position to tile number */
    TILE_PIXELS = 1 << TILE_SHIFT, /* width and height of a tile */
    TRAIL_MAX_ENTRIES = 16
};

/* One recorded tile of the movement trail; layout as this function uses it. */
typedef struct {
    u16 Tile; /* flattened tile index */
    u8 pad_02[2];
    u32 X; /* pixel x, aligned down to a tile */
    u32 Y; /* pixel y, aligned down to a tile */
    u8 pad_0C[4];
} TrailEntry;

/* The movement trail recorder at dword_2011D10; layout as this function uses it. */
typedef struct {
    u8 pad_00[6];
    u16 LastTile; /* index of the last tile recorded */
    u8 Pitch;     /* tiles per row used to flatten a position (low bit ignored) */
    u8 RowBias;   /* rows the grid origin is shifted down (halved when used) */
    u8 Count;     /* number of entries recorded so far */
    u8 pad_0B[9];
    u32 BytesUsed; /* bytes of entry data recorded so far */
    TrailEntry Entries[TRAIL_MAX_ENTRIES];
} TrailRecorder;

/* Record the tile containing pixel position (x, y) in the trail recorder.
 * A run of positions over the same tile is recorded only once, and further
 * tiles are ignored once the recorder is full. */
void trail_add_tile(s32 x, s32 y) {
    TrailRecorder *trail = (TrailRecorder *)&dword_2011D10;

    /* Flatten the position into a single tile index: each axis is converted
     * from pixels to tiles and biased (x by half the pitch, y by half the row
     * bias); the pitch's low bit is dropped for the row stride. */
    u32 pitch = trail->Pitch;
    u32 column = (x >> TILE_SHIFT) + (pitch >> 1);
    u32 row = (y >> TILE_SHIFT) + (trail->RowBias >> 1);
    u32 tile = row * (pitch & ~1u) + column;

    u32 count = trail->Count;
    if (trail->LastTile == tile || count + 1 >= TRAIL_MAX_ENTRIES) {
        return; /* same tile as the previous entry, or the recorder is full */
    }

    trail->LastTile = tile;
    trail->Count = count + 1;
    trail->BytesUsed += sizeof(TrailEntry);

    /* Fill the next free entry, indexed by the count from before the increment. */
    TrailEntry *entry = &trail->Entries[count];
    entry->Tile = tile;
    entry->X = x & ~(TILE_PIXELS - 1);
    entry->Y = y & ~(TILE_PIXELS - 1);
}

/* owObject_trailAddTile_8030DA2(r4 = pixel x, r7 = pixel y) -> r0, r4, r5, r7 unchanged.
 * The original only writes the trail recorder and saves/restores those
 * registers, so the adapter simply leaves them alone. */
Next owObject_trailAddTile_8030DA2(void) {
    trail_add_tile((s32)R4, (s32)R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_segmentHitTestOffset_8030E14 ── */
/* battleObject_segmentHitTestOffset_8030E14 — hit-test a segment against a point table and solve the crossing.
 *
 * The segment runs from (x1,y1) to (x2,y2).  The point table holds two
 * reference points.  Mode 1 makes the test one-sided (reference point 1 is
 * not checked).  A hit needs reference point 0 strictly on the negative side
 * of the segment's (extended) line and, unless the test is one-sided,
 * reference point 1 not on that side.  On a hit each axis of the crossing
 * point is solved by dividing the line equation at reference point 0 by the
 * other axis's delta (battleObject_collisionProjectRay_8031048) and
 * un-biasing by reference point 0's coordinates; a miss answers (0,0).  The
 * remaining results carry the working values the original leaves behind on
 * each path. */

enum {
    HIT_TEST_ONE_SIDED = 1 /* mode: only reference point 0 is tested */
};

/* The two reference points, layout as this function uses it. */

typedef struct {
    u32 quotient;  /* battleObject_collisionProjectRay_8031048's solved value */
    u32 remainder; /* the other value it leaves behind */
} DivideResult;

ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);
/* generated wrapper: battleObject_collisionProjectRay_8031048 calls its typed function project_ray_divide directly (C values, no guest registers) */
static inline DivideResult call_axis_divide(u32 dividend, u32 divisor) {
    DivideResult out;
    ProjectRayResult result = project_ray_divide((s32)dividend, (s32)divisor);
    out.quotient = ((u32)result.quotient);
    out.remainder = ((u32)result.remainder);
    return out;
}

/* Sign of the segment's (extended) line at (px,py): negative on one side,
 * positive on the other, zero on the line. */
static s32 line_side(u32 cross, u32 dy, u32 neg_dx, u32 px, u32 py) {
    return cross + px * dy + py * neg_dx;
}

/* Miss: answer (0,0).  The other results keep the last py*neg_dx product, the
 * segment deltas and the mode, and the carried value passes through untouched. */
static SegmentHit miss(u32 last_product, u32 dy, u32 neg_dx, u32 mode, u32 carried_value) {
    SegmentHit hit;
    hit.x = 0;
    hit.y = 0;
    hit.reg4 = last_product;
    hit.reg6 = dy;
    hit.reg7 = neg_dx;
    hit.reg8 = mode;
    hit.reg9 = carried_value;
    return hit;
}

SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value) {
    u32 dy = y2 - y1;              /* segment y delta */
    u32 neg_dx = x1 - x2;          /* negated segment x delta */
    u32 cross = x2 * y1 - x1 * y2; /* constant of the segment's line */

    u32 ref0_x = points->Ref0X;
    u32 ref0_y = points->Ref0Y;

    /* Reference point 0 must lie strictly on the negative side of the line. */
    s32 side0 = line_side(cross, dy, neg_dx, ref0_x, ref0_y);
    if (side0 >= 0) {
        return miss(ref0_y * neg_dx, dy, neg_dx, mode, carried_value);
    }

    /* Unless the test is one-sided, reference point 1 must not be on that
     * side too. */
    if (mode != HIT_TEST_ONE_SIDED) {
        u32 ref1_x = points->Ref1X;
        u32 ref1_y = points->Ref1Y;
        s32 side1 = line_side(cross, dy, neg_dx, ref1_x, ref1_y);
        if (side1 < 0) {
            return miss(ref1_y * neg_dx, dy, neg_dx, mode, carried_value);
        }
    }

    /* Hit: solve one axis at a time, dividing out the other axis's delta.
     * Reference point 0 is read again after each divide, as the original
     * does. */
    DivideResult y_axis = call_axis_divide(0u - (cross + ref0_x * dy), neg_dx);
    ref0_y = points->Ref0Y;
    u32 y = y_axis.quotient - ref0_y;

    DivideResult x_axis = call_axis_divide(0u - (cross + ref0_y * neg_dx), dy);
    ref0_x = points->Ref0X;
    u32 x = x_axis.quotient - ref0_x;

    SegmentHit hit;
    hit.x = x;
    hit.y = y;
    hit.reg4 = x;                /* mirrors the x result */
    hit.reg6 = x_axis.remainder; /* the last divide's leftovers */
    hit.reg7 = x_axis.quotient;
    hit.reg8 = y; /* mirrors the y result */
    hit.reg9 = x;
    return hit;
}

/* battleObject_segmentHitTestOffset_8030E14(r0 = points, r2/r4 = (x1,y1), r3/r5 = (x2,y2), r6 = mode,
 *             r9 passed through on a miss)
 *   -> r0/r1 crossing offset from reference point 0 ((0,0) on a miss),
 *      plus the r4/r6..r9 outputs */
Next battleObject_segmentHitTestOffset_8030E14(void) {
    SegmentHit hit = segment_line_hit(G(SegmentRefPoints, R0), R2, R4, R3, R5, R6, R9);
    R0 = hit.x, R1 = hit.y, R4 = hit.reg4;
    R6 = hit.reg6, R7 = hit.reg7, R8 = hit.reg8, R9 = hit.reg9;
    RETURN_TO_CALLER();
}

/* ── camera_computeScrollDelta_8030E8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);
typedef struct {
    u32 pass_through;
    u32 remainder;
    u32 quotient;
} call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C;
/* generated wrapper: battleObject_collisionProjectRay_8031048 calls its typed function project_ray_divide directly (C values, no guest registers) */
static inline call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C
call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(u32 r2, u32 unused_r3, u32 r6, u32 r7) {
    ProjectRayResult result = project_ray_divide((s32)r6, (s32)r7);
    return (call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C){
        r2, (u32)result.remainder, (u32)result.quotient};
}

/* camera_computeScrollDelta_8030E8C: 08030E8C-08030F04 THUMB, bn6f asm03_0.s:24452
 *
 * Checks the reference point against the object's two boundary edges. Inside them,
 * projects a ray along each axis and returns the scroll deltas from the hits.
 * Outside them, returns zero deltas.
 */

/* One boundary edge: its X and Y coefficients, layout as this function uses it */
/* The two edges that bound the camera, layout as this function uses it */

enum { BOUNDS_MODE_FIRST_EDGE_ONLY = 1 };

/* Out of bounds: zero deltas. The last edge product, dx, dy and the mode are
 * passed back, and the previous X delta is kept. */
static ScrollDelta scroll_out_of_bounds(u32 edge_product, u32 dx, u32 dy, u32 mode, u32 previous_delta_x) {
    ScrollDelta d = {0, 0, edge_product, dx, dy, mode, previous_delta_x};
    return d;
}

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x) {
    u32 dx = ref_b - ref_a;
    u32 dy = pos_a - pos_b;
    u32 cross = pos_b * ref_a - pos_a * ref_b;

    /* First boundary edge: the sum must be negative for the point to be inside */
    u32 first_x_coeff = bounds->first.xCoeff;
    u32 first_y_coeff = bounds->first.yCoeff;
    u32 first_product = first_y_coeff * dy;
    if ((s32)(cross + first_x_coeff * dx + first_product) >= 0) {
        return scroll_out_of_bounds(first_product, dx, dy, mode, previous_delta_x);
    }

    /* Second boundary edge, checked unless the mode asks for the first only */
    if (mode != BOUNDS_MODE_FIRST_EDGE_ONLY) {
        u32 second_x_coeff = bounds->second.xCoeff;
        u32 second_y_coeff = bounds->second.yCoeff;
        u32 second_product = second_y_coeff * dy;
        if ((s32)(cross + second_x_coeff * dx + second_product) < 0) {
            return scroll_out_of_bounds(second_product, dx, dy, mode, previous_delta_x);
        }
    }

    /* Project a ray along X, then along Y, and take the hit offsets */
    u32 x_ray_dividend = 0 - (first_x_coeff * dx + cross);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C x_hit =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(cross, x_ray_dividend,
                                                                                        x_ray_dividend, dy);
    u32 delta_y = x_hit.quotient - bounds->first.yCoeff;

    u32 y_ray_dividend = 0 - (bounds->first.yCoeff * dy + x_hit.pass_through);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C y_hit =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(
            x_hit.pass_through, y_ray_dividend, y_ray_dividend, dx);
    u32 delta_x = y_hit.quotient - bounds->first.xCoeff;

    ScrollDelta d = {delta_x, delta_y, delta_x, y_hit.remainder, y_hit.quotient, delta_y, delta_x};
    return d;
}

/* camera_computeScrollDelta_8030E8C(r0 = bounds, r2, r3, r4, r5, r6 = mode, r9 passed through)
 *   -> r0, r1, r4, r6, r7, r8, r9 */
Next camera_computeScrollDelta_8030E8C(void) {
    ScrollDelta d = camera_scroll_delta(G(CameraBounds, R0), R2, R3, R4, R5, R6, R9);
    R0 = d.delta_x, R1 = d.delta_y, R4 = d.r4, R6 = d.r6;
    R7 = d.r7, R8 = d.r8, R9 = d.r9;
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_8030F04 ── */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);

/* Coordinate indices in the box's array of 32-bit words. */
enum { BOX_A_X = 0, BOX_A_Y = 1, BOX_B_X = 3, BOX_B_Y = 4 };

/* A miss preserves the segment direction and previous horizontal offset. */
static TextboxRayResult textbox_miss(u32 edge_product, u32 dx, u32 dy, u32 mode, u32 previous_offset_x) {
    return (TextboxRayResult){.offset_x = 0,
                              .offset_y = 0,
                              .offset_x_or_edge_product = edge_product,
                              .direction_x = dx,
                              .direction_y = dy,
                              .offset_y_or_mode = mode,
                              .saved_offset_x = previous_offset_x};
}

/* Test the box corners against the segment and project both offsets. */
TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x) {
    u32 dx = end_x - start_x;
    u32 dy = end_y - start_y;
    u32 line_constant = start_y * start_x - end_y * end_x;

    /* Corner A must lie on the positive side of the segment. */
    u32 corner_a_x = box[BOX_A_X];
    u32 edge_a_y = box[BOX_A_Y] * dy;
    u32 edge_a_x = line_constant + corner_a_x * dx;

    if ((s32)(edge_a_x + edge_a_y) <= 0) {
        return textbox_miss(edge_a_y, dx, dy, mode, previous_offset_x);
    }

    /* Mode 1 skips the opposite corner test. */
    if (mode != 1) {
        u32 corner_b_x = box[BOX_B_X];
        u32 edge_b_y = box[BOX_B_Y] * dy;

        if ((s32)(line_constant + corner_b_x * dx + edge_b_y) > 0) {
            return textbox_miss(edge_b_y, dx, dy, mode, previous_offset_x);
        }
    }

    /* Find the vertical offset from corner A. */
    u32 vertical_numerator = -(box[BOX_A_X] * dx + line_constant);
    ProjectRayResult vertical = project_ray_divide(vertical_numerator, dy);
    u32 offset_y = vertical.quotient - box[BOX_A_Y];

    /* Then the horizontal offset from the same corner. */
    u32 horizontal_numerator = -(box[BOX_A_Y] * dy + line_constant);
    ProjectRayResult horizontal = project_ray_divide(horizontal_numerator, dx);
    u32 offset_x = horizontal.quotient - box[BOX_A_X];

    return (TextboxRayResult){.offset_x = offset_x,
                              .offset_y = offset_y,
                              .offset_x_or_edge_product = offset_x,
                              .direction_x = horizontal.remainder,
                              .direction_y = horizontal.quotient,
                              .offset_y_or_mode = offset_y,
                              .saved_offset_x = offset_x};
}

Next battle_runTextboxUpdateAndSetStateBit1_8030F04(void) {
    TextboxRayResult result = textbox_projectRaysAcrossSegment(G(u32, R0), R4, R3, R5, R2, R6, R9);
    R0 = result.offset_x, R1 = result.offset_y;
    R4 = result.offset_x_or_edge_product;
    R6 = result.direction_x, R7 = result.direction_y;
    R8 = result.offset_y_or_mode, R9 = result.saved_offset_x;
    RETURN_TO_CALLER();
}

/* ── battle_scrollHitTestLineVsWedge_8030F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor);
typedef struct {
    u32 value;
    u32 value2;
    u32 value3;
} call_sub_8031048_result;
/* generated wrapper: battleObject_collisionProjectRay_8031048 calls its typed function project_ray_divide directly (C values, no guest registers) */
static inline call_sub_8031048_result call_sub_8031048(u32 r2, u32 unused_r3, u32 r6, u32 r7) {
    ProjectRayResult result = project_ray_divide((s32)r6, (s32)r7);
    return (call_sub_8031048_result){r2, (u32)result.remainder, (u32)result.quotient};
}

/* The two edge points of the wedge, layout as this function uses it. */

enum {
    TEST_FIRST_EDGE_ONLY = 1,
};

/* Results of the hit test. Besides the two offsets, it carries the working values
 * that the original leaves behind, which differ between a hit and a miss_battle_scrollHitTestLineVsWedge_8030F7C. */

/* battle_scrollHitTestLineVsWedge_8030F7C: line-vs-wedge hit test.
 * The line runs from (xA, yA) to (xB, yB). Each wedge edge point is checked for
 * the side of the line it lies on. On a miss_battle_scrollHitTestLineVsWedge_8030F7C both offsets are 0.
 * TEST_FIRST_EDGE_ONLY checks only edge 0; otherwise both edges must have the right sign.
 * previousOffsetX is handed back unchanged on a miss_battle_scrollHitTestLineVsWedge_8030F7C. */
LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX) {
    /* direction of the line and the 2-D cross product of its end points */
    u32 dy = yB - xB;
    u32 dx = xA - yA;
    u32 cross = yA * xB - xA * yB;

    /* side of the line that edge point 0 is on (signed compare) */
    u32 edge0X = wedge->Edge0X;
    u32 edge0Y = wedge->Edge0Y;
    s32 side0 = cross + edge0X * dy + edge0Y * dx;

    if (side0 <= 0) {
        LineWedgeHit miss_battle_scrollHitTestLineVsWedge_8030F7C = {0,  0,        edge0Y * dx,    dy,
                                                                     dx, testMode, previousOffsetX};
        return miss_battle_scrollHitTestLineVsWedge_8030F7C;
    }

    /* edge point 1 must be on the other side */
    if (testMode != TEST_FIRST_EDGE_ONLY) {
        u32 edge1X = wedge->Edge1X;
        u32 edge1Y = wedge->Edge1Y;
        s32 side1 = cross + edge1X * dy + edge1Y * dx;
        if (side1 > 0) {
            LineWedgeHit miss_battle_scrollHitTestLineVsWedge_8030F7C = {0,  0,        edge1Y * dx,    dy,
                                                                         dx, testMode, previousOffsetX};
            return miss_battle_scrollHitTestLineVsWedge_8030F7C;
        }
    }

    /* hit: project from edge point 0, first for the Y offset, then for the X offset */
    u32 numeratorY = -(edge0X * dy + cross);
    call_sub_8031048_result projectionY = call_sub_8031048(cross, numeratorY, numeratorY, dx);
    u32 offsetY = projectionY.value3 - wedge->Edge0Y;

    u32 numeratorX = -(wedge->Edge0Y * dx + projectionY.value);
    call_sub_8031048_result projectionX = call_sub_8031048(projectionY.value, numeratorX, numeratorX, dy);
    u32 offsetX = projectionX.value3 - wedge->Edge0X;

    LineWedgeHit hit = {offsetX, offsetY, offsetX, projectionX.value2, projectionX.value3, offsetY, offsetX};
    return hit;
}

Next battle_scrollHitTestLineVsWedge_8030F7C(void) {
    LineWedgeHit hit = hit_test_line_vs_wedge(G(ScrollWedge, R0), R2, R3, R4, R5, R6, R9);
    R0 = hit.offsetX, R1 = hit.offsetY, R4 = hit.lastProductOrOffsetX, R6 = hit.lineDyOrRemainder,
    R7 = hit.lineDxOrQuotient, R8 = hit.testModeOrOffsetY, R9 = hit.offsetXOrPrevious;
    RETURN_TO_CALLER();
}

/* ── battleObject_collisionProjectRay_8031048 ── */
/* Divide the ray dividend by the step divisor. Both the quotient and
 * remainder take the sign determined by the two operands. */
ProjectRayResult project_ray_divide(s32 dividend, s32 divisor) {
    ProjectRayResult result;
    u32 steps = 0;
    bool negate = false;

    /* A zero divisor leaves the dividend untouched. */
    if (divisor == 0) {
        result.remainder = dividend;
        result.quotient = 0;
        return result;
    }

    /* Each negative operand flips the sign of both results. */
    if (dividend < 0) {
        dividend = 0u - dividend;
        negate = !negate;
    }
    if (divisor < 0) {
        divisor = 0u - divisor;
        negate = !negate;
    }

    if (dividend < 0 || divisor < 0) {
        /* INT_MIN stays negative after negation. Preserve the original
         * signed comparison and wrapping subtraction in this case. */
        while (dividend >= divisor) {
            dividend = dividend - divisor;
            steps++;
        }
    } else {
        steps = dividend / divisor;
        dividend %= divisor;
    }

    if (negate) {
        steps = 0u - steps;
        dividend = 0u - dividend;
    }

    result.remainder = dividend;
    result.quotient = steps;
    return result;
}

/* battleObject_collisionProjectRay_8031048(r6 = dividend, r7 = divisor) -> r6 remainder, r7 quotient. */
Next battleObject_collisionProjectRay_8031048(void) {
    ProjectRayResult result = project_ray_divide((s32)R6, (s32)R7);
    R6 = result.remainder;
    R7 = result.quotient;
    RETURN_TO_CALLER();
}

/* ── sub_8031078 ── */
/*
 * sub_8031078: Proposed name: math_divideRoundSigned_8031078. Divides one signed value by another by repeated
 * subtraction and returns the quotient rounded to the nearest whole number
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08031078-080310B0 THUMB, bn6f asm03_0.s:25137). Contract: inputs r6 r7 lr; outputs nz c v r2 r3 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031078_typed) */
static Next L_sub_8031078(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r2 = R2, r3 = R3, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08031078:;
    /* 08031078: push {r2,r3,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r2);
        ST32(a + 4, r3);
        ST32(a + 8, lr);
    }
    /* 0803107A: mov r2, #0 */
    r2 = 0;
    /* 0803107C: mov r3, #0 */
    r3 = 0;
    /* 0803107E: cmp r7, #0 */
    if (r7 == 0) {
        goto L_0803109C;
    }
    /* 08031080: beq loc_803109C */
    /* 08031082: cmp r6, #0 */
    if ((s32)r6 >= (s32)0) {
        goto L_0803108A;
    }
    /* 08031084: bge loc_803108A */
    /* 08031086: neg r6, r6 */
    r6 = 0 - r6;
    /* 08031088: mvn r3, r3 */
    r3 = ~r3;
L_0803108A:;
    /* 0803108A: cmp r7, #0 */
    if ((s32)r7 >= (s32)0) {
        goto L_08031092;
    }
    /* 0803108C: bge loc_8031092 */
    /* 0803108E: neg r7, r7 */
    r7 = 0 - r7;
    /* 08031090: mvn r3, r3 */
    r3 = ~r3;
L_08031092:;
    /* 08031092: cmp r6, r7 */
    if ((s32)r6 < (s32)r7) {
        goto L_0803109C;
    }
    /* 08031094: blt loc_803109C */
    /* 08031096: sub r6, r6, r7 */
    r6 = r6 - r7;
    /* 08031098: add r2, #1 */
    r2 = r2 + 1;
    /* 0803109A: b loc_8031092 */
    goto L_08031092;
L_0803109C:;
    /* 0803109C: lsr r7, r7, #1 */
    r7 = (r7 >> 1);
    /* 0803109E: cmp r6, r7 */
    if ((s32)r6 < (s32)r7) {
        goto L_080310A4;
    }
    /* 080310A0: blt loc_80310A4 */
    /* 080310A2: add r2, #1 */
    r2 = r2 + 1;
L_080310A4:;
    /* 080310A4: mov r7, r2 */
    r7 = r2;
    /* 080310A6: cmp r3, #0 */
    nz = SUBS(r3, 0);
    /* 080310A8: beq locret_80310AE */
    if (COND_EQ) {
        goto L_080310AE;
    }
    /* 080310AA: neg r7, r7 */
    r7 = 0 - r7;
    /* 080310AC: neg r6, r6 */
    r6 = SUBS(0, r6);
    nz = r6;
L_080310AE:;
    /* 080310AE: pop {r2,r3,pc} */
    {
        u32 a = SP;
        r2 = LD32(a);
        r3 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r6,
 * r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031078_typed(u32 a6, u32 a7) {
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8031078);
    LR = return_address;
}

/*
 * sub_8031078(r6 = a6, r7 = a7) -> nothing. The other results its contract lists (nz c v r2 r3 r6 r7) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sub_8031078(void) {
    sub_8031078_typed(R6, R7);
    return DONE;
}

/* ── camera_moveByDelta_80310B0 ── */
/* Result of camera_move_by_delta: whether the camera moved, the limits block
 * address, the new Y position, and the two operands of the add that decides
 * the carry and overflow flags. */

/* Scale the delta into camera units and add it to the camera position,
 * plus the offsets from the limits block. The limits address and Y position
 * passed in are returned unchanged when nothing moves. */
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in) {
    u32 dx = dx_raw << 14;
    u32 dy = dy_raw << 14;
    Rec_camera_move_by_delta_camera *camera;
    u32 x, y, y_offset, new_y;

    if (dx == 0 && dy == 0) {
        /* Nothing to move. The original's final compare with zero leaves carry
         * set and overflow clear, and adding -1 and 1 gives the same flags. */
        return (CameraDeltaResult){0, limits_in, y_in, -1, 1};
    }

    camera = dword_200F3D0;

    /* X position: add the delta and the limits-block offset. */
    x = camera->unk_00 + dx;
    x += dword_200F3F8;
    camera->unk_00 = x;

    /* Y position: same, using the second offset. The flags come from the
     * final add, so keep its operands for the adapter. */
    y = camera->unk_04 + dy;
    y_offset = dword_200F3FC;
    new_y = y + y_offset;
    camera->unk_04 = new_y;

    return (CameraDeltaResult){1, A_dword_200F3E0, new_y, y, y_offset};
}

/* camera_moveByDelta_80310B0: r0 = dx, r1 = dy */
Next camera_moveByDelta_80310B0(void) {
    CameraDeltaResult res = camera_move_by_delta(R0, R1, R4, R6);
    R3 = res.moved;
    R6 = res.camera_y;
    RETURN_TO_CALLER();
}

/* ── sprite_worldToScreenPos_80310EC ── */
/* Converts a world-space position to screen space. Each world value is 18.14
 * fixed point (>> 14). The view offsets are in pixels, scaled by << 2 here as
 * in the original. Writes the four screen coordinates (left, top, right,
 * bottom) into the sprite. */
static u32 fixed_to_pixels(u32 fixedValue) {
    return (s32)fixedValue >> 14;
}

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos) {
    Rec_sprite_worldToScreenPos_view *view = owner->view;
    u32 viewX = view->unk_04 << 2;
    u32 viewY = view->unk_08 << 2;

    /* Left edge: world X plus the sprite's X offset, minus the view X. */
    sprite->left = fixed_to_pixels(worldPos->unk_00 + sprite->worldOffsetX) - viewX;
    /* Top edge: world Y plus the sprite's Y offset, minus the view Y. */
    sprite->top = fixed_to_pixels(worldPos->unk_04 + sprite->worldOffsetY) - viewY;
    /* Right edge: world X2 minus the view X. */
    sprite->right = fixed_to_pixels(worldPos->unk_0C) - viewX;
    /* Bottom edge: world Y2 minus the view Y. */
    sprite->bottom = fixed_to_pixels(worldPos->unk_10) - viewY;
}

Next sprite_worldToScreenPos_80310EC(void) {
    sprite_worldToScreenPos(G(SpriteScreenBox, R0), G(SpriteViewOwner, R5), G(Rec_scroll_accumulate_step_srcBlock, R6));
    RETURN_TO_CALLER();
}

/* ── sub_8031122 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Clear two words of the screen position block at dword_200F3E0, then project
 * the world position into it for the given view owner.
 * Returns the address of the block. */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner) {
    SpriteScreenBox *screenBox = (SpriteScreenBox *)dword_200F3E0;

    screenBox->worldOffsetX = 0;
    screenBox->worldOffsetY = 0;

    sprite_worldToScreenPos(screenBox, viewOwner, worldPos);
    return (SpriteScreenBox *)dword_200F3E0;
}

/* sub_8031122(r0 = world position, r5 = view owner) -> r0 = screen position block */
Next sub_8031122(void) {
    R0 = (u32)(uintptr_t)reset_and_project_sprite(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyShakeOffsetAndProject_8031136 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Keep the shake offset of the position, then project the position to screen coordinates.
 * Returns the address of the screen projection block. */
u32 applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner) {
    s32 shakeX = coords->WorldX - coords->CameraX;
    dword_200F3F8 = shakeX;

    s32 shakeY = coords->WorldY - coords->CameraY;
    dword_200F3FC = shakeY;

    /* Keep the shake only when both axes have the same positive offset. */
    if (shakeX <= 0 || shakeX != shakeY) {
        shakeX = 0;
        shakeY = 0;
    }

    dword_200F3F8 = shakeX;
    dword_200F3FC = shakeY;

    sprite_worldToScreenPos((SpriteScreenBox *)dword_200F3E0, owner, (Rec_scroll_accumulate_step_srcBlock *)coords);
    return A_dword_200F3E0;
}

Next battleObject_applyShakeOffsetAndProject_8031136(void) {
    R0 = applyShakeOffsetAndProject(G(ShakeCoords, R0), G(SpriteViewOwner, R5));
    RETURN_TO_CALLER();
}

/* ── battle_scrollAccumulateStep_8031176 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Scroll accumulator update: store the offset between the source block and its
 * scroll reference, then convert the source position to screen coordinates.
 * Returns the address of the scroll work area. */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner) {
    s32 dx, dy;

    /* Offset between the source block and the scroll reference, per axis. */
    dx = srcBlock->unk_00 - srcBlock->unk_0C;
    dword_200F3F8 = dx;
    dy = srcBlock->unk_04 - srcBlock->unk_10;
    dword_200F3FC = dy;

    /* Keep the offset only when both axes are negative and equal; otherwise clear it. */
    if (dx < 0 && dy < 0 && dx == dy) {
        dword_200F3F8 = dx;
        dword_200F3FC = dy;
    } else {
        dword_200F3F8 = 0;
        dword_200F3FC = 0;
    }

    sprite_worldToScreenPos((SpriteScreenBox *)dword_200F3E0, owner, srcBlock);
    return (SpriteScreenBox *)dword_200F3E0;
}

/* battle_scrollAccumulateStep_8031176(r0 = source block, r5 = view owner) -> r0 = scroll work area */
Next battle_scrollAccumulateStep_8031176(void) {
    /* Hold the return address across the call. */
    u32 returnAddr = LR;
    R0 = (u32)(uintptr_t)scroll_accumulate_step(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5));
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── scroll_updateObjectDelta_80311B6 ── */

void sprite_worldToScreenPos(SpriteScreenBox *sprite, SpriteViewOwner *owner,
                             Rec_scroll_accumulate_step_srcBlock *worldPos);

/* Store the object's movement since its last recorded position as the scroll
 * delta (a diagonal move, with both axes nonzero, is dropped), then convert the
 * object's world position to screen coordinates in the shared sprite state.
 * Returns the address of that sprite state. */
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner) {
    dword_200F3F8 = obj->unk_00 - obj->unk_0C;
    dword_200F3FC = obj->unk_04 - obj->unk_10;

    u32 delta_x = dword_200F3F8;
    u32 delta_y = dword_200F3FC;
    if (delta_x != 0 && delta_y != 0) {
        dword_200F3F8 = 0;
        dword_200F3FC = 0;
    } else {
        /* the game writes the unchanged delta back */
        dword_200F3F8 = delta_x;
        dword_200F3FC = delta_y;
    }

    sprite_worldToScreenPos((SpriteScreenBox *)dword_200F3E0, owner, obj);
    return (SpriteScreenBox *)dword_200F3E0;
}

/* scroll_updateObjectDelta_80311B6(r0 = object position record, r5 = view owner) -> r0 = sprite state address */
Next scroll_updateObjectDelta_80311B6(void) {
    R0 = (u32)(uintptr_t)update_scroll_delta(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80311F4 ── */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb);
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    HIT_AREA_SIZE = 0x20,       /* extent of the diagonal line used by both hit tests */
    SEGMENT_HIT_MODE = 1,       /* mode of the segment/line crossing test */
    CAMERA_NUDGE_DONE_FLAGS = 3 /* bits 0 and 1, set whether or not there was a hit */
};

typedef struct {
    CameraDeltaResult camera; /* left by the camera move, all zero when nothing was hit */
    u32 flags;
} CameraNudgeResult_sub_80311F4;

/* "neg ; lsr #1 ; neg" on the crossing offset, matching the original's bit pattern. */
static u32 neg_lsr1_neg(u32 value) {
    return 0u - ((0u - value) >> 1);
}

/* Project the position to the screen and, if it is past the hit line, nudge the
 * camera by half of the crossing offset of its latest movement. */
static CameraNudgeResult_sub_80311F4 nudge_camera_on_panel_hit(Rec_scroll_accumulate_step_srcBlock *position,
                                                               SpriteViewOwner *viewOwner, u32 carriedValue,
                                                               u32 flags) {
    CameraNudgeResult_sub_80311F4 result;
    SpriteScreenBox *screenPos = reset_and_project_sprite(position, viewOwner);

    result.camera = (CameraDeltaResult){0};
    if (battleObject_panelHitHead((Rec_battleObject_panelHitHead_obj *)screenPos, 0, HIT_AREA_SIZE, HIT_AREA_SIZE, 0)
            .hit != 0) {
        SpriteScreenBox *deltaPos = update_scroll_delta(position, viewOwner);
        SegmentHit hit = segment_line_hit((SegmentRefPoints *)deltaPos, 0, HIT_AREA_SIZE, HIT_AREA_SIZE, 0,
                                          SEGMENT_HIT_MODE, carriedValue);
        result.camera = camera_move_by_delta(neg_lsr1_neg(hit.x), neg_lsr1_neg(hit.y), hit.reg4, hit.reg6);
    }

    result.flags = flags | CAMERA_NUDGE_DONE_FLAGS;
    return result;
}

Next sub_80311F4(void) {
    u32 position = R0, savedSecond = R1, savedThird = R2, viewOwner = R5;
    CameraNudgeResult_sub_80311F4 nudge =
        nudge_camera_on_panel_hit(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5), R9, R12);
    R0 = position, R1 = savedSecond, R2 = savedThird, R5 = viewOwner;
    R3 = nudge.camera.moved;
    R12 = nudge.flags;
    SET_FLAGS_NZ(nudge.flags);
    RETURN_TO_CALLER();
}

/* ── camera_initAndActivate_803123E ── */
/* Constants of the camera init. */
enum {
    CAMERA_CENTER_EXTENT = 0x20, /* scroll extent of a centered view */
    CAMERA_SINGLE_POINT = 1,     /* scroll delta mode: check only the first point */
    CAMERA_ACTIVE_BIT = 1 << 0,  /* status: camera is active */
    CAMERA_READY_BIT = 1 << 1,   /* status: camera is ready */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
/* generated wrapper: sub_8031122 calls its typed function reset_and_project_sprite directly (C values, no guest registers) */
static inline u32 call_sub_8031122(Rec_scroll_accumulate_step_srcBlock *worldPos, u32 viewOwner) {
    return (u32)(uintptr_t)reset_and_project_sprite(worldPos, G(SpriteViewOwner, viewOwner));
}

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
typedef struct {
    u32 scrollX;
    u32 scrollY;
} call_camera_computeScrollDelta_8030E8C_result;
/* generated wrapper: camera_computeScrollDelta_8030E8C calls its typed function camera_scroll_delta directly (C values, no guest registers) */
static inline call_camera_computeScrollDelta_8030E8C_result call_camera_computeScrollDelta_8030E8C(u32 bounds,
                                                                                                   u32 pos_a, u32 pos_b,
                                                                                                   u32 ref_a, u32 ref_b,
                                                                                                   u32 mode) {
    ScrollDelta result = camera_scroll_delta(G(CameraBounds, bounds), pos_a, pos_b, ref_a, ref_b, mode, 0);
    return (call_camera_computeScrollDelta_8030E8C_result){result.delta_x, result.delta_y};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* Result values of the camera init. The entry values setupArg, entryArg1,
 * entryArg2 and cameraArg are handed back as they came in. */
typedef struct {
    u32 setupArg, entryArg1, entryArg2, moveResult, cameraArg, statusWord;
} CameraInitResult;

/* Start the camera with a centered scroll, then flag it active.
 * setupArg (world position) and cameraArg (view owner) are projected to the
 * screen. The scroll delta is halved and applied to the camera. The active and
 * ready bits are set on the way out. */
static CameraInitResult camera_initAndActivate(Rec_scroll_accumulate_step_srcBlock *setupArg, u32 entryArg1,
                                               u32 entryArg2, u32 cameraArg, u32 statusWord) {
    CameraInitResult out;

    u32 scrollBase = call_sub_8031122(setupArg, cameraArg);

    /* Centered scroll: zero origin, centered extents */
    call_camera_computeScrollDelta_8030E8C_result delta = call_camera_computeScrollDelta_8030E8C(
        scrollBase, 0, CAMERA_CENTER_EXTENT, 0, CAMERA_CENTER_EXTENT, CAMERA_SINGLE_POINT);

    u32 deltaX = delta.scrollX >> 1;
    s32 deltaY = (s32)delta.scrollY >> 1;

    u32 moved = call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(deltaX, deltaY);

    out.setupArg = (uintptr_t)setupArg;
    out.entryArg1 = entryArg1;
    out.entryArg2 = entryArg2;
    out.moveResult = moved;
    out.cameraArg = cameraArg;
    out.statusWord = statusWord | CAMERA_ACTIVE_BIT | CAMERA_READY_BIT;
    return out;
}

/* camera_initAndActivate_803123E(r0, r5, r12) -> r0 r1 r2 r3 r5 r12 */
Next camera_initAndActivate_803123E(void) {
    CameraInitResult result = camera_initAndActivate(G(Rec_scroll_accumulate_step_srcBlock, R0), R1, R2, R5, R12);
    R0 = result.setupArg;
    R1 = result.entryArg1;
    R2 = result.entryArg2;
    R3 = result.moveResult;
    R5 = result.cameraArg;
    R12 = result.statusWord;
    RETURN_TO_CALLER();
}

/* ── battle_advanceCinematicCameraByTextboxCharCount_8031264 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
/* generated wrapper: sub_8031122 calls its typed function reset_and_project_sprite directly (C values, no guest registers) */
static inline u32 call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(
    Rec_scroll_accumulate_step_srcBlock *worldPos, u32 viewOwner) {
    return (u32)(uintptr_t)reset_and_project_sprite(worldPos, G(SpriteViewOwner, viewOwner));
}

TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
typedef struct {
    u32 delta_x;
    u32 delta_y;
} call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result;
/* generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 calls its typed function textbox_projectRaysAcrossSegment directly (C values, no guest registers) */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result
call_battle_runTextboxUpdateAndSetStateBit1_8030F04(u32 box, u32 end_y, u32 start_y, u32 start_x, u32 end_x, u32 mode) {
    TextboxRayResult result = textbox_projectRaysAcrossSegment(G(u32, box), start_x, start_y, end_x, end_y, mode, 0);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result){result.offset_x, result.offset_y};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(u32 dx_raw,
                                                                                                          u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* Window extent passed to the textbox update in both the horizontal and vertical slots. */
static const u32 TEXTBOX_WINDOW_SPAN = 0x20;
/* Low two bits of the status word that the caller reads. */
static const u32 CINEMATIC_STATUS_BITS = 3;

/* Battle cinematic: nudges the camera by the textbox's character progress, then
 * sets the status bits of the status word (which the caller reads).
 * The character count, the two saved arguments, the camera context and the
 * status word are returned unchanged, apart from the status bits. */
typedef struct {
    u32 char_count;
    u32 saved_arg1;
    u32 saved_arg2;
    u32 camera_pos_a;
    u32 camera_context;
    u32 status_word;
} CinematicCameraResult;

static CinematicCameraResult advance_cinematic_camera_by_textbox(Rec_scroll_accumulate_step_srcBlock *char_count,
                                                                 u32 saved_arg1, u32 saved_arg2, u32 camera_context,
                                                                 u32 status_word) {
    CinematicCameraResult out;

    /* Textbox progress feeds the update; the first call's result is the textbox position. */
    u32 textbox_progress =
        call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(char_count, camera_context);
    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04(textbox_progress, 0, TEXTBOX_WINDOW_SPAN, 0,
                                                            TEXTBOX_WINDOW_SPAN, 1);

    /* Halve the horizontal delta, keeping the sign of the negated value. */
    u32 dx = 0u - textbox.delta_x;
    dx = dx >> 1;
    dx = 0u - dx;

    /* Halve the vertical delta. */
    u32 dy = textbox.delta_y >> 1;

    u32 camera = call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(dx, dy);

    /* Inputs come back unchanged; the camera's first position word is the output; set the status bits. */
    out.char_count = (uintptr_t)char_count;
    out.saved_arg1 = saved_arg1;
    out.saved_arg2 = saved_arg2;
    out.camera_pos_a = camera;
    out.camera_context = camera_context;
    out.status_word = status_word | CINEMATIC_STATUS_BITS;
    return out;
}

/* battle_advanceCinematicCameraByTextboxCharCount_8031264 (r0 r5 r12 lr -> r0 r1 r2 r3 r5 r12) */
Next battle_advanceCinematicCameraByTextboxCharCount_8031264(void) {
    CinematicCameraResult res =
        advance_cinematic_camera_by_textbox(G(Rec_scroll_accumulate_step_srcBlock, R0), R1, R2, R5, R12);
    R0 = res.char_count;
    R1 = res.saved_arg1;
    R2 = res.saved_arg2;
    R3 = res.camera_pos_a;
    R5 = res.camera_context;
    R12 = res.status_word;
    RETURN_TO_CALLER();
}

/* ── camera_panOnScrollLineTest_803128E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
/* generated wrapper: sub_8031122 calls its typed function reset_and_project_sprite directly (C values, no guest registers) */
static inline u32 *call_sub_8031122_sub_803128E(Rec_scroll_accumulate_step_srcBlock *r0, u32 r5) {
    return (u32 *)reset_and_project_sprite(r0, G(SpriteViewOwner, r5));
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC(u32 *point, u32 y2, u32 y1, u32 x1, u32 x2) {
    return math_point_left_of_line(point, y2, y1, x1, x2).leftOfLine;
}

SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
/* generated wrapper: scroll_updateObjectDelta_80311B6 calls its typed function update_scroll_delta directly (C values, no guest registers) */
static inline u32 call_sub_80311B6(Rec_scroll_accumulate_step_srcBlock *obj, u32 owner) {
    return (u32)(uintptr_t)update_scroll_delta(obj, G(SpriteViewOwner, owner));
}

LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
typedef struct {
    u32 offsetX;
    u32 offsetY;
} call_battle_scrollHitTestLineVsWedge_8030F7C_result;
/* generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C calls its typed function hit_test_line_vs_wedge directly (C values, no guest registers) */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result call_battle_scrollHitTestLineVsWedge_8030F7C(
    u32 wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode) {
    LineWedgeHit result = hit_test_line_vs_wedge(G(ScrollWedge, wedge), xA, yA, xB, yB, testMode, 0);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result){result.offsetX, result.offsetY};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_sub_803128E(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* camera_panOnScrollLineTest_803128E: 0803128E-080312D0 THUMB, bn6f asm03_0.s:25060
 * Probes a point against a scroll line. If the point lies to the left of that line,
 * it runs the line-vs-wedge hit test and nudges the camera by half the hit result.
 * Either way, bit 0 and bit 1 of the camera-state word are set on return.
 * The world position, the view owner and two other caller values are returned unchanged.
 */
enum {
    SCROLL_LINE_SPAN = 0x20,          /* the line runs from (0, span) to (span, 0) */
    HIT_TEST_FIRST_POINT_ONLY = 1,    /* wedge hit test mode that skips the second point */
    CAMERA_STATE_PAN_CHECKED_BITS = 3 /* bits 0 and 1 of the camera-state word */
};

typedef struct {
    u32 worldPos;
    u32 passThroughA;
    u32 passThroughB;
    u32 cameraMoveValue;
    u32 viewOwner;
    u32 cameraState;
} ScrollCheckResult;

static ScrollCheckResult scroll_check_and_nudge_camera(Rec_scroll_accumulate_step_srcBlock *worldPos, u32 passThroughA,
                                                       u32 passThroughB, u32 viewOwner, u32 cameraState) {
    ScrollCheckResult result;

    /* Project the point to the screen, then test it against the scroll line. */
    u32 *screenPos = call_sub_8031122_sub_803128E(worldPos, viewOwner);
    u32 isLeftOfLine = call_math_pointLeftOfLineTest_80315DC(screenPos, 0, SCROLL_LINE_SPAN, SCROLL_LINE_SPAN, 0);

    result.cameraMoveValue = 0;
    if (isLeftOfLine != 0) {
        /* Point is left of the line: run the wedge hit test, then nudge the camera. */
        u32 wedge = call_sub_80311B6(worldPos, viewOwner);
        call_battle_scrollHitTestLineVsWedge_8030F7C_result hit = call_battle_scrollHitTestLineVsWedge_8030F7C(
            wedge, 0, SCROLL_LINE_SPAN, SCROLL_LINE_SPAN, 0, HIT_TEST_FIRST_POINT_ONLY);
        result.cameraMoveValue = call_camera_moveByDelta_80310B0_sub_803128E(hit.offsetX >> 1, hit.offsetY >> 1);
    }

    result.worldPos = (uintptr_t)worldPos;
    result.passThroughA = passThroughA;
    result.passThroughB = passThroughB;
    result.viewOwner = viewOwner;
    result.cameraState = cameraState | CAMERA_STATE_PAN_CHECKED_BITS;
    return result;
}

/* Thin adapter: r0 r1 r2 r5 r12 in; r0 r1 r2 r3 r5 r12 out. */
Next camera_panOnScrollLineTest_803128E(void) {
    ScrollCheckResult out = scroll_check_and_nudge_camera(G(Rec_scroll_accumulate_step_srcBlock, R0), R1, R2, R5, R12);
    R0 = out.worldPos;
    R1 = out.passThroughA;
    R2 = out.passThroughB;
    R3 = out.cameraMoveValue;
    R5 = out.viewOwner;
    R12 = out.cameraState;
    RETURN_TO_CALLER();
}

/* ── sub_80312D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
/* generated wrapper: scroll_updateObjectDelta_80311B6 calls its typed function update_scroll_delta directly (C values, no guest registers) */
static inline u32 call_sub_80311B6_sub_80312D0(Rec_scroll_accumulate_step_srcBlock *obj, u32 owner) {
    return (u32)(uintptr_t)update_scroll_delta(obj, G(SpriteViewOwner, owner));
}

SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value);
typedef struct {
    u32 hit_x;
    u32 hit_y;
} call_sub_8030E14_result_sub_80312D0;
/* generated wrapper: battleObject_segmentHitTestOffset_8030E14 calls its typed function segment_line_hit directly (C values, no guest registers) */
static inline call_sub_8030E14_result_sub_80312D0 call_sub_8030E14_sub_80312D0(u32 points, u32 x1, u32 x2, u32 y1,
                                                                               u32 y2, u32 mode) {
    SegmentHit result = segment_line_hit(G(SegmentRefPoints, points), x1, y1, x2, y2, mode, 0);
    return (call_sub_8030E14_result_sub_80312D0){result.x, result.y};
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_sub_80312D0(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

/* Halve a signed camera offset the way the original does: negate, shift right
 * logically by one, negate again. */
static u32 halve_camera_offset(u32 offset) {
    return -(-offset >> 1);
}

/* The probe reaches this many pixels to either side of the reference point;
 * the state bits are the ones the nudge sets. */
enum {
    PROBE_OFFSET_PIXELS = 0x20,
    NUDGE_STATE_BITS = 0x3,
};

/* Values produced by the nudge: the moved camera position and the updated state word. */
typedef struct {
    u32 moved_pos;
    u32 state_word;
} CameraNudgeResult;

/* Update the scroll delta, hit-test a fixed probe at the resulting point,
 * halve the hit offset, and nudge the camera by that amount. */
static CameraNudgeResult camera_nudge(Rec_scroll_accumulate_step_srcBlock *scroll_source, u32 view_owner,
                                      u32 state_word) {
    u32 target = call_sub_80311B6_sub_80312D0(scroll_source, view_owner);

    /* Probe from (0, 0) to (+offset, -offset) in step mode 1 */
    call_sub_8030E14_result_sub_80312D0 probe =
        call_sub_8030E14_sub_80312D0(target, 0, PROBE_OFFSET_PIXELS, 0, -PROBE_OFFSET_PIXELS, 1);

    u32 dx = halve_camera_offset(probe.hit_x);
    u32 dy = halve_camera_offset(probe.hit_y);

    CameraNudgeResult out;
    out.moved_pos = call_camera_moveByDelta_80310B0_sub_80312D0(dx, dy);
    out.state_word = state_word | NUDGE_STATE_BITS;
    return out;
}

/* sub_80312D0: thin adapter. */
Next sub_80312D0(void) {
    /* register form: the callees may overwrite LR and the argument registers, so the
     * caller's return address and the preserved registers are saved here and restored before returning */
    u32 return_addr = LR;
    u32 kept_arg0 = R0, kept_arg1 = R1, kept_arg2 = R2, kept_arg5 = R5;

    CameraNudgeResult out = camera_nudge(G(Rec_scroll_accumulate_step_srcBlock, R0), R5, R12);
    R0 = kept_arg0, R1 = kept_arg1, R2 = kept_arg2, R5 = kept_arg5;
    R3 = out.moved_pos, R12 = out.state_word;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── camera_moveByHalfScrollDelta_8031302 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
/* generated wrapper: sub_8031122 calls its typed function reset_and_project_sprite directly (C values, no guest registers) */
static inline u32 call_sub_8031122_sub_8031302(Rec_scroll_accumulate_step_srcBlock *worldPos, u32 viewOwner) {
    return (u32)(uintptr_t)reset_and_project_sprite(worldPos, G(SpriteViewOwner, viewOwner));
}

typedef struct {
    u32 r0, r1, r4, r6, r7, r8, r9;
} call_camera_computeScrollDelta_8030E8C_result_sub_8031302;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_camera_computeScrollDelta_8030E8C_result_sub_8031302
call_camera_computeScrollDelta_8030E8C_sub_8031302(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_camera_computeScrollDelta_8030E8C_result_sub_8031302){R0, R1, R4, R6, R7, R8, R9};
}

typedef struct {
    u32 r3, r4, r6;
    bool c, v;
} call_camera_moveByDelta_80310B0_result_sub_8031302;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_8031302 call_camera_moveByDelta_80310B0_sub_8031302(u32 r0,
                                                                                                             u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_8031302){R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Camera follow step: probe the scroll position, compute the scroll delta for a fixed
 * setup (offset (0, -0x20), scale 0, mode 1), and move the camera by half of it, with
 * the Y component negated before and after the halving (the original neg/lsr/neg).
 * Returns the new r12 with bits 0-1 set. r3, r8 and r9 are left by the callees. */
static u32 camera_follow_scroll_step(Rec_scroll_accumulate_step_srcBlock *r0_in, u32 r5_in, u32 r12_in) {
    u32 probe = call_sub_8031122_sub_8031302(r0_in, r5_in);

    call_camera_computeScrollDelta_8030E8C_result_sub_8031302 scroll =
        call_camera_computeScrollDelta_8030E8C_sub_8031302(probe, 0, 0x20, 0u - 0x20u, 0, 1);

    u32 moveX = scroll.r0 >> 1;
    u32 moveY = 0u - scroll.r1;
    moveY >>= 1;
    moveY = 0u - moveY;

    call_camera_moveByDelta_80310B0_sub_8031302(moveX, moveY);

    return r12_in | 3u;
}

/* camera_moveByHalfScrollDelta_8031302: the original pops r0-r2 and r5 back to their entry values, so the adapter
 * saves them at entry and writes them back before returning. */
Next camera_moveByHalfScrollDelta_8031302(void) {
    u32 in_r0 = R0, in_r1 = R1, in_r2 = R2, in_r5 = R5;
    R12 = camera_follow_scroll_step(G(Rec_scroll_accumulate_step_srcBlock, in_r0), in_r5, R12);
    R0 = in_r0;
    R1 = in_r1;
    R2 = in_r2;
    R5 = in_r5;
    RETURN_TO_CALLER();
}

/* ── camera_moveByHalvedDelta_8031330 ── */
SpriteScreenBox *reset_and_project_sprite(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner);
TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    TEXTBOX_START_X = 0x20,
    TEXTBOX_START_Y = 0x20,
    TEXTBOX_END_X = 0x40,
    TEXTBOX_END_Y = 0,
    TEXTBOX_RAY_MODE = 1,
    CAMERA_STEP_DONE_BITS = 3
};

/* Project the sprite to the screen, run the text box update against the resulting box,
 * then nudge the camera by half the returned offsets (the x offset is halved as a negated value).
 * Returns the accumulator with its two low bits set; *camera receives the camera move's result. */
static u32 run_textbox_and_camera_step(Rec_scroll_accumulate_step_srcBlock *worldPos, SpriteViewOwner *viewOwner,
                                       u32 accumulator, u32 previousOffsetX, CameraDeltaResult *camera) {
    SpriteScreenBox *box = reset_and_project_sprite(worldPos, viewOwner);

    TextboxRayResult textbox =
        textbox_projectRaysAcrossSegment((const volatile u32 *)box, TEXTBOX_START_X, TEXTBOX_START_Y, TEXTBOX_END_X,
                                         TEXTBOX_END_Y, TEXTBOX_RAY_MODE, previousOffsetX);

    u32 deltaX = 0u - ((0u - textbox.offset_x) >> 1);
    u32 deltaY = textbox.offset_y >> 1;
    *camera = camera_move_by_delta(deltaX, deltaY, textbox.offset_x_or_edge_product, textbox.direction_x);

    return accumulator | CAMERA_STEP_DONE_BITS;
}

/* camera_moveByHalvedDelta_8031330: thin adapter. */
Next camera_moveByHalvedDelta_8031330(void) {
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5;
    CameraDeltaResult camera;
    R12 = run_textbox_and_camera_step(G(Rec_scroll_accumulate_step_srcBlock, r0), G(SpriteViewOwner, r5), R12, R9,
                                      &camera);
    R3 = camera.moved;
    R0 = r0, R1 = r1, R2 = r2, R5 = r5;
    RETURN_TO_CALLER();
}

/* ── camera_recenterAndSetCtrlBits_803135E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *update_scroll_delta(Rec_scroll_accumulate_step_srcBlock *obj, SpriteViewOwner *owner);
LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

/* The line handed to the scroll wedge hit test, and the bits set in the control word afterwards. */
enum {
    RECENTER_LINE_XA = 0,
    RECENTER_LINE_YA = 0x20,
    RECENTER_LINE_XB = 0x40,
    RECENTER_LINE_YB = 0x20,
    RECENTER_TEST_MODE = 1, /* the hit test's single-point mode */
    RECENTER_CTRL_BITS = 3
};

typedef struct {
    CameraDeltaResult move; /* what the camera move leaves for the caller */
    u32 ctrl;               /* control word with the recenter bits set */
} RecenterResult;

/* Recenter the camera: update the object's scroll delta, run it through the wedge
 * hit test, move the camera by half of the result, and return the control word
 * with its two low bits set. */
static RecenterResult recenter_camera_and_set_ctrl_bits(Rec_scroll_accumulate_step_srcBlock *position,
                                                        SpriteViewOwner *owner, u32 ctrl, u32 previousOffsetX) {
    SpriteScreenBox *wedge = update_scroll_delta(position, owner);

    LineWedgeHit hit = hit_test_line_vs_wedge((ScrollWedge *)wedge, RECENTER_LINE_XA, RECENTER_LINE_YA,
                                              RECENTER_LINE_XB, RECENTER_LINE_YB, RECENTER_TEST_MODE, previousOffsetX);

    CameraDeltaResult move =
        camera_move_by_delta(hit.offsetX >> 1, hit.offsetY >> 1, hit.lastProductOrOffsetX, hit.lineDyOrRemainder);

    return (RecenterResult){move, ctrl | RECENTER_CTRL_BITS};
}

/* camera_recenterAndSetCtrlBits_803135E(r0, r5, r12) -> r3, r12; r0, r1, r2, r5 are kept */
Next camera_recenterAndSetCtrlBits_803135E(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2, saved_r5 = R5;
    RecenterResult result = recenter_camera_and_set_ctrl_bits(G(Rec_scroll_accumulate_step_srcBlock, saved_r0),
                                                              G(SpriteViewOwner, saved_r5), R12, R9);
    R3 = result.move.moved, R12 = result.ctrl;
    R0 = saved_r0, R1 = saved_r1;
    R2 = saved_r2, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyFullscreenShakeAndCameraBump_8031388 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);
/* generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 calls its typed function applyShakeOffsetAndProject directly (C values, no guest registers) */
static inline u32 call_battleObject_applyShakeOffsetAndProject_8031136(u32 coords, u32 owner) {
    return applyShakeOffsetAndProject(G(ShakeCoords, coords), G(SpriteViewOwner, owner));
}

typedef struct {
    u32 offsetX, offsetY, segmentLength, segmentX, segmentY, projection;
} call_battleObject_segmentHitTestOffset_8030E14_result;

/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_battleObject_segmentHitTestOffset_8030E14_result call_battleObject_segmentHitTestOffset_8030E14(
    u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_battleObject_segmentHitTestOffset_8030E14_result){R0, R4, R6, R7, R8, R9};
}

typedef struct {
    u32 cameraPosition, scrollX, scrollY;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388;

/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388
call_camera_moveByDelta_80310B0_battleObject_applyFullscreenShakeAndCameraBump_8031388(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388){
        R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

enum { FULLSCREEN_SHAKE_TEST_EXTENT = 0x20, CAMERA_SHAKE_UPDATED = 1 };

/* Project the shaken object and apply the horizontal camera bump for this frame. */
static u32 apply_fullscreen_shake_and_camera_bump(u32 shakeOffset, u32 object, u32 shakeFlags) {
    u32 projected = call_battleObject_applyShakeOffsetAndProject_8031136(shakeOffset, object);

    /* Use the crossing offset from the full-screen segment test. */
    u32 cameraDeltaX =
        call_battleObject_segmentHitTestOffset_8030E14(projected, -1, -1, FULLSCREEN_SHAKE_TEST_EXTENT, 0, 1).offsetX;

    call_camera_moveByDelta_80310B0_battleObject_applyFullscreenShakeAndCameraBump_8031388(cameraDeltaX, 0);

    return shakeFlags | CAMERA_SHAKE_UPDATED;
}

Next battleObject_applyFullscreenShakeAndCameraBump_8031388(void) {
    u32 savedR0 = R0, savedR1 = R1, savedR2 = R2, savedR5 = R5;
    R12 = apply_fullscreen_shake_and_camera_bump(R0, R5, R12);
    R0 = savedR0;
    R1 = savedR1;
    R2 = savedR2;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_setupMessageWindow_80313B0 ── */
/* The message window setup scrolls the camera against a 0x20 by 0x20 window. */
enum {
    MESSAGE_WINDOW_SIZE = 0x20,
    SCROLL_MODE_IGNORE_PREVIOUS_POINT = 1 /* no check of the previous position */
};

SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);
ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

/* Values the message window setup computes for the caller. */
typedef struct {
    u32 camera_move_value, request_flags;
} MessageWindowOutputs;

/* Start the message window's camera scroll: accumulate a scroll step for the position,
 * compute the scroll delta for a message-sized window, move the camera by that delta,
 * and set bit 0 of the request flags. */
static MessageWindowOutputs battle_setupMessageWindow(Rec_scroll_accumulate_step_srcBlock *position,
                                                      SpriteViewOwner *owner, u32 previous_delta_x, u32 request_flags) {
    MessageWindowOutputs out;

    /* The step returns the address of the bounds to correct against, as a u32. */
    const CameraBounds *bounds = (const CameraBounds *)scroll_accumulate_step(position, owner);
    ScrollDelta delta = camera_scroll_delta(bounds, MESSAGE_WINDOW_SIZE, MESSAGE_WINDOW_SIZE, 0, MESSAGE_WINDOW_SIZE,
                                            SCROLL_MODE_IGNORE_PREVIOUS_POINT, previous_delta_x);
    /* The last two arguments are only handed back, and nobody reads them here. */
    CameraDeltaResult moved = camera_move_by_delta(delta.delta_x, 0, 0, 0);

    out.camera_move_value = moved.moved;
    out.request_flags = request_flags | 1;
    return out;
}

Next battle_setupMessageWindow_80313B0(void) {
    MessageWindowOutputs out =
        battle_setupMessageWindow(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5), R9, R12);
    R3 = out.camera_move_value;
    R12 = out.request_flags;
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_80313D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);
/* generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 calls its typed function applyShakeOffsetAndProject directly (C values, no guest registers) */
static inline u32 call_battleObject_applyShakeOffsetAndProject_8031136_battle_runTextboxUpdateAndSetStateBit1_80313D4(
    u32 coords, u32 owner) {
    return applyShakeOffsetAndProject(G(ShakeCoords, coords), G(SpriteViewOwner, owner));
}

typedef struct {
    u32 cameraDelta, updateWork, updateMode, scrollWork, horizontalOffset, verticalOffset;
} call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4;

/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4
call_battle_runTextboxUpdateAndSetStateBit1_8030F04_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r2,
                                                                                                   u32 r3, u32 r4,
                                                                                                   u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4){
        R1, R4, R6, R7, R8, R9};
}

typedef struct {
    u32 cameraPosition, scrollOffset, scaledDelta;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4;

/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4
call_camera_moveByDelta_80310B0_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4){
        R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

enum { BATTLE_TEXTBOX_UPDATE_SIZE = 0x20, BATTLE_STATE_TEXTBOX_UPDATED = 1 << 1 };

static const u32 BATTLE_TEXTBOX_FILL_VALUE = 0xFFFFFFFFu;

/* Apply the object's shake offset, update the textbox and run the camera
 * redraw pass before marking the textbox update complete. */
static u32 battle_runTextboxUpdateAndSetStateBit1(u32 projectionInput, u32 object, u32 stateFlags) {
    u32 projectedPosition =
        call_battleObject_applyShakeOffsetAndProject_8031136_battle_runTextboxUpdateAndSetStateBit1_80313D4(
            projectionInput, object);

    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4 textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04_battle_runTextboxUpdateAndSetStateBit1_80313D4(
            projectedPosition, BATTLE_TEXTBOX_UPDATE_SIZE, 0, BATTLE_TEXTBOX_FILL_VALUE, BATTLE_TEXTBOX_FILL_VALUE, 1);

    call_camera_moveByDelta_80310B0_battle_runTextboxUpdateAndSetStateBit1_80313D4(0, textbox.cameraDelta);

    return stateFlags | BATTLE_STATE_TEXTBOX_UPDATED;
}

/* battle_runTextboxUpdateAndSetStateBit1_80313D4 (r0 r5 r12 lr -> r0 r1 r2 r3 r5 r12) */
Next battle_runTextboxUpdateAndSetStateBit1_80313D4(void) {
    u32 savedR0 = R0, savedR1 = R1, savedR2 = R2, savedR5 = R5;
    R12 = battle_runTextboxUpdateAndSetStateBit1(R0, R5, R12);
    R0 = savedR0;
    R1 = savedR1;
    R2 = savedR2;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_scrollTickStepOrStop_80313FC ── */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);
LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 limits_in, u32 y_in);

enum {
    /* extent of the wedge hit test (used for three of its line coordinates) */
    WEDGE_HIT_EXTENT = 0x20,
    /* hit-test mode that checks only the first point */
    WEDGE_TEST_SINGLE_POINT = 1,
    /* bit 1 of the status flags: the scroll has arrived at its target */
    SCROLL_ARRIVED_FLAG = 2,
};

/* battle_scrollTickStepOrStop_80313FC (080313FC): advance the scroll step, hit-test
 * the scroll wedge, move the camera, and set the arrived flag in the status flags. */
typedef struct {
    CameraDeltaResult camera;
    u32 statusFlags;
} battle_scrollTickResult;

static battle_scrollTickResult battle_scrollTickStepOrStop(Rec_scroll_accumulate_step_srcBlock *scrollInput,
                                                           SpriteViewOwner *scrollObject, u32 statusFlags,
                                                           u32 previousOffsetX) {
    battle_scrollTickResult out;

    /* Advance the scroll and test the new position against the wedge */
    SpriteScreenBox *wedge = scroll_accumulate_step(scrollInput, scrollObject);
    LineWedgeHit wedgeHit = hit_test_line_vs_wedge((ScrollWedge *)wedge, 0, WEDGE_HIT_EXTENT, WEDGE_HIT_EXTENT,
                                                   WEDGE_HIT_EXTENT, WEDGE_TEST_SINGLE_POINT, previousOffsetX);

    /* Move the camera by the hit test's vertical offset only */
    out.camera = camera_move_by_delta(0, wedgeHit.offsetY, wedgeHit.lastProductOrOffsetX, wedgeHit.lineDyOrRemainder);

    out.statusFlags = statusFlags | SCROLL_ARRIVED_FLAG;
    return out;
}

Next battle_scrollTickStepOrStop_80313FC(void) {
    u32 scrollInput = R0, callerArg1 = R1, callerArg2 = R2, scrollObject = R5;
    battle_scrollTickResult res =
        battle_scrollTickStepOrStop(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, R5), R12, R9);
    R0 = scrollInput, R1 = callerArg1, R2 = callerArg2, R5 = scrollObject;
    R3 = res.camera.moved;
    R12 = res.statusFlags;
    RETURN_TO_CALLER();
}

/* ── camera_edgeScrollTwoPass_8031420 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);
/* generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 calls its typed function applyShakeOffsetAndProject directly (C values, no guest registers) */
static inline u32 call_sub_8031136(u32 coords, u32 owner) {
    return applyShakeOffsetAndProject(G(ShakeCoords, coords), G(SpriteViewOwner, owner));
}

SegmentHit segment_line_hit(SegmentRefPoints *points, u32 x1, u32 y1, u32 x2, u32 y2, u32 mode, u32 carried_value);
/* generated wrapper: battleObject_segmentHitTestOffset_8030E14 calls its typed function segment_line_hit directly (C values, no guest registers) */
static inline u32 call_sub_8030E14(u32 points, u32 x1, u32 x2, u32 y1, u32 y2, u32 mode) {
    return segment_line_hit(G(SegmentRefPoints, points), x1, y1, x2, y2, mode, 0).x;
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
/* generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 calls its typed function textbox_projectRaysAcrossSegment directly (C values, no guest registers) */
static inline u32 call_sub_8030F04(u32 *box, u32 end_y, u32 start_y, u32 start_x, u32 end_x, u32 mode) {
    return textbox_projectRaysAcrossSegment(box, start_x, start_y, end_x, end_y, mode, 0).offset_y;
}

/* Camera edge-scroll driver (camera_edgeScrollTwoPass_8031420).
 *
 * Scrolls the camera off the edge of one map and into the next, in two passes.
 * Each pass re-anchors the camera with battleObject_applyShakeOffsetAndProject_8031136, asks for a scroll delta
 * (battleObject_segmentHitTestOffset_8030E14 for the first pass, battle_runTextboxUpdateAndSetStateBit1_8030F04 for the second), applies it
 * with camera_moveByDelta_80310B0, and folds the move's status flag (r3) into
 * the caller's r12 accumulator: bit 0 from the first pass, bit 1 from the
 * second. If the first move reports status 1 the routine returns immediately
 * and skips the second pass.
 *
 * r0/r1/r2/r5 are preserved across the whole routine (the original saves and
 * pops them); r3 ends up holding the last move's status flag. r4/r6 and the
 * condition flags are scratch.
 */

/* Everything the routine leaves behind: r0/r1/r2/r5 unchanged from entry,
 * r3 = status of the last camera move, r12 = accumulated status bits. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r12;
} EdgeScrollResult;

static EdgeScrollResult camera_edge_scroll(u32 r0, u32 r1, u32 r2, u32 r5, u32 r12) {
    EdgeScrollResult out;

    /* Pass 1: re-anchor, then request a scroll with extents
     * (x = -1, y = -1, width 0x20, height 0, layer 0) and apply it. */
    u32 anchor = call_sub_8031136(r0, r5);
    u32 delta0 = call_sub_8030E14(anchor, -1, -1, 0x20, 0, 0);
    u32 move0 = call_camera_moveByDelta_80310B0(delta0, 0);

    r12 |= move0;

    out.r0 = r0;
    out.r1 = r1;
    out.r2 = r2;
    out.r5 = r5;
    out.r3 = move0;
    out.r12 = r12;

    /* Status 1 after the first move: the scroll is complete, stop here. */
    if (move0 == 1) {
        return out;
    }

    /* Pass 2: re-anchor again, then request the opposite scroll
     * (x = 0x20, y = 0, width -1, height -1, layer 0) and apply it. */
    anchor = call_sub_8031136(r0, r5);
    u32 delta1 = call_sub_8030F04(G(u32, anchor), 0x20, 0, -1, -1, 0);
    u32 move1 = call_camera_moveByDelta_80310B0(0, delta1);

    out.r3 = move1;
    out.r12 = r12 | (move1 << 1);
    return out;
}

/* camera_edgeScrollTwoPass_8031420(r0, r5 = camera anchor, r12 = status accumulator)
 *   -> r0 r1 r2 r5 unchanged, r3 = last move status, r12 = accumulated bits */
Next camera_edgeScrollTwoPass_8031420(void) {
    EdgeScrollResult out = camera_edge_scroll(R0, R1, R2, R5, R12);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.r5;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battle_camScrollTwoPass_8031478 ── */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
/* generated wrapper: camera_computeScrollDelta_8030E8C calls its typed function camera_scroll_delta directly (C values, no guest registers) */
static inline u32 call_sub_8030E8C(u32 bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode) {
    return camera_scroll_delta(G(CameraBounds, bounds), pos_a, pos_b, ref_a, ref_b, mode, 0).delta_x;
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_sub_8031478(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

u32 applyShakeOffsetAndProject(ShakeCoords *coords, SpriteViewOwner *owner);

TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box, u32 start_x, u32 start_y, u32 end_x,
                                                  u32 end_y, u32 mode, u32 previous_offset_x);
/* generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 calls its typed function textbox_projectRaysAcrossSegment directly (C values, no guest registers) */
static inline u32 call_sub_8030F04_sub_8031478(u32 box, u32 end_y, u32 start_y, u32 start_x, u32 end_x, u32 mode) {
    return textbox_projectRaysAcrossSegment(G(u32, box), start_x, start_y, end_x, end_y, mode, 0).offset_y;
}

/* Two-pass camera scroll used during battle transitions.
 * Pass 1 nudges the camera horizontally; pass 2 (only if the horizontal move != 1)
 * nudges it vertically. The scroll bits accumulate the results of both moves. */

enum {
    /* vertical boundary line of the horizontal pass */
    BOUNDARY_LINE_X = 0x20,
    BOUNDARY_LINE_END_Y = 0x20,
    /* end of the segment the vertical pass casts rays across */
    SEGMENT_END_Y = 0x20,
};

typedef struct {
    u32 last_move;
    u32 scroll_bits;
} cam_scroll_result_t;

static cam_scroll_result_t two_pass_cam_scroll(Rec_scroll_accumulate_step_srcBlock *coords, SpriteViewOwner *owner,
                                               u32 scroll_bits) {
    /* Pass 1: accumulate the scroll step, then nudge the camera horizontally (dy = 0). */
    u32 bounds = (uintptr_t)scroll_accumulate_step(coords, owner);
    u32 delta_x = call_sub_8030E8C(bounds, BOUNDARY_LINE_X, BOUNDARY_LINE_X, 0, BOUNDARY_LINE_END_Y, 0);
    u32 horizontal_move = call_camera_moveByDelta_80310B0_sub_8031478(delta_x, 0);

    /* Fold the horizontal result (shift 0) into the accumulated mask. */
    scroll_bits |= horizontal_move;

    /* If the horizontal result is exactly one, skip the vertical pass. */
    if (horizontal_move == 1) {
        return (cam_scroll_result_t){.last_move = horizontal_move, .scroll_bits = scroll_bits};
    }

    /* Pass 2: apply the shake offset, then nudge the camera vertically (dx = 0). */
    u32 box = applyShakeOffsetAndProject((ShakeCoords *)coords, owner);
    u32 delta_y = call_sub_8030F04_sub_8031478(box, SEGMENT_END_Y, 0, -1, -1, 0);
    u32 vertical_move = call_camera_moveByDelta_80310B0_sub_8031478(0, delta_y);

    /* Fold the vertical result (shift 1) into the mask. */
    scroll_bits |= vertical_move << 1;

    return (cam_scroll_result_t){.last_move = vertical_move, .scroll_bits = scroll_bits};
}

/* battle_camScrollTwoPass_8031478(r0, r5, r12) -> r0 r1 r2 r3 r5 r12
 * r0, r1, r2, r5 are preserved (saved/restored via stack in the original).
 * r3, r12 are computed by the two-pass scroll. */
Next battle_camScrollTwoPass_8031478(void) {
    u32 s0 = R0, s1 = R1, s2 = R2, s5 = R5;
    cam_scroll_result_t res =
        two_pass_cam_scroll(G(Rec_scroll_accumulate_step_srcBlock, s0), G(SpriteViewOwner, s5), R12);
    R0 = s0, R1 = s1, R2 = s2, R5 = s5, R3 = res.last_move, R12 = res.scroll_bits;
    RETURN_TO_CALLER();
}

/* ── battle_scrollStep_80314CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_battleObject_applyShakeOffsetAndProject_8031136_battle_scrollStep_80314CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct {
    u32 r0, r4, r6, r7, r8, r9;
} call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC;
/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC
call_battleObject_segmentHitTestOffset_8030E14_battle_scrollStep_80314CC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5,
                                                                         u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC){R0, R4, R6, R7, R8, R9};
}

typedef struct {
    u32 r3, r4, r6;
    bool v;
} call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC
call_camera_moveByDelta_80310B0_battle_scrollStep_80314CC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC){R3, R4, R6, OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_battle_scrollAccumulateStep_8031176_battle_scrollStep_80314CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct {
    u32 r1, r4, r6, r7, r8, r9;
} call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollStep_80314CC;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollStep_80314CC
call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollStep_80314CC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollStep_80314CC){R1, R4, R6, R7, R8, R9};
}

/* battle_scrollStep_80314CC (0x080314CC), with its shared tail entered at loc_803150E. The original
 * pushes r0, r1, r2 and r5 at entry and pops them before returning, so the adapter writes the entry
 * values back. The shared tail at loc_803150E pops the frame itself. */

typedef struct {
    u32 a;
    u32 b;
    u32 nz;
} CmpOperands_battle_scrollStep_80314CC;

static CmpOperands_battle_scrollStep_80314CC cmp_operands_for_flags_battle_scrollStep_80314CC(u32 result, bool carry,
                                                                                              bool overflow) {
    CmpOperands_battle_scrollStep_80314CC o;

    o.a = overflow ? (carry ? 0x80000000u : 0x7FFFFFFFu) : carry;
    o.b = overflow ? (carry ? 1u : 0xFFFFFFFFu) : !carry;
    o.nz = result;
    return o;
}

/* One camera step: the camera's r3, r4, r6 and its V flag. */
typedef struct {
    u32 r3, r4, r6;
    bool v;
} CameraOut;

static CameraOut camera_move(u32 r0, u32 r1) {
    call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC cam =
        call_camera_moveByDelta_80310B0_battle_scrollStep_80314CC(r0, r1);
    CameraOut c;
    c.r3 = cam.r3;
    c.r4 = cam.r4;
    c.r6 = cam.r6;
    c.v = cam.v;
    return c;
}

/* Shared tail, also entered directly at loc_803150E: camera step with r0 = 0 and r1 = the wedge's r1,
 * then scroll_bits |= r3 << 1. */
typedef struct {
    u32 r3, r4, r6, scroll_bits;
    CmpOperands_battle_scrollStep_80314CC flags;
} TailResult;

static TailResult scroll_tail(u32 wedge_r1, u32 scroll_bits) {
    CameraOut cam = camera_move(0, wedge_r1);
    bool carry = ((cam.r3 >> 31) & 1) != 0;
    TailResult t;

    t.r3 = cam.r3;
    t.r4 = cam.r4;
    t.r6 = cam.r6;
    t.scroll_bits = scroll_bits | (cam.r3 << 1);
    t.flags = cmp_operands_for_flags_battle_scrollStep_80314CC(t.scroll_bits, carry, cam.v);
    return t;
}

/* Everything battle_scrollStep_80314CC leaves in registers. */
typedef struct {
    u32 r3, r4, r6, r7, r8, r9, scroll_bits;
} StepResult;

static StepResult battle_scroll_step(u32 entry_r0, u32 entry_r5, u32 scroll_bits) {
    StepResult s;

    /* Shake the object, hit-test its segment, then step the camera. */
    u32 shaken = call_battleObject_applyShakeOffsetAndProject_8031136_battle_scrollStep_80314CC(entry_r0, entry_r5);
    call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC seg =
        call_battleObject_segmentHitTestOffset_8030E14_battle_scrollStep_80314CC(shaken, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x20,
                                                                                 0, 0);
    CameraOut first = camera_move(seg.r0, 0);
    u32 bits = scroll_bits | first.r3;

    s.r7 = seg.r7;
    s.r8 = seg.r8;
    s.r9 = seg.r9;

    if (first.r3 == 1) {
        /* The camera reports 1, so there is no sweep. cmp r3, #1 leaves N=0 Z=1 C=1 V=0. */
        s.r3 = first.r3;
        s.r4 = first.r4;
        s.r6 = first.r6;
        s.scroll_bits = bits;
        return s;
    }

    /* Sweep the scroll line against the wedge, then run the shared tail. */
    u32 scrolled = call_battle_scrollAccumulateStep_8031176_battle_scrollStep_80314CC(entry_r0, entry_r5);
    call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollStep_80314CC hit =
        call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollStep_80314CC(scrolled, 0, 0x20, 0x20, 0x20, 0);
    TailResult tail = scroll_tail(hit.r1, bits);

    s.r3 = tail.r3;
    s.r4 = tail.r4;
    s.r6 = tail.r6;
    s.r7 = hit.r7;
    s.r8 = hit.r8;
    s.r9 = hit.r9;
    s.scroll_bits = tail.scroll_bits;
    return s;
}

/* battle_scrollStep_80314CC (0x080314CC) */
Next battle_scrollStep_80314CC(void) {
    /* The original pops r0, r1, r2 and r5 back to their entry values before returning. */
    u32 entry_r0 = R0, entry_r1 = R1, entry_r2 = R2, entry_r5 = R5;
    StepResult s = battle_scroll_step(R0, R5, R12);
    R3 = s.r3, R4 = s.r4, R6 = s.r6, R7 = s.r7, R8 = s.r8, R9 = s.r9, R12 = s.scroll_bits;
    R0 = entry_r0, R1 = entry_r1, R2 = entry_r2, R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* loc_803150E: entered after the wedge sweep, with r1 and r12 live. The code after it pops
 * {r0, r1, r2, r5} from the frame the head pushed, then returns through the saved lr. */
Next loc_803150E(void) {
    TailResult t = scroll_tail(R1, R12);
    R3 = t.r3, R4 = t.r4, R6 = t.r6, R12 = t.scroll_bits;
    SET_FLAGS_CMP(t.flags.a, t.flags.b);
    SET_FLAGS_NZ(t.flags.nz);
    RETURN_POP_FRAME(0x27);
}

/* ── battle_scrollAdvanceByPanelStep_8031520 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteScreenBox *scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, SpriteViewOwner *owner);

ScrollDelta camera_scroll_delta(const CameraBounds *bounds, u32 pos_a, u32 pos_b, u32 ref_a, u32 ref_b, u32 mode,
                                u32 previous_delta_x);
/* generated wrapper: camera_computeScrollDelta_8030E8C calls its typed function camera_scroll_delta directly (C values, no guest registers) */
static inline u32 call_camera_computeScrollDelta_8030E8C_battle_scrollAdvanceByPanelStep_8031520(u32 bounds, u32 pos_a,
                                                                                                 u32 pos_b, u32 ref_a,
                                                                                                 u32 ref_b, u32 mode) {
    return camera_scroll_delta(G(CameraBounds, bounds), pos_a, pos_b, ref_a, ref_b, mode, 0).delta_x;
}

CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in);
/* generated wrapper: camera_moveByDelta_80310B0 calls its typed function camera_move_by_delta directly (C values, no guest registers) */
static inline u32 call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(u32 dx_raw, u32 dy_raw) {
    return camera_move_by_delta(dx_raw, dy_raw, 0, 0).moved;
}

LineWedgeHit hit_test_line_vs_wedge(ScrollWedge *wedge, u32 xA, u32 yA, u32 xB, u32 yB, u32 testMode,
                                    u32 previousOffsetX);
/* generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C calls its typed function hit_test_line_vs_wedge directly (C values, no guest registers) */
static inline u32 call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollAdvanceByPanelStep_8031520(u32 wedge,
                                                                                                       u32 xA, u32 yA,
                                                                                                       u32 xB, u32 yB,
                                                                                                       u32 testMode) {
    return hit_test_line_vs_wedge(G(ScrollWedge, wedge), xA, yA, xB, yB, testMode, 0).offsetY;
}

/* What the panel-step scroll reports to its caller. */
typedef struct {
    u32 lastMoveFlag; /* flag of the last camera move made */
    u32 hitMask;      /* the caller's mask with the move flags added */
} ScrollStepResult;

#define PANEL_STEP_PX 0x20 /* one battle panel is 32 px */

/* Advance the camera by one panel step against collision, adding each move's flag to the hit mask. */
static ScrollStepResult advance_scroll_by_panel_step(Rec_scroll_accumulate_step_srcBlock *srcBlock,
                                                     SpriteViewOwner *owner, u32 hitMask) {
    ScrollStepResult result;
    u32 scrollStep;
    u32 deltaX;
    u32 offsetY;
    u32 moveFlag;

    /* First move: scroll by the collision-adjusted delta of the accumulated step. */
    scrollStep = (uintptr_t)scroll_accumulate_step(srcBlock, owner);
    deltaX = call_camera_computeScrollDelta_8030E8C_battle_scrollAdvanceByPanelStep_8031520(
        scrollStep, PANEL_STEP_PX, PANEL_STEP_PX, 0, PANEL_STEP_PX, 0);
    moveFlag = call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(deltaX, 0);
    hitMask |= moveFlag;

    /* Unless the first move's flag is 1, also move by the wedge hit-test offset. */
    if (moveFlag != 1) {
        scrollStep = (uintptr_t)scroll_accumulate_step(srcBlock, owner);
        offsetY = call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollAdvanceByPanelStep_8031520(
            scrollStep, 0, PANEL_STEP_PX, PANEL_STEP_PX, PANEL_STEP_PX, 0);
        moveFlag = call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(0, offsetY);
        hitMask |= moveFlag << 1;
    }

    result.lastMoveFlag = moveFlag;
    result.hitMask = hitMask;
    return result;
}

/* battle_scrollAdvanceByPanelStep_8031520(r0, r5, r12) -> r0 r1 r2 r3 r5 r12 */
Next battle_scrollAdvanceByPanelStep_8031520(void) {
    u32 owner = R5;
    ScrollStepResult res =
        advance_scroll_by_panel_step(G(Rec_scroll_accumulate_step_srcBlock, R0), G(SpriteViewOwner, owner), R12);
    R3 = res.lastMoveFlag;
    R5 = owner;
    R12 = res.hitMask;
    RETURN_TO_CALLER();
}

/* ── battleObject_isHitByPanelRectangle_8031570 ── */
/* Panel-rectangle hit test (bn6f 0x08031570). The object's two stored extents are
 * scaled by the rectangle's width and height and offset by the cross term. The
 * object counts as hit when the total is negative. */

/* Sign test: a negative total means the object overlaps the rectangle. */
static u32 panel_hit_verdict(u32 total) {
    return (s32)total < 0 ? 1 : 0;
}

/* Fall-through of the sign test (mov r0, #1): the object is hit. */
static u32 panel_hit_result(void) {
    return 1;
}

/* Shared tail, entered at loc_8031584: edgeA = r3, edgeB = r4, cross = r5. */
static PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 panel_hit_tail(u32 edgeA, u32 edgeB, u32 cross) {
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out = {0};
    out.edgeB = edgeB;
    out.edgeSum = edgeA + edgeB;
    out.total = cross + out.edgeSum;
    out.hit = panel_hit_verdict(out.total);
    return out;
}

/* Head of battleObject_isHitByPanelRectangle_8031570: r0 = object, r2 = ya,
 * r3 = yb, r4 = xa, r5 = xb. Computes the rectangle deltas and cross term,
 * then the shared tail does the rest. */
PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb) {
    u32 dx = xb - xa;
    u32 dy = ya - yb;
    u32 cross = yb * xa - ya * xb;
    u32 edgeA = obj->unk_00 * dx;
    u32 edgeB = obj->unk_04 * dy;
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out = panel_hit_tail(edgeA, edgeB, cross);
    out.cross = cross;
    out.dx = dx;
    out.dy = dy;
    return out;
}

/* Entry at battleObject_isHitByPanelRectangle_8031570 */
Next battleObject_isHitByPanelRectangle_8031570(void) {
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out =
        battleObject_panelHitHead(G(Rec_battleObject_panelHitHead_obj, R0), R2, R3, R4, R5);
    R0 = out.hit, R2 = out.cross, R3 = out.edgeSum, R4 = out.edgeB, R5 = out.total, R6 = out.dx, R7 = out.dy;
    RETURN_TO_CALLER();
}

/* Entry at loc_8031584: r3 = edgeA, r4 = edgeB, r5 = cross */
Next loc_8031584(void) {
    PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 out = panel_hit_tail(R3, R4, R5);
    R0 = out.hit, R3 = out.edgeSum, R5 = out.total;
    SET_FLAGS_CMP(out.total, 0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Entry at loc_8031588: r5 = total */
Next loc_8031588(void) {
    R0 = panel_hit_verdict(R5);
    SET_FLAGS_CMP(R5, 0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Entry at loc_803158C: unconditional hit */
Next loc_803158C(void) {
    R0 = panel_hit_result();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── math_pointCrossHalfPlaneTest_8031594 ── */
/* Results of the half-plane test: the verdict plus the intermediate values the caller reads back. */

/* Tests a point (x first, then y) against the line described by
 * (line_p, line_q, line_r, line_s). The point is inside when the sum of the
 * cross term and the dot term is negative. */
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
    struct HalfPlaneTest test;

    test.span_s_r = line_s - line_r;
    test.span_p_q = line_p - line_q;
    test.cross = line_q * line_r - line_p * line_s;

    u32 x = point[0];
    u32 y = point[1];
    test.y_term = y * test.span_p_q;
    test.dot = x * test.span_s_r + test.y_term;

    /* The sign of the sum decides which side of the line the point is on. */
    test.inside = ((s32)(test.cross + test.dot) < 0) ? 1 : 0;
    return test;
}

Next math_pointCrossHalfPlaneTest_8031594(void) {
    struct HalfPlaneTest t = half_plane_test(G(u32, R0), R2, R3, R4, R5);
    R0 = t.inside;
    RETURN_TO_CALLER();
}

/* ── textbox_computeCursorBlinkAdvance_80315B8 ── */
/* Shared tail of textbox_computeCursorBlinkAdvance_80315B8 (entered at loc_80315CC).
 * r3 = a*r6 and r4 = b*r7 on entry, r5 = cross term. Computes the blink advance
 * sum and reports whether it is positive (r0 = 1) or not (r0 = 0). The caller
 * sets the flags from r5 (cmp r5, #0) and from r0 (mov). */

static CursorBlinkRegs cursor_blink_advance_tail(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    CursorBlinkRegs out;
    r3 = r3 + r4;
    r5 = r5 + r3;
    if ((s32)r5 > 0) {
        out.above_zero = 1;
    } else {
        out.above_zero = 0;
    }
    out.r2 = r2;
    out.r3 = r3;
    out.r4 = r4;
    out.r5 = r5;
    out.r6 = r6;
    out.r7 = r7;
    return out;
}

/* Head of textbox_computeCursorBlinkAdvance_80315B8: r0 = cursor pointer,
 * r2/r3 = cursor position, r4/r5 = target position. Loads the two cursor
 * deltas from memory and runs the shared tail. */
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5) {
    u32 r6 = r5 - r4;
    u32 r7 = r2 - r3;
    u32 cross = (r3 * r4) - (r2 * r5);
    u32 a = cursor->unk_00;
    u32 b = cursor->unk_04;
    return cursor_blink_advance_tail(cross, a * r6, b * r7, cross, r6, r7);
}

Next textbox_computeCursorBlinkAdvance_80315B8(void) {
    CursorBlinkRegs out = cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, R0), R2, R3, R4, R5);
    R0 = out.above_zero, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* Entry at loc_80315CC: r2..r7 as the caller left them (r3/r4 already products). */
Next loc_80315CC(void) {
    CursorBlinkRegs out = cursor_blink_advance_tail(R2, R3, R4, R5, R6, R7);
    R0 = out.above_zero, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    SET_FLAGS_CMP(out.r5, 0);
    SET_FLAGS_NZ(out.above_zero);
    RETURN_TO_CALLER();
}

/* ── math_pointLeftOfLineTest_80315DC ── */
/* Result of the point-versus-line test. */

/* Tests whether the point (x, then y) lies left of the line from (x1, y1) to
 * (x2, y2). The sign of the test is taken as signed. */
PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2) {
    PointLineTest test;
    u32 px;
    u32 py;

    test.dx = x2 - x1;
    test.dy = y2 - y1;
    test.cross = y1 * x1 - y2 * x2;

    px = point[0];
    py = point[1];
    test.pyDy = py * test.dy;
    test.dotTerm = px * test.dx + test.pyDy;

    test.leftOfLine = (s32)(test.cross + test.dotTerm) > 0;
    return test;
}

Next math_pointLeftOfLineTest_80315DC(void) {
    PointLineTest t = math_point_left_of_line(G(u32, R0), R2, R3, R4, R5);
    R0 = t.leftOfLine;
    RETURN_TO_CALLER();
}

/* ── coordEvent_setHalfwordAndDataPointer_8031600 ── */
enum { TEXT_COMMAND_SIZE = 4, TEXT_PRINTER_END_BYTE = 0xFE };

/* Queue the command operand and mark the text printer idle. */
void text_printer_queue_end_command(const u32 *command, u32 cursor, u16 *operand, u32 *next_cursor, u8 *first_marker,
                                    u8 *second_marker) {
    u32 entry = *command;

    *operand = entry;
    *next_cursor = cursor + TEXT_COMMAND_SIZE;
    *first_marker = TEXT_PRINTER_END_BYTE;
    *second_marker = TEXT_PRINTER_END_BYTE;
}

Next coordEvent_setHalfwordAndDataPointer_8031600(void) {
    text_printer_queue_end_command(G(u32, R0), R0, G(u16, A_word_2011A24), G(u32, A_dword_2011A20),
                                   G(u8, A_byte_2011A26), G(u8, A_byte_2011A27));
    RETURN_TO_CALLER();
}

/* ── checkZCoordModifiers_8031612 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r3;
} call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612
call_getOWObjectGridCellIndex_80316F8_checkZCoordModifiers_8031612(u32 r0, Rec_dword_2011A20 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    return (call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612){R1, R3};
}

typedef struct {
    u32 r2;
    Rec_check_z_coord_modifiers_best *r3;
} call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612
call_findFirstEntryWithId_8030B1E_checkZCoordModifiers_8031612(u32 r1, Rec_dword_2011A20 *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612){
        R2, G(Rec_check_z_coord_modifiers_best, R3)};
}

/* register form: The modifier handlers use the scan registers as arguments
 * and return multiple registers and flags directly to the caller. */
static void call_z_modifier_handler(u32 object, u32 cell, u32 entry, u32 modifier, u32 lastModifier, u32 type) {
    u32 offset = type * 4;
    u32 handler = LD32(A_dword_8031690 + offset);

    R0 = object;
    R1 = cell;
    R2 = entry;
    R3 = modifier;
    R4 = handler;
    R5 = A_dword_2011A20;
    R6 = offset;
    R7 = lastModifier;
    LR = 0x08031676;
    SET_FLAGS_ADD(A_dword_8031690, offset);
    GUEST_CALL_ADDR(handler);
}

/* register form: Preserve the saved registers across the indirect handler
 * and leave its variable register and flag results intact. */
s32 check_z_coord_modifiers(u32 object) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9, saved12 = R12;
    Rec_dword_2011A20 *grid = &dword_2011A20;

    ST32(A_dword_200F3D0, object);

    u32 cell = call_getOWObjectGridCellIndex_80316F8_checkZCoordModifiers_8031612(object, grid).r1;
    call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612 first =
        call_findFirstEntryWithId_8030B1E_checkZCoordModifiers_8031612(cell, grid);

    u32 entry = first.r2;
    Rec_check_z_coord_modifiers_best *best = first.r3;
    Rec_check_z_coord_modifiers_best *lastModifier = 0;
    u32 type = 0xFF;

    if (entry != 0) {
        best = 0;

        /* Choose the highest modifier at or below the object's height.
         * The last entry wins when heights are equal. */
        while (LD16(entry) == cell) {
            lastModifier = G(Rec_check_z_coord_modifiers_best, LD32((u32)(uintptr_t)grid) + LD16(entry + 2));
            s32 height = (s32)LDS8((u32)(uintptr_t)lastModifier);
            s32 objectHeight = (s32)LDS16(object + 0xA);

            if (objectHeight >= height && (best == 0 || (s32)LDS8((u32)(uintptr_t)best) <= height)) {
                best = lastModifier;
            }

            entry += 4;
        }

        if (best != 0) {
            ST32(A_dword_2011A34, (u32)(uintptr_t)best);
            type = LD8((u32)(uintptr_t)best + 3);
        }
    }

    if (type != 0xFF) {
        call_z_modifier_handler(object, cell, entry, (u32)(uintptr_t)best, (u32)(uintptr_t)lastModifier, type);
    } else {
        /* All no-handler paths end with an equal comparison. */
        R0 = 0;
        R1 = 0;
        R2 = entry;
        R3 = (u32)(uintptr_t)best;
        SET_FLAGS_CMP(0, 0);
    }

    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    R8 = saved8;
    R9 = saved9;
    R12 = saved12;
    return (s32)R0; /* the height the handler gives */
}

Next checkZCoordModifiers_8031612(void) {
    check_z_coord_modifiers(R0);
    RETURN_TO_CALLER();
}

/* ── getOWObjectGridCellIndex_80316F8 ── */
#define GRID_TILE_SHIFT 3
#define GRID_TILE_MASK  7

/* An overworld object's position, layout as this function uses it: the pixel coordinates. */
typedef struct {
    u8 pad_00[oOWObjectCoords_X];
    s16 x;
    u8 pad_after_x[oOWObjectCoords_Y - oOWObjectCoords_X - sizeof(s16)];
    s16 y;
} OWObjectGridCoords;

/* The grid's cell index, in a gap of OverworldMapObject; layout as this function uses it. */
typedef struct {
    u8 pad_00[oUnk_Ex2011a20_Unk_08];
    u16 cellIndex; /* cell under the object */
} OWGridCellSlot;

typedef struct {
    u32 cellIndex;
    u32 tileMask; /* the original also hands the tile mask back to the caller */
} GridCellResult;

/* Find the grid cell under an overworld object. The grid is centred on the
 * origin, so half its width/height (in tiles) is added to the object's tile
 * position. Stores the cell index and the object's tile-aligned position in `grid`. */
static GridCellResult update_ow_object_grid_cell(const OWObjectGridCoords *coords, OverworldMapObject *grid) {
    OWGridCellSlot *slot = (OWGridCellSlot *)grid;

    s32 tileX = coords->x >> GRID_TILE_SHIFT;
    s32 tileY = coords->y >> GRID_TILE_SHIFT;

    u32 halfHeight = grid->Param4 >> 1; /* grid height */
    u32 halfWidth = grid->Param3 >> 1;  /* grid width */

    u32 row = tileY + halfHeight;
    u32 column = tileX + halfWidth;
    u32 rowStride = halfWidth << 1; /* width with its low bit cleared */
    slot->cellIndex = row * rowStride + column;

    /* remember the top-left corner of the object's current tile */
    s32 x = coords->x;
    s32 y = coords->y;
    grid->X = x & ~GRID_TILE_MASK;
    grid->Y = y & ~GRID_TILE_MASK;

    GridCellResult result;
    result.cellIndex = slot->cellIndex;
    result.tileMask = GRID_TILE_MASK;
    return result;
}

/* getOWObjectGridCellIndex_80316F8(r0 = overworld object coords, r5 = grid)
 *   -> r1 = grid cell index, r3 = tile mask */
Next getOWObjectGridCellIndex_80316F8(void) {
    GridCellResult result = update_ow_object_grid_cell(G(OWObjectGridCoords, R0), G(OverworldMapObject, R5));
    R1 = result.cellIndex;
    R3 = result.tileMask;
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosToTarget_803172E ── */
/* battle_calcRelPosToTarget_803172E: 0803172E-08031760 THUMB, bn6f asm03_0.s:25764
 * Writes the source object's position and next position, relative to the target's
 * tile coordinates, into the scratch block at dword_200F3E0. Each result is the
 * 16.16 fixed-point coordinate shifted down by 15 bits (whole units, doubled),
 * minus the target coordinate times 2.
 * Returns the block, the source address and the last value written. */

/* Slots of the scratch block. */
enum { REL_X = 0, REL_Y = 1, REL_NEXT_X = 3, REL_NEXT_Y = 4 };

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {

    const SourceCoords *coords = source;
    u32 *block = dword_200F3E0;
    /* Target tile coordinates, doubled. */
    u32 target_x2 = target->unk_0C << 1;
    u32 target_y2 = target->unk_10 << 1;
    u32 value;

    /* Current position. */
    value = (coords->x >> 15) - target_x2;
    block[REL_X] = value;
    value = (coords->y >> 15) - target_y2;
    block[REL_Y] = value;

    /* Next position. */
    value = (coords->nextX >> 15) - target_x2;
    block[REL_NEXT_X] = value;
    value = (coords->nextY >> 15) - target_y2;
    block[REL_NEXT_Y] = value;

    return (RelPosResult){block};
}

Next battle_calcRelPosToTarget_803172E(void) {
    RelPosResult res = calc_rel_pos_to_target(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = (u32)(uintptr_t)res.relative_position;
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryHeader_8031760 ── */
/* Result registers of table_GetCurrentEntryHeader_8031760. */

/* Reads the current entry header. selector == 1 also reads byte 2;
 * otherwise that field is 0. */
EntryHeaderRegs get_current_entry_header(u32 selector) {
    EntryHeaderRegs regs;

    regs.table_base = A_dword_2011A20;
    /* The header pointer is stored at table_base + 0x14. The typed headers
     * declare it as a number, so it cannot be followed without a conversion. */
    regs.header_ptr = dword_2011A34;
    regs.signed_byte0 = regs.header_ptr->unk_00;

    if (selector == 1) {
        regs.byte2 = regs.header_ptr->unk_02;
    } else {
        regs.byte2 = 0;
    }

    regs.byte1 = regs.header_ptr->unk_01;
    return regs;
}

Next table_GetCurrentEntryHeader_8031760(void) {
    EntryHeaderRegs regs = get_current_entry_header(R0);

    R0 = (u32)regs.signed_byte0;
    R1 = regs.byte2;
    R2 = (u32)(uintptr_t)regs.header_ptr;
    R3 = regs.byte1;
    RETURN_TO_CALLER();
}

/* ── returnZero_8031784 ── */
/*
 * returnZero_8031784: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031784-0803178A
 * THUMB, bn6f asm03_0.s:26271). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031784_typed) */
static Next L_returnZero_8031784(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031784: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08031786: mov r0, #0 */
    r0 = 0;
    /* 08031788: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031784_typed(void) {
    u32 return_address = LR;
    run(L_returnZero_8031784);
    LR = return_address;
}

/*
 * returnZero_8031784() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next returnZero_8031784(void) {
    sub_8031784_typed();
    return DONE;
}

/* ── ow_zModifierHalfPlane_803178A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
EntryHeaderRegs get_current_entry_header(u32 selector);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline const u32 *call_battle_calcRelPosToTarget_803172E_sub_803178A(SourceCoords *source,
                                                                            Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

/* ow_zModifierHalfPlane_803178A: 0803178A-080317A6 THUMB, bn6f asm03_0.s:26316
 * Z modifier: tests the position relative to the target against a fixed edge,
 * reads the current table entry's header selected by that test, and adds two of
 * its bytes.
 */

/* End points (x0, y0) and (x1, y1) of the edge for the half-plane test. */
enum { EDGE_X0 = 4, EDGE_X1 = 4, EDGE_Y0 = 0, EDGE_Y1 = 0x10 };

/* Sum of the two header bytes, its operands, and what the header read leaves for the caller. */
typedef struct {
    u32 sum;                                    /* first + second */
    u32 first;                                  /* header byte 0, sign-extended */
    u32 second;                                 /* header byte 2, or 0 when not requested */
    Rec_EntryHeaderRegs_header_ptr *header_ptr; /* current entry header */
    u32 byte1;                                  /* header byte 1 */
} EntryOffsetResult;

static EntryOffsetResult compute_entry_offset(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    const u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_803178A(source, target);
    u32 inside = half_plane_test(rel_pos, EDGE_X0, EDGE_X1, EDGE_Y0, EDGE_Y1).inside;
    EntryHeaderRegs header = get_current_entry_header(inside);

    EntryOffsetResult out;
    out.first = header.signed_byte0;
    out.second = header.byte2;
    out.sum = out.first + out.second;
    out.header_ptr = header.header_ptr;
    out.byte1 = header.byte1;
    return out;
}

Next ow_zModifierHalfPlane_803178A(void) {
    EntryOffsetResult offset = compute_entry_offset(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = offset.sum;
    R1 = 0;
    R2 = (u32)(uintptr_t)offset.header_ptr;
    R3 = offset.byte1;
    RETURN_TO_CALLER();
}

/* ── ow_zModifierTest80315B8_80317A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
EntryHeaderRegs get_current_entry_header(u32 selector);

/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline void *call_battle_calcRelPosToTarget_803172E_sub_80317A6(SourceCoords *source,
                                                                       Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80317A6(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 first_extent, u32 second_extent,
                                                                             u32 start, u32 limit) {
    return cursor_blink_setup(cursor, first_extent, second_extent, start, limit).above_zero;
}

/* Settings of the Z-coordinate test run on the relative position. */
enum { ZTEST_FIRST_EXTENT = 8, ZTEST_SECOND_EXTENT = 8, ZTEST_LIMIT = 0x10 };

/* The two header bytes that are added together, plus the rest of the header
 * lookup that is left for the caller. */
typedef struct {
    u32 base;                                   /* header byte 0, sign-extended */
    u32 offset;                                 /* header byte 2, or 0 when it is not requested */
    Rec_EntryHeaderRegs_header_ptr *header_ptr; /* current entry header */
    u32 byte1;                                  /* header byte 1 */
} EntryModifier;

/* Take the position of `object` relative to its target, run the Z-coordinate
 * test on it, and read the header of the current table entry that the test
 * result selects. */
static EntryModifier find_entry_for_target_position(SourceCoords *source, Rec_calc_rel_pos_to_target_target *object) {
    Rec_cursor_blink_setup_cursor *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_80317A6(source, object);
    u32 selector = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80317A6(rel_pos, ZTEST_FIRST_EXTENT,
                                                                              ZTEST_SECOND_EXTENT, 0, ZTEST_LIMIT);
    EntryHeaderRegs header = get_current_entry_header(selector);

    EntryModifier modifier = {header.signed_byte0, header.byte2, header.header_ptr, header.byte1};
    return modifier;
}

/* ow_zModifierTest80315B8_80317A6(r0, r5 = object) -> r0 = base + offset, r1 = 0, r2 = entry header, r3 = header byte 1 */
Next ow_zModifierTest80315B8_80317A6(void) {
    EntryModifier modifier =
        find_entry_for_target_position(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = modifier.base + modifier.offset;
    R1 = 0;
    R2 = (u32)(uintptr_t)modifier.header_ptr;
    R3 = modifier.byte1;
    RETURN_TO_CALLER();
}

/* ── textbox_sumCursorEntryHeader_80317C2 ── */
/* End points of the line the target's relative position is tested against:
 * from (TEST_LINE_START_X, TEST_LINE_Y) to (TEST_LINE_END_X, TEST_LINE_Y). */
enum {
    TEST_LINE_START_X = 0,
    TEST_LINE_END_X = 0x10,
    TEST_LINE_Y = 8,
};

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
EntryHeaderRegs get_current_entry_header(u32 selector);

/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline Rec_cursor_blink_setup_cursor *call_battle_calcRelPosToTarget_803172E_sub_80317C2(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return (Rec_cursor_blink_setup_cursor *)calc_rel_pos_to_target(source, target).relative_position;
}

/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8(Rec_cursor_blink_setup_cursor *point, u32 start_x,
                                                                 u32 end_x, u32 start_y, u32 end_y) {
    return cursor_blink_setup(point, start_x, end_x, start_y, end_y).above_zero;
}

/* Sum of two bytes of the current table entry header, with the operands of the
 * addition and the other header values that are left for the caller. */
typedef struct {
    u32 sum;
    u32 lhs;
    u32 rhs;
    Rec_EntryHeaderRegs_header_ptr *header_ptr;
    u32 header_byte1;
} EntrySumResult;

/* Finds the target's relative position, tests which side of the line it is on,
 * looks up the current table entry header with that side as the selector,
 * then adds header bytes 0 and 2. */
static EntrySumResult compute_cursor_entry_sum(SourceCoords *source, Rec_calc_rel_pos_to_target_target *scratch) {
    Rec_cursor_blink_setup_cursor *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_80317C2(source, scratch);

    u32 line_side_textbox_sumCursorEntryHeader_80317C2 = call_textbox_computeCursorBlinkAdvance_80315B8(
        rel_pos, TEST_LINE_START_X, TEST_LINE_END_X, TEST_LINE_Y, TEST_LINE_Y);

    EntryHeaderRegs header = get_current_entry_header(line_side_textbox_sumCursorEntryHeader_80317C2);

    EntrySumResult result;
    result.lhs = header.signed_byte0;
    result.rhs = header.byte2;
    result.sum = result.lhs + result.rhs;
    result.header_ptr = header.header_ptr;
    result.header_byte1 = header.byte1;
    return result;
}

/* textbox_sumCursorEntryHeader_80317C2(r0 = source coords, r5 = scratch) -> r0 = sum, r1 = 0, r2 =
 * entry header address, r3 = header byte 1. */
Next textbox_sumCursorEntryHeader_80317C2(void) {
    EntrySumResult res = compute_cursor_entry_sum(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.sum;
    R1 = 0;
    R2 = (u32)(uintptr_t)res.header_ptr;
    R3 = res.header_byte1;
    RETURN_TO_CALLER();
}

/* ── battle_edgeTestGetCurrentTableEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
EntryHeaderRegs get_current_entry_header(u32 selector);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline const void *call_battle_calcRelPosToTarget_803172E_battle_edgeTestGetCurrentTableEntry(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

/* The fixed edge that the relative position is tested against. */
enum { EDGE_LINE_P = 0, EDGE_LINE_Q = 0x10, EDGE_LINE_R = 0xC, EDGE_LINE_S = 0xC };

/* Relative position to the target, then a half-plane test against the fixed
 * edge. The test's outcome selects how the current table entry header is read. */
static EntryHeaderRegs battle_edgeTest_currentEntryHeader(SourceCoords *source,
                                                          Rec_calc_rel_pos_to_target_target *target) {
    struct HalfPlaneTest edge_test =
        half_plane_test(call_battle_calcRelPosToTarget_803172E_battle_edgeTestGetCurrentTableEntry(source, target),
                        EDGE_LINE_P, EDGE_LINE_Q, EDGE_LINE_R, EDGE_LINE_S);
    return get_current_entry_header(edge_test.inside);
}

/* battle_edgeTestGetCurrentTableEntry: 080317DE-080317FA THUMB inputs: r0 r5 lr; outputs: nz c v r0 r1
 * r2 r3 lr Returns the sum of header bytes 0 and 2 in r0. */
Next battle_edgeTestGetCurrentTableEntry(void) {
    EntryHeaderRegs header =
        battle_edgeTest_currentEntryHeader(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = (u32)header.signed_byte0 + header.byte2;
    R1 = 0;
    R2 = (u32)(uintptr_t)header.header_ptr;
    R3 = header.byte1;
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryColumnCount_80317FA ── */
EntryHeaderRegs get_current_entry_header(u32 selector);

enum {
    HEADER_SELECT_WITH_BYTE2 = 1 /* selector that also reads header byte 2 */
};

/* The column count together with the header it was computed from. */
typedef struct {
    u32 column_count;
    EntryHeaderRegs header;
} EntryColumnCount;

/* Column count of the current table entry: header byte 0 (signed) plus header byte 2. */
static EntryColumnCount get_current_entry_column_count(void) {
    EntryColumnCount result;
    result.header = get_current_entry_header(HEADER_SELECT_WITH_BYTE2);
    result.column_count = result.header.signed_byte0 + result.header.byte2;
    return result;
}

/* table_GetCurrentEntryColumnCount_80317FA: returns the column count, and also leaves the header
 * address and header byte 1 from the header read. The second output is always 0. */
Next table_GetCurrentEntryColumnCount_80317FA(void) {
    EntryColumnCount entry = get_current_entry_column_count();
    R0 = entry.column_count;
    R1 = 0;
    R2 = (u32)(uintptr_t)entry.header.header_ptr;
    R3 = entry.header.byte1;
    RETURN_TO_CALLER();
}

/* ── ow_computeZModifierShiftedHalf_8031808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_ow_computeZModifierShiftedHalf_8031808(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);

/* ow_computeZModifierShiftedHalf_8031808: 08031808-0803182A THUMB, bn6f asm03_0.s:26399
 *
 * Z modifier = ((header byte 0 + header byte 2) * 2 - (first relative position word >> n)) >> 1,
 * where n is the low byte of the current entry header's byte 1. The shift of the position word
 * and the final halving are arithmetic; 2 >> n (logical) is also returned.
 *
 * Flags are those left by the original's final shift of 2 by n:
 *   N and Z come from 2 >> n,
 *   C = last bit shifted out (for n == 0, the bit the earlier halving shifted out),
 *   V = signed overflow of the subtraction.
 */

enum {
    SHIFT_WIDTH_BITS = 32,   /* shifting by this much or more moves every bit out */
    MODIFIER_BASE = 2,       /* value shifted by n for the second result */
    BASE_CARRY_OUT_SHIFT = 2 /* the shift that moves the base's set bit into carry */
};

typedef struct {
    u32 z_modifier;
    u32 shifted_base;     /* 2 >> n */
    u32 shifted_position; /* first relative position word >> n */
    u32 header_byte1;     /* the shift amount as read from the header */
    bool carry;
    bool overflow;
} ZModifierResult;

/* Logical right shift by a variable amount (amounts of 32 or more give 0). */
static u32 lsr_by_amount(u32 value, u32 amount) {
    return amount >= SHIFT_WIDTH_BITS ? 0 : value >> amount;
}

/* Arithmetic right shift by a variable amount (amounts of 32 or more keep only the sign). */
static s32 asr_by_amount(s32 value, u32 amount) {
    return value >> (amount >= SHIFT_WIDTH_BITS ? SHIFT_WIDTH_BITS - 1 : amount);
}

static ZModifierResult ow_z_modifier_shifted_half(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_ow_computeZModifierShiftedHalf_8031808(source, target);

    EntryHeaderRegs header = get_current_entry_header(1); /* selector 1: also read header byte 2 */
    u32 shift = header.byte1 & 0xFF;

    u32 header_sum = header.signed_byte0 + header.byte2;
    u32 doubled = header_sum << 1;
    u32 shifted = asr_by_amount(*rel_pos, shift);
    u32 diff = doubled - shifted;

    ZModifierResult out;
    out.z_modifier = (s32)diff >> 1;
    out.shifted_base = lsr_by_amount(MODIFIER_BASE, shift);
    out.shifted_position = shifted;
    out.header_byte1 = header.byte1;

    /* A shift by 0 keeps the carry of the halving, which is bit 0 of the difference. */
    if (shift == 0) {
        out.carry = (diff & 1) != 0;
    } else {
        out.carry = (shift == BASE_CARRY_OUT_SHIFT);
    }

    /* Signed overflow of doubled - shifted. */
    out.overflow = (((doubled ^ shifted) & (doubled ^ diff)) >> 31) != 0;
    return out;
}

/* Thin adapter: r0 = source, r5 = target -> r0, r1, r2, r3, flags. */
Next ow_computeZModifierShiftedHalf_8031808(void) {
    ZModifierResult result = ow_z_modifier_shifted_half(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.z_modifier;
    R2 = result.shifted_position;
    R3 = result.header_byte1;
    SET_FLAGS_NZ(R1 = result.shifted_base);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_calcPanelDistance_803182A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);

/* battle_calcPanelDistance_803182A: 0803182A-08031852 THUMB, bn6f asm03_0.s:25936 */

enum {
    HEADER_WITH_BYTE2 = 1, /* entry header selector that also reads header byte 2 */
    SHIFT_LIMIT = 32,      /* register shifts of this much or more shift every bit out */
    SPAN_BIAS = 8,         /* subtracted (scaled) from the sum of the header counts */
    STEP_BASE = 2          /* scaled by the header shift and returned with the distance */
};

#define OVERFLOW_CARRY_SET_A   0x80000000u
#define OVERFLOW_CARRY_SET_B   1u
#define OVERFLOW_CARRY_CLEAR_A 0x7FFFFFFFu
#define OVERFLOW_CARRY_CLEAR_B 0xFFFFFFFFu

/* Thumb shift-by-register uses the low byte of the shift register, and shifts
 * of 32 or more saturate (ASR fills with the sign bit, LSR yields zero). */
static u32 asr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0) {
        return value;
    }
    if (shift >= SHIFT_LIMIT) {
        return (s32)value >> 31;
    }
    return (s32)value >> shift;
}

static u32 lsr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0) {
        return value;
    }
    if (shift >= SHIFT_LIMIT) {
        return 0;
    }
    return value >> shift;
}

typedef struct {
    u32 distance;
    u32 step;          /* STEP_BASE >> shift */
    u32 scaled_offset; /* the relative position value >> shift */
    u32 header_byte1;  /* the entry header's shift byte, as read */
} PanelDistanceResult;

/* Panel distance from the source entity to its target, adjusted by the current
 * table entry's header. */
static PanelDistanceResult calc_panel_distance(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    PanelDistanceResult out;
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(source, target);
    EntryHeaderRegs header = get_current_entry_header(HEADER_WITH_BYTE2);
    u32 shift = header.byte1 & 0xFF;

    /* sum of the header counts, less the scaled bias, doubled */
    u32 span = (header.signed_byte0 + header.byte2) - asr_by_reg_battle_calcPanelDistance_803182A(SPAN_BIAS, shift);
    u32 doubled = span << 1;

    /* add the scaled relative position, then halve with an arithmetic shift */
    u32 scaled_offset = asr_by_reg_battle_calcPanelDistance_803182A(*rel_pos, shift);
    u32 sum = doubled + scaled_offset;
    bool carry;

    out.distance = (s32)sum >> 1;
    out.step = lsr_by_reg_battle_calcPanelDistance_803182A(STEP_BASE, shift);
    out.scaled_offset = scaled_offset;
    out.header_byte1 = header.byte1;

    /* V is the signed overflow of the addition */

    /* C is the last bit shifted out by the step's shift, or by the halving
     * when the step is not shifted */
    if (shift == 0) {
        carry = sum & 1;
    } else if (shift > SHIFT_LIMIT) {
        carry = 0;
    } else {
        carry = (STEP_BASE >> (shift - 1)) & 1;
    }

    return out;
}

Next battle_calcPanelDistance_803182A(void) {
    PanelDistanceResult d = calc_panel_distance(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = d.distance;
    R1 = d.step;
    R2 = d.scaled_offset;
    R3 = d.header_byte1;
    RETURN_TO_CALLER();
}

/* ── battle_calcDistPanelBetween_8031852 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);

/* battle_calcDistPanelBetween_8031852: 08031852-08031874 THUMB, bn6f asm03_0.s:25962
 *
 * Panel-column distance between a battle object and its target reference point:
 *   ((header byte 0 + header byte 2) * 2 - (relative position word >> shift)) >> 1
 * The relative position comes from battle_calcRelPosToTarget, and the shift is
 * byte 1 of the current table entry's header. Also yields the unscaled step
 * shifted right by the same amount.
 */

enum {
    WORD_BITS_battle_calcDistPanelBetween_8031852 = 32,
    UNSCALED_STEP = 2,   /* step before the entry's shift is applied */
    STEP_CARRY_SHIFT = 2 /* the only nonzero shift that carries the step's set bit out */
};

typedef struct {
    u32 distance;      /* half the difference */
    u32 step;          /* unscaled step >> shift */
    u32 scaled_offset; /* relative position word arithmetically shifted by shift */
    u32 header_shift;  /* byte 1 of the entry header, as read */
    bool carry;        /* carry of the last shift */
    bool overflow;     /* signed overflow of the subtraction */
} DistPanelResult;

/* Arithmetic right shift by a variable amount: 32 or more fills with the sign bit. */
static u32 asr_by_reg(u32 value, u32 amount) {
    return (s32)value >> (amount >= WORD_BITS_battle_calcDistPanelBetween_8031852
                              ? WORD_BITS_battle_calcDistPanelBetween_8031852 - 1
                              : amount);
}

/* Logical right shift by a variable amount: 32 or more gives zero. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    return amount >= WORD_BITS_battle_calcDistPanelBetween_8031852 ? 0 : value >> amount;
}

static DistPanelResult calc_dist_panel_between(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    DistPanelResult result;
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(source, target);
    EntryHeaderRegs header = get_current_entry_header(1); /* selector 1: also read header byte 2 */
    u32 shift = header.byte1 & 0xFF;
    u32 doubled = (header.signed_byte0 + header.byte2) << 1;
    u32 scaled = asr_by_reg(rel_pos[1], shift);
    u32 diff = doubled - scaled;

    result.distance = (s32)diff >> 1;
    result.step = lsr_by_reg(UNSCALED_STEP, shift);
    result.scaled_offset = scaled;
    result.header_shift = header.byte1;

    /* A zero shift of the step keeps the carry left by halving the difference. */
    if (shift == 0) {
        result.carry = (diff & 1) != 0;
    } else {
        result.carry = shift == STEP_CARRY_SHIFT;
    }

    result.overflow = (((doubled ^ scaled) & (doubled ^ diff)) >> 31) != 0;
    return result;
}

Next battle_calcDistPanelBetween_8031852(void) {
    DistPanelResult res = calc_dist_panel_between(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.distance;
    R2 = res.scaled_offset;
    R3 = res.header_shift;
    SET_FLAGS_NZ(R1 = res.step);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ow_zModifierCalcFromRelPos_8031874 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031874(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

EntryHeaderRegs get_current_entry_header(u32 selector);
typedef struct {
    u32 value;
    u32 byte2;
    u32 byte1;
} call_table_GetCurrentEntryHeader_8031760_result_sub_8031874;
/* generated wrapper: table_GetCurrentEntryHeader_8031760 calls its typed function get_current_entry_header directly (C values, no guest registers) */
static inline call_table_GetCurrentEntryHeader_8031760_result_sub_8031874
call_table_GetCurrentEntryHeader_8031760_sub_8031874(u32 selector) {
    EntryHeaderRegs result = get_current_entry_header(selector);
    return (call_table_GetCurrentEntryHeader_8031760_result_sub_8031874){(u32)result.signed_byte0, result.byte2,
                                                                         result.byte1};
}

enum {
    WORD_BITS = 32,       /* shift amounts from here on move every bit out */
    SIGN_BIT = 31,        /* position of the sign bit in a word */
    EXTENT_INSET = 8,     /* inset taken off the entry extent, before scaling */
    SCALE_BASE = 2,       /* value shifted down to give the returned scale */
    SCALE_CARRY_SHIFT = 2 /* the one shift amount that carries out the set bit of SCALE_BASE */
};

/* Arithmetic shift right by a variable amount: large amounts fill with the sign bit. */
static u32 asr_by_reg_sub_8031874(u32 value, u32 amount) {
    if (amount >= WORD_BITS) {
        amount = SIGN_BIT;
    }
    return (s32)value >> amount;
}

/* Logical shift right by a variable amount: large amounts give zero. */
static u32 lsr_by_reg_sub_8031874(u32 value, u32 amount) {
    if (amount >= WORD_BITS) {
        return 0;
    }
    return value >> amount;
}

typedef struct {
    u32 midpoint;     /* halved (extent + position field) */
    u32 scale;        /* SCALE_BASE shifted down by the entry's shift amount */
    u32 scaled_field; /* field from the position record, shifted */
    u32 shift_raw;    /* the entry header's shift byte, unmasked */
    bool carry;       /* carry flag left for the caller */
    bool overflow;    /* overflow flag left for the caller */
} ScaledMidpoint;

/* Midpoint of the battle-relative position and the current entry's extent,
 * scaled by the entry's shift amount. Only the low byte of the shift
 * amount is used. */
static ScaledMidpoint calc_scaled_midpoint(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    ScaledMidpoint out;

    /* Relative position of the target. */
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031874(source, target);

    /* Current entry header for index 1. */
    call_table_GetCurrentEntryHeader_8031760_result_sub_8031874 header =
        call_table_GetCurrentEntryHeader_8031760_sub_8031874(1);
    u32 amount = header.byte1 & 0xFF;

    /* extent = ((value + byte2) - scaled inset), doubled */
    u32 extent = (header.value + header.byte2) - asr_by_reg_sub_8031874(EXTENT_INSET, amount);
    extent <<= 1;

    /* second word of the position record, scaled by the same shift */
    u32 field = asr_by_reg_sub_8031874(rel_pos[1], amount);

    /* midpoint = (extent + field) / 2, arithmetic */
    u32 sum = extent + field;
    out.midpoint = (s32)sum >> 1;
    out.scale = lsr_by_reg_sub_8031874(SCALE_BASE, amount);
    out.scaled_field = field;
    out.shift_raw = header.byte1;

    /* Carry comes from the scale shift. A shift of 0 keeps the carry of the
     * halving before it, which is the low bit of the sum. */
    if (amount != 0) {
        out.carry = (amount == SCALE_CARRY_SHIFT);
    } else {
        out.carry = (sum & 1) != 0;
    }

    /* Overflow comes from extent + field: signed overflow. */
    out.overflow = (((~(extent ^ field)) & (extent ^ sum)) >> 31) != 0;
    return out;
}

/* ow_zModifierCalcFromRelPos_8031874(r0 = position source, r5 = target record) -> r0, r1, r2, r3, flags */
Next ow_zModifierCalcFromRelPos_8031874(void) {
    ScaledMidpoint res = calc_scaled_midpoint(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.midpoint;
    R2 = res.scaled_field;
    R3 = res.shift_raw;
    /* N and Z come from the scale, which also goes out in r1. */
    SET_FLAGS_NZ(R1 = res.scale);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_loadScriptWordAndResetScroll_803189C ── */
enum { CHATBOX_SCRIPT_WORD_SIZE = 4, CHATBOX_SCROLL_RESET = 0xFE };

/* Latch the low halfword of the next script word and reset both scroll positions. */
void chatbox_loadScriptWordAndResetScroll(const u32 *scriptWord, u32 scriptPtr, u8 *secondScrollPosition) {
    word_2013944 = *scriptWord;
    dword_2013940 = scriptPtr + CHATBOX_SCRIPT_WORD_SIZE;
    byte_2013946 = CHATBOX_SCROLL_RESET;
    *secondScrollPosition = CHATBOX_SCROLL_RESET;
}

/* chatbox_loadScriptWordAndResetScroll_803189C(r0 = script pointer) */
Next chatbox_loadScriptWordAndResetScroll_803189C(void) {
    chatbox_loadScriptWordAndResetScroll(G(u32, R0), R0, G(u8, A_byte_2013947));
    RETURN_TO_CALLER();
}

/* ── checkLayerPriority_80318b0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r3;
} call_getOWObjectGridCellIndex_80316F8_result_checkLayerPriority_80318b0;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result_checkLayerPriority_80318b0
call_getOWObjectGridCellIndex_80316F8_checkLayerPriority_80318b0(u32 r0, u32 r5) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R0 = r0;
    R5 = r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    call_getOWObjectGridCellIndex_80316F8_result_checkLayerPriority_80318b0 left = {R1, R3};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return left;
}

typedef struct {
    u32 r2;
} call_findFirstEntryWithId_8030B1E_result_checkLayerPriority_80318b0;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkLayerPriority_80318b0
call_findFirstEntryWithId_8030B1E_checkLayerPriority_80318b0(u32 r1, u32 r5) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    call_findFirstEntryWithId_8030B1E_result_checkLayerPriority_80318b0 left = {R2};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return left;
}

/* Call a zone record's handler through its code address. Handlers take the object,
 * cell id, list entry and height in r0-r3, their own address in r4, and the data
 * table, kind * 4 and record in r5-r7. */
static u32 run_zone_handler(u32 obj, u32 id, u32 entry, u32 height, u32 handler, u32 table, u32 kind_offset,
                            u32 record) { /* register form: calls through a guest code address (noted by the tool) */
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R0 = obj;
    R1 = id;
    R2 = entry;
    R3 = height;
    R4 = handler;
    R5 = table;
    R6 = kind_offset;
    R7 = record;
    GUEST_CALL_ADDR(handler);
    u32 left = R0;
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return left;
}

/* Find the zone under the object and run the handler for that zone's kind.
 * Zone list entries are { u16 cell id; u16 record offset }. A record is
 * { s8 bottom Y; u8 ?; u8 height; u8 kind }.
 * Returns the handler's result, or 2 if no zone covers the object. */
u32 check_layer_priority(u32 obj) {
    u32 table = A_dword_2013940;

    ST32(A_dword_200F3D0, obj); /* remember the object being tested */

    u32 id = call_getOWObjectGridCellIndex_80316F8_checkLayerPriority_80318b0(obj, table).r1;
    u32 entry = call_findFirstEntryWithId_8030B1E_checkLayerPriority_80318b0(id, table).r2;
    if (entry == 0) {
        return 2;
    }

    /* Entries with the same cell id are contiguous. */
    for (; LD16(entry) == id; entry += 4) {
        u32 record = LD16(entry + 2) + LD32(table);
        s32 bottom = LDS8(record);
        s32 y = LDS16(obj + 0xA);

        if (y < bottom) {
            continue;
        }

        u32 height = LD8(record + 2);
        if (y > bottom + (s32)height) {
            continue;
        }

        ST32(table + (A_dword_2013954 - A_dword_2013940), record);

        u32 kind_offset = LD8(record + 3) * 4;
        u32 handler = LD32(A_dword_8031918 + kind_offset);
        return run_zone_handler(obj, id, entry, height, handler, table, kind_offset, record);
    }
    return 2;
}

/* checkLayerPriority_80318b0(r0 = object) -> r0 */
Next checkLayerPriority_80318b0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the calls below change these; */
    u32 r8 = R8, r9 = R9, r12 = R12;        /* the original saves and restores them */
    R0 = check_layer_priority(R0);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    R8 = r8, R9 = r9, R12 = r12;
    RETURN_TO_CALLER();
}

/* ── battle_aiIndexToActorCount_8031980 ── */
/* Actor counts for an AI sub-state. */
enum {
    ACTOR_COUNT_AI_SUBSTATE_ONE = 3,   /* AI index 1 */
    ACTOR_COUNT_AI_SUBSTATE_OTHER = 2, /* every other AI index */
};

/* battle_aiIndexToActorCount_8031980: maps an AI index to an actor count.
 * Returns 3 when the index is 1, otherwise 2. */
u32 actor_count_for_ai_index(u32 aiIndex) {
    if (aiIndex == 1) {
        return ACTOR_COUNT_AI_SUBSTATE_ONE;
    }
    return ACTOR_COUNT_AI_SUBSTATE_OTHER;
}

Next battle_aiIndexToActorCount_8031980(void) {
    u32 aiIndex = R0;
    R0 = actor_count_for_ai_index(aiIndex);
    RETURN_TO_CALLER();
}

/* ── returnZero_8031998 ── */
/*
 * returnZero_8031998: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031998-0803199E
 * THUMB, bn6f asm03_0.s:26589). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031998_typed) */
static Next L_returnZero_8031998(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031998: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0803199A: mov r0, #0 */
    r0 = 0;
    /* 0803199C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031998_typed(void) {
    u32 return_address = LR;
    run(L_returnZero_8031998);
    LR = return_address;
}

/*
 * returnZero_8031998() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next returnZero_8031998(void) {
    sub_8031998_typed();
    return DONE;
}

/* ── battle_aiActorCountForTargetSide ── */
/* Directed edge of the half-plane test that splits the target's position into two sides. */
enum {
    AI_SIDE_EDGE_START_X = 4,
    AI_SIDE_EDGE_START_Y = 4,
    AI_SIDE_EDGE_END_X = 0,
    AI_SIDE_EDGE_END_Y = 0x10,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(u32 *point, u32 line_p,
                                                                                             u32 line_q, u32 line_r,
                                                                                             u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battle_aiActorCountForTargetSide(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Count the AI actors on the side where the target lies: take the target's position relative
 * to the actor, classify it with a half-plane test, and look up the actor count for the
 * resulting index. */
static u32 count_actors_on_target_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(target, actor);
    u32 sideIndex = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(
        relPos, AI_SIDE_EDGE_START_X, AI_SIDE_EDGE_START_Y, AI_SIDE_EDGE_END_X, AI_SIDE_EDGE_END_Y);

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountForTargetSide(sideIndex);
}

/* battle_aiActorCountForTargetSide(r0 = target, r5 = actor) -> r0 = actor count */
Next battle_aiActorCountForTargetSide(void) {
    R0 = count_actors_on_target_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── layerRegion_handlerArgs8_8_0_16_80319B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_80319B6(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319B6(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).above_zero;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_80319B6(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Fixed box arguments of the check made against the relative position. */
enum { TARGET_BOX_X_EXTENT = 8, TARGET_BOX_Y_EXTENT = 8, TARGET_BOX_Z_OFFSET = 0, TARGET_BOX_Z_EXTENT = 0x10 };

/* Resolve a battle target's relative position, run the cursor blink step
 * on it with the fixed box arguments, then map the result to an actor count.
 * Returns that count. */
static u32 resolve_target_actor_count(SourceCoords *targetSlot, Rec_calc_rel_pos_to_target_target *relArg) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_sub_80319B6(targetSlot, relArg);
    u32 blinkResult = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319B6(
        (Rec_cursor_blink_setup_cursor *)relPos, TARGET_BOX_X_EXTENT, TARGET_BOX_Y_EXTENT, TARGET_BOX_Z_OFFSET,
        TARGET_BOX_Z_EXTENT);
    return call_battle_aiIndexToActorCount_8031980_sub_80319B6(blinkResult);
}

/* layerRegion_handlerArgs8_8_0_16_80319B6(r0 = target slot, r5 = relative arg) -> r0 */
Next layerRegion_handlerArgs8_8_0_16_80319B6(void) {
    R0 = resolve_target_actor_count(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── layerRegion_handlerArgs0_16_8_8_80319CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_80319CE(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319CE(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).above_zero;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_80319CE(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* size of the region checked around the target's relative position */
enum { TARGET_REGION_DEPTH = 0x10, TARGET_REGION_EXTENT_X = 8, TARGET_REGION_EXTENT_Y = 8 };

/* Refresh the cursor for a target and return the actor count for the AI index.
 * The original passes the target's relative position through the cursor blink
 * routine and then into the actor-count lookup, which yields the result. */
static u32 refresh_target_cursor_and_count(SourceCoords *target, Rec_calc_rel_pos_to_target_target *slot) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_sub_80319CE(target, slot);
    u32 cursorResult = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319CE(
        (Rec_cursor_blink_setup_cursor *)relPos, 0, TARGET_REGION_DEPTH, TARGET_REGION_EXTENT_X,
        TARGET_REGION_EXTENT_Y);
    return call_battle_aiIndexToActorCount_8031980_sub_80319CE(cursorResult);
}

/* layerRegion_handlerArgs0_16_8_8_80319CE(r0 = target, r5 = slot) -> r0; flags are left by the final call */
Next layerRegion_handlerArgs0_16_8_8_80319CE(void) {
    R0 = refresh_target_cursor_and_count(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountByTargetSide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(u32 *point, u32 line_p,
                                                                                            u32 line_q, u32 line_r,
                                                                                            u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Rectangle-style limits passed to the half-plane test as its extra arguments. */
enum { HALF_PLANE_ARG_X_MIN = 0, HALF_PLANE_ARG_Y_MIN = 0x10, HALF_PLANE_ARG_X_MAX = 0xC, HALF_PLANE_ARG_Y_MAX = 0xC };

/* AI query: work out where the target is relative to the acting object,
 * classify that offset with the half-plane test, and return the actor count
 * for the resulting index. */
static u32 count_actors_by_target_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(target, actor);

    u32 side_index = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(
        rel_pos, HALF_PLANE_ARG_X_MIN, HALF_PLANE_ARG_Y_MIN, HALF_PLANE_ARG_X_MAX, HALF_PLANE_ARG_Y_MAX);

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(side_index);
}

/* battle_aiActorCountByTargetSide: target and acting object come in as the first two arguments, actor count goes out */
Next battle_aiActorCountByTargetSide(void) {
    R0 = count_actors_by_target_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiTargetInRangeActorCount ── */
/* Panel-rectangle check size (width and height passed to the hit test). */
enum { AI_RANGE_RECT_SIZE = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb);
/* generated wrapper: battleObject_isHitByPanelRectangle_8031570 calls its typed function battleObject_panelHitHead directly (C values, no guest registers) */
static inline u32 call_battleObject_isHitByPanelRectangle_8031570(u32 obj, u32 ya, u32 yb, u32 xa, u32 xb) {
    return battleObject_panelHitHead(G(Rec_battleObject_panelHitHead_obj, obj), ya, yb, xa, xb).hit;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Returns the actor count for the AI target when its panel-rectangle check hits.
 * The target and rel_pos_mode are forwarded unchanged into the relative-position calculation.
 * The rectangle check uses offset (0, 0) with an AI_RANGE_RECT_SIZE x AI_RANGE_RECT_SIZE size. */
static u32 ai_target_in_range_actor_count(SourceCoords *target, Rec_calc_rel_pos_to_target_target *rel_pos_mode) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(target, rel_pos_mode);
    u32 ai_index =
        call_battleObject_isHitByPanelRectangle_8031570(rel_pos, 0, AI_RANGE_RECT_SIZE, AI_RANGE_RECT_SIZE, 0);
    return call_battle_aiIndexToActorCount_8031980(ai_index);
}

/* battle_aiTargetInRangeActorCount(r0 = target, r5 = rel_pos_mode) -> r0 */
Next battle_aiTargetInRangeActorCount(void) {
    R0 = ai_target_in_range_actor_count(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── map_layerRegionEdgeTest_8031A16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031A16(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_sub_8031A16(u32 *point, u32 line_p, u32 line_q, u32 line_r,
                                                                        u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_8031A16(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* The region's edge runs from (0, 0) to (REGION_EDGE_END, REGION_EDGE_END). */
enum { REGION_EDGE_END = 0x10 };

/* Find the source's position relative to the target, test that point against the region edge's
 * half-plane, then look up the actor count using the test result as the AI index.
 * Returns the actor count. The condition flags are left as the final callee set them. */
static u32 count_actors_past_halfplane(SourceCoords *source_position, Rec_calc_rel_pos_to_target_target *target) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031A16(source_position, target);
    u32 ai_index =
        call_math_pointCrossHalfPlaneTest_8031594_sub_8031A16(rel_pos, 0, REGION_EDGE_END, 0, REGION_EDGE_END);
    return call_battle_aiIndexToActorCount_8031980_sub_8031A16(ai_index);
}

/* map_layerRegionEdgeTest_8031A16(r0 = source position, r5 = target) -> r0; flags from the last callee */
Next map_layerRegionEdgeTest_8031A16(void) {
    R0 = count_actors_past_halfplane(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_layerRegionHandler16x16_8031A2E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031A2E(SourceCoords *source,
                                                                      Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_8031A2E(Rec_cursor_blink_setup_cursor *cursor,
                                                                             u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).above_zero;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_8031A2E(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

enum {
    REGION_WIDTH = 16, /* width of the layer region that is checked */
    REGION_HEIGHT = 16 /* height of the layer region that is checked */
};

/* Resolve the AI actor count for a battle target: convert the target to a
 * position relative to the attacker, check it against a 16x16 region to get the
 * cursor/blink step, then map that step to the actor count. */
static u32 find_actor_for_target(SourceCoords *target_pos, Rec_calc_rel_pos_to_target_target *slot) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031A2E(target_pos, slot);
    u32 blink_step = call_textbox_computeCursorBlinkAdvance_80315B8_sub_8031A2E(
        (Rec_cursor_blink_setup_cursor *)rel_pos, 0, REGION_WIDTH, 0, REGION_HEIGHT);
    return call_battle_aiIndexToActorCount_8031980_sub_8031A2E(blink_step);
}

/* battle_layerRegionHandler16x16_8031A2E(r0 = target position, r5 = slot) -> r0 */
Next battle_layerRegionHandler16x16_8031A2E(void) {
    R0 = find_actor_for_target(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountByFieldSide ── */
/* The field's diagonal dividing line runs between this distance on one axis and on the other. */
enum { FIELD_DIAGONAL_EXTENT = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByFieldSide(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC_battle_aiActorCountByFieldSide(u32 *point, u32 y2, u32 y1,
                                                                                       u32 x1, u32 x2) {
    return math_point_left_of_line(point, y2, y1, x1, x2).leftOfLine;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByFieldSide(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Count the actors on the side of the field where the AI target lies.
 * Finds the target's position relative to the field's dividing line, then
 * returns the actor count for that side. */
static u32 ai_actor_count_by_field_side(SourceCoords *target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByFieldSide(target, actor);
    u32 side = call_math_pointLeftOfLineTest_80315DC_battle_aiActorCountByFieldSide(rel_pos, 0, FIELD_DIAGONAL_EXTENT,
                                                                                    FIELD_DIAGONAL_EXTENT, 0);
    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByFieldSide(side);
}

/* battle_aiActorCountByFieldSide(r0 = target, r5 = actor) -> r0 */
Next battle_aiActorCountByFieldSide(void) {
    R0 = ai_actor_count_by_field_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_getChipLockColourOne_8031A5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battleObject_getChipLockColourOne_8031A5E(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* battleObject_getChipLockColourOne_8031A5E: returns the chip-lockout palette
 * index for the locked state. It asks the AI index lookup for entry 1 and
 * returns that lookup's actor count unchanged (the original tail-returns the
 * callee's result). */
static u32 battleObject_getChipLockColourOne(void) {
    return call_battle_aiIndexToActorCount_8031980_battleObject_getChipLockColourOne_8031A5E(1);
}

/* battleObject_getChipLockColourOne_8031A5E(lr) -> r0 */
Next battleObject_getChipLockColourOne_8031A5E(void) {
    R0 = battleObject_getChipLockColourOne();
    RETURN_TO_CALLER();
}

/* ── overworldObject55_ReadStreamEntry_8031A68 ── */
enum { STREAM_ENTRY_SIZE = sizeof(u32), STREAM_END_MARKER = 0xFE };

/* Save the entry's low half, advance the stream, and reset both sentinels. */
void read_stream_entry(u32 stream_addr, const u32 *stream, u16 *last_value, u8 *first_marker, u8 *second_marker) {
    u32 entry = *stream;
    *last_value = entry;
    dword_2013920 = stream_addr + STREAM_ENTRY_SIZE;
    *first_marker = STREAM_END_MARKER;
    *second_marker = STREAM_END_MARKER;
}

Next overworldObject55_ReadStreamEntry_8031A68(void) {
    read_stream_entry(R0, G(u32, R0), G(u16, A_word_2013924), G(u8, A_byte_2013926), G(u8, A_byte_2013927));
    RETURN_TO_CALLER();
}

/* ── checkCoordinateTrigger_8031a7a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r3;
} call_getOWObjectGridCellIndex_80316F8_result;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result call_getOWObjectGridCellIndex_80316F8(
    Rec_check_player_interaction_coords *r0, Rec_dword_2011A20 *r5) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R0 = (u32)(uintptr_t)r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    call_getOWObjectGridCellIndex_80316F8_result left = {R1, R3};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return left;
}

typedef struct {
    u32 r2;
} call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a
call_findFirstEntryWithId_8030B1E_checkCoordinateTrigger_8031a7a(u32 r1, Rec_dword_2011A20 *r5) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a left = {R2};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return left;
}

typedef struct {
    bool z, n;
} call_TestEventFlag_result_checkCoordinateTrigger_8031a7a;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_checkCoordinateTrigger_8031a7a
call_TestEventFlag_checkCoordinateTrigger_8031a7a(u32 r0) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    call_TestEventFlag_result_checkCoordinateTrigger_8031a7a left = {ZERO_FLAG(), NEGATIVE_FLAG()};
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return left;
}

#define TRIGGER_X_OFFSET     0xA    /* s16 coordinate in the caller's position data that is range-checked */
#define TRIGGER_LAST_FLAGGED 0xE    /* results up to this one also need their event flag set */
#define TRIGGER_FLAG_BASE    0x16EF /* event flag of result N is TRIGGER_FLAG_BASE + N */

/* register form: a call through a jump-table address, whose shape tests receive the
 * lookup state in fixed registers (r0-r7 and r12), which no typed wrapper covers.
 * A nonzero result means "hit". */
static u32 run_trigger_test(u32 handler, u32 coords, u32 cell, u32 entry, u32 width, u32 triggers, u32 table_offset,
                            u32 record, u32 type) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R0 = coords;
    R1 = cell;
    R2 = entry;
    R3 = width;
    R4 = handler;
    R5 = triggers;
    R6 = table_offset;
    R7 = record;
    R12 = type;
    GUEST_CALL_ADDR(handler);
    u32 left = R0;
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
    return left;
}

/* Find the first trigger in the grid cell under `coords` that the position hits. */
CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords) {
    CoordinateTrigger trigger = {0, 0, 0};
    u32 cell, entry;

    dword_200F3D0 = (Rec_camera_move_by_delta_camera *)coords;
    cell = call_getOWObjectGridCellIndex_80316F8(coords, G(Rec_dword_2011A20, A_dword_2013920)).r1;
    entry =
        call_findFirstEntryWithId_8030B1E_checkCoordinateTrigger_8031a7a(cell, G(Rec_dword_2011A20, A_dword_2013920))
            .r2;
    if (entry == 0) {
        return trigger;
    }

    /* entries are { u16 cell; u16 record offset }, grouped by cell */
    for (; LD16(entry) == cell; entry += 4) {
        Rec_find_coordinate_trigger_record *record =
            G(Rec_find_coordinate_trigger_record, LD16(entry + 2) + dword_2013920);
        s32 start = record->unk_00;
        s32 position = coords->unk_0A;
        u32 width, type, table_offset, handler, result;

        if (position < start) {
            continue;
        }
        width = record->unk_02;
        if (position > (s32)(start + width)) {
            continue;
        }

        /* run the shape test for this record's type */
        dword_2013934 = (u32)(uintptr_t)record;
        type = record->unk_03;
        table_offset = type * 4;
        handler = jt_8031B10[table_offset / sizeof(*jt_8031B10)];
        result = run_trigger_test(handler, (uintptr_t)coords, cell, entry, width, A_dword_2013920, table_offset,
                                  (u32)(uintptr_t)record, type);
        if (result == 0) {
            continue;
        }

        trigger.id = result;
        trigger.result = result;
        trigger.type = type;
        /* TestEventFlag: Z set when the flag is clear */
        if ((s32)result <= TRIGGER_LAST_FLAGGED &&
            call_TestEventFlag_checkCoordinateTrigger_8031a7a(result + TRIGGER_FLAG_BASE).z) {
            trigger.id = 0;
        }
        return trigger;
    }
    return trigger;
}

/* checkCoordinateTrigger_8031a7a(r0 = coords) -> r0 = trigger id, r1 = test result, r2 = type */
/* register form: the lookup and the trigger tests overwrite r4-r9 and r12, which must be
 * restored for the caller, and the original also returns the entry value of r8 in r3 */
Next checkCoordinateTrigger_8031a7a(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    CoordinateTrigger trigger = find_coordinate_trigger(G(Rec_check_player_interaction_coords, R0));

    R0 = trigger.id;
    R1 = trigger.result;
    R2 = trigger.type;
    R3 = saved_r8;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── chatbox_getCursorBlinkState_8031B7C ── */
/* chatbox_getCursorBlinkState_8031B7C: 08031B7C-08031B94 THUMB, bn6f asm03_0.s:26408
 * Returns the blink state byte when mode == 1, else 0.
 * The chatbox state base (dword_2013920) is always returned alongside it. */

/* Start of the chatbox state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    Rec_chatbox_getCursorBlinkState_blink_state_ptr *BlinkState;
} ChatboxBlinkState;

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode) {
    ChatboxBlinkResult result;

    result.state_base = A_dword_2013920;
    if (mode != 1) {
        result.blink_state = 0;
        return result;
    }
    /* Follow the state's blink record pointer and read its blink byte. */
    const ChatboxBlinkState *chatbox = (const ChatboxBlinkState *)&dword_2013920;
    result.blink_state = chatbox->BlinkState->unk_01;
    return result;
}

/* chatbox_getCursorBlinkState_8031B7C(r0 = mode) -> r0, r5 */
Next chatbox_getCursorBlinkState_8031B7C(void) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(R0);
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── returnZero_8031B94 ── */
/*
 * returnZero_8031B94: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031B94-08031B9A
 * THUMB, bn6f asm03_0.s:26894). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031B94_typed) */
static Next L_returnZero_8031B94(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031B94: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08031B96: mov r0, #0 */
    r0 = 0;
    /* 08031B98: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8031B94_typed(void) {
    u32 return_address = LR;
    run(L_returnZero_8031B94);
    LR = return_address;
}

/*
 * returnZero_8031B94() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next returnZero_8031B94(void) {
    sub_8031B94_typed();
    return DONE;
}

/* ── battleObject_checkCollisionWithTarget_8031B9A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline const u32 *call_battle_calcRelPosToTarget_803172E(SourceCoords *source,
                                                                Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* The directed edge the relative position is tested against. */
enum { HIT_EDGE_LINE_P = 4, HIT_EDGE_LINE_Q = 4, HIT_EDGE_LINE_R = 0, HIT_EDGE_LINE_S = 0x10 };

/* Compute the object's position relative to the target, test it against the hit edge,
 * then pass the side flag on as the mode of the cursor blink state query. */
static ChatboxBlinkResult battleObject_checkCollisionWithTarget(SourceCoords *object,
                                                                Rec_calc_rel_pos_to_target_target *target) {
    const u32 *relativePoint = call_battle_calcRelPosToTarget_803172E(object, target);
    struct HalfPlaneTest sideTest =
        half_plane_test(relativePoint, HIT_EDGE_LINE_P, HIT_EDGE_LINE_Q, HIT_EDGE_LINE_R, HIT_EDGE_LINE_S);

    return chatbox_getCursorBlinkState(sideTest.inside);
}

/* battleObject_checkCollisionWithTarget_8031B9A: r0 r5 -> r0 r5 */
Next battleObject_checkCollisionWithTarget_8031B9A(void) {
    ChatboxBlinkResult result =
        battleObject_checkCollisionWithTarget(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── text_setupTextboxAndStartPrint_8031BB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(u32 cursor,
                                                                                                        u32 r2, u32 r3,
                                                                                                        u32 r4,
                                                                                                        u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blink_state;
    u32 cursor_aux;
} call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2
call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2){result.blink_state,
                                                                                                    result.state_base};
}

/* Fixed parameters of the cursor-blink textbox print. The names describe the
 * first, second and fifth arguments of the blink-advance call; their exact
 * meaning is inferred from the call and should be confirmed against the game. */
enum {
    TEXTBOX_BLINK_WIDTH = 8,   /* first fixed argument after the object position */
    TEXTBOX_BLINK_HEIGHT = 8,  /* second fixed argument */
    TEXTBOX_BLINK_LIMIT = 0x10 /* last fixed argument */
};

/* Result of the two-value return: the final blink state and the auxiliary value
 * the original leaves in the second return register. */
typedef struct {
    u32 blink_state;
    u32 cursor_aux;
} TextboxSetupResult;

/* Locate the target relative to the object, start the cursor-blink textbox
 * print with fixed parameters, then query the chatbox blink state. */
static TextboxSetupResult setup_textbox_and_start_print(SourceCoords *object,
                                                        Rec_calc_rel_pos_to_target_target *target) {
    u32 relative = call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(object, target);

    u32 advance = call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(
        relative, TEXTBOX_BLINK_WIDTH, TEXTBOX_BLINK_HEIGHT, 0, TEXTBOX_BLINK_LIMIT);

    call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2 state =
        call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(advance);

    TextboxSetupResult result = {state.blink_state, state.cursor_aux};
    return result;
}

/* text_setupTextboxAndStartPrint_8031BB2: r0 r5 -> r0 r5 */
Next text_setupTextboxAndStartPrint_8031BB2(void) {
    TextboxSetupResult result =
        setup_textbox_and_start_print(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.cursor_aux;
    RETURN_TO_CALLER();
}

/* ── textbox_StepAndRefreshWindow_8031BCA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(u32 cursor,
                                                                                                      u32 r2, u32 r3,
                                                                                                      u32 r4, u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blinkState;
    u32 blinkExtra;
} call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA
call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA){result.blink_state,
                                                                                                  result.state_base};
}

/* Blink advance parameters passed by the textbox refresh (meaning of the values not yet known). */
enum {
    CURSOR_BLINK_ADVANCE_RANGE = 0x10,
    CURSOR_BLINK_ADVANCE_STEP_A = 8,
    CURSOR_BLINK_ADVANCE_STEP_B = 8,
};

/* textbox_StepAndRefreshWindow_8031BCA: 08031BCA-08031BE2 THUMB, bn6f asm03_0.s:26471
 * Steps the textbox cursor: derive the battle target's relative position, advance the
 * cursor blink with fixed parameters, then read back the blink state.
 * Returns the blink state and the extra value the original leaves in r0 and r5. */
typedef struct {
    u32 blinkState;
    u32 blinkExtra;
} CursorRefreshResult;

static CursorRefreshResult textbox_stepAndRefreshWindow(SourceCoords *targetArg,
                                                        Rec_calc_rel_pos_to_target_target *refArg) {
    CursorRefreshResult result;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(targetArg, refArg);
    u32 blinkAdvance = call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(
        relPos, 0, CURSOR_BLINK_ADVANCE_RANGE, CURSOR_BLINK_ADVANCE_STEP_A, CURSOR_BLINK_ADVANCE_STEP_B);
    call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA state =
        call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(blinkAdvance);
    result.blinkState = state.blinkState;
    result.blinkExtra = state.blinkExtra;
    return result;
}

/* Thin adapter: r0 and r5 in, r0 and r5 out. */
Next textbox_StepAndRefreshWindow_8031BCA(void) {
    CursorRefreshResult res =
        textbox_stepAndRefreshWindow(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.blinkState;
    R5 = res.blinkExtra;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkInAttackRange_08031BE2 ── */
/* Attack-range bounds for the half-plane test: the edge offset is 0, and the
 * width and extent are fixed. */
enum {
    ATTACK_RANGE_WIDTH = 0x10,
    ATTACK_RANGE_EXTENT = 0xC,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).relative_position;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(
    u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blinkState;
    u32 extent;
} call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2
call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2){
        result.blink_state, result.state_base};
}

/* Result of the check: the blink state, and the extent value the lookup left behind. */
typedef struct {
    u32 blinkState;
    u32 extent;
} CheckInRangeResult;

/* Relative position of the battle object to its target, then a half-plane test
 * against fixed bounds (offset 0, width ATTACK_RANGE_WIDTH, extent ATTACK_RANGE_EXTENT),
 * then the chatbox cursor blink lookup on the test result. */
static CheckInRangeResult battleObject_checkInAttackRange(SourceCoords *battleObject,
                                                          Rec_calc_rel_pos_to_target_target *target) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(battleObject, target);
    u32 halfPlaneResult = call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(
        relPos, 0, ATTACK_RANGE_WIDTH, ATTACK_RANGE_EXTENT, ATTACK_RANGE_EXTENT);
    call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2 blink =
        call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(halfPlaneResult);

    CheckInRangeResult result;
    result.blinkState = blink.blinkState;
    result.extent = blink.extent;
    return result;
}

/* battleObject_checkInAttackRange_08031BE2(r0 = battleObject, r5 = target) -> r0, r5 */
Next battleObject_checkInAttackRange_08031BE2(void) {
    CheckInRangeResult result =
        battleObject_checkInAttackRange(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blinkState;
    R5 = result.extent;
    RETURN_TO_CALLER();
}

/* ── battle_aiUpdate_8031BFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

PanelHitRegs_battleObject_isHitByPanelRectangle_8031570 battleObject_panelHitHead(
    Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb);
/* generated wrapper: battleObject_isHitByPanelRectangle_8031570 calls its typed function battleObject_panelHitHead directly (C values, no guest registers) */
static inline u32 call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(u32 obj, u32 ya, u32 yb,
                                                                                          u32 xa, u32 xb) {
    return battleObject_panelHitHead(G(Rec_battleObject_panelHitHead_obj, obj), ya, yb, xa, xb).hit;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blinkState;
    u32 blinkAux;
} call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA
call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA){result.blink_state,
                                                                                     result.state_base};
}

/* Panel rectangle used by the hit test: x = 0, y = 0x10, size 0x10. */
static const u32 PANEL_RECT_X = 0;
static const u32 PANEL_RECT_Y = 0x10;
static const u32 PANEL_RECT_SIZE = 0x10;

/* Result of battle_aiUpdate_8031BFA: the chatbox cursor blink state and the
 * second value the blink read leaves behind. */
typedef struct {
    u32 blinkState;
    u32 blinkAux;
} AiUpdateResult;

/* Find the target-relative position, test whether that position hits the
 * panel rectangle, then read the chatbox cursor blink state using the hit
 * result. Only the hit flag of the rectangle test is kept; its other outputs
 * are scratch values. */
static AiUpdateResult battle_aiUpdate(SourceCoords *targetArg, Rec_calc_rel_pos_to_target_target *entityArg) {
    AiUpdateResult res;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(targetArg, entityArg);
    u32 hit = call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(relPos, PANEL_RECT_X,
                                                                                      PANEL_RECT_Y, PANEL_RECT_SIZE, 0);
    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA blink =
        call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(hit);
    res.blinkState = blink.blinkState;
    res.blinkAux = blink.blinkAux;
    return res;
}

/* battle_aiUpdate_8031BFA(r0, r5) -> r0, r5 */
Next battle_aiUpdate_8031BFA(void) {
    AiUpdateResult res = battle_aiUpdate(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.blinkState;
    R5 = res.blinkAux;
    RETURN_TO_CALLER();
}

/* ── map_coordTriggerEdgeTest_8031C12 ── */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

enum {
    /* The trigger edge runs from (0, 0) to (16, 16), relative to the target. */
    TRIGGER_EDGE_START = 0,
    TRIGGER_EDGE_END = 0x10
};

/* Coordinate-trigger edge test: takes the position relative to the target,
 * checks which side of the trigger edge it falls on, and hands that answer
 * (1 = negative side) to the chatbox cursor blink query, whose result it returns. */
static ChatboxBlinkResult test_trigger_edge(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult relative = calc_rel_pos_to_target(source, target);
    struct HalfPlaneTest side = half_plane_test(relative.relative_position, TRIGGER_EDGE_START, TRIGGER_EDGE_END,
                                                TRIGGER_EDGE_START, TRIGGER_EDGE_END);
    return chatbox_getCursorBlinkState(side.inside);
}

/* map_coordTriggerEdgeTest_8031C12(r0 = source coords, r5 = target record) -> r0, r5 */
Next map_coordTriggerEdgeTest_8031C12(void) {
    ChatboxBlinkResult result = test_trigger_edge(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosAndAdvanceTextboxBlink_8031C2A ── */
/* Cursor blink period in frames, passed to the textbox blink advance. */
enum { CURSOR_BLINK_PERIOD = 0x10 };

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Relative position of `target` from `source`, then advance the textbox cursor blink
 * with fixed parameters (advance step 1, period CURSOR_BLINK_PERIOD) and return the
 * resulting chatbox blink state. */
static ChatboxBlinkResult calc_rel_pos_and_advance_textbox_blink(SourceCoords *source,
                                                                 Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult rel_pos = calc_rel_pos_to_target(source, target);
    CursorBlinkRegs blink = cursor_blink_setup((Rec_cursor_blink_setup_cursor *)rel_pos.relative_position, 1,
                                               CURSOR_BLINK_PERIOD, 1, CURSOR_BLINK_PERIOD);
    return chatbox_getCursorBlinkState(blink.above_zero);
}

/* battle_calcRelPosAndAdvanceTextboxBlink_8031C2A: 08031C2A-08031C42 THUMB
 * source, target -> blink state and chatbox state base (from the blink state call) */
Next battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(void) {
    ChatboxBlinkResult result =
        calc_rel_pos_and_advance_textbox_blink(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_aiPointLeftOfLineSideTest_8031C42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiPointLeftOfLineSideTest_8031C42(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, target).relative_position;
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC_battle_aiPointLeftOfLineSideTest_8031C42(u32 point, u32 y2,
                                                                                                 u32 y1, u32 x1,
                                                                                                 u32 x2) {
    return math_point_left_of_line(G(u32, point), y2, y1, x1, x2).leftOfLine;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

enum {
    AI_SIDE_LINE_END = 0xE /* far coordinate of the fixed diagonal line used by the side test */
};

/* AI side-of-line check: take the position relative to the target, test whether it lies left of a
 * fixed diagonal line, and feed that verdict to the cursor blink query, whose result is returned. */
static ChatboxBlinkResult ai_point_left_of_line_side_test(SourceCoords *source,
                                                          Rec_calc_rel_pos_to_target_target *target) {
    u32 relative_pos = call_battle_calcRelPosToTarget_803172E_battle_aiPointLeftOfLineSideTest_8031C42(source, target);

    u32 left_of_line = call_math_pointLeftOfLineTest_80315DC_battle_aiPointLeftOfLineSideTest_8031C42(
        relative_pos, 0, AI_SIDE_LINE_END, AI_SIDE_LINE_END, 0);

    return chatbox_getCursorBlinkState(left_of_line);
}

/* battle_aiPointLeftOfLineSideTest_8031C42(r0, r5) -> r0, r5 */
Next battle_aiPointLeftOfLineSideTest_8031C42(void) {
    ChatboxBlinkResult result =
        ai_point_left_of_line_side_test(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── sub_8031C5A ── */
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Ask the chatbox for the battle textbox cursor blink state.
 * Mode 1 reads the state byte (any other mode yields 0). */
static ChatboxBlinkResult query_cursor_blink_state(void) {
    return chatbox_getCursorBlinkState(1);
}

/* sub_8031C5A() -> blink state, chatbox state base */
Next sub_8031C5A(void) {
    ChatboxBlinkResult result = query_cursor_blink_state();
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_getCursorBlinkIfTargetOnNegativeSide ── */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Half-plane test edge: runs from the start point to the end point. */
enum {
    HALF_PLANE_EDGE_START_X = 2,
    HALF_PLANE_EDGE_START_Y = 2,
    HALF_PLANE_EDGE_END_X = 0,
    HALF_PLANE_EDGE_END_Y = 0x10,
};

/* Cursor blink for a target on the negative side: relative position of the target,
 * a half-plane test against a fixed edge, then the blink state.
 * Returns the blink state and the chatbox state base that the chatbox query hands back. */
static ChatboxBlinkResult cursor_blink_on_negative_side(SourceCoords *source,
                                                        Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult rel_pos = calc_rel_pos_to_target(source, target);
    /* The first member of the result is the address of the relative-position block;
     * the header names it after a register, so it is read through the result's address. */
    const u32 *rel_pos_block = *(u32 **)&rel_pos;
    struct HalfPlaneTest test = half_plane_test(rel_pos_block, HALF_PLANE_EDGE_START_X, HALF_PLANE_EDGE_START_Y,
                                                HALF_PLANE_EDGE_END_X, HALF_PLANE_EDGE_END_Y);
    return chatbox_getCursorBlinkState(test.inside);
}

/* battle_getCursorBlinkIfTargetOnNegativeSide (0x08031C64): source and target -> blink state */
Next battle_getCursorBlinkIfTargetOnNegativeSide(void) {
    ChatboxBlinkResult result =
        cursor_blink_on_negative_side(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderBattleCursorStep_8031C7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

/* blinkMode: 1 if the blink advances this step, else 0. The scratch fields are
 * values the callee leaves in working registers; this step does not use them. */
CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(u32 cursor,
                                                                                                        u32 r2, u32 r3,
                                                                                                        u32 r4,
                                                                                                        u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Fixed cursor geometry passed to the blink-advance step: size and span. */
enum {
    CURSOR_BLINK_SIZE = 0xE,
    CURSOR_BLINK_SPAN = 0x10,
};

/* Battle cursor step: position the cursor, advance its blink timer with fixed
 * cursor geometry, then read back the blink state. Returns that blink state. */
static ChatboxBlinkResult chatbox_render_battle_cursor_step(SourceCoords *source,
                                                            Rec_calc_rel_pos_to_target_target *target) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(source, target);
    /* Cursor geometry: size, size, unused offset, span */
    u32 blinkMode = call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(
        relPos, CURSOR_BLINK_SIZE, CURSOR_BLINK_SIZE, 0, CURSOR_BLINK_SPAN);
    return chatbox_getCursorBlinkState(blinkMode);
}

/* chatbox_renderBattleCursorStep_8031C7C: r0 r5 -> r0 r5 */
Next chatbox_renderBattleCursorStep_8031C7C(void) {
    ChatboxBlinkResult blink =
        chatbox_render_battle_cursor_step(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = blink.blink_state;
    R5 = blink.state_base;
    RETURN_TO_CALLER();
}

/* ── battle_aiStorySub3_8031C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(
    SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult result = calc_rel_pos_to_target(source, target);
    return (u32)(uintptr_t)result.relative_position;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(u32 cursor, u32 r2, u32 r3,
                                                                                            u32 r4, u32 r5) {
    return cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, cursor), r2, r3, r4, r5).above_zero;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct {
    u32 blink_state;
    u32 blink_flag;
} call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94
call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94){result.blink_state,
                                                                                        result.state_base};
}

/* battle_aiStorySub3_8031C94: runs the relative-position calculation, advances the
 * textbox cursor blink with fixed parameters (mode 0, step 0x10, rate 2, count 2),
 * then reads the chatbox cursor blink state. The result is the chatbox's state and flag. */
typedef struct {
    u32 blink_state;
    u32 blink_flag;
} StoryBlinkResult;

static StoryBlinkResult ai_story_sub3_cursor_update(SourceCoords *target, Rec_calc_rel_pos_to_target_target *rel_arg) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(target, rel_arg);

    /* Fixed blink parameters passed to the textbox routine. */
    const u32 blink_mode = 0;
    const u32 blink_step = 0x10;
    const u32 blink_rate = 2;
    const u32 blink_count = 2;
    u32 advanced = call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(
        rel_pos, blink_mode, blink_step, blink_rate, blink_count);

    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94 state =
        call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(advanced);
    StoryBlinkResult result = {state.blink_state, state.blink_flag};
    return result;
}

/* battle_aiStorySub3_8031C94(r0 = target, r5 = rel_arg) -> r0, r5 */
Next battle_aiStorySub3_8031C94(void) {
    StoryBlinkResult result =
        ai_story_sub3_cursor_update(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.blink_flag;
    RETURN_TO_CALLER();
}

/* ── sub_8031CAC ── */
/* Directed edge of the hard-coded half-plane test applied to the target's relative position. */
enum { TEST_EDGE_P = 0, TEST_EDGE_Q = 16, TEST_EDGE_R = 14, TEST_EDGE_S = 14 };

RelPosResult calc_rel_pos_to_target(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target);
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);

/* Test which side of a fixed edge the target's relative position is on, and use the answer
 * as the mode for reading the chatbox cursor blink state. */
static ChatboxBlinkResult update_target_cursor_blink(SourceCoords *source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult relative = calc_rel_pos_to_target(source, target);
    struct HalfPlaneTest test =
        half_plane_test(relative.relative_position, TEST_EDGE_P, TEST_EDGE_Q, TEST_EDGE_R, TEST_EDGE_S);
    return chatbox_getCursorBlinkState(test.inside);
}

Next sub_8031CAC(void) {
    ChatboxBlinkResult result =
        update_target_cursor_blink(G(SourceCoords, R0), G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}
