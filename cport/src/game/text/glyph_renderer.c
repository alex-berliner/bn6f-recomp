/*
 * text/glyph_renderer.c
 * Draws text script characters into tile buffers, from internal RAM.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── textGfx_renderScriptToBuffer_3006B94 ── */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
const u8 *text_skip_command(const u8 *command);
const u8 *text_skip_select_command(const u8 *command);
const u8 *text_advance_pen(const u8 *command, u32 *position_before);
const u8 *text_jump(const u8 *command);
TakeOrPadResult chatbox_take_pending_or_pad_rows(u32 value, u32 *dstRow, u32 clearedWord, s32 row, const u32 *srcRow,
                                                 u32 lastPixelWord, u32 rowCount);
const u8 *text_skip_two_byte_command(const u8 *command);
const u8 *text_skip_box_command(const u8 *command);
ChatboxSkipResult chatbox_skip_rows(u32 scriptCursor, const u32 *srcRow, u32 *dstRow, s32 rowIndex, u32 rowCounter,
                                    u32 lastRowValue);
const u8 *text_skip_four_byte_command(const u8 *command);
const u8 *text_skip_variant_command(const u8 *command);
ScriptNumberResult chatbox_print_number(Rec_chatbox_print_number_descriptor *descriptor, u32 dst, u32 cursor, u32 slot,
                                        u32 glyphTable, u32 printed);
const u8 *text_skip_typed_command(const u8 *command);
const u8 *text_skip_three_byte_command(const u8 *command);
GlyphCommandResult run_glyph_command(const GlyphCommand *command, const u32 *digit_rows, u32 *dst, u32 glyph_number);
u32 queue_anim_data(Rec_queue_anim_data_anim *anim);

/* Script bytes: a glyph number, or a command from SCRIPT_END up */
enum {
    SCRIPT_CHAR_EXTENDED = 0xE4, /* two-byte character: 0xE4, n -> glyph 0xE4 + n */
    SCRIPT_SKIP_1 = 0xE5,
    SCRIPT_END = 0xE6, /* end of an inserted text, or of the script: the rest of the area is padded */
    SCRIPT_SKIP_2 = 0xE7,
    SCRIPT_SKIP_BY_KIND = 0xE8,
    SCRIPT_NEW_LINE = 0xE9,
    SCRIPT_SKIP_BY_KIND_RESTART = 0xEA,
    SCRIPT_MOVE_PIXELS = 0xEC,
    SCRIPT_SKIP_4 = 0xEE,
    SCRIPT_JUMP = 0xEF,
    SCRIPT_SKIP_BY_VARIANT = 0xF1,
    SCRIPT_NUMBER = 0xF2,
    SCRIPT_SKIP_BY_TYPE = 0xF5,
    SCRIPT_SKIP_3 = 0xF6,
    SCRIPT_GLYPHS = 0xFA,       /* an inserted text from a table, or a number */
    SCRIPT_INSERT_FRAME = 0xFF, /* an inserted text from an animation frame */
    SCRIPT_CHAR_EXTENDED_BYTES = 2,
    GLYPH_WORDS = 16 /* an 8x16 glyph of 4-bit pixels */
};

/* Where the renderer is in the script and in the tile buffer */
typedef struct {
    const u8 *script;
    u32 *tiles;
    u32 running; /* 0 ends the script */
    u32 column;  /* glyphs drawn on this line */
    u32 drawn;   /* glyphs drawn in the whole area */
    u32 left;    /* what the last command leaves in r7 */
    u32 charCount;
} ScriptRender;

/* Draw one glyph and advance to the next place in the tile buffer. */
static void draw_script_char(ScriptRender *state, const u32 *glyphTiles, u32 glyph) {
    chatbox_add_offset_to_row(&glyphTiles[glyph * GLYPH_WORDS], state->tiles);
    state->tiles += GLYPH_WORDS;
    state->column++;
    state->drawn++;
    state->charCount++;
}

/* Run the command at the script position. */
static void run_script_command(ScriptRender *state, const u32 *glyphTiles) {
    const u8 *command = state->script;
    const u8 *position = command; /* where the command's own function ends */
    const u8 *next = NULL;        /* where the script goes on, for the commands that only move it */

    state->left = (uintptr_t)text_script_commands_rom;
    switch (*command) {
    case SCRIPT_SKIP_1:
        next = text_skip_command(command);
        break;
    case SCRIPT_END: {
        TakeOrPadResult end = chatbox_take_pending_or_pad_rows((uintptr_t)position, state->tiles, state->running,
                                                               state->drawn, glyphTiles, state->left, 0);
        position = (const u8 *)(uintptr_t)end.value;
        state->tiles = end.dstRow;
        state->running = end.clearedWord;
        state->column = end.cursor;
        state->drawn = end.row;
        state->left = end.lastPixelWord;
        break;
    }
    case SCRIPT_SKIP_2:
        next = text_skip_two_byte_command(command);
        break;
    case SCRIPT_SKIP_BY_KIND:
        next = text_skip_box_command(command);
        break;
    case SCRIPT_NEW_LINE: {
        ChatboxSkipResult line =
            chatbox_skip_rows((uintptr_t)position, glyphTiles, state->tiles, state->column, state->drawn, state->left);
        position = (const u8 *)(uintptr_t)line.scriptCursor;
        state->tiles += line.dstAdvance / sizeof(u32);
        state->column = line.rowIndex;
        state->drawn = line.rowCounter;
        break;
    }
    case SCRIPT_SKIP_BY_KIND_RESTART:
        next = text_skip_select_command(command);
        state->column = 1;
        break;
    case SCRIPT_MOVE_PIXELS:
        next = text_advance_pen(command, &state->running); /* a move from pixel 0 ends the script */
        state->column = 1;
        break;
    case SCRIPT_SKIP_4:
        next = text_skip_four_byte_command(command);
        break;
    case SCRIPT_JUMP:
        next = text_jump(command);
        break;
    case SCRIPT_SKIP_BY_VARIANT:
        next = text_skip_variant_command(command);
        state->left = command[1];
        break;
    case SCRIPT_NUMBER: {
        ScriptNumberResult number =
            chatbox_print_number((Rec_chatbox_print_number_descriptor *)command, (uintptr_t)state->tiles, state->column,
                                 state->drawn, (uintptr_t)glyphTiles, state->charCount);
        position = (const u8 *)(uintptr_t)number.nextScript;
        state->tiles = (u32 *)(uintptr_t)number.dst;
        state->column = number.cursor;
        state->drawn = number.slot;
        state->charCount = number.printed;
        state->left = number.count_or_last_word;
        break;
    }
    case SCRIPT_SKIP_BY_TYPE:
        next = text_skip_typed_command(command);
        state->left = command[1];
        break;
    case SCRIPT_SKIP_3:
        next = text_skip_three_byte_command(command);
        break;
    case SCRIPT_GLYPHS: {
        GlyphCommandResult glyphs =
            run_glyph_command((const GlyphCommand *)command, glyphTiles, state->tiles, state->charCount);
        position = (const u8 *)(uintptr_t)glyphs.next;
        state->tiles += glyphs.glyphs_drawn * GLYPH_WORDS;
        state->column += glyphs.glyphs_drawn;
        state->drawn += glyphs.glyphs_drawn;
        state->charCount = glyphs.glyph_number;
        break;
    }
    case SCRIPT_INSERT_FRAME: /* both kinds of the original's table do the same */
        position = (const u8 *)(uintptr_t)queue_anim_data((Rec_queue_anim_data_anim *)command);
        break;
    default: /* no such command: the original jumps to address 0 (docs/ORIGINAL_BUGS.md) */
        state->running = 0;
        break;
    }
    state->script = next != NULL ? next : position;
}

