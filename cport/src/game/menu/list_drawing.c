/*
 * menu/list_drawing.c
 * Drawing helpers for lists in menus: backgrounds, numbers, names and character tables.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── copyData_803B216 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B216(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B216(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B216(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B216(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

void blit_tile_table_entry(u32 index);

enum { INITIAL_BG_TILE_ENTRY_COUNT = 3 };

/* Clear VRAM and the GFX buffers, copy the init reference table into place,
 * then blit background tile table entries 0 through 2. */
void load_initial_graphics(void) {
    call_zeroFillVRAM_copyData_803B216();
    call_ZeroFillGFX30025c0_copyData_803B216();
    call_copyMemory_8001850_copyData_803B216();

    /* initRefs table: pairs of (source, destination, size) read by the decompressor */
    call_decompAndCopyData_copyData_803B216(A_initRefs_803B244);

    for (u32 entry = 0; entry < INITIAL_BG_TILE_ENTRY_COUNT; entry++) {
        blit_tile_table_entry(entry);
    }
}

/* copyData_803B216(r10 = toolkit) -> r4 r5 (preserved) */
Next copyData_803B216(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_lr = LR;
    load_initial_graphics();
    R4 = saved_r4;
    R5 = saved_r5;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── copyData_803B2E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B2E4(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B2E4(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B2E4(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B2E4(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

void blit_tile_table_entry(u32 index);

/* BG tile-table entries blitted during this initialisation. */
enum { INIT_TILE_TABLE_ENTRY_FIRST = 4, INIT_TILE_TABLE_ENTRY_SECOND = 5 };

/* Reset the display and graphics memory, then load the init data table
 * and blit two BG tile-table entries. Clears the byte at obj+0x18.
 * Returns obj unchanged. */
Rec_copy_init_data_obj *copy_init_data_copyData_803B2E4(Rec_copy_init_data_obj *obj) {
    call_zeroFillVRAM_copyData_803B2E4();
    call_ZeroFillGFX30025c0_copyData_803B2E4();
    call_copyMemory_8001850_copyData_803B2E4();

    /* Decompress and copy each entry of the init reference table. */
    call_decompAndCopyData_copyData_803B2E4(A_initRefs_803B310);

    blit_tile_table_entry(INIT_TILE_TABLE_ENTRY_FIRST);
    blit_tile_table_entry(INIT_TILE_TABLE_ENTRY_SECOND);

    obj->unk_18 = 0;
    return obj;
}

/* copyData_803B2E4(r5 = obj) -> r5 */
Next copyData_803B2E4(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    R5 = (u32)(uintptr_t)copy_init_data_copyData_803B2E4(G(Rec_copy_init_data_obj, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── copyData_803B3C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B3C8(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B3C8(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B3C8(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B3C8(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

BgCopyResult blit_table_entry_tiles(u32 index);
/* generated wrapper: toolkit_blitBgTileTableEntry_803B91C calls its typed function blit_table_entry_tiles directly (C values, no guest registers) */
static inline void call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B3C8(u32 index) {
    blit_table_entry_tiles(index);
}

enum {
    BG1_SCROLL_X_ALT_DECREASE = 2,
    BG_SCROLL_Y2_DECREASE = 4,
    BG2_SCROLL_X_DECREASE = 4,
    BG3_SCROLL_Y_DECREASE = 2,
    INIT_BG_TILE_ENTRY = 3 /* background tile table entry blitted after loading */
};

/* Reset the VRAM/GFX state, load the initial graphics set, then move back four
 * render-info scroll fields and blit the initial background tile table entry. */
void copy_init_data_copyData_803B3C8(void) {
    call_zeroFillVRAM_copyData_803B3C8();
    call_ZeroFillGFX30025c0_copyData_803B3C8();
    call_copyMemory_8001850_copyData_803B3C8();

    call_decompAndCopyData_copyData_803B3C8(A_initRefs_803B404);

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BGScrollY2 -= BG_SCROLL_Y2_DECREASE;
    renderInfo->BG1ScrollXAlt -= BG1_SCROLL_X_ALT_DECREASE;
    renderInfo->BG3ScrollY -= BG3_SCROLL_Y_DECREASE;
    renderInfo->BG2ScrollX -= BG2_SCROLL_X_DECREASE;

    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B3C8(INIT_BG_TILE_ENTRY);
}

/* copyData_803B3C8: reload the initial graphics; it produces no results of its own. */
Next copyData_803B3C8(void) {
    copy_init_data_copyData_803B3C8();
    RETURN_TO_CALLER();
}

/* ── copyData_803B45C ── */
/* BG tile-table entries blitted once the UI graphics are loaded. */
enum { UI_BG_TILE_ENTRY_FIRST = 7, UI_BG_TILE_ENTRY_SECOND, UI_BG_TILE_ENTRY_THIRD, UI_BG_TILE_ENTRY_LAST };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_803B45C(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_803B45C(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_803B45C(void) {
    copy_init_data_blocks();
}

CopyListResult process_copy_list(const CopyListEntry *entry);
/* generated wrapper: decompAndCopyData calls its typed function process_copy_list directly (C values, no guest registers) */
static inline void call_decompAndCopyData_copyData_803B45C(u32 entry) {
    process_copy_list(G(CopyListEntry, entry));
}

void blit_tile_table_entry(u32 index);
/* generated wrapper: toolkit_blitBgTileTableEntry_803B91C calls its typed function blit_tile_table_entry directly (C values, no guest registers) */
static inline void call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(u32 index) {
    blit_tile_table_entry(index);
}

/* Reset VRAM and graphics buffers, then load the title/UI tile and sprite data
 * and blit the four UI background tile-table entries. */
void load_ui_graphics_data(void) {
    call_zeroFillVRAM_copyData_803B45C();
    call_ZeroFillGFX30025c0_copyData_803B45C();
    call_copyMemory_8001850_copyData_803B45C();

    /* Init table: { source, VRAM/WRAM destination, size } records */
    call_decompAndCopyData_copyData_803B45C(A_initRefs_803B490);

    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_FIRST);
    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_SECOND);
    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_THIRD);
    call_toolkit_blitBgTileTableEntry_803B91C_copyData_803B45C(UI_BG_TILE_ENTRY_LAST);
}

/* copyData_803B45C(): the original pushes r4-r7 and pops them back on return,
 * so the caller sees those registers unchanged. */
Next copyData_803B45C(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    load_ui_graphics_data();
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── t3_loadToolkitBgTile10 ── */
void blit_tile_table_entry(u32 index);

enum {
    TOOLKIT_BG_TILE_ENTRY = 10, /* BG tile table entry this loader copies */
};

/* t3_loadToolkitBgTile10: 0803B518-0803B522 THUMB, bn6f asm03_1_1.s:5767.
 * Loads BG tile table entry 10 into the toolkit's BG tile ID blit buffer. */
void load_toolkit_bg_tile_entry_10(void) {
    blit_tile_table_entry(TOOLKIT_BG_TILE_ENTRY);
}

/* t3_loadToolkitBgTile10(void) -> returns to LR. */
Next t3_loadToolkitBgTile10(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_lr = LR;
    load_toolkit_bg_tile_entry_10();
    R4 = saved_r4;
    R5 = saved_r5;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── sub_803B522 ── */
enum {
    NARROW_TEXT_FIRST = 10, /* texts from here on use the narrow glyph widths */
    TEXT_COLOUR_SHIFT_sub_803B522 = 16
};

/* Draw a text of the battle screens: put its parameters where its commands read them, then draw the archive entry that
 * the table gives for it. */
TextDrawn run_script_entry(u32 index, u32 param_0, u32 param_1, u32 param_2, u32 param_3) {
    S200A220 *state = eToolkit.Unk200a220_Ptr;
    state->Unk_08 = param_0;
    state->Unk_0c = param_1;
    state->Unk_10 = param_2;
    state->Unk_14 = param_3;

    const Rec_byte_803B574 *entry = &byte_803B574[index];
    TextDrawing text = {
        .archive = TextScript87E36F8,
        .entry = entry->unk_00 | (entry->unk_03 << TEXT_COLOUR_SHIFT_sub_803B522),
        .bitmap = (u8 *)(uintptr_t)entry->unk_04,
        .vram_dest = entry->unk_0C,
        .columns = entry->unk_01,
        .rows = entry->unk_02,
        .glyphs = chatboxFontGlyphTiles_86ACD60,
        .tiles = (Rec_copy_tile_dest *)(uintptr_t)entry->unk_08,
    };
    return (s32)index < NARROW_TEXT_FIRST ? draw_archive_text(&text) : draw_narrow_text(&text);
}

/* sub_803B522(r0 = text, r1, r2, r3, r8 = its parameters) -> r1 to r3 = what drawing leaves */
Next sub_803B522(void) {
    TextDrawn drawn = run_script_entry(R0, R1, R2, R3, R8);
    R1 = A_byte_200A220;
    R2 = drawn.tile_bytes;
    R3 = drawn.queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_loadBackgroundTileBlockByIndex_803B674 ── */
void fill_oam_tile_stripes(u16 *dest, u32 tile, u32 palette, u32 pairs, u32 rows);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    /* each pair and each row index of the stripe fill covers two tiles of the background */
    TILES_PER_STRIPE_STEP = 2
};

/* Build the tile-id list of one background in unk_2030A00, then copy it into
 * the background's 32x32 tile block. Returns what the copy reports. */
CopyTilesResult build_and_copy_background_tile_block(u32 index) {
    /* descriptor: first tile id, palette, size in stripe steps, position and target tile block */
    const Rec_byte_803B6AC *desc = &byte_803B6AC[index];
    /* tile id buffer in RAM */
    u16 *tile_ids = unk_2030A00;

    fill_oam_tile_stripes(tile_ids, desc->unk_00, desc->unk_02, desc->unk_03, desc->unk_04);

    u32 start_col = desc->unk_05;
    u32 start_row = desc->unk_06;
    u32 tile_block = desc->unk_07;

    /* the size is read from the table again, after the tile ids were built */
    u32 width = desc->unk_03 * TILES_PER_STRIPE_STEP;
    u32 height = desc->unk_04 * TILES_PER_STRIPE_STEP;

    return copy_background_tile_block(start_col, start_row, tile_block, tile_ids, width, height);
}

/* Load the 32x32 background tile block of one background descriptor. */
void load_background_tile_block(u32 index) {
    build_and_copy_background_tile_block(index);
}

/* battle_loadBackgroundTileBlockByIndex_803B674(r0 = background descriptor index)
 * r1-r3 are left as the tile copy leaves them; r4 and r5 keep the caller's values. */
Next battle_loadBackgroundTileBlockByIndex_803B674(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CopyTilesResult copy = build_and_copy_background_tile_block(R0);
    R1 = copy.row;
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_drawGlyphString ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_lookup_byte(u32 index);
/* generated wrapper: chatbox_8045ED0 calls its typed function chatbox_lookup_byte directly (C values, no guest registers) */
static inline u32 call_chatbox_8045ED0(u32 index) {
    return chatbox_lookup_byte(index);
}

/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline void call_sprite_queueOamEntryThunk_802FE28_sprite_drawGlyphString(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* sprite_drawGlyphString(r0 = start x, r1 = y, r2 = palette bank, r3 = text pointer,
 * r4 = max characters). Draws a zero-terminated string of font glyphs as OAM entries,
 * advancing the pen x by each glyph's width.
 *
 * register form: the original saves r4-r7 and lr in a 20-byte block, then keeps its
 * arguments in a 12-byte frame below that. The callees push their own scratch data
 * below SP, so the frame has to sit at the same addresses and hold the same words for
 * guest memory to match. This function therefore moves SP itself. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void draw_glyph_string(u32 start_x, u32 y, u32 palette, u32 text_ptr, u32 max_chars, u32 saved_r5, u32 saved_r6,
                       u32 saved_r7, u32 saved_lr) {
    u32 kept_r4 = R4;
    const u32 oam_base = 0x40001000;
    const u32 attr2_base = (palette << 12) | 0x420;
    u32 pen_x = start_x;

    /* push {r4-r7,lr}: save the caller's registers at the top of the frame. */
    SP -= 20;
    ST32(SP, max_chars);
    ST32(SP + 4, saved_r5);
    ST32(SP + 8, saved_r6);
    ST32(SP + 12, saved_r7);
    ST32(SP + 16, saved_lr);

    /* sub sp, #12: the frame holds the pen x, the y coordinate and the attr2 base. */
    SP -= 12;
    ST32(SP, start_x);
    ST32(SP + 4, y);
    ST32(SP + 8, attr2_base);

    for (s32 left = (s32)max_chars; left >= 1; left--) {
        u32 ch = LD8(text_ptr);
        if (ch == 0) {
            break;
        }

        /* Font index for this character, and the width of that glyph's cell. */
        u32 glyph = LD8(A_byte_80391A8 + ch);
        u32 width = LD8(A_byte_2027200 + 2 + (glyph << 3));

        /* Place the glyph at the current pen position, then advance the pen by its width. */
        u32 cell_x = pen_x;
        u32 advance = call_chatbox_8045ED0(width);
        pen_x += advance;
        ST32(SP, pen_x);

        u32 attr0 = (cell_x << 16) | y | oam_base;
        u32 attr2 = attr2_base + (glyph << 2);
        call_sprite_queueOamEntryThunk_802FE28_sprite_drawGlyphString(attr0, attr2, 2, 7);

        text_ptr++;
    }

    /* add sp, #12 and pop {r4-r7,pc}: drop the frame and the saved registers. */
    SP += 32;
    R4 = kept_r4;
}

/* sprite_drawGlyphString: no results written. The original's pop restores r4-r7, and
 * r3 is left by the last callee, so the adapter writes no outputs. */
Next sprite_drawGlyphString(void) {
    draw_glyph_string(R0, R1, R2, R3, R4, R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── sprite_drawTwoBcdNumbers3Digit ── */
CounterPair clamp_counter_pair_999(void);
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
void queue_oam_entry_hflip_pal12(u32 xHalf, u32 attrLow, u32 tileIndex);

enum {
    BCD_DIGIT_MASK = 0xF,
    COUNTER_DIGITS_Y = 0x50,
    COUNTER_DIGIT_SPACING = 8,
    TENS_X_OFFSET = COUNTER_DIGIT_SPACING,
    ONES_X_OFFSET = COUNTER_DIGIT_SPACING + COUNTER_DIGIT_SPACING,
    FIRST_COUNTER_X = 0x68,
    SECOND_COUNTER_X = 0x94,
};

/* Draw a 3-digit BCD number starting at screen x. Leading zeros are skipped;
 * the ones digit is always drawn. */
static void draw_bcd_3_digits(u32 bcd, u32 x) {
    u32 hundreds = (bcd >> 8) & BCD_DIGIT_MASK;
    u32 tens = (bcd >> 4) & BCD_DIGIT_MASK;
    u32 ones = bcd & BCD_DIGIT_MASK;

    if (hundreds != 0) {
        queue_oam_entry_hflip_pal12(x, COUNTER_DIGITS_Y, hundreds);
    }
    if (hundreds + tens != 0) {
        queue_oam_entry_hflip_pal12(x + TENS_X_OFFSET, COUNTER_DIGITS_Y, tens);
    }
    queue_oam_entry_hflip_pal12(x + ONES_X_OFFSET, COUNTER_DIGITS_Y, ones);
}

/* Draw both counters of the clamped (max 999) counter pair side by side.
 * The pair is re-read before drawing the second one, as the original does.
 * Only the packed digits of the BCD conversion are used, so its two
 * pass-through arguments are zero. */
void draw_counter_pair(void) {
    u32 first = clamp_counter_pair_999().first;
    draw_bcd_3_digits(bcd_convert_memory_bcdConvert(first, 0, 0).packed_digits, FIRST_COUNTER_X);

    u32 second = clamp_counter_pair_999().second;
    draw_bcd_3_digits(bcd_convert_memory_bcdConvert(second, 0, 0).packed_digits, SECOND_COUNTER_X);
}

/* sprite_drawTwoBcdNumbers3Digit: draw the two counters as digit sprites on one row. */
Next sprite_drawTwoBcdNumbers3Digit(void) {
    draw_counter_pair();
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryHflipPal12 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    HFLIP_PAL12_ATTR_FLAGS = 0x9000, /* flag bits merged into the low half of the attribute word */
    PAL12_BASE_ATTR2 = 0xC080,       /* palette 12, first tile of the set */
};

/* sprite_queueOamEntryHflipPal12: queues one OAM entry with horizontal flip and palette 12.
 * The X position goes in the high half of the attribute word, the other attributes in the low half.
 * Each tile index step advances two tiles from the base. */
void queue_oam_entry_hflip_pal12(u32 xHalf, u32 attrLow, u32 tileIndex) {
    u32 attr01 = (xHalf << 16) | attrLow | HFLIP_PAL12_ATTR_FLAGS;
    u32 attr2 = PAL12_BASE_ATTR2 + (tileIndex << 1);
    queue_sprite_oam_entry(attr01, attr2, 0, 0);
}

/* sprite_queueOamEntryHflipPal12(r0 = xHalf, r1 = attrLow, r2 = tileIndex) */
Next sprite_queueOamEntryHflipPal12(void) {
    queue_oam_entry_hflip_pal12(R0, R1, R2);
    R2 = 0; /* the original leaves the layer argument here */
    RETURN_TO_CALLER();
}

/* ── toolkit_blitBgTileTableEntry_803B91C ── */
BgCopyResult copy_tile_block(u32 tileX, u32 tileY, u32 layer, u16 *src, u32 width, u32 rows);

/* Look up the table entry for `index` and blit its rectangle of BG tile ids into one of
 * the toolkit's BG tile-id blocks. Returns what the blit leaves behind. */
BgCopyResult blit_table_entry_tiles(u32 index) {
    const Rec_off_803B93C *entry = &off_803B93C[index];

    u32 tileX = entry->unk_05;
    u32 tileY = entry->unk_06;
    u32 layer = entry->unk_04;
    u32 width = entry->unk_07;
    u32 rows = entry->unk_08;
    u16 *tileIds = entry->unk_00;

    return copy_tile_block(tileX, tileY, layer, tileIds, width, rows);
}

/* The same blit for callers that do not use its result. */
void blit_tile_table_entry(u32 index) {
    blit_table_entry_tiles(index);
}

Next toolkit_blitBgTileTableEntry_803B91C(void) {
    BgCopyResult res = blit_table_entry_tiles(R0);
    R2 = res.col_reset;
    RETURN_TO_CALLER();
}

/* ── sprite_drawFiveDigitNumber_803B9C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert_sub_803B9C0(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sub_803B9C0(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    DIGIT_ATTR0_FLAGS = 0x1000, /* added to the packed position: OBJ mosaic bit */
    DIGIT_ATTR2_BASE = 0x414,   /* tile of digit 0, with priority 1 */
    PALETTE_SHIFT = 12,
    DIGIT_COUNT = 5,
    DIGIT_SPACING = 7, /* pixels between neighbouring digits */
    DIGIT_BITS = 4,    /* one packed BCD digit */
    DIGIT_MASK = 0xF,
    DIGIT_OAM_LAYER = 2,
    DIGIT_OAM_ORDER = 7
};

/* draw_bcd_number: draws the low five decimal digits of a number (leading zeros included)
 * as one OAM sprite each, least significant digit first, from right to left.
 * The two saved values are handed back unchanged. */
SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 saved_first, u32 saved_second) {
    /* posHi is the x of the leftmost digit (top half), posLo is the y. */
    u32 position_base = DIGIT_ATTR0_FLAGS + ((posHi << 16) | posLo);
    /* tileHi is the palette bank. */
    u32 tile_base = DIGIT_ATTR2_BASE | (tileHi << PALETTE_SHIFT);
    u32 digits = call_memory_bcdConvert_sub_803B9C0(value);
    s32 x_offset = (DIGIT_COUNT - 1) * DIGIT_SPACING;

    do {
        u32 digit = digits & DIGIT_MASK;
        call_sprite_queueOamEntryThunk_802FE28_sub_803B9C0(position_base + (x_offset << 16), tile_base + digit,
                                                           DIGIT_OAM_LAYER, DIGIT_OAM_ORDER);
        digits >>= DIGIT_BITS;
        x_offset -= DIGIT_SPACING;
    } while (x_offset >= 0);

    SavedRegs_sub_803B9C0 out = {saved_first, saved_second};
    return out;
}

/* sprite_drawFiveDigitNumber_803B9C0(r0 = pos hi, r1 = pos lo, r2 = tile hi, r3 = value) -> r5, r6 unchanged */
Next sprite_drawFiveDigitNumber_803B9C0(void) {
    SavedRegs_sub_803B9C0 out = draw_bcd_number(R0, R1, R2, R3, R5, R6);
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryAt ── */
SavedRegs_sub_803B9C0 draw_bcd_number(u32 posHi, u32 posLo, u32 tileHi, u32 value, u32 saved_first, u32 saved_second);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* sprite_queueOamEntryAt: 0803BA00-0803BA28 THUMB */

enum {
    ICON_OFFSET_X = 12,        /* the icon sits this far left of the number */
    ICON_ATTR01_BITS = 0x5000, /* fixed attribute bits of the icon */
    ICON_ATTR2 = 0x41E,        /* fixed tile and priority of the icon */
    ICON_LAYER = 2,
    ICON_LIST_POSITION = 7
};

/* The arguments the icon's OAM entry was queued with, apart from its position. */

/* Draw a five-digit number at (x, y), then queue its icon 12 pixels to the left.
 * The X position goes in the high half-word of the entry and Y in the low half. */
QueuedIcon queue_oam_entry_at(u32 x, u32 y, u32 digit_tile_hi, u32 number, u32 saved_first, u32 saved_second) {
    draw_bcd_number(x, y, digit_tile_hi, number, saved_first, saved_second);

    u32 attr01 = ((x - ICON_OFFSET_X) << 16) | y | ICON_ATTR01_BITS;
    queue_sprite_oam_entry(attr01, ICON_ATTR2, ICON_LAYER, ICON_LIST_POSITION);

    return (QueuedIcon){ICON_ATTR2, ICON_LAYER, ICON_LIST_POSITION};
}

Next sprite_queueOamEntryAt(void) {
    u32 saved_first = R5, saved_second = R6;
    QueuedIcon icon = queue_oam_entry_at(R0, R1, R2, R3, saved_first, saved_second);
    R2 = icon.layer;
    R3 = icon.order;
    R5 = saved_first;
    R6 = saved_second;
    RETURN_TO_CALLER();
}

/* ── list_loadTwoListsAndCounts_803BA28 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
u32 count_entries_to_end_marker(const u8 *entry);

enum {
    LIST_BYTES = 0x20,   /* size of each copied list */
    LIST_ENTRY_SIZE = 2, /* the lists hold halfword entries */
    LIST_B_OFFSET = 0x90 /* position of the second list in the record */
};

/* layout of the shared buffer as this function uses it */
typedef struct {
    u8 pad_00[8];
    u8 ListA[LIST_BYTES];
    u8 ListB[LIST_BYTES];
} SharedListBuffer;

/* what the list refresh leaves behind for the adapter */

/* Copy two lists from the shared buffer into the record, then store the number
 * of entries before each list's end marker in the record's count bytes. */
ListRefreshResult load_two_lists(ListRecord *address) {
    const SharedListBuffer *shared = (const SharedListBuffer *)&word_2006770;
    ListRecord *record = address;

    copy_bytes_backward(shared->ListA, record->ListA, LIST_BYTES);
    copy_bytes_backward(shared->ListB, record->ListB, LIST_BYTES);

    record->ListACount = count_entries_to_end_marker(record->ListA);

    u32 list_b_count = count_entries_to_end_marker(record->ListB);
    record->ListBCount = list_b_count;

    /* the copy counts its length down to zero */
    return (ListRefreshResult){LIST_B_OFFSET, 0, (uintptr_t)address + LIST_B_OFFSET + list_b_count * LIST_ENTRY_SIZE};
}

void refresh_record_lists(ListRecord *record) {
    load_two_lists(record);
}

/* list_loadTwoListsAndCounts_803BA28(r5 = record) -> r1, r2, r3 */
Next list_loadTwoListsAndCounts_803BA28(void) {
    ListRefreshResult result = load_two_lists(G(ListRecord, R5));
    R1 = result.last_list_offset;
    R2 = result.bytes_left;
    R3 = result.end_marker_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_copyScriptExpandEndMarkersSet30_803BA64 ── */
u32 expand_script_end_markers(u8 *base, u32 srcOffset, u32 destOffset, u32 byteCount, u32 countOffset);

/* Where this caller copies the chatbox script block from and to, and how much. */
enum {
    SCRIPT_COPY_SRC_OFFSET = 0x30,
    SCRIPT_COPY_DEST_OFFSET = 0x50,
    SCRIPT_COPY_BYTE_COUNT = 0x20,
    SCRIPT_COPY_COUNT_OFFSET = 0x10,
};

/* Copies the fixed block of chatbox script within the script buffer, expanding
 * its end markers. Besides the expansion's result it hands back what the
 * expansion leaves behind (nothing left to process, and the marker byte it
 * looked for), plus the unchanged script buffer address. */
sub_803BA64_result copy_chatbox_script_standard_frame(u8 *script) {
    u32 expandResult = expand_script_end_markers(script, SCRIPT_COPY_SRC_OFFSET, SCRIPT_COPY_DEST_OFFSET,
                                                 SCRIPT_COPY_BYTE_COUNT, SCRIPT_COPY_COUNT_OFFSET);
    sub_803BA64_result out = {expandResult, 0, script[SCRIPT_COPY_SRC_OFFSET], (uintptr_t)script};
    return out;
}

/* chatbox_copyScriptExpandEndMarkersSet30_803BA64(r5 = r5) -> r1 r2 r3 r5 */
Next chatbox_copyScriptExpandEndMarkersSet30_803BA64(void) {
    sub_803BA64_result res = copy_chatbox_script_standard_frame(G(u8, R5));
    R1 = res.first_left;
    R2 = res.second_left;
    R3 = res.third_left;
    R5 = res.object;
    RETURN_TO_CALLER();
}

/* ── chatbox_copyScriptExpandEndMarkersSet90_803BA74 ── */
/* The fixed offsets and size this script copy uses, relative to the chatbox buffer. */
enum {
    END_MARKER_SCRIPT_SRC_OFFSET = 0x90,
    END_MARKER_SCRIPT_DEST_OFFSET = 0xB0,
    END_MARKER_SCRIPT_BYTE_COUNT = 0x20,
    END_MARKER_SCRIPT_COUNT_OFFSET = 0x11 /* where the buffer keeps the count that bounds the expansion */
};

ExpandMarkersResult copy_and_expand_markers(u8 *base, u32 srcOffset, u32 destOffset, u32 byteCount, u32 countOffset);

/* Copy the chatbox's fixed script block and expand its end markers.
 * Returns the callee's result.
 * copy_result is set from the last expand_script_end_markers call. */
u32 copy_chatbox_script_end_markers_with_copy_result(u8 *chatbox_buffer, u32 *copy_result) {
    ExpandMarkersResult markers_result =
        copy_and_expand_markers(chatbox_buffer, END_MARKER_SCRIPT_SRC_OFFSET, END_MARKER_SCRIPT_DEST_OFFSET,
                                END_MARKER_SCRIPT_BYTE_COUNT, END_MARKER_SCRIPT_COUNT_OFFSET);
    *copy_result = markers_result.copyResult;
    return markers_result.lastExpanded;
}

/* The same for callers that do not need copy_result. */
u32 copy_chatbox_script_end_markers(u8 *chatbox_buffer) {
    u32 copy_result = 0;
    return copy_chatbox_script_end_markers_with_copy_result(chatbox_buffer, &copy_result);
}

/* chatbox_copyScriptExpandEndMarkersSet90_803BA74(r5 = chatbox buffer) -> r1 = copy result, r2 = byte count, r3 = count offset */
Next chatbox_copyScriptExpandEndMarkersSet90_803BA74(void) {
    /* set ahead of the call, so they end as the call leaves them */
    R2 = END_MARKER_SCRIPT_BYTE_COUNT;
    R3 = END_MARKER_SCRIPT_COUNT_OFFSET;
    R1 = copy_chatbox_script_end_markers_with_copy_result(G(u8, R5), &R3);
    R2 = 0; /* what the call leaves there */
    RETURN_TO_CALLER();
}

/* ── chatbox_copyScriptExpandEndMarkers ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* Constants of the script text format used by the chatbox. */
enum {
    SCRIPT_TERMINATOR = 0xE6,                                /* ends the expandable run */
    SCRIPT_END_MARK = 0xE5,                                  /* end marker that gets expanded */
    SCRIPT_EXPAND_LEAD = 0xB2,                               /* byte written before the end marker */
    SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers = 2 /* the text is scanned in 2-byte entries */
};

/* Rewrite the E5 end marker as the pair B2 E5. */
static void expand_end_marker(u8 *marker) {
    marker[0] = SCRIPT_EXPAND_LEAD;
    marker[1] = SCRIPT_END_MARK;
}

/* Copy the script text, then expand the end markers in the copy. */
ExpandMarkersResult copy_and_expand_markers(u8 *base, u32 srcOffset, u32 destOffset, u32 byteCount, u32 countOffset) {
    u8 *dst = base + destOffset;
    ExpandMarkersResult result;
    s32 pos;
    s32 limit;

    result.lastExpanded = (uintptr_t)dst;
    result.copyResult = copy_bytes_backward(base + srcOffset, dst, byteCount);

    /* Find the terminator, one entry at a time. */
    pos = 0;
    while (dst[pos] != SCRIPT_TERMINATOR) {
        pos += SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;
    }

    /* The limit is the size of the number of entries stored at base + countOffset. */
    limit = base[countOffset] * SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;

    /* Walk back from the terminator, expanding the run of markers above the limit. */
    while (pos > limit) {
        s32 prev = pos;
        pos -= SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;
        if (prev < SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers) {
            break;
        }
        if (dst[pos] != SCRIPT_END_MARK) {
            break;
        }
        expand_end_marker(&dst[pos]);
        result.lastExpanded = (uintptr_t)&dst[pos];
    }

    /* Keep walking back to the start of the text, expanding remaining markers. */
    for (;;) {
        s32 prev = pos;
        pos -= SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers;
        if (prev < SCRIPT_ENTRY_SIZE_chatbox_copyScriptExpandEndMarkers) {
            return result;
        }
        if (dst[pos] != SCRIPT_END_MARK) {
            continue;
        }
        expand_end_marker(&dst[pos]);
        result.lastExpanded = (uintptr_t)&dst[pos];
    }
}

/* Copy and expand the script text. Returns only the address of the last marker
 * expanded (or of the copy); direct callers do not receive the byte copy's result. */
u32 expand_script_end_markers(u8 *base, u32 srcOffset, u32 destOffset, u32 byteCount, u32 countOffset) {
    return copy_and_expand_markers(base, srcOffset, destOffset, byteCount, countOffset).lastExpanded;
}

/* chatbox_copyScriptExpandEndMarkers(r0 = srcOffset, r1 = destOffset,
 *                                    r2 = byteCount, r3 = countOffset, r5 = base) */
Next chatbox_copyScriptExpandEndMarkers(void) {
    ExpandMarkersResult result = copy_and_expand_markers(G(u8, R5), R0, R1, R2, R3);
    R1 = result.lastExpanded;
    R2 = 0; /* the byte copy's count, used up */
    R3 = result.copyResult;
    RETURN_TO_CALLER();
}

/* ── sub_803BAE2 ── */
/* sub_803BAE2: 0803BAE2-0803BB2C THUMB
 * Animation-phase step for a battle object.
 * Advances the object's phase counter; when its low 6 bits fall in the
 * "transition" window [0,0x1F], looks up a {base,subIdx} pair from a 2-byte
 * table and rewrites the two-byte sprite record it points to:
 *   record starts with 0xE6 -> {0x25,0xE6}  (stay active)
 *   otherwise               -> {0x9F,0xE5}  (go idle)
 * Outside the window nothing is written and the result is 0x3F.
 *
 * inputs:  table index, battle object pointer
 * outputs: result (record address, sub index, or 0x3F), object pointer unchanged
 */

enum {
    PHASE_CYCLE_MASK = 0x3F,
    TRANSITION_WINDOW_FRAMES = 0x20,
    RECORD_ACTIVE_MARKER = 0xE6,
    ACTIVE_RECORD_BYTE_0 = 0x25,
    ACTIVE_RECORD_BYTE_1 = 0xE6,
    IDLE_RECORD_BYTE_0 = 0x9F,
    IDLE_RECORD_BYTE_1 = 0xE5
};

/* Two-byte sprite record inside the object's memory, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
} AnimPhaseSpriteRecord;

u32 sub_803BAE2_logic(u32 table_index, BattleObject *obj) {
    /* Table of 2-byte {base_offset, sub_index} pairs in RAM. */
    const Rec_dword_803BB28 *entry = &dword_803BB28[table_index];

    /* Advance the phase counter (PanelY is the animation phase in this object)
     * and check its low 6 bits against the window. */
    if ((++obj->PanelY & PHASE_CYCLE_MASK) >= TRANSITION_WINDOW_FRAMES) {
        return PHASE_CYCLE_MASK; /* outside the transition window */
    }

    /* The table pair says where the object's records start and which of its
     * bytes selects one of them. */
    u32 base = entry->unk_00;
    u32 sub_idx = entry->unk_01;
    u8 *obj_bytes = (u8 *)obj;
    AnimPhaseSpriteRecord *records = (AnimPhaseSpriteRecord *)(obj_bytes + base);
    AnimPhaseSpriteRecord *record = &records[obj_bytes[sub_idx]];

    if (record->unk_00 == RECORD_ACTIVE_MARKER) {
        /* Still active: the result is the sub index. */
        record->unk_00 = ACTIVE_RECORD_BYTE_0;
        record->unk_01 = ACTIVE_RECORD_BYTE_1;
        return sub_idx;
    }

    /* Idle: the result is the record address. */
    record->unk_00 = IDLE_RECORD_BYTE_0;
    record->unk_01 = IDLE_RECORD_BYTE_1;
    return (uintptr_t)record;
}

Next sub_803BAE2(void) {
    R1 = sub_803BAE2_logic(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchNetworkScript_803BB2C ── */
u16 *chatbox_script_archive_unused_guard(void);

/* Main jumptable states that select a network script other than the default one */
enum {
    STATE_REQUEST_CONNECTION = 0x28,
    STATE_REQUEST_CONNECTION_2 = 0x30,
    STATE_ENTER_FOLDER_NAME = 0x4C,
};

WhiteDotLoadResult run_script_and_load_white_dot(u16 *archive, u32 script_index);
u32 run_script_from_top(u32 archive, u32 script_index);
bool pet_navi_active(void);

/* Run the network chatbox script for the current state, chosen by the main jumptable index. */
void show_network_script(u32 scriptIdx) {
    u8 state = *eToolkit.MainJumptableIndexPtr;

    if (state == STATE_REQUEST_CONNECTION || state == STATE_REQUEST_CONNECTION_2) {
        run_script_from_top(A_TextScriptNetworkRequestConnection87F2A1C, scriptIdx);
    } else if (state == STATE_ENTER_FOLDER_NAME) {
        /* the script depends on whether the PET navi is present */
        u32 script_archive = TextScriptNetworkEnterFolderNamePtrs[pet_navi_active()];
        run_script_from_top(script_archive, scriptIdx);
    } else {
        run_script_and_load_white_dot(TextScript87E36F8, scriptIdx);
    }
}

/* The same, for callers that hand on a value: it comes back unchanged. */
u32 run_chatbox_script_for_state(u32 scriptIdx, u32 dispatch_context) {
    show_network_script(scriptIdx);
    return dispatch_context;
}

/* chatbox_dispatchNetworkScript_803BB2C: picks and runs the chatbox script. The script runners can
 * change r4 and r5, which the original restores, so both are written back. */
Next chatbox_dispatchNetworkScript_803BB2C(void) {
    u32 saved_r5 = R5;
    R4 = run_chatbox_script_for_state(R0, R4);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_setUseCounter_803BB7C ── */
/* Set the object's use counter: one 32-bit write to the word the header calls NameIDAndChip.
 * Nothing else is written. */
void store_object_field_28(BattleObject *object_addr, u32 value) {
    BattleObject *object = object_addr;
    object->NameIDAndChip = value;
}

/* battleObject_setUseCounter_803BB7C(r0 = value, r5 = object base) -> nothing */
Next battleObject_setUseCounter_803BB7C(void) {
    store_object_field_28(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── object_consumeUseCounter_803BB80 ── */
/* Decrement the 32-bit use counter at [r5 + 0x28]. If the counter is still positive it is decremented
 * in memory and the function returns 0 ("a use was consumed"); if it is already zero or negative
 * nothing is written back and the function returns 1 ("none left"). */

DecResult decrement_use_counter(u32 *counter_addr) {
    DecResult r;
    u32 counter = *counter_addr;

    r.old = counter;
    if ((s32)counter <= 0) {
        /* Nothing left to consume: leave the counter untouched. */
        r.result = 1;
    } else {
        *counter_addr = counter - 1;
        r.result = 0;
    }
    return r;
}

Next object_consumeUseCounter_803BB80(void) {
    DecResult r = decrement_use_counter(G(u32, R5 + 0x28));
    SET_FLAGS_CMP(r.old, 1);
    SET_FLAGS_NZ(r.result);
    RETURN_TO_CALLER();
}

/* ── object_setNetScriptTimer ── */

/* Set the delay of the object's net-script timer. */
void set_object_net_script_timer(NetScriptObject *object, u32 timer) {

    object->TimerDelay = timer;
}

/* object_setNetScriptTimer(r0 = timer, r5 = net-script object) */
Next object_setNetScriptTimer(void) {
    set_object_net_script_timer(G(NetScriptObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── t3_timerElapsed ── */
/* t3_timerElapsed: 0803BB94-0803BBA4 THUMB, bn6f asm03_1_1.s:6453
 *
 * Counts down the timer object's countdown field by one. Returns 1 and leaves
 * the field alone once it has run out, otherwise stores the decremented value
 * and returns 0. */

/* The result holds the verdict (0 = still running, 1 = elapsed) and `compared`,
 * the countdown before this tick, which is checked against 1. */
TimerTickResult_t3_timerElapsed tick_timer_t3_timerElapsed(Rec_tick_timer_t3_timerElapsed_timer *timer) {
    u32 before = timer->unk_2C;
    bool elapsed = (s32)before < 1;

    /* A countdown that has run out is left unchanged. */
    if (!elapsed) {
        timer->unk_2C = before - 1;
    }

    /* Both members start as the verdict; `compared` is then given its own value. */
    TimerTickResult_t3_timerElapsed out = {elapsed, elapsed};
    out.compared = before;
    return out;
}

/* Flags: N/Z come from the returned value (MOVS in the original), C/V from the
 * countdown comparison (SUBS in the original). */
Next t3_timerElapsed(void) {
    TimerTickResult_t3_timerElapsed t = tick_timer_t3_timerElapsed(G(Rec_tick_timer_t3_timerElapsed_timer, R5));
    SET_FLAGS_CMP(t.compared, 1);
    R0 = t.elapsed;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_waitStepQueueCursorOam ── */
/* chatbox_waitStepQueueCursorOam (0x0803BBA4): queue the cursor's OAM entry, then advance
 * the cursor by `step` and wrap it to 0 once it reaches CURSOR_WRAP_LIMIT. */
#define CURSOR_WRAP_LIMIT    0x12        /* cursor returns to 0 once it reaches this value */
#define OAM_DEST_BASE        0x40001000u /* fixed bits of the sprite's first two OAM attributes */
#define OAM_CURSOR_ATTR_BITS 0xB5F00800u /* fixed attribute bits for the cursor sprite */

enum {
    CURSOR_OAM_LAYER = 2, /* sprite layer the cursor is queued on */
    CURSOR_OAM_ORDER = 7  /* list position of the cursor within the queue */
};

/* The queue position the cursor was put at; this function's callers receive it. */

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

CursorOamQueuePosition queue_cursor_oam_and_advance(u32 attr1_bits, u32 attr0_bits, s32 step,
                                                    Rec_chatbox_wait_step_update_entities_chatbox *chatbox) {
    /* Read the cursor before queueing: its frame tile comes from a table indexed by it. */
    u32 cursor = chatbox->unk_07;
    u32 attr01 = OAM_DEST_BASE | attr0_bits | (attr1_bits << 16);
    u32 frame_word = byte_803BBDC[cursor] | OAM_CURSOR_ATTR_BITS;
    CursorOamQueuePosition position = {CURSOR_OAM_LAYER, CURSOR_OAM_ORDER};

    queue_sprite_oam_entry(attr01, frame_word, position.layer, position.order);

    /* Advance from the cursor as it is now in memory, then wrap at the limit. */
    u32 next = chatbox->unk_07 + step;
    if ((s32)next >= CURSOR_WRAP_LIMIT) {
        next = 0;
    }
    chatbox->unk_07 = next;

    return position;
}

/* Thin adapter: r0/r1 = packed OAM halves, r2 = cursor step, r5 = chatbox object;
 * returns the queue layer and order in r2/r3. */
Next chatbox_waitStepQueueCursorOam(void) {
    CursorOamQueuePosition position =
        queue_cursor_oam_and_advance(R0, R1, (s32)R2, G(Rec_chatbox_wait_step_update_entities_chatbox, R5));
    R2 = position.layer;
    R3 = position.order;
    RETURN_TO_CALLER();
}

/* ── submenu_drawAnimatedCursorFrame_803BC02 ── */
/* Layout of the two OAM entries that make up the animated cursor, and its animation cycle. */
enum {
    CURSOR_LEFT_ATTR01 = 0x40001000,                              /* attribute 0/1 bits of the left half */
    CURSOR_RIGHT_ATTR01 = 0x9000,                                 /* attribute 0/1 bits of the right half */
    CURSOR_RIGHT_X_OFFSET = 0x10 << 16,                           /* right half sits 16 pixels further along X */
    CURSOR_LEFT_TILES = 4,                                        /* the right half's tiles follow the left half's */
    CURSOR_OAM_ORDER_submenu_drawAnimatedCursorFrame_803BC02 = 0, /* list position passed to the OAM queue */
    CURSOR_FRAME_COUNT = 0x12                                     /* frame index wraps to 0 once it reaches this */
};

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Tile for one animation frame, read from the ROM table at A_byte_803BC58 (halfword per frame). */
static u32 cursor_frame_tile(u32 frame) {
    return byte_803BC58[frame];
}

/* Draws both sprite halves of the animated cursor for its current frame, then advances
 * the frame index by frame_step, wrapping to 0 once it reaches CURSOR_FRAME_COUNT.
 * Returns the unwrapped sum (old frame + step), which the original compares for its flags. */
u32 draw_animated_cursor_frame(u32 x_pos, u32 base_bits, u32 frame_step, u32 layer, u32 attr2_bits,
                               Rec_draw_animated_cursor_frame_cursor_addr *cursor) {
    u32 position_bits = base_bits | (x_pos << 16);
    u32 frame = cursor->unk_07;
    u32 attr2 = cursor_frame_tile(frame) | (attr2_bits << 10);

    /* Left half, then right half. */
    queue_sprite_oam_entry(CURSOR_LEFT_ATTR01 | position_bits, attr2, layer,
                           CURSOR_OAM_ORDER_submenu_drawAnimatedCursorFrame_803BC02);
    queue_sprite_oam_entry((CURSOR_RIGHT_ATTR01 | position_bits) + CURSOR_RIGHT_X_OFFSET, attr2 + CURSOR_LEFT_TILES,
                           layer, CURSOR_OAM_ORDER_submenu_drawAnimatedCursorFrame_803BC02);

    /* Advance the frame index, wrapping at the end of the cycle. */
    u32 sum = cursor->unk_07 + frame_step;
    if ((s32)sum < CURSOR_FRAME_COUNT) {
        cursor->unk_07 = sum;
    } else {
        cursor->unk_07 = 0;
    }
    return sum;
}

Next submenu_drawAnimatedCursorFrame_803BC02(void) {
    u32 frame_step = R2;
    u32 sum = draw_animated_cursor_frame(R0, R1, R2, R3, R4, G(Rec_draw_animated_cursor_frame_cursor_addr, R5));
    R2 = frame_step;
    RETURN_TO_CALLER();
}

/* ── submenu_drawOverlayFrameTiles_803BC7C ── */
/* sprite_queueOamEntryThunk_802FE28 */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    ALTERNATE_FIRST_POSITION = 60, /* first position that has a variant in the alternate style */
    ALTERNATE_POSITION_OFFSET = 5, /* distance from a position to its alternate variant */
    OVERLAY_ATTR_BASE = 0x9000,    /* OAM attribute bits shared by both halves */
    RIGHT_HALF_TILE_OFFSET = 2,    /* the right half's tiles follow the left half's */
    OVERLAY_ANIMATION_STEPS = 24,  /* the animation counter wraps here */
    OVERLAY_LAYER = 0,
    OVERLAY_ORDER = 0
};

/* Result of drawing the overlay and advancing its animation counter. */

/* Queue the left and right halves of the overlay at its current position, then advance the
 * animation counter (wraps at 24). state: overlay block with the position index and the counter. */
u32 draw_overlay_tiles(u32 style, Rec_draw_overlay_tiles_state *state) {
    u32 position = state->unk_08;

    /* A nonzero style moves the later positions to their alternate variants. */
    if (style != 0 && position >= ALTERNATE_FIRST_POSITION) {
        position += ALTERNATE_POSITION_OFFSET;
    }

    /* Per position: screen X, screen Y and the right half's X distance from the left half. */
    const Rec_byte_803BD18 *desc = &byte_803BD18[position];
    u32 left_attr01 = OVERLAY_ATTR_BASE | desc->unk_01 | (desc->unk_00 << 16);

    /* The animation counter selects the tiles. */
    queue_sprite_oam_entry(left_attr01, byte_803BCE4[state->unk_0A], OVERLAY_LAYER, OVERLAY_ORDER);

    u32 right_attr01 = left_attr01 + (desc->unk_02 << 16);
    queue_sprite_oam_entry(right_attr01, byte_803BCE4[state->unk_0A] + RIGHT_HALF_TILE_OFFSET, OVERLAY_LAYER,
                           OVERLAY_ORDER);

    u32 next_step = state->unk_0A + 1;
    state->unk_0A = next_step < OVERLAY_ANIMATION_STEPS ? next_step : 0;

    u32 res = OVERLAY_ORDER;
    return res;
}

Next submenu_drawOverlayFrameTiles_803BC7C(void) {
    u32 res = draw_overlay_tiles(R0, G(Rec_draw_overlay_tiles_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runSpriteAnimsAndQueueGfx_803BE30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sub_803BE30(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

enum {
    SLOT_BITMAP_OFFSET = 0x2000,                        /* the bitmaps lie this far behind the tiles */
    TILES_PER_SLOT = 0x80 / sizeof(Rec_copy_tile_dest), /* one block of 2x2 tiles */
    SLOT_LIST_END = 0xE6                                /* an empty text ends the list */
};

/* One short text: an archive of a single entry. */
typedef struct {
    u16 offset;
    u8 commands[6];
} SlotText_battle_runSpriteAnims;

/* Draw every short text of a list into its own block of tiles, then queue all tiles at once. */
void queue_sprite_frames_and_gfx(u32 table_index) {
    const Rec_off_803BE8C *list = &off_803BE8C[table_index];
    Rec_copy_tile_dest *tiles = (Rec_copy_tile_dest *)(uintptr_t)list->unk_04;

    for (const SlotText_battle_runSpriteAnims *slot = (const SlotText_battle_runSpriteAnims *)list->unk_00;
         slot->commands[0] != SLOT_LIST_END; slot++) {
        TextDrawing text = {
            .archive = &slot->offset,
            .entry = 0,
            .bitmap = (u8 *)tiles + SLOT_BITMAP_OFFSET,
            .vram_dest = list->unk_08,
            .columns = 1,
            .rows = 1,
            .glyphs = chatboxFontGlyphTiles_86ACD60,
            .tiles = tiles,
        };
        build_archive_text(&text);
        tiles += TILES_PER_SLOT;
    }

    call_QueueEightWordAlignedGFXTransfer_sub_803BE30(list->unk_04, list->unk_08, list->unk_0C);
}

/* battle_runSpriteAnimsAndQueueGfx_803BE30(r0 = list) */
Next battle_runSpriteAnimsAndQueueGfx_803BE30(void) {
    queue_sprite_frames_and_gfx(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_buildTextRecordTable_803BEC0 ── */
/* Byte codes of the text scripts and of the expanded slots. */
enum {
    TEXT_CODE_WITH_OPERAND = 0xE4, /* script code followed by one operand byte */
    TEXT_CODE_NO_OPERAND = 0xE5,   /* fills the operand of a single-byte code */
    TEXT_CODE_END = 0xE6,          /* end of a script or of a slot */
    TEXT_SLOT_HEADER = 2           /* first halfword of every filled slot */
};

/* Fills the text-record table at off_803BF18. Each 8-byte record holds an
 * output pointer and a script index. The script's byte codes are expanded
 * into 8-byte output slots until an end marker. A zero output pointer ends
 * the table. */
void build_text_records(void) {
    const Rec_off_803BF18 *record;

    for (record = off_803BF18; record->unk_00 != 0; record++) {
        TextSlot *slot = record->unk_00;
        /* Script start = base + byte offset from the halfword offset table. */
        const u8 *cursor = (const u8 *)TextScript87E36F8 + TextScript87E36F8[record->unk_04];

        for (;;) {
            u8 code = *cursor;

            if (code == TEXT_CODE_END) {
                slot->Code = TEXT_CODE_END;
                break;
            }

            if (code == TEXT_CODE_WITH_OPERAND) { /* two-byte code */
                u8 operand;

                slot->Header = TEXT_SLOT_HEADER;
                operand = cursor[1];
                slot->Code = code;
                slot->Operand = operand;
                slot->End = TEXT_CODE_END;
                cursor += sizeof(code) + sizeof(operand);
            } else { /* single-byte code */
                slot->Header = TEXT_SLOT_HEADER;
                slot->Code = code;
                slot->Operand = TEXT_CODE_NO_OPERAND;
                slot->End = TEXT_CODE_END;
                cursor++;
            }
            slot++;
        }
    }
}

/* Thin adapter: the function takes no arguments and returns nothing. */
Next chatbox_buildTextRecordTable_803BEC0(void) {
    build_text_records();
    RETURN_TO_CALLER();
}

/* ── sub_803BF70 ── */

enum {
    TABLE_ROW_WORDS = 4,   /* words per row of off_803C208 */
    BUS_REGION_SHIFT = 24, /* the top byte of an address selects the memory region */
    BUS_REGION_VIDEO_RAM = 6
};

/* Halfword store as the GBA bus does it: the lowest address bit is ignored. */
static void store_bus_halfword(u8 *target, u16 value) {
    *(u16 *)(target - ((uintptr_t)target & 1)) = value;
}

/* Byte store as the GBA bus does it: video memory takes the byte in both halves of the halfword. */
static void store_bus_byte(u8 *target, u8 value) {
    if (((uintptr_t)target >> BUS_REGION_SHIFT) == BUS_REGION_VIDEO_RAM) {
        store_bus_halfword(target, value | (value << 8));
    } else {
        *target = value;
    }
}

/* Append one halfword to a list inside the menu structure. The value comes from the
 * table that the menu's table and entry indices select. The list starts at list_offset
 * and its length is the byte at count_offset. */
void store_table_value_sub_803BF70(MenuScriptState *base, u32 count_offset, u32 list_offset) {
    MenuScriptState *menu = base;
    /* The table rows hold the addresses as plain words. */
    const Rec_store_table_value_sub_803BF70_row *entries =
        (const Rec_store_table_value_sub_803BF70_row *)off_803C208[menu->TableIndex * TABLE_ROW_WORDS];
    u16 value = entries[menu->EntryIndex].unk_02;
    u8 *count = (u8 *)menu + count_offset;
    u8 *list = (u8 *)menu + list_offset;

    store_bus_halfword(list + *count * sizeof(u16), value);
    /* The count is read again: the halfword store may have overwritten it. */
    store_bus_byte(count, (*count + 1));
}

/* sub_803BF70(r0 = count offset, r1 = list offset, r5 = menu structure) -> r5 unchanged.
 * r0 and r1 are clobbered; flags are clobbered. */
Next sub_803BF70(void) {
    store_table_value_sub_803BF70(G(MenuScriptState, R5), R0, R1);
    RETURN_TO_CALLER();
}

/* ── list_applyTableOpToIndexedEntry_803BFA0 ── */
u32 dispatch_table_ops(u16 *key_ptr, TableOpPair *op_list, u32 r2_in);

/* First bytes of a list entry that hold nothing to operate on. */
enum { ENTRY_EMPTY = 0, ENTRY_TERMINATOR = 0xE5, ENTRY_END_OF_LIST = 0xE6 };

/* One 2-byte list entry, layout as this function uses it: read whole, or only its first byte. */
typedef union {
    u16 value;
    u8 firstByte;
} ListEntry;

/* The halfword of the edited entry after and before the operation.
 * Both are 0 if no entry was available, which reads as "unchanged". */

/* Run table operation set `opSet` on the current 2-byte entry of the list at
 * object + listOffset. The current index is the byte at object + indexOffset.
 * On an empty or terminator entry, the previous entry is operated on instead.
 * `opResult` receives the dispatcher's result and is left alone if it is not run. */
EntryChange edit_current_entry(u32 opSet, u32 listOffset, u32 indexOffset, u8 *object, u32 *opResult) {
    ListEntry *list = (ListEntry *)(object + listOffset);
    ListEntry *entry = &list[object[indexOffset]];
    u8 firstByte = entry->firstByte;
    EntryChange change = {0, 0};

    if (firstByte == ENTRY_TERMINATOR || firstByte == ENTRY_EMPTY || firstByte == ENTRY_END_OF_LIST) {
        u32 index = object[indexOffset];
        if (index == 0) {
            return change; /* nothing before the start of the list */
        }
        entry = &list[index - 1];
    }

    change.before = entry->value;
    *opResult = dispatch_table_ops(&entry->value, off_803BFE0[opSet], indexOffset);
    change.after = entry->value;
    return change;
}

/* list_applyTableOpToIndexedEntry_803BFA0(r0 = operation set, r1 = list offset, r2 = index offset, r5 = object)
 * -> N/Z: Z set if the entry did not change; r2 = dispatcher's result if it ran */
Next list_applyTableOpToIndexedEntry_803BFA0(void) {
    u32 opResult = R2;
    EntryChange change = edit_current_entry(R0, R1, R2, G(u8, R5), &opResult);
    R2 = opResult;
    SET_FLAGS_CMP(change.after, change.before);
    RETURN_TO_CALLER();
}

/* ── dispatchTableOp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TableLookupResult_get_tableEntryIndexByKey find_table_entry_index_by_key(KeyedTableEntry *table, u32 key);
typedef struct {
    u32 index;
    u32 lastValue;
} call_get_tableEntryIndexByKey_result;
/* generated wrapper: get_tableEntryIndexByKey calls its typed function find_table_entry_index_by_key directly (C values, no guest registers) */
static inline call_get_tableEntryIndexByKey_result call_get_tableEntryIndexByKey(u32 table, u32 key) {
    TableLookupResult_get_tableEntryIndexByKey result = find_table_entry_index_by_key(G(KeyedTableEntry, table), key);
    return (call_get_tableEntryIndexByKey_result){result.index, result.lastValue};
}

void copy_table_entry_halfword(u32 index, Rec_copy_table_entry_halfword_entry_addr *table_base, u16 *dest_addr);
/* generated wrapper: copy_tableEntryHalfword calls its typed function copy_table_entry_halfword directly (C values, no guest registers) */
static inline void call_copy_tableEntryHalfword(u32 index, Rec_copy_table_entry_halfword_entry_addr *table_base,
                                                u16 *dest_addr) {
    copy_table_entry_halfword(index, table_base, dest_addr);
}

enum {
    OP_LIST_END = 0xFF,    /* lookup op that terminates an op list */
    ENTRY_NOT_FOUND = 0xFF /* lookup result when no entry has the key */
};

/* layout as this function uses it: both ops are byte offsets into off_803C208 */
typedef struct {
    u8 lookupOp;
    u8 applyOp;
} DispatchOpPair;

/* Walks the op-pair list at op_list until the terminator. The lookup op of each
 * pair picks a table to search for the halfword key at key_ptr. If an entry is
 * found, the apply op picks the table whose entry at that index is copied over
 * the key, and the walk stops. Returns the key pointer after a copy, else the
 * last lookup's last value (or the passed-in one if no lookup ran). */
u32 dispatch_table_ops(u16 *key_ptr, TableOpPair *op_list, u32 last_value) {
    const DispatchOpPair *pair = (const DispatchOpPair *)op_list;

    while (pair->lookupOp != OP_LIST_END) {
        call_get_tableEntryIndexByKey_result found =
            call_get_tableEntryIndexByKey((uintptr_t)off_803C208[pair->lookupOp / sizeof(u32)], *key_ptr);
        last_value = found.lastValue;

        if (found.index != ENTRY_NOT_FOUND) {
            call_copy_tableEntryHalfword(found.index, off_803C208[pair->applyOp / sizeof(u32)], key_ptr);
            return (uintptr_t)key_ptr;
        }
        pair++;
    }
    return last_value;
}

/* dispatchTableOp: r0 = key pointer, r1 = op list pointer, r2 = entry r2.
 * Writes only r2; r4 and r7 are left as on entry. */
Next dispatchTableOp(void) {
    R2 = dispatch_table_ops(G(u16, R0), G(TableOpPair, R1), R2);
    RETURN_TO_CALLER();
}

/* ── get_tableEntryIndexByKey ── */
/* Result of a table lookup:
 *   index     : entry index, or TABLE_NOT_FOUND if no entry matched
 *   lastValue : the last value read from the table (the matching key, or the end marker) */

enum { TABLE_END_MARKER = 0xE6, TABLE_NOT_FOUND = 0xFF };

TableLookupResult_get_tableEntryIndexByKey find_table_entry_index_by_key(KeyedTableEntry *table, u32 key) {
    TableLookupResult_get_tableEntryIndexByKey result;
    const KeyedTableEntry *entry = table;
    u32 index = 0;

    for (;;) {
        u8 marker = entry->Marker;
        if (marker == TABLE_END_MARKER) {
            result.index = TABLE_NOT_FOUND;
            result.lastValue = marker;
            return result;
        }

        u32 entryKey = entry->Key;
        if (key == entryKey) {
            result.index = index;
            result.lastValue = entryKey;
            return result;
        }

        index++;
        entry++;
    }
}

/* get_tableEntryIndexByKey: 0803C018-0803C034 THUMB, bn6f
 *   inputs:  r0 (table) r1 (key) lr
 *   outputs: r0 (index or 0xFF) r2 (last value read)
 *   clobbers: nz c v r3
 *   preserved: - */
Next get_tableEntryIndexByKey(void) {
    TableLookupResult_get_tableEntryIndexByKey found = find_table_entry_index_by_key(G(KeyedTableEntry, R0), R1);
    R0 = found.index;
    R2 = found.lastValue;
    RETURN_TO_CALLER();
}

/* ── copy_tableEntryHalfword ── */
/* copy_tableEntryHalfword(r0 = entry index, r1 = table base, r2 = destination address)
 * Table entries are 8 bytes each. Copies the halfword at offset 2 of the
 * selected entry to the destination address. Leaves no result registers. */
void copy_table_entry_halfword(u32 index, Rec_copy_table_entry_halfword_entry_addr *table_base, u16 *dest_addr) {
    *dest_addr = table_base[index].unk_02;
}

Next copy_tableEntryHalfword(void) {
    copy_table_entry_halfword(R0, G(Rec_copy_table_entry_halfword_entry_addr, R1), G(u16, R2));
    RETURN_TO_CALLER();
}

/* ── list_moveE5MarkToSecondByte_803C040 ── */
/* One 2-byte list entry; layout as this function uses it. */
typedef struct {
    u8 kind;
    u8 mark;
} MarkListEntry;

enum {
    LIST_ENTRY_MARKED = 0xE5,
    LIST_ENTRY_END = 0xE6 /* terminator */
};

/* Walk a list of 2-byte entries whose count is a byte at base + countOffset.
 * Stop at the terminator or when the count runs out. Each marked entry gets its mark
 * moved to the second byte. Returns the address where the walk stopped. */
u32 scan_entry_list(u8 *base, u32 countOffset, u32 listOffset) {
    u32 count = base[countOffset];
    MarkListEntry *entry = (MarkListEntry *)&base[listOffset];

    for (u32 i = 0; i < count && entry->kind != LIST_ENTRY_END; i++, entry++) {
        if (entry->kind == LIST_ENTRY_MARKED) {
            entry->kind = 0;
            entry->mark = LIST_ENTRY_MARKED;
        }
    }
    return (uintptr_t)entry;
}

Next list_moveE5MarkToSecondByte_803C040(void) {
    scan_entry_list(G(u8, R5), R0, R1);
    RETURN_TO_CALLER();
}

/* ── chatbox_stackPop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u32 call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(u32 count_index, u32 list_offset,
                                                                            u8 *chatbox) {
    return reclaim_free_list_tail(chatbox, count_index, G(u8, (u32)(uintptr_t)chatbox + list_offset),
                                  (u32)(uintptr_t)chatbox + list_offset, list_offset)
        .last_cell;
}

/* Script bytes that can sit at the top of a chatbox stack entry. */
enum {
    CHATBOX_ENTRY_EMPTY = 0x00,
    CHATBOX_ENTRY_END_E5 = 0xE5,
    CHATBOX_ENTRY_END_E6 = 0xE6,
    PALETTE_MEMORY_REGION = 0x05,
    VIDEO_MEMORY_REGION = 0x06,
    OAM_MEMORY_REGION = 0x07
};

/* Palette and video memory duplicate byte writes across the halfword.
 * OAM ignores byte writes. */
static void chatbox_store_byte(u8 *destination, u8 value) {
    u32 region = (uintptr_t)destination >> 24;

    if (region == PALETTE_MEMORY_REGION || region == VIDEO_MEMORY_REGION) {
        u8 *pair = destination - ((uintptr_t)destination & 1);
        pair[0] = value;
        pair[1] = value;
    } else if (region != OAM_MEMORY_REGION) {
        *destination = value;
    }
}

/* Lower a stack's depth by one, stopping at 0. Returns false if it was already 0. */
static bool chatbox_stack_drop(u8 *depthAddr) {
    u8 depth = *depthAddr;

    if (depth == 0) {
        chatbox_store_byte(depthAddr, 0);
        return false;
    }

    chatbox_store_byte(depthAddr, depth - 1);
    return true;
}

/* Pop one of the chatbox's stacks.
 * depthOffset selects its depth byte and stackOffset selects its entry array. */
ChatboxStackPopResult chatbox_stack_pop(u32 depthOffset, u32 stackOffset, u8 *chatbox, u32 endByte) {
    u8 *depthAddr = &chatbox[depthOffset];
    Rec_chatbox_stack_pop_topEntry *entries = (Rec_chatbox_stack_pop_topEntry *)&chatbox[stackOffset];
    Rec_chatbox_stack_pop_topEntry *topEntry = &entries[*depthAddr];
    u8 topByte = topEntry->unk_00;
    bool popped = true;

    if (topByte == CHATBOX_ENTRY_END_E5 || topByte == CHATBOX_ENTRY_EMPTY || topByte == CHATBOX_ENTRY_END_E6) {
        /* Drop an already finished entry before reclaiming the free tail. */
        popped = chatbox_stack_drop(depthAddr);
        call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(depthOffset, stackOffset, chatbox);
    } else {
        /* Mark the entry free and reclaim the tail before lowering the depth. */
        chatbox_store_byte(&topEntry->unk_00, CHATBOX_ENTRY_EMPTY);
        chatbox_store_byte(&topEntry->unk_01, CHATBOX_ENTRY_END_E5);
        endByte = CHATBOX_ENTRY_END_E5;
        call_chatbox_reclaimFreeListTail_803C0BE_chatbox_stackPop(depthOffset, stackOffset, chatbox);
        chatbox_stack_drop(depthAddr);
    }

    return (ChatboxStackPopResult){popped, endByte};
}

Next chatbox_stackPop(void) {
    ChatboxStackPopResult result = chatbox_stack_pop(R0, R1, G(u8, R5), R2);
    R2 = result.end_byte;
    SET_FLAGS_ADD(result.popped, 0);
    RETURN_TO_CALLER();
}

/* ── chatbox_reclaimFreeListTail_803C0BE ── */
#define CHATBOX_END_MARK  0xE6 /* ends the used part of the list */
#define CHATBOX_FREE_MARK 0xE5 /* marks a reclaimed (free) cell */

enum {
    CHATBOX_CELL_BYTES = 2 /* size of one list cell */
};

/* last_cell: the last reclaimed cell's address, or the list offset if none were reclaimed.
 * list_address: the game address of the list. */

/* Mark the unused cells at the tail of a chatbox list as free, down to the stored entry count. */
ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address,
                                         u32 list_offset) {
    ChatboxTailResult res;
    s32 limit = chatbox[count_index] << 1; /* entry count, in bytes */
    s32 pos = 0;
    u32 last_cell = list_offset;

    /* Find the end marker, stepping one cell at a time. */
    while (list[pos] != CHATBOX_END_MARK) {
        pos += CHATBOX_CELL_BYTES;
    }

    /* Walk back from the end marker toward the limit. Empty (0x00) and
     * already-free cells are marked free; any other byte stops the walk. */
    while (pos >= limit) {
        u8 byte = list[pos];
        if (byte == CHATBOX_END_MARK) {
            pos -= CHATBOX_CELL_BYTES;
        } else if (byte == 0 || byte == CHATBOX_FREE_MARK) {
            list[pos] = CHATBOX_FREE_MARK;
            list[pos + 1] = CHATBOX_FREE_MARK;
            last_cell = list_address + pos;
            pos -= CHATBOX_CELL_BYTES;
        } else {
            break;
        }
    }

    res.last_cell = last_cell;
    res.list_address = list_address;
    return res;
}

/* r4 and r6 are internal; the original's pop restores them on return, so the adapter leaves them
 * untouched. */
Next chatbox_reclaimFreeListTail_803C0BE(void) {
    ChatboxTailResult res = reclaim_free_list_tail(G(u8, R5), R0, G(u8, R5 + R1), R5 + R1, R1);
    RETURN_TO_CALLER();
}

/* ── sub_803C0F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

#define TEXT_END_MARKER 0xE6 /* end-of-string byte, skipped by the trim pass */
#define TEXT_BLANK      0xE5 /* blank filler byte */

enum {
    TEXT_UNIT_BYTES = 2 /* the text is scanned one two-byte unit at a time */
};

/* Copies byte_count bytes from base+src_offset to base+dest_offset, then scans
 * the copied text at base+dest_offset. It finds the first end marker, then walks
 * backwards in steps of two. Each 0x00 or blank byte pair is overwritten with blanks,
 * and the walk stops at the first byte that is neither a marker, 0x00, nor blank. */
void copy_and_blank_trailing(Rec_sub_803BB2C_result_r5 *base, u32 src_offset, u32 dest_offset, u32 byte_count) {
    /* the offsets count bytes from the start of the base record */
    u8 *bytes = (u8 *)base;

    call_CopyBytes(bytes + src_offset, bytes + dest_offset, byte_count);

    u8 *text = bytes + dest_offset;

    /* Find the end marker, scanning forward in steps of two */
    u32 scan = 0;
    while (text[scan] != TEXT_END_MARKER) {
        scan += TEXT_UNIT_BYTES;
    }

    /* Walk back from the marker while the position is still non-negative */
    s32 pos = scan;
    while (pos >= 0) {
        u8 byte = text[pos];
        if (byte == TEXT_END_MARKER) {
            /* Marker: keep it and look further back */
        } else if (byte == 0 || byte == TEXT_BLANK) {
            text[pos] = TEXT_BLANK;
            text[pos + 1] = TEXT_BLANK;
        } else {
            break;
        }
        pos -= TEXT_UNIT_BYTES;
    }
}

/* sub_803C0F6(r0 = src offset, r1 = dest offset, r2 = byte count, r5 = base) -> r5 unchanged */
Next sub_803C0F6(void) {
    copy_and_blank_trailing(G(Rec_sub_803BB2C_result_r5, R5), R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── list_countEntriesToEndMarker_803C132 ── */
enum {
    LIST_ENTRY_BYTES = 2,   /* each table entry is two bytes wide */
    LIST_END_MARKER = 0xE5, /* either marker in an entry's first byte ends the list */
    LIST_END_MARKER_ALT = 0xE6
};

/* Count the entries of a list that come before its end marker. */
u32 count_entries_to_end_marker(const u8 *entry) {
    u32 count = 0;
    for (;;) {
        u8 value = *entry;
        if (value == LIST_END_MARKER_ALT || value == LIST_END_MARKER) {
            break;
        }
        count++;
        entry += LIST_ENTRY_BYTES;
    }
    return count;
}

/* list_countEntriesToEndMarker_803C132(r0 unused, r1 = start offset, r5 = table base) -> r0 = count,
 * r3 = address of the terminating entry. r0 is not read: the original's only use of it is a load into
 * r6, which the original restores on return, so that load is omitted. */
Next list_countEntriesToEndMarker_803C132(void) {
    u32 count = count_entries_to_end_marker(G(u8, R5 + R1));
    R0 = count;
    R3 = R5 + R1 + count * LIST_ENTRY_BYTES;
    RETURN_TO_CALLER();
}

/* ── ow_convertPairOfNameStrings_803C150 ── */
void convert_byte_string_to_char_codes(u8 *src, u16 *dst, u32 count, u32 fill_value);

enum {
    NAME_LENGTH = 0x20 /* length used for each of the two name strings */
};

/* Convert the two name strings of a record into character codes, each with its own
 * source and destination and the record's matching 16-bit name field. */
void convert_name_pair(u8 *first_src, u16 *first_dst, u8 *second_src, u16 *second_dst, NamePairRecord *names) {
    convert_byte_string_to_char_codes(first_src, first_dst, names->unk_24, NAME_LENGTH);
    convert_byte_string_to_char_codes(second_src, second_dst, names->unk_26, NAME_LENGTH);
}

/* convert_name_pair: r0 r1 r2 r3 r5 (r4 and r5 preserved) */
Next ow_convertPairOfNameStrings_803C150(void) {
    convert_name_pair(G(u8, R0), G(u16, R1), G(u8, R2), G(u16, R3), G(NamePairRecord, R5));
    RETURN_TO_CALLER();
}

/* ── convertByteStringToCharCodes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);
/* generated wrapper: HalfwordFill calls its typed function fill_halfwords_HalfwordFill directly (C values, no guest registers) */
static inline void call_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value) {
    fill_halfwords_HalfwordFill(dest, halfword_count, fill_value);
}

/* Halfword the destination is pre-filled with. */
#define CHAR_CODE_FILL_VALUE 0xE5E5u
/* End-of-string marker written just past the converted characters. */
#define CHAR_CODE_TERMINATOR 0xE6u

enum {
    /* Which halfword of a character's table entry holds its char code. */
    CHAR_CODE_HALFWORD = 1
};

/* Converts a zero-terminated byte string at src into halfword char codes at dst.
 * The destination is first filled over fill_size, then the end marker is written just past
 * count halfwords, and source bytes are converted until a zero byte is read or count
 * halfwords are written. A non-empty string has at least one byte converted. */
void convert_byte_string_to_char_codes(u8 *src, u16 *dst, u32 count, u32 fill_size) {
    u32 remaining = count;

    call_HalfwordFill((uintptr_t)dst, fill_size, CHAR_CODE_FILL_VALUE);
    *(u8 *)&dst[count] = CHAR_CODE_TERMINATOR;

    for (;;) {
        u8 character = *src;
        if (character == 0) {
            break;
        }

        /* each source byte selects one table entry */
        *dst = ((const u16 *)&eCharCodeBuffer[character])[CHAR_CODE_HALFWORD];
        src++;
        dst++;

        if ((s32)remaining <= 1) {
            break;
        }
        remaining--;
    }
}

/* convertByteStringToCharCodes: source string, destination, character count, fill size. */
Next convertByteStringToCharCodes(void) {
    convert_byte_string_to_char_codes(G(u8, R0), G(u16, R1), R2, R3);
    RETURN_TO_CALLER();
}

/* ── text_convertTwoCodeListsToIndices_803C1A8 ── */
u32 write_char_indices(CharIndexWords *dst, CharCode *src, s32 count);

/* Convert two lists of character codes to table indices; the text record holds the length
 * limit of each. Returns the last character code read from the second list. */
u32 convert_two_code_lists(CharIndexWords *first_indices, CharCode *first_codes, CharIndexWords *second_indices,
                           CharCode *second_codes, const CodeListLengths *lengths) {
    write_char_indices(first_indices, first_codes, lengths->First);
    return write_char_indices(second_indices, second_codes, lengths->Second);
}

/* text_convertTwoCodeListsToIndices_803C1A8(r0, r1 = first indices and codes, r2, r3 = second ones,
 * r5 = record with their lengths) -> r3 = last code read; r5 is preserved */
Next text_convertTwoCodeListsToIndices_803C1A8(void) {
    R3 = convert_two_code_lists(G(CharIndexWords, R0), G(CharCode, R1), G(CharIndexWords, R2), G(CharCode, R3),
                                G(CodeListLengths, R5));
    RETURN_TO_CALLER();
}

/* ── text_charCodesToTableIndices_803C1BC ── */
/* Char-code lookup for the name buffer. Each table entry is 8 bytes; its 16-bit
 * character code sits at the start of the entry. A lead byte of 0xE5 or 0xE6
 * ends the string. Unknown or empty characters map to index 0x20. */
enum {
    CHAR_CODE_END_A = 0xE6,
    CHAR_CODE_END_B = 0xE5,
    CHAR_CODE_NOT_FOUND = 0x20,  /* index written for an empty or unlisted character */
    CHAR_TABLE_START_OFFSET = 2, /* the first entry's offset into eCharCodeBuffer */
    CHAR_INDEX_BUFFER_WORDS = 4  /* size of the result buffer that gets cleared */
};

/* A 16-bit character code, whose first byte is also tested as a terminator;
 * layout as this function uses it. */
typedef union {
    u8 lead_byte;
    u16 code;
} CharSlot;

/* One entry of the char-code table; layout as this function uses it. */
typedef struct {
    CharSlot character;
    u8 pad_02[6];
} CharTableEntry;

/* Returns the index of `code` in the char-code table, or CHAR_CODE_NOT_FOUND
 * if it is not listed. */
static u32 lookup_char_index(u32 code) {
    const CharTableEntry *entry = (const CharTableEntry *)((const u8 *)eCharCodeBuffer + CHAR_TABLE_START_OFFSET);
    u32 index = 0;

    while (entry->character.lead_byte != CHAR_CODE_END_A) {
        if (entry->character.code == code) {
            return index;
        }
        entry++;
        index++;
    }
    return CHAR_CODE_NOT_FOUND;
}

/* Clears the four result words at dst, then writes one index byte per
 * character read from src (2 bytes each), for up to `count` characters.
 * Stops early on a terminator byte without writing it. The loop always runs
 * at least once, as in the original. Returns the last character code read
 * (or the terminator byte if the string ended there). */
u32 write_char_indices(CharIndexWords *dst, CharCode *src, s32 count) {
    u32 *words = (u32 *)dst;
    u8 *out = (u8 *)dst;
    const CharSlot *in = (const CharSlot *)src;
    u32 code = 0;
    s32 i;

    for (i = 0; i < CHAR_INDEX_BUFFER_WORDS; i++) {
        words[i] = 0;
    }

    do {
        u8 lead = in->lead_byte;
        u32 index;

        if (lead == CHAR_CODE_END_A || lead == CHAR_CODE_END_B) {
            return lead;
        }

        if (lead == 0) {
            /* Empty slot: no lookup, write the "unknown" index */
            code = 0;
            index = CHAR_CODE_NOT_FOUND;
        } else {
            code = in->code;
            index = lookup_char_index(code);
        }

        *out++ = index;
        in++;
    } while (--count > 0);

    return code;
}

/* text_charCodesToTableIndices_803C1BC(dst, src, count) -> last character code read */
Next text_charCodesToTableIndices_803C1BC(void) {
    R3 = write_char_indices(G(CharIndexWords, R0), G(CharCode, R1), (s32)R2);
    RETURN_TO_CALLER();
}

/* ── sub_803C248 ── */
enum {
    SLOT_STRIDE = 2, /* bytes from one table slot to the next */
    SLOT_PLACEHOLDER = 0xE5,
    SLOT_RANGE_END = 0xE6
};

/* Returns 1 if every slot from base + offset up to the range end is empty (0 or the
 * placeholder), and 0 at the first slot holding anything else.
 * The exported interface takes the table base as a plain u32 address, with no struct or
 * pointer type for it, so the slot read remains an LD8 until the callers pass a typed pointer. */
u32 scan_list_terminator(u8 *base, u32 offset) {
    const u8 *next_slot = base + offset;
    for (;;) {
        u8 slot = *next_slot;
        next_slot += SLOT_STRIDE;
        if (slot == SLOT_RANGE_END) {
            return 1;
        }
        if (slot != SLOT_PLACEHOLDER && slot != 0) {
            return 0;
        }
    }
}

/* sub_803C248(r0 = offset, r5 = list base) -> r0 = 1 or 0, with N/Z set from it.
 * The original's pop restores r4 and r5 to their entry values, so the adapter
 * leaves them untouched. */
Next sub_803C248(void) {
    R0 = scan_list_terminator(G(u8, R5), R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── clearStructBufferPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_clearStructBufferPair(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

enum { STRUCT_BUFFER_SIZE = 16 };

/* The two buffers inside the menu structure; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x130];
    u8 BufferA[STRUCT_BUFFER_SIZE];
    u8 pad_140[0x10];
    u8 BufferB[STRUCT_BUFFER_SIZE];
} StructBufferPair;

/* Zero-fill the two 16-byte buffers embedded in the structure at base. */
void clear_struct_buffer_pair(SubMenu *base) {
    StructBufferPair *buffers = (StructBufferPair *)base;

    call_ZeroFillByByte_clearStructBufferPair(buffers->BufferA, STRUCT_BUFFER_SIZE);
    call_ZeroFillByByte_clearStructBufferPair(buffers->BufferB, STRUCT_BUFFER_SIZE);
}

/* clearStructBufferPair: r5 = struct base. Outputs r2, r5 and lr are left as the
 * callee and the original's epilogue leave them, so the adapter writes no registers. */
Next clearStructBufferPair(void) {
    clear_struct_buffer_pair(G(SubMenu, R5));
    RETURN_TO_CALLER();
}
