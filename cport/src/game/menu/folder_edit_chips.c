/*
 * menu/folder_edit_chips.c
 * The folder edit screen: draws both lists and moves chips between folder and pack.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_drawFolderEditScreenGfx_8134310 ── */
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
static inline void call_CopyBackgroundTiles_battleObject_drawFolderEditScreenGfx_8134310(u32 start_col, u32 start_row,
                                                                                         u32 block_index,
                                                                                         u32 tile_ids_addr, u32 width,
                                                                                         u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

void load_folder_chip_gfx(u32 first_entry, ChipFolderEntry *entry_array, FolderChipSlot *dest, u32 template_src,
                          u32 gfx_slots, s32 count);
/* generated wrapper: battle_loadFolderChipGfx_8120390 calls its typed function load_folder_chip_gfx directly (C values, no guest registers) */
static inline void call_battle_loadFolderChipGfx_8120390(u32 first_entry, u32 entry_array, u32 dest, u32 template_src,
                                                         u32 gfx_slots, u32 r5) {
    load_folder_chip_gfx(first_entry, G(ChipFolderEntry, entry_array), G(FolderChipSlot, dest), template_src, gfx_slots,
                         (s32)r5);
}

void build_chip_slot_list(u32 entry_index, ChipFolderEntry *entry_base, ChipTilePair *out_list, u32 slot_base,
                          u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_battle_buildChipFolderOamPack_81203E4(u32 entry_index, u32 entry_base, u32 out_list,
                                                              u32 slot_base, u32 count) {
    build_chip_slot_list(entry_index, G(ChipFolderEntry, entry_base), G(ChipTilePair, out_list), slot_base, count);
}

void load_chip_icon_slots(u32 list_pos, const ChipIconListEntry *list, Rec_load_chip_icon_slots_entry *table, s32 count,
                          u32 tile_base);
/* generated wrapper: battle_loadChipIconSlots_8120458 calls its typed function load_chip_icon_slots directly (C values, no guest registers) */
static inline void call_battle_loadChipIconSlots_8120458(u32 list_pos, u32 list, u32 table, u32 tile_base, u32 r5) {
    load_chip_icon_slots(list_pos, G(ChipIconListEntry, list), G(Rec_load_chip_icon_slots_entry, table), (s32)r5,
                         tile_base);
}

void fill_chip_pack_entries(u32 first_index, ChipFolderEntry *records, u32 *entries, u32 pack_arg, s32 count);
/* generated wrapper: battle_fillChipPackEntries_81204C4 calls its typed function fill_chip_pack_entries directly (C values, no guest registers) */
static inline void call_battle_fillChipPackEntries_81204C4(u32 first_index, u32 records, u32 *entries, u32 pack_arg,
                                                           u32 r5) {
    fill_chip_pack_entries(first_index, G(ChipFolderEntry, records), entries, pack_arg, (s32)r5);
}

void decode_panels(u32 first, ChipFolderEntry *table_base, u32 *dst, u32 src_base, u32 count);
/* generated wrapper: battle_decodePanelTiles_8120618 calls its typed function decode_panels directly (C values, no guest registers) */
static inline void call_sub_8120618(u32 first, u32 table_base, u32 *dst, u32 src_base, u32 count) {
    decode_panels(first, G(ChipFolderEntry, table_base), dst, src_base, count);
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

enum {
    LIST_ROWS = 7,     /* chip rows shown at once */
    PANEL_TOP = 4,     /* tile row where the list starts */
    PANEL_HEIGHT = 14, /* two tiles per chip row */
    PANEL_TILE_BLOCK = 2,

    /* tile columns of the list's parts before scrolling, and their widths */
    NAME_COLUMN = 0x21,
    NAME_WIDTH = 8,
    CHIP_GFX_COLUMN = 0x1F,
    CHIP_GFX_WIDTH = 2,
    CHIP_ICON_COLUMN = 0x29,
    CHIP_ICON_WIDTH = 2,
    ICON_SLOT_COLUMN = 0x2B,
    ICON_SLOT_WIDTH = 1,
    CHIP_PACK_COLUMN = 0x2C,
    CHIP_PACK_WIDTH = 2,
    PANEL_COLUMN = 0x2E,
    PANEL_WIDTH_battleObject_drawFolderEditScreenGfx_8134310 = 2,

    LIST_LEFT_COLUMN = CHIP_GFX_COLUMN,
    LIST_RIGHT_COLUMN = PANEL_COLUMN + PANEL_WIDTH_battleObject_drawFolderEditScreenGfx_8134310,

    /* palettes, first tiles and VRAM destinations of the list graphics */
    NAME_PALETTE = 0xB,
    CHIP_GFX_VRAM = 0x6007600,
    CHIP_ICON_PALETTE = 0xA,
    CHIP_ICON_FIRST_TILE = 0x35C,
    ICON_SLOT_PALETTE = 0xB,
    ICON_SLOT_FIRST_TILE = 0x216,
    CHIP_PACK_PALETTE = 9,
    CHIP_PACK_FIRST_TILE = 0x34F,
    PANEL_PALETTE = 0xB,
    PANEL_FIRST_TILE = 0x200
};

/* Copy one column group of the chip list to the background, shifted left by the scroll. */
static void copy_list_column(SubMenu *object, u32 base_x, u32 tile_ids, u32 width) {
    u32 x = base_x - object->ScrollX;

    call_CopyBackgroundTiles_battleObject_drawFolderEditScreenGfx_8134310(x, PANEL_TOP, PANEL_TILE_BLOCK, tile_ids,
                                                                          width, PANEL_HEIGHT);
}

/* Fill a vertical strip of the list area with tile 0. */
static void clear_list_strip(s32 x, s32 width) {
    call_call_sub_3005EBA(x, PANEL_TOP, PANEL_TILE_BLOCK, 0, width, PANEL_HEIGHT);
}

/* Clear the columns that the list has scrolled away from. */
static void clear_scrolled_columns(SubMenu *object) {
    s32 scroll = object->ScrollX;
    s32 delta = scroll - object->ScrollXPrev;

    if (delta >= 0) {
        /* clear to the right of the list */
        s32 x = LIST_RIGHT_COLUMN - scroll;
        if (x >= 0) {
            clear_list_strip(x, delta);
        }
    } else {
        /* clear to the left of the list, clipped at column 0 */
        s32 width = -delta;
        s32 x = LIST_LEFT_COLUMN - scroll - width;
        if (x < 0) {
            width += x;
            if (width < 0) {
                return;
            }
            x = 0;
        }
        clear_list_strip(x, width);
    }
}

/* Build and draw every column of the folder edit screen's chip list. */
void draw_folder_edit_screen(SubMenu *object) {
    /* chip names */
    call_battle_drawChipSelectFighterNames_81200EC(object->ListTop, A_unk_202A3E0, A_eTileIds20345FC, NAME_PALETTE,
                                                   LIST_ROWS);
    copy_list_column(object, NAME_COLUMN, A_eTileIds20345FC, NAME_WIDTH);

    /* chip graphics */
    call_battle_loadFolderChipGfx_8120390(object->ListTop, A_unk_202A3E0, A_eTileIds20346DC, A_byte_81331B4,
                                          CHIP_GFX_VRAM, LIST_ROWS);
    copy_list_column(object, CHIP_GFX_COLUMN, A_eTileIds20346DC, CHIP_GFX_WIDTH);

    call_battle_buildChipFolderOamPack_81203E4(object->ListTop, A_unk_202A3E0, A_eTileIds2034714,
                                               (CHIP_ICON_PALETTE << 12) | CHIP_ICON_FIRST_TILE, LIST_ROWS);
    copy_list_column(object, CHIP_ICON_COLUMN, A_eTileIds2034714, CHIP_ICON_WIDTH);

    call_battle_loadChipIconSlots_8120458(object->ListTop, A_unk_202A3E0, A_eTileIds203474C,
                                          (ICON_SLOT_PALETTE << 12) | ICON_SLOT_FIRST_TILE, LIST_ROWS);
    copy_list_column(object, ICON_SLOT_COLUMN, A_eTileIds203474C, ICON_SLOT_WIDTH);

    call_battle_fillChipPackEntries_81204C4(object->ListTop, A_unk_202A3E0, eTileIds2034768,
                                            (CHIP_PACK_PALETTE << 12) | CHIP_PACK_FIRST_TILE, LIST_ROWS);
    copy_list_column(object, CHIP_PACK_COLUMN, A_eTileIds2034768, CHIP_PACK_WIDTH);

    call_sub_8120618(object->ListTop, A_unk_202A3E0, eTileIds20347A0, (PANEL_PALETTE << 12) | PANEL_FIRST_TILE,
                     LIST_ROWS);
    copy_list_column(object, PANEL_COLUMN, A_eTileIds20347A0, PANEL_WIDTH_battleObject_drawFolderEditScreenGfx_8134310);

    clear_scrolled_columns(object);
}

/* battleObject_drawFolderEditScreenGfx_8134310(r5 = object); r4 and r5 are preserved */
Next battleObject_drawFolderEditScreenGfx_8134310(void) {
    SubMenu *object = G(SubMenu, R5);
    u32 saved_r4 = R4; /* the calls below load r4 and r5 with their own arguments */
    draw_folder_edit_screen(object);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── menu_drawSubmenuBox_8134490 ── */
u32 submenu_state_not_0x20(void);
void init_folder_name_display_buffer(u32 folderIndex, u16 *bufferBase, u32 paletteBank, u32 rowWidth, u32 rowStride);
void fill_text_rows_and_notify(u32 chatbox_index, u16 *base, u32 tile, s32 start, s32 count);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
u32 battleObject_drawIndicatorOrStatusIcon(u32 attr01, u32 objectPos, u32 attr2);

enum {
    TEXT_PALETTE_BANK = 0xB,

    TITLE_TEXT_INDEX = 7, /* text shown in the title strip while a submenu is open */
    TITLE_ROW_WIDTH = 1,
    TITLE_FILL_START = 1,
    TITLE_TILE_COUNT = 0xF,

    BOTTOM_TEXT_INDEX = 0xA, /* text shown in the bottom strip */
    BOTTOM_ROW_WIDTH = 0xC,
    BOTTOM_TILE_COUNT = 0x14,

    STRIP_ROW = 2,
    STRIP_TILE_BLOCK = 2,
    STRIP_HEIGHT = 2,
    TOP_STRIP_ORIGIN_COLUMN = 0xB,
    BOTTOM_STRIP_ORIGIN_COLUMN = 0x1F,

    OPEN_SUBMENU_ICON = 0x1E,
    NAVI_STATS_ICON_OFFSET = 9, /* NaviStats byte that picks the icon */
    ICON_TILE_ATTR = 0x8160,
    ICON_BASE_POSITION = 0xC20016 /* x in the upper halfword, y in the lower */
};

/* Draws the two border strips of the submenu box and its icon. The strips and the icon
 * move with the submenu's horizontal scroll, which is re-read at each use. */
void draw_submenu_box(Rec_draw_submenu_box_battle_object *submenu) {
    s32 column;
    u32 icon;

    /* Title text: fixed text while a submenu is open, otherwise blank rows chosen by the byte at +0xC */
    if (submenu_state_not_0x20() != 0) {
        init_folder_name_display_buffer(TITLE_TEXT_INDEX, unk_20347D8, TEXT_PALETTE_BANK, TITLE_ROW_WIDTH,
                                        TITLE_TILE_COUNT);
    } else {
        fill_text_rows_and_notify(submenu->unk_0C, unk_20347D8, TEXT_PALETTE_BANK, TITLE_FILL_START, TITLE_TILE_COUNT);
    }

    /* Top strip */
    column = submenu->unk_18;
    copy_background_tile_block(TOP_STRIP_ORIGIN_COLUMN - column, STRIP_ROW, STRIP_TILE_BLOCK, unk_20347D8,
                               TITLE_TILE_COUNT, STRIP_HEIGHT);

    /* Bottom text and strip */
    init_folder_name_display_buffer(BOTTOM_TEXT_INDEX, unk_2034814, TEXT_PALETTE_BANK, BOTTOM_ROW_WIDTH,
                                    BOTTOM_TILE_COUNT);
    column = submenu->unk_18;
    copy_background_tile_block(BOTTOM_STRIP_ORIGIN_COLUMN - column, STRIP_ROW, STRIP_TILE_BLOCK, unk_2034814,
                               BOTTOM_TILE_COUNT, STRIP_HEIGHT);

    /* Icon: fixed while a submenu is open, otherwise taken from the PET navi's stats */
    if (submenu_state_not_0x20() == 0) {
        icon = find_curpet_navi_stats_byte(read_cur_pet_navi().navi, NAVI_STATS_ICON_OFFSET).value;
    } else {
        icon = OPEN_SUBMENU_ICON;
    }

    /* The icon moves 8 pixels per scrolled column */
    column = submenu->unk_18;
    battleObject_drawIndicatorOrStatusIcon(icon, ICON_TILE_ATTR, ICON_BASE_POSITION - (column << 19));
}

/* menu_drawSubmenuBox_8134490: r5 = submenu pointer.
 * Callees may leave r4-r7 changed, so the entry values are restored here, as the
 * original's pop does. */
Next menu_drawSubmenuBox_8134490(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_submenu_box(G(Rec_draw_submenu_box_battle_object, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── object_resolveTableEntryByIndex_8134538 ── */
void lookup_object_entry(u32 index, SubMenu *table_ptr, u32 sub_id, u32 attr_a_off, u32 attr_b_off);

/* Fixed arguments of the table-entry lookup: the table index, the sub-identifier
 * and the offsets of the two 16-bit attributes it reads from the object. */
enum {
    ENTRY_TABLE_INDEX = 0xE2,
    ENTRY_SUB_ID = 0x1C,
    ENTRY_ATTR_A_OFFSET = 0x1E,
    ENTRY_ATTR_B_OFFSET = 0x24,
};

/* Resolve the table entry for the fixed table index and sub-identifier.
 * value_b is the object, which the lookup leaves in place. The lookup produces
 * no value_a, value_c or value_d: they are returned as zero. */
object_resolve_regs resolve_table_entry_by_index(SubMenu *object) {
    lookup_object_entry(ENTRY_TABLE_INDEX, object, ENTRY_SUB_ID, ENTRY_ATTR_A_OFFSET, ENTRY_ATTR_B_OFFSET);

    object_resolve_regs out = {0, object, 0, 0};
    return out;
}

/* object_resolveTableEntryByIndex_8134538(object) -> the same object; the other
 * saved values are left as they were. */
Next object_resolveTableEntryByIndex_8134538(void) {
    R5 = (u32)(uintptr_t)resolve_table_entry_by_index(G(SubMenu, R5)).value_b;
    RETURN_TO_CALLER();
}

/* ── object_resolveTableEntryWrapper_8134548 ── */
void lookup_object_entry(u32 index, SubMenu *table_ptr, u32 sub_id, u32 attr_a_off, u32 attr_b_off);

/* Fixed arguments of this entry lookup on the submenu. */
enum {
    ENTRY_TABLE_INDEX_object_resolveTableEntryWrapper_8134548 = 0x182, /* table index of the entry to look up */
    ENTRY_SUB_ID_object_resolveTableEntryWrapper_8134548 = 0x1C,       /* sub-identifier of the entry */
    ENTRY_ATTR_A_FIELD = oSubMenu_PieceXOrCount,                       /* submenu field of the first 16-bit attribute */
    ENTRY_ATTR_B_FIELD = oSubMenu_ListTop, /* submenu field of the second 16-bit attribute */
};

/* object_resolveTableEntryWrapper_8134548: looks up the packed object ID with the fixed table index,
 * sub-identifier and attribute fields, passing the caller's submenu through. */
void resolve_table_entry_fixed_args(SubMenu *submenu_addr) {
    lookup_object_entry(ENTRY_TABLE_INDEX_object_resolveTableEntryWrapper_8134548, submenu_addr,
                        ENTRY_SUB_ID_object_resolveTableEntryWrapper_8134548, ENTRY_ATTR_A_FIELD, ENTRY_ATTR_B_FIELD);
}

Next object_resolveTableEntryWrapper_8134548(void) {
    resolve_table_entry_fixed_args(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_resolveTableEntry_8134558 ── */
u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);

enum {
    PIXELS_PER_TILE = 8,
    SCROLLBAR_THUMB_PACKED = 0x20002, /* second argument of the sprite-piece routine for this thumb */
    SCROLLBAR_THUMB_ATTR2 = 0xC24C,   /* base OBJ attribute 2 of the thumb */
    SCROLLBAR_VISIBLE_ROWS = 7,       /* list rows on screen at once */
    SCROLLBAR_TRACK_PIXELS = 100      /* length of the thumb's travel */
};

/* Draw the scrollbar thumb of a submenu list. The thumb starts at (x, y), x shifted by the
 * submenu's horizontal scroll. The list length and the scroll position are halfwords of the
 * submenu at the given byte offsets.
 * The thumb is drawn only if the start word is non-negative and the list is longer than the
 * screen; then 0 is returned, else the list length. */
static u32 draw_scrollbar_thumb(u32 x, const SubMenu *submenu, u32 y, u32 length_offset, u32 position_offset) {
    u32 screen_x = x - submenu->ScrollX * PIXELS_PER_TILE;
    u32 attr01 = (screen_x << 16) | y;

    const u16 *halfwords = (const u16 *)submenu;
    u32 list_length = halfwords[length_offset >> 1];
    u32 scroll_position = halfwords[position_offset >> 1];

    compute_and_queue_oam_entry(attr01, SCROLLBAR_THUMB_PACKED, list_length, scroll_position, SCROLLBAR_VISIBLE_ROWS,
                                SCROLLBAR_THUMB_ATTR2, SCROLLBAR_TRACK_PIXELS);

    if ((s32)attr01 >= 0 && list_length > SCROLLBAR_VISIBLE_ROWS) {
        return 0;
    }
    return list_length;
}

void lookup_object_entry(u32 index, SubMenu *table_ptr, u32 sub_id, u32 attr_a_off, u32 attr_b_off) {
    /* The callers hand the submenu over as a number. */
    draw_scrollbar_thumb(index, table_ptr, sub_id, attr_a_off, attr_b_off);
}

/* object_resolveTableEntry_8134558(r0 = x, r1 = y, r2 = list length offset, r3 = scroll position offset,
 *             r5 = submenu;  r4 r6 r7 lr preserved) -> r2 = 0 if the thumb was drawn, else list length */
Next object_resolveTableEntry_8134558(void) {
    R2 = draw_scrollbar_thumb(R0, G(SubMenu, R5), R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── submenu_clearBgIfClosed_8134594 ── */
u32 submenu_state_not_0x20(void);
ShieldEffectUpdate update_shield_effect(u32 height, u32 base_position, u32 y_offset_field, u32 state_offset,
                                        u16 *sprite_table, u8 *object, u32 sprite_attr);

/* Where the shield effect goes, and the field of the menu that holds its state. */
enum { SHIELD_EFFECT_HEIGHT = 0xE7, SHIELD_EFFECT_POSITION = 0x16, SHIELD_EFFECT_STATE_OFFSET = 0x10 };

/* Update the menu's shield effect unless the submenu is already open. */
void ensure_submenu_cleared(SubMenu *menu) {
    if (submenu_state_not_0x20() == 0) {
        update_shield_effect(SHIELD_EFFECT_HEIGHT, SHIELD_EFFECT_POSITION, 0, SHIELD_EFFECT_STATE_OFFSET,
                             (u16 *)(uintptr_t)A_byte_81331EC, (u8 *)menu, 0);
    }
}

/* submenu_clearBgIfClosed_8134594(r5 = menu) */
Next submenu_clearBgIfClosed_8134594(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ensure_submenu_cleared(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runBeastStatusEffect_81345B0 ── */
ShieldEffectUpdate update_shield_effect(u32 height, u32 base_position, u32 y_offset_field, u32 state_offset,
                                        u16 *sprite_table, u8 *object, u32 sprite_attr);

/* Fixed arguments of the beast status effect overlay. */
enum {
    BEAST_STATUS_HEIGHT = 0xF3,           /* overlay height */
    BEAST_STATUS_BASE_POSITION = 0x16,    /* overlay base position */
    BEAST_STATUS_STATE_OFFSET = 0x11,     /* offset of the animation state byte in the object */
    BEAST_STATUS_SPRITE_ATTR = 0x10000000 /* sprite attribute of the overlay */
};

/* Run one update of the beast status effect overlay on the active battle object,
 * drawn with the sprite table at byte_81331EC. */
void apply_beast_status_effect(u8 *object) {
    update_shield_effect(BEAST_STATUS_HEIGHT, BEAST_STATUS_BASE_POSITION, 0, BEAST_STATUS_STATE_OFFSET, byte_81331EC,
                         object, BEAST_STATUS_SPRITE_ATTR);
}

/* battleObject_runBeastStatusEffect_81345B0(r5 = active object) */
Next battleObject_runBeastStatusEffect_81345B0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    apply_beast_status_effect(G(u8, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionShieldOrStatusEffect_81345D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShieldEffectUpdate update_shield_effect(u32 height, u32 base_position, u32 y_offset_field, u32 state_offset,
                                        u16 *sprite_table, u8 *object, u32 sprite_attr);
/* generated wrapper: battleObject_updateShieldOrStatusEffect_813468C calls its typed function update_shield_effect directly (C values, no guest registers) */
static inline void call_battleObject_updateShieldOrStatusEffect_813468C(u32 height, u32 base_position,
                                                                        u32 y_offset_field, u32 state_offset,
                                                                        u16 *sprite_table, u8 *object,
                                                                        u32 sprite_attr) {
    update_shield_effect(height, base_position, y_offset_field, state_offset, sprite_table, object, sprite_attr);
}

/* Parameters this action passes to the shared shield/status-effect update */
#define SHIELD_EFFECT_ARG0  0x5A
#define SHIELD_EFFECT_ARG1  0x20
#define SHIELD_EFFECT_ARG2  0x20
#define SHIELD_EFFECT_ARG3  0x12
#define SHIELD_EFFECT_FLAGS 0x40000000

/* Run the shield/status-effect action of a battle object, using this variant's
 * parameters and data table. */
void run_shield_or_status_effect_action(u8 *object) {
    call_battleObject_updateShieldOrStatusEffect_813468C(SHIELD_EFFECT_ARG0, SHIELD_EFFECT_ARG1, SHIELD_EFFECT_ARG2,
                                                         SHIELD_EFFECT_ARG3, byte_81331F4, object, SHIELD_EFFECT_FLAGS);
}

/* battleObject_runActionShieldOrStatusEffect_81345D4(r5 = battle object)
 * r4-r7 are preserved for the caller. */
Next battleObject_runActionShieldOrStatusEffect_81345D4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_shield_or_status_effect_action(G(u8, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFixedArgEffect_wrapper_81345E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShieldEffectUpdate update_shield_effect(u32 height, u32 base_position, u32 y_offset_field, u32 state_offset,
                                        u16 *sprite_table, u8 *object, u32 sprite_attr);
typedef struct {
    u32 first;
    u32 second;
    u32 third;
} call_battleObject_updateShieldOrStatusEffect_813468C_result;
/* generated wrapper: battleObject_updateShieldOrStatusEffect_813468C calls its typed function update_shield_effect directly (C values, no guest registers) */
static inline call_battleObject_updateShieldOrStatusEffect_813468C_result
call_battleObject_updateShieldOrStatusEffect_813468C_battle_spawnFixedArgEffect_wrapper_81345E8(
    u32 height, u32 base_position, u32 y_offset_field, u32 state_offset, u16 *sprite_table, u8 *object,
    u32 sprite_attr) {
    ShieldEffectUpdate result =
        update_shield_effect(height, base_position, y_offset_field, state_offset, sprite_table, object, sprite_attr);
    return (call_battleObject_updateShieldOrStatusEffect_813468C_result){result.shifted_timer, result.state_offset,
                                                                         0xF};
}

/* Fixed spawn position (x, y), the two effect parameters and the flag word passed with this effect.
 * The effect parameters are not named in the game data yet (42 and 19 in the summary). */
enum {
    EFFECT_SPAWN_X = 0xF0,
    EFFECT_SPAWN_Y = 0x20,
    EFFECT_Y_FIELD_OFFSET = 0x2A,    /* halfword of the object */
    EFFECT_ANIM_STATE_OFFSET = 0x13, /* byte of the object */
    EFFECT_FLAG_BIT30 = 0x40000000,
};

/* Result of battle_spawnFixedArgEffect_wrapper: the callee's three results, plus the
 * three values the caller keeps, which the original restores from its stack pop. */

/* Spawn the fixed-argument battle effect. Calls the shield/status-effect updater with
 * the fixed spawn position and parameters, the effect table byte_81331F4, the
 * caller's object, and the flag word (0x40000000 in the ROM at 0x081346FC). The three kept values are
 * passed in and returned unchanged; only the callee's three results are new. */
spawn_fixed_arg_result battle_spawnFixedArgEffect_wrapper(u32 kept_a, u8 *object, u32 kept_c) {
    call_battleObject_updateShieldOrStatusEffect_813468C_result fx =
        call_battleObject_updateShieldOrStatusEffect_813468C_battle_spawnFixedArgEffect_wrapper_81345E8(
            EFFECT_SPAWN_X, EFFECT_SPAWN_Y, EFFECT_Y_FIELD_OFFSET, EFFECT_ANIM_STATE_OFFSET, byte_81331F4, object,
            EFFECT_FLAG_BIT30);

    spawn_fixed_arg_result out;
    out.second = fx.second;
    out.third = fx.third;
    out.kept_a = kept_a;
    out.kept_b = (uintptr_t)object;
    out.kept_c = kept_c;
    return out;
}

/* Entry point: the typed inputs come from the original's registers and the results go back to them. */
Next battle_spawnFixedArgEffect_wrapper_81345E8(void) {
    spawn_fixed_arg_result res = battle_spawnFixedArgEffect_wrapper(R4, G(u8, R5), R6);
    R2 = res.second;
    R4 = res.kept_a;
    R5 = res.kept_b;
    R6 = res.kept_c;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyShieldStatusEffect_81345FC ── */
ShieldEffectUpdate update_shield_effect(u32 height, u32 base_position, u32 y_offset_field, u32 state_offset,
                                        u16 *sprite_table, u8 *object, u32 sprite_attr);

/* The fixed settings this front end gives the shield/status effect update. */
enum {
    SHIELD_HEIGHT = 0x5A,
    SHIELD_BASE_POSITION = 0x20,
    SHIELD_Y_OFFSET_FIELD = 0x20,
    SHIELD_STATE_OFFSET = 0x13,
    SHIELD_SPRITE_ATTR = 1 << 30,
};

/* Update the shield/status effect of a battle object with the fixed settings
 * and the sprite table byte_81331F4. */
ShieldEffectUpdate apply_shield_status_effect(u8 *object) {
    return update_shield_effect(SHIELD_HEIGHT, SHIELD_BASE_POSITION, SHIELD_Y_OFFSET_FIELD, SHIELD_STATE_OFFSET,
                                byte_81331F4, object, SHIELD_SPRITE_ATTR);
}

Next battleObject_applyShieldStatusEffect_81345FC(void) {
    u32 saved_r4 = R4;
    ShieldEffectUpdate update = apply_shield_status_effect(G(u8, R5));
    R2 = update.state_offset;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_queueOamPanelGrid_8134610 ── */
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct {
    u32 index;
    u32 byte;
    u32 index2;
    bool v;
} call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610
call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueOamPanelGrid_8134610(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610){
        result.index, result.byte, index,
        ((((u32)result.tested ^ (u32)0xFF) & ((u32)result.tested ^ ((u32)result.tested - (u32)0xFF))) >> 31) != 0};
}

u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);

#define PANEL_GRID_OAM_ATTR_BASE   0x20u /* base X/size bits ORed into attr0/1 */
#define PANEL_GRID_ROW_STEP        0x10u /* one grid row = 16 px */
#define PANEL_GRID_MAX_ROW         6
#define PANEL_GRID_OAM_ATTR2       0x20003u
#define PANEL_GRID_PALETTE_FLAG    0x80000000u /* bit 31 ORed into the frame index */
#define PANEL_GRID_OAM_FLAGS       0x40000000u
#define PANEL_GRID_STATE_ALT_REF   2    /* state that measures from ListTop */
#define PANEL_GRID_ANIM_FRAME_MASK 0xFu /* low nibble of the animation byte */

/* Draw the panel grid sprite of a battle object: one row of a 7-row grid,
 * chosen from how far the object has travelled. Also steps the animation
 * nibble pair stored in byte 0x16 (low nibble = frame, high nibble = timer).
 * `leftover` receives the scratch value the function leaves behind. */
PanelGridResult queue_oam_panel_grid(SubMenu *obj, u32 unchanged_row, u32 *leftover) {
    PanelGridResult res;

    /* Sprite not enabled: nothing drawn. */
    if (obj->MarkedChipList == 0) {
        res.row_or_mask = unchanged_row;
        res.carry = false;
        res.overflow = false;
        return res;
    }

    u32 state = obj->TransferPosition;
    u32 base_y = byte_813470C[state];
    s32 offset = obj->ScrollX;
    u32 attr01 = (base_y - (offset << 3)) << 16;

    u32 travelled = obj->StagedY + obj->StagedX;
    u32 reference = (state == PANEL_GRID_STATE_ALT_REF) ? obj->ListTop : obj->CursorB;
    u32 row = travelled - reference;

    res.row_or_mask = row;
    res.overflow = false;

    /* Off the top of the grid. */
    if ((s32)row < 0) {
        *leftover = state;
        res.carry = false;
        return res;
    }
    /* Past the last row. */
    if ((s32)row > PANEL_GRID_MAX_ROW) {
        *leftover = state;
        res.carry = true;
        return res;
    }

    attr01 |= PANEL_GRID_OAM_ATTR_BASE + row * PANEL_GRID_ROW_STEP;

    u32 anim = obj->Unk_16;
    u32 frame = (anim & PANEL_GRID_ANIM_FRAME_MASK) | PANEL_GRID_PALETTE_FLAG;
    u32 queue_leftover;
    *leftover = A_byte_81331F4; /* stays unless the queueing overwrites it */
    u32 next_index = queue_oam_from_table_row(attr01, PANEL_GRID_OAM_ATTR2, frame, byte_81331F4, PANEL_GRID_OAM_FLAGS,
                                              &queue_leftover);

    /* Count the frame timer down; when it expires, advance to the next frame. */
    u32 timer = (anim >> 4) - 1;
    if (timer == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueOamPanelGrid_8134610 adv =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueOamPanelGrid_8134610(next_index,
                                                                                                    dword_81331FC);
        obj->Unk_16 = adv.index;
        timer = adv.byte;
        *leftover = adv.index2;
        res.overflow = adv.v;
    }

    obj->Unk_16 = (obj->Unk_16 & PANEL_GRID_ANIM_FRAME_MASK) | (timer << 4);

    res.row_or_mask = PANEL_GRID_ANIM_FRAME_MASK;
    res.carry = ((timer >> 28) & 1) != 0; /* last bit shifted out of the timer */
    return res;
}

/* battleObject_queueOamPanelGrid_8134610(r5 = battle object) -> r2, r3, c, v */
Next battleObject_queueOamPanelGrid_8134610(void) {
    u32 saved = R4;
    PanelGridResult res = queue_oam_panel_grid(G(SubMenu, R5), R2, &R3);
    R2 = res.row_or_mask;
    R4 = saved;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateShieldOrStatusEffect_813468C ── */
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

#define SHIELD_OAM_PARAMS 0x20003
#define SHIELD_FRAME_MASK 0xF         /* low nibble of the animation state byte */
enum { SHIELD_Y_OFFSET_STEP = 0x10 }; /* position units per step of the optional offset */

/* Operands whose addition leaves the wanted carry and overflow flags */
#define CARRY_AND_OVERFLOW_ADDEND 0x80000000u /* added to itself */
#define CARRY_ONLY_ADDEND         0xFFFFFFFFu /* added to 1 */
#define OVERFLOW_ONLY_ADDEND      0x7FFFFFFFu /* added to 1 */

/* Video memory has a 16-bit bus: a byte store there fills both bytes of its halfword */
#define PALETTE_REGION_battleObject_updateShieldOrStatusEffect_813468C 0x05 /* top address byte */
#define VRAM_REGION                                                    0x06 /* top address byte */
#define BOTH_BYTES                                                     0x101 /* copies a byte into both halves of a halfword */

/* Store one byte at the given address the way the hardware bus does. */
static void store_bus_byte(u8 *slot, u32 address, u8 value) {
    u32 region = address >> 24;
    if (region == PALETTE_REGION_battleObject_updateShieldOrStatusEffect_813468C || region == VRAM_REGION) {
        u16 *pair = (u16 *)(slot - (address & 1));
        *pair = value * BOTH_BYTES;
    } else {
        *slot = value;
    }
}

/* Draw a battle object's shield / status effect sprite and tick its animation.
 * The state byte at object + state_offset holds the frame in its low nibble and
 * a countdown in its high nibble.  y_offset_field is the offset of an optional
 * u16 in the object that moves the sprite in steps of 16 (0 = none). */
ShieldEffectUpdate update_shield_effect(u32 height, u32 base_position, u32 y_offset_field, u32 state_offset,
                                        u16 *sprite_table, u8 *object, u32 sprite_attr) {
    ShieldEffectUpdate result;
    u8 *object_bytes = object;

    /* Pack the sprite position: adjusted height on top, base position plus offset below */
    s32 object_height = ((SubMenu *)object_bytes)->ScrollX; /* in units of 8 */
    u32 upper = (height - (object_height << 3)) << 16;

    u32 extra = 0;
    if (y_offset_field != 0) {
        extra = *(u16 *)&object_bytes[y_offset_field];
    }
    u32 position = upper | (base_position + extra * SHIELD_Y_OFFSET_STEP);

    u32 state = object_bytes[state_offset];
    u32 drawn = call_battleObject_queueOamFromTableRow_811FAF4(position, SHIELD_OAM_PARAMS, state & SHIELD_FRAME_MASK,
                                                               sprite_table, sprite_attr);

    /* Count down; when the timer runs out, step to the next animation entry */
    u32 timer = (state >> 4) - 1;
    bool overflow = false;
    if (timer == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result next =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8(drawn, dword_81331FC);
        store_bus_byte(&object_bytes[state_offset], (uintptr_t)object + state_offset, next.index);
        timer = next.byte;
        overflow = next.v;
    }

    /* Keep the frame nibble and store the new timer above it */
    u32 frame = object_bytes[state_offset] & SHIELD_FRAME_MASK;
    result.shifted_timer = timer << 4;
    result.state = frame | result.shifted_timer;
    result.state_offset = state_offset;
    result.sprite_table = (uintptr_t)sprite_table;
    store_bus_byte(&object_bytes[state_offset], (uintptr_t)object + state_offset, result.state);

    /* Callers see C from the timer shift and V from the countdown or the table advance */
    bool carry = (timer >> 28) & 1;
    if (carry && overflow) {
        result.flag_a = CARRY_AND_OVERFLOW_ADDEND;
        result.flag_b = CARRY_AND_OVERFLOW_ADDEND;
    } else if (carry) {
        result.flag_a = CARRY_ONLY_ADDEND;
        result.flag_b = 1;
    } else if (overflow) {
        result.flag_a = OVERFLOW_ONLY_ADDEND;
        result.flag_b = 1;
    } else {
        result.flag_a = 0;
        result.flag_b = 0;
    }
    return result;
}

/* battleObject_updateShieldOrStatusEffect_813468C(r0 = height, r1 = base position,
 * r2 = y offset field, r3 = state byte offset, r4 = sprite table, r5 = object,
 * r6 = sprite attribute) */
Next battleObject_updateShieldOrStatusEffect_813468C(void) {
    ShieldEffectUpdate update = update_shield_effect(R0, R1, R2, R3, G(u16, R4), G(u8, R5), R6);
    R2 = update.state_offset;
    R3 = SHIELD_FRAME_MASK, R4 = update.sprite_table; /* r4 is preserved */
    SET_FLAGS_ADD(update.flag_a, update.flag_b);
    RETURN_TO_CALLER();
}

/* ── copyBackgroundTiles_sub_813471C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* copyBackgroundTiles_sub_813471C: 0813471C-08134740 THUMB, bn6f asm36.s:9397 */

enum {
    SMALL_SOURCE_COLUMNS = 2,    /* narrow source rectangle */
    LARGE_SOURCE_COLUMNS = 0x15, /* wide source rectangle */
    SOURCE_ROWS = 2,
    TILE_BLOCK_INDEX = 0,
    DEST_TILE_X = 8,
    DEST_TILE_Y = 0x11
};

/* Copies the background tiles for an object into tile block 0. A non-zero
 * flag byte in the object selects the wide source rectangle. */
void copy_background_tiles_813471C(BattleObject *object) {
    u32 columns = SMALL_SOURCE_COLUMNS;

    if (object->MoveSubState != 0) {
        columns = LARGE_SOURCE_COLUMNS;
    }

    call_CopyBackgroundTiles(columns, SOURCE_ROWS, TILE_BLOCK_INDEX, A_unk_203486C, DEST_TILE_X, DEST_TILE_Y);
}

/* copyBackgroundTiles_sub_813471C(r5 = object) -> r5 (unchanged).
 * The callee overwrites r4 and r5 with its arguments, so both are restored. */
Next copyBackgroundTiles_sub_813471C(void) {
    u32 saved_r4 = R4;
    SubMenu *saved_r5 = G(SubMenu, R5);
    copy_background_tiles_813471C(G(BattleObject, saved_r5));
    R5 = (u32)(uintptr_t)saved_r5;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_submenuRenderAngerGauge_8134740 ── */
u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u16 *table, u32 extra_attr, u32 *leftover_r1);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);

#define GAUGE_SPRITE_EXTRA_ATTR 0x40000000u

enum {
    GAUGE_SPRITE_X = 0xC,
    GAUGE_SPRITE_X_MOVED = 0xA4, /* used while the menu's byte 0x0D is set */
    GAUGE_FIRST_Y = 0x20,
    GAUGE_LINE_PIXELS = 16,
    GAUGE_SPRITE_PACKED = 2, /* packed OAM argument of the sprite */
    GAUGE_SCREEN_X_SHIFT = 16
};

/* The menu that owns the gauge; layout as this function uses it. */
typedef struct {
    u8 pad_00[13];
    u8 Moved;
    u8 pad_0E[7];
    u8 AnimFrame : 4; /* row of the sprite table */
    u8 AnimTicks : 4; /* frames left of it */
    u8 pad_16[30];
    u16 Line;
} GaugeMenu;

/* Queue the gauge's sprite at the menu's line and step its animation. */
void process_object_tiles(SubMenu *obj) {
    GaugeMenu *menu = (GaugeMenu *)obj;
    u32 x = menu->Moved ? GAUGE_SPRITE_X_MOVED : GAUGE_SPRITE_X;
    u32 y = menu->Line * GAUGE_LINE_PIXELS + GAUGE_FIRST_Y;
    u32 frame = menu->AnimFrame;
    u32 ticks = menu->AnimTicks - 1;
    u32 unused_leftover;
    u32 next_frame =
        queue_oam_from_table_row((x << GAUGE_SCREEN_X_SHIFT) | y, GAUGE_SPRITE_PACKED, frame,
                                 (u16 *)(uintptr_t)A_byte_81331F4, GAUGE_SPRITE_EXTRA_ATTR, &unused_leftover);

    if (ticks == 0) {
        anim_table_read_result next = read_anim_table_byte(next_frame, (u8 *)(uintptr_t)A_dword_81331FC);
        menu->AnimFrame = next.index;
        ticks = next.byte;
    }
    menu->AnimTicks = ticks;
}

/* battleObject_submenuRenderAngerGauge_8134740(r5 = menu) */
Next battleObject_submenuRenderAngerGauge_8134740(void) {
    process_object_tiles(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_selectAIDataHandler_81347A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_battleObject_selectAIDataHandler_81347A4(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FieldLockResult field_lock_dispatch(ChipSearchEntry *entries, u32 count, u32 index, u32 mode);

enum {
    ENTRY_COUNT = 30,              /* entries in the selection table */
    ENTRY_STRIDE = 0x20,           /* bytes per selection table entry */
    MENU_FLAG_KEEP_CURSOR = 0x01,  /* StateFlags: keep the saved index on the same entry */
    MENU_FLAG_KEEP_HISTORY = 0x20, /* StateFlags: keep the pending and history indices too */
    CHOICE_TOGGLE = 4,             /* bit flipped in a side's choice state */
    BITS_PER_BYTE = 8,
    WORD_BITS = 32,
};

/* One side's choice in the toolkit's S2001c04 block; layout as this function uses it. */
typedef struct {
    u8 row;
    u8 state;
} SideChoice;

/* The first side's selection table. Its address is an untyped word of off_81348D4. */
static const Rec_sel_entry_battleObject_selectAIDataHandler_81347A4_table_base *selection_table(void) {
    return ai_selection_table;
}

/* A-button confirm in the AI selection menu. Remembers which table entries the menu's indices point at,
 * plays the select sound, records the chosen row, runs the field-lock dispatch, then finds the remembered
 * entries again and updates the indices. Returns whether A was pressed. */
bool confirm_ai_selection(u32 sound_param, SubMenu *menu) {
    u32 cursor_entry = 0;
    u32 pending_entry = 0;
    u32 history_entry = 0;

    if (call_IsButtonPressed_battleObject_selectAIDataHandler_81347A4(JOYPAD_A)) {
        return false;
    }

    /* Remember the entries the indices point at (first side only). */
    if (menu->YesNoCursor == 0) {
        u32 flags = menu->StateFlags;
        const Rec_sel_entry_battleObject_selectAIDataHandler_81347A4_table_base *table = selection_table();

        if (flags & MENU_FLAG_KEEP_CURSOR) {
            cursor_entry = table[menu->SavedIndex].unk_00;
            sound_param = ENTRY_STRIDE;
        }
        if (flags & MENU_FLAG_KEEP_HISTORY) {
            pending_entry = table[menu->PendingOperation].unk_00;
            history_entry = table[menu->HistoryCursor].unk_00;
            sound_param = ENTRY_STRIDE;
        }
    }

    play_sound_effect(SOUND_MENU_SELECT, sound_param);

    /* Record the chosen row for this side. */
    u8 side = menu->YesNoCursor;
    SideChoice *choices = (SideChoice *)eToolkit.S2001c04_Ptr;
    u16 row = menu->CursorRow;
    SideChoice *choice = side == 0 ? &choices[0] : &choices[1];

    u8 previous_row = choice->row;
    choice->row = row;
    if (row != previous_row) {
        choice->state = selection_flag_table[row] ^ CHOICE_TOGGLE;
    } else {
        choice->state ^= CHOICE_TOGGLE;
    }

    /* The original indexes the word table by bytes, so a nonzero side reads a rotated word. */
    u32 dispatch_base = off_81348D4[side / sizeof(u32)];
    u32 rotation = (side % sizeof(u32)) * BITS_PER_BYTE;
    if (rotation != 0) {
        dispatch_base = (dispatch_base >> rotation) | (dispatch_base << (WORD_BITS - rotation));
    }

    u16 entry_total = side == 0 ? menu->EntryCount : menu->PieceXOrCount;

    field_lock_dispatch((ChipSearchEntry *)dispatch_base, entry_total, row, choice->state);

    /* Find the remembered entries again and point the indices at them. */
    if (menu->YesNoCursor == 0) {
        u32 flags = menu->StateFlags;
        const Rec_sel_entry_battleObject_selectAIDataHandler_81347A4_table_base *table = selection_table();
        bool found_cursor = false;
        bool found_pending = false;
        bool found_history = false;

        for (u32 i = 0; i < ENTRY_COUNT; i++) {
            u32 entry = table[i].unk_00;

            if ((flags & MENU_FLAG_KEEP_CURSOR) && !found_cursor && entry == cursor_entry) {
                menu->SavedIndex = i;
                found_cursor = true;
                continue;
            }
            if (!(flags & MENU_FLAG_KEEP_HISTORY)) {
                continue;
            }

            if (!found_pending && entry == pending_entry) {
                menu->PendingOperation = i;
                found_pending = true;
                continue;
            }
            if (!found_history && entry == history_entry) {
                menu->HistoryCursor = i;
                found_history = true;
            }
        }
    }

    return true;
}

/* battleObject_selectAIDataHandler_81347A4(r2, r5, r8, r9, r10, r11, r12) -> nz r8-r12 */
Next battleObject_selectAIDataHandler_81347A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    bool confirmed = confirm_ai_selection(R2, G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(confirmed);
    RETURN_TO_CALLER();
}

/* ── battle_alignRowCheck_81348DC ── */
u32 setBattleObjectFlags6Bit(u32 setBit, u32 objectKey);
u32 set_entry_sprite_coords_if_active(u32 x, u32 y, u32 index, u32 caller_value);

enum {
    SUBMENU_ROWS_MOVING = 1, /* StateFlags bit 0: the list has rows to follow */
    SCROLL_TILE_SHIFT = 3,   /* 8 pixels per scroll step */
    ROW_PIXEL_SHIFT = 4      /* 16 pixels per list row */
};

/* Keep the sprite of a list row at its row while the list scrolls: place it at the row's position if the
 * row is among the `threshold` visible ones, and hide it otherwise. row_off is the offset of the menu's
 * halfword that holds the list's first row. Returns the menu's state flags. */
u32 battle_align_check(SubMenu *menu, u32 row_off, u32 cur_x, u32 cur_y, u32 flag_obj, u32 threshold) {
    u32 state_flags = menu->StateFlags;
    if (!(state_flags & SUBMENU_ROWS_MOVING)) {
        return state_flags;
    }

    /* the caller names the field by its offset */
    const u16 *first_row = (const u16 *)((const u8 *)menu + row_off);
    s32 row = menu->SavedIndex - *first_row;

    if (row < 0 || row > (s32)threshold) {
        setBattleObjectFlags6Bit(1, flag_obj);
        return state_flags;
    }

    set_entry_sprite_coords_if_active(cur_x - (menu->ScrollX << SCROLL_TILE_SHIFT), cur_y + (row << ROW_PIXEL_SHIFT),
                                      flag_obj, 0);
    setBattleObjectFlags6Bit(0, flag_obj);
    return state_flags;
}

/* battle_alignRowCheck_81348DC(r0 = row offset, r1 = x, r2 = y, r3 = entry, r4 = visible rows, r5 = menu) */
Next battle_alignRowCheck_81348DC(void) {
    u32 state_flags = battle_align_check(G(SubMenu, R5), R0, R1, R2, R3, R4);
    bool at_rest = !(state_flags & SUBMENU_ROWS_MOVING);
    R0 = set_or_kept(at_rest, 1, R0);
    R1 = set_or_kept(at_rest, state_flags, R1);
    SET_FLAGS_NZ(set_or_kept(at_rest, 0, cpu.nz));
    RETURN_TO_CALLER();
}

/* ── battle_aiCheckPanelRangeAndDoAttack_8134930 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 setBattleObjectFlags6Bit(u32 setBit, u32 objectKey);
/* generated wrapper: battleObject_setFlags6Bit_81171F4 calls its typed function setBattleObjectFlags6Bit directly (C values, no guest registers) */
static inline u32 call_battleObject_setFlags6Bit_81171F4(u32 setBit, u32 objectKey) {
    return setBattleObjectFlags6Bit(setBit, objectKey);
}

u32 set_entry_sprite_coords_if_active(u32 x, u32 y, u32 index, u32 caller_value);

/* Check whether the object's panel slot (selected by index) is active and whether
 * the object's cell position lies within maxRange of the target. If it does, the
 * object is placed at the target and the attack flag is cleared; otherwise the attack
 * flag is set. The result holds the slot's table byte offset (or the flag helper's
 * return value once it has run), then the object's address (or what the sprite helper
 * hands back).
 *   cellPosOffset: byte offset of the object's halfword cell position
 *   targetX, targetY: target coordinates (x is made relative to the scrolled origin)
 *   index: slot index (selects the flag bit and the position field)
 *   maxRange: the allowed distance
 *   attackParam: passed to the attack helpers */
AiPanelResult ai_checkPanelRangeAndAttack(u32 cellPosOffset, u32 targetX, u32 targetY, u32 index, u32 maxRange,
                                          SubMenu *obj, u32 attackParam) {
    u32 slotByteOffset = index << 2;
    u32 slotMask = byte_8134994[slotByteOffset / sizeof(*byte_8134994)];
    u32 objAddress = (uintptr_t)obj;
    u32 slotPosOffset;
    u32 panelValue;
    u16 cellPos;
    u32 diff;
    u32 originX;
    u32 spriteX;
    u32 spriteY;
    u32 spriteResult;
    u32 flagResult;

    /* Without the slot's bit set, nothing happens. */
    if ((obj->StateFlags & slotMask) == 0) {
        return (AiPanelResult){slotByteOffset, objAddress};
    }

    /* Both positions are object fields whose offsets are chosen at run time. */
    slotPosOffset = off_81349A0[slotByteOffset / sizeof(*off_81349A0)];
    panelValue = ((const u32 *)obj)[slotPosOffset / sizeof(u32)];
    cellPos = ((const u16 *)obj)[cellPosOffset / sizeof(u16)];
    diff = panelValue - cellPos;

    /* Out of range (below the cell, or too far): set the attack flag and stop. */
    if ((s32)panelValue < cellPos || (s32)diff > (s32)maxRange) {
        flagResult = call_battleObject_setFlags6Bit_81171F4(1, attackParam);
        return (AiPanelResult){flagResult, objAddress};
    }

    /* In range: move the object to the target and clear the attack flag. */
    originX = obj->ScrollX << 3;
    spriteX = targetX - originX;
    spriteY = targetY + (diff << 4);
    spriteResult = set_entry_sprite_coords_if_active(spriteX, spriteY, attackParam, objAddress);
    flagResult = call_battleObject_setFlags6Bit_81171F4(0, attackParam);
    return (AiPanelResult){flagResult, spriteResult};
}

/* battle_aiCheckPanelRangeAndDoAttack_8134930(r0..r7 as contract) -> r2, r5 */
Next battle_aiCheckPanelRangeAndDoAttack_8134930(void) {
    u32 object = R5;
    AiPanelResult res = ai_checkPanelRangeAndAttack(R0, R1, R2, R3, R4, G(SubMenu, object), R7);
    R2 = res.r2;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_placeSpriteAtEntryClearFlag_81349B4 ── */
u32 set_entry_sprite_coords_if_active(u32 x, u32 y, u32 index, u32 caller_value);
u32 setBattleObjectFlags6Bit(u32 setBit, u32 objectKey);

enum {
    SCROLL_X_PIXELS = 8 /* horizontal pixels per unit of ScrollX */
};

/* battleObject_placeSpriteAtEntryClearFlag_81349B4: 081349B4-081349E8 THUMB.
 * Place an entry's sprite relative to the submenu, then clear the entry's flag.
 *   object      : submenu holding the stored position offsets
 *   entryOffset : even byte offset of the vertical position halfword in the submenu
 *   baseX, baseY: sprite base position
 *   spriteArg   : index of the sprite's entry
 */
void battleObject_placeSpriteAtEntry(SubMenu *object, u32 entryOffset, u32 baseX, u32 baseY, u32 spriteArg) {
    /* Horizontal position: the base moved back by the scroll offset. */
    u32 posX = baseX - object->ScrollX * SCROLL_X_PIXELS;

    /* Vertical position: the selected halfword, in steps of 16 pixels. */
    const u16 *halfwords = (const u16 *)object;
    u16 row = halfwords[entryOffset / sizeof(u16)];
    u32 posY = baseY + (row << 4);

    set_entry_sprite_coords_if_active(posX, posY, spriteArg, (uintptr_t)object);

    /* Clear the entry's flag bit. */
    setBattleObjectFlags6Bit(0, spriteArg);
}

/* Thin adapter for the original entry point. */
Next battleObject_placeSpriteAtEntryClearFlag_81349B4(void) {
    battleObject_placeSpriteAtEntry(G(SubMenu, R5), R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_checkSpawnCellCost ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_isOpen_81355D8_battle_checkSpawnCellCost(void) {
    u32 result = submenu_state_not_0x20();
    return result == 0;
}

u32 navi_stats_addr_for_cur_pet_navi(u32 cur_pet_navi);
/* generated wrapper: GetNaviStatsAddrGivenCurPETNavi calls its typed function navi_stats_addr_for_cur_pet_navi directly (C values, no guest registers) */
static inline NaviStats *call_GetNaviStatsAddrGivenCurPETNavi(u32 cur_pet_navi) {
    return G(NaviStats, navi_stats_addr_for_cur_pet_navi(cur_pet_navi));
}

enum {
    CHECK_REGUP = 1,       /* result bit: RegUP check not passed */
    CHECK_TIME = 2,        /* result bit: time-left check not passed */
    CELL_ENABLE_SHIFT = 7, /* the cell is enabled if any flag bit from here up is set */
    CELL_COST_SHIFT = 16,  /* the cost is the upper half of the cost word */
    TIME_BUDGET = 60,
    SUBMENU_OPEN_COST_LIMIT = 0x1E
};

/* One record of the spawn-panel table, layout as this function uses it */

/* Checks a spawn cell against the battle object's cost thresholds.
 * CHECK_TIME stays set until the time-left check passes, and CHECK_REGUP
 * until the navi RegUP check passes. A disabled cell leaves both bits set
 * and the threshold at 0. */
SpawnCostCheck check_spawn_cell_cost(SubMenu *battle_obj, SpawnCellRecord *spawn_cells) {
    SpawnCostCheck check;
    u32 unsatisfied = CHECK_TIME | CHECK_REGUP;
    s32 threshold = 0;
    SpawnCellRecord *cell = &spawn_cells[battle_obj->CursorA + battle_obj->CursorB];

    if ((cell->Flags >> CELL_ENABLE_SHIFT) != 0) {
        s32 time_left;
        s32 limit;

        threshold = cell->CostWord >> CELL_COST_SHIFT;

        /* Time-left check: the budget minus the used count must reach the threshold */
        time_left = TIME_BUDGET - battle_obj->AltFlag;
        if (time_left >= threshold) {
            unsatisfied &= ~CHECK_TIME;
        }

        /* If the submenu is not open, use the navi's RegUP stat;
         * otherwise use the fixed limit */
        if (call_submenu_isOpen_81355D8_battle_checkSpawnCellCost()) {
            limit = call_GetNaviStatsAddrGivenCurPETNavi(battle_obj->PetSlot)->RegMemory;
        } else {
            limit = SUBMENU_OPEN_COST_LIMIT;
        }

        if (limit >= threshold) {
            unsatisfied &= ~CHECK_REGUP;
        }
    }

    check.unsatisfied = unsatisfied;
    check.threshold = threshold;
    return check;
}

/* battle_checkSpawnCellCost: inputs r5 r10 lr; outputs r0 r1 r4 r5 */
Next battle_checkSpawnCellCost(void) {
    SpawnCostCheck check = check_spawn_cell_cost(G(SubMenu, R5), G(SpawnCellRecord, A_word_202A020));
    R0 = check.unsatisfied;
    R1 = check.threshold;
    RETURN_TO_CALLER();
}

/* ── folderEdit_AConfirmPress_8134A3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_folderEdit_AConfirmPress_8134A3C(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

u32 record_timing_pair(u32 state, u32 slot_offset, BattleObject *object);
void move_selected_chip(SubMenu *menu);
void folder_move_picked_chip(SubMenu *menu);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* where the list of each pick is recorded in the folder-edit state block;
 * the byte after each one is its copy used by the chip move */
enum {
    FIRST_PICK_SLOT = 0x44,
    SECOND_PICK_SLOT = 0x48,
};

/* A-button handling on the folder edit screen. The first press marks a pick and plays a sound;
 * the second moves chips, within one list or between the two. Returns 1 if A was pressed, else 0.
 * scratch_out receives the leftover value the caller sees; it is untouched if A was not pressed. */
u32 folder_AConfirmPress(SubMenu *menu, u32 *scratch_out) {
    if (call_IsButtonPressed_folderEdit_AConfirmPress_8134A3C(JOYPAD_A)) {
        return 0;
    }

    /* Record the second pick if something is already marked. */
    bool has_first_pick = menu->MarkedChipList != 0;
    u32 pick_slot = has_first_pick ? SECOND_PICK_SLOT : FIRST_PICK_SLOT;
    u32 picked_list = (menu->JumpOffset03 >> 2) + 1;
    if (has_first_pick) {
        menu->FolderSlotB = picked_list;
    } else {
        menu->MarkedChipList = picked_list;
    }

    u32 timing = record_timing_pair(picked_list, pick_slot, (BattleObject *)menu);

    if (!has_first_pick) {
        *scratch_out = timing;
        play_sound_effect(SOUND_MENU_SELECT, timing);
        return 1;
    }

    if (picked_list == menu->MarkedChipList) {
        /* Both picks are in the same list: copy them in order, then move the chip entry. */
        menu->FolderSlotAPrev = menu->MarkedChipList;
        menu->FolderSlotBPrev = menu->FolderSlotB;
        folder_move_picked_chip(menu);
        return 1;
    }

    /* The picks are in different lists: copy them swapped, then move the selected chip. */
    menu->FolderSlotBPrev = menu->MarkedChipList;
    menu->FolderSlotAPrev = menu->FolderSlotB;
    *scratch_out = FIRST_PICK_SLOT + 1; /* left in place unless the chip move overwrites it */
    move_selected_chip(menu);
    return 1;
}

Next folderEdit_AConfirmPress_8134A3C(void) {
    u32 menu_address = R5;
    R0 = folder_AConfirmPress(G(SubMenu, R5), &R2);
    R5 = menu_address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8134ABC ── */
/* Layout of the timing sums as this function uses it: a halfword table that
 * starts SLOT_SUMS_OFFSET bytes into the object. */
enum { SLOT_SUMS_OFFSET = 2 };

typedef struct {
    u8 pad_00[SLOT_SUMS_OFFSET];
    u16 Sums[];
} TimingSlots;

/* record_timing_pair(state, slot_offset, object) -> offset of the sum table
 * Saves the state and a pair of timing values in the object. The pair is the
 * default one, or the alternate one when state == 1. Their sum goes into the
 * halfword slot slot_offset bytes into the sum table (an odd offset rounds
 * down to the slot it falls in). Always returns the offset of the table. */
u32 record_timing_pair(u32 state, u32 slot_offset, BattleObject *object) {
    u32 first = object->Chip;
    u32 second = object->StaminaDamageCounterDisabler;
    if (state == 1) {
        first = object->Timer;
        second = object->HP;
    }
    object->XVelocity = state;
    object->Z = first;
    object->Z16 = second;
    TimingSlots *slots = (TimingSlots *)object;
    slots->Sums[(s32)slot_offset >> 1] = first + second;
    return SLOT_SUMS_OFFSET;
}

/* sub_8134ABC: 08134ABC-08134ADC THUMB, bn6f asm36.s:9928 */
/*   inputs:  r0 r4 r5 lr
 *   outputs: r2
 *   clobbers: nz c v r1
 *   preserved: r4 */
Next sub_8134ABC(void) {
    R2 = record_timing_pair(R0, R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── folder_moveSelectedChip_8134ADC ── */
ChipCheckResult check_chip_limits(u32 chip_entry_id, u32 chip_id, u32 other_id, SubMenu *folder);
typedef struct {
    u32 limitStatus, errorMessage, errorMode, errorIndex;
} call_sub_8135080_result_sub_8134ADC;
/* generated wrapper: folder_checkChipAllowedByLimits_8135080 calls its typed function check_chip_limits directly (C values, no guest registers) */
static inline call_sub_8135080_result_sub_8134ADC call_sub_8135080_sub_8134ADC(u32 chip_entry_id, u32 chip_id,
                                                                               u32 other_id, SubMenu *folder) {
    ChipCheckResult res = check_chip_limits(chip_entry_id, chip_id, other_id, folder);
    return (call_sub_8135080_result_sub_8134ADC){res.limit_status, res.message, res.mode, res.index};
}

void chip_move_error_show(u32 flag, u32 message, u32 mode, u32 index, Chatbox *chatbox,
                          Rec_chip_move_error_show_slot *submenu);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8134ADC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void release_object_if_id_matches(u32 id, SubMenu *obj);
/* generated wrapper: battleObject_releaseIfIdMatches_8134F88 calls its typed function release_object_if_id_matches directly (C values, no guest registers) */
static inline void call_sub_8134F88_sub_8134ADC(u32 id, SubMenu *obj) {
    release_object_if_id_matches(id, obj);
}

u32 update_status_bits(u32 key, SubMenu *obj);

void mark_toolkit_status_done(void);
/* generated wrapper: folder_setS2001c04Bytes0And2ToFF_8134F78 calls its typed function mark_toolkit_status_done directly (C values, no guest registers) */
static inline void call_sub_8134F78_sub_8134ADC(void) {
    mark_toolkit_status_done();
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

void tick_countdowns(BattleObject *obj);
/* generated wrapper: tickDualTimer_8135244 calls its typed function tick_countdowns directly (C values, no guest registers) */
static inline void call_sub_8135244_sub_8134ADC(BattleObject *obj) {
    tick_countdowns(obj);
}

void copy_then_zero_fill(u32 src, u32 dst, u32 count);
/* generated wrapper: battle_copyStateSlotsAndZeroNext_813527C calls its typed function copy_then_zero_fill directly (C values, no guest registers) */
static inline void call_battle_copyStateSlotsAndZeroNext_813527C_sub_8134ADC(u32 src, u32 dst, u32 count) {
    copy_then_zero_fill(src, dst, count);
}

void chatbox_clamp_scroll_to_text_end(SubMenu *chatbox);
/* generated wrapper: chatbox_clampScrollToTextEnd_813525C calls its typed function chatbox_clamp_scroll_to_text_end directly (C values, no guest registers) */
static inline void call_chatbox_clampScrollToTextEnd_813525C_sub_8134ADC(BattleObject *chatbox) {
    chatbox_clamp_scroll_to_text_end((SubMenu *)chatbox);
}

u32 bump_matching_slots(u32 key, SubMenu *owner);
/* generated wrapper: battle_incHitCounter_8134F40 calls its typed function bump_matching_slots directly (C values, no guest registers) */
static inline u32 call_sub_8134F40_sub_8134ADC(u32 key, SubMenu *owner) {
    return bump_matching_slots(key, owner);
}

u32 recount_chip_copies(u32 chip_slot);
/* generated wrapper: e_recountChipCopies calls its typed function recount_chip_copies directly (C values, no guest registers) */
static inline u32 call_e_recountChipCopies_sub_8134ADC(u32 chip_slot) {
    return recount_chip_copies(chip_slot);
}

enum {
    CHIP_ENTRY_SIZE_sub_8134ADC = 0x20,
    CHIP_DATA_SIZE = 0x14,    /* part of an entry before its folder ID and copy count */
    PACKED_CHIP_ID_SHIFT = 7, /* chip ID inside the packed chip halfword */
    SIDE_COUNT = 2,           /* the two marked chips */
    TARGET_SIDE = 1,          /* mark of the destination side */
    LIMIT_CLASS_FULL = 2,     /* limit check result: chip class limit is full */
    NO_CODE_INDEX = 0x7FFF,
};

/* A marked chip in the folder edit menu, layout as this function uses it. */
typedef struct {
    u8 List;
    u8 IsTarget;
    u16 Index;
} ChipMark;

/* One side of the folder edit: which chip list, which entry in it, and
 * whether this side is the one being moved into. */
typedef struct {
    FolderChipEntry *list;
    u32 index;
    u32 isTarget;
} ChipSelection;

static ChipSelection read_selection(const ChipMark *mark) {
    ChipSelection sel;
    sel.list = folder_chip_lists[mark->List];
    sel.index = mark->Index;
    sel.isTarget = mark->IsTarget;
    return sel;
}

/* The selected entry of a side's chip list. */
static FolderChipEntry *chip_entry(const ChipSelection *sel) {
    return &sel->list[sel->index];
}

/* Replace the copy count kept in the upper half-word of the entry's count word. */
void set_copy_count(FolderChipEntry *chip, u32 count) {
    chip->CountWord = (count << 16) | (chip->CountWord & 0xFFFF);
}

/* The last copy of the source entry left its list: shrink the list by one,
 * close the gap and keep the scroll position valid. */
static void remove_source_entry(BattleObject *menu, FolderChipEntry *srcChip, u32 srcIndex) {
    u32 hiddenRows = menu->Chip + menu->StaminaDamageCounterDisabler;
    u32 oldCount = menu->NameID;
    menu->NameID = oldCount - 1;
    if (oldCount - 1 - hiddenRows == 0) {
        call_sub_8135244_sub_8134ADC(menu);
    }
    call_battle_copyStateSlotsAndZeroNext_813527C_sub_8134ADC((uintptr_t)(srcChip + 1), (uintptr_t)srcChip,
                                                              oldCount - 1 - srcIndex);
    call_chatbox_clampScrollToTextEnd_813525C_sub_8134ADC(menu);
}

/* Move one copy of the selected chip from the source list into the
 * destination slot (swapping or appending the displaced chip), or report
 * why it cannot be moved. Then clears both selections. */
void move_selected_chip(SubMenu *menu) {
    ChipSelection sel[SIDE_COUNT];
    sel[0] = read_selection((const ChipMark *)&menu->MarkedChipList);
    sel[1] = read_selection((const ChipMark *)&menu->FolderSlotB);

    const ChipSelection *dst, *src;
    if (sel[0].isTarget == TARGET_SIDE) {
        src = &sel[0];
        dst = &sel[1];
    } else {
        src = &sel[1];
        dst = &sel[0];
    }

    FolderChipEntry *srcChip = chip_entry(src);
    FolderChipEntry *dstChip = chip_entry(dst);
    u32 srcId = srcChip->Id;
    u32 soundParam = dstChip->Id;
    bool rejected = false;

    if (srcId != soundParam) {
        call_sub_8135080_result_sub_8134ADC check = call_sub_8135080_sub_8134ADC(
            srcId, srcChip->PackedChip >> PACKED_CHIP_ID_SHIFT, dstChip->PackedChip >> PACKED_CHIP_ID_SHIFT, menu);
        if (check.limitStatus != 0) {
            u32 error = (check.limitStatus == LIMIT_CLASS_FULL) ? LIMIT_CLASS_FULL : 0;
            chip_move_error_show(error, check.errorMessage, check.errorMode, check.errorIndex, (Chatbox *)srcChip,
                                 (Rec_chip_move_error_show_slot *)menu);
            rejected = true;
        } else {
            soundParam = check.errorMode;
        }
    }

    if (!rejected) {
        call_PlaySoundEffect_sub_8134ADC(SOUND_MENU_SELECT, soundParam);
        call_sub_8134F88_sub_8134ADC(dst->index, menu);
        update_status_bits(dst->index, menu);
        call_sub_8134F78_sub_8134ADC();

        u32 srcIndex = src->index;
        srcChip = chip_entry(src);
        dstChip = chip_entry(dst);

        if (dstChip->OccupiedId == 0) {
            /* Destination slot is empty */
            u32 remaining = (srcChip->CountWord >> 16) - 1;
            if (remaining == 0) {
                call_CopyByEightWords((uintptr_t)srcChip, (uintptr_t)dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
                remove_source_entry((BattleObject *)menu, srcChip, srcIndex);
            } else {
                set_copy_count(srcChip, remaining);
                call_CopyByEightWords((uintptr_t)srcChip, (uintptr_t)dstChip, CHIP_DATA_SIZE);
            }
        } else if (call_sub_8134F40_sub_8134ADC(dstChip->PackedChip, menu) != 0) {
            /* Destination chip can be overwritten directly */
            call_CopyByEightWords((uintptr_t)srcChip, (uintptr_t)dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
            u32 remaining = (srcChip->CountWord >> 16) - 1;
            if (remaining != 0) {
                set_copy_count(srcChip, remaining);
            } else {
                remove_source_entry((BattleObject *)menu, srcChip, srcIndex);
            }
        } else {
            /* Destination chip is displaced back into the source side */
            u32 remaining = (srcChip->CountWord >> 16) - 1;
            if (remaining == 0) {
                /* Last copy: plain swap through the temp buffer */
                call_CopyByEightWords((uintptr_t)dstChip, A_unk_2035C6C, CHIP_ENTRY_SIZE_sub_8134ADC);
                call_CopyByEightWords((uintptr_t)srcChip, (uintptr_t)dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
                call_CopyByEightWords(A_unk_2035C6C, (uintptr_t)srcChip, CHIP_ENTRY_SIZE_sub_8134ADC);
                set_copy_count(srcChip, 1);
            } else {
                /* Keep the source entry, append the displaced chip to the pack */
                set_copy_count(srcChip, remaining);
                call_CopyByEightWords((uintptr_t)dstChip, A_unk_2035C6C, CHIP_ENTRY_SIZE_sub_8134ADC);
                call_CopyByEightWords((uintptr_t)srcChip, (uintptr_t)dstChip, CHIP_ENTRY_SIZE_sub_8134ADC);
                u32 oldCount = menu->PieceXOrCount;
                menu->PieceXOrCount = oldCount + 1;
                FolderChipEntry *appended = (FolderChipEntry *)&unk_202A3E0[oldCount * CHIP_ENTRY_SIZE_sub_8134ADC];
                call_CopyByEightWords(A_unk_2035C6C, (uintptr_t)appended, CHIP_ENTRY_SIZE_sub_8134ADC);
                set_copy_count(appended, 1);
            }
        }

        menu->Unk_17 = call_e_recountChipCopies_sub_8134ADC(menu->EntryCount);
    }

    menu->CodeIndex = NO_CODE_INDEX;
    menu->PieceShapePtr = 0;
    menu->TileAttr48 = 0;
}

/* folder_moveSelectedChip_8134ADC(r5 = folder edit menu) */
Next folder_moveSelectedChip_8134ADC(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    move_selected_chip(G(SubMenu, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── folder_moveChipEntry ── */
void set_copy_count(FolderChipEntry *chip, u32 count);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
void zero_fill_by_eight_words(u32 dest, u32 size);
u32 bump_matching_slots(u32 key, SubMenu *owner);
u32 recount_chip_copies(u32 chip_slot);
void release_object_if_id_matches(u32 id, SubMenu *obj);
u32 update_status_bits(u32 member_id, SubMenu *menu);
void mark_toolkit_status_done(void);
ChipCheckResult check_chip_limits(u32 caller_value, u32 chip_id, u32 other_id, SubMenu *folder);
void chip_move_error_show(u32 flag, u32 message, u32 mode, u32 index, Chatbox *chatbox,
                          Rec_chip_move_error_show_slot *submenu);
void tick_countdowns(BattleObject *object);
void copy_then_zero_fill(u32 src, u32 dst, u32 count);
void chatbox_clamp_scroll_to_text_end(SubMenu *chatbox);
void folder_retarget_index(SubMenu *obj, u32 new_index, u32 alt_index);
void folder_swap_cursor_value(SubMenu *base, u32 selector, u32 valueA, u32 valueB);

enum {
    FOLDER_LIST = 1, /* list 2 holds the chips that are not in the folder */
    FOLDER_CLASS_FULL = 2,
    FOLDER_NO_PICK = 0x7FFF,
    PACKED_CHIP_CODE_SHIFT = 7,
    SECOND_CURSOR = 4 /* selects the other cursor value */
};

static void copy_chip_entry(const FolderChipEntry *from, FolderChipEntry *to) {
    copy_by_eight_words_CopyByEightWords((uintptr_t)from, (uintptr_t)to, sizeof(*to), 0);
}

/* Take a chip out of the folder: its copy goes to the same chip in the pack list, or to a new entry at the list's end. */
static void take_chip_out_of_folder(SubMenu *menu, FolderChipEntry *chip) {
    FolderChipEntry *pack = (FolderChipEntry *)unk_202A3E0;

    if (chip->OccupiedId == 0) {
        play_sound_effect(SOUND_CANT_JACK_IN, 0);
        return;
    }
    if (bump_matching_slots(chip->PackedChip, menu) == 0) {
        chip->Copies = 1;
        copy_chip_entry(chip, &pack[menu->PieceXOrCount]);
        menu->PieceXOrCount++;
    }
    zero_fill_by_eight_words((uintptr_t)chip, sizeof(*chip));
    menu->Unk_17 = recount_chip_copies(menu->EntryCount);
    play_sound_effect(SOUND_MENU_SELECT, 0);

    /* the chip may have been the regular one, or one of the tagged ones */
    release_object_if_id_matches(menu->CursorA + menu->CursorB, menu);
    update_status_bits(menu->CursorA + menu->CursorB, menu);
    mark_toolkit_status_done();
}

/* The first free place of the folder, or its size if there is none. */
static u32 first_free_folder_place(const SubMenu *menu) {
    const FolderChipEntry *folder = folder_chip_lists[FOLDER_LIST];
    u32 place = 0;

    while (place < menu->EntryCount && folder[place].Id != 0) {
        place++;
    }
    return place;
}

/* Put one copy of a chip of the pack list into the folder, if the folder's rules allow it. */
static void put_chip_into_folder(SubMenu *menu, FolderChipEntry *chip) {
    u32 copies = chip->CountWord >> 16;
    u32 place = first_free_folder_place(menu);

    if (copies == 0 || place == menu->EntryCount) {
        play_sound_effect(SOUND_CANT_JACK_IN, 0);
        return;
    }

    ChipCheckResult check = check_chip_limits(chip->Id, chip->PackedChip >> PACKED_CHIP_CODE_SHIFT, 0, menu);
    if (check.limit_status != 0) {
        chip_move_error_show(check.limit_status == FOLDER_CLASS_FULL ? FOLDER_CLASS_FULL : 0, check.message, check.mode,
                             check.index, eToolkit.ChatboxPtr, (Rec_chip_move_error_show_slot *)menu);
        return;
    }
    play_sound_effect(SOUND_MENU_SELECT, 0);

    if (copies > 1) {
        set_copy_count(chip, copies - 1);
    }
    copy_chip_entry(chip, &folder_chip_lists[FOLDER_LIST][place]);
    menu->Unk_17 = recount_chip_copies(menu->EntryCount);
    if (copies == 1) {
        /* that was the last copy: the later entries move up */
        menu->PieceXOrCount--;
        u32 later_entries = menu->PieceXOrCount - (menu->ListTop + menu->ListRow);
        if (later_entries == 0) {
            tick_countdowns((BattleObject *)menu);
        }
        copy_then_zero_fill((uintptr_t)(chip + 1), (uintptr_t)chip, later_entries);
        chatbox_clamp_scroll_to_text_end(menu);
    }
    mark_toolkit_status_done();
}

/* Swap two chips of one list. In the folder, the marks of the regular chip and of the tagged ones follow them. */
static void swap_chips(SubMenu *menu, FolderChipEntry *list, u32 first, u32 second) {
    FolderChipEntry *held = (FolderChipEntry *)(uintptr_t)A_unk_2035C6C;

    if (list == folder_chip_lists[FOLDER_LIST]) {
        folder_retarget_index(menu, first, second);
        folder_swap_cursor_value(menu, 0, first, second);
        folder_swap_cursor_value(menu, SECOND_CURSOR, first, second);
    }
    copy_chip_entry(&list[first], held);
    copy_chip_entry(&list[second], &list[first]);
    copy_chip_entry(held, &list[second]);
    play_sound_effect(SOUND_MENU_SELECT, 0);
    mark_toolkit_status_done();
}

/* Two picks in the same list of the folder screen: two different chips swap places, and a chip that was picked twice goes
 * to the other list. Then both picks are cleared. */
void folder_move_picked_chip(SubMenu *menu) {
    FolderChipEntry *list = folder_chip_lists[menu->MarkedChipList];
    u32 first = menu->FirstMarkedIndex;

    if (first != menu->PairSecond) {
        swap_chips(menu, list, first, menu->PairSecond);
    } else if (list == folder_chip_lists[FOLDER_LIST]) {
        take_chip_out_of_folder(menu, &list[first]);
    } else {
        put_chip_into_folder(menu, &list[first]);
    }

    menu->CodeIndex = FOLDER_NO_PICK;
    menu->PieceShapePtr = 0;
    menu->TileAttr48 = 0;
}

/* folder_moveChipEntry(r5 = folder screen) */
Next folder_moveChipEntry(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    folder_move_picked_chip(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_recountChipCopies ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_e_recountChipCopies(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* e_recountChipCopies: 08134EA8-08134F40 THUMB, bn6f asm36.s:10423 */

#define CHIP_ROW_SIZE          0x20 /* one chip slot is a 0x20-byte row */
#define CHIP_TABLE_ENTRY_SIZE  4    /* table entry: u16 chip id, u16 copy count */
#define CHIP_TABLE_CLEAR_WORDS 0x78 /* second argument of ZeroFillByEightWords */

/* Byte offset (from the table start) of the entry for chip_id, or of the first empty
 * entry if chip_id is not in the table. */
static u32 find_chip_entry(Rec_unk_20343E0 *table, u32 chip_id) {
    u32 off = 0;
    for (;;) {
        Rec_tally_chip_row_entry *entry = (Rec_tally_chip_row_entry *)((u8 *)table + off);
        if (entry->unk_00 == 0 || entry->unk_00 == chip_id) {
            return off;
        }
        off += CHIP_TABLE_ENTRY_SIZE;
    }
}

/* First pass for one row: count one copy of its chip. Returns false for empty rows.
 * The chip id is the row's first u16, the same offset as the table entry's unk_00. */
static bool tally_chip_row(Rec_tally_chip_row_entry *row, Rec_unk_20343E0 *table) {
    u32 chip_id = row->unk_00;
    if (chip_id == 0) {
        return false;
    }

    u32 off = find_chip_entry(table, chip_id);
    Rec_tally_chip_row_entry *entry = (Rec_tally_chip_row_entry *)((u8 *)table + off);
    if (entry->unk_00 == 0) {
        /* New chip: store its id and a copy count of 1 (low byte only). */
        entry->unk_00 = chip_id;
        entry->unk_02_u8 = 1;
    } else {
        entry->unk_02++;
    }
    return true;
}

/* Second pass for one row: put the table's copy count in the high half of the row word. */
static void stamp_row_copies(Rec_stamp_row_copies_row *row, Rec_unk_20343E0 *table) {
    u32 chip_id = row->unk_14_u16;
    if (chip_id == 0) {
        return;
    }

    u32 off = find_chip_entry(table, chip_id);
    Rec_stamp_row_copies_entry *entry = (Rec_stamp_row_copies_entry *)((u8 *)table + off);
    u32 copies = entry->unk_02;
    u32 old_word = row->unk_14;
    row->unk_14 = (copies << 16) | (old_word & 0xFFFF);
}

/* Rebuilds the copy table for chip slot `chip_slot` and returns the number of chips counted. */
u32 recount_chip_copies(u32 chip_slot) {
    Rec_unk_20343E0 *table = unk_20343E0;
    u32 first = A_word_202A020;
    u32 end = first + chip_slot * CHIP_ROW_SIZE;
    u32 copies = 0;
    u32 row;

    call_ZeroFillByEightWords_e_recountChipCopies((uintptr_t)table, CHIP_TABLE_CLEAR_WORDS);

    /* Pass 1: tally every row from the first slot up to the chip slot (at least one row). */
    row = first;
    do {
        if (tally_chip_row((Rec_tally_chip_row_entry *)(uintptr_t)row, table)) {
            copies++;
        }
        row += CHIP_ROW_SIZE;
    } while ((s32)row < (s32)end);

    /* Pass 2: write each row's copy count. */
    row = first;
    do {
        stamp_row_copies((Rec_stamp_row_copies_row *)(uintptr_t)row, table);
        row += CHIP_ROW_SIZE;
    } while ((s32)row < (s32)end);

    return copies;
}

/* Adapter. r0 = chip slot; returns the count in r0. r2 becomes the count only when it is
 * nonzero; otherwise it keeps the value left by ZeroFillByEightWords. r5 and r7 are restored
 * by the original's pop, so they are not written here. */
Next e_recountChipCopies(void) {
    u32 copies = recount_chip_copies(R0);
    u32 keep = 0u - (u32)(copies != 0); /* all ones when at least one copy was counted */
    R0 = copies;
    R2 = (copies & keep) | (R2 & ~keep);
    RETURN_TO_CALLER();
}

/* ── battle_incHitCounter_8134F40 ── */
/* One record of the hit-counter table at unk_202A3E0, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u16 InUse; /* zero ends the list */
    u16 HitCount;
    u8 pad_18[4];
    u16 Key; /* the id that is matched */
    u8 pad_1E[2];
} HitCounterSlot;

/* Walks the hit-counter table up to the owner's slot count, stopping at the first
 * unused slot. Each slot whose key matches has its hit counter incremented.
 * Returns 1 if any slot matched, else 0. */
u32 bump_matching_slots(u32 key, SubMenu *owner) {
    u32 matched = 0;
    u32 slot_count = owner->PieceXOrCount;
    if (slot_count == 0) {
        return 0;
    }

    HitCounterSlot *slot = (HitCounterSlot *)unk_202A3E0;
    HitCounterSlot *end = slot + slot_count;
    for (; slot < end && slot->InUse != 0; slot++) {
        if (key == slot->Key) {
            /* The original replaces the key with the new count, so the
             * remaining slots are compared against that. Kept to match behavior. */
            key = slot->HitCount + 1;
            slot->HitCount = key;
            matched = 1;
        }
    }
    return matched;
}

/* battle_incHitCounter_8134F40(r0 = key, r5 = owner) -> r0 = 1 if a slot matched, else 0 */
Next battle_incHitCounter_8134F40(void) {
    R0 = bump_matching_slots(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── folder_setS2001c04Bytes0And2ToFF_8134F78 ── */
/* The start of the block at the toolkit's S2001c04 pointer, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[1];
    u8 unk_02;
} S2001c04Marks;

enum { MARK_CLEARED = 0xFF };

/* Sets byte 0 and byte 2 of the toolkit's S2001c04 block to the cleared mark;
 * byte 1 is left unchanged. */
void mark_toolkit_status_done(void) {
    S2001c04Marks *marks = (S2001c04Marks *)eToolkit.S2001c04_Ptr;
    marks->unk_00 = MARK_CLEARED;
    marks->unk_02 = MARK_CLEARED;
}

/* folder_setS2001c04Bytes0And2ToFF_8134F78(r10 = toolkit) -> no results; r0/r1 are clobbered. */
Next folder_setS2001c04Bytes0And2ToFF_8134F78(void) {
    mark_toolkit_status_done();
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseIfIdMatches_8134F88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_getStructFrom2008450_result_address *address;
    bool z;
} call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){G(Rec_getStructFrom2008450_result_address, result.address),
                                              result.flagByte == 0};
}

/* Guest struct offsets and values for the battle object (names inferred from use). */
#define BATTLE_OBJ_FLAG_ACTIVE  0x1u
#define BATTLE_OBJ_ID_RELEASED  0xFFFF /* id written once the object is released */
#define OBJ_POOL_KIND           4      /* argument to getStructFrom2008450 */
#define OBJ_POOL_STATE_RELEASED 0x8    /* value written to that byte */

/* Release a battle object if its id matches: take a pool slot, mark it,
 * clear the object's active flag and mark the object as released.
 * Does nothing if the id differs or no pool slot is available. */
void release_object_if_id_matches(u32 id, SubMenu *obj) {
    if (id != obj->SavedIndex) {
        return;
    }

    call_getStructFrom2008450_result slot = call_getStructFrom2008450(OBJ_POOL_KIND);
    if (slot.z) {
        return;
    }

    slot.address->unk_08 = OBJ_POOL_STATE_RELEASED;
    obj->StateFlags = obj->StateFlags & ~BATTLE_OBJ_FLAG_ACTIVE;
    obj->SavedIndex = BATTLE_OBJ_ID_RELEASED;
}

/* battleObject_releaseIfIdMatches_8134F88(r0 = id, r5 = object) -> no outputs */
Next battleObject_releaseIfIdMatches_8134F88(void) {
    release_object_if_id_matches(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── clearMemberFlags_8134FB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_battle_object_slots(SubMenu *obj);
/* generated wrapper: battleObject_resetSlotFieldsAndFlags_8134FE0 calls its typed function reset_battle_object_slots directly (C values, no guest registers) */
static inline u32 call_sub_8134FE0_sub_8134FB0(SubMenu *obj) {
    return reset_battle_object_slots(obj);
}

enum {
    MEMBER_SLOT_COUNT = 2,
    /* Both bits set means the slots are not reset. This is the submenu's status word,
     * so the BattleState bit names for the same value do not apply. */
    SUBMENU_SKIP_SLOT_RESET_FLAGS = 0x60
};

/* Table-driven status update for the submenu.
 * For each of the two member slots, if member_id matches the submenu word at the
 * slot's table offset, clear that slot's mask bits in the status word. The mask
 * then replaces the id that the next slot is compared against.
 * Then, unless the status word has both skip-reset bits set, reset the battle
 * object slots. Returns the last table offset, or the reset's result if it ran. */
u32 update_status_bits(u32 member_id, SubMenu *menu) {
    const u32 *menu_words = (const u32 *)menu;
    u32 last_offset = 0;

    for (u32 slot = 0; slot < MEMBER_SLOT_COUNT; slot++) {
        u32 offset = off_8135018[slot];
        last_offset = offset;

        if (member_id == menu_words[offset / sizeof(u32)]) {
            member_id = byte_8135030[slot]; /* mask replaces the id */
            menu->StateFlags &= ~member_id;
        }
    }

    if ((menu->StateFlags & SUBMENU_SKIP_SLOT_RESET_FLAGS) == SUBMENU_SKIP_SLOT_RESET_FLAGS) {
        return last_offset;
    }

    return call_sub_8134FE0_sub_8134FB0(menu);
}

/* clearMemberFlags_8134FB0(r0 = member id, r5 = submenu) -> r2.
 * r4-r7 are restored by the original's pop, so they are left untouched. */
Next clearMemberFlags_8134FB0(void) {
    R2 = update_status_bits(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_resetSlotFieldsAndFlags_8134FE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_getStructFrom2008450_result_sub_8134FE0_address *address;
    bool z;
} call_getStructFrom2008450_result_sub_8134FE0;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_8134FE0 call_getStructFrom2008450_sub_8134FE0(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_8134FE0){
        ((Rec_getStructFrom2008450_result_sub_8134FE0_address *)result.address), result.flagByte == 0};
}

enum {
    SUBMENU_SLOT_COUNT = 2,
    ENTRY_MARKED = 8, /* written to a found struct entry */
    SUBMENU_SLOT_EMPTY = 0xFFFF,
    SUBMENU_SLOT_FLAGS = 0x60 /* bits of StateFlags dropped by the reset */
};

/* Reset the submenu's two slots. For each one, mark its struct entry (if in use)
 * and empty the submenu field listed for it (PendingOperation, then HistoryCursor).
 * Then clear the slot bits of StateFlags and zero AltFlag.
 * Returns the offset of the last field emptied. */
u32 reset_battle_object_slots(SubMenu *obj) {
    /* The callers of this function hand the submenu over as a plain address. */
    SubMenu *submenu = obj;
    u32 last_field_offset = 0;

    for (u32 slot = 0; slot < SUBMENU_SLOT_COUNT; slot++) {
        call_getStructFrom2008450_result_sub_8134FE0 found = call_getStructFrom2008450_sub_8134FE0(byte_8135024[slot]);
        if (!found.z) {
            found.address->unk_08 = ENTRY_MARKED;
        }

        last_field_offset = off_8135018[slot];
        if (last_field_offset == offsetof(SubMenu, PendingOperation)) {
            submenu->PendingOperation = SUBMENU_SLOT_EMPTY;
        } else {
            submenu->HistoryCursor = SUBMENU_SLOT_EMPTY;
        }
    }

    submenu->StateFlags &= ~SUBMENU_SLOT_FLAGS;
    submenu->AltFlag = 0;

    return last_field_offset;
}

Next battleObject_resetSlotFieldsAndFlags_8134FE0(void) {
    R2 = reset_battle_object_slots(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── folder_retargetIndex ── */

void folder_retarget_index(SubMenu *obj, u32 new_index, u32 alt_index) {
    u32 current = obj->SavedIndex;

    if (current == new_index) {
        obj->SavedIndex = alt_index;
    } else if (current == alt_index) {
        obj->SavedIndex = new_index;
    }
}

/* folder_retargetIndex(r2 = new index, r3 = alt index, r5 = object)
 * r4 is restored by the original's pop, so it is not written here. */
Next folder_retargetIndex(void) {
    folder_retarget_index(G(SubMenu, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── folder_swapCursorIndex ── */
/* Swap a cursor index between two values. The field offset comes from a
 * table indexed by selector. If the current value equals valueA it becomes
 * valueB, and if it equals valueB it becomes valueA. Otherwise nothing is
 * written. */
void folder_swap_cursor_value(SubMenu *base, u32 selector, u32 valueA, u32 valueB) {
    /* the table holds the byte position of a word-sized cursor field in the submenu */
    u32 field_position = off_8135078[selector / sizeof(*off_8135078)];
    u8 *submenu_bytes = (u8 *)base;
    u32 *cursor = (u32 *)&submenu_bytes[field_position];
    u32 current = *cursor;

    if (current == valueA) {
        *cursor = valueB;
    } else if (current == valueB) {
        *cursor = valueA;
    }
}

/* folder_swapCursorIndex(r0 = selector, r2 = valueA, r3 = valueB, r5 = base).
 * r4 and r6 are restored by the original's pop, so they are left untouched. */
Next folder_swapCursorIndex(void) {
    folder_swap_cursor_value(G(SubMenu, R5), R0, R2, R3);
    RETURN_TO_CALLER();
}

/* ── folder_checkChipAllowedByLimits_8135080 ── */

enum {
    CHIP_FLAG_MEGA = 0x20,       /* mega-chip bit in ChipRecord.Flags */
    PET_STAT_LIMIT_1 = 0x0B,     /* navi stat that limits type-1 chips */
    PET_STAT_LIMIT_2 = 0x0C,     /* navi stat that limits other chip types */
    LIMIT_GROUP_TYPE_1 = 1,      /* folder count group of type-1 chips */
    LIMIT_GROUP_OTHER_TYPES = 2, /* folder count group of the other typed chips */
    MEGA_LIMIT = 3,              /* mega chips allowed in the folder */
    MEGA_LIMIT_REASON = 5,       /* reason reported when the mega limit is hit */
    CHECK_REJECTED = 0,
    CHECK_PASSED = 1,
    CHECK_LIMIT_REACHED = 2
};

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
FolderMegaChipCount count_mega_chips_in_folder(SubMenu *folder);
ChipClassCount count_matching_chips(u32 wanted_class, SubMenu *menu);
TierResult check_tier_limit(BattleObject *current_object, u32 alliance_id, u32 caller_bucket);

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8135080(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_sub_8135080(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

/* folder_checkChipAllowedByLimits_8135080: may chip_id be placed right now? Applies the per-type navi limits, the
 * mega-chip limit and the spawn-limit check. The result holds the check code and the details of
 * the check that decided it; the adapter sets N/Z from the code.
 *
 * The original also scans a table counting entries whose chip id matches. That count
 * never reaches a call or a result, so it is dropped.
 *
 * The chip lookup returns the record's address as a number (ChipDataPtr.addr). */

/* Spawn-limit check, used when no per-type limit applies. The check passes when the
 * callee reports a nonzero result. */
static ChipCheckResult check_spawn_limit(u32 chip_id) {
    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(chip_id);

    TierResult spawn = check_tier_limit(((BattleObject *)chip.addr), chip_id, chip.stride);
    u32 code = (spawn.exceeded != 0) ? CHECK_PASSED : CHECK_REJECTED;
    return (ChipCheckResult){code, spawn.count, spawn.exceeded, spawn.bucket};
}

/* Mega chip: count mega chips in the folder, minus the other slot's mega chip if
 * it has one, and compare with the limit. */
static ChipCheckResult check_mega_limit(u32 chip_id, u32 other_id, u32 entry_size, SubMenu *folder) {
    s32 mega_count = count_mega_chips_in_folder(folder).mega_count;

    if (other_id != 0) {
        ChipDataPtr other = chip_data_ptr_getChip8021DA8(other_id);
        entry_size = other.stride;

        if (other.addr->Flags & CHIP_FLAG_MEGA) {
            mega_count--;
        }
    }

    if (mega_count >= MEGA_LIMIT) {
        return (ChipCheckResult){CHECK_LIMIT_REACHED, MEGA_LIMIT, MEGA_LIMIT_REASON, entry_size};
    }
    return check_spawn_limit(chip_id);
}

/* Non-mega chip with a type: count the folder's chips of the same group and compare
 * with the navi's stat for that group. */
static ChipCheckResult check_type_limit(u32 type, u32 chip_id, u32 other_id, u32 entry_size, SubMenu *folder) {
    u32 group = (type == LIMIT_GROUP_TYPE_1) ? LIMIT_GROUP_TYPE_1 : LIMIT_GROUP_OTHER_TYPES;
    u32 stat_index = (group == LIMIT_GROUP_TYPE_1) ? PET_STAT_LIMIT_1 : PET_STAT_LIMIT_2;
    s32 count = count_matching_chips(group, folder).matches;

    if (other_id != 0) {
        ChipDataPtr other = chip_data_ptr_getChip8021DA8(other_id);
        entry_size = other.stride;

        if (other.addr->element == group) {
            count--;
        }
    }

    u32 navi = call_GetCurPETNavi_sub_8135080();
    u32 limit = call_GetCurPETNaviStatsByte_sub_8135080(navi, stat_index);

    if (count >= (s32)limit) {
        return (ChipCheckResult){CHECK_LIMIT_REACHED, limit, type, entry_size};
    }
    return check_spawn_limit(chip_id);
}

ChipCheckResult check_chip_limits(u32 caller_value, u32 chip_id, u32 other_id, SubMenu *folder) {
    ChipDataPtr chip;
    ChipRecord *record;
    u32 type;

    /* Same chip in both slots, or no chip: reject. */
    if (chip_id == other_id) {
        return (ChipCheckResult){CHECK_REJECTED, chip_id, caller_value, other_id};
    }
    if (chip_id == 0) {
        return (ChipCheckResult){CHECK_REJECTED, chip_id, chip_id, other_id};
    }

    chip = chip_data_ptr_getChip8021DA8(chip_id);

    record = chip.addr;
    if (record->Flags & CHIP_FLAG_MEGA) {
        return check_mega_limit(chip_id, other_id, chip.stride, folder);
    }

    type = record->element;
    if (type == 0) {
        return check_spawn_limit(chip_id);
    }
    return check_type_limit(type, chip_id, other_id, chip.stride, folder);
}

/* folder_checkChipAllowedByLimits_8135080(r0 = caller value, r1 = chip_id, r2 = other_id, r5 = folder) -> r0..r3 */
Next folder_checkChipAllowedByLimits_8135080(void) {
    ChipCheckResult res = check_chip_limits(R0, R1, R2, G(SubMenu, R5));
    R0 = res.limit_status;
    R1 = res.message;
    R2 = res.mode;
    R3 = res.index;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── countChipsInFolderById_8135184 ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

/* One 0x20-byte record of the chip table, layout as this function uses it:
 * the chip id is bits 7..15 of the word at 0x1C. */
typedef struct {
    u8 pad_00[0x1C];
    u32 chip_word;
} CountedChipRecord;

/* Start of a chip data entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x07];
    u8 chip_class;
} ChipClassData;

/* Counts the table entries whose chip has the class byte `wanted_class` in its chip data.
 * The entry count comes from `menu`. The scan always runs at least once. */
ChipClassCount count_matching_chips(u32 wanted_class, SubMenu *menu) {
    const CountedChipRecord *records = (const CountedChipRecord *)word_202A020;
    ChipClassCount count;
    u32 entry_total = menu->EntryCount;
    u32 entry = 0;

    count.matches = 0;
    do {
        u32 chip_word = records[entry].chip_word;
        u32 chip_id = (chip_word & 0xFFFF) >> 7;
        ChipDataPtr found = chip_data_ptr_getChip8021DA8(chip_id);
        u32 chip_class = ((const ChipClassData *)found.addr)->chip_class;

        count.chip_data_stride = found.stride;
        if (chip_class == wanted_class) {
            count.matches++;
        }
        entry++;
    } while (entry < entry_total);

    return count;
}

/* countChipsInFolderById_8135184(r0 = wanted class, r5 = owner struct) -> r0 = match count,
 * r2 = chip data stride left by the last chip lookup. */
Next countChipsInFolderById_8135184(void) {
    ChipClassCount count = count_matching_chips(R0, G(SubMenu, R5));
    R0 = count.matches;
    R2 = count.chip_data_stride;
    RETURN_TO_CALLER();
}

/* ── getFolderMegaChipCount ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum {
    CHIP_ID_SHIFT = 7, /* the chip ID is bits 7..15 of a folder slot's chip word */
    CHIP_ID_MASK = 0x1FF,
    CHIP_FLAG_MEGA_getFolderMegaChipCount = 0x20 /* chip record flag: Mega-class chip */
};

/* One slot of the folder table, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    u32 ChipWord;
} FolderSlotRecord;

/* Start of a chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x09];
    u8 Flags;
} ChipRecordFlagsView;

/* Counts the folder's chips that are Mega Chips, for folder-limit validation.
 * The folder's chip count is checked after each slot, so the first slot is
 * always examined. */
FolderMegaChipCount count_mega_chips_in_folder(SubMenu *folder) {
    const FolderSlotRecord *slots = (const FolderSlotRecord *)word_202A020;
    u32 chip_slots = folder->EntryCount;
    FolderMegaChipCount result;
    u32 slot = 0;

    result.mega_count = 0;
    do {
        u32 chip_id = (slots[slot].ChipWord >> CHIP_ID_SHIFT) & CHIP_ID_MASK;
        ChipDataPtr chip = chip_data_ptr_getChip8021DA8(chip_id);
        const ChipRecordFlagsView *record = (const ChipRecordFlagsView *)chip.addr;

        result.chip_record_stride = chip.stride;
        if (record->Flags & CHIP_FLAG_MEGA_getFolderMegaChipCount) {
            result.mega_count++;
        }
        slot++;
    } while (slot < chip_slots);

    return result;
}

/* getFolderMegaChipCount(r5 = folder) -> r0 = number of Mega Chips, r2 = chip record size.
 * r5 and r7 are restored by the original's pop, so the adapter leaves them alone. */
Next getFolderMegaChipCount(void) {
    FolderMegaChipCount result = count_mega_chips_in_folder(G(SubMenu, R5));
    R0 = result.mega_count;
    R2 = result.chip_record_stride;
    RETURN_TO_CALLER();
}

/* ── folder_chipMoveError ── */
void run_eTextScript2028A20_script(u32 scriptIdx);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ERROR_KIND_OWN_SCRIPT = 5, /* rejection kind with its own pair of lines */
    SCRIPT_FLAGGED_KIND_ONE = 6,
    SCRIPT_FLAGGED_OTHER_KIND = 7,
    SCRIPT_OWN_KIND_UNFLAGGED = 8,
    SCRIPT_OWN_KIND_FLAGGED = 9,
    /* Second argument of the sound call, only queued: the queued m4a_SongNumStart never reads it. */
    SCRIPT_STARTER_SOUND_PARAM = 0,
    SUBMENU_STATE_REJECTED = 8
};

/* Show the chip-move error line in the chatbox, play the error sound, and
 * mark the folder editor's submenu as rejected. On the unflagged own-kind
 * path the chatbox is not reloaded, so the script gets the one passed in. */
void chip_move_error_show(u32 flag, u32 message, u32 mode, u32 index, Chatbox *chatbox,
                          Rec_chip_move_error_show_slot *submenu) {
    u32 script;

    if (flag == 0) {
        if (mode == ERROR_KIND_OWN_SCRIPT) {
            script = SCRIPT_OWN_KIND_UNFLAGGED;
        } else {
            /* Script id comes from a table indexed by the slot */
            script = byte_813523C[index];
            chatbox = eToolkit.ChatboxPtr;
            chatbox->TextParam1 = message;
        }
    } else {
        chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = message;
        if (mode == ERROR_KIND_OWN_SCRIPT) {
            script = SCRIPT_OWN_KIND_FLAGGED;
        } else {
            script = SCRIPT_FLAGGED_OTHER_KIND;
            if (mode == 1) {
                script = SCRIPT_FLAGGED_KIND_ONE;
            }
        }
    }

    run_eTextScript2028A20_script(script);
    play_sound_effect(SOUND_CANT_JACK_IN, SCRIPT_STARTER_SOUND_PARAM);

    submenu->unk_0D = submenu->unk_03; /* copy byte 3 to byte 0xD */
    submenu->unk_02 = SUBMENU_STATE_REJECTED;
}

/* folder_chipMoveError: 081351F4-08135244 THUMB, bn6f asm36.s:10942
 * inputs: r0 r1 r2 r3 r4 r5 r10; outputs: r2 r5 r10 (left by the callees)
 * r4 is preserved: the original pops its entry value back from the stack. */
Next folder_chipMoveError(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    chip_move_error_show(R0, R1, R2, R3, G(Chatbox, R4), G(Rec_chip_move_error_show_slot, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── tickDualTimer_8135244 ── */
/* Counts down the frame timer at oBattleObject_Chip of the object. Once that
 * timer has reached zero, counts down the second timer at
 * oBattleObject_StaminaDamageCounterDisabler instead, stopping at zero. The
 * object's other fields are left untouched. The battle-object struct is
 * assumed from the object's use; the field names are the nearest offset
 * matches. */
void tick_countdowns(BattleObject *object) {
    u16 primary_timer = object->Chip;
    if (primary_timer != 0) {
        object->Chip = primary_timer - 1;
        return;
    }
    u16 secondary_timer = object->StaminaDamageCounterDisabler;
    if (secondary_timer != 0) {
        object->StaminaDamageCounterDisabler = secondary_timer - 1;
    }
}

/* tickDualTimer_8135244(object) -> nothing. The caller's other registers are
 * left as they were. */
Next tickDualTimer_8135244(void) {
    tick_countdowns(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_clampScrollToTextEnd_813525C ── */
enum {
    CHATBOX_VIEW_LINES = 7 /* lines shown in the chatbox window */
};

/* Keep the view from scrolling past the last line of text. If the text is
 * shorter than the window, or the window already ends at or before the last
 * line, nothing changes. Otherwise move the top line back by the overshoot
 * and add the same amount to the cursor row. */
void chatbox_clamp_scroll_to_text_end(SubMenu *chatbox) {
    /* callers pass the chatbox's submenu state as a plain address */
    SubMenu *menu = chatbox;

    s32 lineCount = menu->PieceXOrCount;
    if (lineCount < CHATBOX_VIEW_LINES) {
        return;
    }

    s32 lastVisibleLine = menu->ListTop + CHATBOX_VIEW_LINES;
    if (lastVisibleLine <= lineCount) {
        return;
    }

    s32 overshoot = lastVisibleLine - lineCount;
    menu->ListTop -= overshoot;
    menu->ListRow += overshoot;
}

/* chatbox_clampScrollToTextEnd_813525C: inputs r5 (chatbox), lr; no outputs */
Next chatbox_clampScrollToTextEnd_813525C(void) {
    chatbox_clamp_scroll_to_text_end(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battle_copyStateSlotsAndZeroNext_813527C ── */
/* Size of one data slot in bytes (toolkit/battle-state entry). */
#define SLOT_SIZE 0x20

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
void zero_fill_by_eight_words(u32 dest, u32 size);

/* Copy 'count' slots from src to dst, then zero-fill the slot that follows them.
 * With no slots to copy, only the slot at dst is zeroed.
 * Returns the size left by the block copy, or the zero count if nothing was copied. */
u32 copy_slots_and_zero_next(u32 src, u32 dst, u32 count) {
    u32 copied_size = count;

    if (count != 0) {
        u32 total_bytes = count * SLOT_SIZE;
        CopyByEightWordsResult copy = copy_by_eight_words_CopyByEightWords(src, dst, total_bytes, SLOT_SIZE);
        copied_size = copy.size;
        dst += total_bytes;
    }
    zero_fill_by_eight_words(dst, SLOT_SIZE);
    return copied_size;
}

/* Entry used by other files: copy the slots and zero the next one. */
void copy_then_zero_fill(u32 src, u32 dst, u32 count) {
    copy_slots_and_zero_next(src, dst, count);
}

/* battle_copyStateSlotsAndZeroNext_813527C(r0 = src, r1 = dst, r2 = slot count) -> r2 = copied size */
Next battle_copyStateSlotsAndZeroNext_813527C(void) {
    R2 = copy_slots_and_zero_next(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_handleMoveAlignment_81352A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_battleObject_handleMoveAlignment_81352A0(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_battleObject_handleMoveAlignment_81352A0(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_battleObject_handleMoveAlignment_81352A0(u32 navi_arg, u32 offset,
                                                                                        u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battleObject_handleMoveAlignment_81352A0(
    EmotionRecord *record) {
    spawn_emotion_records(record);
}

typedef struct {
    u32 object;
} call_battle_alignRowCheck_81348DC_result_battleObject_handleMoveAlignment_81352A0;
u32 battle_align_check(SubMenu *menu, u32 row_off, u32 cur_x, u32 cur_y, u32 flag_obj, u32 threshold);
/* generated wrapper: battle_alignRowCheck_81348DC calls its typed function battle_align_check directly (C values, no guest registers) */
static inline call_battle_alignRowCheck_81348DC_result_battleObject_handleMoveAlignment_81352A0
call_battle_alignRowCheck_81348DC_battleObject_handleMoveAlignment_81352A0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                           SubMenu *r5) {
    battle_align_check(r5, r0, r1, r2, r3, r4);
    return (call_battle_alignRowCheck_81348DC_result_battleObject_handleMoveAlignment_81352A0){((u32)(uintptr_t)r5)};
}

enum {
    NO_MOVE_SELECTED = 0xFF,           /* stats byte value meaning no move is selected */
    NAVI_STATS_REQUIREMENT_OFFSET = 9, /* NaviStats byte compared with a move's requirement */
    ALIGN_ROW_OFFSET = 0x24,           /* row offset handed to the alignment check */
    ALIGN_THRESHOLD = 6                /* threshold handed to the alignment check */
};

/* Look up the Navi's selected move. If the Navi meets its requirement, spawn the
 * move records and run the row alignment check; otherwise clear the selection. */
void handle_move_alignment(Rec_handle_move_alignment_move *moveTable, EmotionRecord *spawnTable, u32 curX, u32 curY,
                           u32 flagObject, SubMenu *object, u32 statToClear) {
    u32 moveStat = dword_8135310[object->SubStateOffset];
    u32 navi = call_GetCurPETNavi_battleObject_handleMoveAlignment_81352A0();
    u32 moveIndex = call_GetCurPETNaviStatsByte_battleObject_handleMoveAlignment_81352A0(navi, moveStat);

    if (moveIndex == NO_MOVE_SELECTED) {
        return;
    }

    /* Clear the selected move if the Navi falls short of its requirement. */
    Rec_handle_move_alignment_move *move = &moveTable[moveIndex];
    u32 requirement = move->unk_18 >> 16;
    navi = call_GetCurPETNavi_battleObject_handleMoveAlignment_81352A0();
    u32 naviStat =
        call_GetCurPETNaviStatsByte_battleObject_handleMoveAlignment_81352A0(navi, NAVI_STATS_REQUIREMENT_OFFSET);
    if ((s32)requirement > (s32)naviStat) {
        call_SetCurPETNaviStatsByte_battleObject_handleMoveAlignment_81352A0(object->PetSlot, statToClear,
                                                                             NO_MOVE_SELECTED);
        return;
    }

    /* Spawn the move records and activate row alignment. */
    call_battle_spawnEStructRecordsFromTable_80465A0_battleObject_handleMoveAlignment_81352A0(spawnTable);
    object->SavedIndex = moveIndex;
    call_battle_alignRowCheck_81348DC_battleObject_handleMoveAlignment_81352A0(ALIGN_ROW_OFFSET, curX, curY, flagObject,
                                                                               ALIGN_THRESHOLD, object);
    object->StateFlags |= 1u;
}

Next battleObject_handleMoveAlignment_81352A0(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    handle_move_alignment(G(Rec_handle_move_alignment_move, R0), G(EmotionRecord, R1), R2, R3, savedR4,
                          G(SubMenu, object), savedR7);
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_setupPETNavis_8135314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_battle_setupPETNavis_8135314(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_battle_setupPETNavis_8135314(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupPETNavis_8135314(u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

AiPanelResult ai_checkPanelRangeAndAttack(u32 cellPosOffset, u32 targetX, u32 targetY, u32 index, u32 maxRange,
                                          SubMenu *obj, u32 attackParam);
/* generated wrapper: battle_aiCheckPanelRangeAndDoAttack_8134930 calls its typed function ai_checkPanelRangeAndAttack directly (C values, no guest registers) */
static inline void call_battle_aiCheckPanelRangeAndDoAttack_8134930(u32 cellPosOffset, u32 targetX, u32 targetY,
                                                                    u32 index, u32 maxRange, SubMenu *obj,
                                                                    u32 attackParam) {
    ai_checkPanelRangeAndAttack(cellPosOffset, targetX, targetY, index, maxRange, obj, attackParam);
}

enum {
    PET_NAVI_SLOT_COUNT = 2,         /* PET navi slots set up per battle object */
    PET_NAVI_NO_ENTRY = 0xFF,        /* stat byte of a slot with nothing in it */
    PET_NAVI_CELL_POS_OFFSET = 0x24, /* cell position offset for the panel-range attack */
    PET_NAVI_ATTACK_MAX_RANGE = 6    /* maximum range of the panel-range attack */
};

/* For each of the two PET navi slots, look up the current navi's stat byte for that slot.
 * If a slot has an entry:
 *   - add the upper half of the entry's word at unk_18 in recordTable to the running total,
 *   - spawn the slot's eStruct records,
 *   - store the entry index in the battle object's field for that slot,
 *   - start its AI panel-range attack,
 *   - set the slot's flag bit in the object's state flags.
 * The total is stored in the battle object at the end. */
void setup_pet_navis(Rec_setup_pet_navis_recordTable *recordTable, u32 *spawnTables, u32 attackArg1, u32 attackArg2,
                     u32 *attackParamTable, SubMenu *battleObj) {
    u32 total = 0;

    for (u32 slot = 0; slot < PET_NAVI_SLOT_COUNT; slot++) {
        u32 kind = battleObj->SubStateOffset;
        u32 statIndex = byte_81353B4[kind] + slot;

        u32 navi = call_GetCurPETNavi_battle_setupPETNavis_8135314();
        u32 entry = call_GetCurPETNaviStatsByte_battle_setupPETNavis_8135314(navi, statIndex);
        if (entry == PET_NAVI_NO_ENTRY) {
            continue;
        }

        total += recordTable[entry].unk_18 >> 16;

        call_battle_spawnEStructRecordsFromTable_80465A0_battle_setupPETNavis_8135314(spawnTables[slot]);

        /* the table gives the position of this slot's entry field within the battle object */
        u16 *slotEntry = (u16 *)((u8 *)battleObj + off_813539C[slot]);
        *slotEntry = entry;

        u32 attackParam = attackParamTable[slot];
        call_battle_aiCheckPanelRangeAndDoAttack_8134930(PET_NAVI_CELL_POS_OFFSET, attackArg1, attackArg2, slot,
                                                         PET_NAVI_ATTACK_MAX_RANGE, battleObj, attackParam);

        battleObj->StateFlags |= byte_81353A8[slot];
    }

    battleObj->AltFlag = total;
}

/* battle_setupPETNavis_8135314(r0 = record table, r1 = spawn tables, r2/r3 = attack args,
 *                              r4 = attack param table, r5 = battle object); r4-r7 preserved
 * (the callees overwrite them; the original restores them with its final pop). */
Next battle_setupPETNavis_8135314(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    setup_pet_navis(G(Rec_setup_pet_navis_recordTable, R0), G(u32, R1), R2, R3, G(u32, savedR4), G(SubMenu, savedR5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructRecordsAndPlaceSprite_81353B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_sub_81353B8(EmotionRecord *record) {
    spawn_emotion_records(record);
}

void battleObject_placeSpriteAtEntry(SubMenu *object, u32 entryOffset, u32 baseX, u32 baseY, u32 spriteArg);
/* generated wrapper: battleObject_placeSpriteAtEntryClearFlag_81349B4 calls its typed function battleObject_placeSpriteAtEntry directly (C values, no guest registers) */
static inline void call_battleObject_placeSpriteAtEntryClearFlag_81349B4(u32 entryOffset, u32 baseX, u32 baseY,
                                                                         u32 spriteArg, SubMenu *object) {
    battleObject_placeSpriteAtEntry(object, entryOffset, baseX, baseY, spriteArg);
}

enum {
    PLACED_SPRITE_ENTRY_OFFSET = 0x20 /* entry whose sprite is placed after spawning */
};

/* Spawn the E-struct records described by spawn_table, then place the sprite of
 * the entry at PLACED_SPRITE_ENTRY_OFFSET using the caller's position and sprite
 * arguments. */
static void spawn_records_and_place_sprite(EmotionRecord *spawn_table, u32 base_x, u32 base_y, u32 sprite_arg,
                                           SubMenu *submenu) {
    call_battle_spawnEStructRecordsFromTable_80465A0_sub_81353B8(spawn_table);
    call_battleObject_placeSpriteAtEntryClearFlag_81349B4(PLACED_SPRITE_ENTRY_OFFSET, base_x, base_y, sprite_arg,
                                                          submenu);
}

/* battle_spawnEStructRecordsAndPlaceSprite_81353B8(r0 = spawn table, r1..r3 = sprite args, r5 = submenu) -> nothing */
Next battle_spawnEStructRecordsAndPlaceSprite_81353B8(void) {
    spawn_records_and_place_sprite(G(EmotionRecord, R0), R1, R2, R3, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_alignRowOffsetCheckSN3_81353DC ── */
u32 battle_align_check(SubMenu *menu, u32 row_off, u32 cur_x, u32 cur_y, u32 flag_obj, u32 threshold);

/* Fixed arguments of the row-alignment check, named for the check's parameters. */
enum {
    ALIGN_CHECK_ROW_OFFSET = 0x24,
    ALIGN_CHECK_CURRENT_X = 0xA5,
    ALIGN_CHECK_CURRENT_Y = 0x28,
    ALIGN_CHECK_FLAG_OBJECT = 4,
    ALIGN_CHECK_PANEL_COLUMN = 6, /* passed as the check's threshold */
};

/* battleObject_alignRowOffsetCheckSN3_81353DC: 081353DC-081353F0 THUMB, bn6f asm36.s:11230
 * Runs the row-alignment check with fixed arguments and the panel column 6.
 * The caller's saved value and the checked object come back as they were on entry. */

align_row_offset_result battleObject_alignRowOffsetCheckSN3(u32 preserved_value, SubMenu *check_context_in) {
    u32 check_context = (uintptr_t)check_context_in;

    battle_align_check(check_context_in, ALIGN_CHECK_ROW_OFFSET, ALIGN_CHECK_CURRENT_X, ALIGN_CHECK_CURRENT_Y,
                       ALIGN_CHECK_FLAG_OBJECT, ALIGN_CHECK_PANEL_COLUMN);

    align_row_offset_result out;
    out.check_result = ALIGN_CHECK_CURRENT_Y;
    out.preserved_value = preserved_value;
    out.check_context = check_context;
    return out;
}

/* battleObject_alignRowOffsetCheckSN3_81353DC: inputs r5 lr, outputs r2 r4 r5 */
Next battleObject_alignRowOffsetCheckSN3_81353DC(void) {
    /* Set ahead of the call, so that whatever the check leaves in r2 is what the caller sees. */
    R2 = ALIGN_CHECK_CURRENT_Y;
    align_row_offset_result res = battleObject_alignRowOffsetCheckSN3(R4, G(SubMenu, R5));
    R4 = res.preserved_value;
    R5 = res.check_context;
    RETURN_TO_CALLER();
}

/* ── battle_aiRunTurnHandler_81353F0 ── */
/* Panel-range routine arguments. Their game meaning is not yet known, so they are
 * named by position. PANEL_RANGE_COUNT is the number of panels the routine checks. */
enum { PANEL_RANGE_ARG_0 = 0x24, PANEL_RANGE_ARG_1 = 0xA5, PANEL_RANGE_ARG_2 = 0x28, PANEL_RANGE_COUNT = 6 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiPanelResult ai_checkPanelRangeAndAttack(u32 cellPosOffset, u32 targetX, u32 targetY, u32 index, u32 maxRange,
                                          SubMenu *obj, u32 attackParam);
/* generated wrapper: battle_aiCheckPanelRangeAndDoAttack_8134930 calls its typed function ai_checkPanelRangeAndAttack directly (C values, no guest registers) */
static inline u32 call_battle_aiCheckPanelRangeAndDoAttack_8134930_battle_aiRunTurnHandler_81353F0(
    u32 cellPosOffset, u32 targetX, u32 targetY, u32 index, u32 maxRange, SubMenu *obj, u32 attackParam) {
    return ai_checkPanelRangeAndAttack(cellPosOffset, targetX, targetY, index, maxRange, obj, attackParam).r2;
}

/* Forwards the turn to the panel-range attack routine. The first three arguments are
 * fixed (PANEL_RANGE_ARG_0..2), then the sub-mode, the panel count and the turn argument.
 * Returns the routine's result. */
u32 battle_ai_run_turn(u32 panel_context, u32 sub_mode, SubMenu *turn_arg) {
    return call_battle_aiCheckPanelRangeAndDoAttack_8134930_battle_aiRunTurnHandler_81353F0(
        PANEL_RANGE_ARG_0, PANEL_RANGE_ARG_1, PANEL_RANGE_ARG_2, sub_mode, PANEL_RANGE_COUNT, turn_arg, panel_context);
}

/* battle_aiRunTurnHandler_81353F0 (r0 = panel context, r1 = arg, r5 = arg) -> r2.
 * r5 and r6 come back from the callee unchanged, so they need no handling here. */
Next battle_aiRunTurnHandler_81353F0(void) {
    /* register form: the callee wrapper overwrites r4 and r7 with its own arguments,
     * but the original restores them with pop, so the entry values are kept and written back. */
    u32 entry_r4 = R4;
    u32 entry_r7 = R7;
    R2 = battle_ai_run_turn(R0, R1, G(SubMenu, R5));
    R4 = entry_r4;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── moveRowToTargetIndex_8135404 ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum {
    ROW_NONE = 0xFFFF,     /* no row under the cursor / no marked row */
    ROW_BYTES = 0x20,      /* one list row is 8 words */
    WINDOW_ROWS = 7,       /* rows from the scroll top that need no scrolling */
    MAX_SCROLL_TOP = 0x17, /* furthest the list scrolls down */
    ROW_AT_MAX_SCROLL = 6  /* on-screen row used once the scroll is capped */
};

/* Address of list row `index`. */
static u32 row_address(u32 index) {
    return A_word_202A020 + ROW_BYTES * index;
}

/* Move the row under the cursor next to the target row, shifting the rows in
 * between by one, keep the marked index on its row, and update the on-screen
 * cursor row and scroll position. Returns the size left by the last row copy,
 * or the scroll window's end once that was computed; with no row under the
 * cursor, returns `unchanged_result`. `preserved_word` is handed through the
 * row copies. */
u32 update_history(SubMenu *menu, u32 unchanged_result, u32 preserved_word) {
    u32 cursor = menu->HistoryCursor;
    if (cursor == ROW_NONE) {
        return unchanged_result;
    }

    /* Save the cursor row in the scratch buffer. */
    u32 copy_size =
        copy_by_eight_words_CopyByEightWords(row_address(cursor), A_unk_203768C, ROW_BYTES, preserved_word).size;
    u32 target = menu->PendingOperation;
    u32 new_cursor;

    if ((s32)target < (s32)cursor) {
        /* The cursor row goes to target + 1. */
        u32 row = cursor;
        u32 stop = target + 1;
        while (row != stop) {
            copy_size =
                copy_by_eight_words_CopyByEightWords(row_address(row - 1), row_address(row), ROW_BYTES, preserved_word)
                    .size;
            row--;
        }
        copy_size =
            copy_by_eight_words_CopyByEightWords(A_unk_203768C, row_address(row), ROW_BYTES, preserved_word).size;

        /* Keep the marker on its row when it lies inside the moved range. */
        u32 marker = menu->SavedIndex;
        if (marker != ROW_NONE && (s32)marker >= (s32)target && (s32)marker <= (s32)cursor) {
            menu->SavedIndex = marker + 1;
        }

        new_cursor = target + 1;
    } else {
        /* The cursor row goes to the target row. */
        u32 row = cursor;
        do {
            copy_size =
                copy_by_eight_words_CopyByEightWords(row_address(row + 1), row_address(row), ROW_BYTES, preserved_word)
                    .size;
            row++;
        } while ((s32)target > (s32)row);
        copy_size =
            copy_by_eight_words_CopyByEightWords(A_unk_203768C, row_address(row), ROW_BYTES, preserved_word).size;

        u32 marker = menu->SavedIndex;
        if (marker != ROW_NONE && (s32)marker >= (s32)cursor && (s32)marker <= (s32)target) {
            menu->SavedIndex = marker - 1;
        }
        menu->PendingOperation = target - 1;

        new_cursor = target;
    }
    menu->HistoryCursor = new_cursor;

    u32 result = copy_size;
    u32 scroll_top = menu->CursorB;
    if ((s32)new_cursor > (s32)scroll_top) {
        result = scroll_top + WINDOW_ROWS;
        if ((s32)new_cursor < (s32)result) {
            /* Still in the window: only the on-screen cursor row changes. */
            menu->CursorA = new_cursor - scroll_top;
            return result;
        }
    }

    /* Outside the window: scroll so the cursor is one row down, or further down
     * once the scroll position is at its cap. */
    u32 screen_row = 1;
    u32 new_scroll_top = new_cursor - 1;
    if ((s32)new_scroll_top > MAX_SCROLL_TOP) {
        screen_row = ROW_AT_MAX_SCROLL;
        new_scroll_top = MAX_SCROLL_TOP;
    }
    menu->CursorB = new_scroll_top;
    menu->CursorA = screen_row;
    return result;
}

/* moveRowToTargetIndex_8135404(r5 = submenu, r2 = entry r2) -> r2.
 * r3 is put back after the row copies; r4 and r5 are left untouched. */
Next moveRowToTargetIndex_8135404(void) {
    u32 preserved_word = R3;
    R2 = update_history(G(SubMenu, R5), R2, preserved_word);
    R3 = preserved_word;
    RETURN_TO_CALLER();
}

/* ── battle_CheckSpawnLimit_8135500 ── */
/* battle_CheckSpawnLimit_8135500: Count the entries of the 30-entry array whose alliance matches a
 * given value, bucketed by HP tier, then check whether the current object's tier bucket
 * would exceed the per-tier spawn limit.
 *
 * Each entry of word_202A020 is 0x20 bytes:
 *   packed_alliance (u16): alliance ID stored in bits 7..15
 *   packed_hp_tier (u32): HP stored in bits 16..31 (tier category)
 * The current object has its own tier byte in CurState.
 *
 * Buckets go from the lowest HP tier to the highest; higher buckets have lower limits.
 *
 * Returns:
 *   exceeded: 1 if the limit is reached, 0 otherwise
 *   count:    the capped limit (exceeded), or the new count with this object added
 *   bucket:   the overflowing bucket (exceeded), or the caller's bucket unchanged
 */

enum { SPAWN_ENTRY_COUNT = 30, SPAWN_ALLIANCE_SHIFT = 7, SPAWN_HP_TIER_SHIFT = 16 };

/* HP tier buckets, lowest tier first */
enum {
    SPAWN_BUCKET0 = 0,
    SPAWN_BUCKET1 = 1,
    SPAWN_BUCKET2 = 2,
    SPAWN_BUCKET3 = 3,
    SPAWN_BUCKET4 = 4,
    SPAWN_TIER_COUNT = 5
};

/* Spawn limit of each bucket */
enum {
    SPAWN_BUCKET0_LIMIT = 5,
    SPAWN_BUCKET1_LIMIT = 4,
    SPAWN_BUCKET2_LIMIT = 3,
    SPAWN_BUCKET3_LIMIT = 2,
    SPAWN_BUCKET4_LIMIT = 1
};

/* One 0x20-byte entry of word_202A020, layout as this function uses it */
typedef struct {
    u8 pad_00[0x18];
    u32 packed_hp_tier;
    u16 packed_alliance;
    u8 pad_1E[2];
} SpawnLimitEntry;

TierResult check_tier_limit(BattleObject *current_object, u32 alliance_id, u32 caller_bucket) {
    /* Per-bucket counts of matching entries, and the spawn limit of each bucket */
    u32 bucket_counts[SPAWN_TIER_COUNT] = {0};
    const u32 tier_limits[SPAWN_TIER_COUNT] = {SPAWN_BUCKET0_LIMIT, SPAWN_BUCKET1_LIMIT, SPAWN_BUCKET2_LIMIT,
                                               SPAWN_BUCKET3_LIMIT, SPAWN_BUCKET4_LIMIT};

    const SpawnLimitEntry *entries = (const SpawnLimitEntry *)word_202A020;
    for (u32 i = 0; i < SPAWN_ENTRY_COUNT; i++) {
        const SpawnLimitEntry *entry = &entries[i];

        u32 entry_alliance = entry->packed_alliance >> SPAWN_ALLIANCE_SHIFT;
        if (entry_alliance != alliance_id) {
            continue;
        }

        u32 entry_hp_tier = entry->packed_hp_tier >> SPAWN_HP_TIER_SHIFT;

        if (entry_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET0_MAX) {
            bucket_counts[SPAWN_BUCKET0]++;
        } else if (entry_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET1_MAX) {
            bucket_counts[SPAWN_BUCKET1]++;
        } else if (entry_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET2_MAX) {
            bucket_counts[SPAWN_BUCKET2]++;
        } else if (entry_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET3_MAX) {
            bucket_counts[SPAWN_BUCKET3]++;
        } else {
            bucket_counts[SPAWN_BUCKET4]++;
        }
    }

    /* Bucket of the current object, from its tier byte */
    u32 current_hp_tier = current_object->CurState;
    u32 current_bucket;
    if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET0_MAX) {
        current_bucket = SPAWN_BUCKET0;
    } else if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET1_MAX) {
        current_bucket = SPAWN_BUCKET1;
    } else if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET2_MAX) {
        current_bucket = SPAWN_BUCKET2;
    } else if (current_hp_tier <= BATTLE_OBJECT_CUR_STATE_HP_TIER_BUCKET3_MAX) {
        current_bucket = SPAWN_BUCKET3;
    } else {
        current_bucket = SPAWN_BUCKET4;
    }

    /* Check whether adding the current object would exceed its bucket's limit */
    u32 new_count = bucket_counts[current_bucket] + 1;
    TierResult result;
    if (new_count > tier_limits[current_bucket]) {
        /* Limit reached: report the capped count and the overflowing bucket */
        result.exceeded = 1;
        result.count = tier_limits[current_bucket];
        result.bucket = current_bucket;
    } else {
        /* Room available: report the new count; the caller's bucket passes through */
        result.exceeded = 0;
        result.count = new_count;
        result.bucket = caller_bucket;
    }
    return result;
}

/* battle_CheckSpawnLimit_8135500(current object, alliance ID, caller bucket)
 *   -> exceeded flag, count, bucket */
Next battle_CheckSpawnLimit_8135500(void) {
    TierResult res = check_tier_limit(G(BattleObject, R0), R1, R2);
    R0 = res.exceeded;
    R1 = res.count;
    R2 = res.bucket;
    RETURN_TO_CALLER();
}

/* ── submenu_isOpen_81355D8 ── */
/* Submenu state byte value that the original compares against (0x20). */
#define SUBMENU_STATE_0X20 0x20

/* Returns 0 when sSubmenu holds 0x20, otherwise 1. The Z flag that the
 * caller sees is set exactly when this returns 0. */
u32 submenu_state_not_0x20(void) {
    u8 state = sSubmenu.idx_00;
    if (state == SUBMENU_STATE_0X20) {
        return 0;
    }
    return 1;
}

/* submenu_isOpen_81355D8(lr) -> flags nz (r1 is clobbered, so only nz is set) */
Next submenu_isOpen_81355D8(void) {
    u32 result = submenu_state_not_0x20();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── registerBattleStartScript_81355EC ── */
void setup_pet_navis(Rec_setup_pet_navis_recordTable *recordTable, u32 *spawnTables, u32 attackArg1, u32 attackArg2,
                     u32 *attackParamTable, SubMenu *battleObj);

enum { BATTLE_START_ATTACK_ARG1 = 0xA5, BATTLE_START_ATTACK_ARG2 = 0x28 };

/* Set up the PET navis with the battle-start tables. */
static void register_battle_start_script(SubMenu *menu) {
    setup_pet_navis((Rec_setup_pet_navis_recordTable *)(uintptr_t)A_word_202A020, (u32 *)(uintptr_t)A_off_8135604,
                    BATTLE_START_ATTACK_ARG1, BATTLE_START_ATTACK_ARG2, (u32 *)(uintptr_t)A_byte_8135610, menu);
}

/* registerBattleStartScript_81355EC(r5 = menu object); r4-r7 are preserved */
Next registerBattleStartScript_81355EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    register_battle_start_script(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_getUnk02 ── */
/* Returns sSubmenu.unk_02 (the byte at sSubmenu + 0x02), zero-extended. */
u32 submenu_get_unk02(void) {
    return sSubmenu.JumpOffset02;
}

/* submenu_getUnk02(-> r0) */
Next submenu_getUnk02(void) {
    R0 = submenu_get_unk02();
    RETURN_TO_CALLER();
}
