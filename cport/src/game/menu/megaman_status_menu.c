/*
 * menu/megaman_status_menu.c
 * The MegaMan status screen.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── HandleMegaManStatusMenu8126B4C ── */
/* the handlers of off_8126B60 (typed functions, called directly) */
void pet_navi_scene_init(SubMenu *scene);
void update_pet_navi_display(SubMenu *menu, u32 sound_param);
void pet_menu_screen_tick(Rec_pet_menu_screen_tick_battle_state *menu);
/* Selectors of off_8126B60 (a byte offset; the ROM words, in order: 0x08126b6d, 0x08126cc1, 0x08126ff1). */
enum {
    RUN_BATTLE_PET_NAVI_DISPLAY_INIT_8126B6C = 0,
    RUN_BATTLE_PET_NAVI_DISPLAY_UPDATE_8126CC0 = 4,
    RUN_PET_MENU_SCREEN_TICK_8126FF0 = 8,
};

/* Look up the status-menu handler for the object's current state and run it.
 * The table is indexed by the raw state byte (not scaled by 4), as the original does. */
void run_status_menu_handler(BattleObject *battle_object, u32 sound_param) {
    u8 state = battle_object->Index;
    switch (state) {
    case RUN_BATTLE_PET_NAVI_DISPLAY_INIT_8126B6C:
        pet_navi_scene_init((SubMenu *)battle_object);
        break;
    case RUN_BATTLE_PET_NAVI_DISPLAY_UPDATE_8126CC0:
        update_pet_navi_display((SubMenu *)battle_object, sound_param);
        break;
    case RUN_PET_MENU_SCREEN_TICK_8126FF0:
        pet_menu_screen_tick((Rec_pet_menu_screen_tick_battle_state *)battle_object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf6dab5f0) */
        break;
    }
}

/* HandleMegaManStatusMenu8126B4C: inputs the menu's battle object; the handler's
 * results are left in the registers by the callee. */
Next HandleMegaManStatusMenu8126B4C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_status_menu_handler(G(BattleObject, R5), R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayInit_8126B6C ── */
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_palette_3001960(void);
void zero_fill_bg_tile_id_blocks(void);
u32 apply_overlay_palette(u32 entry_index);
void reset_records(u32 *flag_word);
void build_dispatch_table_and_init(void);
void raise_event_f7_if_any_flag_set(void);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
ElementFolderOutcome try_give_element_folder(u32 skip_check);
u32 run_script_from_top(u32 archive, u32 script_index);
void chatbox_or_eFlags2009F38(u32 bits);
void draw_pet_navi_intro(u32 render_context, u32 caller_context);
void draw_scene_section(GameState *state);
void render_chip_slots(SubMenu *submenu);
void copy_tile_block_from_struct(BattleState *battle_state);
void process_pet_navi_table(SubMenu *submenu);
void draw_chatbox_rows(SubMenu *box);
void draw_tile_block3_from_table(BattleObject *object);
void show_event163_progress(void);
void paint_map_event_tile_block(SubMenu *menu);
void copy_list_row_tiles(SubMenu *submenu);
navi_stats_pair navi_stats_lookup(void);
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    STATUS_SCREEN_OVERLAY_PALETTE = 0x1A,
    STATUS_SCREEN_LCD_CONTROL = 0x1F40,
    STATUS_SCREEN_RUNNING = 4,         /* JumpOffset01: the screen is set up */
    STATUS_SCREEN_SHOW_MESSAGE = 0x14, /* JumpOffset02: a message about the element folder is shown first */
    STATUS_SCREEN_NO_CURSOR = 0xFF,
    STATUS_SCREEN_PAGE_SCROLL = 0x1DA,
    STATUS_SCREEN_PIECES = 3,
    STATUS_SCREEN_FRAME_COUNTER = 2,
    STATUS_SCREEN_TEXT_KEPT = 2, /* TextParam: the navi's text stays as it is */
    STATUS_SCREEN_CHATBOX_FLAG = 0x40,
    STATUS_SPRITE_X_OFFSET = 0x38,
    STATUS_SPRITE_Y_OFFSET = 0x50,
    STATUS_SCREEN_FADE = 8,
    STATUS_SCREEN_FADE_FRAMES = 0x10,
    NAVI_STAT_09 = 0x09,
    NAVI_STAT_0B = 0x0B,
    NAVI_STAT_0C = 0x0C
};

/* Empty the screen's memory and set the background registers to their start values. */
static void reset_status_screen_display(void) {
    zero_fill_vram_zeroFillVRAM();
    zero_fill_palette_3001960();
    zero_fill_bg_tile_id_blocks();
    apply_overlay_palette(STATUS_SCREEN_OVERLAY_PALETTE);
    RenderInfo *render = eToolkit.RenderInfoPtr;
    render->LCDControl = STATUS_SCREEN_LCD_CONTROL;
    render->BG1ScrollX = 0;
    render->BG1ScrollY = 0;
    render->BG1ScrollXAlt = 0;
    render->BGScrollY2 = 0;
    render->BG2ScrollX = 0;
    render->BG3ScrollY = 0;
}

/* Set the screen's cursors and counters to their start values. */
static void reset_status_screen_fields(SubMenu *menu) {
    menu->SubStateOffset = 0;
    menu->YesNoCursor = 0;
    menu->TextParam = 0;
    menu->ExitFlags = 0;
    menu->EntryCount = 0;
    menu->CursorB = 0;
    menu->CursorA = 0;
    menu->ListTop = 0;
    menu->ListRow = 0;
    menu->Unk_1a = 0;
    menu->MenuFlags = 0;
    menu->Unk_1c = 0;
    menu->AnimArg = 0;
    menu->TileIndexHigh = 0;
    menu->CursorBPrev = STATUS_SCREEN_NO_CURSOR;
    menu->PageScrollPrev = STATUS_SCREEN_PAGE_SCROLL;
    menu->TileIndexLow = 1;
    menu->PieceXOrCount = STATUS_SCREEN_PIECES;
    anim_table_read_result entry = read_anim_table_byte(0, status_screen_tile_table);
    u32 tile_attribute = entry.index | entry.byte << 4;
    menu->RowIndexPrev = tile_attribute;
    menu->RowIndex = tile_attribute;
    menu->TileAttr48 = tile_attribute;
}

/* Copy the current navi's HP and the three stats that the screen shows. */
static void load_status_screen_navi(SubMenu *menu) {
    u32 navi = read_cur_pet_navi().navi;
    menu->CursorRow = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, CurHP)).value;
    menu->Unk_36 = get_cur_pet_navi_stats_hword(navi, offsetof(NaviStats, MaxHP)).value;
    menu->PetSlot = find_curpet_navi_stats_byte(read_cur_pet_navi().navi, NAVI_STAT_09).value;
    menu->ByteTimer = find_curpet_navi_stats_byte(read_cur_pet_navi().navi, NAVI_STAT_0B).value;
    menu->Unk_16 = find_curpet_navi_stats_byte(read_cur_pet_navi().navi, NAVI_STAT_0C).value;
    /* the original tests the navi and EVENT_163 here, but all paths store the same value */
    menu->FrameCounter = STATUS_SCREEN_FRAME_COUNTER;
}

/* Start the screen's first text: the message of the element folder check if it has one, else the navi's usual text. */
static void start_status_screen_text(SubMenu *menu) {
    ElementFolderOutcome folder = try_give_element_folder(0);
    if (folder.code != 0) {
        menu->JumpOffset02 = STATUS_SCREEN_SHOW_MESSAGE;
        run_script_from_top(A_eTextScript201BF20, folder.code);
    } else if (menu->TextParam != STATUS_SCREEN_TEXT_KEPT) {
        run_script_from_top(A_eTextScript201BF20, 0);
    }
    chatbox_or_eFlags2009F38(STATUS_SCREEN_CHATBOX_FLAG);
}

/* Set up MegaMan's status screen: display, fields, text, background pieces and sprites, then fade it in. */
void pet_navi_scene_init(SubMenu *scene) {
    u32 flag_word = 0;
    reset_status_screen_display();
    scene->JumpOffset01 = STATUS_SCREEN_RUNNING;
    scene->JumpOffset02 = 0;
    reset_records(&flag_word);
    build_dispatch_table_and_init();
    raise_event_f7_if_any_flag_set();
    reset_status_screen_fields(scene);
    load_status_screen_navi(scene);
    start_status_screen_text(scene);

    draw_pet_navi_intro((uintptr_t)scene, A_eToolkit);
    draw_scene_section((GameState *)scene);
    render_chip_slots(scene);
    copy_tile_block_from_struct((BattleState *)scene);
    process_pet_navi_table(scene);
    draw_chatbox_rows(scene);
    draw_tile_block3_from_table((BattleObject *)scene);
    show_event163_progress();
    paint_map_event_tile_block(scene);
    copy_list_row_tiles(scene);

    navi_stats_pair position = navi_stats_lookup();
    scene->TransferPosition = position.x + STATUS_SPRITE_X_OFFSET;
    scene->PieceShapePtr = position.y + STATUS_SPRITE_Y_OFFSET;
    walk_emotion_records(status_screen_sprite_records, 0, 0);
    set_screen_fade(STATUS_SCREEN_FADE, STATUS_SCREEN_FADE_FRAMES, 0);
}