/* Render a text script into a tile buffer of width by height glyphs, then queue the tiles for transfer to vramDest
 * (if it is not 0). */
RenderedText render_script_to_buffer(u8 *script, u32 buffer, u32 vramDest, u32 width, u32 height, u32 glyphTiles,
                                     u32 fontOffset) {
    S200A220 *render = eToolkit.Unk200a220_Ptr;
    const u32 *glyphs = (const u32 *)(uintptr_t)glyphTiles;
    ScriptRender state = {.script = script, .tiles = (u32 *)(uintptr_t)buffer, .running = 1};

    render->Unk_00 = width;
    render->Unk_01 = width * height;
    render->PixelColorBase = font_color_bases_rom[fontOffset / sizeof(u32)];
    render->TextSlotIndex = 0;
    render->InsertDepth = 0;

    while (state.running != 0) {
        u32 code = *state.script;

        if (code > SCRIPT_CHAR_EXTENDED) {
            run_script_command(&state, glyphs);
        } else if (code == SCRIPT_CHAR_EXTENDED) {
            draw_script_char(&state, glyphs, state.script[1] + SCRIPT_CHAR_EXTENDED);
            state.script += SCRIPT_CHAR_EXTENDED_BYTES;
        } else {
            draw_script_char(&state, glyphs, code);
            state.script++;
        }
    }

    if (vramDest != 0) {
        queue_eight_word_transfer(buffer, vramDest, (uintptr_t)state.tiles - buffer);
    }
    return (RenderedText){state.charCount, state.column, state.drawn, glyphTiles, state.left};
}

/* textGfx_renderScriptToBuffer(r0 = script, r2 = tile buffer, r3 = VRAM dest or 0,
 * r4 = width, r5 = height, r6 = glyph tiles, r7 = font table offset) -> r0 = characters drawn, r4, r5, r7 */
Next textGfx_renderScriptToBuffer_3006B94(void) {
    RenderedText rendered = render_script_to_buffer(G(u8, R0), R2, R3, R4, R5, R6, R7);
    R0 = rendered.glyph_count;
    R4 = rendered.left_r4;
    R5 = rendered.left_r5;
    R7 = rendered.left_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_addOffsetToRow ── */
enum { CHATBOX_ROW_WORDS = 16 };

/* Fill one 64-byte chatbox row: copy each of the 16 words of the source row,
 * add the chatbox offset from the toolkit, and store the result in the
 * destination row. Words are processed from last to first. Returns the last
 * computed word, which the original leaves behind for its caller. */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow) {
    /* Toolkit -> chatbox state -> offset word */
    u32 offset = eToolkit.Unk200a220_Ptr->PixelColorBase;
    u32 sum = 0;

    for (s32 word = CHATBOX_ROW_WORDS - 1; word >= 0; word--) {
        sum = srcRow[word] + offset;
        dstRow[word] = sum;
    }
    return sum;
}

/* chatbox_addOffsetToRow: r1 = row index, r2 = destination pointer,
 * r4 and r5 = counters, r6 = chatbox base. Advances r2, r4 and r5 by one row.
 * r0 and r6 are preserved, and r1 is clobbered. */
Next chatbox_addOffsetToRow(void) {
    u32 srcRow = R6 + (R1 << 6);
    R7 = chatbox_add_offset_to_row(G(u32, srcRow), G(u32, R2));
    R2 += 0x40;
    R4 += 1;
    R5 += 1;
    RETURN_TO_CALLER();
}

/* ── sub_3006C38 ── */
/* Step over a command of one byte. */
const u8 *text_skip_command(const u8 *command) {
    return command + 1;
}

