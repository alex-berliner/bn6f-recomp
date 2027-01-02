/*
 * menu/event_scene_menu.c
 * UNSURE: A submenu that shows entries with an enemy picture and a text.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── subMenu_runEventSceneState_8128CBC ── */
/* the handlers of off_8128CD0 (typed functions, called directly) */
void init_event_scene_state(SubMenu *scene);
void battle_tickStateAndEntities_impl(const BattleState *battle, BattleObject *obj, SubMenu *menu, Chatbox *box,
                                      u32 boxAddress);

/* Selectors of off_8128CD0 (a byte offset; the ROM words, in order: 0x08128cd9, 0x08128dcd). */
enum {
    RUN_INIT_EVENT_SCENE_STATE = 0,
    RUN_BATTLE_TICK_STATE_AND_ENTITIES = 4,
};

/* Run one step of the event scene: either set up the scene (offset 0) or
 * tick the battle state and its entities (offset 4). */
void run_event_scene_state(SubMenu *scene, BattleState *battle, BattleObject *obj, Chatbox *box, u32 boxAddress) {
    u32 state_offset = scene->JumpOffset01;

    switch (state_offset) {
    case RUN_INIT_EVENT_SCENE_STATE:
        init_event_scene_state(scene);
        break;
    case RUN_BATTLE_TICK_STATE_AND_ENTITIES:
        battle_tickStateAndEntities_impl(battle, obj, scene, box, boxAddress);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2001b5f0) */
        break;
    }
}

