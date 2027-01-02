/*
 * menu/chip_trader.c
 * The chip trader: choose the chips, and roll the reward.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_getTextScriptPointerByIndex_804A24C ── */
/* Look up a text-script index in the 0x40-byte table at 0x0804A25C and return
 * the matching address in the text-script pool (EWRAM 0x02001850). */
u8 *lookup_table_entry(u32 index) {
    /* ROM lookup table of pool offsets */
    u8 pool_offset = dword_804A25C[index];
    return &unk_2001850[pool_offset];
}

/* register form: thin adapter - typed body lives in lookup_table_entry. */
Next chatbox_getTextScriptPointerByIndex_804A24C(void) {
    R0 = (u32)(uintptr_t)lookup_table_entry(R0);
    RETURN_TO_CALLER();
}

/* ── submenu_initSceneChipTrader ── */
void clear_trader_state(void);
void reset_records(u32 *flag_word);

/* Set up the chip trader scene: clear the trader's state, keep the scene argument,
 * remember the current map as the last one and reset the battle EStruct records.
 * flag_word is set from the last reset_entity_records call; it stays as it is when there is none. */
void init_scene_chip_trader_with_flag_word(u32 trader_arg, u32 *flag_word) {
    clear_trader_state();

    /* eS200AC80 + 0x30; written after the clear so that it survives it */
    dword_200ACB0 = trader_arg;

    /* the halfword covers both the map group and the map number that follows it */
    GameState *game_state = eToolkit.GameStatePtr;
    *(u16 *)&game_state->LastMapGroup = game_state->MapId;

    reset_records(flag_word);
}

/* The same for callers that do not need flag_word. */
void init_scene_chip_trader(u32 trader_arg) {
    u32 flag_word = 0;
    init_scene_chip_trader_with_flag_word(trader_arg, &flag_word);
}

/* submenu_initSceneChipTrader(r0 = trader argument, r10 = toolkit) */
Next submenu_initSceneChipTrader(void) {
    init_scene_chip_trader_with_flag_word(R0, &R2);
    RETURN_TO_CALLER();
}

/* ── submenu_clearTraderState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_submenu_clearTraderState(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size in bytes of the trader state block and of the submenu work area. */
#define TRADER_STATE_SIZE 0x58
#define SUBMENU_WORK_SIZE 0x80

/* Reset the trader's state before use: zero its own state block and the
 * submenu work area that the toolkit points to. */
void clear_trader_state(void) {
    call_ZeroFillByWord_submenu_clearTraderState(A_eS200AC80, TRADER_STATE_SIZE);
    call_ZeroFillByWord_submenu_clearTraderState((uintptr_t)eToolkit.SubmenuPtr, SUBMENU_WORK_SIZE);
}

/* submenu_clearTraderState(r10 = toolkit); r5 is left unchanged. */
Next submenu_clearTraderState(void) {
    clear_trader_state();
    RETURN_TO_CALLER();
}

/* ── ChipTraderControl ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 scratch_a, scratch_b, saved_a, saved_b, saved_c, saved_d, saved_e, saved_f, saved_g, saved_h, saved_i;
} call_entity_runAllUpdateHandlers_80465BC_result_ChipTraderControl;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_ChipTraderControl
call_entity_runAllUpdateHandlers_80465BC_ChipTraderControl(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_ChipTraderControl){R2, R3, R4,  R5,  R6, R7,
                                                                               R8, R9, R10, R11, R12};
}

typedef struct {
    u32 saved_a, saved_b, saved_c, saved_d, saved_e, saved_f, saved_g, saved_h, saved_i;
} call_battle_updateEStructSprites_80465F8_result_ChipTraderControl;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_ChipTraderControl
call_battle_updateEStructSprites_80465F8_ChipTraderControl(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_ChipTraderControl){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 object;
} call_submenu_initChipTraderFolderNameBackground_result;
/* register form: generated wrapper: submenu_initChipTraderFolderNameBackground has no typed C interface yet */
static inline call_submenu_initChipTraderFolderNameBackground_result call_submenu_initChipTraderFolderNameBackground(
    void) {
    GUEST_CALL(submenu_initChipTraderFolderNameBackground);
    return (call_submenu_initChipTraderFolderNameBackground_result){R5};
}

/* register form: generated wrapper: chipTrader_setupSubmenuSprites_804AFE4 has no typed C interface yet */
static inline void call_sub_804AFE4(u32 object) {
    R5 = object;
    GUEST_CALL(chipTrader_setupSubmenuSprites_804AFE4);
}

typedef struct {
    u32 rng_value;
    bool c, v;
} call_GetRNG_result_ChipTraderControl;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_ChipTraderControl call_GetRNG_ChipTraderControl(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_ChipTraderControl){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Run the handler for the current Chip Trader state.
 * The state byte at sSubmenu is already a byte offset into the handler table.
 * Handlers get the submenu work area as their object. */
static void run_chip_trader_state(
    u32 handler, u32 state,
    u32 caller_context) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    R2 = caller_context;
    R5 = A_sSubmenu;
    GUEST_CALL_ADDR(handler);
}

/* One frame of the Chip Trader: state logic, then entities, sprites,
 * the folder name background, and one RNG step.
 * Returns the submenu object the sprite setup was run for. */
static u32 update_chip_trader(u32 caller_context) {
    u32 state = sSubmenu.idx_00;
    u32 handler = off_804A33C[state / sizeof(*off_804A33C)]; /* State handler table */

    run_chip_trader_state(handler, state, caller_context);

    call_entity_runAllUpdateHandlers_80465BC_ChipTraderControl();
    call_battle_updateEStructSprites_80465F8_ChipTraderControl();

    u32 background_object = call_submenu_initChipTraderFolderNameBackground().object;
    call_sub_804AFE4(background_object);

    call_GetRNG_ChipTraderControl(); /* result unused: just advances the RNG every frame */
    return background_object;
}

/* register form: the state handler and update routines overwrite r4-r9 and r12,
 * which this function must hand back to its caller unchanged. */
static void update_chip_trader_preserving_regs(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12, saved_lr = LR;

    (void)update_chip_trader(saved_r12);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    LR = saved_lr;
}

Next ChipTraderControl(void) {
    update_chip_trader_preserving_regs();
    RETURN_TO_CALLER();
}

/* ── chipTrader_initChipSelectScreen_804A360 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_sub_804A360(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_sub_804A360(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_sub_804A360(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_804A360(void) {
    reset_entity_records();
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_804A360(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void remove_folder_chips_from_pack(void);
/* generated wrapper: removeFolderChipsFromPack calls its typed function remove_folder_chips_from_pack directly (C values, no guest registers) */
static inline void call_removeFolderChipsFromPack(void) {
    remove_folder_chips_from_pack();
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(
    u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){result.index, result.byte};
}

u32 build_chip_search_table(ChipSearchEntry *table, u32 filtered);
FieldLockResult field_lock_dispatch(ChipSearchEntry *entries, u32 count, u32 index, u32 mode);
void load_screen_graphics(void);
void spawn_and_link_sprites(EmotionRecord *spawn_table, BattleObject *first_sprite);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

#define CHIP_SEARCH_TABLE      A_unk_202A3E0
#define PACK_WORK_BUFFER       A_word_202A020
#define PACK_WORK_BUFFER_SIZE  0x3C0
#define SCREEN_DISPLAY_CONTROL 0x1F40

enum {
    CHIP_SELECT_OVERLAY_PALETTE = 0x10,
    CHIP_SELECT_HANDLER_INDEX = 5,
    CHIP_SELECT_HANDLER_MODE = 4,
    CHIP_SELECT_FADE_TYPE = 8,
    CHIP_SELECT_FADE_SPEED = 0x10,
    STEP_AFTER_INIT = 4
};

/* layout as this function uses it: the handler index and mode of the chip select screen */
typedef struct {
    u8 pad_00[2];
    u8 HandlerIndex;
    u8 HandlerMode;
} ChipSelectHandlerRecord;

/* Set up the chip trader's chip select screen: clear graphics and work memory,
 * build the chip search table, reset the display registers and start the fade-in.
 * `state` is the controlling submenu; its first byte is the current step. */
static void init_chip_select_screen(SubMenu *state, EmotionRecord *spawn_table) {
    call_zeroFillVRAM_sub_804A360();
    call_ZeroFill_byte_3001960();
    call_ZeroFillGFX30025c0_sub_804A360();
    call_toolkit_applyOverlayPalette_80015FC_sub_804A360(CHIP_SELECT_OVERLAY_PALETTE);
    call_battle_resetEStructRecords_8046664_sub_804A360();
    call_ZeroFillByWord_sub_804A360(PACK_WORK_BUFFER, PACK_WORK_BUFFER_SIZE);
    call_removeFolderChipsFromPack();

    u32 chip_count = build_chip_search_table((ChipSearchEntry *)CHIP_SEARCH_TABLE, 1);
    state->PieceXOrCount = chip_count;

    field_lock_dispatch((ChipSearchEntry *)CHIP_SEARCH_TABLE, chip_count, CHIP_SELECT_HANDLER_INDEX,
                        CHIP_SELECT_HANDLER_MODE);

    ChipSelectHandlerRecord *handler = (ChipSelectHandlerRecord *)eToolkit.S2001c04_Ptr;
    handler->HandlerIndex = CHIP_SELECT_HANDLER_INDEX;
    handler->HandlerMode = CHIP_SELECT_HANDLER_MODE;
    load_screen_graphics();

    /* Pack the two returned values into one byte, one per nibble. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8(0, unk_202A3E0);
    u32 packed = anim.index | (anim.byte << 4);
    state->RowIndex = packed;
    state->RowIndexPrev = packed;
    state->ByteTimer = packed;

    /* Set the display control and zero the background scroll values. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = SCREEN_DISPLAY_CONTROL;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    /* The sprite spawner is handed the toolkit's address as its first sprite. */
    spawn_and_link_sprites(spawn_table, (BattleObject *)&eToolkit);
    set_screen_fade(CHIP_SELECT_FADE_TYPE, CHIP_SELECT_FADE_SPEED, 0);

    state->idx_00 = STEP_AFTER_INIT; /* advance to the next step */
}

/* chipTrader_initChipSelectScreen_804A360(r5 = state, r8) */
Next chipTrader_initChipSelectScreen_804A360(void) {
    u32 state = R5;
    init_chip_select_screen(G(SubMenu, state), G(EmotionRecord, A_byte_804A2B0));
    R5 = state;
    RETURN_TO_CALLER();
}

