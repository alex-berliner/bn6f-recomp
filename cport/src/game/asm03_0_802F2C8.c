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
    PALETTE_SCRATCH_SIZE = 0x80,  /* bytes in the palette scratch buffer */
    PALETTE_BLANK_VALUE = 0x80,   /* fill value: blank palette entry */
};

/* Fill the palette scratch buffer with blank entries and clear dword_2001140. */
static void reset_palette_scratch(void) {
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
 * index to 0, which makes the game run startscreen_render_802F544 next.
 * The wrapper call leaves r2/r3/c/v as ZeroFillByWord set them. */
void startScreen_clear_and_reset_index(Toolkit *toolkit) {
    /* eStartScreen is 0x20 bytes, zero-filled by words */
    call_ZeroFillByWord(A_eStartScreen, ZERO_FILL_SMALL_BUFFER);

    /* Write 0 to the main jump-table index byte, selecting the render step */
    u8 *index_ptr = G(u8, toolkit->MainJumptableIndexPtr);
    ST8((u32)(uintptr_t)index_ptr, 0);
}

/* startScreen_init_802F530(r10 = toolkit) -> nz = Z (result 0) */
Next startScreen_init_802F530(void) {
    startScreen_clear_and_reset_index(G(Toolkit, R10));
    SET_FLAGS_NZ(0);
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

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size(G(Toolkit, A_eToolkit));
}

void init_start_screen_gfx_startScreen_initGfx_802FCC0(void);
/* generated wrapper: startScreen_initGfx_802FCC0 calls its typed function init_start_screen_gfx_startScreen_initGfx_802FCC0 directly (C values, no guest registers) */
static inline void call_startScreen_initGfx_802FCC0(void) {
    init_start_screen_gfx_startScreen_initGfx_802FCC0();
}

typedef struct { u32 r0, r2, r5; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R0, R2, R5 };
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in, Toolkit *toolkit);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in, &eToolkit);
}