/* battle_petNaviDisplayInit_8126B6C(r5 = menu) */
Next battle_petNaviDisplayInit_8126B6C(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    pet_navi_scene_init(G(SubMenu, menu));
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayUpdate_8126CC0 ── */
void fade_chatbox_guard(Chatbox *chatbox, BattleObject *obj);
ValueListState cursor_move_and_dispatch(SubMenu *menu, u32 exit_sound_param, ValueListState list);
void mark_suspend_during_fade(SubMenu *menu);
NextCmdResult wait_for_screen_fade(SubMenu *cmd);
void slideStepToSelection(SubMenu *menu);
NaviDisplayStepResult advance_navi_display_after_fade(SubMenu *menu, u32 fade_slot);
u32 clear_while_screen_fade(Rec_clear_while_screen_fade_state *state);
u32 save_dialog_wait_for_fade(SubMenu *menu);
u32 save_dialog_start_script(SubMenu *menu, u32 previous_script);
void run_all_update_handlers(void);
u32 calc_entry_address(SubMenu *obj);
u32 set_object_sprite_position(u32 x, u32 y, u32 slot, u32 current_value);
u32 set_position_by_struct_index(u32 x, u32 y, u32 structIndex, u32 callerValue);
void set_sprite_coords_if_found(u32 x, u32 y, u32 sprite_id);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
bool pet_navi_active(void);
void registry_set_entry_status(u32 key, u32 flag);
void set_object_state_byte(u32 enable_flag, u32 object_id);
void store_status_byte(u32 flag, u32 target);
EStructLastValues update_estruct_sprites(void);
void build_bcd_tilemap(u16 *tile_map, u32 val1, u32 val2, u32 base_id, u32 bg_j, u32 bg_i);
void copy_list_row_tiles(SubMenu *submenu);
void draw_scene_section(GameState *state);
void copy_tile_block_from_struct(BattleState *battle_state);
void draw_chatbox_rows(SubMenu *box);
void draw_tile_block3_from_table(BattleObject *object);
void show_event163_progress(void);
void paint_map_event_tile_block(SubMenu *menu);
void draw_battle_chip_cursor_oam(SubMenu *cursor);

/* Selectors of off_8126DC0 (a byte offset; the ROM words, in order: 0x08126df9, 0x08126e11, 0x08126e89, 0x08126ea5, 0x08126ec1, 0x08126f41, 0x08126f95, 0x08126fa9, 0x08126fc5). */
enum {
    STATUS_STATE_FADE_IN = 0x00,
    STATUS_STATE_MOVE_CURSOR = 0x04,
    STATUS_STATE_LEAVE = 0x08,
    STATUS_STATE_CHANGE_SCREEN = 0x0C,
    STATUS_STATE_SLIDE = 0x10,
    STATUS_STATE_MESSAGE = 0x14,
    STATUS_STATE_CLEAR_AFTER_FADE = 0x18,
    STATUS_STATE_SAVE_FADE = 0x1C,
    STATUS_STATE_SAVE_TEXT = 0x20
};
enum {
    NAVI_SPRITE = 0, /* sprite slots of the screen */
    CURSOR_SPRITE = 1,
    SHADOW_SPRITE = 5,
    STATUS_CURSOR_STEP = 8, /* pixels */
    NAVI_STAT_0E = 0x0E,
    NAVI_STAT_0E_EMPTY = 0xFF,
    HP_TILES_NORMAL = 0x81E0, /* map entries of the HP digits, by palette */
    HP_TILES_LOW = 0x91E0,
    HP_TILE_ROW = 2
};

/* Run the handler of the screen's state. */
static void run_status_screen_state(SubMenu *menu, u32 sound_param) {
    switch (menu->JumpOffset02) {
    case STATUS_STATE_FADE_IN:
        fade_chatbox_guard((Chatbox *)menu, (BattleObject *)menu);
        break;
    case STATUS_STATE_MOVE_CURSOR:
        cursor_move_and_dispatch(menu, sound_param, (ValueListState){0, 0});
        break;
    case STATUS_STATE_LEAVE:
        mark_suspend_during_fade(menu);
        break;
    case STATUS_STATE_CHANGE_SCREEN:
        wait_for_screen_fade(menu);
        break;
    case STATUS_STATE_SLIDE:
        slideStepToSelection(menu);
        break;
    case STATUS_STATE_MESSAGE:
        advance_navi_display_after_fade(menu, 0);
        break;
    case STATUS_STATE_CLEAR_AFTER_FADE:
        clear_while_screen_fade((Rec_clear_while_screen_fade_state *)menu);
        break;
    case STATUS_STATE_SAVE_FADE:
        save_dialog_wait_for_fade(menu);
        break;
    case STATUS_STATE_SAVE_TEXT:
        save_dialog_start_script(menu, 0);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Move the navi, its shadow and the cursor to where the scrolled screen has them. */
static void place_status_screen_sprites(SubMenu *menu) {
    u32 navi_y = menu->PieceShapePtr;
    set_object_sprite_position(calc_entry_address(menu), navi_y, NAVI_SPRITE, 0);
    set_position_by_struct_index(calc_entry_address(menu), menu->PieceShapePtr, SHADOW_SPRITE, 0);
    u32 cursor_x = (s8)menu->YesNoCursor * STATUS_CURSOR_STEP + menu->TransferPosition;
    set_sprite_coords_if_found(cursor_x, menu->PieceShapePtr, CURSOR_SPRITE);
}

/* Show the navi with its shadow if there is one in the PET, and the cursor if the navi's stat 0x0E is empty. */
static void show_status_screen_sprites(void) {
    bool stat_empty = find_curpet_navi_stats_byte(read_cur_pet_navi().navi, NAVI_STAT_0E).value == NAVI_STAT_0E_EMPTY;
    bool navi_present = pet_navi_active();
    registry_set_entry_status(NAVI_SPRITE, navi_present);
    set_object_state_byte(navi_present, SHADOW_SPRITE);
    store_status_byte(stat_empty && pet_navi_active(), CURSOR_SPRITE);
}

/* Draw the navi's HP, or 0 when there is no navi in the PET; with another palette at a quarter of the maximum or below. */
static void draw_navi_hp(const SubMenu *menu) {
    u32 current_hp = 0;
    u32 max_hp = 0;
    u32 tiles = HP_TILES_NORMAL;
    if (pet_navi_active()) {
        current_hp = menu->CursorRow;
        max_hp = menu->Unk_36;
        if (max_hp >> 2 >= current_hp) {
            tiles = HP_TILES_LOW;
        }
    }
    build_bcd_tilemap(status_screen_tile_map, current_hp, max_hp, tiles, (s8)menu->YesNoCursor + 1, HP_TILE_ROW);
}

/* One frame of MegaMan's status screen: run its state, then update the sprites and draw the pieces again. */
void update_pet_navi_display(SubMenu *menu, u32 sound_param) {
    menu->PaletteStep = menu->YesNoCursor;
    run_status_screen_state(menu, sound_param);
    run_all_update_handlers();
    place_status_screen_sprites(menu);
    show_status_screen_sprites();
    update_estruct_sprites();
    draw_navi_hp(menu);
    copy_list_row_tiles(menu);
    draw_scene_section((GameState *)menu);
    copy_tile_block_from_struct((BattleState *)menu);
    draw_chatbox_rows(menu);
    draw_tile_block3_from_table((BattleObject *)menu);
    show_event163_progress();
    paint_map_event_tile_block(menu);
    draw_battle_chip_cursor_oam(menu);
}

/* battle_petNaviDisplayUpdate_8126CC0(r2 = sound parameter, r5 = menu) */
Next battle_petNaviDisplayUpdate_8126CC0(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    update_pet_navi_display(G(SubMenu, menu), R2);
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_fadeGuardThenRunState_8126DF8 ── */
/* Chatbox constants: the EFlag bit cleared when hiding, and the hidden state value. */
enum {
    CHATBOX_FADE_EFLAG_MASK = 0x40,
    CHATBOX_STATE_HIDDEN = 4,
};

u32 screen_fade_active_flag(void);
u32 clear_eflags_bits(u32 mask);
NextCmdResult dispatch_next_cmd(BattleObject *obj);

/* Unless the first screen fade slot's active flag reads 1, clear the chatbox EFlag and mark the
 * chatbox hidden. In every case, then queue the next command. */
void fade_chatbox_guard(Chatbox *chatbox, BattleObject *obj) {
    if (screen_fade_active_flag() != 1) {
        clear_eflags_bits(CHATBOX_FADE_EFLAG_MASK);
        chatbox->CurrLine = CHATBOX_STATE_HIDDEN; /* chatbox state byte: hidden */
    }
    dispatch_next_cmd(obj);
}

/* chatbox_fadeGuardThenRunState_8126DF8(r5 = chatbox struct ptr, also handed to the command dispatcher) */
Next chatbox_fadeGuardThenRunState_8126DF8(void) {
    fade_chatbox_guard(G(Chatbox, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_cursorMoveAndDispatchNext_8126E10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_battle_cursorMoveAndDispatchNext_8126E10(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 sound_param);
u32 battle_menu_open_fade(SubMenu *menu);
CursorMove move_cursor_left_right(u32 keys, u32 count, u32 flags, u32 index);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
NextCmdResult dispatch_next_cmd(BattleObject *obj);

enum {
    CURSOR_ON_VALUE_LIST = 1, /* horizontal cursor position whose list takes up/down input */
    CURSOR_IGNORES_LOCK = 2,  /* horizontal cursor position that can move even without the chatbox flag */
    EXIT_MENU_SELECTION = 8,  /* selection confirmed when leaving with Start+B */
    CHATBOX_FLAG_MENU_CHANGED = 0x40,
    CHATBOX_FLAG_CURSOR_ENABLED = 0x80,
    CURSOR_MOVE_OPTIONS_battle_cursorMoveAndDispatchNext_8126E10 = 2, /* option bits of the left/right cursor mover */
    VALUE_LIST_OPTIONS = 0x44,                                        /* option bits of the scrolling list handler */
    SUBMENU_STEP_CURSOR_MOVED = 0x10 /* submenu step that follows a horizontal cursor move */
};

/* Reads the low-sensitivity held buttons through the toolkit's joypad pointer. */
static u16 joypad_held_low_sensitivity(void) {
    return eToolkit.JoypadPtr->LowSensitivityHeld;
}

/* Handles Start+B (leave the menu), left/right cursor moves, the
 * value list cursor adjustment, and finally dispatches the next command. */
ValueListState cursor_move_and_dispatch(SubMenu *menu, u32 exit_sound_param, ValueListState list) {
    /* True when the value list may still take this frame's input. */
    bool check_cursor_position = false;

    if (!call_IsButtonPressed_battle_cursorMoveAndDispatchNext_8126E10(JOYPAD_START | JOYPAD_B)) {
        /* Start+B: leave the menu and fade out. */
        submenu_confirm_exit_and_fade(EXIT_MENU_SELECTION, menu, exit_sound_param);
        call_chatbox_set_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(CHATBOX_FLAG_MENU_CHANGED);
        check_cursor_position = true;
    } else if (menu->TextParam == CURSOR_IGNORES_LOCK ||
               !call_chatbox_mask_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(CHATBOX_FLAG_CURSOR_ENABLED)) {
        /* Cursor navigation is allowed here. */
        if (battle_menu_open_fade(menu) == 0) {
            u16 held = joypad_held_low_sensitivity();
            u8 item_count = menu->FrameCounter;
            u8 position = menu->TextParam;
            CursorMove move = move_cursor_left_right(
                held, item_count, CURSOR_MOVE_OPTIONS_battle_cursorMoveAndDispatchNext_8126E10, position);

            /* Remember the previous cursor value, then store the new one if it changed. */
            u8 old_cursor = menu->TextParam;
            menu->ExitFlags = old_cursor;
            if (move.index != old_cursor) {
                menu->TextParam = move.index;
                play_sound_effect(SOUND_SELECT_7A, move.wrap_or_sound);
                menu->JumpOffset02 = SUBMENU_STEP_CURSOR_MOVED;
                call_chatbox_set_eFlags2009F38_battle_cursorMoveAndDispatchNext_8126E10(CHATBOX_FLAG_MENU_CHANGED);
            } else {
                check_cursor_position = true;
            }
        }
    } else {
        check_cursor_position = true;
    }

    /* With the cursor on the value list, let the list handle the input. */
    if (check_cursor_position && menu->TextParam == CURSOR_ON_VALUE_LIST) {
        u16 held = joypad_held_low_sensitivity();
        MenuCursorResult adjust = adjust_menu_cursor(held, VALUE_LIST_OPTIONS, 0, 0, (u8 *)menu);
        list.last_row = adjust.lastRow;
        list.wrap = adjust.wrap;
    }

    /* Always finish by dispatching the next battle command. */
    dispatch_next_cmd((BattleObject *)menu);
    return list;
}

/* Thin adapter: the typed function does all the work. */
Next battle_cursorMoveAndDispatchNext_8126E10(void) {
    u32 saved = R4;
    u32 object = R5;
    ValueListState out = cursor_move_and_dispatch(G(SubMenu, object), R2, (ValueListState){R9, R12});
    R4 = saved;
    R5 = object;
    R9 = out.last_row;
    R12 = out.wrap;
    RETURN_TO_CALLER();
}

/* ── battle_markSuspendDuringFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_markSuspendDuringFade(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

NextCmdResult dispatch_next_cmd(BattleObject *obj);

enum {
    SUSPEND_FLAG = 1,         /* bit of the flag word that marks the suspend */
    JUMP_OFFSET_SUSPENDED = 8 /* command step entered once suspended */
};

/* Command step: when no screen fade is running, set the suspend flag and move
 * to the suspended step. In every case, continue with the next command. */
void mark_suspend_during_fade(SubMenu *menu) {
    bool fade_active = call_IsScreenFadeActive_battle_markSuspendDuringFade();

    if (!fade_active) {
        /* the flag is set through the whole word that starts at this member */
        u32 *flags = (u32 *)&menu->SubStateOffset;

        *flags |= SUSPEND_FLAG;
        menu->JumpOffset01 = JUMP_OFFSET_SUSPENDED;
    }

    dispatch_next_cmd((BattleObject *)menu);
}

/* battle_markSuspendDuringFade(r5 = object) */
Next battle_markSuspendDuringFade(void) {
    mark_suspend_during_fade(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_cmdWaitForScreenFade ── */
enum {
    CMD_FLAG_WAITING = 1 << 1,     /* the command is stalled on the screen fade */
    CMD_STATE_WAITING_FOR_FADE = 8 /* state while the fade is running */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_battle_cmdWaitForScreenFade(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

NextCmdResult dispatch_next_cmd(BattleObject *obj);

/* battle_cmdWaitForScreenFade: while the screen fade is running, mark the
 * command as waiting and set its state to match. Either way, hand off to the
 * next battle command dispatcher. */
NextCmdResult wait_for_screen_fade(SubMenu *cmd) {
    if (!call_IsScreenFadeActive_battle_cmdWaitForScreenFade()) { /* a fade is in progress */
        /* the flags are a whole word, starting at the byte the header names */
        u32 *flags = (u32 *)&cmd->SubStateOffset;

        *flags |= CMD_FLAG_WAITING;
        cmd->JumpOffset01 = CMD_STATE_WAITING_FOR_FADE;
    }
    return dispatch_next_cmd((BattleObject *)cmd);
}

/* battle_cmdWaitForScreenFade (08126EA4).
 * Flags and result registers come from the dispatcher call, as in the original. */
Next battle_cmdWaitForScreenFade(void) {
    R6 = wait_for_screen_fade(G(SubMenu, R5)).extra_attr;
    R7 = A_dword_81268F8;
    RETURN_TO_CALLER();
}

/* ── submenu_stepSlideToSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_submenu_stepSlideToSelection(u32 mask) {
    clear_eflags_bits(mask);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_submenu_stepSlideToSelection(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 hide_chatbox_visible(void);
ElementFolderOutcome try_give_element_folder(u32 skip_check);
void run_submenu_text_script(u32 script_index);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

enum {
    SLIDE_SPEED = 2,             /* slide units per frame */
    STATE_SLIDE_DONE = 4,        /* menu state once the slide has landed */
    SELECTION_HIDES_CHATBOX = 2, /* selection that only hides the chatbox */
    CHATBOX_FLAG_CLEARED_ON_LANDING = 0x40,
    CHATBOX_FLAG_SKIPS_FOLDER = 0x80, /* when set, no element folder check or script */
    CLEAR_AREA_TOP = 2,
    CLEAR_AREA_WIDTH = 32,
    UPPER_CLEAR_BACKGROUND = 2,
    UPPER_CLEAR_HEIGHT = 13,
    LOWER_CLEAR_BACKGROUND = 3,
    LOWER_CLEAR_HEIGHT = 10
};

/* Runs the action for the selection the slide has just reached. */
static void runArrivedSelection(SubMenu *menu) {
    call_chatbox_clear_eFlags2009F38_submenu_stepSlideToSelection(CHATBOX_FLAG_CLEARED_ON_LANDING);

    if (menu->TextParam == SELECTION_HIDES_CHATBOX) {
        hide_chatbox_visible();
        return;
    }

    if (!call_chatbox_mask_eFlags2009F38_submenu_stepSlideToSelection(CHATBOX_FLAG_SKIPS_FOLDER)) {
        return;
    }

    /* Try to hand out the element folder. The result code picks the script (0 if the code is 0). */
    ElementFolderOutcome outcome = try_give_element_folder(0);
    run_submenu_text_script(outcome.code);
}

/* Moves the menu's slide one step toward its target. When it reaches the stop
 * for the current selection, runs that selection's action and marks the slide
 * as finished. Always clears the two background areas. */
void slideStepToSelection(SubMenu *menu) {
    s32 slide = (s8)menu->YesNoCursor; /* signed slide position */
    u32 selection = menu->TextParam;   /* selection currently shown */
    u32 target = menu->ExitFlags;      /* selection being moved to */

    if (target < selection) {
        slide -= SLIDE_SPEED;
    } else {
        slide += SLIDE_SPEED;
    }
    menu->YesNoCursor = slide;

    /* Stop offsets per selection: 0 -> 0, 1 -> -32, 2 -> -64. */
    if (byte_8126F34[selection] == slide) {
        runArrivedSelection(menu);
        /* The menu pointer is taken to survive the text script, as the game's store here expects. */
        menu->JumpOffset02 = STATE_SLIDE_DONE;
    }

    fill_background_rect(0, CLEAR_AREA_TOP, UPPER_CLEAR_BACKGROUND, 0, CLEAR_AREA_WIDTH, UPPER_CLEAR_HEIGHT);
    fill_background_rect(0, CLEAR_AREA_TOP, LOWER_CLEAR_BACKGROUND, 0, CLEAR_AREA_WIDTH, LOWER_CLEAR_HEIGHT);
}

Next submenu_stepSlideToSelection(void) {
    /* The original restores r4 to r7; callees may leave them different. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    slideStepToSelection(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── pet_naviDisplayStepAfterFade_8126F40 ── */
u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_sub_8126F40(u32 mask) {
    clear_eflags_bits(mask);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct {
    bool z;
    bool n;
} call_chatbox_mask_eFlags2009F38_result_sub_8126F40;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_sub_8126F40 call_chatbox_mask_eFlags2009F38_sub_8126F40(
    u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_sub_8126F40){result == 0, (s32)result < 0};
}

u32 hide_chatbox_visible(void);
typedef struct {
    bool z;
    bool n;
} call_chatbox_8040818_result_sub_8126F40;
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline call_chatbox_8040818_result_sub_8126F40 call_chatbox_8040818_sub_8126F40(void) {
    u32 result = hide_chatbox_visible();
    return (call_chatbox_8040818_result_sub_8126F40){result == 0, (s32)result < 0};
}

u32 screen_fade_active_flag(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 run_script_from_top(u32 archive, u32 script_index);

enum {
    FADE_SLOT_RUNNING = 1,       /* screen fade slot flag while the fade is in progress */
    CHATBOX_FLAG_CLEARED = 0x40, /* chatbox event flag dropped once the fade is over */
    CHATBOX_FLAG_AWAITED = 0x08, /* chatbox event flag this step waits for */
    PENDING_FADE_OUT = 0x1010,   /* halfword value that closes the display with a fade */
    CLOSING_FADE_TYPE = 0x0C,
    CLOSING_FADE_STEP = 0x10,
    MENU_STEP_FOLLOW_UP = 0x04,
    MENU_STEP_FADING_OUT = 0x18,
    TEXT_PARAM_HIDE_ONLY = 2, /* close the chatbox without a follow-up script */
    FOLLOW_UP_SCRIPT = 0,     /* script of eTextScript201BF20 */
};

/* What this step leaves behind: carry and overflow (after the script runner they are the ones
 * it left) and the result of the screen fade, all zero when no fade was started */

/* Once the screen fade is over and the awaited chatbox flag is set, advance the PET navi display:
 * either fade the screen and hide the chatbox, or hide it / run the follow-up text script. */
NaviDisplayStepResult advance_navi_display_after_fade(SubMenu *menu, u32 fade_slot) {
    u32 fade_flag = screen_fade_active_flag();
    /* carry and overflow of comparing the fade flag with "running" */
    bool fade_carry = fade_flag >= FADE_SLOT_RUNNING;
    bool fade_overflow = (((fade_flag ^ FADE_SLOT_RUNNING) & (fade_flag ^ (fade_flag - FADE_SLOT_RUNNING))) >> 31) != 0;
    if (fade_flag == FADE_SLOT_RUNNING) {
        return (NaviDisplayStepResult){.carry = fade_carry, .overflow = fade_overflow};
    }

    call_chatbox_clear_eFlags2009F38_sub_8126F40(CHATBOX_FLAG_CLEARED);
    call_chatbox_mask_eFlags2009F38_result_sub_8126F40 ready =
        call_chatbox_mask_eFlags2009F38_sub_8126F40(CHATBOX_FLAG_AWAITED);
    if (ready.z) {
        return (NaviDisplayStepResult){.carry = fade_carry, .overflow = fade_overflow};
    }

    if (menu->TileIndexHigh == PENDING_FADE_OUT) {
        ScreenFadeResult started = set_screen_fade(CLOSING_FADE_TYPE, CLOSING_FADE_STEP, fade_slot);
        menu->JumpOffset02 = MENU_STEP_FADING_OUT;
        call_chatbox_8040818_sub_8126F40();

        bool carry = started.cmpLhs >= started.cmpRhs;
        bool overflow =
            (((started.cmpLhs ^ started.cmpRhs) & (started.cmpLhs ^ (started.cmpLhs - started.cmpRhs))) >> 31) != 0;
        return (NaviDisplayStepResult){.carry = carry, .overflow = overflow, .fade = started};
    }

    menu->JumpOffset02 = MENU_STEP_FOLLOW_UP;
    if (menu->TextParam == TEXT_PARAM_HIDE_ONLY) {
        call_chatbox_8040818_sub_8126F40();
        /* carry and overflow of the equal text parameter compare */
        return (NaviDisplayStepResult){.carry = true};
    }

    run_script_from_top(A_eTextScript201BF20, FOLLOW_UP_SCRIPT);
    return (NaviDisplayStepResult){.ran_script = true};
}

/* pet_naviDisplayStepAfterFade_8126F40(r5 = submenu state) -> c, v */
Next pet_naviDisplayStepAfterFade_8126F40(void) {
    R3 = 0; /* as the screen fade check leaves it */
    NaviDisplayStepResult result = advance_navi_display_after_fade(G(SubMenu, R5), R3);
    R2 = (result.fade.fade_params & result.fade.done_mask) | (R2 & ~result.fade.done_mask);
    cpu.c = result.carry | (result.ran_script & CARRY_FLAG());
    cpu.v = result.overflow | (result.ran_script & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── t3_clearWhileScreenFade ── */
u32 screen_fade_active_flag(void);

/* Clear the three state bytes unless the first screen fade slot's flag reads 1. */
u32 clear_while_screen_fade(Rec_clear_while_screen_fade_state *state) {
    u32 fade_flag = screen_fade_active_flag();

    if (fade_flag != 1) {
        state->unk_01 = 0;
        state->unk_02 = 0;
        state->unk_03 = 0;
    }
    return fade_flag;
}

Next t3_clearWhileScreenFade(void) {
    u32 fade_flag = clear_while_screen_fade(G(Rec_clear_while_screen_fade_state, R5));
    RETURN_TO_CALLER();
}

/* ── pet_saveDialogUpdate ── */
u32 screen_fade_active_flag(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
u32 clear_eflags_bits(u32 mask);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
void run_submenu_text_script(u32 script_index);

enum {
    SAVE_CHATBOX_REQUEST_FLAG = 0x8, /* chatbox flag that starts the save dialog */
    SAVE_CHATBOX_CLEAR_FLAG = 0x40,  /* chatbox flag cleared before the save script runs */
    SAVE_DIALOG_NEXT_STEP = 0x14,
    SAVE_SCRIPT_NORMAL = 0x35,
    SAVE_SCRIPT_COMM_SAVE_DISABLED = 0x39,
};

/* Unless the screen fade check reports active, reset the submenu's step bytes.
 * Returns the fade flag while waiting, 0 after the reset. */
u32 save_dialog_wait_for_fade(SubMenu *menu) {
    u32 fade_active = screen_fade_active_flag();

    if (fade_active == 1) {
        return fade_active;
    }

    menu->JumpOffset01 = 0;
    menu->JumpOffset02 = 0;
    menu->JumpOffset03 = 0;
    return 0;
}

/* When the chatbox raises the request flag, clear the other chatbox flag, advance the
 * dialog and run the save text script (a different one if saving is disabled during
 * PET comm). Returns the script that was run, else previous_script unchanged. */
u32 save_dialog_start_script(SubMenu *menu, u32 previous_script) {
    EventFlagByte comm_save_disabled;
    u32 script;

    if (chatbox_mask_eFlags(SAVE_CHATBOX_REQUEST_FLAG) == 0) {
        return previous_script;
    }

    clear_eflags_bits(SAVE_CHATBOX_CLEAR_FLAG);
    menu->JumpOffset02 = SAVE_DIALOG_NEXT_STEP;

    script = SAVE_SCRIPT_NORMAL;
    comm_save_disabled =
        story_flag_test_from_immediate(EVENT_PET_COMM_SAVE_DISABLED >> 8, EVENT_PET_COMM_SAVE_DISABLED & 0xFF);
    if ((comm_save_disabled.value & comm_save_disabled.mask) != 0) {
        script = SAVE_SCRIPT_COMM_SAVE_DISABLED;
    }

    run_submenu_text_script(script);
    return script;
}

/* pet_saveDialogUpdate(r5 = submenu state) */
Next pet_saveDialogUpdate(void) {
    R0 = save_dialog_wait_for_fade(G(SubMenu, R5));
    SET_FLAGS_NZ(0); /* Z set, N clear on both paths */
    RETURN_TO_CALLER();
}

/* loc_8126FC4(r5 = submenu state); r6 is left holding the script that was run */
Next loc_8126FC4(void) {
    R6 = save_dialog_start_script(G(SubMenu, R5), R6);
    RETURN_TO_CALLER();
}

/* ── pet_menuScreenTick_8126FF0 ── */
void run_all_update_handlers(void);
bool pet_navi_active(void);
void set_object_state_byte(u32 enable_flag, u32 object_id);
EStructLastValues update_estruct_sprites(void);
NextCmdResult dispatch_next_cmd(BattleObject *obj);
void draw_battle_chip_cursor_oam(SubMenu *cursor);
u32 screen_fade_active_flag(void);
u32 clear_eflags_bits(u32 mask);
void reset_comm_hardware(void);
void reset_entity_records(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
u32 hide_chatbox_visible(void);
void zero_fill_by_word(u32 dest, u32 size);
u32 pet_menuExitToMap(void);

enum {
    NAVI_RECORD_ID = 5, /* record stamped when the PET navi is not present */
    SCREEN_FADE_RUNNING_pet_menuScreenTick_8126FF0 = 1,
    CHATBOX_DIALOGUE_STATE_FLAG = 0x40,
    PET_EVENT_FLAG_GROUP = 0x17,  /* event flag 0x1713, high byte */
    PET_EVENT_FLAG_NUMBER = 0x13, /* event flag 0x1713, low byte */
    CHOICE_FIRST = 1,
    CHOICE_SECOND = 2,
    MENU_STATE_FIRST_CHOICE = 0x24,
    MENU_STATE_SECOND_CHOICE = 0x2C,
    SUBMENU_BLOCK_SIZE = 0x80
};

/* One tick of the pet-menu screen: update entities, draw the menu and, once the
 * screen fade is no longer running, act on the dialogue choice or exit to the map.
 * The menu block's first byte receives the next menu state; its word of choice
 * flags has bit 0 = first choice, bit 1 = second choice, neither = backed out. */
void pet_menu_screen_tick(Rec_pet_menu_screen_tick_battle_state *menu) {
    run_all_update_handlers();

    if (!pet_navi_active()) {
        set_object_state_byte(0, NAVI_RECORD_ID);
    }

    update_estruct_sprites();
    dispatch_next_cmd((BattleObject *)menu);
    draw_battle_chip_cursor_oam((SubMenu *)menu);

    if (screen_fade_active_flag() == SCREEN_FADE_RUNNING_pet_menuScreenTick_8126FF0) {
        return;
    }

    clear_eflags_bits(CHATBOX_DIALOGUE_STATE_FLAG);
    reset_comm_hardware();
    reset_entity_records();
    story_flag_clear_from_immediate(PET_EVENT_FLAG_GROUP, PET_EVENT_FLAG_NUMBER);

    u32 choice_flags = menu->unk_0C;
    u8 next_state;

    if (choice_flags & CHOICE_FIRST) {
        next_state = MENU_STATE_FIRST_CHOICE;
    } else if (choice_flags & CHOICE_SECOND) {
        next_state = MENU_STATE_SECOND_CHOICE;
    } else {
        /* Neither choice: the user backed out, return to the map */
        pet_menuExitToMap();
        return;
    }

    hide_chatbox_visible();
    clear_eflags_bits(CHATBOX_DIALOGUE_STATE_FLAG);

    /* Clear the submenu block, then record the chosen state */
    zero_fill_by_word((uintptr_t)eToolkit.SubmenuPtr, SUBMENU_BLOCK_SIZE);
    menu->unk_00 = next_state;
}

/* pet_menuScreenTick_8126FF0(r5 = menu block) */
Next pet_menuScreenTick_8126FF0(void) {
    u32 menu = R5, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    pet_menu_screen_tick(G(Rec_pet_menu_screen_tick_battle_state, R5));
    R5 = menu, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayDrawRowTiles_8127060 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Tile positions and sizes (in tiles) of the backdrop and the four panels drawn over it. */
enum {
    BACKDROP_TILE_BLOCK = 1,
    BACKDROP_WIDTH = 30,
    BACKDROP_HEIGHT = 20,

    PANEL_TILE_BLOCK = 2,
    PANEL_ROW = 2,
    LAST_PANEL_ROW = 4,

    FIRST_PANEL_COLUMN = 15,
    SECOND_PANEL_COLUMN = 34,
    THIRD_PANEL_COLUMN = 48,
    LAST_PANEL_COLUMN = 1,

    WIDE_PANEL_WIDTH = 14,
    THIRD_PANEL_WIDTH = 13,
    LAST_PANEL_WIDTH = 12,
    PANEL_HEIGHT = 10,
    LAST_PANEL_HEIGHT = 8
};

/* Draw the full-screen backdrop, then four panels whose columns are shifted by the
 * submenu's signed column offset (re-read before each panel). */
void copy_list_row_tiles(SubMenu *submenu) {
    s8 column_offset;

    copy_background_tile_block(0, 0, BACKDROP_TILE_BLOCK, eTextScript201BA20, BACKDROP_WIDTH, BACKDROP_HEIGHT);

    column_offset = submenu->YesNoCursor;
    copy_background_tile_block(column_offset + FIRST_PANEL_COLUMN, PANEL_ROW, PANEL_TILE_BLOCK, unk_201CF20,
                               WIDE_PANEL_WIDTH, PANEL_HEIGHT);

    column_offset = submenu->YesNoCursor;
    copy_background_tile_block(column_offset + SECOND_PANEL_COLUMN, PANEL_ROW, PANEL_TILE_BLOCK, unk_201D120,
                               WIDE_PANEL_WIDTH, PANEL_HEIGHT);

    column_offset = submenu->YesNoCursor;
    copy_background_tile_block(column_offset + THIRD_PANEL_COLUMN, PANEL_ROW, PANEL_TILE_BLOCK, unk_201D320,
                               THIRD_PANEL_WIDTH, PANEL_HEIGHT);

    column_offset = submenu->YesNoCursor;
    copy_background_tile_block(column_offset + LAST_PANEL_COLUMN, LAST_PANEL_ROW, PANEL_TILE_BLOCK, unk_201D520,
                               LAST_PANEL_WIDTH, LAST_PANEL_HEIGHT);
}

/* battle_petNaviDisplayDrawRowTiles_8127060(r5 = submenu); r4-r7 keep their entry values */
Next battle_petNaviDisplayDrawRowTiles_8127060(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    copy_list_row_tiles(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── initTitleScreens_81270D0 ── */
KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);
void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);

enum {
    SOURCE_TABLE_WORDS = 8, /* size of off_8127160: two records of four words */
    COPIED_WORDS = 2        /* words of each record copied unchanged after the looked-up pointer */
};

/* Build the decompression reference list from off_8127160: each record is a key and table index,
 * which are looked up to get the first word, followed by two words copied as they are.
 * Then run the built list and the fixed title-screen list, and load the navi tile grid. */
void build_dispatch_table_and_init(void) {
    u32 src = 0;
    u32 dst = 0;

    while (src < SOURCE_TABLE_WORDS) {
        u32 key = off_8127160[src++];
        u32 table_index = off_8127160[src++];

        /* the lookup only hands its last four arguments back, and they are not used here */
        eDecompInitRefsBuffer[dst++] = find_key_entry(key, table_index, 0, 0, 0, 0).value;

        for (u32 i = 0; i < COPIED_WORDS; i++) {
            eDecompInitRefsBuffer[dst++] = off_8127160[src++];
        }
    }
    eDecompInitRefsBuffer[dst] = 0;

    /* the last two arguments only carry through to the result, which is not used */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)byte_8127188);

    decompress_navi_graphic(off_8127120, eTextScript201BF20, (u32 *)eDecompBuffer2013A00);
}

/* initTitleScreens_81270D0: initialize the unknown_20096E0 dispatch table and the
 * text-script/decompression tables used by the title screens. */
Next initTitleScreens_81270D0(void) {
    build_dispatch_table_and_init();
    RETURN_TO_CALLER();
}

/* ── battle_menuOpenScreenFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_menuOpenScreenFade(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

enum {
    CHATBOX_MENU_FADE_FLAG = 0x20, /* chatbox event flag bit required to open the fade */

    STORY_F2_SET = 1,
    STORY_F7_SET = 2,
    STORY_BOTH_SET = STORY_F2_SET | STORY_F7_SET,

    MENU_FADE_ID = 0xC,
    MENU_FADE_TIMER = 0xC,

    MENU_JUMP_FIRST_VARIANT = 8,
    MENU_JUMP_DEFAULT = 0xC
};

/* TestEventFlagFromImmediate with a zero high byte (the movflag macro): true when the flag is set. */
static bool event_flag_set_battle_menuOpenScreenFade(u32 flag) {
    return !call_TestEventFlagFromImmediate(0, flag);
}

/* Starts the battle menu's screen fade. The fade parameters come from the fade id alone here,
 * so the pass-through values of the fade routine are given as 0. */
static void start_menu_fade(void) {
    set_screen_fade(MENU_FADE_ID, MENU_FADE_TIMER, 0);
}

/* Sets up the battle menu screen fade and picks the menu's next jump offset.
 * Returns 1 when the fade was set up, 0 when the chatbox check fails (nothing is written). */
u32 battle_menu_open_fade(SubMenu *menu) {
    if (call_chatbox_mask_eFlags2009F38_battle_menuOpenScreenFade(CHATBOX_MENU_FADE_FLAG)) {
        return 0;
    }

    u32 variant = 0;
    if (event_flag_set_battle_menuOpenScreenFade(EVENT_F2)) {
        variant |= STORY_F2_SET;
    }
    if (event_flag_set_battle_menuOpenScreenFade(EVENT_F7)) {
        variant |= STORY_F7_SET;
    }

    if (variant == STORY_BOTH_SET) {
        /* Both events set: the choice depends on the current PET navi. */
        if (call_GetCurPETNavi() != 0) {
            start_menu_fade();
            menu->JumpOffset02 = MENU_JUMP_DEFAULT;
            return 1;
        }
        variant = call_chatbox_GetState_8045F4C() + 1;
    }

    start_menu_fade();
    if (variant == STORY_F2_SET) {
        menu->JumpOffset02 = MENU_JUMP_FIRST_VARIANT;
    } else {
        menu->JumpOffset02 = MENU_JUMP_DEFAULT;
    }
    return 1;
}

/* battle_menuOpenScreenFade(r5 = status pointer) -> r0 = result, nz from r0 */
Next battle_menuOpenScreenFade(void) {
    R0 = battle_menu_open_fade(G(SubMenu, R5));
    SET_FLAGS_NZ(R0); /* r4-r7 are restored by the original's pop, so they are left alone */
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNextCmd_81272C4 ── */
SpawnChildResult spawn_child_dispatch(u32 x, u32 y_base, u32 cursor_offset, u32 anim_offset, u16 *oam_table,
                                      SubMenu *menu, u32 extra_attr, u8 *duration_table);

/* The two animated sprites that this routine queues. */
#define FIRST_SPRITE_EXTRA_ATTR 0x10000000u

enum {
    FIRST_SPRITE_X = 4,
    FIRST_SPRITE_ANIM_OFFSET = 0x13, /* the object's byte that holds its animation state */
    SECOND_SPRITE_X = 0xE8,
    SECOND_SPRITE_ANIM_OFFSET = 0x12,
    BOTH_SPRITES_Y = 0x34,
    CONTACT_STATE_DONE = 2,    /* contact state after which only the first one is queued */
    CUR_ANIM_BOTH_SPRITES = 1, /* animation that queues the second one after the first */
};

static SpawnChildResult queue_next_cmd_sprite(u32 x, u32 anim_offset, BattleObject *object, u32 extra_attr) {
    return spawn_child_dispatch(x, BOTH_SPRITES_Y, 0, anim_offset, (u16 *)(uintptr_t)A_byte_81268FC, (SubMenu *)object,
                                extra_attr, (u8 *)(uintptr_t)A_dword_81268F8);
}

/* Queue the object's one or two animated sprites. Without a current animation it is only the
 * second one, else the first, followed by the second if the object's state asks for both. */
NextCmdResult dispatch_next_cmd(BattleObject *obj) {
    NextCmdResult result = {0};

    if (obj->CurAnim != 0) {
        result.extra_attr = FIRST_SPRITE_EXTRA_ATTR;
        result.spawned = queue_next_cmd_sprite(FIRST_SPRITE_X, FIRST_SPRITE_ANIM_OFFSET, obj, FIRST_SPRITE_EXTRA_ATTR);
        bool contact_done = obj->ContactState == CONTACT_STATE_DONE;
        if (contact_done || obj->CurAnim != CUR_ANIM_BOTH_SPRITES) {
            result.compared = true;
            result.value = contact_done ? obj->ContactState : obj->CurAnim;
            result.expected = contact_done ? CONTACT_STATE_DONE : CUR_ANIM_BOTH_SPRITES;
            return result;
        }
    }

    result.extra_attr = 0;
    result.spawned = queue_next_cmd_sprite(SECOND_SPRITE_X, SECOND_SPRITE_ANIM_OFFSET, obj, 0);
    return result;
}

/* battle_dispatchNextCmd_81272C4(r5 = object) -> r0 to r3, r6, r7, flags */
Next battle_dispatchNextCmd_81272C4(void) {
    NextCmdResult next = dispatch_next_cmd(G(BattleObject, R5));
    R0 = next.spawned.anim_byte, R1 = next.spawned.shifted_ticks;
    R2 = next.spawned.anim_offset, R3 = next.spawned.frame_mask, R6 = next.extra_attr, R7 = A_dword_81268F8;
    SET_FLAGS_NZ(R0);
    cpu.c = next.spawned.carry, cpu.v = next.spawned.overflow;
    R0 = set_or_kept(next.compared, next.value, R0);
    SET_FLAGS_CMP_IF(next.compared, next.value, next.expected);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCmdSpawnChild_812730C ── */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
    bool v;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(
    u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){
        result.index, result.byte,
        ((((u32)result.tested ^ (u32)0xFF) & ((u32)result.tested ^ ((u32)result.tested - (u32)0xFF))) >> 31) != 0};
}

u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

enum {
    LINE_HEIGHT_PIXELS = 16,     /* vertical step per unit of the cursor position */
    SPRITE_OAM_PACKED = 0x20002, /* packed OAM argument used for this sprite */
    ANIM_FRAME_MASK = 0xF,       /* low nibble of the animation byte: frame index */
    VIDEO_MEMORY_REGION = 6      /* top address byte of VRAM */
};

/* Stores one byte as the console's bus does: video memory only takes halfwords,
 * so a byte written there fills both halves of its halfword. */
static void store_anim_byte(u8 *dest, u8 value) {
    if (((uintptr_t)dest >> 24) == VIDEO_MEMORY_REGION) {
        u16 *pair = (u16 *)(dest - ((uintptr_t)dest & 1));
        *pair = value | (value << 8);
    } else {
        *dest = value;
    }
}

/* Queues one animated sprite for the menu and steps its animation.
 * The animation byte holds the frame index (low nibble) and the ticks left (high nibble).
 * The menu is addressed as bytes because the caller chooses which members to use. */
SpawnChildResult spawn_child_dispatch(u32 x, u32 y_base, u32 cursor_offset, u32 anim_offset, u16 *oam_table,
                                      SubMenu *menu, u32 extra_attr, u8 *duration_table) {
    SpawnChildResult out;
    u8 *menu_bytes = (u8 *)menu;

    /* The sprite moves down one line per cursor step (no cursor when the offset is 0). */
    u32 cursor = 0;
    if (cursor_offset != 0) {
        cursor = *(u16 *)&menu_bytes[cursor_offset];
    }
    u32 y = y_base + cursor * LINE_HEIGHT_PIXELS;

    u32 old_anim = menu_bytes[anim_offset];
    u32 unused_leftover;
    u32 next_frame = queue_oam_from_table_row((x << 16) | y, SPRITE_OAM_PACKED, old_anim & ANIM_FRAME_MASK, oam_table,
                                              extra_attr, &unused_leftover);

    /* Count down the ticks; zero means this was the frame's last tick. */
    u32 ticks = (old_anim >> 4) - 1;
    bool overflow = false; /* a nibble minus one never overflows */
    if (ticks == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result next =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8(next_frame, duration_table);
        store_anim_byte(&menu_bytes[anim_offset], next.index);
        ticks = next.byte;
        overflow = next.v;
    }

    /* The carry is the last bit shifted out of the tick count. */
    bool carry = ((ticks >> 28) & 1) != 0;
    u32 shifted_ticks = ticks << 4;

    /* Keep the current frame index and merge in the ticks. */
    u32 new_anim = (menu_bytes[anim_offset] & ANIM_FRAME_MASK) | shifted_ticks;
    store_anim_byte(&menu_bytes[anim_offset], new_anim);

    out.anim_byte = new_anim;
    out.shifted_ticks = shifted_ticks;
    out.anim_offset = anim_offset;
    out.frame_mask = ANIM_FRAME_MASK;
    out.carry = carry;
    out.overflow = overflow;
    return out;
}

/* battleObject_dispatchCmdSpawnChild_812730C (0812730C) */
Next battleObject_dispatchCmdSpawnChild_812730C(void) {
    SpawnChildResult res = spawn_child_dispatch(R0, R1, R2, R3, G(u16, R4), G(SubMenu, R5), R6, G(u8, R7));
    R0 = res.anim_byte, R1 = res.shifted_ticks, R2 = res.anim_offset, R3 = res.frame_mask;
    SET_FLAGS_NZ(res.anim_byte);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── pet_drawBattleChipCursorOam_8127374 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);
/* generated wrapper: object_computeAndQueueOamEntry_811FA98 calls its typed function compute_and_queue_oam_entry directly (C values, no guest registers) */
static inline void call_object_computeAndQueueOamEntry_811FA98_pet_drawBattleChipCursorOam_8127374(
    u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator) {
    compute_and_queue_oam_entry(attr01, packed, layer, scale, origin, attr2Base, numerator);
}

enum {
    CURSOR_MIN_ENTRY_COUNT = 4,     /* no cursor is drawn with fewer entries */
    CURSOR_STEP_PIXELS = 8,         /* x movement per unit of difference */
    CURSOR_OAM_Y = 0x14,            /* screen y of the cursor sprite */
    CURSOR_OAM_PACKED = 0x20002,    /* `packed` argument of the OAM piece */
    CURSOR_OAM_ORIGIN = 4,          /* `origin` argument of the OAM piece */
    CURSOR_OAM_ATTR2_BASE = 0xC24C, /* base attribute 2 of the cursor tiles */
    CURSOR_OAM_NUMERATOR = 0x34     /* `numerator` argument of the OAM piece */
};

/* Moves the cursor's x position by the difference of two signed fields,
 * then queues one OAM entry for the cursor. Does nothing while there are
 * too few entries. */
void draw_battle_chip_cursor_oam(SubMenu *cursor) {
    u16 entryCount = cursor->EntryCount;
    if (entryCount < CURSOR_MIN_ENTRY_COUNT) {
        return;
    }

    s32 left = (s8)cursor->YesNoCursor;
    s32 right = (s8)cursor->PaletteStep;
    s32 offset = (s16)cursor->PageScrollPrev;

    offset += (left - right) * CURSOR_STEP_PIXELS;
    u16 newOffset = offset;
    cursor->PageScrollPrev = newOffset;

    /* OAM attributes 0 and 1: x in the high halfword, y in the low one */
    u32 attr01 = (newOffset << 16) | CURSOR_OAM_Y;

    call_object_computeAndQueueOamEntry_811FA98_pet_drawBattleChipCursorOam_8127374(
        attr01, CURSOR_OAM_PACKED, entryCount, cursor->CursorB, CURSOR_OAM_ORIGIN, CURSOR_OAM_ATTR2_BASE,
        CURSOR_OAM_NUMERATOR);
}

/* pet_drawBattleChipCursorOam_8127374(r5 = cursor object) */
Next pet_drawBattleChipCursorOam_8127374(void) {
    draw_battle_chip_cursor_oam(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_event163Progress_81273B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_chatbox_event163Progress_81273B4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 navi_stat_delta(void);
/* generated wrapper: battle_getCurNaviStatDelta_8121198 calls its typed function navi_stat_delta directly (C values, no guest registers) */
static inline u32 call_battle_getCurNaviStatDelta_8121198(void) {
    return navi_stat_delta();
}

void render_glyph_with_font(u32 glyph, u32 dest_offset, u32 vram_dest, u16 *text_base, u32 work_buffer, u32 font_tiles);

enum {
    EVENT_163_FLAG_HIGH = 1, /* event flag 0x163, as its two immediate bytes */
    EVENT_163_FLAG_LOW = 0x63,
    PROGRESS_COMPLETE = 0xF, /* this step count is not saved back to the record */
    TEXT_PROGRESS_STEP = 0x12,
    TEXT_PROGRESS_COMPLETE = 0x13,
    PROGRESS_TEXT_TILES = 0x600AC00 /* VRAM destination of the rendered text */
};

/* layout as this function uses it: the toolkit record holding the saved progress count */
typedef struct {
    u8 pad_00[0xC];
    u32 Progress;
} Event163Record;

/* While event flag 0x163 is set, count the current Navi stat delta up by one,
 * record it (unless it reaches 15) and draw the matching chatbox text. */
void show_event163_progress(void) {
    if (call_TestEventFlagFromImmediate_chatbox_event163Progress_81273B4(EVENT_163_FLAG_HIGH, EVENT_163_FLAG_LOW)) {
        return;
    }

    Event163Record *record = (Event163Record *)eToolkit.Unk200a220_Ptr;
    u32 progress = call_battle_getCurNaviStatDelta_8121198() + 1;

    u32 text_id = TEXT_PROGRESS_COMPLETE;
    if (progress != PROGRESS_COMPLETE) {
        record->Progress = progress;
        text_id = TEXT_PROGRESS_STEP;
    }

    render_glyph_with_font(text_id, 0, PROGRESS_TEXT_TILES, (u16 *)eTextScript201BF20, A_unk_201A600, A_dword_86B7AE0);
}

/* chatbox_event163Progress_81273B4(r5, r7) */
Next chatbox_event163Progress_81273B4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_event163_progress();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── paintMapEventTileBlock_81273F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_paintMapEventTileBlock_81273F0(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_paintMapEventTileBlock_81273F0(u32 start_col, u32 start_row,
                                                                           u32 block_index, u32 tile_ids_addr,
                                                                           u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    TILE_BLOCK_EVENT_FLAG = 0x163, /* story flag that enables the tile block */
    CURSOR_ORIGIN_COLUMN = 2,      /* tile column for cursor position 0 */
    CURSOR_TILE_ROW = 9,
    CURSOR_BG_TILE_BLOCK = 3, /* 32x32 background tile block painted into */
    CURSOR_WIDTH_TILES = 3,
    CURSOR_HEIGHT_TILES = 2
};

/* If story flag EVENT_163 is set, paint the 3x2 tile block with the tile ids at
 * byte_8126B10 on row 9 of tile block 3. The column follows the menu's signed
 * yes/no cursor byte, offset by 2. */
void paint_map_event_tile_block(SubMenu *menu) {
    /* The flag id is passed as its high and low bytes. */
    if (!call_TestEventFlagFromImmediate_paintMapEventTileBlock_81273F0(TILE_BLOCK_EVENT_FLAG >> 8,
                                                                        TILE_BLOCK_EVENT_FLAG & 0xFF)) {
        u32 column = (s8)menu->YesNoCursor + CURSOR_ORIGIN_COLUMN;

        call_CopyBackgroundTiles_paintMapEventTileBlock_81273F0(
            column, CURSOR_TILE_ROW, CURSOR_BG_TILE_BLOCK, A_byte_8126B10, CURSOR_WIDTH_TILES, CURSOR_HEIGHT_TILES);
    }
}

/* paintMapEventTileBlock_81273F0(r5 = menu) -> r5 */
Next paintMapEventTileBlock_81273F0(void) {
    u32 saved_r4 = R4; /* the original pushes and pops r4 */
    u32 menu_address = R5;
    paint_map_event_tile_block(G(SubMenu, menu_address));
    R4 = saved_r4;
    R5 = menu_address;
    RETURN_TO_CALLER();
}

/* ── petNaviIntro_812741C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_petNaviIntro_812741C(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_petNaviIntro_812741C(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

void render_glyph_with_font(u32 glyph, u32 dest_offset, u32 vram_dest, u16 *text_base, u32 work_buffer, u32 font_tiles);

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_petNaviIntro_812741C(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

/* Chatbox tile base for the intro text (VRAM 0x6008020). */
#define CHATBOX_TILE_BASE 0x6008020u

enum {
    /* NaviStats byte offsets shown on the screen */
    NAVI_BYTE_ATTACK = 1,
    NAVI_BYTE_SPEED = 2,
    NAVI_BYTE_CHARGE = 3,
    /* NaviStats bytes that select the closing line */
    NAVI_BYTE_CLOSING_KEY = 5,
    NAVI_BYTE_CLOSING_OVERRIDE = 0x17,

    /* text scripts of the lines */
    ATTACK_LINE_SCRIPT = 5,
    SPEED_LINE_SCRIPT = 6,
    CHARGE_LINE_SCRIPT = 7,
    PLACEHOLDER_LINE_SCRIPT = 0x51,

    /* where each line is drawn, from the chatbox tile base */
    ATTACK_LINE_OFFSET = 0,
    SPEED_LINE_OFFSET = 0x3E0,
    CHARGE_LINE_OFFSET = 0x7E0,
    CLOSING_LINE_OFFSET = 0xBE0,

    /* closing line lookup */
    CLOSING_KEY_COUNT = 0x3A,
    CLOSING_FALLBACK_INDEX = 2,

    /* event flag required for the placeholder line */
    PLACEHOLDER_EVENT_FLAG = 0x163
};

/* Reads a PET stat: GetCurPETNavi, then GetCurPETNaviStatsByte(navi, statOffset). */
static u32 get_navi_stat(u32 statOffset) {
    u32 navi = call_GetCurPETNavi_petNaviIntro_812741C();
    return call_GetCurPETNaviStatsByte_petNaviIntro_812741C(navi, statOffset);
}

/* Draws one line at the given offset and returns the renderer's context for the next draw. */
static u32 draw_glyph(u32 render_context, S200A220 *text_state, u32 caller_context, u32 script, u32 offset) {
    render_glyph_with_font(script, offset, CHATBOX_TILE_BASE, (u16 *)eTextScript201BF20, A_byte_2017A00,
                           A_dword_86B7AE0);
    return render_context;
}

/* Stores (stat + 1) in the text state, then draws the line. */
static u32 draw_stat_line(u32 render_context, S200A220 *text_state, u32 caller_context, u32 statOffset, u32 script,
                          u32 offset) {
    u32 value = get_navi_stat(statOffset) + 1;
    text_state->Unk_08 = value;
    return draw_glyph(render_context, text_state, caller_context, script, offset);
}

/* The placeholder closing line applies when the navi slot is empty, the check
 * passes, and event 163 is set. */
static bool special_intro_applies(void) {
    if (call_GetCurPETNavi_petNaviIntro_812741C() != 0) {
        return false;
    }
    if (call_notZero_eByte200AD04()) {
        return false;
    }
    return call_TestEventFlagFromImmediate_petNaviIntro_812741C(PLACEHOLDER_EVENT_FLAG >> 8,
                                                                PLACEHOLDER_EVENT_FLAG & 0xFF);
}

/* Closing-line script from the override stat, or from a lookup keyed by the key stat when the override is 0. */
static u32 closing_glyph(void) {
    u32 stat = get_navi_stat(NAVI_BYTE_CLOSING_OVERRIDE);
    if (stat != 0) {
        return byte_812756C[stat];
    }

    u32 key = get_navi_stat(NAVI_BYTE_CLOSING_KEY);
    for (u32 i = 0; i < CLOSING_KEY_COUNT; i++) {
        if (byte_81274F8[i] == key) {
            return byte_8127532[i];
        }
    }
    return byte_8127532[CLOSING_FALLBACK_INDEX];
}

/* Draws the three PET stat lines and the closing line of the intro chatbox. */
void draw_pet_navi_intro(u32 render_context, u32 caller_context) {
    S200A220 *text_state = eToolkit.Unk200a220_Ptr;

    render_context = draw_stat_line(render_context, text_state, caller_context, NAVI_BYTE_ATTACK, ATTACK_LINE_SCRIPT,
                                    ATTACK_LINE_OFFSET);
    render_context = draw_stat_line(render_context, text_state, caller_context, NAVI_BYTE_SPEED, SPEED_LINE_SCRIPT,
                                    SPEED_LINE_OFFSET);
    render_context = draw_stat_line(render_context, text_state, caller_context, NAVI_BYTE_CHARGE, CHARGE_LINE_SCRIPT,
                                    CHARGE_LINE_OFFSET);

    u32 script;
    if (special_intro_applies()) {
        script = PLACEHOLDER_LINE_SCRIPT;
    } else {
        script = closing_glyph();
    }
    draw_glyph(render_context, text_state, caller_context, script, CLOSING_LINE_OFFSET);
}

/* petNaviIntro_812741C: the original pops r4-r7 on exit, and the renderer may
 * change them, so the entry values are restored here.
 * r8-r12 are left by the last renderer call. */
Next petNaviIntro_812741C(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    draw_pet_navi_intro(entryR5, entryR7);
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderGlyphViaTable ── */
void render_glyph_with_font(u32 glyph, u32 dest_offset, u32 vram_dest, u16 *text_base, u32 work_buffer, u32 font_tiles);

/* chatbox_renderGlyphViaTable(r0 = glyph, r1 = offset, r2 = VRAM address, r3 = text base, r4 = work buffer):
 * draw a glyph of the font at dword_86B7AE0 */
Next chatbox_renderGlyphViaTable(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_glyph_with_font(R0, R1, R2, G(u16, R3), R4, A_dword_86B7AE0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderGlyph_8127580 ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    GLYPH_RENDER_WIDTH = 0xB, /* width argument of the text renderer for one chatbox glyph */
    GLYPH_RENDER_LINES = 2    /* line count argument for one chatbox glyph */
};

/* Render one chatbox glyph with the given font tile set. Both destination
 * addresses are advanced by the same offset before drawing. */
void render_glyph_with_font(u32 glyph, u32 dest_offset, u32 vram_dest, u16 *text_base, u32 work_buffer,
                            u32 font_tiles) {
    render_text_entry(text_base, glyph, work_buffer + dest_offset, vram_dest + dest_offset, GLYPH_RENDER_WIDTH,
                      GLYPH_RENDER_LINES, font_tiles, 0);
}

/* Render one chatbox glyph using the standard text font. */
void render_chatbox_glyph(u32 glyph, u32 dest_offset, u32 dest_a, u16 *render_param, u32 dest_b) {
    /* render_param is the address of the text script */
    render_glyph_with_font(glyph, dest_offset, dest_a, render_param, dest_b, A_textFontGlyphTiles_86A5D60);
}

/* chatbox_renderGlyph_8127580(r0 = glyph, r1 = dest offset, r2 = dest A, r3 = render param,
 * r4 = dest B); r4-r7 are left as on entry. */
Next chatbox_renderGlyph_8127580(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_chatbox_glyph(R0, R1, R2, G(u16, R3), R4);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* Entry for callers that supply their own font tiles in r6 and have already pushed r4-r7, lr. */
Next loc_8127584(void) {
    render_glyph_with_font(R0, R1, R2, G(u16, R3), R4, R6);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── background_drawSceneSection_81275A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_background_drawSceneSection_81275A8(u32 start_col, u32 start_row,
                                                                                u32 block_index, u32 tile_ids_addr,
                                                                                u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Scene-section tile draw. The scene state holds a signed page index byte,
 * which is offset by 0x11 to get the starting row of the block to draw. */
#define SCENE_ROW_BASE         0x11
#define SCENE_BLOCK_COLUMN     3
#define SCENE_TILE_BLOCK_32X32 3
#define SCENE_BLOCK_J_SIZE     0xB
#define SCENE_BLOCK_I_SIZE     8

void draw_scene_section(GameState *state) {
    s32 page_index = (s8)state->LastMapNumber;
    u32 start_row = page_index + SCENE_ROW_BASE;
    call_CopyBackgroundTiles_background_drawSceneSection_81275A8(
        start_row, SCENE_BLOCK_COLUMN, SCENE_TILE_BLOCK_32X32, A_byte_8126930, SCENE_BLOCK_J_SIZE, SCENE_BLOCK_I_SIZE);
}

/* background_drawSceneSection_81275A8: the scene state is passed in a register; registers 4-7 are preserved. */
Next background_drawSceneSection_81275A8(void) {
    /* register form: the CopyBackgroundTiles wrapper overwrites r4 and r5 with its own
     * arguments, and the original restores them from the stack on return. Save and restore
     * them around the call. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_scene_section(G(GameState, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_renderChipSlots_81275C8 ── */
void render_chatbox_glyph(u32 glyph, u32 dest_offset, u32 dest_a, u16 *render_param, u32 dest_b);

/* layout as this function uses it: the chip byte of the slot about to be drawn */
typedef struct {
    u8 pad_00[8];
    u32 SelectedChip;
} ChipSlotRenderRecord;

enum {
    FIRST_CHIP_SLOT_GLYPH = 8,
    SECOND_CHIP_SLOT_GLYPH = 9,
    THIRD_CHIP_SLOT_GLYPH = 10,

    FIRST_CHIP_SLOT_OFFSET = 0,
    SECOND_CHIP_SLOT_OFFSET = 0x400,
    THIRD_CHIP_SLOT_OFFSET = 0x800,

    CHIP_SLOT_TILES_VRAM = 0x6009000
};

/* Hand the slot's chip to the renderer's record, then draw the slot's glyph chunk. */
static void render_chip_slot(u32 glyph, u32 dest_offset, u32 chip, ChipSlotRenderRecord *record) {
    record->SelectedChip = chip;
    render_chatbox_glyph(glyph, dest_offset, CHIP_SLOT_TILES_VRAM, (u16 *)eTextScript201BF20, A_unk_2018A00);
}

/* Render the three chip slots of a battle selection row, each from its own
 * selected-chip byte in the submenu. */
void render_chip_slots(SubMenu *submenu) {
    ChipSlotRenderRecord *record = (ChipSlotRenderRecord *)eToolkit.Unk200a220_Ptr;

    render_chip_slot(FIRST_CHIP_SLOT_GLYPH, FIRST_CHIP_SLOT_OFFSET, submenu->PetSlot, record);
    render_chip_slot(SECOND_CHIP_SLOT_GLYPH, SECOND_CHIP_SLOT_OFFSET, submenu->ByteTimer, record);
    render_chip_slot(THIRD_CHIP_SLOT_GLYPH, THIRD_CHIP_SLOT_OFFSET, submenu->Unk_16, record);
}

Next battle_renderChipSlots_81275C8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_chip_slots(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── bg_copyTileBlockFromStructOffset_8127618 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_bg_copyTileBlockFromStructOffset_8127618(u32 start_col, u32 start_row,
                                                                                     u32 block_index, u32 tile_ids_addr,
                                                                                     u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    BASE_TILE_INDEX = 0x23, /* base tile added to the player side value */
    DEST_TILE_BLOCK = 3,    /* background tile block written to */
    DEST_ROW = 3,
    BLOCK_WIDTH_TILES = 0xB,
    BLOCK_HEIGHT_TILES = 6
};

/* bg_copyTileBlockFromStructOffset_8127618 (0x08127618)
 * Reads the signed player side byte of the battle state, adds the base tile index to get
 * the column, and copies an 11x6 tile block from the tile table into the background tile
 * block. The callee's results are never read. */
void copy_tile_block_from_struct(BattleState *battle_state) {
    u32 column = (s8)battle_state->PlayerSide + BASE_TILE_INDEX;
    call_CopyBackgroundTiles_bg_copyTileBlockFromStructOffset_8127618(column, DEST_TILE_BLOCK, DEST_ROW, A_byte_81269E0,
                                                                      BLOCK_WIDTH_TILES, BLOCK_HEIGHT_TILES);
}

/* Inputs: the battle state pointer. Outputs: the original restores its saved registers
 * from its push/pop, so they end equal to their entry values. */
Next bg_copyTileBlockFromStructOffset_8127618(void) {
    /* register form: CopyBackgroundTiles takes its sizes in r4 and r5, and the original
     * restores r4 and r5 from its push/pop. The wrapper call overwrites both, so they are
     * saved here and written back after the call. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    copy_tile_block_from_struct(G(BattleState, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_buildPetNaviList_8127638 ── */
/* Build the PET navi list: collect navi IDs from the toolkit entries (and, with a
 * story flag set, from the current navi's table), then close the gaps in the ID list. */

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill(u8 *dest, u32 size) {
    zero_fill_bytes_ZeroFillByByte(dest, size);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_get_cur_pet_navi_sub_8127638(void) {
    return read_cur_pet_navi().navi;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set_sub_8127638(u32 flag_page, u32 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag_page, flag);
    return !((result.value & result.mask) == 0);
}

u8 *get_current_navi_table_entry(void);

enum {
    NAVI_LIST_SIZE = 0x28,     /* bytes cleared in each list buffer */
    TOOLKIT_SCAN_COUNT = 0x19, /* toolkit entries scanned */
    COMPACTION_RANGE = 0x22,   /* ID slots that are compacted */
    TABLE_NAVI_FLAG_PAGE = 1,  /* story flag 0x163: add the navi table entries */
    TABLE_NAVI_FLAG = 0x63,
    TABLE_NAVI_ID_BASE = 0x40, /* first list ID of the navi table entries */
    NAVI_TABLE_END = -1        /* terminator of the navi table */
};

/* layout as this function uses it: one record of the current navi's table */
typedef struct {
    u32 code;
    u32 value;
} PetNaviTableRecord;

/* layout as this function uses it: one detail record in unk_2024394 */
typedef struct {
    u8 id;
    u8 pad_01[1];
    u16 value;
} PetNaviDetailRecord;

void process_pet_navi_table(SubMenu *submenu) {
    /* Clear the navi ID list and the detail table */
    call_zero_fill(byte_201D74C, NAVI_LIST_SIZE);
    call_zero_fill((u8 *)unk_2024394, NAVI_LIST_SIZE);

    /* First pass: scan toolkit entries; record navi IDs if the current PET navi is 0 */
    u32 slot = 0;
    for (; slot < TOOLKIT_SCAN_COUNT; slot++) {
        const u16 *entry = (const u16 *)toolkit_unk2004190_entry_ptr(slot).entry_ptr;
        u16 code = *entry;
        if (code == 0) {
            continue;
        }
        if (call_get_cur_pet_navi_sub_8127638() != 0) {
            continue;
        }
        byte_201D74C[slot] = code >> 2;
        submenu->EntryCount++;
    }

    /* Second pass (story flag set): append the entries of the current navi's table */
    if (call_event_flag_set_sub_8127638(TABLE_NAVI_FLAG_PAGE, TABLE_NAVI_FLAG)) {
        const PetNaviTableRecord *record = (const PetNaviTableRecord *)get_current_navi_table_entry();
        PetNaviDetailRecord *detail = (PetNaviDetailRecord *)unk_2024394;

        for (;;) {
            u32 code = record->code;
            if (code == NAVI_TABLE_END) {
                break;
            }

            u8 id = (code >> 2) + TABLE_NAVI_ID_BASE;
            byte_201D74C[slot] = id;
            detail->id = id;
            detail->value = record->value;

            submenu->EntryCount++;
            slot++;
            record++;
            detail++;
        }
    }

    /* Compact: shift non-zero bytes in the ID list toward the front */
    u8 *end = &byte_201D74C[COMPACTION_RANGE];
    u8 *pos = byte_201D74C;
    for (u32 k = 0; k < COMPACTION_RANGE; k++, pos++) {
        if (*pos != 0) {
            continue;
        }

        u8 *write = pos;
        u8 *scan = pos + 1;
        do { /* the last slot looks at one byte behind the range too */
            u8 id = *scan;
            if (id != 0) {
                *write = id;
                *scan = 0;
                write++;
            }
            scan++;
        } while (scan < end);
    }
}

/* battle_buildPetNaviList_8127638(r5 = submenu): builds the PET navi list */
Next battle_buildPetNaviList_8127638(void) {
    process_pet_navi_table(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_getCurNaviTableEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_battle_getCurNaviTableEntry(void) {
    return read_cur_pet_navi().navi;
}

/* The toolkit's S2001c04 block, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x30];
    u32 EntryId;
} NaviEntryState;

/* A record of pt_8121200, layout as this function uses it. */
typedef struct {
    u8 **Entries;
} NaviEntryTable;

/* Look up the battle state's current entry in the table of the navi selected on the PET. */
u8 *get_current_navi_table_entry(void) {
    NaviEntryState *state = (NaviEntryState *)eToolkit.S2001c04_Ptr;
    u32 entryId = state->EntryId;
    u32 navi = call_GetCurPETNavi_battle_getCurNaviTableEntry();

    /* Entry IDs are numbered from a per-navi base; convert to an index in this navi's table. */
    u32 index = entryId - byte_81211B4[navi];
    NaviEntryTable *table = (NaviEntryTable *)pt_8121200[navi];
    return table->Entries[index];
}

Next battle_getCurNaviTableEntry(void) {
    R0 = (u32)(uintptr_t)get_current_navi_table_entry();
    RETURN_TO_CALLER();
}

/* ── chatbox_printPendingChars_8127718 ── */
void store_value_for_id(u32 id, SubMenu *dest);
void render_chatbox_glyph(u32 glyph, u32 dest_offset, u32 dest_a, u16 *render_param, u32 dest_b);

/* chatbox_printPendingChars_8127718: draw the text rows of one chat box.
 * Starting at the box's first row index, draws one glyph per row slot until the
 * tile area is full. Draws nothing when the first index equals the previous one. */

enum {
    TEXT_TILE_BASE = 0x600A000, /* VRAM base for the glyph tiles */
    TEXT_ROW_STRIDE = 0x200,    /* VRAM offset advance per drawn row */
    TEXT_ROW_LIMIT = 0x600,     /* keep drawing while offset <= this */
    FIRST_VALUE_GLYPH = 0x40    /* glyphs from here on have a table value stored in the box first */
};

void draw_chatbox_rows(SubMenu *box) {
    u32 row = box->CursorB; /* first row index */
    s32 offset = 0;         /* VRAM offset of the current row */

    if (row == box->CursorBPrev) { /* nothing to draw */
        return;
    }

    do {
        u32 glyph = byte_201D74C[row];
        if (glyph >= FIRST_VALUE_GLYPH) {
            store_value_for_id(glyph, box);
        }

        render_chatbox_glyph(glyph, offset, TEXT_TILE_BASE, TextScript873EA50, A_byte_2019A00);
        row++;
        offset += TEXT_ROW_STRIDE;
    } while (offset <= TEXT_ROW_LIMIT);
}

/* Thin adapter: r4-r7 come back as they were on entry, as the original's pop leaves them. */
Next chatbox_printPendingChars_8127718(void) {
    u32 entry_r4 = R4, chatbox = R5, entry_r6 = R6, entry_r7 = R7;
    draw_chatbox_rows(G(SubMenu, chatbox));
    R4 = entry_r4;
    R5 = chatbox;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_storeTableValueForKey_8127760 ── */
/* A table of eight (key, value) halfword pairs; layout as this function uses it. */
typedef struct {
    u16 key;
    u16 value;
} KeyValueEntry;

/* The values kept in the submenu, one halfword per key; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x50];
    u16 values[1];
} SubMenuValueStore;

enum {
    KEY_VALUE_ENTRIES = 8,
    FIRST_STORED_KEY = 0x40 /* the key whose value is in the first slot of the store */
};

/* Copy the value for this ID, using the first entry as a fallback. */
void store_value_for_id(u32 id, SubMenu *dest) {
    /* unk_2024394 is named only by its address */
    const KeyValueEntry *table = (KeyValueEntry *)unk_2024394;
    const KeyValueEntry *entry = &table[0];

    for (u32 i = 0; i < KEY_VALUE_ENTRIES; i++) {
        if (table[i].key == id) {
            entry = &table[i];
            break;
        }
    }

    u16 value = entry->value;
    /* keys below the first stored key index backwards from the first slot */
    u16 *slot = &((SubMenuValueStore *)dest)->values[(id - FIRST_STORED_KEY)];
    /* the halfword store ignores the low address bit */
    slot = (u16 *)((u8 *)slot - ((uintptr_t)slot & 1));
    *slot = value;
}

Next chatbox_storeTableValueForKey_8127760(void) {
    store_value_for_id(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_processGlyphQueue ── */
/*
 * chatbox_processGlyphQueue: Drains pending glyph entries from the chatbox text queue, rendering each glyph
 * chunk into VRAM and caching special entries' data in the chat context.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08127788-081277E0 THUMB, bn6f asm33.s:9261). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is chatbox_processGlyphQueue_typed) */
static Next L_chatbox_processGlyphQueue(void) {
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
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08127788: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0812778A: mov r6, #0 */
    r6 = 0;
    /* 0812778C: ldrh r7, [r5,#0x24] */
    r7 = LD16(r5 + 0x24);
    /* 0812778E: ldrh r0, [r5,#0x26] */
    r0 = LD16(r5 + 0x26);
    /* 08127790: cmp r7, r0 */
    if (r7 == r0) {
        goto L_081277CA;
    }
    /* 08127792: beq locret_81277CA */
L_08127794:;
    /* 08127794: ldr r3, off_81277D8 // =byte_201D74C */
    r3 = A_byte_201D74C;
    /* 08127796: ldr r0, [r3,r7] */
    r0 = LD32(r3 + r7);
    /* 08127798: add r7, #4 */
    r7 = r7 + 4;
    /* 0812779A: ldr r1, [r3,r7] */
    r1 = LD32(r3 + r7);
    /* 0812779C: mov r4, #0x40 */
    r4 = 0x40;
    /* 0812779E: sub r2, r0, r4 */
    {
        u32 a = r0, b = r4;
        r2 = a - b;
        if ((s32)a < (s32)b) {
            goto L_081277B0;
        }
    }
    /* 081277A0: blt loc_81277B0 */
    /* 081277A2: cmp r2, #2 */
    if ((s32)r2 > (s32)2) {
        goto L_081277B0;
    }
    /* 081277A4: bgt loc_81277B0 */
    /* 081277A6: mov r3, r10 */
    r3 = r10;
    /* 081277A8: ldr r3, [r3,#0x38] */
    r3 = LD32(r3 + 0x38);
    /* 081277AA: lsl r2, r2, #2 */
    r2 = (r2 << 2);
    /* 081277AC: add r2, #8 */
    r2 = r2 + 8;
    /* 081277AE: str r1, [r3,r2] */
    ST32(r3 + r2, r1);
L_081277B0:;
    /* 081277B0: ldr r2, dword_81277CC // =0x600a000 */
    r2 = 0x600A000;
    /* 081277B2: ldr r3, off_81277D0 // =TextScript873EA50 */
    r3 = A_TextScript873EA50;
    /* 081277B4: ldr r4, off_81277D4 // =byte_2019A00 */
    r4 = A_byte_2019A00;
    /* 081277B6: mov r1, r6 */
    r1 = r6;
    /* 081277B8: bl chatbox_renderGlyph_8127580 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x81277BC | 1u;
        CALL_LEAF(chatbox_renderGlyph_8127580, 0x81277BC);
        SYNC_CHECK(0x81277BC, R5);
        r10 = R10;
        lr = LR;
        RET_ASSERT(0x81277BC);
    }
    /* 081277BC: add r7, #4 */
    r7 = r7 + 4;
    /* 081277BE: mov r0, #0x20 */
    r0 = 0x20;
    /* 081277C0: lsl r0, r0, #4 */
    r0 = (r0 << 4);
    /* 081277C2: add r6, r6, r0 */
    r6 = r6 + r0;
    /* 081277C4: ldr r2, off_81277DC // =0x600 */
    r2 = 0x600;
    /* 081277C6: cmp r6, r2 */
    if ((s32)r6 <= (s32)r2) {
        goto L_08127794;
    }
    /* 081277C8: ble loc_8127794 */
L_081277CA:;
    /* 081277CA: pop {r4-r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void chatbox_processGlyphQueue_typed(u32 chatbox_text_state) {
    R5 = chatbox_text_state;
    u32 return_address = LR;
    run(L_chatbox_processGlyphQueue);
    LR = return_address;
}

/*
 * chatbox_processGlyphQueue(r5 = chatbox_text_state) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next chatbox_processGlyphQueue(void) {
    chatbox_processGlyphQueue_typed(R5);
    return DONE;
}

/* ── bg_Draw8x8TileBlock3FromTable_81277E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_bg_Draw8x8TileBlock3FromTable_81277E0(u32 start_col, u32 start_row,
                                                                                  u32 block_index, u32 tile_ids_addr,
                                                                                  u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Redraws the 8x8-tile area of background tile block 3 from the tile table.
 * The table row is the signed byte at +0x0D of the object, plus 0x31.
 * The caller's registers are restored by the adapter, so nothing is returned. */

#define ROW_BASE         0x31 /* added to the row index */
#define BLOCK_TILE_SIZE  8    /* 8 x 8 tiles */
#define BLOCK_TILE_BLOCK 3    /* which 32x32 tile block */
#define BLOCK_COLUMN     3    /* column of the block */

void draw_tile_block3_from_table(BattleObject *object) {
    /* the signed row index is stored in the object's MoveSubState byte */
    s32 row_index = (s8)object->MoveSubState;
    u32 row = row_index + ROW_BASE;
    call_CopyBackgroundTiles_bg_Draw8x8TileBlock3FromTable_81277E0(row, BLOCK_COLUMN, BLOCK_TILE_BLOCK, A_byte_8126A90,
                                                                   BLOCK_TILE_SIZE, BLOCK_TILE_SIZE);
}

Next bg_Draw8x8TileBlock3FromTable_81277E0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_tile_block3_from_table(G(BattleObject, R5));
    /* register form: the CopyBackgroundTiles wrapper overwrites guest r4-r7 with its
     * loop bounds. The original pops them back from its stack save, so the entry
     * values are restored here. */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── checkStoryFlagPair_8127800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/* Event flag IDs are stored as 32-bit words in two 13-entry tables (4 bytes per entry).
 * Each pair is checked, and EVENT_F7 is raised if either flag in a pair is set. */
enum { FLAG_PAIR_COUNT = 13, FLAG_ENTRY_SIZE = 4, FLAG_TABLE_SIZE = FLAG_PAIR_COUNT * FLAG_ENTRY_SIZE };

/* TestEventFlag: Z clear when the flag is set */
static bool event_flag_set(u32 flag_id) {
    return !call_TestEventFlag(flag_id);
}

/* Scans both tables. On the first pair with a set flag, raises EVENT_F7 and stops.
 * If no pair has a set flag, nothing is changed. */
void raise_event_f7_if_any_flag_set(void) {
    for (s32 offset = 0; offset < FLAG_TABLE_SIZE; offset += FLAG_ENTRY_SIZE) {
        /* Short-circuit: the second table is only read when the first flag is clear. */
        if (event_flag_set(byte_8127834[offset / sizeof(*byte_8127834)]) ||
            event_flag_set(off_812787C[offset / sizeof(*off_812787C)])) {
            call_SetEventFlagFromImmediate(0, EVENT_F7);
            return;
        }
    }
}

/* checkStoryFlagPair_8127800: produces no outputs; the saved values are restored on return. */
Next checkStoryFlagPair_8127800(void) {
    raise_event_f7_if_any_flag_set();
    RETURN_TO_CALLER();
}

/* ── submenu_runTextScript ── */
u32 run_script_from_top(u32 archive, u32 script_index);

/* Run a script from the submenu's text archive. */
void run_submenu_text_script(u32 script_index) {
    run_script_from_top(A_eTextScript201BF20, script_index);
}

Next submenu_runTextScript(void) {
    run_submenu_text_script(R0);
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplayGetEntryAddr_81278D8 ── */
enum { PET_NAVI_DISPLAY_ENTRY_SIZE = 8 };

/* Return the PET Navi display entry selected by the signed cursor index. */
u32 calc_entry_address(SubMenu *obj) {
    s32 index = (s8)obj->YesNoCursor;
    u32 base = obj->TransferPosition;
    return base + index * PET_NAVI_DISPLAY_ENTRY_SIZE;
}

/* battle_petNaviDisplayGetEntryAddr_81278D8(r5 = obj) -> r0 */
Next battle_petNaviDisplayGetEntryAddr_81278D8(void) {
    R0 = calc_entry_address(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_queuePairedSprites ── */
/*
 * battleObject_queuePairedSprites: Queues two OAM sprite entries for a battle object, selecting a variant from
 * two adjacent lookup tables via the object's byte at +0xD.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (081278E8-08127944
 * THUMB, bn6f asm33.s:9430). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_queuePairedSprites_typed) */
static Next L_battleObject_queuePairedSprites(void) {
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
    /* 081278E8: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 081278EA: mov r1, #0xd */
    r1 = 0xD;
    /* 081278EC: ldrsb r0, [r5,r1] */
    r0 = LDS8(r5 + r1);
    /* 081278EE: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 081278F0: ldr r1, off_8127928 // =0x200 */
    r1 = 0x200;
    /* 081278F2: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 081278F4: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 081278F6: ldr r1, off_8127930 // =0x70 */
    r1 = 0x70;
    /* 081278F8: orr r0, r1 */
    r0 = r0 | r1;
    /* 081278FA: ldr r1, dword_8127934 // =0x20002 */
    r1 = 0x20002;
    /* 081278FC: mov r2, #0 */
    r2 = 0;
    /* 081278FE: ldr r3, off_8127938 // =dword_8126904 */
    r3 = A_dword_8126904;
    /* 08127900: ldr r4, dword_8127940 // =0x80004000 */
    r4 = 0x80004000;
    /* 08127902: bl battleObject_queueOamFromTableRow_811FAF4 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x8127906 | 1u;
        CALL_LEAF(battleObject_queueOamFromTableRow_811FAF4, 0x8127906);
        SYNC_CHECK(0x8127906, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8127906);
    }
    /* 08127906: mov r1, #0xd */
    r1 = 0xD;
    /* 08127908: ldrsb r0, [r5,r1] */
    r0 = LDS8(r5 + r1);
    /* 0812790A: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 0812790C: ldr r1, off_812792C // =0x220 */
    r1 = 0x220;
    /* 0812790E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08127910: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 08127912: ldr r1, off_8127930 // =0x70 */
    r1 = 0x70;
    /* 08127914: orr r0, r1 */
    r0 = r0 | r1;
    /* 08127916: ldr r1, dword_8127934 // =0x20002 */
    r1 = 0x20002;
    /* 08127918: mov r2, #0 */
    r2 = 0;
    /* 0812791A: ldr r3, off_812793C // =dword_8126908 */
    r3 = A_dword_8126908;
    /* 0812791C: ldr r4, dword_8127940 // =0x80004000 */
    r4 = 0x80004000;
    /* 0812791E: bl battleObject_queueOamFromTableRow_811FAF4 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x8127922 | 1u;
        CALL_LEAF(battleObject_queueOamFromTableRow_811FAF4, 0x8127922);
        SYNC_CHECK(0x8127922, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8127922);
    }
    /* 08127922: bl battleObject_spawnPairedSpriteChild_8127944 */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8127926 | 1u;
        CALL_LEAF(battleObject_spawnPairedSpriteChild_8127944, 0x8127926);
        SYNC_CHECK(0x8127926, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8127926);
    }
    /* 08127926: pop {r4-r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battleObject_queuePairedSprites_typed(u32 battle_object_ptr) {
    R5 = battle_object_ptr;
    u32 return_address = LR;
    run(L_battleObject_queuePairedSprites);
    LR = return_address;
}

/*
 * battleObject_queuePairedSprites(r5 = battle_object_ptr) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_queuePairedSprites(void) {
    battleObject_queuePairedSprites_typed(R5);
    return DONE;
}

/* ── battleObject_spawnPairedSpriteChild_8127944 ── */
/*
 * battleObject_spawnPairedSpriteChild_8127944: Proposed name: battleObject_spawnPairedSpriteChild_8127944.
 * Spawns a paired-sprite child battle object. The variant index is the signed byte at [r5 + 0xD] times 8, plus
 * 0x22A. It passes that index with fixed parameters to battleObject_dispatchCmdSpawnChild_812730C.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08127944-08127990 THUMB, bn6f asm33.s:9480). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_spawnPairedSpriteChild_8127944_typed) */
static Next L_battleObject_spawnPairedSpriteChild_8127944(void) {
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
    /* 08127944: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08127946: mov r1, #0xd */
    r1 = 0xD;
    /* 08127948: ldrsb r0, [r5,r1] */
    r0 = LDS8(r5 + r1);
    /* 0812794A: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 0812794C: ldr r1, dword_8127970 // =0x22a */
    r1 = 0x22A;
    /* 0812794E: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08127950: ldr r1, dword_8127974 // =0x6e */
    r1 = 0x6E;
    /* 08127952: mov r2, #0 */
    r2 = 0;
    /* 08127954: mov r3, #0x48 */
    r3 = 0x48;
    /* 08127956: ldr r4, off_8127964 // =byte_812690C */
    r4 = A_byte_812690C;
    /* 08127958: ldr r6, dword_8127968 // =0x40000000 */
    r6 = 0x40000000;
    /* 0812795A: ldr r7, off_812796C // =byte_8126912 */
    r7 = A_byte_8126912;
    /* 0812795C: bl battleObject_dispatchCmdSpawnChild_812730C */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x8127960 | 1u;
        CALL_LEAF(battleObject_dispatchCmdSpawnChild_812730C, 0x8127960);
        SYNC_CHECK(0x8127960, R5);
        lr = LR;
        RET_ASSERT(0x8127960);
    }
    /* 08127960: pop {r4-r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_spawnPairedSpriteChild_8127944_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_spawnPairedSpriteChild_8127944);
    LR = return_address;
}

/*
 * battleObject_spawnPairedSpriteChild_8127944(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battleObject_spawnPairedSpriteChild_8127944(void) {
    battleObject_spawnPairedSpriteChild_8127944_typed(R5);
    return DONE;
}

/* ── pet_markSubmenuPendingOnReturn_8127990 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void prepare_menu_on_return(void);
/* generated wrapper: pet_prepareMenuOnReturn_811F6C0 calls its typed function prepare_menu_on_return directly (C values, no guest registers) */
static inline void call_pet_prepareMenuOnReturn_811F6C0(void) {
    prepare_menu_on_return();
}

/* Calls pet_prepareMenuOnReturn; if mark_pending is nonzero, marks the
 * submenu as pending by setting sSubmenu.unk_0D to 1. */
void flag_submenu_after_pet_prepare(u32 mark_pending) {
    call_pet_prepareMenuOnReturn_811F6C0();
    if (mark_pending != 0) {
        sSubmenu.YesNoCursor = 1;
    }
}

/* pet_markSubmenuPendingOnReturn_8127990(r0, r10) */
Next pet_markSubmenuPendingOnReturn_8127990(void) {
    flag_submenu_after_pet_prepare(R0);
    RETURN_TO_CALLER();
}

/* ── story_checkEventGate_81279A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_81279A8(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

#define EVENT_FLAG_BASE 0x1DA0

enum {
    EVENT_ATTR_ENTRY_SIZE = 4, /* bytes per event in the attribute table */
    EVENT_ATTR_BLOCKING = 0x80 /* the event must be set for the gate to pass */
};

/* Scan the story-progress byte table. For each entry whose event flag is NOT yet set,
 * check the parallel attribute table (4 bytes per entry); if any is blocking, return 0
 * immediately. Otherwise return 1.  dword_2001140 holds the entry count; byte_2006530 is
 * the story-progress byte table; byte_812851C is the attribute table. */
u32 check_story_event_flags(void) {
    u32 count = dword_2001140.unk_00;
    if (count == 0) {
        return 1;
    }

    for (u32 i = 0; i < count; i++) {
        u8 event = byte_2006530[i];
        u32 flag = event + EVENT_FLAG_BASE;

        /* the call is true when the flag is NOT active */
        if (!call_TestEventFlag_sub_81279A8(flag)) {
            continue; /* flag is set – nothing to check */
        }

        /* Flag is clear: look up the event's attribute entry */
        u8 attr = byte_812851C[EVENT_ATTR_ENTRY_SIZE * event];
        if (attr & EVENT_ATTR_BLOCKING) {
            return 0;
        }
    }
    return 1;
}

Next story_checkEventGate_81279A8(void) {
    u32 result = check_story_event_flags();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}