/* subMenu_runEventSceneState_8128CBC(r5 = event scene object) */
Next subMenu_runEventSceneState_8128CBC(void) {
    u32 saved_r5 = R5;
    run_event_scene_state(G(SubMenu, R5), G(BattleState, R5), G(BattleObject, R5), G(Chatbox, R5), R5);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── init_eventSceneState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_init_eventSceneState(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_init_eventSceneState(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_init_eventSceneState(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_init_eventSceneState(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_init_eventSceneState(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void load_event_gfx_data(void);

void init_sequential_indices(SequentialTilemap *tilemap, u32 first_tile, u32 tile_gfx);
/* generated wrapper: sprite_initSequentialIndices calls its typed function init_sequential_indices directly (C values, no guest registers) */
static inline void call_sprite_initSequentialIndices(SequentialTilemap *tilemap, u32 first_tile, u32 tile_gfx) {
    init_sequential_indices(tilemap, first_tile, tile_gfx);
}

void fill_object_grid(EventSceneGridObject *object, u16 value);
/* generated wrapper: eventScene_fill3x3TileGrid_8129104 calls its typed function fill_object_grid directly (C values, no guest registers) */
static inline void call_eventScene_fill3x3TileGrid_8129104(EventSceneGridObject *object, u32 value) {
    fill_object_grid(object, (u16)value);
}

void reset_entity_records(void);

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_init_eventSceneState(EmotionRecord *record) {
    spawn_emotion_records(record);
}

u32 get_event_flag_list(u8 *list);
/* generated wrapper: getEventFlagList calls its typed function get_event_flag_list directly (C values, no guest registers) */
static inline u32 call_getEventFlagList(u8 *list) {
    return get_event_flag_list(list);
}

void write_tile_block(u16 *tilemap, u32 tile);
/* generated wrapper: tilemap_writeTileBlock4x3_802B51C calls its typed function write_tile_block directly (C values, no guest registers) */
static inline void call_tilemap_writeTileBlock4x3_802B51C(u16 *tilemap, u32 tile) {
    write_tile_block((u16 *)(uintptr_t)tilemap, tile);
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState
call_battleObject_advanceAnimTableBy0xFF_8120CC8_init_eventSceneState(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState){result.index, result.byte};
}

void render_chip_select_names(u16 *chip_ids, u32 gfx_buffer, Rec_render_chip_select_names_menu *menu);

BcdTilesResult draw_bcd_digit_rows(u32 digit_tiles, u16 *entry_list, S20364C0 *menu);

void refresh_cell(u16 *text_table, SubMenu *menu);
/* generated wrapper: subMenu_drawSelectedEntryText_81290A4 calls its typed function refresh_cell directly (C values, no guest registers) */
static inline void call_sub_81290A4_init_eventSceneState(u16 *text_table, SubMenu *menu) {
    refresh_cell(text_table, menu);
}

u32 render_background_tilemap_layers(void);
/* generated wrapper: e_renderBgTilemapLayers calls its typed function render_background_tilemap_layers directly (C values, no guest registers) */
static inline void call_e_renderBgTilemapLayers(void) {
    render_background_tilemap_layers();
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_init_eventSceneState(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

void run_all_update_handlers(void);

EStructLastValues update_estruct_sprites(void);

enum {
    SCENE_OVERLAY_PALETTE_init_eventSceneState = 8, /* overlay palette entry of the event scene */
    SCENE_DISPLAY_CONTROL = 0x1F40,
    BG_SCROLL_VALUES = 6, /* X and Y for three backgrounds */
    SCENE_FIRST_TILE = 0x9070,
    SCENE_TILE_GFX_VRAM = 0x6008E00,
    SCENE_GRID_TILE = 0x9060,
    FLAG_LIST_BLOCK_TILE = 0x90D4,

    TEXT_PARAM_UNSET = 0xFF,
    SCENE_FADE = 8, /* screen fade that brings the scene in */
    SCENE_FADE_SPEED_init_eventSceneState = 0x10,
    SCENE_STEP_RUN = 4
};

/* Start of the render info, layout as this function uses it: the background scroll values. */
typedef struct {
    u8 pad_00[16];
    u16 BGScroll[BG_SCROLL_VALUES];
} EventSceneScrollView;

/* One-time setup of the event scene: reset graphics, load the scene's tiles and
 * sprite records, draw the event flag list if it has any entries, then fade in
 * and run the first update of the scene's objects. */
void init_event_scene_state(SubMenu *scene) {
    call_SetEventFlagFromImmediate_init_eventSceneState(EVENT_197 >> 8, EVENT_197 & 0xFF);
    call_SetEventFlagFromImmediate_init_eventSceneState(EVENT_1AD >> 8, EVENT_1AD & 0xFF);

    /* Clear video memory and graphics work buffers. */
    call_zeroFillVRAM_init_eventSceneState();
    call_ZeroFill_byte_3001960_init_eventSceneState();
    call_ZeroFillGFX30025c0_init_eventSceneState();
    call_toolkit_applyOverlayPalette_80015FC_init_eventSceneState(SCENE_OVERLAY_PALETTE_init_eventSceneState);

    /* Set the display control value and zero the background scroll values. */
    eToolkit.RenderInfoPtr->LCDControl = SCENE_DISPLAY_CONTROL;
    EventSceneScrollView *view = (EventSceneScrollView *)eToolkit.RenderInfoPtr;
    for (u32 i = 0; i < BG_SCROLL_VALUES; i++) {
        view->BGScroll[i] = 0;
    }

    /* Load the scene graphics and build its tilemaps. */
    load_event_gfx_data();
    call_sprite_initSequentialIndices((SequentialTilemap *)byte_201BB60, SCENE_FIRST_TILE, SCENE_TILE_GFX_VRAM);
    call_eventScene_fill3x3TileGrid_8129104((EventSceneGridObject *)byte_201BB60, SCENE_GRID_TILE);

    /* Recreate the scene's sprite records from the ROM spawn table. */
    reset_entity_records();
    call_battle_spawnEStructRecordsFromTable_80465A0_init_eventSceneState(event_scene_effects);

    /* Collect the event flag list; draw its tile block only if it is not empty. */
    u32 flag_count = call_getEventFlagList((u8 *)byte_201BDB8);
    scene->EntryCount = flag_count;
    if (flag_count != 0) {
        call_tilemap_writeTileBlock4x3_802B51C(byte_201BB60, FLAG_LIST_BLOCK_TILE);
    }

    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_init_eventSceneState anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_init_eventSceneState(0, dword_8129180);
    scene->SubStateOffset = anim.index;
    scene->YesNoCursor = anim.byte;

    scene->FrameCounter = 0;
    scene->TextParam = TEXT_PARAM_UNSET;
    scene->TextParam = TEXT_PARAM_UNSET; /* the original stores this twice */

    /* Render the list's names and numbers. */
    if (scene->EntryCount != 0) {
        render_chip_select_names(byte_201BDB8, A_eDecompBuffer2013A00, (Rec_render_chip_select_names_menu *)scene);
        draw_bcd_digit_rows(A_eTextScript201BA00, byte_201BDB8, (S20364C0 *)scene);
        call_sub_81290A4_init_eventSceneState(byte_201BDB8, scene);
    }

    /* Show the backgrounds, start the screen fade and advance to the next step. */
    call_e_renderBgTilemapLayers();
    call_SetScreenFade_init_eventSceneState(SCENE_FADE, SCENE_FADE_SPEED_init_eventSceneState);
    scene->JumpOffset01 = SCENE_STEP_RUN;

    /* First update and sprite pass for the scene's objects. */
    run_all_update_handlers();
    update_estruct_sprites();
}

/* init_eventSceneState(r5 = event scene state) */
Next init_eventSceneState(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;
    init_event_scene_state(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── battle_tickStateAndEntities ── */
/* the handlers of off_8128DE8 (typed functions, called directly) */
void update_enemy_display(BattleObject *obj);
void chip_select_update_sub_8128E2C(SubMenu *menu);
void chatbox_setMessage_body(Chatbox *box, u32 boxAddress);

/* the per-frame updates that follow the handler */
void run_all_update_handlers(void);
EStructLastValues update_estruct_sprites(void);

/* Selectors of the handler table off_8128DE8 (byte offsets of its entries). */
enum {
    RUN_ENEMY_DISPLAY = 0,
    RUN_CHIP_SELECT = 4,
    RUN_CHATBOX_SET_MESSAGE = 8,
};

/* Run the current battle state's handler, then update all entities and sprites. */
void battle_tickStateAndEntities_impl(const BattleState *battle, BattleObject *obj, SubMenu *menu, Chatbox *box,
                                      u32 boxAddress) {
    /* The state phase is a byte offset into the handler table. */
    u32 handlerOffset = battle->StatePhase;

    switch (handlerOffset) {
    case RUN_ENEMY_DISPLAY:
        update_enemy_display(obj);
        break;
    case RUN_CHIP_SELECT:
        chip_select_update_sub_8128E2C(menu);
        break;
    case RUN_CHATBOX_SET_MESSAGE:
        chatbox_setMessage_body(box, boxAddress);
        break;
    default: /* out of domain: the offset is past the table or between two entries */
        break;
    }
    run_all_update_handlers();
    update_estruct_sprites();
}

/* battle_tickStateAndEntities: r5 = battle state. The registers the sprite update does not keep
 * are held across the call. */
Next battle_tickStateAndEntities(void) {
    u32 state = R5, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    battle_tickStateAndEntities_impl(G(BattleState, R5), G(BattleObject, R5), G(SubMenu, R5), G(Chatbox, R5), R5);
    R5 = state, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    RETURN_TO_CALLER();
}

/* ── subMenu_loadFirstEnemySpriteState_8128DF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 setup_battle_sprite_sub_811C2A8(u32 slot_index, u32 struct_key, u32 r6_in);
/* generated wrapper: sprite_initGuiSpriteByIndex_811C2A8 calls its typed function setup_battle_sprite_sub_811C2A8 directly (C values, no guest registers) */
static inline void call_sub_811C2A8(u32 slot_index, u32 struct_key) {
    setup_battle_sprite_sub_811C2A8(slot_index, struct_key, 0);
}

void load_enemy_sprite(u32 enemyId, u32 slotIndex);
/* generated wrapper: battle_loadEnemySprite calls its typed function load_enemy_sprite directly (C values, no guest registers) */
static inline void call_battle_loadEnemySprite(u32 enemyId, u32 slotIndex) {
    load_enemy_sprite(enemyId, slotIndex);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_8128DF4(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void draw_chatbox_window_if_pending(const Chatbox *chatbox, SubMenu *chatbox_addr);
void queue_object_oam_entry(SubMenu *menu);

/* Display state the object moves to once the screen fade has ended. */
enum { ENEMY_DISPLAY_STATE_AFTER_FADE = 4 };

/* Per-frame update for the enemy display object.
 * On the first visit, load the sprite of the enemy named by byte_201BDB8
 * (GUI sprite setup, then the battle enemy sprite in slot 1) and mark the
 * visit. If the screen fade is no longer running, move to the display state
 * ENEMY_DISPLAY_STATE_AFTER_FADE. Then redraw the chatbox window and queue
 * the fixed OAM piece. */
void update_enemy_display(BattleObject *obj) {
    if (obj->ListIndex == 0) {
        u32 sprite_id = byte_201BDB8[0];
        call_sub_811C2A8(sprite_id, 0);
        call_battle_loadEnemySprite(sprite_id, 1);
        obj->ListIndex = 1;
    }
    if (!call_IsScreenFadeActive_sub_8128DF4()) {
        obj->Type = ENEMY_DISPLAY_STATE_AFTER_FADE;
    }
    draw_chatbox_window_if_pending((const Chatbox *)obj, (SubMenu *)obj);
    queue_object_oam_entry((SubMenu *)obj);
}

/* subMenu_loadFirstEnemySpriteState_8128DF4(object); the saved registers end as they were on entry */
Next subMenu_loadFirstEnemySpriteState_8128DF4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_enemy_display(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── subMenu_updateListCursor_8128E2C ── */
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
void render_chip_select_names(u16 *chip_ids, u32 gfx_buffer, Rec_render_chip_select_names_menu *menu);
BcdTilesResult draw_bcd_digit_rows(u32 digit_tiles, u16 *entry_list, S20364C0 *menu);
void draw_chatbox_window_if_pending(const Chatbox *chatbox, SubMenu *chatbox_addr);
void queue_object_oam_entry(SubMenu *menu);

void refresh_cell(u16 *text_table, SubMenu *menu);
/* generated wrapper: subMenu_drawSelectedEntryText_81290A4 calls its typed function refresh_cell directly (C values, no guest registers) */
static inline void call_sub_81290A4(u16 *text_table, SubMenu *menu) {
    refresh_cell(text_table, menu);
}

void reset_entry_status(u32 entry_key);
/* generated wrapper: e_resetEntryStatus calls its typed function reset_entry_status directly (C values, no guest registers) */
static inline void call_e_resetEntryStatus(u32 entry_key) {
    reset_entry_status(entry_key);
}

void set_struct_entry_active(u32 entryIndex);
/* generated wrapper: e_setStructEntryActive calls its typed function set_struct_entry_active directly (C values, no guest registers) */
static inline void call_e_setStructEntryActive(u32 entryIndex) {
    set_struct_entry_active(entryIndex);
}

u32 setup_battle_sprite_sub_811C2A8(u32 slot_index, u32 struct_key, u32 r6_in);
/* generated wrapper: sprite_initGuiSpriteByIndex_811C2A8 calls its typed function setup_battle_sprite_sub_811C2A8 directly (C values, no guest registers) */
static inline void call_sub_811C2A8_sub_8128E2C(u32 slot_index, u32 struct_key) {
    setup_battle_sprite_sub_811C2A8(slot_index, struct_key, 0);
}

void load_enemy_sprite(u32 enemyId, u32 slotIndex);
/* generated wrapper: battle_loadEnemySprite calls its typed function load_enemy_sprite directly (C values, no guest registers) */
static inline void call_battle_loadEnemySprite_sub_8128E2C(u32 enemyId, u32 slotIndex) {
    load_enemy_sprite(enemyId, slotIndex);
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_8128E2C(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_sub_8128E2C(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

enum {
    CS_VISIBLE_ROWS = 5, /* name rows shown in the chip list */
    CS_LIST_MODE = 0,    /* cursor mode: no option bits set */
    CS_CANCEL_FADE_TYPE = 0xC,
    CS_CANCEL_FADE_STEP = 0x10,
    CS_STATE_CANCEL = 8, /* state set when B cancels the screen */
    CS_NO_ENTRY = 0xFFFF /* empty slot in the entry table */
};

/* Rebuild the display for the entry under the cursor. */
static void chip_select_refresh_entry(SubMenu *menu) {
    draw_bcd_digit_rows(A_eTextScript201BA00, byte_201BDB8, (S20364C0 *)menu);
    call_sub_81290A4(byte_201BDB8, menu);

    /* The entry table is a grid of u16 values indexed by both cursor axes. */
    u32 index = menu->CursorB + menu->CursorA;
    u32 entry = byte_201BDB8[index];

    if (entry == CS_NO_ENTRY) {
        call_e_resetEntryStatus(0);
        call_e_setStructEntryActive(1);
    } else {
        call_sub_811C2A8_sub_8128E2C(entry, 0);
        call_battle_loadEnemySprite_sub_8128E2C(entry, 1);
    }
}

/* The cursor moved this frame: redraw names if the main axis changed,
 * then refresh the entry. Nothing to do if neither axis changed. */
static void chip_select_on_cursor_moved(SubMenu *menu) {
    bool mainMoved = menu->CursorB != menu->CursorBPrev;
    bool subMoved = menu->CursorA != menu->CursorAPrev;
    if (!mainMoved && !subMoved) {
        return;
    }

    if (mainMoved) {
        render_chip_select_names(byte_201BDB8, A_eDecompBuffer2013A00, (Rec_render_chip_select_names_menu *)menu);
    }
    chip_select_refresh_entry(menu);
}

/* The cursor did not move: B cancels the screen. */
static void chip_select_on_no_input(SubMenu *menu) {
    if (call_IsButtonPressed_sub_8128E2C(JOYPAD_B)) { /* B not pressed */
        return;
    }
    call_SetScreenFade_sub_8128E2C(CS_CANCEL_FADE_TYPE, CS_CANCEL_FADE_STEP);
    menu->JumpOffset02 = CS_STATE_CANCEL;
}

/* One frame of the chip-select screen. Returns the index of the list's bottom visible row. */
static u32 chip_select_step(SubMenu *menu) {
    /* Remember the cursor position from before this frame's input. */
    menu->CursorBPrev = menu->CursorB;
    menu->CursorAPrev = menu->CursorA;

    u32 held = eToolkit.JoypadPtr->LowSensitivityHeld;
    MenuCursorResult cursor = adjust_menu_cursor(held, CS_VISIBLE_ROWS, CS_LIST_MODE, 0, (u8 *)menu);
    if (cursor.moved != 0) {
        chip_select_on_cursor_moved(menu);
    } else {
        chip_select_on_no_input(menu);
    }

    draw_chatbox_window_if_pending((const Chatbox *)menu, menu);
    queue_object_oam_entry(menu);
    return cursor.lastRow;
}

void chip_select_update_sub_8128E2C(SubMenu *menu) {
    chip_select_step(menu);
}

/* subMenu_updateListCursor_8128E2C: chip-select screen update. */
Next subMenu_updateListCursor_8128E2C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R12 = CS_LIST_MODE; /* left by the cursor call; a name redraw may overwrite it */
    u32 lastRow = chip_select_step(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R9 = lastRow;
    RETURN_TO_CALLER();
}

/* ── chatbox_setMessage ── */
u32 screen_fade_active_flag(void);
void draw_chatbox_window_if_pending(const Chatbox *chatbox, SubMenu *chatbox_addr);
void queue_object_oam_entry(SubMenu *menu);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
u32 hide_chatbox_visible(void);

enum { CHATBOX_MESSAGE_BYTES = 0x80, CHATBOX_MESSAGE_HEADER = 0x14 };

void chatbox_setMessage_body(Chatbox *box, u32 boxAddress) {
    draw_chatbox_window_if_pending(box, (SubMenu *)box);
    /* The OAM routine views the same memory as a submenu. */
    queue_object_oam_entry((SubMenu *)box);

    /* Wait for the screen fade to finish before replacing the message. */
    if (screen_fade_active_flag() == 1) {
        return;
    }

    copy_words_CopyWords(A_unk_2037780, boxAddress, CHATBOX_MESSAGE_BYTES);

    /* Initialize the message header and start at the first script and line. */
    *(u8 *)box = CHATBOX_MESSAGE_HEADER;
    box->TextScriptIdx = 0;
    box->CurrLine = 0;

    /* Hide the chatbox and clear its effect state. */
    hide_chatbox_visible();
}

Next chatbox_setMessage(void) {
    chatbox_setMessage_body(G(Chatbox, R5), R5);
    RETURN_TO_CALLER();
}

/* ── init_loadEventGfxData ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Unpack the event graphics: byte_8128F38 is the list of compressed blocks
 * (initRefs) that process_copy_list decompresses or copies into place.
 * The two carried values are handed on to the list loader as they came in. */
void load_event_gfx_data(void) {
    process_copy_list(byte_8128F38);
}

/* init_loadEventGfxData() */
Next init_loadEventGfxData(void) {
    load_event_gfx_data();
    RETURN_TO_CALLER();
}

/* ── e_renderBgTilemapLayers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline u32 call_CopyBackgroundTiles_e_renderBgTilemapLayers(u32 start_col, u32 start_row, u32 block_index,
                                                                   u32 tile_ids_addr, u32 width, u32 height) {
    return copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height).offset;
}

/* Background tile blocks of the scene's two layers and the size of each tile rectangle. */
enum {
    NARROW_LAYER_BLOCK = 3,
    NARROW_LAYER_WIDTH = 15,
    WIDE_LAYER_BLOCK = 2,
    WIDE_LAYER_WIDTH = 30,
    LAYER_HEIGHT = 20
};

/* Redraw both background tilemap layers from their decompressed tile-id buffers,
 * the narrow one first, both starting at column 0, row 0.
 * Returns the offset left by the copy of the wide layer. */
u32 render_background_tilemap_layers(void) {
    call_CopyBackgroundTiles_e_renderBgTilemapLayers(0, 0, NARROW_LAYER_BLOCK, A_byte_201BB60, NARROW_LAYER_WIDTH,
                                                     LAYER_HEIGHT);
    return call_CopyBackgroundTiles_e_renderBgTilemapLayers(0, 0, WIDE_LAYER_BLOCK, A_byte_201BDF8, WIDE_LAYER_WIDTH,
                                                            LAYER_HEIGHT);
}

/* e_renderBgTilemapLayers: outputs r2 (from the redraw) and r5. The original's pop
 * restores r4-r7 to their values at entry, so the adapter saves them first and
 * writes them back before returning. */
Next e_renderBgTilemapLayers(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R2 = render_background_tilemap_layers();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_drawWindow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_row_animation(SubMenu *obj, u32 pos_hi, u32 base, u32 frame_off, u32 counter_off, u32 layer, u16 *extra3,
                        u32 extra4);
/* generated wrapper: chatbox_queueAnimatedSprite_8129018 calls its typed function step_row_animation directly (C values, no guest registers) */
static inline void call_sub_8129018(u32 pos_hi, u32 base, u32 frame_off, u32 counter_off, u32 extra3, SubMenu *obj,
                                    u32 extra4, u32 layer) {
    step_row_animation(obj, pos_hi, base, frame_off, counter_off, layer, G(u16, extra3), extra4);
}

/* Fixed arguments of the chatbox window draw. The width and height follow the
 * 32x12-tile window; the roles of the other values are inferred, not confirmed. */
enum {
    CHATBOX_WINDOW_COLUMN = 2,
    CHATBOX_WINDOW_ROW = 0x12,
    CHATBOX_WINDOW_WIDTH_TILES = 32,
    CHATBOX_WINDOW_HEIGHT_TILES = 12,
    CHATBOX_WINDOW_OAM_ATTR01 = 0x40000000,
    CHATBOX_WINDOW_OAM_PARAMS = 0x10002
};

/* Draw the chatbox window while its redraw halfword is nonzero.
 * The callee needs both the chatbox fields and its guest address. */
void draw_chatbox_window_if_pending(const Chatbox *chatbox, SubMenu *chatbox_addr) {
    /* the game tests the whole halfword that starts at this field */
    const u16 *redraw_pending = (const u16 *)&chatbox->WindowTileWidth;

    if (*redraw_pending == 0) {
        return;
    }
    call_sub_8129018(CHATBOX_WINDOW_COLUMN, CHATBOX_WINDOW_ROW, CHATBOX_WINDOW_WIDTH_TILES, CHATBOX_WINDOW_HEIGHT_TILES,
                     A_byte_8128CA8, chatbox_addr, CHATBOX_WINDOW_OAM_ATTR01, CHATBOX_WINDOW_OAM_PARAMS);
}

/* chatbox_drawWindow: input r5 (chatbox); outputs none, r4-r7 preserved. */
Next chatbox_drawWindow(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_chatbox_window_if_pending(G(Chatbox, R5), G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_queueAnimatedSprite_8129018 ── */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);

enum {
    FRAME_SPACING = 16,          /* added to the low position halfword per frame index */
    ROW_MASK = 0xF,              /* low nibble of the animation byte: table row */
    COUNTER_SHIFT = 4,           /* high nibble of the animation byte: countdown */
    VRAM_REGION = 0x06,          /* top address byte of video memory */
    BYTE_IN_BOTH_HALVES = 0x0101 /* repeats a byte across a halfword */
};

/* Store one byte as the GBA bus does: video memory is 16 bits wide, so a byte
 * written there fills both bytes of its halfword. */
static void store_bus_byte(u8 *dest, u8 value) {
    if (((uintptr_t)dest >> 24) == VRAM_REGION) {
        u16 *pair = (u16 *)(dest - ((uintptr_t)dest & 1));
        *pair = value * BYTE_IN_BOTH_HALVES;
    } else {
        *dest = value;
    }
}

/* Queue one OAM entry for a battle object's table row, then step the object's
 * animation counter. The byte at counter_off in the object holds the counter in
 * its high nibble and the table row in its low nibble. When the counter is 1,
 * the animation table is advanced, and its results replace the row and the
 * counter. */
void step_row_animation(SubMenu *obj, u32 pos_hi, u32 base, u32 frame_off, u32 counter_off, u32 layer, u16 *extra3,
                        u32 extra4) {
    /* The object's offsets are chosen by the caller, so it is read as bytes. */
    u8 *obj_bytes = (u8 *)obj;

    /* The frame index is a halfword at frame_off. A zero offset means frame 0. */
    u32 frame = 0;
    if (frame_off != 0) {
        frame = *(u16 *)&obj_bytes[frame_off];
    }
    u32 pos = (pos_hi << 16) | (base + frame * FRAME_SPACING);

    /* Read the counter byte before the queue call. */
    u32 counter_byte = obj_bytes[counter_off];
    u32 counter = counter_byte >> COUNTER_SHIFT;
    u32 row = counter_byte & ROW_MASK;

    u32 unused_leftover;
    u32 next_row = queue_oam_from_table_row(pos, layer, row, extra3, extra4, &unused_leftover);

    u32 new_counter;
    if (counter != 1) {
        new_counter = counter - 1;
    } else {
        anim_table_read_result advanced = read_anim_table_byte(next_row, dword_8129180);
        store_bus_byte(&obj_bytes[counter_off], advanced.index);
        new_counter = advanced.byte;
    }

    /* Write the new counter into the high nibble and keep the row in the low nibble. */
    store_bus_byte(&obj_bytes[counter_off], (obj_bytes[counter_off] & ROW_MASK) | (new_counter << COUNTER_SHIFT));
}

/* chatbox_queueAnimatedSprite_8129018(r0 = pos_hi, r1 = base, r2 = frame_off, r3 = counter_off,
 *             r4, r6 = extra args, r5 = object, r7 = layer) -> none
 * The original pops r4 back to its entry value, so the adapter restores it. */
Next chatbox_queueAnimatedSprite_8129018(void) {
    u32 entry_r4 = R4;
    step_row_animation(G(SubMenu, R5), R0, R1, R2, R3, R7, G(u16, entry_r4), R6);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── sprite_queueFixedOamPieceAtObj_812907C ── */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);

enum {
    SCROLLBAR_PIECE_X = 0x62,
    SCROLLBAR_PIECE_Y = 0x0C,
    SCROLLBAR_PIECE_ATTR01 = (SCROLLBAR_PIECE_X << 16) | SCROLLBAR_PIECE_Y,
    SCROLLBAR_PIECE_PACKED = 0x10002,
    SCROLLBAR_PIECE_ATTR2_BASE = 0xB370,
    SCROLLBAR_VISIBLE_ENTRIES = 7,
    SCROLLBAR_TRAVEL = 0x48
};

/* Queue the submenu's scroll bar piece, placed according to the list's entry count and
 * scroll position. */
void queue_object_oam_entry(SubMenu *menu) {
    u32 entryCount = menu->EntryCount;
    u32 scrollPosition = menu->CursorB;

    compute_and_queue_oam_entry(SCROLLBAR_PIECE_ATTR01, SCROLLBAR_PIECE_PACKED, entryCount, scrollPosition,
                                SCROLLBAR_VISIBLE_ENTRIES, SCROLLBAR_PIECE_ATTR2_BASE, SCROLLBAR_TRAVEL);
}

/* sprite_queueFixedOamPieceAtObj_812907C: 0812907C-081290A4 THUMB. Takes the submenu in R5. The entry count,
 * scroll position and the flags of comparing the entry count with the visible entries are set before the call,
 * so that whatever the queueing code changes afterwards stays. The original restores the saved registers on
 * return, so the adapter restores them after the call. */
Next sprite_queueFixedOamPieceAtObj_812907C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SubMenu *menu = G(SubMenu, R5);

    R2 = menu->EntryCount, R3 = menu->CursorB;
    queue_object_oam_entry(menu);

    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── subMenu_drawSelectedEntryText_81290A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_sub_81290A4(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_sub_81290A4(u32 text_base, u32 entry_index, u32 work_buffer,
                                                          u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                          u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_sub_81290A4(u32 start_col, u32 start_row, u32 block_index,
                                                        u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    EMPTY_ENTRY = 0xFFFF,  /* table value of an entry with no text */
    TEXT_RECT_COLUMN = 16, /* tile rectangle that shows the entry's text */
    TEXT_RECT_ROW = 12,
    TEXT_RECT_WIDTH = 10,
    TEXT_RECT_HEIGHT = 6,
    TEXT_BG_BLOCK = 3, /* background tile block holding the rectangle */
    CLEAR_TILE = 0,
    ENTRY_TEXT_VRAM = 0x600B800, /* VRAM destination of the rendered glyphs */
    ENTRY_TEXT_LINES = 3,
    ENTRY_TEXT_PALETTE_OFFSET = 0
};

/* Draws the text of the selected sub-menu entry.
 * The entry index is the sum of the two cursor fields, and each table entry is
 * a halfword. An empty entry clears the text rectangle. Any other value renders
 * that text and copies the tile ids that display it into the rectangle. */
void refresh_cell(u16 *text_table, SubMenu *menu) {
    u32 index = menu->CursorB + menu->CursorA;
    u32 text_id = text_table[index];

    if (text_id == EMPTY_ENTRY) {
        call_call_sub_3005EBA_sub_81290A4(TEXT_RECT_COLUMN, TEXT_RECT_ROW, TEXT_BG_BLOCK, CLEAR_TILE, TEXT_RECT_WIDTH,
                                          TEXT_RECT_HEIGHT);
        return;
    }
    call_renderTextGfx_8045F8C_sub_81290A4(A_unk_201C2F8, text_id, A_byte_201B200, ENTRY_TEXT_VRAM, TEXT_RECT_WIDTH,
                                           ENTRY_TEXT_LINES, A_textFontGlyphTiles_86A5D60, ENTRY_TEXT_PALETTE_OFFSET);
    call_CopyBackgroundTiles_sub_81290A4(TEXT_RECT_COLUMN, TEXT_RECT_ROW, TEXT_BG_BLOCK, A_byte_813565C,
                                         TEXT_RECT_WIDTH, TEXT_RECT_HEIGHT);
}

/* subMenu_drawSelectedEntryText_81290A4(r0 = text table, r5 = sub-menu) -> nothing.
 * The helper calls overwrite r4-r7 as arguments, but the original pops
 * r4-r7 back to their entry values, so the adapter restores them. */
Next subMenu_drawSelectedEntryText_81290A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    refresh_cell(G(u16, R0), G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── eventScene_fill3x3TileGrid_8129104 ── */
/* The object holds a 3x3 grid of halfword cells; consecutive rows are 0x1E bytes apart. */
enum { GRID_ROWS = 3, GRID_COLS = 3 };

/* Store `value` into every cell of the object's 3x3 grid, row by row. */
void fill_object_grid(EventSceneGridObject *object, u16 value) {
    EventSceneGridObject *scene = object;

    for (u32 row = 0; row < GRID_ROWS; row++) {
        for (u32 col = 0; col < GRID_COLS; col++) {
            scene->Grid[row].Cells[col] = value;
        }
    }
}

/* eventScene_fill3x3TileGrid_8129104(r0 = object, r1 = value). Leaves r0 and r4-r7 unchanged. */
Next eventScene_fill3x3TileGrid_8129104(void) {
    fill_object_grid(G(EventSceneGridObject, R0), (u16)R1);
    RETURN_TO_CALLER();
}
