/*
 * menu/title_screen.c
 * The title screen with its menu: new game and continue.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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

/* resetPaletteScratch_802F2C8() */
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

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 music_game_state_tick(u32 r0_in, u32 r2_in);
/* generated wrapper: musicGameState_8000784 calls its typed function music_game_state_tick directly (C values, no guest registers) */
static inline void call_musicGameState_8000784(u32 r0_in, u32 r2_in) {
    music_game_state_tick(r0_in, r2_in);
}

u32 load_gfx_anim_list(u32 *gfxAnimList);

u32 load_and_check_save_info(u32 kept_second, u32 kept_third, u32 caller_return);

bool init_and_verify_work_area(void);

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

enum {
    TITLE_OVERLAY_PALETTE_ENTRY = 0xB,
    TITLE_LCD_CONTROL = 0x1140,
    TITLE_FADE_IN_FROM_BLACK = 0xC, /* screen fade type */
    TITLE_FADE_IN_STEP = 0xFF,
    TITLE_STATE_MAIN_MENU = 4,
    SAVE_CHECK_STACK_WORD = 0
};

/* Title screen state: layout as this function uses it, each member at its oStartScreen offset. */
typedef union {
    struct {
        u8 pad_before_State[oStartScreen_State];
        u8 State;
    };
    struct {
        u8 pad_before_HasSaveData[oStartScreen_HasSaveData];
        u8 HasSaveData;
    };
    struct {
        u8 pad_before_NumIcons[oStartScreen_NumIcons];
        u8 NumIcons;
    };
    struct {
        u8 pad_before_AchievmentFlags[oStartScreen_AchievmentFlags];
        u16 AchievmentFlags;
    };
    struct {
        u8 pad_before_CurrCursorPos[oStartScreen_CurrCursorPos];
        u8 CurrCursorPos;
    };
    struct {
        u8 pad_before_NumChoices[oStartScreen_NumChoices];
        u8 NumChoices;
    };
    struct {
        u8 pad_before_SpriteIndex[oStartScreen_SpriteIndex];
        u8 SpriteIndex;
    };
} StartScreenRecord;

/* Set up the title screen's video and animations, fade in, and build the main menu cursor. */
static void init_start_screen_gfx(StartScreenRecord *screen, u32 *gfx_anim_list, u32 screen_address,
                                  u32 return_address) {
    call_toolkit_applyOverlayPalette_80015FC(TITLE_OVERLAY_PALETTE_ENTRY);
    call_SetRenderInfoLCDControl(TITLE_LCD_CONTROL);
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    call_startScreen_initGfx_802FCC0();

    ScreenFadeResult fade = set_screen_fade(TITLE_FADE_IN_FROM_BLACK, TITLE_FADE_IN_STEP, 0);
    call_musicGameState_8000784(fade.fade_index, fade.fade_params);
    load_gfx_anim_list(gfx_anim_list);

    /* Advance to the start menu with no saved game selected yet. */
    screen->State = TITLE_STATE_MAIN_MENU;
    screen->HasSaveData = 0;

    /* The save check only stacks its second word, so a fixed zero stands in for it. */
    load_and_check_save_info(screen_address, SAVE_CHECK_STACK_WORD, return_address);

    if (!init_and_verify_work_area()) {
        /* Enable Continue and load the saved achievement icons. */
        screen->HasSaveData = 1;

        call_GetTitleScreenIconCount_result icons = call_GetTitleScreenIconCount();
        screen->NumIcons = icons.count;
        screen->AchievmentFlags = icons.bitmask;
    }

    /* Default to Continue when available, otherwise New Game. */
    u8 cursor = screen->HasSaveData != 0;
    u8 numChoices = 1 + cursor;
    if (!call_startScreen_TstZero()) {
        numChoices++;
    }

    screen->CurrCursorPos = cursor;
    screen->NumChoices = numChoices;
    screen->SpriteIndex = 0;
}