/* ── menu_processFrameInput ── */
u32 screen_fade_active_flag(void);
u32 pet_menu_cancel(u32 sound_r2, SubMenu *menu);
u32 toggle_submenu_state(SubMenu *menu, u32 sound_param);
u32 read_pressed_buttons(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 confirm_submenu_selection(SubMenu *menu);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
void draw_chip_select_name_and_icon_rows(SubMenu *state);
u32 copy_menu_background_tiles(SubMenu *menu);
void sub_804A9A0_run_fixed_layout(SubMenu *context);
void queue_scroll_knob(SubMenu *context);

enum {
    SCREEN_FADE_RUNNING_menu_processFrameInput = 1, /* the fade's active flag while it is in progress */
    MENU_RIGHT_EXIT_SOUND = 0x9C,                   /* played when Right leaves the menu */
    MENU_STATE_RIGHT_EXIT = 0x18,                   /* menu state entered by pressing Right */
    MENU_ACTION_CONFIRM = 4,                        /* action set before the confirm handler runs */
    LIST_VISIBLE_ROWS_menu_processFrameInput = 7,   /* rows shown by the scrolling list */
    LIST_CURSOR_OFFSET = 0x0A                       /* selects the list's cursor and scroll fields in the menu block */
};

/* Handle cancel, Start/B, Right and confirm for this frame.
 * Returns true if cursor movement should still be processed, false if one of the
 * buttons already took the menu elsewhere. */
static bool menu_handleButtons(SubMenu *menu, u32 sound_param) {
    menu->JumpOffset03 = 0;

    if (pet_menu_cancel(sound_param, menu) != 0) {
        return false;
    }

    if (toggle_submenu_state(menu, sound_param) != 0) {
        return false;
    }

    if (read_pressed_buttons() & JOYPAD_RIGHT) {
        /* Right: play the sound and leave through the exit state */
        play_sound_effect(MENU_RIGHT_EXIT_SOUND, sound_param);
        menu->idx_00 = MENU_STATE_RIGHT_EXIT;
        menu->JumpOffset01 = 0;
        return false;
    }

    menu->JumpOffset03 = MENU_ACTION_CONFIRM;
    confirm_submenu_selection(menu);
    return true;
}

/* Per-frame input handling and redraw of the menu. Input is ignored while a
 * screen fade is running, but the cursor and the graphics are still updated. */
void menu_updateInputAndDraw(u32 sound_param, SubMenu *menu) {
    bool moveCursor = true;

    if (screen_fade_active_flag() != SCREEN_FADE_RUNNING_menu_processFrameInput) {
        moveCursor = menu_handleButtons(menu, sound_param);
    }

    /* only adjust the cursor while the list has something in it */
    if (moveCursor && menu->PieceXOrCount != 0) {
        Joypad *joypad = eToolkit.JoypadPtr;
        u32 heldKeys = joypad->LowSensitivityHeld;
        adjust_menu_cursor(heldKeys, LIST_VISIBLE_ROWS_menu_processFrameInput, 0, LIST_CURSOR_OFFSET, (u8 *)menu);
    }

    draw_chip_select_name_and_icon_rows(menu);
    copy_menu_background_tiles(menu);
    sub_804A9A0_run_fixed_layout(menu);
    queue_scroll_knob(menu);
}

/* menu_processFrameInput(r2, r5 = menu state, r10 = toolkit) */
Next menu_processFrameInput(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    menu_updateInputAndDraw(R2, G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_giveChipStep ── */
ChipTraderReward roll_chip_trader_reward(void);
void start_at_first_index(void);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_chip_select_name_and_icon_rows(SubMenu *state);
/* generated wrapper: battle_drawChipSelectNameAndIconRows calls its typed function draw_chip_select_name_and_icon_rows directly (C values, no guest registers) */
static inline void call_battle_drawChipSelectNameAndIconRows(SubMenu *state) {
    draw_chip_select_name_and_icon_rows(state);
}

u32 copy_menu_background_tiles(SubMenu *menu);
/* generated wrapper: menuCopyBackgroundTiles_804A7C0 calls its typed function copy_menu_background_tiles directly (C values, no guest registers) */
static inline void call_menuCopyBackgroundTiles_804A7C0(SubMenu *menu) {
    copy_menu_background_tiles(menu);
}

void sub_804A9A0_run_fixed_layout(SubMenu *context);
/* generated wrapper: sprite_stepAnimatedOam804A29C_804A9A0 calls its typed function sub_804A9A0_run_fixed_layout directly (C values, no guest registers) */
static inline void call_sub_804A9A0(SubMenu *context) {
    sub_804A9A0_run_fixed_layout(context);
}

void queue_scroll_knob(SubMenu *context);
/* generated wrapper: menu_queueScrollKnob_804AA58 calls its typed function queue_scroll_knob directly (C values, no guest registers) */
static inline void call_menu_queueScrollKnob_804AA58_e_giveChipStep(SubMenu *context) {
    queue_scroll_knob(context);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_e_giveChipStep(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_e_giveChipStep(void) {
    reset_entity_records();
}

void unlock_player_after_nonnpc_dialogue(void);
/* generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 calls its typed function unlock_player_after_nonnpc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    unlock_player_after_nonnpc_dialogue();
}

void exit_to_map(void);
/* generated wrapper: next_exitToMap_811F728 calls its typed function exit_to_map directly (C values, no guest registers) */
static inline void call_next_exitToMap_811F728(void) {
    exit_to_map();
}

pack_all_folder_result add_all_folder_chips_to_pack(void);
/* generated wrapper: pack_addAllFolderChipsToPack calls its typed function add_all_folder_chips_to_pack directly (C values, no guest registers) */
static inline void call_pack_addAllFolderChipsToPack(void) {
    add_all_folder_chips_to_pack();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2(void) {
    init_struct_2001010();
}

void clear_effect_active_flag(void);
/* generated wrapper: scenario_ClearEffectActiveFlag_800399A calls its typed function clear_effect_active_flag directly (C values, no guest registers) */
static inline void call_scenario_ClearEffectActiveFlag_800399A(void) {
    clear_effect_active_flag();
}

u32 ack_new_flag_byte(void);
/* generated wrapper: event_ackNewFlagByte_8003AEA calls its typed function ack_new_flag_byte directly (C values, no guest registers) */
static inline void call_event_ackNewFlagByte_8003AEA(void) {
    ack_new_flag_byte();
}

void take_ordered_chips(SubMenu *state);
/* generated wrapper: req_takeOrderedChips calls its typed function take_ordered_chips directly (C values, no guest registers) */
static inline void call_req_takeOrderedChips(SubMenu *state) {
    take_ordered_chips(state);
}

typedef struct {
    u32 chipId;
    u32 chipCode;
} call_chipTraderRollReward_result;
/* wrapper: chipTraderRollReward calls its typed function roll_chip_trader_reward directly (C values, no guest registers) */
static inline call_chipTraderRollReward_result call_chipTraderRollReward(void) {
    ChipTraderReward result = roll_chip_trader_reward();
    return (call_chipTraderRollReward_result){result.chip_id, result.chip_code};
}

GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);
typedef struct {
    u32 entryField;
    u32 countField;
    u32 status;
} call_GiveChips_result;
/* generated wrapper: GiveChips calls its typed function give_chips_GiveChips directly (C values, no guest registers) */
static inline call_GiveChips_result call_GiveChips(u32 chipIdx, u32 codeLetter, u32 count) {
    GiveChipsResult result = give_chips_GiveChips(chipIdx, codeLetter, count);
    return (call_GiveChips_result){result.entryField, result.countField, result.status};
}

enum {
    /* menu state's first byte: chip trader exit (take the ordered chips, hand out the reward) */
    GIVE_CHIP_MENU_CHIP_TRADER = 0x10,
    /* map entry fade used when returning from the chip trader */
    CHIP_TRADER_RETURN_FADE_TYPE = 0xC
};

/* Last step of the "give chip" menu: keep drawing the chip window until the screen
 * fade finishes, then leave the menu. The chip trader path also gives the player
 * the rolled reward chip. */
static void give_chip_step(SubMenu *menu) {
    call_battle_drawChipSelectNameAndIconRows(menu);
    call_menuCopyBackgroundTiles_804A7C0(menu);
    call_sub_804A9A0(menu);
    call_menu_queueScrollKnob_804AA58_e_giveChipStep(menu);

    if (call_IsScreenFadeActive_e_giveChipStep()) {
        return;
    }

    call_battle_resetEStructRecords_8046664_e_giveChipStep();
    call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();
    call_next_exitToMap_811F728();
    call_pack_addAllFolderChipsToPack();

    if (menu->idx_00 != GIVE_CHIP_MENU_CHIP_TRADER) {
        /* No reward: clear the chip and reset the scenario effect state. */
        dword_200ACB0 = 0;
        eS200AC80.unk_04 = 0;
        eS200AC80.unk_06 = 0;
        call_scenario_initEffectState_8003962();
        call_zeroFill_8003AB2();
        call_scenario_ClearEffectActiveFlag_800399A();
        call_event_ackNewFlagByte_8003AEA();
        return;
    }

    /* Chip trader: consume the ordered chips and give one copy of the reward. */
    call_req_takeOrderedChips(menu);
    call_chipTraderRollReward_result reward = call_chipTraderRollReward();
    eS200AC80.unk_04 = reward.chipId;
    eS200AC80.unk_06 = reward.chipCode;
    call_GiveChips(reward.chipId, reward.chipCode, 1);
    start_at_first_index();

    eToolkit.GameStatePtr->EnterMapFadeType = CHIP_TRADER_RETURN_FADE_TYPE;
}

/* e_giveChipStep(r5 = menu state); r4-r7 are preserved, r10 and r11 are left as the callees leave them */
Next e_giveChipStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    give_chip_step(G(SubMenu, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_startFadeOnIdle ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 chatbox_get_state(void);
u32 spin_menu_cursor(s32 position, SubMenu *menu);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void queue_scroll_knob(SubMenu *context);

enum {
    CHATBOX_IDLE_FLAG = 0x80, /* both chatbox flags must be set to leave the state */
    CHATBOX_IDLE_CONFIRM_FLAG = 0x20,
    MENU_STATE_SPIN_CURSOR = 0x04,
    MENU_STATE_FADE = 0x10,
    MENU_EXIT_FADE_TYPE = 0x0C,
    MENU_EXIT_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET = 0
};

/* Once the chatbox is idle (both flags set), leave the current menu state:
 * either go back to the cursor-spin state or start a screen fade.
 * The scroll knob is queued for drawing either way. */
void chatbox_start_fade_on_idle(SubMenu *menu) {
    if (chatbox_mask_eFlags(CHATBOX_IDLE_FLAG) != 0 && chatbox_mask_eFlags(CHATBOX_IDLE_CONFIRM_FLAG) != 0) {
        if (chatbox_get_state() != 0) {
            menu->idx_00 = MENU_STATE_SPIN_CURSOR;
            menu->JumpOffset03 = 0;
            spin_menu_cursor(menu->EntryCount, menu);
        } else {
            menu->idx_00 = MENU_STATE_FADE;
            set_screen_fade(MENU_EXIT_FADE_TYPE, MENU_EXIT_FADE_STEP, FIRST_FADE_SLOT_OFFSET);
        }
    }

    queue_scroll_knob(menu);
}

/* chatbox_startFadeOnIdle(r5 = menu control block) */
Next chatbox_startFadeOnIdle(void) {
    chatbox_start_fade_on_idle(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateCursorLoop ── */
u32 toggle_submenu_state(SubMenu *menu, u32 sound_param);
u32 confirm_selection_on_a_press(u32 sound_param, SubMenu *menu);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);
OwBlockKeptRegs copy_overworld_tiles_8x17_to_bg(u32 r4_in, u32 r5_in);
void queue_anim_frame(Rec_queue_anim_frame_battle_object *battle_object);
void queue_scroll_knob(SubMenu *context);
void draw_chip_select_name_and_icon_rows(SubMenu *state);
u32 copy_menu_background_tiles(SubMenu *menu);

/* submenu_updateCursorLoop (0804A514): per-frame submenu cursor update. */

enum {
    SUBMENU_CURSOR_ENTRY_COUNT = 7, /* entry count given to the up/down cursor movement */
    SUBMENU_CURSOR_MOVE_OPTIONS = 1 /* movement options this submenu's cursor uses */
};

/* Cursor up/down from the held D-pad: move the highlighted row and store the new position. */
static void submenu_moveCursorFromInput(SubMenu *menu) {
    u32 heldKeys = eToolkit.JoypadPtr->LowSensitivityHeld;
    CursorMove moved =
        move_cursor_up_down(heldKeys, SUBMENU_CURSOR_ENTRY_COUNT, SUBMENU_CURSOR_MOVE_OPTIONS, menu->CursorRow);
    menu->CursorRow = moved.index;
}

/* Common tail: scroll knob, chip-select name/icon rows, background tiles. */
static void submenu_drawTail(SubMenu *menu) {
    queue_scroll_knob(menu);
    draw_chip_select_name_and_icon_rows(menu);
    copy_menu_background_tiles(menu);
}

/* Refresh the animated cursor frame, then run the common tail. */
static void submenu_refreshAnimAndTail(SubMenu *menu, u32 menu_address, u32 caller_value_a) {
    copy_overworld_tiles_8x17_to_bg(caller_value_a, menu_address);
    /* the animation queue works on the submenu memory as its object */
    queue_anim_frame((Rec_queue_anim_frame_battle_object *)menu);
    submenu_drawTail(menu);
}

void submenu_updateCursorStep(u32 sound_param, SubMenu *menu, u32 menu_address, u32 caller_value_a, u32 caller_value_b,
                              u32 caller_value_c) {
    if (toggle_submenu_state(menu, sound_param) != 0) { /* submenu not accepting cursor input: draw the tail only */
        submenu_drawTail(menu);
        return;
    }
    if (confirm_selection_on_a_press(sound_param, menu) == 0) { /* not blocked: apply the D-pad */
        submenu_moveCursorFromInput(menu);
    }
    submenu_refreshAnimAndTail(menu, menu_address, caller_value_a);
}

Next submenu_updateCursorLoop(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    submenu_updateCursorStep(R2, G(SubMenu, R5), R5, R4, R6, R7);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_dispatchAnimState ── */
/* object_dispatchAnimState (0804A54C): run the animation-state handler selected by the
 * object's anim state byte (object + 1), then queue the object's scroll knob. */

/* The state byte is a byte offset into the handler table at off_804A564. */
enum {
    ANIM_STATE_SETUP_SPRITES = 0,
    ANIM_STATE_ADVANCE_STEP = 4,
    ANIM_STATE_WAIT_FOR_INPUT = 8,
    ANIM_STATE_RISE_OFFSCREEN = 12
};

void setup_triple_sprites_from_table(Rec_setup_triple_sprites_from_table_obj *obj, u32 object_address);
void advance_group_step_clamped(SubMenu *menu, u32 preservedValue);
void play_confirm_sound_if_pressed(SubMenu *submenu, u32 sound_param);
void object_riseOffscreenAndClear_body(SubMenu *object, u32 preserved_value);
void queue_scroll_knob(SubMenu *context);

void dispatch_anim_state(SubMenu *object, SubMenu *object_address, u32 sound_param) {
    switch (object->JumpOffset01) {
    case ANIM_STATE_SETUP_SPRITES:
        setup_triple_sprites_from_table((Rec_setup_triple_sprites_from_table_obj *)object, (uintptr_t)object_address);
        break;
    case ANIM_STATE_ADVANCE_STEP:
        advance_group_step_clamped(object, (uintptr_t)object_address);
        break;
    case ANIM_STATE_WAIT_FOR_INPUT:
        play_confirm_sound_if_pressed(object, sound_param);
        break;
    case ANIM_STATE_RISE_OFFSCREEN:
        object_riseOffscreenAndClear_body(object, (uintptr_t)object_address);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
    queue_scroll_knob(object_address);
}

/* object_dispatchAnimState(r5 = object) -> leaves the callee's results in place */
Next object_dispatchAnimState(void) {
    u32 object = R5;
    dispatch_anim_state(G(SubMenu, object), G(SubMenu, object), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_setupTripleSpritesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
/* generated wrapper: setFieldsInThreeTableEntries_811980C calls its typed function set_fields_in_three_entries directly (C values, no guest registers) */
static inline void call_setFieldsInThreeTableEntries_811980C_object_setupTripleSpritesFromTable(u32 field_a,
                                                                                                u32 field_b,
                                                                                                u32 first_index,
                                                                                                u32 field_c) {
    set_fields_in_three_entries(field_a, field_b, first_index, field_c);
}

IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);

/* Position arguments for the three-sprite group: x = -40, y = 88. */
#define TRIPLE_SPRITE_X 0xFFFFFFD8u
#define TRIPLE_SPRITE_Y 0x58u

enum {
    TILE_GROUP_SHIFT = 7,
    TILE_GROUP_MASK = 0x1FF,
    VARIANT_MASK = 0x7F,
    LAYOUT_TRIPLE_SPRITE = 4,
};

/* One 0x20-byte sprite table entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u32 flags; /* bits 7..15 select the tile group, bits 0..6 the variant */
} TripleSpriteEntry;

/* Looks up this object's sprite-table entry, configures the three sprite parts it describes, and marks
 * the object as using the triple-sprite layout. */
void setup_triple_sprites_from_table(Rec_setup_triple_sprites_from_table_obj *obj, u32 object_address) {
    /* Entry index is the sum of two halfword fields of the object. */
    u32 index = obj->unk_2A + obj->unk_2E;
    TripleSpriteEntry *entry = &((TripleSpriteEntry *)unk_202A3E0)[index];

    u32 flags = entry->flags;
    u32 tile_group = (flags >> TILE_GROUP_SHIFT) & TILE_GROUP_MASK;
    u32 variant = flags & VARIANT_MASK;

    call_setFieldsInThreeTableEntries_811980C_object_setupTripleSpritesFromTable(tile_group, variant, 0, 0);
    setPositionForIdRange3(TRIPLE_SPRITE_X, TRIPLE_SPRITE_Y, 0, object_address);

    obj->unk_01 = LAYOUT_TRIPLE_SPRITE;
    obj->unk_18 = 0; /* clear the halfword counter */
}

Next object_setupTripleSpritesFromTable(void) {
    u32 object = R5;
    setup_triple_sprites_from_table(G(Rec_setup_triple_sprites_from_table_obj, object), object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_advanceGroupStepClamped ── */
IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);

enum {
    SLIDE_STEP_X = 0x10,                                  /* how far the sprite group moves per call */
    SLIDE_END_X = 0x28,                                   /* x position where the slide stops */
    MENU_STATE_SLIDE_DONE = 8,                            /* submenu jump offset once the slide is past its end */
    SPRITE_GROUP_Y_sprite_advanceGroupStepClamped = 0x58, /* fixed y position of the sprite group */
    SPRITE_GROUP_FIRST_ID = 0                             /* first of the three sprite ids in the group */
};

/* Slides the submenu's three-sprite group right by one step, stopping at the end
 * position. When the step would pass the end, the submenu moves to its next
 * state. The sprites are then repositioned at the new x. */
void advance_group_step_clamped(SubMenu *menu, u32 preservedValue) {
    s32 x = menu->ScrollX + SLIDE_STEP_X;

    if (x > SLIDE_END_X) {
        menu->JumpOffset01 = MENU_STATE_SLIDE_DONE;
        x = SLIDE_END_X;
    }
    menu->ScrollX = x;

    setPositionForIdRange3(x, SPRITE_GROUP_Y_sprite_advanceGroupStepClamped, SPRITE_GROUP_FIRST_ID, preservedValue);
}

/* sprite_advanceGroupStepClamped(r5 = submenu) */
Next sprite_advanceGroupStepClamped(void) {
    u32 submenu = R5;
    advance_group_step_clamped(G(SubMenu, submenu), submenu);
    R5 = submenu;
    RETURN_TO_CALLER();
}

/* ── sub_804A5D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_804A5D4(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_804A5D4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    STATE_LEAVE = 0x0C,       /* submenu state entered on Down, Up, Left or B */
    LEAVE_SOUND_EFFECT = 0x9E /* sound effect played when entering that state */
};

/* Ports sub_804A5D4 (0804A5D4). If Down, Up, Left or B was newly pressed, move the
 * submenu to the leave state and play its sound effect. Otherwise do nothing.
 * The flags left after the call come from the last callee that ran, as in the original. */
void play_confirm_sound_if_pressed(SubMenu *submenu, u32 sound_param) {
    /* The wrapper returns true when none of the four buttons was pressed. */
    if (call_IsButtonPressed_sub_804A5D4(JOYPAD_DOWN | JOYPAD_UP | JOYPAD_LEFT | JOYPAD_B)) {
        return;
    }

    submenu->JumpOffset01 = STATE_LEAVE;
    call_PlaySoundEffect_sub_804A5D4(LEAVE_SOUND_EFFECT, sound_param);
}

/* sub_804A5D4(r2, r5, r10, lr) */
Next sub_804A5D4(void) {
    play_confirm_sound_if_pressed(G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_riseOffscreenAndClear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
/* generated wrapper: setFieldsInThreeTableEntries_811980C calls its typed function set_fields_in_three_entries directly (C values, no guest registers) */
static inline void call_setFieldsInThreeTableEntries_811980C_object_riseOffscreenAndClear(u32 field_a, u32 field_b,
                                                                                          u32 first_index,
                                                                                          u32 field_c) {
    set_fields_in_three_entries(field_a, field_b, first_index, field_c);
}

IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue);

/* Slide a group of three sprites left by 16 pixels per call. Once it goes past
 * the offscreen limit, clear its three table entries and mark it inactive.
 * The submenu's ScrollX holds the group's current X position. */
enum { SLIDE_STEP = 16, SLIDE_LIMIT_X = -40, SPRITE_GROUP_Y = 0x58, STATE_INACTIVE = 4 };

void object_riseOffscreenAndClear_body(SubMenu *object, u32 preserved_value) {
    s32 x = object->ScrollX - SLIDE_STEP;

    if (x < SLIDE_LIMIT_X) {
        /* Reached the limit: clear the table entries and deactivate the object. */
        call_setFieldsInThreeTableEntries_811980C_object_riseOffscreenAndClear(0, 0, 0, 0);
        object->idx_00 = STATE_INACTIVE;
        x = SLIDE_LIMIT_X;
    }

    object->ScrollX = x;
    setPositionForIdRange3(x, SPRITE_GROUP_Y, 0, preserved_value);
}

Next object_riseOffscreenAndClear(void) {
    u32 object = R5;
    object_riseOffscreenAndClear_body(G(SubMenu, object), object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── chipTrader_loadChipSelectGraphics_804A61C ── */
KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    GFX_TABLE_RECORDS = 4,
    CHIP_SELECT_TILE_BLOCK = 1,
    SCREEN_WIDTH_TILES = 30,
    SCREEN_HEIGHT_TILES = 20,
    STRIP_START_COLUMN = -30, /* one screen to the left */
    STRIP_WIDTH_TILES = 60,
    PANEL_ROW_chipTrader_loadChipSelectGraphics_804A61C = 2, /* top row of the strip and the side panel */
    PANEL_HEIGHT_TILES = 17,
    SIDE_PANEL_COLUMN = 19,
    SIDE_PANEL_WIDTH_TILES = 11
};

/* Load the graphics and tilemaps for the chip trader's chip select screen. */
void load_screen_graphics(void) {
    u32 *ref = eDecompInitRefsBuffer;

    /* Build a decompression list from the records of {table key, table index, two words}.
     * The first word of each list entry is looked up in the keyed table. */
    for (u32 i = 0; i < GFX_TABLE_RECORDS; i++) {
        u32 key = off_804A69C[i].unk_00;
        u32 table_index = off_804A69C[i].unk_04;

        /* only the looked-up value is used; the lookup's pass-through values are not needed */
        *ref++ = find_key_entry(key, table_index, 0, 0, 0, 0).value;
        *ref++ = off_804A69C[i].unk_08;
        *ref++ = off_804A69C[i].unk_0C;
    }
    *ref = 0; /* list terminator */

    /* the copy list routine's other arguments are only handed back, and nothing here uses them */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)initRefs_804A6E4);

    /* (column, row, 32x32 tile block, tile ids, width, height) */
    copy_background_tile_block(0, 0, CHIP_SELECT_TILE_BLOCK, unk_2020A20, SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES);
    copy_background_tile_block(STRIP_START_COLUMN, PANEL_ROW_chipTrader_loadChipSelectGraphics_804A61C,
                               CHIP_SELECT_TILE_BLOCK, unk_201CA20, STRIP_WIDTH_TILES, PANEL_HEIGHT_TILES);
    copy_background_tile_block(SIDE_PANEL_COLUMN, PANEL_ROW_chipTrader_loadChipSelectGraphics_804A61C,
                               CHIP_SELECT_TILE_BLOCK, unk_2035C8C, SIDE_PANEL_WIDTH_TILES, PANEL_HEIGHT_TILES);
}

Next chipTrader_loadChipSelectGraphics_804A61C(void) {
    /* the caller keeps these across the callees */
    u32 screen_state = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    load_screen_graphics();
    R5 = screen_state;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── menuCopyBackgroundTiles_804A7C0 ── */
void draw_chip_select_names(u32 first_index, ChipFolderEntry *list, u16 *dest, u32 palette, s32 count);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
void load_folder_chip_gfx(u32 first_entry, ChipFolderEntry *entry_array, FolderChipSlot *dest, u32 template_src,
                          u32 gfx_slots, s32 count);
void build_chip_slot_list(u32 entry_index, ChipFolderEntry *entry_base, ChipTilePair *out_list, u32 slot_base,
                          u32 count);
void load_chip_icon_slots(u32 list_pos, const ChipIconListEntry *list, Rec_load_chip_icon_slots_entry *table, s32 count,
                          u32 tile_base);
void fill_chip_pack_entries(u32 first_index, ChipFolderEntry *records, u32 *entries, u32 pack_arg, s32 count);
void decode_panels(u32 first, ChipFolderEntry *table_base, u32 *dst, u32 src_base, u32 count);

/* The list columns are built as tile maps and then copied to this background tile block,
 * each one 14 tiles tall starting at row 4. */
#define BG_TILE_BLOCK 2
#define PANEL_ROW     4
#define PANEL_HEIGHT  0xE

/* Argument of the list-drawing routines: number of list rows */
#define LIST_ROWS 7

/* Argument of the fighter name drawing routine */
#define FIGHTER_NAME_PALETTE 0xB

/* VRAM destination of the folder chip graphics */
#define FOLDER_CHIP_GFX_VRAM 0x6007600

/* Tile map entry: palette number in the top 4 bits, first tile number below */
#define TILE_ENTRY(palette, tile) (((palette) << 12) | (tile))

/* Base tile map entries (palette + first tile) of each list column */
#define CHIP_FOLDER_PACK_TILE_ENTRY TILE_ENTRY(0xA, 0x35C)
#define CHIP_ICON_TILE_ENTRY        TILE_ENTRY(0xB, 0x216)
#define PACK_ENTRY_TILE_ENTRY       TILE_ENTRY(9, 0x34F)
#define LAST_PANEL_TILE_ENTRY       TILE_ENTRY(0xB, 0x200)

/* Panel columns are given as 0x1E (the screen width in tiles) past the visible column */
#define PANEL_COLUMN(x) ((x) - 0x1E)

/* Where each list column is copied (tile map column) and how wide it is (tiles) */
enum {
    FIGHTER_NAMES_COLUMN = 0x21,
    FIGHTER_NAMES_WIDTH = 8,
    FOLDER_CHIP_COLUMN = 0x1F,
    FOLDER_CHIP_WIDTH = 2,
    CHIP_FOLDER_PACK_COLUMN = 0x29,
    CHIP_FOLDER_PACK_WIDTH = 2,
    CHIP_ICON_COLUMN = 0x2B,
    CHIP_ICON_WIDTH = 1,
    PACK_ENTRY_COLUMN = 0x2C,
    PACK_ENTRY_WIDTH = 2,
    LAST_PANEL_COLUMN = 0x2E,
    LAST_PANEL_WIDTH = 2
};

/* Load the chip icon slots of the visible list rows. */
static void load_chip_icon_column(u32 list_top) {
    load_chip_icon_slots(list_top, (ChipIconListEntry *)unk_202A3E0, (Rec_load_chip_icon_slots_entry *)eTileIds203474C,
                         LIST_ROWS, CHIP_ICON_TILE_ENTRY);
}

/* Draw each column of the chip list menu and copy it to the background.
 * Returns what the last background copy leaves behind. */
CopyTilesResult draw_chip_list_columns(SubMenu *menu) {
    /* fighter names */
    draw_chip_select_names(menu->ListTop, (ChipFolderEntry *)unk_202A3E0, eTileIds20345FC, FIGHTER_NAME_PALETTE,
                           LIST_ROWS);
    copy_background_tile_block(PANEL_COLUMN(FIGHTER_NAMES_COLUMN), PANEL_ROW, BG_TILE_BLOCK, eTileIds20345FC,
                               FIGHTER_NAMES_WIDTH, PANEL_HEIGHT);

    /* folder chip graphics */
    load_folder_chip_gfx(menu->ListTop, (ChipFolderEntry *)unk_202A3E0, (FolderChipSlot *)eTileIds20346DC,
                         A_byte_804A264, FOLDER_CHIP_GFX_VRAM, LIST_ROWS);
    copy_background_tile_block(PANEL_COLUMN(FOLDER_CHIP_COLUMN), PANEL_ROW, BG_TILE_BLOCK, eTileIds20346DC,
                               FOLDER_CHIP_WIDTH, PANEL_HEIGHT);

    /* chip folder / pack column */
    build_chip_slot_list(menu->ListTop, (ChipFolderEntry *)unk_202A3E0, (ChipTilePair *)eTileIds2034714,
                         CHIP_FOLDER_PACK_TILE_ENTRY, LIST_ROWS);
    copy_background_tile_block(PANEL_COLUMN(CHIP_FOLDER_PACK_COLUMN), PANEL_ROW, BG_TILE_BLOCK, eTileIds2034714,
                               CHIP_FOLDER_PACK_WIDTH, PANEL_HEIGHT);

    /* chip icons */
    load_chip_icon_column(menu->ListTop);
    copy_background_tile_block(PANEL_COLUMN(CHIP_ICON_COLUMN), PANEL_ROW, BG_TILE_BLOCK, eTileIds203474C,
                               CHIP_ICON_WIDTH, PANEL_HEIGHT);

    /* pack entries */
    fill_chip_pack_entries(menu->ListTop, (ChipFolderEntry *)unk_202A3E0, eTileIds2034768, PACK_ENTRY_TILE_ENTRY,
                           LIST_ROWS);
    copy_background_tile_block(PANEL_COLUMN(PACK_ENTRY_COLUMN), PANEL_ROW, BG_TILE_BLOCK, (u16 *)eTileIds2034768,
                               PACK_ENTRY_WIDTH, PANEL_HEIGHT);

    /* last panel column */
    decode_panels(menu->ListTop, (ChipFolderEntry *)unk_202A3E0, eTileIds20347A0, LAST_PANEL_TILE_ENTRY, LIST_ROWS);
    return copy_background_tile_block(PANEL_COLUMN(LAST_PANEL_COLUMN), PANEL_ROW, BG_TILE_BLOCK, (u16 *)eTileIds20347A0,
                                      LAST_PANEL_WIDTH, PANEL_HEIGHT);
}

/* Redraw the chip list menu; returns the row value the last background copy leaves behind. */
u32 copy_menu_background_tiles(SubMenu *menu) {
    return draw_chip_list_columns(menu).row;
}

Next menuCopyBackgroundTiles_804A7C0(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = draw_chip_list_columns(G(SubMenu, saved_r5));
    R2 = copy.offset;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectNameAndIconRows ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_chip_select_names(u32 first_index, ChipFolderEntry *list, u16 *dest, u32 palette, s32 count);
/* generated wrapper: battle_drawChipSelectFighterNames_81200EC calls its typed function draw_chip_select_names directly (C values, no guest registers) */
static inline void call_battle_drawChipSelectFighterNames_81200EC(u32 first_index, u32 list, u32 dest, u32 palette,
                                                                  u32 r5) {
    draw_chip_select_names(first_index, G(ChipFolderEntry, list), G(u16, dest), palette, (s32)r5);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_battle_drawChipSelectNameAndIconRows(u32 start_col, u32 start_row,
                                                                                 u32 block_index, u32 tile_ids_addr,
                                                                                 u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

void load_chip_icon_slots(u32 list_pos, const ChipIconListEntry *list, Rec_load_chip_icon_slots_entry *table, s32 count,
                          u32 tile_base);
/* generated wrapper: battle_loadChipIconSlots_8120458 calls its typed function load_chip_icon_slots directly (C values, no guest registers) */
static inline void call_battle_loadChipIconSlots_8120458(u32 list_pos, u32 list, u32 table, u32 tile_base, u32 r5) {
    load_chip_icon_slots(list_pos, G(ChipIconListEntry, list), G(Rec_load_chip_icon_slots_entry, table), (s32)r5,
                         tile_base);
}

enum {
    CHIP_SELECT_MAX_NAME_ROWS = 7,
    CHIP_SELECT_PALETTE = 0xB,                                       /* BG palette of the names and icons */
    CHIP_SELECT_TILE_BLOCK_battle_drawChipSelectNameAndIconRows = 2, /* background tile block of both tile maps */
    CHIP_SELECT_TOP_ROW = 4,                                         /* tile row where both areas start */
    NAME_AREA_COLUMN = 20,
    NAME_AREA_WIDTH = 8, /* in tiles */
    ICON_COLUMN = 28,
    ICON_COLUMN_WIDTH = 1,   /* in tiles */
    ICON_COLUMN_HEIGHT = 14, /* in tiles */
    ICON_SLOT_COUNT_battle_drawChipSelectNameAndIconRows = 7,
    ICON_FIRST_TILE = 0x216 /* first tile number of the chip icons */
};

/* Number of fighter name rows to show on the chip select screen, capped at 7. */
static s32 chip_select_name_row_count(void) {
    s32 count = dword_200ACB0;
    if (count > CHIP_SELECT_MAX_NAME_ROWS) {
        count = CHIP_SELECT_MAX_NAME_ROWS;
    }
    return count;
}

/* Render the chip select screen's fighter names and chip icon column, then
 * place both tile maps on the background. Both renderers start at the submenu's
 * second cursor. */
void draw_chip_select_name_and_icon_rows(SubMenu *state) {
    /* Draw the name graphics, one row per fighter. */
    call_battle_drawChipSelectFighterNames_81200EC(state->CursorB, A_word_202A020, A_unk_2034458, CHIP_SELECT_PALETTE,
                                                   chip_select_name_row_count());

    /* Name rows: two tiles high per fighter. */
    call_CopyBackgroundTiles_battle_drawChipSelectNameAndIconRows(
        NAME_AREA_COLUMN, CHIP_SELECT_TOP_ROW, CHIP_SELECT_TILE_BLOCK_battle_drawChipSelectNameAndIconRows,
        A_unk_2034458, NAME_AREA_WIDTH, chip_select_name_row_count() << 1);

    /* Load the chip icons. */
    call_battle_loadChipIconSlots_8120458(state->CursorB, A_word_202A020, A_unk_20345A8,
                                          (CHIP_SELECT_PALETTE << 12) | ICON_FIRST_TILE,
                                          ICON_SLOT_COUNT_battle_drawChipSelectNameAndIconRows);

    /* Icon column beside the names. */
    call_CopyBackgroundTiles_battle_drawChipSelectNameAndIconRows(
        ICON_COLUMN, CHIP_SELECT_TOP_ROW, CHIP_SELECT_TILE_BLOCK_battle_drawChipSelectNameAndIconRows, A_unk_20345A8,
        ICON_COLUMN_WIDTH, ICON_COLUMN_HEIGHT);
}

/* battle_drawChipSelectNameAndIconRows(r5 = state); r4-r7 are left as on entry */
Next battle_drawChipSelectNameAndIconRows(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_chip_select_name_and_icon_rows(G(SubMenu, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── req_takeOrderedChips ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

void increment_purchase_count(u32 shopIndex, u32 itemId);
/* generated wrapper: shop_incrementPurchaseCount calls its typed function increment_purchase_count directly (C values, no guest registers) */
static inline void call_shop_incrementPurchaseCount(u32 shopIndex, u32 itemId) {
    increment_purchase_count(shopIndex, itemId);
}

enum {
    CHIP_CODE_BITS = 7, /* the chip id sits above the chip code */
    CHIP_CODE_MASK = 0x7F,
    ORDER_PURCHASE_SHOP = 9 /* shop whose purchase counts are updated */
};

/* Take one of each ordered chip and record the purchase.
 * The first entry is always processed, even if the count is 0. */
void take_ordered_chips(SubMenu *state) {
    /* the order table has no typed global yet */
    const OrderedChip *order = word_202A020;
    s32 count = state->EntryCount;
    s32 i = 0;

    do {
        u32 packed = order->PackedChip;
        u32 chipId = (packed & 0xFFFF) >> CHIP_CODE_BITS;
        u32 chipCode = packed & CHIP_CODE_MASK;

        call_TakeChips(chipId, chipCode, 1);
        call_shop_incrementPurchaseCount(ORDER_PURCHASE_SHOP, order->ItemId);

        order++;
        i++;
    } while (i < count);
}

/* req_takeOrderedChips(r5 = state holding the order count) */
Next req_takeOrderedChips(void) {
    take_ordered_chips(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_stepAnimatedOam804A29C_804A9A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_animated_oam(SubMenu *obj, u32 high, u32 base, u32 variantOffset, u32 animOffset, u16 *arg3, u32 arg4);
/* generated wrapper: battleObject_queueAnimatedOamStep_804A9F0 calls its typed function queue_animated_oam directly (C values, no guest registers) */
static inline void call_sub_804A9F0(u32 xOffset, u32 paramA, u32 paramB, u32 paramC, u32 layoutTable, SubMenu *context,
                                    u32 paramD) {
    queue_animated_oam(context, xOffset, paramA, paramB, paramC, G(u16, layoutTable), paramD);
}

enum {
    SCREEN_WIDTH_PX = 240,
    TILE_PX = 8,
    /* fixed layout starts 30 tiles in from the right edge (evaluates to 0) */
    FIXED_LAYOUT_X_OFFSET_PX = SCREEN_WIDTH_PX - 30 * TILE_PX,
    /* the four numeric arguments below are known only from their values */
    FIXED_LAYOUT_PARAM_A = 0x20,       /* callee arg 2 */
    FIXED_LAYOUT_PARAM_B = 0x2A,       /* callee arg 3 */
    FIXED_LAYOUT_PARAM_C = 0x13,       /* callee arg 4 */
    FIXED_LAYOUT_PARAM_D = 0x40000000, /* callee arg 7 */
};

/* Call battleObject_queueAnimatedOamStep_804A9F0 with the fixed layout data at byte_804A29C.
 * `context` is the caller's context, handed through to the callee. The meaning of the
 * numeric arguments is inferred only from their values. */
void sub_804A9A0_run_fixed_layout(SubMenu *context) {
    call_sub_804A9F0(FIXED_LAYOUT_X_OFFSET_PX, FIXED_LAYOUT_PARAM_A, FIXED_LAYOUT_PARAM_B, FIXED_LAYOUT_PARAM_C,
                     A_byte_804A29C, context, FIXED_LAYOUT_PARAM_D);
}

/* sprite_stepAnimatedOam804A29C_804A9A0(context); the saved registers r4-r7 are restored afterwards */
Next sprite_stepAnimatedOam804A29C_804A9A0(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    sub_804A9A0_run_fixed_layout(G(SubMenu, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sprite_queueAnimStepIfHalf24Set_804A9C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_animated_oam(SubMenu *obj, u32 high, u32 base, u32 variantOffset, u32 animOffset, u16 *arg3, u32 arg4);
/* generated wrapper: battleObject_queueAnimatedOamStep_804A9F0 calls its typed function queue_animated_oam directly (C values, no guest registers) */
static inline void call_battleObject_queueAnimatedOamStep_804A9F0(u32 high, u32 base, u32 variantOffset, u32 animOffset,
                                                                  u32 arg3, SubMenu *obj, u32 arg4) {
    queue_animated_oam(obj, high, base, variantOffset, animOffset, G(u16, arg3), arg4);
}

enum {
    OAM_STEP_X = -16,
    OAM_STEP_Y = 32,
    OAM_STEP_VARIANT_OFFSET = 0,
    OAM_STEP_ANIM_OFFSET = 0x12,
};

/* Queue the animated OAM step, at a fixed position, while the menu's CursorB halfword is nonzero. */
static void queue_oam_step_if_active(SubMenu *menu) {
    if (menu->CursorB == 0) {
        return;
    }

    call_battleObject_queueAnimatedOamStep_804A9F0(OAM_STEP_X, OAM_STEP_Y, OAM_STEP_VARIANT_OFFSET,
                                                   OAM_STEP_ANIM_OFFSET, A_byte_804A2A4, menu, 0);
}

/* sprite_queueAnimStepIfHalf24Set_804A9C4(r5 = submenu) -> - (r4 and r6 are preserved, as the original pushes and pops them) */
Next sprite_queueAnimStepIfHalf24Set_804A9C4(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    queue_oam_step_if_active(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_queueAnimatedOamStep_804A9F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline u32 call_battleObject_queueOamFromTableRow_811FAF4(u32 coords, u32 packed, u32 row, u16 *table,
                                                                 u32 extra_attr) {
    u32 left_r1 = packed;
    u32 result = queue_oam_from_table_row(coords, packed, row, table, extra_attr, &left_r1);
    return result;
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0
call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_804A9F0(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0){result.index, result.byte};
}

enum {
    /* The object's animation byte: frame in the low nibble, ticks left in the high nibble. */
    ANIM_FRAME_MASK = 0xF,
    ANIM_TIMER_SHIFT = 4,
    /* Distance between two variants in the low half of the queue function's first argument. */
    VARIANT_STRIDE = 0x10,
    /* Second argument of the OAM queue function for every animation step. */
    OAM_STEP_PACKED_ATTR = 0x20002,
    /* Background tile memory, where the hardware widens a byte store to the whole halfword. */
    BG_VRAM_START = 0x06000000,
    BG_VRAM_BYTES = 0x10000
};

/* Store one byte as the hardware does: in background tile memory both bytes of
 * the halfword take the value. */
static void store_anim_byte(u8 *target, u8 value) {
    uintptr_t address = (uintptr_t)target;

    *target = value;
    if (address - BG_VRAM_START < BG_VRAM_BYTES) {
        u8 *neighbour = (address & 1) != 0 ? target - 1 : target + 1;
        *neighbour = value;
    }
}

/* Queue the object's OAM entry for its current animation frame, then count the
 * frame timer down. When the timer runs out, step to the next frame and reload
 * the timer from the animation table.
 *   obj            the object
 *   high           value for the upper halfword of the queue function's first argument
 *   base           value for its lower halfword, before the variant offset
 *   variantOffset  object field holding the variant number (0 = no variant)
 *   animOffset     object field holding the animation byte
 *   arg3, arg4     passed through to the queue function */
void queue_animated_oam(SubMenu *obj, u32 high, u32 base, u32 variantOffset, u32 animOffset, u16 *arg3, u32 arg4) {
    /* the caller chooses which fields of the object to use, so address them by byte */
    u8 *fields = (u8 *)obj;

    u32 variant = 0;
    if (variantOffset != 0) {
        variant = *(u16 *)&fields[variantOffset];
    }

    u32 coords = (high << 16) | (base + variant * VARIANT_STRIDE);
    u32 anim = fields[animOffset];
    u32 queued = call_battleObject_queueOamFromTableRow_811FAF4(coords, OAM_STEP_PACKED_ATTR, anim & ANIM_FRAME_MASK,
                                                                arg3, arg4);

    u32 timer = (anim >> ANIM_TIMER_SHIFT) - 1;
    if (timer == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0 next =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_804A9F0(queued, dword_804A2AC);
        store_anim_byte(&fields[animOffset], next.index); /* new frame */
        timer = next.byte;                                /* its duration */
    }

    u32 frame = fields[animOffset] & ANIM_FRAME_MASK;
    store_anim_byte(&fields[animOffset], frame | (timer << ANIM_TIMER_SHIFT));
}

/* battleObject_queueAnimatedOamStep_804A9F0(r0 = high half, r1 = base, r2 = variant field offset,
 *             r3 = animation field offset, r4, r6 = queue arguments, r5 = object) */
Next battleObject_queueAnimatedOamStep_804A9F0(void) {
    u32 savedR4 = R4;
    queue_animated_oam(G(SubMenu, R5), R0, R1, R2, R3, G(u16, savedR4), R6);
    R4 = savedR4; /* the queue call takes r6 in r4; the caller's r4 is preserved */
    RETURN_TO_CALLER();
}

/* ── menu_queueScrollKnob_804AA58 ── */
void queue_object_oam_entry_packed(u32 packedHigh, u32 packedLow, const u16 *tileField, const u16 *subIndexField);

/* The two halfwords of the knob's fixed OAM entry. */
enum { SCROLL_KNOB_PACKED_HIGH = 0x92, SCROLL_KNOB_PACKED_LOW = 0x1C };

/* Queue the sprite for the menu's scroll bar knob. `context` is the address of the
 * list menu; the callee reads the two menu fields that position the knob. */
void queue_scroll_knob(SubMenu *context) {
    const SubMenu *menu = context;

    queue_object_oam_entry_packed(SCROLL_KNOB_PACKED_HIGH, SCROLL_KNOB_PACKED_LOW, &menu->PieceXOrCount,
                                  &menu->ListTop);
}

/* Entry point for the per-frame menu loops; the registers the queue code may
 * disturb but this function preserves are put back. */
Next menu_queueScrollKnob_804AA58(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    queue_scroll_knob(G(SubMenu, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_queueOamEntryPacked ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);
/* generated wrapper: object_computeAndQueueOamEntry_811FA98 calls its typed function compute_and_queue_oam_entry directly (C values, no guest registers) */
static inline void call_object_computeAndQueueOamEntry_811FA98_object_queueOamEntryPacked(u32 attr01, u32 packed,
                                                                                          u32 layer, u32 scale,
                                                                                          u32 origin, u32 attr2Base,
                                                                                          u32 numerator) {
    compute_and_queue_oam_entry(attr01, packed, layer, scale, origin, attr2Base, numerator);
}

/* Fixed arguments this entry point passes to the OAM compute-and-queue routine. */
#define PACKED_OAM_QUEUE_PARAMS 0x20002
#define PACKED_OAM_PIECE_COUNT  7
#define PACKED_OAM_BASE_TILE    0xC24C
#define PACKED_OAM_DURATION     0x64

/* Queue an OAM entry for an object: the first two arguments are packed into one
 * word (high half | low half), and the other two point at the object's halfword
 * fields (tile and sub-index) that are handed to the queue routine. */
void queue_object_oam_entry_packed(u32 packedHigh, u32 packedLow, const u16 *tileField, const u16 *subIndexField) {
    u32 packed = (packedHigh << 16) | packedLow;
    u32 tile = *tileField;
    u32 subIndex = *subIndexField;

    call_object_computeAndQueueOamEntry_811FA98_object_queueOamEntryPacked(packed, PACKED_OAM_QUEUE_PARAMS, tile,
                                                                           subIndex, PACKED_OAM_PIECE_COUNT,
                                                                           PACKED_OAM_BASE_TILE, PACKED_OAM_DURATION);
}

/* object_queueOamEntryPacked(r0 = high half, r1 = low half, r2/r3 = field offsets, r5 = object)
 * r0-r3 and the flags are whatever the queue routine leaves behind.
 * r4, r6 and r7 are returned to the caller unchanged. */
Next object_queueOamEntryPacked(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    queue_object_oam_entry_packed(R0, R1, G(u16, R5 + R2), G(u16, R5 + R3));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── pet_menuCancel ── */
enum {
    PET_MENU_STATE_CANCELLED = 8, /* menu state entered after B backs out */
    PET_MENU_CANCEL_FADE_TYPE = 0xC,
    PET_MENU_CANCEL_FADE_STEP = 0x10,
    NEGATIVE_FLAGS_VALUE_BIT = 31
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
typedef struct {
    bool z;
    bool n;
} call_IsButtonPressed_result_pet_menuCancel;
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline call_IsButtonPressed_result_pet_menuCancel call_IsButtonPressed_pet_menuCancel(u32 r0) {
    u32 result = read_pressed_buttons();
    return (call_IsButtonPressed_result_pet_menuCancel){(r0 & result) == 0, (s32)(r0 & result) < 0};
}

u32 spin_menu_cursor(s32 position, SubMenu *menu);
typedef struct {
    bool z;
    bool n;
} call_pet_menuSpinCursorStep_result_pet_menuCancel;
/* generated wrapper: pet_menuSpinCursorStep calls its typed function spin_menu_cursor directly (C values, no guest registers) */
static inline call_pet_menuSpinCursorStep_result_pet_menuCancel call_pet_menuSpinCursorStep_pet_menuCancel(
    u32 r0, SubMenu *menu) {
    u32 result = spin_menu_cursor((s32)r0, menu);
    return (call_pet_menuSpinCursorStep_result_pet_menuCancel){result == 0, (s32)result < 0};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_pet_menuCancel(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
typedef struct {
    bool z;
    bool n;
} call_SetScreenFade_result_pet_menuCancel;
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline call_SetScreenFade_result_pet_menuCancel call_SetScreenFade_pet_menuCancel(u32 fadeIndex, u32 timer) {
    ScreenFadeResult result = set_screen_fade(fadeIndex, timer, 0);
    return (call_SetScreenFade_result_pet_menuCancel){(u32)result.cmpLhs == (u32)result.cmpRhs,
                                                      (s32)((u32)result.cmpLhs - (u32)result.cmpRhs) < 0};
}

/* A value whose N and Z flags match the ones a callee returned. */
static u32 flags_value(bool z, bool n) {
    if (z) {
        return 0;
    }
    return n ? 1u << NEGATIVE_FLAGS_VALUE_BIT : 1;
}

/* PET menu: handle the B (cancel) button.
 * menu points to the menu's state block; its first byte is the menu state.
 * While the halfword at EntryCount is nonzero, B only steps the cursor spin along.
 * Otherwise B plays the cancel sound, switches to the cancelled state and starts the screen fade.
 * sound_param is handed on to PlaySoundEffect.
 * Returns a value carrying the N/Z flags of the last callee, which callers test. */
u32 pet_menu_cancel(u32 sound_param, SubMenu *menu) {
    call_IsButtonPressed_result_pet_menuCancel button = call_IsButtonPressed_pet_menuCancel(JOYPAD_B);
    if (button.z) {
        return flags_value(button.z, button.n);
    }

    u32 spin = menu->EntryCount;
    if (spin != 0) {
        call_pet_menuSpinCursorStep_result_pet_menuCancel step = call_pet_menuSpinCursorStep_pet_menuCancel(spin, menu);
        return flags_value(step.z, step.n);
    }

    call_PlaySoundEffect_pet_menuCancel(SOUND_UNSELECT_68, sound_param);
    menu->idx_00 = PET_MENU_STATE_CANCELLED;
    call_SetScreenFade_result_pet_menuCancel fade =
        call_SetScreenFade_pet_menuCancel(PET_MENU_CANCEL_FADE_TYPE, PET_MENU_CANCEL_FADE_STEP);
    return flags_value(fade.z, fade.n);
}

/* pet_menuCancel(r2, r5 = menu state) -> nz; r2/r5 are left as the callees leave them */
Next pet_menuCancel(void) {
    SET_FLAGS_NZ(pet_menu_cancel(R2, G(SubMenu, R5)));
    RETURN_TO_CALLER();
}

/* ── submenu_toggleStateStartOrB ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_toggleStateStartOrB(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
} call_PlaySoundEffect_result_submenu_toggleStateStartOrB;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_submenu_toggleStateStartOrB call_PlaySoundEffect_submenu_toggleStateStartOrB(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_submenu_toggleStateStartOrB){(u32)result.lhs + (u32)result.rhs == 0,
                                                                     (s32)((u32)result.lhs + (u32)result.rhs) < 0};
}

enum {
    MENU_STATE_RETURN = 4,     /* state entered when the submenu is closed */
    MENU_STATE_SUBMENU = 0x14, /* state while the submenu is open */
};

#define NEGATIVE_VALUE 0x80000000u /* only the sign bit set: reads as negative and nonzero */

/* A value whose N and Z flags match the given pair (Z and N are never both set). */
static u32 value_with_nz(bool z, bool n) {
    if (z) {
        return 0;
    }
    if (n) {
        return NEGATIVE_VALUE;
    }
    return 1;
}

/* Start opens the submenu; Start or B closes it again.
 * Returns a value carrying the N/Z flags the caller branches on:
 * those of the sound call if the state changed, zero otherwise.
 * sound_param is only passed through to PlaySoundEffect. */
u32 toggle_submenu_state(SubMenu *menu, u32 sound_param) {
    if (call_IsButtonPressed_submenu_toggleStateStartOrB(JOYPAD_START)) {
        /* Without Start, only B on an open submenu does anything */
        if (menu->idx_00 != MENU_STATE_SUBMENU) {
            return 0;
        }
        if (call_IsButtonPressed_submenu_toggleStateStartOrB(JOYPAD_B)) {
            return 0;
        }
    }

    if (menu->idx_00 == MENU_STATE_SUBMENU) {
        menu->idx_00 = MENU_STATE_RETURN;
        call_PlaySoundEffect_result_submenu_toggleStateStartOrB sound =
            call_PlaySoundEffect_submenu_toggleStateStartOrB(SOUND_EXIT_SUBMENU, sound_param);
        return value_with_nz(sound.z, sound.n);
    }

    menu->idx_00 = MENU_STATE_SUBMENU;
    menu->CursorRow = 0;
    call_PlaySoundEffect_result_submenu_toggleStateStartOrB sound =
        call_PlaySoundEffect_submenu_toggleStateStartOrB(SOUND_MENU_SELECT, sound_param);
    return value_with_nz(sound.z, sound.n);
}

/* submenu_toggleStateStartOrB(r5 = menu state struct, r2 = sound argument) -> nz */
Next submenu_toggleStateStartOrB(void) {
    u32 flags = toggle_submenu_state(G(SubMenu, R5), R2);
    SET_FLAGS_NZ(flags);
    RETURN_TO_CALLER();
}

/* ── submenu_confirmSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_confirmSelection(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void latch_coordinate_pair(u32 selector, SubMenu *object, u32 dest_offset);
/* generated wrapper: pet_latchCoordinatePair_804AB4C calls its typed function latch_coordinate_pair directly (C values, no guest registers) */
static inline void call_sub_804AB4C_submenu_confirmSelection(u32 selector, u32 dest_offset, SubMenu *object) {
    latch_coordinate_pair(selector, object, dest_offset);
}

void stage_entry(SubMenu *menu);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_confirmSelection(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SUBMENU_SELECTION_OFFSET = 0x44, /* where the latch helper writes: the chosen entry */
    NO_SOUND_PARAM = 0               /* the confirm sound needs no extra parameter */
};

/* When A is pressed, record the highlighted submenu entry, stage it and play
 * the confirm sound. Returns 1 if a selection was confirmed, 0 otherwise. */
u32 confirm_submenu_selection(SubMenu *menu) {
    if (call_IsButtonPressed_submenu_confirmSelection(JOYPAD_A)) {
        return 0;
    }

    /* entries are counted from 1; the upper six bits of the cursor byte pick one */
    u32 selection = (menu->JumpOffset03 >> 2) + 1;
    menu->MarkedChipList = selection;
    call_sub_804AB4C_submenu_confirmSelection(selection, SUBMENU_SELECTION_OFFSET, menu);

    /* re-read: the call above may have changed the stored selection */
    menu->FolderSlotAPrev = menu->MarkedChipList;

    stage_entry(menu);
    call_PlaySoundEffect_submenu_confirmSelection(SOUND_MENU_SELECT, NO_SOUND_PARAM);
    return 1;
}

/* submenu_confirmSelection(r5 = submenu state) -> Z clear if confirmed */
Next submenu_confirmSelection(void) {
    u32 saved_r4 = R4; /* pet_latchCoordinatePair_804AB4C takes an argument in r4; the caller's value is kept */
    u32 confirmed = confirm_submenu_selection(G(SubMenu, R5));
    R4 = saved_r4;
    SET_FLAGS_NZ(confirmed);
    RETURN_TO_CALLER();
}

/* ── pet_latchCoordinatePair_804AB4C ── */
/* Values of the selector. */
enum {
    SELECT_ALT_PAIR = 1 /* latch the cursor pair instead of the list pair */
};

/* Record at a byte offset inside the submenu that receives the pair's sum;
 * layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 Sum;
} CoordinateSumRecord;

/* Latch one of the submenu's two coordinate pairs, remember which one was
 * selected, and write the pair's sum into the record at dest_offset. */
void latch_coordinate_pair(u32 selector, SubMenu *object, u32 dest_offset) {
    u16 first = object->ListRow;
    u16 second = object->ListTop;
    CoordinateSumRecord *record;

    if (selector == SELECT_ALT_PAIR) {
        first = object->CursorA;
        second = object->CursorB;
    }

    object->TransferPosition = selector;
    object->StagedX = first;
    object->StagedY = second;

    /* the sum is a halfword store, so an odd offset rounds down */
    record = (CoordinateSumRecord *)((u8 *)object + (dest_offset & ~1));
    record->Sum = first + second;
}

/* pet_latchCoordinatePair_804AB4C(r0 = selector, r4 = destination offset, r5 = submenu) */
Next pet_latchCoordinatePair_804AB4C(void) {
    latch_coordinate_pair(R0, G(SubMenu, R5), R4);
    RETURN_TO_CALLER();
}

/* ── submenu_stageEntry ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 count_matching_entries(u32 id, SubMenu *owner);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
void zero_fill_by_eight_words(u32 dest, u32 size);
RecordTally stamp_record_counts(u32 record_count, u32 incoming_last_tally);
void reset_s2001c04_slots(void);
void step_two_phase_countdown(SubMenu *obj);
u32 copy_list_with_terminator(u32 src, u32 dest, u32 count);
void clamp_list_scroll(SubMenu *list);
void run_chip_trader_script(u32 scriptIdx);

enum {
    VISIBLE_ROWS = 7,
    SMALL_STAGING_CAPACITY = 3,
    SMALL_STAGING_FULL_SCRIPT = 2,
    LARGE_STAGING_FULL_SCRIPT = 8,
    STATE_STAGING_FULL = 0xC,
    CODE_INDEX_NONE = 0x7FFF
};

/* Chip list record layout as this function uses it. */
typedef struct {
    u16 SlotKey; /* Zero marks a free staging slot. */
    u8 pad_02[0x12];
    union {
        u32 IdAndCount;
        struct {
            u16 Id;
            u16 Count;
        };
    };
    u8 pad_18[4];
    u16 CheckId;
    u8 pad_1E[2];
} ChipListRecord;

/* Merge a staged chip into its original list or append a new entry. */
static void return_staged_entry(SubMenu *menu, ChipListRecord *entry, u32 entry_address, u32 index) {
    if (entry->Id == 0) {
        play_sound_effect(SOUND_CANT_JACK_IN, index);
        return;
    }

    if (count_matching_entries(entry->CheckId, menu) == 0) {
        u32 count = menu->PieceXOrCount;
        u32 dest = A_unk_202A3E0 + sizeof(ChipListRecord) * count;

        entry->Count = 1;
        copy_by_eight_words_CopyByEightWords(entry_address, dest, sizeof(ChipListRecord), 0);
        menu->PieceXOrCount++;
    }

    zero_fill_by_eight_words(entry_address, sizeof(ChipListRecord));
    menu->Unk_17 = stamp_record_counts(menu->EntryCount, 0).occupied;
    reset_s2001c04_slots();
}

/* Take one copy of the selected chip and put it in the first free staging slot. */
static void stage_one_copy(SubMenu *menu, ChipListRecord *entry, u32 entry_address) {
    u32 id_and_count = entry->IdAndCount;
    u32 count = id_and_count >> 16;

    if (count == 0) {
        play_sound_effect(SOUND_CANT_JACK_IN, id_and_count);
        return;
    }

    const ChipListRecord *staged = (const ChipListRecord *)word_202A020;
    u32 capacity = eS200AC80.unk_30;
    u32 end_offset = sizeof(ChipListRecord) * capacity;
    u32 slot = 0;

    while (staged[slot].SlotKey != 0) {
        slot++;
        if ((s32)(sizeof(ChipListRecord) * slot) >= (s32)end_offset) {
            /* All staging slots are occupied. */
            play_sound_effect(SOUND_CANT_JACK_IN, end_offset);
            return;
        }
    }

    u32 slot_address = A_word_202A020 + sizeof(ChipListRecord) * slot;
    u32 total = menu->EntryCount + 1;
    menu->EntryCount = total;
    if (total > VISIBLE_ROWS) {
        menu->CursorB = total - VISIBLE_ROWS;
    }

    count--;
    if (count == 0) {
        /* Move the last copy and close the gap in the source list. */
        copy_by_eight_words_CopyByEightWords(entry_address, slot_address, sizeof(ChipListRecord), 0);
        menu->Unk_17 = stamp_record_counts(menu->EntryCount, 0).occupied;

        u32 cursor = menu->ListRow + menu->ListTop;
        u32 list_count = menu->PieceXOrCount - 1;
        menu->PieceXOrCount = list_count;

        u32 entries_after = list_count - cursor;
        if (entries_after == 0) {
            step_two_phase_countdown(menu);
        }

        copy_list_with_terminator(entry_address + sizeof(ChipListRecord), entry_address, entries_after);
        clamp_list_scroll(menu);
        reset_s2001c04_slots();
    } else {
        /* Lower the remaining quantity before copying the record. */
        u32 id = entry->IdAndCount & 0xFFFF;
        entry->IdAndCount = (count << 16) | id;
        copy_by_eight_words_CopyByEightWords(entry_address, slot_address, sizeof(ChipListRecord), 0);
        menu->Unk_17 = stamp_record_counts(menu->EntryCount, 0).occupied;
        reset_s2001c04_slots();
    }

    /* Open the confirmation script when the staging list fills. */
    s32 limit = eS200AC80.unk_30;
    if (limit <= menu->EntryCount) {
        run_chip_trader_script(limit == SMALL_STAGING_CAPACITY ? SMALL_STAGING_FULL_SCRIPT : LARGE_STAGING_FULL_SCRIPT);
        menu->idx_00 = STATE_STAGING_FULL;
    }
}

/* Handle the selected entry and reset the cursor-move state. */
void stage_entry(SubMenu *menu) {
    u32 list_base = dword_804ACB0[menu->MarkedChipList];
    u32 index = menu->FirstMarkedIndex;
    u32 entry_address = list_base + sizeof(ChipListRecord) * index;

    if (list_base == A_word_202A020) {
        ChipListRecord *staged = (ChipListRecord *)word_202A020;
        return_staged_entry(menu, &staged[index], entry_address, index);
    } else {
        /* The selected source list determines both the record and its copy address. */
        s32 list_offset = list_base - A_unk_202A3E0;
        ChipListRecord *available = (ChipListRecord *)&unk_202A3E0[list_offset];
        stage_one_copy(menu, &available[index], entry_address);
    }

    menu->CodeIndex = CODE_INDEX_NONE;
    menu->PieceShapePtr = 0;
    menu->TileAttr48 = 0;
}

Next submenu_stageEntry(void) {
    stage_entry(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── stampRecordCounts ── */
void zero_fill_by_eight_words(u32 dest, u32 size);

enum { TALLY_TABLE_BYTES = 0x78, RECORD_BYTES = 0x20 };

/* One 0x20-byte record; layout as this function uses it. */
typedef struct {
    u16 Id; /* ID that gets tallied (0 = empty record) */
    u8 pad_02[0x12];
    union {
        u16 StampId;   /* ID whose total is stamped on this record (0 = none) */
        u32 StampWord; /* stamp ID in the low half, its tally in the high half */
    };
    u8 pad_18[8];
} StampRecord;

/* One tally table entry; layout as this function uses it. An ID of 0 ends the list. */
typedef struct {
    u16 Id;
    union {
        u16 Count;
        u8 CountLowByte; /* a new entry only writes the low byte */
    };
} TallyEntry;

/* The tally entry holding `id`, or the first empty entry. */
static TallyEntry *find_tally_entry(u32 id) {
    TallyEntry *entry = (TallyEntry *)unk_20343E0;

    for (;;) {
        u32 entry_id = entry->Id;
        if (entry_id == 0 || entry_id == id) {
            return entry;
        }
        entry++;
    }
}

/* Count how many records share each ID, then stamp that total onto the records.
 * With no occupied record, the second result stays at the value passed in. */
RecordTally stamp_record_counts(u32 record_count, u32 incoming_last_tally) {
    StampRecord *records = (StampRecord *)word_202A020;
    /* The loops stop on a signed comparison of record addresses, which may wrap. */
    u32 end_address = A_word_202A020 + record_count * RECORD_BYTES;
    u32 index;
    RecordTally result;

    result.occupied = 0;
    result.r2_left = incoming_last_tally;
    zero_fill_by_eight_words(A_unk_20343E0, TALLY_TABLE_BYTES);

    /* Pass 1: build the (ID, count) table. At least one record is always visited. */
    index = 0;
    do {
        u32 id = records[index].Id;
        if (id != 0) {
            TallyEntry *entry;

            result.occupied++;
            result.r2_left = result.occupied;

            entry = find_tally_entry(id);
            if (entry->Id != 0) {
                entry->Count++;
            } else {
                entry->Id = id;
                entry->CountLowByte = 1;
            }
        }
        index++;
    } while ((s32)(A_word_202A020 + index * RECORD_BYTES) < (s32)end_address);

    /* Pass 2: put each stamp ID's total in the high half of its word. */
    index = 0;
    do {
        StampRecord *record = &records[index];
        u32 id = record->StampId;
        if (id != 0) {
            u32 total = find_tally_entry(id)->Count;
            u32 stamp_id = record->StampWord & 0xFFFF;

            record->StampWord = (total << 16) | stamp_id;
        }
        index++;
    } while ((s32)(A_word_202A020 + index * RECORD_BYTES) < (s32)end_address);

    return result;
}

/* stampRecordCounts(r0 = number of records) -> r0 = occupied records */
Next stampRecordCounts(void) {
    RecordTally tally = stamp_record_counts(R0, R2);
    R0 = tally.occupied;
    R2 = tally.r2_left;
    RETURN_TO_CALLER();
}

/* ── submenu_incrementMatchingEntryHits_804AD60 ── */
/* One 0x20-byte entry of the list at unk_202A3E0; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u16 InUse; /* zero marks the end of the list */
    u16 HitCount;
    u8 pad_18[4];
    u16 Id;
    u8 pad_1E[2];
} HitListEntry;

/* Bump the counter of every listed entry matching `id`. Returns 1 if any matched, else 0. */
u32 count_matching_entries(u32 id, SubMenu *owner) {
    u32 found = 0;
    u32 count = owner->PieceXOrCount;

    if (count == 0) {
        return found;
    }

    HitListEntry *entry = (HitListEntry *)unk_202A3E0;
    HitListEntry *end = entry + count;
    do {
        if (entry->InUse == 0) {
            break;
        }
        if (entry->Id == id) {
            u32 hits = entry->HitCount + 1;
            entry->HitCount = hits;
            /* Original quirk: the searched id is replaced by the new count, so
             * later entries are compared against that value. */
            id = hits;
            found = 1;
        }
        entry++;
    } while (entry < end);

    return found;
}

/* submenu_incrementMatchingEntryHits_804AD60(r0 = id, r5 = owner of the entry count) -> r0 = 1 if any entry matched */
Next submenu_incrementMatchingEntryHits_804AD60(void) {
    R0 = count_matching_entries(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── stepTwoPhaseCountdown ── */

/* Counts down the two-phase timers of an object. Timer A runs first. Once it
 * reaches zero, timer B counts down. Each timer stops at zero, and only one
 * timer is decremented per call. */
void step_two_phase_countdown(SubMenu *obj) {
    u16 timer_a = obj->ListRow;
    if (timer_a != 0) {
        obj->ListRow = timer_a - 1;
        return;
    }

    u16 timer_b = obj->ListTop;
    if (timer_b != 0) {
        obj->ListTop = timer_b - 1;
    }
}

/* stepTwoPhaseCountdown: r5 = object pointer. r0-r2 are preserved, so the
 * adapter leaves them alone. */
Next stepTwoPhaseCountdown(void) {
    step_two_phase_countdown(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_clampListScrollWindow_804ADB0 ── */

#define LIST_VISIBLE_ROWS 7

/* If the visible window runs past the end of the list, scroll it back so that
 * it ends on the last entry, and move the cursor down by the same amount so it
 * stays on the same entry. Lists shorter than the window are left alone. */
void clamp_list_scroll(SubMenu *list) {
    u32 count = list->PieceXOrCount;
    if (count < LIST_VISIBLE_ROWS) {
        return;
    }

    u32 window_end = list->ListTop + LIST_VISIBLE_ROWS;
    if (window_end <= count) {
        return;
    }

    u32 overshoot = window_end - count;
    list->ListTop = list->ListTop - overshoot;
    list->ListRow = list->ListRow + overshoot;
}

/* submenu_clampListScrollWindow_804ADB0(r5 = list state) */
Next submenu_clampListScrollWindow_804ADB0(void) {
    clamp_list_scroll(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_resetS2001c04Slots_804ADD0 ── */
/* The first bytes of the toolkit's S2001c04 block, layout as this function uses it. */
typedef struct {
    u8 slot_00;
    u8 pad_01[1];
    u8 slot_02;
} S2001c04Slots;

enum {
    SLOT_EMPTY = 0xFF /* presumably the "empty / none" value */
};

/* Reset the two slot bytes of the toolkit's S2001c04 block to empty. */
void reset_s2001c04_slots(void) {
    S2001c04Slots *slots = (S2001c04Slots *)eToolkit.S2001c04_Ptr;

    slots->slot_00 = SLOT_EMPTY;
    slots->slot_02 = SLOT_EMPTY;
}

/* submenu_resetS2001c04Slots_804ADD0(r10 = toolkit) */
Next submenu_resetS2001c04Slots_804ADD0(void) {
    reset_s2001c04_slots();
    RETURN_TO_CALLER();
}

/* ── submenu_copyListWithTerminator_804ADE0 ── */
void zero_fill_by_eight_words(u32 dest, u32 size);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

#define LIST_ENTRY_SIZE 0x20

/* Copy a list of `count` 32-byte entries from src to dest, then clear the entry
 * that follows the last one so the destination list is zero-terminated.
 * With a count of 0 only the terminator is written at dest.
 * Returns the size the copy hands back, or the count (0) if nothing was copied. */
u32 copy_list_with_terminator(u32 src, u32 dest, u32 count) {
    u32 end = dest;
    u32 copy_size = count;

    if (count != 0) {
        CopyByEightWordsResult copy =
            copy_by_eight_words_CopyByEightWords(src, dest, count * LIST_ENTRY_SIZE, LIST_ENTRY_SIZE);
        copy_size = copy.size;
        end += count * LIST_ENTRY_SIZE;
    }

    zero_fill_by_eight_words(end, LIST_ENTRY_SIZE);
    return copy_size;
}

/* submenu_copyListWithTerminator_804ADE0(r0 = source list, r1 = destination, r2 = entry count) -> r2
 * r5 is untouched. */
Next submenu_copyListWithTerminator_804ADE0(void) {
    R2 = copy_list_with_terminator(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── submenu_toggleEntryOnAPress_804AE04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FieldLockResult field_lock_dispatch(ChipSearchEntry *entries, u32 count, u32 index, u32 mode);

enum {
    SELECTION_TOGGLE_BIT = 1 << 2 /* flipped in the state's value byte on each A press */
};

/* The start of the S2001c04 state block, layout as this function uses it */
typedef struct {
    u8 pad_00[2];
    u8 Selection; /* menu entry last confirmed with A */
    u8 Value;     /* toggle value of that entry */
} MenuSelectionState;

/* On an A press: play the select sound, record the menu's cursor row and
 * toggle a bit of the state's value byte (starting from the table's value if
 * the row changed), then run the field lock dispatch.
 * Returns 0 if A was not pressed, else the value the dispatch sets its N/Z flags from. */
u32 confirm_selection_on_a_press(u32 sound_param, SubMenu *menu) {
    if ((read_pressed_buttons() & JOYPAD_A) == 0) {
        return 0;
    }

    play_sound_effect(SOUND_MENU_SELECT, sound_param);

    MenuSelectionState *state = (MenuSelectionState *)eToolkit.S2001c04_Ptr;
    u32 selection = menu->CursorRow;
    u32 previous = state->Selection;
    state->Selection = selection;

    u32 value;
    if (selection != previous) {
        value = selection_flag_table[selection];
    } else {
        value = state->Value;
    }
    value ^= SELECTION_TOGGLE_BIT;
    state->Value = value;

    FieldLockResult dispatch =
        field_lock_dispatch((ChipSearchEntry *)A_unk_202A3E0, menu->PieceXOrCount, selection, value);
    return dispatch.row;
}

/* submenu_toggleEntryOnAPress_804AE04(r2, r5 = object, r8) -> nz; r4-r7 are preserved */
Next submenu_toggleEntryOnAPress_804AE04(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 flags = confirm_selection_on_a_press(R2, G(SubMenu, R5));
    SET_FLAGS_NZ(flags);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_copyTiles8x17ToBg ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_ow_copyTiles8x17ToBg(u32 start_col, u32 start_row, u32 block_index,
                                                                 u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* ow_copyTiles8x17ToBg: copies the 8x17-tile overworld block from the tile buffer at
 * A_unk_203486C into background 32x32 tile block 0, starting at (j=0x15, i=2).
 * The copy routine overwrites r4 and r5 with its size arguments, so the original's
 * push/pop is reproduced by passing r4 and r5 in and returning them unchanged.
 * r6 and r7 are untouched by the call and need no handling. */
#define OW_BLOCK_J_POS      0x15
#define OW_BLOCK_I_POS      2
#define OW_BLOCK_TILE_BLOCK 0
#define OW_BLOCK_J_SIZE     8
#define OW_BLOCK_I_SIZE     0x11

OwBlockKeptRegs copy_overworld_tiles_8x17_to_bg(u32 r4_in, u32 r5_in) {
    call_CopyBackgroundTiles_ow_copyTiles8x17ToBg(OW_BLOCK_J_POS, OW_BLOCK_I_POS, OW_BLOCK_TILE_BLOCK, A_unk_203486C,
                                                  OW_BLOCK_J_SIZE, OW_BLOCK_I_SIZE);
    OwBlockKeptRegs kept = {r4_in, r5_in};
    return kept;
}

/* ow_copyTiles8x17ToBg: no results; r4 and r5 are restored to their entry values. */
Next ow_copyTiles8x17ToBg(void) {
    OwBlockKeptRegs kept = copy_overworld_tiles_8x17_to_bg(R4, R5);
    R4 = kept.r4;
    R5 = kept.r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_queueAnimFrame ── */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame
call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueAnimFrame(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame){result.index,
                                                                                                 result.byte};
}

u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

enum {
    FRAME_SPRITE_X = 164,
    FRAME_SPRITE_FIRST_Y = 32,
    FRAME_SPRITE_Y_STEP = 16,
    FRAME_SPRITE_PACKED_ATTR = 2,
    FRAME_SPRITE_EXTRA_ATTR = 0x40000000,
    ANIM_ROW_MASK = 0x0F,  /* low nibble of the state byte: table row to draw */
    LAST_TICK = 1,         /* counter value on which the table is advanced */
    KEPT_STATE_BITS = 0x15 /* bits of the state byte kept when the counter is replaced */
};

/* Queues the OAM entry for the object's current animation frame. The state byte
 * holds the frame counter in its high nibble and the table row in its low
 * nibble. When the counter is 1, the animation table is advanced and its
 * result becomes the new counter. Otherwise the counter is decremented. */
void queue_anim_frame(Rec_queue_anim_frame_battle_object *battle_object) {
    u8 state = battle_object->unk_15;
    u32 frame_counter = state >> 4;

    u32 coords = (FRAME_SPRITE_X << 16) | (battle_object->unk_34 * FRAME_SPRITE_Y_STEP + FRAME_SPRITE_FIRST_Y);
    u32 unused_leftover;
    u32 next_row = queue_oam_from_table_row(coords, FRAME_SPRITE_PACKED_ATTR, state & ANIM_ROW_MASK, byte_804A29C,
                                            FRAME_SPRITE_EXTRA_ATTR, &unused_leftover);

    u32 next_counter;

    if (frame_counter == LAST_TICK) {
        /* Last tick of this frame: advance the animation table. */
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame advance =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueAnimFrame(next_row, dword_804A2AC);
        battle_object->unk_15 = advance.index;
        next_counter = advance.byte;
    } else {
        next_counter = frame_counter - 1;
    }

    /* The original masks with KEPT_STATE_BITS (not the row mask), then puts the
     * new counter in the high nibble. */
    battle_object->unk_15 = (battle_object->unk_15 & KEPT_STATE_BITS) | (next_counter << 4);
}

/* battleObject_queueAnimFrame(r5 = battle object) -> r4-r7 unchanged. */
Next battleObject_queueAnimFrame(void) {
    queue_anim_frame(G(Rec_queue_anim_frame_battle_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_handleJackInDenied ── */
void run_chip_trader_script(u32 scriptIdx);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    /* denial kinds that have their own text */
    DENIAL_KIND_NONE = 0,
    DENIAL_KIND_FIRST = 1,
    DENIAL_KIND_SPECIAL = 5,

    /* script indices used without the chatbox value */
    PLAIN_SCRIPT_KIND_NONE = 3,
    PLAIN_SCRIPT_KIND_FIRST = 4,
    PLAIN_SCRIPT_OTHER = 5,
    PLAIN_SCRIPT_KIND_SPECIAL = 0xF,

    /* script indices used with the chatbox value */
    CHATBOX_SCRIPT_KIND_FIRST = 6,
    CHATBOX_SCRIPT_OTHER = 7,
    CHATBOX_SCRIPT_KIND_SPECIAL = 0x10,

    STATE_JACK_IN_DENIED = 8,

    /* The sound call's second argument is only queued: the queued m4a_SongNumStart never reads it. */
    SOUND_PARAM_AFTER_SCRIPT = 0
};

/* Script for a denied jack-in shown without the chatbox value. */
static u32 denied_text_plain(u32 kind) {
    if (kind == DENIAL_KIND_SPECIAL) {
        return PLAIN_SCRIPT_KIND_SPECIAL;
    }
    if (kind == DENIAL_KIND_NONE) {
        return PLAIN_SCRIPT_KIND_NONE;
    }
    if (kind == DENIAL_KIND_FIRST) {
        return PLAIN_SCRIPT_KIND_FIRST;
    }
    return PLAIN_SCRIPT_OTHER;
}

/* Script for a denied jack-in that puts a value into the chatbox text. */
static u32 denied_text_chatbox(u32 kind) {
    if (kind == DENIAL_KIND_SPECIAL) {
        return CHATBOX_SCRIPT_KIND_SPECIAL;
    }
    if (kind == DENIAL_KIND_FIRST) {
        return CHATBOX_SCRIPT_KIND_FIRST;
    }
    return CHATBOX_SCRIPT_OTHER;
}

/* Show the denial text, play the "can't jack in" sound, then back up the
 * object's byte +3 into +0xD and put it in the denied state. */
static void show_jack_in_denied(bool use_chatbox, u32 chatbox_value, u32 kind, Rec_show_jack_in_denied_object *object) {
    u32 text_id;

    if (use_chatbox) {
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = chatbox_value;
        text_id = denied_text_chatbox(kind);
    } else {
        text_id = denied_text_plain(kind);
    }

    run_chip_trader_script(text_id);
    play_sound_effect(SOUND_CANT_JACK_IN, SOUND_PARAM_AFTER_SCRIPT);

    object->unk_0D = object->unk_03;
    object->unk_02 = STATE_JACK_IN_DENIED;
}

/* ow_handleJackInDenied(r0 = chatbox flag, r1 = chatbox value, r2 = kind, r5 = object) */
Next ow_handleJackInDenied(void) {
    show_jack_in_denied(R0 != 0, R1, R2, G(Rec_show_jack_in_denied_object, R5));
    RETURN_TO_CALLER();
}

/* ── chipTrader_runTextScript_804AF10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_run_and_queue_next(u16 *archive, u32 scriptIdx);
/* generated wrapper: chatbox_runScript_803FD78 calls its typed function chatbox_run_and_queue_next directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD78(u32 archive, u32 scriptIdx) {
    chatbox_run_and_queue_next(G(u16, archive), scriptIdx);
}

/* Open the chatbox on the given script of the Chip Trader's text archive.
 * The r2/r5 results that callers use are left in place by chatbox_runScript_803FD78. */
void run_chip_trader_script(u32 scriptIdx) {
    call_chatbox_runScript_803FD78(A_TextScriptChipTrader86C580C, scriptIdx);
}

/* chipTrader_runTextScript_804AF10(r0 = script index) */
Next chipTrader_runTextScript_804AF10(void) {
    run_chip_trader_script(R0);
    RETURN_TO_CALLER();
}

/* ── pet_menuSpinCursorStep ── */
void latch_coordinate_pair(u32 selector, SubMenu *object, u32 dest_offset);
void stage_entry(SubMenu *menu);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CURSOR_VISIBLE_ROWS = 7 /* list rows the cursor can stand on */
};

/* Spin the PET menu cursor by one step, starting from list position `position` (1-based).
 * Positions past the seventh row pin the cursor to the bottom row and scroll the list.
 * Plays the exit-submenu sound unless the counter has reached its target.
 * Returns a value whose N/Z flags are the ones the original leaves behind. */
u32 spin_menu_cursor(s32 position, SubMenu *menu) {
    bool scrolled = position > CURSOR_VISIBLE_ROWS;

    if (scrolled) {
        menu->CursorB = position - CURSOR_VISIBLE_ROWS;
        menu->CursorA = CURSOR_VISIBLE_ROWS - 1;
    } else {
        menu->CursorA = position - 1;
        menu->CursorB = 0;
    }

    u32 stage = (menu->JumpOffset03 >> 2) + 1;
    menu->MarkedChipList = stage;
    latch_coordinate_pair(stage, menu, __builtin_offsetof(SubMenu, MarkedChipList));

    menu->FolderSlotAPrev = menu->MarkedChipList;
    stage_entry(menu);

    menu->EntryCount--;
    if (scrolled) {
        menu->CursorB--;
    }

    u32 target = eS200AC80.unk_30 - 1;
    if (target == menu->EntryCount) {
        return 0; /* flags of an equal compare: Z set, N clear */
    }

    /* the sound parameter is the offset of the staged copy, as set up for the stage entry */
    SoundQueueFlags sound = play_sound_effect(SOUND_EXIT_SUBMENU, __builtin_offsetof(SubMenu, FolderSlotAPrev));
    return sound.lhs + sound.rhs; /* the sound call's flags are those of this sum */
}

/* pet_menuSpinCursorStep(r0 = list position, r5 = menu state) -> nz; r4-r7 are preserved */
Next pet_menuSpinCursorStep(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    u32 flags = spin_menu_cursor((s32)R0, G(SubMenu, r5));
    SET_FLAGS_NZ(flags);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── chipTrader_spawnLinkedSprites_804AF84 ── */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *address;
    bool z;
} call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);

/* Entry of the struct array at 0x2008450, layout as this function uses it: a link to the first entry. */
typedef struct {
    u8 pad_00[0x14];
    BattleObject *FirstSprite;
} LinkedSpriteRecord;

#define LINKED_SPRITE_COUNT 3
#define LINKED_SPRITE_X     ((u32) - 0x28)
#define LINKED_SPRITE_Y     0x58

/* Spawn the chip trader's sprite records from their table, then place each of the
 * first three that exists and link it to the first one. If the first one does not
 * exist, the others get the fallback link. */
void spawn_and_link_sprites(EmotionRecord *spawn_table, BattleObject *first_sprite) {
    /* the walk's starting offset and value only come back in its result, which is not used here */
    walk_emotion_records(spawn_table, 0, 0);

    for (s32 index = 0; index < LINKED_SPRITE_COUNT; index++) {
        call_getStructFrom2008450_result found = call_getStructFrom2008450(index);
        if (found.z) {
            continue;
        }

        BattleObject *sprite = found.address;
        if (index == 0) {
            first_sprite = sprite;
        }

        call_sprite_setCoordinates(LINKED_SPRITE_X, LINKED_SPRITE_Y, sprite);
        ((LinkedSpriteRecord *)sprite)->FirstSprite = first_sprite;
    }
}

/* chipTrader_spawnLinkedSprites_804AF84() : r4, r5 and r7 are changed by the callees but must come back
 * as they were on entry. */
Next chipTrader_spawnLinkedSprites_804AF84(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    spawn_and_link_sprites(G(EmotionRecord, A_byte_804A2B0), G(BattleObject, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_initChipTraderFolderNameBackground ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_folder_name_display_buffer(u32 folderIndex, u16 *bufferBase, u32 paletteBank, u32 rowWidth, u32 rowStride);
/* generated wrapper: chatbox_initFolderNameDisplayBuffer_81202FC calls its typed function init_folder_name_display_buffer directly (C values, no guest registers) */
static inline void call_chatbox_initFolderNameDisplayBuffer_81202FC(u32 folderIndex, u16 *bufferBase, u32 paletteBank,
                                                                    u32 rowWidth, u32 rowStride) {
    init_folder_name_display_buffer(folderIndex, bufferBase, paletteBank, rowWidth, rowStride);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_submenu_initChipTraderFolderNameBackground(u32 start_col, u32 start_row,
                                                                                       u32 block_index,
                                                                                       u32 tile_ids_addr, u32 width,
                                                                                       u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

#define FOLDER_NAME_PALETTE_ARG0 10
#define FOLDER_NAME_ARG2         11
#define FOLDER_NAME_ARG3         12
#define NAME_WIDTH_TILES         20
#define NAME_HEIGHT_TILES        2
#define NAME_TILE_X              1
#define NAME_TILE_Y              2
#define NAME_TILE_BLOCK          2

/* Chip Trader screen: render the folder name into its tile buffer and place it on the background. */
void init_chip_trader_folder_name_background(void) {
    call_chatbox_initFolderNameDisplayBuffer_81202FC(FOLDER_NAME_PALETTE_ARG0, unk_2034814, FOLDER_NAME_ARG2,
                                                     FOLDER_NAME_ARG3, NAME_WIDTH_TILES);

    call_CopyBackgroundTiles_submenu_initChipTraderFolderNameBackground(
        NAME_TILE_X, NAME_TILE_Y, NAME_TILE_BLOCK, A_unk_2034814, NAME_WIDTH_TILES, NAME_HEIGHT_TILES);
}

/* submenu_initChipTraderFolderNameBackground(): r4, r5 and r7 come back as the caller had them */
Next submenu_initChipTraderFolderNameBackground(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    init_chip_trader_folder_name_background();
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipTrader_setupSubmenuSprites_804AFE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetHalfwordsResult set_halfwords_on_three(u32 value_a, u32 value_b, u32 first);
/* generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 calls its typed function set_halfwords_on_three directly (C values, no guest registers) */
static inline void call_sprite_setStructHalfwordPairOnThree_8117084(u32 value_a, u32 value_b, u32 first) {
    set_halfwords_on_three(value_a, value_b, first);
}

u32 moveSubmenuEntrySprites(u32 baseX, u32 baseY, u32 firstIndex, u32 r5);

enum {
    SUBMENU_FIRST_SPRITE_INDEX = 3, /* first of the three sprite structs used by the submenu entries */
    TRADER_SUBMENU_ANCHOR_X = 0xCC, /* point the submenu entries are laid out around */
    TRADER_SUBMENU_ANCHOR_Y = 0x1B
};

/* Set up the submenu's sprite halfword pair, then position the submenu entries.
 * The positioning call takes the caller's object value along. */
void setup_submenu_sprites(SubMenu *submenu, u32 object_address) {
    u32 entry_count = submenu->EntryCount;
    u32 shared_value = dword_200ACB0; /* eS200AC80 + 0x30 */

    call_sprite_setStructHalfwordPairOnThree_8117084(entry_count, shared_value, SUBMENU_FIRST_SPRITE_INDEX);
    moveSubmenuEntrySprites(TRADER_SUBMENU_ANCHOR_X, TRADER_SUBMENU_ANCHOR_Y, SUBMENU_FIRST_SPRITE_INDEX,
                            object_address);
}

/* chipTrader_setupSubmenuSprites_804AFE4(r5 = object) */
Next chipTrader_setupSubmenuSprites_804AFE4(void) {
    u32 object = R5;
    setup_submenu_sprites(G(SubMenu, object), object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── chipTraderRollReward ── */
ChipTraderRewardLists select_chip_trader_reward_lists(void);
WeightedPick pick_weighted_random(const u8 *weights, u32 count);
CollectChipsResult collect_flagged_chips(ChipTraderListEntry *chipList, ChipTraderRarityCounts *rarityCounts,
                                         Rec_collect_flagged_chips_work *work);
u32 gather_unowned_chips(const GatherUnownedChipsListEntry *source, GatherUnownedChipsGroupCounts *group_counts,
                         u32 position, Rec_gather_unowned_chips_trader *trader);
PickedEntry pick_random_group_entry(u8 *group_list, u8 *group_enabled, Rec_pick_random_group_entry_obj *obj);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 chip_trader_redraw_chance(u32 chipCountArg, s32 traderArg);
u32 pick_trader_chip_code(u32 chipId, TraderChipEntry *table, u8 *work);
TraderReward draw_redraw_reward(const RedrawRecord *redraw_list, Rec_draw_redraw_reward_trader *trader);

enum {
    TRADER_DRAW_MODES = 2, /* 0: a chip the player has had, 1: one that is new */
    TRADER_RARITY_TIERS = 5
};

/* The chip trader's work area; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x34];
    ChipTraderRarityCounts RarityCounts;
    u8 pad_3C[0x10];
    u32 ChipList; /* 0x4C: address of the chips of this trader */
    u32 TierWeights;
} ChipTraderWork;

/* Collect the chips to draw from: those the player has had or those that are new, as the roll says, and the other ones if
 * there are none. The position of a collected new chip counts on from what the step before it left. Nothing reads it. */
static void collect_trader_candidates(ChipTraderWork *work) {
    WeightedPick mode = pick_weighted_random((const u8 *)(uintptr_t)A_dword_804B008, TRADER_DRAW_MODES);
    bool skip_owned = mode.index != 0;
    u32 position = mode.weight;

    for (;;) {
        if (!skip_owned) {
            CollectChipsResult owned =
                collect_flagged_chips((ChipTraderListEntry *)(uintptr_t)work->ChipList, &work->RarityCounts,
                                      (Rec_collect_flagged_chips_work *)work);
            if (owned.found != 0) {
                return;
            }
            position = owned.listLength;
        }
        if (gather_unowned_chips((const GatherUnownedChipsListEntry *)(uintptr_t)work->ChipList,
                                 (GatherUnownedChipsGroupCounts *)&work->RarityCounts, position,
                                 (Rec_gather_unowned_chips_trader *)work) != 0) {
            return;
        }
        skip_owned = false;
    }
}

/* Pick the chip that the chip trader hands out. */
ChipTraderReward roll_chip_trader_reward(void) {
    ChipTraderWork *work = (ChipTraderWork *)&eS200AC80;
    ChipTraderRewardLists lists = select_chip_trader_reward_lists();

    work->ChipList = lists.first;
    work->TierWeights = lists.second;
    collect_trader_candidates(work);

    u32 tier = pick_weighted_random((const u8 *)(uintptr_t)work->TierWeights, TRADER_RARITY_TIERS).index;
    u32 chip = pick_random_group_entry((u8 *)(uintptr_t)off_804B018[tier], work->RarityCounts.counts,
                                       (Rec_pick_random_group_entry_obj *)work)
                   .value;
    const Rec_getChip8021DA8_chipTraderRollReward_result *record =
        (const Rec_getChip8021DA8_chipTraderRollReward_result *)(uintptr_t)chip_data_ptr_getChip8021DA8(chip).addr;

    if (chip_trader_redraw_chance(chip, record->unk_05) != 0) {
        return (ChipTraderReward){
            chip, pick_trader_chip_code(chip, (TraderChipEntry *)(uintptr_t)work->ChipList, (u8 *)work)};
    }
    TraderReward redrawn =
        draw_redraw_reward((const RedrawRecord *)(uintptr_t)work->ChipList, (Rec_draw_redraw_reward_trader *)work);
    return (ChipTraderReward){redrawn.chip_id, redrawn.code};
}

/* chipTraderRollReward() -> r0 = chip, r1 = its code */
Next chipTraderRollReward(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChipTraderReward reward = roll_chip_trader_reward();
    R0 = reward.chip_id, R1 = reward.chip_code;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipTraderWeightedRandomMaybe_804BD7C ── */
RngStep advance_rng_GetRNG(void);

enum {
    TRADER_RANDOM_MASK = 0x3FF /* only the low 10 bits of the random value are used */
};

/* BIOS Div (svc 6): returns the remainder of numerator / denominator. */
static u32 bios_mod_chipTraderWeightedRandomMaybe_804BD7C(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).remainder;
}

/* Chip Trader: pick a random index from a table of `count` byte weights,
 * each entry being chosen in proportion to its weight. */
WeightedPick pick_weighted_random(const u8 *weights, u32 count) {
    u32 random = advance_rng_GetRNG().result & TRADER_RANDOM_MASK;

    /* Add up all the weights, from the last entry down to the first. */
    u32 total = 0;
    s32 i = count - 1;
    do {
        total += weights[i];
    } while (--i >= 0);

    s32 roll = bios_mod_chipTraderWeightedRandomMaybe_804BD7C(random, total);

    /* Take the first entry at which the running sum reaches the roll. */
    WeightedPick pick;
    s32 running = 0;
    pick.index = 0;
    for (;;) {
        pick.weight = weights[pick.index];
        running += pick.weight;
        if (running >= roll) {
            break;
        }
        pick.index++;
    }
    return pick;
}

/* chipTraderWeightedRandomMaybe_804BD7C(r0 = weight table, r1 = entry count)
 * -> r0 = chosen index, r3 = its weight */
Next chipTraderWeightedRandomMaybe_804BD7C(void) {
    WeightedPick pick = pick_weighted_random(G(u8, R0), R1);
    R0 = pick.index;
    R3 = pick.weight;
    RETURN_TO_CALLER();
}

/* ── chipTrader_gatherFlaggedChips_804BDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_804BDB4(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_804BDB4(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_sub_804BDB4_result *call_getChip8021DA8_sub_804BDB4(u32 which_chip) {
    return G(Rec_getChip8021DA8_sub_804BDB4_result, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    CHIP_FLAG_BASE = 0x1E20, /* event flag for chip N is CHIP_FLAG_BASE + N */
    FOUND_BUFFER_BYTES = 0x1000,
};

/* Walk a zero-terminated chip list and gather the chips whose event flag is set
 * into dword_2035800, tallying how many there are of each rarity. */
CollectChipsResult collect_flagged_chips(ChipTraderListEntry *chipList, ChipTraderRarityCounts *rarityCounts,
                                         Rec_collect_flagged_chips_work *work) {
    CollectChipsResult result;
    const ChipTraderListEntry *list = chipList;
    ChipTraderRarityCounts *tally = rarityCounts;
    u32 found = 0;
    u32 index = 0;
    u16 chip;

    tally->words[0] = 0;
    tally->words[1] = 0;
    call_ZeroFillByWord_sub_804BDB4(A_dword_2035800, FOUND_BUFFER_BYTES);

    while ((chip = list[index].chipId) != 0) {
        /* The wrapper returns true when the chip's flag is clear. */
        if (!call_TestEventFlag_sub_804BDB4(CHIP_FLAG_BASE + chip)) {
            Rec_dword_2035800 *entry = &dword_2035800[found];
            u8 rarity;

            entry->unk_00_u16 = chip;
            entry->unk_02 = index;

            rarity = call_getChip8021DA8_sub_804BDB4(chip)->unk_05;
            tally->counts[rarity]++;
            entry->unk_03 = rarity;
            found++;
        }
        index++;
    }

    result.found = found;
    result.listLength = index;
    work->unk_48 = found;
    return result;
}

/* chipTrader_gatherFlaggedChips_804BDB4: returns the number of flagged chips
 * and the length of the source list. */
Next chipTrader_gatherFlaggedChips_804BDB4(void) {
    CollectChipsResult result = collect_flagged_chips(G(ChipTraderListEntry, R0), G(ChipTraderRarityCounts, R1),
                                                      G(Rec_collect_flagged_chips_work, R5));
    R0 = result.found;
    R3 = result.listLength;
    RETURN_TO_CALLER();
}

/* ── chipTraderGatherUnownedChips ── */

/* one entry of a Chip Trader's candidate list; layout as this function uses it */

/* chips collected per group, cleared by words and counted by bytes; layout as this function uses it */

void zero_fill_by_word(u32 dest, u32 size);

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_chipTraderGatherUnownedChips(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_gather_unowned_chips_chip_data *call_getChip8021DA8_chipTraderGatherUnownedChips(u32 which_chip) {
    return G(Rec_gather_unowned_chips_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

#define UNOWNED_CHIP_LIST_SIZE 0x1000
#define CHIP_OWNED_FLAGS       0x1E20 /* event flag of chip 0 */

/* Chip Trader: from a zero-terminated list of chips, collect those whose event flag is
 * not set into dword_2035800, and count them per group.
 * Each collected entry records the chip, its position in the source list and its group.
 * Stores the number collected in the trader's state and returns it. */
u32 gather_unowned_chips(const GatherUnownedChipsListEntry *source, GatherUnownedChipsGroupCounts *group_counts,
                         u32 position, Rec_gather_unowned_chips_trader *trader) {
    group_counts->words[0] = 0;
    group_counts->words[1] = 0;

    zero_fill_by_word(A_dword_2035800, UNOWNED_CHIP_LIST_SIZE);

    u32 count = 0;
    u32 chip;
    while ((chip = source->chip) != 0) {
        if (call_TestEventFlag_chipTraderGatherUnownedChips(chip + CHIP_OWNED_FLAGS)) { /* flag clear: not owned */
            dword_2035800[count].unk_00_u16 = chip;
            dword_2035800[count].unk_02 = position;

            Rec_gather_unowned_chips_chip_data *chip_data = call_getChip8021DA8_chipTraderGatherUnownedChips(chip);
            u32 group = chip_data->unk_05;
            group_counts->by_group[group]++;

            dword_2035800[count].unk_03 = group;
            count++;
        }
        position++;
        source++;
    }

    trader->unk_48 = count;
    return count;
}

/* chipTraderGatherUnownedChips(r0 = chip list, r1 = per-group counts (8 bytes),
 *                              r3 = first list position, r5 = trader state) -> r0 = count */
Next chipTraderGatherUnownedChips(void) {
    R0 = gather_unowned_chips(G(GatherUnownedChipsListEntry, R0), G(GatherUnownedChipsGroupCounts, R1), R3,
                              G(Rec_gather_unowned_chips_trader, R5));
    RETURN_TO_CALLER();
}

/* ── chipTrader_pickRandomGroupEntry_804BE88 ── */
void zero_fill_by_word(u32 dest, u32 size);
RngStep advance_rng_GetRNG(void);

enum {
    PICK_BUFFER_SIZE = 0x1000,
    PICK_ROLL_MASK = 0x3FF /* the random pick uses the low 10 bits of the random number */
};

/* Return the first group id in the priority list whose enable byte is nonzero. */
static u32 first_enabled_group(u8 *group_list, u8 *group_enabled) {
    u32 i = 0;

    for (;;) {
        u32 group = group_list[i];
        if (group_enabled[group] != 0) {
            return group;
        }
        i++;
    }
}

/* Choose a random entry belonging to the first enabled group.
 * The object's entry count is replaced with the number of entries in that group. */
PickedEntry pick_random_group_entry(u8 *group_list, u8 *group_enabled, Rec_pick_random_group_entry_obj *obj) {
    u32 group = first_enabled_group(group_list, group_enabled);

    zero_fill_by_word(A_dword_2034800, PICK_BUFFER_SIZE);

    /* Copy the group's entries into the pick buffer. */
    s32 remaining = obj->unk_48;
    u32 matches = 0;
    Rec_dword_2035800 *src = dword_2035800;
    Rec_dword_2034800 *dst = dword_2034800;
    bool more;

    do {
        if (src->unk_03 == group) {
            dst->unk_00 = src->unk_00;
            dst += 1;
            matches++;
        }
        src += 1;
        more = remaining > 1;
        remaining--;
    } while (more);

    obj->unk_48 = matches;

    /* Random index: a 10-bit random number modulo the number of matches. */
    u32 roll = advance_rng_GetRNG().result & PICK_ROLL_MASK;
    u32 index = bios_divide(roll, obj->unk_48).remainder;
    Rec_dword_2034800 *entry = &dword_2034800[index];

    PickedEntry picked;
    picked.value = entry->unk_00_u16;
    picked.param = entry->unk_02;
    return picked;
}

/* chipTrader_pickRandomGroupEntry_804BE88(r0 = group priority list, r1 = group enable bytes, r5 = object)
 * -> r0 = entry value, r1 = entry param */
Next chipTrader_pickRandomGroupEntry_804BE88(void) {
    PickedEntry picked = pick_random_group_entry(G(u8, R0), G(u8, R1), G(Rec_pick_random_group_entry_obj, R5));
    R0 = picked.value;
    R1 = picked.param;
    RETURN_TO_CALLER();
}

/* ── chipTraderRedrawChance_804BEEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipSum compute_chip_count(u32 chip_id);
/* generated wrapper: GetTotalChipCount calls its typed function compute_chip_count directly (C values, no guest registers) */
static inline u32 call_GetTotalChipCount(u32 chip_id) {
    return compute_chip_count(chip_id).count;
}

WeightedPick pick_weighted_random(const u8 *weights, u32 count);
/* generated wrapper: chipTraderWeightedRandomMaybe_804BD7C calls its typed function pick_weighted_random directly (C values, no guest registers) */
static inline u32 call_chipTraderWeightedRandomMaybe_804BD7C_chipTraderRedrawChance_804BEEC(u32 weights, u32 count) {
    return pick_weighted_random(G(u8, weights), count).index;
}

#define REDRAW_MIN_TRADER_ARG 3 /* below this, no roll is made */
#define REDRAW_MAX_CHIP_TIER  4 /* highest entry used in the odds table */
#define REDRAW_OUTCOME_COUNT  2 /* number of weights in each odds table */

/* Decide the chip trader's redraw chance. Returns 1 without rolling if traderArg
 * is below 3. Otherwise it rolls on the odds table picked by the total chip
 * count (capped at 4) and returns 1 for a nonzero roll, 0 for a zero roll. */
u32 chip_trader_redraw_chance(u32 chipCountArg, s32 traderArg) {
    if (traderArg < REDRAW_MIN_TRADER_ARG) {
        return 1;
    }

    s32 tier = call_GetTotalChipCount(chipCountArg);
    if (tier >= REDRAW_MAX_CHIP_TIER) {
        tier = REDRAW_MAX_CHIP_TIER;
    }

    /* Table of odds table pointers, one word per tier; */
    u32 oddsTable = off_804B048[tier];
    if (call_chipTraderWeightedRandomMaybe_804BD7C_chipTraderRedrawChance_804BEEC(oddsTable, REDRAW_OUTCOME_COUNT) !=
        0) {
        return 1;
    }
    return 0;
}

/* chipTraderRedrawChance_804BEEC(r0 = chip count argument, r2 = trader argument) -> Z flag */
Next chipTraderRedrawChance_804BEEC(void) {
    u32 callerR5 = R5; /* GetTotalChipCount overwrites r5; the caller expects it back */
    R0 = chip_trader_redraw_chance(R0, (s32)R2);
    R5 = callerR5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipTraderPickCode ── */
WeightedPick pick_weighted_random(const u8 *weights, u32 count);
/* generated wrapper: chipTraderWeightedRandomMaybe_804BD7C calls its typed function pick_weighted_random directly (C values, no guest registers) */
static inline u32 call_chipTraderWeightedRandomMaybe_804BD7C(u32 weights, u32 count) {
    return pick_weighted_random(G(u8, weights), count).index;
}

u8 get_chip_count_of_code(u32 chip_id, u32 code, u32 quantity_offset);

enum {
    TRADER_ENTRY_FIRST_CODE = 2, /* byte offset of the first code in a table entry */
    TRADER_ENTRY_LAST_CODE = 5,
    TRADER_CODE_LIST_END = 0xFF,

    /* offsets of the two candidate lists in the work buffer */
    TRADER_OWNED_CODES = 0x38,
    TRADER_NEW_CODES = 0x40,
    TRADER_LIST_SIZE = TRADER_NEW_CODES - TRADER_OWNED_CODES,

    TRADER_PREFERENCE_CHOICES = 2 /* roll between "new code" and "owned code" */
};

/* layout as this function uses it: the chip trader's work buffer */
typedef struct {
    u8 pad_00[TRADER_OWNED_CODES];
    u8 ownedCodes[TRADER_LIST_SIZE];
    u8 newCodes[TRADER_LIST_SIZE];
} TraderWorkBuffer;

/* Choose the code of a chip handed out by the chip trader.
 * The chip's possible codes are split into those the player already has and
 * those they don't; a new code is preferred 75% of the time, an owned one 25%.
 * If the preferred list is empty, the other one is used. */
u32 pick_trader_chip_code(u32 chipId, TraderChipEntry *table, u8 *work) {
    /* the code (uintptr_t)table's address is passed in as a number */
    const TraderChipEntry *entry = table;
    TraderWorkBuffer *buffer = (TraderWorkBuffer *)work;
    u32 ownedCount = 0;
    u32 newCount = 0;

    while (entry->chipId != chipId) {
        entry++;
    }

    for (u32 offset = TRADER_ENTRY_FIRST_CODE; offset <= TRADER_ENTRY_LAST_CODE; offset++) {
        u8 code = entry->codes[offset - TRADER_ENTRY_FIRST_CODE];
        if (code == TRADER_CODE_LIST_END) {
            break;
        }

        if (get_chip_count_of_code(chipId, code, offset) != 0) {
            buffer->ownedCodes[ownedCount] = code;
            ownedCount++;
        } else {
            buffer->newCodes[newCount] = code;
            newCount++;
        }
    }

    /* nonzero roll = prefer an owned code */
    bool preferOwned = call_chipTraderWeightedRandomMaybe_804BD7C(A_byte_804B068, TRADER_PREFERENCE_CHOICES) != 0;
    bool useOwned = preferOwned ? (ownedCount != 0) : (newCount == 0);

    const u8 *list = useOwned ? buffer->ownedCodes : buffer->newCodes;
    u32 count = useOwned ? ownedCount : newCount;
    u32 index = call_chipTraderWeightedRandomMaybe_804BD7C(A_byte_804B06A, count);

    return list[index];
}

/* chipTraderPickCode(r0 = chip id, r2 = code table, r5 = work buffer) -> r0 = chip id, r1 = code */
Next chipTraderPickCode(void) {
    u32 chipId = R0;
    R1 = pick_trader_chip_code(chipId, G(TraderChipEntry, R2), G(u8, R5));
    R0 = chipId;
    RETURN_TO_CALLER();
}

/* ── chipTraderGetRewardFromRedraw_804BF94 ── */
void zero_fill_by_word(u32 dest, u32 size);
RngStep advance_rng_GetRNG(void);

enum {
    REDRAW_CODES_PER_RECORD = 4,
    REDRAW_CODE_END = 0xFF, /* ends a record's codes early */
    REWARD_POOL_BYTES = 0x1000,
    REWARD_ROLL_MASK = 0x3FF /* random bits used to pick a pool entry */
};

/* Expand the redraw list into the reward pool (one entry per chip/code pair), then draw one entry at random. */
TraderReward draw_redraw_reward(const RedrawRecord *redraw_list, Rec_draw_redraw_reward_trader *trader) {
    zero_fill_by_word(A_dword_2035800, REWARD_POOL_BYTES);

    /* pointer parameter: the exported signature passes the list as u32 */
    const RedrawRecord *record = redraw_list;
    Rec_dword_2035800 *entry = dword_2035800;
    u32 chip_id;
    while ((chip_id = record->ChipId) != 0) {
        for (u32 i = 0; i < REDRAW_CODES_PER_RECORD; i++) {
            u32 code = record->Codes[i];
            if (code == REDRAW_CODE_END) {
                break;
            }
            entry->unk_00_u16 = chip_id;
            entry->unk_02 = code;
            entry++;
        }
        record++;
    }

    /* number of entries in the pool */
    trader->unk_48 = entry - dword_2035800;

    u32 roll = advance_rng_GetRNG().result & REWARD_ROLL_MASK;
    u32 index = bios_divide(roll, trader->unk_48).remainder;
    const Rec_dword_2035800 *picked = &dword_2035800[index];

    TraderReward reward;
    reward.chip_id = picked->unk_00_u16;
    reward.code = picked->unk_02;
    return reward;
}

/* chipTraderGetRewardFromRedraw_804BF94(r0 = redraw list, r5 = trader object)
 * -> r0 = chip ID, r1 = chip code (r8 is left as it was) */
Next chipTraderGetRewardFromRedraw_804BF94(void) {
    TraderReward reward = draw_redraw_reward(G(const RedrawRecord, R0), G(Rec_draw_redraw_reward_trader, R5));
    R0 = reward.chip_id;
    R1 = reward.code;
    RETURN_TO_CALLER();
}

/* ── selectChipTraderRewardList_804BFF0 ── */
/* Number of entries in the chip trader reward table. */
#define CHIP_TRADER_ENTRY_COUNT 5

/* Look up the chip trader reward lists for the current map.
 * Table entries are { (map group << 8) | map number, list pointer, list pointer }.
 * If the current map has no trader entry, `first` is the key of the last table entry
 * and `second` is the current map id.
 * The table is ROM data with no typed declaration, so it is reached by its address. */
ChipTraderRewardLists select_chip_trader_reward_lists(void) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    u32 map_id = (map_group << 8) | map_number;
    Rec_select_chip_trader_reward_lists_entry *table = off_804C01C;
    ChipTraderRewardLists result;
    int i;

    for (i = 0; i < CHIP_TRADER_ENTRY_COUNT; i++) {
        u32 entry_map_id = table[i].unk_00;

        if (entry_map_id == map_id) {
            result.first = table[i].unk_04;
            result.second = table[i].unk_08;
            return result;
        }
        result.first = entry_map_id;
    }

    result.second = map_id;
    return result;
}

/* selectChipTraderRewardList_804BFF0(r10 = toolkit) -> r0, r1 = reward lists */
Next selectChipTraderRewardList_804BFF0(void) {
    ChipTraderRewardLists lists = select_chip_trader_reward_lists();
    R0 = lists.first;
    R1 = lists.second;
    RETURN_TO_CALLER();
}