/* sub_3006C38(r0 = command) -> r0 = the next command */
Next sub_3006C38(void) {
    R0 = (uintptr_t)text_skip_command(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── chatbox_takePendingValueOrPadRows_3006C3C ── */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow);

enum { WORDS_PER_ROW = 16 };

/* Chatbox renderer state where the header struct has no member; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x2C];
    u32 PendingValue;
} ChatboxPendingValueRecord;

/* If an insert is pending, leave one insert level, step the text slot back and return the saved value.
 * Otherwise pad with copies of the first source row until the row counter reaches the state's
 * row count (signed compare). Values a path does not produce are returned as passed in. */
TakeOrPadResult chatbox_take_pending_or_pad_rows(u32 value, u32 *dstRow, u32 clearedWord, s32 row, const u32 *srcRow,
                                                 u32 lastPixelWord, u32 rowCount) {
    S200A220 *state = eToolkit.Unk200a220_Ptr;
    u32 pendingInserts = state->InsertDepth;
    TakeOrPadResult out;

    out.dstRow = dstRow;
    out.clearedWord = clearedWord;
    /* starts at the state's address and advances once per padded row */
    out.cursor = (uintptr_t)state;
    out.row = row;
    out.lastPixelWord = lastPixelWord;
    out.rowCount = rowCount;

    if (pendingInserts != 0) {
        state->InsertDepth = pendingInserts - 1;
        state->TextSlotIndex--;
        out.value = ((ChatboxPendingValueRecord *)state)->PendingValue;
        return out;
    }

    out.value = value;
    out.rowCount = state->Unk_01;
    while (out.row < (s32)out.rowCount) {
        out.lastPixelWord = chatbox_add_offset_to_row(srcRow, out.dstRow);
        out.dstRow += WORDS_PER_ROW;
        out.cursor++;
        out.row++;
    }
    out.clearedWord = 0;
    return out;
}

/* chatbox_takePendingValueOrPadRows_3006C3C(r0, r2, r5, r6, r10 = toolkit, lr) -> r0, r2, r3, r4, r5, r7, r8 */
Next chatbox_takePendingValueOrPadRows_3006C3C(void) {
    TakeOrPadResult res = chatbox_take_pending_or_pad_rows(R0, G(u32, R2), R3, (s32)R5, G(u32, R6), R7, R8);
    R0 = res.value, R2 = (uintptr_t)res.dstRow;
    R3 = res.clearedWord, R4 = res.cursor;
    R5 = res.row, R7 = res.lastPixelWord, R8 = res.rowCount;
    RETURN_TO_CALLER();
}

/* ── chatbox_skipRows ── */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow);

/* chatbox_skipRows (03006C72): advance past rows until the row index reaches the
 * chatbox's row count. Each skipped row goes through chatbox_add_offset_to_row,
 * using the first source row. The script cursor moves on by one and the row
 * index restarts at 0. */

enum { CHATBOX_ROW_WORDS_chatbox_skipRows = 16, CHATBOX_ROW_BYTES = 0x40 };

ChatboxSkipResult chatbox_skip_rows(u32 scriptCursor, const u32 *srcRow, u32 *dstRow, s32 rowIndex, u32 rowCounter,
                                    u32 lastRowValue) {
    u8 rowCount = eToolkit.Unk200a220_Ptr->Unk_00;
    u32 dstAdvance = 0;

    /* Signed compare: keep skipping while the row index is below the count. */
    while (rowIndex < rowCount) {
        lastRowValue = chatbox_add_offset_to_row(srcRow, dstRow);
        dstRow += CHATBOX_ROW_WORDS_chatbox_skipRows;
        dstAdvance += CHATBOX_ROW_BYTES;
        rowIndex++;
        rowCounter++;
    }

    return (ChatboxSkipResult){scriptCursor + 1, dstAdvance, 0, rowCounter, lastRowValue, rowCount};
}

/* chatbox_skipRows(r0, r2, r4, r5, r6, r7 unchanged on no-call path) -> r0, r2, r4, r5, r7, r8 */
Next chatbox_skipRows(void) {
    ChatboxSkipResult res = chatbox_skip_rows(R0, G(u32, R6), G(u32, R2), R4, R5, R7);
    R0 = res.scriptCursor;
    R2 += res.dstAdvance;
    R4 = res.rowIndex;
    R5 = res.rowCounter;
    R7 = res.lastRowValue;
    R8 = res.rowCount;
    RETURN_TO_CALLER();
}

/* ── sub_3006C8E ── */
/* A command of the stream: its kind in byte 1 gives its length. */
typedef struct {
    u8 command;
    u8 kind;
} StreamCommand;

/* byte_3006C9C of the original */
static const u8 STREAM_COMMAND_LENGTHS[] = {4, 4, 4, 5, 5, 0, 3, 4, 4, 4, 4, 0};

/* The command behind this one. The original loads the table's first word as its address; the C reads the table. */
const u8 *text_skip_select_command(const u8 *command) {
    return command + STREAM_COMMAND_LENGTHS[((const StreamCommand *)command)->kind];
}

/* sub_3006C8E(r0 = command) -> r0 = the next command, r1 = this one's length, r4 = 1 */
Next sub_3006C8E(void) {
    u32 command = R0;
    R0 = (uintptr_t)text_skip_select_command(G(u8, command));
    R1 = R0 - command;
    R4 = 1;
    RETURN_TO_CALLER();
}

/* ── sub_3006CA8 ── */
/* The pen command: three bytes. */
enum {
    PEN_COMMAND_KIND = 1,   /* 1 = the pen moves */
    PEN_COMMAND_PIXELS = 2, /* how far */
    PEN_COMMAND_SIZE = 3
};

/* Move the pen right by some pixels, if the command's kind is 1. position_before gets the pen's bit position from before
 * the move; it stays as it is when the pen does not move. */
const u8 *text_advance_pen(const u8 *command, u32 *position_before) {
    if (command[PEN_COMMAND_KIND] == 1) {
        S200A220 *state = eToolkit.Unk200a220_Ptr;
        u32 pixels = command[PEN_COMMAND_PIXELS];

        state->TextPixelWidth += pixels;
        *position_before = state->Unk_1c;
        state->Unk_1c += pixels << 2; /* 4 bits per pixel */
    }
    return command + PEN_COMMAND_SIZE;
}

/* sub_3006CA8(r0 = command, r3 = in/out) -> r0 = next command, r3, r4 = 1 */
Next sub_3006CA8(void) {
    u32 position = R3;
    R0 = (uintptr_t)text_advance_pen(G(u8, R0), &position);
    R3 = position;
    R4 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_printNumber ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow);