Next startScreen_initGfx_802F574(void) {
    u32 saved_r4 = R4, screen = R5, return_address = LR;
    init_start_screen_gfx(G(StartScreenRecord, screen), G(u32, A_pt_802F5F0), screen, return_address);
    R4 = saved_r4;
    R5 = screen;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── startscreen_802F60C ── */
void trigger_start_screen_render(StartScreenStateRecord *start_screen);

enum { START_SCREEN_STEP_RENDER = 0 };

/* Run the start screen's current step. Its step table off_802F620 has a single entry. */
static void run_start_screen_step(StartScreenStateRecord *start_screen) {
    switch (start_screen->Substate) {
    case START_SCREEN_STEP_RENDER:
        trigger_start_screen_render(start_screen);
        break;
    default: /* past the table: never stored */
        break;
    }
}

/* startscreen_802F60C(r5 = start screen) */
Next startscreen_802F60C(void) {
    run_start_screen_step(G(StartScreenStateRecord, R5));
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
void update_start_screen_fade(TitleMenuState *menu);
void update_start_screen_countdown(StartScreen *screen);
void update_and_render_start_screen(StartScreen *screen);
void load_title_blob(void);
void leave_title_screen(StartScreen *screen);
void init_title_screen(StartScreen *screen);

/* Run the step of the title screen, whose number is the byte offset of its handler. */
static void run_title_screen_step(StartScreen *screen) {
    switch (screen->JumpTableOff_01) {
    case TITLE_STEP_INIT:
        init_title_screen(screen);
        break;
    case TITLE_STEP_FADE:
        update_start_screen_fade((TitleMenuState *)screen);
        break;
    case TITLE_STEP_COUNTDOWN:
        update_start_screen_countdown(screen);
        break;
    case TITLE_STEP_MENU:
        update_and_render_start_screen(screen);
        break;
    case TITLE_STEP_LEAVE:
        leave_title_screen(screen);
        break;
    default:
        break; /* past the table */
    }
    load_title_blob();
}

/* startScreen_RunStateHandler_802F63C(r5 = start screen) */
Next startScreen_RunStateHandler_802F63C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_title_screen_step(G(StartScreen, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── startScreen_init_802F668 ── */
void copy_start_screen_bg_tiles(void);
u32 apply_overlay_palette(u32 entry_index);
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
SoundQueueFlags set_bg_music(u32 indicator, u32 request_arg);

enum {
    TITLE_SHOWN_FRAMES = 0xA46,
    TITLE_OVERLAY_PALETTE = 0xA,
    TITLE_PICTURE_LCD_CONTROL = 0x1340,
    TITLE_FADE_IN = 8,
    TITLE_FADE_SPEED = 0x10
};

/* Show the title picture and start its time limit. */
void init_title_screen(StartScreen *screen) {
    screen->Unk_0E = 0;
    screen->Unk_0F = 0;
    screen->LogoShowTimer = TITLE_SHOWN_FRAMES;
    set_bg_music(1, 0);
    apply_overlay_palette(TITLE_OVERLAY_PALETTE);
    set_render_info_lcd_control_SetRenderInfoLCDControl(TITLE_PICTURE_LCD_CONTROL);
    screen->Unk_06 = 0;
    copy_start_screen_bg_tiles();
    set_screen_fade(TITLE_FADE_IN, TITLE_FADE_SPEED, 0);
    screen->JumpTableOff_01 = TITLE_STEP_FADE;
}

/* startScreen_init_802F668(r5 = start screen) */
Next startScreen_init_802F668(void) {
    u32 saved_r5 = R5;
    init_title_screen(G(StartScreen, R5));
    R5 = saved_r5;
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

/* Title menu substate 4: once the screen fade has finished, move on to the next substate. */
void update_start_screen_fade(TitleMenuState *menu) {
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
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_802F6B2(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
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
    u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_onStartPressBeginTransition_802F7E8);
    return (call_menu_onStartPressBeginTransition_802F7E8_result){R8, R9, R10, R11, R12};
}

void run_periodic_script_list(void);
/* generated wrapper: sub_802F88E calls its typed function run_periodic_script_list directly (C values, no guest registers) */
static inline void call_sub_802F88E(void) {
    run_periodic_script_list();
}

void update_start_screen_countdown(StartScreen *screen) {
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
    call_menu_onStartPressBeginTransition_802F7E8((u32)(uintptr_t)screen);
    call_sub_802F88E();
}

Next sub_802F6B2(void) {
    update_start_screen_countdown(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_UpdateAndRenderFrame_802F704 ── */
void handle_menu_selection(StartScreen *menu, u32 soundArg);
u32 update_start_screen_frame(StartScreenFrameState *screen);

/* Advance the start screen by one frame: handle the menu input, then redraw the screen. */
void update_and_render_start_screen(StartScreen *screen) {
    handle_menu_selection(screen, 0);
    update_start_screen_frame((StartScreenFrameState *)screen);
}

Next startScreen_UpdateAndRenderFrame_802F704(void) {
    update_and_render_start_screen(G(StartScreen, R5));
    RETURN_TO_CALLER();
}

/* ── startScreen_update_802F710 ── */
u32 update_start_screen_frame(StartScreenFrameState *screen);
u32 screen_fade_active_flag(void);
void clear_egfx_anim_states(void);
void clear_ePalette20097a0(void);
LogoInitResult logo_screen_begin(u8 state);
void reset_comm_hardware(void);
void zero_fill_keep_byte(void);
void clear_word_200AD04(void);
u32 reset_state_for_new_battle(u32 battleType);
u32 store_second_halfword(u16 value);
u32 init_start_screen_animation_control(void);

enum {
    START_STATE_NEXT = 0xC, /* byte offset of the state that follows a choice */
    TITLE_RESTART_VALUE = 0xF0
};

/* Leave the title screen once it has faded out: to the next state after a choice, or back to the logos if the player waited
 * too long, which is when the timer is 0. */
void leave_title_screen(StartScreen *screen) {
    bool chosen = screen->LogoShowTimer != 0;

    if (chosen) {
        update_start_screen_frame((StartScreenFrameState *)screen);
    }
    if (screen_fade_active_flag() == 1) {
        return;
    }
    if (chosen) {
        screen->JumpTableOff_00 = START_STATE_NEXT;
        screen->JumpTableOff_01 = 0;
        return;
    }
    clear_egfx_anim_states();
    clear_ePalette20097a0();
    logo_screen_begin(0);
    reset_comm_hardware();
    zero_fill_keep_byte();
    clear_word_200AD04();
    reset_state_for_new_battle(0);
    store_second_halfword(TITLE_RESTART_VALUE);
    init_start_screen_animation_control();
}

/* startScreen_update_802F710(r5 = start screen) */
Next startScreen_update_802F710(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    leave_title_screen(G(StartScreen, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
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

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_802F81C(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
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
/* Fields of the title screen state; layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 PlayOamSequence; /* nonzero: also play the selected item's OAM sequence */
    u8 pad_03[3];
    u8 CursorFrame; /* frame of the cursor animation */
    u8 FrameTimer;
    u8 SelectedItem; /* menu item the cursor points at */
} StartScreenAnimRecord;

enum { CURSOR_ANIM_FRAMES = 18, FRAME_TIMER_PERIOD = 64 };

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
    StartScreenAnimRecord *anim = (StartScreenAnimRecord *)screen;

    /* Advance the cursor animation and the frame timer, both wrapping to 0. */
    u32 frame = anim->CursorFrame + 1;
    if (frame >= CURSOR_ANIM_FRAMES) {
        frame = 0;
    }
    anim->CursorFrame = frame;

    u32 timer = anim->FrameTimer + 1;
    if (timer >= FRAME_TIMER_PERIOD) {
        timer = 0;
    }
    anim->FrameTimer = timer;

    /* Draw the cursor at the selected item and submit that item's OAM set. */
    u16 attr2 = byte_802F970[anim->CursorFrame];
    u32 attr01 = byte_802F960[anim->SelectedItem];
    call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, 0, 0);
    call_sprite_submitOamSet_802F994(anim->SelectedItem);

    if (anim->PlayOamSequence != 0) {
        call_playOamSeq_802F9EC(anim->SelectedItem);
    }

    if (call_notZero_eByte200AD04()) {
        call_startScreen_TstZero_startScreen_updateFrame_802F8D8();
    }

    /* Process start screen triggers and flagged effects in order. */
    u32 screenAddress = (uintptr_t)screen;
    call_startScreen_runTriggerHandler_802FC9C(screenAddress);
    call_startScreen_playFlaggedSfx_802FC70(screenAddress);
    call_startScreen_playSoundIfFlagSet_802FB64(screenAddress);
    call_startScreen_fadeOutUpdateIfFlag40_802FB90(screenAddress);
    call_startScreen_dispatchIfFlag20_802FBB4(screenAddress);
    call_startScreen_playSoundIfFlagSet_802FBD8(screenAddress);
    call_startScreen_printTextIfFlag3_802FBFC(screenAddress);
    call_startScreen_onStatusBit2_802FC28(screenAddress);
    call_startScreen_playSfxIfFlagSet_802FC4C(screenAddress);

    return screenAddress;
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
void load_title_blob(void) {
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
    /*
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
CopyListResult process_copy_list(const CopyListEntry *entry);
void zero_fill_bg_tile_id_blocks(void);

/* Clear VRAM, load the start screen graphics and palettes, then zero the BG tile ID blocks. */
void init_start_screen_gfx_startScreen_initGfx_802FCC0(void) {
    zero_fill_vram_zeroFillVRAM();
    /* The asset list is not empty, so the two carry-over values are never passed through. */
    process_copy_list(initRefs_802FCD8);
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
void copy_start_screen_bg_tiles(void) {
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
