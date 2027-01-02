/*
 * menu/key_item_menu.c
 * The key item menu.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── HandleKeyItemMenu8128730 ── */
void setup_overlay_screen(SubMenu *state);
void run_scene_step(SubMenu *menu, u32 sound_param);
void flush_menu_updates_and_exit_if_idle(SubMenu *menu);

/* Selectors of off_8128744 (a byte offset; the ROM words, in order: 0x08128751, 0x081287b5, 0x081288e5). */
enum {
    RUN_KEY_ITEM_MENU_INIT_OVERLAY_SCREEN = 0,
    RUN_SUB_8128730 = 4,
    RUN_PET_MENU_FLUSH_UPDATES_AND_EXIT = 8,
};

/* Run the handler of the current key item menu state. The selector is a byte offset into the handler table. */
void dispatch_key_item_menu(SubMenu *menu, u32 sound_param) {
    switch (menu->JumpOffset01) {
    case RUN_KEY_ITEM_MENU_INIT_OVERLAY_SCREEN:
        setup_overlay_screen(menu);
        break;
    case RUN_SUB_8128730:
        run_scene_step(menu, sound_param);
        break;
    case RUN_PET_MENU_FLUSH_UPDATES_AND_EXIT:
        flush_menu_updates_and_exit_if_idle(menu);
        break;
    default: /* past the handler table */
        break;
    }
}