typedef struct {
    u32 nextDst;
    u32 nextCursor;
    u32 nextSlot;
    u32 lastRowWord;
} call_chatbox_addOffsetToRow_result;
/* generated wrapper: chatbox_addOffsetToRow calls its typed function chatbox_add_offset_to_row directly (C values, no guest registers) */
static inline call_chatbox_addOffsetToRow_result call_chatbox_addOffsetToRow(u32 r1, u32 dstRow, u32 r4, u32 r5,
                                                                             u32 r6) {
    u32 result = chatbox_add_offset_to_row(G(u32, (r6 + (r1 << 6))), G(u32, dstRow));
    return (call_chatbox_addOffsetToRow_result){dstRow + (0x40), r4 + (1), r5 + (1), result};
}

/* chatbox_printNumber: prints a BCD-converted number into the chat box, one
 * character per chatbox_addOffsetToRow call, with optional padding. */

enum {
    VALUE_IS_HALFWORD_FLAG = 0x80, /* value id: read a halfword through the pointer table */
    VALUE_TABLE_INDEX_MASK = 0x7F,
    PAD_BEFORE_DIGITS_FLAG = 0x80, /* width byte: padding goes before the digits */
    PAD_WITH_ONE_FLAG = 0x40,      /* width byte: pad with character 1 instead of 0 */
    DIGIT_BITS = 4,                /* one BCD digit */
    DIGIT_MASK = 0xF,
    SHIFT_LIMIT_chatbox_printNumber = 32 /* shifting a word this far or further gives 0 */
};

/* Text engine parameters, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 Values[]; /* words a text script can print */
} TextValueParams;

