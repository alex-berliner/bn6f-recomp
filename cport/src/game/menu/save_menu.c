/*
 * menu/save_menu.c
 * The save menu.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── HandleSaveMenu8132B88 ── */
u32 open_save_menu(SubMenu *menuState);
void save_menu_update(SubMenu *state);
void exit_save_menu(void);

/* Byte offsets into the save menu's handler table, as held in the state byte. */
enum { SAVE_MENU_PHASE_OPEN = 0, SAVE_MENU_PHASE_UPDATE = 4, SAVE_MENU_PHASE_EXIT = 8 };

/* Save menu state dispatcher: runs the open, update or exit handler selected by
 * the menu's state byte. Returns the menu state value left by the open handler,
 * or the incoming one for the other phases. */
u32 dispatch_save_menu_phase(SubMenu *state, SubMenu *menu_state) {
    switch (state->JumpOffset01) {
    case SAVE_MENU_PHASE_OPEN:
        return open_save_menu(menu_state);
    case SAVE_MENU_PHASE_UPDATE:
        save_menu_update(state);
        break;
    case SAVE_MENU_PHASE_EXIT:
        exit_save_menu();
        break;
    default: /* past the handler table: not a valid menu state */
        break;
    }
    return (uintptr_t)menu_state;
}

/* HandleSaveMenu8132B88(r5 = menu state) -> r5 */
Next HandleSaveMenu8132B88(void) {
    R5 = dispatch_save_menu_phase(G(SubMenu, R5), G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── OpenSaveMenu8132BA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_OpenSaveMenu8132BA8(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_OpenSaveMenu8132BA8(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_OpenSaveMenu8132BA8(void) {
    zero_fill_bg_tile_id_blocks();
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_OpenSaveMenu8132BA8(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
void reset_entity_records(void);
u32 count_event_chips(s32 chip_type);
s32 count_valid_chip_slots(void);
void save_menu_config_textscript(void);
void saveMenu_render(void);
void fill_all_tilemaps(void);
void draw_save_menu_background(void);
void draw_save_menu_text(void);
void decompose_tile_block(SubMenu *tile_block_header);
u32 run_script_from_top(u32 archive, u32 script_index);

enum {
    MENU_OVERLAY_PALETTE_ENTRY = 0x10,
    MENU_DISPLAY_CONTROL = 0x1F40,
    SAVE_MENU_FIRST_STEP = 4,
    MENU_FADE_TYPE = 8,
    MENU_FADE_STEP = 0x10,
    FIRST_CHIP_CATEGORY = 0,
    SECOND_CHIP_CATEGORY = 1,
    THIRD_CHIP_CATEGORY = 2,
    SAVE_DIALOG_TEXT_SCRIPT = 0xA,
    SAVE_DIALOG_CHATBOX_FLAG = 0x40
};

/* Chip totals in the submenu state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u16 FirstCategoryChips;
    u16 SecondCategoryChips;
    u16 ThirdCategoryChips;
    u8 pad_12[2];
    u32 ValidChipCount;
} SaveMenuChipTotals;

/* OpenSaveMenu8132BA8 (08132BA8-08132C34): clears VRAM and palettes, sets up the
 * render registers and the save-menu header, runs the screen fade, counts chips,
 * builds the menu tiles and opens the save dialog.
 * Returns the menu state address it was given. */
u32 open_save_menu(SubMenu *menuState) {
    /* The signature other files call keeps the menu address a number. */
    SubMenu *menu = menuState;
    SaveMenuChipTotals *totals = (SaveMenuChipTotals *)menu;
    RenderInfo *renderInfo;

    /* Reset video memory and the overlay palette. */
    call_zeroFillVRAM_OpenSaveMenu8132BA8();
    call_ZeroFill_byte_3001960_OpenSaveMenu8132BA8();
    call_ZeroFillGFX30025c0_OpenSaveMenu8132BA8();
    call_toolkit_applyOverlayPalette_80015FC_OpenSaveMenu8132BA8(MENU_OVERLAY_PALETTE_ENTRY);

    /* Render setup: set the display control, then clear the background scrolls. */
    renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl = MENU_DISPLAY_CONTROL;
    renderInfo->BG1ScrollX = 0;
    renderInfo->BG1ScrollY = 0;
    renderInfo->BG1ScrollXAlt = 0;
    renderInfo->BGScrollY2 = 0;
    renderInfo->BG2ScrollX = 0;
    renderInfo->BG3ScrollY = 0;

    /* Menu state header. */
    menu->JumpOffset01 = SAVE_MENU_FIRST_STEP;
    menu->JumpOffset02 = 0;

    /* Fade the screen and reset the e-structure records. */
    set_screen_fade(MENU_FADE_TYPE, MENU_FADE_STEP, 0);
    reset_entity_records();

    /* Chip totals shown by the menu. */
    totals->FirstCategoryChips = count_event_chips(FIRST_CHIP_CATEGORY);
    totals->SecondCategoryChips = count_event_chips(SECOND_CHIP_CATEGORY);
    totals->ThirdCategoryChips = count_event_chips(THIRD_CHIP_CATEGORY);
    totals->ValidChipCount = count_valid_chip_slots();

    /* Build the menu text, tilemaps and tile blocks. */
    save_menu_config_textscript();
    saveMenu_render();
    fill_all_tilemaps();
    draw_save_menu_background();
    draw_save_menu_text();
    decompose_tile_block(menu);

    /* Open the save dialog in the chat box, then set the e-flags for the menu. */
    run_script_from_top(A_eTextScript201BF00, SAVE_DIALOG_TEXT_SCRIPT);
    call_chatbox_set_eFlags2009F38(SAVE_DIALOG_CHATBOX_FLAG);

    return (uintptr_t)menuState;
}

/* OpenSaveMenu8132BA8: r5 = menu state, kept on return; r6 is preserved across
 * the callees. r8-r12 are left by the callees, as in the original. */
Next OpenSaveMenu8132BA8(void) {
    u32 kept_r6 = R6;
    R5 = open_save_menu(G(SubMenu, R5));
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── SaveMenuUpdate8132C34 ── */
/* the handlers of JumpTable8132C48 (typed functions, called directly) */
void save_menu_open_update(SubMenu *menu_ptr);
void save_menu_update_SaveMenuUpdate8132C68(SubMenu *menu_state);
/* Selectors of JumpTable8132C48 (a byte offset; the ROM words, in order: 0x08132c51, 0x08132c69). */
enum {
    RUN_SAVE_MENU_OPEN_UPDATE8132C50 = 0,
    RUN_SAVE_MENU_UPDATE8132C68 = 4,
};

/* Runs the save-menu handler for the current state. The state byte at +2
 * indexes the handler table, which is read directly from the table base. */
void save_menu_update(SubMenu *state) {
    u32 state_index = state->JumpOffset02;
    switch (state_index) {
    case RUN_SAVE_MENU_OPEN_UPDATE8132C50:
        save_menu_open_update(state);
        break;
    case RUN_SAVE_MENU_UPDATE8132C68:
        save_menu_update_SaveMenuUpdate8132C68(state);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf6d3b500) */
        break;
    }
}

/* SaveMenuUpdate8132C34: r5 = save-menu state; returns with r5 as the handler left it. */
Next SaveMenuUpdate8132C34(void) {
    save_menu_update(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── SaveMenuOpenUpdate8132C50 ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_screen_fade_active_SaveMenuOpenUpdate8132C50(void) {
    u32 result = screen_fade_active_flag();
    return !((u32)result == (u32)1);
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_clear_chatbox_flags(u32 eflags) {
    clear_eflags_bits(eflags);
}

void draw_save_menu_text(void);
/* generated wrapper: saveMenuTextGfx_8132F4C calls its typed function draw_save_menu_text directly (C values, no guest registers) */
static inline void call_save_menu_text_gfx(void) {
    draw_save_menu_text();
}

enum {
    SAVE_MENU_CHATBOX_EFLAG = 0x40, /* chatbox eFlag cleared during the fade */
    SAVE_MENU_STATE_FADING = 4      /* menu state byte while the screen fades */
};

/* While the screen is fading, clear the chatbox eFlag and mark the save menu
 * as fading.  Always refresh the save-menu text graphics at the end. */
void save_menu_open_update(SubMenu *menu_ptr) {
    if (call_screen_fade_active_SaveMenuOpenUpdate8132C50()) {
        call_clear_chatbox_flags(SAVE_MENU_CHATBOX_EFLAG);
        menu_ptr->JumpOffset02 = SAVE_MENU_STATE_FADING;
    }
    call_save_menu_text_gfx();
}

/* SaveMenuOpenUpdate8132C50(r5 = menu object ptr) → all regs/flags from saveMenuTextGfx */
Next SaveMenuOpenUpdate8132C50(void) {
    save_menu_open_update(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── SaveMenuUpdate8132C68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_SaveMenuUpdate8132C68(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_SaveMenuUpdate8132C68(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

void draw_save_menu_text(void);
/* generated wrapper: saveMenuTextGfx_8132F4C calls its typed function draw_save_menu_text directly (C values, no guest registers) */
static inline void call_saveMenuTextGfx_8132F4C_SaveMenuUpdate8132C68(void) {
    draw_save_menu_text();
}

enum {
    /* chatbox event flags tested by the gate */
    SAVE_GATE_CHATBOX_DONE_FLAG = 0x08,
    SAVE_GATE_CHATBOX_TEXT_FLAG = 0x20,
    SAVE_GATE_CHATBOX_CONFIRM_FLAGS = 0x110,
    /* chatbox event flag set once the fade has been started */
    SAVE_FADE_STARTED_CHATBOX_FLAG = 0x40,
    /* save menu state that follows the start of the fade */
    SAVE_MENU_STATE_FADE_OUT = 8,
    /* screen fade used when leaving this state */
    SAVE_MENU_FADE_ID = 0x0C,
    SAVE_MENU_FADE_TIMER = 0x0C
};

/* Chatbox gate: true when the save menu may move on to its fade.
 * The done flag passes on its own; otherwise the text flag and one of the
 * confirm flags must be set. Stops at the first decisive check. */
static bool save_panel_requested(void) {
    if (!call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(SAVE_GATE_CHATBOX_DONE_FLAG)) {
        return true;
    }
    if (call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(SAVE_GATE_CHATBOX_TEXT_FLAG)) {
        return false;
    }
    return !call_chatbox_mask_eFlags2009F38_SaveMenuUpdate8132C68(SAVE_GATE_CHATBOX_CONFIRM_FLAGS);
}

/* Save menu state update: when the chatbox gate passes, switches to the fade-out
 * state, starts the screen fade and flags it in the chatbox, then always
 * refreshes the save menu text graphics. */
void save_menu_update_SaveMenuUpdate8132C68(SubMenu *menu_state) {
    if (save_panel_requested()) {
        menu_state->JumpOffset01 = SAVE_MENU_STATE_FADE_OUT;
        call_SetScreenFade_SaveMenuUpdate8132C68(SAVE_MENU_FADE_ID, SAVE_MENU_FADE_TIMER);
        call_chatbox_set_eFlags2009F38_SaveMenuUpdate8132C68(SAVE_FADE_STARTED_CHATBOX_FLAG);
    }
    call_saveMenuTextGfx_8132F4C_SaveMenuUpdate8132C68();
}

/* SaveMenuUpdate8132C68(r5 = menu state) */
Next SaveMenuUpdate8132C68(void) {
    save_menu_update_SaveMenuUpdate8132C68(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── ExitSaveMenu8132CA0 ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_screen_fade_active_ExitSaveMenu8132CA0(void) {
    u32 result = screen_fade_active_flag();
    return !((u32)result == (u32)1);
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eflags(void) {
    chatbox_or_eFlags2009F38(0x40);
}

u32 pet_menuExitToMap(void);
/* generated wrapper: pet_menuExitToMap_811F708 calls its typed function pet_menuExitToMap directly (C values, no guest registers) */
static inline void call_pet_menu_exit_to_map(void) {
    pet_menuExitToMap();
}

void draw_save_menu_text(void);
/* generated wrapper: saveMenuTextGfx_8132F4C calls its typed function draw_save_menu_text directly (C values, no guest registers) */
static inline void call_save_menu_text_gfx_ExitSaveMenu8132CA0(void) {
    draw_save_menu_text();
}

/* Exit the save menu: when a screen fade is in progress, reset chatbox e-flags and
 * transition the PET menu back to the map; then refresh save-menu text graphics.
 * All output registers and flags come from the final saveMenuTextGfx call. */
void exit_save_menu(void) {
    if (call_screen_fade_active_ExitSaveMenu8132CA0()) {
        call_chatbox_set_eflags();
        call_pet_menu_exit_to_map();
    }
    call_save_menu_text_gfx_ExitSaveMenu8132CA0();
}

/* ExitSaveMenu8132CA0: outputs r0-r3, r10-r12, lr, nz, c, v from saveMenuTextGfx_8132F4C */
Next ExitSaveMenu8132CA0(void) {
    exit_save_menu();
    RETURN_TO_CALLER();
}

/* ── saveMenu_config_textscript_8132CB8 ── */
/* saveMenu_config_textscript_8132CB8: rebuilds the save menu's init-ref list,
 * decompresses the background data, loads the network text script and draws
 * the text-script background tiles.
 *
 * The original saves r4-r7 on entry and restores them on exit, so the listed
 * outputs are just the incoming values. */

KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7);
CopyListResult process_copy_list(const CopyListEntry *entry);

enum {
    /* off_8132D58 holds two records of four words each:
     * { lookup key, lookup table index, extra word, extra word } */
    SOURCE_RECORD_COUNT = 2,
    SOURCE_WORDS_PER_RECORD = 4,
    FIRST_COPIED_WORD = 2,

    /* visible background area, in tiles */
    TEXT_TILES_WIDTH = 30,
    TEXT_TILES_HEIGHT = 20,
    TEXT_TILE_BLOCK = 1
};

void decompress_navi_graphic(u32 *bank_table, u8 *dest_buf, u32 *out_buf);
/* generated wrapper: battle_loadTileGridByNavi_8123300 calls its typed function decompress_navi_graphic directly (C values, no guest registers) */
static inline void call_load_network_text_script(u32 ptr_table, u8 *script_area, u32 *decomp_buffer) {
    decompress_navi_graphic(G(u32, ptr_table), script_area, decomp_buffer);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_background_tiles_saveMenu_config_textscript_8132CB8(u32 j, u32 i, u32 tile_block,
                                                                                 u32 tile_ids, u32 j_size, u32 i_size) {
    copy_background_tile_block(j, i, tile_block, G(u16, tile_ids), j_size, i_size);
}

/* Build the init-ref list: for each source record, store the pointer found by
 * the keyed table lookup followed by the record's two extra words verbatim,
 * then a zero terminator. */
static void build_init_ref_list(void) {
    u32 out = 0;

    for (u32 record = 0; record < SOURCE_RECORD_COUNT; record++) {
        u32 src = record * SOURCE_WORDS_PER_RECORD;
        u32 key = off_8132D58[src];
        u32 tableIndex = off_8132D58[src + 1];

        /* the lookup only hands its last four arguments back, and they are not used here */
        KeyLookup lookup = find_key_entry(key, tableIndex, 0, 0, 0, 0);
        eDecompInitRefsBuffer[out++] = lookup.value;

        for (u32 word = FIRST_COPIED_WORD; word < SOURCE_WORDS_PER_RECORD; word++) {
            eDecompInitRefsBuffer[out++] = off_8132D58[src + word];
        }
    }

    eDecompInitRefsBuffer[out] = 0;
}

/* Set up everything the save menu needs before it opens. */
void save_menu_config_textscript(void) {
    build_init_ref_list();

    /* Decompressing the assembled list supplies part of the background
     * (omitting it leaves the background partially drawn).
     * The loader's last two arguments only feed its leftover results,
     * which are not used here. */
    process_copy_list((const CopyListEntry *)eDecompInitRefsBuffer);

    /* Second compressed blob for the background
     * (omitting it leaves the background black). */
    process_copy_list((const CopyListEntry *)off_8132D80);

    /* Decompress the network text script (omitting it crashes the save menu). */
    call_load_network_text_script(A_TextScriptNetworkPtrs8132D18, eTextScript201BF00, (u32 *)eDecompBuffer2013A00);

    /* Copy the grid of text-script background tiles. */
    call_copy_background_tiles_saveMenu_config_textscript_8132CB8(0, 0, TEXT_TILE_BLOCK, A_eTextScript201BA00,
                                                                  TEXT_TILES_WIDTH, TEXT_TILES_HEIGHT);
}

Next saveMenu_config_textscript_8132CB8(void) {
    /* The original's push/pop of r4-r7: outputs are the incoming values. */
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;
    save_menu_config_textscript();
    R4 = r4_in;
    R5 = r5_in;
    R6 = r6_in;
    R7 = r7_in;
    RETURN_TO_CALLER();
}

/* ── saveMenu_8132D9C ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
void store_table_halfword_sub_8132FB8(u32 index, SubMenu *base);
void store_table_entry_into_unk200a220(SubMenu *table_base, u32 offset);
u32 protected_zenny_or_zero(void);

enum {
    /* entries of the save-menu text script */
    TEXT_HEADER_FIRST = 0,
    TEXT_HEADER_SECOND = 1,
    TEXT_HEADER_THIRD = 2,
    TEXT_HEADER_FOURTH = 3,
    TEXT_FOOTER_LAST = 5,
    TEXT_FILENAME = 6,
    TEXT_ROW_VALUE = 7,
    TEXT_INFO = 8,

    /* text widths in tiles */
    HEADER_WIDTH_saveMenu_8132D9C = 8,
    ROW_VALUE_WIDTH = 3,
    INFO_WIDTH = 7,
    FILENAME_WIDTH = 7,
    FOOTER_LAST_WIDTH = 5,

    /* byte offsets of the values in the submenu data */
    FIRST_ROW_VALUE_OFFSET = 0x0C,
    SECOND_ROW_VALUE_OFFSET = 0x0E,
    THIRD_ROW_VALUE_OFFSET = 0x10,
    INFO_VALUE_OFFSET = 0x14,

    /* VRAM destinations of the rendered text */
    HEADER_FIRST_VRAM = 0x6004000,
    HEADER_SECOND_VRAM = 0x6004200,
    HEADER_THIRD_VRAM = 0x6004400,
    HEADER_FOURTH_VRAM = 0x6004600,
    FIRST_ROW_VRAM = 0x6004A00,
    SECOND_ROW_VRAM = 0x6004C00,
    THIRD_ROW_VRAM = 0x6004E00,
    INFO_VRAM = 0x6005000,
    FILENAME_VRAM = 0x6005200,
    FOOTER_LAST_VRAM = 0x6005400
};

/* Render all text elements of the save-game menu into VRAM 0x6004000-0x6005400. */
void saveMenu_render(void) {
    u16 *script = (u16 *)eTextScript201BF00;
    u32 font = A_dword_86B7AE0;
    SubMenu *submenu = eToolkit.SubmenuPtr;

    /* tile-name headers */
    render_text_entry(script, TEXT_HEADER_FIRST, A_byte_2017A00, HEADER_FIRST_VRAM, HEADER_WIDTH_saveMenu_8132D9C, 1,
                      font, 0);
    render_text_entry(script, TEXT_HEADER_SECOND, A_unk_2017E00, HEADER_SECOND_VRAM, HEADER_WIDTH_saveMenu_8132D9C, 1,
                      font, 0);
    render_text_entry(script, TEXT_HEADER_THIRD, A_unk_2018200, HEADER_THIRD_VRAM, HEADER_WIDTH_saveMenu_8132D9C, 1,
                      font, 0);
    render_text_entry(script, TEXT_HEADER_FOURTH, A_unk_2018600, HEADER_FOURTH_VRAM, HEADER_WIDTH_saveMenu_8132D9C, 1,
                      font, 0);

    /* three save-file rows, each preceded by publishing its value for the text */
    store_table_halfword_sub_8132FB8(FIRST_ROW_VALUE_OFFSET, submenu);
    render_text_entry(script, TEXT_ROW_VALUE, A_unk_2018E00, FIRST_ROW_VRAM, ROW_VALUE_WIDTH, 1, font, 0);

    store_table_halfword_sub_8132FB8(SECOND_ROW_VALUE_OFFSET, submenu);
    render_text_entry(script, TEXT_ROW_VALUE, A_unk_2019200, SECOND_ROW_VRAM, ROW_VALUE_WIDTH, 1, font, 0);

    store_table_halfword_sub_8132FB8(THIRD_ROW_VALUE_OFFSET, submenu);
    render_text_entry(script, TEXT_ROW_VALUE, A_unk_2019600, THIRD_ROW_VRAM, ROW_VALUE_WIDTH, 1, font, 0);

    /* info line */
    store_table_entry_into_unk200a220(submenu, INFO_VALUE_OFFSET);
    render_text_entry(script, TEXT_INFO, A_byte_2019A00, INFO_VRAM, INFO_WIDTH, 1, font, 0);

    /* publish the zenny amount for the footer text; the original sets no arguments for this query */
    u32 zenny = protected_zenny_or_zero();
    eToolkit.Unk200a220_Ptr->Unk_08 = zenny;

    /* footer lines */
    render_text_entry(script, TEXT_FILENAME, A_savemenuFilenameBuffer, FILENAME_VRAM, FILENAME_WIDTH, 1, font, 0);
    render_text_entry(script, TEXT_FOOTER_LAST, A_unk_201A200, FOOTER_LAST_VRAM, FOOTER_LAST_WIDTH, 1, font, 0);
}

/* saveMenu_8132D9C: renders the entire save menu. */
Next saveMenu_8132D9C(void) {
    saveMenu_render();
    RETURN_TO_CALLER();
}

/* ── saveMenu_8132EF4 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_copy_background_tiles_saveMenu_8132EF4(u32 j, u32 i, u32 tile_block_32x32, const u16 *tile_ids,
                                                               u32 j_size, u32 i_size) {
    copy_background_tile_block(j, i, tile_block_32x32, (u16 *)tile_ids, j_size, i_size);
}

/* Layout of the save menu's background, in tiles. */
enum {
    SAVE_MENU_TILE_BLOCK = 2,

    HEADER_COLUMN = 6,
    HEADER_ROW = 3,
    HEADER_WIDTH = 8,
    HEADER_HEIGHT = 8,

    WINDOW_COLUMN = 18,
    WINDOW_FIRST_ROW = 3,
    WINDOW_SECOND_ROW = 7,
    WINDOW_THIRD_ROW = 9,
    WINDOW_WIDTH = 7,
    WINDOW_HEIGHT = 2
};

/* Draw the save menu's background: the header text tilemap and three window
 * pieces, blitted into tile block 2 of the background at fixed positions. */
void draw_save_menu_background(void) {
    call_copy_background_tiles_saveMenu_8132EF4(HEADER_COLUMN, HEADER_ROW, SAVE_MENU_TILE_BLOCK,
                                                (const u16 *)unk_201C400, HEADER_WIDTH, HEADER_HEIGHT);
    call_copy_background_tiles_saveMenu_8132EF4(WINDOW_COLUMN, WINDOW_FIRST_ROW, SAVE_MENU_TILE_BLOCK,
                                                (const u16 *)A_unk_201C480, WINDOW_WIDTH, WINDOW_HEIGHT);
    call_copy_background_tiles_saveMenu_8132EF4(WINDOW_COLUMN, WINDOW_SECOND_ROW, SAVE_MENU_TILE_BLOCK,
                                                (const u16 *)A_unk_201C4A0, WINDOW_WIDTH, WINDOW_HEIGHT);
    call_copy_background_tiles_saveMenu_8132EF4(WINDOW_COLUMN, WINDOW_THIRD_ROW, SAVE_MENU_TILE_BLOCK,
                                                (const u16 *)A_unk_201C4C0, WINDOW_WIDTH, WINDOW_HEIGHT);
}

/* saveMenu_8132EF4()
 * r4-r7 are preserved; r2/r3 are whatever CopyBackgroundTiles last leaves there. */
Next saveMenu_8132EF4(void) {
    draw_save_menu_background();
    RETURN_TO_CALLER();
}

/* ── saveMenuTextGfx_8132F4C ── */
void refresh_bcd_counters(void);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    SAVE_MENU_TEXT_ENTRY = 4,             /* entry of the text script that the save menu shows */
    SAVE_MENU_TEXT_VRAM_DEST = 0x6004800, /* BG VRAM tiles that receive the text */
    SAVE_MENU_TEXT_WIDTH = 7,
    SAVE_MENU_TEXT_LINES = 1
};

/* Draw the save menu's text: refresh the BCD counters, then render the text script
 * at eTextScript201BF00 through the buffer at unk_2018A00 into BG VRAM. */
void draw_save_menu_text(void) {
    refresh_bcd_counters();
    render_text_entry((u16 *)eTextScript201BF00, SAVE_MENU_TEXT_ENTRY, A_unk_2018A00, /* graphics work buffer */
                      SAVE_MENU_TEXT_VRAM_DEST, SAVE_MENU_TEXT_WIDTH, SAVE_MENU_TEXT_LINES,
                      A_dword_86B7AE0, /* glyph tiles */
                      0);              /* palette offset */
}

/* saveMenuTextGfx_8132F4C() */
Next saveMenuTextGfx_8132F4C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_save_menu_text();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8132F78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in);
/* generated wrapper: memory_bcd_8000D84 calls its typed function playtime_to_bcd directly (C values, no guest registers) */
static inline u32 call_memory_bcd_8000D84(u32 frames) {
    return playtime_to_bcd(frames, 0, 0).packed;
}

enum {
    BCD_DIGIT_BITS = 4,
    BCD_DIGIT_MASK = 0xF,
    DECIMAL_BASE = 10,
};

/* Two-digit decimal from one BCD byte: high nibble = tens, low nibble = ones. */
static u32 bcd_byte_to_decimal(u32 bcd_byte) {
    u32 tens = (bcd_byte >> BCD_DIGIT_BITS) & BCD_DIGIT_MASK;
    u32 ones = bcd_byte & BCD_DIGIT_MASK;
    return tens * DECIMAL_BASE + ones;
}

/* Converts the play time (frame count) to packed BCD HH:MM:SS.cc and stores
 * the minutes and hours as plain numbers for the play-time display. */
void refresh_bcd_counters(void) {
    S2001c04 *state = eToolkit.S2001c04_Ptr;
    S200A220 *counters = eToolkit.Unk200a220_Ptr;

    u32 play_time = call_memory_bcd_8000D84(state->GameTimeFrames);

    counters->Unk_0c = bcd_byte_to_decimal(play_time >> 16); /* minutes */
    counters->Unk_08 = bcd_byte_to_decimal(play_time >> 24); /* hours */
}

/* sub_8132F78(r10 = toolkit) -> no results, no flags */
Next sub_8132F78(void) {
    refresh_bcd_counters();
    RETURN_TO_CALLER();
}

/* ── setUnk200a220Word8FromHalfword_8132FB8 ── */
/* Copies the halfword at a byte offset into the submenu data, zero-extended,
 * to the word Unk_08 of the block that the toolkit's Unk200a220 pointer refers to. */
void store_table_halfword_sub_8132FB8(u32 index, SubMenu *base) {
    S200A220 *block = eToolkit.Unk200a220_Ptr;
    const u8 *submenu_bytes = (const u8 *)base;
    block->Unk_08 = *(const u16 *)&submenu_bytes[index];
}

/* setUnk200a220Word8FromHalfword_8132FB8(r0 = index, r1 = table base, r10 = toolkit) -> nothing.
 * r0 and r2 are clobbers, so the loaded value is not returned in r0. */
Next setUnk200a220Word8FromHalfword_8132FB8(void) {
    store_table_halfword_sub_8132FB8(R0, G(SubMenu, R1));
    RETURN_TO_CALLER();
}

/* ── storeTableEntryIntoUnk200a220Field8_8132FC4 ── */
/* Copy one word of the caller's table (at a byte offset) into the field at +8 of
 * the Unk200a220 work block that the toolkit points to. */
void store_table_entry_into_unk200a220(SubMenu *table_base, u32 offset) {
    S200A220 *work = eToolkit.Unk200a220_Ptr;
    const u8 *table_bytes = (const u8 *)table_base;

    work->Unk_08 = *(const u32 *)&table_bytes[offset];
}

/* storeTableEntryIntoUnk200a220Field8_8132FC4(r0 = offset, r1 = table base, r10 = toolkit) */
Next storeTableEntryIntoUnk200a220Field8_8132FC4(void) {
    store_table_entry_into_unk200a220(G(SubMenu, R1), R0);
    RETURN_TO_CALLER();
}

/* ── decomposeTileBlock_8132FD0 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    FIRST_NUMBER = 0,
    SECOND_NUMBER = 1,
    THIRD_NUMBER = 2,
    NUMBER_COUNT = 3, /* numbers shown in the strip */
    DECIMAL_BASE_decomposeTileBlock_8132FD0 = 10,
    FIXED_COLUMNS = 5, /* 1 leading tile and two 2-tile separators per row */

    /* First tile ID of each number's run; only the low 16 bits are stored */
    FIRST_NUMBER_TILE = 0x30B250,
    SECOND_NUMBER_TILE = 0x30B260,
    THIRD_NUMBER_TILE = 0x30B270,

    STRIP_END_COLUMN = 0x19, /* the strip is right-aligned to this column */
    STRIP_START_ROW = 5,
    STRIP_TILE_BLOCK_decomposeTileBlock_8132FD0 = 2,
    STRIP_HEIGHT_decomposeTileBlock_8132FD0 = 2
};

/* The submenu's three displayed numbers, layout as this function uses it */
typedef struct {
    u8 pad_00[0xC];
    u16 numbers[NUMBER_COUNT];
} SubMenuNumbersRecord;

/* Build the two-row tile-ID list for a strip of three numbers in eDecompBuffer2013A00,
 * then blit it via CopyBackgroundTiles. Each number takes one column per decimal digit. */
void decompose_tile_block(SubMenu *tile_block_header) {
    /* Count the decimal digits of each number. */
    const SubMenuNumbersRecord *record = (const SubMenuNumbersRecord *)tile_block_header;
    u32 digit_counts[NUMBER_COUNT];
    u32 width = FIXED_COLUMNS;

    for (int number = 0; number < NUMBER_COUNT; number++) {
        u32 value = record->numbers[number];
        u32 digits = 0;
        do {
            digits++;
            value = bios_divide(value, DECIMAL_BASE_decomposeTileBlock_8132FD0).quotient;
        } while (value != 0);
        digit_counts[number] = digits;
        width += digits;
    }

    /* Fill the buffer: the top row starts at 0, the bottom row follows it. */
    u32 top = 0;
    u32 bottom = width;

    /* Leading tile of each row */
    eDecompBuffer2013A00[top++] = word_201C4E0.unk_00;
    eDecompBuffer2013A00[bottom++] = word_201C4E0.unk_02;

    /* First number: a top and a bottom tile per digit */
    u32 tile = FIRST_NUMBER_TILE;
    for (u32 i = digit_counts[FIRST_NUMBER]; i != 0; i--) {
        eDecompBuffer2013A00[top++] = tile++;
        eDecompBuffer2013A00[bottom++] = tile++;
    }
    /* Separator after the first number */
    eDecompBuffer2013A00[top++] = unk_201C4F0.unk_00;
    eDecompBuffer2013A00[bottom++] = unk_201C4F0.unk_04;
    eDecompBuffer2013A00[top++] = unk_201C4F0.unk_02;
    eDecompBuffer2013A00[bottom++] = unk_201C4F0.unk_06;

    /* Second number */
    tile = SECOND_NUMBER_TILE;
    for (u32 i = digit_counts[SECOND_NUMBER]; i != 0; i--) {
        eDecompBuffer2013A00[top++] = tile++;
        eDecompBuffer2013A00[bottom++] = tile++;
    }
    /* Separator after the second number */
    eDecompBuffer2013A00[top++] = BandedTilemapBufferA.unk_00;
    eDecompBuffer2013A00[bottom++] = BandedTilemapBufferA.unk_04;
    eDecompBuffer2013A00[top++] = BandedTilemapBufferA.unk_02;
    eDecompBuffer2013A00[bottom++] = BandedTilemapBufferA.unk_06;

    /* Third number (no separator) */
    tile = THIRD_NUMBER_TILE;
    for (u32 i = digit_counts[THIRD_NUMBER]; i != 0; i--) {
        eDecompBuffer2013A00[top++] = tile++;
        eDecompBuffer2013A00[bottom++] = tile++;
    }

    /* Blit the assembled two-row strip into background tile block 2. */
    u32 row_width = bottom >> 1; /* both rows together hold twice the row width */
    u32 start_column = STRIP_END_COLUMN - row_width;
    copy_background_tile_block(start_column, STRIP_START_ROW, STRIP_TILE_BLOCK_decomposeTileBlock_8132FD0,
                               eDecompBuffer2013A00, row_width, STRIP_HEIGHT_decomposeTileBlock_8132FD0);
}

/* decomposeTileBlock_8132FD0(r5 = tile_block_header) -> preserves r4-r7 */
Next decomposeTileBlock_8132FD0(void) {
    u32 save_r4 = R4, save_r5 = R5, save_r6 = R6, save_r7 = R7;
    decompose_tile_block(G(SubMenu, R5));
    R4 = save_r4;
    R5 = save_r5;
    R6 = save_r6;
    R7 = save_r7;
    RETURN_TO_CALLER();
}

/* ── gfx_fillAllBandedTilemaps_81330AC ── */
void fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94(u32 dest, u16 *tilemap, u32 width, u32 rows,
                                                                  u32 first_tile);

enum {
    TILEMAP_FILL_COUNT = 7 /* descriptors listed in off_81330CC */
};

/* Refill every background tilemap listed in the off_81330CC descriptor table.
 * Each descriptor holds the destination buffer (unk_00), the first tile value
 * (unk_04), the width (unk_08) and the row count (unk_09) of one fill. */
void fill_all_tilemaps(void) {
    for (u32 i = 0; i < TILEMAP_FILL_COUNT; i++) {
        Rec_fill_all_tilemaps_desc *desc = off_81330CC[i];
        fill_tilemap_banded_gfx_fillTilemapConsecutiveBanded_8120C94((uintptr_t)desc->unk_00, desc->unk_00,
                                                                     desc->unk_08, desc->unk_09, desc->unk_04);
    }
}

/* gfx_fillAllBandedTilemaps_81330AC() */
Next gfx_fillAllBandedTilemaps_81330AC(void) {
    fill_all_tilemaps();
    RETURN_TO_CALLER();
}
