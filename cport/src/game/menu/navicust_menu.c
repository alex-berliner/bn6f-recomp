/*
 * menu/navicust_menu.c
 * The NaviCust screen: grid cursor, placing and taking programs, and run.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── beastsp_dispatchHandler_81356D4 ── */
void init_navi_customizer(SubMenu *menu, EmotionRecord *scene_records, u32 passed_value_b, u32 passed_value_c,
                          u32 passed_value_d);
void dispatch_state_handler_beastsp_dispatchHandler_81357C4(SubMenu *menu, u32 input_arg, u32 script_arg,
                                                            u32 heal_arg_b, u32 heal_arg_c, u32 heal_arg_d,
                                                            u32 heal_arg_e, u32 heal_arg_f, u32 *menu_address,
                                                            u32 *queue_word, u32 *list_last_row, u32 *cursor_wrap);
void beast_exit_or_finish_battle(SubMenu *submenu, const u32 *musicPassThrough);

/* Selectors of off_81356E8 (a byte offset; the ROM words, in order: 0x081356f5, 0x081357c5, 0x08135b55). */
enum {
    RUN_BATTLE_INIT_NAVI_CUSTOMIZER_SCENE = 0,
    RUN_BEASTSP_DISPATCH_HANDLER = 4,
    RUN_BATTLE_BEAST_SP_EXIT_OR_FINISH_BATTLE = 8,
};

/* Run the handler of the current menu state. The selector is a byte offset into the handler table. */
void dispatch_beastsp_handler(SubMenu *menu) {
    /* what the handlers leave in these is not read after the call */
    u32 menu_address = 0;
    u32 queue_word = 0;
    u32 list_last_row = 0;
    u32 cursor_wrap = 0;
    u32 musicPassThrough = 0;
    switch (menu->JumpOffset01) {
    case RUN_BATTLE_INIT_NAVI_CUSTOMIZER_SCENE:
        init_navi_customizer(menu, (EmotionRecord *)(uintptr_t)A_byte_8135628, 0, 0, 0);
        break;
    case RUN_BEASTSP_DISPATCH_HANDLER:
        dispatch_state_handler_beastsp_dispatchHandler_81357C4(menu, 0, 0, 0, 0, 0, 0, 0, &menu_address, &queue_word,
                                                               &list_last_row, &cursor_wrap);
        break;
    case RUN_BATTLE_BEAST_SP_EXIT_OR_FINISH_BATTLE:
        beast_exit_or_finish_battle(menu, &musicPassThrough);
        break;
    default: /* past the handler table */
        break;
    }
}

/* beastsp_dispatchHandler_81356D4(r5 = menu) */
Next beastsp_dispatchHandler_81356D4(void) {
    u32 saved_r5 = R5, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    dispatch_beastsp_handler(G(SubMenu, R5));
    R5 = saved_r5, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_initNaviCustomizerScene_81356F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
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

u32 zero_fill_toolkit_buffer(void);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline void call_zeroFill_e2009740(void) {
    zero_fill_toolkit_buffer();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_battle_initNaviCustomizerScene_81356F4(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

void store_work_byte(u32 value);
/* generated wrapper: storeWorkByte_813B920 calls its typed function store_work_byte directly (C values, no guest registers) */
static inline void call_sub_813B920_battle_initNaviCustomizerScene_81356F4(u32 value) {
    store_work_byte(value);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_battle_initNaviCustomizerScene_81356F4(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

u8 *get_indexed_data_table_getIndexedDataTable_813B9E0(u32 index);
/* generated wrapper: getIndexedDataTable_813B9E0 calls its typed function get_indexed_data_table_getIndexedDataTable_813B9E0 directly (C values, no guest registers) */
static inline u32 call_getIndexedDataTable_813B9E0(u32 index) {
    return (u32)(uintptr_t)get_indexed_data_table_getIndexedDataTable_813B9E0(index);
}

void load_navi_customizer_gfx(SubMenu *menu);

void copy_toolkit_buffers(void);
/* generated wrapper: toolkit_copy200414cAnd2004190ToBuffers_813BAA8 calls its typed function copy_toolkit_buffers directly (C values, no guest registers) */
static inline void call_sub_813BAA8(void) {
    copy_toolkit_buffers();
}

void copy_work_block(void);
/* generated wrapper: battle_copyWorkBlockToBattleWork_813676C calls its typed function copy_work_block directly (C values, no guest registers) */
static inline void call_sub_813676C(void) {
    copy_work_block();
}

call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);

u32 draw_board_tilemap(u32 arg);

void set_pose_from_table(BattleObject *obj);
/* generated wrapper: navicust_setObjPoseFromTable_81362F8 calls its typed function set_pose_from_table directly (C values, no guest registers) */
static inline void call_sub_81362F8_battle_initNaviCustomizerScene_81356F4(BattleObject *obj) {
    set_pose_from_table(obj);
}

void giveKeyItem14C(u32 submenu, u32 passed_value_a, u32 passed_value_b, u32 passed_value_c, u32 passed_value_d);

void rebuild_key_item_list(u8 *record);

EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);

play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);
/* generated wrapper: PlayMusic calls its typed function play_music_PlayMusic directly (C values, no guest registers) */
static inline void call_PlayMusic(u32 song, u32 r2) {
    play_music_PlayMusic(song, r2, 0, r2, 0);
}

enum {
    CUSTOMIZER_OVERLAY_PALETTE = 0x10,
    CUSTOMIZER_LCD_CONTROL = 0xDF40,
    CUSTOMIZER_WIN1_INSIDE_LAYERS = 0x2F,
    CUSTOMIZER_OUTSIDE_WINDOW_LAYERS = 0x3F,
    CUSTOMIZER_OBJ_WINDOW_LAYERS = 0x3F,
    CUSTOMIZER_WINDOW_UNK_02 = 0xF0,
    CUSTOMIZER_WINDOW_UNK_03 = 6,
    CUSTOMIZER_WIN1_BOTTOM = 0xE,
    CUSTOMIZER_NEXT_MENU_STATE = 4,
    CUSTOMIZER_FADE_TYPE = 8,
    CUSTOMIZER_FADE_STEP = 0x10,
    KEY_ITEM_EXP_MEMORY = 0x71
};

/* Initialize the Navi Customizer screen: clear VRAM/GFX, set up render info,
 * configure fade, populate the screen state struct, draw the board, and play
 * the customizer BGM. */
void init_navi_customizer(SubMenu *menu, EmotionRecord *scene_records, u32 passed_value_b, u32 passed_value_c,
                          u32 passed_value_d) {
    /* Clear VRAM and tile/palette buffers. */
    call_zeroFillVRAM();
    call_ZeroFill_byte_3001960();
    call_ZeroFillGFX30025c0();

    /* Apply overlay palette for the customizer layer. */
    call_toolkit_applyOverlayPalette_80015FC(CUSTOMIZER_OVERLAY_PALETTE);

    /* Set up render info: LCD control and cleared scrolling values. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = CUSTOMIZER_LCD_CONTROL;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    /* Clear the screen buffer region. */
    call_zeroFill_e2009740();

    /* Configure the window settings block. */
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;
    window->Win1InsideLayers = CUSTOMIZER_WIN1_INSIDE_LAYERS;
    window->OutsideWindowLayers = CUSTOMIZER_OUTSIDE_WINDOW_LAYERS;
    window->ObjWindowLayers = CUSTOMIZER_OBJ_WINDOW_LAYERS;
    window->Unk_03 = CUSTOMIZER_WINDOW_UNK_03;
    window->Win1Top = 0;
    window->Unk_02 = CUSTOMIZER_WINDOW_UNK_02;
    window->Win1Bottom = CUSTOMIZER_WIN1_BOTTOM;

    /* Set the menu's state. */
    menu->JumpOffset01 = CUSTOMIZER_NEXT_MENU_STATE;
    menu->JumpOffset02 = 0;

    /* Begin fade-in. */
    call_SetScreenFade_battle_initNaviCustomizerScene_81356F4(CUSTOMIZER_FADE_TYPE, CUSTOMIZER_FADE_STEP);

    /* Reset all E-Struct records. */
    call_battle_resetEStructRecords_8046664();

    /* Clear screen-state fields. */
    menu->Unk_17 = 0;
    menu->SubStateOffset = 0;
    menu->RowIndexPrev = 0;
    menu->EntryCount = 0;
    menu->CursorA = 0;
    menu->CursorB = 0;
    menu->CursorAPrev = 0;
    menu->CursorBPrev = 0;
    menu->TileIndexLow = 0;
    menu->TileIndexHigh = 0;
    menu->YesNoCursor = 0;
    menu->PaletteStep = 0;
    menu->PetSlot = 0;
    menu->PageScroll = 0;
    menu->PageScrollPrev = 0;

    /* Reset the work byte and the text parameter. */
    call_sub_813B920_battle_initNaviCustomizerScene_81356F4(0);
    menu->TextParam = 0;

    /* The number of ExpMemory key items owned selects the board data. */
    u32 exp_memory_count = call_CheckKeyItem_battle_initNaviCustomizerScene_81356F4(KEY_ITEM_EXP_MEMORY);
    menu->FrameCounter = exp_memory_count;

    /* Retrieve the indexed data table for customizer content. */
    u32 data_table = call_getIndexedDataTable_813B9E0(exp_memory_count);
    menu->PieceShapePtr = data_table;

    /* Load Navi Customizer tile graphics. */
    load_navi_customizer_gfx(menu);

    /* Set up internal sub-screen state. */
    call_sub_813BAA8();
    call_sub_813676C();

    /* Upload the Beast Out sprites. */
    upload_beast_sprites(0);

    /* Draw the Navi Customizer board tilemap. */
    draw_board_tilemap(0);

    /* Refresh customizer display elements. */
    call_sub_81362F8_battle_initNaviCustomizerScene_81356F4((BattleObject *)menu);

    /* Process the Navi Customizer key-item grant routine; the first passed value is the toolkit address. */
    giveKeyItem14C((uintptr_t)menu, A_eToolkit, passed_value_b, passed_value_c, passed_value_d);

    /* Rebuild the key-item list display. */
    rebuild_key_item_list((u8 *)menu);

    /* Spawn E-Struct records from the customizer table (the two zeros only come back for an empty table). */
    EmotionWalkResult spawned = walk_emotion_records(scene_records, 0, 0);

    /* Play the Navi Customizer BGM. */
    call_PlayMusic(SONG_NAVI_CUSTOMIZER, spawned.value);
}

/* battle_initNaviCustomizerScene_81356F4
 * (r5 = state ptr, r9/r10/r11/r12 = toolkit and caller regs) -> outputs: r5 r8 r9 r10 r11 r12 */
Next battle_initNaviCustomizerScene_81356F4(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6;
    init_navi_customizer(G(SubMenu, menu), G(EmotionRecord, A_byte_8135628), R9, R11, R12);
    R4 = saved_r4;
    R5 = menu;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── beastsp_dispatchHandler_81357C4 ── */
/* beastsp_dispatchHandler_81357C4: 081357C4-0813581C THUMB
 * Runs the BeastSP menu step selected by the state byte of the submenu, then
 * refreshes the entity update handlers and the battle sprites. */

/* Byte offsets of the steps, as stored in the submenu's state byte. */
enum {
    STEP_WAIT_FADE = 0x0,
    STEP_BOARD_INPUT = 0x4,
    STEP_SNAPSHOT_COORDS = 0x8,
    STEP_ENTER_STATE_4 = 0xC,
    STEP_CLEAR_STATE = 0x10,
    STEP_SAVE_POSITION = 0x14,
    STEP_INIT_SCREEN = 0x18,
    STEP_CONFIRM_SELECTION = 0x1C,
    STEP_APPLY_PENDING_STATE = 0x20,
    STEP_SAVE_POSITION_AGAIN = 0x24,
    STEP_RESET_TO_STATE_8 = 0x28,
    STEP_BEAST_SP_SCENE = 0x2C,
    STEP_UPDATE_SCROLL = 0x30,
    STEP_FADE_SCENE_AFTER_CHATBOX = 0x34,
    STEP_HIDE_CHATBOX = 0x38
};

void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites_with_queue_word(u32 *queue_word);
void mark_cell_after_fade(SubMenu *menu);
void navicust_board_handle_input(SubMenu *object, u32 cursor_sound_param, u32 *list_last_row, u32 *cursor_wrap);
void step_snapshot_coords_then_input(u32 input_arg, SubMenu *navicust);
void enter_object_state_4(SubMenu *menu);
void clear_object_state_beastsp_clearObjectState_8135938(BattleObject *obj);
void ow_object_step_save_pos(u32 cursor_input_arg, SubMenu *obj);
void navicust_init_screen_state(SubMenu *screen);
SubMenu *confirm_selection_e_confirmSelection(u32 cursorArg, SubMenu *obj);
void sub_8135A10_update_object(BattleObject *object);
void reset_object_to_state_8(SubMenu *obj);
u32 dispatch_beast_step(SubMenu *obj, u32 object_address, u32 script_arg, u32 heal_arg_b, u32 heal_arg_c,
                        u32 heal_arg_d, u32 heal_arg_e, u32 heal_arg_f);
void submenu_updateScroll_impl(SubMenu *r5, u32 r6, u32 r7);
void t4_wait_chatbox_then_fade_scene(SubMenu *submenu);
void hide_chatbox_when_flags_set(SubMenu *submenu);

/* menu_address: where the menu's address is kept for the caller; some steps replace it.
 * queue_word: the word the sprite pipeline works with. */
void dispatch_state_handler_beastsp_dispatchHandler_81357C4(SubMenu *menu, u32 input_arg, u32 script_arg,
                                                            u32 heal_arg_b, u32 heal_arg_c, u32 heal_arg_d,
                                                            u32 heal_arg_e, u32 heal_arg_f, u32 *menu_address,
                                                            u32 *queue_word, u32 *list_last_row, u32 *cursor_wrap) {
    u32 address_after_step;

    switch (menu->JumpOffset02) {
    case STEP_WAIT_FADE:
        mark_cell_after_fade(menu);
        break;
    case STEP_BOARD_INPUT:
        navicust_board_handle_input(menu, input_arg, list_last_row, cursor_wrap);
        break;
    case STEP_SNAPSHOT_COORDS:
        step_snapshot_coords_then_input(input_arg, menu);
        *menu_address = (uintptr_t)menu;
        break;
    case STEP_ENTER_STATE_4:
        enter_object_state_4(menu);
        break;
    case STEP_CLEAR_STATE:
        clear_object_state_beastsp_clearObjectState_8135938((BattleObject *)menu);
        break;
    case STEP_SAVE_POSITION:
    case STEP_SAVE_POSITION_AGAIN:
        ow_object_step_save_pos(input_arg, menu);
        *menu_address = (uintptr_t)menu;
        break;
    case STEP_INIT_SCREEN:
        navicust_init_screen_state(menu);
        *menu_address = (uintptr_t)menu;
        break;
    case STEP_CONFIRM_SELECTION:
        *menu_address = (uintptr_t)confirm_selection_e_confirmSelection(input_arg, menu);
        break;
    case STEP_APPLY_PENDING_STATE:
        sub_8135A10_update_object((BattleObject *)menu);
        break;
    case STEP_RESET_TO_STATE_8:
        reset_object_to_state_8(menu);
        break;
    case STEP_BEAST_SP_SCENE:
        *menu_address = dispatch_beast_step(menu, (uintptr_t)menu, script_arg, heal_arg_b, heal_arg_c, heal_arg_d,
                                            heal_arg_e, heal_arg_f);
        break;
    case STEP_UPDATE_SCROLL:
        submenu_updateScroll_impl(menu, heal_arg_b, heal_arg_c);
        *menu_address = (uintptr_t)menu;
        break;
    case STEP_FADE_SCENE_AFTER_CHATBOX:
        t4_wait_chatbox_then_fade_scene(menu);
        break;
    case STEP_HIDE_CHATBOX:
        hide_chatbox_when_flags_set(menu);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    run_all_update_handlers();

    /* The sprite update must not change which menu the caller sees. */
    address_after_step = *menu_address;
    update_estruct_sprites_with_queue_word(queue_word);
    *menu_address = address_after_step;
}

/* beastsp_dispatchHandler_81357C4(r5 = menu, r2, r4, r6, r7, r9, r11, r12) -> r3, r5 */
Next beastsp_dispatchHandler_81357C4(void) {
    dispatch_state_handler_beastsp_dispatchHandler_81357C4(G(SubMenu, R5), R2, R4, R6, R7, R9, R11, R12, &R5, &R3, &R9,
                                                           &R12);
    RETURN_TO_CALLER();
}

/* ── beastsp_setState4OnFadeCheck_813581C ── */
u32 screen_fade_active_flag(void);
call_sub_8135F34_result navicust_program_for_cell(Rec_navicust_program_for_cell_cell *cell);

enum {
    CELL_MARKED_STATE = 4 /* value stored in the cell after its program has been handled */
};

/* Unless a screen fade is running, handle the program of the Navi Cust cell and then mark the cell. */
void mark_cell_after_fade(SubMenu *menu) {
    if (screen_fade_active_flag() == 1) {
        return;
    }

    navicust_program_for_cell((Rec_navicust_program_for_cell_cell *)menu);
    /* the byte at offset 2 has no member in SubMenu */
    ((Rec_navicust_getCellProgramId_result_r5 *)menu)->unk_02 = CELL_MARKED_STATE;
}

/* beastsp_setState4OnFadeCheck_813581C: mark the current Navi Cust cell once no screen fade is running */
Next beastsp_setState4OnFadeCheck_813581C(void) {
    mark_cell_after_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_handleBoardInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_navicust_handleBoardInput(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void set_state30_if_entry_active(SubMenu *obj);
void navicust_board_cursor_up(u32 sound_arg2, SubMenu *board);
call_sub_8135F34_result navicust_program_for_cell(Rec_navicust_program_for_cell_cell *cell);
void feed_board_code_input(u32 pressed, SubMenu *menu);
void run_eTextScript201D280(u32 scriptIdx);
void handle_board_confirm(SubMenu *menu);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_navicust_handleBoardInput(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void navicust_load_selected_cell_params(SubMenu *entity);

void start_navi_customizer_gfx_load(void);
/* generated wrapper: navicust_callSub3005EBAFixedArgs_8135F5C calls its typed function start_navi_customizer_gfx_load directly (C values, no guest registers) */
static inline void call_sub_8135F5C(void) {
    start_navi_customizer_gfx_load();
}

call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);

u32 draw_board_tilemap(u32 arg);
/* generated wrapper: navicust_drawBoardTilemap calls its typed function draw_board_tilemap directly (C values, no guest registers) */
static inline void call_navicust_drawBoardTilemap_navicust_handleBoardInput(u32 arg) {
    draw_board_tilemap(arg);
}

MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
u32 navicust_moveDirCode(u32 flagArg, SubMenu *obj);

enum {
    CLEAR_BOARD_TEXT_SCRIPT = 0,
    BOARD_STATE_CANCEL_EXIT = 0x34,
    BOARD_STATE_CELL_SELECTED = 8, /* screen state entered by pressing Left */
    BOARD_SUB_STATE_FINAL = 0xC,   /* sub-state that the move direction no longer replaces */
    BOARD_CURSOR_BUSY = 0x7F,      /* set after the cursor moved; input is skipped while nonzero */
    BOARD_CURSOR_OPTIONS = 4       /* options of the board's scrolling cursor */
};

/* NavCust board input handler: processes joypad input for the in-battle NavCust board,
 * dispatching SELECT/START/A/B and D-pad navigation, updating the board cursor and
 * committing position snapshots at the end of each frame. */
void navicust_board_handle_input(SubMenu *object, u32 cursor_sound_param, u32 *list_last_row, u32 *cursor_wrap) {

    /* Mirror current (x, y) into the "previous" slots. */
    object->CursorAPrev = object->CursorA;
    object->CursorBPrev = object->CursorB;

    bool need_state_check = true;
    /* Nonzero after a paged cursor move; the move direction lookup then skips the cursor delta. */
    u32 paged = 0;

    if (object->YesNoCursor != 0) {
        /* Object is busy (awaiting animation): skip all input. */
    } else {
        /* SELECT: open the object's state-30 sub-menu if any entry is active. */
        if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_SELECT)) {
            set_state30_if_entry_active(object);
            need_state_check = false;
        } else if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_START)) {
            /* START: move cursor up, then read the new cell's program ID. */
            navicust_board_cursor_up(cursor_sound_param, object);
            navicust_program_for_cell((Rec_navicust_program_for_cell_cell *)object);
            need_state_check = false;
        } else {
            Joypad *joypad = eToolkit.JoypadPtr;
            if ((joypad->Held & JOYPAD_RIGHT) != 0) {
                /* Code-input mode bit held: feed the board code to beast-spirit. */
                feed_board_code_input(joypad->Pressed, object);
                need_state_check = false;
            } else {
                /* Clear the "cancel pending" flag. */
                object->Unk_17 = 0;

                if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_START | JOYPAD_B)) {
                    /* START|B: cancel and exit the board. */
                    run_eTextScript201D280(CLEAR_BOARD_TEXT_SCRIPT);
                    call_PlaySoundEffect_navicust_handleBoardInput(SOUND_UNSELECT_7B, 0);
                    object->JumpOffset02 = BOARD_STATE_CANCEL_EXIT;
                    need_state_check = false;
                } else if (!call_IsButtonPressed_navicust_handleBoardInput(JOYPAD_A)) {
                    /* A: confirm the selected cell. */
                    handle_board_confirm(object);
                    need_state_check = false;
                } else if ((joypad->Pressed & JOYPAD_LEFT) != 0) {
                    /* D-pad pressed bit: select cell, play SFX, enter the new state,
                     * load cell params, redraw tilemap. */
                    call_PlaySoundEffect_navicust_handleBoardInput(SOUND_MENU_SELECT, (uintptr_t)joypad);
                    object->JumpOffset02 = BOARD_STATE_CELL_SELECTED;
                    navicust_load_selected_cell_params(object);
                    call_sub_8135F5C();
                    upload_beast_sprites(1);
                    call_navicust_drawBoardTilemap_navicust_handleBoardInput(1);
                    need_state_check = false;
                } else {
                    /* Low-sensitivity held D-pad: attempt cursor movement. */
                    MenuCursorResult cursor =
                        adjust_menu_cursor(joypad->LowSensitivityHeld, BOARD_CURSOR_OPTIONS, 0, 0, (u8 *)object);
                    *list_last_row = cursor.lastRow;
                    *cursor_wrap = cursor.wrap;
                    if (cursor.moved != 0) {
                        paged = cursor.paged;
                        /* Cursor moved: refresh the program label and mark object busy. */
                        navicust_program_for_cell((Rec_navicust_program_for_cell_cell *)object);
                        object->YesNoCursor = BOARD_CURSOR_BUSY;
                    }
                    /* Falls through to state check (need_state_check stays true). */
                }
            }
        }
    }

    if (need_state_check && object->SubStateOffset != BOARD_SUB_STATE_FINAL) {
        /* Advance the board state machine unless it is already at its final sub-state. */
        object->SubStateOffset = navicust_moveDirCode(paged, object);
    }

    /* Commit: write latest (x, y) into the draw back-buffer and clear flag 0x13. */
    object->TileIndexHigh = object->CursorB;
    object->TileIndexLow = object->CursorA;
    object->RowIndexPrev = 0;
}