/* Cursor state carried between chat-box calls. */
typedef struct {
    u32 dst, cursor, slot;  /* chat-box cursor arguments; each call hands back new values */
    u32 glyphTable;         /* constant across the calls */
    u32 count_or_last_word; /* count of printed characters, or what the last trailing-pad call left */
    u32 printed;            /* characters printed so far */
} PrintState;

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_bcd_convert_guest(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits_guest(u32 bcd) {
    return count_hex_digits_countHexDigits_8000C5C(bcd);
}

/* Logical shift right by a variable amount: only the low byte of the amount
 * counts; a whole word or more gives 0. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= SHIFT_LIMIT_chatbox_printNumber) {
        return 0;
    }
    return value >> amount;
}

/* Draws one character. Updates the cursor state the callee hands back and
 * returns the callee's count_or_last_word value. The digit mask and pad character are
 * not affected by the call. */
static u32 print_char(PrintState *st, u32 offset) {
    call_chatbox_addOffsetToRow_result res =
        call_chatbox_addOffsetToRow(offset, st->dst, st->cursor, st->slot, st->glyphTable);
    st->dst = res.nextDst;
    st->cursor = res.nextCursor;
    st->slot = res.nextSlot;
    return res.lastRowWord;
}

/* A digit or leading pad character: counted, and the count_or_last_word value becomes the new count. */
static void print_counted_char(PrintState *st, u32 offset) {
    print_char(st, offset);
    st->printed += 1;
    st->count_or_last_word = st->printed;
}

ScriptNumberResult chatbox_print_number(Rec_chatbox_print_number_descriptor *descriptor, u32 dst, u32 cursor, u32 slot,
                                        u32 glyphTable, u32 printed) {
    PrintState st = {.dst = dst,
                     .cursor = cursor,
                     .slot = slot,
                     .glyphTable = glyphTable,
                     .count_or_last_word = 0,
                     .printed = printed};

    /* Fetch the value. The high bit of the id selects a 16-bit value through a
     * table; otherwise it is a 32-bit word of the text engine's parameters. */
    u32 value_id = descriptor->unk_01;
    u32 value;
    if (value_id & VALUE_IS_HALFWORD_FLAG) {
        u16 *entry = off_8043C8C[(value_id & VALUE_TABLE_INDEX_MASK)];
        value = *entry;
    } else {
        TextValueParams *params = (TextValueParams *)eToolkit.Unk200a220_Ptr;
        value = params->Values[value_id];
    }

    u32 bcd = call_bcd_convert_guest(value);
    s32 digit_count = call_count_hex_digits_guest(bcd);

    /* Padding: the descriptor's second byte is the field width. Its high bit
     * puts the padding before the digits; the next bit of the remainder selects
     * the pad character 1 instead of 0. */
    u32 width_byte = descriptor->unk_02;
    bool pad_before = width_byte >= PAD_BEFORE_DIGITS_FLAG;
    s32 pad = width_byte - digit_count;
    if (pad_before) {
        pad -= PAD_BEFORE_DIGITS_FLAG;
    }
    u32 pad_char = 0;
    if (pad >= PAD_WITH_ONE_FLAG) {
        pad -= PAD_WITH_ONE_FLAG;
        pad_char = 1;
    }

    /* Leading padding (high-bit variant). */
    if (pad_before) {
        while (pad > 0) {
            pad -= 1;
            print_counted_char(&st, pad_char);
        }
    }

    /* Digits, most significant first, one 4-bit nibble each. */
    s32 shift = DIGIT_BITS * (digit_count - 1);
    do {
        u32 nibble = lsr_by_reg(bcd, shift) & DIGIT_MASK;
        print_counted_char(&st, nibble + 1);
        shift -= DIGIT_BITS;
    } while (shift >= 0);

    /* Trailing padding (default variant). Not counted as printed. */
    if (!pad_before) {
        while (pad > 0) {
            pad -= 1;
            st.count_or_last_word = print_char(&st, pad_char);
        }
    }

    ScriptNumberResult out = {
        .nextScript = (uintptr_t)(descriptor + 1), /* past this script command */
        .dst = st.dst,
        .cursor = st.cursor,
        .slot = st.slot,
        .count_or_last_word = st.count_or_last_word,
        .digits = bcd,
        .printed = st.printed,
    };
    return out;
}

Next chatbox_printNumber(void) {
    ScriptNumberResult out = chatbox_print_number(G(Rec_chatbox_print_number_descriptor, R0), R2, R4, R5, R6, R9);
    R0 = out.nextScript, R2 = out.dst, R4 = out.cursor, R5 = out.slot, R7 = out.count_or_last_word, R8 = out.digits,
    R9 = out.printed;
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchByEntryByte1_3006DA4 ── */
u32 copy_table_block(Rec_copy_table_block_request *request);
RowOffsetsResult apply_row_offsets(const Rec_apply_row_offsets_header *header, const u32 *digit_rows, u32 *dst,
                                   u32 row_number);

enum {
    GLYPH_COMMAND_COPY_BLOCK = 1, /* 2 and 3 draw a number */
    NUMBER_COMMAND_BYTES = 4,
    GLYPH_ROW_BYTES = 0x40
};

/* Run a command that draws a block from a table, or one of the script's numbers. */
GlyphCommandResult run_glyph_command(const GlyphCommand *command, const u32 *digit_rows, u32 *dst, u32 glyph_number) {
    if (command->Kind == GLYPH_COMMAND_COPY_BLOCK) {
        return (GlyphCommandResult){copy_table_block((Rec_copy_table_block_request *)command), 0, glyph_number};
    }
    RowOffsetsResult number =
        apply_row_offsets((const Rec_apply_row_offsets_header *)command, digit_rows, dst, glyph_number);
    return (GlyphCommandResult){(uintptr_t)command + NUMBER_COMMAND_BYTES, number.rows_drawn, number.row_number};
}

/* chatbox_dispatchByEntryByte1_3006DA4(r0 = command, r2 = destination, r4/r5 = glyph counters, r6 = digit graphics,
 * r9 = glyph number) -> r0 = what follows; r2, r4, r5 move on by the glyphs drawn, r9 = glyph number */
Next chatbox_dispatchByEntryByte1_3006DA4(void) {
    u32 saved_r7 = R7;
    GlyphCommandResult result = run_glyph_command(G(GlyphCommand, R0), G(u32, R6), G(u32, R2), R9);
    R0 = result.next;
    R2 += result.glyphs_drawn * GLYPH_ROW_BYTES;
    R4 += result.glyphs_drawn, R5 += result.glyphs_drawn;
    R9 = result.glyph_number;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── copyTableBlockToNextSlot_3006DC8 ── */
/* CopyBytes is reached through a literal-pool pointer, so the call goes to its typed function. */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_copy_bytes_at_address(u32 source, u32 destination, u32 length) {
    copy_bytes_backward(G(u8, source), G(u8, destination), length);
}

/* Part of the block at byte_200A220 that records the latest copy; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x28];
    u32 LastSlotAddress; /* slot that received the latest copy */
    u8 *LastRequestData; /* bytes of the latest request that follow its table index */
} CopyTableRecord;

/* Copies a table-selected source block into the next 64-byte slot of byte_200DD20.
 * Bumps the call counter, looks up {source, length} in byte_8043B54 by the request's
 * index byte, copies into the slot chosen by the slot counter, then advances that
 * counter and records the slot and the request's following data. Returns the slot address. */
u32 copy_table_block(Rec_copy_table_block_request *request) {
    S200A220 *block = &byte_200A220;
    CopyTableRecord *record = (CopyTableRecord *)block;

    /* Bump the call counter. */
    dword_200A250++;

    /* Table entry: {source address, byte count}. */
    const Rec_byte_8043B54 *table_entry = &byte_8043B54[request->unk_02];
    u32 source = table_entry->unk_00;
    u32 length = table_entry->unk_04;

    /* Destination: 64-byte slots, selected by the slot counter. */
    u32 slot = A_byte_200DD20 + (block->TextSlotIndex << 6);

    call_copy_bytes_at_address(source, slot, length);

    /* Advance the slot counter and record the slot and the request position. */
    block->TextSlotIndex++;
    record->LastSlotAddress = slot;
    record->LastRequestData = &request->unk_02 + 1;

    return slot;
}

/* copyTableBlockToNextSlot_3006DC8(r0 = request) -> r0 = copy slot address. Flags are clobbered; callers do not use them. */
Next copyTableBlockToNextSlot_3006DC8(void) {
    R0 = copy_table_block(G(Rec_copy_table_block_request, R0));
    RETURN_TO_CALLER();
}

/* ── chatbox_applyRowOffsets ── */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow);
ChatDigitStep chatbox_digit_step(u32 digit_index, u32 value, u32 started_flags);

enum {
    DIGIT_COUNT_MASK = 0xF,  /* low nibble of the command byte: digits to draw */
    DEFAULT_DIGIT_COUNT = 8, /* used when the command gives a count of 0 */
    SKIP_BLANKS_FLAG = 0x10, /* draw nothing for a blank (suppressed leading zero) */
    ROW_WORDS = 16           /* words in one row of digit graphics */
};

/* The chatbox block behind the toolkit: layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 numbers[]; /* values the script can print, chosen by a 1-based index */
} ChatboxNumberBlock;

/* Draw one of the chatbox's numbers digit by digit: each digit picks a row of the digit graphics.
 * header->unk_02 holds the digit count in its low nibble, header->unk_03 the 1-based number index. */
RowOffsetsResult apply_row_offsets(const Rec_apply_row_offsets_header *header, const u32 *digit_rows, u32 *dst,
                                   u32 row_number) {
    u32 row_info = header->unk_02;
    s32 number_index = header->unk_03;
    const ChatboxNumberBlock *block = (const ChatboxNumberBlock *)eToolkit.Unk200a220_Ptr;
    u32 value = block->numbers[number_index - 1];
    u32 digits_left = row_info & DIGIT_COUNT_MASK;
    u32 digit_flags = 0;
    u32 rows_drawn = 0;
    RowOffsetsResult result;

    /* A count of 0 means 8 digits, and blank digits are then left out. */
    if (digits_left == 0) {
        digits_left = DEFAULT_DIGIT_COUNT;
        digit_flags = SKIP_BLANKS_FLAG;
    }

    do {
        ChatDigitStep step = chatbox_digit_step(digits_left, value, digit_flags);
        value = step.remainder;
        digit_flags = step.started;

        if (!(digit_flags & SKIP_BLANKS_FLAG) || step.tile != 0) {
            chatbox_add_offset_to_row(digit_rows + step.tile * ROW_WORDS, dst);
            dst += ROW_WORDS;
            rows_drawn++;
        }

        row_number++;
        digits_left--;
    } while (digits_left != 0);

    result.remainder = value;
    result.row_number = row_number;
    result.rows_drawn = rows_drawn;
    return result;
}

