/*
 * menu/records_screen.c
 * The screen of navi records and best times.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_getPlayerCurState_8137884 ── */
/* battle_getPlayerCurState_8137884: returns the current state byte for the player
 * at the given index, read from the player state table.
 * Result is zero-extended to 32 bits. */
u32 battle_getPlayerCurState(u32 playerIndex) {
    return unk_20018EC[playerIndex];
}

/* battle_getPlayerCurState_8137884(r0 = player index) -> r0 */
Next battle_getPlayerCurState_8137884(void) {
    R0 = battle_getPlayerCurState(R0);
    RETURN_TO_CALLER();
}

/* ── get_sChipEntryAt ── */
enum {
    S_CHIP_ENTRY_SIZE = 0x3C /* bytes per S-Chip table entry */
};

/* Address of S-Chip table entry `index`, counted from the table base,
 * which the toolkit holds. */
u32 s_chip_entry_address(u32 index) {
    u32 table_base = (uintptr_t)eToolkit.S_Chip_2002178_Ptr;
    return index * S_CHIP_ENTRY_SIZE + table_base;
}

/* get_sChipEntryAt(r0 = index) -> r0 = entry address */
Next get_sChipEntryAt(void) {
    R0 = s_chip_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── battle_runStateHandler ── */
ScreenFadeResult init_round_state(SubMenu *menu, u8 *anim_table);
void run_prompt_state_and_entities(SubMenu *submenu, u32 sound_param, u32 *last_row, u32 *wrap);
u32 screen_fade_frame(SubMenu *menu, u32 summon_first, u32 summon_third, u32 summon_fourth, u32 *flags_remaining,
                      u32 *flag_byte_address);
EStructLastValues update_estruct_sprites(void);
void queue_extra_summon_and_animate(SubMenu *menu);

/* Selectors of off_81378C8 (a byte offset; the ROM words, in order: 0x081378d5, 0x08137965, 0x08137a7d). */
enum {
    RUN_BATTLE_INIT_ROUND_STATE = 0,
    RUN_SUBMENU_RUN_PROMPT_FRAME_UPDATE = 4,
    RUN_BATTLE_CLEAN_UP_SUBMENU_AFTER_FADE = 8,
};

/* Run the handler of the current menu state. The selector is a byte offset into the handler table. */
u32 battle_run_state_handler_for_unit(SubMenu *menu, u32 sound_param, u32 summon_first, u32 summon_third,
                                      u32 summon_fourth) {
    /* what the handlers leave in these is not read after the call */
    u32 flags_remaining = sound_param;
    u32 flag_byte_address = 0;
    u32 last_row = 0; /* what the prompt leaves in these is not read after the call */
    u32 wrap = 0;
    switch (menu->JumpOffset01) {
    case RUN_BATTLE_INIT_ROUND_STATE:
        init_round_state(menu, (u8 *)(uintptr_t)A_dword_81378A0);
        return 0;
    case RUN_SUBMENU_RUN_PROMPT_FRAME_UPDATE:
        run_prompt_state_and_entities(menu, sound_param, &last_row, &wrap);
        update_estruct_sprites();
        queue_extra_summon_and_animate(menu);
        return 0;
    case RUN_BATTLE_CLEAN_UP_SUBMENU_AFTER_FADE:
        return screen_fade_frame(menu, summon_first, summon_third, summon_fourth, &flags_remaining, &flag_byte_address);
    default: /* past the handler table */
        return 0;
    }
}

/* battle_runStateHandler(r5 = menu) */
Next battle_runStateHandler(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R0 = battle_run_state_handler_for_unit(G(SubMenu, R5), R2, R4, R6, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_initRoundState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_battle_initRoundState(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_battle_initRoundState(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_battle_initRoundState(void) {
    zero_fill_bg_tile_id_blocks();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_battle_initRoundState(void) {
    reset_entity_records();
}

void battle_refreshTimeDisplayBg(SubMenu *object);
/* generated wrapper: battle_refreshTimeDisplayBg_8137E4C calls its typed function battle_refreshTimeDisplayBg directly (C values, no guest registers) */
static inline u32 call_battle_refreshTimeDisplayBg_8137E4C(SubMenu *object) {
    battle_refreshTimeDisplayBg(object);
    return (u32)(uintptr_t)object;
}

u32 apply_overlay_palette(u32 entry_index);
void load_navi_background(void);
ClearedFlags clear_event_flag_range_from_immediate(u32 flag_high, u32 flag_low, u32 flag_count);
u32 gather_flagged_text_ids(void);
void render_navi_chip_name_tiles(SubMenu *chip_info);
void chatbox_render_text_entry(SubMenu *entryAddr);
void render_char_glyph(SubMenu *charObj);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    BATTLE_OVERLAY_PALETTE = 0x10,   /* overlay palette entry used by the battle round */
    SUBMENU_STATE_KEEP_FLAGS = 0x18, /* submenu state in which the round flags are kept */
    ROUND_FLAGS_FIRST_HIGH = 0,      /* first event flag to clear, as two bytes */
    ROUND_FLAGS_FIRST_LOW = 0xBF,
    ROUND_FLAGS_COUNT = 0x12,
    ROUND_DISPLAY_CONTROL = 0x1F40, /* LCD control value for the round screen */
    SCROLL_OFFSET_COUNT = 6,        /* background scroll halfwords to reset */
    ROUND_START_STATE = 4,
    ANIM_TABLE_FIRST_ENTRY = 0,
    ROUND_FADE_IN = 8, /* screen fade id */
    ROUND_FADE_TIMER = 0x10
};

/* The background scroll part of the render info, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x10];
    u16 ScrollOffsets[SCROLL_OFFSET_COUNT];
} RoundScrollRecord;

/* Start a battle round: clear the graphics buffers, load the Navi background and
 * UI text, set the starting battle state, and fade the screen in.
 * Returns what starting the fade left behind. */
ScreenFadeResult init_round_state(SubMenu *menu, u8 *anim_table) {
    call_zeroFillVRAM_battle_initRoundState();
    call_ZeroFill_byte_3001960_battle_initRoundState();
    call_ZeroFillGFX30025c0_battle_initRoundState();
    apply_overlay_palette(BATTLE_OVERLAY_PALETTE);
    call_battle_resetEStructRecords_8046664_battle_initRoundState();
    load_navi_background();

    menu->SubStateOffset = 0;

    if (sSubmenu.idx_00 != SUBMENU_STATE_KEEP_FLAGS) {
        clear_event_flag_range_from_immediate(ROUND_FLAGS_FIRST_HIGH, ROUND_FLAGS_FIRST_LOW, ROUND_FLAGS_COUNT);
    }

    menu->EntryCount = gather_flagged_text_ids();

    /* Render the chip names, text boxes, time display and character glyph. */
    render_navi_chip_name_tiles(menu);
    chatbox_render_text_entry(menu);
    call_battle_refreshTimeDisplayBg_8137E4C(menu);
    render_char_glyph(menu);

    /* Set up the display and reset the background scroll. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = ROUND_DISPLAY_CONTROL;
    RoundScrollRecord *scroll = (RoundScrollRecord *)render_info;
    for (u32 i = 0; i < SCROLL_OFFSET_COUNT; i++) {
        scroll->ScrollOffsets[i] = 0;
    }

    menu->JumpOffset01 = ROUND_START_STATE;
    menu->JumpOffset02 = 0;

    /* Read the first animation table entry; pack its index and value into one byte. */
    anim_table_read_result anim = read_anim_table_byte(ANIM_TABLE_FIRST_ENTRY, anim_table);
    u32 packed = anim.index | (anim.byte << 4);
    menu->SubStateOffset = packed;
    menu->YesNoCursor = packed;
    menu->PaletteStep = packed;

    /* Fade the screen in. */
    return set_screen_fade(ROUND_FADE_IN, ROUND_FADE_TIMER, ANIM_TABLE_FIRST_ENTRY);
}

/* battle_initRoundState: 081378D4-08137964 THUMB, bn6f asm36.s:16748 */
Next battle_initRoundState(void) {
    /* The original pops r4-r7 back to their entry values. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ScreenFadeResult fade = init_round_state(G(SubMenu, R5), G(u8, A_dword_81378A0));
    R0 = 0, R2 = fade.fade_params, R3 = fade.slot_offset;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_runPromptFrameUpdate ── */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
void queue_extra_summon_and_animate(SubMenu *menu);
u32 advance_state_when_fade_ends(SubMenu *submenu);
PromptInputOutcome process_prompt_input(SubMenu *submenu, u32 sound_param, u32 status, u32 lastRow, u32 wrap);
void run_scene_step_and_copy(SubMenu *chatbox);

/* Byte offsets into the prompt's table of state handlers. */
enum { PROMPT_STATE_WAIT_FOR_FADE = 0, PROMPT_STATE_HANDLE_INPUT = 4, PROMPT_STATE_RUN_CHATBOX = 8 };

/* First half of a submenu prompt frame: run the current state handler, then the
 * battle entity updates. last_row and wrap change when the cursor routine ran. */
void run_prompt_state_and_entities(SubMenu *submenu, u32 sound_param, u32 *last_row, u32 *wrap) {
    PromptInputOutcome input;

    switch (submenu->JumpOffset02) {
    case PROMPT_STATE_WAIT_FOR_FADE:
        advance_state_when_fade_ends(submenu);
        break;
    case PROMPT_STATE_HANDLE_INPUT:
        input = process_prompt_input(submenu, sound_param, 0, *last_row, *wrap);
        *last_row = input.lastRow;
        *wrap = input.wrap;
        break;
    case PROMPT_STATE_RUN_CHATBOX:
        run_scene_step_and_copy(submenu);
        break;
    default: /* past the handler table: not a valid state */
        break;
    }

    run_all_update_handlers();
}

/* Second half of the frame: update the sprites, then queue the extra summon
 * sprite and its animation. */
static void run_prompt_sprites(SubMenu *menu) {
    update_estruct_sprites();
    queue_extra_summon_and_animate(menu);
}

/* submenu_runPromptFrameUpdate: returns 0. */
Next submenu_runPromptFrameUpdate(void) {
    u32 submenu = R5, savedR4 = R4, savedR6 = R6, savedR7 = R7, savedR8 = R8;
    u32 savedR9 = R9, savedR12 = R12;
    run_prompt_state_and_entities(G(SubMenu, submenu), R2, &savedR9, &savedR12);
    run_prompt_sprites(G(SubMenu, submenu));
    R4 = savedR4, R5 = submenu, R6 = savedR6, R7 = savedR7;
    R8 = savedR8, R9 = savedR9, R12 = savedR12;
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── submenu_advanceStateWhenFadeEnds_8137990 ── */
u32 screen_fade_active_flag(void);

enum {
    FADE_RUNNING = 1,           /* screen_fade_active_flag: the fade is still in progress */
    SUBMENU_STEP_AFTER_FADE = 4 /* submenu state to continue with once the fade has ended */
};

/* Once the screen fade has finished, move the submenu state machine on to its next step.
 * Returns the fade's active flag. */
u32 advance_state_when_fade_ends(SubMenu *submenu) {
    u32 fade_active = screen_fade_active_flag();

    if (fade_active != FADE_RUNNING) {
        submenu->JumpOffset02 = SUBMENU_STEP_AFTER_FADE;
    }
    return fade_active;
}

Next submenu_advanceStateWhenFadeEnds_8137990(void) {
    u32 fade_active = advance_state_when_fade_ends(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_handleConfirmCancelCursorInput ── */
enum {
    EVENT_CONFIRM_LOCKED_HIGH = 0x17, /* event flag 0x1710, as two bytes: confirm is ignored while set */
    EVENT_CONFIRM_LOCKED_LOW = 0x10,
    SUBMENU_STEP_SELECTED = 8, /* submenu step entered once an entry is confirmed */
    SUBMENU_STATE_EXIT = 8,    /* submenu state that closes the submenu */
    EXIT_FADE_TYPE = 0xC,      /* screen fade used when leaving the submenu */
    EXIT_FADE_SPEED = 0x10,
    LAST_CURSOR_OPTION = 7 /* the option count given to the cursor routine is capped here */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_submenu_handleConfirmCancelCursorInput(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_handleConfirmCancelCursorInput(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

u32 show_selected_fastest_time(SubMenu *menu_entry, u32 *conversion_out_a, u32 *conversion_out_b);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_submenu_handleConfirmCancelCursorInput(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_submenu_handleConfirmCancelCursorInput(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);

void render_navi_chip_name_tiles(SubMenu *chip_info);

void chatbox_render_text_entry(SubMenu *entryAddr);
/* generated wrapper: chatbox_renderTextEntry calls its typed function chatbox_render_text_entry directly (C values, no guest registers) */
static inline void call_chatbox_renderTextEntry_submenu_handleConfirmCancelCursorInput(SubMenu *entryAddr) {
    chatbox_render_text_entry(entryAddr);
}

void battle_refreshTimeDisplayBg(SubMenu *object);
/* generated wrapper: battle_refreshTimeDisplayBg_8137E4C calls its typed function battle_refreshTimeDisplayBg directly (C values, no guest registers) */
static inline void call_battle_refreshTimeDisplayBg_8137E4C_submenu_handleConfirmCancelCursorInput(SubMenu *object) {
    battle_refreshTimeDisplayBg(object);
}

void render_char_glyph(SubMenu *charObj);
/* generated wrapper: sprite_renderCharGlyph calls its typed function render_char_glyph directly (C values, no guest registers) */
static inline void call_sprite_renderCharGlyph_submenu_handleConfirmCancelCursorInput(SubMenu *charObj) {
    render_char_glyph(charObj);
}

/* Handles confirm (A) and cancel (B) in the submenu, then moves the cursor otherwise.
 * The values passed in are returned on the paths that do not produce new ones.
 * What the fade and redraw routines leave behind is not part of the status. */
PromptInputOutcome process_prompt_input(SubMenu *submenu, u32 sound_param, u32 status, u32 lastRow, u32 wrap) {
    PromptInputOutcome result = {status, lastRow, wrap};

    /* Confirm is ignored while the lock event flag is set. */
    bool event_set = !call_TestEventFlagFromImmediate_submenu_handleConfirmCancelCursorInput(EVENT_CONFIRM_LOCKED_HIGH,
                                                                                             EVENT_CONFIRM_LOCKED_LOW);

    if (!event_set && !call_IsButtonPressed_submenu_handleConfirmCancelCursorInput(JOYPAD_A)) {
        /* A pressed: a fastest-time entry that can't be used plays the error sound. */
        u32 second_conversion = 0;
        u32 refused = show_selected_fastest_time(submenu, &sound_param, &second_conversion);

        if (refused == 0) {
            /* Selection accepted: play the select sound and mark the submenu state. */
            call_PlaySoundEffect_submenu_handleConfirmCancelCursorInput(SOUND_MENU_SELECT, sound_param);
            submenu->JumpOffset02 = SUBMENU_STEP_SELECTED;
            result.status = SUBMENU_STEP_SELECTED;
            return result;
        }

        sound_param = call_PlaySoundEffect_submenu_handleConfirmCancelCursorInput(SOUND_CANT_JACK_IN, sound_param);
    }

    /* B pressed: close the submenu and fade the screen out. */
    if (!call_IsButtonPressed_submenu_handleConfirmCancelCursorInput(JOYPAD_B)) {
        submenu->JumpOffset01 = SUBMENU_STATE_EXIT;
        submenu->JumpOffset02 = 0;
        call_PlaySoundEffect_submenu_handleConfirmCancelCursorInput(SOUND_EXIT_SUBMENU, sound_param);
        call_SetScreenFade_submenu_handleConfirmCancelCursorInput(EXIT_FADE_TYPE, EXIT_FADE_SPEED);
        return result;
    }

    /* Neither button: move the cursor or adjust the value from the held D-pad input. */
    u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;
    u32 options = submenu->NextIndex;
    if (options >= LAST_CURSOR_OPTION) {
        options = LAST_CURSOR_OPTION;
    }

    MenuCursorResult menu = adjust_menu_cursor(held, options, 0, 0, (u8 *)submenu);
    result.status = menu.moved;
    result.lastRow = menu.lastRow;
    result.wrap = menu.wrap;
    if (menu.moved == 0) {
        return result;
    }

    /* The cursor moved: redraw the submenu. */
    render_navi_chip_name_tiles(submenu);
    call_chatbox_renderTextEntry_submenu_handleConfirmCancelCursorInput(submenu);
    call_battle_refreshTimeDisplayBg_8137E4C_submenu_handleConfirmCancelCursorInput(submenu);
    call_sprite_renderCharGlyph_submenu_handleConfirmCancelCursorInput(submenu);
    return result;
}

void handle_confirm_cancel_cursor_input(SubMenu *submenu, u32 sound_param) {
    process_prompt_input(submenu, sound_param, 0, 0, 0);
}

Next submenu_handleConfirmCancelCursorInput(void) {
    PromptInputOutcome result = process_prompt_input(G(SubMenu, R5), R2, R0, R9, R12);
    R0 = result.status;
    R9 = result.lastRow;
    R12 = result.wrap;
    RETURN_TO_CALLER();
}

/* ── chatbox_runSceneStepAndCopy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    u32 result;
    bool z;
} call_chatbox_mask_eFlags2009F38_result_chatbox_runSceneStepAndCopy;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_runSceneStepAndCopy
call_chatbox_mask_eFlags2009F38_chatbox_runSceneStepAndCopy(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_runSceneStepAndCopy){result, result == 0};
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_chatbox_runSceneStepAndCopy(void) {
    return chatbox_get_state();
}

void render_navi_chip_name_tiles(SubMenu *chip_info);
/* generated wrapper: t4_renderNaviChipNameTiles calls its typed function render_navi_chip_name_tiles directly (C values, no guest registers) */
static inline void call_t4_renderNaviChipNameTiles_chatbox_runSceneStepAndCopy(SubMenu *chip_info) {
    render_navi_chip_name_tiles(chip_info);
}

void chatbox_render_text_entry(SubMenu *entryAddr);
/* generated wrapper: chatbox_renderTextEntry calls its typed function chatbox_render_text_entry directly (C values, no guest registers) */
static inline void call_chatbox_renderTextEntry_chatbox_runSceneStepAndCopy(SubMenu *entryAddr) {
    chatbox_render_text_entry(entryAddr);
}

void battle_refreshTimeDisplayBg(SubMenu *object);
/* generated wrapper: battle_refreshTimeDisplayBg_8137E4C calls its typed function battle_refreshTimeDisplayBg directly (C values, no guest registers) */
static inline void call_battle_refreshTimeDisplayBg_8137E4C_chatbox_runSceneStepAndCopy(SubMenu *object) {
    battle_refreshTimeDisplayBg(object);
}

void render_char_glyph(SubMenu *charObj);
/* generated wrapper: sprite_renderCharGlyph calls its typed function render_char_glyph directly (C values, no guest registers) */
static inline void call_sprite_renderCharGlyph_chatbox_runSceneStepAndCopy(SubMenu *charObj) {
    render_char_glyph(charObj);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_chatbox_runSceneStepAndCopy(void) {
    hide_chatbox_visible();
}

enum {
    CHATBOX_FLAG_REQUIRED_TO_RUN = 0x80,  /* nothing happens while this is clear */
    CHATBOX_FLAG_SKIP_TO_FINISH = 0x08,   /* finish the step without redrawing */
    CHATBOX_FLAG_REQUIRED_TO_DRAW = 0x20, /* wait while this is clear */
    SCENE_STEP_DONE = 4                   /* step byte once the scene step is finished */
};

/* Copy one best-time entry into the display buffer. The index comes from a byte table
 * selected by the menu's current cursor pair. */
static void copy_best_time_entry(const SubMenu *menu) {
    u32 row_sum = menu->CursorA + menu->CursorB;
    /* the table holds byte offsets of halfword entries; each row uses the second byte of its pair */
    u32 entry_offset = unk_201CF00[(row_sum << 1) + 1];
    unk_20018C0[entry_offset >> 1] = battleBestTimes[entry_offset >> 1];
}

/* Shared exit: hide the chatbox and mark the step as done. */
static void finish_step(SubMenu *menu) {
    call_chatbox_8040818_chatbox_runSceneStepAndCopy();
    menu->JumpOffset02 = SCENE_STEP_DONE;
}

/* Advance the chatbox one scene step. */
void run_scene_step_and_copy(SubMenu *chatbox) {
    SubMenu *menu = chatbox;
    call_chatbox_mask_eFlags2009F38_result_chatbox_runSceneStepAndCopy gate =
        call_chatbox_mask_eFlags2009F38_chatbox_runSceneStepAndCopy(CHATBOX_FLAG_REQUIRED_TO_RUN);
    if (gate.z) {
        return;
    }

    if (!call_chatbox_mask_eFlags2009F38_chatbox_runSceneStepAndCopy(CHATBOX_FLAG_SKIP_TO_FINISH).z) {
        finish_step(menu);
        return;
    }

    gate = call_chatbox_mask_eFlags2009F38_chatbox_runSceneStepAndCopy(CHATBOX_FLAG_REQUIRED_TO_DRAW);
    if (gate.z) {
        return;
    }

    if (call_chatbox_GetState_8045F4C_chatbox_runSceneStepAndCopy() != 0) {
        copy_best_time_entry(menu);
        call_t4_renderNaviChipNameTiles_chatbox_runSceneStepAndCopy(chatbox);
        call_chatbox_renderTextEntry_chatbox_runSceneStepAndCopy(chatbox);
        call_battle_refreshTimeDisplayBg_8137E4C_chatbox_runSceneStepAndCopy(chatbox);
        call_sprite_renderCharGlyph_chatbox_runSceneStepAndCopy(chatbox);
    }
    finish_step(menu);
}

Next chatbox_runSceneStepAndCopy(void) {
    run_scene_step_and_copy(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_cleanUpSubmenuAfterFade_8137A7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_all_update_handlers(void);
/* generated wrapper: entity_runAllUpdateHandlers_80465BC calls its typed function run_all_update_handlers directly (C values, no guest registers) */
static inline void call_entity_runAllUpdateHandlers_80465BC_sub_8137A7C(void) {
    run_all_update_handlers();
}

EStructLastValues update_estruct_sprites(void);

void queue_extra_summon_and_animate(SubMenu *menu);

u32 screen_fade_active_flag(void);

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_sub_8137A7C(void) {
    hide_chatbox_visible();
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_sub_8137A7C(u32 mask) {
    clear_eflags_bits(mask);
}

ClearedFlags clear_event_flag_range_from_immediate(u32 flag_high, u32 flag_low, u32 flag_count);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8137A7C(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

enum {
    FADE_STILL_ACTIVE = 1,         /* screen fade slot flag while the fade runs */
    CHATBOX_EFLAG_DIALOGUE = 0x40, /* chatbox flag bit dropped when the chatbox is hidden */
    CLEARED_FLAGS_HIGH = 0,        /* first event flag of the run cleared after the fade */
    CLEARED_FLAGS_LOW = 0xBF,
    CLEARED_FLAGS_COUNT = 0x13,
    GATE_FLAG_HIGH = 0x17, /* event flag 0x1710 */
    GATE_FLAG_LOW = 0x10,
    SUBMENU_BUFFER_SIZE = 0x80,
    SUBMENU_STATE_AFTER_FADE = 0x0C
};

/* One frame of the screen-fade completion handler. Keeps the sprites updating and waits for the fade.
 * Then it hides the chatbox and clears a run of event flags. Returns 1 if the gate event flag was set
 * (and clears it). Otherwise it zero-fills the submenu buffer, sets the menu state and returns 0.
 * flags_remaining is only written once the fade is over; flag_byte_address is always written. */
u32 screen_fade_frame(SubMenu *menu, u32 summon_first, u32 summon_third, u32 summon_fourth, u32 *flags_remaining,
                      u32 *flag_byte_address) {
    call_entity_runAllUpdateHandlers_80465BC_sub_8137A7C();
    update_estruct_sprites();
    queue_extra_summon_and_animate(menu);

    /* Wait while the screen is still fading. */
    if (screen_fade_active_flag() == FADE_STILL_ACTIVE) {
        *flag_byte_address = 0;
        return 0;
    }

    call_chatbox_8040818_sub_8137A7C();
    call_chatbox_clear_eFlags2009F38_sub_8137A7C(CHATBOX_EFLAG_DIALOGUE);

    ClearedFlags cleared =
        clear_event_flag_range_from_immediate(CLEARED_FLAGS_HIGH, CLEARED_FLAGS_LOW, CLEARED_FLAGS_COUNT);
    *flags_remaining = cleared.remaining;

    /* Gate flag set: consume it and report 1. */
    EventFlagByte gate = story_flag_test_from_immediate(GATE_FLAG_HIGH, GATE_FLAG_LOW);
    if ((gate.value & gate.mask) != 0) {
        *flag_byte_address = story_flag_clear_from_immediate(GATE_FLAG_HIGH, GATE_FLAG_LOW).address;
        return 1;
    }

    /* Gate flag clear: reset the submenu buffer and set the menu state. */
    *flag_byte_address = gate.address;
    call_ZeroFillByWord_sub_8137A7C((uintptr_t)eToolkit.SubmenuPtr, SUBMENU_BUFFER_SIZE);
    menu->idx_00 = SUBMENU_STATE_AFTER_FADE;
    return 0;
}

/* battle_cleanUpSubmenuAfterFade_8137A7C: r0 = 1 if the gate flag was consumed, else 0. */
Next battle_cleanUpSubmenuAfterFade_8137A7C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    R0 = screen_fade_frame(G(SubMenu, R5), R4, R6, R7, &R2, &R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_loadNaviBackground ── */
KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);

void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_battle_loadTileGridByNavi_8123300(u32 bank_table, u8 *dest_buf, u32 *out_buf) {
    decompress_navi_graphic(G(u32, bank_table), dest_buf, out_buf);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_battle_loadNaviBackground(u32 start_col, u32 start_row, u32 block_index,
                                                                      u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    INIT_REF_TABLE_WORDS = 12, /* size of the background's record table */
    RECORD_COPIED_WORDS = 2,   /* words of each record that are copied unchanged */
    BACKGROUND_TILE_BLOCK = 1,
    SCREEN_WIDTH_TILES = 30,
    SCREEN_HEIGHT_TILES = 20
};

/* Fill the init-refs buffer for the navi background. Each record of the table is a
 * (key, table index) pair followed by two words. For each record, store the entry
 * looked up by the key, then copy the two words through. A zero word ends the list. */
static void build_navi_init_refs(void) {
    u32 in = 0;
    u32 out = 0;

    do {
        u32 key = off_8137B6C[in++];
        u32 table_index = off_8137B6C[in++];

        /* The last four arguments are only handed back by the lookup and are not used here. */
        eDecompInitRefsBuffer[out++] = find_key_entry(key, table_index, 0, 0, 0, 0).value;

        for (u32 word = 0; word < RECORD_COPIED_WORDS; word++) {
            eDecompInitRefsBuffer[out++] = off_8137B6C[in++];
        }
    } while (in < INIT_REF_TABLE_WORDS);

    eDecompInitRefsBuffer[out] = 0;
}

/* Build the init-refs list, decompress the navi background graphics and tile data,
 * load the tile grid, then copy the 30x20 tile grid as tile block 1 at the origin. */
void load_navi_background(void) {
    build_navi_init_refs();

    /* The last two arguments of the list loader only come back in its result, which is not used here. */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)off_8137BA4);

    call_battle_loadTileGridByNavi_8123300(A_off_8137B2C, eTextScript201BF00, (u32 *)eDecompBuffer2013A00);

    call_CopyBackgroundTiles_battle_loadNaviBackground(0, 0, BACKGROUND_TILE_BLOCK, A_eTextScript201BA00,
                                                       SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES);
}

/* battle_loadNaviBackground: 08137ACC-08137BF0. The original pushes and pops r4-r7,
 * and the callees may overwrite those registers, so the entry values are restored
 * here before returning. */
Next battle_loadNaviBackground(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    load_navi_background();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_gatherFlaggedTextIds ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_gatherFlaggedTextIds(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_gatherFlaggedTextIds(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* battle_gatherFlaggedTextIds: 08137BF0-08137D20 THUMB, bn6f asm36.s:17117
 *
 * Clears a 36-byte buffer, then walks 18 table entries. An entry is recorded
 * when either of its two event flags is set. Each recorded entry writes two
 * bytes: its text id (low byte of the base id minus 0x100) and a second byte
 * from a parallel table. Returns the number of recorded entries.
 */

#define TEXT_FLAG_TABLE_A  byte_8137C4C /* 18 x u32 event flag ids */
#define TEXT_FLAG_TABLE_B  byte_8137C9C /* 18 x u32 event flag ids */
#define TEXT_BASE_ID_TABLE byte_8137CE8 /* 18 x u16 base text ids */
#define TEXT_SECOND_TABLE  byte_8137D0C /* 18 x u8 second bytes */
#define TEXT_ENTRY_COUNT   18
#define TEXT_ENTRY_BYTES   2 /* text id, then second byte */
#define TEXT_BUFFER        A_unk_201CF00
#define TEXT_BUFFER_BYTES  0x24
#define TEXT_ID_BIAS       0x100

/* TestEventFlag: the flag is set when Z is clear. */
static bool event_flag_is_set(u32 flag) {
    return !call_TestEventFlag_battle_gatherFlaggedTextIds(flag);
}

u32 gather_flagged_text_ids(void) {
    u32 count = 0; /* entries recorded so far */

    call_ZeroFillByWord_battle_gatherFlaggedTextIds(TEXT_BUFFER, TEXT_BUFFER_BYTES);

    for (u32 i = 0; i < TEXT_ENTRY_COUNT; i++) {
        u32 flag_a = TEXT_FLAG_TABLE_A[i];
        u32 flag_b = TEXT_FLAG_TABLE_B[i];

        /* Record the entry if either flag is set. */
        bool flagged = event_flag_is_set(flag_a) || event_flag_is_set(flag_b);
        if (!flagged) {
            continue;
        }

        u32 dest = TEXT_ENTRY_BYTES * count;
        u32 base_id = TEXT_BASE_ID_TABLE[i];

        unk_201CF00[dest] = (base_id - TEXT_ID_BIAS) & 0xFF;
        unk_201CF00[dest + 1] = TEXT_SECOND_TABLE[i];
        count++;
    }

    return count;
}

/* battle_gatherFlaggedTextIds(void) -> r0 = number of recorded entries. */
Next battle_gatherFlaggedTextIds(void) {
    R0 = gather_flagged_text_ids();
    RETURN_TO_CALLER();
}

/* ── t4_renderNaviChipNameTiles ── */
void zero_fill_halfwords(u32 dest, u32 size);
void draw_navi_chip_name_tiles(u32 first_chip, const u8 *chip_list, u16 *tiles, u32 palette);
void copy_navi_chip_name_to_bg(u32 j, u32 i, u32 tile_ids);

enum {
    NAME_TILES_SIZE = 0xE0, /* bytes of the name tile buffer that are cleared */
    NAME_TILES_PALETTE = 7,
    NAME_BG_OFFSET_J = 2, /* position of the name on the background layer */
    NAME_BG_OFFSET_I = 4
};

/* Clears the navi chip name tile buffer, draws the chip's name into it,
 * then copies the result to the background layer. */
void render_navi_chip_name_tiles(SubMenu *chip_info) {
    zero_fill_halfwords(A_byte_2017A00, NAME_TILES_SIZE);
    draw_navi_chip_name_tiles(chip_info->CursorB, (const u8 *)(uintptr_t)A_unk_201CF00,
                              (u16 *)(uintptr_t)A_byte_2017A00, NAME_TILES_PALETTE);
    copy_navi_chip_name_to_bg(NAME_BG_OFFSET_J, NAME_BG_OFFSET_I, A_byte_2017A00);
}

/* t4_renderNaviChipNameTiles(r5 = chip info pointer).
 * No results. The original pops r4-r7 on return, so they are restored to their entry values. */
Next t4_renderNaviChipNameTiles(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_navi_chip_name_tiles(G(SubMenu, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t4_drawNaviChipNameTiles ── */
struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out, u32 base, s32 slot_count);

enum {
    NAVI_CHIP_NAME_ROWS = 7,
    NAVI_CHIP_NAME_WIDTH = 8,
    NAVI_CHIP_NAME_TILE = 0x200, /* first tile of the names */
    NAVI_CHIP_PALETTE_SHIFT = 12
};

/* One chip of the list; layout as this function uses it. */
typedef struct {
    u8 ChipId; /* 0 leaves the row empty */
    u8 pad_01;
} NaviChipListEntry;

/* Draw the names of seven chips of the list, from first_chip on. Each name takes two rows
 * of tiles, the upper halves and then the lower ones. */
void draw_navi_chip_name_tiles(u32 first_chip, const u8 *chip_list, u16 *tiles, u32 palette) {
    const NaviChipListEntry *chips = &((const NaviChipListEntry *)chip_list)[first_chip];
    u32 tile_flags = (palette << NAVI_CHIP_PALETTE_SHIFT) | NAVI_CHIP_NAME_TILE;
    u16 *upper = tiles;
    u16 *lower = tiles + NAVI_CHIP_NAME_WIDTH;

    for (u32 row = 0; row < NAVI_CHIP_NAME_ROWS; row++) {
        u32 chip_id = chips[row].ChipId;
        if (chip_id != 0) {
            /* The name table holds halfword offsets from its own start. */
            const u8 *name = (const u8 *)TextScriptNaviChipNames + TextScriptNaviChipNames[chip_id];
            u32 drawn = encode_string_table(name, upper, lower, tile_flags, NAVI_CHIP_NAME_WIDTH).entries;
            upper += drawn;
            lower += drawn;
        }
        upper += NAVI_CHIP_NAME_WIDTH;
        lower += NAVI_CHIP_NAME_WIDTH;
    }
}

/* t4_drawNaviChipNameTiles(r0 = first chip, r1 = chip list, r2 = tiles, r3 = palette) */
Next t4_drawNaviChipNameTiles(void) {
    draw_navi_chip_name_tiles(R0, G(u8, R1), G(u16, R2), R3);
    RETURN_TO_CALLER();
}

/* ── t4_copyNaviChipNameToBg ── */
enum {
    NAVI_NAME_TILE_BLOCK = 2, /* background tile block the name is drawn into */
    NAVI_NAME_WIDTH = 8,      /* size of the name's tile rectangle, in tiles */
    NAVI_NAME_HEIGHT = 14
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_t4_copyNaviChipNameToBg(u32 start_col, u32 start_row, u32 block_index,
                                                                    u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Draws a Navi chip name: copies its prepared rectangle of tile IDs into the
 * name's background tile block, starting at the given column and row. */
void copy_navi_chip_name_to_bg(u32 j, u32 i, u32 tile_ids) {
    call_CopyBackgroundTiles_t4_copyNaviChipNameToBg(j, i, NAVI_NAME_TILE_BLOCK, tile_ids, NAVI_NAME_WIDTH,
                                                     NAVI_NAME_HEIGHT);
}

/* t4_copyNaviChipNameToBg(r0 = column, r1 = row, r2 = tile_ids) -> -
 * The original pushes and pops r4 and r5, so their values are saved and restored here. */
Next t4_copyNaviChipNameToBg(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_navi_chip_name_to_bg(R0, R1, R2);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderTextEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_chatbox_renderTextEntry(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

void draw_best_time_rows(u32 firstEntry, u8 *entryFlags, u32 rowDest, u32 palette);
/* generated wrapper: battle_drawBestTimeRows_8137DE4 calls its typed function draw_best_time_rows directly (C values, no guest registers) */
static inline void call_sub_8137DE4(u32 firstEntry, u8 *entryFlags, u32 rowDest, u32 palette) {
    draw_best_time_rows(firstEntry, entryFlags, rowDest, palette);
}

void copy_text_window_tiles(u32 j, u32 i, u16 *tileIds);
/* generated wrapper: chatbox_copyTextWindowTiles calls its typed function copy_text_window_tiles directly (C values, no guest registers) */
static inline void call_chatbox_copyTextWindowTiles(u32 j, u32 i, u32 tileIds) {
    copy_text_window_tiles(j, i, G(u16, tileIds));
}

enum {
    TEXT_BUFFER_SIZE = 0xE0, /* bytes of the text work buffer that get cleared */
    TIME_ROW_PALETTE = 7,    /* palette of the drawn best-time rows */
    TEXT_WINDOW_TILE_X = 10, /* tile position of the text window */
    TEXT_WINDOW_TILE_Y = 4
};

/* chatbox_renderTextEntry: 08137DB4-08137DE4 THUMB, bn6f asm36.s:17296.
 * Clears the text buffer, draws the best-time rows starting at the menu's
 * selected entry into it, then places the text window on screen. */
void chatbox_render_text_entry(SubMenu *entryAddr) {
    call_ZeroFillByHalfword_chatbox_renderTextEntry(A_unk_2017AE0, TEXT_BUFFER_SIZE);

    u16 firstEntry = entryAddr->CursorB;
    call_sub_8137DE4(firstEntry, unk_201CF00, A_unk_2017AE0, TIME_ROW_PALETTE);

    call_chatbox_copyTextWindowTiles(TEXT_WINDOW_TILE_X, TEXT_WINDOW_TILE_Y, A_unk_2017AE0);
}

Next chatbox_renderTextEntry(void) {
    chatbox_render_text_entry(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_drawBestTimeRows_8137DE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_indexed_time_bcd(u32 slot, u16 *time_table);
/* generated wrapper: get_indexedTimeBcd calls its typed function get_indexed_time_bcd directly (C values, no guest registers) */
static inline u32 call_get_indexedTimeBcd_sub_8137DE4(u32 slot, u32 time_table) {
    return get_indexed_time_bcd(slot, (u16 *)(uintptr_t)time_table);
}

void fill_pair_table(u32 base, u16 *out_a, u16 *out_b, u32 value);
/* generated wrapper: battle_writeBcdTimeTiles_8137F08 calls its typed function fill_pair_table directly (C values, no guest registers) */
static inline void call_sub_8137F08_sub_8137DE4(u32 base, u16 *out_a, u16 *out_b, u32 value) {
    fill_pair_table(base, out_a, out_b, value);
}

#define BEST_TIME_ROWS        7
#define BEST_TIME_TILE_BASE   0x200 /* first tile number used for the digits */
#define BEST_TIME_ROW_STRIDE  0x1C  /* destination advance from one row to the next */
#define BEST_TIME_SECOND_PART 0x0E  /* offset of a row's second destination from its first */
#define BEST_TIME_ENTRY_SIZE  2     /* bytes per entry, in the flag list and as the time lookup offset */

/* Draw the best battle times for seven consecutive entries, one per row.
 * An entry whose flag byte is zero leaves its row empty. */
void draw_best_time_rows(u32 firstEntry, u8 *entryFlags, u32 rowDest, u32 palette) {
    u32 tileAttr = (palette << 12) | BEST_TIME_TILE_BASE;
    u32 entryOffset = firstEntry << 1;
    const u8 *flag = entryFlags + entryOffset;
    u32 secondDest = rowDest + BEST_TIME_SECOND_PART;

    for (s32 row = 0; row < BEST_TIME_ROWS; row++) {
        if (*flag != 0) {
            u32 timeBcd = call_get_indexedTimeBcd_sub_8137DE4(entryOffset, A_battleBestTimes);
            call_sub_8137F08_sub_8137DE4(tileAttr, (u16 *)rowDest, (u16 *)secondDest, timeBcd);
        }
        flag += BEST_TIME_ENTRY_SIZE;
        entryOffset += BEST_TIME_ENTRY_SIZE;
        rowDest += BEST_TIME_ROW_STRIDE;
        secondDest += BEST_TIME_ROW_STRIDE;
    }
}

/* Entry point: first entry, entry flag list, first row destination, palette. */
Next battle_drawBestTimeRows_8137DE4(void) {
    draw_best_time_rows(R0, G(u8, R1), R2, R3);
    RETURN_TO_CALLER();
}

/* ── chatbox_copyTextWindowTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_chatbox_copyTextWindowTiles(u32 start_col, u32 start_row, u32 block_index,
                                                                        u16 *tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
}

enum {
    TEXT_WINDOW_TILE_BLOCK = 2, /* 32x32 background tile block that holds the text window */
    TEXT_WINDOW_WIDTH = 7,      /* size of the window's tile rectangle, in tiles */
    TEXT_WINDOW_HEIGHT = 14
};

/* Copy the tile ids of the chatbox's text window into its background tile block,
 * with the top left corner at the given tile position. */
void copy_text_window_tiles(u32 startColumn, u32 startRow, u16 *tileIds) {
    call_CopyBackgroundTiles_chatbox_copyTextWindowTiles(startColumn, startRow, TEXT_WINDOW_TILE_BLOCK, tileIds,
                                                         TEXT_WINDOW_WIDTH, TEXT_WINDOW_HEIGHT);
}

/* chatbox_copyTextWindowTiles(r0 = start column, r1 = start row, r2 = tile ids)
 * The original leaves r4 and r5 as they were on entry. */
Next chatbox_copyTextWindowTiles(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    copy_text_window_tiles(R0, R1, G(u16, R2));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_refreshTimeDisplayBg_8137E4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_battle_refreshTimeDisplayBg_8137E4C(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

void render_time_bcd_digits(u32 first_entry, u8 *enabled_list, u16 *position, u32 palette_a, u32 palette_b);
/* generated wrapper: battle_renderTimeBcdDigits calls its typed function render_time_bcd_digits directly (C values, no guest registers) */
static inline void call_battle_renderTimeBcdDigits(u32 first_entry, u8 *enabled_list, u16 *position, u32 palette_a,
                                                   u32 palette_b) {
    render_time_bcd_digits(first_entry, enabled_list, position, palette_a, palette_b);
}

void copy_bg_tiles_to_block2(u32 j, u32 i, u16 *tile_ids);
/* generated wrapper: copy_bgTilesToBlock2 calls its typed function copy_bg_tiles_to_block2 directly (C values, no guest registers) */
static inline void call_copy_bgTilesToBlock2(u32 j, u32 i, u32 tile_ids) {
    copy_bg_tiles_to_block2(j, i, G(u16, tile_ids));
}

enum {
    TIME_TILE_BUFFER_SIZE = 0xE0, /* bytes cleared before the digits are drawn */
    TIME_DIGIT_PALETTE_A = 7,
    TIME_DIGIT_PALETTE_B = 8,
    TIME_TILES_COLUMN = 0x12, /* where the time goes in BG block 2 */
    TIME_TILES_ROW = 4
};

/* Redraw the battle time display's BG tiles: clear the tile buffer, render the
 * BCD digits of the object's time value into it, then copy the tiles to BG
 * block 2. */
void battle_refreshTimeDisplayBg(SubMenu *object) {
    u32 time_tile_buffer = A_unk_2017BA4;

    call_ZeroFillByHalfword_battle_refreshTimeDisplayBg_8137E4C(time_tile_buffer, TIME_TILE_BUFFER_SIZE);

    /* this screen keeps the time to show in CursorB */
    u32 time = object->CursorB;
    call_battle_renderTimeBcdDigits(time, unk_201CF00, time_display_tiles, TIME_DIGIT_PALETTE_A, TIME_DIGIT_PALETTE_B);

    call_copy_bgTilesToBlock2(TIME_TILES_COLUMN, TIME_TILES_ROW, time_tile_buffer);
}

/* battle_refreshTimeDisplayBg_8137E4C(r5 = object)
 * The digit renderer clobbers r4, but the original pushes and pops it, so the
 * adapter restores r4 from its value on entry. */
Next battle_refreshTimeDisplayBg_8137E4C(void) {
    u32 savedR4 = R4;
    battle_refreshTimeDisplayBg(G(SubMenu, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_renderTimeBcdDigits ── */
u32 get_indexed_time_bcd(u32 slot, u16 *time_table);
u32 select_digit_by_story_flag(u32 plain_value, u32 flagged_value, u32 slot);
void fill_pair_table(u32 base, u16 *out_a, u16 *out_b, u32 value);

enum {
    TIME_DIGIT_COUNT = 7,
    TIME_ENTRY_SIZE = 2,            /* bytes per time entry */
    TIME_DIGIT_SPACING_CELLS = 0xE, /* tile cells between digit positions */
    TIME_DIGIT_ROW_CELLS = 7,       /* second position is this many cells past the first */
    TIME_DIGIT_TILE = 0x200
};

/* Draw the digits of a battle time display. Each entry is 2 bytes apart, starting at
 * first_entry; a digit is drawn only if its byte in the enabled list is non-zero. */
void render_time_bcd_digits(u32 first_entry, u8 *enabled_list, u16 *position, u32 palette_a, u32 palette_b) {
    u32 attr_a = (palette_a << 12) | TIME_DIGIT_TILE;
    u32 attr_b = (palette_b << 12) | TIME_DIGIT_TILE;
    u32 slot = first_entry << 1;
    const u8 *enabled = enabled_list + slot;
    u16 *tiles = position;
    u16 *second_tiles = tiles + TIME_DIGIT_ROW_CELLS;
    s32 digit;

    for (digit = 0; digit < TIME_DIGIT_COUNT; digit++) {
        if (*enabled != 0) {
            u32 time_bcd = get_indexed_time_bcd(slot, unk_20018C0);
            u32 tile_attr = select_digit_by_story_flag(attr_a, attr_b, slot);
            fill_pair_table(tile_attr, tiles, second_tiles, time_bcd);
        }
        enabled += TIME_ENTRY_SIZE;
        slot += TIME_ENTRY_SIZE;
        tiles += TIME_DIGIT_SPACING_CELLS;
        second_tiles += TIME_DIGIT_SPACING_CELLS;
    }
}

/* battle_renderTimeBcdDigits(r0 = first entry, r1 = enabled list, r2 = position,
 *                            r3 = palette A, r4 = palette B) */
Next battle_renderTimeBcdDigits(void) {
    render_time_bcd_digits(R0, G(u8, R1), G(u16, R2), R3, R4);
    RETURN_TO_CALLER();
}

/* ── copy_bgTilesToBlock2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_copy_bgTilesToBlock2(u32 start_col, u32 start_row, u32 block_index,
                                                                 u16 *tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
}

/* Tile-block layout used for the copy: block index 2 of the 32x32 tile blocks,
 * a 7 x 14 region of tile ids. */
enum { BG_TILE_BLOCK_32X32 = 2, BG_BLOCK_J_SIZE = 7, BG_BLOCK_I_SIZE = 14 };

/* Copy a 7 x 14 block of tile ids into background tile block 2 at (j, i).
 * Nothing is returned; the original leaves no results. The callee overwrites
 * r4 and r5 with its own size arguments, so the adapter restores them. */
void copy_bg_tiles_to_block2(u32 j, u32 i, u16 *tile_ids) {
    call_CopyBackgroundTiles_copy_bgTilesToBlock2(j, i, BG_TILE_BLOCK_32X32, tile_ids, BG_BLOCK_J_SIZE,
                                                  BG_BLOCK_I_SIZE);
}

/* copy_bgTilesToBlock2(r0 = j, r1 = i, r2 = tileIds) -> - */
Next copy_bgTilesToBlock2(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_bg_tiles_to_block2(R0, R1, G(u16, R2));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── get_indexedTimeBcd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in);
/* generated wrapper: memory_bcd_8000D84 calls its typed function playtime_to_bcd directly (C values, no guest registers) */
static inline u32 call_memory_bcd_8000D84_get_indexedTimeBcd(u32 frames) {
    return playtime_to_bcd(frames, 0, 0).packed;
}

/* memory_bcd_8000D84 (wrapper) converts the 16-bit value to BCD. */

/* Reads the selector byte that follows the slot's position in unk_201CF00, picks
 * the 16-bit time counter at that byte offset in the table, and returns it as
 * packed-BCD time. */
u32 get_indexed_time_bcd(u32 slot, u16 *time_table) {
    u8 selector = unk_201CF00[slot + 1];
    u16 frames = *(u16 *)((u8 *)time_table + selector);
    return call_memory_bcd_8000D84_get_indexedTimeBcd(frames);
}

/* get_indexedTimeBcd: slot and time table in, packed-BCD time out. */
Next get_indexedTimeBcd(void) {
    R0 = get_indexed_time_bcd(R0, G(u16, R1));
    RETURN_TO_CALLER();
}

/* ── battle_writeBcdTimeTiles_8137F08 ── */
enum {
    BCD_TIME_LIMIT = 0x95999,
    TIME_SEPARATOR_GLYPH = 0x9B,
    TIME_OVERFLOW_GLYPH = 0x98,
    TIME_CELL_COUNT = 7,
    FIRST_SEPARATOR_CELL = 1,
    SECOND_SEPARATOR_CELL = 4,
    FIRST_DIGIT_SHIFT = 16,
    TIME_DIGIT_BITS = 4,
    TIME_DIGIT_MASK = 0xF,
    TILES_PER_GLYPH = 2
};

/* Write a time as seven cells (five BCD digits and two separators), each a pair
 * of consecutive tiles split between the two tile buffers.
 * Times above the display limit use the overflow glyph for every digit. */
static void write_bcd_time_tiles(u32 base, u16 *first_tiles, u16 *second_tiles, u32 value) {
    u32 shift = FIRST_DIGIT_SHIFT;

    for (u32 cell = 0; cell < TIME_CELL_COUNT; ++cell) {
        u32 glyph;

        if (cell == FIRST_SEPARATOR_CELL || cell == SECOND_SEPARATOR_CELL) {
            glyph = TIME_SEPARATOR_GLYPH;
        } else if ((s32)value > BCD_TIME_LIMIT) {
            glyph = TIME_OVERFLOW_GLYPH;
        } else {
            glyph = ((value >> shift) & TIME_DIGIT_MASK) + 1;
            shift -= TIME_DIGIT_BITS;
        }

        u32 tile = base + glyph * TILES_PER_GLYPH;
        first_tiles[cell] = tile;
        second_tiles[cell] = tile + 1;
    }
}

/* Shared by both battle time displays, which pass their tile buffers as addresses. */
void fill_pair_table(u32 base, u16 *out_a, u16 *out_b, u32 value) {
    write_bcd_time_tiles(base, out_a, out_b, value);
}

Next battle_writeBcdTimeTiles_8137F08(void) {
    write_bcd_time_tiles(R0, G(u16, R1), G(u16, R2), R3);
    RETURN_TO_CALLER();
}

/* ── sprite_renderCharGlyph ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_sprite_renderCharGlyph(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

void render_glyph_stack7(u32 first_index, const GlyphStackEntry *entries, u16 *tiles, u32 palette);
/* generated wrapper: sprite_renderGlyphStack7 calls its typed function render_glyph_stack7 directly (C values, no guest registers) */
static inline void call_sprite_renderGlyphStack7(u32 first_index, u32 entries, u32 tiles, u32 palette) {
    render_glyph_stack7(first_index, G(GlyphStackEntry, entries), G(u16, tiles), palette);
}

CopyTilesResult copy_glyph_tiles_3x14(u32 start_col, u32 start_row, u16 *tile_ids_addr);
/* generated wrapper: sprite_copyGlyphTiles3x14 calls its typed function copy_glyph_tiles_3x14 directly (C values, no guest registers) */
static inline void call_sprite_copyGlyphTiles3x14(u32 start_col, u32 start_row, u32 tile_ids_addr) {
    copy_glyph_tiles_3x14(start_col, start_row, G(u16, tile_ids_addr));
}

enum {
    GLYPH_BLOCK_COLUMNS = 3,
    GLYPH_BLOCK_ROWS = 14,
    GLYPH_TILE_IDS_SIZE = GLYPH_BLOCK_COLUMNS * GLYPH_BLOCK_ROWS * sizeof(u16),
    GLYPH_PALETTE = 7,
    GLYPH_BLOCK_START_COLUMN = 0x1A,
    GLYPH_BLOCK_START_ROW = 4
};

/* Renders the glyphs for a submenu: clears the glyph tile-id buffer, draws the
 * glyph stack starting at the submenu's CursorB entry, then copies the 3x14 tile
 * block. Callers see what the tile copy leaves behind. */
void render_char_glyph(SubMenu *charObj) {
    call_ZeroFillByHalfword_sprite_renderCharGlyph(A_unk_2017C68, GLYPH_TILE_IDS_SIZE);
    u32 first_glyph_index = charObj->CursorB;
    call_sprite_renderGlyphStack7(first_glyph_index, A_unk_201CF00, A_unk_2017C68, GLYPH_PALETTE);
    call_sprite_copyGlyphTiles3x14(GLYPH_BLOCK_START_COLUMN, GLYPH_BLOCK_START_ROW, A_unk_2017C68);
}

/* sprite_renderCharGlyph: r5 = char object. Outputs r0..r3 and nz/c/v are the
 * values left by sprite_copyGlyphTiles3x14, which this adapter does not touch. */
Next sprite_renderCharGlyph(void) {
    render_char_glyph(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_renderGlyphStack7 ── */
u32 lookup_chip_scale_bcd(u32 table_offset);
void write_packed_index_tables(u32 base, u16 *tableA, u16 *tableB, u32 packed);

/* One line of the glyph stack; layout as this function uses it. */

enum {
    GLYPH_STACK_COUNT = 7,
    DIGIT_TILE_BASE = 0x200, /* tile number bits shared by every written entry */
    DIGITS_PER_ROW = 3,      /* halfwords in the top row, and in the bottom row */
    HALFWORDS_PER_LINE = 6   /* top row followed by bottom row */
};

/* Draws up to seven stacked numbers, one per present entry of the list, starting at
 * entry first_index. Each number is the chip value looked up for the entry's glyph,
 * in BCD, written as a top and a bottom row of three tile entries. An absent entry
 * leaves its place in the buffer untouched. `palette` goes into the top bits of each
 * tile entry. */
void render_glyph_stack7(u32 first_index, const GlyphStackEntry *entries, u16 *tiles, u32 palette) {
    u32 attr = (palette << 12) | DIGIT_TILE_BASE;
    const GlyphStackEntry *entry = &entries[first_index];

    for (u32 i = 0; i < GLYPH_STACK_COUNT; i++) {
        u16 *top_row = tiles + HALFWORDS_PER_LINE * i;
        u16 *bottom_row = tiles + DIGITS_PER_ROW + HALFWORDS_PER_LINE * i;

        if (entry->present != 0) {
            u32 table_offset = entry->glyph_index << 1;
            u32 digits = lookup_chip_scale_bcd(table_offset);
            write_packed_index_tables(attr, top_row, bottom_row, digits);
        }
        entry++;
    }
}

/* sprite_renderGlyphStack7(r0 = first index, r1 = text table, r2 = tile buffer, r3 = palette) */
Next sprite_renderGlyphStack7(void) {
    render_glyph_stack7(R0, G(GlyphStackEntry, R1), G(u16, R2), R3);
    RETURN_TO_CALLER();
}

/* ── sprite_writeDigitHalfwordPairs_8137FDC ── */
/* Layout of the number being drawn: three BCD digits, one hex nibble each. Each digit's
 * glyph uses a pair of consecutive tiles. */
enum { DIGIT_COUNT = 3, DIGIT_BITS = 4, DIGIT_MASK = 0xF, TILES_PER_DIGIT = 2 };

/* Writes the tile pair for each of the three digits of `digits`, high digit first.
 * A digit's glyph number is digit + 1, or 0 for a leading zero.
 * Entry i of firstTiles gets baseTile + 2*glyph, and the matching entry of
 * secondTiles gets one more than that. */
void write_packed_index_tables(u32 baseTile, u16 *firstTiles, u16 *secondTiles, u32 digits) {
    u32 lastGlyph = 0; /* glyph of the last digit that was not a leading zero */
    for (u32 i = 0; i < DIGIT_COUNT; i++) {
        u32 shift = DIGIT_BITS * (DIGIT_COUNT - 1) - DIGIT_BITS * i; /* high digit first */
        u32 digitGlyph = ((digits >> shift) & DIGIT_MASK) + 1;
        u32 glyph;
        if (digitGlyph == 1 && lastGlyph == 0) {
            glyph = 0; /* leading zero */
        } else {
            lastGlyph = digitGlyph;
            glyph = digitGlyph;
        }
        u16 tile = baseTile + TILES_PER_DIGIT * glyph;
        firstTiles[i] = tile;
        secondTiles[i] = tile + 1;
    }
}

/* sprite_writeDigitHalfwordPairs_8137FDC(r0 = base tile, r1 = first tile array, r2 = second tile array, r3 = BCD digits)
 * No register outputs. */
Next sprite_writeDigitHalfwordPairs_8137FDC(void) {
    write_packed_index_tables(R0, G(u16, R1), G(u16, R2), R3);
    RETURN_TO_CALLER();
}

/* ── chip_getTableEntryScaleOrRawBcd_813802C ── */
u32 chip_scale_or_raw(u32 chip_id);
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

/* Looks up a chip ID in the table by its byte offset (a halfword load, so the offset is even),
 * takes that chip's scale or raw value and returns it as packed BCD.
 * The converter's extra inputs only feed results that are not used here. */
u32 lookup_chip_scale_bcd(u32 table_offset) {
    u32 chip_id = byte_8138040[table_offset / sizeof(u16)];
    u32 scale = chip_scale_or_raw(chip_id);
    return bcd_convert_memory_bcdConvert(scale, 0, 0).packed_digits;
}

/* chip_getTableEntryScaleOrRawBcd_813802C(r0 = table byte offset, lr = return address) -> r0 */
Next chip_getTableEntryScaleOrRawBcd_813802C(void) {
    R0 = lookup_chip_scale_bcd(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_copyGlyphTiles3x14 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    GLYPH_TILE_BLOCK = 2, /* background tile block the glyph is drawn into */
    GLYPH_WIDTH_TILES = 3,
    GLYPH_HEIGHT_TILES = 14
};

/* sprite_copyGlyphTiles3x14: copy a 3x14 block of glyph tiles into background tile block 2.
 * start_col and start_row are the origin in the block; tile_ids_addr is the glyph tile ID list. */
CopyTilesResult copy_glyph_tiles_3x14(u32 start_col, u32 start_row, u16 *tile_ids_addr) {
    return copy_background_tile_block(start_col, start_row, GLYPH_TILE_BLOCK, tile_ids_addr, GLYPH_WIDTH_TILES,
                                      GLYPH_HEIGHT_TILES);
}

/* The original preserves r4 and r5 (push/pop), so the adapter writes the entry values back. */
Next sprite_copyGlyphTiles3x14(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = copy_glyph_tiles_3x14(R0, R1, G(u16, R2));
    R2 = copy.offset;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_queueExtraSummon ── */
void queue_anim_step(u32 x, u32 y, u32 line_offset, u32 anim_offset, SubMenu *menu, const u16 *tiles, u32 extra_attr,
                     u8 *anim_table);

/* Where the extra summon sprite goes, and its animation. */
enum { EXTRA_SUMMON_X = 0x80, EXTRA_SUMMON_Y = 0x18, EXTRA_SUMMON_ANIM = 0xD };

/* Queue the extra summon sprite, only while the object's halfword at +0x24 is nonzero. */
void queue_extra_summon(Rec_queue_extra_summon_object *object) {
    if (object->unk_24 != 0) {
        queue_anim_step(EXTRA_SUMMON_X, EXTRA_SUMMON_Y, 0, EXTRA_SUMMON_ANIM, (SubMenu *)object,
                        (const u16 *)(uintptr_t)A_byte_81378AC, 0, (u8 *)(uintptr_t)A_dword_81378A0);
    }
}

/* sprite_queueExtraSummon(r5 = object); r4-r7 are left unchanged */
Next sprite_queueExtraSummon(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    queue_extra_summon(G(Rec_queue_extra_summon_object, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_animateQueueOamIfBelowLimit_81380B0 ── */
/* sprite_animateQueueOamIfBelowLimit_81380B0 and its shared entries loc_81380C8 and locret_81380D0 (bn6f asm36.s:17746).
 * Draws the submenu's "more entries below" scroll arrow: if the list has entries past the visible rows,
 * queue one animation step of the arrow sprite. Otherwise do nothing. */

void animate_step_queue_oam(u8 *object, u32 x, u32 y, u32 line_offset, u32 anim_offset, const u16 *tiles,
                            u32 table_address, u32 extra_attr, u8 *anim_table);

enum {
    VISIBLE_ROWS_sprite_animateQueueOamIfBelowLimit_81380B0 = 7,
    SCROLL_ARROW_X = 0x80,
    SCROLL_ARROW_Y = 0x90,
    SCROLL_ARROW_ANIM_OFFSET = 0xE,
    SCROLL_ARROW_OAM_ATTR = 0x20000000
};

/* True when the list continues below the last visible row. */
static bool has_entries_below(const SubMenu *menu) {
    return VISIBLE_ROWS_sprite_animateQueueOamIfBelowLimit_81380B0 + menu->CursorB < menu->EntryCount;
}

/* Shared body (loc_81380C8): queue one animation step with the given arguments. */
void queue_anim_step(u32 x, u32 y, u32 line_offset, u32 anim_offset, SubMenu *menu, const u16 *tiles, u32 extra_attr,
                     u8 *anim_table) {
    animate_step_queue_oam((u8 *)menu, x, y, line_offset, anim_offset, tiles, A_byte_81378AC, extra_attr, anim_table);
}

/* locret_81380D0: nothing lies below, so there is no step to queue. */
static void anim_step_skipped(void) {
    /* Nothing to do. */
}

/* Head of sprite_animateQueueOamIfBelowLimit_81380B0: queue the arrow when the list continues below. */
void draw_scroll_down_arrow(SubMenu *menu, const u16 *tiles, u8 *anim_table) {
    if (has_entries_below(menu)) {
        queue_anim_step(SCROLL_ARROW_X, SCROLL_ARROW_Y, 0, SCROLL_ARROW_ANIM_OFFSET, menu, tiles, SCROLL_ARROW_OAM_ATTR,
                        anim_table);
    } else {
        anim_step_skipped();
    }
}

/* sprite_animateQueueOamIfBelowLimit_81380B0: entered normally. */
Next sprite_animateQueueOamIfBelowLimit_81380B0(void) {
    u32 return_address = LR;
    draw_scroll_down_arrow(G(SubMenu, R5), G(const u16, A_byte_81378AC), G(u8, A_dword_81378A0));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* loc_81380C8: entered with {r4-r7,lr} pushed by the jumping function. */
Next loc_81380C8(void) {
    queue_anim_step(R0, R1, R2, R3, G(SubMenu, R5), G(const u16, A_byte_81378AC), R6, G(u8, A_dword_81378A0));
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* locret_81380D0: entered with {r4-r7,lr} pushed by the jumping function. */
Next locret_81380D0(void) {
    anim_step_skipped();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── sprite_tickExtraSummonAndQueueAnim_81380E0 ── */
void queue_extra_summon(Rec_queue_extra_summon_object *object);
void draw_scroll_down_arrow(SubMenu *menu, const u16 *tiles, u8 *anim_table);
void animate_step_queue_oam(u8 *object, u32 x, u32 y, u32 line_offset, u32 anim_offset, const u16 *tiles,
                            u32 table_address, u32 extra_attr, u8 *anim_table);

enum {
    SUMMON_OAM_X = 4,
    SUMMON_OAM_Y = 0x20,
    SUMMON_LINE_OFFSET = 0x20,
    SUMMON_ANIM_OFFSET = 0xC,
    SUMMON_OAM_ATTRIBUTES = 0x40000000
};

/* Draw the extra summon, the arrow below the list, and the summon's animated sprite. */
void queue_extra_summon_and_animate(SubMenu *menu) {
    queue_extra_summon((Rec_queue_extra_summon_object *)menu);
    draw_scroll_down_arrow(menu, (const u16 *)(uintptr_t)A_byte_81378AC, (u8 *)(uintptr_t)A_dword_81378A0);
    animate_step_queue_oam((u8 *)menu, SUMMON_OAM_X, SUMMON_OAM_Y, SUMMON_LINE_OFFSET, SUMMON_ANIM_OFFSET,
                           (const u16 *)(uintptr_t)A_byte_81378A4, A_byte_81378A4, SUMMON_OAM_ATTRIBUTES,
                           (u8 *)(uintptr_t)A_dword_81378A0);
}

/* sprite_tickExtraSummonAndQueueAnim_81380E0(r5 = menu) */
Next sprite_tickExtraSummonAndQueueAnim_81380E0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    queue_extra_summon_and_animate(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_animateStepQueueOam ── */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
RowDrawResult draw_table_row(u32 coords, u32 packed, u32 row, const u16 *tiles, u32 table_address, u32 extra_attr);

/* battleObject_animateStepQueueOam: 08138104-08138170 THUMB, bn6f asm36.s:17802
 *
 * Queues one OAM entry for the current animation step, then counts down the step
 * timer in the high nibble of the animation byte. When the timer runs out, the
 * animation table advances and its result becomes the new timer. */

enum {
    ANIM_ROW_MASK = 0xF,        /* low nibble of the animation byte: row in the tile table */
    ANIM_TIMER_SHIFT = 4,       /* high nibble of the animation byte: step timer */
    LINE_HEIGHT = 16,           /* vertical distance added per counted line */
    STEP_DRAW_PACKED = 0x20002, /* packed attribute argument for this draw */
    ADDRESS_REGION_SHIFT = 24,  /* the top byte of an address selects the memory region */
    VRAM_ADDRESS_REGION = 6,    /* video memory, which has no single-byte writes */
    BYTE_IN_BOTH_HALVES = 0x101 /* repeats a byte in both bytes of a halfword */
};

/* Store the animation byte as the memory bus does: in video memory a byte write
 * fills the whole aligned halfword with that byte. */
static void store_anim_byte(u8 *dest, u8 value) {
    u32 address = (uintptr_t)dest;
    if ((address >> ADDRESS_REGION_SHIFT) == VRAM_ADDRESS_REGION) {
        *(u16 *)(dest - (address & 1)) = value * BYTE_IN_BOTH_HALVES;
    } else {
        *dest = value;
    }
}

/* The object's layout is chosen by the caller: the offsets of the animation byte and of
 * the line counter are arguments. A line counter offset of 0 means there is none. */
void animate_step_queue_oam(u8 *object, u32 x, u32 y, u32 line_offset, u32 anim_offset, const u16 *tiles,
                            u32 table_address, u32 extra_attr, u8 *anim_table) {
    u32 line = 0;
    if (line_offset != 0) {
        line = ((const u16 *)object)[line_offset / sizeof(u16)];
    }
    u32 coords = (x << 16) | (y + line * LINE_HEIGHT);

    u32 anim_byte = object[anim_offset];
    RowDrawResult drawn =
        draw_table_row(coords, STEP_DRAW_PACKED, anim_byte & ANIM_ROW_MASK, tiles, table_address, extra_attr);

    /* Count down the step timer. On expiry, advance the animation table. */
    u32 timer = (anim_byte >> ANIM_TIMER_SHIFT) - 1;
    if (timer == 0) {
        anim_table_read_result advanced = read_anim_table_byte(drawn.next_row, anim_table);
        store_anim_byte(&object[anim_offset], advanced.index);
        timer = advanced.byte;
    }

    /* Write the timer back into the high nibble and keep the row. */
    store_anim_byte(&object[anim_offset], (object[anim_offset] & ANIM_ROW_MASK) | (timer << ANIM_TIMER_SHIFT));
}

Next battleObject_animateStepQueueOam(void) {
    u32 table_address = R4; /* the original saves and restores it */
    animate_step_queue_oam(G(u8, R5), R0, R1, R2, R3, G(const u16, table_address), table_address, R6, G(u8, R7));
    R4 = table_address;
    RETURN_TO_CALLER();
}

/* ── submenu_showSelectedFastestTime ── */
struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in);
void chatbox_run_and_queue_next(u16 *archive, u32 scriptIdx);

enum {
    /* unk_201CF00 holds one pair of bytes per menu entry; the second is the time slot. */
    ENTRY_RECORD_SIZE = 2,
    ENTRY_TIME_SLOT = 1,

    /* Text script to run, by which of the two recorded times is shown. */
    SCRIPT_BEST_TIME = 0,
    SCRIPT_OTHER_TIME = 2,

    /* Fields of the packed-BCD time: two digits each. */
    MINUTES_SHIFT = 16,
    SECONDS_SHIFT = 8,
    CENTIS_SHIFT = 0,
    BCD_DIGIT_BITS_submenu_showSelectedFastestTime = 4,
    BCD_DIGIT_MASK_submenu_showSelectedFastestTime = 0xF,
    DECIMAL_BASE_submenu_showSelectedFastestTime = 10,
};

/* Packed-BCD time limit: a record above this (in the original's packed format) is not shown. */
#define FASTEST_TIME_DISPLAY_LIMIT 0x95999

/* Two BCD digits of a packed value at bit position shift, as decimal:
 * high digit * 10 + low digit. */
static u32 bcd_pair_to_decimal(u32 bcd, u32 shift) {
    u32 low_digit = (bcd >> shift) & BCD_DIGIT_MASK_submenu_showSelectedFastestTime;
    u32 high_digit = (bcd >> (shift + BCD_DIGIT_BITS_submenu_showSelectedFastestTime)) &
                     BCD_DIGIT_MASK_submenu_showSelectedFastestTime;
    return high_digit * DECIMAL_BASE_submenu_showSelectedFastestTime + low_digit;
}

/* Looks up the two recorded times for the selected menu entry, takes the smaller
 * one and, if it is displayable, writes its three time fields to the chatbox and
 * runs the matching text script. Returns 1 if not shown, 0 if shown.
 * The two extra values left by the time conversion are stored through
 * conversion_out_a/b before the text script runs. */
u32 show_selected_fastest_time(SubMenu *menu_entry, u32 *conversion_out_a, u32 *conversion_out_b) {
    /* Find which best-time slot the selected entry uses. */
    u32 entry_index = (menu_entry->CursorB + menu_entry->CursorA) * ENTRY_RECORD_SIZE + ENTRY_TIME_SLOT;
    u32 slot_offset = unk_201CF00[entry_index];
    /* The slot is a byte offset into both halfword time tables. */
    u32 best_time = battleBestTimes[slot_offset / sizeof(u16)];
    u32 other_time = unk_20018C0[slot_offset / sizeof(u16)];

    /* Pick the smaller time to show, and the script that goes with it. */
    u32 script_index = SCRIPT_OTHER_TIME;
    u32 shown_time = other_time;
    if (best_time <= other_time) {
        script_index = SCRIPT_BEST_TIME;
        shown_time = best_time;
    }

    struct PackedBcd time = playtime_to_bcd(shown_time, best_time, other_time);
    *conversion_out_a = time.r2_out;
    *conversion_out_b = time.r3_out;

    if ((s32)time.packed > FASTEST_TIME_DISPLAY_LIMIT) {
        return 1;
    }

    /* Write the three time fields into the chatbox. */
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    chatbox->TextParam1 = bcd_pair_to_decimal(time.packed, MINUTES_SHIFT);
    chatbox->TextParam2 = bcd_pair_to_decimal(time.packed, SECONDS_SHIFT);
    chatbox->TextParam3 = bcd_pair_to_decimal(time.packed, CENTIS_SHIFT);

    chatbox_run_and_queue_next((u16 *)eTextScript201BF00, script_index);
    return 0;
}

/* submenu_showSelectedFastestTime(r5 = menu entry) -> r0 (1 = not shown, 0 = shown) */
Next submenu_showSelectedFastestTime(void) {
    R0 = show_selected_fastest_time(G(SubMenu, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_getDigitStoryFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_battle_getDigitStoryFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Returns the plain tile value of a battle time digit, or the flagged value when
 * the story flag chosen for that digit is set. */
u32 select_digit_by_story_flag(u32 plain_value, u32 flagged_value, u32 slot) {
    /* Per-digit index into the story-flag table, stored one byte after the slot. */
    u32 table_index = unk_201CF00[slot + 1];
    /* The index counts halfwords, and a whole 32-bit word is read from there. */
    u32 flag_id = byte_8138240[table_index >> 1];

    if (table_index & 1) {
        /* A misaligned word load returns the aligned word with its halves swapped. */
        flag_id = (flag_id >> 16) | (flag_id << 16);
    }
    if (flag_id == 0) {
        return plain_value;
    }
    /* TestEventFlag: Z clear when the flag is set. */
    if (call_TestEventFlag_battle_getDigitStoryFlag(flag_id)) {
        return plain_value;
    }
    return flagged_value;
}

/* battle_getDigitStoryFlag(r0 = plain value, r1 = flagged value, r2 = slot) -> r0
 * The original pushes and pops r3-r7, so they come back unchanged; the adapter restores
 * them after the call, since the generated wrapper may change r3 (and others). */
Next battle_getDigitStoryFlag(void) {
    u32 r3_in = R3, r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;
    R0 = select_digit_by_story_flag(R0, R1, R2);
    R3 = r3_in;
    R4 = r4_in;
    R5 = r5_in;
    R6 = r6_in;
    R7 = r7_in;
    RETURN_TO_CALLER();
}