/* navicust_handleBoardInput(r2 = cursor sound parameter, r5 = object)
 * -> outputs r5 r8 r9 r10 r11 r12 */
Next navicust_handleBoardInput(void) {
    /* r4 comes back as it was: the original pushes and pops it, and callees may change it */
    u32 saved_r4 = R4, menu = R5;
    navicust_board_handle_input(G(SubMenu, R5), R2, &R9, &R12);
    R4 = saved_r4;
    R5 = menu;

    RETURN_TO_CALLER();
}

/* ── navicust_stepSnapshotCoordsThenInput_81358FC ── */
SubMenu *navicust_board_handle_input_sub_8135FDC(u32 r2, SubMenu *board);

/* Remember the board cursor's column and row as the previous ones, then handle
 * input (unless it is locked). input_arg is passed through to the input handler.
 * In this screen ListRow/ListTop hold the previous column/row, YesNoCursor is
 * the input lock and RowIndexPrev is a flag cleared at the end of every step. */
void step_snapshot_coords_then_input(u32 input_arg, SubMenu *navicust) {
    navicust->ListRow = navicust->PieceXOrCount;
    navicust->ListTop = navicust->PieceY;

    if (navicust->YesNoCursor == 0) {
        navicust = navicust_board_handle_input_sub_8135FDC(input_arg, navicust);
    }

    navicust->RowIndexPrev = 0;
}

/* navicust_stepSnapshotCoordsThenInput_81358FC(r2 = input handler argument,
 * r5 = NaviCust state); r5 is kept, r8-r12 are left as the input handler
 * leaves them */
Next navicust_stepSnapshotCoordsThenInput_81358FC(void) {
    u32 state_address = R5;
    step_snapshot_coords_then_input(R2, G(SubMenu, R5));
    R5 = state_address;
    RETURN_TO_CALLER();
}

/* ── beastsp_setState4AndCopyHalfwords_8135918 ── */
enum { BEASTSP_TILE_SETUP_JUMP_OFFSET = 4 };

/* Set up the tile indices unless the yes/no cursor is set.
 * Always reset the previous row. */
void enter_object_state_4(SubMenu *menu) {
    if (menu->YesNoCursor == 0) {
        menu->JumpOffset02 = BEASTSP_TILE_SETUP_JUMP_OFFSET;

        u16 high = menu->CursorB;
        u16 low = menu->CursorA;
        menu->TileIndexHigh = high;
        menu->TileIndexLow = low;

        menu->TextParam = 0;
    }
    menu->RowIndexPrev = 0;
}

