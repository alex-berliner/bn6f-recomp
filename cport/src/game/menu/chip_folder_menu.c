/*
 * menu/chip_folder_menu.c
 * The chip folder menu.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── submenu_restoreSnapshot ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

#define SUBMENU_SNAPSHOT_SIZE        0x80
#define SUBMENU_RESTORED_JO_01       0x10
#define MAIN_JUMPTABLE_AFTER_RESTORE 0x28

/* Restore the submenu state from its saved snapshot, restart its state bytes and
 * switch the main jumptable. Returns the carry left by the copy. */
bool restore_submenu_snapshot(void) {
    CopyWordsFlags copy = copy_words_CopyWords(A_unk_2037780, A_sSubmenu, SUBMENU_SNAPSHOT_SIZE);

    sSubmenu.idx_00 = 0;
    sSubmenu.JumpOffset01 = SUBMENU_RESTORED_JO_01; /* sSubmenu.jo_01 */
    sSubmenu.JumpOffset02 = 0;                      /* sSubmenu.unk_02 */

    *eToolkit.MainJumptableIndexPtr = MAIN_JUMPTABLE_AFTER_RESTORE;

    return copy.carry;
}

Next submenu_restoreSnapshot(void) {
    u32 saved_r3 = R3;
    cpu.c = restore_submenu_snapshot();
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── HandleChipFolderMenu8123434 ── */
void chip_folder_screen_init(u32 state_flags, SubMenu *menu);
void run_folder_screen_frame(SubMenu *menu, u32 sound_param);
void run_folder_screen_exit_frame(SubMenu *menu);
void chip_folder_init_gfx(u32 state_flags, SubMenu *menu);
void chip_folder_on_enter(SubMenu *submenu, u32 state_flags);

/* States of the chip folder screen, as byte offsets into its handler table. */
enum {
    FOLDER_MENU_INIT = 0x00,
    FOLDER_MENU_RUN = 0x04,
    FOLDER_MENU_EXIT = 0x08,
    FOLDER_MENU_INIT_GFX = 0x0C,
    FOLDER_MENU_ENTER = 0x10
};

/* Run the handler of the chip folder screen's state. */
void handle_chip_folder_menu(SubMenu *menu, u32 sound_param) {
    u32 state = menu->JumpOffset01;
    switch (state) {
    case FOLDER_MENU_INIT:
        chip_folder_screen_init(state, menu);
        break;
    case FOLDER_MENU_RUN:
        run_folder_screen_frame(menu, sound_param);
        break;
    case FOLDER_MENU_EXIT:
        run_folder_screen_exit_frame(menu);
        break;
    case FOLDER_MENU_INIT_GFX:
        chip_folder_init_gfx(state, menu);
        break;
    case FOLDER_MENU_ENTER:
        chip_folder_on_enter(menu, state);
        break;
    default: /* past the handler table */
        break;
    }
}

/* HandleChipFolderMenu8123434(r2 = sound parameter, r5 = menu) */
Next HandleChipFolderMenu8123434(void) {
    u32 menu = R5;
    handle_chip_folder_menu(G(SubMenu, menu), R2);
    R5 = menu;
    RETURN_TO_CALLER();
}

/* ── chipFolder_screenInit_812345C ── */
void init_battle_object_chipFolder_initVramAndState_81237E0(u32 wipe_video, u32 state_flags, SubMenu *menu);
void chip_folder_load_gfx(void);
void reset_records(u32 *flag_word);
u32 spawn_emotion_records(EmotionRecord *record);
void refresh_chip_stats(SubMenu *menu);
void draw_battle_background(SubMenu *menu);
void handle_move_alignment(Rec_handle_move_alignment_move *moveTable, EmotionRecord *spawnTable, u32 curX, u32 curY,
                           u32 flagObject, SubMenu *object, u32 statToClear);
void setup_pet_navis(Rec_setup_pet_navis_recordTable *recordTable, u32 *spawnTables, u32 attackArg1, u32 attackArg2,
                     u32 *attackParamTable, SubMenu *battleObj);
void init_folder_entry_list(const u8 *entry_count_ptr, const u8 *selected_entry);

/* Set up the chip folder screen from scratch: video memory, graphics, records, chip list and navi pictures. */
void chip_folder_screen_init(u32 state_flags, SubMenu *menu) {
    u32 flag_word;
    init_battle_object_chipFolder_initVramAndState_81237E0(true, state_flags, menu);
    chip_folder_load_gfx();
    reset_records(&flag_word);
    spawn_emotion_records((EmotionRecord *)(uintptr_t)A_byte_8123400);
    refresh_chip_stats(menu);
    draw_battle_background(menu);
    handle_move_alignment((Rec_handle_move_alignment_move *)unk_201D220, (EmotionRecord *)(uintptr_t)A_byte_81233D8,
                          CHIP_LIST_X, CHIP_LIST_Y, CHIP_LIST_FLAG, menu, A_eToolkit);
    setup_pet_navis((Rec_setup_pet_navis_recordTable *)unk_201D220, (u32 *)(uintptr_t)A_off_81234FC, CHIP_LIST_X,
                    CHIP_LIST_Y, (u32 *)(uintptr_t)A_byte_8123508, menu);
    init_folder_entry_list((const u8 *)eToolkit.S2001c04_Ptr + FOLDER_ENTRY_COUNT_OFFSET, &menu->SubStateOffset);
}

/* chipFolder_screenInit_812345C(r1 = state flags, r5 = menu) */
Next chipFolder_screenInit_812345C(void) {
    u32 saved_r6 = R6;
    chip_folder_screen_init(R1, G(SubMenu, R5));
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── chipFolder_init_812349C ── */
void init_battle_object_chipFolder_initVramAndState_81237E0(u32 wipe_video, u32 state_flags, SubMenu *menu);
void chip_folder_load_gfx(void);
void reset_records(u32 *flag_word);
u32 spawn_emotion_records(EmotionRecord *record);
void refresh_chip_stats(SubMenu *menu);
void draw_battle_background(SubMenu *menu);
void handle_move_alignment(Rec_handle_move_alignment_move *moveTable, EmotionRecord *spawnTable, u32 curX, u32 curY,
                           u32 flagObject, SubMenu *object, u32 statToClear);
void setup_pet_navis(Rec_setup_pet_navis_recordTable *recordTable, u32 *spawnTables, u32 attackArg1, u32 attackArg2,
                     u32 *attackParamTable, SubMenu *battleObj);
void init_folder_entry_list(const u8 *entry_count_ptr, const u8 *selected_entry);

/* Set up the chip folder screen again, without wiping the video memory. */
void chip_folder_init_gfx(u32 state_flags, SubMenu *menu) {
    u32 flag_word;
    init_battle_object_chipFolder_initVramAndState_81237E0(false, state_flags, menu);
    chip_folder_load_gfx();
    reset_records(&flag_word);
    spawn_emotion_records((EmotionRecord *)(uintptr_t)A_byte_8123400);
    refresh_chip_stats(menu);
    draw_battle_background(menu);
    handle_move_alignment((Rec_handle_move_alignment_move *)unk_201D220, (EmotionRecord *)(uintptr_t)A_byte_81233D8,
                          CHIP_LIST_X, CHIP_LIST_Y, CHIP_LIST_FLAG, menu, A_eToolkit);
    setup_pet_navis((Rec_setup_pet_navis_recordTable *)unk_201D220, (u32 *)(uintptr_t)A_off_81234FC, CHIP_LIST_X,
                    CHIP_LIST_Y, (u32 *)(uintptr_t)A_byte_8123508, menu);
    init_folder_entry_list((const u8 *)eToolkit.S2001c04_Ptr + FOLDER_ENTRY_COUNT_OFFSET, &menu->SubStateOffset);
}

/* chipFolder_init_812349C(r1 = state flags, r5 = menu) */
Next chipFolder_init_812349C(void) {
    u32 saved_r6 = R6;
    chip_folder_init_gfx(R1, G(SubMenu, R5));
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── chipFolder_onEnter ── */
enum {
    CHIP_FOLDER_STATE_AFTER_ENTER = 0x18, /* screen state that follows the entry setup */
    SPAWN_DEFAULT_RECORDS = 0             /* selector of the first record table */
};

void chip_folder_init_gfx(u32 state_flags, SubMenu *menu);
void spawn_records_from_selected_table(u32 selector);

/* Entering the chip folder screen: set up its graphics, spawn the default
 * records, then advance the screen state.
 * The flags are handed on unchanged to the graphics setup. */
void chip_folder_on_enter(SubMenu *submenu, u32 state_flags) {
    chip_folder_init_gfx(state_flags, submenu);
    spawn_records_from_selected_table(SPAWN_DEFAULT_RECORDS);
    submenu->JumpOffset02 = CHIP_FOLDER_STATE_AFTER_ENTER;
}

/* 081234DC: chipFolder_onEnter(r1, r4, r5, r6) -> r5 */
Next chipFolder_onEnter(void) {
    u32 submenu = R5;
    chip_folder_on_enter(G(SubMenu, submenu), R1);
    R5 = submenu;
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateHandlerByType_8123514 ── */
void battle_state_update_battle_updateFrame_8123558(u32 battle_object, BattleState *battle, u32 range_param);
ChipUseInputResult handle_chip_use_submenu_input(SubMenu *menu, u32 soundParam, u32 rangeParam, u32 visibleLast,
                                                 u32 wrapFlag);
void clear_chatbox_during_fade(SubMenu *submenu);
void dispatch_menu_frame(SubMenu *menu);
u32 hide_when_event_flag8_set(SubMenu *chatbox);
void restore_chatbox(SubMenu *submenu);
void setup_ai_attack_state(SubMenu *menu, u32 aiData);
void queue_folder_scroll_marker(const SubMenu *menu);
SubMenu *draw_character_stat_block(SubMenu *menu);
void pet_menu_draw_status_icons(SubMenu *menu);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);

/* Selectors of off_812353C (a byte offset; the ROM words, in order: 0x08123559, 0x081235a5, 0x08123645, 0x0812365d, 0x0812377d,
 * 0x08123791, 0x08123575). */
enum {
    FOLDER_SCREEN_FADE_IN = 0x00,
    FOLDER_SCREEN_CHOOSE = 0x04,
    FOLDER_SCREEN_CLEAR_CHATBOX = 0x08,
    FOLDER_SCREEN_POPUP_MENU = 0x0C,
    FOLDER_SCREEN_WAIT_CHATBOX = 0x10,
    FOLDER_SCREEN_RESTORE_CHATBOX = 0x14,
    FOLDER_SCREEN_RETURN = 0x18
};

/* One frame of the chip folder screen: run the handler of the screen's state, then draw the selection marker,
 * the chip counts and the status icons and update the screen's sprites. */
void run_folder_screen_frame(SubMenu *menu, u32 sound_param) {
    switch (menu->JumpOffset02) {
    case FOLDER_SCREEN_FADE_IN:
        battle_state_update_battle_updateFrame_8123558((uintptr_t)menu, (BattleState *)menu, 0);
        break;
    case FOLDER_SCREEN_CHOOSE:
        handle_chip_use_submenu_input(menu, sound_param, 0, 0, 0);
        break;
    case FOLDER_SCREEN_CLEAR_CHATBOX:
        clear_chatbox_during_fade(menu);
        break;
    case FOLDER_SCREEN_POPUP_MENU:
        dispatch_menu_frame(menu);
        break;
    case FOLDER_SCREEN_WAIT_CHATBOX:
        hide_when_event_flag8_set(menu);
        break;
    case FOLDER_SCREEN_RESTORE_CHATBOX:
        restore_chatbox(menu);
        break;
    case FOLDER_SCREEN_RETURN:
        setup_ai_attack_state(menu, 0);
        break;
    default: /* past the handler table */
        break;
    }
    queue_folder_scroll_marker(menu);
    draw_character_stat_block(menu);
    pet_menu_draw_status_icons(menu);
    run_all_update_handlers();
    update_estruct_sprites();
}

/* battleObject_runUpdateHandlerByType_8123514(r2 = sound parameter, r5 = menu) */
Next battleObject_runUpdateHandlerByType_8123514(void) {
    u32 menu = R5;
    run_folder_screen_frame(G(SubMenu, menu), R2);
    R5 = menu;
    RETURN_TO_CALLER();
}

/* ── battle_updateFrame_8123558 ── */
u32 apply_ai_data_to_attack_table(u32 battle_object, u32 range_param);
u32 run_attack_table_apply(u32 object);
u32 run_ai_turn_phase_8123C00(u32 battleObject);
u32 screen_fade_active_flag(void);

enum {
    FADE_SLOT_ACTIVE = 1,        /* screen fade flag while the fade is still running */
    BATTLE_PHASE_AFTER_FADE = 4, /* battle state phase that follows the screen fade */
};

/* Run three battle-update sub-routines; once the screen fade is no longer active, set the battle
 * object's state phase to BATTLE_PHASE_AFTER_FADE. */
void battle_state_update_battle_updateFrame_8123558(u32 battle_object, BattleState *battle, u32 range_param) {
    apply_ai_data_to_attack_table(battle_object, range_param);
    run_attack_table_apply(battle_object);
    run_ai_turn_phase_8123C00(battle_object);

    /* Fade finished: advance the battle object to the post-fade phase. */
    if (screen_fade_active_flag() != FADE_SLOT_ACTIVE) {
        battle->StatePhase = BATTLE_PHASE_AFTER_FADE;
    }
}

/* battle_updateFrame_8123558(r5 = battle object, r6 = range parameter) */
Next battle_updateFrame_8123558(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    battle_state_update_battle_updateFrame_8123558(R5, G(BattleState, R5), R6);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8123574 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 apply_ai_data_to_attack_table(u32 battle_object, u32 range_param);
/* generated wrapper: battleObject_applyAIDataToAttackTable_8123BC0 calls its typed function apply_ai_data_to_attack_table directly (C values, no guest registers) */
static inline u32 call_battleObject_applyAIDataToAttackTable_8123BC0_sub_8123574(u32 battle_object, u32 range_param) {
    return apply_ai_data_to_attack_table(battle_object, range_param);
}

u32 run_attack_table_apply(u32 object);
/* generated wrapper: battleObject_runAttackTableApply_8123BE0 calls its typed function run_attack_table_apply directly (C values, no guest registers) */
static inline u32 call_battleObject_runAttackTableApply_8123BE0_sub_8123574(u32 object) {
    return run_attack_table_apply(object);
}

u32 run_ai_turn_phase_8123C00(u32 battleObject);
/* generated wrapper: battleObject_runAITurnPhase_8123C00 calls its typed function run_ai_turn_phase_8123C00 directly (C values, no guest registers) */
static inline u32 call_battleObject_runAITurnPhase_8123C00_sub_8123574(u32 battleObject) {
    return run_ai_turn_phase_8123C00(battleObject);
}

BattleObject *refresh_slot_for_status_index(BattleObject *objectAddr, const u32 *spawnOffsets);
/* generated wrapper: battleObject_refreshSlotForStatusIndex_8123D70 calls its typed function refresh_slot_for_status_index directly (C values, no guest registers) */
static inline u32 call_battleObject_refreshSlotForStatusIndex_8123D70(u32 objectAddr) {
    BattleObject *result = refresh_slot_for_status_index(G(BattleObject, objectAddr), G(u32, A_byte_8123D90));
    return (u32)(uintptr_t)result;
}

u32 setup_sprite_animation(u32 structKey, u32 animationIndex);

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_8123574(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

enum {
    ATTACK_MODE = 2,           /* mode the object is driven into */
    ATTACK_MODE_ANIMATION = 3, /* animation started on entering the mode */
    STATE_AFTER_FADE = 0x0C,   /* state entered once no screen fade is running */
};

/* Set up the object's AI and attack data, start its animation, and move it on
 * to the next state if no screen fade is still running. */
void setup_ai_attack_state(SubMenu *menu, u32 aiData) {
    u32 object = (uintptr_t)menu;

    menu->CursorA = ATTACK_MODE;

    call_battleObject_applyAIDataToAttackTable_8123BC0_sub_8123574(object, aiData);
    call_battleObject_runAttackTableApply_8123BE0_sub_8123574(object);
    call_battleObject_runAITurnPhase_8123C00_sub_8123574(object);
    call_battleObject_refreshSlotForStatusIndex_8123D70(object);
    setup_sprite_animation(1, ATTACK_MODE_ANIMATION);

    if (!call_IsScreenFadeActive_sub_8123574()) {
        menu->JumpOffset02 = STATE_AFTER_FADE;
        menu->JumpOffset03 = 0; /* restart its sub-state */
    }
}

/* sub_8123574(r5 = object, r6 = AI data) -> r5 */
Next sub_8123574(void) {
    u32 object = R5;
    setup_ai_attack_state(G(SubMenu, object), R6);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_handleChipUseSubmenuInput_81235A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 sound_param);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 object_slot_flag_set(BattleObject *object);
void spawn_records_from_selected_table(u32 selector);
u32 setup_sprite_animation(u32 structKey, u32 animationIndex);
GridCursorMove move_grid_cursor(u32 keys, u32 window_rows, u32 wrap_enabled, SubMenu *base, u32 offset);
CursorMove move_cursor_left_right(u32 keys, u32 count, u32 flags, u32 index);
void refresh_chip_stats(SubMenu *me_addr);
void draw_battle_background(SubMenu *battle_obj);
u32 apply_ai_data_to_attack_table(u32 battle_object, u32 range_param);
u32 run_attack_table_apply(u32 object);
u32 run_ai_turn_phase_8123C00(u32 battleObject);

enum {
    GRID_ENTRY_COUNT = 0x1A,         /* entry count given to each of the three grid lists */
    EXIT_FADE_SELECTION = 8,         /* submenu selection confirmed when leaving */
    CHIP_CONFIRM_ANIMATION = 3,      /* sprite animation started on confirming a chip */
    MENU_STATE_CHIP_CONFIRMED = 0x0C /* menu state entered after A */
};

/* layout as this function uses it: the number of positions of the left/right cursor */
typedef struct {
    u8 pad_00[5];
    u8 TabCount;
} ChipUseTabInfo;

/* Runs when A is not pressed: moves the grid cursor, then the left/right list cursor.
 * Returns the menu. */
static SubMenu *handle_chip_use_cursor(SubMenu *menu, ChipUseInputResult *result) {
    menu->EntryCount = GRID_ENTRY_COUNT;
    menu->PieceXOrCount = GRID_ENTRY_COUNT;
    menu->PageScrollPrev = GRID_ENTRY_COUNT;

    /* Grid cursor, moved with the held D-pad state. */
    u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;
    u32 gridOffset = dword_8123640[menu->SubStateOffset];
    GridCursorMove grid = move_grid_cursor(held, 1, 0, menu, gridOffset);
    result->visible_last = grid.visible_last;
    result->wrap_flag = grid.wrap_flag;
    menu = grid.base;
    if (grid.result != 0) {
        return menu; /* grid handled the input: skip the list cursor */
    }

    /* List cursor (left/right), reading its inputs fresh from memory. */
    u32 heldNow = eToolkit.JoypadPtr->LowSensitivityHeld;
    u32 tabCount = ((ChipUseTabInfo *)eToolkit.S2001c04_Ptr)->TabCount;
    u32 newCursor = move_cursor_left_right(heldNow, tabCount, 0, menu->SubStateOffset).index;
    if (newCursor != menu->SubStateOffset) {
        menu->SubStateOffset = newCursor; /* cursor moved: refresh the chip-use stats */
        refresh_chip_stats(menu);
    }
    return menu;
}

/* Draws the battle background and runs the battle-object AI and attack-table updates
 * that end every frame of this submenu. Returns the menu object. */
static u32 finish_submenu_frame(SubMenu *menu, u32 rangeParam) {
    draw_battle_background(menu);
    u32 current = apply_ai_data_to_attack_table((uintptr_t)menu, rangeParam);
    current = run_attack_table_apply(current);
    return run_ai_turn_phase_8123C00(current);
}

/* Chip-use submenu input: START+B leaves with the exit fade, A confirms the chip,
 * otherwise the cursors move. */
ChipUseInputResult handle_chip_use_submenu_input(SubMenu *menu, u32 soundParam, u32 rangeParam, u32 visibleLast,
                                                 u32 wrapFlag) {
    ChipUseInputResult result;
    result.visible_last = visibleLast;
    result.wrap_flag = wrapFlag;

    if (!call_IsButtonPressed(JOYPAD_START | JOYPAD_B)) {
        /* START+B: fade out and play the exit sound. */
        submenu_confirm_exit_and_fade(EXIT_FADE_SELECTION, menu, soundParam);
        play_sound_effect(SOUND_EXIT_SUBMENU, soundParam);
    } else if (call_IsButtonPressed(JOYPAD_A)) {
        /* No A press: move the cursors. */
        menu = handle_chip_use_cursor(menu, &result);
    } else {
        /* A: confirm the selection and reset the menu state. */
        u32 slotFlag = object_slot_flag_set((BattleObject *)menu);
        spawn_records_from_selected_table(slotFlag);
        play_sound_effect(SOUND_MENU_SELECT, soundParam);
        setup_sprite_animation(1, CHIP_CONFIRM_ANIMATION);
        menu->JumpOffset02 = MENU_STATE_CHIP_CONFIRMED;
        menu->JumpOffset03 = 0;
        menu->CursorA = 0;
    }

    result.menu = finish_submenu_frame(menu, rangeParam);
    return result;
}

/* battle_handleChipUseSubmenuInput_81235A4(r2 = sound parameter, r5 = menu, r6 = range parameter) -> r5, r9, r12 */
Next battle_handleChipUseSubmenuInput_81235A4(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    ChipUseInputResult result = handle_chip_use_submenu_input(G(SubMenu, R5), R2, R6, R9, R12);
    R5 = result.menu;
    R9 = result.visible_last;
    R12 = result.wrap_flag;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_resetIfFading_8123644 ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_query_screen_fade(u32 *out_r0) {
    u32 result = screen_fade_active_flag();
    *out_r0 = result;
    return ((u32)result == (u32)1);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_reset(void) {
    hide_chatbox_visible();
}

enum {
    SUBMENU_STATE_AFTER_FADE_RESET = 0x20 /* state the submenu is put in once a fade has reset the chatbox */
};

/* While the screen fade check does not report a match, hide the chatbox and
 * restart the submenu's state and jump offsets. */
void clear_chatbox_during_fade(SubMenu *submenu) {
    u32 fade_flag;

    if (call_query_screen_fade(&fade_flag)) {
        return;
    }

    call_chatbox_reset();
    submenu->idx_00 = SUBMENU_STATE_AFTER_FADE_RESET;
    submenu->JumpOffset01 = 0;
    submenu->JumpOffset02 = 0;
}

Next chatbox_resetIfFading_8123644(void) {
    clear_chatbox_during_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_812365C ── */
void advance_state_if_sprite_flagged(BattleObject *object);
void pet_navi_menu_frame(SubMenu *menu);

/* Byte offsets of the menu-frame handlers, as stored in the menu's state byte. */
enum { MENU_FRAME_WAIT_FOR_SPRITE = 0, MENU_FRAME_PET_NAVI_INPUT = 4 };

/* Pick the menu-frame handler from the menu's state byte and run it. */
void dispatch_menu_frame(SubMenu *menu) {
    switch (menu->JumpOffset03) {
    case MENU_FRAME_WAIT_FOR_SPRITE:
        advance_state_if_sprite_flagged((BattleObject *)menu);
        break;
    case MENU_FRAME_PET_NAVI_INPUT:
        pet_navi_menu_frame(menu);
        break;
    default:
        break; /* past the two-entry handler table: out of domain */
    }
}

/* sub_812365C(r5 = menu): run this frame's handler for the menu. */
Next sub_812365C(void) {
    u32 menu = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    dispatch_menu_frame(G(SubMenu, menu));
    R5 = menu;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceStateIfSpriteFlagged_8123678 ── */
/* Object state written by the sprite-flag check: the object is advanced. */
enum { OBJECT_STATE_ADVANCED = 4 };

frame_mask_result test_frame_params_mask_c0(u32 lookup_key, u32 preserved_arg);

typedef struct {
    BattleObject *object;
} call_sub_8123D70_result;
BattleObject *refresh_slot_for_status_index(BattleObject *objectAddr, const u32 *spawnOffsets);
/* generated wrapper: battleObject_refreshSlotForStatusIndex_8123D70 calls its typed function refresh_slot_for_status_index directly (C values, no guest registers) */
static inline call_sub_8123D70_result call_sub_8123D70(BattleObject *object) {
    BattleObject *result = refresh_slot_for_status_index(object, G(u32, A_byte_8123D90));
    return (call_sub_8123D70_result){result};
}

/* If the sprite's current frame has the tested status bits set, put the object in the
 * advanced state and refresh the spawn slot for its status index. Otherwise do nothing. */
void advance_state_if_sprite_flagged(BattleObject *object) {
    frame_mask_result test = test_frame_params_mask_c0(0, (uintptr_t)object);

    if (test.flag == 0) {
        return;
    }

    object->ListIndex = OBJECT_STATE_ADVANCED;
    call_sub_8123D70(object);
}

/* battleObject_advanceStateIfSpriteFlagged_8123678(r5 r10 lr) -> r5 */
Next battleObject_advanceStateIfSpriteFlagged_8123678(void) {
    u32 object = R5;
    advance_state_if_sprite_flagged(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── petNaviMenuFrame_812368C ── */
u32 read_pressed_buttons(void);
u32 setup_sprite_animation(u32 structKey, u32 animationIndex);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_entry_if_present(u32 entryId);
u32 object_slot_flag_set(BattleObject *object);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
ElementFolderOutcome try_give_element_folder(u32 skip_check);
u32 battle_getPlayerCurState(u32 playerIndex);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void start_chatbox_script(u32 script_index);
BattleObject *refresh_slot_for_status_index(BattleObject *objectAddr, const u32 *spawnOffsets);
CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index);

enum {
    NAVI_MENU_CLOSE = 4, /* the steps of the menu */
    NAVI_MENU_EQUIP = 0xC,
    NAVI_MENU_MESSAGE = 0x10,
    NAVI_MENU_FADE = 0xC,
    NAVI_MENU_FADE_FRAMES = 0x10,
    NAVI_MENU_STAT = 0x2D,
    SOUND_EQUIPPED = 0x182,
    SCRIPT_CANNOT_EQUIP = 8,
    SCRIPT_CANNOT_EQUIP_OTHER = 9,
    OTHER_STATE_KIND = 2,
    NAVI_MENU_ROWS = 3
};

/* Close the menu with a sound. */
static void close_navi_menu(SubMenu *menu, u32 sound) {
    menu->JumpOffset02 = NAVI_MENU_CLOSE;
    setup_sprite_animation(1, 0);
    play_sound_effect(sound, 0);
    update_entry_if_present(0);
}

/* Give the navi the chosen value, unless its folder does not allow that: then the old one comes back, with a message. */
static void equip_from_navi_menu(SubMenu *menu) {
    u32 old_value = find_curpet_navi_stats_byte(menu->PetSlot, NAVI_MENU_STAT).value;

    store_cur_pet_navi_stats_byte(menu->PetSlot, NAVI_MENU_STAT, menu->SubStateOffset);
    if (try_give_element_folder(1).code == 0) {
        close_navi_menu(menu, SOUND_EQUIPPED);
        return;
    }

    store_cur_pet_navi_stats_byte(menu->PetSlot, NAVI_MENU_STAT, old_value);
    start_chatbox_script(battle_getPlayerCurState(menu->SubStateOffset) >> 4 < OTHER_STATE_KIND
                             ? SCRIPT_CANNOT_EQUIP
                             : SCRIPT_CANNOT_EQUIP_OTHER);
    menu->JumpOffset02 = NAVI_MENU_MESSAGE;
    update_entry_if_present(0);
}

/* One frame of the choice menu of the navi: B closes it, A runs the chosen row, and Up and Down move the cursor. The menu
 * has only one row when the object's flag is set. */
void pet_navi_menu_frame(SubMenu *menu) {
    /* off_8123768: the step that each row goes to, for the menu of three rows and the one of a single row */
    const u8 *const *row_steps = (const u8 *const *)(uintptr_t)A_off_8123768;
    const u32 *spawn_offsets = (const u32 *)(uintptr_t)A_byte_8123D90;

    if (read_pressed_buttons() & JOYPAD_B) {
        close_navi_menu(menu, SOUND_EXIT_SUBMENU);
        return;
    }

    u32 single_row = object_slot_flag_set((BattleObject *)menu);
    if (read_pressed_buttons() & JOYPAD_A) {
        play_sound_effect(SOUND_MENU_SELECT, 0);
        menu->JumpOffset02 = row_steps[single_row][menu->CursorA];
        if (menu->JumpOffset02 == NAVI_MENU_EQUIP) {
            equip_from_navi_menu(menu);
            return;
        }
        set_screen_fade(NAVI_MENU_FADE, NAVI_MENU_FADE_FRAMES, 0);
    } else {
        menu->CursorA = move_cursor_up_down(eToolkit.JoypadPtr->LowSensitivityHeld, single_row ? 1 : NAVI_MENU_ROWS, 1,
                                            menu->CursorA)
                            .index;
    }
    refresh_slot_for_status_index((BattleObject *)menu, spawn_offsets);
}

/* petNaviMenuFrame_812368C(r5 = menu) */
Next petNaviMenuFrame_812368C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    pet_navi_menu_frame(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_hideWhenEventFlag8Set_812377C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C
call_chatbox_mask_eFlags2009F38_chatbox_hideWhenEventFlag8Set_812377C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C){result == 0, (s32)result < 0};
}

u32 hide_chatbox_visible(void);
typedef struct {
    bool z;
    bool n;
} call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C;
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C
call_chatbox_8040818_chatbox_hideWhenEventFlag8Set_812377C(void) {
    u32 result = hide_chatbox_visible();
    return (call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C){result == 0, (s32)result < 0};
}

enum {
    HIDE_CHATBOX_EVENT_FLAG_MASK = 8, /* chatbox event flag that requests hiding */
    CHATBOX_JUMP_OFFSET_HIDDEN = 4    /* chatbox state once it is being hidden */
};

#define NEGATIVE_WITNESS (1u << 31)

/* Sets the N and Z flags to match a result with the given zero and negative state.
 * Returned as a value for SET_FLAGS_NZ: 0 gives Z, a value with bit 31 set gives N, anything else gives neither. */
static u32 nz_witness(bool zero, bool negative) {
    if (negative) {
        return NEGATIVE_WITNESS;
    }
    return zero ? 0u : 1u;
}

/* Does nothing if the hide-chatbox event flag is clear.
 * Otherwise moves the chatbox to its hidden state and hides it.
 * Returns a flag witness for the flags the original leaves behind:
 * the flag test's on the early exit, the hide call's otherwise. */
u32 hide_when_event_flag8_set(SubMenu *chatbox) {
    call_chatbox_mask_eFlags2009F38_result_chatbox_hideWhenEventFlag8Set_812377C mask =
        call_chatbox_mask_eFlags2009F38_chatbox_hideWhenEventFlag8Set_812377C(HIDE_CHATBOX_EVENT_FLAG_MASK);

    if (mask.z) {
        return nz_witness(mask.z, mask.n);
    }

    chatbox->JumpOffset02 = CHATBOX_JUMP_OFFSET_HIDDEN;
    call_chatbox_8040818_result_chatbox_hideWhenEventFlag8Set_812377C hidden =
        call_chatbox_8040818_chatbox_hideWhenEventFlag8Set_812377C();
    return nz_witness(hidden.z, hidden.n);
}

/* chatbox_hideWhenEventFlag8Set_812377C: r5 -> nz */
Next chatbox_hideWhenEventFlag8Set_812377C(void) {
    SET_FLAGS_NZ(hide_when_event_flag8_set(G(SubMenu, R5)));
    RETURN_TO_CALLER();
}

/* ── chatbox_restore_8123790 ── */
u32 screen_fade_active_flag(void);
u32 hide_chatbox_visible(void);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
void start_main_state_4c(u32 fieldValue);
void zero_fill_by_word(u32 dest, u32 size);

enum {
    SUBMENU_SNAPSHOT_SIZE_chatbox_restore_8123790 = 0x80, /* bytes of submenu state saved and then cleared */
};

/* Unless the screen fade check reports active, hide the chatbox, copy the
 * submenu state to unk_2037780, start main state 0x4C with the submenu's
 * sub-state byte, then clear the submenu state. */
void restore_chatbox(SubMenu *submenu) {
    if (screen_fade_active_flag() == 1) {
        return;
    }

    hide_chatbox_visible();
    copy_words_CopyWords((uintptr_t)submenu, A_unk_2037780, SUBMENU_SNAPSHOT_SIZE_chatbox_restore_8123790);
    start_main_state_4c(submenu->SubStateOffset);
    zero_fill_by_word((uintptr_t)submenu, SUBMENU_SNAPSHOT_SIZE_chatbox_restore_8123790);
}

/* chatbox_restore_8123790(r5 = submenu state) -> r5 unchanged */
Next chatbox_restore_8123790(void) {
    restore_chatbox(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── pet_menu_runFrame_81237BC ── */
void queue_folder_scroll_marker(const SubMenu *menu);
SubMenu *draw_character_stat_block(SubMenu *menu);
void pet_menu_draw_status_icons(SubMenu *menu);
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
u32 screen_fade_active_flag(void);
u32 pet_menuExitToMap(void);

enum { FOLDER_FADE_RUNNING = 1 };

/* One frame of the chip folder screen while it closes: draw it as usual, and go back to the map once the fade to black
 * has ended. */
void run_folder_screen_exit_frame(SubMenu *menu) {
    queue_folder_scroll_marker(menu);
    draw_character_stat_block(menu);
    pet_menu_draw_status_icons(menu);
    run_all_update_handlers();
    update_estruct_sprites();
    if (screen_fade_active_flag() != FOLDER_FADE_RUNNING) {
        pet_menuExitToMap();
    }
}

/* pet_menu_runFrame_81237BC(r5 = menu) */
Next pet_menu_runFrame_81237BC(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    run_folder_screen_exit_frame(G(SubMenu, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipFolder_initVramAndState_81237E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_sub_8120CC8_result_sub_81237E0;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_sub_8120CC8_result_sub_81237E0 call_sub_8120CC8_sub_81237E0(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_sub_8120CC8_result_sub_81237E0){result.index, result.byte};
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_81237E0(void) {
    return read_cur_pet_navi().navi;
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_sub_81237E0(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_81237E0(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

enum {
    NAVI_STATS_SUBSTATE_OFFSET = 0x2D,  /* NaviStats byte copied into the submenu on a full init */
    CHIP_FOLDER_OVERLAY_PALETTE = 0x10, /* overlay palette table entry */
    CHIP_FOLDER_LCD_CONTROL = 0x1F40,   /* display control value of this screen */
    CHIP_FOLDER_FIRST_STATE = 4,        /* submenu jump offset to run after the init */
    CHIP_FOLDER_FADE_TYPE = 8,
    CHIP_FOLDER_FADE_STEP = 0x10
};

/* Initialise the chip folder submenu.  When `wipe_video` is non-zero, VRAM and
 * the palette buffer are also cleared and a navi stats byte is copied into the
 * submenu. */
void init_battle_object_chipFolder_initVramAndState_81237E0(u32 wipe_video, u32 state_flags, SubMenu *menu) {
    bool clear_mem = wipe_video != 0;

    /* Reset the cursor, list and tile halfwords. */
    menu->CursorA = 0;
    menu->CursorAPrev = 0;
    menu->CursorB = 0;
    menu->CursorBPrev = 0;
    menu->ListRow = 0;
    menu->PieceY = 0;
    menu->ListTop = 0;
    menu->PageScroll = 0;
    menu->CursorRow = 0;
    menu->Unk_36 = 0;
    menu->TileIndexLow = 0;
    menu->TileIndexHigh = 0;

    /* Store the state flags and zero the remaining small fields. */
    menu->StateFlags = state_flags;
    menu->TextParam = 0;
    menu->ExitFlags = 0;
    menu->ScrollX = 0;

    /* Pack the wrapped table index (low nibble) and the table byte (high nibble). */
    call_sub_8120CC8_result_sub_81237E0 lookup = call_sub_8120CC8_sub_81237E0(0, dword_81233D4);
    menu->RowIndex = lookup.index | (lookup.byte << 4);

    /* Record the currently selected PET navi. */
    u32 navi = call_GetCurPETNavi_sub_81237E0();
    menu->PetSlot = navi;

    if (clear_mem) {
        call_zeroFillVRAM_sub_81237E0();
        call_ZeroFill_byte_3001960();
        u32 stats_byte = call_GetCurPETNaviStatsByte(menu->PetSlot, NAVI_STATS_SUBSTATE_OFFSET);
        menu->SubStateOffset = stats_byte;
    }

    /* Clear the BG tile ID blocks and apply the overlay palette. */
    call_ZeroFillGFX30025c0();
    call_toolkit_applyOverlayPalette_80015FC(CHIP_FOLDER_OVERLAY_PALETTE);

    /* Set the display control and reset the background scroll positions. */
    RenderInfo *render = eToolkit.RenderInfoPtr;
    render->LCDControl = CHIP_FOLDER_LCD_CONTROL;
    render->BG1ScrollX = 0;
    render->BG1ScrollY = 0;
    render->BG1ScrollXAlt = 0;
    render->BGScrollY2 = 0;
    render->BG2ScrollX = 0;
    render->BG3ScrollY = 0;

    /* Select the next submenu state and start the screen fade. */
    menu->JumpOffset01 = CHIP_FOLDER_FIRST_STATE;
    call_SetScreenFade_sub_81237E0(CHIP_FOLDER_FADE_TYPE, CHIP_FOLDER_FADE_STEP);
    menu->JumpOffset02 = 0;
}

/* chipFolder_initVramAndState_81237E0 – set up the chip folder submenu.
 * r0 = wipe-video flag, r1 = state flags, r5 = submenu.
 * Preserves r4, r5; leaves the toolkit address in r7. */
Next chipFolder_initVramAndState_81237E0(void) {
    init_battle_object_chipFolder_initVramAndState_81237E0(R0, R1, G(SubMenu, R5));
    R7 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── chipFolder_initGfx_812386C ── */
KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);
void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    FOLDER_GFX_COUNT = 4,
    FOLDER_TILE_BLOCK = 1,
    FOLDER_SCREEN_COLUMNS = 30,
    FOLDER_SCREEN_ROWS = 20,
    FOLDER_GRID_COLUMN = 9,
    FOLDER_GRID_ROW = 6,
    FOLDER_GRID_WIDTH = 20,
    FOLDER_GRID_HEIGHT = 13
};

/* One graphic of the chip folder screen: how to look it up, and where it goes. */
typedef struct {
    u32 Key;
    u32 TableIndex;
    u32 Dest;
    u32 Buffer;
} FolderGfxEntry;

/* One entry of the copy list built here; the list ends at a source of 0. */
typedef struct {
    u32 Source;
    u32 Dest;
    u32 Buffer;
} FolderCopyEntry;

/* Load the graphics of the chip folder screen: look up and copy the four of the table, then
 * the fixed ones and the text graphics, and draw the screen's tile map with the grid on it. */
void chip_folder_load_gfx(void) {
    const FolderGfxEntry *graphics = (const FolderGfxEntry *)(uintptr_t)A_off_812391C;
    FolderCopyEntry *copies = (FolderCopyEntry *)eDecompInitRefsBuffer;

    for (u32 i = 0; i < FOLDER_GFX_COUNT; i++) {
        copies[i].Source = find_key_entry(graphics[i].Key, graphics[i].TableIndex, 0, 0, 0, 0).value;
        copies[i].Dest = graphics[i].Dest;
        copies[i].Buffer = graphics[i].Buffer;
    }
    copies[FOLDER_GFX_COUNT].Source = 0;

    process_copy_list((CopyListEntry *)copies);
    process_copy_list((const CopyListEntry *)dword_8123964);
    decompress_navi_graphic((u32 *)(uintptr_t)A_off_81238E4, eTextScript201C220, (u32 *)eDecompBuffer2013A00);

    copy_background_tile_block(0, 0, FOLDER_TILE_BLOCK, eTextScript201BA20, FOLDER_SCREEN_COLUMNS, FOLDER_SCREEN_ROWS);
    copy_background_tile_block(FOLDER_GRID_COLUMN, FOLDER_GRID_ROW, FOLDER_TILE_BLOCK, (u16 *)eTextScript201BF20,
                               FOLDER_GRID_WIDTH, FOLDER_GRID_HEIGHT);
}

Next chipFolder_initGfx_812386C(void) {
    chip_folder_load_gfx();
    RETURN_TO_CALLER();
}

/* ── petNaviMenu_runTextScript_8123A40 ── */
u32 run_script_from_top(u32 archive, u32 script_index);

/* Start chatbox text script script_index from the top, taken from the main text
 * archive (eTextScript201C220). */
void start_chatbox_script(u32 script_index) {
    run_script_from_top(A_eTextScript201C220, script_index);
}

/* petNaviMenu_runTextScript_8123A40(r0 = script index); r5 is left as the script runner leaves it */
Next petNaviMenu_runTextScript_8123A40(void) {
    start_chatbox_script(R0);
    RETURN_TO_CALLER();
}

/* ── sfx_playChipUseSound_8123A50 ── */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);

/* The arguments of the marker's sprite: its first attributes, packed steps, entry count, origin, third attribute and length. */
#define FOLDER_MARKER_ATTR01    0x00DA003D
#define FOLDER_MARKER_PACKED    0x00020002
#define FOLDER_MARKER_LAYER     0x1E
#define FOLDER_MARKER_ORIGIN    5
#define FOLDER_MARKER_ATTR2     0xC24C
#define FOLDER_MARKER_NUMERATOR 0x46

/* Queue the sprite that shows how far the chosen list of the folder screen is scrolled. The ROM table gives, for each of the
 * three lists, where the menu keeps its position. */
void queue_folder_scroll_marker(const SubMenu *menu) {
    u32 field_offset = dword_8123A7C[menu->SubStateOffset];
    u32 position = *(const u16 *)((const u8 *)menu + field_offset);
    compute_and_queue_oam_entry(FOLDER_MARKER_ATTR01, FOLDER_MARKER_PACKED, FOLDER_MARKER_LAYER, position,
                                FOLDER_MARKER_ORIGIN, FOLDER_MARKER_ATTR2, FOLDER_MARKER_NUMERATOR);
}

/* sfx_playChipUseSound_8123A50(r5 = menu): the name is wrong, it queues the scroll marker */
Next sfx_playChipUseSound_8123A50(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    queue_folder_scroll_marker(G(SubMenu, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── refreshChipUseStats_8123A80 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
u32 build_pack_for_slot(u32 slot, ChipIconListEntry *pack, u32 take_skip, Rec_unk_20343E0 *hit_list);

enum {
    SLOT_STAT_PAIRS_OFFSET = 0x56 /* NaviStats offset of the two-byte stat pairs, one pair per slot */
};

/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u8 call_navi_stats_byte(u32 navi_id, u32 stat_index) {
    NaviStatsByteResult result = find_curpet_navi_stats_byte(navi_id, stat_index);
    return (u8)result.value;
}

/* Build the chip pack for the menu's slot, then cache the sum of the current
 * PET navi's Atk and Next stat bytes for that slot in the menu. */
void refresh_chip_stats(SubMenu *menu) {
    build_pack_for_slot(menu->SubStateOffset, unk_201D220, 1, unk_20343E0);

    u32 stat_index = SLOT_STAT_PAIRS_OFFSET + (menu->SubStateOffset << 1);
    u8 atk = call_navi_stats_byte(menu->PetSlot, stat_index);
    u8 next = call_navi_stats_byte(menu->PetSlot, stat_index + 1);
    menu->AltFlag = atk + next;
}

Next refreshChipUseStats_8123A80(void) {
    u32 kept_first = R4, saved_r5 = R5, saved_r7 = R7;
    u32 kept_third = R6;
    refresh_chip_stats(G(SubMenu, R5));
    R4 = kept_first;
    R6 = kept_third;
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── drawBattleBackground_8123AB8 ── */
/* Tile rectangles of the chip list in the background: every column starts on the same row
 * and is as tall as the list. */
enum {
    LIST_TOP_ROW_drawBattleBackground_8123AB8 = 8,
    LIST_HEIGHT = 10,
    NAMES_COLUMN = 14,
    NAMES_WIDTH = 8,
    CHIP_GFX_COLUMN = 12,
    CHIP_GFX_WIDTH = 2,
    CHIP_ICON_COLUMN = 22,
    CHIP_ICON_WIDTH = 2,
    ICON_SLOT_COLUMN = 24,
    ICON_SLOT_WIDTH = 1,
    CHIP_PACK_COLUMN = 25,
    CHIP_PACK_WIDTH = 2
};

/* The first list entry shown: the menu's sub-state selects, through a ROM table of byte
 * offsets, which halfword of the menu holds it. */
static u32 get_list_top_entry(const SubMenu *menu) {
    u32 field_offset = dword_8123BBC[menu->SubStateOffset];
    return *(const u16 *)((const u8 *)menu + field_offset);
}

void draw_chip_select_names(u32 first_index, ChipFolderEntry *list, u16 *dest, u32 palette, s32 count);
/* generated wrapper: battle_drawChipSelectFighterNames_81200EC calls its typed function draw_chip_select_names directly (C values, no guest registers) */
static inline void call_prep_wide(u32 tileset_id) {
    draw_chip_select_names(tileset_id, G(ChipFolderEntry, A_unk_201D220), G(u16, A_unk_201D6E0), 0xB, (s32)5);
}

void load_folder_chip_gfx(u32 first_entry, ChipFolderEntry *entry_array, FolderChipSlot *dest, u32 template_src,
                          u32 gfx_slots, s32 count);
/* generated wrapper: battle_loadFolderChipGfx_8120390 calls its typed function load_folder_chip_gfx directly (C values, no guest registers) */
static inline void call_prep_narrow(u32 tileset_id) {
    load_folder_chip_gfx(tileset_id, G(ChipFolderEntry, A_unk_201D220), G(FolderChipSlot, A_unk_201D7C0),
                         A_byte_8123394, 0x6007200, (s32)5);
}

void build_chip_slot_list(u32 entry_index, ChipFolderEntry *entry_base, ChipTilePair *out_list, u32 slot_base,
                          u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_prep_left_panel(u32 tileset_id) {
    build_chip_slot_list(tileset_id, G(ChipFolderEntry, A_unk_201D220), G(ChipTilePair, A_unk_201D7F8),
                         (0xAu << 12) | 0x35Cu, 5);
}

void load_chip_icon_slots(u32 list_pos, const ChipIconListEntry *list, Rec_load_chip_icon_slots_entry *table, s32 count,
                          u32 tile_base);
/* generated wrapper: battle_loadChipIconSlots_8120458 calls its typed function load_chip_icon_slots directly (C values, no guest registers) */
static inline void call_prep_mid_strip(u32 tileset_id) {
    load_chip_icon_slots(tileset_id, G(ChipIconListEntry, A_unk_201D220),
                         G(Rec_load_chip_icon_slots_entry, A_unk_201D830), (s32)5, (0xBu << 12) | 0x216u);
}

void fill_chip_pack_entries(u32 first_index, ChipFolderEntry *records, u32 *entries, u32 pack_arg, s32 count);
/* generated wrapper: battle_fillChipPackEntries_81204C4 calls its typed function fill_chip_pack_entries directly (C values, no guest registers) */
static inline void call_prep_right_edge(u32 tileset_id) {
    fill_chip_pack_entries(tileset_id, G(ChipFolderEntry, A_unk_201D220), G(u32, A_unk_201D84C), (9u << 12) | 0x34Fu,
                           (s32)5);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_tiles(u32 j, u32 i, u32 tile_ids, u32 j_size, u32 i_size) {
    copy_background_tile_block(j, i, 2, G(u16, tile_ids), j_size, i_size);
}

/* Build the five tile regions of the chip list in the battle background.
 * Each region: read the first list entry shown, build that column's tiles into a
 * staging buffer, then copy them into background tile block 2. */
void draw_battle_background(SubMenu *menu) {
    call_prep_wide(get_list_top_entry(menu));
    call_copy_tiles(NAMES_COLUMN, LIST_TOP_ROW_drawBattleBackground_8123AB8, A_unk_201D6E0, NAMES_WIDTH, LIST_HEIGHT);

    call_prep_narrow(get_list_top_entry(menu));
    call_copy_tiles(CHIP_GFX_COLUMN, LIST_TOP_ROW_drawBattleBackground_8123AB8, A_unk_201D7C0, CHIP_GFX_WIDTH,
                    LIST_HEIGHT);

    call_prep_left_panel(get_list_top_entry(menu));
    call_copy_tiles(CHIP_ICON_COLUMN, LIST_TOP_ROW_drawBattleBackground_8123AB8, A_unk_201D7F8, CHIP_ICON_WIDTH,
                    LIST_HEIGHT);

    call_prep_mid_strip(get_list_top_entry(menu));
    call_copy_tiles(ICON_SLOT_COLUMN, LIST_TOP_ROW_drawBattleBackground_8123AB8, A_unk_201D830, ICON_SLOT_WIDTH,
                    LIST_HEIGHT);

    call_prep_right_edge(get_list_top_entry(menu));
    call_copy_tiles(CHIP_PACK_COLUMN, LIST_TOP_ROW_drawBattleBackground_8123AB8, A_unk_201D84C, CHIP_PACK_WIDTH,
                    LIST_HEIGHT);
}

/* drawBattleBackground_8123AB8(r5 = submenu) — preserves r4–r7, c/v from last callee */
Next drawBattleBackground_8123AB8(void) {
    draw_battle_background(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_applyAIDataToAttackTable_8123BC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_ai_attack_entry(SubMenu *obj, u8 *statIdTable, u32 flagMask, EmotionRecord *spawnTable, u32 attackParam,
                           u32 statFieldOffset, u32 rangeParam);
/* generated wrapper: battleObject_applyAIDataToAttackTable_8123C20 calls its typed function apply_ai_attack_entry directly (C values, no guest registers) */
static inline void call_battleObject_applyAIDataToAttackTable_8123C20(u32 statIdTable, u32 flagMask, u32 spawnTable,
                                                                      u32 attackParam, u32 statFieldOffset, u32 obj,
                                                                      u32 rangeParam) {
    apply_ai_attack_entry(G(SubMenu, obj), (u8 *)(uintptr_t)statIdTable, flagMask, G(EmotionRecord, spawnTable),
                          attackParam, statFieldOffset, rangeParam);
}

/* Fixed arguments this variant passes to the shared attack-entry routine. */
enum { AI_ENTRY_ATTACK_PARAM = 4, AI_ENTRY_STAT_FIELD_OFFSET = 0x1C };

/* Run the shared "apply AI data to attack table" routine with this variant's
 * fixed tables. The battle object is handed back unchanged. */
u32 apply_ai_data_to_attack_table(u32 battle_object, u32 range_param) {
    call_battleObject_applyAIDataToAttackTable_8123C20(A_dword_8123BDC,   /* word table: bytes 0x2E, 0x2F, 0x30 */
                                                       1, A_byte_81233D8, /* byte data table */
                                                       AI_ENTRY_ATTACK_PARAM, AI_ENTRY_STAT_FIELD_OFFSET, battle_object,
                                                       range_param);
    return battle_object;
}

/* battleObject_applyAIDataToAttackTable_8123BC0(r5 = battle object, r6) -> r5 */
Next battleObject_applyAIDataToAttackTable_8123BC0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the original pushes and pops r4, r6, r7 */
    R5 = apply_ai_data_to_attack_table(R5, R6);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAttackTableApply_8123BE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_ai_attack_entry(SubMenu *obj, u8 *statIdTable, u32 flagMask, EmotionRecord *spawnTable, u32 attackParam,
                           u32 statFieldOffset, u32 rangeParam);
/* generated wrapper: battleObject_applyAIDataToAttackTable_8123C20 calls its typed function apply_ai_attack_entry directly (C values, no guest registers) */
static inline void call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAttackTableApply_8123BE0(
    u32 statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 obj, u32 rangeParam) {
    apply_ai_attack_entry(G(SubMenu, obj), (u8 *)(uintptr_t)statIdTable, flagMask, G(EmotionRecord, spawnTable),
                          attackParam, statFieldOffset, rangeParam);
}

/* Fixed settings this entry point hands to the attack-table apply routine. */
enum { APPLY_FLAG_MASK = 0x20, APPLY_ATTACK_PARAM = 5, APPLY_STAT_FIELD_OFFSET = 0x5C };

/* Run the attack-table apply routine for one object with this entry point's
 * fixed tables and settings. The object pointer comes back unchanged. */
u32 run_attack_table_apply(u32 object) {
    call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAttackTableApply_8123BE0(
        A_dword_8123BFC, /* constant bytes 0x56, 0x58, 0x5A */
        APPLY_FLAG_MASK, A_byte_81233E0, APPLY_ATTACK_PARAM, APPLY_STAT_FIELD_OFFSET, object, 0);
    return object;
}

/* battleObject_runAttackTableApply_8123BE0(r5 = object) -> r5 */
Next battleObject_runAttackTableApply_8123BE0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the original pushes and pops r4, r6, r7 */
    R5 = run_attack_table_apply(R5);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAITurnPhase_8123C00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_ai_attack_entry(SubMenu *obj, u8 *statIdTable, u32 flagMask, EmotionRecord *spawnTable, u32 attackParam,
                           u32 statFieldOffset, u32 rangeParam);
/* generated wrapper: battleObject_applyAIDataToAttackTable_8123C20 calls its typed function apply_ai_attack_entry directly (C values, no guest registers) */
static inline void call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAITurnPhase_8123C00(
    u32 statIdTable, u32 flagMask, u32 spawnTable, u32 attackParam, u32 statFieldOffset, u32 obj, u32 rangeParam) {
    apply_ai_attack_entry(G(SubMenu, obj), (u8 *)(uintptr_t)statIdTable, flagMask, G(EmotionRecord, spawnTable),
                          attackParam, statFieldOffset, rangeParam);
}

/* Arguments this AI turn phase passes when applying its attack data. */
enum { AI_PHASE_FLAG_MASK = 0x40, AI_PHASE_ENTRY_COUNT = 6, AI_PHASE_STAT_FIELD_OFFSET = 0x60 };

/* Run one AI turn phase: apply this phase's fixed AI data to the attack table of
 * the battle object. Returns the object pointer unchanged. */
u32 run_ai_turn_phase_8123C00(u32 battleObject) {
    call_battleObject_applyAIDataToAttackTable_8123C20_battleObject_runAITurnPhase_8123C00(
        A_dword_8123C1C,                    /* three data bytes: 0x57, 0x59, 0x5B */
        AI_PHASE_FLAG_MASK, A_byte_81233E8, /* AI data table */
        AI_PHASE_ENTRY_COUNT, AI_PHASE_STAT_FIELD_OFFSET, battleObject, 1);
    return battleObject;
}

/* battleObject_runAITurnPhase_8123C00(r5 = battle object) -> r5 */
Next battleObject_runAITurnPhase_8123C00(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the original pushes and pops r4, r6, r7 */
    R5 = run_ai_turn_phase_8123C00(R5);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyAIDataToAttackTable_8123C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_battleObject_applyAIDataToAttackTable_8123C20(u32 pet_navi,
                                                                                            u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 setBattleObjectFlags6Bit(u32 setBit, u32 objectKey);
/* generated wrapper: battleObject_setFlags6Bit_81171F4 calls its typed function setBattleObjectFlags6Bit directly (C values, no guest registers) */
static inline void call_battleObject_setFlags6Bit_81171F4(u32 setBit, u32 objectKey) {
    setBattleObjectFlags6Bit(setBit, objectKey);
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battleObject_applyAIDataToAttackTable_8123C20(
    EmotionRecord *record) {
    spawn_emotion_records(record);
}

AiPanelResult ai_checkPanelRangeAndAttack(u32 cellPosOffset, u32 targetX, u32 targetY, u32 index, u32 maxRange,
                                          SubMenu *obj, u32 attackParam);
/* generated wrapper: battle_aiCheckPanelRangeAndDoAttack_8134930 calls its typed function ai_checkPanelRangeAndAttack directly (C values, no guest registers) */
static inline void call_battle_aiCheckPanelRangeAndDoAttack_8134930(u32 cellPosOffset, u32 targetX, u32 targetY,
                                                                    u32 index, u32 maxRange, SubMenu *obj,
                                                                    u32 attackParam) {
    ai_checkPanelRangeAndAttack(cellPosOffset, targetX, targetY, index, maxRange, obj, attackParam);
}

u32 battle_align_check(SubMenu *menu, u32 row_off, u32 cur_x, u32 cur_y, u32 flag_obj, u32 threshold);
/* generated wrapper: battle_alignRowCheck_81348DC calls its typed function battle_align_check directly (C values, no guest registers) */
static inline void call_battle_alignRowCheck_81348DC(u32 row_off, u32 cur_x, u32 cur_y, u32 flag_obj, u32 threshold,
                                                     u32 obj) {
    battle_align_check((SubMenu *)(uintptr_t)obj, row_off, cur_x, cur_y, flag_obj, threshold);
}

enum {
    STAT_NONE = 0xFF,      /* this navi does not have the attack */
    MASK_ROW_ALIGNED = 1,  /* the entry with this bit uses the row alignment check */
    MARKER_FLAG_CLEAR = 1, /* nonzero: setFlags6Bit clears the marker's bit */
    LIST_RECORD_SIZE = 10, /* bytes between the scroll halfwords of two menu lists */
    MARKER_X = 0x9D,
    MARKER_BASE_Y = 0x48,
    LIST_VISIBLE_ROWS = 4
};

/* Apply one AI attack entry to the menu. The navi stat picked by the menu's current list says whether
 * the attack is available: if so, store the stat, spawn the entry's records the first time, and run
 * its range check; if not, but it was set up before, call setFlags6Bit for it. */
void apply_ai_attack_entry(SubMenu *obj, u8 *statIdTable, u32 flagMask, EmotionRecord *spawnTable, u32 attackParam,
                           u32 statFieldOffset, u32 rangeParam) {
    /* the callers hand the menu over as a u32 address */
    SubMenu *menu = obj;
    u32 statId = statIdTable[menu->SubStateOffset];
    u32 stat = call_GetCurPETNaviStatsByte_battleObject_applyAIDataToAttackTable_8123C20(menu->PetSlot, statId);

    if (stat == STAT_NONE) {
        if (flagMask & menu->StateFlags) {
            call_battleObject_setFlags6Bit_81171F4(MARKER_FLAG_CLEAR, attackParam);
        }
        return;
    }

    /* which halfword of the menu receives the stat depends on the entry */
    u16 *statField = (u16 *)((u8 *)menu + statFieldOffset);
    *statField = stat;

    if (!(flagMask & menu->StateFlags)) {
        call_battle_spawnEStructRecordsFromTable_80465A0_battleObject_applyAIDataToAttackTable_8123C20(spawnTable);
        menu->StateFlags |= flagMask;
    }

    u32 scrollOffset = offsetof(SubMenu, CursorB) + menu->SubStateOffset * LIST_RECORD_SIZE;

    if (flagMask == MASK_ROW_ALIGNED) {
        call_battle_alignRowCheck_81348DC(scrollOffset, MARKER_X, MARKER_BASE_Y, attackParam, LIST_VISIBLE_ROWS,
                                          (uintptr_t)obj);
    } else {
        call_battle_aiCheckPanelRangeAndDoAttack_8134930(scrollOffset, MARKER_X, MARKER_BASE_Y, rangeParam,
                                                         LIST_VISIBLE_ROWS, obj, attackParam);
    }
}

/* battleObject_applyAIDataToAttackTable_8123C20(r0 = stat id table, r1 = flag mask, r2 = spawn table,
 * r3 = attack param, r4 = stat field offset, r5 = object, r6 = range param) */
Next battleObject_applyAIDataToAttackTable_8123C20(void) {
    apply_ai_attack_entry(G(SubMenu, R5), G(u8, R0), R1, G(EmotionRecord, R2), R3, R4, R6);
    RETURN_TO_CALLER();
}

/* ── pet_menu_drawCharacterStatBlock_8123C98 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 battle_getPlayerCurState(u32 playerIndex);
void fill_text_rows_and_notify(u32 chatbox_index, u16 *base, u32 tile, s32 start, s32 count);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
u32 battleObject_drawIndicatorOrStatusIcon(u32 attr01, u32 objectPos, u32 attr2);

/* Tilemap area of the stat block, in tiles, on tile block 2 */
#define STAT_BLOCK_BG        2
#define STAT_ROW_Y           6
#define STAT_ROW_HEIGHT      2
#define STAT_CLEAR_X         3
#define STAT_CLEAR_WIDTH     0x17
#define STAT_VALUE_X         11
#define STAT_VALUE_WIDTH     15
#define STAT_VALUE_TEXT_TILE 11 /* tile argument for the value's text rows */

#define NAVI_STAT_ICON_FIELD 9 /* navi stats byte shown as the icon */
#define STAT_ICON_ATTR2      0x8160
#define STAT_ICON_POSITION   0x00BA0037 /* packed screen position */

/* Redraw the character stat block of the PET menu: clear its row, lay out the
 * player's current state value as tiles, then draw the navi's stat icon.
 * Returns the menu state pointer, which the caller keeps using. */
SubMenu *draw_character_stat_block(SubMenu *menu) {
    /* blank the whole row with tile 0 */
    fill_background_rect(STAT_CLEAR_X, STAT_ROW_Y, STAT_BLOCK_BG, 0, STAT_CLEAR_WIDTH, STAT_ROW_HEIGHT);

    /* build the tiles for the state value (upper bits) in a work buffer */
    u32 state = battle_getPlayerCurState(menu->SubStateOffset);
    fill_text_rows_and_notify(state >> 4, unk_20347D8, STAT_VALUE_TEXT_TILE, 1, STAT_VALUE_WIDTH);

    /* copy the buffer onto the background */
    copy_background_tile_block(STAT_VALUE_X, STAT_ROW_Y, STAT_BLOCK_BG, unk_20347D8, STAT_VALUE_WIDTH, STAT_ROW_HEIGHT);

    u32 icon = find_curpet_navi_stats_byte(menu->PetSlot, NAVI_STAT_ICON_FIELD).value;
    battleObject_drawIndicatorOrStatusIcon(icon, STAT_ICON_ATTR2, STAT_ICON_POSITION);
    return menu;
}

/* pet_menu_drawCharacterStatBlock_8123C98(r5 = PET menu state) -> r5 unchanged */
/* register form: the callees can leave r4, r6 and r7 changed, but callers
 * expect them preserved, so they are saved and restored around the call. */
Next pet_menu_drawCharacterStatBlock_8123C98(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = (u32)(uintptr_t)draw_character_stat_block(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_callAlignRowCheckFixedArgs_8123CFC ── */
/*
 * battle_callAlignRowCheckFixedArgs_8123CFC: Proposed name: battle_verifyFixedAlignment_8123CFC. Wrapper that runs the battle column
 * alignment check with a fixed set of column, row and offset values.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08123CFC-08123D10
 * THUMB, bn6f asm33.s:1582). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8123CFC_typed) */
static Next L_battle_callAlignRowCheckFixedArgs_8123CFC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 08123CFC: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08123CFE: mov r0, #0x24 */
    r0 = 0x24;
    /* 08123D00: mov r1, #0x9d */
    r1 = 0x9D;
    /* 08123D02: mov r2, #0x48 */
    r2 = 0x48;
    /* 08123D04: mov r3, #4 */
    r3 = 4;
    /* 08123D06: mov r4, #4 */
    r4 = 4;
    /* 08123D08: bl battle_alignRowCheck_81348DC */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        LR = (u32)0x8123D0C | 1u;
        CALL_LEAF(battle_alignRowCheck_81348DC, 0x8123D0C);
        lr = LR;
        RET_ASSERT(0x8123D0C);
    }
    /* 08123D0C: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8123CFC_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_callAlignRowCheckFixedArgs_8123CFC);
    LR = return_address;
}

/*
 * battle_callAlignRowCheckFixedArgs_8123CFC(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_callAlignRowCheckFixedArgs_8123CFC(void) {
    sub_8123CFC_typed(R5);
    return DONE;
}

/* ── battle_callPanelRangeAttackFixedArgs_8123D10 ── */
/*
 * battle_callPanelRangeAttackFixedArgs_8123D10: Proposed name: battle_aiRunPanelAlignedAttack_8123D10. Wrapper that checks a panel position
 * against fixed range values and triggers a panel-based attack when aligned.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08123D10-08123D24
 * THUMB, bn6f asm33.s:1597). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8123D10_typed) */
static Next L_battle_callPanelRangeAttackFixedArgs_8123D10(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08123D10: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08123D12: mov r7, r0 */
    r7 = r0;
    /* 08123D14: mov r3, r1 */
    r3 = r1;
    /* 08123D16: mov r0, #0x24 */
    r0 = 0x24;
    /* 08123D18: mov r1, #0x9d */
    r1 = 0x9D;
    /* 08123D1A: mov r2, #0x48 */
    r2 = 0x48;
    /* 08123D1C: mov r4, #4 */
    r4 = 4;
    /* 08123D1E: bl battle_aiCheckPanelRangeAndDoAttack_8134930 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x8123D22 | 1u;
        CALL_LEAF(battle_aiCheckPanelRangeAndDoAttack_8134930, 0x8123D22);
        SYNC_CHECK(0x8123D22, R5, R6);
        lr = LR;
        RET_ASSERT(0x8123D22);
    }
    /* 08123D22: pop {r4-r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8123D10_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_callPanelRangeAttackFixedArgs_8123D10);
    LR = return_address;
}

/*
 * battle_callPanelRangeAttackFixedArgs_8123D10(r0 = a0, r1 = a1, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_callPanelRangeAttackFixedArgs_8123D10(void) {
    sub_8123D10_typed(R0, R1, R5);
    return DONE;
}

/* ── chipFolder_initEntryList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline void call_battle_initEmotionTableEntry_8046670(u32 kind, u32 index, u32 value) {
    init_emotion_table_entry((u8)kind, index, value);
}

/* Arguments for each chip folder list entry. */
#define FOLDER_ENTRY_TYPE        0x15
#define FOLDER_ENTRY_FIRST_SLOT  7
#define FOLDER_ENTRY_SELECTED    0x00001
#define FOLDER_ENTRY_ENABLED     0x10000
#define FOLDER_ENTRY_INDEX_SHIFT 8

/* Create at least one entry and mark the entry under the cursor. */
void init_folder_entry_list(const u8 *entry_count_ptr, const u8 *selected_entry) {
    s32 entry_count = *entry_count_ptr;
    s32 index = 0;

    do {
        u32 params = index << FOLDER_ENTRY_INDEX_SHIFT;

        if (*selected_entry == index) {
            params |= FOLDER_ENTRY_SELECTED;
        }
        params |= FOLDER_ENTRY_ENABLED;

        call_battle_initEmotionTableEntry_8046670(FOLDER_ENTRY_TYPE, FOLDER_ENTRY_FIRST_SLOT + index, params);
        index++;
    } while (index < entry_count);
}

/* chipFolder_initEntryList(r5 = menu state) */
Next chipFolder_initEntryList(void) {
    init_folder_entry_list((u8 *)(const u8 *)eToolkit.S2001c04_Ptr + 5, G(u8, R5 + 0xC));
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructVariantRecords_8123D54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

/* Spawn E-struct records from one of two tables. A nonzero selector picks
 * byte_81233F8; zero picks byte_81233F0. The callee's results (r1, r2, r4-r7,
 * flags) stay in the registers, so nothing is returned. */
void spawn_records_from_selected_table(u32 selector) {
    u32 table = (selector != 0) ? A_byte_81233F8 : A_byte_81233F0;
    call_battle_spawnEStructRecordsFromTable_80465A0(table);
}

/* battle_spawnEStructVariantRecords_8123D54(r0 = selector) -> no results; r2 r5 r6 are left as the callee set them */
Next battle_spawnEStructVariantRecords_8123D54(void) {
    spawn_records_from_selected_table(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_refreshSlotForStatusIndex_8123D70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_slot_flag_set(BattleObject *object);
/* generated wrapper: battle_isObjectSlotFlag20Set_8123E08 calls its typed function object_slot_flag_set directly (C values, no guest registers) */
static inline u32 call_sub_8123E08_sub_8123D70(BattleObject *object) {
    return object_slot_flag_set(object);
}

u32 refresh_spawn_slot(u32 page, u32 offset, u32 table_idx, u32 slot_off, u16 *fwd_r3, SubMenu *base, u32 fwd_r4);
/* generated wrapper: battle_refreshSpawnSlot_8123D98 calls its typed function refresh_spawn_slot directly (C values, no guest registers) */
static inline void call_sub_8123D98(u32 page, u32 offset, u32 table_idx, u32 slot_off, u32 fwd_r3, BattleObject *base,
                                    u32 fwd_r4) {
    refresh_spawn_slot(page, offset, table_idx, slot_off, G(u16, fwd_r3), (SubMenu *)base, fwd_r4);
}

enum { SPAWN_TABLE_INDEX = 0x20, SPAWN_SLOT_OFFSET = 0x12, SPAWN_REFRESH_FLAG = 0x40000000 };

/* Select one of the two spawn offsets according to the object's slot status. */
static u32 lookup_spawn_offset(const u32 *spawnOffsets, u32 statusIndex) {
    return spawnOffsets[statusIndex];
}

BattleObject *refresh_slot_for_status_index(BattleObject *objectAddr, const u32 *spawnOffsets) {
    u32 statusIndex = call_sub_8123E08_sub_8123D70(objectAddr);
    u32 spawnOffset = lookup_spawn_offset(spawnOffsets, statusIndex);

    call_sub_8123D98(0, spawnOffset, SPAWN_TABLE_INDEX, SPAWN_SLOT_OFFSET, A_byte_81233CC, objectAddr,
                     SPAWN_REFRESH_FLAG);
    return objectAddr;
}

/* battleObject_refreshSlotForStatusIndex_8123D70: r5 in, r5 out. Returns through lr.
 * register form: the original's pop {r4-r7,pc} restores the r4 and r6 values it had on entry,
 * which the battle_refreshSpawnSlot_8123D98 call overwrote. r4 and r6 are preserved registers, not outputs, so the
 * adapter saves them on entry and writes them back before returning. */
Next battleObject_refreshSlotForStatusIndex_8123D70(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R5 = (u32)(uintptr_t)refresh_slot_for_status_index(G(BattleObject, R5), G(u32, A_byte_8123D90));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_refreshSpawnSlot_8123D98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline u32 call_sub_811FAF4(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr) {
    u32 left_r1 = packed;
    u32 result = queue_oam_from_table_row(coords, packed, row, table, extra_attr, &left_r1);
    return result;
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_sub_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_sub_8120CC8_result call_sub_8120CC8_sub_8123D98(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_sub_8120CC8_result){result.index, result.byte};
}

enum {
    SPAWN_WEIGHT_SCALE = 0x10,
    SPAWN_OAM_ATTRIBUTES = 0x20005,
    SPAWN_KIND_MASK = 0x0F,
    SPAWN_TIER_SHIFT = 4,
    PALETTE_MEMORY_REGION = 0x05,
    VIDEO_MEMORY_REGION = 0x06,
    OAM_MEMORY_REGION = 0x07,
    MEMORY_REGION_SHIFT = 24
};

/* GBA byte writes to palette and video memory fill both bytes of a halfword.
 * OAM ignores byte writes. */
static void write_spawn_slot(u8 *slots, u32 slot_offset, u32 region, u8 value) {
    if (region == OAM_MEMORY_REGION) {
        return;
    }

    slots[slot_offset] = value;
    if (region == PALETTE_MEMORY_REGION || region == VIDEO_MEMORY_REGION) {
        slots[slot_offset ^ 1] = value;
    }
}

/* Refresh one spawn slot in the submenu's battle-object array. */
u32 refresh_spawn_slot(u32 page, u32 offset, u32 weight_offset, u32 slot_offset, u16 *frame_table, SubMenu *base,
                       u32 extra_attr) {
    SubMenu *menu = base;
    u8 *slots = (u8 *)menu;
    u32 region = ((uintptr_t)base + slot_offset) >> MEMORY_REGION_SHIFT;
    u32 weight = 0;

    /* A zero weight offset leaves the drawing position unchanged. */
    if (weight_offset != 0) {
        const u16 *weights = (const u16 *)menu;
        weight = weights[weight_offset >> 1];
    }

    u32 coords = (page << 16) | (offset + weight * SPAWN_WEIGHT_SCALE);
    u8 slot = slots[slot_offset];
    u32 next_index = call_sub_811FAF4(coords, SPAWN_OAM_ATTRIBUTES, slot & SPAWN_KIND_MASK, frame_table, extra_attr);

    /* Refill the slot immediately when its current tier runs out. */
    u32 tier = slot >> SPAWN_TIER_SHIFT;
    if (--tier == 0) {
        call_sub_8120CC8_result refill = call_sub_8120CC8_sub_8123D98(next_index, dword_81233D4);
        write_spawn_slot(slots, slot_offset, region, refill.index);
        tier = refill.byte;
    }

    /* Re-read the slot to preserve the current or refilled kind. */
    u8 kind = slots[slot_offset] & SPAWN_KIND_MASK;
    write_spawn_slot(slots, slot_offset, region, kind | (tier << SPAWN_TIER_SHIFT));

    return (uintptr_t)frame_table;
}

Next battle_refreshSpawnSlot_8123D98(void) {
    R4 = refresh_spawn_slot(R0, R1, R2, R3, G(u16, R4), G(SubMenu, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_isObjectSlotFlag20Set_8123E08 ── */
/* Status flag in the per-slot status byte (unk_20018EC) that marks the slot as flagged. */
#define SLOT_STATUS_FLAG_20 0x20

/* Returns 1 if the status flag is set for the object's slot, else 0.
 * The slot index is stored in the object's DirectionAngle field. */
u32 object_slot_flag_set(BattleObject *object) {
    u32 slot = object->DirectionAngle;
    u8 slot_flags = unk_20018EC[slot];

    if (slot_flags & SLOT_STATUS_FLAG_20) {
        return 1;
    }
    return 0;
}

/* battle_isObjectSlotFlag20Set_8123E08(object) -> result in both the return and the second output */
Next battle_isObjectSlotFlag20Set_8123E08(void) {
    u32 flag = object_slot_flag_set(G(BattleObject, R5));
    R0 = flag;
    R2 = flag;
    RETURN_TO_CALLER();
}

/* ── struct2008450_flagEntries7To9ByIndex_8123E24 ── */
/*
 * struct2008450_flagEntries7To9ByIndex_8123E24: Proposed name: battle_updateSlotSelectionFlags_8123E24. Loops over three fixed slot ids and sets
 * each in-use slot's flag to 1 only when it matches the index stored in the current object, otherwise 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08123E24-08123E58
 * THUMB, bn6f asm33.s:1779). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8123E24_typed) */
static Next L_struct2008450_flagEntries7To9ByIndex_8123E24(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08123E24: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08123E26: mov r4, #0 */
    r4 = 0;
L_08123E28:;
    /* 08123E28: ldr r0, off_8123E48 // =byte_8123E4C */
    r0 = A_byte_8123E4C;
    /* 08123E2A: lsl r1, r4, #2 */
    r1 = (r4 << 2);
    /* 08123E2C: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 08123E2E: bl getStructFrom2008450 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x8123E32 | 1u;
        CALL_LEAF(getStructFrom2008450, 0x8123E32);
        SYNC_CHECK(0x8123E32, R4, R5);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8123E32);
    }
    /* 08123E32: beq loc_8123E40 */
    if (COND_EQ) {
        goto L_08123E40;
    }
    /* 08123E34: mov r0, #0 */
    r0 = 0;
    /* 08123E36: ldrb r2, [r5,#0xc] */
    r2 = LD8(r5 + 0xC);
    /* 08123E38: cmp r2, r4 */
    if (r2 != r4) {
        goto L_08123E3E;
    }
    /* 08123E3A: bne loc_8123E3E */
    /* 08123E3C: mov r0, #1 */
    r0 = 1;
L_08123E3E:;
    /* 08123E3E: strb r0, [r1,#4] */
    ST8(r1 + 4, r0);
L_08123E40:;
    /* 08123E40: add r4, #1 */
    r4 = r4 + 1;
    /* 08123E42: cmp r4, #3 */
    if ((s32)r4 < (s32)3) {
        goto L_08123E28;
    }
    /* 08123E44: blt loc_8123E28 */
    /* 08123E46: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8123E24_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_struct2008450_flagEntries7To9ByIndex_8123E24);
    LR = return_address;
}

/*
 * struct2008450_flagEntries7To9ByIndex_8123E24(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next struct2008450_flagEntries7To9ByIndex_8123E24(void) {
    sub_8123E24_typed(R5);
    return DONE;
}

/* ── pet_menu_drawStatusIcons_8123E58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_menu_drawStatusIcons_8123E58(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline void call_battleObject_queueOamFromTableRow_811FAF4(u32 coords, u32 packed, u32 row, u32 table,
                                                                  u32 extra_attr) {
    u32 left_r1 = packed;
    queue_oam_from_table_row(coords, packed, row, G(u16, table), extra_attr, &left_r1);
}

enum {
    NAVI_STATS_ICON_OFFSET = 0x2D, /* NaviStats byte that selects the icon pair */
    ICON_OAM_PACKED = 0x20005,     /* second argument of the OAM helper, same for both icons */
    ICON_ANIM_STEPS = 6            /* steps before the table set is swapped */
};

#define EMBLEM_OAM_ATTR 0x80004000 /* extra OAM attributes of the emblem icon */
#define STATUS_OAM_ATTR 0x8000     /* extra OAM attributes of the status icon */

/* PET menu: draw the current Navi's emblem and status icons and tick their
 * shared animation counter.
 *
 * PetSlot selects the Navi whose stats byte picks the icon pair, ExitFlags
 * chooses between the two table sets, and TextParam counts the animation
 * steps, wrapping every ICON_ANIM_STEPS. */
void pet_menu_draw_status_icons(SubMenu *menu) {
    u32 frame; /* byte offset of the current icon's entry within a table */
    u32 step;

    frame = call_GetCurPETNaviStatsByte_pet_menu_drawStatusIcons_8123E58(menu->PetSlot, NAVI_STATS_ICON_OFFSET) << 2;

    if (menu->ExitFlags == 0) {
        /* Normal table set: emblem icon, then status icon */
        call_battleObject_queueOamFromTableRow_811FAF4(byte_8123EC8[frame / sizeof(*byte_8123EC8)], ICON_OAM_PACKED, 0,
                                                       A_dword_81233BC, EMBLEM_OAM_ATTR);
        call_battleObject_queueOamFromTableRow_811FAF4(byte_8123EE4[frame / sizeof(*byte_8123EE4)], ICON_OAM_PACKED, 0,
                                                       A_dword_81233C0, STATUS_OAM_ATTR);
    } else {
        /* Alternate table set */
        call_battleObject_queueOamFromTableRow_811FAF4(byte_8123F00[frame / sizeof(*byte_8123F00)], ICON_OAM_PACKED, 0,
                                                       A_dword_81233C4, EMBLEM_OAM_ATTR);
        call_battleObject_queueOamFromTableRow_811FAF4(byte_8123F1C[frame / sizeof(*byte_8123F1C)], ICON_OAM_PACKED, 0,
                                                       A_dword_81233C8, STATUS_OAM_ATTR);
    }

    /* Advance the step counter; when it wraps, swap the table set. */
    step = menu->TextParam + 1;
    if (step >= ICON_ANIM_STEPS) {
        menu->ExitFlags ^= 1;
        step = 0;
    }
    menu->TextParam = step;
}

/* inputs: r5 r10 lr -> outputs: r5 (unchanged); preserves r4 r5 r6 r7.
 * The OAM helper wrapper leaves the callee's outputs (r2 r3 r5 r6 r7) in the
 * guest registers, so the adapter restores the preserved ones after the call. */
Next pet_menu_drawStatusIcons_8123E58(void) {
    u32 ctx = R5, keep4 = R4, keep6 = R6, keep7 = R7;
    pet_menu_draw_status_icons(G(SubMenu, ctx));
    R4 = keep4;
    R5 = ctx;
    R6 = keep6;
    R7 = keep7;
    RETURN_TO_CALLER();
}