typedef struct { u32 r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnims_result;
/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result call_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_save_validateInfoBlockFromSram_803FA42_result;
/* register form: generated wrapper: save_validateInfoBlockFromSram_803FA42 has no typed C interface yet */
static inline call_save_validateInfoBlockFromSram_803FA42_result call_save_validateInfoBlockFromSram_803FA42(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_validateInfoBlockFromSram_803FA42);
    return (call_save_validateInfoBlockFromSram_803FA42_result){ R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_toolkit_initAndVerifyWorkArea_0803F838_result;
/* register form: generated wrapper: toolkit_initAndVerifyWorkArea_0803F838 has no typed C interface yet */
static inline call_toolkit_initAndVerifyWorkArea_0803F838_result call_toolkit_initAndVerifyWorkArea_0803F838(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(toolkit_initAndVerifyWorkArea_0803F838);
    return (call_toolkit_initAndVerifyWorkArea_0803F838_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

TitleScreenIcons count_title_screen_icons(void);
typedef struct { u32 count; u32 bitmask; } call_GetTitleScreenIconCount_result;
/* generated wrapper: GetTitleScreenIconCount calls its typed function count_title_screen_icons directly (C values, no guest registers) */
static inline call_GetTitleScreenIconCount_result call_GetTitleScreenIconCount(void) {
    TitleScreenIcons result = count_title_screen_icons();
    return (call_GetTitleScreenIconCount_result){ result.count, result.bitmask };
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
    ST8(screen + oStartScreen_JumpTableOff_00, 4);
    ST8(screen + oStartScreen_SubState, 0);

    call_save_validateInfoBlockFromSram_803FA42_result save =
        call_save_validateInfoBlockFromSram_803FA42(
            anims.r7, anims.r8, anims.r9, anims.r11, anims.r12);

    if (call_toolkit_initAndVerifyWorkArea_0803F838(
            save.r7, save.r8, save.r9, save.r11, save.r12).z) {
        /* Enable Continue and load the saved achievement icons. */
        ST8(screen + oStartScreen_SubState, 1);

        call_GetTitleScreenIconCount_result icons = call_GetTitleScreenIconCount();
        ST8(screen + oStartScreen_NumIcons, icons.count);
        ST16(screen + oStartScreen_AchievmentFlags, icons.bitmask);
    }

    /* Default to Continue when available, otherwise New Game. */
    u8 cursor = LD8(screen + oStartScreen_SubState) != 0;
    u8 numChoices = 1 + cursor;
    if (!call_startScreen_TstZero())
        numChoices++;

    ST8(screen + oStartScreen_CurrCursorPos, cursor);
    ST8(screen + oStartScreen_NumChoices, numChoices);
    ST8(screen + oStartScreen_SpriteIndex, 0);
}

Next startScreen_initGfx_802F574(void) {
    init_start_screen_gfx(R5);
    RETURN_TO_CALLER();
}

/* ── startscreen_802F60C ── */
static void call_start_screen_handler_startscreen_802F60C(u32 address, u32 offset, u32 self) { /* register form: calls through a guest code address (noted by the tool) */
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

static void trigger_start_screen_render(u32 startScreen) {
    call_SetRenderInfoLCDControl_startscreen_render_trigger_802F624(0x1741);

    /* Switch to the start screen state handler and reset its substate. */
    ST8(startScreen + oStartScreen_JumpTableOff_00, 8);
    ST8(startScreen + oStartScreen_JumpTableOff_01, 0);
}

Next startscreen_render_trigger_802F624(void) {
    trigger_start_screen_render(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_RunStateHandler_802F63C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: loadTitleBlob_802FB10 has no typed C interface yet */
static inline void call_loadTitleBlob_802FB10(void) {
    GUEST_CALL(loadTitleBlob_802FB10);
}

static void call_start_screen_handler(u32 handler, u32 stateOffset, u32 self) { /* register form: calls through a guest code address (noted by the tool) */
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

static void update_start_screen_fade(u32 startScreen) {
    /* Select the next start screen handler when the fade check clears Z. */
    if (!call_IsScreenFadeActive_sub_802F6A4())
        ST8(startScreen + oStartScreen_JumpTableOff_01, 8);
}

Next sub_802F6A4(void) {
    update_start_screen_fade(R5);
    RETURN_TO_CALLER();
}

/* ── sub_802F6B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_sub_802F6B2;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_802F6B2 call_SetScreenFade_sub_802F6B2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_802F6B2){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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

u32 update_start_screen_state(u32 start_screen);
/* generated wrapper: sub_802FD54 calls its typed function update_start_screen_state directly (C values, no guest registers) */
static inline void call_sub_802FD54(u32 start_screen) {
    update_start_screen_state(start_screen);
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_menu_onStartPressBeginTransition_802F7E8_result;
/* register form: generated wrapper: menu_onStartPressBeginTransition_802F7E8 has no typed C interface yet */
static inline call_menu_onStartPressBeginTransition_802F7E8_result call_menu_onStartPressBeginTransition_802F7E8(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(menu_onStartPressBeginTransition_802F7E8);
    return (call_menu_onStartPressBeginTransition_802F7E8_result){ R8, R9, R10, R11, R12 };
}

void run_periodic_script_list(void);
/* generated wrapper: sub_802F88E calls its typed function run_periodic_script_list directly (C values, no guest registers) */
static inline void call_sub_802F88E(void) {
    run_periodic_script_list();
}

static void update_start_screen_countdown(u32 transitionArg, u32 screen) {
    u16 timer = LD16(screen + 4);

    /* Advance to the fade state when the countdown expires. */
    if (timer == 0) {
        ST8(screen + oStartScreen_JumpTableOff_01, 0x10);
        call_SetScreenFade_sub_802F6B2(0xC, 0x10);
        return;
    }

    --timer;
    ST16(screen + 4, timer);

    /* Play the sound cue with 300 frames remaining. */
    if (timer == 0x12C) {
        call_sound_dispatchCueHandler_800068A(0x1F, 0x10);
        return;
    }

    /* Wait for the title animation before handling Start. */
    if (timer >= 0xA0A)
        return;
    if (!call_startScreen_IsTitleAnimationFinished_803E928())
        return;

    call_sub_802FD54(screen);
    call_menu_onStartPressBeginTransition_802F7E8(transitionArg, screen);
    call_sub_802F88E();
}

Next sub_802F6B2(void) {
    update_start_screen_countdown(R2, R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_UpdateAndRenderFrame_802F704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r10; } call_sub_802F81C_result;
/* register form: generated wrapper: sub_802F81C has no typed C interface yet */
static inline call_sub_802F81C_result call_sub_802F81C(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_802F81C);
    return (call_sub_802F81C_result){ R5, R10 };
}

u32 update_start_screen_frame(u32 screen);
/* generated wrapper: startScreen_updateFrame_802F8D8 calls its typed function update_start_screen_frame directly (C values, no guest registers) */
static inline void call_startScreen_updateFrame_802F8D8(u32 screen) {
    update_start_screen_frame(screen);
}

static void update_and_render_start_screen(u32 frameArg, u32 self) {
    self = call_sub_802F81C(frameArg, self).r5;
    call_startScreen_updateFrame_802F8D8(self);
}

Next startScreen_UpdateAndRenderFrame_802F704(void) {
    update_and_render_start_screen(R2, R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_update_802F710 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_startScreen_updateFrame_802F8D8_result_startScreen_update_802F710;
/* register form: generated wrapper: startScreen_updateFrame_802F8D8 has no typed C interface yet */
static inline call_startScreen_updateFrame_802F8D8_result_startScreen_update_802F710 call_startScreen_updateFrame_802F8D8_startScreen_update_802F710(u32 r5) {
    R5 = r5;
    GUEST_CALL(startScreen_updateFrame_802F8D8);
    return (call_startScreen_updateFrame_802F8D8_result_startScreen_update_802F710){ R5 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: zeroFill_e20094C0 has no typed C interface yet */
static inline void call_zeroFill_e20094C0(void) {
    GUEST_CALL(zeroFill_e20094C0);
}

/* register form: generated wrapper: palette_clearEPalette20097a0_80023A8 has no typed C interface yet */
static inline void call_palette_clearEPalette20097a0_80023A8(void) {
    GUEST_CALL(palette_clearEPalette20097a0_80023A8);
}

typedef struct { u32 r2, r3, r4, r5; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result){ R2, R3, R4, R5 };
}

typedef struct { u32 r2, r4, r7; } call_zeroFill_813D960_result;
/* register form: generated wrapper: zeroFill_813D960 has no typed C interface yet */
static inline call_zeroFill_813D960_result call_zeroFill_813D960(void) {
    GUEST_CALL(zeroFill_813D960);
    return (call_zeroFill_813D960_result){ R2, R4, R7 };
}

typedef struct { u32 r2; } call_clear_e200AD04_result;
/* register form: generated wrapper: clear_e200AD04 has no typed C interface yet */
static inline call_clear_e200AD04_result call_clear_e200AD04(void) {
    GUEST_CALL(clear_e200AD04);
    return (call_clear_e200AD04_result){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_resetStateForNewBattle_803F6B0_result;
/* register form: generated wrapper: battle_resetStateForNewBattle_803F6B0 has no typed C interface yet */
static inline call_battle_resetStateForNewBattle_803F6B0_result call_battle_resetStateForNewBattle_803F6B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetStateForNewBattle_803F6B0);
    return (call_battle_resetStateForNewBattle_803F6B0_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4; bool z, n, c, v; } call_init_eStartScreenAnimationControl200B1A0_1_result;
/* register form: generated wrapper: init_eStartScreenAnimationControl200B1A0_1 has no typed C interface yet */
static inline call_init_eStartScreenAnimationControl200B1A0_1_result call_init_eStartScreenAnimationControl200B1A0_1(void) {
    GUEST_CALL(init_eStartScreenAnimationControl200B1A0_1);
    return (call_init_eStartScreenAnimationControl200B1A0_1_result){ R2, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
    if (LD16(screen + 4) != 0)
        screen = call_startScreen_updateFrame_802F8D8_startScreen_update_802F710(screen).r5;

    if (call_IsScreenFadeActive().z)
        return;

    if (LD16(screen + 4) != 0) {
        /* Select the load-game state and clear its substate. */
        ST16(screen + oStartScreen_JumpTableOff_00, 0x0C);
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
typedef struct { u32 result; bool z; } call_IsScreenFadeActive_result_sub_802F81C;
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline call_IsScreenFadeActive_result_sub_802F81C call_IsScreenFadeActive_sub_802F81C(void) {
    u32 result = screen_fade_active_flag();
    return (call_IsScreenFadeActive_result_sub_802F81C){ result, (u32)result == (u32)1 };
}

u32 music_game_state_tick(u32 r0_in, u32 r2_in, Toolkit *toolkit);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784_sub_802F81C(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in, &eToolkit);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r5; } call_SetScreenFade_result_sub_802F81C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_802F81C call_SetScreenFade_sub_802F81C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_802F81C){ R5 };
}

/* Confirm the selection with A or Start, or move the cursor with Up/Down. */
static void handle_menu_selection(u32 menu, u32 soundArg) {
    u32 joypad = LD32(A_eToolkit + oToolkit_JoypadPtr);

    if (LD16(joypad + oJoypad_Pressed) & 0x09) {
        call_IsScreenFadeActive_result_sub_802F81C fade = call_IsScreenFadeActive_sub_802F81C();
        if (fade.z)
            return;

        call_musicGameState_8000784_sub_802F81C(fade.result, soundArg);
        call_PlaySoundEffect(0x9D, soundArg);
        ST8(menu + 1, 0x10);
        call_SetScreenFade_sub_802F81C(0x0C, 0x10);
        return;
    }

    u32 previous, selection;
    if (LD16(joypad + 4) & 0x40) {
        /* Wrap upward from the first entry to the last. */
        previous = LD8(menu + 8);
        selection = previous ? previous - 1 : LD8(menu + 9) - 1u;
    } else if (LD16(joypad + 4) & 0x80) {
        /* Wrap downward from the last entry to the first. */
        previous = LD8(menu + 8);
        u32 count = LD8(menu + 9);
        selection = previous + 1;
        if (selection >= count)
            selection = 0;
        soundArg = count;
    } else {
        return;
    }

    ST8(menu + 8, selection);
    if (selection != previous)
        call_PlaySoundEffect(SOUND_UNK_66, soundArg);
}

Next sub_802F81C(void) {
    handle_menu_selection(R5, R2);
    RETURN_TO_CALLER();
}

/* ── sub_802F88E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_scriptListRun_8001158_result_sub_802F88E;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_sub_802F88E call_scriptListRun_8001158_sub_802F88E(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_sub_802F88E){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the script list on frames 0 through 32 of each 64-frame cycle. */
void run_periodic_script_list(void) {
    u32 frame_ptr = LD32(A_eToolkit + oToolkit_CurFramePtr);
    u16 frame = LD16(frame_ptr);

    if ((frame & 0x3F) <= 0x20)
        call_scriptListRun_8001158_sub_802F88E(A_byte_802F8AC);
}

Next sub_802F88E(void) {
    run_periodic_script_list();
    RETURN_TO_CALLER();
}

/* ── startScreen_updateFrame_802F8D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R4, R5, R6, R7 };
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

typedef struct { u32 r5; } call_startScreen_runTriggerHandler_802FC9C_result;
/* register form: generated wrapper: startScreen_runTriggerHandler_802FC9C has no typed C interface yet */
static inline call_startScreen_runTriggerHandler_802FC9C_result call_startScreen_runTriggerHandler_802FC9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(startScreen_runTriggerHandler_802FC9C);
    return (call_startScreen_runTriggerHandler_802FC9C_result){ R5 };
}

void play_flagged_start_screen_sfx(u32 startScreen);
/* generated wrapper: startScreen_playFlaggedSfx_802FC70 calls its typed function play_flagged_start_screen_sfx directly (C values, no guest registers) */
static inline void call_startScreen_playFlaggedSfx_802FC70(u32 startScreen) {
    play_flagged_start_screen_sfx(startScreen);
}

void start_screen_play_sound_if_flag_set(u32 self);
/* generated wrapper: startScreen_playSoundIfFlagSet_802FB64 calls its typed function start_screen_play_sound_if_flag_set directly (C values, no guest registers) */
static inline void call_startScreen_playSoundIfFlagSet_802FB64(u32 self) {
    start_screen_play_sound_if_flag_set(self);
}

void update_start_screen_fade_out(u32 startScreen);
/* generated wrapper: startScreen_fadeOutUpdateIfFlag40_802FB90 calls its typed function update_start_screen_fade_out directly (C values, no guest registers) */
static inline void call_startScreen_fadeOutUpdateIfFlag40_802FB90(u32 startScreen) {
    update_start_screen_fade_out(startScreen);
}

void dispatch_start_screen_script(u32 startScreen);
/* generated wrapper: startScreen_dispatchIfFlag20_802FBB4 calls its typed function dispatch_start_screen_script directly (C values, no guest registers) */
static inline void call_startScreen_dispatchIfFlag20_802FBB4(u32 startScreen) {
    dispatch_start_screen_script(startScreen);
}

void play_start_screen_sound_if_flag_set(u32 startScreen);
/* generated wrapper: startScreen_playSoundIfFlagSet_802FBD8 calls its typed function play_start_screen_sound_if_flag_set directly (C values, no guest registers) */
static inline void call_startScreen_playSoundIfFlagSet_802FBD8(u32 startScreen) {
    play_start_screen_sound_if_flag_set(startScreen);
}

void start_screen_print_text_if_flag3(u32 startScreen);
/* generated wrapper: startScreen_printTextIfFlag3_802FBFC calls its typed function start_screen_print_text_if_flag3 directly (C values, no guest registers) */
static inline void call_startScreen_printTextIfFlag3_802FBFC(u32 startScreen) {
    start_screen_print_text_if_flag3(startScreen);
}

void run_start_screen_status_script(u32 startScreen);
/* generated wrapper: startScreen_onStatusBit2_802FC28 calls its typed function run_start_screen_status_script directly (C values, no guest registers) */
static inline void call_startScreen_onStatusBit2_802FC28(u32 startScreen) {
    run_start_screen_status_script(startScreen);
}

void start_screen_play_sfx_if_flag_set(u32 self);
/* generated wrapper: startScreen_playSfxIfFlagSet_802FC4C calls its typed function start_screen_play_sfx_if_flag_set directly (C values, no guest registers) */
static inline void call_startScreen_playSfxIfFlagSet_802FC4C(u32 self) {
    start_screen_play_sfx_if_flag_set(self);
}

u32 update_start_screen_frame(u32 screen) {
    /* Advance the sprite animation and the 64-frame timer. */
    u32 frame = LD8(screen + 6) + 1;
    if (frame >= 18)
        frame = 0;
    ST8(screen + 6, frame);

    u32 timer = LD8(screen + 7) + 1;
    if (timer >= 64)
        timer = 0;
    ST8(screen + 7, timer);

    /* Queue the animated sprite and submit the current OAM set. */
    u16 attr2 = LD16(A_byte_802F970 + 2 * LD8(screen + 6));
    u32 attr01 = LD32(A_byte_802F960 + 4 * LD8(screen + 8));
    call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, 0, 0);
    call_sprite_submitOamSet_802F994(LD8(screen + 8));

    if (LD8(screen + 2) != 0)
        call_playOamSeq_802F9EC(LD8(screen + 8));

    if (call_notZero_eByte200AD04())
        call_startScreen_TstZero_startScreen_updateFrame_802F8D8();

    /* Process start screen triggers and flagged effects in order. */
    call_startScreen_runTriggerHandler_802FC9C(screen);
    call_startScreen_playFlaggedSfx_802FC70(screen);
    call_startScreen_playSoundIfFlagSet_802FB64(screen);
    call_startScreen_fadeOutUpdateIfFlag40_802FB90(screen);
    call_startScreen_dispatchIfFlag20_802FBB4(screen);
    call_startScreen_playSoundIfFlagSet_802FBD8(screen);
    call_startScreen_printTextIfFlag3_802FBFC(screen);
    call_startScreen_onStatusBit2_802FC28(screen);
    call_startScreen_playSfxIfFlagSet_802FC4C(screen);

    return screen;
}

Next startScreen_updateFrame_802F8D8(void) {
    R5 = update_start_screen_frame(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_submitOamSet_802F994 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_scriptListRun_8001158_result_sprite_submitOamSet_802F994;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_sprite_submitOamSet_802F994 call_scriptListRun_8001158_sprite_submitOamSet_802F994(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_sprite_submitOamSet_802F994){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Submit the sprite OAM list selected by the set index. */
void submit_oam_set(u32 set_index) {
    u32 oam_list = LD32(A_off_802F9A8 + set_index * 4u);
    call_scriptListRun_8001158_sprite_submitOamSet_802F994(oam_list);
}

Next sprite_submitOamSet_802F994(void) {
    submit_oam_set(R0);
    RETURN_TO_CALLER();
}

/* ── playOamSeq_802F9EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_scriptListRun_8001158_result_playOamSeq_802F9EC;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_playOamSeq_802F9EC call_scriptListRun_8001158_playOamSeq_802F9EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_playOamSeq_802F9EC){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the OAM script list for the selected sequence. */
void play_oam_sequence(u32 sequence) {
    u32 scriptList = LD32(A_off_802FA00 + sequence * 4);
    call_scriptListRun_8001158_playOamSeq_802F9EC(scriptList);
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
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0802FA44: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0802FA46: ldrb r1, [r5,#9] */
    r1 = LD8(r5 + 9);
    /* 0802FA48: cmp r1, #3 */
    if ((s32)r1 < (s32)3) goto L_0802FA58;
    /* 0802FA4A: blt loc_802FA58 */
    /* 0802FA4C: ldr r1, off_802FA70 // =off_802FA74 */
    r1 = A_off_802FA74;
    /* 0802FA4E: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0802FA50: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0802FA52: bl scriptListRun_8001158 // () -> void */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802FA56 | 1u; CALL_LEAF(scriptListRun_8001158, 0x802FA56); SYNC_CHECK(0x802FA56, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x802FA56); }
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
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x802FA62 | 1u; CALL_LEAF(scriptListRun_8001158, 0x802FA62); SYNC_CHECK(0x802FA62, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x802FA62); }
L_0802FA62:;
    /* 0802FA62: pop {r4-r7,pc} */
    { u32 a = SP;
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
typedef struct { u32 r1, r2, r3; bool c, v; } call_scriptListRun_8001158_result;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result call_scriptListRun_8001158(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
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
typedef struct { u32 r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result_startScreen_playSoundIfFlagSet_802FB64;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_playSoundIfFlagSet_802FB64 call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FB64(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_playSoundIfFlagSet_802FB64){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen sound script when its flag is set. */
void start_screen_play_sound_if_flag_set(u32 self) {
    u16 flags = LD16(self + 0xA);
    if (flags & 0x80)
        call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FB64(A_byte_802FB7C);
}

Next startScreen_playSoundIfFlagSet_802FB64(void) {
    start_screen_play_sound_if_flag_set(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_fadeOutUpdateIfFlag40_802FB90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result_startScreen_fadeOutUpdateIfFlag40_802FB90;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_fadeOutUpdateIfFlag40_802FB90 call_scriptListRun_8001158_startScreen_fadeOutUpdateIfFlag40_802FB90(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_fadeOutUpdateIfFlag40_802FB90){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen fade-out script when flag 0x40 is set. */
void update_start_screen_fade_out(u32 startScreen) {
    u16 flags = LD16(startScreen + 0xA);
    if (flags & 0x40)
        call_scriptListRun_8001158_startScreen_fadeOutUpdateIfFlag40_802FB90(A_byte_802FBA8);
}

Next startScreen_fadeOutUpdateIfFlag40_802FB90(void) {
    update_start_screen_fade_out(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_dispatchIfFlag20_802FBB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result_startScreen_dispatchIfFlag20_802FBB4;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_dispatchIfFlag20_802FBB4 call_scriptListRun_8001158_startScreen_dispatchIfFlag20_802FBB4(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_dispatchIfFlag20_802FBB4){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen script list when flag 0x20 is set. */
void dispatch_start_screen_script(u32 startScreen) {
    u16 flags = LD16(startScreen + 0xA);
    if (flags & 0x20)
        call_scriptListRun_8001158_startScreen_dispatchIfFlag20_802FBB4(A_byte_802FBCC);
}

Next startScreen_dispatchIfFlag20_802FBB4(void) {
    dispatch_start_screen_script(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_playSoundIfFlagSet_802FBD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result_startScreen_playSoundIfFlagSet_802FBD8;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_playSoundIfFlagSet_802FBD8 call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FBD8(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_playSoundIfFlagSet_802FBD8){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen sound script when the sound flag is set. */
void play_start_screen_sound_if_flag_set(u32 startScreen) {
    u16 flags = LD16(startScreen + 0xA);

    if (flags & 0x10)
        call_scriptListRun_8001158_startScreen_playSoundIfFlagSet_802FBD8(A_byte_802FBF0);
}

Next startScreen_playSoundIfFlagSet_802FBD8(void) {
    play_start_screen_sound_if_flag_set(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_printTextIfFlag3_802FBFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result_startScreen_printTextIfFlag3_802FBFC;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_printTextIfFlag3_802FBFC call_scriptListRun_8001158_startScreen_printTextIfFlag3_802FBFC(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_printTextIfFlag3_802FBFC){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen text scripts when flag 3 is set. */
void start_screen_print_text_if_flag3(u32 startScreen) {
    u16 flags = LD16(startScreen + 0xA);
    if (flags & (1u << 3))
        call_scriptListRun_8001158_startScreen_printTextIfFlag3_802FBFC(A_byte_802FC14);
}

Next startScreen_printTextIfFlag3_802FBFC(void) {
    start_screen_print_text_if_flag3(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_onStatusBit2_802FC28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result_startScreen_onStatusBit2_802FC28;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_onStatusBit2_802FC28 call_scriptListRun_8001158_startScreen_onStatusBit2_802FC28(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_onStatusBit2_802FC28){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen script list when status bit 2 is set. */
void run_start_screen_status_script(u32 startScreen) {
    if (LD16(startScreen + 0xA) & 0x04)
        call_scriptListRun_8001158_startScreen_onStatusBit2_802FC28(A_byte_802FC40);
}

Next startScreen_onStatusBit2_802FC28(void) {
    run_start_screen_status_script(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_playSfxIfFlagSet_802FC4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_scriptListRun_8001158_result_startScreen_playSfxIfFlagSet_802FC4C;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_playSfxIfFlagSet_802FC4C call_scriptListRun_8001158_startScreen_playSfxIfFlagSet_802FC4C(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_playSfxIfFlagSet_802FC4C){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen sound script when the SFX flag is set. */
void start_screen_play_sfx_if_flag_set(u32 self) {
    u16 flags = LD16(self + 0xA);
    if (flags & 0x02)
        call_scriptListRun_8001158_startScreen_playSfxIfFlagSet_802FC4C(A_byte_802FC64);
}

Next startScreen_playSfxIfFlagSet_802FC4C(void) {
    start_screen_play_sfx_if_flag_set(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_playFlaggedSfx_802FC70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result_startScreen_playFlaggedSfx_802FC70;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_playFlaggedSfx_802FC70 call_scriptListRun_8001158_startScreen_playFlaggedSfx_802FC70(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_playFlaggedSfx_802FC70){ R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the start screen sound script when its playback flag is set. */
void play_flagged_start_screen_sfx(u32 startScreen) {
    if (LD16(startScreen + 0xA) & 0x100)
        call_scriptListRun_8001158_startScreen_playFlaggedSfx_802FC70(A_byte_802FC88);
}

Next startScreen_playFlaggedSfx_802FC70(void) {
    play_flagged_start_screen_sfx(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_runTriggerHandler_802FC9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; bool v; } call_scriptListRun_8001158_result_startScreen_runTriggerHandler_802FC9C;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result_startScreen_runTriggerHandler_802FC9C call_scriptListRun_8001158_startScreen_runTriggerHandler_802FC9C(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result_startScreen_runTriggerHandler_802FC9C){ R2, R3, R5, OVERFLOW_FLAG() };
}

/* Run the start screen's trigger script when its trigger flag is set. */
static void run_start_screen_trigger(u32 startScreen) {
    if (LD16(startScreen + 0xA) & 0x200)
        call_scriptListRun_8001158_startScreen_runTriggerHandler_802FC9C(A_byte_802FCB4);
}

Next startScreen_runTriggerHandler_802FC9C(void) {
    run_start_screen_trigger(R5);
    RETURN_TO_CALLER();
}

/* ── startScreen_initGfx_802FCC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R2, R3, R4, R5, R6, R7 };
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

/* Clear VRAM, load the start screen graphics and palettes, then reset the graphics buffer. */
void init_start_screen_gfx_startScreen_initGfx_802FCC0(void) {
    call_zeroFillVRAM();
    call_decompAndCopyData(A_initRefs_802FCD8);
    call_ZeroFillGFX30025c0();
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
typedef struct { u32 r2, r4, r6, r7; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R2, R4, R6, R7 };
}

/* Copy the 32x20 start screen tilemap to the top-left of background block 1. */
static void copy_start_screen_bg_tiles(void) {
    call_CopyBackgroundTiles(0, 0, 1, A_startScreenBgTileMap_87F8EB0, 32, 20);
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

u32 update_start_screen_state(u32 start_screen) {
    if (!call_startScreen_TstZero_sub_802FD54()) {
        u8 next_state = LD8(start_screen + 2) ? 3 : 2;
        ST8(start_screen + 9, next_state);
    }

    return start_screen;
}

Next sub_802FD54(void) {
    R5 = update_start_screen_state(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryThunk_802FE28 ── */
/* sprite_queueOamEntryThunk_802FE28 (0802FE28): forwards every argument and the
 * return address to sprite_queueOamEntry. The original pushes r4/lr, calls the
 * target through a literal-pool pointer (sprite_queueOamEntry+1, Thumb bit set),
 * then pops and returns. The callee's results and flags pass straight through. */

/* Calls sprite_queueOamEntry with the caller's registers untouched. */
void forward_to_sprite_queueOamEntry(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(A_sprite_queueOamEntry + 1);
}

/* sprite_queueOamEntryThunk_802FE28: forwards to sprite_queueOamEntry, then returns. */
Next sprite_queueOamEntryThunk_802FE28(void) {
    forward_to_sprite_queueOamEntry();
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
#define SAVE do { R4 = r4; LR = lr; } while (0)
#define LOAD do { r4 = R4; lr = LR; } while (0)
    u32 r4 = R4, lr = LR;
    /* 0802FE38: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0802FE3A: ldr r4, off_802FE44 // =sprite_queueOamEntries+1 */
    r4 = (A_sprite_queueOamEntries + 1);
    /* 0802FE3C: mov lr, pc */
    lr = 0x802FE40;
    /* 0802FE3E: bx r4 */
    { R4 = r4;  LR = (u32)0x802FE40; CALL_LEAF(sprite_queueOamEntries, 0x802FE40);  lr = LR; RET_ASSERT(0x802FE40); }
    /* 0802FE40: pop {r4,pc} */
    { u32 a = SP;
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
enum {
    ACTOR_SLOT_COUNT = 16,
    ACTOR_SLOT_NONE = 0xFF,
    ACTOR_FIRST_SLOT_BIT = 0x80000000u
};

typedef struct {
    u32 slot;     /* claimed slot index, or ACTOR_SLOT_NONE if none was free */
    u32 bitmap;   /* bitmap after the claim (unchanged if none was free) */
    u32 bit;      /* bit mask of the last slot tested */
} ActorIndexResult;

static ActorIndexResult allocate_actor_index(void) {
    ActorIndexResult out;
    u32 bitmap = dword_2009A2C;
    u32 bit = ACTOR_FIRST_SLOT_BIT;
    u32 slot = 0;

    while (slot < ACTOR_SLOT_COUNT) {
        if ((bitmap & bit) == 0) {
            bitmap |= bit;
            dword_2009A2C = bitmap;   /* Actor-slot bitmap */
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
typedef struct {
    u32 flags;  /* flag word after the clear */
    u32 mask;   /* bit that was cleared (0 if the index is out of range) */
    bool carry; /* last bit shifted out while building the mask */
} ClearFlagBitResult;

/* Clear one bit of the 32-bit flag word at dword_2009A2C.
 * Bits are numbered from the top: index 0 is 0x80000000, index 31 is 1.
 * Only the low byte of the index counts; 32 or more leaves the word as it was. */
static ClearFlagBitResult clear_flag_word_bit(u32 bit_index) {
    ClearFlagBitResult result;
    u32 shift = bit_index & 0xFF;

    result.mask = 0;
    if (shift < 32)
        result.mask = 0x80000000u >> shift;

    /* only a shift of exactly 32 moves the set top bit into carry */
    result.carry = (shift == 32);

    result.flags = LD32(A_dword_2009A2C) & ~result.mask;
    ST32(A_dword_2009A2C, result.flags);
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

/* Table entries are 12 bytes. Entry `index` gets the cos/sin values for the
 * first scale and entry `index + 16` gets the second set.
 * Byte layout: +0 pa, +2 pb, +4 pc, +6 pd (s16), +8 tag, +9 and +10 (u8).
 *
 * The sample index is tag << 1 (a byte offset into the 256-entry tables).
 * battle_aiDivMod_802FF10 leaves r2 unchanged, so the index is the same for
 * both lookups and both calls; only r3 (the stored byte) is read from it. */

/* Table sample (signed 16-bit at table + offset), optionally negated, times scale.
 * Returns the 32-bit product exactly as MUL leaves it. */
static u32 scaled_sample(u32 table, u32 offset, u32 scale, bool negate) {
    s32 sample = LDS16(table + offset);
    if (negate)
        sample = -sample;
    return sample * scale;
}

AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y) {
    u32 scale_x = raw_x >> 2;
    u32 scale_y = raw_y >> 2;
    u32 table_index = tag << 1;
    S200A6F0 *entry_a = G(S200A6F0, A_word_200A6F0 + 12u * index);
    S200A6F0 *entry_b = G(S200A6F0, A_word_200A6F0 + 12u * (index + 0x10u));
    u32 last;
    AffineSetup out;

    entry_b->Unk_08 = 0;
    entry_a->Unk_08 = tag;

    /* First pair: rotation values scaled by scale_x. */
    u32 dx = call_battle_aiDivMod_802FF10(scale_x);
    entry_a->Unk_09 = dx;
    entry_b->Unk_00 = scaled_sample(A_math_cosTable, 0, scale_x, false) >> 4;
    entry_a->Unk_00 = scaled_sample(A_math_cosTable, table_index, scale_x, false) >> 4;
    entry_b->Unk_02 = scaled_sample(A_math_sinTable, 0, scale_x, false) >> 4;
    entry_a->Unk_02 = scaled_sample(A_math_sinTable, table_index, scale_x, false) >> 4;

    /* Second pair: scale_y, with the negated sine. */
    u32 dy = call_battle_aiDivMod_802FF10(scale_y);
    entry_a->Unk_0a = dy;
    entry_b->Unk_06 = scaled_sample(A_math_cosTable, 0, scale_y, false) >> 4;
    entry_a->Unk_06 = scaled_sample(A_math_cosTable, table_index, scale_y, false) >> 4;
    entry_b->Unk_04 = scaled_sample(A_math_sinTable, 0, scale_y, true) >> 4;

    last = scaled_sample(A_math_sinTable, table_index, scale_y, true);
    entry_a->Unk_04 = last >> 4;

    out.entry = (u32)(uintptr_t)entry_a;
    out.table_index = table_index;
    out.scale_y = scale_y;
    out.result = last >> 4;
    out.carry = ((last >> 3) & 1) != 0;
    return out;
}

/* sprite_setAffineTransform_802FE7A(r0 = tag, r1 = x, r2 = y, r3 = index) */
Next sprite_setAffineTransform_802FE7A(void) {
    AffineSetup s = set_affine_entries(R0, R1, R3, R2);
    R0 = s.entry;
    R1 = A_math_sinTable;
    R2 = s.table_index;
    R3 = s.scale_y;
    /* The original ends on LSRS #4: N and Z come from the result, C is bit 3 of
     * the product, V is 0 (the last flag-setting NEG cannot overflow).
     * ADDS of (-carry) and (result + carry) gives the same N, Z, C and V = 0. */
    SET_FLAGS_ADD(0u - (u32)s.carry, s.result + (u32)s.carry);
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

    if (divisor == 0)
        return quotient;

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
typedef struct {
    GameState *r5; u32 r6, r7, r8, r9, r12;
} CameraSavedRegisters;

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
static CameraSavedRegisters camera_init(u32 x, u32 y, u32 z, u32 map_group, u32 map_number,
                                        Toolkit *toolkit, CameraSavedRegisters saved)
{
    Camera *camera = toolkit->CameraPtr;

    /* Clear the camera block, preserving Unk_03 and Unk_14 across the fill. */
    u32 mode = camera->ShakeEffectIndex;
    u32 unk14 = camera->PositionSrcPtr;
    zero_fill_by_word_camera_init_802FF4C((uintptr_t)camera, 0x4C);
    camera->ShakeEffectIndex = mode;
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
    CameraSavedRegisters saved = camera_init(R0, R1, R2, R3, R4, G(Toolkit, R10),
        (CameraSavedRegisters){ G(GameState, R5), R6, R7, R8, R9, R12 });
    R5 = (u32)(uintptr_t)saved.r5; R6 = saved.r6; R7 = saved.r7;
    R8 = saved.r8; R9 = saved.r9; R12 = saved.r12;
    RETURN_TO_CALLER();
}

/* ── camera_802FFF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 work_c; } call_camera_doShakeEffect_80301e8_result;
/* register form: generated wrapper: camera_doShakeEffect_80301e8 has no typed C interface yet */
static inline call_camera_doShakeEffect_80301e8_result call_camera_doShakeEffect_80301e8(u32 r5) {
    R5 = r5;
    GUEST_CALL(camera_doShakeEffect_80301e8);
    return (call_camera_doShakeEffect_80301e8_result){ R4 };
}

typedef struct { u32 work_a, work_b, work_c, camera, work_d, work_e, work_f, work_g, work_h, work_i, work_j; bool z, n, c, v; } call_camera_dispatchUpdate_8030054_result;
/* register form: generated wrapper: camera_dispatchUpdate_8030054 has no typed C interface yet */
static inline call_camera_dispatchUpdate_8030054_result call_camera_dispatchUpdate_8030054(u32 r5) {
    R5 = r5;
    GUEST_CALL(camera_dispatchUpdate_8030054);
    return (call_camera_dispatchUpdate_8030054_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
    u32 r4; GameState *r5; u32 r6, r7, r8, r9, r12;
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
    u32 shake_offset = (u32)camera->ShakeEffectIndex << 2;
    /* Shake-effect handler table */
    u32 camera_addr = call_camera_handler((u32)(uintptr_t)camera, off_8030034[shake_offset / sizeof(*off_8030034)], shake_offset);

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
    R4 = saved.r4, R5 = (u32)(uintptr_t)saved.r5, R6 = saved.r6, R7 = saved.r7,
    R8 = saved.r8, R9 = saved.r9, R12 = saved.r12;
    RETURN_TO_CALLER();
}

/* ── camera_dispatchUpdate_8030054 ── */
/* Call the camera update handler selected by the current mode. */
static void call_camera_mode_handler(u32 handler, u32 mode) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = mode;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_camera_update(Camera *camera, const u32 *handlers) {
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
typedef struct {
    u32 scroll_x;      /* ScrollX, before truncation to 16 bits */
    u32 next_z;        /* nextZ, reloaded from the camera */
    u32 zero;          /* always 0 */
    u32 camera_y;      /* CameraYInt, negated */
    u32 neg_next_y;    /* nextY, negated */
    u32 neg_next_x;    /* nextX, negated */
    u32 y_int;         /* flags come from 0 - y_int */
} CameraOffsets;

/* Recompute the camera's scroll offsets from its next-position targets and
 * store them as 16-bit values in the camera struct. */
static CameraOffsets camera_update_derived_offsets(Camera *camera) {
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
    R1 = res.scroll_x, R2 = res.next_z, R4 = res.zero,
    R6 = res.camera_y, R7 = res.neg_next_y, R8 = res.neg_next_x;
    SET_FLAGS_CMP(0, res.y_int);
    RETURN_TO_CALLER();
}

/* ── battle_clampCameraToBounds_80300AC ── */
/* battle_clampCameraToBounds_80300AC: keep the battle camera's X, Y and Z scroll inside
 * the stage bounds. The routine ends with the SUBS and ASRS at 080300FC/080300FE, so the
 * final flags come from those. N and Z follow the shifted Y value. C is bit 15 of the
 * unshifted difference, and V is the signed overflow of that subtraction. */

typedef struct {
    u32 r1, r2, r4, r6;   /* results left in r1, r2, r4, r6 */
    u32 flags_cmp_a;      /* CMP operands that set C and V as the original does */
    u32 flags_cmp_b;
} CameraClampResult;

/* Choose CMP operands whose result sets the carry and overflow flags as requested.
 * SET_FLAGS_NZ afterwards sets N and Z without touching C or V. */
static void set_carry_overflow_operands(CameraClampResult *out, bool carry, bool overflow) {
    if (carry && !overflow) {
        out->flags_cmp_a = 0;           out->flags_cmp_b = 0;
    } else if (!carry && !overflow) {
        out->flags_cmp_a = 0;           out->flags_cmp_b = 1;
    } else if (carry && overflow) {
        out->flags_cmp_a = 0x80000000u; out->flags_cmp_b = 1;
    } else {
        out->flags_cmp_a = 0x7FFFFFFFu; out->flags_cmp_b = 0xFFFFFFFFu;
    }
}

static CameraClampResult clamp_camera_to_bounds(Rec_clamp_camera_to_bounds_camera *camera) {
    CameraClampResult out;

    /* Horizontal: clamp nextX to [MinX16, MaxScrollX], then store the integer part. */
    s32 scrollX = camera->nextX_3c;
    s32 minX = camera->MinX16_16;
    if (scrollX < minX)
        scrollX = minX;
    s32 maxX = camera->MaxScrollX;
    if (scrollX > maxX)
        scrollX = maxX;
    camera->nextX_3c = scrollX;
    out.r1 = scrollX >> 16;
    camera->ScrollX = out.r1;

    /* Vertical: clamp nextY against bounds that depend on nextZ. */
    u32 nextZ = camera->nextZ_44;
    u32 nextY = camera->nextY_40;
    u32 lowY = camera->MinY + nextZ;
    if ((s32)nextY < (s32)lowY)
        nextY = lowY;
    u32 highY = camera->CameraMinZ + nextZ;
    if ((s32)nextY > (s32)highY)
        nextY = highY;
    camera->nextY_40 = nextY;
    u32 clampedY = nextY;

    /* Depth: clamp nextZ against bounds that depend on the clamped Y, recording both bounds. */
    u32 z = camera->nextZ_44;
    u32 lowZ = camera->MinY + clampedY;
    camera->Unk_2c = lowZ;
    if ((s32)z < (s32)lowZ)
        z = lowZ;
    u32 highZ = camera->CameraMinZ + clampedY;
    camera->Unk_28 = highZ;
    if ((s32)z > (s32)highZ)
        z = highZ;
    camera->nextZ_44 = z;

    /* Y integer offset: (clampedY - z) >> 16. The subtraction sets the flags. */
    u32 diff = clampedY - z;
    out.r6 = (s32)diff >> 16;
    camera->CameraYInt = out.r6;

    out.r2 = highZ;   /* r2 still holds the last bound loaded */
    out.r4 = z;

    bool carry = ((diff >> 15) & 1) != 0;                              /* ASRS #16 carry-out */
    bool overflow = (((clampedY ^ z) & (clampedY ^ diff)) >> 31) != 0; /* SUBS overflow */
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
    R2 = result.r2;
    R4 = result.r4;
    R6 = result.r6;
    SET_FLAGS_CMP(result.flags_cmp_a, result.flags_cmp_b);  /* sets C and V */
    SET_FLAGS_NZ(result.r6);                                /* sets N and Z from the shifted Y */
    RETURN_TO_CALLER();
}

/* locret_8030102: entry into the shared tail. Makes its one typed call, writes no
 * registers, and returns with the caller's registers and flags unchanged. */
Next locret_8030102(void) {
    camera_clamp_exit();
    RETURN_TO_CALLER();
}

/* ── camera_applyNextPosToScroll ── */
/* Convert the camera's fixed-point next position to pixel scroll values.
 * Writes ScrollX and CameraYInt. Returns the Y base before the +0x30 offset,
 * so the adapter can set the flags from the final add. */
static u32 apply_next_pos_to_scroll(Rec_apply_next_pos_to_scroll_camera *camera) {
    s32 nextX = (s32)camera->nextX_3c;
    u32 scrollX = (u32)(nextX >> 16) + 0x80 + 8;
    camera->ScrollX = scrollX;

    s32 nextY = (s32)camera->nextY_40;
    u32 scrollYBase = (u32)(nextY >> 16) + 0x80;
    camera->CameraYInt = scrollYBase + 0x30;
    return scrollYBase;
}

/* camera_applyNextPosToScroll: r5 = camera; returns r4 = Y scroll + 0x30, flags from that add */
Next camera_applyNextPosToScroll(void) {
    u32 scrollYBase = apply_next_pos_to_scroll(G(Rec_apply_next_pos_to_scroll_camera, R5));
    R4 = scrollYBase + 0x30;
    SET_FLAGS_ADD(scrollYBase, 0x30);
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
static void nullsub_7_body(void) {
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
static void camera_load_position_from_source(Camera *camera) {
    Rec_camera_load_position_from_source_source *source = G(Rec_camera_load_position_from_source_source, camera->PositionSrcPtr);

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
static void camera_apply_delta_to_render_info_scroll(Camera *camera) {
    u32 delta_x = camera->ScrollX - camera->SavedScrollX;
    u32 delta_y = camera->CameraYInt - camera->SavedCameraYInt;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Add the camera movement to the current background scroll (16-bit wrap). */
    u16 scroll_x = render_info->BGScrollXOffset + delta_x;
    u16 scroll_y = render_info->BGScrollY + delta_y;

    /* Write the new scroll to the primary and alternate background registers. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BGScrollY = scroll_y;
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
static void camera_applyScrollToBgLayers(Camera *camera) {
    u16 deltaX = camera->ScrollX - camera->SavedScrollX;
    u16 deltaY = camera->CameraYInt - camera->SavedCameraYInt;

    /* BG1 pair always follows the camera. */
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollXAlt += deltaX;
    renderInfo->BGScrollY2 += deltaY;

    /* BG2/BG3 pair follows only when the helper returns zero. */
    if (call_camera_shouldApplyBgScrollToBothLayerPairs_80269E2() != 0)
        return;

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
/* Operands of the final ADDS (BGScrollY + delta-Y), kept so the adapter can set C and V from them. */
typedef struct {
    u32 bg_scroll_y_before;
    u32 delta_y;
} ScrollAddOperands;

/* Adds the camera's scroll movement since the last frame to the BG scroll registers
 * of the render info. Returns the operands of the Y add for the flag update. */
static ScrollAddOperands apply_scroll_delta_to_bg_scroll(Rec_apply_scroll_delta_to_bg_scroll_camera *camera) {
    u32 delta_x = camera->ScrollX - (u32)camera->SavedScrollX;
    u32 delta_y = camera->CameraYInt - camera->SavedCameraYInt;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    u32 bg_scroll_x = render_info->BGScrollXOffset + delta_x;
    u32 bg_scroll_y_before = render_info->BGScrollY;
    u32 bg_scroll_y = bg_scroll_y_before + delta_y;

    render_info->BGScrollXOffset = bg_scroll_x;
    render_info->BGScrollY = bg_scroll_y;

    return (ScrollAddOperands){ bg_scroll_y_before, delta_y };
}

/* camera_applyScrollDeltaToBgScroll: inputs r5 (camera), outputs c v */
Next camera_applyScrollDeltaToBgScroll(void) {
    ScrollAddOperands add = apply_scroll_delta_to_bg_scroll(G(Rec_apply_scroll_delta_to_bg_scroll_camera, R5));
    SET_FLAGS_ADD(add.bg_scroll_y_before, add.delta_y);
    RETURN_TO_CALLER();
}

/* ── camera_writeUnk03_14_80301b2 ── */
/* Point the camera at a new shake effect and position source. Returns the
 * camera object so the caller can keep using it. */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr) {
    Camera *camera = eToolkit.CameraPtr;
    camera->ShakeEffectIndex = shakeEffectIndex;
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
 * store the player's position block (object + 0x1C) as its target.
 * Returns the camera pointer, which the original leaves in r2. */
static u32 camera_follow_player(void) {
    Camera *camera = eToolkit.CameraPtr;
    camera->ShakeEffectIndex = 1;

    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    camera->PositionSrcPtr = (u32)(uintptr_t)player + 0x1C;

    return (u32)(uintptr_t)camera;
}

/* camera_targetPlayer(r10 = toolkit, lr) -> r2 = camera pointer */
Next camera_targetPlayer(void) {
    R2 = camera_follow_player();
    RETURN_TO_CALLER();
}

/* ── GetCameraXYZ ── */
/* Read the current camera position (X/Y/Z) from the toolkit's active camera object.
 * The toolkit is the global eToolkit; its CameraPtr is the active camera. */
static void get_camera_xyz(u32 *out_x, u32 *out_y, u32 *out_z) {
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
    R3 = set_camera_xyz(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── camera_doShakeEffect_80301e8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: camera_isObjectInFrontOfCamera_80269D0 has no typed C interface yet */
static inline u32 call_camera_isObjectInFrontOfCamera_80269D0(void) {
    GUEST_CALL(camera_isObjectInFrontOfCamera_80269D0);
    return R0;
}

typedef struct { u32 r1, r2; bool z, n; } call_IsCurSubsystemInUse_result;
/* register form: generated wrapper: IsCurSubsystemInUse has no typed C interface yet */
static inline call_IsCurSubsystemInUse_result call_IsCurSubsystemInUse(void) {
    GUEST_CALL(IsCurSubsystemInUse);
    return (call_IsCurSubsystemInUse_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 has no typed C interface yet */
static inline u32 call_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    GUEST_CALL(battle_isTimeStopPauseOrBattleFlags0x20_800a0a4);
    return R0;
}

typedef struct { u32 r0, r3, r7; } call_GetRNGSecondary_result;
/* register form: generated wrapper: GetRNGSecondary has no typed C interface yet */
static inline call_GetRNGSecondary_result call_GetRNGSecondary(void) {
    GUEST_CALL(GetRNGSecondary);
    return (call_GetRNGSecondary_result){ R0, R3, R7 };
}

/* Camera shake: table of 8-byte entries (random mask, bias), indexed by magnitude or shake index. */
#define SHAKE_TABLE A_byte_8030284
/* eCamera.unk_4C: when nonzero, the X shake offset is mirrored. */
#define CAMERA_SHAKE_MIRROR_FLAG (A_eCamera + 0x4C)

/* Random offset for one axis: (rng & mask) << 16, minus the entry's bias. */
static u32 random_shake_offset(Rec_random_shake_offset_entry *entry) {
    u32 random = call_GetRNGSecondary().r0;
    u32 masked = (random & entry->unk_00) << 16;
    return masked - entry->unk_04;
}

/* Apply one frame of shake using the given table entry.
 * Returns the mirror flag value (the original leaves it in r4). */
static u32 shake_camera_frame(Rec_camera_doShakeEffect_cam *cam, Rec_random_shake_offset_entry *entry) {
    u32 offset_x = random_shake_offset(entry);
    cam->nextX_3c = cam->X + offset_x;
    cam->ShakeOffsetX = 0;

    u32 mirror = LD8(CAMERA_SHAKE_MIRROR_FLAG);
    if (mirror != 0)
        cam->ShakeOffsetX = (0 - offset_x) << 1;

    u32 offset_y = random_shake_offset(entry);
    cam->nextY_40 = cam->Y + offset_y;
    cam->nextZ_44 = cam->Z;
    return mirror;
}

/* The duration counter is used while an object is in front of the camera,
 * or while the subsystem is busy, or while time is stopped/paused. */
static bool use_duration_shake(void) {
    if (call_camera_isObjectInFrontOfCamera_80269D0() != 0)
        return true;
    if (call_IsCurSubsystemInUse().z)
        return true;
    return call_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4() != 0;
}

/* Advance the camera shake by one frame and set the next camera position.
 * Returns the value for r4: the mirror flag after a shake, or r4_entry when the shake has ended. */
static u32 camera_doShakeEffect(Rec_camera_doShakeEffect_cam *cam, u32 r4_entry) {
    if (use_duration_shake()) {
        u16 duration = cam->ShakeDuration;
        if (duration != 0) {
            u32 magnitude = cam->ShakeMagnitude;
            cam->ShakeDuration = duration - 1;
            return shake_camera_frame(cam, G(Rec_random_shake_offset_entry, SHAKE_TABLE + (magnitude << 3)));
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
        return r4_entry;
    }

    u32 index = cam->ShakeIndex;
    cam->ShakeFrames = frames - 1;
    return shake_camera_frame(cam, G(Rec_random_shake_offset_entry, SHAKE_TABLE + (index << 3)));
}

/* camera_doShakeEffect_80301e8(r5 = camera, r4 = r4 on entry) -> r4 */
Next camera_doShakeEffect_80301e8(void) {
    R4 = camera_doShakeEffect(G(Rec_camera_doShakeEffect_cam, R5), R4);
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
typedef struct {
    u32 cameraPtr;      /* camera struct pointer, read from the toolkit */
    u32 previousLimitY; /* Y limit read before any update */
} CameraRaiseResult;

static CameraRaiseResult camera_raiseYWithLimit_core(u32 candidateY, u32 companionValue) {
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
/* register form: the handler expects the camera object in r5, and the call goes through a code address. */
static void invoke_mode_handler(u32 handler, u32 camera) {
    R5 = camera;
    GUEST_CALL_ADDR(handler);
}

/* The camera mode is a byte offset into the handler table. */
static void camera_runModeHandler(Camera *camera, u32 camera_addr,
                                  const u32 *mode_handlers) {
    u8 mode = camera->Mode;
    u32 handler = mode_handlers[mode / sizeof(*mode_handlers)];
    invoke_mode_handler(handler, camera_addr);
}

Next camera_callModeHandler(void) {
    camera_runModeHandler(G(Camera, R5), R5, G(u32, A_off_80302E4));
    RETURN_TO_CALLER();
}

/* ── camera_CopyScrollToRenderLayers_80302F8 ── */
/* Mask for the 8-bit scroll offsets the render layers take. */
#define SCROLL_OFFSET_MASK 0xFF

/* Result of copying scroll: the camera and the scroll mask. */
typedef struct {
    Camera *camera;
    u32 mask;
} ScrollCopyResult;

/* Copy the camera's scroll position into the render info block.
 * Each scroll value is truncated to 8 bits and written to the
 * X and Y scroll registers of the background layers. */
static ScrollCopyResult copy_scroll_to_render_layers(void) {
    ScrollCopyResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_OFFSET_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_OFFSET_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* X scroll goes to the three horizontal background offsets. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;

    /* Y scroll goes to the three vertical background offsets. */
    render_info->BGScrollY = scroll_y;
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

typedef struct {
    u32 mask;
    Camera *camera;
} SnapScrollResult;

/* Snap the render-info background scroll to the camera's scroll position,
 * then reset BG2 X and BG3 Y to zero. */
static SnapScrollResult snap_scroll_to_camera(void) {
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Snap the background scroll to the camera, both X copies and both Y copies. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BGScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;

    /* BG2 X and BG3 Y are reset to zero. */
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    return (SnapScrollResult){ SCROLL_MASK, camera };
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
typedef struct {
    Camera *camera;
    u32 mask;
} ScrollClearResult;

/* Copy the low 8 bits of the camera scroll into the render info, then zero the
 * fields that the render info also keeps separately. The write order matches the
 * original, so the later zero writes win where the fields overlap. */
static ScrollClearResult clear_scroll_offsets(void) {
    ScrollClearResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_LOW_BYTE_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_LOW_BYTE_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Mirror the camera's low byte into the horizontal and vertical scroll fields. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;
    render_info->BGScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;
    render_info->BG3ScrollY = scroll_y;

    /* Then zero the main offsets; these overwrite some of the values written above. */
    render_info->BGScrollXOffset = 0;
    render_info->BGScrollY = 0;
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

/* Results of camera_syncBgScroll that the adapter must hand back in registers.
 * cmp_lhs is the camera Y before the -8, which the original's SUBS sets the C/V flags from. */
typedef struct {
    u32 r2;       /* masked BG Y scroll, also stored */
    u32 r3;       /* render info pointer */
    u32 r4;       /* scroll mask */
    u32 r5;       /* camera pointer */
    u32 cmp_lhs;  /* camera Y before the offset of 8 was subtracted */
} BgScrollSyncResult;

/* Copy the camera scroll into the BG scroll registers of the render info.
 * X is stored masked; Y is offset up by 8 pixels, then masked. */
static BgScrollSyncResult sync_camera_bg_scroll(void) {
    Camera *camera = eToolkit.CameraPtr;
    u32 scroll_x = camera->ScrollX;
    u32 camera_y = camera->CameraYInt;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 mask = BG_SCROLL_MASK;

    render_info->BGScrollXOffset = scroll_x & mask;

    u32 bg_y = (camera_y - 8) & mask;
    render_info->BGScrollY = bg_y;

    BgScrollSyncResult result = { bg_y, (u32)(uintptr_t)render_info, mask, (u32)(uintptr_t)camera, camera_y };
    return result;
}

/* camera_syncBgScroll: 0803035E-0803037A THUMB, bn6f asm03_0.s:23116
 * inputs: r10 lr; outputs: nz c v r2 r3 r4 r5; clobbers: r1 r7 */
Next camera_syncBgScroll(void) {
    BgScrollSyncResult res = sync_camera_bg_scroll();
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    R5 = res.r5;
    /* The original's last C/V setter is the SUBS of r2 - 8; its last N/Z setter is the AND.
     * Set all four from the subtraction, then let the AND's result override N and Z. */
    SET_FLAGS_CMP(res.cmp_lhs, 8);
    SET_FLAGS_NZ(res.r2);
    RETURN_TO_CALLER();
}

/* ── nullsub_60 ── */
/* Empty stub: does nothing. */
static void do_nothing_nullsub_60(void) {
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
#define REAL_WORLD_CALLBACK_TABLE realWorldMapCallbackTable /* [*const [[*const Fn; 3]]; REAL_WORLD_NUM_GROUPS] */
#define INTERNET_CALLBACK_TABLE   internetMapCallbackTable /* Nullable<[*const [[*const Fn; 3]]>; INTERNET_NUM_GROUPS] */

/* Per-map callbacks stored in the map tiles state (three function pointers). */
#define MAP_CALLBACK_ENTRY_SIZE 12

/* Set up eMapTilesState200be70 for the given map: resolve the map's BG
 * descriptor (from the real-world or internet table, depending on the map
 * group) and its three per-map callbacks, then record the tilemap's width and
 * height, the palette and tileset pointers, and the address of the buffer the
 * tilemap will be decompressed into. */
void init_map_tiles_state(u32 map_group, u32 map_number) {
    const u32 *descriptor_table;
    u32 *callback_table;

    if (map_group < INTERNET_MAP_GROUP_START) {
        /* Real-world maps: both tables are always present. */
        descriptor_table = realWorldMapBgDescriptors_80329A8;
        callback_table = G(u32, A_realWorldMapCallbackTable);
    } else {
        /* Internet maps use their own table set, indexed from 0. */
        descriptor_table = internetMapBgDescriptors_80329C4;
        callback_table = G(u32, A_internetMapCallbackTable);
        map_group -= INTERNET_MAP_GROUP_START;
    }

    Rec_init_map_tiles_state_descriptor *descriptor = G(Rec_init_map_tiles_state_descriptor, descriptor_table[map_group]
                   + map_number * oMapBGDescriptor_Size);
    eMapTilesState200be70.MapBGDescriptorPtr = (u32)(uintptr_t)descriptor;

    /* The entry holds three consecutive 32-bit callback pointers; copy each
     * one into its matching state field, in order. */
    u32 *callbacks = G(u32, callback_table[map_group]
                  + map_number * MAP_CALLBACK_ENTRY_SIZE);
    for (u32 i = 0; i < 3; i++) {
        ST32(A_eMapTilesState200be70 + oMapTilesState200be70_UnkCallback_18 + i * 4,
             callbacks[i]);
    }

    Rec_init_map_tiles_state_tilemap *tilemap = G(Rec_init_map_tiles_state_tilemap, descriptor->unk_08);
    u32 decomp_buffer = A_eDecompBuffer2013A00;

    eMapTilesState200be70.MapWidth = tilemap->unk_00;
    eMapTilesState200be70.MapHeight = tilemap->unk_01;
    eMapTilesState200be70.PalettePtr = descriptor->unk_04;
    eMapTilesState200be70.TilesetPtr = descriptor->unk_00;
    eMapTilesState200be70.UnkCallback0C = decomp_buffer;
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
static u32 position_outside_map(Rec_position_outside_map_pos *pos) {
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

    if (col < 0 || col >= width)
        return 1;
    if (row < 0 || row >= height)
        return 1;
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
typedef struct { u32 r2, r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R2, R3 };
}

typedef struct { u32 r1, r2, r3; } call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){ R1, R2, R3 };
}

typedef struct { u32 r2, r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R2, R3 };
}

/* Decompresses and installs the current overworld map's graphics:
 *   1. copies the BG palette (0x1A0 bytes past its 4-byte header) to work RAM,
 *   2. LZ77-decompresses both BG tilesets into the scratch buffer and copies
 *      them to their VRAM offsets,
 *   3. copies the BG tilemap header, then decompresses the tile entries
 *      behind it into the same buffer,
 * and finally dispatches the map state's post-load callback. */

#define BG_VRAM_BASE      0x6000000u
#define BG_TILESET_COUNT  2
#define PALETTE_BYTES     (13u << 5)   /* 0x1A0 */

/* register form: the callback is dispatched with `mov lr, pc; bx r0` and takes
 * its arguments from registers plain C cannot reach: the map state pointer in
 * r5, the tileset list base in r6, its end in r7, and the leftovers of the
 * last LZ77 SWI in r1-r3 (the original even passes the callback its own
 * address in r0). Right after it returns, the original pops r4-r7 and
 * r8/r9/r12; restoring guest registers around an opaque call cannot be
 * expressed in typed C, so the helper saves and restores them itself. */
static void run_map_load_callback(u32 callback, u32 state, u32 tileset_base,
                                  u32 tileset_end,
                                  u32 swi_r1, u32 swi_r2, u32 swi_r3)
{
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = callback;      /* the original branches to r0 holding its own address */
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

void decomp_and_copy_map_tiles(void)
{

    /* BG palette: skip the 4-byte header, copy 0x1A0 bytes to work RAM. */
    u32 palette_src = eMapTilesState200be70.PalettePtr + 4;
    call_CopyByEightWords(palette_src, A_palette_3001960, PALETTE_BYTES);

    /* Two BG tilesets (BG1, BG2): LZ77-decompress each into the scratch
     * buffer, then copy the uncompressed data to its VRAM offset. */
    u32 tileset_base = eMapTilesState200be70.TilesetPtr;
    u32 tileset = tileset_base;
    for (u32 i = 0; i < BG_TILESET_COUNT; i++) {
        u32 comp_src = LD32(tileset + oMapBGTilesetHeader_CompressedDataOffset)
                     + tileset_base;
        call_SWI_LZ77UnCompReadNormalWrite8bit(comp_src, A_eDecompBuffer2013A00);

        u32 vram_dest = LD32(tileset + oMapBGTilesetHeader_VRAMOffset)
                      + BG_VRAM_BASE;
        u32 copy_bytes = LD32(tileset + oMapBGTilesetHeader_WordCount) << 2;
        call_CopyByEightWords(A_eDecompBuffer2013A00, vram_dest, copy_bytes);

        tileset += oMapBGTilesetHeader_Size;
    }

    /* BG tilemap: copy the plain header with CopyWords, then LZ77-decompress
     * the tile entries following it into the buffer behind that header. */
    Rec_decomp_and_copy_map_tiles_bg_desc *bg_desc = G(Rec_decomp_and_copy_map_tiles_bg_desc, eMapTilesState200be70.MapBGDescriptorPtr);
    u32 tilemap = bg_desc->unk_08;
    call_CopyWords(tilemap, A_eDecompBuffer2013A00, oMapBGTilemapHeader_Size);
    call_SWI_LZ77UnCompReadNormalWrite8bit_result decomp =
        call_SWI_LZ77UnCompReadNormalWrite8bit(
            tilemap + oMapBGTilemapHeader_Size,
            A_eDecompBuffer2013A00 + oMapBGTilemapHeader_Size);

    /* Hand control to the map's post-load callback. */
    run_map_load_callback(eMapTilesState200be70.UnkCallback_1c,
                          A_eMapTilesState200be70, tileset_base, tileset,
                          decomp.r1, decomp.r2, decomp.r3);
}

Next decompAndCopyMapTiles_8030472(void) {
    decomp_and_copy_map_tiles();
    RETURN_TO_CALLER();
}

/* ── LoadBGAnimData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyByEightWords_result_LoadBGAnimData;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_LoadBGAnimData call_CopyByEightWords_LoadBGAnimData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_LoadBGAnimData){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Final register and flag values of LoadBGAnimData.
 * C and V are given as the operands of an addition that produces them,
 * N and Z as a value that has them. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cv_lhs, cv_rhs;
    u32 nz_value;
} BGAnimLoadResult;

/* Pick addition operands that leave exactly this carry and overflow. */
static void set_carry_overflow(BGAnimLoadResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->cv_lhs = 0x80000000u;
        result->cv_rhs = 0x80000000u;
    } else if (carry) {
        result->cv_lhs = 0xFFFFFFFFu;
        result->cv_rhs = 1;
    } else if (overflow) {
        result->cv_lhs = 0x7FFFFFFFu;
        result->cv_rhs = 1;
    } else {
        result->cv_lhs = 0;
        result->cv_rhs = 0;
    }
}

/* Load one background animation frame: queue its palette, then decompress its
 * tile graphics and tilemap and copy them into place. Both parts are optional.
 * r1, r2 and r3 are passed in because they stay unchanged if there is nothing to load. */
static BGAnimLoadResult load_bg_anim_data(Rec_load_bg_anim_data_anim *anim, Toolkit *toolkit, u32 r1, u32 r2, u32 r3) {
    BGAnimLoadResult result;
    bool carry = false;
    bool overflow = false;

    u32 palette_src = anim->PaletteSrc;
    result.r0 = palette_src;
    result.r1 = r1;
    result.r2 = r2;
    result.r3 = r3;

    if (palette_src != 0) {
        result.r0 = palette_src + 4;    /* skip the palette header */
        result.r1 = anim->PaletteDest;
        result.r2 = anim->PaletteSize;
        call_QueueEightWordAlignedGFXTransfer_result queued =
            call_QueueEightWordAlignedGFXTransfer(result.r0, result.r1, result.r2);
        result.r3 = queued.r3;
        carry = queued.c;
        overflow = queued.v;
    }

    Rec_load_bg_anim_data_gfx *gfx = anim->GFXSrc;
    if (gfx == 0) {
        set_carry_overflow(&result, carry, overflow);
        result.nz_value = 0;
        return result;
    }

    /* Tile graphics: word 0 gives the size, word 1 the offset of the LZ77 data. */
    call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData((u32)(uintptr_t)gfx + gfx->unk_04, A_eDecompressionBuf2034A00);
    u32 gfx_dest = anim->GFXDest;
    u32 gfx_size = gfx->unk_00 << 2;
    call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, gfx_dest, gfx_size);

    /* Tilemap: width and height bytes, with the LZ77 data at offset 0xC. */
    call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData((u32)(uintptr_t)anim->TilemapSrc + 0xC,
                                           A_eDecompressionBuf2034A00);
    u32 dest_offset = anim->TilemapDestOffset;
    u32 tilemap_base = toolkit->iBGTileIdBlocks_Ptr;
    u32 tilemap_dest = dest_offset + tilemap_base;
    Rec_load_bg_anim_data_tilemap *tilemap = anim->TilemapSrc;
    u32 width = tilemap->unk_00;
    u32 height = tilemap->unk_01;
    call_CopyByEightWords_result_LoadBGAnimData copied =
        call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, tilemap_dest, (width * height) << 1);

    result.r0 = copied.r0;
    result.r1 = copied.r1;
    result.r2 = copied.r2;
    result.r3 = height;    /* the copy preserves r3, so the height is left there */
    /* V is left over from the addition that formed the tilemap address. */
    overflow = ((~(dest_offset ^ tilemap_base) & (dest_offset ^ tilemap_dest)) >> 31) != 0;
    set_carry_overflow(&result, copied.c, overflow);
    result.nz_value = copied.z ? 0 : (copied.n ? 0x80000000u : 1);
    return result;
}

/* LoadBGAnimData(r0 = BGAnimData pointer, r10 = toolkit) */
Next LoadBGAnimData(void) {
    BGAnimLoadResult result = load_bg_anim_data(G(Rec_load_bg_anim_data_anim, R0), G(Toolkit, R10), R1, R2, R3);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.cv_lhs, result.cv_rhs);
    SET_FLAGS_NZ(result.nz_value);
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
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08030540: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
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
    if ((r0 & r0) == 0) goto L_08030554;
    /* 08030548: beq loc_8030554 */
    /* 0803054A: add r0, #4 */
    r0 = r0 + 4;
    /* 0803054C: ldr r1, [r5,#0x14] */
    r1 = LD32(r5 + 0x14);
    /* 0803054E: ldr r2, [r5,#0x18] */
    r2 = LD32(r5 + 0x18);
    /* 08030550: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; R5 = r5; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8030554 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x8030554); SYNC_CHECK(0x8030554, R4, R6, R7, R10); r3 = R3; lr = LR; RET_ASSERT(0x8030554); }
L_08030554:;
    /* 08030554: ldr r0, [r5,#8] */
    r0 = LD32(r5 + 8);
    /* 08030556: ldr r1, off_8030578 // =eDecompressionBuf2034A00 */
    r1 = A_eDecompressionBuf2034A00;
    /* 08030558: add r0, #0xc */
    r0 = ADDS(r0, 0xC);
    nz = r0;
    /* 0803055A: bl SWI_LZ77UnCompReadNormalWrite8bit // (src: *const LZ77Compressed<T>, mut_dest: *mut T -> () */
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x803055E | 1u; CALL_LEAF(SWI_LZ77UnCompReadNormalWrite8bit, 0x803055E); SYNC_CHECK(0x803055E, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x803055E); }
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
    { R0 = r0; R1 = r1; R2 = r2; R5 = r5; SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8030576 | 1u; CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x8030576); SYNC_CHECK(0x8030576, R4, R6, R7, R10); lr = LR; RET_ASSERT(0x8030576); }
    /* 08030576: pop {r4-r7,pc} */
    { u32 a = SP;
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
static void bg_decompressAndQueueTiles_typed(u32 tileset_descriptor_struct) {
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
/* Map size in cells, at the start of the map tiles state. */
#define MAP_CELLS_WIDE 0
#define MAP_CELLS_HIGH 1

/* Offsets of the two tile layers' entries in the tilemap header. Each entry
 * holds the layer's position relative to the header. */
#define TILEMAP_FIRST_LAYER  4
#define TILEMAP_SECOND_LAYER 8

typedef struct {
    u32 first;      /* first layer's tile id */
    u32 second;     /* second layer's tile id */
    u32 tilemap;    /* tilemap the ids were read from */
    u32 row_offset; /* byte offset of the cell's row within a layer */
    u32 row_bytes;  /* size of one row of a layer */
} CellTileIds;

/* Read one tile id from a tilemap layer (rows of u16 ids). */
static u32 layer_tile_id(u32 tilemap, u32 layer, u32 x, u32 row_offset) {
    u32 ids = tilemap + LD32(tilemap + layer);
    return LD16(ids + x * 2 + row_offset);
}

/* The tile ids of both layers at map cell (x, y).
 * A position off the map reads cell (0, 0) instead. */
static CellTileIds map_cell_tile_ids_at(u32 map_state, s32 x, s32 y) {
    CellTileIds cell;

    if (x < 0 || x >= (s32)LD8(map_state + MAP_CELLS_WIDE)
            || y < 0 || y >= (s32)LD8(map_state + MAP_CELLS_HIGH)) {
        x = 0;
        y = 0;
    }

    cell.tilemap = LD32(map_state + oMapTilesState200be70_UnkCallback0C);
    cell.row_bytes = LD8(map_state + MAP_CELLS_WIDE) * 2;
    cell.row_offset = (u32)y * cell.row_bytes;

    cell.second = layer_tile_id(cell.tilemap, TILEMAP_SECOND_LAYER, x, cell.row_offset);
    cell.first = layer_tile_id(cell.tilemap, TILEMAP_FIRST_LAYER, x, cell.row_offset);
    return cell;
}

/* getMapCellTileIds_80305E4(r0 = map x, r1 = map y, r5 = map tiles state)
 * -> r0 = first layer's tile id (also left in r2), r1 = second layer's tile id.
 * r3, r4, r6 and r7 are left as the original's two-layer loop leaves them. */
Next getMapCellTileIds_80305E4(void) {
    CellTileIds cell = map_cell_tile_ids_at(R5, (s32)R0, (s32)R1);
    R0 = R2 = cell.first, R1 = cell.second;
    R3 = cell.tilemap, R6 = cell.row_offset, R7 = cell.row_bytes;
    R4 = 0;                /* the layer loop's counter, run down */
    SET_FLAGS_CMP(0, 0);   /* its last compare */
    RETURN_TO_CALLER();
}

/* ── setBGTileIdsBlocks1And2_8030628 ── */
/* Size of one BG tile id block: 32 rows of 32 u16 entries. */
enum { BG_TILE_ID_BLOCK_SIZE = 0x800 };

typedef struct {
    u32 endBlock;  /* block index after the last one written (always 3) */
    u32 rowOffset; /* byte offset of the written row within a block */
} SetBGTileIdsResult;

/* Write the tile id at (col, row) of BG tile id blocks 1 and 2:
 * tileId1 goes to block 1 and tileId2 to block 2. */
static SetBGTileIdsResult set_bg_tile_ids_blocks_1_and_2(u32 tileId1, u32 tileId2, u32 col, u32 row) {
    u32 rowOffset = row << 6; /* 32 u16 entries per row */
    u32 block;

    for (block = 1; block <= 2; block++) {
        u32 blocks = LD32(A_eToolkit + oToolkit_iBGTileIdBlocks_Ptr);
        u32 column = blocks + block * BG_TILE_ID_BLOCK_SIZE + (col << 1);

        ST16(column + rowOffset, block == 1 ? tileId1 : tileId2);
    }

    return (SetBGTileIdsResult){ block, rowOffset };
}

/* setBGTileIdsBlocks1And2_8030628(r0 = tileId1, r1 = tileId2, r3 = col, r4 = row) -> r2, r6 */
Next setBGTileIdsBlocks1And2_8030628(void) {
    SetBGTileIdsResult r = set_bg_tile_ids_blocks_1_and_2(R0, R1, R3, R4);
    R2 = r.endBlock;
    R6 = r.rowOffset;
    RETURN_TO_CALLER();
}

/* ── sub_8030646 ── */
/*
 * sub_8030646: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08030646-0803065A
 * THUMB, bn6f asm03_0.s:23622). Contract: inputs r1 r3 r4 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8030646_typed) */
static Next L_sub_8030646(void) {
#define SAVE do { R2 = r2; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r1 = R1; r2 = R2; r3 = R3; r4 = R4; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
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
    run(L_sub_8030646);
    LR = return_address;
}

/*
 * sub_8030646(r1 = a1, r3 = a3, r4 = a4) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sub_8030646(void) {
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
#define SAVE do { R2 = r2; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r1 = R1; r2 = R2; r3 = R3; r4 = R4; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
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
typedef struct { u32 r1, r2, r3; bool c, v; } call_redrawBGTileMapWholeWindow_803086C_result;
/* register form: generated wrapper: redrawBGTileMapWholeWindow_803086C has no typed C interface yet */
static inline call_redrawBGTileMapWholeWindow_803086C_result call_redrawBGTileMapWholeWindow_803086C(u32 r0, u32 r1, MapTilesState200be70 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(redrawBGTileMapWholeWindow_803086C);
    return (call_redrawBGTileMapWholeWindow_803086C_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Redraw the overworld BG tilemap for the whole window, centered on the camera.
 * The camera's X/Y (signed 16-bit pixels at +4/+6) are converted to tile units. */
static void redraw_tilemap_at_camera(Toolkit *toolkit) {
    Camera *camera = toolkit->CameraPtr;
    s32 camera_x = (s16)camera->ScrollX;
    s32 camera_y = (s16)camera->CameraYInt;

    call_redrawBGTileMapWholeWindow_803086C(camera_x >> 3,
                                            camera_y >> 3,
                                            &eMapTilesState200be70);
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

    redraw_tilemap_at_camera(G(Toolkit, R10));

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
typedef struct { u32 r0, r2; } call_getMapCellTileIds_80305E4_result;
/* register form: generated wrapper: getMapCellTileIds_80305E4 has no typed C interface yet */
static inline call_getMapCellTileIds_80305E4_result call_getMapCellTileIds_80305E4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(getMapCellTileIds_80305E4);
    return (call_getMapCellTileIds_80305E4_result){ R0, R2 };
}

enum {
    WINDOW_TILES = 32,       /* the BG window is 32x32 cells */
    WINDOW_HALF_X = 15,      /* cells from the camera cell to the window's left edge */
    WINDOW_HALF_Y = 10       /* cells from the camera cell to the window's top edge */
};

/* Hand one looked-up cell to the window's cell-drawing callback.
 * r0/r2 = tile ids, r3/r4 = position in the 32x32 BG map; r8/r9 carry the
 * unwrapped camera-relative cell, which is also left behind on return. */
static void draw_window_cell(u32 tile_ids0, u32 tile_ids1, u32 bg_x, u32 bg_y,
                             u32 cell_x, u32 cell_y, u32 callback) { /* register form: calls through a guest code address (noted by the tool) */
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
    u32 camera_cell_x = (u32)((s32)LDS16(camera + 4) >> 3);
    u32 camera_cell_y = (u32)((s32)LDS16(camera + 6) >> 3);

    ST16(map_state + 4, camera_cell_x);
    ST16(map_state + 6, camera_cell_y);

    for (u32 row = 0; row < WINDOW_TILES; row++) {
        u32 cell_y = camera_cell_y + row;

        for (u32 column = 0; column < WINDOW_TILES; column++) {
            u32 cell_x = camera_cell_x + column;
            /* bytes 0 and 1 of the map state are the map's width and height in cells */
            u32 map_x = cell_x - WINDOW_HALF_X + (LD8(map_state) >> 1);
            u32 map_y = cell_y - WINDOW_HALF_Y + (LD8(map_state + 1) >> 1);
            call_getMapCellTileIds_80305E4_result tiles =
                call_getMapCellTileIds_80305E4(map_x, map_y, map_state);

            draw_window_cell(tiles.r0, tiles.r2,
                             cell_x & (WINDOW_TILES - 1), cell_y & (WINDOW_TILES - 1),
                             cell_x, cell_y,
                             LD32(map_state + 0x18));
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_copyTilemapLayerRowsToWindow_8030892_result;
/* register form: generated wrapper: copyTilemapLayerRowsToWindow_8030892 has no typed C interface yet */
static inline call_copyTilemapLayerRowsToWindow_8030892_result call_copyTilemapLayerRowsToWindow_8030892(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8, u32 r9) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    R9 = r9;
    GUEST_CALL(copyTilemapLayerRowsToWindow_8030892);
    return (call_copyTilemapLayerRowsToWindow_8030892_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Layout of the map tiles state (eMapTilesState200be70), as used here */
#define MAP_TILES_WIDTH   0x0  /* u8 */
#define MAP_TILES_HEIGHT  0x1  /* u8 */
#define MAP_TILES_HEADER  0xC  /* pointer to the map's tilemap header */

/* Tilemap header: each layer's tilemap is stored as an offset from the header */
#define TILEMAP_HEADER_LAYER1 0x4
#define TILEMAP_HEADER_LAYER2 0x8

/* Redraw the whole visible window of both map layers, starting at the window origin.
 * The row copier takes the origin in r8/r9, which are left holding it on return.
 * r0-r3 and the flags are left as the second layer's copy leaves them. */
static void redraw_whole_window(u32 window_x, u32 window_y, u32 map_state) {
    u32 header = LD32(map_state + MAP_TILES_HEADER);

    call_copyTilemapLayerRowsToWindow_8030892(
        header + LD32(header + TILEMAP_HEADER_LAYER1), 1,
        LD8(map_state + MAP_TILES_WIDTH), LD8(map_state + MAP_TILES_HEIGHT),
        window_x, window_y);

    call_copyTilemapLayerRowsToWindow_8030892(
        header + LD32(header + TILEMAP_HEADER_LAYER2), 2,
        LD8(map_state + MAP_TILES_WIDTH), LD8(map_state + MAP_TILES_HEIGHT),
        window_x, window_y);
}

/* redrawBGTileMapWholeWindow_803086C(r0 = window x, r1 = window y, r5 = map tiles state) */
Next redrawBGTileMapWholeWindow_803086C(void) {
    redraw_whole_window(R0, R1, R5);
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
static void run_map_group_function(u32 map_group) {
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
    run_map_group_function(R0);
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
static void load_gfx_anims_for_map_group(u32 map_group, u32 map_number) {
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
    load_gfx_anims_for_map_group(R0, R1);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── npc_freeAllObjectsThenSpawnObjectsFromList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 spawn_carry_first, spawn_carry_second, leftover_a, leftover_b, leftover_c, leftover_d, leftover_e, leftover_f, leftover_g; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R3, R4, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 object, script_selector, spawn_carry_first, spawn_carry_second; } call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result;
/* register form: generated wrapper: npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c has no typed C interface yet */
static inline call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c);
    return (call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result){ R0, R1, R3, R4 };
}

#define NPC_LIST_END 0xFF

/* Where the list walk ended: the list cursor, the NPC index (or the current
 * list pointer if nothing was done) and the last list entry read. */
typedef struct {
    u32 cursor;
    u32 index;
    u32 script;
} NpcListResult;

/* Switch the overworld to a new NPC script list: free every NPC object, then
 * spawn one for each script in the 0xFF-terminated list. Does nothing if the
 * list is already the current one. The three free_context values are only
 * forwarded to the object freeing routine; entry_script is returned unchanged
 * when nothing is done. */
static NpcListResult load_npc_list(const u32 *list, u32 entry_script,
                                   u32 free_context_a, u32 free_context_b,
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

    call_FreeAllObjectsOfSpecifiedTypes_result freed =
        call_FreeAllObjectsOfSpecifiedTypes(OVERWORLD_NPC_OBJECT_F, (uintptr_t)game_state,
                                            free_context_a, free_context_b, free_context_c);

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
    R0 = result.cursor;
    R1 = result.index;
    R2 = result.script;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    SET_FLAGS_CMP(0, 0);    /* both exits follow a compare of equal values */
    RETURN_TO_CALLER();
}

/* ── npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 position, movement; OverworldNPCObject *object; } call_SpawnOverworldNPCObject_result;
/* register form: generated wrapper: SpawnOverworldNPCObject has no typed C interface yet */
static inline call_SpawnOverworldNPCObject_result call_SpawnOverworldNPCObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldNPCObject);
    return (call_SpawnOverworldNPCObject_result){ R3, R4, G(OverworldNPCObject, R5) };
}

/* The caller's values that are handed back unchanged after the spawn. */
typedef struct {
    u32 first_value;
    u32 which_script;
    u32 anim_script;
} npc_spawn_caller_values;

/* Spawn an overworld NPC object with index 0, then record which NPC script it
 * runs and stash the animation script pointer in its UnkFlags_60 field (temp
 * storage, overwritten later by npc_init_809E590). Nothing is written if the
 * spawn failed. */
static npc_spawn_caller_values spawn_npc_with_anim_script(u32 first_value, u32 which_script, u32 anim_script,
                                                          u32 position, u32 movement) {
    npc_spawn_caller_values caller_values = { first_value, which_script, anim_script };
    call_SpawnOverworldNPCObject_result spawn =
        call_SpawnOverworldNPCObject(0, which_script, anim_script, position, movement);
    OverworldNPCObject *npc = spawn.object;

    if (npc != NULL) {
        npc->WhichNPCScript = which_script;
        npc->UnkFlags_60 = anim_script;
    }
    return caller_values;
}

/* sub_8030A8C(r1 = which script, r2 = animation script, r3, r4 passed through) */
Next npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(void) {
    npc_spawn_caller_values caller_values = spawn_npc_with_anim_script(R0, R1, R2, R3, R4);
    R0 = caller_values.first_value;
    R1 = caller_values.which_script;
    R2 = caller_values.anim_script;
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

void text_printer_queue_end_command(const u32 *command, u32 cursor, u16 *operand, u32 *next_cursor, u8 *first_marker, u8 *second_marker);
/* generated wrapper: sub_8031600 calls its typed function text_printer_queue_end_command directly (C values, no guest registers) */
static inline void call_sub_8031600(u32 *arg) {
    text_printer_queue_end_command(arg, (u32)(uintptr_t)arg, G(u16, A_word_2011A24), G(u32, A_dword_2011A20), G(u8, A_byte_2011A26), G(u8, A_byte_2011A27));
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
static void decompress_coord_event(s32 map_group, u32 map_number,
                                   u32 in_r4, u32 in_r5, u32 in_r6, u32 in_r7,
                                   u32 in_r8, u32 in_r9, u32 in_r12) {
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
typedef struct {
    u32 first;       /* address of the first entry with the id, or 0 if absent */
    u32 upper_bound; /* where the binary search's upper bound ended up */
} EntrySearch;

/* Find the first entry with the given halfword id in a sorted table of 4-byte entries.
 * `list` holds the table's base address and its entry count.
 * `upper_bound` is returned unchanged when the table is empty. */
static EntrySearch find_first_entry_with_id(u32 id, u32 list, u32 upper_bound) {
    EntrySearch result = { 0, upper_bound };

    u32 count = LD16(list + oUnk_Ex2011a20_Unk_04);
    if (count == 0)
        return result;

    u32 table = LD32(list + oUnk_Ex2011a20_UnkPtr_00);
    u32 low = 0;
    u32 high = count;
    u32 entry;
    u32 entry_id;

    /* binary search over [low, high) */
    do {
        u32 mid = (low + high) >> 1;
        entry = table + mid * 4;
        entry_id = LD16(entry);
        if (id == entry_id)
            break;
        if ((s32)id > (s32)entry_id)
            low = mid + 1;
        else
            high = mid;
    } while ((s32)low < (s32)high);

    result.upper_bound = high;
    if (id != entry_id)
        return result;

    /* step back over duplicates to the first one */
    u32 table_start = LD32(list + oUnk_Ex2011a20_UnkPtr_00);
    do {
        entry -= 4;
    } while ((s32)entry >= (s32)table_start && id == LD16(entry));

    result.first = entry + 4;
    return result;
}

/* findFirstEntryWithId_8030B1E(r1 = id, r5 = list header) -> r2 = first entry or NULL,
 * r3 = final search upper bound */
Next findFirstEntryWithId_8030B1E(void) {
    EntrySearch result = find_first_entry_with_id(R1, R5, R3);
    R2 = result.first;
    R3 = result.upper_bound;
    RETURN_TO_CALLER();
}

/* ── checkCollision_8030b6a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_ow_line_draw_obj *r0; Rec_dword_2011A20 *r5; } call_owObject_lineDraw_8030CAC_result;
/* register form: generated wrapper: owObject_lineDraw_8030CAC has no typed C interface yet */
static inline call_owObject_lineDraw_8030CAC_result call_owObject_lineDraw_8030CAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owObject_lineDraw_8030CAC);
    return (call_owObject_lineDraw_8030CAC_result){ G(Rec_ow_line_draw_obj, R0), G(Rec_dword_2011A20, R5) };
}

typedef struct { u32 r2, r3; } call_findFirstEntryWithId_8030B1E_result;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result call_findFirstEntryWithId_8030B1E(u32 r1, Rec_dword_2011A20 *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result){ R2, R3 };
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* checkCollision_8030b6a: 08030B6A-08030CAC THUMB, bn6f asm03_0.s:24014
 * Scans the id list in the collision state block for the object in r0. Each record whose
 * id matches is tested against the object's position (signed 16-bit field at +0xA). An
 * event flag may veto the record, and otherwise its handler runs. Handler results add to
 * the hit total. A handler that reports zero with a total below 4 moves on to the next
 * record; a non-zero result restarts the pass. Returns the r12 accumulator when the list is
 * exhausted, or 0 after the object-stack copy. The entry values of r4-r9 and r12 are
 * written back on exit, as the original's pops do. */

#define COLL_BASE_ADDR          A_dword_2011D10   /* collision state block */
#define COLL_OFF_DATA           0x00   /* u32: pointer to the record data */
#define COLL_OFF_PASS_HALF      0x06   /* u16: zeroed at the start of each pass */
#define COLL_OFF_PASS_BYTE      0x0A   /* u8: zeroed at the start of each pass */
#define COLL_OFF_HIT_TOTAL      0x0B   /* u8: running total of handler results */
#define COLL_OFF_FLAG_BYTE      0x0C   /* u8: flag byte of the last matched record */
#define COLL_OFF_CURSOR         0x10   /* u32: scan position in the id list */
#define COLL_OFF_SCAN_END       0x14   /* u32: end of the id list */
#define COLL_OFF_SCAN_START     0x18   /* u32: first id-list entry */
#define COLL_CURSOR_STEP        0x10   /* size of one id-list entry */
#define COLL_RECORD_STEP        4      /* size of one record: u16 id, u16 data offset */
#define COLL_OBJ_POS            0x0A   /* signed 16-bit object field tested against the record range */
#define COLL_EVENT_FLAG_BASE    0x1640 /* first event flag used by record flag bytes */
#define COLL_OBJECT_PTR         dword_200F3D0  /* holds the current object pointer */
#define COLL_HANDLER_TABLE      A_dword_8030C40  /* table of handler code addresses */

typedef struct {
    Rec_ow_line_draw_obj *r0; u32 r1, r2, r3, r12;
} CollisionHandlerRegs;

/* register form: GUEST_CALL_ADDR returns only R0, but the handler's r1, r2, r3 and r12
 * results are read here after the call. The handler is reached through a table, so no
 * wrapper covers it. */
static CollisionHandlerRegs call_collision_handler(u32 handler, u32 obj, u32 id, u32 record,
                                                   u32 arg3, u32 base, u32 rec,
                                                   u32 idx4, u32 acc) {
    R0 = obj;
    R1 = id;
    R2 = record;
    R3 = arg3;
    R5 = base;
    R6 = idx4;
    R7 = rec;
    R12 = acc;
    GUEST_CALL_ADDR(handler);
    return (CollisionHandlerRegs){ G(Rec_ow_line_draw_obj, R0), R1, R2, R3, R12 };
}

/* One full scan. Returns the accumulator, or 0 if a handler result pushed the hit total to 4
 * or more (after copying the object's words, as the original does). */
static u32 scan_collision_list(u32 obj) {
    Rec_dword_2011A20 *base = G(Rec_dword_2011A20, COLL_BASE_ADDR);
    u32 acc = 0;   /* the r12 accumulator, updated by handler calls */

    COLL_OBJECT_PTR = obj;
    base->unk_0B = 0;

    for (;;) {   /* one pass over the id list; a handler result may restart it */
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
            call_findFirstEntryWithId_8030B1E_result found =
                call_findFirstEntryWithId_8030B1E(id, base);

            u32 record = found.r2;
            while (record != 0 && LD16(record) == id) {
                /* record: data pointer + offset gives min, range, flag byte, handler index */
                Rec_scan_collision_list_rec *rec = G(Rec_scan_collision_list_rec, base->unk_00 + LD16(record + 2));
                s32 min = rec->unk_00;
                s32 max = min + (u32)rec->unk_02;
                s32 pos = LDS16(obj + COLL_OBJ_POS);

                if (pos < min || pos > max) {       /* outside the range: next record */
                    record += COLL_RECORD_STEP;
                    continue;
                }

                u8 flags = rec->unk_01;
                base->unk_0C_u8 = flags;

                u32 arg3 = pos;
                if (flags & 0x80) {
                    /* the high bit gates the record on an event flag */
                    call_TestEventFlag_result te =
                        call_TestEventFlag(COLL_EVENT_FLAG_BASE + (flags & 0x7F));
                    if (!te.z) {                    /* flag already set: skip this record */
                        record += COLL_RECORD_STEP;
                        continue;
                    }
                    arg3 = te.r3;
                }

                u32 idx4 = (u32)rec->unk_03 << 2;
                u32 handler = LD32(COLL_HANDLER_TABLE + idx4);
                CollisionHandlerRegs h = call_collision_handler(handler, obj, id, record,
                                                                arg3, (u32)(uintptr_t)base, (u32)(uintptr_t)rec, idx4, acc);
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
                if (h.r3 != 0) {                    /* handler asked for a rescan */
                    restart = true;
                    break;
                }
                record = h.r2 + COLL_RECORD_STEP;   /* continue with the next record */
            }

            if (restart)
                break;

            /* no more matching records for this id: advance the cursor */
            cursor = G(u16, base->unk_10 + COLL_CURSOR_STEP);
            base->unk_10 = (u32)(uintptr_t)cursor;
        }

        if (!restart)
            return acc;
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
static inline void call_draw_tile(u32 obj, u32 dx_abs, u32 dy_abs, u32 step_x,
                                  u32 tile_x, u32 aux, u32 end_pos, u32 tile_y) {
    trail_add_tile((s32)tile_x, (s32)tile_y);
}

/* Bresenham error term: each step adds this multiple of the minor-axis distance. */
enum { BRESENHAM_ERR_SCALE = 2 };

/* Bresenham line-draw on OWObjectCoords: draws from target to current position.
 * Returns the step direction (sx) of the dominant axis. */
static u32 ow_line_draw(Rec_ow_line_draw_obj *obj, u32 ctx) {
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
            if (x == end_x) break;
            err += BRESENHAM_ERR_SCALE * ady;
            if (err >= adx) { y += sy; err -= BRESENHAM_ERR_SCALE * adx; }
            call_draw_tile(sy, adx, ady, sx,
                      x, err, end_x, y);
        }

        /* Final draw at cur position. */
        call_draw_tile((uintptr_t)obj, adx, ady, sx,
                  end_x, ctx, end_x, obj->unk_06);
        return sx;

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
            if (y == end_y) break;
            err += BRESENHAM_ERR_SCALE * adx;
            if (err >= ady) { x += sx; err -= BRESENHAM_ERR_SCALE * ady; }
            call_draw_tile(sy, adx, ady, sx,
                      x, err, end_y, y);
        }

        call_draw_tile((uintptr_t)obj, adx, ady, sx,
                  obj->unk_02, ctx,
                  end_y, obj->unk_06);
        return sx;

    } else if (dx != 0) {
        /* |dx| == |dy|, diagonal: step both axes every iteration. */
        s32 x = obj->NextX;
        s32 y = obj->NextY;
        s32 end_y = obj->unk_06;
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;

        for (;;) {
            y += sy;
            if (y == end_y) break;
            x += sx;
            call_draw_tile(sy, adx, ady, sx,
                      x, ctx, end_y, y);
        }

        call_draw_tile((uintptr_t)obj, adx, ady, sx,
                  obj->unk_02, ctx,
                  end_y, obj->unk_06);
        return sx;

    } else {
        /* Degenerate: dx == 0 and dy == 0, no line to draw. */
        s32 tgt_y = obj->NextY;
        call_draw_tile((uintptr_t)obj, 0, 0, tgt_y,
                  obj->unk_02, ctx, 0,
                  obj->unk_06);
        return tgt_y;
    }
}

/* owObject_lineDraw_8030CAC(obj = OWObjectCoords*, ctx = draw context) -> step direction */
Next owObject_lineDraw_8030CAC(void) {
    R3 = ow_line_draw(G(Rec_ow_line_draw_obj, R0), R5);
    RETURN_TO_CALLER();
}

/* ── owObject_trailAddTile_8030DA2 ── */
/* Trail recorder state at dword_2011D10 (disassembly symbols:
 * word_2011D16, byte_2011D18, byte_2011D19, byte_2011D1A, dword_2011D24). */
#define oTrail_LastTile   0x06 /* u16: flattened index of the last tile recorded */
#define oTrail_Pitch      0x08 /* u8: tiles per row used to flatten a position (low bit ignored) */
#define oTrail_RowBias    0x09 /* u8: rows the grid origin is shifted down (halved when used) */
#define oTrail_Count      0x0A /* u8: number of entries recorded so far */
#define oTrail_BytesUsed  0x14 /* u32: bytes of entry data recorded so far */
#define oTrail_Entries    0x18 /* the entries themselves, TRAIL_ENTRY_SIZE bytes each */
#define oTrailEntry_Tile  0x00 /* u16: flattened tile index */
#define oTrailEntry_X     0x04 /* u32: pixel x, aligned down to a multiple of 8 */
#define oTrailEntry_Y     0x08 /* u32: pixel y, aligned down to a multiple of 8 */

#define TRAIL_MAX_ENTRIES 16
#define TRAIL_ENTRY_SIZE  0x10

/* Record the tile containing pixel position (x, y) in the trail recorder at
 * dword_2011D10.  A run of positions over the same tile is recorded only once,
 * and once 16 entries are held further tiles are ignored. */
void trail_add_tile(s32 x, s32 y) {
    Rec_dword_2011A20 *trail = G(Rec_dword_2011A20, A_dword_2011D10);

    /* Flatten the position into a single tile index: each axis is converted
     * from pixels (8 px per tile) and biased (x by half the pitch, y by half
     * the row bias); the pitch's low bit is dropped for the row stride. */
    u32 pitch = trail->unk_08_u8;
    u32 column = (x >> 3) + (pitch >> 1);
    u32 row = (y >> 3) + (trail->unk_09 >> 1);
    u32 tile = row * (pitch & ~1u) + column;

    u32 count = trail->unk_0A;
    if (trail->unk_06 == tile || count + 1 >= TRAIL_MAX_ENTRIES)
        return; /* same tile as the previous entry, or the recorder is full */

    trail->unk_06 = tile;
    trail->unk_0A = count + 1;
    trail->unk_14 = trail->unk_14 + TRAIL_ENTRY_SIZE;

    /* Fill the next free entry, indexed by the count from before the increment. */
    Rec_trail_add_tile_entry *entry = G(Rec_trail_add_tile_entry, (u32)(uintptr_t)trail + oTrail_Entries + TRAIL_ENTRY_SIZE * count);
    entry->unk_00 = tile;
    entry->unk_04 = x & ~7u;
    entry->unk_08 = y & ~7u;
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
 * The segment endpoints arrive split across the argument registers:
 * (x1,y1) = (r2,r4), (x2,y2) = (r3,r5).  `matrix` (r0) points at reference
 * point 0, an (x,y) pair at +0/+4, with reference point 1 at +0xC/+0x10.
 * mode (r6) == 1 makes the test one-sided (reference point 1 is not checked).
 * A hit needs reference point 0 strictly on the negative side of the
 * segment's (extended) line and, unless mode is 1, reference point 1 not on
 * that side.  On a hit each axis of the crossing point is solved by dividing
 * the line equation at reference point 0 by the other axis's delta
 * (battleObject_collisionProjectRay_8031048) and un-biasing by reference point 0's coordinates; a miss
 * answers (0,0).  The remaining output registers carry the working values
 * the original leaves behind on each path. */

typedef struct {
    u32 quotient;  /* battleObject_collisionProjectRay_8031048's result, left in r7 */
    u32 remainder; /* what it leaves in r6 (becomes this function's r6 output) */
} DivideResult;

typedef struct {
    u32 x, y;                          /* r0/r1: crossing offset from reference point 0 */
    u32 reg4, reg6, reg7, reg8, reg9;  /* the other listed output registers */
} SegmentHit;

/* register form: calls battleObject_collisionProjectRay_8031048 outside this file, which has no typed C interface yet */
static DivideResult axis_divide(u32 matrix, u32 cross, u32 side, u32 dividend, u32 divisor)
{
    DivideResult out;
    R0 = matrix;    /* point table the result is taken against */
    R2 = cross;     /* line constant */
    R3 = dividend;  /* numerator, mirrored into r6 as at the call site */
    R4 = divisor;   /* the original's call site duplicates the divisor into r4 */
    R5 = side;      /* sign value still live in r5 at the call site */
    R6 = dividend;
    R7 = divisor;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    out.quotient  = R7;
    out.remainder = R6;
    return out;
}

/* Sign of the segment's (extended) line at (px,py): negative on one side,
 * positive on the other, zero on the line. */
static s32 line_side(u32 cross, u32 dy, u32 neg_dx, u32 px, u32 py)
{
    return cross + px * dy + py * neg_dx;
}

/* Miss: answer (0,0); r4 keeps the last py*neg_dx product, r6/r7 the segment
 * deltas, r8 the mode stashed on entry, r9 the caller's value untouched. */
static SegmentHit miss(u32 last_product, u32 dy, u32 neg_dx, u32 mode, u32 r9_in)
{
    SegmentHit hit;
    hit.x = 0;
    hit.y = 0;
    hit.reg4 = last_product;
    hit.reg6 = dy;
    hit.reg7 = neg_dx;
    hit.reg8 = mode;
    hit.reg9 = r9_in;
    return hit;
}

static SegmentHit segment_line_hit(Rec_segment_line_hit_matrix *matrix, u32 x1, u32 y1, u32 x2, u32 y2,
                                   u32 mode, u32 r9_in)
{
    u32 dy     = y2 - y1;            /* segment y delta */
    u32 neg_dx = x1 - x2;            /* negated segment x delta */
    u32 cross  = x2 * y1 - x1 * y2;  /* constant of the segment's line */

    u32 ref0_x = matrix->unk_00;       /* reference point 0 */
    u32 ref0_y = matrix->unk_04;

    /* Reference point 0 must lie strictly on the negative side of the line. */
    s32 side0 = line_side(cross, dy, neg_dx, ref0_x, ref0_y);
    if (side0 >= 0)
        return miss(ref0_y * neg_dx, dy, neg_dx, mode, r9_in);

    /* Unless mode 1 makes the test one-sided, reference point 1 must not be
     * on that side too.  The sign value sitting in r5 at the solve calls is
     * the one from whichever test actually ran. */
    u32 live_side = side0;
    if (mode != 1) {
        u32 ref1_x = matrix->unk_0C;
        u32 ref1_y = matrix->unk_10;
        s32 side1 = line_side(cross, dy, neg_dx, ref1_x, ref1_y);
        if (side1 < 0)
            return miss(ref1_y * neg_dx, dy, neg_dx, mode, r9_in);
        live_side = side1;
    }

    /* Hit: solve one axis at a time, dividing out the other axis's delta.
     * The original re-reads reference point 0 after each divide, so mirror
     * those load points. */
    DivideResult y_axis = axis_divide((u32)(uintptr_t)matrix, cross, live_side,
                                      0u - (cross + ref0_x * dy), neg_dx);
    ref0_y = matrix->unk_04;
    u32 y = y_axis.quotient - ref0_y;    /* r8, returned in r1 */

    DivideResult x_axis = axis_divide((u32)(uintptr_t)matrix, cross, live_side,
                                      0u - (cross + ref0_y * neg_dx), dy);
    ref0_x = matrix->unk_00;
    u32 x = x_axis.quotient - ref0_x;    /* r9, returned in r0 */

    SegmentHit hit;
    hit.x = x;
    hit.y = y;
    hit.reg4 = x;                  /* r4 mirrors the x result */
    hit.reg6 = x_axis.remainder;   /* r6/r7 keep the last divide's leftovers */
    hit.reg7 = x_axis.quotient;
    hit.reg8 = y;                  /* r8 mirrors the y result */
    hit.reg9 = x;
    return hit;
}

/* battleObject_segmentHitTestOffset_8030E14(r0 = matrix, r2/r4 = (x1,y1), r3/r5 = (x2,y2), r6 = mode,
 *             r9 passed through on a miss)
 *   -> r0/r1 crossing offset from reference point 0 ((0,0) on a miss),
 *      plus the r4/r6..r9 outputs */
Next battleObject_segmentHitTestOffset_8030E14(void) {
    SegmentHit hit = segment_line_hit(G(Rec_segment_line_hit_matrix, R0), R2, R4, R3, R5, R6, R9);
    R0 = hit.x, R1 = hit.y, R4 = hit.reg4;
    R6 = hit.reg6, R7 = hit.reg7, R8 = hit.reg8, R9 = hit.reg9;
    RETURN_TO_CALLER();
}

/* ── camera_computeScrollDelta_8030E8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r6, r7; } call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C;
/* register form: generated wrapper: battleObject_collisionProjectRay_8031048 has no typed C interface yet */
static inline call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(u32 r2, u32 r3, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    return (call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C){ R2, R6, R7 };
}

/* camera_computeScrollDelta_8030E8C: 08030E8C-08030F04 THUMB, bn6f asm03_0.s:24452
 *
 * Checks the reference point against the object's two boundary edges. Inside them,
 * projects a ray along each axis and returns the scroll deltas from the hits.
 * Outside them, returns zero deltas.
 */

typedef struct {
    u32 r0, r1, r4, r6, r7, r8, r9;
} ScrollDelta;

/* Out of bounds: zero deltas. r4 is the edge product the original's last multiply
 * left behind; r6, r7 and r8 keep dx, dy and the mode; r9 is unchanged. */
static ScrollDelta scroll_out_of_bounds(u32 edge_product, u32 dx, u32 dy,
                                        u32 mode, u32 r9_in) {
    ScrollDelta d = { 0, 0, edge_product, dx, dy, mode, r9_in };
    return d;
}

static ScrollDelta camera_scroll_delta(Rec_camera_scroll_delta_bounds *bounds, u32 pos_a, u32 pos_b,
                                       u32 ref_a, u32 ref_b, u32 mode, u32 r9_in) {
    u32 dx = ref_b - ref_a;
    u32 dy = pos_a - pos_b;
    u32 cross = pos_b * ref_a - pos_a * ref_b;

    /* First boundary edge: the sum must be negative for the point to be inside */
    u32 edge0_a = bounds->unk_00;
    u32 edge0_b = bounds->unk_04;
    u32 edge0_product = edge0_b * dy;
    if ((s32)(cross + edge0_a * dx + edge0_product) >= 0)
        return scroll_out_of_bounds(edge0_product, dx, dy, mode, r9_in);

    /* Second boundary edge, checked unless mode is 1 */
    if (mode != 1) {
        u32 edge1_a = bounds->unk_0C;
        u32 edge1_b = bounds->unk_10;
        u32 edge1_product = edge1_b * dy;
        if ((s32)(cross + edge1_a * dx + edge1_product) < 0)
            return scroll_out_of_bounds(edge1_product, dx, dy, mode, r9_in);
    }

    /* Project a ray along X, then along Y, and take the hit offsets */
    u32 neg1 = 0 - (edge0_a * dx + cross);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C first =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(cross, neg1, neg1, dy);
    u32 delta_y = first.r7 - bounds->unk_04;

    u32 neg2 = 0 - (bounds->unk_04 * dy + first.r2);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C second =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(first.r2, neg2, neg2, dx);
    u32 delta_x = second.r7 - bounds->unk_00;

    ScrollDelta d = { delta_x, delta_y, delta_x, second.r6, second.r7, delta_y, delta_x };
    return d;
}

/* camera_computeScrollDelta_8030E8C(r0 = bounds, r2, r3, r4, r5, r6 = mode, r9 passed through)
 *   -> r0, r1, r4, r6, r7, r8, r9 */
Next camera_computeScrollDelta_8030E8C(void) {
    ScrollDelta d = camera_scroll_delta(G(Rec_camera_scroll_delta_bounds, R0), R2, R3, R4, R5, R6, R9);
    R0 = d.r0, R1 = d.r1, R4 = d.r4, R6 = d.r6;
    R7 = d.r7, R8 = d.r8, R9 = d.r9;
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_8030F04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 line_constant;
    u32 projected_dx;
    u32 projected_dy;
} call_battleObject_collisionProjectRay_8031048_result;

/* register form: generated wrapper: battleObject_collisionProjectRay_8031048 has no typed C interface yet */
static inline call_battleObject_collisionProjectRay_8031048_result call_battleObject_collisionProjectRay_8031048(u32 r2, u32 r3, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    return (call_battleObject_collisionProjectRay_8031048_result){ R2, R6, R7 };
}

typedef struct {
    u32 offset_x;
    u32 offset_y;
    u32 offset_x_or_edge_product;
    u32 direction_x;
    u32 direction_y;
    u32 offset_y_or_mode;
    u32 saved_offset_x;
} TextboxRayResult;

/* Coordinate indices in the box's array of 32-bit words. */
enum {
    BOX_A_X = 0,
    BOX_A_Y = 1,
    BOX_B_X = 3,
    BOX_B_Y = 4
};

/* A miss preserves the segment direction and previous horizontal offset. */
static TextboxRayResult textbox_miss(u32 edge_product, u32 dx, u32 dy,
                                     u32 mode, u32 previous_offset_x) {
    return (TextboxRayResult){
        .offset_x = 0,
        .offset_y = 0,
        .offset_x_or_edge_product = edge_product,
        .direction_x = dx,
        .direction_y = dy,
        .offset_y_or_mode = mode,
        .saved_offset_x = previous_offset_x
    };
}

/* Test the box corners against the segment and project both offsets. */
static TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box,
                                                         u32 start_x, u32 start_y,
                                                         u32 end_x, u32 end_y,
                                                         u32 mode, u32 previous_offset_x) {
    u32 dx = end_x - start_x;
    u32 dy = end_y - start_y;
    u32 line_constant = start_y * start_x - end_y * end_x;

    /* Corner A must lie on the positive side of the segment. */
    u32 corner_a_x = box[BOX_A_X];
    u32 edge_a_y = box[BOX_A_Y] * dy;
    u32 edge_a_x = line_constant + corner_a_x * dx;

    if ((s32)(edge_a_x + edge_a_y) <= 0)
        return textbox_miss(edge_a_y, dx, dy, mode, previous_offset_x);

    /* Mode 1 skips the opposite corner test. */
    if (mode != 1) {
        u32 corner_b_x = box[BOX_B_X];
        u32 edge_b_y = box[BOX_B_Y] * dy;

        if ((s32)(line_constant + corner_b_x * dx + edge_b_y) > 0)
            return textbox_miss(edge_b_y, dx, dy, mode, previous_offset_x);
    }

    /* Find the vertical offset from corner A. */
    u32 vertical_numerator = -edge_a_x;
    call_battleObject_collisionProjectRay_8031048_result vertical =
        call_battleObject_collisionProjectRay_8031048(
            line_constant, vertical_numerator, vertical_numerator, dy);
    u32 offset_y = vertical.projected_dy - box[BOX_A_Y];

    /* Use the updated line constant for the horizontal projection. */
    u32 corner_a_y = box[BOX_A_Y];
    u32 horizontal_numerator = -(corner_a_y * dy + vertical.line_constant);
    call_battleObject_collisionProjectRay_8031048_result horizontal =
        call_battleObject_collisionProjectRay_8031048(
            vertical.line_constant, horizontal_numerator, horizontal_numerator, dx);
    u32 offset_x = horizontal.projected_dy - box[BOX_A_X];

    return (TextboxRayResult){
        .offset_x = offset_x,
        .offset_y = offset_y,
        .offset_x_or_edge_product = offset_x,
        .direction_x = horizontal.projected_dx,
        .direction_y = horizontal.projected_dy,
        .offset_y_or_mode = offset_y,
        .saved_offset_x = offset_x
    };
}

Next battle_runTextboxUpdateAndSetStateBit1_8030F04(void) {
    TextboxRayResult result = textbox_projectRaysAcrossSegment(
        G(u32, R0), R4, R3, R5, R2, R6, R9);
    R0 = result.offset_x, R1 = result.offset_y;
    R4 = result.offset_x_or_edge_product;
    R6 = result.direction_x, R7 = result.direction_y;
    R8 = result.offset_y_or_mode, R9 = result.saved_offset_x;
    RETURN_TO_CALLER();
}

/* ── battle_scrollHitTestLineVsWedge_8030F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r6, r7; } call_sub_8031048_result;
/* register form: generated wrapper: battleObject_collisionProjectRay_8031048 has no typed C interface yet */
static inline call_sub_8031048_result call_sub_8031048(u32 r2, u32 r3, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    return (call_sub_8031048_result){ R2, R6, R7 };
}

/* battle_scrollHitTestLineVsWedge_8030F7C: Segment-edge intersection test.
 * obj points to a structure holding two edge endpoints:
 *   edge 0 = (LD32(obj), LD32(obj+4)),  edge 1 = (LD32(obj+0xC), LD32(obj+0x10)).
 * A segment is defined by two points (xA,yA)→(xB,yB).
 * Compute signed distance from each endpoint to the separating edge via
 * battleObject_collisionProjectRay_8031048.  On failure (no edge separates) return 0 in r0/r1.
 * mode == 1 tests only edge 0; otherwise both edges must have the right sign. */
typedef struct {
    u32 r0, r1, r4, r6, r7, r8, r9;
} seg_result;

static seg_result seg_intersect(Rec_seg_intersect_obj *obj, u32 xA, u32 yA, u32 xB, u32 yB,
                                u32 mode, u32 r9_in)
{
    /* Direction vector and 2-D cross product of the segment */
    u32 dy    = yB - xB;                       /* sub r6, r5, r4 */
    u32 dx    = xA - yA;                       /* sub r7, r2, r3 */
    u32 cross = yA * xB - xA * yB;            /* mul/mul/sub r2 */

    /* Dot product of edge-0 normal with the test point (signed compare) */
    u32 ax = obj->unk_00;
    u32 ay = obj->unk_04;
    s32 dot0 = cross + ax * dy + ay * dx;

    if (dot0 <= 0) {
        /* First edge check fails: r4 retains ay*dx from the mul */
        seg_result fail = {0, 0, ay * dx, dy, dx, mode, r9_in};
        return fail;
    }

    /* If mode != 1, verify edge 1 has opposite sign */
    if (mode != 1) {
        u32 bx = obj->unk_0C;
        u32 by = obj->unk_10;
        s32 dot1 = cross + bx * dy + by * dx;
        if (dot1 > 0) {
            /* Second edge check fails: r4 retains by*dx */
            seg_result fail = {0, 0, by * dx, dy, dx, mode, r9_in};
            return fail;
        }
    }

    /* Success: intersect with edge 0, then edge 1, via battleObject_collisionProjectRay_8031048 */
    u32 s1 = -(ax * dy + cross);
    call_sub_8031048_result res1 = call_sub_8031048(cross, s1, s1, dx);
    u32 r8 = res1.r7 - obj->unk_04;

    u32 s2 = -(obj->unk_04 * dx + res1.r2);
    call_sub_8031048_result res2 = call_sub_8031048(res1.r2, s2, s2, dy);
    u32 r9 = res2.r7 - obj->unk_00;

    seg_result succ = {r9, r8, r9, res2.r6, res2.r7, r8, r9};
    return succ;
}

Next battle_scrollHitTestLineVsWedge_8030F7C(void) {
    seg_result r = seg_intersect(G(Rec_seg_intersect_obj, R0), R2, R3, R4, R5, R6, R9);
    R0 = r.r0, R1 = r.r1, R4 = r.r4, R6 = r.r6, R7 = r.r7, R8 = r.r8, R9 = r.r9;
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
#define SAVE do { R2 = r2; R3 = r3; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r2 = R2; r3 = R3; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r2 = R2, r3 = R3, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08031078:;
    /* 08031078: push {r2,r3,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r2);
      ST32(a + 4, r3);
      ST32(a + 8, lr);
    }
    /* 0803107A: mov r2, #0 */
    r2 = 0;
    /* 0803107C: mov r3, #0 */
    r3 = 0;
    /* 0803107E: cmp r7, #0 */
    if (r7 == 0) goto L_0803109C;
    /* 08031080: beq loc_803109C */
    /* 08031082: cmp r6, #0 */
    if ((s32)r6 >= (s32)0) goto L_0803108A;
    /* 08031084: bge loc_803108A */
    /* 08031086: neg r6, r6 */
    r6 = 0 - r6;
    /* 08031088: mvn r3, r3 */
    r3 = ~r3;
L_0803108A:;
    /* 0803108A: cmp r7, #0 */
    if ((s32)r7 >= (s32)0) goto L_08031092;
    /* 0803108C: bge loc_8031092 */
    /* 0803108E: neg r7, r7 */
    r7 = 0 - r7;
    /* 08031090: mvn r3, r3 */
    r3 = ~r3;
L_08031092:;
    /* 08031092: cmp r6, r7 */
    if ((s32)r6 < (s32)r7) goto L_0803109C;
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
    if ((s32)r6 < (s32)r7) goto L_080310A4;
    /* 080310A0: blt loc_80310A4 */
    /* 080310A2: add r2, #1 */
    r2 = r2 + 1;
L_080310A4:;
    /* 080310A4: mov r7, r2 */
    r7 = r2;
    /* 080310A6: cmp r3, #0 */
    nz = SUBS(r3, 0);
    /* 080310A8: beq locret_80310AE */
    if (COND_EQ) goto L_080310AE;
    /* 080310AA: neg r7, r7 */
    r7 = 0 - r7;
    /* 080310AC: neg r6, r6 */
    r6 = SUBS(0, r6);
    nz = r6;
L_080310AE:;
    /* 080310AE: pop {r2,r3,pc} */
    { u32 a = SP;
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
/* Result of camera_move_by_delta. The adapter writes r3, r4 and r6, then sets
 * C/V as ADDS(flag_a, flag_b), the last flag-setting operation on each path. */
typedef struct {
    u32 r3;
    u32 r4;
    u32 r6;
    u32 flag_a;
    u32 flag_b;
} CameraDeltaResult;

/* Scale the delta into camera units and add it to the camera position,
 * plus the offsets from the limits block. r4_in and r6_in are returned
 * unchanged when nothing moves. */
static CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in) {
    CameraDeltaResult res;
    u32 dx = dx_raw << 14;
    u32 dy = dy_raw << 14;
    Rec_camera_move_by_delta_camera *camera; u32 x, y;

    res.r4 = r4_in;
    res.r6 = r6_in;

    if (dx == 0 && dy == 0) {
        /* Nothing to move. The original's final CMP r3,#0 leaves C=1, V=0,
         * and ADDS 0xFFFFFFFF + 1 gives the same flags. */
        res.r3 = 0;
        res.flag_a = 0xFFFFFFFF;
        res.flag_b = 1;
        return res;
    }

    res.r3 = 1;
    res.r4 = A_dword_200F3E0;
    camera = G(Rec_camera_move_by_delta_camera, dword_200F3D0);

    /* X position: add the delta and the limits-block offset. */
    x = camera->unk_00 + dx;
    x += dword_200F3F8;
    camera->unk_00 = x;

    /* Y position: same, using the second offset. The flags come from the
     * final add, so keep its operands for the adapter. */
    y = camera->unk_04 + dy;
    res.flag_a = y;
    res.flag_b = dword_200F3FC;
    res.r6 = y + res.flag_b;
    camera->unk_04 = res.r6;

    return res;
}

/* camera_moveByDelta_80310B0: r0 = dx, r1 = dy; outputs r3, r4, r6, C, V */
Next camera_moveByDelta_80310B0(void) {
    CameraDeltaResult res = camera_move_by_delta(R0, R1, R4, R6);
    R3 = res.r3;
    R4 = res.r4;
    R6 = res.r6;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── sprite_worldToScreenPos_80310EC ── */
/* Converts a world-space position to screen space. Each world value is 18.14
 * fixed point (>> 14). The view offsets stored at view+4 and view+8 are in
 * pixels, scaled by << 2 here as in the original. Writes the four screen
 * coordinates (left, top, right, bottom) into the sprite. */
static u32 fixed_to_pixels(u32 fixedValue) {
    return (s32)fixedValue >> 14;
}

static void sprite_worldToScreenPos(Rec_sprite_worldToScreenPos_sprite *sprite, Rec_sprite_worldToScreenPos_owner *owner, Rec_scroll_accumulate_step_srcBlock *worldPos) {
    Rec_sprite_worldToScreenPos_view *view = owner->unk_10;
    u32 viewX = view->unk_04 << 2;
    u32 viewY = view->unk_08 << 2;

    /* Left edge: world X plus the sprite's X offset, minus the view X. */
    sprite->unk_00 = fixed_to_pixels(worldPos->unk_00 + sprite->unk_18) - viewX;
    /* Top edge: world Y plus the sprite's Y offset, minus the view Y. */
    sprite->unk_04 = fixed_to_pixels(worldPos->unk_04 + sprite->unk_1C) - viewY;
    /* Right edge: world X2 minus the view X. */
    sprite->unk_0C = fixed_to_pixels(worldPos->unk_0C) - viewX;
    /* Bottom edge: world Y2 minus the view Y. */
    sprite->unk_10 = fixed_to_pixels(worldPos->unk_10) - viewY;
}

Next sprite_worldToScreenPos_80310EC(void) {
    sprite_worldToScreenPos(G(Rec_sprite_worldToScreenPos_sprite, R0), G(Rec_sprite_worldToScreenPos_owner, R5), G(Rec_scroll_accumulate_step_srcBlock, R6));
    RETURN_TO_CALLER();
}

/* ── sub_8031122 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC_sub_8031122(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

/* sub_8031122: clear the two words at dword_200F3F8/dword_200F3FC, then
 * project the sprite with the caller's owner value. r0 and r5 pass through
 * to the callee as in the original. */
static void reset_and_project_sprite(u32 owner, u32 aux) {
    u32 *state = dword_200F3E0;

    state[6] = 0;   /* dword_200F3F8 = 0 */
    state[7] = 0;   /* dword_200F3FC = 0 */

    call_sprite_worldToScreenPos_80310EC_sub_8031122((u32)(uintptr_t)state, aux, owner);
}

/* sub_8031122(r0 = owner, r5 = aux) -> r0 (left by the callee) */
Next sub_8031122(void) {
    reset_and_project_sprite(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_applyShakeOffsetAndProject_8031136 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC_battleObject_applyShakeOffsetAndProject_8031136(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

static void applyShakeOffsetAndProject(const u32 *coords, u32 position, u32 battleObject) {
    enum {
        WORLD_X = 0,
        WORLD_Y = 1,
        CAMERA_X = 3,
        CAMERA_Y = 4
    };

    u32 shakeX = coords[WORLD_X] - coords[CAMERA_X];
    dword_200F3F8 = shakeX;

    u32 shakeY = coords[WORLD_Y] - coords[CAMERA_Y];
    dword_200F3FC = shakeY;

    /* Keep the shake only when both axes have the same positive offset. */
    if ((s32)shakeX <= 0 || shakeX != shakeY) {
        shakeX = 0;
        shakeY = 0;
    }

    dword_200F3F8 = shakeX;
    dword_200F3FC = shakeY;

    call_sprite_worldToScreenPos_80310EC_battleObject_applyShakeOffsetAndProject_8031136(
        A_dword_200F3E0, battleObject, position);
}

Next battleObject_applyShakeOffsetAndProject_8031136(void) {
    applyShakeOffsetAndProject(G(u32, R0), R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_scrollAccumulateStep_8031176 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC_battle_scrollAccumulateStep_8031176(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

/* Scroll accumulator update, then hand the accumulator base to
 * sprite_worldToScreenPos_80310EC. The result is left in r0 by that callee. */
static void scroll_accumulate_step(Rec_scroll_accumulate_step_srcBlock *srcBlock, u32 r5Value) {
    s32 dx, dy;

    /* Offset between the source block and the scroll reference, per axis. */
    dx = srcBlock->unk_00 - srcBlock->unk_0C;
    dword_200F3F8 = dx;
    dy = srcBlock->unk_04 - srcBlock->unk_10;
    dword_200F3FC = dy;

    /* Keep the offset only when both axes are negative and equal; otherwise clear it. */
    if (!(dx < 0 && dy < 0 && dx == dy)) {
        dword_200F3F8 = 0;
        dword_200F3FC = 0;
    }

    call_sprite_worldToScreenPos_80310EC_battle_scrollAccumulateStep_8031176(A_dword_200F3E0, r5Value, (u32)(uintptr_t)srcBlock);
}

/* battle_scrollAccumulateStep_8031176(r0 = source block, r5 = passed through) -> r0 (from callee) */
Next battle_scrollAccumulateStep_8031176(void) {
    /* The callee's bl overwrites LR, so save our return address and restore it before returning. */
    u32 returnAddr = LR;
    scroll_accumulate_step(G(Rec_scroll_accumulate_step_srcBlock, R0), R5);
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── scroll_updateObjectDelta_80311B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

/* Offsets of the two screen-offset words inside the shared sprite-state block. */
#define SCREEN_OFFSET_X (A_dword_200F3F8 - 0x200F3E0)
#define SCREEN_OFFSET_Y (A_dword_200F3FC - 0x200F3E0)

/* Recompute the screen offsets from the object's position and origin, then
 * hand the result to sprite_worldToScreenPos. Both offsets are cleared when
 * both are nonzero; otherwise the freshly computed values are kept. */
static void update_screen_offsets(Rec_scroll_accumulate_step_srcBlock *obj, u32 caller_r5) {
    u32 state = A_dword_200F3E0;

    u32 offset_x = obj->unk_00 - obj->unk_0C;
    u32 offset_y = obj->unk_04 - obj->unk_10;
    ST32(state + SCREEN_OFFSET_X, offset_x);
    ST32(state + SCREEN_OFFSET_Y, offset_y);

    if (offset_x != 0 && offset_y != 0) {
        ST32(state + SCREEN_OFFSET_X, 0);
        ST32(state + SCREEN_OFFSET_Y, 0);
    }

    call_sprite_worldToScreenPos_80310EC(state, caller_r5, (u32)(uintptr_t)obj);
}

/* scroll_updateObjectDelta_80311B6(r0 = object, r5 = caller value) -> r0 is left by the callee.
 * The original's r0 is not written here; it is whatever the callee leaves. */
Next scroll_updateObjectDelta_80311B6(void) {
    update_screen_offsets(G(Rec_scroll_accumulate_step_srcBlock, R0), R5);
    RETURN_TO_CALLER();
}

/* ── sub_80311F4 ── */
/* register form: calls sub_8031122 with current R0,R1,R2; no typed C interface yet */
static void call_8031122(void) {
    GUEST_CALL(sub_8031122);
}

/* register form: calls battleObject_isHitByPanelRectangle_8031570(r2=0,r3=0x20,r4=0x20,r5=0); no typed C interface yet */
static u32 call_8031570(void) {
    R2 = 0; R4 = 0x20; R3 = 0x20; R5 = 0;
    GUEST_CALL(battleObject_isHitByPanelRectangle_8031570);
    return R0;
}

/* register form: calls scroll_updateObjectDelta_80311B6 with current R0,R5; no typed C interface yet */
static void call_80311B6(void) {
    GUEST_CALL(scroll_updateObjectDelta_80311B6);
}

/* register form: calls battleObject_segmentHitTestOffset_8030E14(r2=0,r3=0x20,r4=0x20,r5=0,r6=1); no typed C interface yet */
static void call_8030E14(void) {
    R2 = 0; R4 = 0x20; R3 = 0x20; R5 = 0; R6 = 1;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
}

/* register form: calls camera_moveByDelta_80310B0; no typed C interface yet */
static void call_camera_moveByDelta(s32 dx, s32 dy) {
    R0 = (u32)dx; R1 = (u32)dy;
    GUEST_CALL(camera_moveByDelta_80310B0);
}

/* "neg ; lsr #1 ; neg" on a signed value, matching the original's bit pattern. */
static s32 neg_lsr1_neg(s32 v) {
    u32 a = 0u - v;
    a >>= 1;
    return 0u - a;
}

typedef struct {
    u32 r0, r1, r2, r5, r12;
} S119F4Out;

/* register form: the callees (notably scroll_updateObjectDelta_80311B6, and sub_8031122) write through
 * their R0 pointer into the saved {r0-r2,r5} stack frame, so we must use the real
 * guest stack to reproduce the exact memory writes and the final popped values
 * of R0/R1/R2/R5. R12 is intentionally not pushed, matching the original. */
static S119F4Out sub_80311F4_body(void) {
    /* push {lr}; push {r0-r2,r5} */
    SP -= 4;
    ST32(SP, LR);
    SP -= 16;
    ST32(SP,     R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, R2);
    ST32(SP + 12, R5);

    call_8031122();

    call_8031570();
    R3 = 0;
    SET_FLAGS_CMP(R0, 0u);
    if (!ZERO_FLAG()) {
        /* pop {r0-r2,r5}, then push {r0-r2,r5} again (net SP unchanged;
         * the frame sits in the same memory so callee writes through R0
         * land in it, matching the original). */
        R0 = LD32(SP);
        R1 = LD32(SP + 4);
        R2 = LD32(SP + 8);
        R5 = LD32(SP + 12);
        SP += 16;
        SP -= 16;
        ST32(SP,     R0);
        ST32(SP + 4, R1);
        ST32(SP + 8, R2);
        ST32(SP + 12, R5);

        call_80311B6();
        call_8030E14();
        s32 dx = neg_lsr1_neg((s32)R0);
        s32 dy = neg_lsr1_neg((s32)R1);
        call_camera_moveByDelta(dx, dy);
    }

    /* loc_8031234: mov r0,r12 ; mov r1,#3 ; orr r0,r1 ; mov r12,r0
     * (ORR sets NZ from r12|3; POP right after doesn't touch flags). */
    R12 |= 3;

    /* pop {r0-r2,r5,pc} */
    R0 = LD32(SP);
    R1 = LD32(SP + 4);
    R2 = LD32(SP + 8);
    R5 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP += 20;

    return (S119F4Out){ R0, R1, R2, R5, R12 };
}

Next sub_80311F4(void) {
    S119F4Out o = sub_80311F4_body();
    R0 = o.r0;
    R1 = o.r1;
    R2 = o.r2;
    R5 = o.r5;
    R12 = o.r12;
    SET_FLAGS_NZ(o.r12);
    RETURN_TO_CALLER();
}

/* ── camera_initAndActivate_803123E ── */
/* Constants of the camera init. */
enum {
    CAMERA_CENTER_EXTENT = 0x20,       /* scroll extent of a centered view */
    CAMERA_ACTIVE_BIT    = 1 << 0,     /* status: camera is active */
    CAMERA_READY_BIT     = 1 << 1,     /* status: camera is ready */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 call_sub_8031122(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return R0;
}

typedef struct { u32 scrollX, scrollY, scratch4, scratch6, scratch7, scratch8, scratch9; } call_camera_computeScrollDelta_8030E8C_result;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_camera_computeScrollDelta_8030E8C_result call_camera_computeScrollDelta_8030E8C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_camera_computeScrollDelta_8030E8C_result){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 moveResult, scratch4, scratch6; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result values of camera_initAndActivate_803123E. The entry values
 * setupArg, entryArg1, entryArg2 and cameraArg are restored from the
 * stack on exit, so they come back as they went in. */
typedef struct {
    u32 setupArg, entryArg1, entryArg2, moveResult, cameraArg, statusWord;
} CameraInitResult;

/* Start the camera with a centered scroll, then flag it active.
 * setupArg and cameraArg seed sub_8031122. The scroll delta is halved and
 * applied to the camera. The active and ready bits are set on the way out. */
static CameraInitResult camera_initAndActivate(u32 setupArg, u32 entryArg1, u32 entryArg2,
                                               u32 cameraArg, u32 statusWord) {
    CameraInitResult out;

    u32 scrollBase = call_sub_8031122(setupArg, cameraArg);

    /* Centered scroll: zero origin, centered extents, step of 1 */
    call_camera_computeScrollDelta_8030E8C_result delta =
        call_camera_computeScrollDelta_8030E8C(scrollBase, 0, CAMERA_CENTER_EXTENT, 0, CAMERA_CENTER_EXTENT, 1);

    u32 deltaX = delta.scrollX >> 1;
    s32 deltaY = (s32)delta.scrollY >> 1;

    call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E moved =
        call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(deltaX, deltaY);

    /* The entry values are restored unchanged on the original's exit */
    out.setupArg = setupArg;
    out.entryArg1 = entryArg1;
    out.entryArg2 = entryArg2;
    out.moveResult = moved.moveResult;
    out.cameraArg = cameraArg;
    out.statusWord = statusWord | CAMERA_ACTIVE_BIT | CAMERA_READY_BIT;
    return out;
}

/* camera_initAndActivate_803123E(r0, r5, r12) -> r0 r1 r2 r3 r5 r12 */
Next camera_initAndActivate_803123E(void) {
    CameraInitResult result = camera_initAndActivate(R0, R1, R2, R5, R12);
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
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return R0;
}

typedef struct { u32 delta_x, delta_y, aux_a, aux_b, aux_c, aux_d, aux_e; } call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result;
/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result call_battle_runTextboxUpdateAndSetStateBit1_8030F04(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 pos_a, pos_b, pos_c; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264 call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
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

static CinematicCameraResult advance_cinematic_camera_by_textbox(u32 char_count, u32 saved_arg1,
                                                                 u32 saved_arg2, u32 camera_context,
                                                                 u32 status_word) {
    CinematicCameraResult out;

    /* Textbox progress feeds the update; the first call's result is the textbox position. */
    u32 textbox_progress = call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(char_count, camera_context);
    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04(textbox_progress, 0, TEXTBOX_WINDOW_SPAN, 0, TEXTBOX_WINDOW_SPAN, 1);

    /* Halve the horizontal delta, keeping the sign of the negated value. */
    u32 dx = 0u - textbox.delta_x;
    dx = dx >> 1;
    dx = 0u - dx;

    /* Halve the vertical delta. */
    u32 dy = textbox.delta_y >> 1;

    call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264 camera =
        call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(dx, dy);

    /* Inputs come back unchanged; the camera's first position word is the output; set the status bits. */
    out.char_count = char_count;
    out.saved_arg1 = saved_arg1;
    out.saved_arg2 = saved_arg2;
    out.camera_pos_a = camera.pos_a;
    out.camera_context = camera_context;
    out.status_word = status_word | CINEMATIC_STATUS_BITS;
    return out;
}

/* battle_advanceCinematicCameraByTextboxCharCount_8031264 (r0 r5 r12 lr -> r0 r1 r2 r3 r5 r12) */
Next battle_advanceCinematicCameraByTextboxCharCount_8031264(void) {
    CinematicCameraResult res = advance_cinematic_camera_by_textbox(R0, R1, R2, R5, R12);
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
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 *call_sub_8031122_sub_803128E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return G(u32, R0);
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC(u32 *point, u32 y2, u32 y1, u32 x1, u32 x2) {
    return math_point_left_of_line(point, y2, y1, x1, x2).leftOfLine;
}

/* register form: generated wrapper: scroll_updateObjectDelta_80311B6 has no typed C interface yet */
static inline u32 call_sub_80311B6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(scroll_updateObjectDelta_80311B6);
    return R0;
}

typedef struct { u32 r0, r1, r4, r6, r7, r8, r9; } call_battle_scrollHitTestLineVsWedge_8030F7C_result;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result call_battle_scrollHitTestLineVsWedge_8030F7C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_camera_moveByDelta_80310B0_result_sub_803128E;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_803128E call_camera_moveByDelta_80310B0_sub_803128E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_803128E){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* camera_panOnScrollLineTest_803128E: 0803128E-080312D0 THUMB, bn6f asm03_0.s:25060
 * Probes a point against a scroll line. If the point lies to the left of that line,
 * it runs the line-vs-wedge hit test and nudges the camera by half the hit result.
 * Either way, bit 0 and bit 1 of r12 are set on return.
 * r0, r1, r2 and r5 are returned unchanged (the original restores them from the stack).
 */

typedef struct {
    u32 r0, r1, r2, r3, r5, r12;
} ScrollCheckRegs;

static ScrollCheckRegs scroll_check_and_nudge_camera(u32 in_r0, u32 in_r1, u32 in_r2,
                                                     u32 in_r5, u32 in_r12) {
    ScrollCheckRegs out;
    u32 left_test;
    call_battle_scrollHitTestLineVsWedge_8030F7C_result hit;
    call_camera_moveByDelta_80310B0_result_sub_803128E cam;
    u32 *probe_result;
    u32 hit_seed;

    /* Probe a point, then test it against the scroll line (span 0x20, slot 0). */
    probe_result = call_sub_8031122_sub_803128E(in_r0, in_r5);
    left_test = call_math_pointLeftOfLineTest_80315DC(probe_result, 0, 0x20, 0x20, 0);

    out.r3 = 0;
    if (left_test != 0) {
        /* Point is left of the line: run the wedge hit test, then nudge the camera. */
        hit_seed = call_sub_80311B6(in_r0, in_r5);
        hit = call_battle_scrollHitTestLineVsWedge_8030F7C(hit_seed, 0, 0x20, 0x20, 0, 1);
        cam = call_camera_moveByDelta_80310B0_sub_803128E(hit.r0 >> 1, hit.r1 >> 1);
        out.r3 = cam.r3;
    }

    /* Registers the original restores on return, plus the flag bits OR'd into r12. */
    out.r0 = in_r0;
    out.r1 = in_r1;
    out.r2 = in_r2;
    out.r5 = in_r5;
    out.r12 = in_r12 | 3;
    return out;
}

/* Thin adapter: r0 r1 r2 r5 r12 in; r0 r1 r2 r3 r5 r12 out. */
Next camera_panOnScrollLineTest_803128E(void) {
    ScrollCheckRegs out = scroll_check_and_nudge_camera(R0, R1, R2, R5, R12);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.r5;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── sub_80312D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: scroll_updateObjectDelta_80311B6 has no typed C interface yet */
static inline u32 call_sub_80311B6_sub_80312D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(scroll_updateObjectDelta_80311B6);
    return R0;
}

typedef struct { u32 hit_x, hit_y, scratch_a, scratch_b, scratch_c, scratch_d, scratch_e; } call_sub_8030E14_result_sub_80312D0;
/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_sub_8030E14_result_sub_80312D0 call_sub_8030E14_sub_80312D0(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_sub_8030E14_result_sub_80312D0){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 camera_pos, scratch_a, scratch_b; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_sub_80312D0;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_80312D0 call_camera_moveByDelta_80310B0_sub_80312D0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_80312D0){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Halve a signed camera offset the way the original does: negate, shift right
 * logically by one, negate again. */
static u32 halve_camera_offset(u32 offset) {
    return 0u - ((0u - offset) >> 1);
}

/* Fixed probe distance below the target (the original's 32-pixel y offset),
 * and the low two state bits that the nudge sets. */
enum {
    PROBE_OFFSET_PIXELS = 0x20,
    NUDGE_STATE_BITS = 0x3,
};

/* Values produced by the nudge: the moved camera position and the updated state word. */
typedef struct {
    u32 moved_pos;
    u32 state_word;
} CameraNudgeResult;

/* Look up the camera target, measure it against a fixed probe offset,
 * halve the offset, and nudge the camera by that amount. */
static CameraNudgeResult camera_nudge(u32 lookup_key, u32 scroll_object, u32 state_word) {
    u32 target = call_sub_80311B6_sub_80312D0(lookup_key, scroll_object);

    /* Fixed probe: no x offset, y offset PROBE_OFFSET_PIXELS, zero x/y start, step mode 1 */
    call_sub_8030E14_result_sub_80312D0 probe = call_sub_8030E14_sub_80312D0(
        target, 0, PROBE_OFFSET_PIXELS, 0, 0u - PROBE_OFFSET_PIXELS, 1);

    u32 dx = halve_camera_offset(probe.hit_x);
    u32 dy = halve_camera_offset(probe.hit_y);

    call_camera_moveByDelta_80310B0_result_sub_80312D0 moved = call_camera_moveByDelta_80310B0_sub_80312D0(dx, dy);

    CameraNudgeResult out;
    out.moved_pos = moved.camera_pos;
    out.state_word = state_word | NUDGE_STATE_BITS;
    return out;
}

/* sub_80312D0: thin adapter. */
Next sub_80312D0(void) {
    /* register form: the wrappers overwrite LR and the argument registers, so the
     * caller's return address and the preserved registers are saved here and restored before returning */
    u32 return_addr = LR;
    u32 kept_arg0 = R0, kept_arg1 = R1, kept_arg2 = R2, kept_arg5 = R5;

    CameraNudgeResult out = camera_nudge(R0, R5, R12);
    R0 = kept_arg0, R1 = kept_arg1, R2 = kept_arg2, R5 = kept_arg5;
    R3 = out.moved_pos, R12 = out.state_word;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sub_8031302 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 call_sub_8031122_sub_8031302(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return R0;
}

typedef struct { u32 r0, r1, r4, r6, r7, r8, r9; } call_camera_computeScrollDelta_8030E8C_result_sub_8031302;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_camera_computeScrollDelta_8030E8C_result_sub_8031302 call_camera_computeScrollDelta_8030E8C_sub_8031302(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_camera_computeScrollDelta_8030E8C_result_sub_8031302){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_camera_moveByDelta_80310B0_result_sub_8031302;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_8031302 call_camera_moveByDelta_80310B0_sub_8031302(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_8031302){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Camera follow step: probe the scroll position, compute the scroll delta for a fixed
 * setup (offset (0, -0x20), scale 0, mode 1), and move the camera by half of it, with
 * the Y component negated before and after the halving (the original neg/lsr/neg).
 * Returns the new r12 with bits 0-1 set. r3, r8 and r9 are left by the callees. */
static u32 camera_follow_scroll_step(u32 r0_in, u32 r5_in, u32 r12_in) {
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

/* sub_8031302: the original pops r0-r2 and r5 back to their entry values, so the adapter
 * saves them at entry and writes them back before returning. */
Next sub_8031302(void) {
    u32 in_r0 = R0, in_r1 = R1, in_r2 = R2, in_r5 = R5;
    R12 = camera_follow_scroll_step(in_r0, in_r5, R12);
    R0 = in_r0;
    R1 = in_r1;
    R2 = in_r2;
    R5 = in_r5;
    RETURN_TO_CALLER();
}

/* ── sub_8031330 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 call_sub_8031122_sub_8031330(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return R0;
}

typedef struct { u32 r0, r1, r4, r6, r7, r8, r9; } call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_sub_8031330;
/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_sub_8031330 call_battle_runTextboxUpdateAndSetStateBit1_8030F04_sub_8031330(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_sub_8031330){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_camera_moveByDelta_80310B0_result_sub_8031330;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_8031330 call_camera_moveByDelta_80310B0_sub_8031330(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_8031330){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Scroll step, then the text box update (x = 0, y = 0x20, width = 0x20, height = 0x40, mode = 1),
 * then a camera nudge by half the text box values with the x delta negated.
 * Returns r12 with bits 0-1 set. The caller's r0, r1, r2 and r5 are restored by the adapter. */
static u32 run_textbox_and_camera_step(u32 entryR0, u32 entryR5, u32 entryR12) {
    u32 scroll = call_sub_8031122_sub_8031330(entryR0, entryR5);

    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_sub_8031330 textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04_sub_8031330(scroll, 0, 0x20, 0x20, 0x40, 1);

    u32 deltaX = 0u - ((0u - textbox.r0) >> 1);
    u32 deltaY = textbox.r1 >> 1;
    call_camera_moveByDelta_80310B0_sub_8031330(deltaX, deltaY);

    return entryR12 | 3;
}

/* sub_8031330: thin adapter. */
Next sub_8031330(void) {
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5;
    R12 = run_textbox_and_camera_step(r0, r5, R12);
    R0 = r0; R1 = r1; R2 = r2; R5 = r5;
    RETURN_TO_CALLER();
}

/* ── camera_recenterAndSetCtrlBits_803135E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: scroll_updateObjectDelta_80311B6 has no typed C interface yet */
static inline u32 call_scroll_updateObjectDelta_80311B6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(scroll_updateObjectDelta_80311B6);
    return R0;
}

typedef struct { u32 r0, r1, r4, r6, r7, r8, r9; } call_battle_scrollHitTestLineVsWedge_8030F7C_result_camera_recenterAndSetCtrlBits_803135E;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result_camera_recenterAndSetCtrlBits_803135E call_battle_scrollHitTestLineVsWedge_8030F7C_camera_recenterAndSetCtrlBits_803135E(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result_camera_recenterAndSetCtrlBits_803135E){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_camera_moveByDelta_80310B0_result_camera_recenterAndSetCtrlBits_803135E;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_camera_recenterAndSetCtrlBits_803135E call_camera_moveByDelta_80310B0_camera_recenterAndSetCtrlBits_803135E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_camera_recenterAndSetCtrlBits_803135E){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Box handed to the scroll wedge hit test, and the bits set in the control word afterwards. */
enum {
    RECENTER_BOX_X      = 0,
    RECENTER_BOX_WIDTH  = 0x40,
    RECENTER_BOX_Y      = 0x20,
    RECENTER_BOX_HEIGHT = 0x20,
    RECENTER_LAYER      = 1,
    RECENTER_CTRL_BITS  = 3
};

/* Recenter the camera: update the object's scroll delta, run it through the wedge
 * hit test, move the camera by half of the result, and return the control word
 * with its two low bits set. */
static u32 recenter_camera_and_set_ctrl_bits(u32 delta_arg, u32 object, u32 ctrl) {
    u32 delta = call_scroll_updateObjectDelta_80311B6(delta_arg, object);

    call_battle_scrollHitTestLineVsWedge_8030F7C_result_camera_recenterAndSetCtrlBits_803135E hit =
        call_battle_scrollHitTestLineVsWedge_8030F7C_camera_recenterAndSetCtrlBits_803135E(delta,
                                                     RECENTER_BOX_X,
                                                     RECENTER_BOX_Y,
                                                     RECENTER_BOX_WIDTH,
                                                     RECENTER_BOX_HEIGHT,
                                                     RECENTER_LAYER);

    call_camera_moveByDelta_80310B0_camera_recenterAndSetCtrlBits_803135E(hit.r0 >> 1, hit.r1 >> 1);

    return ctrl | RECENTER_CTRL_BITS;
}

/* camera_recenterAndSetCtrlBits_803135E(r0, r5, r12) -> r12; r0, r1, r2, r5 are kept */
Next camera_recenterAndSetCtrlBits_803135E(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2, saved_r5 = R5;
    R12 = recenter_camera_and_set_ctrl_bits(saved_r0, saved_r5, R12);
    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyFullscreenShakeAndCameraBump_8031388 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_battleObject_applyShakeOffsetAndProject_8031136(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct {
    u32 offsetX, offsetY, segmentLength, segmentX, segmentY, projection;
} call_battleObject_segmentHitTestOffset_8030E14_result;

/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_battleObject_segmentHitTestOffset_8030E14_result call_battleObject_segmentHitTestOffset_8030E14(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_battleObject_segmentHitTestOffset_8030E14_result){ R0, R4, R6, R7, R8, R9 };
}

typedef struct {
    u32 cameraPosition, scrollX, scrollY;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388;

/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388 call_camera_moveByDelta_80310B0_battleObject_applyFullscreenShakeAndCameraBump_8031388(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FULLSCREEN_SHAKE_TEST_EXTENT = 0x20,
    CAMERA_SHAKE_UPDATED = 1
};

/* Project the shaken object and apply the horizontal camera bump for this frame. */
static u32 apply_fullscreen_shake_and_camera_bump(u32 shakeOffset, u32 object, u32 shakeFlags) {
    u32 projected = call_battleObject_applyShakeOffsetAndProject_8031136(shakeOffset, object);

    /* Use the crossing offset from the full-screen segment test. */
    u32 cameraDeltaX = call_battleObject_segmentHitTestOffset_8030E14(
        projected, -1, -1, FULLSCREEN_SHAKE_TEST_EXTENT, 0, 1
    ).offsetX;

    call_camera_moveByDelta_80310B0_battleObject_applyFullscreenShakeAndCameraBump_8031388(
        cameraDeltaX, 0
    );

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
/* Window size in pixels used for the message window's scroll (the 0x20 window). */
enum { MESSAGE_WINDOW_SIZE = 0x20 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_battle_scrollAccumulateStep_8031176_battle_setupMessageWindow_80313B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct { u32 delta_x, delta_y, scratch_a, scratch_b, scratch_c, scratch_d; } call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0 call_camera_computeScrollDelta_8030E8C_battle_setupMessageWindow_80313B0(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 result_a, result_b, result_c; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_battle_setupMessageWindow_80313B0;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_setupMessageWindow_80313B0 call_camera_moveByDelta_80310B0_battle_setupMessageWindow_80313B0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_setupMessageWindow_80313B0){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Values the message window setup leaves for the caller. */
typedef struct {
    u32 object, preserved_a, preserved_b, scroll_accum, request_flags;
} MessageWindowOutputs;

/* Start the message window's camera scroll: accumulate a scroll step for the object,
 * compute the scroll delta for a message-sized window at speed 1, move the camera by
 * that delta, and set bit 0 of the request flags. The arguments the original restores
 * (object, preserved_a, preserved_b, scroll_accum) are returned unchanged. */
static MessageWindowOutputs battle_setupMessageWindow(u32 object, u32 preserved_a, u32 preserved_b,
                                                      u32 scroll_accum, u32 request_flags) {
    MessageWindowOutputs out;

    u32 scroll_step = call_battle_scrollAccumulateStep_8031176_battle_setupMessageWindow_80313B0(object, scroll_accum);
    call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0 delta =
        call_camera_computeScrollDelta_8030E8C_battle_setupMessageWindow_80313B0(scroll_step, MESSAGE_WINDOW_SIZE, MESSAGE_WINDOW_SIZE, 0, MESSAGE_WINDOW_SIZE, 1);
    call_camera_moveByDelta_80310B0_battle_setupMessageWindow_80313B0(delta.delta_x, 0);

    /* The original restores these from the stack, so they return unchanged. */
    out.object = object;
    out.preserved_a = preserved_a;
    out.preserved_b = preserved_b;
    out.scroll_accum = scroll_accum;
    out.request_flags = request_flags | 1;
    return out;
}

Next battle_setupMessageWindow_80313B0(void) {
    MessageWindowOutputs out = battle_setupMessageWindow(R0, R1, R2, R5, R12);
    R0 = out.object;
    R1 = out.preserved_a;
    R2 = out.preserved_b;
    R5 = out.scroll_accum;
    R12 = out.request_flags;  /* R3 is left as camera_moveByDelta leaves it; flags are clobbered */
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_80313D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_battleObject_applyShakeOffsetAndProject_8031136_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct {
    u32 cameraDelta, updateWork, updateMode, scrollWork, horizontalOffset, verticalOffset;
} call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4;

/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4 call_battle_runTextboxUpdateAndSetStateBit1_8030F04_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4){ R1, R4, R6, R7, R8, R9 };
}

typedef struct {
    u32 cameraPosition, scrollOffset, scaledDelta;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4;

/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4 call_camera_moveByDelta_80310B0_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BATTLE_TEXTBOX_UPDATE_SIZE = 0x20,
    BATTLE_STATE_TEXTBOX_UPDATED = 1 << 1
};

static const u32 BATTLE_TEXTBOX_FILL_VALUE = 0xFFFFFFFFu;

/* Apply the object's shake offset, update the textbox and run the camera
 * redraw pass before marking the textbox update complete. */
static u32 battle_runTextboxUpdateAndSetStateBit1(u32 projectionInput, u32 object, u32 stateFlags) {
    u32 projectedPosition =
        call_battleObject_applyShakeOffsetAndProject_8031136_battle_runTextboxUpdateAndSetStateBit1_80313D4(
            projectionInput, object);

    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4 textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04_battle_runTextboxUpdateAndSetStateBit1_80313D4(
            projectedPosition, BATTLE_TEXTBOX_UPDATE_SIZE, 0,
            BATTLE_TEXTBOX_FILL_VALUE, BATTLE_TEXTBOX_FILL_VALUE, 1);

    call_camera_moveByDelta_80310B0_battle_runTextboxUpdateAndSetStateBit1_80313D4(
        0, textbox.cameraDelta);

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_battle_scrollAccumulateStep_8031176(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct {
    u32 wedgeOffset, lineA, lineB, wedgeA, wedgeB, wedgeC;
} call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollTickStepOrStop_80313FC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC){ R1, R4, R6, R7, R8, R9 };
}

typedef struct {
    u32 cameraX, cameraY, cameraZ;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC call_camera_moveByDelta_80310B0_battle_scrollTickStepOrStop_80313FC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    /* extent passed to the wedge hit test (three equal extent arguments) */
    WEDGE_HIT_EXTENT = 0x20,
    /* bit 1 of the status flags: the scroll has arrived at its target */
    SCROLL_ARRIVED_FLAG = 2,
};

/* battle_scrollTickStepOrStop_80313FC (080313FC): advance the scroll step, hit-test
 * the scroll wedge, nudge the camera, and set the arrived flag in the status flags.
 * The original restores its input arguments from the stack, so those come back unchanged. */
typedef struct {
    u32 scrollInput, callerArg1, callerArg2, cameraX, scrollObject, statusFlags;
} battle_scrollTickResult;

static battle_scrollTickResult battle_scrollTickStepOrStop(u32 scrollInput, u32 callerArg1, u32 callerArg2,
                                                           u32 scrollObject, u32 statusFlags) {
    battle_scrollTickResult out;

    /* Advance the scroll and test the new position against the wedge */
    u32 scrollDelta = call_battle_scrollAccumulateStep_8031176(scrollInput, scrollObject);
    call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC wedgeHit =
        call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollTickStepOrStop_80313FC(scrollDelta, 0, WEDGE_HIT_EXTENT, WEDGE_HIT_EXTENT, WEDGE_HIT_EXTENT, 1);

    /* Move the camera by zero along the hit-test result */
    call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC cameraMove =
        call_camera_moveByDelta_80310B0_battle_scrollTickStepOrStop_80313FC(0, wedgeHit.wedgeOffset);

    out.scrollInput = scrollInput;                 /* restored unchanged */
    out.callerArg1 = callerArg1;                   /* restored unchanged */
    out.callerArg2 = callerArg2;                   /* restored unchanged */
    out.cameraX = cameraMove.cameraX;              /* left behind by the camera call */
    out.scrollObject = scrollObject;               /* restored unchanged */
    out.statusFlags = statusFlags | SCROLL_ARRIVED_FLAG;
    return out;
}

Next battle_scrollTickStepOrStop_80313FC(void) {
    battle_scrollTickResult res = battle_scrollTickStepOrStop(R0, R1, R2, R5, R12);
    R0 = res.scrollInput;
    R1 = res.callerArg1;
    R2 = res.callerArg2;
    R3 = res.cameraX;
    R5 = res.scrollObject;
    R12 = res.statusFlags;
    RETURN_TO_CALLER();
}

/* ── camera_edgeScrollTwoPass_8031420 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_sub_8031136(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct { u32 r0, r4, r6, r7, r8, r9; } call_sub_8030E14_result;
/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_sub_8030E14_result call_sub_8030E14(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_sub_8030E14_result){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool v; } call_camera_moveByDelta_80310B0_result;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result call_camera_moveByDelta_80310B0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result){ R3, R4, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r4, r6, r7, r8, r9; } call_sub_8030F04_result;
/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_sub_8030F04_result call_sub_8030F04(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_sub_8030F04_result){ R1, R4, R6, R7, R8, R9 };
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

static EdgeScrollResult camera_edge_scroll(u32 r0, u32 r1, u32 r2, u32 r5, u32 r12)
{
    EdgeScrollResult out;

    /* Pass 1: re-anchor, then request a scroll with extents
     * (x = -1, y = -1, width 0x20, height 0, layer 0) and apply it. */
    u32 anchor = call_sub_8031136(r0, r5);
    call_sub_8030E14_result delta0 =
        call_sub_8030E14(anchor, -1, -1, 0x20, 0, 0);
    call_camera_moveByDelta_80310B0_result move0 =
        call_camera_moveByDelta_80310B0(delta0.r0, 0);

    r12 |= move0.r3;

    out.r0 = r0;
    out.r1 = r1;
    out.r2 = r2;
    out.r5 = r5;
    out.r3 = move0.r3;
    out.r12 = r12;

    /* Status 1 after the first move: the scroll is complete, stop here. */
    if (move0.r3 == 1)
        return out;

    /* Pass 2: re-anchor again, then request the opposite scroll
     * (x = 0x20, y = 0, width -1, height -1, layer 0) and apply it. */
    anchor = call_sub_8031136(r0, r5);
    call_sub_8030F04_result delta1 =
        call_sub_8030F04(anchor, 0x20, 0, -1, -1, 0);
    call_camera_moveByDelta_80310B0_result move1 =
        call_camera_moveByDelta_80310B0(0, delta1.r1);

    out.r3 = move1.r3;
    out.r12 = r12 | (move1.r3 << 1);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_sub_8031176(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct { u32 r0, r4, r6, r7, r8, r9; } call_sub_8030E8C_result;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_sub_8030E8C_result call_sub_8030E8C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_sub_8030E8C_result){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool v; } call_camera_moveByDelta_80310B0_result_sub_8031478;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_8031478 call_camera_moveByDelta_80310B0_sub_8031478(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_8031478){ R3, R4, R6, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_sub_8031136_sub_8031478(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct { u32 r1, r4, r6, r7, r8, r9; } call_sub_8030F04_result_sub_8031478;
/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_sub_8030F04_result_sub_8031478 call_sub_8030F04_sub_8031478(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_sub_8030F04_result_sub_8031478){ R1, R4, R6, R7, R8, R9 };
}

/* Two-pass camera scroll used during battle transitions.
 * Pass 1 nudges the camera horizontally; pass 2 (only if horizontal delta != 1)
 * nudges vertically. r12 accumulates a bitmask of both deltas. */

typedef struct { u32 r3; u32 r12; } cam_scroll_result_t;

static cam_scroll_result_t two_pass_cam_scroll(u32 r0, u32 r5, u32 r12_in) {
    /* Pass 1: adjust battle objects, then nudge camera horizontally (dy = 0). */
    u32 r0a = call_sub_8031176(r0, r5);
    call_sub_8030E8C_result e8c = call_sub_8030E8C(r0a, 0x20, 0x20, 0, 0x20, 0);
    call_camera_moveByDelta_80310B0_result_sub_8031478 cam1 =
        call_camera_moveByDelta_80310B0_sub_8031478(e8c.r0, 0);

    /* Fold horizontal delta (shift 0) into the accumulated mask. */
    u32 r12 = r12_in | cam1.r3;

    /* If the camera shifted by exactly one unit horizontally, skip vertical pass. */
    if (cam1.r3 == 1)
        return (cam_scroll_result_t){ .r3 = cam1.r3, .r12 = r12 };

    /* Pass 2: adjust objects in reverse, then nudge camera vertically (dx = 0). */
    u32 r0b = call_sub_8031136_sub_8031478(r0, r5);
    call_sub_8030F04_result_sub_8031478 f04 =
        call_sub_8030F04_sub_8031478(r0b, 0x20, 0, 0 - 1, 0 - 1, 0);
    call_camera_moveByDelta_80310B0_result_sub_8031478 cam2 =
        call_camera_moveByDelta_80310B0_sub_8031478(0, f04.r1);

    /* Fold vertical delta (shift 1) into the mask. */
    r12 |= (cam2.r3 << 1);

    return (cam_scroll_result_t){ .r3 = cam2.r3, .r12 = r12 };
}

/* battle_camScrollTwoPass_8031478(r0, r5, r12) -> r0 r1 r2 r3 r5 r12
 * r0, r1, r2, r5 are preserved (saved/restored via stack in the original).
 * r3, r12 are computed by the two-pass scroll. */
Next battle_camScrollTwoPass_8031478(void) {
    /* register form: preserve r0-r2,r5 across wrapper calls that clobber them */
    u32 s0 = R0, s1 = R1, s2 = R2, s5 = R5;
    cam_scroll_result_t res = two_pass_cam_scroll(s0, s5, R12);
    R0 = s0, R1 = s1, R2 = s2, R5 = s5, R3 = res.r3, R12 = res.r12;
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

typedef struct { u32 r0, r4, r6, r7, r8, r9; } call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC;
/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC call_battleObject_segmentHitTestOffset_8030E14_battle_scrollStep_80314CC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool v; } call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC call_camera_moveByDelta_80310B0_battle_scrollStep_80314CC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC){ R3, R4, R6, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_battle_scrollAccumulateStep_8031176_battle_scrollStep_80314CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct { u32 r1, r4, r6, r7, r8, r9; } call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollStep_80314CC;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollStep_80314CC call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollStep_80314CC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollStep_80314CC){ R1, R4, R6, R7, R8, R9 };
}

/* battle_scrollStep_80314CC (0x080314CC), with its shared tail entered at loc_803150E.
 *
 * The original pushes r0, r1, r2 and r5 at entry and pops them before returning, so the
 * adapter writes the entry values back. The shared tail at loc_803150E pops the frame itself.
 *
 * Flags: the typed code returns compare operands for C and V, and the value N and Z follow.
 */

/* Operands for SET_FLAGS_CMP(a, b), which give C and V, and the value N and Z follow. */
typedef struct {
    u32 a;
    u32 b;
    u32 nz;
} CmpOperands_battle_scrollStep_80314CC;

/* Compare operands that give C = carry and V = overflow, with N and Z from `result`. */
static CmpOperands_battle_scrollStep_80314CC cmp_operands_for_flags_battle_scrollStep_80314CC(u32 result, bool carry, bool overflow) {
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
    call_camera_moveByDelta_80310B0_result_battle_scrollStep_80314CC cam = call_camera_moveByDelta_80310B0_battle_scrollStep_80314CC(r0, r1);
    CameraOut c;
    c.r3 = cam.r3;
    c.r4 = cam.r4;
    c.r6 = cam.r6;
    c.v = cam.v;
    return c;
}

/* Shared tail, also entered directly at loc_803150E: camera step with r0 = 0 and r1 = the
 * wedge's r1, then scroll_bits |= r3 << 1.
 * Flags: lsl #1 sets C from bit 31 of the camera's r3, orr sets N and Z from the new scroll
 * bits, and V stays as the camera left it. */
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
    CmpOperands_battle_scrollStep_80314CC flags;
} StepResult;

static StepResult battle_scroll_step(u32 entry_r0, u32 entry_r5, u32 scroll_bits) {
    StepResult s;

    /* Shake the object, hit-test its segment, then step the camera. */
    u32 shaken = call_battleObject_applyShakeOffsetAndProject_8031136_battle_scrollStep_80314CC(entry_r0, entry_r5);
    call_battleObject_segmentHitTestOffset_8030E14_result_battle_scrollStep_80314CC seg =
        call_battleObject_segmentHitTestOffset_8030E14_battle_scrollStep_80314CC(shaken, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x20, 0, 0);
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
        s.flags.a = 1;
        s.flags.b = 1;
        s.flags.nz = 0;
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
    s.flags = tail.flags;
    return s;
}

/* battle_scrollStep_80314CC (0x080314CC) */
Next battle_scrollStep_80314CC(void) {
    /* The original pops r0, r1, r2 and r5 back to their entry values before returning. */
    u32 entry_r0 = R0, entry_r1 = R1, entry_r2 = R2, entry_r5 = R5;
    StepResult s = battle_scroll_step(R0, R5, R12);
    R3 = s.r3, R4 = s.r4, R6 = s.r6, R7 = s.r7, R8 = s.r8, R9 = s.r9, R12 = s.scroll_bits;
    R0 = entry_r0, R1 = entry_r1, R2 = entry_r2, R5 = entry_r5;
    SET_FLAGS_CMP(s.flags.a, s.flags.b);
    SET_FLAGS_NZ(s.flags.nz);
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
/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_battle_scrollAccumulateStep_8031176_battle_scrollAdvanceByPanelStep_8031520(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct { u32 r0, r4, r6, r7, r8, r9; } call_camera_computeScrollDelta_8030E8C_result_battle_scrollAdvanceByPanelStep_8031520;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_camera_computeScrollDelta_8030E8C_result_battle_scrollAdvanceByPanelStep_8031520 call_camera_computeScrollDelta_8030E8C_battle_scrollAdvanceByPanelStep_8031520(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_camera_computeScrollDelta_8030E8C_result_battle_scrollAdvanceByPanelStep_8031520){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool v; } call_camera_moveByDelta_80310B0_result_battle_scrollAdvanceByPanelStep_8031520;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_scrollAdvanceByPanelStep_8031520 call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_scrollAdvanceByPanelStep_8031520){ R3, R4, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r4, r6, r7, r8, r9; } call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollAdvanceByPanelStep_8031520;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollAdvanceByPanelStep_8031520 call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollAdvanceByPanelStep_8031520(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollAdvanceByPanelStep_8031520){ R1, R4, R6, R7, R8, R9 };
}

/* Registers the caller reads back after the panel-step scroll. */
typedef struct {
    u32 r0, r1, r2, r3, r5, r12;
} ScrollStepResult;

#define PANEL_STEP_PX 0x20   /* one battle panel is 32 px */

/* Advance the camera by one panel step. The original saves r0-r2,r5 and restores them
 * on every path, so they come back unchanged. r3 is the last camera move's flag, and
 * r12 accumulates the move flags. */
static ScrollStepResult advance_scroll_by_panel_step(u32 r0, u32 r1, u32 r2, u32 r5, u32 r12) {
    ScrollStepResult res;
    u32 r3;
    u32 step;
    call_camera_computeScrollDelta_8030E8C_result_battle_scrollAdvanceByPanelStep_8031520 delta;
    call_camera_moveByDelta_80310B0_result_battle_scrollAdvanceByPanelStep_8031520 move;
    call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollAdvanceByPanelStep_8031520 hit;

    /* First move: scroll by the accumulated step. */
    step = call_battle_scrollAccumulateStep_8031176_battle_scrollAdvanceByPanelStep_8031520(r0, r5);
    delta = call_camera_computeScrollDelta_8030E8C_battle_scrollAdvanceByPanelStep_8031520(step, PANEL_STEP_PX, PANEL_STEP_PX, 0,
                                                   PANEL_STEP_PX, 0);
    move = call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(delta.r0, 0);
    r3 = move.r3;
    r12 |= r3;

    /* Unless the first move set the flag r3 == 1, also move by the wedge hit-test offset. */
    if (r3 != 1) {
        step = call_battle_scrollAccumulateStep_8031176_battle_scrollAdvanceByPanelStep_8031520(r0, r5);
        hit = call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollAdvanceByPanelStep_8031520(step, 0, PANEL_STEP_PX,
                                                           PANEL_STEP_PX, PANEL_STEP_PX, 0);
        move = call_camera_moveByDelta_80310B0_battle_scrollAdvanceByPanelStep_8031520(0, hit.r1);
        r3 = move.r3;
        r12 |= r3 << 1;
    }

    res.r0 = r0;
    res.r1 = r1;
    res.r2 = r2;
    res.r3 = r3;
    res.r5 = r5;
    res.r12 = r12;
    return res;
}

/* battle_scrollAdvanceByPanelStep_8031520(r0, r5, r12) -> r0 r1 r2 r3 r5 r12 */
Next battle_scrollAdvanceByPanelStep_8031520(void) {
    ScrollStepResult res = advance_scroll_by_panel_step(R0, R1, R2, R5, R12);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_isHitByPanelRectangle_8031570 ── */
/* Panel-rectangle hit test (bn6f 0x08031570). The object's two stored extents are
 * scaled by the rectangle's width and height and offset by the cross term. The
 * object counts as hit when the total is negative. */

typedef struct {
    u32 hit;        /* r0: 1 if the object is hit, else 0 */
    u32 cross;      /* r2: yb*xa - ya*xb */
    u32 edgeSum;    /* r3: edgeA + edgeB */
    u32 edgeB;      /* r4: stored extent B times dy */
    u32 total;      /* r5: cross + edgeSum */
    u32 dx;         /* r6: xb - xa */
    u32 dy;         /* r7: ya - yb */
} PanelHitRegs;

/* Sign test: a negative total means the object overlaps the rectangle. */
static u32 panel_hit_verdict(u32 total) {
    return (s32)total < 0 ? 1 : 0;
}

/* Fall-through of the sign test (mov r0, #1): the object is hit. */
static u32 panel_hit_result(void) {
    return 1;
}

/* Shared tail, entered at loc_8031584: edgeA = r3, edgeB = r4, cross = r5. */
static PanelHitRegs panel_hit_tail(u32 edgeA, u32 edgeB, u32 cross) {
    PanelHitRegs out = {0};
    out.edgeB = edgeB;
    out.edgeSum = edgeA + edgeB;
    out.total = cross + out.edgeSum;
    out.hit = panel_hit_verdict(out.total);
    return out;
}

/* Head of battleObject_isHitByPanelRectangle_8031570: r0 = object, r2 = ya,
 * r3 = yb, r4 = xa, r5 = xb. Computes the rectangle deltas and cross term,
 * then the shared tail does the rest. */
PanelHitRegs battleObject_panelHitHead(Rec_battleObject_panelHitHead_obj *obj, u32 ya, u32 yb, u32 xa, u32 xb) {
    u32 dx = xb - xa;
    u32 dy = ya - yb;
    u32 cross = yb * xa - ya * xb;
    u32 edgeA = obj->unk_00 * dx;
    u32 edgeB = obj->unk_04 * dy;
    PanelHitRegs out = panel_hit_tail(edgeA, edgeB, cross);
    out.cross = cross;
    out.dx = dx;
    out.dy = dy;
    return out;
}

/* Entry at battleObject_isHitByPanelRectangle_8031570 */
Next battleObject_isHitByPanelRectangle_8031570(void) {
    PanelHitRegs out = battleObject_panelHitHead(G(Rec_battleObject_panelHitHead_obj, R0), R2, R3, R4, R5);
    R0 = out.hit, R2 = out.cross, R3 = out.edgeSum, R4 = out.edgeB, R5 = out.total, R6 = out.dx, R7 = out.dy;
    SET_FLAGS_CMP(out.total, 0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Entry at loc_8031584: r3 = edgeA, r4 = edgeB, r5 = cross */
Next loc_8031584(void) {
    PanelHitRegs out = panel_hit_tail(R3, R4, R5);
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

/* Entry at loc_803158C: unconditional hit; C and V pass through from the caller */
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
struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q,
                                            u32 line_r, u32 line_s) {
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

/* math_pointCrossHalfPlaneTest_8031594(r0 = point, r2, r3, r4, r5) -> r0, r2, r3, r4, r6, r7 */
Next math_pointCrossHalfPlaneTest_8031594(void) {
    struct HalfPlaneTest t = half_plane_test(G(u32, R0), R2, R3, R4, R5);
    R0 = t.inside;
    R2 = t.cross;
    R3 = t.dot;
    R4 = t.y_term;
    R6 = t.span_s_r;
    R7 = t.span_p_q;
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
    if ((s32)r5 > 0)
        out.r0 = 1;
    else
        out.r0 = 0;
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

/* sub_80315B8(r0 = cursor, r2, r3, r4, r5) -> r0 (flags N, Z, C, V) */
Next textbox_computeCursorBlinkAdvance_80315B8(void) {
    CursorBlinkRegs out = cursor_blink_setup(G(Rec_cursor_blink_setup_cursor, R0), R2, R3, R4, R5);
    R0 = out.r0, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    SET_FLAGS_CMP(out.r5, 0);
    SET_FLAGS_NZ(out.r0);
    RETURN_TO_CALLER();
}

/* Entry at loc_80315CC: r2..r7 as the caller left them (r3/r4 already products). */
Next loc_80315CC(void) {
    CursorBlinkRegs out = cursor_blink_advance_tail(R2, R3, R4, R5, R6, R7);
    R0 = out.r0, R2 = out.r2, R3 = out.r3, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    SET_FLAGS_CMP(out.r5, 0);
    SET_FLAGS_NZ(out.r0);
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

/* math_pointLeftOfLineTest_80315DC(r0 = point ptr, r2 = y2, r3 = y1, r4 = x1, r5 = x2)
 *   -> r0 = left flag, r2 = cross, r3 = dot term, r4 = py*dy, r6 = dx, r7 = dy */
Next math_pointLeftOfLineTest_80315DC(void) {
    PointLineTest t = math_point_left_of_line(G(u32, R0), R2, R3, R4, R5);
    R0 = t.leftOfLine;
    R2 = t.cross;
    R3 = t.dotTerm;
    R4 = t.pyDy;
    R6 = t.dx;
    R7 = t.dy;
    RETURN_TO_CALLER();
}

/* ── sub_8031600 ── */
enum {
    TEXT_COMMAND_SIZE = 4,
    TEXT_PRINTER_END_BYTE = 0xFE
};

/* Queue the command operand and mark the text printer idle. */
void text_printer_queue_end_command(const u32 *command, u32 cursor,
                                          u16 *operand, u32 *next_cursor,
                                          u8 *first_marker, u8 *second_marker) {
    u32 entry = *command;

    *operand = entry;
    *next_cursor = cursor + TEXT_COMMAND_SIZE;
    *first_marker = TEXT_PRINTER_END_BYTE;
    *second_marker = TEXT_PRINTER_END_BYTE;
}

Next sub_8031600(void) {
    text_printer_queue_end_command(G(u32, R0), R0,
                                   G(u16, A_word_2011A24),
                                   G(u32, A_dword_2011A20),
                                   G(u8, A_byte_2011A26),
                                   G(u8, A_byte_2011A27));
    RETURN_TO_CALLER();
}

/* ── checkZCoordModifiers_8031612 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612 call_getOWObjectGridCellIndex_80316F8_checkZCoordModifiers_8031612(u32 r0, Rec_dword_2011A20 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    return (call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612){ R1, R3 };
}

typedef struct { u32 r2; Rec_check_z_coord_modifiers_best *r3; } call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612 call_findFirstEntryWithId_8030B1E_checkZCoordModifiers_8031612(u32 r1, Rec_dword_2011A20 *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612){ R2, G(Rec_check_z_coord_modifiers_best, R3) };
}

/* register form: The modifier handlers use the scan registers as arguments
 * and return multiple registers and flags directly to the caller. */
static void call_z_modifier_handler(u32 object, u32 cell, u32 entry,
                                    u32 modifier, u32 lastModifier, u32 type) {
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
static void check_z_coord_modifiers(u32 object) {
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

            if (objectHeight >= height &&
                (best == 0 || (s32)LDS8((u32)(uintptr_t)best) <= height))
                best = lastModifier;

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
}

Next checkZCoordModifiers_8031612(void) {
    check_z_coord_modifiers(R0);
    RETURN_TO_CALLER();
}

/* ── getOWObjectGridCellIndex_80316F8 ── */
#define GRID_TILE_SHIFT 3
#define GRID_TILE_MASK 7

typedef struct {
    u32 cellIndex;
    u32 tileMask; /* the original leaves the tile mask in r3 */
} GridCellResult;

/* Find the grid cell under an overworld object. The grid is centred on the
 * origin, so half its width/height is added to the object's tile position.
 * Stores the cell index and the object's tile-aligned position in `grid`. */
static GridCellResult update_ow_object_grid_cell(u32 object, u32 grid) {
    s32 tileX = LDS16(object + oOWObjectCoords_X) >> GRID_TILE_SHIFT;
    s32 tileY = LDS16(object + oOWObjectCoords_Y) >> GRID_TILE_SHIFT;

    u32 halfHeight = LD8(grid + oUnk_Ex2011a20_Unk_07) >> 1;
    u32 halfWidth = LD8(grid + oUnk_Ex2011a20_Unk_06) >> 1;

    u32 row = (u32)tileY + halfHeight;
    u32 column = (u32)tileX + halfWidth;
    u32 rowStride = halfWidth << 1; /* width with its low bit cleared */
    ST16(grid + oUnk_Ex2011a20_Unk_08, row * rowStride + column);

    /* remember the top-left corner of the object's current tile */
    s32 x = LDS16(object + oOWObjectCoords_X);
    s32 y = LDS16(object + oOWObjectCoords_Y);
    ST32(grid + oUnk_Ex2011a20_Unk_0c, (u32)x & ~(u32)GRID_TILE_MASK);
    ST32(grid + oUnk_Ex2011a20_Unk_10, (u32)y & ~(u32)GRID_TILE_MASK);

    GridCellResult result;
    result.cellIndex = LD16(grid + oUnk_Ex2011a20_Unk_08);
    result.tileMask = GRID_TILE_MASK;
    return result;
}

/* getOWObjectGridCellIndex_80316F8(r0 = overworld object coords, r5 = Ex2011a20 struct)
 *   -> r1 = grid cell index, r3 = tile mask */
Next getOWObjectGridCellIndex_80316F8(void) {
    GridCellResult result = update_ow_object_grid_cell(R0, R5);
    R1 = result.cellIndex;
    R3 = result.tileMask;
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosToTarget_803172E ── */
/* battle_calcRelPosToTarget_803172E: 0803172E-08031760 THUMB, bn6f asm03_0.s:25764
 * Writes the source object's position relative to the target, doubled, into the
 * block at A_dword_200F3E0: x, y, then the next x and next y (16 bytes apart at
 * offsets 0x0, 0x4, 0xC, 0x10). Each coordinate is the 16.16 fixed-point position
 * shifted down by 15 bits, minus the target's tile coordinate times 2.
 * Returns the block address, the source pointer, and the last value written. */

/* Fixed-point coordinate at addr, converted to whole units. */
static u32 read_coord_units(u32 *addr) {
    return (s32)*addr >> 15;
}

RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    RelPosResult res;
    u32 *block = dword_200F3E0;
    /* Target tile coordinates, doubled. */
    u32 target_x2 = target->unk_0C << 1;
    u32 target_y2 = target->unk_10 << 1;
    u32 value;

    /* Position x and y (offsets 0x0 and 0x4 of the source). */
    value = read_coord_units(G(u32, source + 0x0)) - target_x2;
    *block = value;
    value = read_coord_units(G(u32, source + 0x4)) - target_y2;
    block[1] = value;

    /* Next position x and y (offsets 0xC and 0x10 of the source). */
    value = read_coord_units(G(u32, source + 0xC)) - target_x2;
    block[3] = value;
    value = read_coord_units(G(u32, source + 0x10)) - target_y2;
    block[4] = value;

    res.r0 = block;
    res.r6 = source;
    res.r7 = value;
    return res;
}

/* battle_calcRelPosToTarget_803172E(r0 = source object, r5 = target object) -> r0, r6, r7 */
Next battle_calcRelPosToTarget_803172E(void) {
    RelPosResult res = calc_rel_pos_to_target(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = (u32)(uintptr_t)res.r0;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryHeader_8031760 ── */
/* Result registers of table_GetCurrentEntryHeader_8031760. */

/* Reads the current entry header. selector == 1 also reads byte 2;
 * otherwise that field is 0. */
EntryHeaderRegs get_current_entry_header(u32 selector) {
    EntryHeaderRegs regs;

    regs.table_base = A_dword_2011A20;
    /* Header pointer lives at dword_2011A34, i.e. table_base + 0x14. */
    regs.header_ptr = G(Rec_EntryHeaderRegs_header_ptr, dword_2011A34);
    regs.signed_byte0 = regs.header_ptr->unk_00;

    if (selector == 1)
        regs.byte2 = regs.header_ptr->unk_02;
    else
        regs.byte2 = 0;

    regs.byte1 = regs.header_ptr->unk_01;
    return regs;
}

/* table_GetCurrentEntryHeader_8031760(r0 = selector, lr) -> r0 r1 r2 r3 r5 */
Next table_GetCurrentEntryHeader_8031760(void) {
    EntryHeaderRegs regs = get_current_entry_header(R0);

    R0 = (u32)regs.signed_byte0;
    R1 = regs.byte2;
    R2 = (u32)(uintptr_t)regs.header_ptr;
    R3 = regs.byte1;
    R5 = regs.table_base;
    RETURN_TO_CALLER();
}

/* ── sub_8031784 ── */
/*
 * sub_8031784: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031784-0803178A
 * THUMB, bn6f asm03_0.s:26271). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031784_typed) */
static Next L_sub_8031784(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031784: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08031786: mov r0, #0 */
    r0 = 0;
    /* 08031788: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_8031784);
    LR = return_address;
}

/*
 * sub_8031784() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8031784(void) {
    sub_8031784_typed();
    return DONE;
}

/* ── sub_803178A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_sub_803178A(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, target).r0;
}

typedef struct { u32 r0, r4, r6, r7; } call_math_pointCrossHalfPlaneTest_8031594_result_sub_803178A;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_sub_803178A call_math_pointCrossHalfPlaneTest_8031594_sub_803178A(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_sub_803178A){ R0, R4, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result_sub_803178A;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_sub_803178A call_table_GetCurrentEntryHeader_8031760_sub_803178A(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_sub_803178A){ R0, R1, R2, R3, R5 };
}

/* sub_803178A: 0803178A-080317A6 THUMB, bn6f asm03_0.s:26316
 * Combines the rel-pos result, the half-plane test and the current entry header
 * into a sum. Returns r0 = sum, r1 = 0, with NZ from the zero r1 and CV from the final add.
 */

/* Operands and sum of the final add. */
typedef struct {
    u32 sum;   /* lhs + rhs, left in r0 */
    u32 lhs;   /* first ADDS operand (table r0) */
    u32 rhs;   /* second ADDS operand (table r1) */
} EntryOffsetResult;

static EntryOffsetResult compute_entry_offset(u32 target_arg, Rec_calc_rel_pos_to_target_target *r5_arg) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_sub_803178A(target_arg, r5_arg);
    u32 cross_result = call_math_pointCrossHalfPlaneTest_8031594_sub_803178A(rel_pos, 4, 4, 0, 0x10).r0;
    call_table_GetCurrentEntryHeader_8031760_result_sub_803178A header =
        call_table_GetCurrentEntryHeader_8031760_sub_803178A(cross_result);

    EntryOffsetResult out;
    out.lhs = header.r0;
    out.rhs = header.r1;
    out.sum = out.lhs + out.rhs;
    return out;
}

Next sub_803178A(void) {
    EntryOffsetResult offset = compute_entry_offset(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = offset.sum;
    R1 = 0;
    /* C and V come from the ADDS; the final MOVS #0 sets only N and Z. */
    SET_FLAGS_ADD(offset.lhs, offset.rhs);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_80317A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_sub_80317A6(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, target).r0;
}

typedef struct { u32 r0, r4, r6, r7; } call_textbox_computeCursorBlinkAdvance_80315B8_result_sub_80317A6;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_sub_80317A6 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80317A6(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_sub_80317A6){ R0, R4, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result_sub_80317A6;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_sub_80317A6 call_table_GetCurrentEntryHeader_8031760_sub_80317A6(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_sub_80317A6){ R0, R1, R2, R3, R5 };
}

/* The two halves of the address that sub_80317A6 adds together. */
typedef struct {
    u32 base;    /* r0 of the current table entry's header */
    u32 offset;  /* r1 of the current table entry's header */
} EntryAddressParts;

/* Take the position of `object` relative to its target, turn it into a table
 * index with the advance routine (values 8, 0, 8, 0x10), and look up the
 * header of the current entry for that index. */
static EntryAddressParts find_entry_for_target_position(u32 arg, Rec_calc_rel_pos_to_target_target *object) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_sub_80317A6(arg, object);
    u32 index = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80317A6(rel_pos, 8, 8, 0, 0x10).r0;
    call_table_GetCurrentEntryHeader_8031760_result_sub_80317A6 header =
        call_table_GetCurrentEntryHeader_8031760_sub_80317A6(index);

    EntryAddressParts parts = { header.r0, header.r1 };
    return parts;
}

/* sub_80317A6(r0, r5 = object) -> r0 = base + offset, r1 = 0 */
Next sub_80317A6(void) {
    EntryAddressParts parts = find_entry_for_target_position(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = parts.base + parts.offset;
    R1 = 0;
    SET_FLAGS_ADD(parts.base, parts.offset);  /* C and V come from the add */
    SET_FLAGS_NZ(R1);                         /* N and Z from the final mov r1, #0 */
    RETURN_TO_CALLER();
}

/* ── textbox_sumCursorEntryHeader_80317C2 ── */
/* Fixed parameters of the cursor blink step: the blink period and the two step lengths. */
enum {
    CURSOR_BLINK_PERIOD_textbox_sumCursorEntryHeader_80317C2 = 0x10,
    CURSOR_BLINK_ON_FRAMES = 8,
    CURSOR_BLINK_OFF_FRAMES = 8,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_sub_80317C2(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, target).r0;
}

typedef struct { u32 advance, blink_timer, blink_frame, blink_length; } call_textbox_computeCursorBlinkAdvance_80315B8_result;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result call_textbox_computeCursorBlinkAdvance_80315B8(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result){ R0, R4, R6, R7 };
}

typedef struct { u32 first_byte, second_byte, third_byte, entry_pointer, entry_offset; } call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2 call_table_GetCurrentEntryHeader_8031760_sub_80317C2(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2){ R0, R1, R2, R3, R5 };
}

/* Sum of the two values returned by the table lookup, plus the operands
 * (the adapter needs them to set N/Z/C/V the way the original ADDS does). */
typedef struct {
    u32 sum;
    u32 lhs;
    u32 rhs;
} EntrySumResult;

/* Finds the target's relative position, computes the cursor blink step from it,
 * then adds the first two bytes of the current table entry header. */
static EntrySumResult compute_cursor_entry_sum(u32 target, Rec_calc_rel_pos_to_target_target *slot) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_sub_80317C2(target, slot);

    /* The blink step is advanced with the fixed cursor blink parameters. */
    u32 blink_step = call_textbox_computeCursorBlinkAdvance_80315B8(rel_pos, 0, CURSOR_BLINK_PERIOD_textbox_sumCursorEntryHeader_80317C2, CURSOR_BLINK_ON_FRAMES, CURSOR_BLINK_OFF_FRAMES).advance;

    call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2 header =
        call_table_GetCurrentEntryHeader_8031760_sub_80317C2(blink_step);

    EntrySumResult result;
    result.lhs = header.first_byte;
    result.rhs = header.second_byte;
    result.sum = result.lhs + result.rhs;
    return result;
}

/* textbox_sumCursorEntryHeader_80317C2(r0 = target, r5 = slot) -> r0 = sum, r1 = 0.
 * Flags: N/Z from the final MOV of r1 = 0, C/V from the add.
 * r2/r3 are left as the table lookup left them. */
Next textbox_sumCursorEntryHeader_80317C2(void) {
    EntrySumResult res = compute_cursor_entry_sum(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.sum;
    SET_FLAGS_ADD(res.lhs, res.rhs);
    SET_FLAGS_NZ(0);
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── battle_edgeTestGetCurrentTableEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_edgeTestGetCurrentTableEntry(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, target).r0;
}

typedef struct { u32 r0, r4, r6, r7; } call_math_pointCrossHalfPlaneTest_8031594_result_battle_edgeTestGetCurrentTableEntry;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_battle_edgeTestGetCurrentTableEntry call_math_pointCrossHalfPlaneTest_8031594_battle_edgeTestGetCurrentTableEntry(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_battle_edgeTestGetCurrentTableEntry){ R0, R4, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result_battle_edgeTestGetCurrentTableEntry;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_battle_edgeTestGetCurrentTableEntry call_table_GetCurrentEntryHeader_8031760_battle_edgeTestGetCurrentTableEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_battle_edgeTestGetCurrentTableEntry){ R0, R1, R2, R3, R5 };
}

/* Two halves of the table lookup: the addends that the original adds together. */
typedef struct {
    u32 lhs;
    u32 rhs;
} EdgeTableAddends;

/* Relative position to the target, then a half-plane test against the edge
 * (fixed test parameters), then the current table entry header. Returns the
 * header's two words, which the original sums. */
static EdgeTableAddends battle_edgeTest_currentEntryAddends(u32 targetArg, Rec_calc_rel_pos_to_target_target *relArg) {
    EdgeTableAddends addends;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_edgeTestGetCurrentTableEntry(targetArg, relArg);
    u32 crossResult = call_math_pointCrossHalfPlaneTest_8031594_battle_edgeTestGetCurrentTableEntry(relPos, 0, 0x10, 0xC, 0xC).r0;
    call_table_GetCurrentEntryHeader_8031760_result_battle_edgeTestGetCurrentTableEntry header =
        call_table_GetCurrentEntryHeader_8031760_battle_edgeTestGetCurrentTableEntry(crossResult);
    addends.lhs = header.r0;
    addends.rhs = header.r1;
    return addends;
}

/* battle_edgeTestGetCurrentTableEntry: 080317DE-080317FA THUMB
 * inputs: r0 r5 lr; outputs: nz c v r0 r1 r2 r3 lr
 * Returns the sum in r0. r1 is zeroed, so N/Z come from that MOVS and C/V from the ADDS. */
Next battle_edgeTestGetCurrentTableEntry(void) {
    EdgeTableAddends addends = battle_edgeTest_currentEntryAddends(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = addends.lhs + addends.rhs;
    SET_FLAGS_ADD(addends.lhs, addends.rhs);
    R1 = 0;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryColumnCount_80317FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 base_size;   /* header field 0: signed count at +0 */
    u32 extra_size;  /* header field 1: byte at +1 */
    u32 aux_a;       /* other header output, unused here */
    u32 aux_b;       /* other header output, unused here */
    u32 aux_c;       /* other header output, unused here */
} call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA call_table_GetCurrentEntryHeader_8031760_table_GetCurrentEntryColumnCount_80317FA(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA){ R0, R1, R2, R3, R5 };
}

/* Sum of the two fields returned by table_GetCurrentEntryHeader_8031760, with the
 * operands kept so the adapter can set the C and V flags from the add. */
typedef struct {
    u32 sum;
    u32 first;
    u32 second;
} ColumnCountSum;

static ColumnCountSum column_count_sum(void) {
    call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA header =
        call_table_GetCurrentEntryHeader_8031760_table_GetCurrentEntryColumnCount_80317FA(1);
    ColumnCountSum result;
    result.first = header.base_size;
    result.second = header.extra_size;
    result.sum = result.first + result.second;
    return result;
}

/* table_GetCurrentEntryColumnCount_80317FA: returns the column count for the current
 * entry header (header field 0 plus field 1). The second output register is always
 * left as 0. The final flags are N/Z from that 0 (Z set, N clear); C and V are those
 * of the add. */
Next table_GetCurrentEntryColumnCount_80317FA(void) {
    ColumnCountSum s = column_count_sum();
    R0 = s.sum;
    R1 = 0;
    SET_FLAGS_ADD(s.first, s.second);
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── ow_computeZModifierShiftedHalf_8031808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_ow_computeZModifierShiftedHalf_8031808(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

typedef struct { u32 r0, r1, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result_ow_computeZModifierShiftedHalf_8031808;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_ow_computeZModifierShiftedHalf_8031808 call_table_GetCurrentEntryHeader_8031760_ow_computeZModifierShiftedHalf_8031808(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_ow_computeZModifierShiftedHalf_8031808){ R0, R1, R3, R5 };
}

/* ow_computeZModifierShiftedHalf_8031808: 08031808-0803182A THUMB, bn6f asm03_0.s:26399
 *
 * z = ((hdr.r0 + hdr.r1) * 2 - (*rel_ptr >> n)) >> 1, where n is the low byte of the
 * current entry header's r3. The left operand is an arithmetic shift; r1 is 2 >> n
 * (logical). Flags are those left by the original's final `lsr r1, r3`:
 *   N = 0 (r1 is always 0, 1 or 2), Z = (r1 == 0),
 *   C = last bit shifted out (for n == 0, the bit the earlier `asr #1` shifted out),
 *   V = signed overflow of the subtraction.
 *
 * The adapter sets C and V with a compare whose operands are chosen to produce them,
 * then sets N and Z from r1. This assumes SET_FLAGS_NZ leaves C and V unchanged.
 */

typedef struct {
    u32 a;
    u32 b;
} FlagCompare;

typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    FlagCompare cmp;   /* operands for SET_FLAGS_CMP, giving C and V */
} ZModifierResult;

/* Logical right shift by a register amount (amounts of 32 or more give 0). */
static u32 lsr_by_amount(u32 value, u32 amount) {
    return amount >= 32 ? 0 : value >> amount;
}

/* Arithmetic right shift by a register amount (amounts of 32 or more keep only the sign). */
static s32 asr_by_amount(s32 value, u32 amount) {
    return value >> (amount >= 32 ? 31 : amount);
}

/* Operands (a, b) such that CMP a, b gives C = carry and V = overflow. */
static FlagCompare compare_for_carry_overflow(bool carry, bool overflow) {
    FlagCompare cmp;
    if (overflow) {
        cmp.a = carry ? 0x80000000u : 0x7FFFFFFFu;
        cmp.b = carry ? 1u : 0xFFFFFFFFu;
    } else {
        cmp.a = 0u;
        cmp.b = carry ? 0u : 1u;
    }
    return cmp;
}

static ZModifierResult ow_z_modifier_shifted_half(u32 rel_ptr_in, Rec_calc_rel_pos_to_target_target *r5_in) {
    u32 *rel =
        call_battle_calcRelPosToTarget_803172E_ow_computeZModifierShiftedHalf_8031808(rel_ptr_in, r5_in);

    call_table_GetCurrentEntryHeader_8031760_result_ow_computeZModifierShiftedHalf_8031808 hdr =
        call_table_GetCurrentEntryHeader_8031760_ow_computeZModifierShiftedHalf_8031808(1);
    u32 shift = hdr.r3 & 0xFF;

    u32 header_sum = hdr.r0 + hdr.r1;
    u32 doubled = header_sum << 1;
    u32 shifted = (u32)asr_by_amount((s32)*rel, shift);
    u32 diff = doubled - shifted;

    /* Signed overflow of doubled - shifted (the original's SUBS). */
    bool overflow = (((doubled ^ shifted) & (doubled ^ diff)) >> 31) != 0;

    /* Carry as the original leaves it after `asr r0, r0, #1` and `lsr r1, r3`. */
    bool carry;
    if (shift == 0)
        carry = (diff & 1) != 0;   /* asr #1 shifted out bit 0; lsr by 0 keeps C */
    else
        carry = (shift == 2);      /* 2 >> n shifts out bit (n-1) of 2: set only for n == 2 */

    ZModifierResult out;
    out.r0 = (u32)((s32)diff >> 1);
    out.r1 = lsr_by_amount(2, shift);
    out.r2 = shifted;
    out.cmp = compare_for_carry_overflow(carry, overflow);
    return out;
}

/* Thin adapter: r0 = rel_ptr_in, r5 = r5_in -> r0, r1, r2 (r3 as left by the callee). */
Next ow_computeZModifierShiftedHalf_8031808(void) {
    ZModifierResult result = ow_z_modifier_shifted_half(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_CMP(result.cmp.a, result.cmp.b);   /* C and V */
    SET_FLAGS_NZ(R1);                            /* N and Z from r1 */
    RETURN_TO_CALLER();
}

/* ── battle_calcPanelDistance_803182A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

typedef struct { u32 r0, r1, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A call_table_GetCurrentEntryHeader_8031760_battle_calcPanelDistance_803182A(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A){ R0, R1, R3, R5 };
}

/* battle_calcPanelDistance_803182A: 0803182A-08031852 THUMB, bn6f asm03_0.s:25936 */

/* Thumb shift-by-register uses the low byte of the shift register, and shifts
 * of 32 or more saturate (ASR fills with the sign bit, LSR yields zero). */
static u32 asr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0)
        return value;
    if (shift >= 32)
        return (value & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    return (s32)value >> shift;
}

static u32 lsr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0)
        return value;
    if (shift >= 32)
        return 0u;
    return value >> shift;
}

/* Results of battle_calcPanelDistance_803182A, plus the operands of a CMP whose
 * C and V match the original's final flags. */
struct PanelDistanceResult {
    u32 value;        /* r0 */
    u32 shifted;      /* r1: 2 >> shift; its N and Z are the final N and Z */
    u32 loaded;       /* r2: *saved_ptr >> shift */
    u32 flags_cmp_a;  /* CMP operands giving C and V (see below) */
    u32 flags_cmp_b;
};

static struct PanelDistanceResult calc_panel_distance(u32 r0_in, Rec_calc_rel_pos_to_target_target *r5_in) {
    struct PanelDistanceResult out;
    call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A entry;
    u32 *saved_ptr; u32 shift, width, diff, doubled, loaded, sum;
    u32 carry, overflow;

    /* Pointer to a stored value, kept across the second call. */
    saved_ptr = call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(r0_in, r5_in);

    entry = call_table_GetCurrentEntryHeader_8031760_battle_calcPanelDistance_803182A(1);
    shift = entry.r3 & 0xFF;

    /* (entry.r0 + entry.r1) - (8 >> shift), doubled */
    width = asr_by_reg_battle_calcPanelDistance_803182A(8, shift);
    diff = (entry.r0 + entry.r1) - width;
    doubled = diff << 1;

    /* Add the shifted stored value, then halve with an arithmetic shift. */
    loaded = asr_by_reg_battle_calcPanelDistance_803182A(*saved_ptr, shift);
    sum = doubled + loaded;
    out.value = (s32)sum >> 1;
    out.shifted = lsr_by_reg_battle_calcPanelDistance_803182A(2, shift);
    out.loaded = loaded;

    /* V comes from the ADD that produced sum (signed overflow). */
    overflow = ((doubled ^ sum) & (loaded ^ sum)) >> 31;

    /* C comes from the last instruction that sets it: LSR by register,
     * or the ASR #1 if the shift is zero (its carry is bit 0 of sum). */
    if (shift == 0)
        carry = sum & 1u;
    else if (shift > 32)
        carry = 0u;
    else
        carry = (2u >> (shift - 1)) & 1u;

    /* Choose CMP operands that set C = carry and V = overflow.
     * N and Z are overwritten by the adapter's SET_FLAGS_NZ. */
    if (overflow) {
        out.flags_cmp_a = carry ? 0x80000000u : 0x7FFFFFFFu;
        out.flags_cmp_b = carry ? 1u : 0xFFFFFFFFu;
    } else {
        out.flags_cmp_a = carry;
        out.flags_cmp_b = carry ? 0u : 1u;
    }
    return out;
}

Next battle_calcPanelDistance_803182A(void) {
    struct PanelDistanceResult d = calc_panel_distance(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = d.value;
    R1 = d.shifted;
    R2 = d.loaded;
    SET_FLAGS_CMP(d.flags_cmp_a, d.flags_cmp_b);  /* sets C and V */
    SET_FLAGS_NZ(R1);                             /* sets N and Z; must leave C and V alone */
    RETURN_TO_CALLER();
}

/* ── battle_calcDistPanelBetween_8031852 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

typedef struct { u32 r0, r1, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result call_table_GetCurrentEntryHeader_8031760(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result){ R0, R1, R3, R5 };
}

/* battle_calcDistPanelBetween_8031852: 08031852-08031874 THUMB, bn6f asm03_0.s:25962
 *   inputs:  r0 r5 lr
 *   outputs: nz c v r0 r1 r2 r3 lr
 *   clobbers (unused by callers): r5 r6 r7
 *   preserved: -
 *
 * Half the distance between two panels:
 *   ((entry.r0 + entry.r1) * 2 - (table_word >> shift)) >> 1
 * where relPos comes from battle_calcRelPosToTarget, table_word = [relPos + 4],
 * entry comes from table_GetCurrentEntryHeader(1), and shift = entry.r3 & 0xFF.
 * Returns r1 = 2 >> shift (logical). The flags are N/Z from r1, C from the last
 * shift, and V from the subtraction. No listed macro sets C and V alone, so the
 * adapter sets them with SET_FLAGS_CMP on operands chosen to give the same C and V,
 * then sets N/Z from r1 (assumes SET_FLAGS_NZ leaves C and V unchanged).
 */

typedef struct {
    u32 r0;      /* result: half the difference */
    u32 r1;      /* 2 >> shift */
    u32 r2;      /* table word arithmetically shifted by shift */
    u32 flagA;   /* SET_FLAGS_CMP operands giving C and V (N/Z are set later from r1) */
    u32 flagB;
} DistPanelResult;

/* ARM ASR by register: amounts of 32 or more fill with the sign bit. */
static u32 asr_by_reg(u32 value, u32 amount) {
    return (s32)value >> (amount > 31 ? 31 : amount);
}

/* ARM LSR by register: amounts of 32 or more give zero. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    return amount > 31 ? 0 : value >> amount;
}

static DistPanelResult calc_dist_panel_between(u32 relArg, Rec_calc_rel_pos_to_target_target *r5) {
    DistPanelResult res;
    call_table_GetCurrentEntryHeader_8031760_result entry;
    u32 *relPos; u32 shift, doubled, scaled, diff;
    bool overflow, carry;

    relPos = call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(relArg, r5);
    entry = call_table_GetCurrentEntryHeader_8031760(1);

    shift = entry.r3 & 0xFF;
    doubled = (entry.r0 + entry.r1) << 1;
    scaled = asr_by_reg(relPos[1], shift);
    diff = doubled - scaled;

    /* V from the subtraction: signed overflow of doubled - scaled. */
    overflow = (((doubled ^ scaled) & (doubled ^ diff)) >> 31) != 0;

    /* C from the LSR by register; a zero shift keeps the carry left by ASR #1. */
    if (shift == 0)
        carry = (diff & 1) != 0;
    else
        carry = shift <= 32 && ((2u >> (shift - 1)) & 1) != 0;

    res.r0 = (s32)diff >> 1;
    res.r1 = lsr_by_reg(2, shift);
    res.r2 = scaled;

    /* CMP operands whose flags give C = carry and V = overflow. */
    if (overflow) {
        res.flagA = carry ? 0x80000000u : 0x7FFFFFFFu;
        res.flagB = carry ? 1u : 0xFFFFFFFFu;
    } else {
        res.flagA = carry ? 1u : 0u;
        res.flagB = carry ? 0u : 1u;
    }
    return res;
}

Next battle_calcDistPanelBetween_8031852(void) {
    DistPanelResult res = calc_dist_panel_between(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.flagA, res.flagB);
    SET_FLAGS_NZ(res.r1);
    RETURN_TO_CALLER();
}

/* ── sub_8031874 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031874(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

EntryHeaderRegs get_current_entry_header(u32 selector);
typedef struct { u32 value; u32 byte2; u32 byte1; } call_table_GetCurrentEntryHeader_8031760_result_sub_8031874;
/* generated wrapper: table_GetCurrentEntryHeader_8031760 calls its typed function get_current_entry_header directly (C values, no guest registers) */
static inline call_table_GetCurrentEntryHeader_8031760_result_sub_8031874 call_table_GetCurrentEntryHeader_8031760_sub_8031874(u32 selector) {
    EntryHeaderRegs result = get_current_entry_header(selector);
    return (call_table_GetCurrentEntryHeader_8031760_result_sub_8031874){ (u32)result.signed_byte0, result.byte2, result.byte1 };
}

/* Arithmetic shift right by a register amount: amounts of 32 or more fill with the sign bit. */
static u32 asr_by_reg_sub_8031874(u32 value, u32 amount) {
    if (amount >= 32)
        amount = 31;
    return (u32)((s32)value >> amount);
}

/* Logical shift right by a register amount: amounts of 32 or more give zero. */
static u32 lsr_by_reg_sub_8031874(u32 value, u32 amount) {
    if (amount >= 32)
        return 0;
    return value >> amount;
}

typedef struct {
    u32 midpoint;      /* r0: halved (span + field) */
    u32 scale_mask;    /* r1: 2 >> shift */
    u32 scaled_field;  /* r2: field from the position record, shifted */
    u32 shift_raw;     /* r3: the entry header's r3, unmasked */
    u32 flag_add_a;    /* ADD operands that give the final C and V flags */
    u32 flag_add_b;
} ScaledMidpoint;

/* Midpoint of the battle-relative position and the current entry's extent,
 * scaled by the entry's shift amount. The shift is the low byte of the
 * entry header's r3, as the GBA register shift uses it. */
static ScaledMidpoint calc_scaled_midpoint(u32 target_arg0, Rec_calc_rel_pos_to_target_target *target_arg5) {
    ScaledMidpoint out;

    /* Relative position of the target; the record pointer comes back in r0. */
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031874(target_arg0, target_arg5);

    /* Current entry header for index 1. */
    call_table_GetCurrentEntryHeader_8031760_result_sub_8031874 hdr =
        call_table_GetCurrentEntryHeader_8031760_sub_8031874(1);
    u32 amount = hdr.byte1 & 0xFF;

    /* extent = (hdr.value + hdr.byte2) - (8 >> amount), doubled */
    u32 extent = (hdr.value + hdr.byte2) - asr_by_reg_sub_8031874(8, amount);
    extent <<= 1;

    /* field at offset 4 of the position record, scaled by the same shift */
    u32 field = asr_by_reg_sub_8031874(rel_pos[1], amount);

    /* midpoint = (extent + field) / 2, arithmetic */
    u32 sum = extent + field;
    out.midpoint = (u32)((s32)sum >> 1);
    out.scale_mask = lsr_by_reg_sub_8031874(2, amount);
    out.scaled_field = field;
    out.shift_raw = hdr.byte1;

    /* Final C comes from the last LSR: its carry-out is set only when the
     * bit of 2 shifted out is 1, which is amount == 2. With amount 0 the LSR
     * keeps the carry of the earlier ASR #1, which is bit 0 of sum. */
    bool carry;
    if (amount != 0)
        carry = (amount == 2);
    else
        carry = (sum & 1) != 0;

    /* Final V comes from the ADD extent + field: signed overflow. */
    bool overflow = (((~(extent ^ field)) & (extent ^ sum)) >> 31) != 0;

    /* Pick ADD operands that reproduce the carry and overflow flags. */
    if (!carry && !overflow) {
        out.flag_add_a = 0x00000000u;
        out.flag_add_b = 0x00000000u;
    } else if (carry && !overflow) {
        out.flag_add_a = 0xFFFFFFFFu;
        out.flag_add_b = 0x00000001u;
    } else if (!carry && overflow) {
        out.flag_add_a = 0x7FFFFFFFu;
        out.flag_add_b = 0x00000001u;
    } else {
        out.flag_add_a = 0x80000000u;
        out.flag_add_b = 0x80000000u;
    }
    return out;
}

/* sub_8031874(r0 = target arg, r5 = target arg) -> r0, r1, r2, r3 */
Next sub_8031874(void) {
    ScaledMidpoint res = calc_scaled_midpoint(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = res.midpoint;
    R1 = res.scale_mask;
    R2 = res.scaled_field;
    R3 = res.shift_raw;
    /* Set C and V first, from an ADD with the chosen operands. */
    SET_FLAGS_ADD(res.flag_add_a, res.flag_add_b);
    /* Then N and Z from the final r1; this keeps C and V. */
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── chatbox_loadScriptWordAndResetScroll_803189C ── */
enum {
    CHATBOX_SCRIPT_WORD_SIZE = 4,
    CHATBOX_SCROLL_RESET = 0xFE
};

/* Latch the low halfword of the next script word and reset both scroll positions. */
void chatbox_loadScriptWordAndResetScroll(const u32 *scriptWord, u32 scriptPtr,
                                                u8 *secondScrollPosition) {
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
typedef struct { u32 r1, r3; } call_getOWObjectGridCellIndex_80316F8_result_checkLayerPriority_80318b0;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result_checkLayerPriority_80318b0 call_getOWObjectGridCellIndex_80316F8_checkLayerPriority_80318b0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    return (call_getOWObjectGridCellIndex_80316F8_result_checkLayerPriority_80318b0){ R1, R3 };
}

typedef struct { u32 r2; } call_findFirstEntryWithId_8030B1E_result_checkLayerPriority_80318b0;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkLayerPriority_80318b0 call_findFirstEntryWithId_8030B1E_checkLayerPriority_80318b0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result_checkLayerPriority_80318b0){ R2 };
}

/* Call a zone record's handler through its code address. Handlers take the object,
 * cell id, list entry and height in r0-r3, their own address in r4, and the data
 * table, kind * 4 and record in r5-r7. */
static u32 run_zone_handler(u32 obj, u32 id, u32 entry, u32 height,
                            u32 handler, u32 table, u32 kind_offset, u32 record) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = obj;
    R1 = id;
    R2 = entry;
    R3 = height;
    R4 = handler;
    R5 = table;
    R6 = kind_offset;
    R7 = record;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Find the zone under the object and run the handler for that zone's kind.
 * Zone list entries are { u16 cell id; u16 record offset }. A record is
 * { s8 bottom Y; u8 ?; u8 height; u8 kind }.
 * Returns the handler's result, or 2 if no zone covers the object. */
static u32 check_layer_priority(u32 obj) {
    u32 table = A_dword_2013940;

    ST32(A_dword_200F3D0, obj);    /* remember the object being tested */

    u32 id = call_getOWObjectGridCellIndex_80316F8_checkLayerPriority_80318b0(obj, table).r1;
    u32 entry = call_findFirstEntryWithId_8030B1E_checkLayerPriority_80318b0(id, table).r2;
    if (entry == 0)
        return 2;

    /* Entries with the same cell id are contiguous. */
    for (; LD16(entry) == id; entry += 4) {
        u32 record = LD16(entry + 2) + LD32(table);
        s32 bottom = LDS8(record);
        s32 y = LDS16(obj + 0xA);

        if (y < bottom)
            continue;

        u32 height = LD8(record + 2);
        if (y > bottom + (s32)height)
            continue;

        ST32(table + (A_dword_2013954 - A_dword_2013940), record);

        u32 kind_offset = (u32)LD8(record + 3) * 4;
        u32 handler = LD32(A_dword_8031918 + kind_offset);
        return run_zone_handler(obj, id, entry, height, handler, table, kind_offset, record);
    }
    return 2;
}

/* checkLayerPriority_80318b0(r0 = object) -> r0 */
Next checkLayerPriority_80318b0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;    /* the calls below change these; */
    u32 r8 = R8, r9 = R9, r12 = R12;           /* the original saves and restores them */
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
    if (aiIndex == 1)
        return ACTOR_COUNT_AI_SUBSTATE_ONE;
    return ACTOR_COUNT_AI_SUBSTATE_OTHER;
}

/* battle_aiIndexToActorCount_8031980(r0 = aiIndex) -> r0 = actor count, r5 = &dword_2013940.
 * Flags: C and V come from cmp r0, #1; N and Z come from the final MOV of the result. */
Next battle_aiIndexToActorCount_8031980(void) {
    u32 aiIndex = R0;
    R0 = actor_count_for_ai_index(aiIndex);
    SET_FLAGS_CMP(aiIndex, 1);   /* the cmp r0, #1 sets C and V (its N/Z are overwritten below) */
    SET_FLAGS_NZ(R0);            /* the MOV of the result sets N and Z only */
    R5 = A_dword_2013940;
    RETURN_TO_CALLER();
}

/* ── sub_8031998 ── */
/*
 * sub_8031998: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031998-0803199E
 * THUMB, bn6f asm03_0.s:26589). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031998_typed) */
static Next L_sub_8031998(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031998: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0803199A: mov r0, #0 */
    r0 = 0;
    /* 0803199C: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_8031998);
    LR = return_address;
}

/*
 * sub_8031998() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8031998(void) {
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
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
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
static u32 count_actors_on_target_side(u32 target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(target, actor);
    u32 sideIndex = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(
        relPos,
        AI_SIDE_EDGE_START_X,
        AI_SIDE_EDGE_START_Y,
        AI_SIDE_EDGE_END_X,
        AI_SIDE_EDGE_END_Y);

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountForTargetSide(sideIndex);
}

/* battle_aiActorCountForTargetSide(r0 = target, r5 = actor) -> r0 = actor count */
Next battle_aiActorCountForTargetSide(void) {
    R0 = count_actors_on_target_side(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80319B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_80319B6(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319B6(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).r0;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_80319B6(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Resolve a battle target's relative position, run the cursor blink step
 * with fixed box arguments (8, 8, 0, 0x10), then map the result to an
 * actor count. Returns the final r0. */
static u32 resolve_target_actor_count(u32 targetSlot, Rec_calc_rel_pos_to_target_target *relArg) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_sub_80319B6(targetSlot, relArg);
    u32 blinkResult = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319B6(G(Rec_cursor_blink_setup_cursor, relPos), 8, 8, 0, 0x10);
    return call_battle_aiIndexToActorCount_8031980_sub_80319B6(blinkResult);
}

/* sub_80319B6(r0 = target slot, r5 = relative arg) -> r0 */
Next sub_80319B6(void) {
    R0 = resolve_target_actor_count(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80319CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_80319CE(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319CE(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).r0;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_80319CE(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Refresh the cursor for a target and return the actor count for the AI index.
 * The original passes the target's relative position through the cursor blink
 * routine and then into the actor-count lookup, which yields the result. */
static u32 refresh_target_cursor_and_count(u32 target, Rec_calc_rel_pos_to_target_target *slot) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_sub_80319CE(target, slot);
    /* Cursor blink parameters: r2 = 0, r3 = 0x10, r4 = 8, r5 = 8 */
    u32 cursorResult = call_textbox_computeCursorBlinkAdvance_80315B8_sub_80319CE(G(Rec_cursor_blink_setup_cursor, relPos), 0, 0x10, 8, 8);
    return call_battle_aiIndexToActorCount_8031980_sub_80319CE(cursorResult);
}

/* sub_80319CE(r0 = target, r5 = slot) -> r0; flags are left by the final call */
Next sub_80319CE(void) {
    R0 = refresh_target_cursor_and_count(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountByTargetSide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Rectangle-style limits passed to the half-plane test as its extra arguments. */
enum {
    HALF_PLANE_ARG_X_MIN = 0,
    HALF_PLANE_ARG_Y_MIN = 0x10,
    HALF_PLANE_ARG_X_MAX = 0xC,
    HALF_PLANE_ARG_Y_MAX = 0xC
};

/* AI query: work out where the target is relative to the acting object,
 * classify that offset with the half-plane test, and return the actor count
 * for the resulting index. */
static u32 count_actors_by_target_side(u32 target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(target, actor);

    u32 side_index = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(
        rel_pos,
        HALF_PLANE_ARG_X_MIN,
        HALF_PLANE_ARG_Y_MIN,
        HALF_PLANE_ARG_X_MAX,
        HALF_PLANE_ARG_Y_MAX);

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(side_index);
}

/* battle_aiActorCountByTargetSide: target and acting object come in as the first two arguments, actor count goes out */
Next battle_aiActorCountByTargetSide(void) {
    R0 = count_actors_by_target_side(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiTargetInRangeActorCount ── */
/* Panel-rectangle check size (width and height passed to the hit test). */
enum { AI_RANGE_RECT_SIZE = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiTargetInRangeActorCount;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiTargetInRangeActorCount call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiTargetInRangeActorCount){ R0 };
}

typedef struct { u32 hit, x_out, width_out, height_out, col_out, row_out; } call_battleObject_isHitByPanelRectangle_8031570_result;
/* register form: generated wrapper: battleObject_isHitByPanelRectangle_8031570 has no typed C interface yet */
static inline call_battleObject_isHitByPanelRectangle_8031570_result call_battleObject_isHitByPanelRectangle_8031570(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_isHitByPanelRectangle_8031570);
    return (call_battleObject_isHitByPanelRectangle_8031570_result){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 actor_count, aux; bool z, n, c, v; } call_battle_aiIndexToActorCount_8031980_result;
/* register form: generated wrapper: battle_aiIndexToActorCount_8031980 has no typed C interface yet */
static inline call_battle_aiIndexToActorCount_8031980_result call_battle_aiIndexToActorCount_8031980(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_aiIndexToActorCount_8031980);
    return (call_battle_aiIndexToActorCount_8031980_result){ R0, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Returns the actor count for the AI target when its panel-rectangle check hits.
 * The target and rel_pos_mode are forwarded unchanged into the relative-position calculation.
 * The rectangle check uses offset (0, 0) with an AI_RANGE_RECT_SIZE x AI_RANGE_RECT_SIZE size. */
static u32 ai_target_in_range_actor_count(u32 target, u32 rel_pos_mode) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(target, rel_pos_mode).rel_pos;
    u32 ai_index = call_battleObject_isHitByPanelRectangle_8031570(rel_pos, 0, AI_RANGE_RECT_SIZE, AI_RANGE_RECT_SIZE, 0).hit;
    return call_battle_aiIndexToActorCount_8031980(ai_index).actor_count;
}

/* battle_aiTargetInRangeActorCount(r0 = target, r5 = rel_pos_mode) -> r0 */
Next battle_aiTargetInRangeActorCount(void) {
    R0 = ai_target_in_range_actor_count(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8031A16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031A16(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_sub_8031A16(u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_8031A16(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Find the target's position relative to the caster, test that point against the battle
 * half-plane (with the fixed 0x10 bounds), then look up the actor count for the resulting AI index.
 * Returns the actor count (r0). The condition flags are left as the final callee set them. */
static u32 count_actors_past_halfplane(u32 position_index, Rec_calc_rel_pos_to_target_target *target_index) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031A16(position_index, target_index);
    u32 ai_index = call_math_pointCrossHalfPlaneTest_8031594_sub_8031A16(rel_pos, 0, 0x10, 0, 0x10);
    return call_battle_aiIndexToActorCount_8031980_sub_8031A16(ai_index);
}

/* sub_8031A16(r0 = position index, r5 = target index) -> r0; flags from the last callee */
Next sub_8031A16(void) {
    R0 = count_actors_past_halfplane(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8031A2E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_sub_8031A2E(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

CursorBlinkRegs cursor_blink_setup(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5);
/* generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 calls its typed function cursor_blink_setup directly (C values, no guest registers) */
static inline u32 call_textbox_computeCursorBlinkAdvance_80315B8_sub_8031A2E(Rec_cursor_blink_setup_cursor *cursor, u32 r2, u32 r3, u32 r4, u32 r5) {
    return cursor_blink_setup(cursor, r2, r3, r4, r5).r0;
}

u32 actor_count_for_ai_index(u32 aiIndex);
/* generated wrapper: battle_aiIndexToActorCount_8031980 calls its typed function actor_count_for_ai_index directly (C values, no guest registers) */
static inline u32 call_battle_aiIndexToActorCount_8031980_sub_8031A2E(u32 aiIndex) {
    return actor_count_for_ai_index(aiIndex);
}

/* Resolve the AI actor index for a battle target: convert the target to a
 * position relative to the attacker, look up its cursor/blink step, then map
 * that step to the actor count. Returns the result in r0. */
static u32 find_actor_for_target(u32 target_pos, Rec_calc_rel_pos_to_target_target *slot) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031A2E(target_pos, slot);
    u32 blink_step = call_textbox_computeCursorBlinkAdvance_80315B8_sub_8031A2E(G(Rec_cursor_blink_setup_cursor, rel_pos), 0, 0x10, 0, 0x10);
    return call_battle_aiIndexToActorCount_8031980_sub_8031A2E(blink_step);
}

/* sub_8031A2E(r0 = target position, r5 = slot) -> r0 */
Next sub_8031A2E(void) {
    R0 = find_actor_for_target(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountByFieldSide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByFieldSide(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC_battle_aiActorCountByFieldSide(u32 *point, u32 y2, u32 y1, u32 x1, u32 x2) {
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
static u32 ai_actor_count_by_field_side(u32 target, Rec_calc_rel_pos_to_target_target *actor) {
    u32 *rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByFieldSide(target, actor);
    u32 side = call_math_pointLeftOfLineTest_80315DC_battle_aiActorCountByFieldSide(rel_pos, 0, 0x10, 0x10, 0);
    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByFieldSide(side);
}

/* battle_aiActorCountByFieldSide(r0 = target, r5 = actor) -> r0 */
Next battle_aiActorCountByFieldSide(void) {
    R0 = ai_actor_count_by_field_side(R0, G(Rec_calc_rel_pos_to_target_target, R5));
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
enum {
    STREAM_ENTRY_SIZE = sizeof(u32),
    STREAM_END_MARKER = 0xFE
};

/* Save the entry's low half, advance the stream, and reset both sentinels. */
void read_stream_entry(u32 stream_addr, const u32 *stream,
                              u16 *last_value, u8 *first_marker,
                              u8 *second_marker) {
    u32 entry = *stream;
    *last_value = entry;
    dword_2013920 = stream_addr + STREAM_ENTRY_SIZE;
    *first_marker = STREAM_END_MARKER;
    *second_marker = STREAM_END_MARKER;
}

Next overworldObject55_ReadStreamEntry_8031A68(void) {
    read_stream_entry(R0, G(u32, R0), G(u16, A_word_2013924),
                      G(u8, A_byte_2013926), G(u8, A_byte_2013927));
    RETURN_TO_CALLER();
}

/* ── checkCoordinateTrigger_8031a7a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_getOWObjectGridCellIndex_80316F8_result;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result call_getOWObjectGridCellIndex_80316F8(Rec_check_player_interaction_coords *r0, Rec_dword_2011A20 *r5) {
    R0 = (u32)(uintptr_t)r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    return (call_getOWObjectGridCellIndex_80316F8_result){ R1, R3 };
}

typedef struct { u32 r2; } call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a call_findFirstEntryWithId_8030B1E_checkCoordinateTrigger_8031a7a(u32 r1, Rec_dword_2011A20 *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a){ R2 };
}

typedef struct { bool z, n; } call_TestEventFlag_result_checkCoordinateTrigger_8031a7a;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_checkCoordinateTrigger_8031a7a call_TestEventFlag_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_checkCoordinateTrigger_8031a7a){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define TRIGGER_X_OFFSET      0xA     /* s16 coordinate in the caller's position data that is range-checked */
#define TRIGGER_LAST_FLAGGED  0xE     /* results up to this one also need their event flag set */
#define TRIGGER_FLAG_BASE     0x16EF  /* event flag of result N is TRIGGER_FLAG_BASE + N */

typedef struct {
    u32 id;      /* trigger that fired, or 0 if none (or its event flag is clear) */
    u32 result;  /* what the trigger's shape test returned */
    u32 type;    /* the trigger's shape type */
} CoordinateTrigger;

/* register form: a call through a jump-table address, whose shape tests receive the
 * lookup state in fixed registers (r0-r7 and r12), which no typed wrapper covers.
 * A nonzero result means "hit". */
static u32 run_trigger_test(u32 handler, u32 coords, u32 cell, u32 entry, u32 width,
                            u32 triggers, u32 table_offset, u32 record, u32 type) {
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
    return R0;
}

/* Find the first trigger in the grid cell under `coords` that the position hits. */
static CoordinateTrigger find_coordinate_trigger(Rec_check_player_interaction_coords *coords) {
    CoordinateTrigger trigger = { 0, 0, 0 };
    u32 cell, entry;

    dword_200F3D0 = (uintptr_t)coords;
    cell = call_getOWObjectGridCellIndex_80316F8(coords, G(Rec_dword_2011A20, A_dword_2013920)).r1;
    entry = call_findFirstEntryWithId_8030B1E_checkCoordinateTrigger_8031a7a(cell, G(Rec_dword_2011A20, A_dword_2013920)).r2;
    if (entry == 0)
        return trigger;

    /* entries are { u16 cell; u16 record offset }, grouped by cell */
    for (; LD16(entry) == cell; entry += 4) {
        Rec_find_coordinate_trigger_record *record = G(Rec_find_coordinate_trigger_record, LD16(entry + 2) + dword_2013920);
        s32 start = record->unk_00;
        s32 position = coords->unk_0A;
        u32 width, type, table_offset, handler, result;

        if (position < start)
            continue;
        width = record->unk_02;
        if (position > (s32)(start + width))
            continue;

        /* run the shape test for this record's type */
        dword_2013934 = (u32)(uintptr_t)record;
        type = record->unk_03;
        table_offset = type * 4;
        handler = jt_8031B10[table_offset / sizeof(*jt_8031B10)];
        result = run_trigger_test(handler, (uintptr_t)coords, cell, entry, width,
                                  A_dword_2013920, table_offset, (u32)(uintptr_t)record, type);
        if (result == 0)
            continue;

        trigger.id = result;
        trigger.result = result;
        trigger.type = type;
        /* TestEventFlag: Z set when the flag is clear */
        if ((s32)result <= TRIGGER_LAST_FLAGGED &&
            call_TestEventFlag_checkCoordinateTrigger_8031a7a(result + TRIGGER_FLAG_BASE).z)
            trigger.id = 0;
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
 * r5 always holds the chatbox state base (dword_2013920) on return. */

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode) {
    ChatboxBlinkResult result;

    result.state_base = A_dword_2013920;
    if (mode != 1) {
        result.blink_state = 0;
        return result;
    }
    /* Follow the state pointer stored at +0x14 and read the blink byte at +1. */
    Rec_chatbox_getCursorBlinkState_blink_state_ptr *blink_state_ptr = G(Rec_chatbox_getCursorBlinkState_blink_state_ptr, dword_2013934);
    result.blink_state = blink_state_ptr->unk_01;
    return result;
}

/* chatbox_getCursorBlinkState_8031B7C(r0 = mode) -> r0, r5 */
Next chatbox_getCursorBlinkState_8031B7C(void) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(R0);
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── sub_8031B94 ── */
/*
 * sub_8031B94: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08031B94-08031B9A
 * THUMB, bn6f asm03_0.s:26894). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8031B94_typed) */
static Next L_sub_8031B94(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
    /* 08031B94: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08031B96: mov r0, #0 */
    r0 = 0;
    /* 08031B98: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_8031B94);
    LR = return_address;
}

/*
 * sub_8031B94() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8031B94(void) {
    sub_8031B94_typed();
    return DONE;
}

/* ── battleObject_checkCollisionWithTarget_8031B9A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, target).r0;
}

/* The first output is the half-plane side flag; the others are scratch values the caller ignores. */
typedef struct {
    u32 onNegativeSide;
    u32 edgeScratchA;
    u32 edgeScratchB;
    u32 pointScratchA;
    u32 pointScratchB;
    u32 pointScratchC;
} call_math_pointCrossHalfPlaneTest_8031594_result;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result call_math_pointCrossHalfPlaneTest_8031594(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result){ R0, R2, R3, R4, R6, R7 };
}

/* The first output is the blink state; the second is an auxiliary value left by the callee. */
ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct { u32 cursorBlinkState; u32 auxState; } call_chatbox_getCursorBlinkState_8031B7C_result;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result call_chatbox_getCursorBlinkState_8031B7C(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result){ result.blink_state, result.state_base };
}

/* Half-plane test constants passed to math_pointCrossHalfPlaneTest_8031594
 * (values from the original's mov instructions; meanings not yet known). */
#define COLLISION_HALF_PLANE_R2  4
#define COLLISION_HALF_PLANE_R3  4
#define COLLISION_HALF_PLANE_R4  0
#define COLLISION_HALF_PLANE_R5  0x10

typedef struct {
    u32 cursorBlinkState;
    u32 auxState;
} CollisionResult;

/* Compute the target's relative position, test it against the half-plane,
 * then read the cursor blink state from the result. */
static CollisionResult battleObject_checkCollisionWithTarget(u32 object, Rec_calc_rel_pos_to_target_target *target) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E(object, target);
    u32 halfPlaneResult = call_math_pointCrossHalfPlaneTest_8031594(
        relPos,
        COLLISION_HALF_PLANE_R2,
        COLLISION_HALF_PLANE_R3,
        COLLISION_HALF_PLANE_R4,
        COLLISION_HALF_PLANE_R5).onNegativeSide;
    call_chatbox_getCursorBlinkState_8031B7C_result blink =
        call_chatbox_getCursorBlinkState_8031B7C(halfPlaneResult);

    CollisionResult result;
    result.cursorBlinkState = blink.cursorBlinkState;
    result.auxState = blink.auxState;
    return result;
}

/* battleObject_checkCollisionWithTarget_8031B9A: r0 r5 -> r0 r5 */
Next battleObject_checkCollisionWithTarget_8031B9A(void) {
    CollisionResult result = battleObject_checkCollisionWithTarget(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.cursorBlinkState;
    R5 = result.auxState;
    RETURN_TO_CALLER();
}

/* ── text_setupTextboxAndStartPrint_8031BB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relative_pos; } call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2 call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2){ R0 };
}

typedef struct { u32 advance_flag, aux_a, aux_b, aux_c, aux_d, aux_e; } call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2 call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, cursor_aux; } call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2 call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2){ R0, R5 };
}

/* Fixed parameters of the cursor-blink textbox print. The names describe the
 * first, second and fifth arguments of the blink-advance call; their exact
 * meaning is inferred from the call and should be confirmed against the game. */
enum {
    TEXTBOX_BLINK_WIDTH  = 8,     /* first fixed argument after the object position */
    TEXTBOX_BLINK_HEIGHT = 8,     /* second fixed argument */
    TEXTBOX_BLINK_LIMIT  = 0x10   /* last fixed argument */
};

/* Result of the two-value return: the final blink state and the auxiliary value
 * the original leaves in the second return register. */
typedef struct {
    u32 blink_state;
    u32 cursor_aux;
} TextboxSetupResult;

/* Locate the target relative to the object, start the cursor-blink textbox
 * print with fixed parameters, then query the chatbox blink state. */
static TextboxSetupResult setup_textbox_and_start_print(u32 object, u32 target) {
    call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2 relative =
        call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(object, target);

    call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2 advance =
        call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(
            relative.relative_pos, TEXTBOX_BLINK_WIDTH, TEXTBOX_BLINK_HEIGHT, 0, TEXTBOX_BLINK_LIMIT);

    call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2 state =
        call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(advance.advance_flag);

    TextboxSetupResult result = { state.blink_state, state.cursor_aux };
    return result;
}

/* text_setupTextboxAndStartPrint_8031BB2: r0 r5 -> r0 r5 */
Next text_setupTextboxAndStartPrint_8031BB2(void) {
    TextboxSetupResult result = setup_textbox_and_start_print(R0, R5);
    R0 = result.blink_state;
    R5 = result.cursor_aux;
    RETURN_TO_CALLER();
}

/* ── textbox_StepAndRefreshWindow_8031BCA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_textbox_StepAndRefreshWindow_8031BCA;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_textbox_StepAndRefreshWindow_8031BCA call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_textbox_StepAndRefreshWindow_8031BCA){ R0 };
}

typedef struct { u32 advance, scratch2, scratch3, scratch4, scratch6, scratch7; } call_textbox_computeCursorBlinkAdvance_80315B8_result_textbox_StepAndRefreshWindow_8031BCA;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_textbox_StepAndRefreshWindow_8031BCA call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_textbox_StepAndRefreshWindow_8031BCA){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blinkState, blinkExtra; } call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA){ R0, R5 };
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

static CursorRefreshResult textbox_stepAndRefreshWindow(u32 targetArg, u32 refArg) {
    CursorRefreshResult result;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(targetArg, refArg).relPos;
    u32 blinkAdvance = call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(
        relPos, 0, CURSOR_BLINK_ADVANCE_RANGE, CURSOR_BLINK_ADVANCE_STEP_A, CURSOR_BLINK_ADVANCE_STEP_B).advance;
    call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA state = call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(blinkAdvance);
    result.blinkState = state.blinkState;
    result.blinkExtra = state.blinkExtra;
    return result;
}

/* Thin adapter: r0 and r5 in, r0 and r5 out. */
Next textbox_StepAndRefreshWindow_8031BCA(void) {
    CursorRefreshResult res = textbox_stepAndRefreshWindow(R0, R5);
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
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 *call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(u32 source, Rec_calc_rel_pos_to_target_target *target) {
    return calc_rel_pos_to_target(source, target).r0;
}

struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s);
/* generated wrapper: math_pointCrossHalfPlaneTest_8031594 calls its typed function half_plane_test directly (C values, no guest registers) */
static inline u32 call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(u32 *point, u32 line_p, u32 line_q, u32 line_r, u32 line_s) {
    return half_plane_test(point, line_p, line_q, line_r, line_s).inside;
}

ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode);
typedef struct { u32 blinkState; u32 extent; } call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2;
/* generated wrapper: chatbox_getCursorBlinkState_8031B7C calls its typed function chatbox_getCursorBlinkState directly (C values, no guest registers) */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2 call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(u32 mode) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(mode);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2){ result.blink_state, result.state_base };
}

/* Result of the check: the blink state, and the extent value the lookup left behind. */
typedef struct {
    u32 blinkState;
    u32 extent;
} CheckInRangeResult;

/* Relative position of the battle object to its target, then a half-plane test
 * against fixed bounds (offset 0, width ATTACK_RANGE_WIDTH, extent ATTACK_RANGE_EXTENT),
 * then the chatbox cursor blink lookup on the test result. */
static CheckInRangeResult battleObject_checkInAttackRange(u32 battleObject, Rec_calc_rel_pos_to_target_target *target) {
    u32 *relPos = call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(battleObject, target);
    u32 halfPlaneResult = call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(relPos, 0, ATTACK_RANGE_WIDTH, ATTACK_RANGE_EXTENT, ATTACK_RANGE_EXTENT);
    call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2 blink =
        call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(halfPlaneResult);

    CheckInRangeResult result;
    result.blinkState = blink.blinkState;
    result.extent = blink.extent;
    return result;
}

/* battleObject_checkInAttackRange_08031BE2(r0 = battleObject, r5 = target) -> r0, r5 */
Next battleObject_checkInAttackRange_08031BE2(void) {
    CheckInRangeResult result = battleObject_checkInAttackRange(R0, G(Rec_calc_rel_pos_to_target_target, R5));
    R0 = result.blinkState;
    R5 = result.extent;
    RETURN_TO_CALLER();
}

/* ── battle_aiUpdate_8031BFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiUpdate_8031BFA;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiUpdate_8031BFA call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiUpdate_8031BFA){ R0 };
}

typedef struct { u32 hit, scratchX, scratchY, scratchSize, scratchCell, scratchCount; } call_battleObject_isHitByPanelRectangle_8031570_result_battle_aiUpdate_8031BFA;
/* register form: generated wrapper: battleObject_isHitByPanelRectangle_8031570 has no typed C interface yet */
static inline call_battleObject_isHitByPanelRectangle_8031570_result_battle_aiUpdate_8031BFA call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_isHitByPanelRectangle_8031570);
    return (call_battleObject_isHitByPanelRectangle_8031570_result_battle_aiUpdate_8031BFA){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blinkState, blinkAux; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA){ R0, R5 };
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
static AiUpdateResult battle_aiUpdate(u32 targetArg, u32 entityArg) {
    AiUpdateResult res;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(targetArg, entityArg).relPos;
    u32 hit = call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(relPos, PANEL_RECT_X, PANEL_RECT_Y, PANEL_RECT_SIZE, 0).hit;
    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA blink = call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(hit);
    res.blinkState = blink.blinkState;
    res.blinkAux = blink.blinkAux;
    return res;
}

/* battle_aiUpdate_8031BFA(r0, r5) -> r0, r5 */
Next battle_aiUpdate_8031BFA(void) {
    AiUpdateResult res = battle_aiUpdate(R0, R5);
    R0 = res.blinkState;
    R5 = res.blinkAux;
    RETURN_TO_CALLER();
}

/* ── sub_8031C12 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_sub_8031C12;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_sub_8031C12 call_battle_calcRelPosToTarget_803172E_sub_8031C12(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_sub_8031C12){ R0 };
}

typedef struct { u32 side, temp_a, temp_b, temp_c, temp_d, temp_e; } call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031C12;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031C12 call_math_pointCrossHalfPlaneTest_8031594_sub_8031C12(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031C12){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, caller_state; } call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C12;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C12 call_chatbox_getCursorBlinkState_8031B7C_sub_8031C12(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C12){ R0, R5 };
}

/* Half-width of the box at the origin that the side test checks against. */
static const u32 SIDE_TEST_BOX_SIZE = 0x10;

/* Chain three calls: the target's position relative to the caller, a half-plane
 * test of that position against a box at the origin, then the chatbox
 * cursor blink state of the test result. Returns the blink state. */
static u32 target_side_then_cursor_blink(u32 target, u32 caller_state) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031C12(target, caller_state).rel_pos;
    u32 side = call_math_pointCrossHalfPlaneTest_8031594_sub_8031C12(rel_pos, 0, SIDE_TEST_BOX_SIZE, 0, SIDE_TEST_BOX_SIZE).side;
    return call_chatbox_getCursorBlinkState_8031B7C_sub_8031C12(side).blink_state;
}

/* sub_8031C12(r0 = target, r5 = caller state) -> r0 */
Next sub_8031C12(void) {
    R0 = target_side_then_cursor_blink(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosAndAdvanceTextboxBlink_8031C2A ── */
/* Cursor blink period in frames, passed to the textbox blink advance. */
enum { CURSOR_BLINK_PERIOD = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A call_battle_calcRelPosToTarget_803172E_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A){ R0 };
}

typedef struct { u32 blinkAdvance, scratchA, scratchB, scratchC, scratchD, scratchE; } call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A call_textbox_computeCursorBlinkAdvance_80315B8_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blinkState, blinkStateExtra; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A call_chatbox_getCursorBlinkState_8031B7C_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A){ R0, R5 };
}

/* Relative position of `target` from `entity`, then advance the textbox cursor blink
 * with fixed parameters (advance step 1, period CURSOR_BLINK_PERIOD). The blink state
 * from the final call is left in the guest registers, as the original leaves it. */
static void calc_rel_pos_and_advance_textbox_blink(u32 entity, u32 target) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(entity, target).relPos;
    u32 blinkAdvance = call_textbox_computeCursorBlinkAdvance_80315B8_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(relPos, 1, CURSOR_BLINK_PERIOD, 1, CURSOR_BLINK_PERIOD).blinkAdvance;
    /* Its results stay in the guest registers, so they are not read here. */
    call_chatbox_getCursorBlinkState_8031B7C_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(blinkAdvance);
}

/* battle_calcRelPosAndAdvanceTextboxBlink_8031C2A: 08031C2A-08031C42 THUMB
 * entity, target -> blink state (from the blink state call) */
Next battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(void) {
    calc_rel_pos_and_advance_textbox_blink(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiPointLeftOfLineSideTest_8031C42 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RelPosResult calc_rel_pos_to_target(u32 source, Rec_calc_rel_pos_to_target_target *target);
/* generated wrapper: battle_calcRelPosToTarget_803172E calls its typed function calc_rel_pos_to_target directly (C values, no guest registers) */
static inline u32 call_battle_calcRelPosToTarget_803172E_battle_aiPointLeftOfLineSideTest_8031C42(u32 source, u32 target) {
    return (u32)(uintptr_t)calc_rel_pos_to_target(source, G(Rec_calc_rel_pos_to_target_target, target)).r0;
}

PointLineTest math_point_left_of_line(const u32 *point, u32 y2, u32 y1, u32 x1, u32 x2);
/* generated wrapper: math_pointLeftOfLineTest_80315DC calls its typed function math_point_left_of_line directly (C values, no guest registers) */
static inline u32 call_math_pointLeftOfLineTest_80315DC_battle_aiPointLeftOfLineSideTest_8031C42(u32 point, u32 y2, u32 y1, u32 x1, u32 x2) {
    return math_point_left_of_line(G(u32, point), y2, y1, x1, x2).leftOfLine;
}

typedef struct { u32 r0, r5; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiPointLeftOfLineSideTest_8031C42;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiPointLeftOfLineSideTest_8031C42 call_chatbox_getCursorBlinkState_8031B7C_battle_aiPointLeftOfLineSideTest_8031C42(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiPointLeftOfLineSideTest_8031C42){ R0, R5 };
}

/* AI side-of-line check: take the position relative to the target, test which side of a
 * fixed line it falls on, and turn that test result into the final r0/r5 pair. */
static call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiPointLeftOfLineSideTest_8031C42 ai_point_left_of_line_side_test(u32 arg, u32 context) {
    u32 relative_pos = call_battle_calcRelPosToTarget_803172E_battle_aiPointLeftOfLineSideTest_8031C42(arg, context);

    /* Fixed line parameters for the test (passed in r2, r3, r4, r5). */
    u32 side = call_math_pointLeftOfLineTest_80315DC_battle_aiPointLeftOfLineSideTest_8031C42(relative_pos, 0, 0xE, 0xE, 0);

    return call_chatbox_getCursorBlinkState_8031B7C_battle_aiPointLeftOfLineSideTest_8031C42(side);
}

/* battle_aiPointLeftOfLineSideTest_8031C42(r0, r5) -> r0, r5 */
Next battle_aiPointLeftOfLineSideTest_8031C42(void) {
    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiPointLeftOfLineSideTest_8031C42 result = ai_point_left_of_line_side_test(R0, R5);
    R0 = result.r0;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── sub_8031C5A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 blink_visible, blink_state; } call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A call_chatbox_getCursorBlinkState_8031B7C_sub_8031C5A(u32 mode) {
    R0 = mode;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A){ R0, R5 };
}

/* chatbox_queryCursorBlinkVisible(): asks the chatbox for the cursor blink
 * state of cursor slot 1. The original saves and restores its return address
 * around the call, so the caller's return is left unchanged, which
 * RETURN_TO_CALLER() already does. */

typedef struct {
    u32 blink_visible;
    u32 blink_state;
} ChatboxBlinkResult_sub_8031C5A;

/* Ask the chatbox for the cursor blink state of cursor slot 1. */
static ChatboxBlinkResult_sub_8031C5A get_chatbox_cursor_blink_state_slot1(void) {
    call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A res =
        call_chatbox_getCursorBlinkState_8031B7C_sub_8031C5A(1);
    ChatboxBlinkResult_sub_8031C5A out;
    out.blink_visible = res.blink_visible;
    out.blink_state = res.blink_state;
    return out;
}

/* sub_8031C5A() -> blink_visible, blink_state (return address left unchanged) */
Next sub_8031C5A(void) {
    ChatboxBlinkResult_sub_8031C5A res = get_chatbox_cursor_blink_state_slot1();
    R0 = res.blink_visible;
    R5 = res.blink_state;
    RETURN_TO_CALLER();
}

/* ── battle_getCursorBlinkIfTargetOnNegativeSide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_battle_getCursorBlinkIfTargetOnNegativeSide;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_getCursorBlinkIfTargetOnNegativeSide call_battle_calcRelPosToTarget_803172E_battle_getCursorBlinkIfTargetOnNegativeSide(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_getCursorBlinkIfTargetOnNegativeSide){ R0 };
}

typedef struct { u32 side, edge_start_x, edge_start_y, edge_end_x, cross_a, cross_b; } call_math_pointCrossHalfPlaneTest_8031594_result_battle_getCursorBlinkIfTargetOnNegativeSide;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_battle_getCursorBlinkIfTargetOnNegativeSide call_math_pointCrossHalfPlaneTest_8031594_battle_getCursorBlinkIfTargetOnNegativeSide(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_battle_getCursorBlinkIfTargetOnNegativeSide){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, chatbox_aux; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_getCursorBlinkIfTargetOnNegativeSide;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_getCursorBlinkIfTargetOnNegativeSide call_chatbox_getCursorBlinkState_8031B7C_battle_getCursorBlinkIfTargetOnNegativeSide(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_getCursorBlinkIfTargetOnNegativeSide){ R0, R5 };
}

/* Half-plane test edge: runs from the start point to the end point. */
enum {
    HALF_PLANE_EDGE_START_X = 2,
    HALF_PLANE_EDGE_START_Y = 2,
    HALF_PLANE_EDGE_END_X = 0,
    HALF_PLANE_EDGE_END_Y = 0x10,
};

/* Cursor blink for a target on the negative side: relative position of the target,
 * a half-plane test against a fixed edge, then the blink state.
 * Returns the blink state. The chatbox call's second value is passed through
 * by the wrapper and is not returned here. */
static u32 cursor_blink_on_negative_side(u32 target, u32 position) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_getCursorBlinkIfTargetOnNegativeSide(target, position).rel_pos;
    u32 on_negative_side = call_math_pointCrossHalfPlaneTest_8031594_battle_getCursorBlinkIfTargetOnNegativeSide(
        rel_pos,
        HALF_PLANE_EDGE_START_X,
        HALF_PLANE_EDGE_START_Y,
        HALF_PLANE_EDGE_END_X,
        HALF_PLANE_EDGE_END_Y).side;
    return call_chatbox_getCursorBlinkState_8031B7C_battle_getCursorBlinkIfTargetOnNegativeSide(on_negative_side).blink_state;
}

/* battle_getCursorBlinkIfTargetOnNegativeSide (0x08031C64): target and position -> blink state */
Next battle_getCursorBlinkIfTargetOnNegativeSide(void) {
    R0 = cursor_blink_on_negative_side(R0, R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_renderBattleCursorStep_8031C7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_chatbox_renderBattleCursorStep_8031C7C;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_chatbox_renderBattleCursorStep_8031C7C call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_chatbox_renderBattleCursorStep_8031C7C){ R0 };
}

/* blinkMode: 1 if the blink advances this step, else 0. The scratch fields are
 * values the callee leaves in working registers; this step does not use them. */
typedef struct { u32 blinkMode; u32 scratchA, scratchB, scratchC, scratchD, scratchE; } call_textbox_computeCursorBlinkAdvance_80315B8_result_chatbox_renderBattleCursorStep_8031C7C;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_chatbox_renderBattleCursorStep_8031C7C call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_chatbox_renderBattleCursorStep_8031C7C){ R0, R2, R3, R4, R6, R7 };
}

/* blinkState: the blink visibility/state byte. blinkStateRef: the second value
 * the callee returns alongside it. */
typedef struct { u32 blinkState; u32 blinkStateRef; } call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C call_chatbox_getCursorBlinkState_8031B7C_chatbox_renderBattleCursorStep_8031C7C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C){ R0, R5 };
}

/* Fixed cursor geometry passed to the blink-advance step: size and span. */
enum {
    CURSOR_BLINK_SIZE = 0xE,
    CURSOR_BLINK_SPAN = 0x10,
};

/* Battle cursor step: position the cursor, advance its blink timer with fixed
 * cursor geometry, then read back the blink state. Returns that blink state. */
static call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C chatbox_render_battle_cursor_step(u32 target, u32 cursorArg) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(target, cursorArg).relPos;
    /* Cursor geometry: size, size, unused offset, span */
    u32 blinkMode = call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(relPos, CURSOR_BLINK_SIZE, CURSOR_BLINK_SIZE, 0, CURSOR_BLINK_SPAN).blinkMode;
    return call_chatbox_getCursorBlinkState_8031B7C_chatbox_renderBattleCursorStep_8031C7C(blinkMode);
}

/* chatbox_renderBattleCursorStep_8031C7C: r0 r5 -> r0 r5 */
Next chatbox_renderBattleCursorStep_8031C7C(void) {
    call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C blink = chatbox_render_battle_cursor_step(R0, R5);
    R0 = blink.blinkState;
    R5 = blink.blinkStateRef;
    RETURN_TO_CALLER();
}

/* ── battle_aiStorySub3_8031C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiStorySub3_8031C94;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiStorySub3_8031C94 call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiStorySub3_8031C94){ R0 };
}

typedef struct { u32 advanced, cursor_scratch_a, cursor_scratch_b, cursor_scratch_c, cursor_scratch_d, cursor_scratch_e; } call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_aiStorySub3_8031C94;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_aiStorySub3_8031C94 call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_aiStorySub3_8031C94){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, blink_flag; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94 call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94){ R0, R5 };
}

/* battle_aiStorySub3_8031C94: runs the relative-position calculation, advances the
 * textbox cursor blink with fixed parameters (mode 0, step 0x10, rate 2, count 2),
 * then reads the chatbox cursor blink state. The result is the chatbox's state and flag. */
typedef struct {
    u32 blink_state;
    u32 blink_flag;
} StoryBlinkResult;

static StoryBlinkResult ai_story_sub3_cursor_update(u32 target, u32 rel_arg) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(target, rel_arg).rel_pos;

    /* Fixed blink parameters passed to the textbox routine. */
    const u32 blink_mode = 0;
    const u32 blink_step = 0x10;
    const u32 blink_rate = 2;
    const u32 blink_count = 2;
    u32 advanced = call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(
        rel_pos, blink_mode, blink_step, blink_rate, blink_count).advanced;

    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94 state =
        call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(advanced);
    StoryBlinkResult result = { state.blink_state, state.blink_flag };
    return result;
}

/* battle_aiStorySub3_8031C94(r0 = target, r5 = rel_arg) -> r0, r5 */
Next battle_aiStorySub3_8031C94(void) {
    StoryBlinkResult result = ai_story_sub3_cursor_update(R0, R5);
    R0 = result.blink_state;
    R5 = result.blink_flag;
    RETURN_TO_CALLER();
}

/* ── sub_8031CAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_calcRelPosToTarget_803172E_result;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result call_battle_calcRelPosToTarget_803172E_sub_8031CAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result){ R0 };
}

typedef struct { u32 r0, r2, r3, r4, r6, r7; } call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031CAC;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031CAC call_math_pointCrossHalfPlaneTest_8031594_sub_8031CAC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031CAC){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r0, r5; } call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031CAC;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031CAC call_chatbox_getCursorBlinkState_8031B7C_sub_8031CAC(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031CAC){ R0, R5 };
}

/* Test the target's relative position and update the cursor blink state. */
static void update_target_cursor_blink(u32 target, u32 object) {
    u32 relativePos = call_battle_calcRelPosToTarget_803172E_sub_8031CAC(target, object).r0;
    u32 side = call_math_pointCrossHalfPlaneTest_8031594_sub_8031CAC(relativePos, 0, 16, 14, 14).r0;
    call_chatbox_getCursorBlinkState_8031B7C_sub_8031CAC(side);
}

Next sub_8031CAC(void) {
    update_target_cursor_blink(R0, R5);
    RETURN_TO_CALLER();
}
