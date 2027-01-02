/*
 * text/text_graphics.c
 * Draws named text pieces to tiles and runs the small sprite animation scripts of the menus.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── renderTextGfx_8045F8C ── */
RenderedText render_script_to_buffer(u8 *script, u32 buffer, u32 vramDest, u32 width, u32 height, u32 glyphTiles,
                                     u32 fontOffset);

/* Points the toolkit's text buffer at 'text_base', then renders the entry at 'entry_index' of the halfword offset table
 * found at 'text_base' into 'work_buffer', 'width' tiles by 'lines', with the font 'glyph_tiles' in the palette at
 * 'palette_offset'. The tiles are queued for 'vram_dest' unless that is 0. */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset) {
    eToolkit.Unk200a220_Ptr->TextArchivePtr = text_base;

    u8 *script = (u8 *)text_base + text_base[entry_index];
    return render_script_to_buffer(script, work_buffer, vram_dest, width, lines, glyph_tiles, palette_offset);
}

/* renderTextGfx_8045F8C(r0 = text base, r1 = entry index, r2 = work buffer, r3 = VRAM address or 0, r4 = width, r5 = lines,
 * r6 = glyph tiles, r7 = palette offset, r10 = toolkit) */
Next renderTextGfx_8045F8C(void) {
    RenderedText rendered = render_text_entry(G(u16, R0), R1, R2, R3, R4, R5, R6, R7);
    R0 = rendered.glyph_count;
    R4 = rendered.left_r4;
    R5 = rendered.left_r5;
    R6 = rendered.left_r6;
    R7 = rendered.left_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_runDefaultAnimation ── */
TextDrawn draw_text_entry(const TextDrawing *text, u32 width_table, bool build_only);

/* Draw a string with the default glyph widths and queue its tiles. */
void draw_default_text(const TextDrawing *text) {
    draw_text_entry(text, TEXT_WIDTHS_DEFAULT, false);
}

/* sprite_runDefaultAnimation(r0 = archive, r1 = entry, r2 = bitmap, r3 = VRAM destination, r4 = columns, r5 = rows,
 * r6 = glyphs, r7 = tile buffer): draw a string with the default glyph widths and queue its tiles */
Next sprite_runDefaultAnimation(void) {
    TextDrawing text = {G(u16, R0), R1, G(u8, R2), R3, R4, R5, G(Rec_byte_86ACD60, R6), G(Rec_copy_tile_dest, R7)};
    draw_default_text(&text);
    RETURN_TO_CALLER();
}

/* ── sub_8045FC6 ── */
TextDrawn draw_text_entry(const TextDrawing *text, u32 width_table, bool build_only);

/* Draw a string with the glyph widths of the text archive and queue its tiles. */
TextDrawn draw_archive_text(const TextDrawing *text) {
    return draw_text_entry(text, TEXT_WIDTHS_ARCHIVE, false);
}

/* sub_8045FC6(r0 to r7 as sprite_runDefaultAnimation) -> r1 to r3 = what drawing leaves */
Next sub_8045FC6(void) {
    TextDrawing text = {G(u16, R0), R1, G(u8, R2), R3, R4, R5, G(Rec_byte_86ACD60, R6), G(Rec_copy_tile_dest, R7)};
    TextDrawn drawn = draw_archive_text(&text);
    R1 = A_byte_200A220;
    R2 = drawn.tile_bytes;
    R3 = drawn.queue_word;
    RETURN_TO_CALLER();
}

/* ── sprite_runAnimationScript ── */
TextDrawn draw_text_commands(const TextDrawing *text, const u8 *command);

enum {
    TEXT_COLOUR_SHIFT = 16, /* an entry's high half: byte offset of its colour */
    TEXT_ENTRY_MASK = 0xFFFF
};

/* Draw one string of a text archive: look up its colour and its commands, then run them. */
TextDrawn draw_text_entry(const TextDrawing *text, u32 width_table, bool build_only) {
    S200A220 *state = eToolkit.Unk200a220_Ptr;
    state->GlyphWidthTableIndex = width_table;
    state->Unk_04 = build_only;
    state->PixelColorBase = text_pixel_colors[(text->entry >> TEXT_COLOUR_SHIFT) / sizeof(*text_pixel_colors)];

    u32 offset = text->archive[text->entry & TEXT_ENTRY_MASK];
    return draw_text_commands(text, (const u8 *)text->archive + offset);
}

/* Draw a string with the glyph widths of the text archive, without queueing its tiles. */
TextDrawn build_archive_text(const TextDrawing *text) {
    return draw_text_entry(text, TEXT_WIDTHS_ARCHIVE, true);
}

/* Draw a string with the narrow glyph widths and queue its tiles. */
TextDrawn draw_narrow_text(const TextDrawing *text) {
    return draw_text_entry(text, TEXT_WIDTHS_NARROW, false);
}

/* sprite_runAnimationScript(r0 to r7 as sprite_runDefaultAnimation) -> r0 = width in pixels, r1 to r3 = what drawing leaves */
Next sprite_runAnimationScript(void) {
    TextDrawing text = {G(u16, R0), R1, G(u8, R2), R3, R4, R5, G(Rec_byte_86ACD60, R6), G(Rec_copy_tile_dest, R7)};
    TextDrawn drawn = build_archive_text(&text);
    R0 = drawn.pixel_width;
    R1 = A_byte_200A220;
    R2 = drawn.tile_bytes;
    R3 = drawn.queue_word;
    RETURN_TO_CALLER();
}

Next loc_8045FE4(void) {
    TextDrawing text = {G(u16, R0), R1, G(u8, R2), R3, R4, R5, G(Rec_byte_86ACD60, R6), G(Rec_copy_tile_dest, R7)};
    TextDrawn drawn = draw_narrow_text(&text);
    R0 = drawn.pixel_width;
    R1 = A_byte_200A220;
    R2 = drawn.tile_bytes;
    R3 = drawn.queue_word;
    RETURN_TO_CALLER();
}

/* the shared tail of the entries: r0 = width table, r3 = build only; the caller's r0 to r3 and lr are on the stack */
Next loc_8045FEE(void) {
    const u32 *pushed = G(u32, SP);
    TextDrawing text = {
        G(u16, pushed[0]),        pushed[1], G(u8, pushed[2]), pushed[3], R4, R5, G(Rec_byte_86ACD60, R6),
        G(Rec_copy_tile_dest, R7)};
    TextDrawn drawn = draw_text_entry(&text, R0, R3);
    R0 = drawn.pixel_width, R1 = A_byte_200A220, R2 = drawn.tile_bytes, R3 = drawn.queue_word;
    SP += sizeof(u32[4]); /* only the pushed lr is left */
    RETURN_POP_FRAME(0u);
}

/* ── sprite_queueTileGrid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sprite_queueTileGrid(u32 attr01, u32 attr2, u32 layer,
                                                                               u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

#define TILE_GRID_ATTR01      0x40000000u /* 16x16 sprite */
#define TILE_GRID_CELL_PIXELS 0x10
#define TILE_GRID_CELL_TILES  4

/* Queue a columns x rows grid of 16x16 sprites with its top-left corner at (x, y).
 * Tile numbers run consecutively through the grid, row by row.
 * At least one cell is queued, even if a count is zero or negative. */
static void queue_tile_grid(u32 gridId, u32 columns, u32 rows, u32 x, u32 y) {
    /* Grid table entry: unk_00 = attr2 of the first cell, unk_04 = OAM queue layer,
     * unk_05 = OBJ priority (attr2 bits 10-11), unk_06 = position within the queue. */
    const Rec_byte_80460BC *entry = &byte_80460BC[gridId];
    u32 tileAttr2 = entry->unk_00;

    do {
        u32 cellX = x;
        u32 columnsLeft = columns;

        do {
            u32 attr01 = TILE_GRID_ATTR01 | (cellX << 16) | y;
            u32 attr2 = tileAttr2 | (entry->unk_05 << 10);

            call_sprite_queueOamEntryThunk_802FE28_sprite_queueTileGrid(attr01, attr2, entry->unk_04, entry->unk_06);

            cellX += TILE_GRID_CELL_PIXELS;
            tileAttr2 += TILE_GRID_CELL_TILES;
        } while ((s32)--columnsLeft > 0);

        y += TILE_GRID_CELL_PIXELS;
    } while ((s32)--rows > 0);
}

/* sprite_queueTileGrid(r0 = grid id, r2 = columns, r3 = rows, r4 = x, r5 = y) */
Next sprite_queueTileGrid(void) {
    queue_tile_grid(R0, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_runAnimationOpcodeStream_8046154 ── */
BlitTileResult blit_tile_entry(u32 entry_index);
TileBuildResult build_and_queue_tiles(u32 vramDest, u32 lastRead);
TextNumberResult print_number_cmd(const Rec_print_number_cmd_cmd *cmd);
const u8 *text_insert(const u8 *command);

/* The bytes of a string below TEXT_LONG_GLYPH are glyphs; above it are commands (the table off_80460F4). */
enum {
    TEXT_LONG_GLYPH = 0xE4, /* the next byte counts on from 0xE4 */
    TEXT_SKIP_1 = 0xE5,
    TEXT_END = 0xE6,
    TEXT_SKIP_2 = 0xE7,
    TEXT_SKIP_BOX = 0xE8,
    TEXT_NEW_LINE = 0xE9,
    TEXT_SKIP_SELECT = 0xEA,
    TEXT_MOVE_PEN = 0xEC,
    TEXT_SKIP_4 = 0xEE,
    TEXT_JUMP = 0xEF,
    TEXT_SKIP_VARIANT = 0xF1,
    TEXT_PRINT_NUMBER = 0xF2,
    TEXT_SKIP_TYPED = 0xF5,
    TEXT_SKIP_3 = 0xF6,
    TEXT_INSERT = 0xFA,
    LONG_GLYPH_SIZE = 2
};

/* Draw the glyphs of a string and run its commands, then build and queue the tiles of the finished bitmap. */
TextDrawn draw_text_commands(const TextDrawing *text, const u8 *command) {
    S200A220 *state = eToolkit.Unk200a220_Ptr;
    u32 stride = text->columns << 3; /* bytes per pixel row */
    u32 bitmap_bytes = stride * (text->rows << 4);

    state->Unk_00 = stride;
    state->Unk_01 = 0;
    state->Unk_02 = text->rows;
    state->GlyphTilesPtr = (uintptr_t)text->glyphs;
    state->Unk_1c = 0;
    state->BitmapBytes = text->bitmap;
    state->Unk_24 = (uintptr_t)text->tiles;
    state->InsertDepth = 0;
    state->TextSlotIndex = 0;
    state->TextPixelWidth = 0;
    fill_by_eight_words((uintptr_t)text->bitmap, bitmap_bytes, state->PixelColorBase);
    zero_fill_by_eight_words((uintptr_t)text->tiles, bitmap_bytes);

    u32 running = 1;
    while (running != 0) {
        u32 code = *command;

        switch (code) {
        case TEXT_LONG_GLYPH:
            blit_tile_entry(TEXT_LONG_GLYPH + command[1]);
            command += LONG_GLYPH_SIZE;
            break;
        case TEXT_SKIP_1:
            command = text_skip_command(command);
            break;
        case TEXT_END:
            bitmap_reveal_step((uintptr_t)command);
            running = 0;
            break;
        case TEXT_SKIP_2:
            command = text_skip_two_byte_command(command);
            break;
        case TEXT_SKIP_BOX:
            command = text_skip_box_command(command);
            break;
        case TEXT_NEW_LINE:
            bitmap_reveal_step((uintptr_t)command);
            command = text_skip_command(command);
            break;
        case TEXT_SKIP_SELECT:
            command = text_skip_select_command(command);
            break;
        case TEXT_MOVE_PEN:
            /* the pen's old position lands in the loop's flag: moving it at the very start of a string ends the string */
            command = text_advance_pen(command, &running);
            break;
        case TEXT_SKIP_4:
            command = text_skip_four_byte_command(command);
            break;
        case TEXT_JUMP:
            command = text_jump(command);
            break;
        case TEXT_SKIP_VARIANT:
            command = text_skip_variant_command(command);
            break;
        case TEXT_PRINT_NUMBER:
            command = print_number_cmd((const Rec_print_number_cmd_cmd *)command).next_cmd;
            break;
        case TEXT_SKIP_TYPED:
            command = text_skip_typed_command(command);
            break;
        case TEXT_SKIP_3:
            command = text_skip_three_byte_command(command);
            break;
        case TEXT_INSERT:
            command = text_insert(command);
            break;
        default:
            if (code > TEXT_LONG_GLYPH) {
                running = 0; /* no handler in the table: out of domain */
            } else {
                blit_tile_entry(code);
                command++;
            }
            break;
        }
    }

    TileBuildResult built = build_and_queue_tiles(text->vram_dest, 0);
    return (TextDrawn){state->TextPixelWidth, built.size, built.queueWord};
}

/* sprite_runAnimationOpcodeStream_8046154(r0 = commands, r2 = bitmap, r3 = VRAM destination, r4 = columns, r5 = rows,
 * r6 = glyphs, r7 = tile buffer) -> r2, r3 = what building the tiles leaves */
Next sprite_runAnimationOpcodeStream_8046154(void) {
    TextDrawing text = {.bitmap = G(u8, R2),
                        .vram_dest = R3,
                        .columns = R4,
                        .rows = R5,
                        .glyphs = G(Rec_byte_86ACD60, R6),
                        .tiles = G(Rec_copy_tile_dest, R7)};
    TextDrawn drawn = draw_text_commands(&text, G(u8, R0));
    R2 = drawn.tile_bytes;
    R3 = drawn.queue_word;
    RETURN_TO_CALLER();
}

/* ── sprite_blitTileEntryToBitBuffer ── */
/* ARM register-specified shifts: only the bottom byte of the amount counts,
 * and any amount of a whole word or more shifts every bit out. */
enum {
    WORD_BITS = 32,
    ROW_BITS = 64,        /* one glyph row: two words */
    WORD_INDEX_SHIFT = 5, /* bit position to word index */
    PIXEL_BITS_SHIFT = 2, /* 4 bits per pixel */
    GLYPH_ROWS = 12
};

/* layout as this function uses it: one 8-pixel row of a glyph tile entry */
typedef struct {
    u32 first;
    u32 second;
} GlyphRow;

/* layout as this function uses it: the bitmap words one shifted row can touch */
typedef struct {
    u32 first;
    u32 second;
    u32 third;
} BitmapRowWords;

static u32 lsl_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    return amount >= WORD_BITS ? 0 : value << amount;
}

static u32 lsr_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    return amount >= WORD_BITS ? 0 : value >> amount;
}

/* Blits one 12-row glyph entry into the text bitmap at the current bit cursor,
 * shifted by the cursor's sub-word offset, then advances the cursor by the
 * glyph's width. */
BlitTileResult blit_tile_entry(u32 entry_index) {
    S200A220 *ctx = &byte_200A220;

    u32 color_base = ctx->PixelColorBase;
    u32 cursor = ctx->Unk_1c;                 /* write position, in bits */
    u32 bit_shift = cursor & (WORD_BITS - 1); /* offset within the word */

    u8 *bitmap = ctx->BitmapBytes;
    u32 dst_offset = (cursor >> WORD_INDEX_SHIFT) * sizeof(u32); /* word containing the cursor */

    GlyphRow *src = (GlyphRow *)ctx->GlyphTiles + entry_index * GLYPH_ROWS;

    /* Width of this glyph, from the selected width table */
    u8 *width_table = off_8046284[ctx->GlyphWidthTableIndex];
    u32 width = width_table[entry_index];

    /* Advance the running totals */
    ctx->TextPixelWidth += width;
    u32 width_bits = width << PIXEL_BITS_SHIFT;
    ctx->Unk_1c += width_bits;

    u32 trim_shift = ROW_BITS - width_bits; /* trims the second word of each row */
    u32 span = width_bits + bit_shift;      /* how far this glyph reaches in bits */

    u32 last_dst = (uintptr_t)bitmap + dst_offset;
    s32 rows_left = GLYPH_ROWS - 1;
    do {
        BitmapRowWords *dst = (BitmapRowWords *)(bitmap + dst_offset);

        u32 first = src->first + color_base;
        u32 second = src->second + color_base;
        second = lsr_by_reg(lsl_by_reg(second, trim_shift), trim_shift);

        /* Bits of the second word that spill into the third */
        u32 spill = lsr_by_reg(second, WORD_BITS - bit_shift);

        /* Shift the row into place and merge it with the existing word */
        u32 new_second = lsl_by_reg(second, bit_shift) | lsr_by_reg(first, WORD_BITS - bit_shift);
        u32 kept = lsr_by_reg(lsl_by_reg(dst->first, WORD_BITS - bit_shift), WORD_BITS - bit_shift);
        u32 new_first = lsl_by_reg(first, bit_shift) | kept;

        dst->first = new_first;
        last_dst = (uintptr_t)bitmap + dst_offset;

        /* Write the following words only if the glyph reaches into them */
        if (span > WORD_BITS) {
            dst->second = new_second;
            if ((span - WORD_BITS) > WORD_BITS) {
                dst->third = spill;
            }
        }

        src++;
        dst_offset += ctx->Unk_00; /* destination bytes per row */
        rows_left--;
    } while (rows_left >= 0);

    /* one word less than the span, or two when the third word was tested */
    BlitTileResult result;
    result.remaining_bits = (span > WORD_BITS) ? span - ROW_BITS : span - WORD_BITS;
    result.last_dst = last_dst;
    result.rows_left = rows_left;
    result.span = span;
    return result;
}

/* Adapter: entry index in, the four result values out */
Next sprite_blitTileEntryToBitBuffer(void) {
    BlitTileResult out = blit_tile_entry(R1);
    R4 = out.remaining_bits;
    R5 = out.last_dst;
    R6 = out.rows_left;
    R12 = out.span;
    RETURN_TO_CALLER();
}

/* ── sprite_buildTileBufferAndQueueGfx_8046290 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline u32 call_QueueEightWordAlignedGFXTransfer_sub_8046290(u32 src, u32 dest, u32 size) {
    return queue_eight_word_transfer(src, dest, size).count_address_or_queue_word;
}

/* Work area describing the graphic to be rearranged. */
#define GFX_WIDTH_BYTE    byte_200A220 /* source row stride in bytes */
#define GFX_BLOCK_ROWS    byte_200A222 /* number of rows of blocks */
#define GFX_SKIP_TRANSFER byte_200A224 /* nonzero: only build the buffer */

enum {
    TILE_WIDTH_BYTES = 4, /* one pixel row of a 4bpp tile */
    ROWS_PER_PAIR = 2,    /* tile rows copied per record */
    PAIRS_PER_TILE = 4,
    TILE_PIXEL_ROWS = 8,
    TILES_PER_BLOCK_SIDE = 2,
    BLOCK_WIDTH_BYTES = 8, /* two tiles side by side */
    BLOCK_PIXEL_ROWS = 16
};

/* Copy one 8x8 tile (8 rows of 4 bytes, `stride` bytes apart) from a linear bitmap. */
static void copy_tile(Rec_copy_tile_dest *dest, const u8 *src, u32 stride) {
    for (u32 pair = 0; pair < PAIRS_PER_TILE; pair++) {
        dest[pair].unk_00 = *(const u32 *)src;
        dest[pair].unk_04 = *(const u32 *)(src + stride);
        src += stride * ROWS_PER_PAIR;
    }
}

/* Rearrange a linear bitmap into tiles, in blocks of 2x2 tiles, into the work buffer,
 * then queue the buffer for transfer to vramDest unless the skip flag is set. */
TileBuildResult build_and_queue_tiles(u32 vramDest, u32 lastRead) {
    u32 blockRows = GFX_BLOCK_ROWS;
    u32 stride = GFX_WIDTH_BYTE.Unk_00;
    u32 columns = stride >> 3;
    const u8 *source = tile_source_bytes;
    Rec_copy_tile_dest *bufferStart = tile_buffer_start;
    Rec_copy_tile_dest *dest = bufferStart;
    u32 rowOffset = 0;
    u32 row = 0;

    do {
        for (u32 column = 0; column < columns; column++) {
            u32 offset = rowOffset + column * BLOCK_WIDTH_BYTES;

            /* top pair of tiles, then the bottom pair 8 pixel rows further down */
            for (u32 half = 0; half < TILES_PER_BLOCK_SIDE; half++) {
                copy_tile(dest, source + offset, stride);
                copy_tile(dest + PAIRS_PER_TILE, source + offset + TILE_WIDTH_BYTES, stride);
                dest += PAIRS_PER_TILE * TILES_PER_BLOCK_SIDE;
                lastRead = (uintptr_t)source + offset + BLOCK_WIDTH_BYTES;
                offset += stride * TILE_PIXEL_ROWS;
            }
        }
        rowOffset += stride * BLOCK_PIXEL_ROWS;
        row++;
    } while (row != blockRows);

    u32 buffer = (uintptr_t)tile_buffer_start;
    u32 size = (dest - bufferStart) * sizeof(Rec_copy_tile_dest);
    u32 skip = GFX_SKIP_TRANSFER;

    TileBuildResult result = {size, vramDest, skip, lastRead, columns};
    if (skip == 0) {
        result.queueWord = call_QueueEightWordAlignedGFXTransfer_sub_8046290(buffer, vramDest, size);
    }
    return result;
}

/* sprite_buildTileBufferAndQueueGfx_8046290(r0 = VRAM destination) -> r0 = bytes built */
Next sprite_buildTileBufferAndQueueGfx_8046290(void) {
    TileBuildResult result = build_and_queue_tiles(R0, R8);
    R0 = result.size;
    R1 = result.vramDest, R2 = result.size;
    R3 = result.queueWord;
    R8 = result.lastRead;
    R9 = result.columns;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── bitmapRevealStepZeroR3_804634C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct bitmap_reveal_result bitmap_reveal_step(u32 incoming_value);
typedef struct {
    u32 reveal_result;
    u32 reveal_out_a;
    u32 reveal_out_b;
} call_sub_8046356_result;
/* generated wrapper: bitmapRevealStep_8046356 calls its typed function bitmap_reveal_step directly (C values, no guest registers) */
static inline call_sub_8046356_result call_sub_8046356(u32 incoming_value) {
    struct bitmap_reveal_result result = bitmap_reveal_step(incoming_value);
    return (call_sub_8046356_result){result.incoming_plus_one, result.step_counter, result.bit_offset};
}

/* bitmapRevealStepZeroR3_804634C: advances the column-reveal bitmap effect one step
 * through bitmapRevealStep_8046356 and returns its result and two outputs, with cleared_zero set to 0.
 * The original's push/pop of lr is replaced by the adapter's RETURN_TO_CALLER(). */
typedef struct {
    u32 reveal_result;
    u32 cleared_zero;
    u32 reveal_out_a;
    u32 reveal_out_b;
} sub_804634C_result;

static sub_804634C_result sub_804634C_body(u32 reveal_input) {
    call_sub_8046356_result reveal = call_sub_8046356(reveal_input);
    sub_804634C_result result;
    result.reveal_result = reveal.reveal_result;
    result.cleared_zero = 0;
    result.reveal_out_a = reveal.reveal_out_a;
    result.reveal_out_b = reveal.reveal_out_b;
    return result;
}

/* bitmapRevealStepZeroR3_804634C(r0 = input) -> r0 r3 r4 r6 */
Next bitmapRevealStepZeroR3_804634C(void) {
    sub_804634C_result result = sub_804634C_body(R0);
    R0 = result.reveal_result;
    R3 = result.cleared_zero;
    R4 = result.reveal_out_a;
    R6 = result.reveal_out_b;
    RETURN_TO_CALLER();
}

/* ── bitmapRevealStep_8046356 ── */
/* bitmapRevealStep_8046356 - advance the animated bitmap reveal whose state lives at
 * byte_200A220.
 *
 * State block:
 *   byte_200A220    row stride in bytes
 *   byte_200A221    step counter, bumped once per call
 *   dword_200A23C   packed bit position: stride * 112 * counter
 *   dword_200A240   base address of the bitmap row words
 *   dword_200A258   pixel mask for the column being drawn
 *
 * The packed position splits into a word index (32 pixel bits per word) and a
 * bit offset within the word.  The mask with its low bits up to that offset cut
 * off is OR-ed into 12 row words spaced one stride apart, starting at the
 * indexed word.  Stores are skipped entirely when the bit offset is zero.
 * Afterwards the counter is bumped and the packed position is rewritten.
 *
 * The incoming value is handed back plus one. */

enum {
    BIT_OFFSET_MASK = 0x1F,   /* bit position within a row word */
    REVEAL_ROWS = 12,         /* row words drawn per step */
    STEP_STRIDE_MULTIPLE = 14 /* times 8: packed bits advanced per step, per stride byte */
};

struct bitmap_reveal_result bitmap_reveal_step(u32 incoming_value) {
    u32 packed = dword_200A23C;       /* packed bit position */
    u32 mask = dword_200A258;         /* pixel mask for this column */
    u32 stride = byte_200A220.Unk_00; /* row stride in bytes */

    u32 bit = packed & BIT_OFFSET_MASK;
    u8 *row_bytes = (u8 *)&reveal_bitmap_words[packed >> 5];
    u32 pattern = (mask >> bit) << bit; /* mask, low `bit` bits cleared */

    for (s32 i = 0; i < REVEAL_ROWS; i++) {
        u32 *row_word = (u32 *)row_bytes;
        u32 merged = *row_word | pattern;
        if (bit != 0) {
            *row_word = merged; /* stores are skipped at bit offset 0 */
        }
        row_bytes += stride;
    }

    u32 step_counter = byte_200A221 + 1; /* step counter, bumped per call */
    byte_200A221 = step_counter;

    u32 new_packed = ((stride * STEP_STRIDE_MULTIPLE) << 3) * step_counter;
    dword_200A23C = new_packed;

    struct bitmap_reveal_result result;
    result.incoming_plus_one = incoming_value + 1;
    result.packed_position = new_packed;
    result.state_base = A_byte_200A220;
    result.one = 1;
    result.step_counter = step_counter;
    result.bit_offset = bit;
    result.column_factor = STEP_STRIDE_MULTIPLE;
    return result;
}

Next bitmapRevealStep_8046356(void) {
    struct bitmap_reveal_result result = bitmap_reveal_step(R0);
    R0 = result.incoming_plus_one, R1 = result.packed_position, R2 = result.state_base, R3 = result.one,
    R4 = result.step_counter, R6 = result.bit_offset, R7 = result.column_factor;
    RETURN_TO_CALLER();
}

/* ── printNumberCmd ── */
/* Print-number text script command: [cmd, variable index, width].
 * The variable is converted to BCD and drawn one tile per digit.
 *
 * Width byte:
 *   bit 7  (0x80): padding goes before the digits (right-aligned), else after them
 *   bit 6  (0x40): pad with '0' tiles instead of blank tiles
 *   low bits:      minimum number of characters
 */
enum {
    PRINT_NUM_ALIGN_RIGHT = 0x80,
    PRINT_NUM_ZERO_PAD = 0x40,
    PRINT_NUM_TILE_BLANK = 0,
    PRINT_NUM_TILE_ZERO = 1, /* digit d is drawn with tile 1 + d */
    PRINT_NUM_CMD_SIZE = 3,
    BCD_BITS_PER_DIGIT = 4,
    BCD_DIGIT_MASK = 0xF,
    SHIFT_LIMIT = 32 /* shifting a word this far or more gives 0 */
};

/* Variables the command can print; layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 Variables[];
} PrintNumberVars;

BlitTileResult blit_tile_entry(u32 entry_index);

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_convert_to_bcd(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

/* Draw the BCD digits from the most significant (at bit `shift`) down to the ones digit. */
static BlitTileResult draw_bcd_digits(u32 bcd, s32 shift) {
    BlitTileResult last;

    do {
        u32 amount = shift & 0xFF; /* only the low byte of the shift amount counts */
        u32 digit = amount < SHIFT_LIMIT ? (bcd >> amount) & BCD_DIGIT_MASK : 0;

        last = blit_tile_entry(PRINT_NUM_TILE_ZERO + digit);
        shift -= BCD_BITS_PER_DIGIT;
    } while (shift >= 0);

    return last;
}

/* Draw `count` padding tiles; returns `last` unchanged if there are none. */
static BlitTileResult draw_padding(u32 tile, s32 count, BlitTileResult last) {
    while (count > 0) {
        count--;
        last = blit_tile_entry(tile);
    }
    return last;
}

TextNumberResult print_number_cmd(const Rec_print_number_cmd_cmd *cmd) {
    const PrintNumberVars *vars = (const PrintNumberVars *)&byte_200A220;
    u32 bcd = call_convert_to_bcd(vars->Variables[cmd->unk_01]);
    u32 num_digits = call_count_hex_digits(bcd);
    s32 top_shift = (num_digits - 1) * BCD_BITS_PER_DIGIT;
    s32 width = cmd->unk_02;
    bool align_right = width >= PRINT_NUM_ALIGN_RIGHT;
    u32 pad_tile = PRINT_NUM_TILE_BLANK;
    s32 pad_count;
    TextNumberResult result;

    if (align_right) {
        width -= PRINT_NUM_ALIGN_RIGHT;
    }
    pad_count = width - num_digits;
    if (pad_count >= PRINT_NUM_ZERO_PAD) {
        pad_count -= PRINT_NUM_ZERO_PAD;
        pad_tile = PRINT_NUM_TILE_ZERO;
    }

    if (align_right) {
        /* at least one digit follows, so its blit replaces whatever the padding left */
        BlitTileResult none = {0};

        draw_padding(pad_tile, pad_count, none);
        result.blit = draw_bcd_digits(bcd, top_shift);
    } else {
        result.blit = draw_bcd_digits(bcd, top_shift);
        result.blit = draw_padding(pad_tile, pad_count, result.blit);
    }

    result.bcd = bcd;
    result.next_cmd = (const u8 *)cmd + PRINT_NUM_CMD_SIZE;
    return result;
}

/* printNumberCmd(r0 = script pointer) -> r0 = next command, r8 = BCD value,
 * r4/r5/r6/r12 = what the last tile blit left */
Next printNumberCmd(void) {
    TextNumberResult out = print_number_cmd(G(Rec_print_number_cmd_cmd, R0));
    R0 = (uintptr_t)out.next_cmd;
    R4 = out.blit.remaining_bits;
    R5 = out.blit.last_dst;
    R6 = out.blit.rows_left;
    R8 = out.bcd;
    R12 = out.blit.span;
    RETURN_TO_CALLER();
}