/* beastsp_setState4AndCopyHalfwords_8135918(r5 = menu) */
Next beastsp_setState4AndCopyHalfwords_8135918(void) {
    enter_object_state_4(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── beastsp_clearObjectState_8135938 ── */
/* Clear the move sub-state of a battle object (PanelY is the state byte at +0x13).
 * If the move sub-state at +0x0D is set, first store 0x14 to the object's type byte at +0x02.
 * Callers do not read the return value or the flags. */

/* Type ID the object takes when its move sub-state is set (ID 0x14, no game name yet). */
enum { OBJECT_TYPE_ON_MOVE_SUBSTATE = 0x14 };

void clear_object_state_beastsp_clearObjectState_8135938(BattleObject *obj) {
    if (obj->MoveSubState != 0) {
        obj->Type = OBJECT_TYPE_ON_MOVE_SUBSTATE;
    }
    obj->PanelY = 0;
}

/* beastsp_clearObjectState_8135938(object) -> nothing; clobbers nz, r0 */
Next beastsp_clearObjectState_8135938(void) {
    clear_object_state_beastsp_clearObjectState_8135938(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ow_objectStepSavePos ── */
void handle_placement_cursor_input(u32 r2_in, SubMenu *cursor);

/* Object step helper: saves the object's current position halfwords into their
 * "previous" slots, then runs the placement cursor input handler unless the
 * object's gate byte is set. Always clears the previous row index afterwards. */
void ow_object_step_save_pos(u32 cursor_input_arg, SubMenu *obj) {
    /* Save the current position. */
    obj->ListRow = obj->PieceXOrCount;
    obj->ListTop = obj->PieceY;

    /* Handle placement cursor input only when the gate byte is clear. */
    if (obj->YesNoCursor == 0) {
        handle_placement_cursor_input(cursor_input_arg, obj);
    }

    obj->RowIndexPrev = 0;
}

/* ow_objectStepSavePos(r2 = cursor input argument, r5 = object) -> r5 */
Next ow_objectStepSavePos(void) {
    u32 kept_r6 = R6;
    u32 object = R5;
    ow_object_step_save_pos(R2, G(SubMenu, R5));
    R5 = object;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── navicust_initScreenState ── */
void refill_text_script_buffers(void);
void rebuild_key_item_list(u8 *record);
call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
u32 draw_board_tilemap(u32 arg);
void store_work_byte(u32 value);

enum {
    INIT_JUMP_OFFSET = 8,        /* jump offset the screen is set to when it is reset */
    INIT_SUB_STATE_OFFSET = 0x10 /* sub-state offset set after the key item list is built */
};

/* One-time setup of the Navi Customizer screen. While the guard byte is clear,
 * reset the screen state, rebuild the key item list, upload the Beast Out
 * sprites and redraw the board. The latch at RowIndexPrev is always cleared. */
void navicust_init_screen_state(SubMenu *screen) {
    if (screen->YesNoCursor == 0) {
        screen->JumpOffset02 = INIT_JUMP_OFFSET;
        refill_text_script_buffers();
        rebuild_key_item_list(&screen->idx_00);
        screen->SubStateOffset = INIT_SUB_STATE_OFFSET;
        upload_beast_sprites(1);
        draw_board_tilemap(1);
        screen->PaletteStep = 0;
        screen->PetSlot = 0;
        store_work_byte(0);
        screen->TextParam = 0;
    }
    screen->RowIndexPrev = 0;
}

/* Thin adapter: the screen state pointer comes in and goes out in r5; flags are
 * clobbered and not part of the contract. */
Next navicust_initScreenState(void) {
    SubMenu *screen = G(SubMenu, R5);
    u32 saved_r6 = R6;
    navicust_init_screen_state(screen);
    R5 = (u32)(uintptr_t)screen;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── e_confirmSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline bool call_getStructFrom2008450_e_confirmSelection(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return result.flagByte == 0;
}

void navigate_three_choice_cursor(u32 sfx_arg, SubMenu *menu);
u32 lookup_item_entry_and_report_none(SubMenu *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through);
void run_eTextScript201D280(u32 scriptIdx);
void remove_object_tag(Rec_remove_object_tag_object *object);
SubMenu *load_selected_part_info(SubMenu *screen);

enum {
    CHOICE_SPRITE_SLOT = 0xA, /* entry of the 2008450 struct array used by the choice cursor */
    CHOICE_PICK_UP = 0,       /* first option of the cursor */
    CHOICE_CANCEL = 0xFF,     /* B was pressed, or the submenu is closing */
    NEXT_STATE_CANCELLED = 8,
    NEXT_STATE_EXIT_SCRIPT = 0x38,
    EXIT_FLAGS_PICK_UP = 0x24,
    EXIT_FLAGS_REMOVE_TAG = 0x28,
    SUB_STATE_REMOVE_TAG = 0x10,
    EXIT_SUBMENU_TEXT_SCRIPT_e_confirmSelection = 5
};

/* e_confirmSelection: 081359A0-08135A10 THUMB, bn6f asm36.s:12137.
 * Acts on the choice made with the menu cursor. cursorArg is handed to the cursor logic. Returns the menu object. */
SubMenu *confirm_selection_e_confirmSelection(u32 cursorArg, SubMenu *obj) {
    /* Latch the chosen cell so the cursor logic can compare against it. */
    obj->PageScrollPrev = obj->PageScroll;

    navigate_three_choice_cursor(cursorArg, obj);

    /* Only proceed when the menu-state query reports Z set. */
    if (call_getStructFrom2008450_e_confirmSelection(CHOICE_SPRITE_SLOT)) {
        u32 choice = obj->PageScroll;

        if (choice == CHOICE_PICK_UP) {
            /* Reload the part info and switch to the idle state. */
            obj = load_selected_part_info(obj);
            obj->ExitFlags = EXIT_FLAGS_PICK_UP;
        } else if (choice == CHOICE_CANCEL) {
            obj->JumpOffset02 = NEXT_STATE_CANCELLED;
        } else if (lookup_item_entry_and_report_none(obj) != 0 &&
                   eToolkit.GameStatePtr->MapGroup >= MAP_GROUP_REAL_WORLD_START) {
            /* Play the exit sound, close the submenu, and run the exit script. */
            u32 gameStateAddr = (uintptr_t)eToolkit.GameStatePtr;

            play_sound_effect(SOUND_EXIT_SUBMENU, gameStateAddr);
            clear_sprite_slot_scale(CHOICE_SPRITE_SLOT, gameStateAddr);
            obj->PageScroll = CHOICE_CANCEL;
            run_eTextScript201D280(EXIT_SUBMENU_TEXT_SCRIPT_e_confirmSelection);
            obj->JumpOffset02 = NEXT_STATE_EXIT_SCRIPT;
        } else {
            /* Otherwise remove the object tag and show the selected part's info. */
            remove_object_tag((Rec_remove_object_tag_object *)obj);
            obj = load_selected_part_info(obj);
            obj->ExitFlags = EXIT_FLAGS_REMOVE_TAG;
            obj->SubStateOffset = SUB_STATE_REMOVE_TAG;
        }
    }

    /* Every path ends by clearing the previous row index. */
    obj->RowIndexPrev = 0;
    return obj;
}

Next e_confirmSelection(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = (u32)(uintptr_t)confirm_selection_e_confirmSelection(R2, G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── beastsp_applyPendingStateFromSave_8135A10 ── */
/* If the object's mode byte (MoveSubState) is non-zero, copy its pending saved value
 * (CurAnimCopy) into its state byte (Type). The flag byte (PanelY) is cleared in either case.
 * The struct is inferred from the parameter name and the summary; the field names
 * come from the offsets. */
void sub_8135A10_update_object(BattleObject *object) {
    if (object->MoveSubState != 0) {
        object->Type = object->CurAnimCopy;
    }
    object->PanelY = 0;
}

/* beastsp_applyPendingStateFromSave_8135A10(r5 = object) */
Next beastsp_applyPendingStateFromSave_8135A10(void) {
    sub_8135A10_update_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setState8AndClearFields_8135A24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_work_byte(u32 value);
/* generated wrapper: storeWorkByte_813B920 calls its typed function store_work_byte directly (C values, no guest registers) */
static inline void call_storeWorkByte_813B920_sub_8135A24(u32 value) {
    store_work_byte(value);
}

#define SUB8135A24_NEW_STATE 8

/* Unless the object's skip byte is set, switch it to state 8 and clear its
 * related bytes and the work byte. Byte 0x13 is cleared either way. */
void reset_object_to_state_8(SubMenu *obj) {
    if (obj->YesNoCursor == 0) {
        obj->JumpOffset02 = SUB8135A24_NEW_STATE;
        obj->PaletteStep = 0;
        obj->PetSlot = 0;
        call_storeWorkByte_813B920_sub_8135A24(0);
        obj->TextParam = 0;
    }
    obj->RowIndexPrev = 0;
}

/* object_setState8AndClearFields_8135A24(r5 = object) */
Next object_setState8AndClearFields_8135A24(void) {
    reset_object_to_state_8(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateScroll ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_updateScroll(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline bool call_chatbox_GetState_8045F4C_submenu_updateScroll(void) {
    u32 result = chatbox_get_state();
    return result == 0;
}

typedef struct {
    u32 r0, r1, r2, r5;
    bool z, n;
} call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){R0, R1, R2, R5, ZERO_FLAG(), NEGATIVE_FLAG()};
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC(u32 index) {
    return (u32)(uintptr_t)toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

typedef struct {
    u32 r4, r5, r6, r7;
} call_sub_81366F4_result;
/* register form: generated wrapper: submenu_enter8136712WithR1Local_81366F4 has no typed C interface yet */
static inline call_sub_81366F4_result call_sub_81366F4(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(submenu_enter8136712WithR1Local_81366F4);
    return (call_sub_81366F4_result){R4, R5, R6, R7};
}

void release_matching_slots(u32 id);
/* generated wrapper: navicust_clearPartIdFromGrid_813B9C4 calls its typed function release_matching_slots directly (C values, no guest registers) */
static inline void call_sub_813B9C4(u32 id) {
    release_matching_slots(id);
}

void clear_toolkit_slot(u32 slot_index);
/* generated wrapper: navicust_clearPartListEntry_813BA48 calls its typed function clear_toolkit_slot directly (C values, no guest registers) */
static inline void call_sub_813BA48(u32 slot_index) {
    clear_toolkit_slot(slot_index);
}

void rebuild_key_item_list(u8 *record);
/* generated wrapper: submenu_rebuildKeyItemList calls its typed function rebuild_key_item_list directly (C values, no guest registers) */
static inline u8 *call_submenu_rebuildKeyItemList_submenu_updateScroll(u8 *record) {
    rebuild_key_item_list(record);
    return record;
}

call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
/* generated wrapper: battle_beastOut_uploadSprites_813660C calls its typed function upload_beast_sprites directly (C values, no guest registers) */
static inline u8 *call_sub_813660C(u32 select) {
    return upload_beast_sprites(select).attr0;
}

typedef struct {
    u32 r2, r4, r5, r6, r7;
} call_navicust_drawBoardTilemap_result;
/* register form: generated wrapper: navicust_drawBoardTilemap has no typed C interface yet */
static inline call_navicust_drawBoardTilemap_result call_navicust_drawBoardTilemap(u32 r0) {
    R0 = r0;
    GUEST_CALL(navicust_drawBoardTilemap);
    return (call_navicust_drawBoardTilemap_result){R2, R4, R5, R6, R7};
}

u32 find_slot_index(u32 id);
/* generated wrapper: navicust_findSlotIndexByKey_8135DF8 calls its typed function find_slot_index directly (C values, no guest registers) */
static inline u32 call_sub_8135DF8(u32 id) {
    return find_slot_index(id);
}

/* submenu_updateScroll: 0x08135A44
 * Updates the submenu scroll state. Gates on two chatbox event flags, mirrors the
 * substate byte, iterates toolkit entries, rebuilds the key-item list, draws the
 * board tilemap, and clamps the 2D scroll window when substate == 4. */

#define SUBMENU_TOOLKIT_ENTRY_COUNT 0x19

void submenu_updateScroll_impl(SubMenu *r5, u32 r6, u32 r7) {
    /* Bail if either chatbox event gate flag is absent. */
    if (call_chatbox_mask_eFlags2009F38_submenu_updateScroll(0x80)) {
        return;
    }
    if (call_chatbox_mask_eFlags2009F38_submenu_updateScroll(0x20)) {
        return;
    }

    /* Mirror substate byte (+0x16) into scratch slot (+0x2). */
    r5->JumpOffset02 = r5->Unk_16;

    /* Non-idle chatbox: just refresh and leave. */
    if (!call_chatbox_GetState_8045F4C_submenu_updateScroll()) {
        call_chatbox_8040818();
        return;
    }

    /* Idle chatbox: enter the chip-list rebuild flow. */
    call_chatbox_8040818_result chat = call_chatbox_8040818();
    r5 = G(SubMenu, chat.r5);

    r5->SubStateOffset = 0x10;
    r5->TextParam = 0;

    /* Clear all toolkit 0x2004190 entries. */
    u32 r4 = 0;
    for (;;) {
        u32 entryPtr = call_toolkit_getUnk2004190EntryPtr_813B9FC(r4);
        call_sub_81366F4_result s = call_sub_81366F4(LD16(entryPtr), r4, r4, (u32)(uintptr_t)r5, r6, r7);
        r4 = s.r4;
        r5 = G(SubMenu, s.r5);
        r6 = s.r6;
        r7 = s.r7;

        call_sub_813B9C4(r4);
        call_sub_813BA48(r4);

        r4++;
        if ((s32)r4 >= SUBMENU_TOOLKIT_ENTRY_COUNT) {
            break;
        }
    }

    /* Rebuild key-item list, draw board tilemap. */
    u32 rl = (u32)(uintptr_t)call_submenu_rebuildKeyItemList_submenu_updateScroll((u8 *)r5);
    r5 = G(SubMenu, rl);

    call_sub_813660C(1);

    call_navicust_drawBoardTilemap_result nd1 = call_navicust_drawBoardTilemap(1);
    r5 = G(SubMenu, nd1.r5);

    /* Branch on substate: != 4 redraws with scroll=1; == 4 clamps the scroll window. */
    if (r5->Unk_16 != 4) {
        call_sub_813660C(1);
        call_navicust_drawBoardTilemap(1);
        return;
    }

    /* Substate == 4: adjust scroll offset. */
    u32 c2 = (u32)(uintptr_t)call_sub_813660C(0);
    r5 = G(SubMenu, c2);

    call_navicust_drawBoardTilemap_result nd2 = call_navicust_drawBoardTilemap(0);
    r5 = G(SubMenu, nd2.r5);

    u32 df = call_sub_8135DF8((u16)r5->ScrollXPrev);
    s32 scrollVal = df;

    if (scrollVal <= 3) {
        /* Entire content fits: offset = scrollVal, top = 0. */
        r5->CursorA = scrollVal;
        r5->CursorB = 0;
        return;
    }

    /* Content taller than viewport: compute overflow. */
    s32 viewportH = r5->EntryCount;
    s32 curOffset = r5->CursorA;
    s32 remaining = viewportH - scrollVal + curOffset;

    if (remaining < 4) {
        /* Underflow: store deficit at +0x24, shrink +0x20. */
        s32 top = viewportH - 4;
        r5->CursorB = top;
        r5->CursorA = scrollVal - top;
        return;
    }

    r5->CursorB = scrollVal - curOffset;
}

/* submenu_updateScroll(r5, r6, r7, r10) → r5 (restored via pop)
 * Preserves r4-r7; clobbers r0-r3, lr, nz, c, v. */
Next submenu_updateScroll(void) {
    /* register form: callee wrappers (chatbox_8040818, submenu_enter8136712WithR1Local_81366F4,
     * submenu_rebuildKeyItemList, battle_beastOut_uploadSprites_813660C, navicust_drawBoardTilemap)
     * write R4-R7 as part of their return protocol; the original's
     * push/pop restores caller values. Save and restore in the adapter. */
    u32 sv4 = R4, sv5 = R5, sv6 = R6, sv7 = R7;
    submenu_updateScroll_impl(G(SubMenu, R5), R6, R7);
    R4 = sv4;
    R5 = sv5;
    R6 = sv6;
    R7 = sv7;
    RETURN_TO_CALLER();
}

/* ── t4_waitChatboxThenFadeScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_t4_waitChatboxThenFadeScene(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline bool call_chatbox_GetState_8045F4C_t4_waitChatboxThenFadeScene(void) {
    u32 result = chatbox_get_state();
    return result == 0;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

void load_toolkit_scene_buffers(void);
/* generated wrapper: t4_loadToolkitSceneBuffers calls its typed function load_toolkit_scene_buffers directly (C values, no guest registers) */
static inline void call_t4_loadToolkitSceneBuffers(void) {
    load_toolkit_scene_buffers();
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_t4_waitChatboxThenFadeScene(void) {
    hide_chatbox_visible();
}

enum {
    CHATBOX_GATE_FLAG_FIRST = 0x80,
    CHATBOX_GATE_FLAG_SECOND = 0x20,
    PHASE_SCENE_FADE = 8,
    SUBSTATE_START = 0,
    SUBSTATE_WAIT_CHATBOX = 4,
    NEXT_SCENE_FADE = 0xC,
    NEXT_SCENE_FADE_TIMER = 0x10
};

/* Waits for the chatbox to become idle, then starts the scene fade.
 * Nothing happens (not even the chatbox update) unless both gate flags are set.
 * submenu holds the scene's phase and substate. */
void t4_wait_chatbox_then_fade_scene(SubMenu *submenu) {
    if (call_chatbox_mask_eFlags2009F38_t4_waitChatboxThenFadeScene(CHATBOX_GATE_FLAG_FIRST)) {
        return;
    }
    if (call_chatbox_mask_eFlags2009F38_t4_waitChatboxThenFadeScene(CHATBOX_GATE_FLAG_SECOND)) {
        return;
    }

    if (call_chatbox_GetState_8045F4C_t4_waitChatboxThenFadeScene()) {
        /* Chatbox is idle: enter the fade phase and load the next scene. */
        submenu->JumpOffset01 = PHASE_SCENE_FADE;
        submenu->JumpOffset02 = SUBSTATE_START;
        /* The zeros stand for values that a started fade does not use. */
        set_screen_fade(NEXT_SCENE_FADE, NEXT_SCENE_FADE_TIMER, 0);
        call_t4_loadToolkitSceneBuffers();
    } else {
        /* Chatbox still busy: switch to the waiting substate. */
        submenu->JumpOffset02 = SUBSTATE_WAIT_CHATBOX;
    }

    /* Both paths finish by updating the chatbox. */
    call_chatbox_8040818_t4_waitChatboxThenFadeScene();
}

Next t4_waitChatboxThenFadeScene(void) {
    t4_wait_chatbox_then_fade_scene(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── beastsp_hideChatboxWhenFlagsSet_8135B38 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 hide_chatbox_visible(void);

enum {
    CHATBOX_FLAG_FIRST_HIDE_CONDITION = 0x80,
    CHATBOX_FLAG_SECOND_HIDE_CONDITION = 0x08,
    SUBMENU_JUMP_OFFSET_CHATBOX_HIDDEN = 8
};

/* Hide the chatbox and advance the submenu's step, but only when both chatbox event flags are set. */
void hide_chatbox_when_flags_set(SubMenu *submenu) {
    if (chatbox_mask_eFlags(CHATBOX_FLAG_FIRST_HIDE_CONDITION) == 0) {
        return;
    }
    if (chatbox_mask_eFlags(CHATBOX_FLAG_SECOND_HIDE_CONDITION) == 0) {
        return;
    }

    hide_chatbox_visible();
    submenu->JumpOffset02 = SUBMENU_JUMP_OFFSET_CHATBOX_HIDDEN;
}

Next beastsp_hideChatboxWhenFlagsSet_8135B38(void) {
    hide_chatbox_when_flags_set(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastSpExitOrFinishBattle_8135B54 ── */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);
u32 screen_fade_active_flag(void);
u32 hide_chatbox_visible(void);
u32 clear_eflags_bits(u32 mask);
void zero_fill_by_word(u32 dest, u32 size);
void unlock_player_after_nonnpc_dialogue(void);
void exit_to_map(void);
void play_map_music(u32 pass_through_r2);

enum { CHATBOX_DIALOGUE_FLAG = 0x40, BEAST_STATE_EXIT_TO_MAP = 0x28, BEAST_STATE_FINISH_BATTLE = 0x0C };

/* Update the battle until the fade finishes, then return to the overworld
 * or finish the battle and restart the map music. */
void beast_exit_or_finish_battle(SubMenu *submenu, const u32 *musicPassThrough) {
    run_all_update_handlers();
    update_estruct_sprites();

    if (screen_fade_active_flag() == 1) {
        return;
    }

    hide_chatbox_visible();
    clear_eflags_bits(CHATBOX_DIALOGUE_FLAG);

    /* Save the state before clearing the submenu buffer. */
    u8 *state = (u8 *)submenu;
    u8 previousState = *state;
    zero_fill_by_word((uintptr_t)eToolkit.SubmenuPtr, ZERO_FILL_SUBMENU_BUFFER);

    if (previousState == BEAST_STATE_EXIT_TO_MAP) {
        unlock_player_after_nonnpc_dialogue();
        exit_to_map();
        return;
    }

    *state = BEAST_STATE_FINISH_BATTLE;
    play_map_music(*musicPassThrough);
}

Next battle_beastSpExitOrFinishBattle_8135B54(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 savedR8 = R8, savedR9 = R9, savedR12 = R12;
    beast_exit_or_finish_battle(G(SubMenu, R5), &R2);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── battle_loadNaviCustomizerGfx ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(u32 start_col, u32 start_row, u32 block_index,
                                                                         u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum {
    KEY_TABLE_WORDS = 12,      /* words in the key table */
    EXTRA_WORDS_PER_ENTRY = 2, /* words copied after each looked-up pointer */
    PALETTE_BYTES = 0x100,

    /* panel body */
    PANEL_WIDTH = 0x1E,
    PANEL_HEIGHT_battle_loadNaviCustomizerGfx = 0x14,

    /* per-Navi artwork */
    ARTWORK_COLUMN = 1,
    ARTWORK_ROW = 2,
    ARTWORK_WIDTH = 0x11,
    ARTWORK_HEIGHT = 0x11,

    /* button strip */
    BUTTONS_COLUMN = 0x11,
    BUTTONS_ROW = 0xB,
    BUTTONS_TILE_BLOCK = 2,
    BUTTONS_WIDTH = 0xC,
    BUTTONS_HEIGHT = 9
};

/* battle_loadNaviCustomizerGfx: initialise the Navi Customizer screen.
 *
 * Builds a decomp/init-references list at eDecompInitRefsBuffer from the keyed table
 * at off_8135C2C (one looked-up pointer per key and table index, plus its two extra
 * words, terminated by a NULL word), runs the two init-ref decomp/copy
 * passes, copies the palette block into IWRAM, and lays out the
 * three background tile blocks of the screen. */

/* The Navi Customizer object's byte 0xF (FrameCounter) selects the per-Navi
 * tile source. */
void load_navi_customizer_gfx(SubMenu *menu) {
    u32 src = 0;  /* word index into the key table */
    u32 dest = 0; /* word index into the list under construction */

    while (src < KEY_TABLE_WORDS) {
        u32 key = off_8135C2C[src++];
        u32 table_index = off_8135C2C[src++];
        /* the last four arguments are only handed back, and are not used here */
        KeyLookup lookup = find_key_entry(key, table_index, 0, 0, 0, 0);
        eDecompInitRefsBuffer[dest++] = lookup.value;
        for (u32 k = 0; k < EXTRA_WORDS_PER_ENTRY; k++) {
            eDecompInitRefsBuffer[dest++] = off_8135C2C[src++];
        }
    }
    eDecompInitRefsBuffer[dest] = 0; /* terminate the init-refs list */

    /* the trailing arguments of the copy routines are only handed back, and are not used here */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)off_8135C64);
    copy_by_eight_words_CopyByEightWords(A_unk_201CF80, A_unk_30019E0, PALETTE_BYTES, 0);

    /* Panel body. */
    call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(0, 0, 1, A_eNaviCustomizerPanelTileIds, PANEL_WIDTH,
                                                          PANEL_HEIGHT_battle_loadNaviCustomizerGfx);

    /* Per-Navi panel: the tile source comes from a 3-entry table indexed by
     * the Navi index stored in the customizer object. */
    u32 artwork_tile_ids = off_8135D80[menu->FrameCounter];
    call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(ARTWORK_COLUMN, ARTWORK_ROW, 1, artwork_tile_ids,
                                                          ARTWORK_WIDTH, ARTWORK_HEIGHT);

    /* Button/extra panel. */
    call_CopyBackgroundTiles_battle_loadNaviCustomizerGfx(BUTTONS_COLUMN, BUTTONS_ROW, BUTTONS_TILE_BLOCK,
                                                          A_unk_201D180, BUTTONS_WIDTH, BUTTONS_HEIGHT);
}

/* battle_loadNaviCustomizerGfx(r5 = customizer object, r10) -> r5 r7 unchanged */
Next battle_loadNaviCustomizerGfx(void) {
    /* register form: callees clobber r4-r7; the original restored them on
     * return via its saved registers, so save/restore r4, r6, r7 and r5 here. */
    u32 base = R5;
    u32 save_r4 = R4, save_r6 = R6, save_r7 = R7;
    load_navi_customizer_gfx(G(SubMenu, base));
    R4 = save_r4;
    R5 = base;
    R6 = save_r6;
    R7 = save_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_giveKeyItem14C ── */
/* navicust_giveKeyItem14C: when the Navi Customizer scene initializes, gives the
 * player key item 0x14C (count 1) through keyItems_RemoveFromInventoryAndGive_803CDF8,
 * which clears the item's slot and then hands the item over.
 */

void remove_key_item_and_give(u32 item_index, u32 r1);

enum {
    NAVICUST_SCENE_KEY_ITEM = 0x14C,
    NAVICUST_SCENE_KEY_ITEM_COUNT = 1,
};

/* Gives the Navi Customizer scene's key item to the player. The other arguments
 * are the caller's values, which the give routine takes along. */
void giveKeyItem14C(u32 submenu, u32 passed_value_a, u32 passed_value_b, u32 passed_value_c, u32 passed_value_d) {
    remove_key_item_and_give(NAVICUST_SCENE_KEY_ITEM, NAVICUST_SCENE_KEY_ITEM_COUNT);
}

/* navicust_giveKeyItem14C: returns to LR. The outputs are left by the callee. */
Next navicust_giveKeyItem14C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    giveKeyItem14C(R5, R7, R9, R11, R12);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── submenu_rebuildKeyItemList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_submenu_rebuildKeyItemList(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 collect_key_item_surplus(KeyItemSurplus *out_ptr);
KeyItemCountRecord *collect_key_item_counts(KeyItemCountRecord *out, u32 *last_lookup_size);

/* submenu_rebuildKeyItemList: 08135D9C-08135DF8 */

enum {
    KEY_ITEM_BUF_BYTES = 0xBC * 4,
    SURPLUS_LIST_MENU = 0x28, /* menu's first byte: list the surplus key items */
    VISIBLE_ROWS = 4
};

/* Keep the cursor and scroll values consistent with the entry count.
 * Both values are mirrored in a second pair of fields. */
static void update_list_scroll(SubMenu *menu, s32 count) {
    if (count < VISIBLE_ROWS) {
        /* Short list: no scrolling. Clamp the cursor to the count and reset the scroll. */
        s32 row = menu->CursorA;
        if (row >= count) {
            row = count;
        }
        menu->CursorA = row;
        menu->TileIndexLow = row;
        menu->CursorB = 0;
        menu->TileIndexHigh = 0;
        return;
    }

    /* Long list: pull the scroll back if it is past the last full page. */
    s32 max_scroll = count - VISIBLE_ROWS;
    if (menu->CursorB <= max_scroll) {
        return;
    }
    menu->CursorB = max_scroll;
    menu->TileIndexHigh = max_scroll;

    s32 row = menu->CursorA - max_scroll;
    if (row <= VISIBLE_ROWS) {
        return;
    }
    menu->CursorA = row;
    menu->TileIndexLow = row;
}

/* Clear the key item buffer, collect the entries into it, then store the entry
 * count in the menu and adjust its cursor and scroll. */
void rebuild_key_item_list(u8 *record) {
    SubMenu *menu = (SubMenu *)record;
    u32 count;

    call_ZeroFillByWord_submenu_rebuildKeyItemList(A_word_201DA80, KEY_ITEM_BUF_BYTES);

    if (menu->idx_00 == SURPLUS_LIST_MENU) {
        u32 end_address = collect_key_item_surplus((KeyItemSurplus *)word_201DA80);
        count = (end_address - A_word_201DA80) / sizeof(KeyItemCountRecord);
    } else {
        KeyItemCountRecord *entries = (KeyItemCountRecord *)word_201DA80;
        u32 last_lookup_size = 0; /* reported by the collector, not needed here */
        count = collect_key_item_counts(entries, &last_lookup_size) - entries;
    }

    menu->EntryCount = count;

    update_list_scroll(menu, count);
}

/* Thin adapter: r5 = list record. The original's pop {r4-r7,pc} restores r5 and r6
 * to their entry values, so they are written back here. */
Next submenu_rebuildKeyItemList(void) {
    u32 record_address = R5;
    u32 entry_r6 = R6;
    rebuild_key_item_list(G(u8, R5));
    R5 = record_address;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── navicust_findSlotIndexByKey_8135DF8 ── */
/* navicust_findSlotIndexByKey_8135DF8: 08135DF8-08135E18 THUMB, bn6f asm36.s:12529
 * Looks up the caller's id in the table word_201DA80.
 * Adds SLOT_KEY_BIAS to the id to form a key, then compares it with the
 * 16-bit key at each entry. Returns the index of the first match (0..0xBC),
 * or 0 if no entry matches.
 * Entries are 4 bytes apart and each key is a halfword, so entry i's key is
 * word_201DA80[i * SLOT_TABLE_STRIDE_HALFWORDS].
 * The scan runs to index 0xBC, past the 80 halfwords the table declares;
 * those reads are kept as the original makes them.
 */

/* Added to the caller's id to form the key. This is a value added to an id,
 * not a struct field offset. */
#define SLOT_KEY_BIAS         0x90
#define SLOT_TABLE_LAST_INDEX 0xBC
/* Halfwords per 4-byte entry: the key sits at the start of each entry. */
#define SLOT_TABLE_STRIDE_HALFWORDS 2

/* Scan entries 0..SLOT_TABLE_LAST_INDEX for a key match. */
u32 find_slot_index(u32 id) {
    u32 key = id + SLOT_KEY_BIAS;
    u32 index;

    for (index = 0; index <= SLOT_TABLE_LAST_INDEX; index++) {
        if (key == word_201DA80[index * SLOT_TABLE_STRIDE_HALFWORDS]) {
            return index;
        }
    }
    return 0;
}

Next navicust_findSlotIndexByKey_8135DF8(void) {
    R0 = find_slot_index(R0);
    RETURN_TO_CALLER();
}

/* ── battle_collectKeyItemCounts ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_battle_collectKeyItemCounts(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
u8 *battle_object_slot_address(u32 index);

/* battle_collectKeyItemCounts: 08135E18-08135E6C
 *
 * For each key item id in 0x91..0x14C that the player has (CheckKeyItem != 0),
 * subtract one for every slot in the 25-entry table that already holds that id,
 * and if anything is left and the matching battle object has its flag set,
 * append a 4-byte record {u16 id, u16 count} at the output cursor.
 *
 * Takes the output cursor and returns the advanced cursor. */

#define KEY_ITEM_FIRST_ID      0x91
#define KEY_ITEM_LAST_ID       0x14C
#define KEY_ENTRY_TABLE_LEN    0x19 /* number of slots in the entry table */
#define KEY_ID_BIAS            0x90 /* table ids and battle-object indices are key id - 0x90 */
#define KEY_BATTLE_OBJECT_SIZE 0x10 /* size of one slot of the battle-object array */

/* One line of the output list, layout as this function writes it. */

/* last_lookup_size receives the element size reported by the latest table lookup;
 * it keeps the incoming value if no lookup is made. */
KeyItemCountRecord *collect_key_item_counts(KeyItemCountRecord *out, u32 *last_lookup_size) {
    for (u32 key_id = KEY_ITEM_FIRST_ID; key_id <= KEY_ITEM_LAST_ID; key_id++) {
        u32 count = call_CheckKeyItem_battle_collectKeyItemCounts(key_id);
        if (count == 0) {
            continue;
        }

        /* Each table slot that already holds this key item is not counted. */
        for (u32 slot = 0; slot < KEY_ENTRY_TABLE_LEN; slot++) {
            Unk2004190Lookup lookup = toolkit_unk2004190_entry_ptr(slot);
            u16 *taken_id = (u16 *)lookup.entry_ptr;
            *last_lookup_size = lookup.entry_stride;
            if (*taken_id + KEY_ID_BIAS == key_id) {
                count--;
            }
        }
        if (count == 0) {
            continue;
        }

        /* Only record it if the matching battle object has its flag byte set. */
        Rec_collect_key_item_counts_battle_object *battle_object =
            (Rec_collect_key_item_counts_battle_object *)battle_object_slot_address(key_id - KEY_ID_BIAS);
        *last_lookup_size = KEY_BATTLE_OBJECT_SIZE;
        if (battle_object->unk_03 == 0) {
            continue;
        }

        out->Id = key_id;
        out->Count = count;
        out++;
    }
    return out;
}

/* battle_collectKeyItemCounts(r6 = output cursor) -> r6 = advanced cursor, r2 = last lookup's element size */
Next battle_collectKeyItemCounts(void) {
    u32 lookup_size = R2;
    R6 = (u32)(uintptr_t)collect_key_item_counts(G(KeyItemCountRecord, R6), &lookup_size);
    R2 = lookup_size;
    RETURN_TO_CALLER();
}

/* ── battle_collectKeyItemSurplus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
u8 *battle_object_slot_address(u32 index);

enum {
    SURPLUS_KEY_ITEM_COUNT = 4,  /* key items listed in off_8135EDC */
    CONSUMER_ENTRY_COUNT = 0x19, /* toolkit entries that can use up a copy */
    KEY_ITEM_ID_BASE = 0x90      /* key item ID of index 0 in the entries and slots */
};

/* 8-byte toolkit entry, layout as this function uses it */
typedef struct {
    u16 keyItemIndex;
    u8 pad_02[6];
} KeyItemConsumerEntry;

/* 0x10-byte slot looked up by key item index, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 unk_03;
    u8 pad_04[12];
} KeyItemSlot;

/* For each of four key-item IDs in a table, if CheckKeyItem reports the player owns
 * copies, scan the toolkit entries subtracting one per ID match, then (if copies
 * remain and the item's slot flag is set) append a (key_id, surplus) pair to the
 * caller's output list. Returns the address just past the last pair written. */
u32 collect_key_item_surplus(KeyItemSurplus *out_ptr) {
    for (s32 i = 0; i < SURPLUS_KEY_ITEM_COUNT; i++) {
        u32 key_id = off_8135EDC[i];

        /* number of owned copies (0 = skip this ID) */
        s32 surplus = call_CheckKeyItem(key_id);
        if (surplus == 0) {
            continue;
        }

        /* each toolkit entry holding this key item uses one copy */
        for (s32 e = 0; e < CONSUMER_ENTRY_COUNT; e++) {
            const KeyItemConsumerEntry *entry = (const KeyItemConsumerEntry *)toolkit_unk2004190_entry_ptr(e).entry_ptr;
            if (entry->keyItemIndex + KEY_ITEM_ID_BASE == key_id) {
                surplus--;
            }
        }
        if (surplus == 0) {
            continue;
        }

        /* the item is listed only if its slot flag is set */
        const KeyItemSlot *slot = (const KeyItemSlot *)battle_object_slot_address(key_id - KEY_ITEM_ID_BASE);
        if (slot->unk_03 == 0) {
            continue;
        }

        /* record the pair in the output list */
        out_ptr->keyItemId = key_id;
        out_ptr->surplusCount = surplus;
        out_ptr++;
    }
    return (uintptr_t)out_ptr;
}

/* battle_collectKeyItemSurplus(r6 = output list ptr, r10 = toolkit base) -> r6 */
Next battle_collectKeyItemSurplus(void) {
    R6 = collect_key_item_surplus(G(KeyItemSurplus, R6));
    RETURN_TO_CALLER();
}

/* ── navicust_getMoveDir ── */
/* Codes returned for a Navi Customizer cursor move. */
enum {
    MOVE_CODE_UNCHANGED = 0,      /* the cursor position did not change */
    MOVE_CODE_DECREASED = 4,      /* the position is below the previous one */
    MOVE_CODE_INCREASED = 8,      /* the position is above the previous one */
    MOVE_CODE_FLAG_OR_STEP = 0xC, /* the flag is set, or the position changed by ROW_STEP */
    ROW_STEP = 4                  /* position distance that gets its own code */
};

/* Direction code for the cursor's move from its previous position to its current one.
 * A nonzero flag argument decides the code without reading the object. */
u32 navicust_moveDirCode(u32 flagArg, SubMenu *obj_addr) {
    /* The shared interface passes the menu's address as a number, so it is converted here.
     * Removing this conversion requires a SubMenu pointer parameter in this function and its callers. */
    SubMenu *menu = obj_addr;
    u32 current, previous, distance;

    if (flagArg != 0) {
        return MOVE_CODE_FLAG_OR_STEP;
    }

    current = menu->CursorB;
    previous = menu->CursorBPrev;

    if (current >= previous) {
        distance = current - previous;
    } else {
        distance = previous - current;
    }

    if (distance == ROW_STEP) {
        return MOVE_CODE_FLAG_OR_STEP;
    }
    if (current == previous) {
        return MOVE_CODE_UNCHANGED;
    }
    if (current > previous) {
        return MOVE_CODE_INCREASED;
    }
    return MOVE_CODE_DECREASED;
}

/* navicust_getMoveDir(r1 = flag argument, r5 = object) -> r0 */
Next navicust_getMoveDir(void) {
    R0 = navicust_moveDirCode(R1, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_getCellProgramId ── */
u32 draw_navi_customizer_text(u32 text_id);

enum {
    /* List item value of the first Navicust program; each program spans four values. */
    FIRST_PROGRAM_ITEM = 0x90,
};

/* Takes the list entry at the selected position (the sum of the two halfwords in
 * the menu record), turns its item value into a program index and draws that
 * program's label text. Of the result, only the text drawer's return value and
 * the toolkit address are filled; the other fields are zero. */
call_sub_8135F34_result navicust_program_for_cell(Rec_navicust_program_for_cell_cell *cell) {
    u32 table_offset = (cell->unk_20 + cell->unk_24) << 2;
    u32 item = word_201DA80[table_offset / sizeof(*word_201DA80)];
    u32 program_id = (item - FIRST_PROGRAM_ITEM) >> 2;
    u32 text_result = draw_navi_customizer_text(program_id);
    return (call_sub_8135F34_result){text_result, 0, 0, A_eToolkit, 0, 0};
}

/* navicust_getCellProgramId: r5 = menu record */
Next navicust_getCellProgramId(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    navicust_program_for_cell(G(Rec_navicust_program_for_cell_cell, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_drawLabelText_8135F34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_sub_8135F34(u32 text_base, u32 entry_index, u32 work_buffer,
                                                          u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                          u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline u32 call_CopyBackgroundTiles_sub_8135F34(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr,
                                                       u32 width, u32 height) {
    return copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height).offset;
}

/* Renders the Navi Customizer text string `text_id` into the GFX buffer, then
 * copies its tile block onto the background map. Returns the value the tile copy
 * leaves behind for the caller. */
u32 draw_navi_customizer_text(u32 text_id) {
    enum {
        LABEL_TILES_VRAM = 0x600B800, /* VRAM destination of the rendered glyphs */
        LABEL_WIDTH_TILES = 10,
        LABEL_TEXT_LINES = 3,
        LABEL_HEIGHT_TILES = 6,
        LABEL_MAP_X = 0x12,
        LABEL_MAP_Y = 0xD,
        LABEL_BG_BLOCK = 3
    };

    call_renderTextGfx_8045F8C_sub_8135F34(A_eNaviCustomizerGfxBuffer, text_id, A_byte_201B200, LABEL_TILES_VRAM,
                                           LABEL_WIDTH_TILES, LABEL_TEXT_LINES, A_textFontGlyphTiles_86A5D60, 0);
    return call_CopyBackgroundTiles_sub_8135F34(LABEL_MAP_X, LABEL_MAP_Y, LABEL_BG_BLOCK, A_byte_813565C,
                                                LABEL_WIDTH_TILES, LABEL_HEIGHT_TILES);
}

/* navicust_drawLabelText_8135F34(r0 = text_id) -> r2 (r5 r8-r12 are left by the callees) */
Next navicust_drawLabelText_8135F34(void) {
    /* register form: the original pushes r4-r7 on entry and pops them back before
     * returning, but the callee wrappers leave their own values in these registers.
     * C has no way to restore a register the callee clobbered, so save the entry
     * values here and write them back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = draw_navi_customizer_text(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_callSub3005EBAFixedArgs_8135F5C ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

/* The tile rectangle of the navi customizer screen that this function fills. */
enum {
    BOARD_RECT_COLUMN = 18,
    BOARD_RECT_ROW = 13,
    BOARD_RECT_BACKGROUND = 3,
    BOARD_RECT_TILE = 0,
    BOARD_RECT_WIDTH = 10,
    BOARD_RECT_HEIGHT = 6
};

/* Fill the navi customizer's fixed rectangle on background 3 with tile 0.
 * Returns what the background fill returns. */
u32 fill_navi_customizer_rect(void) {
    return fill_background_rect(BOARD_RECT_COLUMN, BOARD_RECT_ROW, BOARD_RECT_BACKGROUND, BOARD_RECT_TILE,
                                BOARD_RECT_WIDTH, BOARD_RECT_HEIGHT);
}

/* navicust_callSub3005EBAFixedArgs_8135F5C: start the navi customizer graphics load. */
void start_navi_customizer_gfx_load(void) {
    fill_navi_customizer_rect();
}

/* Entry point: the original saves r4-r7 and restores them after the call. */
Next navicust_callSub3005EBAFixedArgs_8135F5C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = fill_navi_customizer_rect();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_runScript_803FD9C_on_eTextScript201D280 ── */
u32 run_script_from_top(u32 archive, u32 script_index);

/* Show a dialog script: run entry scriptIdx of the eTextScript201D280 archive from the top.
 * The two runner arguments are part of the interface the callers use; the script runner takes
 * only the archive and the script index. */
void run_eTextScript201D280(u32 scriptIdx) {
    run_script_from_top(A_eTextScript201D280, scriptIdx);
}

/* Adapter: script index in R0, the two runner arguments in R4 and R5. R4 is kept across the
 * script runner; its other results are left in place. */
Next chatbox_runScript_803FD9C_on_eTextScript201D280(void) {
    u32 saved = R4;
    run_eTextScript201D280(R0);
    R4 = saved;
    RETURN_TO_CALLER();
}

/* ── navicust_loadSelectedCellParams ── */
/* Cell parameter table: one row per cell type, with one 2-byte entry per cell state. */
enum { CELL_PARAM_STATES_PER_ROW = 4 };

/* Reads the selected cell's (type, state) pair from the entity, looks up the two-byte
 * parameter pair for that cell in the table, and stores both values in the entity's
 * result fields. */
void navicust_load_selected_cell_params(SubMenu *entity) {
    u32 cell_type = entity->FrameCounter; /* row index: cell type */
    u32 cell_state = entity->CursorA;     /* column index: cell state */
    u32 entry_index = cell_type * CELL_PARAM_STATES_PER_ROW + cell_state;

    entity->PieceXOrCount = byte_8135FC4[entry_index].unk_00; /* first parameter */
    entity->PieceY = byte_8135FC4[entry_index].unk_01;        /* second parameter */
}

/* navicust_loadSelectedCellParams(r5 = entity) -> (no registers) */
Next navicust_loadSelectedCellParams(void) {
    navicust_load_selected_cell_params(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_boardHandleInput_8135FDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void navicust_board_cursor_up(u32 sound_arg2, SubMenu *board);
/* generated wrapper: navicust_boardCursorUp calls its typed function navicust_board_cursor_up directly (C values, no guest registers) */
static inline SubMenu *call_navicust_boardCursorUp_sub_8135FDC(u32 sound_arg2, SubMenu *board) {
    navicust_board_cursor_up(sound_arg2, board);
    return board;
}

void exit_navicust_board_screen(BattleObject *menu);
/* generated wrapper: navicust_exitBoardScreen calls its typed function exit_navicust_board_screen directly (C values, no guest registers) */
static inline void call_navicust_exitBoardScreen(BattleObject *menu) {
    exit_navicust_board_screen(menu);
}

void set_state30_if_entry_active(SubMenu *obj);
/* generated wrapper: object_setState30IfAnyUnk2004190EntryActive calls its typed function set_state30_if_entry_active directly (C values, no guest registers) */
static inline void call_object_setState30IfAnyUnk2004190EntryActive_sub_8135FDC(SubMenu *obj) {
    set_state30_if_entry_active(obj);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8135FDC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void exit_navicust_screen(BattleObject *menu);

void play_item_sound(SubMenu *obj);
/* generated wrapper: navicust_checkCellAndSpawnRecords_8136100 calls its typed function play_item_sound directly (C values, no guest registers) */
static inline void call_sub_8136100(SubMenu *obj) {
    play_item_sound(obj);
}

u8 read_item_flag_byte(u32 flag_index, u32 slot);
typedef struct {
    u32 result;
    bool z;
} call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC;
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC call_battle_checkItemFlagFor_813B9B4_sub_8135FDC(
    u32 flag_index, u32 slot) {
    u8 result = read_item_flag_byte(flag_index, slot);
    return (call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC){result, result == 0};
}

u32 fill_navi_customizer_rect(void);

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);

u32 draw_navi_customizer_text(u32 text_id);

enum {
    NAVICUST_BUTTON_A_navicust_boardHandleInput_8135FDC = 0x01,
    NAVICUST_BUTTON_B = 0x02,
    NAVICUST_BUTTON_SELECT = 0x04,
    NAVICUST_BUTTON_START = 0x08,
    NAVICUST_DPAD_RIGHT = 0x10,
    NAVICUST_DPAD_LEFT = 0x20,
    NAVICUST_DPAD_UP = 0x40,
    NAVICUST_DPAD_DOWN = 0x80,
    NAVICUST_DPAD_VERTICAL = NAVICUST_DPAD_UP | NAVICUST_DPAD_DOWN,
    NAVICUST_DPAD_HORIZONTAL = NAVICUST_DPAD_LEFT | NAVICUST_DPAD_RIGHT
};

/* Navicust board screen: handle joypad input for the cursor/menu.
 * Returns the board pointer. */
SubMenu *navicust_board_handle_input_sub_8135FDC(u32 sound_param, SubMenu *board) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 pressed = joypad->Pressed;
    const Rec_byte_81360AC *limits = &byte_81360AC[board->FrameCounter]; /* {max column, max row} for this board */

    if (pressed & NAVICUST_BUTTON_START) {
        board = call_navicust_boardCursorUp_sub_8135FDC(sound_param, board);
        call_navicust_exitBoardScreen((BattleObject *)board);
        return board;
    }
    if (pressed & NAVICUST_BUTTON_SELECT) {
        call_object_setState30IfAnyUnk2004190EntryActive_sub_8135FDC(board);
        return board;
    }
    if (pressed & NAVICUST_BUTTON_B) {
        call_PlaySoundEffect_sub_8135FDC(SOUND_EXIT_SUBMENU, sound_param);
        exit_navicust_screen((BattleObject *)board);
        return board;
    }
    if (pressed & NAVICUST_BUTTON_A_navicust_boardHandleInput_8135FDC) {
        call_sub_8136100(board);
        return board;
    }

    /* Repeating directional input */
    joypad = eToolkit.JoypadPtr;
    u32 held = joypad->LowSensitivityHeld;

    if (held & NAVICUST_DPAD_VERTICAL) { /* up / down: move row */
        s32 max = limits->unk_01;
        s32 step = (held & NAVICUST_DPAD_UP) ? -1 : 1;
        s32 row = board->PieceY + step;
        if (row < 0 || row >= max) {
            row = board->ListTop; /* wrap */
        }
        board->PieceY = row;
    }

    if (held & NAVICUST_DPAD_HORIZONTAL) { /* left / right: move column */
        s32 max = limits->unk_00;
        s32 step = (held & NAVICUST_DPAD_LEFT) ? -1 : 1;
        s32 col = board->PieceXOrCount + step;
        if (col >= 0 && col >= max) { /* ran off the right edge: leave */
            exit_navicust_screen((BattleObject *)board);
            return board;
        }
        if (col < 0) {
            col = board->ListRow; /* wrap */
        }
        board->PieceXOrCount = col;
    }

    /* Update the label text for the selected cell */
    {
        u32 column = board->PieceXOrCount;
        u32 row = board->PieceY;
        call_battle_checkItemFlagFor_813B9B4_result_sub_8135FDC chk =
            call_battle_checkItemFlagFor_813B9B4_sub_8135FDC(column, row);
        if (chk.z) {
            sound_param = fill_navi_customizer_rect();
        } else {
            const u16 *entry = (const u16 *)toolkit_unk2004190_entry_ptr(chk.result - 1).entry_ptr;
            u32 label = *entry >> 2;
            sound_param = draw_navi_customizer_text(label);
        }
    }

    /* Cursor moved: play the move sound */
    if (board->PieceXOrCount != board->ListRow || board->PieceY != board->ListTop) {
        call_PlaySoundEffect_sub_8135FDC(SOUND_MENU_CUR_MOVE, sound_param);
    }
    return board;
}

/* navicust_boardHandleInput_8135FDC(r2, r5 = board) -> r5
 * The original pushes/pops r4-r7, so the callee-clobbered r4/r6/r7 are restored here. */
Next navicust_boardHandleInput_8135FDC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = (u32)(uintptr_t)navicust_board_handle_input_sub_8135FDC(R2, G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_exitScreen ── */
void update_slot_cap(SubMenu *obj);
void set_pose_from_table(BattleObject *obj);
call_sub_8135F34_result navicust_program_for_cell(Rec_navicust_program_for_cell_cell *cell);
call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
u32 draw_board_tilemap(u32 arg);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    NAVICUST_STATE_EXITING = 0x0C /* menu state set when the screen is left */
};

/* Leave the navicust screen: mark the menu state as exiting, reset the
 * object pose and cell program, redraw the sprites and board, then play
 * the exit sound. */
void exit_navicust_screen(BattleObject *menu) {
    menu->SpriteOffset = NAVICUST_STATE_EXITING;
    update_slot_cap((SubMenu *)menu);
    set_pose_from_table(menu);
    navicust_program_for_cell((Rec_navicust_program_for_cell_cell *)menu);

    upload_beast_sprites(0);
    u32 tilemap = draw_board_tilemap(0);
    play_sound_effect(SOUND_EXIT_SUBMENU, tilemap);
}

/* navicust_exitScreen(r5 = menu) */
Next navicust_exitScreen(void) {
    exit_navicust_screen(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_exitBoardScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_pose_from_table(BattleObject *obj_addr);
/* generated wrapper: navicust_setObjPoseFromTable_81362F8 calls its typed function set_pose_from_table directly (C values, no guest registers) */
static inline void call_navicust_setObjPoseFromTable_81362F8(BattleObject *obj_addr) {
    set_pose_from_table(obj_addr);
}

call_sub_8135F34_result navicust_program_for_cell(Rec_navicust_program_for_cell_cell *cell);

call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
/* generated wrapper: battle_beastOut_uploadSprites_813660C calls its typed function upload_beast_sprites directly (C values, no guest registers) */
static inline void call_battle_beastOut_uploadSprites_813660C(u32 select) {
    upload_beast_sprites(select);
}

u32 draw_board_tilemap(u32 arg);
/* generated wrapper: navicust_drawBoardTilemap calls its typed function draw_board_tilemap directly (C values, no guest registers) */
static inline u32 call_navicust_drawBoardTilemap_navicust_exitBoardScreen(u32 arg) {
    return draw_board_tilemap(arg);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_navicust_exitBoardScreen(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { NAVICUST_STATE_EXIT_BOARD = 0xC };

/* Leave the NaviCust board screen: switch the menu to its exit state,
 * restore the object pose and board graphics, and play the exit sound. */
void exit_navicust_board_screen(BattleObject *menu) {
    ((SubMenu *)menu)->JumpOffset02 = NAVICUST_STATE_EXIT_BOARD;

    call_navicust_setObjPoseFromTable_81362F8(menu);
    navicust_program_for_cell((Rec_navicust_program_for_cell_cell *)menu);
    call_battle_beastOut_uploadSprites_813660C(0);

    /* The sound's second parameter is whatever the tilemap draw returned. */
    u32 tilemap = call_navicust_drawBoardTilemap_navicust_exitBoardScreen(0);
    call_PlaySoundEffect_navicust_exitBoardScreen(SOUND_EXIT_SUBMENU, tilemap);
}

/* navicust_exitBoardScreen(r5 = NaviCust menu struct) */
Next navicust_exitBoardScreen(void) {
    u32 menu = R5;
    exit_navicust_board_screen(G(BattleObject, menu));
    R5 = menu;
    RETURN_TO_CALLER();
}

/* ── navicust_checkCellAndSpawnRecords_8136100 ── */
u8 read_item_flag_byte(u32 flag_index, u32 slot);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SFX_NO_ITEM_CHECK = 0x69,       /* the item flag is clear */
    SFX_ITEM_SPAWNED = 0x81,        /* the records were spawned */
    MENU_STATE_ITEM_SPAWNED = 0x1C, /* menu state entered after spawning */
    ITEM_FLAG_ROW_LENGTH_navicust_checkCellAndSpawnRecords_8136100 =
        7 /* item flags per slot row, as used by the flag lookup */
};

/* Confirm step: checks the item flag selected by the menu. If it is clear,
 * plays the refusal sound. Otherwise resets the page scroll, advances the menu
 * state, spawns the E-struct records and plays the spawn sound. */
void play_item_sound(SubMenu *obj) {
    EmotionWalkResult spawn;

    if (read_item_flag_byte(obj->PieceXOrCount, obj->PieceY) == 0) {
        play_sound_effect(SFX_NO_ITEM_CHECK, ITEM_FLAG_ROW_LENGTH_navicust_checkCellAndSpawnRecords_8136100);
        return;
    }

    obj->PageScroll = 0;
    obj->PageScrollPrev = 0;
    obj->JumpOffset02 = MENU_STATE_ITEM_SPAWNED;

    /* the walk replaces both starting values from the table entries */
    spawn = walk_emotion_records(byte_8135654, ITEM_FLAG_ROW_LENGTH_navicust_checkCellAndSpawnRecords_8136100, 0);
    play_sound_effect(SFX_ITEM_SPAWNED, spawn.value);
}

/* navicust_checkCellAndSpawnRecords_8136100(r5 = menu block) -> nothing */
Next navicust_checkCellAndSpawnRecords_8136100(void) {
    play_item_sound(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_handlePlacementCursorInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void do_confirm_part_placement(BattleObject *navicust_state);
/* generated wrapper: navicust_confirmPartPlacement calls its typed function do_confirm_part_placement directly (C values, no guest registers) */
static inline void call_navicust_confirmPartPlacement(u32 unused_r2, u32 navicust_state) {
    do_confirm_part_placement(G(BattleObject, navicust_state));
}

void navicust_placement_cancel(u32 r2, SubMenu *r5);
/* generated wrapper: navicust_handlePlacementCancelInput calls its typed function navicust_placement_cancel directly (C values, no guest registers) */
static inline void call_navicust_handlePlacementCancelInput(u32 r2, SubMenu *r5) {
    navicust_placement_cancel(r2, r5);
}

u32 navicust_get_placement_cursor_step(void);
/* generated wrapper: navicust_getPlacementCursorStep calls its typed function navicust_get_placement_cursor_step directly (C values, no guest registers) */
static inline u32 call_navicust_getPlacementCursorStep(void) {
    return navicust_get_placement_cursor_step();
}

void store_work_byte(u32 value);
/* generated wrapper: storeWorkByte_813B920 calls its typed function store_work_byte directly (C values, no guest registers) */
static inline void call_storeWorkByte_813B920(u32 value) {
    store_work_byte(value);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_navicust_handlePlacementCursorInput(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 has_key_item_for_object(SubMenu *submenu);
u32 clamp_placement_cursor(SubMenu *cursor);
GridBounds get_code_grid_bounds(u32 position, SubMenu *object);
PlacementBounds grid_margin_position(SubMenu *menu, u32 grid_last_index);

enum {
    PLACEMENT_BUTTON_A = 0x1,
    PLACEMENT_BUTTON_B = 0x2,
    PLACEMENT_DPAD_RIGHT = 0x10,
    PLACEMENT_DPAD_LEFT = 0x20,
    PLACEMENT_DPAD_UP = 0x40,
    PLACEMENT_DPAD_DOWN = 0x80,
    PLACEMENT_BUTTON_R = 0x100,
    PLACEMENT_BUTTON_L = 0x200,
    PLACEMENT_DPAD_VERTICAL = PLACEMENT_DPAD_UP | PLACEMENT_DPAD_DOWN,
    PLACEMENT_DPAD_HORIZONTAL = PLACEMENT_DPAD_LEFT | PLACEMENT_DPAD_RIGHT,
    PLACEMENT_SHOULDER_BUTTONS = PLACEMENT_BUTTON_L | PLACEMENT_BUTTON_R,
    CURSOR_STEP_MASK = 3 /* four cursor rotation steps, 0..3 */
};

/* Move a cursor coordinate by dir inside [lo, hi). A move out of range wraps back to
 * the reset position. Returns the stored position. */
static s32 scroll_menu_cursor(u16 *position, const u16 *reset_position, s32 dir, s32 lo, s32 hi) {
    s32 pos = *position + dir;

    if (pos < lo || pos >= hi) {
        pos = *reset_position;
    }
    *position = pos;
    return pos;
}

/* Placement-mode cursor input. forwarded_arg is passed unchanged to the confirm and cancel
 * helpers. Cursor moves play the menu cursor sound. */
void handle_placement_cursor_input(u32 forwarded_arg, SubMenu *cursor) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 buttons = joypad->Pressed;
    const Rec_byte_8136210 *table;
    bool has_key;

    /* A confirms the placement, B cancels it. */
    if (buttons & PLACEMENT_BUTTON_A) {
        call_navicust_confirmPartPlacement(forwarded_arg, (uintptr_t)cursor);
        return;
    }
    if (buttons & PLACEMENT_BUTTON_B) {
        call_navicust_handlePlacementCancelInput(forwarded_arg, cursor);
        return;
    }

    /* Each cursor kind has a pair of list limits in byte_8136210. */
    table = &byte_8136210[cursor->FrameCounter];
    has_key = has_key_item_for_object(cursor) != 0;

    /* With the key item, L/R steps through the four cursor slots. */
    if (has_key && (buttons & PLACEMENT_SHOULDER_BUTTONS)) {
        s32 dir = (buttons & PLACEMENT_BUTTON_L) ? -1 : 1;
        u32 slot = (call_navicust_getPlacementCursorStep() + dir) & CURSOR_STEP_MASK;
        u32 clamp_result;

        call_storeWorkByte_813B920(slot);
        cursor->PaletteStep = slot;
        clamp_result = clamp_placement_cursor(cursor);
        call_PlaySoundEffect_navicust_handlePlacementCursorInput(SOUND_MENU_CUR_MOVE, clamp_result);
        return;
    }

    /* D-pad: move within the list limits, reading the joypad state again. */
    {
        u32 directions = eToolkit.JoypadPtr->LowSensitivityHeld;

        if (directions & PLACEMENT_DPAD_VERTICAL) {
            GridBounds limits = get_code_grid_bounds(table->unk_01, cursor);
            s32 dir;
            s32 pos;

            if (limits.first == limits.second) {
                return;
            }
            dir = (directions & PLACEMENT_DPAD_UP) ? -1 : 1;
            pos = scroll_menu_cursor(&cursor->PieceY, &cursor->ListTop, dir, limits.first, limits.second);
            if (pos != cursor->ListTop) {
                call_PlaySoundEffect_navicust_handlePlacementCursorInput(SOUND_MENU_CUR_MOVE, pos);
            }
            return;
        }

        if (directions & PLACEMENT_DPAD_HORIZONTAL) {
            PlacementBounds limits = grid_margin_position(cursor, table->unk_00);
            s32 dir;
            s32 pos;

            if (limits.min_position == limits.max_position) {
                return;
            }
            dir = (directions & PLACEMENT_DPAD_LEFT) ? -1 : 1;
            pos = scroll_menu_cursor(&cursor->PieceXOrCount, &cursor->ListRow, dir, limits.min_position,
                                     limits.max_position);
            if (pos != cursor->ListRow) {
                call_PlaySoundEffect_navicust_handlePlacementCursorInput(SOUND_MENU_CUR_MOVE, pos);
            }
            return;
        }
    }
}

/* navicust_handlePlacementCursorInput: r2 r5 r10 -> r5 r8 r9 r10 r11 r12 (callees
 * leave r8-r12 as they do; r5 is restored by the original's pop). */
Next navicust_handlePlacementCursorInput(void) {
    u32 kept_r6 = R6;
    handle_placement_cursor_input(R2, G(SubMenu, R5));
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── navicust_handleBoardConfirm ── */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry_navicust_handleBoardConfirm(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

u32 board_jack_key_item_held(u32 position);
void reset_entity_records(void);
call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
u32 draw_board_tilemap(u32 arg);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void setup_beast_out_object(SubMenu *obj);
void copy_state_to_work_buffer(void);

enum { MENU_STATE_OPEN_BOARD = 0x10, MENU_STATE_BEAST_OUT = 0x2C, BOARD_CODE_BEAST_OUT = 0x14C };

/* Handle confirming the selected entry: reject it, open its board,
 * or start the Beast Out sequence. */
void handle_board_confirm(SubMenu *menu) {
    u32 index = menu->CursorB;
    index += menu->CursorA;
    u16 *entry = call_beastsp_getCodeEntry_navicust_handleBoardConfirm(index);
    u32 code = entry[0];

    /* The key check and record reset expose no sound parameter
     * through their typed interfaces. */
    if (!board_jack_key_item_held(code)) {
        /* The required key item is missing. */
        reset_entity_records();
        play_sound_effect(SOUND_CANT_JACK_IN, 0);
    } else if (code == BOARD_CODE_BEAST_OUT) {
        play_sound_effect(SOUND_SELECT_82, 0);
        menu->JumpOffset02 = MENU_STATE_BEAST_OUT;
        setup_beast_out_object(menu);
        copy_state_to_work_buffer();
    } else if (entry[1] == 0) {
        /* The entry has nothing to open. */
        play_sound_effect(SOUND_CANT_JACK_IN, 0);
    } else {
        menu->JumpOffset02 = MENU_STATE_OPEN_BOARD;
        upload_beast_sprites(1);
        u32 sound_param = draw_board_tilemap(1);
        play_sound_effect(SOUND_MENU_SELECT, sound_param);
    }
}

Next navicust_handleBoardConfirm(void) {
    handle_board_confirm(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_boardInputCancelExit ── */
void run_eTextScript201D280(u32 scriptIdx);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CLEAR_TEXT_BOX_SCRIPT = 0,      /* text script that clears the text box */
    SCREEN_STATE_CANCEL_EXIT = 0x34 /* board screen state entered on cancel */
};

/* Second half of the board's cancel action, after the text box was cleared: plays the
 * unselect sound and moves the Navi Customizer screen to its cancel/exit state.
 * The sound parameter is whatever the text script run left behind. */
static void navicust_board_input_cancel_exit(u32 sound_param, SubMenu *menu) {
    play_sound_effect(SOUND_UNSELECT_7B, sound_param);
    menu->JumpOffset02 = SCREEN_STATE_CANCEL_EXIT;
}

/* navicust_boardInputCancelExit (0813627C): r4, r5 in; r5 out. */
Next navicust_boardInputCancelExit(void) {
    u32 runner_arg = R4;
    /* The text script runs here because the sound parameter and the menu pointer
     * are both taken as that run leaves them. */
    run_eTextScript201D280(CLEAR_TEXT_BOX_SCRIPT);
    R4 = runner_arg;
    navicust_board_input_cancel_exit(R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── beastsp_getCodeEntry ── */
/* Address of the code entry for index: word_201DA80 + index * 4.
 * Index is a word index, so it is scaled by 4 before the base is added. */
u32 beastsp_code_entry_address(u32 index) {
    return (index << 2) + A_word_201DA80;
}

/* beastsp_getCodeEntry(r0 = index) -> r0 = address of the entry */
Next beastsp_getCodeEntry(void) {
    R0 = beastsp_code_entry_address(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_hasBoardJackInKeyItem ── */
u8 *battle_object_slot_address(u32 index);
sub_803D138_out do_key_item_sequence(u32 alliance, u32 search_arg);

enum {
    BOARD_SLOT_POSITION_BASE = 0x90, /* position of the board cell that maps to slot 0 */
    KEY_ITEM_ID_SHIFT = 2            /* the key-item id is the position rounded down to a multiple of 4 */
};

/* Run the key-item check for the battle-object slot of a board position. */
static sub_803D138_out check_board_jack_key_item(u32 position) {
    /* The slot lookup returns the slot's address as a number, so this conversion
     * has to stay until the lookup returns a typed pointer. */
    const Rec_board_jack_key_item_held_object *slot =
        (const Rec_board_jack_key_item_held_object *)battle_object_slot_address(position - BOARD_SLOT_POSITION_BASE);
    u32 key_item = position >> KEY_ITEM_ID_SHIFT << KEY_ITEM_ID_SHIFT;

    return do_key_item_sequence(key_item, slot->unk_03);
}

/* Key-item check for the board cell at this position: nonzero when the key item is held. */
u32 board_jack_key_item_held(u32 position) {
    return check_board_jack_key_item(position).owned_flag;
}

/* navicust_hasBoardJackInKeyItem(r0 = position) -> r0; Z set when the key item is not held */
Next navicust_hasBoardJackInKeyItem(void) {
    sub_803D138_out check = check_board_jack_key_item(R0);
    R0 = check.owned_flag;
    R2 = check.aux_2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_setClampedTableValue_81362B8 ── */
enum {
    CAP_ROW_SIZE = 8,  /* bytes per row of the cap table */
    MAX_SLOT_VALUE = 3 /* table entries above this are limited to it */
};

/* Look up the value for the submenu's current table row and column, limit it
 * to 3, and store it in the cursor slot. If it is not below the entry count,
 * store the entry count minus 1 instead. */
void update_slot_cap(SubMenu *obj) {
    SubMenu *menu = obj;
    u32 column = menu->PieceY;
    s32 entry_count = menu->EntryCount;
    s32 value = byte_81362E0[menu->FrameCounter * CAP_ROW_SIZE + column];

    if (value > MAX_SLOT_VALUE) {
        value = MAX_SLOT_VALUE;
    }
    if (value < entry_count) {
        menu->CursorA = value;
    } else {
        menu->CursorA = entry_count - 1;
    }
}

/* navicust_setClampedTableValue_81362B8(r5 = submenu) */
Next navicust_setClampedTableValue_81362B8(void) {
    update_slot_cap(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_setObjPoseFromTable_81362F8 ── */
enum { POSE_ENTRY_BYTES = 2 };

static u32 pose_table_byte(u32 table_offset) {
    return byte_8136310[table_offset];
}

/* Select the object's pose using its contact state. */
void set_pose_from_table(BattleObject *obj) {
    u32 entry_offset = obj->ContactState * POSE_ENTRY_BYTES;

    obj->NameID = pose_table_byte(entry_offset);
    obj->Damage = pose_table_byte(entry_offset + 1);
}

Next navicust_setObjPoseFromTable_81362F8(void) {
    set_pose_from_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_getPlacementGridOffset_8136318 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry_sub_8136318(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

AiGridMargins get_grid_margins(u32 selector);
typedef struct {
    u32 left;
    u32 right;
} call_ai_getGridMargins_result;
/* generated wrapper: ai_getGridMargins calls its typed function get_grid_margins directly (C values, no guest registers) */
static inline call_ai_getGridMargins_result call_ai_getGridMargins(u32 selector) {
    AiGridMargins result = get_grid_margins(selector);
    return (call_ai_getGridMargins_result){result.left, result.right};
}

enum {
    CODE_ENTRY_MARGIN_BASE = 0x90, /* code entry value that maps to grid margin selector 0 */
    PART_GRID_CENTER = 3,          /* middle row/column of a part's 7x7 mask */
    PART_GRID_LAST_INDEX = 6       /* last row/column of a part's 7x7 mask */
};

/* Lowest and highest placement positions of a Navi Customizer part. */

/* Looks up the current part's code entry and uses the empty margins of its mask
 * to work out how far the part can be moved on a grid ending at grid_last_index. */
PlacementBounds grid_margin_position(SubMenu *menu, u32 grid_last_index) {
    u32 code_index = menu->TileIndexHigh + menu->TileIndexLow;
    u16 *code_entry = call_beastsp_getCodeEntry_sub_8136318(code_index);
    call_ai_getGridMargins_result margins = call_ai_getGridMargins(*code_entry - CODE_ENTRY_MARGIN_BASE);

    u32 extra_cells = grid_last_index - PART_GRID_LAST_INDEX;

    PlacementBounds bounds;
    bounds.min_position = PART_GRID_CENTER - margins.left;
    bounds.max_position = margins.right + PART_GRID_CENTER + extra_cells;
    return bounds;
}

/* navicust_getPlacementGridOffset_8136318(r0 = grid last index, r5 = submenu) -> r0 = min, r1 = max position */
Next navicust_getPlacementGridOffset_8136318(void) {
    PlacementBounds bounds = grid_margin_position(G(SubMenu, R5), R0);
    R0 = bounds.min_position;
    R1 = bounds.max_position;
    RETURN_TO_CALLER();
}

/* ── navicust_getGridMarginBounds_813633C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry_sub_813633C(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

AiGridMargins get_grid_margins(u32 selector);
typedef struct {
    u32 top;
    u32 bottom;
} call_ai_getGridMargins_result_sub_813633C;
/* generated wrapper: ai_getGridMargins calls its typed function get_grid_margins directly (C values, no guest registers) */
static inline call_ai_getGridMargins_result_sub_813633C call_ai_getGridMargins_sub_813633C(u32 selector) {
    AiGridMargins result = get_grid_margins(selector);
    return (call_ai_getGridMargins_result_sub_813633C){result.top, result.bottom};
}

/* Bounds computed from the grid margins of the current Beast SP code entry. */

enum {
    FIRST_PART_ENTRY_ID = 0x90, /* entry id that maps to grid margin selector 0 */
    GRID_CENTER = 3,            /* middle column/row of the 7x7 grid */
    GRID_LAST_INDEX = 6         /* last column/row of the 7x7 grid */
};

/* Look up the code entry selected by the object's two halfword indices,
 * fetch the grid margins for it, and turn them into a pair of bounds around `position`. */
GridBounds get_code_grid_bounds(u32 position, SubMenu *object) {
    u32 code_index = object->TileIndexHigh + object->TileIndexLow;
    u16 *code_entry = call_beastsp_getCodeEntry_sub_813633C(code_index);

    /* the entry's first halfword, rebased, selects the margins */
    call_ai_getGridMargins_result_sub_813633C margins =
        call_ai_getGridMargins_sub_813633C(*code_entry - FIRST_PART_ENTRY_ID);

    GridBounds bounds;
    bounds.first = GRID_CENTER - margins.top;
    bounds.second = margins.bottom + GRID_CENTER + (position - GRID_LAST_INDEX);
    return bounds;
}

/* navicust_getGridMarginBounds_813633C(r0 = position, r5 = object) -> r0, r1 = bounds */
Next navicust_getGridMarginBounds_813633C(void) {
    GridBounds bounds = get_code_grid_bounds(R0, G(SubMenu, R5));
    R0 = bounds.first;
    R1 = bounds.second;
    RETURN_TO_CALLER();
}

/* ── battleObject_hasKeyItem ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780(u32 index) {
    return battle_object_slot_address(index);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_battleObject_hasKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

enum {
    CODE_ID_OF_FIRST_OBJECT_SLOT = 0x90, /* code entry ID that maps to descriptor slot 0 */
    FIRST_OBJECT_KEY_ITEM_ID = 0x4F      /* added to a descriptor's key item number */
};

/* 0x10-byte battle object descriptor slot, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 keyItemNumber;
    u8 pad_04[12];
} BattleObjectDescriptor;

/* Key-item check for the object linked to a secret code (bn6f: battleObject_hasKeyItem, 08136364).
 * The code index is the sum of the two tile index halfwords. That index resolves through
 * beastsp_getCodeEntry to a code entry, whose 16-bit ID selects a battle object descriptor,
 * and the descriptor names the key item to test. Returns CheckKeyItem's result (nonzero when
 * the key item is held). */
u32 has_key_item_for_object(SubMenu *submenu) {
    u32 codeIndex = submenu->TileIndexHigh + submenu->TileIndexLow;
    u16 *codeEntry = call_beastsp_getCodeEntry(codeIndex);
    u32 slotIndex = *codeEntry - CODE_ID_OF_FIRST_OBJECT_SLOT;
    BattleObjectDescriptor *descriptor = (BattleObjectDescriptor *)call_battleObject_getByIndex_813B780(slotIndex);
    u32 keyItemId = descriptor->keyItemNumber + FIRST_OBJECT_KEY_ITEM_ID;
    return call_CheckKeyItem_battleObject_hasKeyItem(keyItemId);
}

/* battleObject_hasKeyItem(r5 = battle object) -> r0; nz from r0 */
Next battleObject_hasKeyItem(void) {
    R0 = has_key_item_for_object(G(SubMenu, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_clampPlacementCursorToGrid_8136384 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry_navicust_clampPlacementCursorToGrid_8136384(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

AiGridMargins get_grid_margins(u32 selector);
typedef struct {
    u32 left;
    u32 right;
    u32 top;
    u32 bottom;
} call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384;
/* generated wrapper: ai_getGridMargins calls its typed function get_grid_margins directly (C values, no guest registers) */
static inline call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384
call_ai_getGridMargins_navicust_clampPlacementCursorToGrid_8136384(u32 selector) {
    AiGridMargins result = get_grid_margins(selector);
    return (call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384){result.left, result.right,
                                                                                       result.top, result.bottom};
}

enum {
    GRID_CENTER_CELL = 3,      /* middle row/column of the 7x7 part shape grid */
    SINGLE_CELL_MARGIN = 3,    /* empty margin on each side when a shape only fills the middle line */
    GRID_MARGIN_ID_BASE = 0x90 /* subtracted from a code entry to get the grid margin selector */
};

/* Clamp one cursor coordinate into its allowed range, which depends on the
 * shape's empty margins on that axis and the number of board cells along it.
 * The low bound is applied first, then the high bound. */
static u32 clamp_cursor_coord(u32 pos, u32 lowMargin, u32 highMargin, u32 cellCount) {
    s32 low = GRID_CENTER_CELL - lowMargin;
    s32 high = (cellCount - 1) - (GRID_CENTER_CELL - highMargin);
    s32 value = pos;
    if (value < low) {
        value = low;
    }
    if (value > high) {
        value = high;
    }
    return value;
}

/* Keep the held part's placement cursor inside the board for its shape.
 * Returns the distance from the grid center to the adjusted top margin, which
 * the original leaves behind for its caller. */
u32 clamp_placement_cursor(SubMenu *cursor) {
    /* Look up the grid margins for this placement's code entry. */
    u32 codeIndex = cursor->TileIndexHigh + cursor->TileIndexLow;
    u16 *codeEntry = call_beastsp_getCodeEntry_navicust_clampPlacementCursorToGrid_8136384(codeIndex);
    call_ai_getGridMargins_result_navicust_clampPlacementCursorToGrid_8136384 margins =
        call_ai_getGridMargins_navicust_clampPlacementCursorToGrid_8136384(*codeEntry - GRID_MARGIN_ID_BASE);

    u32 leftMargin = margins.left, rightMargin = margins.right;
    u32 topMargin = margins.top, bottomMargin = margins.bottom;

    /* A shape that only fills the middle line gets both margins pulled in by one cell. */
    if (leftMargin == SINGLE_CELL_MARGIN && rightMargin == SINGLE_CELL_MARGIN) {
        leftMargin--;
        rightMargin--;
    }
    if (topMargin == SINGLE_CELL_MARGIN && bottomMargin == SINGLE_CELL_MARGIN) {
        topMargin--;
        bottomMargin--;
    }

    /* Board size entry: byte 0 = cells along x, byte 1 = cells along y. */
    const Rec_byte_8136404 *boardSize = &byte_8136404[cursor->FrameCounter];

    /* Vertical axis first */
    cursor->PieceY = clamp_cursor_coord(cursor->PieceY, topMargin, bottomMargin, boardSize->unk_01);

    /* Then horizontal axis */
    cursor->PieceXOrCount = clamp_cursor_coord(cursor->PieceXOrCount, leftMargin, rightMargin, boardSize->unk_00);

    return GRID_CENTER_CELL - topMargin;
}

/* navicust_clampPlacementCursorToGrid_8136384: r5 = cursor; r2 = grid center - adjusted top margin */
Next navicust_clampPlacementCursorToGrid_8136384(void) {
    R2 = clamp_placement_cursor(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_handlePlacementCancelInput ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void store_work_byte(u32 value);
call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
u32 draw_board_tilemap(u32 arg);
void set_pose_from_table(BattleObject *obj_addr);

/* Values of the Navi Customizer menu's state offset set by the cancel button. */
enum { STATE_LEAVE_PLACEMENT = 0x0C, STATE_PUT_BACK_PIECE = 0x18 };

/* B button on the Navi Customizer placement screen.
 * With a part held (flag set), restore its staged position and put it back.
 * Otherwise leave placement mode, clear the pending values and redraw the board. */
void navicust_placement_cancel(u32 sound_param, SubMenu *submenu) {
    if (submenu->TextParam != 0) {
        u16 staged_x = submenu->StagedX;
        u16 staged_y = submenu->StagedY;

        submenu->PieceXOrCount = staged_x;
        submenu->PieceY = staged_y;
        submenu->JumpOffset02 = STATE_PUT_BACK_PIECE;
        play_sound_effect(SOUND_MENU_SELECT, sound_param);
        return;
    }

    submenu->JumpOffset02 = STATE_LEAVE_PLACEMENT;
    submenu->PaletteStep = 0;
    submenu->PetSlot = 0;
    store_work_byte(0);
    upload_beast_sprites(0);

    /* The exit sound takes its parameter from what the board redraw returns. */
    u32 exit_sound_param = draw_board_tilemap(0);
    set_pose_from_table((BattleObject *)submenu);
    play_sound_effect(SOUND_EXIT_SUBMENU, exit_sound_param);
}

/* Thin adapter: r10 is preserved and r0-r3 are clobbered, so only the
 * typed function needs to run here. */
Next navicust_handlePlacementCancelInput(void) {
    navicust_placement_cancel(R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_confirmPartPlacement ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PartCheck check_part_placement(Rec_check_part_placement_piece *piece, u32 previous_detail);
void install_selected_part(u32 part, SubMenu *record);
void store_work_byte(u32 value);
void set_pose_from_table(BattleObject *obj_addr);
call_sub_8135F34_result navicust_program_for_cell(Rec_navicust_program_for_cell_cell *cell);
void track_object_in_list(SubMenu *object);
call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
u32 draw_board_tilemap(u32 arg);

enum { SUBMENU_STEP_AFTER_PLACEMENT = 4 };

/* The placement validator's answer: a zero verdict accepts the part; the detail goes with a rejection. */
typedef struct {
    u32 verdict;
    u32 detail;
} PlacementVerdict;

typedef union {
    PartPlacementResult_navicust_validatePartPlacement raw;
    PlacementVerdict named;
} PlacementVerdictView;

_Static_assert(sizeof(PlacementVerdict) == sizeof(PartPlacementResult_navicust_validatePartPlacement),
               "placement verdict view must cover the validator result");

/* Confirm a part-placement selection on the NavICust board.
 *
 * A part that cannot be placed only gets the "can't jack in" beep. Otherwise the
 * part is remembered and installed, then either:
 *   - the submenu-state byte is 0: enter the submenu (set its step, clear the
 *     counters, run the open chain), or
 *   - it is not 0: go back to the parent menu (clear it, repaint, clear the
 *     counters).
 * Both accept paths finish with SOUND_MENU_SELECT.
 */
static void confirm_part_placement(BattleObject *navicust_state, u32 previous_detail) {
    PartCheck check = check_part_placement((Rec_check_part_placement_piece *)navicust_state, previous_detail);
    PlacementVerdictView placement = {.raw = check.validation};

    if (placement.named.verdict != 0) {
        /* Invalid slot: rejection beep only. */
        play_sound_effect(SOUND_CANT_JACK_IN, placement.named.detail);
        return;
    }

    /* Valid slot: remember the part and install it. */
    SubMenu *menu = (SubMenu *)navicust_state;
    menu->ScrollX = check.value;
    install_selected_part(check.value, menu);

    if (navicust_state->CurAnim == 0) {
        /* Entering the submenu. */
        navicust_state->SpriteOffset = SUBMENU_STEP_AFTER_PLACEMENT;
        navicust_state->Element = 0;
        navicust_state->FuturePanelX = 0;
        store_work_byte(0);
        set_pose_from_table(navicust_state);
        navicust_program_for_cell((Rec_navicust_program_for_cell_cell *)navicust_state);
        track_object_in_list(menu);
        upload_beast_sprites(0);
        u32 draw = draw_board_tilemap(0);
        play_sound_effect(SOUND_MENU_SELECT, draw);
    } else {
        /* Leaving back to the parent menu: clear the state flag, repaint, reset the counters. */
        navicust_state->CurAnim = 0;
        upload_beast_sprites(1);
        u32 draw = draw_board_tilemap(1);
        navicust_state->Element = 0;
        navicust_state->FuturePanelX = 0;
        store_work_byte(0);
        play_sound_effect(SOUND_MENU_SELECT, draw);
    }
}

/* Entry for C callers, which have no earlier validator detail to hand on. */
void do_confirm_part_placement(BattleObject *navicust_state) {
    confirm_part_placement(navicust_state, 0);
}

/* navicust_confirmPartPlacement(r5 = state ptr) */
Next navicust_confirmPartPlacement(void) {
    u32 object = R5;
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    confirm_part_placement(G(BattleObject, R5), R2);
    R5 = object;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_checkPartPlacement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry_navicust_checkPartPlacement(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

PartPlacementResult_navicust_validatePartPlacement validate_part_placement(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

/* navicust_checkPartPlacement: 081364BC-081364E8 THUMB, bn6f asm36.s:13500
 *
 * Looks up the code entry for a placed part. If the entry has a nonzero
 * second halfword, it validates the placement and returns the part id
 * (first halfword of the entry, rebased). Otherwise it returns the entry's
 * address. */

enum {
    ENTRY_PART_ID_BASE = 0x90, /* subtracted from the entry's first halfword */
};

PartCheck check_part_placement(Rec_check_part_placement_piece *piece, u32 previous_detail) {
    PartCheck result;

    u32 code_key = piece->unk_3A + piece->unk_38;
    u16 *entry = call_beastsp_getCodeEntry_navicust_checkPartPlacement(code_key);

    u32 entry_flags = entry[1];
    if (entry_flags == 0) {
        /* No validation needed: the verdict is the zero halfword, the detail stays. */
        result.value = (uintptr_t)entry;
        result.validation = (PartPlacementResult_navicust_validatePartPlacement){entry_flags, previous_detail};
        return result;
    }

    u32 part_id = *entry - ENTRY_PART_ID_BASE;
    result.validation = validate_part_placement(part_id, piece->unk_44, piece->unk_28, piece->unk_2C);
    result.value = part_id;
    return result;
}

/* navicust_checkPartPlacement(r5 = piece) -> r0, r2; nz from the last test */
Next navicust_checkPartPlacement(void) {
    PartCheck result = check_part_placement(G(Rec_check_part_placement_piece, R5), R2);
    R0 = result.value;
    R2 = result.validation.detail;
    SET_FLAGS_NZ(result.validation.verdict);
    RETURN_TO_CALLER();
}

/* ── navicust_installSelectedPart ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

u32 req_queueAddEntry_body(u32 attr01, u32 attr2, u32 layer, u32 position, u32 extra);
void stamp_area_pattern(u32 area_id, u32 pattern_id, u32 center_x, u32 center_y);
void rebuild_key_item_list(u8 *record);

/* navicust_installSelectedPart: 081364E8-0813652C THUMB, bn6f asm36.s:13529
 * Installs the selected navi-cust part into the placement record: queues the
 * placement, stamps it on the board and rebuilds the part list. */

enum {
    NAVICUST_PART_FLAG_BASE = 0x2660,        /* event flag of part 0 */
    NAVICUST_SUBSTATE_PART_INSTALLED = 0x10, /* menu sub-state after an install */
    NAVICUST_JUMP_OFFSET_PART_INSTALLED = 8  /* menu handler offset after an install */
};

void install_selected_part(u32 part, SubMenu *record) {
    /* A part whose event flag is already set is queued as "already owned" (flag = 1). */
    u32 alreadyOwned = 0;
    if (!call_TestEventFlag(NAVICUST_PART_FLAG_BASE + part)) {
        alreadyOwned = 1;
    }

    u32 slot = req_queueAddEntry_body(part, record->PieceXOrCount, record->PieceY, record->PaletteStep, alreadyOwned);

    stamp_area_pattern(slot, part, record->PieceXOrCount, record->PieceY);

    rebuild_key_item_list((u8 *)record);

    /* Mark the record as ready and copy the placement fields into the display slots. */
    record->SubStateOffset = NAVICUST_SUBSTATE_PART_INSTALLED;
    record->JumpOffset02 = NAVICUST_JUMP_OFFSET_PART_INSTALLED;
    record->TileIndexHigh = record->CursorB;
    record->TileIndexLow = record->CursorA;
}

Next navicust_installSelectedPart(void) {
    /* The callees' register code may change these; the original keeps them. */
    u32 record_address = R5;
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    install_selected_part(R0, G(SubMenu, R5));
    R5 = record_address;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_navigateThreeChoiceCursor ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through);

enum {
    CURSOR_KEY_SELECT = 0x0001, /* A */
    CURSOR_KEY_CANCEL = 0x0002, /* B */
    CURSOR_KEY_UP = 0x0040,
    CURSOR_KEY_UP_OR_DOWN = 0x00C0,
    CURSOR_CHOICE_COUNT = 2, /* stepping reaches entries 0 and 1 */
    CURSOR_CANCELLED = 0xFF, /* cursor value that reports B */
    SUBMENU_CURSOR_SPRITE_SLOT = 0xA
};

/* Moves the submenu cursor from the joypad state.
 *   B:       close the submenu (cursor set to CURSOR_CANCELLED)
 *   A:       select (cursor unchanged)
 *   Up/Down: step the cursor. Down past the end wraps to 0, and a step below zero becomes 1.
 * sfx_arg is the sound parameter passed through to the sound and sprite calls. */
void navigate_three_choice_cursor(u32 sfx_arg, SubMenu *menu) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u32 keys = joypad->Pressed;

    if (keys & CURSOR_KEY_CANCEL) { /* leave the submenu */
        play_sound_effect(SOUND_EXIT_SUBMENU, sfx_arg);
        clear_sprite_slot_scale(SUBMENU_CURSOR_SPRITE_SLOT, sfx_arg);
        menu->PageScroll = CURSOR_CANCELLED;
    } else if (keys & CURSOR_KEY_SELECT) { /* select the current entry */
        play_sound_effect(SOUND_MENU_SELECT, sfx_arg);
        clear_sprite_slot_scale(SUBMENU_CURSOR_SPRITE_SLOT, sfx_arg);
    } else if (keys & CURSOR_KEY_UP_OR_DOWN) {
        s32 step = (keys & CURSOR_KEY_UP) ? -1 : 1;
        s32 next = menu->PageScroll + step;

        if (next < 0) {
            next = 1;
        } else if (next >= CURSOR_CHOICE_COUNT) {
            next = 0;
        }

        menu->PageScroll = next;
        play_sound_effect(SOUND_MENU_CUR_MOVE, sfx_arg);
    }
}

Next submenu_navigateThreeChoiceCursor(void) {
    navigate_three_choice_cursor(R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── navicust_loadSelectedPartInfo ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline u32 call_battle_checkItemFlagFor_813B9B4_navicust_loadSelectedPartInfo(u32 flag_index, u32 slot) {
    return read_item_flag_byte(flag_index, slot);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);

void reset_text_script_buffers(void);
/* generated wrapper: textScript_resetBuffers calls its typed function reset_text_script_buffers directly (C values, no guest registers) */
static inline void call_textScript_resetBuffers(void) {
    reset_text_script_buffers();
}

void store_work_byte(u32 value);
/* generated wrapper: storeWorkByte_813B920 calls its typed function store_work_byte directly (C values, no guest registers) */
static inline void call_storeWorkByte_813B920_navicust_loadSelectedPartInfo(u32 value) {
    store_work_byte(value);
}

void release_matching_slots(u32 id);
/* generated wrapper: navicust_clearPartIdFromGrid_813B9C4 calls its typed function release_matching_slots directly (C values, no guest registers) */
static inline void call_navicust_clearPartIdFromGrid_813B9C4(u32 id) {
    release_matching_slots(id);
}

void clear_toolkit_slot(u32 slot_index);
/* generated wrapper: navicust_clearPartListEntry_813BA48 calls its typed function clear_toolkit_slot directly (C values, no guest registers) */
static inline void call_sub_813BA48_navicust_loadSelectedPartInfo(u32 slot_index) {
    clear_toolkit_slot(slot_index);
}

call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select);
/* generated wrapper: battle_beastOut_uploadSprites_813660C calls its typed function upload_beast_sprites directly (C values, no guest registers) */
static inline u32 call_battle_beastOut_uploadSprites_813660C_navicust_loadSelectedPartInfo(u32 select) {
    return (u32)(uintptr_t)upload_beast_sprites(select).attr0;
}

u32 draw_board_tilemap(u32 arg);

void rebuild_key_item_list(u8 *record);
/* generated wrapper: submenu_rebuildKeyItemList calls its typed function rebuild_key_item_list directly (C values, no guest registers) */
static inline u32 call_submenu_rebuildKeyItemList_navicust_loadSelectedPartInfo(u8 *record) {
    rebuild_key_item_list(record);
    return (u32)(uintptr_t)record;
}

u32 find_slot_index(u32 id);
/* generated wrapper: navicust_findSlotIndexByKey_8135DF8 calls its typed function find_slot_index directly (C values, no guest registers) */
static inline u32 call_sub_8135DF8_navicust_loadSelectedPartInfo(u32 id) {
    return find_slot_index(id);
}

enum {
    STATE_HOLDING_PART = 0x20 /* screen state once the placed part has been picked up */
};

/* One 8-byte entry of the placed Navi Cust part list; layout as this function uses it. */
typedef struct {
    u16 PartKey;
    u8 pad_02[1];
    u8 Column;
    u8 Row;
    u8 unk_05;
    u8 unk_06;
    u8 pad_07[1];
} NaviCustPart;

/* navicust_loadSelectedPartInfo: loads the selected part's record into the Navi Cust
 * screen state, clears its grid cells, and refreshes the screen.
 * Takes the screen state pointer and returns it. */
SubMenu *load_selected_part_info(SubMenu *screen) {
    u32 cursor_column = screen->PieceXOrCount;
    u32 cursor_row = screen->PieceY;

    /* Part list slot of the part under the cursor: lookup result minus 1. */
    u32 slot = call_battle_checkItemFlagFor_813B9B4_navicust_loadSelectedPartInfo(cursor_column, cursor_row) - 1;
    NaviCustPart *part = (NaviCustPart *)toolkit_unk2004190_entry_ptr(slot).entry_ptr;

    u32 part_key;
    u32 column;
    u32 row;
    u32 work_value;

    call_textScript_resetBuffers();

    /* The part's key id is read from its record after the buffers are reset. */
    part_key = part->PartKey;

    /* Move the cursor to the part's stored position and remember it. */
    column = part->Column;
    screen->PieceXOrCount = column;
    screen->StagedX = column;

    row = part->Row;
    screen->PieceY = row;
    screen->StagedY = row;

    screen->PetSlot = part->unk_06;

    /* This byte is kept both in the screen state and in the work area. */
    work_value = part->unk_05;
    screen->PaletteStep = work_value;
    call_storeWorkByte_813B920_navicust_loadSelectedPartInfo(work_value);

    /* Clear the part's cells from the grid, then reset the slot's state. */
    call_navicust_clearPartIdFromGrid_813B9C4(slot);
    call_sub_813BA48_navicust_loadSelectedPartInfo(slot);

    /* Redraw the beast-out sprites, the board tilemap, and the key-item list. */
    call_battle_beastOut_uploadSprites_813660C_navicust_loadSelectedPartInfo(1);
    draw_board_tilemap(1);
    call_submenu_rebuildKeyItemList_navicust_loadSelectedPartInfo((u8 *)screen);

    /* Store the lookup result for the part's key, then reset the cursor state. */
    screen->TileIndexHigh = call_sub_8135DF8_navicust_loadSelectedPartInfo(part_key);
    screen->TileIndexLow = 0;
    screen->JumpOffset02 = STATE_HOLDING_PART;
    screen->TextParam = 1;

    return screen;
}

/* navicust_loadSelectedPartInfo: r5 = screen state; returns the updated r5.
 * The original pushes and pops r4, r6 and r7, so they are restored here. */
Next navicust_loadSelectedPartInfo(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = (u32)(uintptr_t)load_selected_part_info(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_lookupEntryAndReturnZero_81365F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline u32 call_battle_checkItemFlagFor_813B9B4_sub_81365F0(u32 flag_index, u32 slot) {
    return read_item_flag_byte(flag_index, slot);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline void call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_81365F0(u32 index) {
    toolkit_unk2004190_entry_ptr(index);
}

/* Looks up the Unk2004190 entry for the item named by the two halfwords at
 * +0x28 and +0x2C of the object. Neither lookup result is kept: the function
 * always reports 0, so callers see the Z flag set. */
u32 lookup_item_entry_and_report_none(SubMenu *object) {
    u32 first_key = object->PieceXOrCount;
    u32 second_key = object->PieceY;

    /* the item flag check gives a 1-based number; the entry table is 0-based */
    u32 entry_index = call_battle_checkItemFlagFor_813B9B4_sub_81365F0(first_key, second_key) - 1;
    call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_81365F0(entry_index);

    return 0;
}

/* submenu_lookupEntryAndReturnZero_81365F0(r5 = object) -> Z set, N clear */
Next submenu_lookupEntryAndReturnZero_81365F0(void) {
    u32 result = lookup_item_entry_and_report_none(G(SubMenu, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── battle_beastOut_uploadSprites_813660C ── */
/* Each half of the Beast Out sprite buffer is this many bytes. */
enum { BEAST_SPRITE_HALF_BYTES = 0x100 };

/* Which half of the sprite data the OAM attributes are written for. */
enum { BEAST_OAM_SECOND_HALF = 0, BEAST_OAM_FIRST_HALF = 1 };

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
void write_beast_oam_attr0(u32 mode);

/* Copy one half of the Beast Out sprite data into the working buffer, then write
 * the Beast Out OAM attributes. A nonzero select copies the first half and a zero
 * select copies the second half, and the writer gets the matching mode.
 * Neither step produces attribute values, so the returned record is empty and
 * holds nothing for a caller to use. */
call_sprite_writeBeastOutOamAttr0_result upload_beast_sprites(u32 select) {
    u32 src = A_unk_201CF80;
    u32 mode;

    if (select != 0) {
        copy_words_CopyWords(src, A_unk_30019E0, BEAST_SPRITE_HALF_BYTES);
        mode = BEAST_OAM_FIRST_HALF;
    } else {
        copy_words_CopyWords(src + BEAST_SPRITE_HALF_BYTES, A_unk_30019E0, BEAST_SPRITE_HALF_BYTES);
        mode = BEAST_OAM_SECOND_HALF;
    }
    write_beast_oam_attr0(mode);
    return (call_sprite_writeBeastOutOamAttr0_result){NULL, 0, 0};
}

/* battle_beastOut_uploadSprites_813660C(r0 = select) */
Next battle_beastOut_uploadSprites_813660C(void) {
    u32 kept = R3;
    upload_beast_sprites(R0);
    R3 = kept;
    RETURN_TO_CALLER();
}

/* ── sprite_writeBeastOutOamAttr0 ── */
enum {
    BEAST_OAM_ENTRY_COUNT = 6,          /* OAM attribute values written per call */
    BEAST_OAM_FIRST_OPTIONAL_ENTRY = 4, /* from this entry on, a zero tag means the slot is empty */
    BEAST_OAM_EMPTY_TABLE_INDEX = 7     /* table element used for an empty slot */
};

/* Write six u16 OAM attribute values for a Beast Out sprite.
 * For each entry, read its tag from eBattleState_TrackedObjectTags, then fetch
 * the corresponding u16 from the lookup table selected by mode.
 * An optional entry with a zero tag uses the table's "empty" element instead.
 * The result is stored into unk_30019E0 at the position given by byte_81366C8. */
void write_beast_oam_attr0(u32 mode) {
    /* mode selects which table pointer to use from off_81366A0 */
    u16 *table_ptr = off_81366A0[mode];

    for (u32 i = 0; i < BEAST_OAM_ENTRY_COUNT; i++) {
        u8 idx = eBattleState_TrackedObjectTags[i];
        u16 value;

        if (i >= BEAST_OAM_FIRST_OPTIONAL_ENTRY && idx == 0) {
            /* Empty-slot path */
            value = table_ptr[BEAST_OAM_EMPTY_TABLE_INDEX];
        } else {
            /* Normal path: the tag indexes the table */
            value = table_ptr[idx];
        }

        /* Output slot index from the constant table at byte_81366C8 */
        u8 slot = byte_81366C8[i];
        unk_30019E0[slot] = value;
    }
}

/* sprite_writeBeastOutOamAttr0(r0 = mode) -> r4-r7 preserved */
Next sprite_writeBeastOutOamAttr0(void) {
    write_beast_oam_attr0(R0);
    RETURN_TO_CALLER();
}

/* ── battle_trackObjectIdInList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_battle_trackObjectIdInList(u32 index) {
    return battle_object_slot_address(index);
}

/* Tag slots in eBattleState_TrackedObjectTags, one byte per tracked object id. */
#define TRACKED_OBJECT_TAG_SLOTS 6

/* One 0x10-byte battle object descriptor slot, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 ObjectId;
    u8 pad_04[12];
} TrackedObjectDescriptor;

/* Record a battle object's id in the tracked-tag list. Does nothing if the id is
 * already present. Otherwise claims the first empty (zero) slot, or does nothing
 * if the list is full. */
void track_object_in_list(SubMenu *object) {
    /* The caller's address is still passed as a u32. The descriptor index is the
     * halfword that the SubMenu layout names ScrollX. */
    SubMenu *menu = object;
    u16 object_index = menu->ScrollX;

    TrackedObjectDescriptor *descriptor =
        (TrackedObjectDescriptor *)call_battleObject_getByIndex_813B780_battle_trackObjectIdInList(object_index);
    u8 object_id = descriptor->ObjectId;

    for (u32 slot = 0; slot < TRACKED_OBJECT_TAG_SLOTS; slot++) {
        u8 tag = eBattleState_TrackedObjectTags[slot];
        if (tag == object_id) {
            return; /* already tracked */
        }
        if (tag == 0) {
            eBattleState_TrackedObjectTags[slot] = object_id; /* claim free slot */
            return;
        }
    }
}

/* battle_trackObjectIdInList(object) -> no outputs */
Next battle_trackObjectIdInList(void) {
    track_object_in_list(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_enter8136712WithR1Local_81366F4 ── */
void remove_tag_if_unused(u32 objectIndex, u32 ownSlot);

/* submenu_enter8136712WithR1Local_81366F4(r0 = object index, r1 = tag slot to skip) */
Next submenu_enter8136712WithR1Local_81366F4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    remove_tag_if_unused(R0, R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_removeObjectTagFromList ── */
u8 read_item_flag_byte(u32 flag_index, u32 slot);
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
u8 *battle_object_slot_address(u32 index);

/* 8-byte entry of the toolkit's tag holder list, layout as this function uses it */
typedef struct {
    u16 objectIndex;
    u8 pad_02[6];
} TagHolderEntry;

/* 16-byte battle object slot, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 tag;
    u8 pad_04[12];
} TaggedObjectSlot;

enum {
    TAG_HOLDER_SLOTS = 0x19, /* entries in the tag holder list */
    TRACKED_TAG_COUNT = 6
};

/* Delete the first occurrence of `tag` from the tracked object tag list,
 * shifting the later entries down and clearing the byte just past the list. */
static void delete_tracked_tag(u32 tag) {
    u8 *tags = eBattleState_TrackedObjectTags;

    for (s32 i = 0; i < TRACKED_TAG_COUNT; i++) {
        if (tags[i] != tag) {
            continue;
        }
        for (s32 j = i; j < TRACKED_TAG_COUNT; j++) {
            tags[j] = tags[j + 1];
        }
        tags[TRACKED_TAG_COUNT] = 0;
        return;
    }
}

/* Take the tag of the object at `objectIndex` and remove it from the tracked list,
 * unless an object in another slot (not `ownSlot`) still carries the same tag. */
void remove_tag_if_unused(u32 objectIndex, u32 ownSlot) {
    u32 tag = ((TaggedObjectSlot *)battle_object_slot_address(objectIndex))->tag;

    for (s32 slot = 0; slot < TAG_HOLDER_SLOTS; slot++) {
        if (slot == ownSlot) {
            continue;
        }
        u32 otherIndex = ((TagHolderEntry *)toolkit_unk2004190_entry_ptr(slot).entry_ptr)->objectIndex;
        if (otherIndex == 0) {
            continue;
        }
        if (((TaggedObjectSlot *)battle_object_slot_address(otherIndex))->tag == tag) {
            return;
        }
    }

    delete_tracked_tag(tag);
}

/* Head of the function: find this object's slot in the list, then drop its tag. */
void remove_object_tag(Rec_remove_object_tag_object *object) {
    u32 ownSlot = read_item_flag_byte(object->unk_28, object->unk_2C) - 1;
    u32 objectIndex = ((TagHolderEntry *)toolkit_unk2004190_entry_ptr(ownSlot).entry_ptr)->objectIndex;

    remove_tag_if_unused(objectIndex, ownSlot);
}

/* Mid-function entry: the caller's frame already holds the slot to skip in its first word. */
static void remove_tag_with_saved_slot(u32 objectIndex, u32 *frame) {
    remove_tag_if_unused(objectIndex, *frame);
}

/* battle_removeObjectTagFromList(r5 = object) */
Next battle_removeObjectTagFromList(void) {
    remove_object_tag(G(Rec_remove_object_tag_object, R5));
    RETURN_TO_CALLER();
}

/* loc_8136712(r0 = object index, [sp] = slot to skip, then saved r4-r7 and lr) */
Next loc_8136712(void) {
    remove_tag_with_saved_slot(R0, G(u32, SP));
    SP += 4;
    RETURN_POP_FRAME(0xF0);
}

/* ── battle_copyWorkBlockToBattleWork_813676C ── */
/* Size of the work block copied by copy_work_block, in bytes. */
#define WORK_BLOCK_SIZE 8

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_sub_813676C(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Copy the work block from the save/work buffer at 0x2000090 into the
 * battle work area at 0x2022B70 (probably refreshing a small mirrored block). */
void copy_work_block(void) {
    call_CopyBytes_sub_813676C(unk_2000090, eBattleState_TrackedObjectTags, WORK_BLOCK_SIZE);
}

/* battle_copyWorkBlockToBattleWork_813676C() -> void */
Next battle_copyWorkBlockToBattleWork_813676C(void) {
    copy_work_block();
    RETURN_TO_CALLER();
}

/* ── battle_copyTrackedTagsToWorkBuffer_813677C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum { TRACKED_TAGS_SIZE = 8 }; /* bytes of battle state tracked object tags */

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_sub_813677C(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Copy the tracked object tags from the battle state (0x2022B70) to the work buffer (0x2000090). */
void copy_state_to_work_buffer(void) {
    call_CopyBytes_sub_813677C(eBattleState_TrackedObjectTags, unk_2000090, TRACKED_TAGS_SIZE);
}

/* battle_copyTrackedTagsToWorkBuffer_813677C() -> void */
Next battle_copyTrackedTagsToWorkBuffer_813677C(void) {
    copy_state_to_work_buffer();
    RETURN_TO_CALLER();
}

/* ── navicust_boardCursorUp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_navicust_boardCursorUp(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { BOARD_SLOTS_PER_ROW = 4, BOARD_LAST_COLUMN = BOARD_SLOTS_PER_ROW - 1, BOARD_REFRESH_TIMER = 12 };

/* Move the cursor up one row, clamping the destination at the top of the board. */
void navicust_board_cursor_up(u32 sound_arg2, SubMenu *board) {
    u32 slot = board->EntryCount;
    u32 target;
    u32 column;

    if (slot >= BOARD_SLOTS_PER_ROW) {
        target = slot - BOARD_SLOTS_PER_ROW;
        column = BOARD_LAST_COLUMN;
    } else {
        target = 0;
        column = slot - 1;
    }

    board->CursorB = target;
    board->CursorA = column;
    board->SubStateOffset = BOARD_REFRESH_TIMER;

    call_PlaySoundEffect_navicust_boardCursorUp(SOUND_MENU_SELECT, sound_arg2);
}

Next navicust_boardCursorUp(void) {
    navicust_board_cursor_up(R2, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_setState30IfAnyUnk2004190EntryActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);

u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry_object_setState30IfAnyUnk2004190EntryActive(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void run_eTextScript201D280(u32 scriptIdx);

/* object_setState30IfAnyUnk2004190EntryActive: 081367C0-08136804 THUMB, bn6f asm36.s:13957
 *
 * Scans the entry slots for the first active one. If one is found, the object's
 * state is set to the exit-submenu state, with a few side effects first: an
 * object in the code-entry state takes its scroll value from the matching code
 * entry, and the exit sound and a chat script are triggered. If no slot is
 * active, nothing changes. */

enum {
    ENTRY_SLOT_COUNT = 0x19,
    STATE_CODE_ENTRY = 4,
    STATE_EXIT_SUBMENU = 0x30,
    CODE_ENTRY_SCROLL_BIAS = 0x90,
    EXIT_SUBMENU_TEXT_SCRIPT_object_setState30IfAnyUnk2004190EntryActive = 4
};

/* Finishes the state change for an object, given the active slot.
 * The stride left by the slot lookup is passed on to the sound call. */
static void finish_state30(SubMenu *obj, u32 entry_stride) {
    /* In the code-entry state, derive the scroll value from the code under the cursor. */
    if (obj->JumpOffset02 == STATE_CODE_ENTRY) {
        u16 *code_entry =
            call_beastsp_getCodeEntry_object_setState30IfAnyUnk2004190EntryActive(obj->CursorB + obj->CursorA);
        obj->ScrollXPrev = *code_entry - CODE_ENTRY_SCROLL_BIAS;
    }

    /* Remember the old state, then switch to the exit-submenu state. */
    obj->Unk_16 = obj->JumpOffset02;
    obj->JumpOffset02 = STATE_EXIT_SUBMENU;

    /* Play the exit sound, then run the chat script. */
    play_sound_effect(SOUND_EXIT_SUBMENU, entry_stride);
    run_eTextScript201D280(EXIT_SUBMENU_TEXT_SCRIPT_object_setState30IfAnyUnk2004190EntryActive);
}

/* Looks for the first active entry slot and finishes the state change if one is found. */
void set_state30_if_entry_active(SubMenu *obj) {
    for (u32 slot = 0; slot < ENTRY_SLOT_COUNT; slot++) {
        Unk2004190Lookup entry = toolkit_unk2004190_entry_ptr(slot);

        /* A non-zero first halfword means the entry is active. */
        if (*(const u16 *)entry.entry_ptr != 0) {
            finish_state30(obj, entry.entry_stride);
            return;
        }
    }
}

/* Entry point: takes the submenu object. */
Next object_setState30IfAnyUnk2004190EntryActive(void) {
    set_state30_if_entry_active(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── beastsp_feedBoardCodeInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 beastsp_code_entry_address(u32 index);
/* generated wrapper: beastsp_getCodeEntry calls its typed function beastsp_code_entry_address directly (C values, no guest registers) */
static inline u16 *call_beastsp_getCodeEntry_beastsp_feedBoardCodeInput(u32 index) {
    return G(u16, beastsp_code_entry_address(index));
}

u32 check_secret_code(u32 code_slot, u32 progress);

/* BeastSP secret code input: when A, B, L or R is newly pressed, the code entry
 * of the selected cell picks the code to check, and the menu's progress through
 * that code is advanced or reset. */
#define FEED_INPUT_MASK 0x303

enum {
    FIRST_CODE_ENTRY_ID = 0x90 /* code entry value that maps to code slot 0 */
};

void feed_board_code_input(u32 pressed, SubMenu *menu) {
    if ((pressed & FEED_INPUT_MASK) == 0) {
        return;
    }

    u16 *code_entry = call_beastsp_getCodeEntry_beastsp_feedBoardCodeInput(menu->CursorB + menu->CursorA);
    u32 code_slot = *code_entry - FIRST_CODE_ENTRY_ID;

    menu->Unk_17 = check_secret_code(code_slot, menu->Unk_17);
}

Next beastsp_feedBoardCodeInput(void) {
    feed_board_code_input(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_beastOutSetup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_object_beastOutSetup(u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

SubMenu *load_background_chunk(u32 chunk_index, SubMenu *chunk);
/* generated wrapper: copy_loadBackgroundChunk calls its typed function load_background_chunk directly (C values, no guest registers) */
static inline void call_copy_loadBackgroundChunk_object_beastOutSetup(u32 chunk_index, SubMenu *chunk) {
    load_background_chunk(chunk_index, chunk);
}

enum {
    /* starting values of the object's state */
    BEAST_OUT_START_ROW_INDEX = 8,
    BEAST_OUT_START_SAVED_INDEX = 10,

    /* window layer masks (BG0-BG3, OBJ, color effect bits) */
    BEAST_OUT_WIN1_INSIDE_LAYERS = 0x27,    /* BG0-BG2, color effect */
    BEAST_OUT_OUTSIDE_WINDOW_LAYERS = 0x37, /* BG0-BG2, OBJ, color effect */
    BEAST_OUT_OBJ_WINDOW_LAYERS = 0x3F,     /* all layers, color effect */

    /* color blending */
    BEAST_OUT_BLEND_CONTROL = 0x48, /* alpha blend, BG3 as first target */
    BEAST_OUT_BLEND_ALPHA_FIRST = 0xC,
    BEAST_OUT_BLEND_ALPHA_SECOND = 0x10,
    BEAST_OUT_BLEND_SECOND_TARGETS = 0x37, /* BG0-BG2, OBJ, backdrop */

    BEAST_OUT_BACKGROUND_CHUNK = 0
};

/* Sets up the beast-out object: its state fields, the toolkit's sprite,
 * render and background records, and loads the background chunk. */
void setup_beast_out_object(SubMenu *obj) {
    /* Object state */
    obj->JumpOffset03 = 0;
    obj->RowIndex = BEAST_OUT_START_ROW_INDEX;
    obj->SavedIndex = BEAST_OUT_START_SAVED_INDEX;

    /* Spawn the E-structure records from the fixed table. */
    call_battle_spawnEStructRecordsFromTable_80465A0_object_beastOutSetup(A_byte_8136828);

    /* Window layer settings */
    S200F3A0 *sprite = eToolkit.Unk200f3a0_Ptr;
    sprite->Win1InsideLayers = BEAST_OUT_WIN1_INSIDE_LAYERS;
    sprite->OutsideWindowLayers = BEAST_OUT_OUTSIDE_WINDOW_LAYERS;
    sprite->ObjWindowLayers = BEAST_OUT_OBJ_WINDOW_LAYERS;

    /* Render info: value picked from the table by the object's index byte */
    RenderInfo *render = eToolkit.RenderInfoPtr;
    u32 tableOffset = obj->FrameCounter << 2;
    u32 scrollX = byte_81368C8[tableOffset / sizeof(*byte_81368C8)];
    render->BG2ScrollX = scrollX;
    render->BG3ScrollY = 0;

    /* Background blending */
    S2009740 *background = eToolkit.Unk2009740_Ptr;
    background->BlendControlLow = BEAST_OUT_BLEND_CONTROL;
    background->BlendAlphaFirst = BEAST_OUT_BLEND_ALPHA_FIRST;
    background->BlendAlphaSecond = BEAST_OUT_BLEND_ALPHA_SECOND;
    background->BlendSecondTargets = BEAST_OUT_BLEND_SECOND_TARGETS;

    /* Load the first background chunk for this object. */
    call_copy_loadBackgroundChunk_object_beastOutSetup(BEAST_OUT_BACKGROUND_CHUNK, obj);
}

/* object_beastOutSetup: sets up the beast-out object. */
Next object_beastOutSetup(void) {
    setup_beast_out_object(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── e_beastSpStepDispatch ── */
u32 battle_beastOutStepTick(SubMenu *obj);
void begin_init(BattleState *state);
void pet_naviHealCutsceneStep_body(SubMenu *state, u32 input_r4, u32 input_r6, u32 input_r7, u32 input_r9,
                                   u32 input_r11, u32 input_r12);
u32 beast_out_timer_tick(SubMenu *beast);
u32 navicust_waitFramesThenAdvance(SubMenu *state);
void wait_chatbox_then_fade_out(SubMenu *state);
u32 camera_update_for_input(SubMenu *camera);

/* Step values are byte offsets into the handler table, so they advance by 4. */
enum {
    STEP_SLOT_0 = 0x00,
    STEP_SLOT_1 = 0x04,
    STEP_SLOT_2 = 0x08,
    STEP_SLOT_3 = 0x0C,
    STEP_SLOT_4 = 0x10,
    STEP_SLOT_5 = 0x14,
    STEP_SLOT_6 = 0x18,
    STEP_BEGIN_BATTLE_INIT = 0x1C,
    STEP_HEAL_NAVI = 0x20,
    STEP_BEAST_OUT_TIMER = 0x24,
    STEP_WAIT_FRAMES = 0x28,
    STEP_WAIT_CHATBOX_FADE_OUT = 0x2C,
    STEP_SCROLL_INPUT = 0x30
};

/* Runs the beast SP cutscene step selected by the step offset of the submenu.
 * Returns the submenu address as the step handler leaves it; handlers that do not
 * move it keep the incoming one. The heal_* values are only forwarded to the navi
 * heal step, and the first of them also to the frame wait step. */
u32 dispatch_beast_step(SubMenu *obj, u32 object_address, u32 script_arg, u32 heal_arg_b, u32 heal_arg_c,
                        u32 heal_arg_d, u32 heal_arg_e, u32 heal_arg_f) {
    switch (obj->JumpOffset03) {
    case STEP_SLOT_0:
    case STEP_SLOT_1:
    case STEP_SLOT_2:
    case STEP_SLOT_3:
    case STEP_SLOT_4:
    case STEP_SLOT_5:
    case STEP_SLOT_6:
        return battle_beastOutStepTick(obj);
    case STEP_BEGIN_BATTLE_INIT:
        begin_init((BattleState *)obj);
        break;
    case STEP_HEAL_NAVI:
        pet_naviHealCutsceneStep_body(obj, script_arg, heal_arg_b, heal_arg_c, heal_arg_d, heal_arg_e, heal_arg_f);
        break;
    case STEP_BEAST_OUT_TIMER:
        return beast_out_timer_tick(obj);
    case STEP_WAIT_FRAMES:
        return navicust_waitFramesThenAdvance(obj);
    case STEP_WAIT_CHATBOX_FADE_OUT:
        wait_chatbox_then_fade_out(obj);
        break;
    case STEP_SCROLL_INPUT:
        return camera_update_for_input(obj);
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
    return object_address;
}

/* e_beastSpStepDispatch: 081368D4-0813691C THUMB, bn6f asm36.s:14091
 * inputs: r2 r4 r5 r6 r7 r9 r10 r11 r12 lr; outputs: r5 r8 r9 r10 r11 r12 */
Next e_beastSpStepDispatch(void) {
    R5 = dispatch_beast_step(G(SubMenu, R5), R5, R4, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutStepSlotEvery20Frames_813691C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_item_flag_byte(u32 flag_index, u32 slot);
typedef struct {
    u32 result;
    bool z;
} call_battle_checkItemFlagFor_813B9B4_result;
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline call_battle_checkItemFlagFor_813B9B4_result call_battle_checkItemFlagFor_813B9B4(u32 flag_index,
                                                                                               u32 slot) {
    u8 result = read_item_flag_byte(flag_index, slot);
    return (call_battle_checkItemFlagFor_813B9B4_result){result, result == 0};
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through);
u32 spawn_emotion_records(EmotionRecord *record);
SubMenu *load_background_chunk(u32 chunk_index, SubMenu *chunk);
void reapply_cross_levels(u32 decrement, SubMenu *beastOutState);

enum {
    BEASTOUT_STEP_PERIOD = 20,  /* frames between two steps */
    BEASTOUT_CELL_X_STEP = 4,   /* cell column advance per step */
    BEASTOUT_ROW_STRIDE = 7,    /* cells per row of the cell table */
    BEASTOUT_ITEM_FLAG_ROW = 3, /* row of the item flag array checked for each step */
    BEASTOUT_SPRITE_SLOT = 0x0B /* sprite slot cleared before the records are spawned */
};

/* Advance the step cell and do its per-cell work. Returns the menu state,
 * as the background loader leaves it. */
static SubMenu *battle_beastOutAdvanceCell(SubMenu *obj) {
    u32 oldX = obj->JumpOffset03;
    obj->JumpOffset03 = oldX + BEASTOUT_CELL_X_STEP;
    obj->RowIndex = 0;

    /* Cell table: one row per step sequence, indexed by cell number. */
    u32 row = obj->FrameCounter;
    u32 cell = oldX >> 2;
    u32 cellFlag = byte_81369A0[row * BEASTOUT_ROW_STRIDE + cell];
    if (cellFlag != 0) {
        return obj;
    }

    /* Cell number after the advance, minus one step, as a 32-bit value. */
    u32 advancedX = obj->JumpOffset03;
    u32 slot = (advancedX - BEASTOUT_CELL_X_STEP) >> 2;
    call_battle_checkItemFlagFor_813B9B4_result itemFlag =
        call_battle_checkItemFlagFor_813B9B4(slot, BEASTOUT_ITEM_FLAG_ROW);

    u32 entryValue = 0;
    if (!itemFlag.z) {
        /* the entry starts with a halfword value; an empty one ends the step */
        const u16 *entry = (const u16 *)toolkit_unk2004190_entry_ptr(itemFlag.result - 1).entry_ptr;
        entryValue = *entry;
        if (entryValue == 0) {
            return obj;
        }
    }
    obj->SavedIndex = entryValue >> 2;

    clear_sprite_slot_scale(BEASTOUT_SPRITE_SLOT, cell);
    spawn_emotion_records(byte_8136834);

    /* Once the cell column reaches this row's threshold, draw the background strip. */
    u32 threshold = byte_81369B5[obj->FrameCounter];
    if (obj->JumpOffset03 >= threshold) {
        obj = load_background_chunk(1, obj);
    }

    return obj;
}

/* Every 20 frames the beast-out step advances. Every tick ends by
 * clearing the changed flag and reapplying the cross levels. */
u32 battle_beastOutStepTick(SubMenu *obj) {
    u32 timer = obj->RowIndex + 1;
    obj->RowIndex = timer;
    if (timer >= BEASTOUT_STEP_PERIOD) {
        obj = battle_beastOutAdvanceCell(obj);
    }

    obj->RowIndexPrev = 0;
    reapply_cross_levels(1, obj);
    return (uintptr_t)obj;
}

Next battle_beastOutStepSlotEvery20Frames_813691C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    battle_beastOutStepTick(G(SubMenu, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_beginInit ── */
void init_battle_state_battle_initState_813BBD4(void);
void reapply_cross_levels(u32 decrement, SubMenu *beastOutState);

/* Value written to the sub-phase init flag while a battle begins. */
enum { SUB_PHASE_INIT_FLAG_SET = 0x20 };

/* battle_beginInit: 081369B8-081369D0 THUMB, bn6f asm36.s:14198.
 * Sets the sub-phase init flag and clears the alive alliance count,
 * rebuilds the battle state, then reapplies beast-out cross levels in mode 1. */
void begin_init(BattleState *state) {
    state->SubPhaseInitFlag = SUB_PHASE_INIT_FLAG_SET;
    state->Alliance0AliveCount = 0;

    init_battle_state_battle_initState_813BBD4();
    /* The beast-out code reads the same state block through its submenu layout. */
    reapply_cross_levels(1, (SubMenu *)state);
}

Next battle_beginInit(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    begin_init(G(BattleState, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── pet_naviHealCutsceneStep ── */
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through);
/* generated wrapper: sprite_clearSlotByte0AndMakeUnscalable_8046696 calls its typed function clear_sprite_slot_scale directly (C values, no guest registers) */
static inline void call_sub_8046696_pet_naviHealCutsceneStep(u32 index) {
    clear_sprite_slot_scale(index, 0);
}

void reapply_cross_levels(u32 decrement, SubMenu *beastOutState);
/* generated wrapper: battle_beastOutReapplyCrossLevels calls its typed function reapply_cross_levels directly (C values, no guest registers) */
static inline void call_battle_beastOutReapplyCrossLevels_pet_naviHealCutsceneStep(u32 decrement,
                                                                                   SubMenu *beastOutState) {
    reapply_cross_levels(decrement, beastOutState);
}

void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    HEAL_DELAY_FRAMES = 0x50, /* frames the scene waits before healing */
    SCENE_STATE_AFTER_HEAL = 0xB,
    HEAL_SPRITE_SLOT = 0xB, /* effect sprite slot cleared before the heal effect */
    HEAL_FINALE_PHASE = 0x30,
    CROSS_REAPPLY_SCROLL_STEP = 2 /* BG2 scroll decrement while reapplying cross changes */
};

/* pet_naviHealCutsceneStep (0x081369D0): advances the cutscene frame timer. Once it reaches
 * HEAL_DELAY_FRAMES, heals the current PET navi and starts the effect and sound flourish.
 * Every frame ends by reapplying the beast-out cross changes.
 * The parameters after state are not used; other callers still pass them. */
void pet_naviHealCutsceneStep_body(SubMenu *state, u32 heal_arg_b, u32 heal_arg_c, u32 heal_arg_d, u32 heal_arg_e,
                                   u32 heal_arg_f, u32 heal_arg_g) {
    /* The compare uses the unwrapped sum, so 0xFF + 1 = 0x100 still triggers the finale. */
    u32 timer = state->RowIndex + 1;
    state->RowIndex = timer;

    if (timer >= HEAL_DELAY_FRAMES) {
        EmotionWalkResult effect;

        reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();
        state->SavedIndex = SCENE_STATE_AFTER_HEAL;

        call_sub_8046696_pet_naviHealCutsceneStep(HEAL_SPRITE_SLOT);

        /* Spawn the records for the heal effect. The last record's parameter is passed
         * on to the sound effect. */
        effect = walk_emotion_records(navi_heal_effects, 0, 0);

        state->JumpOffset03 = HEAL_FINALE_PHASE;
        state->ByteTimer = 0;

        play_sound_effect(SOUND_UNK_74, effect.value);
    }

    call_battle_beastOutReapplyCrossLevels_pet_naviHealCutsceneStep(CROSS_REAPPLY_SCROLL_STEP, state);
}

/* Thin adapter: reads the guest registers the body takes and returns to the caller. */
Next pet_naviHealCutsceneStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    pet_naviHealCutsceneStep_body(G(SubMenu, R5), R4, R6, R7, R9, R11, R12);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutTimerTick ── */
void call_table_handler_battle_beastOutCall3005EbaByIndex_8136B74(SubMenu *object);
UnscalableResult clear_sprite_slot_scale(u32 index, u32 pass_through);
void render_text_box_to_bg3(u32 entry_index);
void reapply_cross_levels(u32 decrement, SubMenu *beastOutState);

enum {
    STEP_AFTER_COUNTDOWN = 0x28,  /* next step of the menu once the countdown has expired */
    WINDOW_BG_AND_EFFECTS = 0x2F, /* window layers: all backgrounds and colour effects, no sprites */
    WINDOW_ALL_LAYERS = 0x3F,     /* window layers: backgrounds, sprites and colour effects */
    FIRST_EFFECT_SPRITE_SLOT = 10,
    SECOND_EFFECT_SPRITE_SLOT = 11,
    BEAST_OUT_END_TEXT_ENTRY = 11,                         /* text box entry drawn when the countdown expires */
    CROSS_REAPPLY_SCROLL_STEP_battle_beastOutTimerTick = 3 /* BG2 scroll decrement for each running tick */
};

/* Beast-out timer tick. Each frame the timer byte of the beast-out state counts down, and the
 * blend coefficient of the overlay block shows the remaining time as timer / 4. When the timer
 * has run out, the closing sequence runs; otherwise the cross-level reapply step runs. */

/* Zero the four bytes of the beast-out overlay block. */
static void clear_beast_out_overlay(void) {
    S2009740 *overlay = eToolkit.Unk2009740_Ptr;
    overlay->BlendControlLow = 0;
    overlay->BlendAlphaFirst = 0;
    overlay->BlendAlphaSecond = 0;
    overlay->BlendSecondTargets = 0;
}

/* Clear the two 16-bit render offsets in the render info block. */
static void clear_render_offsets(void) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG2ScrollX = 0;
    renderInfo->BG3ScrollY = 0;
}

/* Set the three window layer bytes used for the beast-out effect. */
static void set_beast_out_fade_bytes(void) {
    S200F3A0 *fade = eToolkit.Unk200f3a0_Ptr;
    fade->Win1InsideLayers = WINDOW_BG_AND_EFFECTS;
    fade->OutsideWindowLayers = WINDOW_ALL_LAYERS;
    fade->ObjWindowLayers = WINDOW_ALL_LAYERS;
}

/* Timer expired: play the closing sequence and reset the beast-out display. */
static void finish_beast_out(SubMenu *beast) {
    UnscalableResult first_slot;

    beast->JumpOffset03 = STEP_AFTER_COUNTDOWN;
    beast->RowIndex = 0;
    clear_beast_out_overlay();
    clear_render_offsets();
    set_beast_out_fade_bytes();
    call_table_handler_battle_beastOutCall3005EbaByIndex_8136B74(beast);
    /* the pass-through value of the slot clear is not used by anything here */
    first_slot = clear_sprite_slot_scale(FIRST_EFFECT_SPRITE_SLOT, 0);
    clear_sprite_slot_scale(SECOND_EFFECT_SPRITE_SLOT, first_slot.flag_word);
    render_text_box_to_bg3(BEAST_OUT_END_TEXT_ENTRY);
}

/* Count the beast-out timer down by one frame and return the beast object pointer. */
u32 beast_out_timer_tick(SubMenu *beast) {
    S2009740 *overlay = eToolkit.Unk2009740_Ptr;
    u8 timer = beast->RowIndex;

    overlay->BlendAlphaFirst = timer >> 2;
    beast->RowIndex = timer - 1;
    if (timer != 0) {
        reapply_cross_levels(CROSS_REAPPLY_SCROLL_STEP_battle_beastOutTimerTick, beast);
    } else {
        finish_beast_out(beast);
    }
    beast->RowIndexPrev = 0;
    return (uintptr_t)beast;
}

/* battle_beastOutTimerTick: r5 = beast object, r10 = toolkit. Returns r5. */
Next battle_beastOutTimerTick(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = beast_out_timer_tick(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_stateWaitFramesThenAdvance ── */
void run_eTextScript201D280(u32 scriptIdx);
u32 draw_board_tilemap(u32 arg);

/* navicust state: idx_00 = phase, JumpOffset03 = next phase, RowIndex = frame counter,
 * RowIndexPrev = per-frame flag */
enum {
    NAVICUST_WAIT_FRAMES = 0x20,
    NAVICUST_PHASE_SKIP_TEXT = 0x28,
    NAVICUST_PHASE_REDRAW = 0x2C,
    NAVICUST_WAIT_TEXT_SCRIPT = 1
};

/* Counts one frame. After NAVICUST_WAIT_FRAMES frames, runs the chatbox script
 * (unless already in NAVICUST_PHASE_SKIP_TEXT), switches to the redraw phase,
 * redraws the board tilemap, and restarts the counter. Always clears the per-frame flag.
 * Returns the state pointer. */
u32 navicust_waitFramesThenAdvance(SubMenu *state) {
    u32 frames = state->RowIndex + 1;
    state->RowIndex = frames;

    if (frames >= NAVICUST_WAIT_FRAMES) {
        if (state->idx_00 != NAVICUST_PHASE_SKIP_TEXT) {
            run_eTextScript201D280(NAVICUST_WAIT_TEXT_SCRIPT);
        }

        state->JumpOffset03 = NAVICUST_PHASE_REDRAW;
        draw_board_tilemap(0);
        state->RowIndex = 0;
    }

    state->RowIndexPrev = 0;
    return (uintptr_t)state;
}

/* navicust_stateWaitFramesThenAdvance: 08136A74-08136AA0 THUMB
 *   inputs: r4 r5   outputs: r5   preserved: r4 r6 r7 r10 */
Next navicust_stateWaitFramesThenAdvance(void) {
    R5 = navicust_waitFramesThenAdvance(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── e_waitChatboxThenFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_e_waitChatboxThenFadeOut(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void copy_toolkit_buffers(void);
/* generated wrapper: toolkit_copy200414cAnd2004190ToBuffers_813BAA8 calls its typed function copy_toolkit_buffers directly (C values, no guest registers) */
static inline void call_sub_813BAA8_e_waitChatboxThenFadeOut(void) {
    copy_toolkit_buffers();
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline bool call_chatbox_GetState_8045F4C_e_waitChatboxThenFadeOut(void) {
    u32 result = chatbox_get_state();
    return result == 0;
}

u32 hide_chatbox_visible(void);

void mark_cell_and_get_program_id(SubMenu *cell_ptr);
/* generated wrapper: navicust_setByte2To4AndGetCellProgramId_8136BDC calls its typed function mark_cell_and_get_program_id directly (C values, no guest registers) */
static inline void call_sub_8136BDC(SubMenu *cell_ptr) {
    mark_cell_and_get_program_id(cell_ptr);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* Chatbox fade-out steps (bn6f): state byte of the submenu, flag masks passed to chatbox_mask_eFlags2009F38. */
enum {
    CHATBOX_STATE_DONE = 0x28, /* state byte value meaning the chatbox has finished */
    CHATBOX_FLAG_HOLD = 0x80,  /* flag that holds the fade while set */
    CHATBOX_FLAG_BUSY = 0x20,  /* second flag that holds the fade while set */
    STEP_FADING_OUT = 8,       /* step offset entered once the fade out begins */
    FADE_STYLE = 0xC,          /* SetScreenFade mode used for the chatbox fade */
    FADE_STEPS = 0x10          /* SetScreenFade duration */
};

/* Move to the fading-out step, start the screen fade and hide the chatbox. */
static void begin_fade_out(SubMenu *state) {
    state->JumpOffset01 = STEP_FADING_OUT;
    state->JumpOffset02 = 0;
    state->JumpOffset03 = 0;
    /* The last three arguments only feed the result, which is not used here. */
    set_screen_fade(FADE_STYLE, FADE_STEPS, 0);
    hide_chatbox_visible();
}

/* Wait until the chatbox is free to close, then fade out.
 * Returns early (leaving the chatbox alone) while either flag is held
 * or the chatbox is still busy. */
void wait_chatbox_then_fade_out(SubMenu *state) {
    if (state->idx_00 != CHATBOX_STATE_DONE) {
        /* A zero flag test means: keep waiting. */
        if (call_chatbox_mask_eFlags2009F38_e_waitChatboxThenFadeOut(CHATBOX_FLAG_HOLD)) {
            return;
        }
        if (call_chatbox_mask_eFlags2009F38_e_waitChatboxThenFadeOut(CHATBOX_FLAG_BUSY)) {
            return;
        }

        call_sub_813BAA8_e_waitChatboxThenFadeOut();

        /* A nonzero state means the chatbox is still open: finish its update and stop. */
        if (!call_chatbox_GetState_8045F4C_e_waitChatboxThenFadeOut()) {
            hide_chatbox_visible();
            call_sub_8136BDC(state);
            return;
        }
    }
    begin_fade_out(state);
}

/* Thin adapter: passes the chatbox state pointer. */
Next e_waitChatboxThenFadeOut(void) {
    wait_chatbox_then_fade_out(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── e_beastSpStepScrollCheckAB_8136AE8 ── */
void camera_subtract_scroll_offset(u16 offset);
void requeue_battle_object_oam(BattleObject *object);

enum {
    STEP_BUTTONS = 0x0001 | 0x0002, /* A or B */
    BUTTON_PRESSED_STEP = 0x24,     /* step set when A or B is held */
    BUTTON_PRESSED_ROW_INDEX = 0x30
};

/* Beast SP cutscene step: if A or B is held (low-sensitivity input), set the step and row index.
 * Always clear the previous row index, lower the render scroll by 1 and re-queue the object's
 * OAM entry. Returns the address of the object. */
u32 camera_update_for_input(SubMenu *camera) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u16 held = joypad->LowSensitivityHeld;

    if ((held & STEP_BUTTONS) != 0) {
        camera->JumpOffset03 = BUTTON_PRESSED_STEP;
        camera->RowIndex = BUTTON_PRESSED_ROW_INDEX;
    }
    camera->RowIndexPrev = 0;

    camera_subtract_scroll_offset(1);

    requeue_battle_object_oam((BattleObject *)camera);
    return (uintptr_t)camera;
}

/* e_beastSpStepScrollCheckAB_8136AE8(r5 = camera, r10 = toolkit) -> r5 */
Next e_beastSpStepScrollCheckAB_8136AE8(void) {
    R5 = camera_update_for_input(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutReapplyCrossLevels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_beast_out_cross_changes(u32 item, u32 flag, u32 variant);
/* generated wrapper: battle_beastOutApplyCrossChanges_813C06C calls its typed function apply_beast_out_cross_changes directly (C values, no guest registers) */
static inline void call_battle_beastOutApplyCrossChanges_813C06C(u32 item, u32 flag, u32 variant) {
    apply_beast_out_cross_changes(item, flag, variant);
}

enum {
    MAX_CROSS_LEVELS = 7,
    REAPPLY_CROSS_CHANGE_FLAG = 3 /* flag argument used when reapplying cross changes */
};

/* Scroll BG2 back by `decrement`, then reapply the beast-out cross changes for each level reached. */
void reapply_cross_levels(u32 decrement, SubMenu *beastOutState) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG2ScrollX -= decrement;

    /* Alternate the cross effect every eight frames. */
    u32 frame = *eToolkit.CurFramePtr;
    u32 phase = (frame >> 3) & 1;
    u32 levelCount = beastOutState->JumpOffset03 >> 2;
    if (levelCount > MAX_CROSS_LEVELS) {
        levelCount = MAX_CROSS_LEVELS;
    }

    /* Always apply the first level, even when the count is zero. */
    u32 level = 0;
    do {
        call_battle_beastOutApplyCrossChanges_813C06C(level, REAPPLY_CROSS_CHANGE_FLAG, phase);
        ++level;
    } while (level < levelCount);
}

Next battle_beastOutReapplyCrossLevels(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    reapply_cross_levels(R0, G(SubMenu, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── camera_subScrollOffset ── */
/* Scroll the camera back by `offset`: subtract it from BG2's horizontal scroll
 * in the render info. */
void camera_subtract_scroll_offset(u16 offset) {
    eToolkit.RenderInfoPtr->BG2ScrollX -= offset;
}

/* camera_subScrollOffset(r0 = offset) -> nothing.
 * r4-r7 and lr are preserved, so the adapter returns to the caller unchanged. */
Next camera_subScrollOffset(void) {
    camera_subtract_scroll_offset((u16)R0);
    RETURN_TO_CALLER();
}

/* ── copy_loadBackgroundChunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_copy_loadBackgroundChunk(u32 start_col, u32 start_row, u32 block_index,
                                                                     u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    CHUNK_BG_TILE_BLOCK = 3,  /* background tile block the chunks are drawn into */
    CHUNK_WIDTH_TILES = 0x20, /* a chunk spans the whole 32-tile block width */
    CHUNK_HEIGHT_TILES = 3
};

/* Copy one 32-wide background chunk's tile ids into the BG tile block.
 * chunk_index selects the chunk's tile ids from a table.
 * The chunk descriptor's byte at +0xF selects the vertical slot, which a byte
 * table turns into the destination row.
 * Returns the descriptor unchanged. */
SubMenu *load_background_chunk(u32 chunk_index, SubMenu *chunk) {
    u32 slot = chunk->FrameCounter;
    u32 start_row = dword_8136B9C[slot];
    u32 tile_ids = off_8136B90[chunk_index];

    call_CopyBackgroundTiles_copy_loadBackgroundChunk(0, start_row, CHUNK_BG_TILE_BLOCK, tile_ids, CHUNK_WIDTH_TILES,
                                                      CHUNK_HEIGHT_TILES);
    return chunk;
}

/* copy_loadBackgroundChunk(r0 = chunk index, r5 = chunk) -> r5 */
Next copy_loadBackgroundChunk(void) {
    /* register form: the original pushes r4 and pops it back after the
     * CopyBackgroundTiles call, so the adapter restores the entry value. */
    u32 entry_r4 = R4;
    R5 = (u32)(uintptr_t)load_background_chunk(R0, G(SubMenu, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutCall3005EbaByIndex_8136B74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_sub_8136B74(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

/* Look up a byte in the table at dword_8136B9C, indexed by the object's byte at +0xF,
 * then call bg_fillTilemapRect_3005EBA with fixed arguments. The original ignores the callee's result. */
void call_table_handler_battle_beastOutCall3005EbaByIndex_8136B74(SubMenu *object) {
    u32 index = LD8((u32)(uintptr_t)object + 0xF);
    u32 table_value = LD8(A_dword_8136B9C + index);
    call_call_sub_3005EBA_sub_8136B74(0, table_value, 3, 0, 0x20, 3);
}

/* battle_beastOutCall3005EbaByIndex_8136B74(r5 = object) -> r5 is left as the callee leaves it.
 * The original's pop restores r4-r7 to their entry values, so the adapter
 * saves r4 and r5 before the call and restores them afterwards. */
Next battle_beastOutCall3005EbaByIndex_8136B74(void) {
    SubMenu *object = G(SubMenu, R5);
    u32 saved_r4 = R4;
    call_table_handler_battle_beastOutCall3005EbaByIndex_8136B74(object);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── renderTextBoxToBg3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_renderTextBoxToBg3(u32 text_base, u32 entry_index, u32 work_buffer,
                                                                 u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                                 u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_renderTextBoxToBg3(u32 start_col, u32 start_row, u32 block_index,
                                                               u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Where the text box's glyphs are drawn, and where its tiles go on BG3. */
enum {
    TEXT_BOX_GLYPH_VRAM = 0x600B800,
    TEXT_BOX_COLUMNS = 10,
    TEXT_BOX_LINES = 3,
    TEXT_BOX_MAP_X = 0x12,
    TEXT_BOX_MAP_Y = 0xD,
    TEXT_BOX_SCREEN_BLOCK = 3,
    TEXT_BOX_WIDTH_TILES = 10,
    TEXT_BOX_HEIGHT_TILES = 6
};

/* Draw the text box on BG3: render the chosen entry of the text script into the
 * glyph tiles in VRAM, then place the box's block of tiles on the background map. */
void render_text_box_to_bg3(u32 entry_index) {
    call_renderTextGfx_8045F8C_renderTextBoxToBg3(A_eTextScript201D280, entry_index, A_byte_201B200,
                                                  TEXT_BOX_GLYPH_VRAM, TEXT_BOX_COLUMNS, TEXT_BOX_LINES,
                                                  A_textFontGlyphTiles_86A5D60, 0);

    call_CopyBackgroundTiles_renderTextBoxToBg3(TEXT_BOX_MAP_X, TEXT_BOX_MAP_Y, TEXT_BOX_SCREEN_BLOCK, A_byte_813565C,
                                                TEXT_BOX_WIDTH_TILES, TEXT_BOX_HEIGHT_TILES);
}

/* renderTextBoxToBg3(r0 = text script entry index) */
Next renderTextBoxToBg3(void) {
    /* register form: both calls take arguments in r4-r7, and the original restores the
     * caller's r4-r7 on exit, so the entry values are held here and written back. */
    const u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    render_text_box_to_bg3(R0);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_setByte2To4AndGetCellProgramId_8136BDC ── */
call_sub_8135F34_result navicust_program_for_cell(Rec_navicust_program_for_cell_cell *cell);

enum {
    SUBMENU_STATE_PROGRAM_LOOKUP = 4, /* jump offset stored before the program is looked up */
};

/* Set the submenu's jump offset, then look up and label the program of the selected list entry. */
void mark_cell_and_get_program_id(SubMenu *cell_ptr) {
    cell_ptr->JumpOffset02 = SUBMENU_STATE_PROGRAM_LOOKUP;
    navicust_program_for_cell((Rec_navicust_program_for_cell_cell *)cell_ptr);
}

/* navicust_setByte2To4AndGetCellProgramId_8136BDC(r5 = cell pointer) */
Next navicust_setByte2To4AndGetCellProgramId_8136BDC(void) {
    mark_cell_and_get_program_id(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_requeueOamEntry_8136BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline u32 call_battleObject_queueOamFromTableRow_811FAF4_sub_8136BE8(u32 coords, u32 packed, u32 row, u32 table,
                                                                             u32 extra_attr) {
    u32 left_r1 = packed;
    u32 result = queue_oam_from_table_row(coords, packed, row, G(u16, table), extra_attr, &left_r1);
    return result;
}

enum { OAM_BUDGET_LIMIT = 0x84 };

/* fixed sprite placement and attributes for the queued entry */
static const u32 ROW_SPRITE_ATTR01 = 0x00D80090;
static const u32 ROW_SPRITE_ATTR2 = 0x00010102;
static const u32 ROW_SPRITE_QUEUE_FLAGS = 0x40000000;

/* Re-queues one battle object's OAM entry from the shared table. Objects whose flags
 * are exactly "stop sprite update" plus the 0x20 flag are skipped while the shared OAM
 * budget byte is at or above its limit. The next table row returned by the queue call
 * is stored in the object. */
void requeue_battle_object_oam(BattleObject *object) {
    if (object->Flags == (OBJECT_FLAG_STOP_SPRITE_UPDATE | OBJECT_FLAG_UNK_20) && byte_2009390 >= OAM_BUDGET_LIMIT) {
        return;
    }

    /* this routine keeps its OAM table row index in the FuturePanelY byte */
    u32 row = object->FuturePanelY;

    object->FuturePanelY = call_battleObject_queueOamFromTableRow_811FAF4_sub_8136BE8(
        ROW_SPRITE_ATTR01, ROW_SPRITE_ATTR2, row, A_byte_8136844, ROW_SPRITE_QUEUE_FLAGS);
}

/* battleObject_requeueOamEntry_8136BE8(r5 = battle object) -> r5 (unchanged) */
Next battleObject_requeueOamEntry_8136BE8(void) {
    u32 object = R5;
    requeue_battle_object_oam(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_refreshPETNaviStats_8136C24 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_get_pet_navi_byte(u32 navi, u32 stat) {
    return find_curpet_navi_stats_byte(navi, stat).value;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_get_pet_navi_hword(u32 navi, u32 stat) {
    return get_cur_pet_navi_stats_hword(navi, stat).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_set_pet_navi_byte(u32 navi, u32 stat, u32 value) {
    store_cur_pet_navi_stats_byte(navi, stat, (u8)value);
}

NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
/* generated wrapper: SetCurPETNaviStatsHword calls its typed function set_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline void call_set_pet_navi_hword(u32 navi, u32 stat, u32 value) {
    set_cur_pet_navi_stats_hword(navi, stat, value);
}

u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_get_pet_navi_stats_index(u32 navi) {
    return get_navi_stats_index(navi);
}

void init_navi_by_side(u32 side, u32 navi_index);
/* generated wrapper: init_8013B4E calls its typed function init_navi_by_side directly (C values, no guest registers) */
static inline void call_init_pet_navi_stats(u32 stats_index, u32 flag) {
    init_navi_by_side(stats_index, flag);
}

/* Number of stat fields saved around the stats-init call. */
enum { NAVI_SAVED_STAT_COUNT = 17 };

/* The stat fields saved around the stats-init call, in the order they are read
 * and written back. Each entry is a field offset into a NaviStats record.
 * SAVED_NAVI_STAT_IS_HWORD marks the 16-bit fields; all others are bytes. */
static const u32 SAVED_NAVI_STAT_OFFSET[NAVI_SAVED_STAT_COUNT] = {
    0x0E, 0x21, 0x22, 0x3E, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x09, oNaviStats_CurHP, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B,
};

static const bool SAVED_NAVI_STAT_IS_HWORD[NAVI_SAVED_STAT_COUNT] = {
    false, false, false, true, false, false, false, false, false, false, true, false, false, false, false, false, false,
};

/*
 * Save the current PET Navi's stat block, run the stats-init routine,
 * then restore every stat so the navi keeps its battle values.
 */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void save_restore_pet_navi_stats(void) {
    u32 snap[NAVI_SAVED_STAT_COUNT];
    u32 i;

    /* Snapshot all PET Navi (index 0) stats into the local buffer. */
    for (i = 0; i < NAVI_SAVED_STAT_COUNT; i++) {
        if (SAVED_NAVI_STAT_IS_HWORD[i]) {
            snap[i] = call_get_pet_navi_hword(0, SAVED_NAVI_STAT_OFFSET[i]);
        } else {
            snap[i] = call_get_pet_navi_byte(0, SAVED_NAVI_STAT_OFFSET[i]);
        }
    }

    /* Run the per-navi stats initialization (e.g. apply equipment/Cross-Flavor). */
    u32 stats_index = call_get_pet_navi_stats_index(0);
    call_init_pet_navi_stats(stats_index, 0);

    /* Restore the saved stat block so the navi's battle values survive init. */
    for (i = 0; i < NAVI_SAVED_STAT_COUNT; i++) {
        if (SAVED_NAVI_STAT_IS_HWORD[i]) {
            call_set_pet_navi_hword(0, SAVED_NAVI_STAT_OFFSET[i], snap[i]);
        } else {
            call_set_pet_navi_byte(0, SAVED_NAVI_STAT_OFFSET[i], snap[i]);
        }
    }
}

Next battle_refreshPETNaviStats_8136C24(void) {
    save_restore_pet_navi_stats();
    RETURN_TO_CALLER();
}

/* ── pet_returnToPetMenu ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
CopyListResult process_copy_list(const CopyListEntry *entry);
void prepare_menu_on_return(void);
u32 reset_game_and_goto_main_state(void);

enum {
    WORK_AREA_BYTES = 0x10,     /* size of the scratch block cleared before the menu is rebuilt */
    RETURN_SUBMENU_INDEX = 0x28 /* submenu index set just before the game is reset */
};

/* Re-arm the two return event flags, clear the scratch block, load the menu
 * assets, rebuild the pet menu, then reset into main state 0x28. Returns what the reset returns. */
u32 pet_return_to_menu(void) {
    story_flag_set_from_immediate(0, EVENT_F4);
    story_flag_set_from_immediate(0, EVENT_F2);

    zero_fill_bytes_ZeroFillByByte(&byte_2009390, WORK_AREA_BYTES);

    /* The loader's leftover results are unused, so its pass-through values are 0. */
    process_copy_list(off_8136EC8);
    prepare_menu_on_return();

    eToolkit.SubmenuPtr->idx_00 = RETURN_SUBMENU_INDEX;

    return reset_game_and_goto_main_state();
}

/* register form: the original pushes r4-r7 and pops them from its stack on return,
 * and the final reset may change them, so the entry values are restored here
 * after the call. Nothing else in the adapter touches the guest registers. */
Next pet_returnToPetMenu(void) {
    u32 caller_r9 = R9, caller_r11 = R11;
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R1 = pet_return_to_menu();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    R9 = caller_r9, R11 = caller_r11;
    RETURN_TO_CALLER();
}

/* ── initCopyStatusData ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum {
    STATUS_DATA_SIZE = 0x20 /* bytes in the status data block */
};

/* Initialise the status data block from its stored template. */
static void copy_status_init_template(void) {
    copy_words_CopyWords(A_statusInitTemplate_86A5D20, A_unk_30019A0, STATUS_DATA_SIZE);
}

/* initCopyStatusData: no arguments, no results. */
Next initCopyStatusData(void) {
    u32 preserved = R3;
    copy_status_init_template();
    R3 = preserved;
    RETURN_TO_CALLER();
}