/* HandleKeyItemMenu8128730(r5 = menu) */
Next HandleKeyItemMenu8128730(void) {
    u32 saved_r5 = R5;
    dispatch_key_item_menu(G(SubMenu, R5), R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── keyItemMenu_initOverlayScreen_8128750 ── */
void zero_fill_vram_zeroFillVRAM(void);
void zero_fill_palette_3001960(void);
void zero_fill_bg_tile_id_blocks(void);
u32 apply_overlay_palette(u32 entry_index);
void load_screen_assets(void);
void build_key_item_list(SubMenu *info);
void render_text_row(SubMenu *state);
void build_tilemap(SubMenu *object);
void copy_sprite_staging_tiles(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    KEY_ITEM_OVERLAY_PALETTE = 0x10,
    KEY_ITEM_LCD_CONTROL = 0x1F40,
    KEY_ITEM_MENU_RUNNING = 4,     /* the value of the phase byte after the setup */
    KEY_ITEM_NOTHING_DRAWN = 0xFF, /* as the last drawn cursor, page and row */
    KEY_ITEM_FADE = 8,
    KEY_ITEM_FADE_FRAMES = 0x10
};

/* Open the key item menu: clear the screen, load its pictures, build the list of the items and fade in. */
void setup_overlay_screen(SubMenu *menu) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    zero_fill_vram_zeroFillVRAM();
    zero_fill_palette_3001960();
    zero_fill_bg_tile_id_blocks();
    apply_overlay_palette(KEY_ITEM_OVERLAY_PALETTE);

    render_info->LCDControl = KEY_ITEM_LCD_CONTROL;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    menu->JumpOffset01 = KEY_ITEM_MENU_RUNNING;
    menu->JumpOffset02 = 0;
    load_screen_assets();
    menu->FrameCounter = 0;
    menu->TextParam = 0;
    menu->CursorBPrev = KEY_ITEM_NOTHING_DRAWN;
    menu->CursorAPrev = KEY_ITEM_NOTHING_DRAWN;
    menu->PaletteStep = KEY_ITEM_NOTHING_DRAWN;

    build_key_item_list(menu);
    render_text_row(menu);
    build_tilemap(menu);
    copy_sprite_staging_tiles();
    set_screen_fade(KEY_ITEM_FADE, KEY_ITEM_FADE_FRAMES, 0);
}

/* keyItemMenu_initOverlayScreen_8128750(r5 = menu) */
Next keyItemMenu_initOverlayScreen_8128750(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    setup_overlay_screen(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_81287B4 ── */
void scene_step_refresh(SubMenu *menu, BattleObject *obj);
void grid_cursor_screen_update(u32 sound_param, SubMenu *menu, u32 *last_row, u32 *wrap_mode);
void commit_and_reset_chatbox(u32 chatbox_addr, u8 *chatbox_text);
void queue_hp_update(BattleObject *object);
void copy_sprite_staging_tiles(void);

/* Selectors of off_81287D0 (a byte offset; the ROM words, in order: 0x081287dd, 0x08128801, 0x081288bd). */
enum {
    RUN_SCENE_STEP = 0,
    RUN_MENU_GRID_CURSOR_SCREEN_UPDATE = 4,
    RUN_CHATBOX_COMMIT_AND_RESET_TEXT = 8,
};

/* Run the handler of the key item menu's current step (a byte offset into the handler table), then draw the HP and the
 * sprite tiles. */
void run_scene_step(SubMenu *menu, u32 sound_param) {
    /* what the handlers leave in these is not read after the call */
    u32 last_row = 0;
    u32 wrap_mode = 0;
    switch (menu->JumpOffset02) {
    case RUN_SCENE_STEP:
        scene_step_refresh(menu, (BattleObject *)menu);
        break;
    case RUN_MENU_GRID_CURSOR_SCREEN_UPDATE:
        grid_cursor_screen_update(sound_param, menu, &last_row, &wrap_mode);
        break;
    case RUN_CHATBOX_COMMIT_AND_RESET_TEXT:
        commit_and_reset_chatbox((uintptr_t)menu, (u8 *)menu);
        break;
    default: /* past the handler table */
        break;
    }
    queue_hp_update((BattleObject *)menu);
    copy_sprite_staging_tiles();
}

/* sub_81287B4(r5 = menu) */
Next sub_81287B4(void) {
    u32 saved_r5 = R5;
    run_scene_step(G(SubMenu, R5), R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sceneStep_81287DC ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void battle_object_affine_enqueue(BattleObject *obj);

void run_cell_text_script(SubMenu *battle_object);

enum {
    SUBMENU_STEP_FADE_IDLE = 4, /* step selected once no screen fade is running */
};

/* sceneStep_81287DC: when the screen fade is not active, move the submenu to the next step.
 * Then run the two object helpers and save the current cursor positions as the previous ones.
 * Both pointers refer to the same object. */
void scene_step_refresh(SubMenu *menu, BattleObject *obj) {
    if (!call_IsScreenFadeActive()) {
        menu->JumpOffset02 = SUBMENU_STEP_FADE_IDLE;
    }

    battle_object_affine_enqueue(obj);
    run_cell_text_script(menu);

    menu->CursorBPrev = menu->CursorB;
    menu->CursorAPrev = menu->CursorA;
    menu->PaletteStep = menu->YesNoCursor;
}

/* sceneStep_81287DC: r5 = object -> r5 */
Next sceneStep_81287DC(void) {
    u32 object_address = R5;
    u32 saved_r4 = R4;
    scene_step_refresh(G(SubMenu, object_address), G(BattleObject, object_address));
    R4 = saved_r4;
    R5 = object_address;
    RETURN_TO_CALLER();
}

/* ── menu_gridCursorScreenUpdate ── */
u32 read_pressed_buttons(void);
u32 chatbox_mask_eFlags(u32 flag_mask);
void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 sound_param);
CursorMove move_cursor_left_right(u32 keys, u32 count, u32 flags, u32 index);
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u8 *base);
void render_text_row(SubMenu *state);
void build_tilemap(SubMenu *object);
void check_text_script_end(BattleObject *actor);
void battle_object_affine_enqueue(BattleObject *obj);
void run_cell_text_script(SubMenu *battle_object);

enum {
    CHATBOX_EXIT_FLAGS = 8, /* chatbox event flag bit that lets START/B leave a list with entries */
    EXIT_SELECTION_menu_gridCursorScreenUpdate = 8, /* selection handed to the confirm-exit-and-fade routine */
    GRID_COLUMNS = 2,                               /* entries per row of the list */
    CURSOR_WRAP = 1,                                /* left/right movement option */
    LIST_ADJUST_OPTIONS = 4                         /* options of the up/down list handler */
};

/* Helpers ----------------------------------------------------------------- */

/* Low-sensitivity held buttons from the toolkit's joypad state. */
static u32 held_buttons_low(void) {
    return eToolkit.JoypadPtr->LowSensitivityHeld;
}

/* True if any of the given buttons was newly pressed. */
static bool button_pressed(u32 buttons) {
    return (read_pressed_buttons() & buttons) != 0;
}

/* Per-frame update of a two-column grid cursor menu. The bottom visible row, the
 * render state and the wrap mode are only written when the list handler or the
 * text row drawing produces them. */
void grid_cursor_screen_update(u32 sound_param, SubMenu *menu, u32 *last_row, u32 *wrap_mode) {
    /* Mirror the cursor's index and position into the shadow fields. */
    menu->CursorBPrev = menu->CursorB;
    menu->CursorAPrev = menu->CursorA;
    menu->PaletteStep = menu->YesNoCursor;

    /* START or B leaves the menu: always for an empty list, otherwise only while
     * the chatbox flag is set. */
    bool exit_requested = (menu->EntryCount == 0 && button_pressed(JOYPAD_START | JOYPAD_B)) ||
                          (chatbox_mask_eFlags(CHATBOX_EXIT_FLAGS) != 0 && button_pressed(JOYPAD_START | JOYPAD_B));

    if (exit_requested) {
        /* Confirm exit and fade out. */
        submenu_confirm_exit_and_fade(EXIT_SELECTION_menu_gridCursorScreenUpdate, menu, sound_param);
    } else if (menu->EntryCount != 0) {
        /* Left/right: two columns, or one when the row has a single entry left. */
        s32 spare = menu->EntryCount - ((menu->CursorB << 1) + (menu->CursorA << 1));
        u32 columns = (spare >= GRID_COLUMNS) ? GRID_COLUMNS : 1;

        CursorMove moved = move_cursor_left_right(held_buttons_low(), columns, CURSOR_WRAP, menu->YesNoCursor);

        if (moved.index != menu->YesNoCursor) {
            /* The column changed: store it and finish this frame. */
            menu->YesNoCursor = moved.index;
        } else {
            /* Up/down: the list handler works in rows, so give it the row count for the call. */
            u32 entry_count = menu->EntryCount;
            menu->EntryCount = (entry_count + 1) >> 1;

            MenuCursorResult adjusted = adjust_menu_cursor(held_buttons_low(), LIST_ADJUST_OPTIONS, 0, 0, (u8 *)menu);
            menu->EntryCount = entry_count;
            *last_row = adjusted.lastRow;
            *wrap_mode = adjusted.wrap;

            if (adjusted.moved != 0) {
                /* Go back to the left column if the right one is past the last entry. */
                s32 slot_end = (menu->CursorB << 1) + ((menu->CursorA + 1) << 1);
                if (slot_end > menu->EntryCount) {
                    menu->YesNoCursor = 0;
                }

                render_text_row(menu);
                build_tilemap(menu);
            } else if (button_pressed(JOYPAD_A)) {
                /* A confirms the current entry. */
                check_text_script_end((BattleObject *)menu);
            }
        }
    }

    /* Common tail for every path: queue the sprites and run the selection's text script. */
    battle_object_affine_enqueue((BattleObject *)menu);
    run_cell_text_script(menu);
}

/* menu_gridCursorScreenUpdate: 08128800-081288BC THUMB, bn6f asm33.s:11205
 *   inputs:  r2 r4 r5 r6 r7 r10 lr
 *   outputs: r5 r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 r2 r3 r4 r6 lr
 *   preserved: r7 r8 */
Next menu_gridCursorScreenUpdate(void) {
    SubMenu *menu = G(SubMenu, R5);
    grid_cursor_screen_update(R2, menu, &R9, &R12);
    R5 = (u32)(uintptr_t)menu;
    RETURN_TO_CALLER();
}

/* ── chatbox_commitAndResetText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_chatbox_commitAndResetText(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline void call_CopyWords(u32 src, u32 dest, u32 size) {
    copy_words_CopyWords(src, dest, size);
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_chatbox_commitAndResetText(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 hide_chatbox_visible(void);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_chatbox_commitAndResetText(void) {
    hide_chatbox_visible();
}

/* chatbox_commitAndResetText: 081288BC-081288E4 THUMB, bn6f asm33.s:11377
 * Does nothing while a screen fade is running. Otherwise it copies the
 * chatbox text buffer out, clears the buffer, writes 0x30 to its first byte,
 * and then runs chatbox_8040818. */
#define CHATBOX_TEXT_BYTES 0x80
#define CHATBOX_RESET_CHAR 0x30

void commit_and_reset_chatbox(u32 chatbox_addr, u8 *chatbox_text) {
    /* Skip the commit while the screen is fading. */
    if (call_IsScreenFadeActive_chatbox_commitAndResetText()) {
        return;
    }

    /* Save the text buffer, clear it, and reset its first character. */
    call_CopyWords(chatbox_addr, A_unk_2037780, CHATBOX_TEXT_BYTES);
    call_ZeroFillByWord_chatbox_commitAndResetText(chatbox_addr, CHATBOX_TEXT_BYTES);
    chatbox_text[0] = CHATBOX_RESET_CHAR;

    /* Hide the chatbox and clear its effect state. */
    call_chatbox_8040818_chatbox_commitAndResetText();
}

/* Thin adapter: r5 holds the chatbox buffer pointer on entry. */
Next chatbox_commitAndResetText(void) {
    commit_and_reset_chatbox(R5, G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── pet_menuFlushUpdatesAndExit_81288E4 ── */
void battle_object_affine_enqueue(BattleObject *obj);
void queue_hp_update(BattleObject *object);
u32 screen_fade_active_flag(void);
u32 pet_menuExitToMap(void);

/* Run the affine and HP updates on the PET menu's state block, then leave for
 * the map unless a screen fade is still running. */
void flush_menu_updates_and_exit_if_idle(SubMenu *menu) {
    /* both update routines treat the menu state block as a battle object */
    battle_object_affine_enqueue((BattleObject *)menu);
    queue_hp_update((BattleObject *)menu);

    if (screen_fade_active_flag() != 1) {
        pet_menuExitToMap();
    }
}

/* pet_menuFlushUpdatesAndExit_81288E4(r5 = PET menu state) -> r5 unchanged */
Next pet_menuFlushUpdatesAndExit_81288E4(void) {
    u32 menu_address = R5;
    u32 saved_r4 = R4;
    flush_menu_updates_and_exit_if_idle(G(SubMenu, menu_address));
    R4 = saved_r4;
    R5 = menu_address;
    RETURN_TO_CALLER();
}

/* ── init_loadScreenAssets ── */
KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_init_loadScreenAssets(u32 start_col, u32 start_row, u32 block_index,
                                                                  u32 tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

enum {
    SOURCE_TABLE_WORDS_init_loadScreenAssets = 8, /* two 4-word records at off_8128950 */
    COPIED_WORDS_PER_RECORD = 2,
    SCREEN_WIDTH_TILES = 30,
    SCREEN_HEIGHT_TILES = 20
};

/* Load the graphics, text and tilemap of the screen, then draw its background. */
void load_screen_assets(void) {
    u32 src = 0;
    u32 dst = 0;

    /* Build an init-ref list. Each source record is { key, index, word, word };
     * it becomes the keyed table entry followed by the two words as they are. */
    do {
        u32 key = off_8128950[src++];
        u32 table_index = off_8128950[src++];

        eDecompInitRefsBuffer[dst++] = find_key_entry(key, table_index, 0, 0, 0, 0).value;

        for (u32 i = 0; i < COPIED_WORDS_PER_RECORD; i++) {
            eDecompInitRefsBuffer[dst++] = off_8128950[src++];
        }
    } while (src < SOURCE_TABLE_WORDS_init_loadScreenAssets);
    eDecompInitRefsBuffer[dst] = 0; /* list terminator */

    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);
    process_copy_list((const CopyListEntry *)byte_8128978); /* the screen's fixed asset list */

    /* draw a full screen of tiles from the loaded tilemap into tile block 1 */
    call_CopyBackgroundTiles_init_loadScreenAssets(0, 0, 1, A_eTextScript201BA00, SCREEN_WIDTH_TILES,
                                                   SCREEN_HEIGHT_TILES);
}

Next init_loadScreenAssets(void) {
    u32 caller_r4 = R4;
    u32 caller_r5 = R5;
    load_screen_assets();
    R4 = caller_r4;
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_buildKeyItemList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_submenu_buildKeyItemList(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
typedef struct {
    u32 value;
    bool z;
} call_CheckKeyItem_result_submenu_buildKeyItemList;
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline call_CheckKeyItem_result_submenu_buildKeyItemList call_CheckKeyItem_submenu_buildKeyItemList(
    u32 keyIndex) {
    CheckKeyItemResult result = check_key_item_CheckKeyItem(keyIndex);
    return (call_CheckKeyItem_result_submenu_buildKeyItemList){result.item_count, result.item_count == 0};
}

enum {
    KEY_ITEM_ID_COUNT = 0x70,   /* key item ids 0..0x6F are checked */
    KEY_ITEM_LIST_BYTES = 0xDE, /* size of the list that is cleared */
};

/* One 2-byte list slot, layout as this function uses it; a zero halfword is an empty slot. */
typedef union {
    u16 packed;
    struct {
        u8 id;
        u8 amount; /* the owned byte returned by CheckKeyItem */
    };
} KeyItemEntry;

#define KEY_ITEM_SLOTS (KEY_ITEM_LIST_BYTES / sizeof(KeyItemEntry))

/* Rebuilds the key-item list at eTextScript201BF00. Each owned key item is written
 * to the slot chosen by a lookup table, the number of owned key items is stored in
 * the submenu's entry count, then the empty slots are packed out. */
void build_key_item_list(SubMenu *info) {
    KeyItemEntry *list = (KeyItemEntry *)eTextScript201BF00;
    u32 count = 0;

    /* Clear the list, then write one entry per owned key item. */
    call_ZeroFillByByte_submenu_buildKeyItemList(eTextScript201BF00, KEY_ITEM_LIST_BYTES);
    for (u32 key = 0; key < KEY_ITEM_ID_COUNT; key++) {
        call_CheckKeyItem_result_submenu_buildKeyItemList res = call_CheckKeyItem_submenu_buildKeyItemList(key);
        if (!res.z) {
            KeyItemEntry *entry = &list[byte_81286C4[key]];
            entry->id = key;
            entry->amount = res.value;
            count++;
        }
    }
    info->EntryCount = count;

    /* Pack the list: for each empty slot, pull the nonzero entries after it forward. */
    for (u32 i = 0; i < KEY_ITEM_SLOTS; i++) {
        if (list[i].packed != 0) {
            continue;
        }
        KeyItemEntry *write = &list[i];
        KeyItemEntry *read = &list[i + 1];
        do {
            u16 value = read->packed;
            if (value != 0) {
                write->packed = value;
                read->packed = 0;
                write++;
            }
            read++;
        } while (read < &list[KEY_ITEM_SLOTS]);
    }
}

/* submenu_buildKeyItemList(r5 = caller struct) -> r5 unchanged */
Next submenu_buildKeyItemList(void) {
    build_key_item_list(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── dead_8128A38 ── */
/*
 * dead_8128A38: Clears a block of VRAM starting at 0x06004020 by calling the zero-fill helper with a length of
 * 0x20. Nothing in the context calls it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08128A38-08128A44
 * THUMB, bn6f asm33.s:11651). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_8128A38_typed) */
static Next L_dead_8128A38(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 08128A38: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08128A3A: ldr r0, dword_8128AA0 // =0x6004020 */
    r0 = 0x6004020;
    /* 08128A3C: mov r1, #0x20 */
    r1 = 0x20;
    /* 08128A3E: bl ZeroFillByWord */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x8128A42 | 1u;
        CALL_LEAF(ZeroFillByWord, 0x8128A42);
        lr = LR;
        RET_ASSERT(0x8128A42);
    }
    /* 08128A42: pop {pc} */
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
static void dead_8128A38_typed(void) {
    u32 return_address = LR;
    run(L_dead_8128A38);
    LR = return_address;
}

/*
 * dead_8128A38() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_8128A38(void) {
    dead_8128A38_typed();
    return DONE;
}

/* ── chatbox_renderTextRowToVram_8128A44 ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

#define KEY_ITEM_TEXT_VRAM 0x06004020u

enum {
    KEY_ITEMS_ON_SCREEN = 8,
    KEY_ITEMS_PER_ROW = 2,
    KEY_ITEM_TEXT_WIDTH = 10,
    KEY_ITEM_TEXT_BYTES = 0x280 /* tiles of one name */
};

/* One entry of the list at eTextScript201BF00. */
typedef struct {
    u8 Item; /* entry of TextScript873D9FC with its name */
    u8 pad_01;
} KeyItemEntry_chatbox_renderTextRowToVram_8128A44;

/* Draw the names of the items on the screen, from the row the list is scrolled to. */
void render_text_row(SubMenu *state) {
    const KeyItemEntry_chatbox_renderTextRowToVram_8128A44 *entries =
        (const KeyItemEntry_chatbox_renderTextRowToVram_8128A44 *)eTextScript201BF00;
    s32 first = state->CursorB * KEY_ITEMS_PER_ROW;
    s32 count = state->EntryCount - first;

    if (state->EntryCount == 0) {
        return;
    }
    for (s32 i = 0; i < count && i < KEY_ITEMS_ON_SCREEN; i++) {
        u32 offset = i * KEY_ITEM_TEXT_BYTES;
        render_text_entry((u16 *)(uintptr_t)A_TextScript873D9FC, entries[first + i].Item, A_byte_2017A00 + offset,
                          KEY_ITEM_TEXT_VRAM + offset, KEY_ITEM_TEXT_WIDTH, 1, A_textFontGlyphTiles_86A5D60, 0);
    }
}

/* chatbox_renderTextRowToVram_8128A44(r5 = menu) */
Next chatbox_renderTextRowToVram_8128A44(void) {
    render_text_row(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_buildStagingTileIdTable_8128AB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value) {
    fill_halfwords_HalfwordFill(dest, halfword_count, fill_value);
}

enum {
    BLANK_TILE_ID = 0x7200,
    FIRST_TILE_ID = 0x7201,
    MAX_ROW_PAIRS = 4,
    ROW_TILES = 23, /* width of one row of the table */
    ROW_PAIR_TILES = 2 * ROW_TILES,
    HALF_ROW_TILES = 10,
    SECOND_HALF_COLUMN = 13,
    STAGING_TABLE_BYTES = MAX_ROW_PAIRS * ROW_PAIR_TILES * sizeof(u16)
};

/* Build a table of interleaved tile pairs in the staging buffer (SpriteStagingTileIds).
 * First fills the whole table with the blank tile, then writes incrementing tile IDs
 * into two half-rows per row pair (at most MAX_ROW_PAIRS pairs).  The entry count
 * minus twice the cursor limits how many half-rows are written; a zero entry count
 * leaves the table blank. */
void build_tilemap(SubMenu *object) {
    u16 entry_count = object->EntryCount;
    u16 cursor = object->CursorB;
    u32 half_rows_left = entry_count - (cursor << 1);

    call_HalfwordFill(A_SpriteStagingTileIds, STAGING_TABLE_BYTES, BLANK_TILE_ID);

    if (entry_count == 0) {
        return;
    }

    u16 *top_row = SpriteStagingTileIds;
    u16 *bottom_row = SpriteStagingTileIds + ROW_TILES;
    u16 tile_id = FIRST_TILE_ID;

    for (u32 pairs_left = MAX_ROW_PAIRS; pairs_left != 0; pairs_left--) {
        /* left half-row */
        for (u32 column = 0; column < HALF_ROW_TILES; column++) {
            top_row[column] = tile_id++;
            bottom_row[column] = tile_id++;
        }

        if (--half_rows_left == 0) {
            break;
        }

        /* right half-row */
        for (u32 column = SECOND_HALF_COLUMN; column < SECOND_HALF_COLUMN + HALF_ROW_TILES; column++) {
            top_row[column] = tile_id++;
            bottom_row[column] = tile_id++;
        }

        if (--half_rows_left == 0) {
            break;
        }

        top_row += ROW_PAIR_TILES;
        bottom_row += ROW_PAIR_TILES;
    }
}

/* sprite_buildStagingTileIdTable_8128AB0(r5 = object pointer) -> r5 preserved */
Next sprite_buildStagingTileIdTable_8128AB0(void) {
    build_tilemap(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_copyStagingTilesToBg_8128B34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Layout of the staging copy: the 32x32 background tile block 2, starting at
 * column 4, row 3, receives a 0x17 x 8 region of tile IDs. */
enum {
    STAGING_BG_COLUMN = 4,
    STAGING_BG_ROW = 3,
    STAGING_BG_TILE_BLOCK = 2,
    STAGING_TILE_COLUMNS = 0x17,
    STAGING_TILE_ROWS = 8,
};

/* Copy the sprite staging tile IDs into background tile block 2 of the 32x32 map
 * at (4, 3), a 0x17 x 8 tile region. The call overwrites its argument registers,
 * so the adapter restores their entry values afterwards. */
void copy_sprite_staging_tiles(void) {
    call_CopyBackgroundTiles(STAGING_BG_COLUMN, STAGING_BG_ROW, STAGING_BG_TILE_BLOCK, A_SpriteStagingTileIds,
                             STAGING_TILE_COLUMNS, STAGING_TILE_ROWS);
}

/* sprite_copyStagingTilesToBg_8128B34(r10 = ..., lr = return) -> r5 (unchanged from entry).
 * The original pushes and pops r4-r7, so both leave with their entry values. */
Next sprite_copyStagingTilesToBg_8128B34(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    copy_sprite_staging_tiles();
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battleObjectAffineEnqueue_8128B4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
/* generated wrapper: battleObject_queueOamFromTableRow_811FAF4 calls its typed function queue_oam_from_table_row directly (C values, no guest registers) */
static inline u32 call_battleObject_queueOamFromTableRow_811FAF4(u32 coords, u32 packed, u32 row, u32 table,
                                                                 u32 extra_attr) {
    u32 left_r1 = packed;
    u32 result = queue_oam_from_table_row(coords, packed, row, G(u16, table), extra_attr, &left_r1);
    return result;
}

/* If the object's affine slot is active, queue one sprite OAM entry for it through the table row
 * and keep the returned next row index in the object.
 * This relies on the queueing call leaving the object pointer as it was, so the row is stored
 * straight into the same object (to be confirmed by the behaviour test). */
void battle_object_affine_enqueue(BattleObject *obj) {
    enum {
        ENTRY_LEFT_X = 0x100000,        /* screen x = 16, in the attr1 half */
        ENTRY_RIGHT_X_SHIFT = 0x680000, /* moves x to 120 */
        ENTRY_TOP_Y = 0x18,
        ENTRY_ROW_HEIGHT_SHIFT = 4, /* 16 pixels per step */
        ENTRY_ATTR2 = 0x20002,
        ENTRY_QUEUE_FLAGS = 0x40000000
    };

    if (obj->Unk_1e_Unk_1f == 0) {
        return;
    }

    u32 attr01 = ENTRY_LEFT_X;
    if (obj->MoveSubState & 1) { /* bit 0 places the entry further right */
        attr01 += ENTRY_RIGHT_X_SHIFT;
    }
    u32 y = (obj->Timer << ENTRY_ROW_HEIGHT_SHIFT) + ENTRY_TOP_Y;
    attr01 |= y;

    u32 queued = call_battleObject_queueOamFromTableRow_811FAF4(attr01, ENTRY_ATTR2, obj->DirectionAngle,
                                                                A_byte_8128678, ENTRY_QUEUE_FLAGS);
    obj->DirectionAngle = queued;
}

/* Thin adapter: r5 = object pointer. r4 is an argument to the wrapper, so restore it
 * afterwards; r5 is written back unchanged, as the original's pop does. */
Next battleObjectAffineEnqueue_8128B4C(void) {
    SubMenu *object_address = G(SubMenu, R5);
    u32 saved_r4 = R4;
    battle_object_affine_enqueue(G(BattleObject, object_address));
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCellTextScriptOnChange_8128B98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

void chatbox_run_and_queue_next(u16 *archive, u32 scriptIdx);
/* generated wrapper: chatbox_runScript_803FD78 calls its typed function chatbox_run_and_queue_next directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD78(u32 archive, u32 scriptIdx) {
    chatbox_run_and_queue_next(G(u16, archive), scriptIdx);
}

enum {
    /* Script that asks CheckKeyItem first and stores the answer in the chatbox. */
    TEXT_SCRIPT_CHECK_KEY_ITEM = 0x2C,
    /* Cells in one row of the cell grid. */
    CELLS_PER_ROW = 2,
    /* Bytes per cell in the script table; the first one is the script index. */
    SCRIPT_ENTRY_SIZE = 2,
};

/* Run the text script for the battle object's current cell on the chatbox.
 * Does nothing while the object is inactive or when its cell state is unchanged. */
void run_cell_text_script(SubMenu *battle_object) {
    if (battle_object->EntryCount == 0) {
        return;
    }
    if (battle_object->YesNoCursor == battle_object->PaletteStep &&
        battle_object->CursorB == battle_object->CursorBPrev && battle_object->CursorA == battle_object->CursorAPrev) {
        return;
    }

    u32 cell_index = (battle_object->CursorB + battle_object->CursorA) * CELLS_PER_ROW + battle_object->YesNoCursor;
    u32 script_index = eTextScript201BF00[cell_index * SCRIPT_ENTRY_SIZE];

    if (script_index == TEXT_SCRIPT_CHECK_KEY_ITEM) {
        u32 key_item_result = call_CheckKeyItem(script_index);
        eToolkit.ChatboxPtr->TextParam1 = key_item_result;
    }

    call_chatbox_runScript_803FD78(A_unk_201C1B0, script_index);
}

/* battleObject_runCellTextScriptOnChange_8128B98(r5 = battle object, r10 = toolkit) -> r5 (unchanged) */
Next battleObject_runCellTextScriptOnChange_8128B98(void) {
    run_cell_text_script(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── checkTextScriptEnd_8128BF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_checkTextScriptEnd_8128BF0(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

/* Once the text script's current step byte reaches 0x40, mark the actor
 * (state byte = 8) and start a screen fade. Does nothing while the
 * actor's counter is zero. */
#define TEXT_SCRIPT_END_OP 0x40
#define TEXT_FADE_ARG0     0xC
#define TEXT_FADE_ARG1     0x10
#define TEXT_FADE_STATE    8

void check_text_script_end(BattleObject *actor) {
    if (actor->Unk_1e_Unk_1f == 0) {
        return;
    }

    /* Index into eTextScript201BF00 from the actor's position counters. */
    u32 row = actor->HP + actor->Timer;
    u32 index = ((row << 1) + actor->MoveSubState) << 1;
    u8 script_op = eTextScript201BF00[index];
    if (script_op != TEXT_SCRIPT_END_OP) {
        return;
    }

    actor->Type = TEXT_FADE_STATE;
    call_SetScreenFade_checkTextScriptEnd_8128BF0(TEXT_FADE_ARG0, TEXT_FADE_ARG1);
}

/* checkTextScriptEnd_8128BF0: inputs r5; r5 is left as the callee leaves it. */
Next checkTextScriptEnd_8128BF0(void) {
    check_text_script_end(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueHpUpdate_8128C20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);
/* generated wrapper: object_computeAndQueueOamEntry_811FA98 calls its typed function compute_and_queue_oam_entry directly (C values, no guest registers) */
static inline void call_object_computeAndQueueOamEntry_811FA98(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin,
                                                               u32 attr2Base, u32 numerator) {
    compute_and_queue_oam_entry(attr01, packed, layer, scale, origin, attr2Base, numerator);
}

/* Queue an HP-bar update for the battle object. The bar position is
 * ceil(hp / 2), computed as hp - hp / 2. The object is not changed. */

#define HP_BAR_ATTR01  0x00E10013u
#define HP_BAR_ATTR2   0x00020002u
#define HP_BAR_PALETTE 4u
#define HP_BAR_LAYER   0x0000C240u
#define HP_BAR_FLAGS   0x37u

void queue_hp_update(BattleObject *object) {
    /* 0x1E: the HP value the bar position is rounded from */
    u32 hp = object->Unk_1e_Unk_1f;
    u32 position = hp - (hp >> 1); /* ceil(hp / 2) */

    /* The HP field is passed as the second position argument. */
    call_object_computeAndQueueOamEntry_811FA98(HP_BAR_ATTR01, HP_BAR_ATTR2, position, object->HP, HP_BAR_PALETTE,
                                                HP_BAR_LAYER, HP_BAR_FLAGS);
}

/* battle_queueHpUpdate_8128C20(r5 = battle object) */
Next battle_queueHpUpdate_8128C20(void) {
    u32 caller_palette = R4;
    u32 caller_layer = R6;
    u32 caller_flags = R7;

    queue_hp_update(G(BattleObject, R5));

    /* register form: the generated call leaves the palette, layer and flags
     * argument registers set to the callee's values. The original restores
     * the entry values from the stack (pop {r4-r7,pc}), so they are written
     * back here. */
    R4 = caller_palette;
    R6 = caller_layer;
    R7 = caller_flags;
    RETURN_TO_CALLER();
}