/* chatbox_applyRowOffsets(r0 = header, r2 = destination, r4/r5 = row counters, r6 = digit graphics, r9 = row number)
 * -> r0 = header + 4, r1 = remainder, r2/r4/r5 advanced once per row drawn, r9 = row number */
Next chatbox_applyRowOffsets(void) {
    /* register form: the caller reads all of these registers after the call. */
    u32 saved_r7 = R7;
    RowOffsetsResult result = apply_row_offsets(G(Rec_apply_row_offsets_header, R0), G(u32, R6), G(u32, R2), R9);
    R0 += 4;
    R1 = result.remainder;
    R2 += result.rows_drawn * (ROW_WORDS * sizeof(u32));
    R4 += result.rows_drawn;
    R5 += result.rows_drawn;
    R9 = result.row_number;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchAnimHandler ── */
u32 queue_anim_data(Rec_queue_anim_data_anim *anim);

/* Run an animation record by its kind, byte 1: the original's table off_3006E90 has the same function for both kinds.
 * Returns where the script goes on. */
static u32 run_anim_record(Rec_queue_anim_data_anim *anim) {
    return queue_anim_data(anim);
}

/* sprite_dispatchAnimHandler(r0 = animation record) -> r0 = where the script goes on */
Next sprite_dispatchAnimHandler(void) {
    R0 = run_anim_record(G(Rec_queue_anim_data_anim, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_queueAnimData ── */
/* Animation data record: byte 1 selects a second frame bank (+2), byte 2 is the frame index.
 * The 0x40-byte frame is copied into the chatbox slot named by the queue's slot index,
 * then that slot index is advanced. Returns the destination slot address, which is also
 * recorded in the sprite work state. */

enum {
    SECOND_BANK_FIRST_FRAME = 2, /* table entries skipped to reach the second bank */
    FRAME_SLOT_SHIFT = 6,        /* log2 of the size of one chatbox slot */
    FRAME_SIZE_sprite_queueAnimData = 1 << FRAME_SLOT_SHIFT
};

/* Sprite work state, layout as this function uses it (the queue depth is in S200A220). */
typedef struct {
    u8 pad_00[0x28];
    u8 *LastSlot;         /* slot that received the latest frame */
    const u8 *RecordData; /* bytes following the latest record's header */
    u8 pad_30[4];
    union {
        u16 SlotIndex; /* next free chatbox slot */
        u8 SlotIndexLow;
    } Next;
} SpriteQueueSlots;

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_copy_bytes_helper(u32 src, u32 dst, u32 count) {
    copy_bytes_backward(G(u8, src), G(u8, dst), count);
}

u32 queue_anim_data(Rec_queue_anim_data_anim *anim) {
    S200A220 *state = &byte_200A220;
    SpriteQueueSlots *queue = (SpriteQueueSlots *)state;

    /* Count one more queued animation. */
    state->InsertDepth++;

    /* Pick the frame: byte 2 is the index, and byte 1 being nonzero selects the second bank. */
    u32 table_index = anim->unk_02;
    if (anim->unk_01 != 0) {
        table_index += SECOND_BANK_FIRST_FRAME;
    }
    /* Table of frame source addresses, stored next to the code in IWRAM. */
    u32 frame_src = anim_frame_sources_rom[table_index];

    /* Copy the frame into the chatbox slot at the current slot index. */
    u8 *slot = &chatboxTextSlots[queue->Next.SlotIndex << FRAME_SLOT_SHIFT];
    call_copy_bytes_helper(frame_src, (uintptr_t)slot, FRAME_SIZE_sprite_queueAnimData);

    /* Advance the slot index. Only the low byte is written back. */
    queue->Next.SlotIndexLow++;

    queue->LastSlot = slot;
    queue->RecordData = (u8 *)(anim + 1);
    return (uintptr_t)slot;
}

Next sprite_queueAnimData(void) {
    u32 anim = R0;
    u32 dst = queue_anim_data(G(Rec_queue_anim_data_anim, anim));
    R0 = dst;
    /* The original's last C/V-setting op is ADDS r0, #3; the final MOV sets only N and Z. */
    SET_FLAGS_ADD(anim, 3);
    SET_FLAGS_NZ(dst);
    RETURN_TO_CALLER();
}

/* ── sprite_skipDescriptorHeader_3006F20 ── */
enum { FOUR_BYTE_COMMAND = 4 };

/* Step over a command of four bytes. */
const u8 *text_skip_four_byte_command(const u8 *command) {
    return command + FOUR_BYTE_COMMAND;
}

/* sprite_skipDescriptorHeader_3006F20(r0 = command) -> r0 = the next command */
Next sprite_skipDescriptorHeader_3006F20(void) {
    R0 = (uintptr_t)text_skip_four_byte_command(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── getOffsetTableEntryOrInlinePtr_3006F24 ── */
/* The jump command names a string of the text archive (byte 2), or goes on right behind itself. */
enum {
    JUMP_TARGET = 2,
    JUMP_TO_NEXT = 0xFF, /* no string: go on behind the command */
    JUMP_COMMAND_SIZE = 3
};

/* The address the text goes on at. */
const u8 *text_jump(const u8 *command) {
    u32 target = command[JUMP_TARGET];

    if (target == JUMP_TO_NEXT) {
        return command + JUMP_COMMAND_SIZE;
    }

    const u16 *archive = eToolkit.Unk200a220_Ptr->TextArchivePtr;
    return (const u8 *)archive + archive[target];
}

/* getOffsetTableEntryOrInlinePtr_3006F24(r0 = command) -> r0 = the next command */
Next getOffsetTableEntryOrInlinePtr_3006F24(void) {
    R0 = (uintptr_t)text_jump(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptor2_3006F42 ── */
enum { TWO_BYTE_COMMAND = 2 };

/* Step over a command of two bytes. */
const u8 *text_skip_two_byte_command(const u8 *command) {
    return command + TWO_BYTE_COMMAND;
}

/* sprite_skipTileDescriptor2_3006F42(r0 = command) -> r0 = the next command */
Next sprite_skipTileDescriptor2_3006F42(void) {
    R0 = (uintptr_t)text_skip_two_byte_command(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── get_variantOffsetPtr ── */
/* Length of the command by its variant, byte 1 */
#define VARIANT_COMMAND_LENGTHS ((const u8 *)(uintptr_t)IWRAM_ROM(A_byte_3006F58))

/* Step over a command whose variant gives its length. */
const u8 *text_skip_variant_command(const u8 *command) {
    return command + VARIANT_COMMAND_LENGTHS[command[1]];
}

/* get_variantOffsetPtr(r0 = command) -> r0 = the next command, r7 = the variant */
Next get_variantOffsetPtr(void) {
    const u8 *command = G(u8, R0);
    R0 = (uintptr_t)text_skip_variant_command(command);
    R7 = command[1];
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptorByType_3006F5C ── */
/* Step over a command whose type, byte 1, gives its length: 2, 2, 3 or 3 bytes. */
const u8 *text_skip_typed_command(const u8 *command) {
    return command + byte_3006F6C[command[1]];
}

/* sprite_skipTileDescriptorByType_3006F5C(r0 = command) -> r0 = the next command, r7 = the type */
Next sprite_skipTileDescriptorByType_3006F5C(void) {
    const u8 *command = G(u8, R0);
    R0 = (uintptr_t)text_skip_typed_command(command);
    R7 = command[1];
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptor3_3006F70 ── */
enum { THREE_BYTE_COMMAND = 3 };

/* Step over a command of three bytes. */
const u8 *text_skip_three_byte_command(const u8 *command) {
    return command + THREE_BYTE_COMMAND;
}

/* sprite_skipTileDescriptor3_3006F70(r0 = command) -> r0 = the next command */
Next sprite_skipTileDescriptor3_3006F70(void) {
    R0 = (uintptr_t)text_skip_three_byte_command(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_lookupTileStepOffset_3006F74 ── */
/* Length of the command by its kind, byte 1 */
#define BOX_COMMAND_LENGTHS ((const u8 *)(uintptr_t)IWRAM_ROM(A_byte_3006F84))

/* Step over a command whose kind gives its length. */
const u8 *text_skip_box_command(const u8 *command) {
    return command + BOX_COMMAND_LENGTHS[command[1]];
}

/* sprite_lookupTileStepOffset_3006F74(r0 = command) -> r0 = the next command, r7 = the kind */
Next sprite_lookupTileStepOffset_3006F74(void) {
    const u8 *command = G(u8, R0);
    R0 = (uintptr_t)text_skip_box_command(command);
    R7 = command[1];
    RETURN_TO_CALLER();
}

/* ── chatbox_blitGlyph ── */
enum {
    GLYPH_ROWS = 12,
    GLYPH_BITS_PER_PIXEL = 4,
    GLYPH_ROW_BITS_chatbox_blitGlyph = 64,
    WORD_BITS_chatbox_blitGlyph = 32,
    WORD_BIT_MASK = WORD_BITS_chatbox_blitGlyph - 1,
    TEXT_ROW_STRIDE = 0x60,
    TEXT_ROW_WORDS = TEXT_ROW_STRIDE / sizeof(u32),
    TEXT_SPILL_WORD = 2
};

/* Chatbox colour selection, as used by the glyph renderer. */
typedef struct {
    u8 pad_00[0x1D0];
    u16 TextColor;
} ChatboxGlyphColor;

/* Variable shifts use the low byte of the count and discard all bits at word width. */
static u32 shift_left(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= WORD_BITS_chatbox_blitGlyph) {
        return 0;
    }
    return value << amount;
}

static u32 shift_right(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= WORD_BITS_chatbox_blitGlyph) {
        return 0;
    }
    return value >> amount;
}

/* Draw a dialog glyph at the current bit position and advance the text cursor. */
static void blit_glyph(u32 character, Chatbox *chatbox, u32 position, const u32 *color_offsets) {
    u32 *dest = &unk_200BEA0[position >> 5];
    u32 shift = position & WORD_BIT_MASK;
    const Rec_byte_86ACD60 *glyph = &chatboxFontGlyphTiles_86ACD60[character * GLYPH_ROWS];
    u32 width = byte_8043CA4[character];
    u32 width_bits = width * GLYPH_BITS_PER_PIXEL;

    chatbox->TileBufferOffset += width;
    chatbox->TextDrawBitPos = position + width_bits;

    /* Trim pixels beyond the glyph's width from the second word. */
    u32 right_trim = GLYPH_ROW_BITS_chatbox_blitGlyph - width_bits;
    u32 color = color_offsets[((ChatboxGlyphColor *)chatbox)->TextColor];
    u32 spill_shift = WORD_BITS_chatbox_blitGlyph - shift;

    for (u32 row = 0; row < GLYPH_ROWS; row++) {
        u32 left = glyph[row].unk_00 + color;
        u32 right = glyph[row].unk_04 + color;

        right = shift_right(shift_left(right, right_trim), right_trim);

        /* Preserve the preceding glyph's pixels in the first destination word. */
        u32 first = shift_left(left, shift) | dest[0];
        u32 second = shift_right(left, spill_shift) | shift_left(right, shift);
        u32 third = shift_right(right, spill_shift);

        dest[0] = first;
        dest[1] = second;
        dest[TEXT_SPILL_WORD] = third;
        dest += TEXT_ROW_WORDS;
    }
}

Next chatbox_blitGlyph(void) {
    blit_glyph(R1, G(Chatbox, R5), R6, G(u32, IWRAM_ROM(A_dword_3006B84)));
    R3 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── chatbox_renderLineSubtitleGfx_03007038 ── */
/* Sizes of the subtitle blit. */
enum {
    WORD_BITS = 32,
    BITS_PER_PIXEL_SHIFT = 2,                                         /* 4 bits per pixel */
    GLYPH_ROW_BITS = 2 * WORD_BITS,                                   /* a source row is two words */
    SUBTITLE_ROWS = 12,                                               /* rows per line */
    SUBTITLE_SRC_ROW_WORDS = 2,                                       /* source words per row */
    SUBTITLE_SRC_LINE_WORDS = SUBTITLE_ROWS * SUBTITLE_SRC_ROW_WORDS, /* source words per line index */
    SUBTITLE_DST_STRIDE = 0x60,                                       /* bytes per destination row */
    SUBTITLE_DST_STRIDE_WORDS = SUBTITLE_DST_STRIDE / sizeof(u32)
};

/* The destination words a shifted source row covers. */
enum { DST_FIRST_WORD = 0, DST_MIDDLE_WORD = 1, DST_LAST_WORD = 2 };

/* Shifts where the amount is the low byte of the value given, and an amount of
 * a whole word or more gives 0. */
static u32 lsl_u32(u32 value, u32 amount) {
    amount &= 0xFF;
    return amount >= WORD_BITS ? 0 : value << amount;
}

static u32 lsr_u32(u32 value, u32 amount) {
    amount &= 0xFF;
    return amount >= WORD_BITS ? 0 : value >> amount;
}

/* Packs one subtitle line's glyph rows into the bitmap at pixel offset x_pixel,
 * OR-ing the first word into what is already there. */
void pack_subtitle_line(u32 line_index, u32 x_pixel) {
    u32 *dst = &unk_200BEA0[x_pixel >> 5];      /* word-aligned destination */
    u32 bit_offset = x_pixel & (WORD_BITS - 1); /* bit position inside that word */
    u32 out_shift = WORD_BITS - bit_offset;     /* bits carried into the next word */
    const u32 *src = (const u32 *)chatboxFontGlyphTiles_86ACD60 + SUBTITLE_SRC_LINE_WORDS * line_index;
    u32 width_shift = GLYPH_ROW_BITS - (byte_8043CA4[line_index] << BITS_PER_PIXEL_SHIFT);

    for (u32 row = 0; row < SUBTITLE_ROWS; row++) {
        u32 src0 = src[0];
        u32 src1 = src[1];

        /* Keep only the glyph's bits: shift the top off, then back. */
        u32 src1_masked = lsr_u32(lsl_u32(src1, width_shift), width_shift);

        u32 new0 = lsl_u32(src0, bit_offset) | dst[DST_FIRST_WORD];
        u32 new1 = lsr_u32(src0, out_shift) | lsl_u32(src1_masked, bit_offset);
        u32 new2 = lsr_u32(src1_masked, out_shift);

        dst[DST_FIRST_WORD] = new0;
        dst[DST_MIDDLE_WORD] = new1;
        dst[DST_LAST_WORD] = new2;

        src += SUBTITLE_SRC_ROW_WORDS;
        dst += SUBTITLE_DST_STRIDE_WORDS;
    }
}

/* chatbox_renderLineSubtitleGfx_03007038 (0x03007038): r1 = line index, r6 = x pixel. The loop's last
 * instruction is "mov r0, #0x60", so r0 leaves as the destination stride. */
Next chatbox_renderLineSubtitleGfx_03007038(void) {
    pack_subtitle_line(R1, R6);
    R0 = SUBTITLE_DST_STRIDE;
    R3 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── chatbox_drawCustomBoxTiles_30070B4 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

enum {
    BOX_TILE_COLUMNS = 4, /* tiles of a source block, side by side */
    BOX_TILE_WORDS = 8,   /* rows of a tile */
    BOX_SOURCE_ROW = 24,  /* words from one row of pixels to the next */
    BOX_TILES_SIZE = 0xF00,
    BOX_TILES_VRAM = 0x6015700,

    /* where the tiles of box type 1 and of box type 2 start in the buffer, in words */
    BOX_TYPE_NAME = 1,
    BOX_TYPE_NAME_START = 0x80 / 4,
    BOX_TYPE_OTHER_START = 0x680 / 4,

    DROPPED_NAME_DRAWN = 2
};

/* Four tiles of a box: their pixels, and for each the bytes from it to the next one in the buffer */
typedef struct {
    const u32 *Pixels; /* NULL ends the list */
    u8 Step[BOX_TILE_COLUMNS];
} BoxTileBlock;

/* Build the tiles of a custom chatbox (box type 0, 1 or 2) and queue them to VRAM. */
void draw_custom_box_tiles(u32 box_type) {
    const BoxTileBlock *const *layouts = (const BoxTileBlock *const *)(uintptr_t)IWRAM_ROM(A_off_300720C);
    u32 *tile = dword_200CDA0;
    if (box_type == BOX_TYPE_NAME) {
        tile += BOX_TYPE_NAME_START;
    } else if (box_type != 0) {
        tile += BOX_TYPE_OTHER_START;
    }

    for (const BoxTileBlock *block = layouts[box_type]; block->Pixels != NULL; block++) {
        for (u32 column = 0; column < BOX_TILE_COLUMNS; column++) {
            const u32 *pixels = block->Pixels + column;
            for (u32 row = 0; row < BOX_TILE_WORDS; row++) {
                tile[row] = *pixels;
                pixels += BOX_SOURCE_ROW;
            }
            tile += block->Step[column] / sizeof(*tile);
        }
    }

    queue_eight_word_transfer(A_dword_200CDA0, BOX_TILES_VRAM, BOX_TILES_SIZE);

    Chatbox *chatbox = eToolkit.ChatboxPtr;
    if (mask_chatbox_flags_3e(FLAGS_3E_UNK_0400, chatbox) != 0) {
        chatbox->DroppedName = DROPPED_NAME_DRAWN;
    }
}

/* chatbox_drawCustomBoxTiles_30070B4(r0 = box type) */
Next chatbox_drawCustomBoxTiles_30070B4(void) {
    draw_custom_box_tiles(R0);
    RETURN_TO_CALLER();
}
