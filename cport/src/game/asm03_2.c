/*
 * asm03_2.c: readable functions of bn6f asm03_2.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── renderTextGfx_8045F8C ── */
/* Calls the text renderer at textGfx_renderScriptToBuffer_3006B94 (Thumb) with r0 = entry pointer and returns r0.
 * The original preserves r8/r9 through its push/pop sequence and leaves r1 equal to the
 * entry value of r8, so the same is reproduced here. */
static u32 call_text_renderer_raw(u32 entry_ptr) {
    /* register form: calls through a code address; restores r8/r9 and sets r1 to the
     * entry r8 as the original's pop sequence does */
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    R0 = entry_ptr;
    GUEST_CALL_ADDR(A_textGfx_renderScriptToBuffer_3006B94 + 1);
    R8 = saved_r8;
    R9 = saved_r9;
    R1 = saved_r8;
    return R0;
}

/* Points the toolkit's text buffer at 'text_base', then renders the entry at 'entry_index'
 * of the halfword offset table found at 'text_base'. Returns r0 as the renderer leaves it. */
u32 render_text_entry(u16 *text_base, u32 entry_index, Toolkit *toolkit) {
    S200A220 *text_buffer = toolkit->Unk200a220_Ptr;
    text_buffer->Unk_40 = (uintptr_t)text_base;

    u32 entry_offset = text_base[entry_index];
    return call_text_renderer_raw((uintptr_t)text_base + entry_offset);
}

/* renderTextGfx_8045F8C(r0 = text base, r1 = entry index, r10 = toolkit) */
Next renderTextGfx_8045F8C(void) {
    R0 = render_text_entry(G(u16, R0), R1, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sprite_runDefaultAnimation ── */
/* sprite_runDefaultAnimation: 08045FBC-08045FC6 THUMB, bn6f asm03_2.s:39.
 * Pushes lr and r0-r3 as a guest frame (r0 at sp-20 .. lr at sp-4), sets
 * r0 = r3 = 0, then jumps to loc_8045FEE, which consumes the frame.
 *
 * loc_8045FEE has no A_ macro, so its address is given as a literal.
 * The jump is made through GUEST_CALL_ADDR; if the callee's register
 * changes are not restored by the callee itself, the preservation check
 * will still report them. */

/* Enter loc_8045FEE with r0 = r0_val and r3 = r3_val.
 * Register form: GUEST_CALL_ADDR runs guest code at a label address
 * that no generated wrapper covers. */
static void call_loc_8045FEE(u32 r0_val, u32 r3_val) {
    R0 = r0_val;
    R3 = r3_val;
    GUEST_CALL_ADDR(0x08045FEE);
}

/* Write the argument frame at frame (= the new sp) and hand off to
 * loc_8045FEE with r0 = 0 and r3 = 0, as the original does. */
static void run_default_animation(Rec_run_default_animation_frame *frame, u32 r0, u32 r1, u32 r2, u32 r3, u32 lr) {
    frame->unk_00 = r0;
    frame->unk_04 = r1;
    frame->unk_08 = r2;
    frame->unk_0C = r3;
    frame->unk_10 = lr;
    call_loc_8045FEE(0, 0);
}

/* Thin adapter. The guest frame must be on the stack before the callee
 * runs, because loc_8045FEE pops it, so SP is lowered here and the typed
 * function writes into it. Register form: the SP change is the guest
 * stack frame itself. */
Next sprite_runDefaultAnimation(void) {
    SP -= 20;
    run_default_animation(G(Rec_run_default_animation_frame, SP), R0, R1, R2, R3, LR);
    RETURN_TO_CALLER();
}

/* ── sub_8045FC6 ── */
/* register form: the shared body loc_8045FEE takes over the stack frame built here (the caller's
 * four argument words and return address) and pops it before returning. The frame must therefore
 * be on the guest stack, and the body's two selectors are passed in registers; no wrapper or typed
 * function for loc_8045FEE exists, so no C form can express this. */
static void push_frame_and_run_shared_body(void) {
    /* push {lr}; push {r0-r3} */
    SP -= 20;
    ST32(SP, R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, R2);
    ST32(SP + 12, R3);
    ST32(SP + 16, LR);

    R0 = 1;
    R3 = 0;
    GUEST_CALL(loc_8045FEE);
}

/* Entry variant 1 of the shared routine: runs it with the first selector set to 1 and the
 * second to 0, keeping the caller's arguments saved for the shared body. */
void enter_shared_body_variant_1(void) {
    push_frame_and_run_shared_body();
}

/* sub_8045FC6: run the shared routine at loc_8045FEE, variant 1 */
Next sub_8045FC6(void) {
    enter_shared_body_variant_1();
    RETURN_TO_CALLER();
}

/* ── sprite_runAnimationScript ── */
/* Entry-point stack frames, taken from the assembly (they differ from the task's byte counts):
 * - loc_8045FE4 does its own push {lr} / push {r0-r3}, so nothing is on the stack at entry.
 * - loc_8045FEE is reached after one such pair, so 20 bytes (r0-r3, lr) are on the stack.
 *   r0-r3 are popped BEFORE the opcode stream runs, so the r2/r3 it leaves must survive. */

/* Run the opcode stream. It starts with r1 = r8, and r8, r9 and r12 are kept across it.
 * r2/r3 are left as the stream leaves them.
 * register form: call through a code address that also saves high registers. */
static void run_opcode_stream(u32 stream, u32 arg2, u32 arg3) {
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    u32 saved_r12 = R12;

    R0 = stream;
    R1 = saved_r8;
    R2 = arg2;
    R3 = arg3;
    GUEST_CALL_ADDR(A_sprite_runAnimationOpcodeStream_8046154 + 1);

    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* Start one animation script of a sprite.
 *   mode, flag:    stored in bytes 3 and 4 of the sprite work state
 *   script_table:  halfword offsets (relative to the table) of each animation's script
 *   anim:          low half = animation number, high half = byte offset into dword_3006B84
 * Returns the word at dword_200A25C after the script has run. */
static u32 run_animation_script(u32 mode, u32 flag, u16 *script_table, u32 anim,
                                u32 arg2, u32 arg3) {
    S200A220 *work = eToolkit.Unk200a220_Ptr;
    work->Unk_03 = mode;
    work->Unk_04 = flag;
    work->Unk_38 = LD32(IWRAM_ROM(A_dword_3006B84) + (anim >> 16));

    u32 anim_index = anim & 0xFFFF;
    u32 stream = (uintptr_t)script_table + script_table[anim_index];
    run_opcode_stream(stream, arg2, arg3);

    return dword_200A25C;
}

/* register form: takes the caller's pushed r0-r3 back off the guest stack. */
static void pop_saved_args(void) {
    R0 = LD32(SP);
    R1 = LD32(SP + 4);
    R2 = LD32(SP + 8);
    R3 = LD32(SP + 12);
    SP += 16;
}

Next sprite_runAnimationScript(void) {
    R0 = run_animation_script(1, 1, G(u16, R0), R1, R2, R3);
    R1 = A_byte_200A220;
    RETURN_TO_CALLER();
}

Next loc_8045FE4(void) {
    R0 = run_animation_script(2, 0, G(u16, R0), R1, R2, R3);
    R1 = A_byte_200A220;
    RETURN_TO_CALLER();
}

Next loc_8045FEE(void) {
    u32 mode = R0;
    u32 flag = R3;
    pop_saved_args();
    R0 = run_animation_script(mode, flag, G(u16, R0), R1, R2, R3);
    R1 = A_byte_200A220;
    RETURN_POP_FRAME(0u); /* only the pushed lr is left */
}

/* ── sprite_queueTileGrid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueTileGrid;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueTileGrid call_sprite_queueOamEntryThunk_802FE28_sprite_queueTileGrid(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueTileGrid){ R5, R6, R7 };
}

/* Layout of one 8-byte entry in the tile grid table */
enum {
    TILE_GRID_ENTRY_SIZE   = 8,
    oTileGridEntry_Attr2   = 0,  /* u32: attr2 of the first cell */
    oTileGridEntry_Layer   = 4,  /* u8: OAM queue layer */
    oTileGridEntry_Priority = 5, /* u8: OBJ priority (attr2 bits 10-11) */
    oTileGridEntry_ListPos = 6   /* u8: position within the queue */
};

#define TILE_GRID_ATTR01      0x40000000u /* 16x16 sprite */
#define TILE_GRID_CELL_PIXELS 0x10
#define TILE_GRID_CELL_TILES  4

/* Queue a columns x rows grid of 16x16 sprites with its top-left corner at (x, y).
 * Tile numbers run consecutively through the grid, row by row.
 * At least one cell is queued, even if a count is zero or negative. */
static void queue_tile_grid(u32 gridId, u32 columns, u32 rows, u32 x, u32 y) {
    Rec_byte_80460BC *entry = G(Rec_byte_80460BC, A_byte_80460BC + gridId * TILE_GRID_ENTRY_SIZE);
    u32 tileAttr2 = entry->unk_00;

    do {
        u32 cellX = x;
        u32 columnsLeft = columns;

        do {
            u32 attr01 = TILE_GRID_ATTR01 | (cellX << 16) | y;
            u32 attr2 = tileAttr2 | ((u32)entry->unk_05 << 10);

            call_sprite_queueOamEntryThunk_802FE28_sprite_queueTileGrid(attr01, attr2,
                                                   entry->unk_04,
                                                   entry->unk_06);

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_FillByEightWords_result;
/* register form: generated wrapper: FillByEightWords has no typed C interface yet */
static inline call_FillByEightWords_result call_FillByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(FillByEightWords);
    return (call_FillByEightWords_result){ R1 };
}

typedef struct { u32 r2; } call_ZeroFillByEightWords_result;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result){ R2 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r8, r10, r12; } call_sub_80461D0_result;
/* register form: generated wrapper: sprite_blitTileEntryToBitBuffer has no typed C interface yet */
static inline call_sub_80461D0_result call_sub_80461D0(u32 r1) {
    R1 = r1;
    GUEST_CALL(sprite_blitTileEntryToBitBuffer);
    return (call_sub_80461D0_result){ R0, R3, R4, R5, R6, R8, R10, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r12; bool z, n, c, v; } call_sub_8046290_result;
/* register form: generated wrapper: sprite_buildTileBufferAndQueueGfx_8046290 has no typed C interface yet */
static inline call_sub_8046290_result call_sub_8046290(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_buildTileBufferAndQueueGfx_8046290);
    return (call_sub_8046290_result){ R0, R1, R2, R3, R8, R9, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Animation opcode stream parser.
 * Initializes a Toolkit animation-state block, fills/zeroes scratch buffers,
 * then decodes a byte-coded opcode stream via a jump table or helper calls
 * until a handler clears the continue flag. A finalizer processes the result.
 */

/* register form: jump-table handlers and sprite_blitTileEntryToBitBuffer read/write R4-R7 through the
 * register file; there is no typed interface that carries these per-call. */
static void parse_stream(Rec_parse_stream_r0 *stream_ptr, Toolkit *toolkit, u32 src, u32 saved_r3,
                         u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    /* Fetch the Toolkit's animation-state structure. */
    Rec_parse_stream_state *state = G(Rec_parse_stream_state, LD32((u32)(uintptr_t)toolkit + oToolkit_Unk200a220_Ptr));

    /* Slot index = stream_id << 3, stored as a byte. */
    u32 slot = entry_r4 << 3;

    /* Initialize the state block for this animation packet. */
    ST8((u32)(uintptr_t)state + 0x00, slot);
    ST8((u32)(uintptr_t)state + 0x01, 0);
    ST8((u32)(uintptr_t)state + 0x02, entry_r5);
    ST32((u32)(uintptr_t)state + 0x18, entry_r6);
    ST32((u32)(uintptr_t)state + 0x1C, 0);
    ST32((u32)(uintptr_t)state + 0x20, src);
    ST32((u32)(uintptr_t)state + 0x24, entry_r7);
    ST32((u32)(uintptr_t)state + 0x30, 0);
    ST32((u32)(uintptr_t)state + 0x34, 0);
    ST32((u32)(uintptr_t)state + 0x3C, 0);

    /* Fill scratch: (slot * (bank<<4)) 8-word blocks from the block table. */
    u32 bank16 = entry_r5 << 4;
    u32 fill_count = slot * bank16;
    u32 fill_block = LD32((u32)(uintptr_t)state + 0x38);
    call_FillByEightWords(src, fill_count, fill_block);
    call_ZeroFillByEightWords(entry_r7, R1);

    /* Opcode decode loop.  R3 is the continue flag; handlers modify R0-R7. */
    Rec_parse_stream_r0 *r0 = stream_ptr;
    u32 r3 = 1;
    u32 r4 = fill_count;
    u32 r5 = bank16;
    u32 r6 = (u32)(uintptr_t)stream_ptr;
    u32 r7 = entry_r7;

    while (r3 != 0) {
        u32 op = LD8((u32)(uintptr_t)r0);
        if ((s32)op >= 0xE5) {
            /* Long opcode (>= 0xE5): dispatch through jump table at off_80460F4. */
            u32 idx = (op - 0xE5) << 2;
            R7 = A_off_80460F4;
            u32 handler = LD32(R7 + idx);
            R0 = (u32)(uintptr_t)r0; R1 = op; R3 = r3; R4 = r4; R5 = r5; R6 = r6;
            GUEST_CALL_ADDR(handler);
            r0 = G(Rec_parse_stream_r0, R0); r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7;
        } else if (op == 0xE4) {
            /* Two-byte opcode: argument = next byte + 0xE4. */
            u32 arg = LD8((u32)(uintptr_t)r0 + 1) + 0xE4;
            R0 = (u32)(uintptr_t)r0; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7;
            call_sub_80461D0(arg);
            r0 = G(Rec_parse_stream_r0, R0 + 2); r3 = R3; r4 = R4; r5 = R5; r6 = R6;
        } else {
            /* Single-byte opcode (< 0xE4): argument is the opcode itself. */
            R0 = (u32)(uintptr_t)r0; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7;
            call_sub_80461D0(op);
            r0 = G(Rec_parse_stream_r0, R0 + 1); r3 = R3; r4 = R4; r5 = R5; r6 = R6;
        }
    }

    /* Finalizer: processes the saved third argument (original's pop {r0}; bl sprite_buildTileBufferAndQueueGfx_8046290). */
    call_sub_8046290(saved_r3);

    /* Restore callee-saved registers (original's pop {r4-r7}). */
    R4 = entry_r4; R5 = entry_r5; R6 = entry_r6; R7 = entry_r7;
}

/* sprite_runAnimationOpcodeStream_8046154(r0 = stream ptr, r2 = src data, r3 = finalizer arg,
 *             r4 = stream ID, r5 = bank, r6 = base ptr, r7 = dest buf, r10 = toolkit) */
Next sprite_runAnimationOpcodeStream_8046154(void) {
    parse_stream(G(Rec_parse_stream_r0, R0), G(Toolkit, R10), R2, R3, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sprite_blitTileEntryToBitBuffer ── */
/* ARM register-specified shifts: only the bottom byte of the amount counts,
 * and any amount of 32 or more shifts every bit out. */
static u32 lsl_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    return amount >= 32 ? 0 : value << amount;
}

static u32 lsr_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    return amount >= 32 ? 0 : value >> amount;
}

/* Blit context at A_byte_200A220 */
enum {
    CTX_ROW_PITCH   = 0x00, /* byte: destination bytes advanced per row */
    CTX_TABLE_SEL   = 0x03, /* byte: selects which advance table to use */
    CTX_SRC_BASE    = 0x18, /* dword_200A238: tile data base */
    CTX_BIT_CURSOR  = 0x1C, /* dword_200A23C: write position, in bits */
    CTX_BUF_BASE    = 0x20, /* dword_200A240: bit buffer base */
    CTX_BIAS        = 0x38, /* dword_200A258: added to both words of each row */
    CTX_ADVANCE_SUM = 0x3C  /* dword_200A25C: running total of advances */
};

#define BLIT_ROWS        12
#define BLIT_ROW_BYTES   8
#define BLIT_ENTRY_BYTES 0x60

typedef struct {
    u32 remaining_bits; /* bits the entry reaches past the first buffer word */
    u32 last_dst;       /* destination of the last row written */
    u32 rows_left;      /* loop counter after the loop: 0xFFFFFFFF */
    u32 span;           /* advance * 4 + starting bit offset */
} BlitTileResult;

/* Blits one 12-row tile entry (96 bytes) into the bit buffer at the current
 * bit cursor, shifted by the cursor's sub-word offset, then advances the
 * cursor by the entry's width. */
static BlitTileResult blit_tile_entry(u32 entry_index) {
    S200A220 *ctx = G(S200A220, A_byte_200A220);

    u32 bias = ctx->Unk_38;
    u32 cursor = ctx->Unk_1c;
    u32 bit_shift = cursor & 31;                                  /* offset within the word */
    u32 dst = ctx->Unk_20 + (cursor >> 5) * 4;       /* word containing the cursor */
    u32 src = ctx->Unk_18 + entry_index * BLIT_ENTRY_BYTES;

    /* Width of this entry, from the table chosen by the mode byte */
    u32 table_sel = (u32)ctx->Unk_03 << 2;
    u8 *advance_table = off_8046284[table_sel / sizeof(*off_8046284)];
    u32 advance = advance_table[entry_index];

    /* Advance the running totals */
    ctx->Unk_3c = ctx->Unk_3c + advance;
    u32 advance_bits = advance << 2;
    ctx->Unk_1c = cursor + advance_bits;

    u32 trim_shift = 0x40 - advance_bits;   /* trims the high word of each row */
    u32 span = advance_bits + bit_shift;    /* how far this entry reaches in bits */

    u32 last_dst = dst;
    s32 rows_left = BLIT_ROWS - 1;
    do {
        /* Named addresses for the second source word and the two following
         * bit-buffer words of this row (plain byte offsets, no struct known) */
        u32 *src_second_word = G(u32, src + 4);
        u32 *dst_next_word = G(u32, dst + 4);
        u32 *dst_word_after = G(u32, dst + 8);

        u32 w0 = LD32(src) + bias;
        u32 w1 = *src_second_word + bias;
        w1 = lsr_by_reg(lsl_by_reg(w1, trim_shift), trim_shift);

        /* Bits of w1 that spill into the next word */
        u32 spill = lsr_by_reg(w1, 32 - bit_shift);

        /* Shift the row into place and merge it with the existing word */
        u32 new_w1 = lsl_by_reg(w1, bit_shift) | lsr_by_reg(w0, 32 - bit_shift);
        u32 kept = lsr_by_reg(lsl_by_reg(LD32(dst), 32 - bit_shift), 32 - bit_shift);
        u32 new_w0 = lsl_by_reg(w0, bit_shift) | kept;

        ST32(dst, new_w0);
        last_dst = dst;

        /* Write the following words only if the entry reaches into them */
        if (span > 0x20) {
            *dst_next_word = new_w1;
            if ((span - 0x20) > 0x20)
                *dst_word_after = spill;
        }

        src += BLIT_ROW_BYTES;
        dst += ctx->Unk_00;
        rows_left--;
    } while (rows_left >= 0);

    /* remaining_bits is span - 0x20, or span - 0x40 when the second word test ran */
    BlitTileResult result;
    result.remaining_bits = (span > 0x20) ? span - 0x40 : span - 0x20;
    result.last_dst = last_dst;
    result.rows_left = rows_left;
    result.span = span;
    return result;
}

/* Animation-opcode adapter: entry index in, the four result values out */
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
typedef struct { u32 r3, r7; } call_QueueEightWordAlignedGFXTransfer_result_sub_8046290;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_8046290 call_QueueEightWordAlignedGFXTransfer_sub_8046290(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_8046290){ R3, R7 };
}

/* Work area describing the graphic to be rearranged. */
#define GFX_WIDTH_BYTE     byte_200A220    /* source row stride in bytes */
#define GFX_BLOCK_ROWS     byte_200A222    /* number of rows of blocks */
#define GFX_SKIP_TRANSFER  byte_200A224    /* nonzero: only build the buffer */
#define GFX_SOURCE_PTR     dword_200A240
#define GFX_BUFFER_PTR     dword_200A244

typedef struct {
    u32 size;       /* bytes written to the buffer */
    u32 vramDest;
    u32 r3;         /* skip flag, or what the queue routine leaves in r3 */
    u32 lastRead;   /* r8: end of the last half-block read */
    u32 columns;    /* r9: blocks per row */
} TileBuildResult;

/* Copy one 8x8 tile (8 rows of 4 bytes, `stride` bytes apart) from a linear bitmap. */
static void copy_tile(Rec_copy_tile_dest *dest, u32 src, u32 stride) {
    for (u32 pair = 0; pair < 4; pair++) {
        dest[pair].unk_00 = LD32(src);
        dest[pair].unk_04 = LD32(src + stride);
        src += stride * 2;
    }
}

/* Rearrange a linear bitmap into tiles, in blocks of 2x2 tiles, into the work buffer,
 * then queue the buffer for transfer to vramDest unless the skip flag is set. */
static TileBuildResult build_and_queue_tiles(u32 vramDest, u32 lastRead) {
    u32 blockRows = GFX_BLOCK_ROWS;
    u32 stride = GFX_WIDTH_BYTE.Unk_00;
    u32 columns = stride >> 3;
    u32 rowSrc = GFX_SOURCE_PTR;
    u32 dest = GFX_BUFFER_PTR;
    u32 row = 0;

    do {
        for (u32 column = 0; column < columns; column++) {
            u32 src = rowSrc + column * 8;

            /* top pair of tiles, then the bottom pair 8 pixel rows further down */
            for (u32 half = 0; half < 2; half++) {
                copy_tile(G(Rec_copy_tile_dest, dest), src, stride);
                copy_tile(G(Rec_copy_tile_dest, dest + 0x20), src + 4, stride);
                dest += 0x40;
                lastRead = src + 8;
                src += stride * 8;
            }
        }
        rowSrc += stride * 16;
        row++;
    } while (row != blockRows);

    u32 buffer = GFX_BUFFER_PTR;
    u32 size = dest - buffer;
    u32 skip = GFX_SKIP_TRANSFER;

    TileBuildResult result = { size, vramDest, skip, lastRead, columns };
    if (skip == 0)
        result.r3 = call_QueueEightWordAlignedGFXTransfer_sub_8046290(buffer, vramDest, size).r3;
    return result;
}

/* sprite_buildTileBufferAndQueueGfx_8046290(r0 = VRAM destination) -> r0 = bytes built */
Next sprite_buildTileBufferAndQueueGfx_8046290(void) {
    TileBuildResult result = build_and_queue_tiles(R0, R8);
    R0 = result.size;
    R1 = result.vramDest, R2 = result.size;
    R3 = result.r3;
    R8 = result.lastRead;
    R9 = result.columns;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_804634C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct bitmap_reveal_result bitmap_reveal_step(u32 incoming_value);
typedef struct { u32 reveal_result; u32 reveal_out_a; u32 reveal_out_b; } call_sub_8046356_result;
/* generated wrapper: bitmapRevealStep_8046356 calls its typed function bitmap_reveal_step directly (C values, no guest registers) */
static inline call_sub_8046356_result call_sub_8046356(u32 incoming_value) {
    struct bitmap_reveal_result result = bitmap_reveal_step(incoming_value);
    return (call_sub_8046356_result){ result.incoming_plus_one, result.step_counter, result.bit_offset };
}

/* sprite_advanceColumnRevealStep_804634C: advances the column-reveal bitmap effect one step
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

/* sub_804634C(r0 = input) -> r0 r3 r4 r6 */
Next sub_804634C(void) {
    sub_804634C_result result = sub_804634C_body(R0);
    R0 = result.reveal_result;
    R3 = result.cleared_zero;
    R4 = result.reveal_out_a;
    R6 = result.reveal_out_b;
    RETURN_TO_CALLER();
}

/* ── bitmapRevealStep_8046356 ── */
/* bitmapRevealStep_8046356 - advance the animated bitmap reveal whose state lives at
 * A_byte_200A220.
 *
 * State block fields (absolute addresses within the block):
 *   A_byte_200A220   byte   row stride in bytes
 *   A_byte_200A221   byte   step counter, bumped once per call
 *   A_dword_200A23C  dword  packed bit position: stride * 112 * counter
 *   A_dword_200A240  dword  base address of the bitmap row words
 *   A_dword_200A258  dword  pixel mask for the column being drawn
 *
 * The packed position splits into a word index (>> 5, scaled to bytes by
 * << 2) and a bit offset within the word (& 0x1F).  The mask with its low
 * `bit` bits cut off is OR-ed into 12 row words spaced `stride` bytes
 * apart, starting at the indexed word.  Stores are skipped entirely when
 * the bit offset is zero.  Afterwards the counter is bumped and the packed
 * position is rewritten as stride * 14 * 8 * counter.
 *
 * The incoming value is handed back plus one.  The carry and overflow
 * flags come from that add; the negative and zero flags are forced clear
 * by the final constant one. */


struct bitmap_reveal_result bitmap_reveal_step(u32 incoming_value)
{
    S200A220 *state = G(S200A220, A_byte_200A220);     /* reveal state block */

    u32 packed = dword_200A23C;     /* packed bit position */
    u32 rows   = dword_200A240;     /* base of the bitmap row words */
    u32 mask   = dword_200A258;     /* pixel mask for this column */
    u32 stride = state->Unk_00;                /* row stride in bytes */

    u32 bit     = packed & 0x1F;
    u32 row     = rows + ((packed >> 5) << 2);
    u32 pattern = (mask >> bit) << bit;     /* mask, low `bit` bits cleared */

    for (s32 i = 0; i < 12; i++) {
        u32 word = LD32(row) | pattern;
        if (bit != 0)
            ST32(row, word);                /* stores are skipped at bit offset 0 */
        row += stride;
    }

    u32 step_counter = (u32)byte_200A221 + 1;     /* step counter, bumped per call */
    byte_200A221 = step_counter;

    u32 new_packed = ((stride * 14) << 3) * step_counter;
    dword_200A23C = new_packed;

    struct bitmap_reveal_result result;
    result.incoming_plus_one = incoming_value + 1;
    result.packed_position   = new_packed;
    result.state_base        = (uintptr_t)state;
    result.one               = 1;
    result.step_counter      = step_counter;
    result.bit_offset        = bit;
    result.column_factor     = 14;
    return result;
}

Next bitmapRevealStep_8046356(void) {
    struct bitmap_reveal_result result = bitmap_reveal_step(R0);
    R0 = result.incoming_plus_one, R1 = result.packed_position, R2 = result.state_base,
    R3 = result.one, R4 = result.step_counter, R6 = result.bit_offset, R7 = result.column_factor;
    SET_FLAGS_ADD(result.incoming_plus_one - 1, 1);   /* C/V from the final add */
    SET_FLAGS_NZ(result.one);                         /* N/Z from the final constant one */
    RETURN_TO_CALLER();
}

/* ── printNumberCmd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r8, r10, r12; } call_sprite_blitTileEntryToBitBuffer_result;
/* register form: generated wrapper: sprite_blitTileEntryToBitBuffer has no typed C interface yet */
static inline call_sprite_blitTileEntryToBitBuffer_result call_sprite_blitTileEntryToBitBuffer(u32 r1) {
    R1 = r1;
    GUEST_CALL(sprite_blitTileEntryToBitBuffer);
    return (call_sprite_blitTileEntryToBitBuffer_result){ R0, R3, R4, R5, R6, R8, R10, R12 };
}

/* Print-number text script command: [cmd, variable index, width].
 * The variable is converted to BCD and drawn one tile per digit.
 *
 * Width byte:
 *   bit 7  (0x80): padding goes before the digits (right-aligned), else after them
 *   bit 6  (0x40): pad with '0' tiles instead of blank tiles
 *   low bits:      minimum number of characters
 */
enum {
    PRINT_NUM_VARS_OFFSET = 8,      /* variable words start here in byte_200A220 */
    PRINT_NUM_ALIGN_RIGHT = 0x80,
    PRINT_NUM_ZERO_PAD    = 0x40,
    PRINT_NUM_TILE_BLANK  = 0,
    PRINT_NUM_TILE_ZERO   = 1,      /* digit d is drawn with tile 1 + d */
    PRINT_NUM_CMD_SIZE    = 3
};

static u32 convert_to_bcd(u32 value) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = value;
    GUEST_CALL_ADDR(A_memory_bcdConvert + 1);
    return R0;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

/* Draw the BCD digits from the most significant (at bit `shift`) down to the ones digit. */
static void draw_bcd_digits(u32 bcd, s32 shift) {
    do {
        u32 amount = shift & 0xFF;     /* ARM register shift: 32 or more gives 0 */
        u32 digit = amount < 32 ? (bcd >> amount) & 0xF : 0;

        call_sprite_blitTileEntryToBitBuffer(PRINT_NUM_TILE_ZERO + digit);
        shift -= 4;
    } while (shift >= 0);
}

static void draw_padding(u32 tile, s32 count) {
    while (count > 0) {
        count--;
        call_sprite_blitTileEntryToBitBuffer(tile);
    }
}

/* Returns the address of the next script command; *bcd_out receives the printed BCD value. */
static u32 print_number_cmd(Rec_print_number_cmd_cmd *cmd, u32 *bcd_out) {
    u32 var_offset = (u32)cmd->unk_01 * 4 + PRINT_NUM_VARS_OFFSET;
    u32 bcd = convert_to_bcd(LD32(A_byte_200A220 + var_offset));
    u32 num_digits = call_count_hex_digits(bcd);
    s32 top_shift = (num_digits - 1) * 4;
    s32 width = cmd->unk_02;
    bool align_right = width >= PRINT_NUM_ALIGN_RIGHT;
    u32 pad_tile = PRINT_NUM_TILE_BLANK;
    s32 pad_count;

    if (align_right)
        width -= PRINT_NUM_ALIGN_RIGHT;
    pad_count = width - num_digits;
    if (pad_count >= PRINT_NUM_ZERO_PAD) {
        pad_count -= PRINT_NUM_ZERO_PAD;
        pad_tile = PRINT_NUM_TILE_ZERO;
    }

    if (align_right) {
        draw_padding(pad_tile, pad_count);
        draw_bcd_digits(bcd, top_shift);
    } else {
        draw_bcd_digits(bcd, top_shift);
        draw_padding(pad_tile, pad_count);
    }

    *bcd_out = bcd;
    return (u32)(uintptr_t)cmd + PRINT_NUM_CMD_SIZE;
}

/* printNumberCmd(r0 = script pointer) -> r0 = next command, r8 = BCD value; r3 is preserved */
Next printNumberCmd(void) {
    u32 saved_r3 = R3;      /* the BCD conversion overwrites r3 */
    u32 bcd;
    R0 = print_number_cmd(G(Rec_print_number_cmd_cmd, R0), &bcd);
    R8 = bcd;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── entity_runStateHandler_8046450 ── */
/* entity_runStateHandler_8046450: run an entity's per-state handler.
 *
 * r0 points to the entity; byte 1 of the entity holds the state index. That
 * index selects one entry of the handler table at dword_8046464, and the
 * handler is entered with
 *   r0 = the entity pointer,
 *   r3 = index * 4 (the table offset the "lsl r3, r3, #2" left in r3),
 *   N/Z = flags of index * 4, C = clear (a byte shifted left by two never
 *         shifts a one out of bit 30),
 * via "mov lr, pc; bx r1", so it returns straight through the pop back to
 * entity_runStateHandler_8046450's caller. The caller's r3/r7 are pushed around the dispatch and
 * popped before the return, so both end unchanged; r0 and whatever the handler
 * leaves in r8/r10/r11/r12 are the results. */

/* register form: the handler address is read from the dispatch table at run
 * time, so the call must go through the code address itself (mov lr, pc; bx r1),
 * and the caller's r3/r7 must survive the dispatched call the way the
 * original's push {r3,r7,lr} / pop {r3,r7,pc} does. */
static u32 run_entity_state_handler(Rec_run_entity_state_handler_entity *entity) {
    u32 state = LD8((u32)(uintptr_t)entity + 1);
    u32 slot = state << 2;
    u32 handler = LD32(A_dword_8046464 + slot);
    u32 saved_r3 = R3;
    u32 saved_r7 = R7;

    R0 = (u32)(uintptr_t)entity;                /* handler receives the entity pointer ... */
    R3 = slot;                  /* ...and the shifted state index in r3 */
    SET_FLAGS_ADD(slot, 0);     /* N/Z of the shifted index, C clear: the lsl's flags */

    GUEST_CALL_ADDR(handler);   /* table entries are stored Thumb+1, as bx expects */

    R3 = saved_r3;              /* pop {r3,r7}: both preserved for the caller */
    R7 = saved_r7;
    return R0;
}

Next entity_runStateHandler_8046450(void) {
    R0 = run_entity_state_handler(G(Rec_run_entity_state_handler_entity, R0));
    RETURN_TO_CALLER();
}

/* ── battle_initEStructArr_804657C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ZeroFillByWord_result_battle_initEStructArr_804657C;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_battle_initEStructArr_804657C call_ZeroFillByWord_battle_initEStructArr_804657C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_battle_initEStructArr_804657C){ R1, R2, R3 };
}

/* battle_initEStructArr_804657C: 0804657C-080465A0 THUMB, bn6f asm03_2.s:745
 *
 * Clears the 15-entry eStruct array (0x528 bytes), then stamps each entry:
 * byte +2 = 0x20 (init marker), byte +3 = the entry's index.
 *
 * The original's push {r4-r7,lr} / pop {r4-r7,pc} restores r4-r7 on return,
 * so the loop counter in r7 never escapes. The only visible effect on registers
 * is the flags from the loop's final CMP r7, #0xF, where r7 = 15. */
#define ESTRUCT_ARRAY_BYTES 0x528   /* 15 entries of 0x58 bytes */
#define ESTRUCT_ENTRY_SIZE  0x58
#define ESTRUCT_ENTRY_COUNT 15
#define ESTRUCT_INIT_MARK   0x20

void init_eStructArr(void) {
    Rec_eStructArr2008450 *base = G(Rec_eStructArr2008450, A_eStructArr2008450);

    call_ZeroFillByWord_battle_initEStructArr_804657C((u32)(uintptr_t)base, ESTRUCT_ARRAY_BYTES);

    u32 entry = (u32)(uintptr_t)base;
    for (u32 index = 0; index < ESTRUCT_ENTRY_COUNT; index++) {
        ST8(entry + 2, ESTRUCT_INIT_MARK);
        ST8(entry + 3, index);
        entry += ESTRUCT_ENTRY_SIZE;
    }
}

/* battle_initEStructArr_804657C(): no register results. Flags are those of the
 * loop's final CMP r7, #0xF with r7 = 15, so Z=1 N=0 C=1 V=0. */
Next battle_initEStructArr_804657C(void) {
    init_eStructArr();
    SET_FLAGS_CMP(ESTRUCT_ENTRY_COUNT, 0xF);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructRecordsFromTable_80465A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4, r5, r6; } call_battle_initEmotionTableEntry_8046670_result;
/* register form: generated wrapper: battle_initEmotionTableEntry_8046670 has no typed C interface yet */
static inline call_battle_initEmotionTableEntry_8046670_result call_battle_initEmotionTableEntry_8046670(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_initEmotionTableEntry_8046670);
    return (call_battle_initEmotionTableEntry_8046670_result){ R1, R4, R5, R6 };
}

/* Walks a table of 4-byte emotion records until a record whose first byte is 0xFF.
 * Each record is { u8 emotion, u8 param, u16 data }; every record is passed to
 * battle_initEmotionTableEntry_8046670. Returns the address of the 0xFF terminator. */
u32 spawn_emotion_records(u32 record) {
    u32 cursor = record;
    while (LD8(cursor) != 0xFF) {
        call_battle_initEmotionTableEntry_8046670(LD8(cursor), LD8(cursor + 1), LD16(cursor + 2));
        cursor += 4;
    }
    return cursor;
}

/* The loop only exits through the terminator check, where the compared value is 0xFF,
 * so the flags always come from comparing 0xFF with 0xFF: Z and C set, N and V clear.
 * r4-r7 are restored by the original's pop and need no handling here. */
Next battle_spawnEStructRecordsFromTable_80465A0(void) {
    R0 = spawn_emotion_records(R0);
    SET_FLAGS_CMP(0xFF, 0xFF);
    RETURN_TO_CALLER();
}

/* ── entity_runAllUpdateHandlers_80465BC ── */
enum {
    UPDATE_RECORD_COUNT = 15,
    UPDATE_RECORD_SIZE = 0x58,
    UPDATE_RECORD_FLAGS = 0x00,        /* bit 0: record is active */
    UPDATE_RECORD_HANDLER_ID = 0x01,   /* index into off_804646C */
    UPDATE_RECORD_ACTIVE = 1
};

/* register form: the handler is called through a code address and takes its
 * record in r5 (with r4 = r8, r6 = r12, r7 = record index, as the original
 * has them live). The registers this function must preserve are restored. */
static void call_update_handler(u32 handler, u32 table_offset, u32 record, u32 index) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = handler;
    R1 = table_offset;
    R4 = saved_r8;
    R5 = record;
    R6 = saved_r12;
    R7 = index;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* Run the update handler of every active record in eStructArr2008450. */
static void run_all_update_handlers(void) {
    u32 record = A_eStructArr2008450;

    for (u32 i = 0; i < UPDATE_RECORD_COUNT; i++, record += UPDATE_RECORD_SIZE) {
        if (LD8(record + UPDATE_RECORD_FLAGS) & UPDATE_RECORD_ACTIVE) {
            u32 table_offset = (u32)LD8(record + UPDATE_RECORD_HANDLER_ID) * 4;
            u32 handler = LD32(A_off_804646C + table_offset);
            call_update_handler(handler, table_offset, record, i);
        }
    }
}

Next entity_runAllUpdateHandlers_80465BC(void) {
    run_all_update_handlers();
    RETURN_TO_CALLER();
}

/* ── battle_updateEStructSprites_80465F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_battleObject_scanHitboxesAndSetFlags_80466D8_result;
/* register form: generated wrapper: battleObject_scanHitboxesAndSetFlags_80466D8 has no typed C interface yet */
static inline call_battleObject_scanHitboxesAndSetFlags_80466D8_result call_battleObject_scanHitboxesAndSetFlags_80466D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_scanHitboxesAndSetFlags_80466D8);
    return (call_battleObject_scanHitboxesAndSetFlags_80466D8_result){ R3 };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; } call_sprite_loadPalette_8002818_result_battle_updateEStructSprites_80465F8;
/* register form: generated wrapper: sprite_loadPalette_8002818 has no typed C interface yet */
static inline call_sprite_loadPalette_8002818_result_battle_updateEStructSprites_80465F8 call_sprite_loadPalette_8002818_battle_updateEStructSprites_80465F8(Rec_sprite_loadPalette_8002818_5 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_loadPalette_8002818);
    return (call_sprite_loadPalette_8002818_result_battle_updateEStructSprites_80465F8){ R3, R8, R9, R10, R11, R12 };
}

void load_anim_frame_tiles(Rec_load_anim_frame_tiles_obj *obj);
/* generated wrapper: sprite_loadAnimFrameTiles_8002874 calls its typed function load_anim_frame_tiles directly (C values, no guest registers) */
static inline void call_sprite_loadAnimFrameTiles_8002874_battle_updateEStructSprites_80465F8(Rec_load_anim_frame_tiles_obj *obj) {
    load_anim_frame_tiles(obj);
}

typedef struct { u32 r0, r1, r2, r3; } call_sprite_queueFramePiecesViaSub_8002694_result_battle_updateEStructSprites_80465F8;
/* register form: generated wrapper: sprite_queueFramePiecesViaSub_8002694 has no typed C interface yet */
static inline call_sprite_queueFramePiecesViaSub_8002694_result_battle_updateEStructSprites_80465F8 call_sprite_queueFramePiecesViaSub_8002694_battle_updateEStructSprites_80465F8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_queueFramePiecesViaSub_8002694);
    return (call_sprite_queueFramePiecesViaSub_8002694_result_battle_updateEStructSprites_80465F8){ R0, R1, R2, R3 };
}

#define ESTRUCT_COUNT        15
#define ESTRUCT_SIZE         0x58
#define ESTRUCT_SPRITE       0x20  /* offset of the embedded sprite object */

#define ESTRUCT_ACTIVE       0x02  /* slot is drawn this frame */
#define ESTRUCT_LOAD_TILES   0x20  /* upload the current animation frame's tiles */
#define ESTRUCT_QUEUE_ONLY   0x40  /* skip palette and tile uploads */
#define ESTRUCT_SKIP_PALETTE 0x80

/* What the last slot of the array leaves in r0 and r1. */

/* For each active entry of eStructArr2008450: scan its hitboxes, upload its
 * palette and tiles as its flags ask, and queue its sprite for drawing. */
EStructLastValues update_estruct_sprites(void) {
    EStructLastValues last;
    Rec_eStructArr2008450 *entry = eStructArr2008450;

    for (s32 i = 0; i < ESTRUCT_COUNT; i++, entry += 1) {
        u32 flags = entry->unk_00;
        u32 sprite = (uintptr_t)entry + ESTRUCT_SPRITE;

        /* an inactive slot leaves its flag byte and the tested mask behind */
        last.r0 = flags;
        last.r1 = ESTRUCT_ACTIVE;
        if (!(flags & ESTRUCT_ACTIVE))
            continue;

        call_battleObject_scanHitboxesAndSetFlags_80466D8(sprite);

        if (!(flags & ESTRUCT_QUEUE_ONLY)) {
            if (!(flags & ESTRUCT_SKIP_PALETTE))
                call_sprite_loadPalette_8002818_battle_updateEStructSprites_80465F8(G(Rec_sprite_loadPalette_8002818_5, sprite));
            if (flags & ESTRUCT_LOAD_TILES)
                call_sprite_loadAnimFrameTiles_8002874_battle_updateEStructSprites_80465F8(G(Rec_load_anim_frame_tiles_obj, sprite));
        }

        call_sprite_queueFramePiecesViaSub_8002694_result_battle_updateEStructSprites_80465F8 queued =
            call_sprite_queueFramePiecesViaSub_8002694_battle_updateEStructSprites_80465F8(0, 0, sprite);
        last.r0 = queued.r0;
        last.r1 = queued.r1;
    }
    return last;
}

/* battle_updateEStructSprites_80465F8() -> r0, r1 from the last slot; flags from the loop end */
Next battle_updateEStructSprites_80465F8(void) {
    /* the sprite routines overwrite registers that this function preserves */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, savedR8 = R8, savedR9 = R9, savedR12 = R12;
    EStructLastValues last = update_estruct_sprites();
    R0 = last.r0;
    R1 = last.r1;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, R8 = savedR8, R9 = savedR9, R12 = savedR12;
    SET_FLAGS_CMP(ESTRUCT_COUNT, ESTRUCT_COUNT);
    RETURN_TO_CALLER();
}

/* ── battle_resetEStructRecords_8046664 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_e_clearAllEntitySpriteScales_result;
/* register form: generated wrapper: e_clearAllEntitySpriteScales has no typed C interface yet */
static inline call_e_clearAllEntitySpriteScales_result call_e_clearAllEntitySpriteScales(void) {
    GUEST_CALL(e_clearAllEntitySpriteScales);
    return (call_e_clearAllEntitySpriteScales_result){ R2, R3 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_battle_initEStructArr_804657C_result;
/* register form: generated wrapper: battle_initEStructArr_804657C has no typed C interface yet */
static inline call_battle_initEStructArr_804657C_result call_battle_initEStructArr_804657C(void) {
    GUEST_CALL(battle_initEStructArr_804657C);
    return (call_battle_initEStructArr_804657C_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the battle entity records: clear every entity's sprite scale,
 * then re-initialize the entity struct array. The callees leave their
 * results in r1-r3 and the flags, which the adapter passes through. */
void reset_entity_records(void) {
    call_e_clearAllEntitySpriteScales();
    call_battle_initEStructArr_804657C();
}

/* battle_resetEStructRecords_8046664(void): no arguments, no return value.
 * r1-r3 and c/v are whatever battle_initEStructArr left behind. */
Next battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
    RETURN_TO_CALLER();
}

/* ── battle_initEmotionTableEntry_8046670 ── */
/* Size of one emotion-table entry in eStructArr2008450. */
#define EMOTION_ENTRY_SIZE 0x58
/* Tag byte written at the start of every initialized entry. */
#define EMOTION_ENTRY_TAG 9


/* Initialize emotion-table slot `index`: store the tag, the byte `kind`
 * (at +1), the word `value` (at +4) and clear the word at +8.
 * Returns the entry address and the slot offset. */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value) {
    EmotionEntryResult result;
    u32 offset = index * EMOTION_ENTRY_SIZE;
    u32 entry = A_eStructArr2008450 + offset;

    ST8(entry + 1, kind);
    ST8(entry, EMOTION_ENTRY_TAG);
    ST32(entry + 4, value);
    ST32(entry + 8, 0);

    result.entry_addr = entry;
    result.offset = offset;
    return result;
}

/* battle_initEmotionTableEntry_8046670(r0 = kind, r1 = index, r2 = value)
 * -> r0 = entry address, r1 = slot offset.
 * Flags: N/Z from the returned address. C and V are cleared, matching the
 * original's final MOVS and its MULS (which leaves C undefined and V alone). */
Next battle_initEmotionTableEntry_8046670(void) {
    EmotionEntryResult res = init_emotion_table_entry((u8)R0, R1, R2);
    R0 = res.entry_addr;
    R1 = res.offset;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleCounterAndMakeUnscalable_804668A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_makeUnscalable_result_sprite_clearScaleCounterAndMakeUnscalable_804668A;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_sprite_clearScaleCounterAndMakeUnscalable_804668A call_sprite_makeUnscalable_sprite_clearScaleCounterAndMakeUnscalable_804668A(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_sprite_clearScaleCounterAndMakeUnscalable_804668A){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the scale counter byte at scale_counter_addr, then make the sprite unscalable.
 * sprite_makeUnscalable leaves its own r0-r3 and flags in place, which this function returns. */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr) {
    ST8(scale_counter_addr, 0);
    call_sprite_makeUnscalable_sprite_clearScaleCounterAndMakeUnscalable_804668A(scale_counter_addr);
}

/* sprite_clearScaleCounterAndMakeUnscalable_804668A: r5 = scale counter address -> r0-r3, flags from callee */
Next sprite_clearScaleCounterAndMakeUnscalable_804668A(void) {
    clear_scale_counter_and_make_unscalable(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8046696 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_makeUnscalable_result;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result call_sprite_makeUnscalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8046696(r0 = index into the struct array at eStructArr2008450):
 * Clears the first byte of entry #index (its "scalable"/scale state byte) and
 * marks that entry's sprite as unscalable via sprite_makeUnscalable, which
 * takes the entry address in r5. r4-r7 are pushed/popped around the call, so
 * they (including the entry address in r5) end unchanged; r2/r3 are whatever
 * sprite_makeUnscalable leaves behind. */

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
} sprite_scale_clear_result;

static sprite_scale_clear_result clear_sprite_scale(u32 index, u32 r4, u32 r5, u32 r6, u32 r7) {
    sprite_scale_clear_result out;

    /* Address of this entry's struct: base + 0x58 * index */
    Rec_eStructArr2008450 *entry = &eStructArr2008450[index];

    entry->unk_00 = 0;

    call_sprite_makeUnscalable_result call = call_sprite_makeUnscalable((u32)(uintptr_t)entry);

    out.r2 = call.r2;
    out.r3 = call.r3;
    /* The original's pop {r4-r7} restores the entry values. */
    out.r4 = r4;
    out.r5 = r5;
    out.r6 = r6;
    out.r7 = r7;
    return out;
}

Next sub_8046696(void) {
    sprite_scale_clear_result out = clear_sprite_scale(R0, R4, R5, R6, R7);
    R2 = out.r2;
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── e_clearAllEntitySpriteScales ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A(Rec_eStructArr2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

#define SPRITE_SLOT_COUNT 15
#define SPRITE_SLOT_SIZE  0x58

/* Clear the scale counter and disable scaling on every active entry of
 * eStructArr2008450. The first byte of an entry is nonzero while it is in use.
 * r2/r3 are left as the last per-entry call leaves them. */
static void clear_all_entity_sprite_scales(void) {
    for (s32 slot = 0; slot < SPRITE_SLOT_COUNT; slot++) {
        Rec_eStructArr2008450 *entry = &eStructArr2008450[slot];

        if (entry->unk_00 != 0)
            call_sprite_clearScaleCounterAndMakeUnscalable_804668A(entry);
    }
}

/* e_clearAllEntitySpriteScales() */
/* register form: the per-entry callee takes its argument in r5, which its wrapper
 * overwrites, while this function must preserve the caller's r5. */
Next e_clearAllEntitySpriteScales(void) {
    u32 caller_r5 = R5;
    clear_all_entity_sprite_scales();
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── getStructFrom2008450 ── */
/* Result of looking up one 0x58-byte entry in eStructArr2008450. */

/* Entries are 0x58 bytes each; return the entry's address, offset and first byte. */
StructEntryLookup lookup_struct_entry(u32 index) {
    StructEntryLookup entry;
    entry.offset = index * 0x58;
    entry.address = A_eStructArr2008450 + entry.offset;
    entry.flagByte = LD8(entry.address);
    return entry;
}

/* getStructFrom2008450(r0 = index) -> r0 = first byte, r1 = entry address, r2 = offset.
 * The original's ADD r1, r1, r2 is a flag-setting Thumb ADD, so C and V come from
 * base + offset (unsigned carry and signed overflow). The TST afterwards sets N and Z
 * from the loaded byte, which overrides the N and Z from the ADD. */
Next getStructFrom2008450(void) {
    StructEntryLookup entry = lookup_struct_entry(R0);
    R0 = entry.flagByte;
    R1 = entry.address;
    R2 = entry.offset;
    SET_FLAGS_ADD((u32)A_eStructArr2008450, entry.offset);
    SET_FLAGS_NZ(entry.flagByte);
    RETURN_TO_CALLER();
}

/* ── battleObject_scanHitboxesAndSetFlags_80466D8 ── */
/* battleObject_scanHitboxesAndSetFlags_80466D8: walks a battle-object's hitbox list and marks which entries
 * fall inside the screen bounds (with mirror adjustments), then updates
 * the object's on-screen / collision flags byte and bitmask. */

typedef struct {
    u32 flags;     /* r3: updated flags byte (written back to [obj+3]) */
    u32 r6;        /* r6: on-screen-subset mask, or original Y */
    u32 mirrorX;   /* r8: X-mirror active (0 or 1) */
    u32 mirrorY;   /* r9: Y-mirror active (0 or 1) */
    u32 r12;       /* r12: original Y coordinate */
} HitboxScanResult;

static HitboxScanResult scan_hitboxes(Rec_scan_hitboxes_obj *obj) {
    s32 x = obj->unk_0C;
    s32 y = obj->unk_0E;

    u32 mirrorX = (obj->unk_13 & 0x10) ? 1 : 0;
    u32 mirrorY = (obj->unk_13 & 0x20) ? 1 : 0;

    /* Resolve the hitbox entry pointer for this object's type */
    u8 *typeData  = obj->unk_20;
    u32 typeOff   = (u32)*typeData << 2;
    u32 tableBase = obj->unk_1C->unk_0C;
    u32 entryBase = obj->unk_18 + tableBase;
    u32 cur       = LD32(entryBase + typeOff) + entryBase;

    /* Walk the 5-byte-per-entry hitbox list; build a 32-bit mask of entries
     * whose offset lands inside the visible screen area. */
    u32 activeMask = 0;
    u32 bit        = 0x80000000;

    while (LD8(cur) != 0xFF) {
        s32 dx = (s8)LD8(cur + 1);
        if (mirrorX) dx = -dx;
        dx += x;

        s32 dy = (s8)LD8(cur + 2);
        if (mirrorY) dy = -dy;
        dy += y;

        /* Screen bounds: x in [-64, 305), y in [-32, 193) */
        if (dx >= -64 && dx < 305 && dy >= -32 && dy < 193) {
            activeMask |= bit;
        }

        bit >>= 1;
        cur  += 5;
    }

    /* Update the object's flags byte and produce the r6 output */
    u32 flags = obj->unk_03;
    u32 outR6;

    if (flags & 4) {
        /* Alternate mode: bits 1 and 3 together reflect the full mask */
        outR6 = y;
        flags &= ~0xA;
        if (activeMask) flags |= 0xA;
    } else {
        /* Normal mode: bit 3 tracks mask minus the MSB entry,
         * bit 1 tracks the full mask */
        outR6 = activeMask & ~0x80000000;
        flags &= ~8;
        if (outR6) flags |= 8;
        flags &= ~2;
        if (activeMask) flags |= 2;
    }

    obj->unk_03 = flags;
    obj->unk_28 = activeMask;

    HitboxScanResult result = { flags, outR6, mirrorX, mirrorY, y };
    return result;
}

/* battleObject_scanHitboxesAndSetFlags_80466D8(r5 = battle object pointer) -> r3, r6, r8, r9, r12 */
Next battleObject_scanHitboxesAndSetFlags_80466D8(void) {
    HitboxScanResult res = scan_hitboxes(G(Rec_scan_hitboxes_obj, R5));
    R3  = res.flags;
    R6  = res.r6;
    R8  = res.mirrorX;
    R9  = res.mirrorY;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── initWorkArea5Entries_80467D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_initWorkArea5Entries_80467D8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Work area 5 layout: five entries of 0x58 bytes each, starting at A_byte_2011860. */
#define WORK_AREA5_SIZE           0x1B8
#define WORK_AREA5_ENTRY_SIZE     0x58
#define WORK_AREA5_ENTRY_COUNT    5
#define WORK_AREA5_DEFAULT_STATE  0x20
#define WORK_AREA5_STATE_OFFSET   2
#define WORK_AREA5_INDEX_OFFSET   3

/* Clears all of work area 5, then gives each entry the default state and stores
 * its own index. Returns the default state, which the original leaves in r0. */
u32 init_work_area5_entries(void) {
    u8 *base = byte_2011860;

    call_ZeroFillByWord_initWorkArea5Entries_80467D8((u32)(uintptr_t)base, WORK_AREA5_SIZE);

    for (u32 i = 0; i < WORK_AREA5_ENTRY_COUNT; i++) {
        u8 *entry = &base[i * WORK_AREA5_ENTRY_SIZE];
        entry[2] = WORK_AREA5_DEFAULT_STATE;
        entry[3] = i;
    }
    return WORK_AREA5_DEFAULT_STATE;
}

/* initWorkArea5Entries_80467D8: no arguments. Returns r0 = default state.
 * Flags come from the final loop compare (5 vs 5): Z and C set, N and V clear. */
Next initWorkArea5Entries_80467D8(void) {
    R0 = init_work_area5_entries();
    SET_FLAGS_CMP(WORK_AREA5_ENTRY_COUNT, WORK_AREA5_ENTRY_COUNT);
    RETURN_TO_CALLER();
}

/* ── battle_initAIChipQueueList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data);
/* generated wrapper: battleObject_initAIChipQueueSlot_80468C6 calls its typed function init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6 directly (C values, no guest registers) */
static inline void call_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data) {
    init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(owner, index, data);
}

/* battle_initAIChipQueueList: 080467FC-08046818 THUMB, bn6f asm03_2.s:1175
 *
 * Walks the AI chip queue: a list of 4-byte entries terminated by 0xFF.
 * Entry layout: byte 0 = slot id, byte 1 = slot argument,
 * halfword at +2 = slot value. Each entry is passed to
 * battleObject_initAIChipQueueSlot_80468C6.
 *
 * Returns the halfword from the last entry processed (or the incoming r2
 * if the list is empty), which is what the original leaves in r2.
 */
#define AI_CHIP_QUEUE_END   0xFF
#define AI_CHIP_QUEUE_STEP  4

static u32 init_ai_chip_queue_list(u32 list, u32 last_slot_value) {
    for (u32 entry = list; LD8(entry) != AI_CHIP_QUEUE_END; entry += AI_CHIP_QUEUE_STEP) {
        last_slot_value = LD16(entry + 2);
        call_battleObject_initAIChipQueueSlot_80468C6(LD8(entry), LD8(entry + 1), last_slot_value);
    }
    return last_slot_value;
}

/* battle_initAIChipQueueList(r0 = queue pointer, r2 = incoming r2) -> r2 */
Next battle_initAIChipQueueList(void) {
    R2 = init_ai_chip_queue_list(R0, R2);
    RETURN_TO_CALLER();
}

/* ── battle_callAIDispatch_8046818 ── */
#define AI_SLOT_COUNT   5
#define AI_SLOT_SIZE    0x58
#define AI_SLOT_ACTIVE  1

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} SavedRegs_battle_callAIDispatch_8046818;

/* register form: the original keeps its caller's r4-r9/r12 on the stack and
 * restores them on exit, and the AI handlers run with r4 = entry r8 and
 * r6 = entry r12. Handlers may change r4/r6, and that persists between
 * iterations, so the guest registers have to be set and restored here. */
static void enter_dispatch(SavedRegs_battle_callAIDispatch_8046818 *saved) {
    saved->r4 = R4;
    saved->r5 = R5;
    saved->r6 = R6;
    saved->r7 = R7;
    saved->r8 = R8;
    saved->r9 = R9;
    saved->r12 = R12;
    R4 = R8;
    R6 = R12;
}

/* register form: give back the caller's registers, as the original's final pops do */
static void leave_dispatch(const SavedRegs_battle_callAIDispatch_8046818 *saved) {
    R4 = saved->r4;
    R5 = saved->r5;
    R6 = saved->r6;
    R7 = saved->r7;
    R8 = saved->r8;
    R9 = saved->r9;
    R12 = saved->r12;
}

/* register form: the AI handlers take the slot pointer in r5 and the slot index in r7,
 * and see N/Z of the handler table offset */
static void call_ai_handler(u32 handler, u8 *slot, u32 index) {
    R5 = (u32)(uintptr_t)slot;
    R7 = index;
    SET_FLAGS_NZ((u32)LD8((u32)(uintptr_t)slot + 1) << 2);
    GUEST_CALL_ADDR(handler);
}

/* Run the AI handler of every active slot in the 5-entry AI table. */
void run_ai_dispatch(void) {
    SavedRegs_battle_callAIDispatch_8046818 saved;
    u8 *slot = byte_2011860;
    u32 index;

    enter_dispatch(&saved);
    for (index = 0; index < AI_SLOT_COUNT; index++) {
        if (*slot & AI_SLOT_ACTIVE) {
            u32 handler = off_804679C[slot[1]];
            call_ai_handler(handler, slot, index);
        }
        slot += 88;
    }
    leave_dispatch(&saved);
}

Next battle_callAIDispatch_8046818(void) {
    run_ai_dispatch();
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteGfxForAll_8046854 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_battleObject_updateHitboxPanelOverlap_804692C_result;
/* register form: generated wrapper: battleObject_updateHitboxPanelOverlap_804692C has no typed C interface yet */
static inline call_battleObject_updateHitboxPanelOverlap_804692C_result call_battleObject_updateHitboxPanelOverlap_804692C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateHitboxPanelOverlap_804692C);
    return (call_battleObject_updateHitboxPanelOverlap_804692C_result){ R3 };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; } call_sprite_loadPalette_8002818_result;
/* register form: generated wrapper: sprite_loadPalette_8002818 has no typed C interface yet */
static inline call_sprite_loadPalette_8002818_result call_sprite_loadPalette_8002818(Rec_sprite_loadPalette_8002818_5 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_loadPalette_8002818);
    return (call_sprite_loadPalette_8002818_result){ R3, R8, R9, R10, R11, R12 };
}

void load_anim_frame_tiles(Rec_load_anim_frame_tiles_obj *obj);
/* generated wrapper: sprite_loadAnimFrameTiles_8002874 calls its typed function load_anim_frame_tiles directly (C values, no guest registers) */
static inline void call_sprite_loadAnimFrameTiles_8002874(Rec_load_anim_frame_tiles_obj *obj) {
    load_anim_frame_tiles(obj);
}

typedef struct { u32 r0, r1, r2, r3; } call_sprite_queueFramePiecesViaSub_8002694_result;
/* register form: generated wrapper: sprite_queueFramePiecesViaSub_8002694 has no typed C interface yet */
static inline call_sprite_queueFramePiecesViaSub_8002694_result call_sprite_queueFramePiecesViaSub_8002694(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_queueFramePiecesViaSub_8002694);
    return (call_sprite_queueFramePiecesViaSub_8002694_result){ R0, R1, R2, R3 };
}

/* battleObject_updateSpriteGfxForAll_8046854: 08046854-080468BA THUMB, bn6f asm03_2.s:1228
 * Walks the five battle objects at byte_2011860 (stride 0x58). For each active object it
 * runs the hitbox/panel overlap check, loads palette and animation tiles as its flags
 * allow, then queues its sprite pieces. The sprite calls clobber r4-r9 and r12, so the
 * caller's values are passed in and handed back unchanged.
 *   inputs:  lr
 *   outputs: r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 *   clobbers (unused by callers): nz c v r0 r1 lr
 *   preserved: r4 r5 r6 r7 r8 r9 r12 */

#define BOBJ_COUNT          5
#define BOBJ_STRIDE         0x58
#define BOBJ_SPRITE_OFFSET  0x20   /* sprite sub-struct inside each battle object */

enum {
    BOBJ_FLAG_ACTIVE        = 0x02, /* object takes part in the sprite update */
    BOBJ_FLAG_LOAD_ANIM     = 0x20, /* load animation frame tiles */
    BOBJ_FLAG_NO_PALETTE    = 0x80, /* skip the palette load only */
    BOBJ_FLAG_NO_ANIM_LOAD  = 0x40, /* skip palette load and animation tiles */
};

/* Registers the original saves on the stack and restores before returning. */
typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} SavedRegs;

/* Update the sprite graphics of one battle object. flags is the object's flag byte
 * as read before the hitbox check. */
static void update_object_sprite_gfx(u32 obj, u32 flags) {
    u32 sprite = obj + BOBJ_SPRITE_OFFSET;

    call_battleObject_updateHitboxPanelOverlap_804692C(sprite);

    if (!(flags & BOBJ_FLAG_NO_ANIM_LOAD)) {
        if (!(flags & BOBJ_FLAG_NO_PALETTE))
            call_sprite_loadPalette_8002818(G(Rec_sprite_loadPalette_8002818_5, sprite));
        if (flags & BOBJ_FLAG_LOAD_ANIM)
            call_sprite_loadAnimFrameTiles_8002874(G(Rec_load_anim_frame_tiles_obj, sprite));
    }

    call_sprite_queueFramePiecesViaSub_8002694(0, 0, sprite);
}

static SavedRegs battleObject_updateSpriteGfxForAll(SavedRegs caller) {
    u8 *obj = byte_2011860;

    for (u32 i = 0; i < BOBJ_COUNT; i++, obj += 88) {
        u32 flags = *obj;
        if (flags & BOBJ_FLAG_ACTIVE)
            update_object_sprite_gfx((uintptr_t)obj, flags);
    }

    return caller;
}

/* Thin adapter: r4-r9 and r12 come back as the caller left them. */
Next battleObject_updateSpriteGfxForAll_8046854(void) {
    SavedRegs saved = { R4, R5, R6, R7, R8, R9, R12 };
    SavedRegs out = battleObject_updateSpriteGfxForAll(saved);
    R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    R8 = out.r8, R9 = out.r9, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── initWorkArea5_80468BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_a, scratch_b; } call_sub_8046900_result;
/* register form: generated wrapper: sprite_clearScaleOfActiveSlots_8046900 has no typed C interface yet */
static inline call_sub_8046900_result call_sub_8046900(void) {
    GUEST_CALL(sprite_clearScaleOfActiveSlots_8046900);
    return (call_sub_8046900_result){ R2, R3 };
}

typedef struct { u32 first, second, third, fourth; bool z, n, c, v; } call_initWorkArea5Entries_80467D8_result;
/* register form: generated wrapper: initWorkArea5Entries_80467D8 has no typed C interface yet */
static inline call_initWorkArea5Entries_80467D8_result call_initWorkArea5Entries_80467D8(void) {
    GUEST_CALL(initWorkArea5Entries_80467D8);
    return (call_initWorkArea5Entries_80467D8_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Initialize work area 5:
 * sprite_clearScaleOfActiveSlots_8046900 sets up the entries (its scratch results are unused), then
 * initWorkArea5Entries_80467D8 fills them (returns four values + flags). */

work_area_init_result do_work_area_init(void) {
    (void)call_sub_8046900();
    call_initWorkArea5Entries_80467D8_result res = call_initWorkArea5Entries_80467D8();
    return (work_area_init_result){ res.first, res.second, res.third, res.fourth,
                                    res.n, res.z, res.c, res.v };
}

/* initWorkArea5_80468BA: calls the two initializers and returns their four values + flags */
Next initWorkArea5_80468BA(void) {
    work_area_init_result res = do_work_area_init();
    R0 = res.first;
    R1 = res.second;
    R2 = res.third;
    R3 = res.fourth;
    RETURN_TO_CALLER();
}

/* ── battleObject_initAIChipQueueSlot_80468C6 ── */
/* AI chip queue layout (bn6f): 0x58-byte entries starting at byte_2011860. */
#define AI_CHIP_QUEUE_BASE        A_byte_2011860
#define AI_CHIP_QUEUE_ENTRY_SIZE  0x58
#define AI_CHIP_QUEUE_KIND        9
#define AI_QUEUE_KIND_OFF         0   /* byte: entry kind, set to 9 */
#define AI_QUEUE_OWNER_OFF        1   /* byte: caller-supplied owner value */
#define AI_QUEUE_DATA_OFF         4   /* word: caller-supplied data */
#define AI_QUEUE_CLEARED_OFF      8   /* word: cleared to 0 */


/* Initialize the AI chip queue slot at `index` and return its address and offset. */
AiChipQueueSlot init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(u32 owner, u32 index, u32 data) {
    AiChipQueueSlot slot;
    slot.offset = index * AI_CHIP_QUEUE_ENTRY_SIZE;
    slot.entry = G(Rec_AiChipQueueSlot_entry, AI_CHIP_QUEUE_BASE + slot.offset);

    slot.entry->unk_01 = owner;
    slot.entry->unk_00 = AI_CHIP_QUEUE_KIND;
    slot.entry->unk_04 = data;
    slot.entry->unk_08 = 0;
    return slot;
}

/* battleObject_initAIChipQueueSlot_80468C6(r0 = owner, r1 = index, r2 = data)
 * -> r0 = slot address, r1 = index * 0x58.
 * r4 and r5-r7 are restored by the original's pop, so they are not written here.
 * Flags: the final ADDS(slot, 0) leaves C = 0, V = 0. */
Next battleObject_initAIChipQueueSlot_80468C6(void) {
    AiChipQueueSlot slot = init_ai_chip_queue_slot_battleObject_initAIChipQueueSlot_80468C6(R0, R1, R2);
    R0 = (u32)(uintptr_t)slot.entry;
    R1 = slot.offset;
    SET_FLAGS_ADD((u32)(uintptr_t)slot.entry, 0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndMakeUnscalable_80468E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_makeUnscalable_result_sub_80468E0;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_sub_80468E0 call_sprite_makeUnscalable_sub_80468E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_sub_80468E0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the byte at the given sprite pointer (some "scalable" flag/state byte)
 * and then let sprite_makeUnscalable do its work on the same object.
 * Everything the caller sees afterwards — r0-r3, the NZCV flags and lr — is
 * exactly what sprite_makeUnscalable leaves behind; r4-r7 are untouched. */
void clear_byte_and_make_unscalable(u8 *ptr)
{
    *ptr = 0;
    call_sprite_makeUnscalable_sub_80468E0((u32)(uintptr_t)ptr);
}

/* sprite_clearScaleAndMakeUnscalable_80468E0(r5 = sprite pointer) -> r0 r1 r2 r3 nz c v (from sprite_makeUnscalable) */
Next sprite_clearScaleAndMakeUnscalable_80468E0(void)
{
    clear_byte_and_make_unscalable(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearEntryFlagAndMakeUnscalable_80468EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_makeUnscalable_result_sub_80468EC;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_sub_80468EC call_sprite_makeUnscalable_sub_80468EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_sub_80468EC){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_clearEntryFlagAndMakeUnscalable_80468EC: clear the flag byte of one battle entry and mark its sprite
 * unscalable. r0 = entry index; entries are 0x58 bytes apart starting at
 * byte_2011860. The entry pointer is built in r5 and passed to
 * sprite_makeUnscalable in r5; r1/r2/r3 (and c/v) after the call are whatever
 * that callee leaves behind. Because the original pushes/pops r4-r7 around
 * the body, r5 ends the call with its entry-time value even though the
 * pointer is formed in it, so it is passed in and returned unchanged. */
CutsceneState *clear_entry_and_make_unscalable(u32 index, CutsceneState *saved_r5) {
    u8 *entry = &byte_2011860[index * 0x58];

    *entry = 0;                        /* mov r0,#0; strb r0,[r5] */
    call_sprite_makeUnscalable_sub_80468EC((uintptr_t)entry);    /* bl sprite_makeUnscalable (r5 = entry) */
    return saved_r5;                      /* pop {r4-r7} restores r5 */
}

/* battle_clearEntryFlagAndMakeUnscalable_80468EC(r0 = entry index) -> r1 r2 r3 from sprite_makeUnscalable; r5 unchanged */
Next battle_clearEntryFlagAndMakeUnscalable_80468EC(void) {
    R5 = (u32)(uintptr_t)clear_entry_and_make_unscalable(R0, G(CutsceneState, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleOfActiveSlots_8046900 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0(u8 *ptr) {
    clear_byte_and_make_unscalable(ptr);
}

#define SCALED_SLOT_COUNT 5
#define SCALED_SLOT_SIZE  0x58

/* Clear the sprite scaling of every active slot in the table at byte_2011860.
 * A slot is active when its first byte is non-zero.
 * The walk covers all the slots, past the length declared for byte_2011860. */
static void clear_scale_of_active_slots(void) {
    u8 *slot = byte_2011860;

    for (s32 i = 0; i < SCALED_SLOT_COUNT; i++, slot += 88) {
        if (byte_2011860[i * SCALED_SLOT_SIZE] != 0)
            call_sprite_clearScaleAndMakeUnscalable_80468E0(&*slot);
    }
}

/* sprite_clearScaleOfActiveSlots_8046900() -> r2, r3 as left by the last callee (unchanged if no slot is active) */
Next sprite_clearScaleOfActiveSlots_8046900(void) {
    u32 caller_r5 = R5;   /* the callee takes each slot in r5; the caller's value is kept */
    clear_scale_of_active_slots();
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battle_testEntityStateFlag ── */
/* Size of one entity's state record in the table at byte_2011860. */
#define ENTITY_STATE_SIZE 0x58

/* Read the flag byte at the start of an entity's state record.
 * Callers only check whether it is zero. */
u8 test_entity_state_flag(u32 entity_index) {
    /* Byte_2011860 is a table of 0x58-byte entity state records */
    return byte_2011860[entity_index * ENTITY_STATE_SIZE];
}

/* battle_testEntityStateFlag(entity index in R0) -> Z set when the flag is clear */
Next battle_testEntityStateFlag(void) {
    u8 flag = test_entity_state_flag(R0);
    SET_FLAGS_NZ(flag);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateHitboxPanelOverlap_804692C ── */
/* Walk the 5-byte panel hit-list for the current object frame, test each panel
 * center against a camera-aligned AABB (optionally mirrored via flags at +0x13),
 * and accumulate a per-panel hit mask.  Then fold that mask into the object's
 * control byte at +3 and store the raw mask at +0x28.
 * Returns the updated control byte (written to R3). */
static u32 update_hitbox_panel_overlap(Rec_update_hitbox_panel_overlap_obj *obj) {
    /* Signed panel-center origin */
    s32 origin_x = obj->unk_0C;
    s32 origin_y = obj->unk_0E;

    /* Mirror flags in byte +0x13: bit4 = X flip, bit5 = Y flip */
    u8 mirror_flags = obj->unk_13;
    bool flip_x = (mirror_flags & 0x10) != 0;
    bool flip_y = (mirror_flags & 0x20) != 0;

    /* Resolve the panel entry-list pointer.
     *   frame    = first byte of the pointer at obj+0x20
     *   base     = *(obj+0x18) + *(*(obj+0x1C) + 0xC)
     *   entry    = *(base + frame*4) + base
     * Each entry is 5 bytes: {kind, dx, dy, pad, pad}; terminated by kind==0xFF. */
    u8 frame = *obj->unk_20;
    u32 *offset_table = G(u32, obj->unk_18
                     + obj->unk_1C->unk_0C);
    u32 entry = offset_table[frame] + (u32)(uintptr_t)offset_table;

    u32 hit_mask = 0;
    u32 bit      = 0x80000000u;

    for (;;) {
        if (LD8(entry) == 0xFF)
            break;

        /* X: signed delta from entry+1, optionally negated, then + origin_x.
         * In-range: [-0x40, 0x131) i.e. [-64, 273). */
        s32 px = LDS8(entry + 1) + origin_x;
        if (flip_x)
            px = -LDS8(entry + 1) + origin_x;

        bool x_ok = (px >= -0x40 && px < 0x131);

        /* Y: signed delta from entry+2, optionally negated, then + origin_y.
         * In-range: [-0x20, 0xC1) i.e. [-32, 193). */
        bool y_ok = false;
        if (x_ok) {
            s32 py = LDS8(entry + 2) + origin_y;
            if (flip_y)
                py = -LDS8(entry + 2) + origin_y;
            y_ok = (py >= -0x20 && py < 0xC1);
        }

        if (y_ok)
            hit_mask |= bit;

        entry += 5;
        bit >>= 1;
    }

    /* Store the full 32-bit hit mask */
    obj->unk_28 = hit_mask;

    /* Fold the mask into the 8-bit control byte at obj+3.
     * Bit 2 of ctrl selects the folding strategy. */
    u8 ctrl = obj->unk_03;

    if ((ctrl & 0x04) == 0) {
        /* Normal path: two independent bits.
         *   bit 3 (0x08) ← any hit except the top bit (mask & ~0x80000000 != 0)
         *   bit 1 (0x02) ← any hit at all (mask != 0) */
        ctrl &= ~0x08;
        if ((hit_mask & 0x7FFFFFFFu) != 0)
            ctrl |= 0x08;

        ctrl &= ~0x02;
        if (hit_mask != 0)
            ctrl |= 0x02;
    } else {
        /* Alternate path: a single combined bit set (0x0A).
         *   bits 1+3 (0x0A) ← any hit (mask != 0) */
        ctrl &= ~0x0A;
        if (hit_mask != 0)
            ctrl |= 0x0A;
    }

    obj->unk_03 = ctrl;
    return ctrl;
}

/* battleObject_updateHitboxPanelOverlap_804692C(r5 = obj pointer) -> r3 */
Next battleObject_updateHitboxPanelOverlap_804692C(void) {
    R3 = update_hitbox_panel_overlap(G(Rec_update_hitbox_panel_overlap_obj, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_initRequestWorkArea_8046CC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_reqBBS_initRequestWorkArea_8046CC8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define REQ_WORK_AREA_SIZE 0x34   /* bytes of request state cleared on init */
#define REQ_TABLE_STRIDE   0x10   /* bytes per entry in the request data table */

/* Clears the request work area, then records the request index, its data-table
 * entry and the text-offset table. Copies the current map into the game state's
 * last-map fields for the return trip. Returns the data table base, which is
 * an output of the original. */
static u32 init_request_work_area(u32 request_index) {
    call_ZeroFillByWord_reqBBS_initRequestWorkArea_8046CC8(A_byte_2011C10, REQ_WORK_AREA_SIZE);

    byte_2011C14 = request_index;
    dword_2011C2C = A_dword_8046B98 + request_index * REQ_TABLE_STRIDE;
    dword_2011C34 = A_reqBBS_requestInfo_textOffsets;

    GameState *game_state = eToolkit.GameStatePtr;
    /* one halfword copy: the map group together with the byte that follows it */
    *(u16 *)&game_state->LastMapGroup = *(u16 *)&game_state->MapGroup;

    return A_dword_8046B98;
}

/* reqBBS_initRequestWorkArea_8046CC8(r0 = request index, r10 = toolkit) -> r2 */
Next reqBBS_initRequestWorkArea_8046CC8(void) {
    R2 = init_request_work_area(R0);
    RETURN_TO_CALLER();
}

/* ── ShopControl ── */
/* ShopControl: selects a shop-phase handler via byte_2011C10 (byte offset into
 * the jump table at off_8046D1C) and dispatches to it, preserving r4-r7, r8-r9,
 * r12 and lr across the call. The handler receives:
 *   r0 = its own function pointer, r1 = state offset, r2 = caller r9,
 *   r3 = caller r12, r5 = &byte_2011C10.
 * After the handler returns, r0 and flags are left as the handler leaves them (no caller
 * of ShopControl reads them: its contract); r1/r2/r3 are set to the
 * caller's saved r8/r9/r12 (matching the original's push {r1-r3} / pop {r1-r3}). */

/* register form: dispatches to the selected shop handler, saving and restoring
 * r4-r7, r8-r9, r12, lr exactly as the original's push/pop pairs do */
static void call_shop_handler(u32 handler_addr, u32 state_offset) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    u32 s8 = R8, s9 = R9, s12 = R12, slr = LR;

    R0 = handler_addr;
    R1 = state_offset;
    R2 = s9;
    R3 = s12;
    R5 = A_byte_2011C10;

    switch (state_offset) {
    case 0:  GUEST_CALL(shop_initScreen_8046D4C); break;
    case 4:  GUEST_CALL(battle_objectAdvanceCounterToState8_8046DDC); break;
    case 8:  GUEST_CALL(sub_8046DF8); break;
    case 12: GUEST_CALL(scramblePanel_tick_8046E06); break;
    case 16: GUEST_CALL(dialogueEnd_unlockPlayer_8046E48); break;
    case 20: GUEST_CALL(chatbox_tickBAndExit_8046E84); break;
    case 24: GUEST_CALL(chatbox_confirmShopPurchase_8046ED2); break;
    case 28: GUEST_CALL(chatbox_stepContextScript_8047028); break;
    case 32: GUEST_CALL(shop_stateStepWaitText); break;
    case 36: GUEST_CALL(shopBuyMenu_handleDialogChoice); break;
    case 40: GUEST_CALL(shopBuyMenu_confirmPurchase); break;
    default: break;
    }

    /* Restore as original's pop {r1-r3}; mov r8/r9/r12; pop {r4-r7,pc}:
     * r1 <- saved r8, r2 <- saved r9, r3 <- saved r12 */
    R1 = s8;
    R2 = s9;
    R3 = s12;
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    R8 = s8;
    R9 = s9;
    R12 = s12;
    LR = slr;
}

/* Read the state byte, look up the handler address, and dispatch. */
static void shop_execute(void) {
    u32 offset = byte_2011C10.unk_00;
    u32 handler_addr = off_8046D1C[offset / sizeof(*off_8046D1C)];
    call_shop_handler(handler_addr, offset);
}

/* ShopControl() -> r1/r2/r3 = caller's saved r8/r9/r12;
 * r4-r7, r8-r9, r12, lr preserved; flags from handler. */
Next ShopControl(void) {
    shop_execute();
    RETURN_TO_CALLER();
}

/* ── shop_initScreen_8046D4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void pack_shop_chip_lists(u32 shop_index, Rec_byte_2019A00 *dest1, u32 dest2, Toolkit *toolkit);
/* generated wrapper: packShopChipLists_8048DF8 calls its typed function pack_shop_chip_lists directly (C values, no guest registers) */
static inline void call_packShopChipLists_8048DF8(u32 shop_index, Rec_byte_2019A00 *dest1, u32 dest2) {
    pack_shop_chip_lists(shop_index, dest1, dest2, &eToolkit);
}

typedef struct { u32 r5; } call_copyData_804747C_result;
void load_game_data(void);
/* register form: generated wrapper: copyData_804747C runs its typed function load_game_data directly (the adapter's statements, no GUEST_CALL) */
static inline call_copyData_804747C_result call_copyData_804747C(void) {
    load_game_data();
    return (call_copyData_804747C_result){ R5 };
}

void text_decompress_message_assets(Rec_text_decompress_message_assets_object *object);
/* generated wrapper: text_decompressMessageAssets_80471F8 calls its typed function text_decompress_message_assets directly (C values, no guest registers) */
static inline Rec_text_decompress_message_assets_object *call_text_decompressMessageAssets_80471F8(Rec_text_decompress_message_assets_object *object) {
    text_decompress_message_assets(object);
    return object;
}

u32 build_shop_list(u32 target, u32 state_ptr, Toolkit *toolkit_ptr);
typedef struct { u32 result; u32 state_ptr; } call_sub_8047B88_result_shop_initScreen_8046D4C;
/* generated wrapper: shop_buildFilteredList_8047B88 calls its typed function build_shop_list directly (C values, no guest registers) */
static inline call_sub_8047B88_result_shop_initScreen_8046D4C call_sub_8047B88_shop_initScreen_8046D4C(u32 target, u32 state_ptr) {
    u32 result = build_shop_list(target, state_ptr, G(Toolkit, A_eToolkit));
    return (call_sub_8047B88_result_shop_initScreen_8046D4C){ result, state_ptr };
}

typedef struct { Rec_chatbox_upload_window_tile_gfx_chatbox *r5; u32 r10, r11; } call_chatbox_uploadWindowTileGfx_804754C_result;
/* register form: generated wrapper: chatbox_uploadWindowTileGfx_804754C has no typed C interface yet */
static inline call_chatbox_uploadWindowTileGfx_804754C_result call_chatbox_uploadWindowTileGfx_804754C(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_uploadWindowTileGfx_804754C);
    return (call_chatbox_uploadWindowTileGfx_804754C_result){ G(Rec_chatbox_upload_window_tile_gfx_chatbox, R5), R10, R11 };
}

void copy_table_to_work_buffer(void);
/* generated wrapper: copy_table_80469F0_to_202F800_8047CEC calls its typed function copy_table_to_work_buffer directly (C values, no guest registers) */
static inline void call_copy_table_80469F0_to_202F800_8047CEC_shop_initScreen_8046D4C(void) {
    copy_table_to_work_buffer();
}

u32 draw_chip_list_rows(u32 first, Rec_byte_2019A00 *entries, u32 menu, Toolkit *toolkit);
/* generated wrapper: drawChipListFiveRows_8047594 calls its typed function draw_chip_list_rows directly (C values, no guest registers) */
static inline u32 call_drawChipListFiveRows_8047594_shop_initScreen_8046D4C(u32 first, Rec_byte_2019A00 *entries, u32 menu) {
    draw_chip_list_rows(first, entries, menu, &eToolkit);
    return menu;
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_mail_redrawSelectedEntry_804758C_result_shop_initScreen_8046D4C;
/* register form: generated wrapper: mail_redrawSelectedEntry_804758C has no typed C interface yet */
static inline call_mail_redrawSelectedEntry_804758C_result_shop_initScreen_8046D4C call_mail_redrawSelectedEntry_804758C_shop_initScreen_8046D4C(u32 r5) {
    R5 = r5;
    GUEST_CALL(mail_redrawSelectedEntry_804758C);
    return (call_mail_redrawSelectedEntry_804758C_result_shop_initScreen_8046D4C){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; } call_background_LoadAreaTiles_8047800_result_shop_initScreen_8046D4C;
/* register form: generated wrapper: background_LoadAreaTiles_8047800 has no typed C interface yet */
static inline call_background_LoadAreaTiles_8047800_result_shop_initScreen_8046D4C call_background_LoadAreaTiles_8047800_shop_initScreen_8046D4C(u32 r5) {
    R5 = r5;
    GUEST_CALL(background_LoadAreaTiles_8047800);
    return (call_background_LoadAreaTiles_8047800_result_shop_initScreen_8046D4C){ R1, R2, R3, R5 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_shop_initScreen_8046D4C;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_shop_initScreen_8046D4C call_battle_spawnEStructRecordsFromTable_80465A0_shop_initScreen_8046D4C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_shop_initScreen_8046D4C){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4; OverworldNPCObject *r5; u32 r6, r7; bool z, n, c, v; } call_chatbox_runScript_result_shop_initScreen_8046D4C;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_shop_initScreen_8046D4C call_chatbox_runScript_shop_initScreen_8046D4C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_shop_initScreen_8046D4C){ R2, R3, R4, G(OverworldNPCObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_shop_initScreen_8046D4C(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(u32 toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_shop_initScreen_8046D4C(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_shop_initScreen_8046D4C(void) {
    clear_render_mosaic_size(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_shop_initScreen_8046D4C(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

typedef struct { u32 r1, r2, r3; SubMenu *r5; } call_SetScreenFade_result_shop_initScreen_8046D4C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_shop_initScreen_8046D4C call_SetScreenFade_shop_initScreen_8046D4C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_shop_initScreen_8046D4C){ R1, R2, R3, G(SubMenu, R5) };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_gameState_getProtectedBugfrags_803D0F4_result;
/* register form: generated wrapper: gameState_getProtectedBugfrags_803D0F4 has no typed C interface yet */
static inline call_gameState_getProtectedBugfrags_803D0F4_result call_gameState_getProtectedBugfrags_803D0F4(void) {
    GUEST_CALL(gameState_getProtectedBugfrags_803D0F4);
    return (call_gameState_getProtectedBugfrags_803D0F4_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_protectedZennyOrZero_803D06C_result;
u32 protected_zenny_or_zero(u32 zenny, u32 arg1, Toolkit *toolkit);
/* register form: generated wrapper: protectedZennyOrZero_803D06C runs its typed function protected_zenny_or_zero directly (the adapter's statements, no GUEST_CALL) */
static inline call_protectedZennyOrZero_803D06C_result call_protectedZennyOrZero_803D06C(void) {
    R0 = protected_zenny_or_zero(R0, R1, G(Toolkit, R10));
    return (call_protectedZennyOrZero_803D06C_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1; } call_storeObfuscatedRandomToken_804733C_result;
/* register form: generated wrapper: storeObfuscatedRandomToken_804733C has no typed C interface yet */
static inline call_storeObfuscatedRandomToken_804733C_result call_storeObfuscatedRandomToken_804733C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(storeObfuscatedRandomToken_804733C);
    return (call_storeObfuscatedRandomToken_804733C_result){ R1 };
}

/* Shop screen setup: builds the chip lists, uploads graphics, draws the
 * screen, and stores the protected Zenny/bugfrag value and a random token
 * in the shop object. */
static void init_shop_screen(u32 shop) {
    u32 protected_value;

    call_packShopChipLists_8048DF8(LD8(shop + 4), byte_2019A00, A_byte_201AE00);
    shop = call_copyData_804747C().r5;
    shop = (u32)(uintptr_t)call_text_decompressMessageAssets_80471F8(G(Rec_text_decompress_message_assets_object, shop));

    {
        call_sub_8047B88_result_shop_initScreen_8046D4C sub = call_sub_8047B88_shop_initScreen_8046D4C(0, shop);
        shop = sub.state_ptr;
        ST16(shop + 0x12, sub.result);
    }

    shop = (u32)(uintptr_t)call_chatbox_uploadWindowTileGfx_804754C(shop).r5;
    call_copy_table_80469F0_to_202F800_8047CEC_shop_initScreen_8046D4C();
    shop = call_drawChipListFiveRows_8047594_shop_initScreen_8046D4C(0, byte_2019A00, shop);
    shop = call_mail_redrawSelectedEntry_804758C_shop_initScreen_8046D4C(shop).r5;
    shop = call_background_LoadAreaTiles_8047800_shop_initScreen_8046D4C(shop).r5;
    shop = call_battle_spawnEStructRecordsFromTable_80465A0_shop_initScreen_8046D4C(A_byte_8046B8C).r5;
    shop = (u32)(uintptr_t)call_chatbox_runScript_shop_initScreen_8046D4C(LD32(shop + 0x24), 0).r5;

    call_SetRenderInfoLCDControl_shop_initScreen_8046D4C(0x1F40);
    call_renderInfo_8001788_shop_initScreen_8046D4C();
    call_renderInfo_80017A0_shop_initScreen_8046D4C();
    call_toolkit_applyOverlayPalette_80015FC_shop_initScreen_8046D4C(0x18);
    shop = (u32)(uintptr_t)call_SetScreenFade_shop_initScreen_8046D4C(8, 0xC).r5;

    /* Pick the protected value based on the state byte pointed to by [shop+0x1C]. */
    if (LD32(LD32(shop + 0x1C)) == 1) {
        call_gameState_getProtectedBugfrags_803D0F4_result bugfrags = call_gameState_getProtectedBugfrags_803D0F4();
        shop = bugfrags.r5;
        protected_value = bugfrags.r0;
    } else {
        call_protectedZennyOrZero_803D06C_result zenny = call_protectedZennyOrZero_803D06C();
        shop = zenny.r5;
        protected_value = zenny.r0;
    }

    ST32(shop + 0x28, protected_value);
    call_storeObfuscatedRandomToken_804733C(protected_value, shop);
    ST8(shop, 4);
}

Next shop_initScreen_8046D4C(void) {
    init_shop_screen(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectAdvanceCounterToState8_8046DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_shopBuyMenu_updateFrame_8047134_result_battle_objectAdvanceCounterToState8_8046DDC;
/* register form: generated wrapper: shopBuyMenu_updateFrame_8047134 has no typed C interface yet */
static inline call_shopBuyMenu_updateFrame_8047134_result_battle_objectAdvanceCounterToState8_8046DDC call_shopBuyMenu_updateFrame_8047134_battle_objectAdvanceCounterToState8_8046DDC(Rec_byte_2011C10 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
    return (call_shopBuyMenu_updateFrame_8047134_result_battle_objectAdvanceCounterToState8_8046DDC){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the object's state counter by 2. Once it reaches 0x15 or more, clamp it
 * to 0x15 and switch the object's main state to 8. Then run the shared frame update
 * for the object. Nothing is returned: r0 is clobbered and the flags are not part of
 * the contract. */
static void battle_objectAdvanceCounterToState8(Rec_byte_2011C10 *object) {
    u8 *counter_addr = G(u8, (u32)(uintptr_t)object + 8);
    u32 counter = (u32)*counter_addr + 2;

    *counter_addr = counter;
    if (counter >= 0x15) {
        *counter_addr = 0x15;
        object->unk_00 = 8;
    }
    call_shopBuyMenu_updateFrame_8047134_battle_objectAdvanceCounterToState8_8046DDC(object);
}

/* battle_objectAdvanceCounterToState8_8046DDC(r5 = object) */
Next battle_objectAdvanceCounterToState8_8046DDC(void) {
    battle_objectAdvanceCounterToState8(G(Rec_byte_2011C10, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8046DF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* register form: generated wrapper: battleMenu_navigate_8047950 has no typed C interface yet */
static inline u32 call_battleMenu_navigate_8047950(u32 menu, u32 input, u32 cursor) {
    R2 = menu;
    R3 = input;
    R5 = cursor;
    GUEST_CALL(battleMenu_navigate_8047950);
    return R5;
}

/* register form: generated wrapper: shopBuyMenu_updateFrame_8047134 has no typed C interface yet */
static inline u32 call_shopBuyMenu_updateFrame_8047134_sub_8046DF8(u32 cursor) {
    R5 = cursor;
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
    return R5;
}

/* Runs the battle menu's input frame, then one shop buy-menu frame with the cursor
 * the battle menu left behind. Returns the cursor value the shop pass leaves, which
 * is the value the original ends with, so the entry hands it back as its output. */
static u32 battle_menu_then_shop_frame(u32 menu, u32 input, u32 cursor) {
    u32 navigated_cursor = call_battleMenu_navigate_8047950(menu, input, cursor);
    return call_shopBuyMenu_updateFrame_8047134_sub_8046DF8(navigated_cursor);
}

/* sub_8046DF8(r2 = menu, r3 = input, r5 = cursor) -> r5 */
Next sub_8046DF8(void) {
    R5 = battle_menu_then_shop_frame(R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── scramblePanel_tick_8046E06 ── */
/* register form: calls chatbox_mask_eFlags2009F38 outside this file, which has no typed C interface yet */
static bool chatbox_should_skip(u32 flag) {
    R0 = flag;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return ZERO_FLAG();            /* original: beq loc_8046E40 — skip when return == 0 */
}

/* register form: calls checkScrambledCounter_8047366 outside this file, which has no typed C interface yet */
static bool scrambled_counter_active(u32 counter) {
    R0 = counter;
    GUEST_CALL(checkScrambledCounter_8047366);
    return !ZERO_FLAG();           /* original: bne loc_8046E40 — skip when return != 0 */
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void set_screen_fade(u32 a, u32 b) {
    R0 = a;
    R1 = b;
    GUEST_CALL(SetScreenFade);
}

/* register form: calls shopBuyMenu_updateFrame_8047134 outside this file, which has no typed C interface yet */
static void call_sub_8047134(void) {
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
}

/* Drives the scramble-counter UI panel stored at `state_ptr`.
 *   ticker (byte at +8):   subtract 2 each call; once it reaches 0,
 *                          reset it and bump the frame counter.
 *   frames (byte at +0xA): increment; once it hits 0x10, reset both,
 *                          store 0x10 at +0 and trigger the screen fade.
 * Suppressed while the chatbox flag 8 is clear, or a scramble counter
 * is currently being resolved. */
static void animate_scramble_panel(Rec_animate_scramble_panel_state_ptr *state_ptr) {
    if (chatbox_should_skip(8))
        goto end;
    if (scrambled_counter_active(state_ptr->unk_28))
        goto end;

    {
        u32 ticker = (u32)state_ptr->unk_08 - 2;      /* ldrb / sub r0,#2 — 32-bit arithmetic */
        state_ptr->unk_08 = ticker;               /* strb stores low byte */
        if ((s32)ticker > 0)                      /* original: cmp r0,#0 ; bgt (signed) */
            goto end;
        state_ptr->unk_08 = 0;

        {
            u32 frames = (u32)state_ptr->unk_0A + 1;
            state_ptr->unk_0A = frames;
            if (frames < 0x10)               /* original: cmp r0,#0x10 ; blt (signed) */
                goto end;

            state_ptr->unk_0A = 0;
            state_ptr->unk_00 = 0x10;
            set_screen_fade(0xC, 0xC);
        }
    }

end:
    call_sub_8047134();
}

Next scramblePanel_tick_8046E06(void) {
    animate_scramble_panel(G(Rec_animate_scramble_panel_state_ptr, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── dialogueEnd_unlockPlayer_8046E48 ── */
/* register form: calls shopBuyMenu_updateFrame_8047134 outside this file, which has no typed C interface yet */
static void sub_8047134_call(void) {
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
}

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static bool is_screen_fade_active_sub_8046E48(void) {
    GUEST_CALL(IsScreenFadeActive);
    return ZERO_FLAG();  /* beq taken (Z=1) when a fade transition is in progress */
}

/* register form: calls checkScrambledCounter_8047366 outside this file, which has no typed C interface yet */
static bool scrambled_counter_valid(u32 counter) {
    R0 = counter;
    R1 = counter;
    GUEST_CALL(checkScrambledCounter_8047366);
    return ZERO_FLAG();  /* bne taken (Z=0) when the scramble check fails */
}

/* register form: calls bugfrags_syncProtectedCounters outside this file, which has no typed C interface yet */
static void apply_counter_normal(u32 counter) {
    R0 = counter;
    GUEST_CALL(bugfrags_syncProtectedCounters);
}

/* register form: calls protectZenny_803D02C outside this file, which has no typed C interface yet */
static void apply_counter_default(u32 counter) {
    R0 = counter;
    GUEST_CALL(protectZenny_803D02C);
}

/* register form: calls owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 outside this file, which has no typed C interface yet */
static void unlock_player_after_dialogue(void) {
    GUEST_CALL(owPlayer_unlockPlayerAfterNonNPCDialogue_809E122);
}

/* register form: calls resetGameStateToOpening_8005F84 outside this file, which has no typed C interface yet */
static void sub_8005F84_call(void) {
    GUEST_CALL(resetGameStateToOpening_8005F84);
}

/* Attempt to unlock the player after a non-NPC overworld dialogue ends.
 * Returns 1 on success, 0 if skipped (fade active or scramble check failed). */
static u32 handle_dialogue_unlock(Rec_handle_dialogue_unlock_dialogue_ptr *dialogue_ptr) {
    sub_8047134_call();

    if (is_screen_fade_active_sub_8046E48())
        return 0;

    u32 counter = dialogue_ptr->unk_28;
    if (!scrambled_counter_valid(counter))
        return 0;

    u32 state = *dialogue_ptr->unk_1C;
    if (state == 1)
        apply_counter_normal(counter);
    else
        apply_counter_default(counter);

    unlock_player_after_dialogue();
    sub_8005F84_call();
    return 1;
}

/* dialogueEnd_unlockPlayer_8046E48(r5 = dialogue struct ptr) -> r0 */
Next dialogueEnd_unlockPlayer_8046E48(void) {
    R0 = handle_dialogue_unlock(G(Rec_handle_dialogue_unlock_dialogue_ptr, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_tickBAndExit_8046E84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r8, r9; Toolkit *r10; u32 r11, r12; bool c, v; } call_sub_8047134_result;
/* register form: generated wrapper: shopBuyMenu_updateFrame_8047134 has no typed C interface yet */
static inline call_sub_8047134_result call_sub_8047134_sub_8046E84(void) {
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
    return (call_sub_8047134_result){ R2, R3, R4, R5, R6, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8046E84(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8046E84(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0, r1; } call_chatbox_GetState_8045F4C_result;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result call_chatbox_GetState_8045F4C(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

/* Chatbox tick logic for chatbox_tickBAndExit_8046E84.
 * Handles B-cancel, busy-prompt (script 1), and default exit (script 3). */

typedef struct {
    u32 r10;
    u32 r11;
} ChatboxTickResult;

/* R5 = chatbox state pointer; toolkit in R10 is read by shopBuyMenu_updateFrame_8047134 via its wrapper.
 * Dispatches based on B-button press, the 0x20 chatbox flag, and current state. */
static ChatboxTickResult chatbox_tick(Rec_chatbox_tick_cb *cb) {
    call_sub_8047134_result setup = call_sub_8047134_sub_8046E84();

    Joypad *joypad_ptr = setup.r10->JoypadPtr;
    u16 pressed = joypad_ptr->Pressed;

    bool run_default = false;

    if (pressed & 2) {
        /* B pressed: play "unselect" SFX, then fall through to default exit path */
        call_PlaySoundEffect_sub_8046E84(SOUND_UNSELECT_68, setup.r2);
        run_default = true;
    } else {
        bool mask =
            call_chatbox_mask_eFlags2009F38_sub_8046E84(0x20);
        if (!mask) {
            /* Flag 0x20 is set – chatbox is mid-prompt; check its state */
            call_chatbox_GetState_8045F4C_result st =
                call_chatbox_GetState_8045F4C();
            if (st.r0 == 0) {
                /* State idle → default exit */
                run_default = true;
            } else {
                /* Chatbox active → run confirmation script 1, state = 8 */
                call_chatbox_runScript(cb->unk_24, 1);
                cb->unk_00 = 8;
            }
        }
        /* else: flag 0x20 clear → original jumps to end (nothing to do) */
    }

    if (run_default) {
        /* Set 0x40 flag, run good-bye script 3, state = 0xC */
        call_chatbox_set_eFlags2009F38(0x40);
        call_chatbox_runScript(cb->unk_24, 3);
        cb->unk_00 = 0xC;
    }

    ChatboxTickResult out = { (u32)(uintptr_t)setup.r10, setup.r11 };
    return out;
}

/* chatbox_tickBAndExit_8046E84(r5 = chatbox state ptr, r10 = toolkit, lr) -> r10, r11 */
Next chatbox_tickBAndExit_8046E84(void) {
    ChatboxTickResult out = chatbox_tick(G(Rec_chatbox_tick_cb, R5));
    R10 = out.r10;
    R11 = out.r11;
    RETURN_TO_CALLER();
}

/* ── chatbox_confirmShopPurchase_8046ED2 ── */
/* register form: calls shopBuyMenu_updateFrame_8047134 outside this file, which has no typed C interface yet */
static void call_refresh_chatbox(void) {
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
}

/* register form: calls chatbox_mask_eFlags2009F38 outside this file, which has no typed C interface yet */
/* register form: relies on chatbox_mask_eFlags2009F38 leaving r0: its Z is r0 == 0 (and r0, r1), so testing
 * r0 is the original's branch on Z */
static u32 chatbox_mask_flag(u32 flag) {
    R0 = flag;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return R0;
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound(u32 sound) {
    R0 = sound;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls PlaySoundEffect with R7=0xFF (success path: "item acquired" marker,
 * preserved across the call so the function returns with R7=0xFF) */
static void play_sound_success(u32 sound) {
    R7 = 0xFF;
    R0 = sound;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls chatbox_GetState_8045F4C outside this file, which has no typed C interface yet */
static u32 chatbox_get_state(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return R0;
}

/* register form: calls checkScrambledCounter_8047366 outside this file, which has no typed C interface yet.
 * Inputs R0=counter R1=mult R2=cost; result in flags (Z=1 → check passed). */
static bool scrambled_check_fails(u32 counter, u32 mult, u32 cost) {
    R0 = counter; R1 = mult; R2 = cost;
    GUEST_CALL(checkScrambledCounter_8047366);
    return !ZERO_FLAG();
}

/* register form: calls chatbox_processPurchaseIfNotOwned outside this file, which has no typed C interface yet.
 * Inputs R0=code R1=param R7=item_ptr R8=remaining; result in flags (Z=1 → available). */
static bool availability_fails(u32 code, u32 param, u32 item_ptr, u32 remaining) {
    R0 = code; R1 = param; R7 = item_ptr; R8 = remaining;
    GUEST_CALL(chatbox_processPurchaseIfNotOwned);
    return !ZERO_FLAG();
}

/* register form: calls GiveChips outside this file, which has no typed C interface yet.
 * R0 (chip code) arrives from chatbox_processPurchaseIfNotOwned; R2=qty. Preserves R4,R5,R7,R8. */
static u32 give_chips(u32 chip_code, u32 qty) {
    R2 = qty;
    GUEST_CALL(GiveChips);
    return R0;
}

/* register form: calls GiveItem outside this file, which has no typed C interface yet */
static u32 give_item_sub_8046ED2(u32 id, u32 qty) {
    R0 = id; R1 = qty;
    GUEST_CALL(GiveItem);
    return R0;
}

/* register form: calls GiveNaviCustPrograms outside this file, which has no typed C interface yet */
static u32 give_navicust(u32 prog, u32 qty) {
    R0 = prog; R2 = qty;
    GUEST_CALL(GiveNaviCustPrograms);
    return R0;
}

/* register form: calls storeObfuscatedRandomToken_804733C outside this file, which has no typed C interface yet */
static void store_obfuscated_token(u32 value) {
    R0 = value;
    GUEST_CALL(storeObfuscatedRandomToken_804733C);
}

/* register form: calls chatbox_runScript outside this file, which has no typed C interface yet */
static void run_chatbox_script_sub_8046ED2(u32 archive, u32 script_idx) {
    R0 = archive; R1 = script_idx;
    GUEST_CALL(chatbox_runScript);
}

/* register form: calls shop_consumeMatchingEntry_8048DAE outside this file, which has no typed C interface yet */
static void record_purchase(u32 selected_idx, u32 kind, u32 code, u32 param, u32 type_val, u32 item_ptr) {
    R0 = selected_idx; R1 = kind; R2 = code; R3 = param; R4 = type_val; R7 = item_ptr;
    GUEST_CALL(shop_consumeMatchingEntry_8048DAE);
}

/* register form: calls shop_buildFilteredList_8047B88 outside this file, which has no typed C interface yet.
 * R7 = item_ptr is an input to shop_buildFilteredList_8047B88. */
static u32 get_updated_code(u32 code, u32 item_ptr) {
    R0 = code; R7 = item_ptr;
    GUEST_CALL(shop_buildFilteredList_8047B88);
    return R0;
}

/* register form: calls menu_clampListScrollAfterCountChange_8047CB6 outside this file, which has no typed C interface yet */
static void menu_clamp_list(void) {
    GUEST_CALL(menu_clampListScrollAfterCountChange_8047CB6);
}

/* Handle item/chip/navi-cust selection in the shop menu.
 * ctx (r5) is the dialog-box state pointer. Returns 0 (always). */
static u32 handle_item_selection(Rec_handle_item_selection_ctx *ctx) {
    call_refresh_chatbox();

    /* If both confirm buttons are pressed, mark "pressed" and play unselect sound */
    if (chatbox_mask_flag(0x20) && chatbox_mask_flag(0x100)) {
        ctx->unk_07 = 1;
        play_sound(SOUND_UNSELECT_68);
    }

    /* Gate: flag 8 must be set to proceed */
    if (!chatbox_mask_flag(8))
        return 0;

    /* If chatbox is busy displaying text */
    if (chatbox_get_state() != 0) {
        if (!ctx->unk_07)
            play_sound(SOUND_UNSELECT_68);
        run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
        ctx->unk_00 = 8;
        return 0;
    }

    /* Compute adjusted cost: type 1 uses raw cost, others multiply by 100 */
    u32 type_val = *ctx->unk_1C;
    Rec_handle_item_selection_item_ptr *item_ptr = ctx->unk_20;
    u32 raw_cost = item_ptr->unk_06;
    u32 mult = (type_val == 1) ? 1 : 0x64;
    u32 adjusted_cost = raw_cost * mult;

    /* Verify scrambled counter allows the purchase */
    u32 counter = ctx->unk_28;
    if (scrambled_check_fails(counter, mult, adjusted_cost)) {
        run_chatbox_script_sub_8046ED2(ctx->unk_24, 8);
        play_sound(SOUND_CANT_JACK_IN);
        ctx->unk_00 = 0x1C;
        return 0;
    }

    s32 remaining = counter - adjusted_cost;
    if (remaining < 0) {
        run_chatbox_script_sub_8046ED2(ctx->unk_24, 8);
        play_sound(SOUND_CANT_JACK_IN);
        ctx->unk_00 = 0x1C;
        return 0;
    }

    /* Play select sound when browsing a "type 2" category */
    if (type_val == 2)
        play_sound(SOUND_SELECT_67);

    /* Dispatch by item kind byte */
    item_ptr = ctx->unk_20;
    u32 kind = item_ptr->unk_00;
    u32 script_idx;

    if (kind == 2) {
        /* Chip */
        if (type_val == 2) {
            /* Special chip: store to 0x2C, set state 0x28, run script 6 */
            ctx->unk_2C = remaining;
            store_obfuscated_token(remaining);
            ctx->unk_00 = 0x28;
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 6);
            return 0;
        }
        u32 chip_code = item_ptr->unk_02;
        if (availability_fails(chip_code, item_ptr->unk_04, (u32)(uintptr_t)item_ptr, remaining)) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
            ctx->unk_00 = 8;
            return 0;
        }
        if (give_chips(chip_code, 1) != 0) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 9);
            play_sound(SOUND_CANT_JACK_IN);
            ctx->unk_00 = 0x1C;
            return 0;
        }
        script_idx = 7;
    } else if (kind == 1) {
        /* Item */
        u32 item_id = item_ptr->unk_02;
        if (availability_fails(item_id, 0xFF, (u32)(uintptr_t)item_ptr, remaining)) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
            ctx->unk_00 = 8;
            return 0;
        }
        if (give_item_sub_8046ED2(item_id, 1) != 0) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 9);
            play_sound(SOUND_CANT_JACK_IN);
            ctx->unk_00 = 0x1C;
            return 0;
        }
        script_idx = 6;
    } else {
        /* Navi Cust Program */
        u32 prog_code = item_ptr->unk_02;
        if (availability_fails(prog_code, item_ptr->unk_04, (u32)(uintptr_t)item_ptr, remaining)) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 1);
            ctx->unk_00 = 8;
            return 0;
        }
        if (give_navicust(prog_code + 0x90, 1) != 0) {
            run_chatbox_script_sub_8046ED2(ctx->unk_24, 9);
            play_sound(SOUND_CANT_JACK_IN);
            ctx->unk_00 = 0x1C;
            return 0;
        }
        script_idx = 0xC;
    }

    /* Success: update counter, record purchase, refresh menu list */
    ctx->unk_28 = remaining;
    store_obfuscated_token(remaining);

    item_ptr = ctx->unk_20;
    type_val = *ctx->unk_1C;
    record_purchase(ctx->unk_04, item_ptr->unk_00, item_ptr->unk_02,
                    item_ptr->unk_04, type_val, (u32)(uintptr_t)item_ptr);

    /* Reload item_ptr and pass it as R7 input to shop_buildFilteredList_8047B88 */
    item_ptr = ctx->unk_20;
    ctx->unk_12 = get_updated_code(item_ptr->unk_02, (u32)(uintptr_t)item_ptr);
    menu_clamp_list();

    ctx->unk_00 = 0x1C;
    run_chatbox_script_sub_8046ED2(ctx->unk_24, script_idx);
    ctx->unk_0D = 0xFF;
    play_sound_success(SOUND_UNK_73);
    return 0;
}

/* chatbox_confirmShopPurchase_8046ED2(r5 = ctx) -> r0 = 0, nz/c/v from final R0 */
Next chatbox_confirmShopPurchase_8046ED2(void) {
    R0 = handle_item_selection(G(Rec_handle_item_selection_ctx, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_stepContextScript_8047028 ── */
typedef struct {
    u32 menuData, itemData, drawData, savedMenuData, menuContext;
    u32 savedItemData, savedDrawData, frameData, displayData;
    u32 toolkit, updateData, scratch;
    bool carry, overflow;
} call_shopBuyMenu_updateFrame_8047134_result_chatbox_stepContextScript_8047028;

/* register form: generated wrapper: shopBuyMenu_updateFrame_8047134 has no typed C interface yet */
static inline call_shopBuyMenu_updateFrame_8047134_result_chatbox_stepContextScript_8047028 call_shopBuyMenu_updateFrame_8047134_chatbox_stepContextScript_8047028(Rec_byte_2011C10 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
    return (call_shopBuyMenu_updateFrame_8047134_result_chatbox_stepContextScript_8047028){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 eventFlags;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result_chatbox_stepContextScript_8047028;

/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_stepContextScript_8047028 call_chatbox_mask_eFlags2009F38_chatbox_stepContextScript_8047028(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_stepContextScript_8047028){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 scriptIndex, scriptData, displayData, savedArchive;
    u32 savedContext, savedScriptData, savedDisplayData;
    bool carry, overflow;
} call_chatbox_runScript_result_chatbox_stepContextScript_8047028;

/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_chatbox_stepContextScript_8047028 call_chatbox_runScript_chatbox_stepContextScript_8047028(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_chatbox_stepContextScript_8047028){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CHATBOX_CONTEXT_EVENT_MASK = 8,
    CHATBOX_REPEAT_SPEED = 8,
    CHATBOX_INITIAL_SPEED = 0x20,
    CHATBOX_REPEAT_SCRIPT = 1,
    CHATBOX_INITIAL_SCRIPT = 0xA
};

/* Update the shop menu and restart its dialogue while the event is active. */
static void chatbox_stepContextScript(Chatbox *context, Rec_byte_2011C10 *contextAddress) {
    call_shopBuyMenu_updateFrame_8047134_chatbox_stepContextScript_8047028(contextAddress);

    if (call_chatbox_mask_eFlags2009F38_chatbox_stepContextScript_8047028(
            CHATBOX_CONTEXT_EVENT_MASK).z)
        return;

    u32 scriptIndex = CHATBOX_REPEAT_SCRIPT;
    u8 speed = CHATBOX_REPEAT_SPEED;

    /* The shop context uses this halfword as its dialogue repeat flag. */
    u16 repeat;
    __builtin_memcpy(&repeat, &context->ChoicesPageTag, sizeof(repeat));
    if (repeat == 0) {
        scriptIndex = CHATBOX_INITIAL_SCRIPT;
        speed = CHATBOX_INITIAL_SPEED;
    }

    /* Set the dialogue speed before fetching the script archive. */
    __builtin_memcpy(context, &speed, sizeof(speed));
    u32 archive;
    __builtin_memcpy(&archive, &context->JoypadDown, sizeof(archive));
    call_chatbox_runScript_chatbox_stepContextScript_8047028(archive, scriptIndex);
}

Next chatbox_stepContextScript_8047028(void) {
    chatbox_stepContextScript(G(Chatbox, R5), G(Rec_byte_2011C10, R5));
    RETURN_TO_CALLER();
}

/* ── shop_stateStepWaitText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_shopBuyMenu_updateFrame_8047134_result_shop_stateStepWaitText;
/* register form: generated wrapper: shopBuyMenu_updateFrame_8047134 has no typed C interface yet */
static inline call_shopBuyMenu_updateFrame_8047134_result_shop_stateStepWaitText call_shopBuyMenu_updateFrame_8047134_shop_stateStepWaitText(Rec_byte_2011C10 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
    return (call_shopBuyMenu_updateFrame_8047134_result_shop_stateStepWaitText){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_shop_stateStepWaitText(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Advance the shop state machine while text is shown: update the buy menu each frame,
 * and once chatbox flag 8 is clear, move the state byte at stateAddr to 0x0C.
 * Always returns 0. */
#define SHOP_STATE_NEXT_AFTER_TEXT 0x0C
#define CHATBOX_FLAG_TEXT_WAIT     8

static u32 shop_wait_for_text_step(Rec_byte_2011C10 *stateAddr) {
    call_shopBuyMenu_updateFrame_8047134_shop_stateStepWaitText(stateAddr);

    /* Z is set when the flag is clear, in which case the state stays put. */
    call_chatbox_mask_eFlags2009F38_shop_stateStepWaitText(CHATBOX_FLAG_TEXT_WAIT);
    if (!call_chatbox_mask_eFlags2009F38_shop_stateStepWaitText(CHATBOX_FLAG_TEXT_WAIT))
        stateAddr->unk_00 = SHOP_STATE_NEXT_AFTER_TEXT;

    return 0;
}

/* shop_stateStepWaitText: 08047050-08047066 THUMB, bn6f asm03_2.s:2111
 * inputs: r5, lr. outputs: r0 and N/Z; r4-r7 preserved. */
Next shop_stateStepWaitText(void) {
    R0 = shop_wait_for_text_step(G(Rec_byte_2011C10, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_handleDialogChoice ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_shopBuyMenu_updateFrame_8047134_result_shopBuyMenu_handleDialogChoice;
/* register form: generated wrapper: shopBuyMenu_updateFrame_8047134 has no typed C interface yet */
static inline call_shopBuyMenu_updateFrame_8047134_result_shopBuyMenu_handleDialogChoice call_shopBuyMenu_updateFrame_8047134_shopBuyMenu_handleDialogChoice(u32 r5) {
    R5 = r5;
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
    return (call_shopBuyMenu_updateFrame_8047134_result_shopBuyMenu_handleDialogChoice){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_shopBuyMenu_handleDialogChoice(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0, r4, r5, r6; } call_chatbox_8045EEC_result;
/* register form: generated wrapper: chatbox_8045EEC has no typed C interface yet */
static inline call_chatbox_8045EEC_result call_chatbox_8045EEC(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_8045EEC);
    return (call_chatbox_8045EEC_result){ R0, R4, R5, R6 };
}

/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline void call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_shopBuyMenu_handleDialogChoice;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_shopBuyMenu_handleDialogChoice call_chatbox_runScript_shopBuyMenu_handleDialogChoice(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_shopBuyMenu_handleDialogChoice){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event-flag base for the shop's dialog choices (bn6f: ldr r2, =0x2420). */
#define SHOP_DIALOG_CHOICE_FLAG_BASE 0x2420u

/* Handle the shop's dialog choice. If the choice-ready flag (bit 8) is set, record the
 * chosen option as an event flag, mark the menu object as done (0xFF at +0xD), copy its
 * state byte from +1 to +0, and run the text script stored at +0x24 with index +6.
 * Returns the value r7 holds afterwards: 0xFF when the choice was handled, else r7In
 * unchanged (the original only sets r7 on that path). */
static u32 shopBuyMenu_applyDialogChoice(u32 menuObject, u32 r7In) {
    call_shopBuyMenu_updateFrame_8047134_shopBuyMenu_handleDialogChoice(menuObject);

    /* Z set means the choice-ready flag is clear: nothing more to do. */
    if (call_chatbox_mask_eFlags2009F38_shopBuyMenu_handleDialogChoice(8))
        return r7In;

    u32 chosenOption = call_chatbox_8045EEC(0).r0;
    call_SetEventFlag(SHOP_DIALOG_CHOICE_FLAG_BASE + chosenOption);

    ST8(menuObject + 0xD, 0xFF);
    ST8(menuObject + 0, LD8(menuObject + 1));

    u32 scriptArchive = LD32(menuObject + 0x24);
    u8 scriptIndex = LD8(menuObject + 6);
    call_chatbox_runScript_shopBuyMenu_handleDialogChoice(scriptArchive, scriptIndex);
    return 0xFF;
}

/* shopBuyMenu_handleDialogChoice: r5 = menu object, r7 preserved unless the choice ran -> r0 = 0 */
Next shopBuyMenu_handleDialogChoice(void) {
    R7 = shopBuyMenu_applyDialogChoice(R5, R7);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_confirmPurchase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_shopBuyMenu_updateFrame_8047134_result;
/* register form: generated wrapper: shopBuyMenu_updateFrame_8047134 has no typed C interface yet */
static inline call_shopBuyMenu_updateFrame_8047134_result call_shopBuyMenu_updateFrame_8047134(u32 r5) {
    R5 = r5;
    GUEST_CALL(shopBuyMenu_updateFrame_8047134);
    return (call_shopBuyMenu_updateFrame_8047134_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_shopBuyMenu_confirmPurchase(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 scrambled_counter_from_object(u32 object);
/* generated wrapper: checkScrambledCounter_8047366 calls its typed function scrambled_counter_from_object directly (C values, no guest registers) */
static inline bool call_checkScrambledCounter_8047366(u32 r0, u32 object) {
    u32 result = scrambled_counter_from_object(object);
    return (u32)result == (u32)r0;
}

typedef struct { u32 r0, r1, r5, r7, r8, r9; bool z, n; } call_chatbox_processPurchaseIfNotOwned_result;
/* register form: generated wrapper: chatbox_processPurchaseIfNotOwned has no typed C interface yet */
static inline call_chatbox_processPurchaseIfNotOwned_result call_chatbox_processPurchaseIfNotOwned(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_processPurchaseIfNotOwned);
    return (call_chatbox_processPurchaseIfNotOwned_result){ R0, R1, R5, R7, R8, R9, ZERO_FLAG(), NEGATIVE_FLAG() };
}

GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);
/* generated wrapper: GiveChips calls its typed function give_chips_GiveChips directly (C values, no guest registers) */
static inline u32 call_GiveChips_shopBuyMenu_confirmPurchase(u32 chipIdx, u32 codeLetter, u32 count) {
    return give_chips_GiveChips(chipIdx, codeLetter, count).chipsAdded;
}

typedef struct { u32 r1; } call_storeObfuscatedRandomToken_804733C_result_shopBuyMenu_confirmPurchase;
/* register form: generated wrapper: storeObfuscatedRandomToken_804733C has no typed C interface yet */
static inline call_storeObfuscatedRandomToken_804733C_result_shopBuyMenu_confirmPurchase call_storeObfuscatedRandomToken_804733C_shopBuyMenu_confirmPurchase(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(storeObfuscatedRandomToken_804733C);
    return (call_storeObfuscatedRandomToken_804733C_result_shopBuyMenu_confirmPurchase){ R1 };
}

u32 find_matching_entry(u32 record_index, u32 want_tag, u32 want_key, u32 want_sub, Toolkit *toolkit);
/* generated wrapper: shop_consumeMatchingEntry_8048DAE calls its typed function find_matching_entry directly (C values, no guest registers) */
static inline void call_shop_consumeMatchingEntry_8048DAE(u32 record_index, u32 want_tag, u32 want_key, u32 want_sub) {
    find_matching_entry(record_index, want_tag, want_key, want_sub, G(Toolkit, A_eToolkit));
}

u32 build_shop_list(u32 target, u32 state_ptr, Toolkit *toolkit_ptr);
/* generated wrapper: shop_buildFilteredList_8047B88 calls its typed function build_shop_list directly (C values, no guest registers) */
static inline u32 call_shop_buildFilteredList_8047B88(u32 target, u32 state_ptr) {
    return build_shop_list(target, state_ptr, G(Toolkit, A_eToolkit));
}

void clamp_list_scroll_after_count_change(u32 list);
/* generated wrapper: menu_clampListScrollAfterCountChange_8047CB6 calls its typed function clamp_list_scroll_after_count_change directly (C values, no guest registers) */
static inline void call_menu_clampListScrollAfterCountChange_8047CB6_shopBuyMenu_confirmPurchase(u32 list) {
    clamp_list_scroll_after_count_change(list);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_shopBuyMenu_confirmPurchase;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_shopBuyMenu_confirmPurchase call_chatbox_runScript_shopBuyMenu_confirmPurchase(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_shopBuyMenu_confirmPurchase){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_shopBuyMenu_confirmPurchase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Fields of the shop menu state (r5) */
enum {
    SHOP_MENU_STATE          = 0x00,  /* u8: current menu state */
    SHOP_MENU_SHOP_INDEX     = 0x04,  /* u8 */
    SHOP_MENU_UNK_0D         = 0x0D,  /* u8: set to 0xFF after a purchase */
    SHOP_MENU_ITEM_COUNT     = 0x12,  /* u16: entries in the filtered item list */
    SHOP_MENU_SELECTED_ITEM  = 0x20,  /* pointer to the highlighted shop entry */
    SHOP_MENU_TEXT_ARCHIVE   = 0x24,  /* pointer to the shopkeeper's text scripts */
    SHOP_MENU_MONEY_BACKUP   = 0x28,  /* u32: scrambled value from before the purchase */
    SHOP_MENU_MONEY          = 0x2C,  /* u32: scrambled counter paid from */
};

/* Fields of a shop entry */
enum {
    SHOP_ENTRY_TYPE = 0x0,  /* u8 */
    SHOP_ENTRY_ID   = 0x2,  /* u16: chip/item id */
    SHOP_ENTRY_CODE = 0x4,  /* u8: chip code */
};

/* Confirm the purchase of the highlighted shop entry. Chips are handed over here;
 * if they can't be given, the money is restored and the shopkeeper says so. */
static void confirm_shop_purchase(u32 menu) {
    call_shopBuyMenu_updateFrame_8047134(menu);

    /* wait until the chatbox flag is set */
    if (call_chatbox_mask_eFlags2009F38_shopBuyMenu_confirmPurchase(8))
        return;

    /* stop if the scrambled counter fails its check */
    if (!call_checkScrambledCounter_8047366(LD32(menu + SHOP_MENU_MONEY), menu))
        return;

    Rec_confirm_shop_purchase_item *item = G(Rec_confirm_shop_purchase_item, LD32(menu + SHOP_MENU_SELECTED_ITEM));
    call_chatbox_processPurchaseIfNotOwned_result purchase =
        call_chatbox_processPurchaseIfNotOwned(item->unk_02,
                                               item->unk_04, menu);
    if (!purchase.z) {
        call_chatbox_runScript_shopBuyMenu_confirmPurchase(LD32(menu + SHOP_MENU_TEXT_ARCHIVE), 1);
        ST8(menu + SHOP_MENU_STATE, 8);
        return;
    }

    if (call_GiveChips_shopBuyMenu_confirmPurchase(purchase.r0, purchase.r1, 1) != 0) {
        /* the chip couldn't be given: refund */
        u32 refund = LD32(menu + SHOP_MENU_MONEY_BACKUP);
        ST32(menu + SHOP_MENU_MONEY, refund);
        /* the script index is whatever the token routine leaves in r1 */
        u32 script = call_storeObfuscatedRandomToken_804733C_shopBuyMenu_confirmPurchase(refund, menu).r1;
        call_chatbox_runScript_result_shopBuyMenu_confirmPurchase text =
            call_chatbox_runScript_shopBuyMenu_confirmPurchase(LD32(menu + SHOP_MENU_TEXT_ARCHIVE), script);
        call_PlaySoundEffect_shopBuyMenu_confirmPurchase(SOUND_CANT_JACK_IN, text.r2);
        ST8(menu + SHOP_MENU_STATE, 0x1C);
        return;
    }

    /* purchase succeeded: commit the new money value */
    u32 money = LD32(menu + SHOP_MENU_MONEY);
    ST32(menu + SHOP_MENU_MONEY_BACKUP, money);
    call_storeObfuscatedRandomToken_804733C_shopBuyMenu_confirmPurchase(money, menu);

    /* take the bought entry out of the shop's stock */
    item = G(Rec_confirm_shop_purchase_item, LD32(menu + SHOP_MENU_SELECTED_ITEM));
    u32 shop_index = LD8(menu + SHOP_MENU_SHOP_INDEX);
    call_shop_consumeMatchingEntry_8048DAE(shop_index,
                                           item->unk_00,
                                           item->unk_02,
                                           item->unk_04);

    /* rebuild the item list and keep the cursor in range */
    item = G(Rec_confirm_shop_purchase_item, LD32(menu + SHOP_MENU_SELECTED_ITEM));
    u32 item_count = call_shop_buildFilteredList_8047B88(item->unk_02, menu);
    ST16(menu + SHOP_MENU_ITEM_COUNT, item_count);
    call_menu_clampListScrollAfterCountChange_8047CB6_shopBuyMenu_confirmPurchase(menu);

    ST8(menu + SHOP_MENU_STATE, 0x1C);
    call_chatbox_runScript_result_shopBuyMenu_confirmPurchase text =
        call_chatbox_runScript_shopBuyMenu_confirmPurchase(LD32(menu + SHOP_MENU_TEXT_ARCHIVE), 7);
    ST8(menu + SHOP_MENU_UNK_0D, 0xFF);
    call_PlaySoundEffect_shopBuyMenu_confirmPurchase(SOUND_UNK_73, text.r2);
}

/* shopBuyMenu_confirmPurchase(r5 = shop menu state) */
Next shopBuyMenu_confirmPurchase(void) {
    confirm_shop_purchase(R5);
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_updateFrame_8047134 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r6, r7; bool v; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ R2, R4, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_dispatchStateHandler_81179AE_result;
/* register form: generated wrapper: dispatchStateHandler_81179AE has no typed C interface yet */
static inline call_dispatchStateHandler_81179AE_result call_dispatchStateHandler_81179AE(void) {
    GUEST_CALL(dispatchStateHandler_81179AE);
    return (call_dispatchStateHandler_81179AE_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; bool z, n; } call_battle_clearMatchedQueue_result;
/* register form: generated wrapper: battle_clearMatchedQueue has no typed C interface yet */
static inline call_battle_clearMatchedQueue_result call_battle_clearMatchedQueue(Rec_byte_2011C10 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_clearMatchedQueue);
    return (call_battle_clearMatchedQueue_result){ R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 build_shop_list(u32 target, u32 state_ptr, Toolkit *toolkit_ptr);
/* generated wrapper: shop_buildFilteredList_8047B88 calls its typed function build_shop_list directly (C values, no guest registers) */
static inline u32 call_shop_buildFilteredList_8047B88_shopBuyMenu_updateFrame_8047134(u32 target, Rec_byte_2011C10 *state_ptr) {
    return build_shop_list(target, (u32)(uintptr_t)state_ptr, G(Toolkit, A_eToolkit));
}

void clamp_list_scroll_after_count_change(u32 list);
/* generated wrapper: menu_clampListScrollAfterCountChange_8047CB6 calls its typed function clamp_list_scroll_after_count_change directly (C values, no guest registers) */
static inline void call_menu_clampListScrollAfterCountChange_8047CB6(Rec_byte_2011C10 *list) {
    clamp_list_scroll_after_count_change((u32)(uintptr_t)list);
}

void copy_table_to_work_buffer(void);
/* generated wrapper: copy_table_80469F0_to_202F800_8047CEC calls its typed function copy_table_to_work_buffer directly (C values, no guest registers) */
static inline void call_copy_table_80469F0_to_202F800_8047CEC(void) {
    copy_table_to_work_buffer();
}

u32 draw_chip_list_rows(u32 first, Rec_byte_2019A00 *entries, u32 menu, Toolkit *toolkit);
/* generated wrapper: drawChipListFiveRows_8047594 calls its typed function draw_chip_list_rows directly (C values, no guest registers) */
static inline void call_drawChipListFiveRows_8047594(u32 first, Rec_byte_2019A00 *entries, Rec_byte_2011C10 *menu) {
    draw_chip_list_rows(first, entries, (u32)(uintptr_t)menu, &eToolkit);
}

u32 run_event_step(u32 object);
/* generated wrapper: ow_runEventStepFromStateTable calls its typed function run_event_step directly (C values, no guest registers) */
static inline void call_ow_runEventStepFromStateTable(Rec_byte_2011C10 *object) {
    run_event_step((u32)(uintptr_t)object);
}

void redraw_selected_entry(u32 entry_index);
/* generated wrapper: mail_redrawSelectedEntry_804758C calls its typed function redraw_selected_entry directly (C values, no guest registers) */
static inline void call_mail_redrawSelectedEntry_804758C(Rec_byte_2011C10 *entry_index) {
    redraw_selected_entry((u32)(uintptr_t)entry_index);
}

typedef struct { u32 r1, r2, r3, r5; } call_background_LoadAreaTiles_8047800_result;
/* register form: generated wrapper: background_LoadAreaTiles_8047800 has no typed C interface yet */
static inline call_background_LoadAreaTiles_8047800_result call_background_LoadAreaTiles_8047800(Rec_byte_2011C10 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(background_LoadAreaTiles_8047800);
    return (call_background_LoadAreaTiles_8047800_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_sprite_emitColumnEntry_80472E8_result;
/* register form: generated wrapper: sprite_emitColumnEntry_80472E8 has no typed C interface yet */
static inline call_sprite_emitColumnEntry_80472E8_result call_sprite_emitColumnEntry_80472E8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_emitColumnEntry_80472E8);
    return (call_sprite_emitColumnEntry_80472E8_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_shopBuyMenu_queueScrollArrowOam_804722C_result;
/* register form: generated wrapper: shopBuyMenu_queueScrollArrowOam_804722C has no typed C interface yet */
static inline call_shopBuyMenu_queueScrollArrowOam_804722C_result call_shopBuyMenu_queueScrollArrowOam_804722C(u32 r0, u32 r1, u32 r2, Rec_byte_2011C10 *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(shopBuyMenu_queueScrollArrowOam_804722C);
    return (call_shopBuyMenu_queueScrollArrowOam_804722C_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Shop "buy" menu work area (offsets from r5) */
#define SHOPMENU_STATE          0x00
#define SHOPMENU_ANIM           0x0B  /* cursor animation counter */
#define SHOPMENU_REBUILD_FLAG   0x0D  /* item count must be recounted */
#define SHOPMENU_BUSY_TIMER     0x0E
#define SHOPMENU_ITEM_COUNT     0x12
#define SHOPMENU_CURSOR_ROW     0x14
#define SHOPMENU_SCROLL         0x18

#define SHOP_VISIBLE_ROWS       5

typedef struct {
    u32 r1;             /* value left in r1 */
    u32 cmp_a, cmp_b;   /* a comparison that gives the final C and V flags */
} ShopFrameEnd;

static ShopFrameEnd shop_frame_end(u32 r1, u32 cmp_a, u32 cmp_b) {
    ShopFrameEnd end = { r1, cmp_a, cmp_b };
    return end;
}

/* End the frame with the C and V flags that the last arrow draw returned. */
static ShopFrameEnd shop_frame_end_with_flags(u32 r1, bool carry, bool overflow) {
    if (overflow)
        return carry ? shop_frame_end(r1, 0x80000000u, 1)
                     : shop_frame_end(r1, 0x7FFFFFFFu, 0xFFFFFFFFu);
    return carry ? shop_frame_end(r1, 0, 0)
                 : shop_frame_end(r1, 0, 1);
}

/* One frame of the shop's buy menu: update the scene, refresh the item list if
 * needed, then draw the cursor and the scroll arrows. */
static ShopFrameEnd shop_buy_menu_update_frame(u32 menu, Toolkit *toolkit) {
    call_call_sub_3005EBA(0, 0, 2, 0, 0x20, 0x14);
    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8();
    call_dispatchStateHandler_81179AE();

    /* The list is redrawn unless nothing is queued, busy or waiting for a recount */
    bool redraw_list = true;
    if (call_battle_clearMatchedQueue(G(Rec_byte_2011C10, menu)).z && LD16(menu + SHOPMENU_BUSY_TIMER) == 0) {
        if (LD8(menu + SHOPMENU_REBUILD_FLAG) == 0) {
            redraw_list = false;
        } else {
            ST8(menu + SHOPMENU_REBUILD_FLAG, 0);
            u32 item_count = call_shop_buildFilteredList_8047B88_shopBuyMenu_updateFrame_8047134(0, G(Rec_byte_2011C10, menu));
            ST16(menu + SHOPMENU_ITEM_COUNT, item_count);
        }
    }

    if (redraw_list) {
        call_menu_clampListScrollAfterCountChange_8047CB6(G(Rec_byte_2011C10, menu));
        call_copy_table_80469F0_to_202F800_8047CEC();
        call_drawChipListFiveRows_8047594(LD16(menu + SHOPMENU_SCROLL), byte_2019A00, G(Rec_byte_2011C10, menu));
        call_ow_runEventStepFromStateTable(G(Rec_byte_2011C10, menu));
    }

    call_mail_redrawSelectedEntry_804758C(G(Rec_byte_2011C10, menu));
    u32 r1 = call_background_LoadAreaTiles_8047800(G(Rec_byte_2011C10, menu)).r1;

    /* Move the background one step on both axes */
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    render_info->BGScrollXOffset = render_info->BGScrollXOffset - 1;
    render_info->BGScrollY = render_info->BGScrollY - 1;

    /* No cursor or arrows in these menu states */
    u32 state = LD8(menu + SHOPMENU_STATE);
    if (state == 4 || state == 0xC || state == 0x10)
        return shop_frame_end(r1, state, state);

    /* Cursor next to the selected row */
    u32 cursor_y = (LD16(menu + SHOPMENU_CURSOR_ROW) << 4) + 8;
    call_sprite_emitColumnEntry_80472E8_result cursor =
        call_sprite_emitColumnEntry_80472E8(0, cursor_y, LD8(menu + SHOPMENU_ANIM));
    r1 = cursor.r1;
    if (LD8(menu + SHOPMENU_STATE) == 8)
        ST8(menu + SHOPMENU_ANIM, cursor.r2);

    /* Scroll arrows only matter once the list fills the window */
    u32 item_count = LD16(menu + SHOPMENU_ITEM_COUNT);
    if (item_count < SHOP_VISIBLE_ROWS)
        return shop_frame_end(r1, item_count, SHOP_VISIBLE_ROWS);

    /* Up arrow: there are items above the window */
    if (LD16(menu + SHOPMENU_SCROLL) != 0)
        call_shopBuyMenu_queueScrollArrowOam_804722C(0x50, 3, 0, G(Rec_byte_2011C10, menu));

    /* Down arrow: there are items below the window */
    u32 scroll = LD16(menu + SHOPMENU_SCROLL);
    u32 items_from_top = LD16(menu + SHOPMENU_ITEM_COUNT) - scroll;
    if ((s32)items_from_top <= SHOP_VISIBLE_ROWS)
        return shop_frame_end(scroll, items_from_top, SHOP_VISIBLE_ROWS);

    call_shopBuyMenu_queueScrollArrowOam_804722C_result arrow =
        call_shopBuyMenu_queueScrollArrowOam_804722C(0x50, 0x55, 1, G(Rec_byte_2011C10, menu));
    return shop_frame_end_with_flags(arrow.r1, arrow.c, arrow.v);
}

/* shopBuyMenu_updateFrame_8047134(r5 = menu work area, r10 = toolkit) -> r1, c, v */
Next shopBuyMenu_updateFrame_8047134(void) {
    u32 saved_r4 = R4, menu = R5, saved_r6 = R6, saved_r7 = R7;
    ShopFrameEnd end = shop_buy_menu_update_frame(menu, G(Toolkit, R10));
    R1 = end.r1;
    SET_FLAGS_CMP(end.cmp_a, end.cmp_b);
    R4 = saved_r4, R5 = menu, R6 = saved_r6, R7 = saved_r7;   /* r4-r7 are preserved */
    RETURN_TO_CALLER();
}

/* ── text_decompressMessageAssets_80471F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

/* Unpacks the three LZ77-compressed message text assets into their RAM buffers.
 * The first source is found by following the pointer chain at object+0x1C, then +4.
 * The caller's r5 (the object) is preserved. */
void text_decompress_message_assets(Rec_text_decompress_message_assets_object *object) {
    Rec_text_decompress_message_assets_asset_table *asset_table = object->unk_1C;
    u32 first_source = asset_table->unk_04;

    call_SWI_LZ77UnCompReadNormalWrite8bit(first_source, A_unk_2029A00);
    call_SWI_LZ77UnCompReadNormalWrite8bit(A_CompText873DE4C, A_eDecomp202BA00);
    call_SWI_LZ77UnCompReadNormalWrite8bit(A_CompText873ECC8, A_eDecompressedTextArchive202DA00);
}

/* text_decompressMessageAssets_80471F8: input r5, output r5 (unchanged) */
Next text_decompressMessageAssets_80471F8(void) {
    text_decompress_message_assets(G(Rec_text_decompress_message_assets_object, R5));
    RETURN_TO_CALLER();
}

/* ── shopBuyMenu_queueScrollArrowOam_804722C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset in the shop menu state (r5): nonzero while the scroll arrow is hidden. */
#define SHOP_MENU_HIDE_ARROW_OFFSET 5

/* Queue the sprite for one of the shop buy list's scroll arrows.
 * x and attr0 form the first two OAM attributes; arrow picks the arrow's tile
 * (two tiles apart). The base tile cycles over a 32-frame animation.
 * If the arrow is hidden, nothing is queued and the nonzero hide byte is stored
 * in *hiddenOut (the original leaves it in r3). */
static void queue_scroll_arrow(u32 x, u32 attr0, u32 arrow, u32 menu, Toolkit *toolkit,
                               u32 *hiddenOut) {
    u32 hidden = LD8(menu + SHOP_MENU_HIDE_ARROW_OFFSET);
    if (hidden != 0) {
        *hiddenOut = hidden;
        return;
    }

    u32 attr01 = (x << 16) | attr0;
    u32 animFrame = LD16(toolkit->CurFramePtr) & 0x1F;
    /* byte_8047268: one halfword of OAM attr2 per animation frame */
    u32 attr2 = (u32)byte_8047268[animFrame] + (arrow << 1);

    call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, 0, 1);
}

/* shopBuyMenu_queueScrollArrowOam_804722C(r0 = x, r1 = attr0, r2 = arrow, r5 = menu state) */
Next shopBuyMenu_queueScrollArrowOam_804722C(void) {
    queue_scroll_arrow(R0, R1, R2, R5, G(Toolkit, R10), &R3);
    RETURN_TO_CALLER();
}

/* ── sprite_emitColumnEntry_80472E8 ── */
/* byte_8047318: halfword table indexed by column -- columns 0-5 hold
 * 0xE002, columns 6-11 hold 0xE006, columns 12-17 hold 0xE00A. */
#define COLUMN_COUNT 0x12

/* register form: calls sprite_queueOamEntryThunk_802FE28 outside this file, which has no typed C interface yet */
static void emit_column(u32 packed, u16 entry) {
    R0 = packed;
    R1 = entry;
    R2 = 0;
    R3 = 0;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* What one step leaves behind: the column's table halfword (r1, which
 * sprite_queueOamEntryThunk_802FE28 preserves), the advanced column counter (r2) and 0 (r3). */
typedef struct {
    u16 entry;
    u32 next_column;
    u32 zero;
} ColumnStep;

/* Feed the packed pair and the current column's table entry to sprite_queueOamEntryThunk_802FE28,
 * then advance the 18-column counter, wrapping back to 0 once it passes the
 * last column (the original compares signed, so negative counters are left
 * to keep incrementing). */
static ColumnStep advance_column(u32 upper, u32 lower, u32 column) {
    u32 packed = 0x40000000 | (upper << 16) | lower;
    u16 entry = byte_8047318[column];

    emit_column(packed, entry);

    u32 next = column + 1;
    if ((s32)next >= COLUMN_COUNT)
        next = 0;

    ColumnStep result = { entry, next, 0 };
    return result;
}

/* sprite_emitColumnEntry_80472E8(r0 = upper halfword, r1 = lower halfword, r2 = column counter)
 * Passes the packed halves plus the column's table entry on to sprite_queueOamEntryThunk_802FE28,
 * and leaves the incremented (wrapped) counter in r2. r4-r7 and lr are
 * untouched, r0 is scratch. */
Next sprite_emitColumnEntry_80472E8(void) {
    ColumnStep result = advance_column(R0, R1, R2);
    R1 = result.entry;
    R2 = result.next_column;
    R3 = result.zero;
    RETURN_TO_CALLER();
}

/* ── storeObfuscatedRandomToken_804733C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

/* Offset of the obfuscated token within the object passed in r5. */
#define TOKEN_OFFSET 0x30

/* Roll a nonzero random byte and store an obfuscated token built from it:
 *     ~(((base + byte) << 8) | (high nibble << 28) | (low nibble ^ high nibble))
 */
static void store_obfuscated_random_token(u32 base, u32 object) {
    u32 byte;
    do {
        byte = call_GetPositiveSignedRNG() & 0xFF;
    } while (byte == 0);

    u32 high_nibble = byte >> 4;
    u32 folded_nibbles = (byte & 0xF) ^ high_nibble;
    u32 token = ((base + byte) << 8) | (high_nibble << 28) | folded_nibbles;

    ST32(object + TOKEN_OFFSET, ~token);
}

/* storeObfuscatedRandomToken_804733C(r0 = base value, r5 = object) -> r1 (unchanged) */
Next storeObfuscatedRandomToken_804733C(void) {
    u32 base = R0, saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    store_obfuscated_random_token(base, R5);
    R0 = base;
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── checkScrambledCounter_8047366 ── */
/* Offset of the scrambled counter word inside the object pointed to by r5. */
#define SCRAMBLED_COUNTER_OFFSET 0x30

/* Recompute the check value for a scrambled counter word. The word is stored
 * inverted, so the counter is taken from bits 8..27 of ~word, and the expected
 * value is built from its top and bottom nibbles. */
static u32 scrambled_counter_expected(u32 stored_word) {
    u32 inverted = ~stored_word;
    u32 counter = (inverted >> 8) & 0xFFFFF;   /* bits 8..27 */
    u32 top_nibble = inverted >> 28;
    u32 low_nibble = inverted & 0xF;
    u32 check = (top_nibble << 4) | (low_nibble ^ top_nibble);
    return counter - check;
}

/* checkScrambledCounter_8047366(r0 = expected value, r5 = object) -> flags only.
 * Compares the recomputed counter against r0 and sets N/Z from the result.
 * r0, r1 and r2 are restored by the original's pop, so they are left alone. */
u32 scrambled_counter_from_object(u32 object) {
    return scrambled_counter_expected(LD32(object + SCRAMBLED_COUNTER_OFFSET));
}

/* sub_8047366 entry: r0 = value to compare against, r5 = object pointer */
Next checkScrambledCounter_8047366(void) {
    u32 computed = scrambled_counter_from_object(R5);
    SET_FLAGS_CMP(computed, R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_processPurchaseIfNotOwned ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_record_with_halfword_at_offset2(u32 key, Rec_byte_8047DA0 *first, s32 count);
/* generated wrapper: findRecordWithHalfwordAtOffset2_804743C calls its typed function find_record_with_halfword_at_offset2 directly (C values, no guest registers) */
static inline bool call_findRecordWithHalfwordAtOffset2_804743C_chatbox_processPurchaseIfNotOwned(u32 key, u32 r4, Rec_byte_8047DA0 *first) {
    u32 result = find_record_with_halfword_at_offset2(key, first, (s32)r4);
    return result == 0;
}

u32 battle_entry_missing(u32 wanted, s32 count, u32 entry);
/* generated wrapper: battleFindEntryByFieldByte_8047456 calls its typed function battle_entry_missing directly (C values, no guest registers) */
static inline bool call_battleFindEntryByFieldByte_8047456_chatbox_processPurchaseIfNotOwned(u32 wanted, u32 r4, Rec_byte_8047DA0 *entry) {
    u32 result = battle_entry_missing(wanted, (s32)r4, (u32)(uintptr_t)entry);
    return result == 0;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_chatbox_processPurchaseIfNotOwned(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 is_chip_code_invalid(u32 chip_id, u32 code);
/* generated wrapper: chip_isChipCodeAcceptable_8006F1E calls its typed function is_chip_code_invalid directly (C values, no guest registers) */
static inline bool call_sub_8006F1E(u32 chip_id, u32 code) {
    u32 result = is_chip_code_invalid(chip_id, code);
    return result == 0;
}

/* chatbox_processPurchaseIfNotOwned: 08047384-080473E6 THUMB, bn6f asm03_2.s:2496.
 * The original pushes r0, r1, r4-r9 on entry and pops them back in its epilogue,
 * so every register ends as it started. Only nz carries the result (0 or 1 in r0). */

/* Purchase result plus the entry values of the registers the original restores. */
typedef struct {
    u32 not_owned;
    u32 r0, r1, r4, r5, r6, r7, r8, r9;
} purchase_result;

/* Marks the chatbox purchase as pending and clears the scratch buffer if the item
 * is not owned. Returns true if it was not owned. */
static bool purchase_flag_if_not_owned(u32 arg0, u32 arg1, u32 chatbox) {
    Rec_purchase_flag_if_not_owned_record *record = G(Rec_purchase_flag_if_not_owned_record, LD32(chatbox + 0x1C));
    bool not_owned;

    if (record->unk_00 == 2) {
        /* Kind 2 records are checked by chip_isChipCodeAcceptable_8006F1E alone. */
        not_owned = !call_sub_8006F1E(arg0, arg1);
    } else {
        u32 slot = record->unk_0C;
        Rec_byte_8047DA0 *entry = G(Rec_byte_8047DA0, record->unk_08 + A_byte_8047DA0);
        if (!call_findRecordWithHalfwordAtOffset2_804743C_chatbox_processPurchaseIfNotOwned(arg0, slot, entry))
            not_owned = true;
        else
            not_owned = !call_battleFindEntryByFieldByte_8047456_chatbox_processPurchaseIfNotOwned(arg1, slot, entry);
    }

    if (!not_owned)
        return false;

    call_ZeroFillByWord_chatbox_processPurchaseIfNotOwned(A_byte_2019A00, 0x40 + 0x40);   /* clear 0x80 bytes */
    byte_2011C10.unk_12 = 0;
    ST16(chatbox + 0xE, 1);
    return true;
}

/* Typed body. The callees clobber r0, r1, r4-r7, so the entry values of every
 * register the original restores are passed in and returned unchanged. */
static purchase_result purchase_if_not_owned(u32 arg0, u32 arg1, u32 chatbox,
                                             u32 entry_r4, u32 entry_r6, u32 entry_r7,
                                             u32 entry_r8, u32 entry_r9) {
    purchase_result out;
    bool not_owned = purchase_flag_if_not_owned(arg0, arg1, chatbox);

    out.not_owned = not_owned;
    out.r0 = arg0;
    out.r1 = arg1;
    out.r4 = entry_r4;
    out.r5 = chatbox;
    out.r6 = entry_r6;
    out.r7 = entry_r7;
    out.r8 = entry_r8;
    out.r9 = entry_r9;
    return out;
}

/* Entry point. Restores the registers as the original's epilogue does and sets
 * nz from the result (tst r0, r0). */
Next chatbox_processPurchaseIfNotOwned(void) {
    purchase_result out = purchase_if_not_owned(R0, R1, R5, R4, R6, R7, R8, R9);
    R0 = out.r0, R1 = out.r1, R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7, R8 = out.r8, R9 = out.r9;
    SET_FLAGS_NZ(out.not_owned);
    RETURN_TO_CALLER();
}

/* ── battle_clearMatchedQueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 find_record_with_halfword_at_offset2(u32 key, Rec_byte_8047DA0 *first, s32 count);
/* generated wrapper: findRecordWithHalfwordAtOffset2_804743C calls its typed function find_record_with_halfword_at_offset2 directly (C values, no guest registers) */
static inline bool call_findRecordWithHalfwordAtOffset2_804743C(u32 key, u32 r4, Rec_byte_8047DA0 *first) {
    u32 result = find_record_with_halfword_at_offset2(key, first, (s32)r4);
    return result == 0;
}

u32 battle_entry_missing(u32 wanted, s32 count, u32 entry);
/* generated wrapper: battleFindEntryByFieldByte_8047456 calls its typed function battle_entry_missing directly (C values, no guest registers) */
static inline bool call_battleFindEntryByFieldByte_8047456(u32 wanted, u32 r4, Rec_byte_8047DA0 *entry) {
    u32 result = battle_entry_missing(wanted, (s32)r4, (u32)(uintptr_t)entry);
    return result == 0;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_clearMatchedQueue(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define QUEUE_ENTRY_SIZE      8
#define QUEUE_CLEAR_BYTES     0x80
#define QUEUE_DISABLED_MODE   2

/* Fields of the rule block pointed to by the owner at +0x1C */
#define RULES_PTR_OFFSET      0x1C
#define RULES_MODE            0x0
#define RULES_TABLE_OFFSET    0x8
#define RULES_COUNT           0xC

/* Look for any occupied queue entry whose halfword (+2) or byte (+4) matches one of the
 * rule records. On the first match, wipe the whole queue and reset word_2011C22.
 * Returns true if the queue was cleared. */
static bool clear_queue_if_matched(u32 owner) {
    Rec_clear_queue_if_matched_rules *rules = G(Rec_clear_queue_if_matched_rules, LD32(owner + RULES_PTR_OFFSET));

    if (rules->unk_00 == QUEUE_DISABLED_MODE)
        return false;

    u32 count = rules->unk_0C;
    Rec_byte_2019A00 *entry = byte_2019A00;
    u32 index = 0;

    do {
        if (entry->unk_00 != 0) {
            Rec_byte_8047DA0 *records = G(Rec_byte_8047DA0, LD32(LD32(owner + RULES_PTR_OFFSET) + RULES_TABLE_OFFSET)
                          + A_byte_8047DA0);

            /* both searches clear Z when they find a match */
            bool matched =
                !call_findRecordWithHalfwordAtOffset2_804743C(entry->unk_02, count, records)
                || !call_battleFindEntryByFieldByte_8047456(entry->unk_04_u8, count, records);

            if (matched) {
                call_ZeroFillByWord_battle_clearMatchedQueue(A_byte_2019A00, QUEUE_CLEAR_BYTES);
                word_2011C22 = 0;
                return true;
            }
        }
        entry += 1;
        index++;
    } while ((s32)index < (s32)count);

    return false;
}

/* battle_clearMatchedQueue(r5 = owner) -> Z clear if the queue was cleared */
/* register form: the search wrappers load r4 and r7 with their arguments, but callers
 * expect both to be preserved, so they are saved and restored around the call. */
Next battle_clearMatchedQueue(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    u32 cleared = clear_queue_if_matched(R5);
    R4 = saved_r4;
    R7 = saved_r7;
    SET_FLAGS_NZ(cleared);
    RETURN_TO_CALLER();
}

/* ── findRecordWithHalfwordAtOffset2_804743C ── */
/* Scans `count` 8-byte records starting at `first` (always visits at least one, like the
 * original do-while loop) for one whose halfword at offset 2 equals `key`.
 * Returns 0 if a match was found, 1 if not. */
u32 find_record_with_halfword_at_offset2(u32 key, Rec_byte_8047DA0 *first, s32 count) {
    u32 record = (u32)(uintptr_t)first;
    s32 index = 0;
    do {
        u16 value = LD16(record + 2);
        if (key == value)
            return 0;
        record += 8;
        index++;
    } while (index < count);
    return 1;
}

/* findRecordWithHalfwordAtOffset2_804743C(r0 = key, r4 = count, r7 = first record)
 * Sets Z when a match was found. The original restores r3-r7 from the stack on return,
 * so they are left unchanged here. */
Next findRecordWithHalfwordAtOffset2_804743C(void) {
    u32 notFound = find_record_with_halfword_at_offset2(R0, G(Rec_byte_8047DA0, R7), (s32)R4);
    SET_FLAGS_NZ(notFound);
    RETURN_TO_CALLER();
}

/* ── battleFindEntryByFieldByte_8047456 ── */
/* Scan a table of 8-byte entries for one whose byte at +4 equals `wanted`.
 * The first entry is always checked, even when count <= 0 (the original is a do-while).
 * Returns 1 if no entry matched, 0 if one did. */
u32 battle_entry_missing(u32 wanted, s32 count, u32 entry) {
    s32 index = 0;
    do {
        if (wanted == LD8(entry + 4))
            return 0;
        entry += 8;
        index++;
    } while (index < count);
    return 1;
}

/* battleFindEntryByFieldByte_8047456(r0 = wanted byte, r4 = entry count, r7 = table base)
 * Sets Z when a matching entry is found (the original's tst r6, r6).
 * r3..r7 are restored by the original's pop, so the adapter leaves them alone. */
Next battleFindEntryByFieldByte_8047456(void) {
    u32 not_found = battle_entry_missing(R0, (s32)R4, R7);
    SET_FLAGS_NZ(not_found);
    RETURN_TO_CALLER();
}

/* ── copyData_804747C ── */
void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_zero_fill_gfx(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_init_sub_8046664(void) {
    reset_entity_records();
}

/* register form: calls decompAndCopyData outside this file, which has no typed C interface yet */
static void call_decomp_and_copy_data(u32 table_addr) {
    R0 = table_addr;
    GUEST_CALL(decompAndCopyData);
}

/* Load game data into VRAM/work RAM: zero-fill GFX scratch buffers,
 * run the per-object init pass, then walk the ROM data table at
 * off_8047494 to decompress and copy all static graphics and data.
 * All output registers and flags are set by the final callee. */
void load_game_data(void) {
    call_zero_fill_gfx();
    call_init_sub_8046664();
    call_decomp_and_copy_data(A_off_8047494);
}

/* copyData_804747C: no computed outputs; callees leave r2-r7 and nz/c/v in place. */
Next copyData_804747C(void) {
    load_game_data();
    RETURN_TO_CALLER();
}

/* ── chatbox_uploadWindowTileGfx_804754C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline void call_CopyByEightWords_chatbox_uploadWindowTileGfx_804754C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
}

typedef struct { u32 r3, r6, r7, r8, r9, r10, r11, r12; bool v; } call_renderTextGfx_8045F8C_result_chatbox_uploadWindowTileGfx_804754C;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_chatbox_uploadWindowTileGfx_804754C call_renderTextGfx_8045F8C_chatbox_uploadWindowTileGfx_804754C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_chatbox_uploadWindowTileGfx_804754C){ R3, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

/* chatbox_uploadWindowTileGfx_804754C (0804754C): copies the toolkit's BG tile
 * block into the chatbox window staging buffer, then renders the window text
 * into VRAM. Returns the chatbox pointer unchanged (the original pops r5 back). */
static Rec_chatbox_upload_window_tile_gfx_chatbox *chatbox_upload_window_tile_gfx(Rec_chatbox_upload_window_tile_gfx_chatbox *chatbox, Toolkit *toolkit) {
    /* Tile block sits 0x800 bytes past the toolkit's BG tile-ID block pointer */
    u32 tile_block = toolkit->iBGTileIdBlocks_Ptr + (0x80 << 4);

    call_CopyByEightWords_chatbox_uploadWindowTileGfx_804754C(A_chatboxWindowTileStaging, tile_block, 0x800);

    /* The chatbox's text source is read after the copy, as in the original */
    call_renderTextGfx_8045F8C_chatbox_uploadWindowTileGfx_804754C(chatbox->unk_24,   /* source */
                               0x10,                   /* size/palette argument */
                               A_unk_2015E00,          /* text buffer */
                               0x6002000,              /* VRAM destination */
                               1, 1,                   /* r4, r5 flags */
                               A_textFontGlyphTiles_86A5D60,        /* font/config table */
                               0);                     /* r7 */
    return chatbox;
}

/* sub_804754C(r5 = chatbox, r10 = toolkit) -> r5; r10 and r11 pass through the wrappers */
Next chatbox_uploadWindowTileGfx_804754C(void) {
    R5 = (u32)(uintptr_t)chatbox_upload_window_tile_gfx(G(Rec_chatbox_upload_window_tile_gfx_chatbox, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── mail_redrawSelectedEntry_804758C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r8, r9, r10, r11, r12; } call_mail_drawSelectedEntry_80478D4_result;
/* register form: generated wrapper: mail_drawSelectedEntry_80478D4 has no typed C interface yet */
static inline call_mail_drawSelectedEntry_80478D4_result call_mail_drawSelectedEntry_80478D4(Rec_draw_highlighted_mail_entry_entry *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(mail_drawSelectedEntry_80478D4);
    return (call_mail_drawSelectedEntry_80478D4_result){ R8, R9, R10, R11, R12 };
}

/* Redraw the currently selected mail entry. The callee draws it and leaves
 * its results in r8-r12, which this function passes through unchanged. */
void redraw_selected_entry(u32 entry_index) {
    call_mail_drawSelectedEntry_80478D4(G(Rec_draw_highlighted_mail_entry_entry, entry_index));
}

/* mail_redrawSelectedEntry_804758C: r5 -> (r8-r12 from callee); r5 preserved */
Next mail_redrawSelectedEntry_804758C(void) {
    redraw_selected_entry(R5);
    RETURN_TO_CALLER();
}

/* ── drawChipListRowGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R6, R8, R9, R10, R11, R12 };
}

#define CHIP_ROW_GFX_SIZE   0x400      /* tile bytes per chip list row */
#define CHIP_NAME_LENGTH    8          /* characters drawn for the chip name */
#define CHIP_NAME_VRAM      0x6008400
#define CHIP_SUFFIX_VRAM    0x6008600  /* directly after the name's 8 characters */
#define CHIP_SUFFIX_ENTRY   0x10       /* script entry drawn after the name */
#define oListState_SuffixTextScript 0x24

/* Render the text tiles for one row of the chip list: the chip's name, then the
 * single character that follows it (presumably the chip code).
 * nameIndexX4 is the name's index in the text script, times 4. */
static void draw_chip_list_row(u32 row, u32 nameIndexX4, Rec_draw_chip_list_row_listState *listState) {
    u32 rowOffset = row * CHIP_ROW_GFX_SIZE;

    call_renderTextGfx_8045F8C(A_TextScript873EA50, nameIndexX4 >> 2,
                               A_eDecompBuffer2013A00 + rowOffset,
                               CHIP_NAME_VRAM + rowOffset,
                               CHIP_NAME_LENGTH, 1,
                               A_textFontGlyphTiles_86A5D60, 0);

    u32 suffixScript = listState->unk_24;
    call_renderTextGfx_8045F8C(suffixScript, CHIP_SUFFIX_ENTRY,
                               A_unk_2013C00 + rowOffset,
                               CHIP_SUFFIX_VRAM + rowOffset,
                               1, 1,
                               A_textFontGlyphTiles_86A5D60, 0);
}

/* drawChipListRowGfx(r0 = row, r1 = name index * 4, r5 = list state); keeps r0, r5, r7 */
Next drawChipListRowGfx(void) {
    u32 row = R0;
    u32 listState = R5;
    u32 savedR7 = R7;
    draw_chip_list_row(row, R1, G(Rec_draw_chip_list_row_listState, listState));
    R0 = row;
    R5 = listState;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── background_LoadAreaTiles_8047800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r6, r7; } call_CopyBackgroundTiles_result_background_LoadAreaTiles_8047800;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_background_LoadAreaTiles_8047800 call_CopyBackgroundTiles_background_LoadAreaTiles_8047800(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_background_LoadAreaTiles_8047800){ R1, R2, R3, R6, R7 };
}

/* Offset of the byte in the caller's state block that gives the right-hand
 * tile column of the area graphic. */
#define AREA_TILES_COLUMN_OFFSET 8

/* Copy the two area background tile maps into place, positioned horizontally
 * by the column stored in the state block. Returns the state pointer, which
 * the caller keeps in r5. */
static u32 load_area_background_tiles(u32 state) {
    /* 21x12 tiles at row 0, into 32x32 tile block 2 */
    u32 column = LD8(state + AREA_TILES_COLUMN_OFFSET) - 0x15;
    call_CopyBackgroundTiles_background_LoadAreaTiles_8047800(column, 0, 2, eTileIds2018A04, 0x15, 0xC);

    /* 18x10 tiles, two columns further right at row 1, into tile block 0.
     * The column byte is read again after the first copy. */
    column = LD8(state + AREA_TILES_COLUMN_OFFSET) - 0x15 + 2;
    call_CopyBackgroundTiles_background_LoadAreaTiles_8047800(column, 1, 0, byte_202F800, 0x12, 0xA);

    return state;
}

/* background_LoadAreaTiles_8047800(r5 = state block) -> r5 unchanged;
 * r1-r3 are left as the second CopyBackgroundTiles call returns them. */
Next background_LoadAreaTiles_8047800(void) {
    /* register form: the tile copies overwrite r4, r6 and r7, which callers
     * expect to be preserved, so they are saved across the call. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = load_area_background_tiles(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_runEventStepFromStateTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5, r7; } call_sub_80478B8_result_ow_runEventStepFromStateTable;
/* register form: generated wrapper: initChapterSlots_80478B8 has no typed C interface yet */
static inline call_sub_80478B8_result_ow_runEventStepFromStateTable call_sub_80478B8_ow_runEventStepFromStateTable(void) {
    GUEST_CALL(initChapterSlots_80478B8);
    return (call_sub_80478B8_result_ow_runEventStepFromStateTable){ R2, R5, R7 };
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(record);
}

SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
/* generated wrapper: setFieldsInThreeTableEntries_811980C calls its typed function set_fields_in_three_entries directly (C values, no guest registers) */
static inline void call_setFieldsInThreeTableEntries_811980C(u32 field_a, u32 field_b, u32 first_index, u32 field_c) {
    set_fields_in_three_entries(field_a, field_b, first_index, field_c);
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_setPositionForIdRange3_8119854_result;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result call_sprite_setPositionForIdRange3_8119854(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result){ R4, R5, R6, R7 };
}

void chatbox_runScript_impl(Toolkit *toolkit, u16 *archive, u32 script_idx);
/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_ow_runEventStepFromStateTable(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(&eToolkit, archive, script_idx);
}

/* ow_runEventStepFromStateTable: 08047834-080478B8 THUMB, bn6f asm03_2.s:3185
 *
 * The object at r5 is looked up in a 8-byte-per-entry state table (byte_2019A00),
 * indexed by the sum of two halfwords in the object. The state byte selects which
 * text script runs and which sprite and table setup happens. The object pointer
 * is returned unchanged, since the original restores r5 from the stack.
 */

u32 run_event_step(u32 object) {
    Rec_byte_2019A00 *entry;
    u8 state;

    /* Nothing to do unless the object's active flag (byte +5) is set. */
    if (LD8(object + 5) == 0)
        return object;

    /* Find this object's state-table entry. */
    entry = &byte_2019A00[(LD16(object + 0x14) + LD16(object + 0x18))];
    state = entry->unk_00;

    if (state == 2) {
        call_sub_80478B8_ow_runEventStepFromStateTable();
        call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8046B74);
        call_setFieldsInThreeTableEntries_811980C(entry->unk_02, entry->unk_04_u8, 0, 0);
        call_sprite_setPositionForIdRange3_8119854(0x78, 0x50, 0);
        call_chatbox_runScript_ow_runEventStepFromStateTable(eTextScript202BA04, 0x7F);
    } else if (state == 1) {
        call_chatbox_runScript_ow_runEventStepFromStateTable(eTextScript202BA04, entry->unk_02);
        call_sub_80478B8_ow_runEventStepFromStateTable();
    } else {
        call_chatbox_runScript_ow_runEventStepFromStateTable(eTextScript202DA04, entry->unk_02 >> 2);
        call_sub_80478B8_ow_runEventStepFromStateTable();
        call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_8046B84);
    }

    return object;
}

/* ow_runEventStepFromStateTable(r5 = object) -> r5 (unchanged).
 * r4, r6, r7 are restored as in the original; only r5 is the result. */
Next ow_runEventStepFromStateTable(void) {
    R5 = run_event_step(R5);
    RETURN_TO_CALLER();
}

/* ── initChapterSlots_80478B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Results of sub_8046696 (clears a scale state entry). The caller ignores them. */
typedef struct { u32 result0, result1, result2, result3, result4, result5; } call_sub_8046696_result;
/* register form: generated wrapper: sub_8046696 has no typed C interface yet */
static inline call_sub_8046696_result call_sub_8046696(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8046696);
    return (call_sub_8046696_result){ R2, R3, R4, R5, R6, R7 };
}

/* Values the caller holds in four registers that the slot calls overwrite.
 * They are passed in and handed back so the adapter can restore them. */
typedef struct {
    u32 value0, value1, value2, value3;
} CalleeSavedRegs;

/* Number of chapter/area state slots, indexed 0..3. */
enum { CHAPTER_SLOT_COUNT = 4 };

/* Run sub_8046696 for every chapter slot in order. Its results are not needed, so the
 * last call's leftover output is left in place for the caller. Returns the caller's
 * preserved values. */
static CalleeSavedRegs poll_four_slots(u32 caller_value0, u32 caller_value1,
                                       u32 caller_value2, u32 caller_value3) {
    CalleeSavedRegs saved;

    for (u32 slot = 0; slot < CHAPTER_SLOT_COUNT; slot++)
        call_sub_8046696(slot);

    saved.value0 = caller_value0;
    saved.value1 = caller_value1;
    saved.value2 = caller_value2;
    saved.value3 = caller_value3;
    return saved;
}

/* initChapterSlots_80478B8: initializes the four chapter slots via sub_8046696, then
 * restores the caller's preserved values. The leftover output of the last call is kept. */
Next initChapterSlots_80478B8(void) {
    CalleeSavedRegs saved = poll_four_slots(R4, R5, R6, R7);
    R4 = saved.value0;
    R5 = saved.value1;
    R6 = saved.value2;
    R7 = saved.value3;
    RETURN_TO_CALLER();
}

/* ── mail_drawSelectedEntry_80478D4 ── */
/* Mail list entry object (arrives in r5) — field offsets as used by the disassembly. */
#define ENTRY_CURSOR_INDEX  0x08  /* u8: which list row is currently highlighted */
#define ENTRY_INFO_PTR      0x1C  /* -> entry info record */
#define ENTRY_TEXT_PTR      0x24  /* reader text shown for this entry */
#define ENTRY_ID            0x28  /* entry id recorded in the shared menu state */
#define MENU_STATE_ID_SLOT  8     /* id slot inside the unk_200a220 struct */

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet */
static void copy_background_tiles_sub_80478D4(u32 j, u32 i, u32 which_tile_block_32x32,
                                  u32 tile_ids, u32 j_size, u32 i_size)
{
    R0 = j;
    R1 = i;
    R2 = which_tile_block_32x32;
    R3 = tile_ids;
    R4 = j_size;
    R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
}

/* register form: calls renderTextGfx_8045F8C outside this file, which has no typed C interface yet */
static void render_text_gfx(u32 text_ptr, u32 style, u32 source_gfx, u32 dest_vram,
                            u32 param4, u32 param5, u32 lookup_table, u32 param7)
{
    R0 = text_ptr;
    R1 = style;
    R2 = source_gfx;
    R3 = dest_vram;
    R4 = param4;
    R5 = param5;
    R6 = lookup_table;
    R7 = param7;
    GUEST_CALL(renderTextGfx_8045F8C);
}

/* Redraw the currently highlighted entry of the mail list: its icon tiles,
 * the name strip next to it, and the text the reader shows for it. */
static void draw_highlighted_mail_entry(Rec_draw_highlighted_mail_entry_entry *entry, Toolkit *toolkit)
{
    u32 cursor = entry->unk_08;
    u32 info_value = LD32(entry->unk_1C);

    /* Info value 1 selects the alternate icon tile table. */
    u32 icon_tile_ids = (info_value == 1) ? A_unk_2019404 : A_unk_2019204;

    /* Icon: 9x5 tiles out of background block 2, one row higher per entry. */
    copy_background_tiles_sub_80478D4(0x1E - (cursor - 0xC), 0, 2, icon_tile_ids, 9, 5);

    /* Name strip: 7x2 tiles out of background block 0, just below the icon. */
    copy_background_tiles_sub_80478D4(0x1E - (cursor - 0xD), 2, 0, A_byte_8046B58, 7, 2);

    /* Remember which entry is selected, then render its text into VRAM. */
    toolkit->Unk200a220_Ptr->Unk_08 = entry->unk_28;
    render_text_gfx(entry->unk_24,
                    (info_value == 1) ? 0xD : 0xE,
                    A_unk_2015A00,
                    0x600A400 /* reader text tiles in VRAM */,
                    7, 1, A_textFontGlyphTiles_86A5D60, 0);
}

/* mail_drawSelectedEntry_80478D4: r5 = mail list entry, r10 = toolkit.
 * The routine itself preserves r4-r9 (the original push/pop), and the callees
 * leave r10-r12 alone, so only the callee-clobbered r4-r7 need restoring. */
Next mail_drawSelectedEntry_80478D4(void) {
    u32 keep_r4 = R4, keep_r5 = R5, keep_r6 = R6, keep_r7 = R7;
    draw_highlighted_mail_entry(G(Rec_draw_highlighted_mail_entry_entry, R5), G(Toolkit, R10));
    R4 = keep_r4;
    R5 = keep_r5;
    R6 = keep_r6;
    R7 = keep_r7;
    RETURN_TO_CALLER();
}

/* ── battleMenu_navigate_8047950 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5, r10; } call_menu_showDialogOnUnselect_8047A80_result;
/* register form: generated wrapper: menu_showDialogOnUnselect_8047A80 has no typed C interface yet */
static inline call_menu_showDialogOnUnselect_8047A80_result call_menu_showDialogOnUnselect_8047A80(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_showDialogOnUnselect_8047A80);
    return (call_menu_showDialogOnUnselect_8047A80_result){ R2, R5, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4; OverworldNPCObject *r5; u32 r6, r7; } call_chatbox_runScript_result_battleMenu_navigate_8047950;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battleMenu_navigate_8047950 call_chatbox_runScript_battleMenu_navigate_8047950(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battleMenu_navigate_8047950){ R2, R4, G(OverworldNPCObject, R5), R6, R7 };
}

typedef struct { u32 r2, r5, r7; } call_initChapterSlots_80478B8_result;
/* register form: generated wrapper: initChapterSlots_80478B8 has no typed C interface yet */
static inline call_initChapterSlots_80478B8_result call_initChapterSlots_80478B8(void) {
    GUEST_CALL(initChapterSlots_80478B8);
    return (call_initChapterSlots_80478B8_result){ R2, R5, R7 };
}

typedef struct { u32 r2, r5, r10; } call_battleMenu_showChipInfo_result;
/* register form: generated wrapper: battleMenu_showChipInfo has no typed C interface yet */
static inline call_battleMenu_showChipInfo_result call_battleMenu_showChipInfo(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battleMenu_showChipInfo);
    return (call_battleMenu_showChipInfo_result){ R2, R5, R10 };
}

/* battleMenu_navigate_8047950 (0x08047950): per-frame input for the battle chip menu.
 * Moves the cursor and the scroll window, opens the dialog or chip info, and requests
 * a redraw when the selection changed. Field names other than the joypad ones are
 * provisional, inferred from how the code uses them. */

#define oBattleMenu_PanelOpen      0x05  /* u8: info panel toggle */
#define oBattleMenu_Dirty          0x0D  /* u8: 0xFF requests a redraw */
#define oBattleMenu_ItemCount      0x12  /* u16: number of entries */
#define oBattleMenu_Cursor         0x14  /* u16: highlighted row in the window */
#define oBattleMenu_CursorPrev     0x16  /* u16: cursor as it was on entry */
#define oBattleMenu_Scroll         0x18  /* u16: index of the top visible entry */
#define oBattleMenu_ScrollPrev     0x1A  /* u16: scroll as it was on entry */
#define oBattleMenu_ModePtr        0x1C  /* u32*: points at the menu mode word */
#define oBattleMenu_ScriptArchive  0x24  /* u32: text archive for the panel */

#define MENU_KEY_A     0x001
#define MENU_KEY_B     0x002
#define MENU_KEY_UP    0x040
#define MENU_KEY_DOWN  0x080
#define MENU_KEY_R     0x100
#define MENU_KEY_L     0x200

/* Callees can return a different menu pointer and leave a different r2, so every
 * call hands back the updated pair. */
typedef struct {
    u32 menu;   /* r5 */
    u32 r2;     /* r2 */
} NavState;

static NavState play_menu_sound(NavState s) {
    call_PlaySoundEffect_result res = call_PlaySoundEffect(SOUND_UNK_66, s.r2);
    return (NavState){res.r5, res.r2};
}

static NavState show_dialog(NavState s) {
    call_menu_showDialogOnUnselect_8047A80_result res =
        call_menu_showDialogOnUnselect_8047A80(s.menu);
    return (NavState){res.r5, res.r2};
}

static NavState show_chip_info(NavState s, u32 r3) {
    call_battleMenu_showChipInfo_result res = call_battleMenu_showChipInfo(r3, s.menu);
    return (NavState){res.r5, res.r2};
}

/* Flip the info panel. Opening it (flag goes to 0) runs the panel script. */
static NavState toggle_panel(NavState s) {
    u8 open;
    call_chatbox_runScript_result_battleMenu_navigate_8047950 chat;
    call_initChapterSlots_80478B8_result tail;

    s = play_menu_sound(s);
    open = LD8(s.menu + oBattleMenu_PanelOpen) ^ 0xFF;
    ST8(s.menu + oBattleMenu_PanelOpen, open);
    if (open == 0) {
        chat = call_chatbox_runScript_battleMenu_navigate_8047950(LD32(s.menu + oBattleMenu_ScriptArchive), 1);
        s.menu = (u32)(uintptr_t)chat.r5;
        s.r2 = chat.r2;
        tail = call_initChapterSlots_80478B8();
        s.menu = tail.r5;
        s.r2 = tail.r2;
    }
    ST8(s.menu + oBattleMenu_Dirty, 0xFF);
    return s;
}

/* Up/Down and L/R movement of the cursor and the scroll window.
 * Returns r2 as the movement leaves it: the cursor sound call receives it. */
static u32 move_selection(Rec_move_selection_menu *menu, u32 mode, u16 held, u32 r2) {
    s32 count = menu->unk_12;
    s32 cursor;
    s32 scroll;
    s32 limit;
    s32 max_scroll;

    if (held & MENU_KEY_UP) {
        /* Move the cursor up; at the top, scroll the window up instead. */
        cursor = menu->unk_14;
        if (cursor != 0) {
            menu->unk_14 = cursor - 1;
        } else {
            scroll = menu->unk_18;
            if (scroll != 0)
                menu->unk_18 = scroll - 1;
        }
        return r2;
    }

    if (count > 5 && mode == 2 && (held & MENU_KEY_L)) {
        /* Page up by five entries. */
        scroll = menu->unk_18;
        if (scroll >= 5)
            menu->unk_18 = scroll - 5;
        else
            menu->unk_18 = 0;
        return r2;
    }

    if (held & MENU_KEY_DOWN) {
        /* Move the cursor down, up to the visible window size; then scroll. */
        cursor = (u32)menu->unk_14 + 1;
        menu->unk_14 = cursor;
        limit = (count <= 5) ? count : 5;
        if (cursor < limit)
            return 5;

        menu->unk_14 = limit - 1;
        scroll = (u32)menu->unk_18 + 1;
        menu->unk_18 = scroll;
        max_scroll = count - limit;
        if (scroll > max_scroll) {
            menu->unk_18 = max_scroll;
            return max_scroll;
        }
        return max_scroll + 1;
    }

    if (count > 5 && mode == 2 && (held & MENU_KEY_R)) {
        /* Page down by five entries. */
        scroll = (u32)menu->unk_18 + 5;
        menu->unk_18 = scroll;
        max_scroll = count - 5;
        if (scroll >= max_scroll)
            menu->unk_18 = max_scroll;
        return max_scroll;
    }

    return r2;
}

static u32 battle_menu_navigate(Rec_battle_menu_navigate_menu *menu, u32 r2, u32 r3, Toolkit *toolkit) {
    NavState s = {(u32)(uintptr_t)menu, r2};
    u32 mode;
    Joypad *joypad;
    u16 pressed;
    s32 count;

    /* Remember the cursor and scroll so the end can tell whether they moved. */
    menu->unk_1A = menu->unk_18;
    menu->unk_16 = menu->unk_14;

    mode = *menu->unk_1C;
    joypad = toolkit->JoypadPtr;
    pressed = joypad->Pressed;
    count = menu->unk_12;

    if (pressed & MENU_KEY_B) {
        /* B: show the dialog, or close the panel if it is open. */
        if (LD8(s.menu + oBattleMenu_PanelOpen) == 0)
            s = show_dialog(s);
        else
            s = toggle_panel(s);
    } else if (count == 0) {
        /* Empty list: nothing to do. */
    } else if (mode != 2 && (pressed & MENU_KEY_R)) {
        s = toggle_panel(s);
    } else if (pressed & MENU_KEY_A) {
        /* A: show chip info, or toggle the panel if it is open. */
        if (LD8(s.menu + oBattleMenu_PanelOpen) != 0)
            s = toggle_panel(s);
        else
            s = show_chip_info(s, r3);
    } else {
        s.r2 = move_selection(G(Rec_move_selection_menu, s.menu), mode, joypad->LowSensitivityHeld, s.r2);  /* 4: held buttons */
    }

    /* If the selection moved, play the cursor sound and request a redraw. */
    if (LD16(s.menu + oBattleMenu_Cursor) != LD16(s.menu + oBattleMenu_CursorPrev)
        || LD16(s.menu + oBattleMenu_Scroll) != LD16(s.menu + oBattleMenu_ScrollPrev)) {
        s = play_menu_sound(s);
        ST8(s.menu + oBattleMenu_Dirty, 0xFF);
    }
    return s.menu;
}

Next battleMenu_navigate_8047950(void) {
    /* Thin adapter: r5 is the menu pointer, r2 and r3 are inputs, r10 is the toolkit. */
    R5 = battle_menu_navigate(G(Rec_battle_menu_navigate_menu, R5), R2, R3, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── menu_showDialogOnUnselect_8047A80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_result_menu_showDialogOnUnselect_8047A80;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_menu_showDialogOnUnselect_8047A80 call_chatbox_runScript_menu_showDialogOnUnselect_8047A80(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_menu_showDialogOnUnselect_8047A80){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_menu_showDialogOnUnselect_8047A80;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_menu_showDialogOnUnselect_8047A80 call_PlaySoundEffect_menu_showDialogOnUnselect_8047A80(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_menu_showDialogOnUnselect_8047A80){ R2, R3, R4, R5, R6, R7, R10 };
}

/* Switch the menu to its dialog state and play the unselect sound.
 * Sets the state byte at menu to 0x14, runs script 2 from the archive
 * pointer at menu+0x24 in the chatbox, then plays the unselect sound.
 * Only the chatbox's r2 result is needed, passed on to PlaySoundEffect. */
static void menu_showDialogOnUnselect(Rec_menu_showDialogOnUnselect_menu *menu) {
    u32 archive;
    call_chatbox_runScript_result_menu_showDialogOnUnselect_8047A80 script;
    menu->unk_00 = 0x14;
    archive = menu->unk_24;
    script = call_chatbox_runScript_menu_showDialogOnUnselect_8047A80(archive, 2);
    call_PlaySoundEffect_menu_showDialogOnUnselect_8047A80(SOUND_UNSELECT_68, script.r2);
}

/* menu_showDialogOnUnselect_8047A80(r5 = menu) -> r2 r5 r10 (left by callees) */
Next menu_showDialogOnUnselect_8047A80(void) {
    menu_showDialogOnUnselect(G(Rec_menu_showDialogOnUnselect_menu, R5));
    RETURN_TO_CALLER();
}

/* ── battleMenu_showChipInfo ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 scale_value_unless_state1(u32 value, Rec_run_chip_script_silently_menu *object);
/* generated wrapper: menu_scaleValueUnlessModeOne_8047CDC calls its typed function scale_value_unless_state1 directly (C values, no guest registers) */
static inline u32 call_sub_8047CDC(u32 value, Rec_run_chip_script_silently_menu *object) {
    return scale_value_unless_state1(value, object);
}

/* register form: generated wrapper: chatbox_setTextParams_8045EFC has no typed C interface yet */
static inline void call_chatbox_setTextParams_8045EFC(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(chatbox_setTextParams_8045EFC);
}

typedef struct { u32 r2, r5, r7; bool z, n; } call_stub_doNothingReturnZero_8047CA0_result;
/* register form: generated wrapper: stub_doNothingReturnZero_8047CA0 has no typed C interface yet */
static inline call_stub_doNothingReturnZero_8047CA0_result call_stub_doNothingReturnZero_8047CA0(void) {
    GUEST_CALL(stub_doNothingReturnZero_8047CA0);
    return (call_stub_doNothingReturnZero_8047CA0_result){ R2, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r2; bool z, n; } call_isIdInList_result;
/* register form: generated wrapper: isIdInList has no typed C interface yet */
static inline call_isIdInList_result call_isIdInList(u32 r0) {
    R0 = r0;
    GUEST_CALL(isIdInList);
    return (call_isIdInList_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleMenu_showChipInfo;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleMenu_showChipInfo call_PlaySoundEffect_battleMenu_showChipInfo(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleMenu_showChipInfo){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3; } call_chatbox_runScript_result_battleMenu_showChipInfo;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battleMenu_showChipInfo call_chatbox_runScript_battleMenu_showChipInfo(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battleMenu_showChipInfo){ R2, R3 };
}

/* Entries of the chip list at byte_2019A00 */
#define CHIP_ENTRY_SIZE        8
#define oChipEntry_Type        0
#define oChipEntry_Code        1   /* zero selects the alternate description scripts */
#define oChipEntry_Id          2
#define oChipEntry_TextParam1  4
#define oChipEntry_TextParam2  6

/* Fields of the menu state (r5) */
#define oChipMenu_State        0x00
#define oChipMenu_NextState    0x01
#define oChipMenu_AltState     0x06
#define oChipMenu_Step         0x07
#define oChipMenu_ScrollPos    0x14
#define oChipMenu_CursorPos    0x18
#define oChipMenu_ModePtr      0x1C
#define oChipMenu_EntryPtr     0x20
#define oChipMenu_TextArchive  0x24

/* Event flag bases, indexed by chip id */
#define CHIP_FLAGS_A  0x1E20
#define CHIP_FLAGS_B  0x2420

/* Play the selection sound, then open the description script.
 * r2 is what the original has in that register when it requests the sound. */
static void run_chip_script_with_sound(Rec_run_chip_script_silently_menu *menu, u32 script, u32 r2) {
    call_PlaySoundEffect_battleMenu_showChipInfo(SOUND_SELECT_67, r2);
    call_chatbox_runScript_battleMenu_showChipInfo(menu->unk_24, script);
}

static void run_chip_script_silently(Rec_run_chip_script_silently_menu *menu, u32 script) {
    call_chatbox_runScript_battleMenu_showChipInfo(menu->unk_24, script);
}

/* Show the info text for the chip under the cursor in the battle menu. */
static void show_chip_info_battleMenu_showChipInfo(Rec_run_chip_script_silently_menu *menu) {
    u32 index = (u32)menu->unk_14 + (u32)menu->unk_18;
    Rec_byte_2019A00 *entry = &byte_2019A00[index];
    menu->unk_20 = (u32)(uintptr_t)entry;

    u32 chip_id = entry->unk_02;
    if (entry->unk_00 == 3)
        chip_id += 0x90;

    u32 text_value = call_sub_8047CDC(entry->unk_06, menu);
    call_chatbox_setTextParams_8045EFC(chip_id, entry->unk_04_u8,
                                       text_value, text_value);

    if (*menu->unk_1C != 2) {
        call_stub_doNothingReturnZero_8047CA0_result check = call_stub_doNothingReturnZero_8047CA0();
        if (!check.z) {
            call_PlaySoundEffect_battleMenu_showChipInfo(SOUND_CANT_JACK_IN, check.r2);
            return;
        }

        /* the script depends on the entry type */
        u32 type = entry->unk_00;
        u32 script = (type == 2) ? 5 : (type == 1) ? 4 : 0xB;

        menu->unk_00 = 0x18;
        menu->unk_07 = 0;
        run_chip_script_with_sound(menu, script, type);
        return;
    }

    u32 code = entry->unk_01;
    menu->unk_00 = 0x18;
    menu->unk_07 = 0;

    /* check both sets of per-chip event flags */
    u32 flag = CHIP_FLAGS_A + chip_id;
    bool flag_set = !call_TestEventFlag(flag);
    if (!flag_set) {
        flag = CHIP_FLAGS_B + chip_id;
        flag_set = !call_TestEventFlag(flag);
    }

    if (flag_set) {
        if (code != 0) {
            run_chip_script_with_sound(menu, 5, flag);
        } else {
            menu->unk_00 = 0x1C;
            run_chip_script_silently(menu, 0x1C);
        }
        return;
    }

    /* neither flag is set: pick a script, noting whether the chip is in the ID list */
    u32 script = 0x18;
    menu->unk_06 = 0x1B;
    call_isIdInList_result listed = call_isIdInList(chip_id);
    if (!listed.z) {
        script = 0x1A;
        menu->unk_06 = 0x1B;
    }

    menu->unk_00 = 0x24;
    menu->unk_01 = 0x18;

    if (code != 0) {
        run_chip_script_with_sound(menu, script, listed.r2);
        return;
    }

    script = 0x19;
    menu->unk_06 = 0x1C;
    menu->unk_01 = 0x1C;
    if (!call_isIdInList(chip_id).z) {
        script = 0x1A;
        menu->unk_06 = 0x1D;
    }
    run_chip_script_silently(menu, script);
}

/* battleMenu_showChipInfo(r5 = menu state) */
Next battleMenu_showChipInfo(void) {
    show_chip_info_battleMenu_showChipInfo(G(Rec_run_chip_script_silently_menu, R5));
    RETURN_TO_CALLER();
}

/* ── shop_buildFilteredList_8047B88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8047B88(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8047B88(void) {
    return read_cur_pet_navi().navi;
}

#define ITEM_ENTRY_SIZE 8
#define ITEM_TYPE      0
#define ITEM_STOCK     1
#define ITEM_NUM       2
#define ITEM_CATEGORY  4
#define ITEM_FLAG      5
#define ITEM_EXTRA     6

#define oModeData_Mode      0
#define oModeData_ItemBase  8
#define oModeData_ItemCount 0xC

#define BYTE_2019A00  0x2019A00U  /* output shop-item buffer (16 slots × 8 bytes) */
#define BYTE_201AE00  0x201AE00U  /* PET-navi source item list */

u32 stub_returns_zero(void);
/* generated wrapper: shop_alwaysZeroStub_8047CB0 calls its typed function stub_returns_zero directly (C values, no guest registers) */
static inline bool call_shop_item_filter(u8 item_type, u16 item_num) {
    u32 result = stub_returns_zero();
    return (result == 0);
}

u32 stub_check_always_false(void);
/* generated wrapper: shop_alwaysFalseCheck_8047CA8 calls its typed function stub_check_always_false directly (C values, no guest registers) */
static inline bool call_pet_navi_filter(u16 item_num) {
    u32 result = stub_check_always_false();
    return (result == 0);
}

/* Result of building a shop item list. */
struct ShopBuildResult {
    u32 count;  /* number of valid entries written to byte_2019A00 */
};

/* Regular shop path: scan inventory, deduplicate, filter, copy survivors. */
static struct ShopBuildResult build_regular_shop_list(Rec_build_regular_shop_list_mode_data *mode_data, Toolkit *toolkit_ptr) {
    u32 item_count = mode_data->unk_0C;
    u32 src = mode_data->unk_08
            + toolkit_ptr->ShopDataPtr;

    u32 dest = BYTE_2019A00 - ITEM_ENTRY_SIZE;
    u32 last_type = 0, last_num = 0, last_category = 0;

    u32 i = 0;
    do {
        u8  type     = LD8(src + ITEM_TYPE);
        u8  stock    = LD8(src + ITEM_STOCK);
        u16 num      = LD16(src + ITEM_NUM);
        u8  category = LD8(src + ITEM_CATEGORY);

        bool copy = true;

        if (type == 0 || stock == 0) {
            copy = false;
        } else if (type == last_type && num == last_num && category == last_category) {
            copy = false;
        } else if (!call_shop_item_filter(type, num)) {
            copy = false;
        } else {
            u32 pet = call_GetCurPETNavi_sub_8047B88();
            if (pet != 0 && type == 1 && num == 0x70)
                copy = false;
        }

        if (copy) {
            dest += ITEM_ENTRY_SIZE;
            ST8(dest + ITEM_TYPE,     LD8(src + ITEM_TYPE));
            ST8(dest + ITEM_STOCK,    LD8(src + ITEM_STOCK));
            ST16(dest + ITEM_NUM,     LD16(src + ITEM_NUM));
            ST8(dest + ITEM_CATEGORY, LD8(src + ITEM_CATEGORY));
            ST8(dest + ITEM_FLAG,     LD8(src + ITEM_FLAG));
            ST16(dest + ITEM_EXTRA,   LD16(src + ITEM_EXTRA));

            last_type     = LD8(dest + ITEM_TYPE);
            last_num      = LD16(dest + ITEM_NUM);
            last_category = LD8(dest + ITEM_CATEGORY);
        }

        src += ITEM_ENTRY_SIZE;
        i++;
    } while ((s32)i < (s32)item_count);

    /* Count output slots whose stock byte is non-zero */
    u32 count = 0;
    u32 ptr = BYTE_2019A00;
    u32 j = 0;
    do {
        if (LD8(ptr + ITEM_STOCK) != 0)
            count++;
        ptr += ITEM_ENTRY_SIZE;
        j++;
    } while ((s32)j < (s32)item_count);

    return (struct ShopBuildResult){ count };
}

/* PET-navi path: scan byte_201AE00, filter via shop_alwaysFalseCheck_8047CA8, copy survivors,
 * decrement stock for the requested target item. */
static struct ShopBuildResult build_pet_navi_list(Rec_build_pet_navi_list_mode_data *mode_data, u32 target) {
    u32 item_count = mode_data->unk_0C;
    u32 src  = BYTE_201AE00;
    u32 dest = BYTE_2019A00 - ITEM_ENTRY_SIZE;

    u32 i = 0;
    do {
        u16 item_num = LD16(src + ITEM_NUM);

        if (call_pet_navi_filter(item_num)) {
            dest += ITEM_ENTRY_SIZE;
            ST8(dest + ITEM_TYPE,     LD8(src + ITEM_TYPE));
            ST16(dest + ITEM_NUM,     LD16(src + ITEM_NUM));
            ST8(dest + ITEM_CATEGORY, LD8(src + ITEM_CATEGORY));
            ST8(dest + ITEM_FLAG,     LD8(src + ITEM_FLAG));
            ST16(dest + ITEM_EXTRA,   LD16(src + ITEM_EXTRA));

            u8 copied_stock = LD8(src + ITEM_STOCK);
            ST8(dest + ITEM_STOCK, copied_stock);

            if (LD16(dest + ITEM_NUM) == target && copied_stock != 0xFF) {
                copied_stock--;
                ST8(src + ITEM_STOCK,  copied_stock);
                ST8(dest + ITEM_STOCK, copied_stock);
            }
        }

        src += ITEM_ENTRY_SIZE;
        i++;
    } while ((s32)i < (s32)item_count);

    /* Count output slots whose item-number halfword is non-zero */
    u32 count = 0;
    u32 ptr = BYTE_2019A00;
    u32 j = 0;
    do {
        if (LD16(ptr + ITEM_NUM) != 0)
            count++;
        ptr += ITEM_ENTRY_SIZE;
        j++;
    } while ((s32)j < (s32)item_count);

    return (struct ShopBuildResult){ count };
}

/* Master entry: build a filtered shop item list into byte_2019A00. */
u32 build_shop_list(u32 target, u32 state_ptr, Toolkit *toolkit_ptr) {
    call_ZeroFillByWord_sub_8047B88(BYTE_2019A00, 0x80);

    u32 mode_data = LD32(state_ptr + 0x1C);

    if (LD32(mode_data + oModeData_Mode) == 2)
        return build_pet_navi_list(G(Rec_build_pet_navi_list_mode_data, mode_data), target).count;

    return build_regular_shop_list(G(Rec_build_regular_shop_list_mode_data, mode_data), toolkit_ptr).count;
}

/* shop_buildFilteredList_8047B88(r0 = target item num, r5 = state ptr, r10 = toolkit ptr) → r0 = entry count */
Next shop_buildFilteredList_8047B88(void) {
    R0 = build_shop_list(R0, R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── stub_doNothingReturnZero_8047CA0 ── */
/* stub_doNothingReturnZero_8047CA0: 08047CA0-08047CA8 THUMB, bn6f asm03_2.s:3813
 * Empty stub: the original saves r2-r7, sets r0 = 0, tests it, restores the
 * saved registers and returns. Net effect: r0 = 0 and Z set (N clear).
 * Returns 0 (the original leaves r2-r7 and lr as they were). */
static u32 stub_return_zero(void) {
    return 0;
}

/* stub_doNothingReturnZero_8047CA0(lr = return address) -> r0 = 0, flags from TST r0, r0 */
Next stub_doNothingReturnZero_8047CA0(void) {
    R0 = stub_return_zero();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── shop_alwaysFalseCheck_8047CA8 ── */
/* A stubbed-out check: it always reports "no" (zero, so callers see the Z flag set). */
u32 stub_check_always_false(void) {
    return 0;
}

/* shop_alwaysFalseCheck_8047CA8() -> Z set, N clear; every register callers use is left unchanged */
Next shop_alwaysFalseCheck_8047CA8(void) {
    R0 = stub_check_always_false();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── shop_alwaysZeroStub_8047CB0 ── */
/* Stub that always yields 0. The original sets r0 = 0 and returns straight to the caller. */
u32 stub_returns_zero(void) {
    return 0;
}

/* shop_alwaysZeroStub_8047CB0(lr = return address) -> r0 = 0, N/Z set from r0 */
Next shop_alwaysZeroStub_8047CB0(void) {
    R0 = stub_returns_zero();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── menu_clampListScrollAfterCountChange_8047CB6 ── */
/* Keeps a menu list's scroll offsets valid after its item count changed.
 * `list` is the guest address of the list state:
 *   u16 +0x12  item count
 *   u16 +0x14  scroll offset used when the list is short (<= 4 items)
 *   u16 +0x18  page offset used when the list is long (> 4 items)
 */
void clamp_list_scroll_after_count_change(u32 list) {
    s32 count = LD16(list + 0x12);

    if (count > 4) {
        /* Long list: pull the page offset back if it runs past the new end. */
        s32 pageOffset = LD16(list + 0x18);
        if (count < pageOffset + 5)
            ST16(list + 0x18, count - 5);
        return;
    }

    /* Short list: keep the scroll offset within the remaining items. */
    if (count == 0)
        return;
    count -= 1;
    s32 scroll = LD16(list + 0x14);
    if (count <= scroll)
        ST16(list + 0x14, count);
}

/* menu_clampListScrollAfterCountChange_8047CB6(r5 = list state) */
Next menu_clampListScrollAfterCountChange_8047CB6(void) {
    clamp_list_scroll_after_count_change(R5);
    RETURN_TO_CALLER();
}

/* ── menu_scaleValueUnlessModeOne_8047CDC ── */
/* Multiply value by 100 unless the state word behind object+0x1C is 1.
 * Returns value unchanged in that case. */
u32 scale_value_unless_state1(u32 value, Rec_run_chip_script_silently_menu *object) {
    u32 *state_ptr = object->unk_1C;
    u32 state = *state_ptr;
    if (state == 1)
        return value;
    return value * 100;
}

/* menu_scaleValueUnlessModeOne_8047CDC(r1 = value, r5 = object) -> r1; the other outputs are restored by the original's pop */
Next menu_scaleValueUnlessModeOne_8047CDC(void) {
    R1 = scale_value_unless_state1(R1, G(Rec_run_chip_script_silently_menu, R5));
    RETURN_TO_CALLER();
}

/* ── copy_table_80469F0_to_202F800_8047CEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline void call_CopyWords_copy_table_80469F0_to_202F800_8047CEC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
}

/* Size argument passed to CopyWords, as in the original. */
#define COPY_TABLE_SIZE 0x168

/* Copy the 0x168-sized table at 0x080469F0 into the work buffer at 0x0202F800. */
void copy_table_to_work_buffer(void) {
    call_CopyWords_copy_table_80469F0_to_202F800_8047CEC(A_byte_80469F0, A_byte_202F800, COPY_TABLE_SIZE);
}

Next copy_table_80469F0_to_202F800_8047CEC(void) {
    copy_table_to_work_buffer();
    RETURN_TO_CALLER();
}

/* ── dimUnownedChipStrip_8047CFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6; } call_npc_checkKeyItemTrampoline_803D138_result;
/* register form: generated wrapper: npc_checkKeyItemTrampoline_803D138 has no typed C interface yet */
static inline call_npc_checkKeyItemTrampoline_803D138_result call_npc_checkKeyItemTrampoline_803D138(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(npc_checkKeyItemTrampoline_803D138);
    return (call_npc_checkKeyItemTrampoline_803D138_result){ R0, R5, R6 };
}

typedef struct { u32 r0, r5, r6; } call_GetChipCountOfCode_result_dimUnownedChipStrip_8047CFA;
/* register form: generated wrapper: GetChipCountOfCode has no typed C interface yet */
static inline call_GetChipCountOfCode_result_dimUnownedChipStrip_8047CFA call_GetChipCountOfCode_dimUnownedChipStrip_8047CFA(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetChipCountOfCode);
    return (call_GetChipCountOfCode_result_dimUnownedChipStrip_8047CFA){ R0, R5, R6 };
}

enum {
    STRIP_ROW_SIZE    = 0x48,   /* bytes of tilemap per chip strip row */
    STRIP_LINE_OFFSET = 0x24,   /* from the strip's top line to its bottom line */
    STRIP_WIDTH       = 10,     /* tiles per line */
    KEY_ITEM_CHIP_BASE = 0x90
};

/* Replace the palette bits of one line of the strip's tiles, keeping the tile numbers. */
static void recolor_strip_line(u32 line, u32 palette_bits, u32 palette_shift) {
    for (u32 i = 0; i < STRIP_WIDTH; i++) {
        u32 tile = LD16(line + i * 2);
        ST16(line + i * 2, ((tile & 0xFFF) | palette_bits) + palette_shift);
    }
}

/* Dim the chip strip in the given row if the player does not own the chip.
 * With the secret collection set, ownership is a key item check; otherwise it is
 * the number of copies of the chip with this code. */
static void dim_unowned_chip_strip(u32 row, u32 chip, u32 code, u32 palette, bool secret_collection) {
    u32 owned;
    if (secret_collection)
        owned = call_npc_checkKeyItemTrampoline_803D138(chip + KEY_ITEM_CHIP_BASE, code, code).r0;
    else
        owned = call_GetChipCountOfCode_dimUnownedChipStrip_8047CFA(chip, code).r0;
    if (owned != 0)
        return;

    u32 palette_bits = (row & 1) ? 0x4000 : 0x3000;   /* rows alternate palettes */
    u32 palette_shift = palette << 13;
    u32 strip = A_byte_202F800 + row * STRIP_ROW_SIZE;

    recolor_strip_line(strip, palette_bits, palette_shift);
    recolor_strip_line(strip + STRIP_LINE_OFFSET, palette_bits, palette_shift);
}

/* dimUnownedChipStrip_8047CFA(r0 = row, r1 = chip, r2 = code, r4 = palette, r6 = secret collection flag).
 * The original pushes and pops r0-r7, so the registers its callees may touch are put back. */
Next dimUnownedChipStrip_8047CFA(void) {
    const u32 row = R0, chip = R1, code = R2, kept_r3 = R3, kept_r5 = R5, secret = R6;
    dim_unowned_chip_strip(row, chip, code, R4, secret != 0);
    R0 = row, R1 = chip, R2 = code;
    R3 = kept_r3, R5 = kept_r5, R6 = secret;
    RETURN_TO_CALLER();
}

/* ── battle_getCursorCellAddress_8047D84 ── */
/* Address of the battle grid cell under the cursor. Each cell record is 8 bytes,
 * and the record index is cursor column + cursor row. The cursor column and row
 * live as u16s at word_2011C24 / word_2011C28 in the battle state block at byte_2011C10.
 *
 * Note: the original pushes/pops r4-r7, so r4-r6 and r7 are left exactly as
 * they came in; only r0 carries the result (r1 and the flags are scratch). */
static Rec_byte_2019A00 *battle_cell_address(void) {
    u32 cursor_column = word_2011C24;
    u32 cursor_row = word_2011C28;
    u32 cell_index = cursor_column + cursor_row;
    /* guest address of byte_2019A00[cell_index]: the record array starts at A_byte_2019A00 */
    return &byte_2019A00[cell_index];
}

/* battle_getCursorCellAddress_8047D84() -> r0 (r4-r7 preserved; r1, nz/c/v scratch) */
Next battle_getCursorCellAddress_8047D84(void) {
    R0 = (u32)(uintptr_t)battle_cell_address();
    RETURN_TO_CALLER();
}

/* ── shop_checkUniqueItemLocked_8048C24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8048C24(void) {
    return read_cur_pet_navi().navi;
}

/* Walk a shop's item entries and report whether any "unique" item (kind byte == 1)
 * with a non-sentinel price is being offered while no PET-navi is active.
 * Returns 1 in r0 (and leaves r2 = entry pointer, r3 = active-flag) if such an
 * item is found; returns 0 (with r2 past the last entry, r3 = last flag read) otherwise. */

typedef struct { u32 r0; u32 r2; u32 r3; } ShopCheckResult;

#define SHOP_TABLE_STRIDE   0x10
#define SHOP_ENTRY_SIZE     8
#define SHOP_KIND_UNIQUE    1
#define SHOP_PRICE_SENTINEL 0x70

static ShopCheckResult check_shop_entry(u32 shop_index, Toolkit *toolkit) {
    /* Locate the per-shop descriptor in the global table at dword_8046B98. */
    Rec_dword_8046B98 *table_base   = (Rec_dword_8046B98 *)dword_8046B98;
    Rec_dword_8046B98 *descriptor   = G(Rec_dword_8046B98, (u32)(uintptr_t)table_base + shop_index * SHOP_TABLE_STRIDE);
    u32 slot_count   = descriptor->unk_0C;
    u32 data_offset  = descriptor->unk_08;

    /* Shop data lives at a toolkit-relative pointer + an offset from the descriptor. */
    u32 shop_ptr     = toolkit->ShopDataPtr;
    u32 cur          = data_offset + shop_ptr;
    u32 counter      = 0;
    u32 flag;

    /* Do-while: the body always executes at least once (matches the assembly
     * entering loc_8048C3A before the first cmp/blt). */
    for (;;) {
        flag = LD8(cur + 1);

        if (flag != 0) {
            /* Query whether a PET-navi is currently active. */
            u32 navi = call_GetCurPETNavi_sub_8048C24();

            if (navi == 0) {
                /* No navi: this is an invalid offering -> return 1. */
                ShopCheckResult res = { 1, cur, flag };
                return res;
            }

            if (LD8(cur) != SHOP_KIND_UNIQUE) {
                /* Not a "unique" item -> return 1 (unexpected kind). */
                ShopCheckResult res = { 1, cur, flag };
                return res;
            }

            if (LD16(cur + 2) == SHOP_PRICE_SENTINEL) {
                /* Price is the special sentinel -> skip this slot, advance. */
            } else {
                /* Real price on a unique item with navi active -> return 1. */
                ShopCheckResult res = { 1, cur, flag };
                return res;
            }
        }

        cur     += SHOP_ENTRY_SIZE;
        counter += 1;

        if ((s32)counter >= (s32)slot_count)
            break;
    }

    /* All slots examined without finding a problem. */
    ShopCheckResult res = { 0, cur, flag };
    return res;
}

Next shop_checkUniqueItemLocked_8048C24(void) {
    ShopCheckResult res = check_shop_entry(R0, G(Toolkit, R10));
    R0 = res.r0;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── shop_resetStockTable_8048C68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_shop_resetStockTable_8048C68(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_shop_resetStockTable_8048C68(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Stock table layout: 8-byte entries. Byte 1 of an entry is non-zero when the
 * entry should be filled from the ROM stock template at byte_8047DA0. */
#define SHOP_STOCK_ENTRY_SIZE 8
#define SHOP_STOCK_TABLE_SIZE 0xE80

/* Clear the shop's stock table, then copy each entry whose flag byte is set
 * from the ROM template. */
static void shop_reset_stock_table(Toolkit *toolkit) {
    u32 stock = toolkit->ShopDataPtr;
    call_ZeroFillByWord_shop_resetStockTable_8048C68(stock, SHOP_STOCK_TABLE_SIZE);

    /* Reload the table pointer after the clear, as the original does. */
    const Rec_byte_8047DA0 *src = byte_8047DA0;
    u32 dest = toolkit->ShopDataPtr;

    for (s32 remaining = SHOP_STOCK_TABLE_SIZE;
         remaining >= SHOP_STOCK_ENTRY_SIZE;
         remaining -= SHOP_STOCK_ENTRY_SIZE) {
        if (src->unk_01 != 0)
            call_CopyBytes_shop_resetStockTable_8048C68((u8 *)src, G(u8, dest), SHOP_STOCK_ENTRY_SIZE);
        src += 1;
        dest += SHOP_STOCK_ENTRY_SIZE;
    }
}

/* shop_resetStockTable_8048C68(r10 = toolkit) -> - */
Next shop_resetStockTable_8048C68(void) {
    shop_reset_stock_table(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── shop_copyItemTableToShopData_8048C98 ── */
/* Copy one 8-byte shop item entry from the item table to the shop data slot.
 * Only entries whose flag byte (src+1) is nonzero are copied. */
static void copy_shop_item_entry(Rec_copy_shop_item_entry_src *src, Rec_copy_shop_item_entry_dst *dst) {
    if (src->unk_01 == 0)
        return;
    dst->unk_00 = src->unk_00;
    dst->unk_02 = src->unk_02;
    dst->unk_04 = src->unk_04;
    dst->unk_06 = src->unk_06;
}

/* Walk all 0xE80 bytes of the item table in 8-byte entries (462 slots) and
 * copy each in-use entry into the toolkit's shop data buffer. */
void shop_copyItemTableToShopData(Toolkit *toolkit) {
    u32 src = A_byte_8047DA0;
    u32 dst = toolkit->ShopDataPtr;

    for (s32 remaining = 0xE80; remaining >= 8; remaining -= 8) {
        copy_shop_item_entry(G(Rec_copy_shop_item_entry_src, src), G(Rec_copy_shop_item_entry_dst, dst));
        src += 8;
        dst += 8;
    }
}

/* shop_copyItemTableToShopData_8048C98: inputs r10 (toolkit), lr; no outputs */
Next shop_copyItemTableToShopData_8048C98(void) {
    shop_copyItemTableToShopData(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── shop_addItemStockEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
typedef struct { u32 value; u32 result; } call_CopyBytes_result;
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline call_CopyBytes_result call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    u8 result = copy_bytes_backward(src, dst, count);
    return (call_CopyBytes_result){ 0, result };
}

/* Add 8-byte item entries from a source array into the shop stock list
 * for a given table index.  If an entry matches an existing stock item,
 * its quantity is added (clamped to 255); otherwise it is copied into the
 * first empty slot. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpA, cmpB; /* final CMP r0 vs r5 values for flags */
} StockAddResult;

#define STOCK_TABLE_ENTRY_SIZE  0x10
#define STOCK_TABLE_COUNT_OFF   0xC
#define STOCK_TABLE_OFFSET_OFF  0x8
#define STOCK_ENTRY_SIZE        8
#define STOCK_ID_OFF            0
#define STOCK_QTY_OFF           1
#define STOCK_SUB2_OFF          2
#define STOCK_FLAG_OFF          4
#define STOCK_QTY_MAX           255

static StockAddResult addItemStockEntries(u32 tableIndex, u8 *sourceList,
                                          Toolkit *toolkit, u32 initR2) {
    StockAddResult res;
    u32 r0, r1, r2, r3;
    u32 slotCount; u8 *stockBase; u32 source, slot;

    /* Locate the stock table entry for this index. */
    const Rec_dword_8046B98 *tableEntry = &dword_8046B98[tableIndex];
    r1 = STOCK_TABLE_ENTRY_SIZE;          /* original: mov r1, #0x10; mul r0, r1 */
    r0 = tableIndex * STOCK_TABLE_ENTRY_SIZE;
    slotCount = tableEntry->unk_0C;
    stockBase = G(u8, tableEntry->unk_08
              + toolkit->ShopDataPtr);

    source = (u32)(uintptr_t)sourceList;
    r1 = STOCK_TABLE_ENTRY_SIZE;
    r2 = initR2;
    r0 = 0;

    /* Outer do-while: process at most slotCount source entries. */
    for (;;) {
        r3 = LD8(source + STOCK_ID_OFF);
        if (r3 == 0)
            goto nextSource;              /* empty source entry – skip */

        /* ---- Inner loop 1: search for an existing matching item ---- */
        r1 = 0;
        slot = (u32)(uintptr_t)stockBase;
        for (;;) {
            u32 existId = LD8(slot + STOCK_ID_OFF);
            if (existId == 0)
                goto nextSlot1;           /* empty stock slot – skip */

            /* Compare item ID (byte 0) */
            r3 = LD8(source + STOCK_ID_OFF);
            if (r3 != existId)
                goto nextSlot1;

            /* Compare sub-identifiers (bytes 2-3) */
            r3 = LD16(source + STOCK_SUB2_OFF);
            if (r3 != LD16(slot + STOCK_SUB2_OFF))
                goto nextSlot1;

            /* Compare type/flag (byte 4) */
            r3 = LD8(source + STOCK_FLAG_OFF);
            if (r3 != LD8(slot + STOCK_FLAG_OFF))
                goto nextSlot1;

            /* Match found – add quantities with overflow clamp */
            r3 = LD8(source + STOCK_QTY_OFF);
            u32 newQty = LD8(slot + STOCK_QTY_OFF) + r3;
            if (newQty > STOCK_QTY_MAX)
                newQty = STOCK_QTY_MAX;
            ST8(slot + STOCK_QTY_OFF, newQty);
            goto nextSource;

        nextSlot1:
            slot += STOCK_ENTRY_SIZE;
            r1++;
            if (r1 < slotCount)
                continue;
            break;
        }

        /* ---- Inner loop 2: find an empty slot and copy the entry ---- */
        r1 = 0;
        slot = (u32)(uintptr_t)stockBase;
        for (;;) {
            u32 existId = LD8(slot + STOCK_ID_OFF);
            if (existId == 0) {
                /* CopyBytes(source, slot, 8); only r2/r3 survive the call */
                call_CopyBytes_result cb = call_CopyBytes(
                    G(u8, source), G(u8, slot), STOCK_ENTRY_SIZE);
                r2 = cb.value;
                r3 = cb.result;
                goto nextSource;
            }
            slot += STOCK_ENTRY_SIZE;
            r1++;
            if (r1 < slotCount)
                continue;
            break;                      /* stock full – drop the entry */
        }

    nextSource:
        source += STOCK_ENTRY_SIZE;
        r0++;
        if (r0 < slotCount)
            continue;
        break;
    }

    res.r0 = r0;
    res.r1 = r1;
    res.r2 = r2;
    res.r3 = r3;
    res.cmpA = r0;                      /* flags from CMP r0, r5 */
    res.cmpB = slotCount;
    return res;
}

/* shop_addItemStockEntry(tableIndex = r0, sourceList = r1)
 * Uses toolkit from r10; preserves r4-r7, r8, r9, r12 via callee-saved.
 * Outputs r0-r3 and N/Z/C/V flags. */
Next shop_addItemStockEntry(void) {
    StockAddResult out = addItemStockEntries(R0, G(u8, R1), G(Toolkit, R10), R2);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_CMP(out.cmpA, out.cmpB);
    RETURN_TO_CALLER();
}

/* ── shop_incrementPurchaseCount ── */
/* Shop table in ROM: one 16-byte record per shop. */
#define SHOP_RECORD_SIZE        0x10
#define oShopRecord_ItemsOffset 0x8   /* start of the shop's item list within shop data */
#define oShopRecord_ItemCount   0xC

/* Item list entries in shop data. */
#define SHOP_ITEM_SIZE          8
#define oShopItem_Type          0x0   /* 0 = empty slot */
#define oShopItem_PurchaseCount 0x1
#define oShopItem_Id            0x2

/* Count one more purchase of an item in a shop (saturating at 255).
 * Only the first non-empty entry with a matching id is updated. */
void increment_purchase_count(u32 shopIndex, u32 itemId) {
    const Rec_dword_8046B98 *shop = &dword_8046B98[shopIndex];
    s32 itemCount = shop->unk_0C;
    u32 shopData = eToolkit.ShopDataPtr;
    u32 item = shop->unk_08 + shopData;
    s32 i = 0;

    /* The first entry is checked even if the count is not positive. */
    do {
        if (LD8(item + oShopItem_Type) != 0 && itemId == LD16(item + oShopItem_Id)) {
            u32 count = LD8(item + oShopItem_PurchaseCount) + 1;
            if (count > 0xFF)
                count = 0xFF;
            ST8(item + oShopItem_PurchaseCount, count);
            return;
        }
        item += SHOP_ITEM_SIZE;
        i++;
    } while (i < itemCount);
}

/* shop_incrementPurchaseCount(r0 = shop index, r1 = item id);
 * r4-r7 are left as the caller had them. */
Next shop_incrementPurchaseCount(void) {
    increment_purchase_count(R0, R1);
    RETURN_TO_CALLER();
}

/* ── shop_getEntryDataPtr ── */
/* Each shop entry is a 16-byte record in the table at dword_8046B98.
 * Its word at +8 is an offset, which is added to the toolkit's shop data pointer.
 * Returns the resulting address of the entry's data. */
static u32 shop_entry_data_ptr(u32 index) {
    const Rec_dword_8046B98 *entry = &dword_8046B98[index];
    u32 entry_offset = entry->unk_08;
    u32 shop_data = eToolkit.ShopDataPtr;
    return entry_offset + shop_data;
}

/* shop_getEntryDataPtr(r0 = entry index) -> r0 */
Next shop_getEntryDataPtr(void) {
    R0 = shop_entry_data_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── shop_consumeMatchingEntry_8048DAE ── */
/* Shop table record (16 bytes, indexed by record_index):
 *   +8  u32 offset of this record's entries from the toolkit's shop data
 *   +C  u32 number of entries
 * Entry (8 bytes):
 *   +0 u8  tag (0 = empty)
 *   +1 u8  remaining uses (0 = used up, 0xFF = unlimited)
 *   +2 u16 key
 *   +4 u8  sub-key
 */

/* Returns true if the entry matches the wanted tag, key and sub-key and has
 * uses left. A limited entry loses one use. */
static bool entry_matches_and_consume(Rec_entry_matches_and_consume_entry *entry, u32 want_tag, u32 want_key, u32 want_sub) {
    u32 tag = entry->unk_00;
    if (tag == 0 || tag != want_tag)
        return false;
    if (entry->unk_02 != want_key)
        return false;
    if (entry->unk_04 != want_sub)
        return false;
    u32 uses = entry->unk_01;
    if (uses == 0)
        return false;
    if (uses != 0xFF)
        entry->unk_01 = uses - 1;
    return true;
}

/* Scans the entries of one record and consumes the first match. Returns 1 if
 * a match was found, else 0. The original checks the first entry before it
 * tests the count, so one entry is always examined. */
u32 find_matching_entry(u32 record_index, u32 want_tag, u32 want_key, u32 want_sub, Toolkit *toolkit) {
    const Rec_dword_8046B98 *record = &dword_8046B98[record_index];
    s32 entry_count = record->unk_0C;
    u32 entry = toolkit->ShopDataPtr + record->unk_08;
    s32 i = 0;
    do {
        if (entry_matches_and_consume(G(Rec_entry_matches_and_consume_entry, entry), want_tag, want_key, want_sub))
            return 1;
        entry += 8;
        i++;
    } while (i < entry_count);
    return 0;
}

/* shop_consumeMatchingEntry_8048DAE(r0 = record index, r1 = tag, r2 = key, r3 = sub-key, r10 = toolkit) -> r0 */
Next shop_consumeMatchingEntry_8048DAE(void) {
    /* r5 is restored by the original's pop, so it is left untouched. */
    R0 = find_matching_entry(R0, R1, R2, R3, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── packShopChipLists_8048DF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_packShopChipLists_8048DF8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_packShopChipLists_8048DF8(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_pack_shop_chip_lists_chip_info *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_pack_shop_chip_lists_chip_info, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/*
 * packShopChipLists_8048DF8 – Pack a type-2 (event-gated) shop's chip list
 * into two destination buffers, then compact each buffer to remove gaps.
 *
 * r0 = shop index, r1 = normal-list dest, r2 = special-list dest,
 * r10 = toolkit pointer (gives ShopDataPtr).
 */

#define SHOP_TABLE_BASE          A_dword_8046B98
#define SHOP_ENTRY_SIZE_packShopChipLists_8048DF8          0x10
#define CHIP_SLOT_SIZE           8
#define CHIP_ID_OFFSET           2
#define CHIP_DATA_SLOT_FIELD     0x1C

/* Event-flag bases: added to the chip id to form the flag number. */
#define FLAG_BASE_SPECIAL        0x1E20
#define FLAG_BASE_ALT1           0x2020
#define FLAG_BASE_ALT2           0x2220

/* Slot-index offset applied when the special flag is set. */
#define SLOT_OFFSET_SPECIAL      0x140

/*
 * Compact one chip list in place: for each empty slot (byte 0 == 0) find the
 * next occupied slot ahead and slide it down, clearing the source.  The
 * original reads the source byte *before* checking the end bound (do-while),
 * and exits all compaction when no occupied slot remains ahead.
 */
static void compact_chip_list(Rec_byte_2019A00 *list, u32 list_end) {
    u32 dst = (u32)(uintptr_t)list;
    for (;;) {
        /* Occupied slot – advance to next. */
        if (LD8(dst) != 0) {
            dst += CHIP_SLOT_SIZE;
            if ((s32)dst >= (s32)list_end)
                return;
            continue;
        }

        /* Empty slot – search forward (read before bounds check). */
        u32 src = dst + CHIP_SLOT_SIZE;
        for (;;) {
            if (LD8(src) != 0) {
                /* Slide occupied slot into dst. */
                ST8(dst, LD8(src));
                ST8(dst + 1, LD8(src + 1));
                ST16(dst + 2, LD16(src + 2));
                ST8(dst + 4, LD8(src + 4));
                ST8(dst + 5, LD8(src + 5));
                ST16(dst + 6, LD16(src + 6));
                /* Clear the source slot. */
                ST8(src, 0);
                ST8(src + 1, 0);
                ST16(src + 2, 0);
                ST8(src + 4, 0);
                ST8(src + 5, 0);
                ST16(src + 6, 0);
                dst += CHIP_SLOT_SIZE;
                if ((s32)dst >= (s32)list_end)
                    return;
                break;  /* back to outer loop */
            }
            src += CHIP_SLOT_SIZE;
            if ((s32)src >= (s32)list_end)
                return;  /* no more data ahead – stop */
        }
    }
}

void pack_shop_chip_lists(u32 shop_index, Rec_byte_2019A00 *dest1, u32 dest2, Toolkit *toolkit) {
    u32 entry_ptr = SHOP_TABLE_BASE + shop_index * SHOP_ENTRY_SIZE_packShopChipLists_8048DF8;

    u32 shop_type      = LD32(entry_ptr);
    u32 chip_count     = LD32(entry_ptr + 0xC);
    u32 chip_data_off  = LD32(entry_ptr + 8);
    u32 shop_data_base = toolkit->ShopDataPtr;

    /* Only type-2 (event-gated) shops are packed. */
    if (shop_type != 2)
        return;

    u32 chip_data = chip_data_off + shop_data_base;

    /* Each destination buffer is chip_count * 16 bytes (two slots of 8). */
    u32 total_bytes = chip_count * CHIP_SLOT_SIZE * 2;

    u32 dest1_end = (u32)(uintptr_t)dest1 + total_bytes;
    call_ZeroFillByWord_packShopChipLists_8048DF8((u32)(uintptr_t)dest1, total_bytes);

    u32 dest2_end = dest2 + total_bytes;
    call_ZeroFillByWord_packShopChipLists_8048DF8(dest2, total_bytes);

    /* Walk chip entries until an empty (byte-0 == 0) slot is found. */
    for (u32 p = chip_data; LD8(p) != 0; p += CHIP_SLOT_SIZE) {
        u16 chip_id = LD16(p + CHIP_ID_OFFSET);

        /* Decide destination and slot-index offset via three event flags. */
        Rec_byte_2019A00 *dest = G(Rec_byte_2019A00, dest2);
        u32 slot_offset = SLOT_OFFSET_SPECIAL;

        if (call_TestEventFlag_packShopChipLists_8048DF8(chip_id + FLAG_BASE_SPECIAL)) {
            /* Special flag NOT set. */
            slot_offset = 0;
            if (call_TestEventFlag_packShopChipLists_8048DF8(chip_id + FLAG_BASE_ALT1)) {
                /* Alt1 flag NOT set. */
                if (call_TestEventFlag_packShopChipLists_8048DF8(chip_id + FLAG_BASE_ALT2)) {
                    /* Alt2 flag NOT set → normal list. */
                    dest = dest1;
                }
                /* Alt2 set → dest2, offset 0 */
            }
            /* Alt1 set → dest2, offset 0 */
        }
        /* Special set → dest2, offset 0x140 */

        /* Resolve slot index from static chip data. */
        Rec_pack_shop_chip_lists_chip_info *chip_info = call_getChip8021DA8(chip_id);
        u32 slot_idx = (u32)chip_info->unk_1C + slot_offset;
        u32 target = (u32)(uintptr_t)dest + slot_idx * CHIP_SLOT_SIZE;

        /* Write 8-byte chip record. */
        ST8(target, LD8(p));
        ST8(target + 1, LD8(p + 1));
        ST16(target + 2, LD16(p + 2));
        ST8(target + 4, LD8(p + 4));
        /* Offset 5: 1 for normal/event-list chips, 0 for the special flag. */
        ST8(target + 5, (slot_offset != 0) ? 0 : 1);
        ST16(target + 6, LD16(p + 6));
    }

    /* Compact both destination lists (always runs, even with 0 entries). */
    compact_chip_list(dest1, dest1_end);
    compact_chip_list(G(Rec_byte_2019A00, dest2), dest2_end);
}

/* packShopChipLists_8048DF8(r0 = shop_index, r1 = dest1, r2 = dest2, r10 = toolkit) */
Next packShopChipLists_8048DF8(void) {
    pack_shop_chip_lists(R0, G(Rec_byte_2019A00, R1), R2, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── isIdInList ── */
/* isIdInList: returns 1 if id appears in the zero-terminated halfword list at
 * A_word_8048BE0, else 0. */
static u32 find_id_in_list(u32 id) {
    const u16 *cursor = word_8048BE0;
    for (;;) {
        u16 entry = *cursor;
        if (entry == 0)          /* 0 terminates the list */
            return 0;
        if (id == entry)
            return 1;
        cursor += 1;
    }
}

/* isIdInList(r0 = id) -> flags only. r0 and r2 are restored to their input values
 * by the original's pop, so only the Z flag is set: Z when the result is 0. */
Next isIdInList(void) {
    u32 found = find_id_in_list(R0);
    SET_FLAGS_NZ(found);
    RETURN_TO_CALLER();
}

/* ── shop_addStockEntry_kind4_8048F88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, stock_cursor, stock_end, items_left, aux_8, aux_9, aux_12; bool z, n, c, v; } call_shop_addItemStockEntry_result;
/* register form: generated wrapper: shop_addItemStockEntry has no typed C interface yet */
static inline call_shop_addItemStockEntry_result call_shop_addItemStockEntry(u32 entry_kind, u8 *item_table) {
    R0 = entry_kind;
    R1 = (u32)(uintptr_t)item_table;
    GUEST_CALL(shop_addItemStockEntry);
    return (call_shop_addItemStockEntry_result){ R0, R1, R2, R3, R8, R9, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Stock entry kind for an item described by an item table. */
enum { STOCK_ENTRY_KIND_ITEM_TABLE = 4 };

/* shop_addStockEntry_kind4_8048F88 — shop stock setup: register one stock entry for the item
 * described by the table at byte_8048BE4 (entry kind 4), then return.
 *
 * Everything the caller observes (the result values, the stock cursor and end values,
 * the auxiliary values and the condition flags) is exactly what shop_addItemStockEntry
 * leaves behind, and the wrapper's guest execution already put those values in place,
 * so nothing is written back here. The link value also keeps whatever
 * shop_addItemStockEntry's own branch-with-link left in it, so it must NOT be
 * overwritten with this function's own return address. The saved registers are pushed
 * and popped untouched by the original and are preserved the same way. */
void add_stock_entry_kind4(void) {
    call_shop_addItemStockEntry(STOCK_ENTRY_KIND_ITEM_TABLE, byte_8048BE4);
}

Next shop_addStockEntry_kind4_8048F88(void) {
    add_stock_entry_kind4();
    RETURN_TO_CALLER();
}

/* ── initSaveStateBlock_8048F9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* initSaveStateBlock_8048F9C: 08048F9C-08048FC4 THUMB, bn6f asm03_2.s:4863
 *
 * Clears the 0x1B0-byte save-state block at eS200A290, sets the main
 * jumptable index to 0x30, and fills three 16-bit fields of the block.
 * Returns 0xA and the jumptable index pointer (the original leaves r1 holding it).
 * The original's flags come from its final MOVS #0xA, and c/v are left as ZeroFillByWord set them.
 */

typedef struct {
    u32 r0;
    u32 r1;
} InitSaveStateResult;

static InitSaveStateResult init_save_state_block(u32 entry_value, Toolkit *toolkit) {
    /* Zero the whole save-state block. */
    call_ZeroFillByWord(A_eS200A290, ZERO_FILL_SAVE_STATE_BLOCK);

    /* Point the main state machine at the start-of-save state (0x30). */
    u8 *index_ptr = G(u8, toolkit->MainJumptableIndexPtr);
    ST8((u32)(uintptr_t)index_ptr, 0x30);

    /* Fill the three save-state header fields. */
    word_200A2B2 = entry_value;
    word_200A2B4 = 8;
    word_200A2B6 = 0xA;

    InitSaveStateResult result = { 0xA, (u32)(uintptr_t)index_ptr };
    return result;
}

/* initSaveStateBlock_8048F9C(r0 = entry value, r10 = toolkit) -> r0, r1 */
Next initSaveStateBlock_8048F9C(void) {
    InitSaveStateResult result = init_save_state_block(R0, G(Toolkit, R10));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_getCommStatusBytes ── */
/* Second byte of the RFU comm status block at eS200A290 (the first byte, which
 * the original loads into r0, is clobbered and unused by callers, so it is not read). */
static u8 comm_status_byte1(void) {
    return LD8(A_eS200A290 + 1);
}

/* rfu_getCommStatusBytes(void) -> r1 = comm status byte 1; r0 is clobbered. */
Next rfu_getCommStatusBytes(void) {
    R1 = comm_status_byte1();
    RETURN_TO_CALLER();
}

/* ── cb_8048FD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n; } call_IsCurSubsystemInUse_result;
/* register form: generated wrapper: IsCurSubsystemInUse has no typed C interface yet */
static inline call_IsCurSubsystemInUse_result call_IsCurSubsystemInUse(void) {
    GUEST_CALL(IsCurSubsystemInUse);
    return (call_IsCurSubsystemInUse_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battleObject_setupCustomChipCursorState_803C59C_result;
/* register form: generated wrapper: battleObject_setupCustomChipCursorState_803C59C has no typed C interface yet */
static inline call_battleObject_setupCustomChipCursorState_803C59C_result call_battleObject_setupCustomChipCursorState_803C59C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_setupCustomChipCursorState_803C59C);
    return (call_battleObject_setupCustomChipCursorState_803C59C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* cb_8048FD4: calls the state handler selected by eS200A290, then, if no subsystem is in use,
 * sets up the custom chip cursor (0xDA, 2). r4-r7 are restored to their entry values, as the
 * original's push/pop does. */

typedef struct { u32 r4, r5, r6, r7; } CursorSavedRegs;

/* Calls the state handler at `handler` with r1 = state and r5 = &eS200A290, as the original does.
 * register form: the handler is entered through `bx rN` with r0 = handler address, r1 = state, and
 * r5 = the state variable's address, which the handler's calling convention requires. */
static void call_state_handler(u32 handler, u32 state) {
    R0 = handler;
    R1 = state;
    R5 = A_eS200A290;
    GUEST_CALL_ADDR(handler);
}

/* Entry values of r4-r7 are passed in and returned unchanged. */
static CursorSavedRegs update_cursor_state(u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    CursorSavedRegs saved = { entry_r4, entry_r5, entry_r6, entry_r7 };

    /* The original indexes the table with the raw byte (ldr r0, [r0, r1]), not scaled by 4. */
    u32 state = eS200A290;
    u32 handler = off_8048FF8[state / sizeof(*off_8048FF8)];
    call_state_handler(handler, state);

    /* bne: Z clear means a subsystem is in use, so skip the cursor setup. */
    if (call_IsCurSubsystemInUse().z)
        call_battleObject_setupCustomChipCursorState_803C59C(0xDA, 2);

    return saved;
}

/* Thin adapter: the callee leaves r0-r3 and the flags as the original does. */
Next cb_8048FD4(void) {
    CursorSavedRegs regs = update_cursor_state(R4, R5, R6, R7);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── scene_teardownAndSetNextState_804900C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; bool z, n; } call_chatbox_8040818_result_sub_804900C;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_sub_804900C call_chatbox_8040818_sub_804900C(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_sub_804900C){ R2, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_804900C(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(u32 unused_toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_sub_804900C(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_sub_804900C(void) {
    clear_render_mosaic_size(&eToolkit);
}

typedef struct { u32 r3; } call_toolkit_applyOverlayPalette_80015FC_result_sub_804900C;
/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline call_toolkit_applyOverlayPalette_80015FC_result_sub_804900C call_toolkit_applyOverlayPalette_80015FC_sub_804900C(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
    return (call_toolkit_applyOverlayPalette_80015FC_result_sub_804900C){ R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_resetAllGraphicsState_8005F40_result;
/* register form: generated wrapper: resetAllGraphicsState_8005F40 has no typed C interface yet */
static inline call_resetAllGraphicsState_8005F40_result call_resetAllGraphicsState_8005F40(void) {
    GUEST_CALL(resetAllGraphicsState_8005F40);
    return (call_resetAllGraphicsState_8005F40_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_803BEC0_result_sub_804900C;
void build_text_records(void);
/* register form: generated wrapper: chatbox_buildTextRecordTable_803BEC0 runs its typed function build_text_records directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_803BEC0_result_sub_804900C call_sub_803BEC0_sub_804900C(void) {
    build_text_records();
    return (call_sub_803BEC0_result_sub_804900C){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sub_8049CBC_result_sub_804900C;
void fill_block_status(u32 block);
/* register form: generated wrapper: sub_8049CBC runs its typed function fill_block_status directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8049CBC_result_sub_804900C call_sub_8049CBC_sub_804900C(u32 r5) {
    R5 = r5;
    fill_block_status(R5);
    return (call_sub_8049CBC_result_sub_804900C){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_sub_8049D42_result_sub_804900C;
u32 load_status_byte(void);
/* register form: generated wrapper: chatbox_readStateFlagByte_8049D42 runs its typed function load_status_byte directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8049D42_result_sub_804900C call_sub_8049D42_sub_804900C(void) {
    R0 = load_status_byte();
    SET_FLAGS_NZ(R0);
    return (call_sub_8049D42_result_sub_804900C){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* scene_teardownAndSetNextState_804900C: 0804900C-08049058 THUMB, bn6f asm03_2.s:4938
 * Redraws the chatbox and render setup, then writes the box's two state bytes.
 * r3, c and v are left by the last callee (sub_8049CBC), so the adapter
 * writes no results itself. */
static void refresh_chatbox(void) {
    /* r5 is the chatbox object. Each callee that returns r5 may change it,
     * so every later use takes the value from the most recent call. */
    u32 box = call_chatbox_8040818_sub_804900C().r5;

    call_SetRenderInfoLCDControl_sub_804900C(0x40);   /* literal-pool constant at off_8049054 */
    call_renderInfo_8001788_sub_804900C();
    call_renderInfo_80017A0_sub_804900C();
    call_toolkit_applyOverlayPalette_80015FC_sub_804900C(0x11);

    box = call_resetAllGraphicsState_8005F40().r5;
    box = call_sub_803BEC0_sub_804900C().r5;
    box = call_sub_8049CBC_sub_804900C(box).r5;

    /* State 8 if chatbox_readStateFlagByte_8049D42 left Z clear and the u16 at box+0x22 is zero,
     * otherwise state 0xC. */
    u8 state = 0xC;
    if (!call_sub_8049D42_sub_804900C().z && LD16(box + 0x22) == 0)
        state = 8;
    ST8(box, state);
    ST8(box + 1, 0);
}

/* Entry point: the typed function's results are left in r3, c and v by the callees. */
Next scene_teardownAndSetNextState_804900C(void) {
    refresh_chatbox();
    RETURN_TO_CALLER();
}

/* ── battle_resetVideoAndScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_resetVideoAndScene;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_resetVideoAndScene call_IsScreenFadeActive_battle_resetVideoAndScene(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_resetVideoAndScene){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_battle_resetVideoAndScene(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_battle_resetVideoAndScene(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_battle_resetVideoAndScene(void) {
    copy_init_data_blocks();
}

typedef struct { u32 r2, r5; bool z, n; } call_chatbox_8040818_result_battle_resetVideoAndScene;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_battle_resetVideoAndScene call_chatbox_8040818_battle_resetVideoAndScene(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_battle_resetVideoAndScene){ R2, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_battle_resetVideoAndScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_resetAndInitScene_result_battle_resetVideoAndScene;
/* register form: generated wrapper: battle_resetAndInitScene has no typed C interface yet */
static inline call_battle_resetAndInitScene_result_battle_resetVideoAndScene call_battle_resetAndInitScene_battle_resetVideoAndScene(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_resetAndInitScene);
    return (call_battle_resetAndInitScene_result_battle_resetVideoAndScene){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_resetVideoAndScene (08049058): reset the video hardware, clear the
 * tile and sprite graphics, reset the chatbox, set the LCD control to 0x40,
 * then reinitialize the battle scene. Does nothing if IsScreenFadeActive
 * reports Z set. The flags and result registers the original leaves behind
 * come from the last callee that ran, and the generated wrappers already
 * leave those in place. */
static void reset_video_and_scene(u32 r4, u32 r5, u32 r6, u32 r7,
                                  u32 r9, u32 r11, u32 r12) {
    /* Skip the whole reset if the screen fade check says Z is set. */
    if (call_IsScreenFadeActive_battle_resetVideoAndScene().z)
        return;

    call_zeroFillVRAM_battle_resetVideoAndScene();
    call_ZeroFillGFX30025c0_battle_resetVideoAndScene();
    call_copyMemory_8001850_battle_resetVideoAndScene();
    call_chatbox_8040818_battle_resetVideoAndScene();
    call_SetRenderInfoLCDControl_battle_resetVideoAndScene(0x40);
    call_battle_resetAndInitScene_battle_resetVideoAndScene(r4, r5, r6, r7, r9, r11, r12);
}

/* battle_resetVideoAndScene: the callers' registers pass straight through to
 * the scene reset. The original pops r4-r7 from its stack on return, so the
 * entry values are saved here and written back after the call. */
Next battle_resetVideoAndScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_video_and_scene(R4, R5, R6, R7, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8049080 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_803CB78_result_sub_8049080;
/* register form: generated wrapper: sub_803CB78 has no typed C interface yet */
static inline call_sub_803CB78_result_sub_8049080 call_sub_803CB78_sub_8049080(void) {
    GUEST_CALL(sub_803CB78);
    return (call_sub_803CB78_result_sub_8049080){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the scene handler at `handler_addr` through its code address, with the
 * original register setup: r0 = handler address, r1 = the byte offset used to
 * find it. Result is R0 as the handler left it. */
/* register form: calls a guest code address (mov lr, pc; bx rN) */
static u32 run_scene_handler(u32 handler_addr, u32 table_offset) {
    R0 = handler_addr;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler_addr);
    return R0;
}

/* Runs the scene handler selected by the byte at state+1, then refreshes the
 * scene via sub_803CB78. The table offset is a raw byte, not scaled by 4,
 * exactly as the original indexes it. The results of sub_803CB78 are left in
 * r0-r3 and the flags by its call, so nothing is returned here. */
static void run_selected_scene_handler(Rec_run_selected_scene_handler_state *state) {
    u32 table_offset = state->unk_01;
    u32 handler_addr = off_8049098[table_offset / sizeof(*off_8049098)];
    run_scene_handler(handler_addr, table_offset);
    call_sub_803CB78_sub_8049080();
}

/* sub_8049080(r5 = state) -> r0-r3, flags from sub_803CB78; LR restored on return */
Next sub_8049080(void) {
    u32 return_lr = LR;
    run_selected_scene_handler(G(Rec_run_selected_scene_handler_state, R5));
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── initPostBattleScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_initPostBattleScene(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(u32 unused_toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_initPostBattleScene(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_initPostBattleScene(void) {
    clear_render_mosaic_size(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r3; } call_toolkit_applyOverlayPalette_80015FC_result_initPostBattleScene;
/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline call_toolkit_applyOverlayPalette_80015FC_result_initPostBattleScene call_toolkit_applyOverlayPalette_80015FC_initPostBattleScene(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
    return (call_toolkit_applyOverlayPalette_80015FC_result_initPostBattleScene){ R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result_initPostBattleScene;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_initPostBattleScene call_battle_resetEStructRecords_8046664_initPostBattleScene(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_initPostBattleScene){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { Rec_copy_init_data_obj *r5; } call_copyData_8049AAC_result;
/* register form: generated wrapper: copyData_8049AAC has no typed C interface yet */
static inline call_copyData_8049AAC_result call_copyData_8049AAC(Rec_copy_init_data_obj *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(copyData_8049AAC);
    return (call_copyData_8049AAC_result){ G(Rec_copy_init_data_obj, R5) };
}

typedef struct { Rec_copy_init_data_obj *r5; } call_chatbox_8040818_result_initPostBattleScene;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_initPostBattleScene call_chatbox_8040818_initPostBattleScene(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_initPostBattleScene){ G(Rec_copy_init_data_obj, R5) };
}

typedef struct { Rec_copy_init_data_obj *r5; u32 r8, r9, r10, r11, r12; } call_battle_runSpriteAnimsAndQueueGfx_803BE30_result_initPostBattleScene;
/* register form: generated wrapper: battle_runSpriteAnimsAndQueueGfx_803BE30 has no typed C interface yet */
static inline call_battle_runSpriteAnimsAndQueueGfx_803BE30_result_initPostBattleScene call_battle_runSpriteAnimsAndQueueGfx_803BE30_initPostBattleScene(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_runSpriteAnimsAndQueueGfx_803BE30);
    return (call_battle_runSpriteAnimsAndQueueGfx_803BE30_result_initPostBattleScene){ G(Rec_copy_init_data_obj, R5), R8, R9, R10, R11, R12 };
}

void store_random_seed(void);
/* generated wrapper: storeNextRngSeed_8049D70 calls its typed function store_random_seed directly (C values, no guest registers) */
static inline void call_storeNextRngSeed_8049D70(void) {
    store_random_seed();
}

typedef struct { u32 r3; Rec_copy_init_data_obj *r5; } call_sub_803C1A8_result_initPostBattleScene;
/* register form: generated wrapper: sub_803C1A8 has no typed C interface yet */
static inline call_sub_803C1A8_result_initPostBattleScene call_sub_803C1A8_initPostBattleScene(u32 r0, u32 r1, u32 r2, u32 r3, Rec_copy_init_data_obj *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_803C1A8);
    return (call_sub_803C1A8_result_initPostBattleScene){ R3, G(Rec_copy_init_data_obj, R5) };
}

typedef struct { u32 r2; } call_sub_803C320_result_initPostBattleScene;
/* register form: generated wrapper: sub_803C320 has no typed C interface yet */
static inline call_sub_803C320_result_initPostBattleScene call_sub_803C320_initPostBattleScene(void) {
    GUEST_CALL(sub_803C320);
    return (call_sub_803C320_result_initPostBattleScene){ R2 };
}

typedef struct { u32 r1, r2; Rec_copy_init_data_obj *r5; bool c, v; } call_clearStructBufferPair_result_initPostBattleScene;
/* register form: generated wrapper: clearStructBufferPair has no typed C interface yet */
static inline call_clearStructBufferPair_result_initPostBattleScene call_clearStructBufferPair_initPostBattleScene(u32 r5) {
    R5 = r5;
    GUEST_CALL(clearStructBufferPair);
    return (call_clearStructBufferPair_result_initPostBattleScene){ R1, R2, G(Rec_copy_init_data_obj, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset of the state byte in the post-battle scene record (scene + 1). */
#define oPostBattleScene_State 1

/* Scene setup: reset the render and battle state, then lay out the post-battle screen.
 * Returns 4, the state value stored in the scene record. */
static u32 init_post_battle_scene(u32 scene) {
    /* Configure LCD control and renderer for the post-battle screen. */
    call_SetRenderInfoLCDControl_initPostBattleScene(0x1F40);
    call_renderInfo_8001788_initPostBattleScene();
    call_renderInfo_80017A0_initPostBattleScene();
    call_toolkit_applyOverlayPalette_80015FC_initPostBattleScene(0x12);

    /* Reset battle records, load the scene data, and start the chat box and sprite animations. */
    call_battle_resetEStructRecords_8046664_initPostBattleScene();
    scene = (u32)(uintptr_t)call_copyData_8049AAC(G(Rec_copy_init_data_obj, scene)).r5;
    scene = (u32)(uintptr_t)call_chatbox_8040818_initPostBattleScene().r5;
    scene = (u32)(uintptr_t)call_battle_runSpriteAnimsAndQueueGfx_803BE30_initPostBattleScene(2).r5;
    call_storeNextRngSeed_8049D70();

    /* Position four screen regions relative to the scene record. */
    scene = (u32)(uintptr_t)call_sub_803C1A8_initPostBattleScene(0xF0 + scene, 0x30 + scene, 0x100 + scene, 0x90 + scene, G(Rec_copy_init_data_obj, scene)).r5;
    call_sub_803C320_initPostBattleScene();
    scene = (u32)(uintptr_t)call_clearStructBufferPair_initPostBattleScene(scene).r5;

    /* Mark the scene as initialised. */
    ST8(scene + oPostBattleScene_State, 4);
    return 4;
}

/* initPostBattleScene: 08049104-08049158 THUMB
 * inputs: r5 r10 lr; outputs: nz c v r0 ... r12 lr; preserved: r4-r9 r12
 * Returns 4 in r0 and sets N/Z from it (the original's final MOVS). */
Next initPostBattleScene(void) {
    R0 = init_post_battle_scene(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8049158 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_8049158;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_8049158 call_battle_stepFrame_sub_8049158(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_8049158){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set the byte at unit+1 to 8 (the mode the callee expects), then run one battle frame.
 * The callee's results (r0-r3, r8-r12, flags) are left in place by the wrapper call,
 * and r4-r7 are preserved, so this returns nothing. */
static void set_mode8_and_step_frame(u32 r2, u32 r3, u32 r4, Rec_set_mode8_and_step_frame_r5 *r5, u32 r6, u32 r7,
                                     u32 r8, u32 r9, u32 r11, u32 r12) {
    r5->unk_01 = 8;
    call_battle_stepFrame_sub_8049158(r2, r3, r4, (u32)(uintptr_t)r5, r6, r7, r8, r9, r11, r12);
}

/* sub_8049158: thin adapter, no flag or register writes needed beyond the callee's. */
Next sub_8049158(void) {
    set_mode8_and_step_frame(R2, R3, R4, G(Rec_set_mode8_and_step_frame_r5, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_idMatchAdvanceState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; Rec_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState_r5 *r5; u32 r6, r7, r8, r12; bool z, n, c, v; } call_rfu_checkIdMatch_result_rfu_idMatchAdvanceState;
/* register form: generated wrapper: rfu_checkIdMatch has no typed C interface yet */
static inline call_rfu_checkIdMatch_result_rfu_idMatchAdvanceState call_rfu_checkIdMatch_rfu_idMatchAdvanceState(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_checkIdMatch);
    return (call_rfu_checkIdMatch_result_rfu_idMatchAdvanceState){ R2, R3, R4, G(Rec_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState_r5, R5), R6, R7, R8, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5; } call_SetScreenFade_result_rfu_idMatchAdvanceState;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_rfu_idMatchAdvanceState call_SetScreenFade_rfu_idMatchAdvanceState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_rfu_idMatchAdvanceState){ R2, R5 };
}

typedef struct { u32 r2, r3, r4; Rec_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState_r5 *r5; u32 r6, r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState call_chatbox_dispatchNetworkScript_803BB2C_rfu_idMatchAdvanceState(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState){ R2, R3, R4, G(Rec_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_rfu_idMatchAdvanceState;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_rfu_idMatchAdvanceState call_battle_stepFrame_rfu_idMatchAdvanceState(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_rfu_idMatchAdvanceState){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Constants: state byte written to [r5+1] on each path. */
#define ID_MATCH_NEXT_STATE    0x0C  /* check passed (Z set): no fade, no script */
#define ID_MISMATCH_NEXT_STATE 0x10  /* check failed: fade, run script 0x13, then advance */

/* The callee-saved registers the original restores with its pop. */
typedef struct {
    u32 r4, r5, r6, r7;
} SavedRegs_rfu_idMatchAdvanceState;

/* Run one frame of the ID-match state. The register values passed to each call
 * follow what the previous callee left behind, as in the original. */
static SavedRegs_rfu_idMatchAdvanceState rfu_idMatchAdvanceStateTyped(u32 r2, u32 r3, u32 r4, u32 r5,
                                              u32 r6, u32 r7, u32 r8, u32 r9,
                                              u32 r11, u32 r12) {
    SavedRegs_rfu_idMatchAdvanceState saved = { r4, r5, r6, r7 };   /* pop restores the entry values */

    call_rfu_checkIdMatch_result_rfu_idMatchAdvanceState check = call_rfu_checkIdMatch_rfu_idMatchAdvanceState(r6);
    if (check.z) {
        /* ID check passed: set the next state and go straight to the frame step. */
        check.r5->unk_01 = ID_MATCH_NEXT_STATE;
        call_battle_stepFrame_rfu_idMatchAdvanceState(check.r2, check.r3, check.r4, (u32)(uintptr_t)check.r5, check.r6,
                              check.r7, check.r8, r9, r11, check.r12);
    } else {
        /* ID check failed: fade the screen, show the network script, then advance. */
        call_SetScreenFade_result_rfu_idMatchAdvanceState fade = call_SetScreenFade_rfu_idMatchAdvanceState(8, 0x10);
        call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_idMatchAdvanceState chat =
            call_chatbox_dispatchNetworkScript_803BB2C_rfu_idMatchAdvanceState(0x13, check.r4, fade.r5);
        chat.r5->unk_01 = ID_MISMATCH_NEXT_STATE;
        call_battle_stepFrame_rfu_idMatchAdvanceState(chat.r2, chat.r3, chat.r4, (u32)(uintptr_t)chat.r5, chat.r6,
                              chat.r7, check.r8, r9, r11, check.r12);
    }

    /* r0-r3, r8-r12 and the flags are left by the battle_stepFrame call. */
    return saved;
}

Next rfu_idMatchAdvanceState(void) {
    SavedRegs_rfu_idMatchAdvanceState saved = rfu_idMatchAdvanceStateTyped(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── sub_804918A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_link_session_state_vars(void);
/* generated wrapper: rfu_initLinkSessionStateVars calls its typed function init_link_session_state_vars directly (C values, no guest registers) */
static inline void call_rfu_initLinkSessionStateVars_sub_804918A(void) {
    init_link_session_state_vars();
}

typedef struct { u32 r4; } call_sub_814695C_result_sub_804918A;
/* register form: generated wrapper: sub_814695C has no typed C interface yet */
static inline call_sub_814695C_result_sub_804918A call_sub_814695C_sub_804918A(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_814695C);
    return (call_sub_814695C_result_sub_804918A){ R4 };
}

u16 read_word_2001800_halfword(void);
/* generated wrapper: sub_8049D7C calls its typed function read_word_2001800_halfword directly (C values, no guest registers) */
static inline u32 call_sub_8049D7C_sub_804918A(void) {
    return read_word_2001800_halfword();
}

typedef struct { u32 r4, r5, r6; } call_sub_81469BC_result_sub_804918A;
/* register form: generated wrapper: sub_81469BC has no typed C interface yet */
static inline call_sub_81469BC_result_sub_804918A call_sub_81469BC_sub_804918A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_81469BC);
    return (call_sub_81469BC_result_sub_804918A){ R4, R5, R6 };
}

typedef struct { u32 r4, r5, r6, r7; } call_e_refreshPackScreenNaviId_8132664_result;
/* register form: generated wrapper: e_refreshPackScreenNaviId_8132664 has no typed C interface yet */
static inline call_e_refreshPackScreenNaviId_8132664_result call_e_refreshPackScreenNaviId_8132664(void) {
    GUEST_CALL(e_refreshPackScreenNaviId_8132664);
    return (call_e_refreshPackScreenNaviId_8132664_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r5; } call_SetScreenFade_result_sub_804918A;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_804918A call_SetScreenFade_sub_804918A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_804918A){ R2, R5 };
}

typedef struct { u32 r2, r3, r4; Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804918A_r5 *r5; u32 r6, r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804918A;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804918A call_chatbox_dispatchNetworkScript_803BB2C_sub_804918A(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804918A){ R2, R3, R4, G(Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804918A_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_804918A;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_804918A call_battle_stepFrame_sub_804918A(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_804918A){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start a link-battle frame for object `obj` (r5). Sets up the link session, two
 * sub-structures at obj+0xF0 and obj+0x100, fades the screen, shows chatbox
 * message 0xA, marks obj's state byte at +1 as 0x18, then runs one battle frame.
 * r8, r9, r11 and r12 are passed through to the frame step unchanged. */
static void link_battle_begin_frame(u32 obj, u32 r8_in, u32 r9_in, u32 r11_in, u32 r12_in) {
    call_rfu_initLinkSessionStateVars_sub_804918A();

    /* Only the r4 result of the refresh call reaches the chatbox call. */
    call_sub_814695C_sub_804918A(obj + 0xF0);
    u32 link_arg = call_sub_8049D7C_sub_804918A();
    call_sub_81469BC_sub_804918A(obj + 0x100, link_arg);
    u32 refresh_r4 = call_e_refreshPackScreenNaviId_8132664().r4;

    /* Fade parameters: 8 and 0x10. Only the r5 result is used afterwards. */
    u32 fade_r5 = call_SetScreenFade_sub_804918A(8, 0x10).r5;

    call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804918A chat =
        call_chatbox_dispatchNetworkScript_803BB2C_sub_804918A(0xA, refresh_r4, fade_r5);

    /* Object state byte at offset 1 becomes 0x18. */
    chat.r5->unk_01 = 0x18;

    call_battle_stepFrame_sub_804918A(chat.r2, chat.r3, chat.r4, (u32)(uintptr_t)chat.r5, chat.r6, chat.r7,
                          r8_in, r9_in, r11_in, r12_in);
}

/* sub_804918A: thin adapter. The original saves and restores r4-r7 with push/pop,
 * so they are restored here. The flags and r0-r3, r8-r12 come from the last callee. */
Next sub_804918A(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    link_battle_begin_frame(R5, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_80491C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_80491C4;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_80491C4 call_IsScreenFadeActive_sub_80491C4(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_80491C4){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_80491C4(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_sub_80491C4;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_80491C4 call_SetScreenFade_sub_80491C4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_80491C4){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_80491C4;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_80491C4 call_battle_stepFrame_sub_80491C4(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_80491C4){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80491C4: when no screen fade is running and the chatbox mask check passes,
 * start the fade and mark the battle state byte at [r5 + 1]. Then run one battle
 * frame. r5, r2 and r3 are taken from SetScreenFade's results when it runs,
 * because the original passes those registers on to battle_stepFrame. */
static void battle_frame_with_fade_check(u32 r2, u32 r3, u32 r4, u32 r5,
                                         u32 r6, u32 r7, u32 r8, u32 r9,
                                         u32 r11, u32 r12) {
    u32 stepR2 = r2;
    u32 stepR3 = r3;
    u32 stepR5 = r5;

    if (!call_IsScreenFadeActive_sub_80491C4().z && !call_chatbox_mask_eFlags2009F38_sub_80491C4(8)) {
        call_SetScreenFade_result_sub_80491C4 fade = call_SetScreenFade_sub_80491C4(0x0C, 0x10);
        fade.r5->JumpOffset01 = 0x14;
        stepR2 = fade.r2;
        stepR3 = fade.r3;
        stepR5 = (u32)(uintptr_t)fade.r5;
    }

    call_battle_stepFrame_sub_80491C4(stepR2, stepR3, r4, stepR5, r6, r7, r8, r9, r11, r12);
}

/* sub_80491C4: optional fade check, then one battle frame.
 * Results and flags are left by the last callee. */
Next sub_80491C4(void) {
    battle_frame_with_fade_check(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_80491E6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_80491E6;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_80491E6 call_IsScreenFadeActive_sub_80491E6(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_80491E6){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_80491E6;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_80491E6 call_battle_stepFrame_sub_80491E6(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_80491E6){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80491E6 (080491E6-080491FC, bn6f asm03_2.s:5189)
 * If a screen fade is running, store the fade-state pair (4, 0) at r5 and r5+1,
 * then step the battle frame. battle_stepFrame's results and flags are the ones
 * left behind, so the adapter does not rewrite them. */
static void step_battle_frame_after_fade_check(u32 r2, u32 r4, Rec_step_battle_frame_after_fade_check_r5 *r5, u32 r6,
                                               u32 r7, u32 r8, u32 r9, u32 r11,
                                               u32 r12) {
    call_IsScreenFadeActive_result_sub_80491E6 fade = call_IsScreenFadeActive_sub_80491E6();
    if (!fade.z) {                  /* Z clear: a fade is active */
        r5->unk_00 = 4;
        r5->unk_01 = 0;
    }
    /* battle_stepFrame receives r3 as IsScreenFadeActive left it; r0 is not an input */
    call_battle_stepFrame_sub_80491E6(r2, fade.r3, r4, (u32)(uintptr_t)r5, r6, r7, r8, r9, r11, r12);
}

/* sub_80491E6(r2, r4..r9, r11, r12 as inputs) -> r0..r3, r8, r9, r10..r12, flags
 * The outputs come from the battle_stepFrame wrapper call, which leaves them
 * in the registers and flags, so the adapter only makes the call and returns. */
Next sub_80491E6(void) {
    step_battle_frame_after_fade_check(R2, R4, G(Rec_step_battle_frame_after_fade_check_r5, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_runFadeFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_runFadeFrame;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_runFadeFrame call_IsScreenFadeActive_battle_runFadeFrame(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_runFadeFrame){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_sub_803C320_result_battle_runFadeFrame;
/* register form: generated wrapper: sub_803C320 has no typed C interface yet */
static inline call_sub_803C320_result_battle_runFadeFrame call_sub_803C320_battle_runFadeFrame(void) {
    GUEST_CALL(sub_803C320);
    return (call_sub_803C320_result_battle_runFadeFrame){ R2 };
}

void store_object_field_28(u32 object, u32 value);
/* generated wrapper: battleObject_setUseCounter_803BB7C calls its typed function store_object_field_28 directly (C values, no guest registers) */
static inline void call_battleObject_setUseCounter_803BB7C(u32 value, u32 object) {
    store_object_field_28(object, value);
}

/* register form: generated wrapper: object_setNetScriptTimer has no typed C interface yet */
static inline void call_object_setNetScriptTimer(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setNetScriptTimer);
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result call_battle_stepFrame(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_runFadeFrame (080491FC): while a screen fade is running, reset the fade
 * state on the battle object and clear its net script timer, then run the normal
 * battle frame step. The step's registers (r0-r3, r8-r12, flags) are left in place
 * by the battle_stepFrame call, which is the last call on every path.
 *
 * Caveat: the fade-path calls to battleObject_setUseCounter and object_setNetScriptTimer
 * return nothing in their wrappers, so their effect on r3 is not visible here. r3 is
 * taken from IsScreenFadeActive, which is exact for the not-fading path. */
static void run_fade_frame(u32 r2, u32 r4, u32 object, u32 r6, u32 r7,
                           u32 r8, u32 r9, u32 r11, u32 r12) {
    call_IsScreenFadeActive_result_battle_runFadeFrame fade = call_IsScreenFadeActive_battle_runFadeFrame();
    u32 r3 = fade.r3;

    if (!fade.z) {
        /* Fade in progress: sub_803C320 returns the new r2 for the step. */
        r2 = call_sub_803C320_battle_runFadeFrame().r2;
        ST8(object + 1, 0x1C);                             /* fade state byte */
        call_battleObject_setUseCounter_803BB7C(0x1E, object);
        call_object_setNetScriptTimer(0, object);
    }

    call_battle_stepFrame(r2, r3, r4, object, r6, r7, r8, r9, r11, r12);
}

/* battle_runFadeFrame(r2, r4-r9, r11, r12 -> battle_stepFrame's registers) */
Next battle_runFadeFrame(void) {
    run_fade_frame(R2, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── object_netScriptTriggerStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DecResult decrement_use_counter(u32 *counter_addr);
/* generated wrapper: object_consumeUseCounter_803BB80 calls its typed function decrement_use_counter directly (C values, no guest registers) */
static inline bool call_object_consumeUseCounter_803BB80(Rec_object_consumeUseCounter_803BB80_r5 *r5) {
    DecResult result = decrement_use_counter(G(u32, (u32)(uintptr_t)r5 + 0x28));
    return result.result == 0;
}

typedef struct { u32 r0, r3; } call_get_globalState_result;
/* register form: generated wrapper: get_globalState has no typed C interface yet */
static inline call_get_globalState_result call_get_globalState(void) {
    GUEST_CALL(get_globalState);
    return (call_get_globalState_result){ R0, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_object_endLinkStateAndPlaySfx_803C28A_result;
/* register form: generated wrapper: object_endLinkStateAndPlaySfx_803C28A has no typed C interface yet */
static inline call_object_endLinkStateAndPlaySfx_803C28A_result call_object_endLinkStateAndPlaySfx_803C28A(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_endLinkStateAndPlaySfx_803C28A);
    return (call_object_endLinkStateAndPlaySfx_803C28A_result){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_object_netScriptTriggerStep(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { bool z, n, c, v; } call_t3_timerElapsed_result;
/* register form: generated wrapper: t3_timerElapsed has no typed C interface yet */
static inline call_t3_timerElapsed_result call_t3_timerElapsed(u32 r5) {
    R5 = r5;
    GUEST_CALL(t3_timerElapsed);
    return (call_t3_timerElapsed_result){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_clearTextBuffers_result;
/* register form: generated wrapper: chatbox_clearTextBuffers has no typed C interface yet */
static inline call_chatbox_clearTextBuffers_result call_chatbox_clearTextBuffers(u32 r5) {
    R5 = r5;
    GUEST_CALL(chatbox_clearTextBuffers);
    return (call_chatbox_clearTextBuffers_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setNetScriptTimer has no typed C interface yet */
static inline void call_object_setNetScriptTimer_object_netScriptTriggerStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setNetScriptTimer);
}

u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline bool call_ow_checkJackInFlag_object_netScriptTriggerStep(void) {
    u32 result = read_jack_in_flag();
    return result == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result call_chatbox_dispatchNetworkScript_803BB2C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_object_netScriptTriggerStep;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_object_netScriptTriggerStep call_battle_stepFrame_object_netScriptTriggerStep(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_object_netScriptTriggerStep){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define JOYPAD_B_BUTTON          0x2
#define GLOBAL_STATE_BLOCK_EXIT  0x8    /* global state bit that blocks ending the link state */
#define LINK_END_SFX_ARG         0x83
#define CHATBOX_FLAG_WAITING     0x8
#define NET_SCRIPT_TIMER_FRAMES  0x1E
#define NET_SCRIPT_JACKED_IN     0xB
#define NET_SCRIPT_STATE_OFFSET  1
#define NET_SCRIPT_STATE_RUNNING 0x20

/* Registers that callees may rewrite and that battle_stepFrame then receives. */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
} NetScriptRegs;

/* React to the player's input or the script timer while a use counter is being consumed. */
static void handle_net_script_trigger(NetScriptRegs *regs) {
    if (call_object_consumeUseCounter_803BB80(G(Rec_object_consumeUseCounter_803BB80_r5, regs->r5)))
        return;

    Joypad *joypad = eToolkit.JoypadPtr;
    if (joypad->Pressed & JOYPAD_B_BUTTON) {
        /* B pressed: end the link state, unless the global state forbids it */
        call_get_globalState_result state = call_get_globalState();
        regs->r3 = state.r3;
        if (state.r0 & GLOBAL_STATE_BLOCK_EXIT)
            return;

        call_object_endLinkStateAndPlaySfx_803C28A_result ended =
            call_object_endLinkStateAndPlaySfx_803C28A(LINK_END_SFX_ARG);
        regs->r2 = ended.r2;
        regs->r3 = ended.r3;
        regs->r4 = ended.r4;
        regs->r5 = ended.r5;
        regs->r6 = ended.r6;
        regs->r7 = ended.r7;
        return;
    }

    if (call_chatbox_mask_eFlags2009F38_object_netScriptTriggerStep(CHATBOX_FLAG_WAITING))
        return;
    if (call_t3_timerElapsed(regs->r5).z)
        return;

    /* timer ran out: clear the text and restart the timer */
    call_chatbox_clearTextBuffers_result cleared = call_chatbox_clearTextBuffers(regs->r5);
    regs->r2 = cleared.r2;
    regs->r3 = cleared.r3;
    regs->r4 = cleared.r4;
    regs->r5 = cleared.r5;
    regs->r6 = cleared.r6;
    regs->r7 = cleared.r7;
    call_object_setNetScriptTimer_object_netScriptTriggerStep(NET_SCRIPT_TIMER_FRAMES, regs->r5);

    if (call_ow_checkJackInFlag_object_netScriptTriggerStep())
        return;

    call_chatbox_dispatchNetworkScript_803BB2C_result dispatched =
        call_chatbox_dispatchNetworkScript_803BB2C(NET_SCRIPT_JACKED_IN, regs->r4, regs->r5);
    regs->r2 = dispatched.r2;
    regs->r3 = dispatched.r3;
    regs->r4 = dispatched.r4;
    regs->r5 = dispatched.r5;
    regs->r6 = dispatched.r6;
    regs->r7 = dispatched.r7;
    ST8(regs->r5 + NET_SCRIPT_STATE_OFFSET, NET_SCRIPT_STATE_RUNNING);
}

/* Handle the net script trigger, then run the battle frame. */
static void net_script_trigger_step(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    NetScriptRegs regs = { r2, r3, r4, r5, r6, r7 };

    handle_net_script_trigger(&regs);
    call_battle_stepFrame_object_netScriptTriggerStep(regs.r2, regs.r3, regs.r4, regs.r5, regs.r6, regs.r7,
                          r8, r9, r11, r12);
}

/* object_netScriptTriggerStep: r4-r7 are preserved; the other outputs and flags
 * are those left by battle_stepFrame. */
Next object_netScriptTriggerStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    net_script_trigger_step(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8049272 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8049272(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_8049272;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_8049272 call_battle_stepFrame_sub_8049272(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_8049272){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox idle check: when chatbox_mask_eFlags2009F38(0x80) reports zero, reset the
 * chatbox object's state fields at r5 (+0x0E, +0x0B, +0x0C, +0x01). Then always run one
 * battle frame. The frame step's result (r0-r3, r8-r12, flags) is what the caller sees. */
static void chatbox_idle_reset_and_step(u32 r2, u32 r3, u32 r4, Rec_chatbox_idle_reset_and_step_r5 *r5, u32 r6, u32 r7,
                                        u32 r8, u32 r9, u32 r11, u32 r12) {
    if (call_chatbox_mask_eFlags2009F38_sub_8049272(0x80)) {
        r5->unk_0E = 0;
        r5->unk_0B = 0;
        r5->unk_0C = 4;
        r5->unk_01 = 0x24;
    }
    call_battle_stepFrame_sub_8049272(r2, r3, r4, (u32)(uintptr_t)r5, r6, r7, r8, r9, r11, r12);
}

/* sub_8049272(r2..r12, lr) -> r0..r3, r8..r12, nz c v, all from battle_stepFrame */
Next sub_8049272(void) {
    chatbox_idle_reset_and_step(R2, R3, R4, G(Rec_chatbox_idle_reset_and_step_r5, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_8049290 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_orFlags has no typed C interface yet */
static inline void call_rfu_orFlags_sub_8049290(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_orFlags);
}

typedef struct { u32 r1, r3; bool z, n; } call_rfu_testStatusFlags_result_sub_8049290;
/* register form: generated wrapper: rfu_testStatusFlags has no typed C interface yet */
static inline call_rfu_testStatusFlags_result_sub_8049290 call_rfu_testStatusFlags_sub_8049290(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_testStatusFlags);
    return (call_rfu_testStatusFlags_result_sub_8049290){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_ow_checkJackInFlag_result_sub_8049290;
/* register form: generated wrapper: ow_checkJackInFlag has no typed C interface yet */
static inline call_ow_checkJackInFlag_result_sub_8049290 call_ow_checkJackInFlag_sub_8049290(void) {
    GUEST_CALL(ow_checkJackInFlag);
    return (call_ow_checkJackInFlag_result_sub_8049290){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; } call_sub_803C320_result;
/* register form: generated wrapper: sub_803C320 has no typed C interface yet */
static inline call_sub_803C320_result call_sub_803C320(void) {
    GUEST_CALL(sub_803C320);
    return (call_sub_803C320_result){ R2 };
}

/* register form: generated wrapper: battleObject_setUseCounter_803BB7C has no typed C interface yet */
static inline void call_battleObject_setUseCounter_803BB7C_sub_8049290(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_setUseCounter_803BB7C);
}

/* register form: generated wrapper: object_setNetScriptTimer has no typed C interface yet */
static inline void call_object_setNetScriptTimer_sub_8049290(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setNetScriptTimer);
}

typedef struct { u32 r2, r3, r4; Rec_list_cursor_down_list *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049290;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049290 call_chatbox_dispatchNetworkScript_803BB2C_sub_8049290(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049290){ R2, R3, R4, G(Rec_list_cursor_down_list, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4; Rec_list_cursor_down_list *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r10; bool z, n, c, v; } call_sub_803A5F4_result_sub_8049290;
/* register form: generated wrapper: sub_803A5F4 has no typed C interface yet */
static inline call_sub_803A5F4_result_sub_8049290 call_sub_803A5F4_sub_8049290(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sub_803A5F4);
    return (call_sub_803A5F4_result_sub_8049290){ R0, R2, R3, R4, G(Rec_list_cursor_down_list, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_sub_8049290;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_sub_8049290 call_rfu_drawConnectedPlayerEntries_sub_8049290(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_sub_8049290){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result_sub_8049290;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result_sub_8049290 call_submenu_queueSlotIcons_sub_8049290(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result_sub_8049290){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls a script handler through a jump-table entry. The original passes the
 * handler address in r0 and the table address in r1, then does `mov lr, pc; bx r0`. */
/* register form: indirect call through a runtime address taken from the jump table */
static void call_script_handler(u32 handler_address, u32 table_address) {
    R0 = handler_address;
    R1 = table_address;
    GUEST_CALL_ADDR(handler_address);
}

/* Refresh the connection flags. Then either jack in and set up the net script, or
 * run the pending net script if one was selected. Finally draw the connected
 * player list and queue the slot icons. */
static void run_network_script_step(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                    u32 r8, u32 r9, u32 r11, u32 r12)
{
    call_rfu_orFlags_sub_8049290(1);
    call_rfu_testStatusFlags_result_sub_8049290 status = call_rfu_testStatusFlags_sub_8049290(2);

    /* r3 as the assembly has it: the value testStatusFlags returned. Nothing between
     * here and the sub_803A5F4 call changes it, and sub_803A5F4 leaves it unchanged. */
    u32 r3 = status.r3;

    if (status.z) {
        if (call_ow_checkJackInFlag_sub_8049290().z) {
            /* Not jacked in yet: start the jack-in sequence. */
            call_sub_803C320();
            ST8(r5 + 1, 0x1C);
            call_battleObject_setUseCounter_803BB7C_sub_8049290(0x1E, r5);
            call_object_setNetScriptTimer_sub_8049290(0, r5);

            call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049290 chat =
                call_chatbox_dispatchNetworkScript_803BB2C_sub_8049290(0x0E, r4, r5);
            r2 = chat.r2;
            r3 = chat.r3;
            r4 = chat.r4;
            r5 = (u32)(uintptr_t)chat.r5;
            r6 = chat.r6;
            r7 = chat.r7;
        } else {
            /* Already jacked in: run the net script chosen by sub_803A5F4. */
            call_sub_803A5F4_result_sub_8049290 sel = call_sub_803A5F4_sub_8049290(0x7F, r2, r5);
            r2 = sel.r2;
            r4 = sel.r4;
            r5 = (u32)(uintptr_t)sel.r5;
            r6 = sel.r6;
            r7 = sel.r7;

            if (!sel.z) {
                /* Handler = dword_80492E4[index], with the index in 4-byte words. */
                u32 *table_address = dword_80492E4;
                u32 handler = table_address[sel.r0];
                /* Note: registers the handler itself leaves changed are not carried into
                 * the draw below; the draw uses the values set above. */
                call_script_handler(handler, (u32)(uintptr_t)table_address);
            }
        }
    }

    call_rfu_drawConnectedPlayerEntries_sub_8049290(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
    call_submenu_queueSlotIcons_sub_8049290();
}

Next sub_8049290(void) {
    run_network_script_step(R2, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_80492F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n; } call_rfu_testStatusFlags_result_sub_80492F4;
/* register form: generated wrapper: rfu_testStatusFlags has no typed C interface yet */
static inline call_rfu_testStatusFlags_result_sub_80492F4 call_rfu_testStatusFlags_sub_80492F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_testStatusFlags);
    return (call_rfu_testStatusFlags_result_sub_80492F4){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_object_endLinkStateAndPlaySfx_803C28A_result_sub_80492F4;
/* register form: generated wrapper: object_endLinkStateAndPlaySfx_803C28A has no typed C interface yet */
static inline call_object_endLinkStateAndPlaySfx_803C28A_result_sub_80492F4 call_object_endLinkStateAndPlaySfx_803C28A_sub_80492F4(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_endLinkStateAndPlaySfx_803C28A);
    return (call_object_endLinkStateAndPlaySfx_803C28A_result_sub_80492F4){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Ends the link state if RFU status flag 2 is clear, and marks the
 * link-state block with 0x5C. Always returns 0 in r0. */
static u32 end_link_if_idle(void) {
    /* Flag set: nothing to do (the original's bne skips the block). */
    if (!call_rfu_testStatusFlags_sub_80492F4(2).z)
        return 0;

    /* The callee returns the r5 it leaves behind, and the original stores
     * through that value, so read it from the call's result. */
    ST8(call_object_endLinkStateAndPlaySfx_803C28A_sub_80492F4(0x83).r5 + 1, 0x5C);
    return 0;
}

/* sub_80492F4(void) -> r0 = 0 (always), flags N=0 Z=1 */
Next sub_80492F4(void) {
    R0 = end_link_if_idle();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_attemptJackIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_ow_attemptJackIn(void) {
    return read_jack_in_flag();
}

SlotDataPointers lookup_slot_data_pointers(u32 slot);
typedef struct { u32 first; u32 second; } call_rfu_lookupSlotDataPointers_803C440_result_ow_attemptJackIn;
/* generated wrapper: rfu_lookupSlotDataPointers_803C440 calls its typed function lookup_slot_data_pointers directly (C values, no guest registers) */
static inline call_rfu_lookupSlotDataPointers_803C440_result_ow_attemptJackIn call_rfu_lookupSlotDataPointers_803C440_ow_attemptJackIn(u32 slot) {
    SlotDataPointers result = lookup_slot_data_pointers(slot);
    return (call_rfu_lookupSlotDataPointers_803C440_result_ow_attemptJackIn){ result.first, result.second };
}

typedef struct { u32 r4, r5; } call_ow_convertPairOfNameStrings_803C150_result;
/* register form: generated wrapper: ow_convertPairOfNameStrings_803C150 has no typed C interface yet */
static inline call_ow_convertPairOfNameStrings_803C150_result call_ow_convertPairOfNameStrings_803C150(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(ow_convertPairOfNameStrings_803C150);
    return (call_ow_convertPairOfNameStrings_803C150_result){ R4, R5 };
}

typedef struct { u32 r4, r5; } call_ow_saveJackInState_result;
/* register form: generated wrapper: ow_saveJackInState has no typed C interface yet */
static inline call_ow_saveJackInState_result call_ow_saveJackInState(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(ow_saveJackInState);
    return (call_ow_saveJackInState_result){ R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_dispatchNetworkScript_803BB2C_result_ow_attemptJackIn;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_ow_attemptJackIn call_chatbox_dispatchNetworkScript_803BB2C_ow_attemptJackIn(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_ow_attemptJackIn){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_ow_attemptJackIn;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_attemptJackIn call_PlaySoundEffect_ow_attemptJackIn(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_attemptJackIn){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_attemptJackIn: 0804930C-08049360 THUMB, bn6f asm03_2.s:5352
 * Try to jack the player into the network. Fails (and plays the error sound)
 * when the used slots plus the pending count reach the limit from ow_checkJackInFlag.
 * On success, converts the pair of name strings, saves the jack-in state,
 * shows the connect message, sets the state byte, and plays the select sound.
 * Returns 1 on success, 0 on failure. */
static u32 attempt_jack_in(u32 jack_in_state) {
    u32 limit = call_ow_checkJackInFlag_ow_attemptJackIn();
    u32 slots_in_use = LD8(jack_in_state + 0xE) + LD8(jack_in_state + 0xB);

    if ((s32)slots_in_use >= (s32)limit) {
        call_PlaySoundEffect_ow_attemptJackIn(SOUND_CANT_JACK_IN, limit);
        return 0;
    }

    call_rfu_lookupSlotDataPointers_803C440_result_ow_attemptJackIn slot =
        call_rfu_lookupSlotDataPointers_803C440_ow_attemptJackIn(slots_in_use);
    call_ow_convertPairOfNameStrings_803C150(slot.first, A_byte_202AB00, slot.second,
                                             A_byte_202AF00, jack_in_state);
    call_ow_saveJackInState(A_byte_202AB00, A_byte_202AF00, slot.first, slot.second);

    /* The save call leaves r4/r5 set; the dispatch and the state store use the values it returns. */
    call_ow_saveJackInState_result saved =
        call_ow_saveJackInState(A_byte_202AB00, A_byte_202AF00, slot.first, slot.second);
    call_chatbox_dispatchNetworkScript_803BB2C_result_ow_attemptJackIn chat =
        call_chatbox_dispatchNetworkScript_803BB2C_ow_attemptJackIn(0xC, saved.r4, saved.r5);

    ST8(chat.r5 + 1, 0x28);
    call_PlaySoundEffect_ow_attemptJackIn(SOUND_MENU_SELECT, chat.r2);
    return 1;
}

/* sub_804930C(r5 = jack-in state) -> r0 = 1 if jacked in, else 0.
 * Only N and Z are set here: the last PlaySoundEffect call leaves C and V as the original does,
 * since MOVS with an immediate does not change them. */
Next ow_attemptJackIn(void) {
    R0 = attempt_jack_in(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8049360 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8049360(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0, r1; } call_chatbox_GetState_8045F4C_result_sub_8049360;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_sub_8049360 call_chatbox_GetState_8045F4C_sub_8049360(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_sub_8049360){ R0, R1 };
}

u32 read_jack_in_flag(void);
/* generated wrapper: ow_checkJackInFlag calls its typed function read_jack_in_flag directly (C values, no guest registers) */
static inline u32 call_ow_checkJackInFlag_sub_8049360(void) {
    return read_jack_in_flag();
}

/* register form: generated wrapper: sub_813D5C8 has no typed C interface yet */
static inline void call_sub_813D5C8_sub_8049360(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_813D5C8);
}

/* register form: generated wrapper: rfu_orFlags has no typed C interface yet */
static inline void call_rfu_orFlags_sub_8049360(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_orFlags);
}

typedef struct { u32 r2, r3, r4; Rec_NetRegs_r5 *r5; u32 r6, r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360 call_chatbox_dispatchNetworkScript_803BB2C_sub_8049360(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360){ R2, R3, R4, G(Rec_NetRegs_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_sub_8049360;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_sub_8049360 call_rfu_drawConnectedPlayerEntries_sub_8049360(u32 r2, u32 r3, u32 r4, Rec_NetRegs_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_sub_8049360){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result_sub_8049360;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result_sub_8049360 call_submenu_queueSlotIcons_sub_8049360(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result_sub_8049360){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers the connected-player draw routine reads. The chatbox dispatch
 * returns new values for r2-r7, so they are carried in one struct. */
typedef struct {
    u32 r2, r3, r4; Rec_NetRegs_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r8, r9, r11, r12;
} NetRegs;

/* Run a chatbox network script and take back the registers it returns. */
static void dispatch_network_script(NetRegs *regs, u32 scriptId) {
    call_chatbox_dispatchNetworkScript_803BB2C_result_sub_8049360 d =
        call_chatbox_dispatchNetworkScript_803BB2C_sub_8049360(scriptId, regs->r4, (u32)(uintptr_t)regs->r5);
    regs->r2 = d.r2;
    regs->r3 = d.r3;
    regs->r4 = d.r4;
    regs->r5 = d.r5;
    regs->r6 = d.r6;
    regs->r7 = G(Rec_read_u16_le_at_offset_0B_base, d.r7);
}

/* Try to start a jack-in. Returns false when the chatbox is busy or the
 * jack-in limit is not met, so the caller shows the "busy" script instead. */
static bool start_jack_in(NetRegs *regs) {
    if (call_chatbox_GetState_8045F4C_sub_8049360().r0 != 0)
        return false;

    {
        u32 jackInLimit = call_ow_checkJackInFlag_sub_8049360();
        u32 slotSum = (u32)regs->r5->unk_0E + (u32)regs->r5->unk_0B;

        if ((s32)slotSum >= (s32)jackInLimit)
            return false;

        call_sub_813D5C8_sub_8049360(slotSum);
        regs->r5->unk_16 = slotSum;
        call_rfu_orFlags_sub_8049360(4);
        call_rfu_orFlags_sub_8049360(0x100);          /* 0x10 << 4 */
        dispatch_network_script(regs, 0xD);
        regs->r5->unk_01 = 0x2C;          /* r5 is the value the dispatch returned */
        return true;
    }
}

static void chatbox_network_turn(NetRegs regs) {
    /* Chatbox flag 8 clear: skip the turn logic and only redraw. */
    if (!call_chatbox_mask_eFlags2009F38_sub_8049360(8)) {
        if (!start_jack_in(&regs)) {
            dispatch_network_script(&regs, 0xB);
            regs.r5->unk_01 = 0x30;
        }
    }

    call_rfu_drawConnectedPlayerEntries_sub_8049360(regs.r2, regs.r3, regs.r4, regs.r5,
                                        regs.r6, regs.r7, regs.r8, regs.r9,
                                        regs.r11, regs.r12);
    call_submenu_queueSlotIcons_sub_8049360();
}

/* sub_8049360: flags and r0-r3, r8-r12 come from the last callee, as in the original. */
Next sub_8049360(void) {
    NetRegs entry = {R2, R3, R4, G(Rec_NetRegs_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12};
    chatbox_network_turn(entry);
    /* The original pops r4-r7 back to their entry values on return. */
    R4 = entry.r4;
    R5 = (u32)(uintptr_t)entry.r5;
    R6 = entry.r6;
    R7 = (u32)(uintptr_t)entry.r7;
    RETURN_TO_CALLER();
}

/* ── rfu_linkMenuStateStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_rfu_testStatusFlags_result_rfu_linkMenuStateStep;
/* register form: generated wrapper: rfu_testStatusFlags has no typed C interface yet */
static inline call_rfu_testStatusFlags_result_rfu_linkMenuStateStep call_rfu_testStatusFlags_rfu_linkMenuStateStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_testStatusFlags);
    return (call_rfu_testStatusFlags_result_rfu_linkMenuStateStep){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4; Rec_link_menu_state_step_menu *r5; u32 r6, r7; bool z, n; } call_rfu_checkLinkCancelPressed_803C330_result_rfu_linkMenuStateStep;
/* register form: generated wrapper: rfu_checkLinkCancelPressed_803C330 has no typed C interface yet */
static inline call_rfu_checkLinkCancelPressed_803C330_result_rfu_linkMenuStateStep call_rfu_checkLinkCancelPressed_803C330_rfu_linkMenuStateStep(void) {
    GUEST_CALL(rfu_checkLinkCancelPressed_803C330);
    return (call_rfu_checkLinkCancelPressed_803C330_result_rfu_linkMenuStateStep){ R4, G(Rec_link_menu_state_step_menu, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4; Rec_link_menu_state_step_menu *r5; u32 r6, r7; } call_sub_803C2A0_result_rfu_linkMenuStateStep;
/* register form: generated wrapper: sub_803C2A0 has no typed C interface yet */
static inline call_sub_803C2A0_result_rfu_linkMenuStateStep call_sub_803C2A0_rfu_linkMenuStateStep(void) {
    GUEST_CALL(sub_803C2A0);
    return (call_sub_803C2A0_result_rfu_linkMenuStateStep){ R4, G(Rec_link_menu_state_step_menu, R5), R6, R7 };
}

typedef struct { u32 r3; } call_rfu_orFlags_result_rfu_linkMenuStateStep;
/* register form: generated wrapper: rfu_orFlags has no typed C interface yet */
static inline call_rfu_orFlags_result_rfu_linkMenuStateStep call_rfu_orFlags_rfu_linkMenuStateStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_orFlags);
    return (call_rfu_orFlags_result_rfu_linkMenuStateStep){ R3 };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result call_rfu_drawConnectedPlayerEntries(u32 r2, u32 r3, u32 r4, Rec_link_menu_state_step_menu *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result call_submenu_queueSlotIcons(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* RFU status bits tested by rfu_linkMenuStateStep (names are provisional). */
#define RFU_STATUS_40 0x40
#define RFU_STATUS_08 0x08
#define RFU_STATUS_10 0x10
#define RFU_ACTION_20 0x20

/* Link menu state values written to the byte at +1 of the menu struct. */
#define LINK_MENU_STATE_3C 0x3C
#define LINK_MENU_STATE_44 0x44
#define LINK_MENU_STATE_OFS 1

/* One step of the link menu: update the menu state from the RFU status,
 * then draw the connected players and queue the slot icons.
 * menu is the link menu struct (r5); the in_* values are the entry registers
 * that are passed on to the draw call unchanged. */
static void link_menu_state_step(Rec_link_menu_state_step_menu *menu, u32 in_r2, u32 in_r4, u32 in_r6, u32 in_r7,
                                 u32 in_r8, u32 in_r9, u32 in_r11, u32 in_r12)
{
    call_rfu_testStatusFlags_result_rfu_linkMenuStateStep status = call_rfu_testStatusFlags_rfu_linkMenuStateStep(RFU_STATUS_40);
    u32 r3 = status.r3;
    u32 r4 = in_r4;
    u32 r6 = in_r6;
    Rec_read_u16_le_at_offset_0B_base *r7 = G(Rec_read_u16_le_at_offset_0B_base, in_r7);

    /* Only update the menu while status bit 0x40 is clear. */
    if (status.z) {
        status = call_rfu_testStatusFlags_rfu_linkMenuStateStep(RFU_STATUS_08);
        r3 = status.r3;

        if (!status.z) {
            /* Bit 0x08 set: show state 0x3C. */
            menu->unk_01 = LINK_MENU_STATE_3C;
        } else {
            call_rfu_checkLinkCancelPressed_803C330_result_rfu_linkMenuStateStep cancel =
                call_rfu_checkLinkCancelPressed_803C330_rfu_linkMenuStateStep();

            if (!cancel.z) {
                /* Cancel pressed: run the cancel handler, set action 0x20,
                 * then show state 0x3C. */
                call_sub_803C2A0_result_rfu_linkMenuStateStep sub = call_sub_803C2A0_rfu_linkMenuStateStep();
                r4 = sub.r4;
                menu = sub.r5;
                r6 = sub.r6;
                r7 = G(Rec_read_u16_le_at_offset_0B_base, sub.r7);
                r3 = call_rfu_orFlags_rfu_linkMenuStateStep(RFU_ACTION_20).r3;
                menu->unk_01 = LINK_MENU_STATE_3C;
            } else {
                /* No cancel: if status bit 0x10 is set, show state 0x44. */
                r4 = cancel.r4;
                menu = cancel.r5;
                r6 = cancel.r6;
                r7 = G(Rec_read_u16_le_at_offset_0B_base, cancel.r7);
                status = call_rfu_testStatusFlags_rfu_linkMenuStateStep(RFU_STATUS_10);
                r3 = status.r3;
                if (!status.z) {
                    menu->unk_01 = LINK_MENU_STATE_44;
                }
            }
        }
    }

    call_rfu_drawConnectedPlayerEntries(in_r2, r3, r4, menu, r6, r7,
                                        in_r8, in_r9, in_r11, in_r12);
    call_submenu_queueSlotIcons();
}

/* rfu_linkMenuStateStep (0x080493BC): r5 is the link menu struct. */
Next rfu_linkMenuStateStep(void) {
    link_menu_state_step(G(Rec_link_menu_state_step_menu, R5), R2, R4, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_refreshRfuAndSubmenuIfFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_refreshRfuAndSubmenuIfFlag(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_battle_refreshRfuAndSubmenuIfFlag;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_battle_refreshRfuAndSubmenuIfFlag call_rfu_drawConnectedPlayerEntries_battle_refreshRfuAndSubmenuIfFlag(u32 r2, u32 r3, u32 r4, Rec_refresh_rfu_and_submenu_if_flag_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_battle_refreshRfuAndSubmenuIfFlag){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result_battle_refreshRfuAndSubmenuIfFlag;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result_battle_refreshRfuAndSubmenuIfFlag call_submenu_queueSlotIcons_battle_refreshRfuAndSubmenuIfFlag(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result_battle_refreshRfuAndSubmenuIfFlag){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_refreshRfuAndSubmenuIfFlag (0x080493FE): if chatbox flag 0x80 is clear,
 * store 0x24 at r5+1, then redraw the connected-player entries and the submenu slot icons.
 *
 * The original leaves r0-r3 and the flags from submenu_queueSlotIcons, and the wrapper
 * call already leaves them in the machine state. The adapter therefore does not set
 * them, and the typed function returns nothing. */
static void refresh_rfu_and_submenu_if_flag(
        u32 r2, u32 r3, u32 r4, Rec_refresh_rfu_and_submenu_if_flag_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
        u32 r8, u32 r9, u32 r11, u32 r12) {
    /* The original branches past the store when Z is clear, so the store runs when Z is set. */
    if (call_chatbox_mask_eFlags2009F38_battle_refreshRfuAndSubmenuIfFlag(0x80))
        r5->unk_01 = 0x24;

    call_rfu_drawConnectedPlayerEntries_battle_refreshRfuAndSubmenuIfFlag(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
    call_submenu_queueSlotIcons_battle_refreshRfuAndSubmenuIfFlag();
}

/* Adapter. r0-r3 and the flags are the ones submenu_queueSlotIcons left behind,
 * so nothing needs to be written here. */
Next battle_refreshRfuAndSubmenuIfFlag(void) {
    refresh_rfu_and_submenu_if_flag(R2, R3, R4, G(Rec_refresh_rfu_and_submenu_if_flag_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_wirelessConnectStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; Rec_wirelessConnectStep_body_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r8, r9, r10, r11, r12; bool z, n, c, v; } call_rfu_dispatchRequest_result;
/* register form: generated wrapper: rfu_dispatchRequest has no typed C interface yet */
static inline call_rfu_dispatchRequest_result call_rfu_dispatchRequest(u32 r2, u32 r4, Rec_wirelessConnectStep_body_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_dispatchRequest);
    return (call_rfu_dispatchRequest_result){ R2, R3, R4, G(Rec_wirelessConnectStep_body_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; bool c, v; } call_rfu_isNotConnected_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: rfu_isNotConnected has no typed C interface yet */
static inline call_rfu_isNotConnected_result_rfu_wirelessConnectStep call_rfu_isNotConnected_rfu_wirelessConnectStep(void) {
    GUEST_CALL(rfu_isNotConnected);
    return (call_rfu_isNotConnected_result_rfu_wirelessConnectStep){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4; Rec_wirelessConnectStep_body_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_wirelessConnectStep call_chatbox_dispatchNetworkScript_803BB2C_rfu_wirelessConnectStep(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_wirelessConnectStep){ R2, R3, R4, G(Rec_wirelessConnectStep_body_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool z, n; } call_rfu_testStatusFlags_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: rfu_testStatusFlags has no typed C interface yet */
static inline call_rfu_testStatusFlags_result_rfu_wirelessConnectStep call_rfu_testStatusFlags_rfu_wirelessConnectStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_testStatusFlags);
    return (call_rfu_testStatusFlags_result_rfu_wirelessConnectStep){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4; Rec_wirelessConnectStep_body_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; bool z, n; } call_rfu_checkLinkCancelPressed_803C330_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: rfu_checkLinkCancelPressed_803C330 has no typed C interface yet */
static inline call_rfu_checkLinkCancelPressed_803C330_result_rfu_wirelessConnectStep call_rfu_checkLinkCancelPressed_803C330_rfu_wirelessConnectStep(void) {
    GUEST_CALL(rfu_checkLinkCancelPressed_803C330);
    return (call_rfu_checkLinkCancelPressed_803C330_result_rfu_wirelessConnectStep){ R4, G(Rec_wirelessConnectStep_body_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4; Rec_wirelessConnectStep_body_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; } call_sub_803C2A0_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: sub_803C2A0 has no typed C interface yet */
static inline call_sub_803C2A0_result_rfu_wirelessConnectStep call_sub_803C2A0_rfu_wirelessConnectStep(void) {
    GUEST_CALL(sub_803C2A0);
    return (call_sub_803C2A0_result_rfu_wirelessConnectStep){ R4, G(Rec_wirelessConnectStep_body_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7) };
}

typedef struct { u32 r3; } call_rfu_orFlags_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: rfu_orFlags has no typed C interface yet */
static inline call_rfu_orFlags_result_rfu_wirelessConnectStep call_rfu_orFlags_rfu_wirelessConnectStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_orFlags);
    return (call_rfu_orFlags_result_rfu_wirelessConnectStep){ R3 };
}

typedef struct { u32 r4; Rec_wirelessConnectStep_body_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r8, r9, r10, r11, r12; } call_submenu_resetCursor_result;
/* register form: generated wrapper: submenu_resetCursor has no typed C interface yet */
static inline call_submenu_resetCursor_result call_submenu_resetCursor(void) {
    GUEST_CALL(submenu_resetCursor);
    return (call_submenu_resetCursor_result){ R4, G(Rec_wirelessConnectStep_body_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4; Rec_wirelessConnectStep_body_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r8, r9, r10, r12; bool c, v; } call_rfu_initWirelessSession_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: rfu_initWirelessSession has no typed C interface yet */
static inline call_rfu_initWirelessSession_result_rfu_wirelessConnectStep call_rfu_initWirelessSession_rfu_wirelessConnectStep(u32 r8, u32 r9) {
    R8 = r8;
    R9 = r9;
    GUEST_CALL(rfu_initWirelessSession);
    return (call_rfu_initWirelessSession_result_rfu_wirelessConnectStep){ R2, R3, R4, G(Rec_wirelessConnectStep_body_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R10, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_rfu_wirelessConnectStep call_rfu_drawConnectedPlayerEntries_rfu_wirelessConnectStep(u32 r2, u32 r3, u32 r4, Rec_wirelessConnectStep_body_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_rfu_wirelessConnectStep){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result_rfu_wirelessConnectStep;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result_rfu_wirelessConnectStep call_submenu_queueSlotIcons_rfu_wirelessConnectStep(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result_rfu_wirelessConnectStep){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Connect-screen state values written to [r5+1] by rfu_wirelessConnectStep. */
#define CONNECT_STATE_NO_LINK        0x38  /* dispatch failed and no link: shows message 0xF */
#define CONNECT_STATE_DISCONNECTING  0x3C  /* link status lost or cancel pressed */
#define CONNECT_STATE_SESSION_READY  0x44  /* wireless session initialised */
#define CONNECT_STATUS_LINK_ACTIVE   8     /* status flag checked first */
#define CONNECT_STATUS_SESSION_READY 0x10  /* status flag checked before starting a session */
#define CONNECT_CANCEL_ORFLAG        0x20  /* flag set when the player cancels the link */
#define CONNECT_NO_LINK_MESSAGE      0xF   /* chatbox network script shown when not connected */

/* The original pops r4-r7 on exit, so the caller sees the entry values of these registers. */
typedef struct {
    u32 r4, r5, r6, r7;
} ConnectSavedRegs;

/* Polls the RFU, updates the connect state byte at r5+1, then redraws the player list and slot icons. */
static ConnectSavedRegs wirelessConnectStep_body(u32 r2, u32 r4, Rec_wirelessConnectStep_body_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                                 u32 r8, u32 r9, u32 r11, u32 r12) {
    ConnectSavedRegs saved = { r4, (u32)(uintptr_t)r5, r6, (u32)(uintptr_t)r7 };
    u32 r3;

    /* Dispatch the pending RFU request; Z set means the link is in the connected path. */
    call_rfu_dispatchRequest_result d =
        call_rfu_dispatchRequest(r2, r4, r5, r6, r7, r8, r9, r11, r12);
    r2 = d.r2; r3 = d.r3;
    r4 = d.r4; r5 = d.r5; r6 = d.r6; r7 = d.r7;
    r8 = d.r8; r9 = d.r9; r11 = d.r11; r12 = d.r12;

    if (!d.z) {
        /* Request failed: if there is no link, show the no-link message and set the state. */
        call_rfu_isNotConnected_result_rfu_wirelessConnectStep nc = call_rfu_isNotConnected_rfu_wirelessConnectStep();
        if (nc.r0 == 0) {
            call_chatbox_dispatchNetworkScript_803BB2C_result_rfu_wirelessConnectStep msg =
                call_chatbox_dispatchNetworkScript_803BB2C_rfu_wirelessConnectStep(CONNECT_NO_LINK_MESSAGE, r4, (u32)(uintptr_t)r5);
            r2 = msg.r2; r3 = msg.r3;
            r4 = msg.r4; r5 = msg.r5; r6 = msg.r6; r7 = msg.r7;
            r5->unk_01 = CONNECT_STATE_NO_LINK;
        }
    } else {
        /* Connected path: check the link status flag. */
        call_rfu_testStatusFlags_result_rfu_wirelessConnectStep status =
            call_rfu_testStatusFlags_rfu_wirelessConnectStep(CONNECT_STATUS_LINK_ACTIVE);
        r3 = status.r3;

        if (!status.z) {
            /* Status flag set: the link is being torn down. */
            r5->unk_01 = CONNECT_STATE_DISCONNECTING;
        } else {
            /* Status flag clear: see whether the player pressed cancel. */
            call_rfu_checkLinkCancelPressed_803C330_result_rfu_wirelessConnectStep cancel =
                call_rfu_checkLinkCancelPressed_803C330_rfu_wirelessConnectStep();
            r4 = cancel.r4; r5 = cancel.r5; r6 = cancel.r6; r7 = cancel.r7;

            if (!cancel.z) {
                /* Cancel pressed: clean up, flag it, and show the disconnecting state. */
                call_sub_803C2A0_result_rfu_wirelessConnectStep cleanup = call_sub_803C2A0_rfu_wirelessConnectStep();
                r4 = cleanup.r4; r5 = cleanup.r5; r6 = cleanup.r6; r7 = cleanup.r7;
                call_rfu_orFlags_rfu_wirelessConnectStep(CONNECT_CANCEL_ORFLAG);
                r5->unk_01 = CONNECT_STATE_DISCONNECTING;
            } else {
                /* No cancel: if the session-ready status flag is clear, start the session. */
                call_rfu_testStatusFlags_result_rfu_wirelessConnectStep ready =
                    call_rfu_testStatusFlags_rfu_wirelessConnectStep(CONNECT_STATUS_SESSION_READY);
                r3 = ready.r3;

                if (!ready.z) {
                    call_submenu_resetCursor_result cursor = call_submenu_resetCursor();
                    r4 = cursor.r4; r5 = cursor.r5; r6 = cursor.r6; r7 = cursor.r7;
                    r8 = cursor.r8; r9 = cursor.r9; r11 = cursor.r11; r12 = cursor.r12;

                    call_rfu_initWirelessSession_result_rfu_wirelessConnectStep session =
                        call_rfu_initWirelessSession_rfu_wirelessConnectStep(r8, r9);
                    r2 = session.r2; r3 = session.r3;
                    r4 = session.r4; r5 = session.r5; r6 = session.r6; r7 = session.r7;
                    r8 = session.r8; r9 = session.r9;

                    r5->unk_01 = CONNECT_STATE_SESSION_READY;
                }
            }
        }
    }

    /* Refresh the connected-player entries and the slot icons. */
    call_rfu_drawConnectedPlayerEntries_result_rfu_wirelessConnectStep draw =
        call_rfu_drawConnectedPlayerEntries_rfu_wirelessConnectStep(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
    r3 = draw.r3; r8 = draw.r8; r9 = draw.r9; r11 = draw.r11; r12 = draw.r12;

    call_submenu_queueSlotIcons_rfu_wirelessConnectStep();

    return saved;
}

/* rfu_wirelessConnectStep: r2 r4 r5 r6 r7 r8 r9 r11 r12 in; r4-r7 restored on exit */
Next rfu_wirelessConnectStep(void) {
    ConnectSavedRegs saved = wirelessConnectStep_body(R2, R4, G(Rec_wirelessConnectStep_body_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── sub_804946E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; Rec_link_session_step_sub_804946E_link_state *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80496B4_result_sub_804946E;
/* register form: generated wrapper: sub_80496B4 has no typed C interface yet */
static inline call_sub_80496B4_result_sub_804946E call_sub_80496B4_sub_804946E(u32 r2, u32 r4, Rec_link_session_step_sub_804946E_link_state *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_80496B4);
    return (call_sub_80496B4_result_sub_804946E){ R2, R3, R4, G(Rec_link_session_step_sub_804946E_link_state, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_804946E;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_804946E call_chatbox_mask_eFlags2009F38_sub_804946E(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_804946E){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void init_link_session_state_vars(void);
/* generated wrapper: rfu_initLinkSessionStateVars calls its typed function init_link_session_state_vars directly (C values, no guest registers) */
static inline void call_rfu_initLinkSessionStateVars_sub_804946E(void) {
    init_link_session_state_vars();
}

typedef struct { u32 r4; } call_sub_814695C_result_sub_804946E;
/* register form: generated wrapper: sub_814695C has no typed C interface yet */
static inline call_sub_814695C_result_sub_804946E call_sub_814695C_sub_804946E(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_814695C);
    return (call_sub_814695C_result_sub_804946E){ R4 };
}

/* register form: generated wrapper: sub_8049D7C has no typed C interface yet */
static inline u32 call_sub_8049D7C_sub_804946E(void) {
    GUEST_CALL(sub_8049D7C);
    return R0;
}

typedef struct { u32 r4; Rec_link_session_step_sub_804946E_link_state *r5; u32 r6; } call_sub_81469BC_result_sub_804946E;
/* register form: generated wrapper: sub_81469BC has no typed C interface yet */
static inline call_sub_81469BC_result_sub_804946E call_sub_81469BC_sub_804946E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_81469BC);
    return (call_sub_81469BC_result_sub_804946E){ R4, G(Rec_link_session_step_sub_804946E_link_state, R5), R6 };
}

typedef struct { u32 r4; Rec_link_session_step_sub_804946E_link_state *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; } call_e_refreshPackScreenNaviId_8132664_result_sub_804946E;
/* register form: generated wrapper: e_refreshPackScreenNaviId_8132664 has no typed C interface yet */
static inline call_e_refreshPackScreenNaviId_8132664_result_sub_804946E call_e_refreshPackScreenNaviId_8132664_sub_804946E(void) {
    GUEST_CALL(e_refreshPackScreenNaviId_8132664);
    return (call_e_refreshPackScreenNaviId_8132664_result_sub_804946E){ R4, G(Rec_link_session_step_sub_804946E_link_state, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7) };
}

typedef struct { u32 r0, r1, r2, r3, r4; Rec_link_session_step_sub_804946E_link_state *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r8, r12; bool c, v; } call_rfu_initLinkSession_result_sub_804946E;
/* register form: generated wrapper: rfu_initLinkSession has no typed C interface yet */
static inline call_rfu_initLinkSession_result_sub_804946E call_rfu_initLinkSession_sub_804946E(void) {
    GUEST_CALL(rfu_initLinkSession);
    return (call_rfu_initLinkSession_result_sub_804946E){ R0, R1, R2, R3, R4, G(Rec_link_session_step_sub_804946E_link_state, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_sub_803C320_result_sub_804946E;
/* register form: generated wrapper: sub_803C320 has no typed C interface yet */
static inline call_sub_803C320_result_sub_804946E call_sub_803C320_sub_804946E(void) {
    GUEST_CALL(sub_803C320);
    return (call_sub_803C320_result_sub_804946E){ R2 };
}

typedef struct { u32 r2, r3, r4; Rec_link_session_step_sub_804946E_link_state *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804946E;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804946E call_chatbox_dispatchNetworkScript_803BB2C_sub_804946E(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804946E){ R2, R3, R4, G(Rec_link_session_step_sub_804946E_link_state, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_sub_804946E;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_sub_804946E call_rfu_drawConnectedPlayerEntries_sub_804946E(u32 r2, u32 r3, u32 r4, Rec_link_session_step_sub_804946E_link_state *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_sub_804946E){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result_sub_804946E;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result_sub_804946E call_submenu_queueSlotIcons_sub_804946E(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result_sub_804946E){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Link-session step for the link menu. r2, r4, r6..r9, r11 and r12 are forwarded unchanged
 * to sub_80496B4, which gates the whole setup. link_state is the session object (the original
 * r5). Several callees return a new r5, so link_state is updated after each such call. */
static void link_session_step_sub_804946E(u32 r2, u32 r4, Rec_link_session_step_sub_804946E_link_state *link_state, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                              u32 r8, u32 r9, u32 r11, u32 r12)
{
    u32 r3;

    /* Gate: if sub_80496B4 sets Z, skip the session setup and go straight to the draws. */
    call_sub_80496B4_result_sub_804946E gate =
        call_sub_80496B4_sub_804946E(r2, r4, link_state, r6, r7, r8, r9, r11, r12);
    r2 = gate.r2;   r3 = gate.r3;   r4 = gate.r4;   link_state = gate.r5;
    r6 = gate.r6;   r7 = gate.r7;   r8 = gate.r8;   r9 = gate.r9;
    r11 = gate.r11; r12 = gate.r12;

    /* Chatbox flag 8 must also be clear before a session is started. */
    if (!gate.z && !call_chatbox_mask_eFlags2009F38_sub_804946E(8).z) {
        u32 timer;
        call_sub_81469BC_result_sub_804946E setup;
        call_e_refreshPackScreenNaviId_8132664_result_sub_804946E nav;
        call_rfu_initLinkSession_result_sub_804946E link;
        call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804946E msg;

        call_rfu_initLinkSessionStateVars_sub_804946E();
        r4 = call_sub_814695C_sub_804946E((u32)(uintptr_t)link_state + 0xF0).r4;

        timer = call_sub_8049D7C_sub_804946E();
        setup = call_sub_81469BC_sub_804946E((u32)(uintptr_t)link_state + 0x100, timer);
        r4 = setup.r4;  link_state = setup.r5;  r6 = setup.r6;

        nav = call_e_refreshPackScreenNaviId_8132664_sub_804946E();
        r4 = nav.r4;  link_state = nav.r5;  r6 = nav.r6;  r7 = nav.r7;

        link = call_rfu_initLinkSession_sub_804946E();
        r2 = link.r2;  r3 = link.r3;  r4 = link.r4;  link_state = link.r5;
        r6 = link.r6;  r7 = link.r7;  r8 = link.r8;  r12 = link.r12;

        if (link.r0 == 0) {
            /* No link yet: show message 0x13 and set the session state byte to 0x10. */
            r2 = call_sub_803C320_sub_804946E().r2;
            msg = call_chatbox_dispatchNetworkScript_803BB2C_sub_804946E(0x13, r4, (u32)(uintptr_t)link_state);
            r2 = msg.r2;  r3 = msg.r3;  r4 = msg.r4;  link_state = msg.r5;
            r6 = msg.r6;  r7 = msg.r7;
            link_state->unk_01 = 0x10;
        } else {
            /* Link is up: show message 0xA and set the session state byte to 0x18. */
            msg = call_chatbox_dispatchNetworkScript_803BB2C_sub_804946E(0xA, r4, (u32)(uintptr_t)link_state);
            r2 = msg.r2;  r3 = msg.r3;  r4 = msg.r4;  link_state = msg.r5;
            r6 = msg.r6;  r7 = msg.r7;
            link_state->unk_01 = 0x18;
        }
    }

    /* Every path converges here: refresh the connected-player list and the slot icons. */
    call_rfu_drawConnectedPlayerEntries_sub_804946E(r2, r3, r4, link_state, r6, r7, r8, r9, r11, r12);
    call_submenu_queueSlotIcons_sub_804946E();
}

/* sub_804946E: thin adapter. r10 (the toolkit) is not passed on. */
Next sub_804946E(void) {
    link_session_step_sub_804946E(R2, R4, G(Rec_link_session_step_sub_804946E_link_state, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_refreshConnectedPlayerDisplay_80494CA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_rfu_refreshConnectedPlayerDisplay_80494CA;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_rfu_refreshConnectedPlayerDisplay_80494CA call_rfu_drawConnectedPlayerEntries_rfu_refreshConnectedPlayerDisplay_80494CA(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_rfu_refreshConnectedPlayerDisplay_80494CA){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result_rfu_refreshConnectedPlayerDisplay_80494CA;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result_rfu_refreshConnectedPlayerDisplay_80494CA call_submenu_queueSlotIcons_rfu_refreshConnectedPlayerDisplay_80494CA(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result_rfu_refreshConnectedPlayerDisplay_80494CA){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Redraw the connected-player entries, then refresh the slot icons.
 * Both callees leave their results in the guest registers, so this
 * only forwards the entry registers and computes nothing itself. */
static void refresh_connected_player_display(u32 arg2, u32 arg3, u32 arg4, u32 arg5,
                                             u32 arg6, Rec_read_u16_le_at_offset_0B_base *arg7, u32 arg8, u32 arg9,
                                             u32 arg11, u32 arg12) {
    call_rfu_drawConnectedPlayerEntries_rfu_refreshConnectedPlayerDisplay_80494CA(arg2, arg3, arg4, arg5, arg6,
                                        arg7, arg8, arg9, arg11, arg12);
    call_submenu_queueSlotIcons_rfu_refreshConnectedPlayerDisplay_80494CA();
}

Next rfu_refreshConnectedPlayerDisplay_80494CA(void) {
    refresh_connected_player_display(R2, R3, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_80494D6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_81291D8_result;
/* register form: generated wrapper: sub_81291D8 has no typed C interface yet */
static inline call_sub_81291D8_result call_sub_81291D8(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_81291D8);
    return (call_sub_81291D8_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80494D6: a pass-through to sub_81291D8. The original saves r4-r7 and lr, calls
 * sub_81291D8, then restores them and returns. The callee leaves its results in
 * r0-r3, r8-r12 and the flags, and it does not touch r4-r7, so nothing needs copying here. */
static void forward_to_sub_81291D8(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7,
                                   u32 r8, u32 r9, u32 r11, u32 r12) {
    /* The callee's results stay in the registers and flags after the call. */
    call_sub_81291D8(r2, r3, r4, r6, r7, r8, r9, r11, r12);
}

/* sub_80494D6: passes its arguments straight through to sub_81291D8 and returns. */
Next sub_80494D6(void) {
    forward_to_sub_81291D8(R2, R3, R4, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── submenu_selectNetworkScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_rfu_testStatusFlags_result;
/* register form: generated wrapper: rfu_testStatusFlags has no typed C interface yet */
static inline call_rfu_testStatusFlags_result call_rfu_testStatusFlags(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_testStatusFlags);
    return (call_rfu_testStatusFlags_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

FlagByteRead read_eS200BC50_flag_byte(void);
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline bool call_test0x200bc50_0x5_813D60C_submenu_selectNetworkScript(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return result.value == 0;
}

typedef struct { u32 r2, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_submenu_selectNetworkScript;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_selectNetworkScript call_PlaySoundEffect_submenu_selectNetworkScript(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_selectNetworkScript){ R2, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6; Rec_read_u16_le_at_offset_0B_base *r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_submenu_selectNetworkScript;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_submenu_selectNetworkScript call_chatbox_dispatchNetworkScript_803BB2C_submenu_selectNetworkScript(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_submenu_selectNetworkScript){ R2, R3, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; } call_clearStatusBits_result;
/* register form: generated wrapper: clearStatusBits has no typed C interface yet */
static inline call_clearStatusBits_result call_clearStatusBits(u32 r0) {
    R0 = r0;
    GUEST_CALL(clearStatusBits);
    return (call_clearStatusBits_result){ R3 };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_submenu_selectNetworkScript;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_submenu_selectNetworkScript call_rfu_drawConnectedPlayerEntries_submenu_selectNetworkScript(u32 r2, u32 r3, u32 r4, Rec_refresh_rfu_and_submenu_if_flag_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_submenu_selectNetworkScript){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void queue_all_slot_icons(void);
/* generated wrapper: submenu_queueSlotIcons calls its typed function queue_all_slot_icons directly (C values, no guest registers) */
static inline void call_submenu_queueSlotIcons_submenu_selectNetworkScript(void) {
    queue_all_slot_icons();
}

/* Redraw the connected-player list and queue the slot icons. Shared tail of every path. */
static void redraw_connected_players(u32 r2, u32 r3, u32 r4, Rec_refresh_rfu_and_submenu_if_flag_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                     u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_drawConnectedPlayerEntries_submenu_selectNetworkScript(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
    call_submenu_queueSlotIcons_submenu_selectNetworkScript();
}

/* Network-script selection for the submenu. menu_ptr is the submenu state struct;
 * its byte at +1 holds the submenu state. */
static void submenu_select_network_script_body(u32 r2, u32 r4, Rec_refresh_rfu_and_submenu_if_flag_r5 *menu_ptr, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                               u32 r8, u32 r9, u32 r11, u32 r12) {
    call_rfu_testStatusFlags_result link_status = call_rfu_testStatusFlags(0x10);

    if (!link_status.z) {
        /* Flag 0x10 is set: clear the status bits and show the idle state (0x44). */
        call_clearStatusBits_result cleared = call_clearStatusBits(0x10 << 4);
        menu_ptr->unk_01 = 0x44;
        redraw_connected_players(r2, cleared.r3, r4, menu_ptr, r6, r7, r8, r9, r11, r12);
        return;
    }

    bool menu_test = call_test0x200bc50_0x5_813D60C_submenu_selectNetworkScript();
    if (!menu_test) {
        /* Nonzero test result: nothing to select, just redraw. */
        redraw_connected_players(r2, link_status.r3, r4, menu_ptr, r6, r7, r8, r9, r11, r12);
        return;
    }

    /* Play the exit sound, then pick the script:
     * flag 0x80 -> script 0xF; else flag 0x20 -> script 0x10; else script 0x11. */
    call_PlaySoundEffect_result_submenu_selectNetworkScript sound = call_PlaySoundEffect_submenu_selectNetworkScript(SOUND_EXIT_SUBMENU, r2);
    u32 script_id = 0xF;
    call_rfu_testStatusFlags_result flag_80 = call_rfu_testStatusFlags(0x80);
    if (flag_80.z) {
        script_id = 0x10;
        call_rfu_testStatusFlags_result flag_20 = call_rfu_testStatusFlags(0x20);
        if (flag_20.z)
            script_id = 0x11;
    }

    /* Run the chosen network script, mark the submenu state (0x40), then redraw. */
    call_chatbox_dispatchNetworkScript_803BB2C_result_submenu_selectNetworkScript dispatch =
        call_chatbox_dispatchNetworkScript_803BB2C_submenu_selectNetworkScript(script_id, script_id, sound.r5);
    ST8(dispatch.r5 + 1, 0x40);
    redraw_connected_players(dispatch.r2, dispatch.r3, dispatch.r4, G(Rec_refresh_rfu_and_submenu_if_flag_r5, dispatch.r5),
                             dispatch.r6, dispatch.r7, r8, r9, r11, r12);
}

Next submenu_selectNetworkScript(void) {
    /* The original pushes r4-r7 and pops them on return; the calls clobber them, so restore. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    submenu_select_network_script_body(R2, R4, G(Rec_refresh_rfu_and_submenu_if_flag_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_804952C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_804952C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void init_link_session_state_vars(void);
/* generated wrapper: rfu_initLinkSessionStateVars calls its typed function init_link_session_state_vars directly (C values, no guest registers) */
static inline void call_rfu_initLinkSessionStateVars_sub_804952C(void) {
    init_link_session_state_vars();
}

typedef struct { u32 r4; } call_sub_814695C_result_sub_804952C;
/* register form: generated wrapper: sub_814695C has no typed C interface yet */
static inline call_sub_814695C_result_sub_804952C call_sub_814695C_sub_804952C(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_814695C);
    return (call_sub_814695C_result_sub_804952C){ R4 };
}

u16 read_word_2001800_halfword(void);
/* generated wrapper: sub_8049D7C calls its typed function read_word_2001800_halfword directly (C values, no guest registers) */
static inline u32 call_sub_8049D7C_sub_804952C(void) {
    return read_word_2001800_halfword();
}

typedef struct { u32 r4, r5, r6; } call_sub_81469BC_result_sub_804952C;
/* register form: generated wrapper: sub_81469BC has no typed C interface yet */
static inline call_sub_81469BC_result_sub_804952C call_sub_81469BC_sub_804952C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_81469BC);
    return (call_sub_81469BC_result_sub_804952C){ R4, R5, R6 };
}

void refresh_pack_screen_navi_id(void);
/* generated wrapper: e_refreshPackScreenNaviId_8132664 calls its typed function refresh_pack_screen_navi_id directly (C values, no guest registers) */
static inline void call_e_refreshPackScreenNaviId_8132664_sub_804952C(void) {
    refresh_pack_screen_navi_id();
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r12; bool c, v; } call_rfu_initLinkSession_result_sub_804952C;
/* register form: generated wrapper: rfu_initLinkSession has no typed C interface yet */
static inline call_rfu_initLinkSession_result_sub_804952C call_rfu_initLinkSession_sub_804952C(void) {
    GUEST_CALL(rfu_initLinkSession);
    return (call_rfu_initLinkSession_result_sub_804952C){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_sub_803C320_result_sub_804952C;
/* register form: generated wrapper: sub_803C320 has no typed C interface yet */
static inline call_sub_803C320_result_sub_804952C call_sub_803C320_sub_804952C(void) {
    GUEST_CALL(sub_803C320);
    return (call_sub_803C320_result_sub_804952C){ R2 };
}

typedef struct { u32 r2, r3, r4; Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C_r5 *r5; u32 r6, r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C call_chatbox_dispatchNetworkScript_803BB2C_sub_804952C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C){ R2, R3, R4, G(Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_drawConnectedPlayerEntries_result_sub_804952C;
/* register form: generated wrapper: rfu_drawConnectedPlayerEntries has no typed C interface yet */
static inline call_rfu_drawConnectedPlayerEntries_result_sub_804952C call_rfu_drawConnectedPlayerEntries_sub_804952C(u32 r2, u32 r3, u32 r4, Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C_r5 *r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_drawConnectedPlayerEntries);
    return (call_rfu_drawConnectedPlayerEntries_result_sub_804952C){ R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_queueSlotIcons_result_sub_804952C;
/* register form: generated wrapper: submenu_queueSlotIcons has no typed C interface yet */
static inline call_submenu_queueSlotIcons_result_sub_804952C call_submenu_queueSlotIcons_sub_804952C(void) {
    GUEST_CALL(submenu_queueSlotIcons);
    return (call_submenu_queueSlotIcons_result_sub_804952C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Guest registers the final draw pass reads: r2-r9, r11, r12 (r10 is the toolkit). */
typedef struct {
    u32 r2, r3, r4; Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C_r5 *r5; u32 r6; Rec_read_u16_le_at_offset_0B_base *r7; u32 r8, r9, r11, r12;
} LinkRegs;

/* Set up the link session when the chat mask flag (bit 8) is clear, then redraw the
 * connected-player list and slot icons. The draw pass receives the register values the
 * original would have left behind on each path. */
static void link_session_setup(LinkRegs regs) {
    LinkRegs out = regs;
    u32 link_state = (u32)(uintptr_t)regs.r5;

    if (!call_chatbox_mask_eFlags2009F38_sub_804952C(8)) {
        call_rfu_initLinkSessionStateVars_sub_804952C();
        call_sub_814695C_sub_804952C(link_state + 0xF0);

        u32 seed = call_sub_8049D7C_sub_804952C();
        call_sub_81469BC_sub_804952C(link_state + 0x100, seed);
        call_e_refreshPackScreenNaviId_8132664_sub_804952C();

        call_rfu_initLinkSession_result_sub_804952C session = call_rfu_initLinkSession_sub_804952C();
        call_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C dispatch;

        if (session.r0 == 0) {
            /* Session came up: announce it and mark the state as 0x10. */
            call_sub_803C320_sub_804952C();
            dispatch = call_chatbox_dispatchNetworkScript_803BB2C_sub_804952C(0x13, session.r4, session.r5);
            dispatch.r5->unk_01 = 0x10;
        } else {
            /* Session failed: announce the failure and mark the state as 0x18. */
            dispatch = call_chatbox_dispatchNetworkScript_803BB2C_sub_804952C(0xA, session.r4, session.r5);
            dispatch.r5->unk_01 = 0x18;
        }

        /* The dispatch and session calls changed these registers. */
        out.r2 = dispatch.r2;
        out.r3 = dispatch.r3;
        out.r4 = dispatch.r4;
        out.r5 = dispatch.r5;
        out.r6 = dispatch.r6;
        out.r7 = G(Rec_read_u16_le_at_offset_0B_base, dispatch.r7);
        out.r8 = session.r8;
        out.r12 = session.r12;
    }

    call_rfu_drawConnectedPlayerEntries_sub_804952C(out.r2, out.r3, out.r4, out.r5, out.r6, out.r7,
                                        out.r8, out.r9, out.r11, out.r12);
    call_submenu_queueSlotIcons_sub_804952C();
}

/* sub_804952C: push {r4-r7,lr} ... pop {r4-r7,pc}
 * The callees change r4-r7, so the original's pop values are restored here. */
Next sub_804952C(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    link_session_setup((LinkRegs){R2, R3, R4, G(Rec_chatbox_dispatchNetworkScript_803BB2C_result_sub_804952C_r5, R5), R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12});
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── sub_8049582 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; SubMenu *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8049704_result;
/* register form: generated wrapper: sub_8049704 has no typed C interface yet */
static inline call_sub_8049704_result call_sub_8049704(u32 r2, u32 r4, SubMenu *r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_8049704);
    return (call_sub_8049704_result){ R2, R3, R4, G(SubMenu, R5), R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_sub_8049582;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8049582 call_SetScreenFade_sub_8049582(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8049582){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_8049582;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_8049582 call_battle_stepFrame_sub_8049582(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_8049582){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle frame step: run the battle-state check (sub_8049704). If it leaves Z clear,
 * start a screen fade (SetScreenFade(0x0C, 0x10)) and set the byte at r5+1 to 0x50.
 * Then advance the battle by one frame. The registers used by the frame step are the
 * ones the last callee left behind, so they are tracked in locals. */
static void battle_check_fade_and_step(u32 r2, u32 r4, SubMenu *r5, u32 r6, u32 r7,
                                       u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 r3;
    call_sub_8049704_result check = call_sub_8049704(r2, r4, r5, r6, r7, r8, r9, r11, r12);

    /* Continue with the registers as the check left them */
    r2 = check.r2;  r3 = check.r3;  r4 = check.r4;  r5 = check.r5;
    r6 = check.r6;  r7 = check.r7;  r8 = check.r8;  r9 = check.r9;
    r11 = check.r11; r12 = check.r12;

    if (!check.z) {
        /* Check reported a change: fade the screen and mark the fade on the object at r5 */
        call_SetScreenFade_result_sub_8049582 fade = call_SetScreenFade_sub_8049582(0x0C, 0x10);
        r2 = fade.r2;
        r3 = fade.r3;
        r5 = fade.r5;
        r5->JumpOffset01 = 0x50;
    }

    call_battle_stepFrame_sub_8049582(r2, r3, r4, (u32)(uintptr_t)r5, r6, r7, r8, r9, r11, r12);
}

/* sub_8049582: r2 r4 r5 r6 r7 r8 r9 r11 r12 in; battle_stepFrame's results are left in place. */
Next sub_8049582(void) {
    battle_check_fade_and_step(R2, R4, G(SubMenu, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_waitFadeThenLoadGraphics_804959C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_waitFadeThenLoadGraphics_804959C;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_waitFadeThenLoadGraphics_804959C call_IsScreenFadeActive_battle_waitFadeThenLoadGraphics_804959C(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_waitFadeThenLoadGraphics_804959C){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; } call_copyMemory_8001850_result_battle_waitFadeThenLoadGraphics_804959C;
/* register form: generated wrapper: copyMemory_8001850 has no typed C interface yet */
static inline call_copyMemory_8001850_result_battle_waitFadeThenLoadGraphics_804959C call_copyMemory_8001850_battle_waitFadeThenLoadGraphics_804959C(void) {
    GUEST_CALL(copyMemory_8001850);
    return (call_copyMemory_8001850_result_battle_waitFadeThenLoadGraphics_804959C){ R2, R3 };
}

u32 battle_resetStateAndSetMainJump(void);
/* generated wrapper: battle_resetStateAndSetMainJump_803CCC0 calls its typed function battle_resetStateAndSetMainJump directly (C values, no guest registers) */
static inline void call_battle_resetStateAndSetMainJump_803CCC0(void) {
    battle_resetStateAndSetMainJump();
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_battle_waitFadeThenLoadGraphics_804959C;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_battle_waitFadeThenLoadGraphics_804959C call_battle_stepFrame_battle_waitFadeThenLoadGraphics_804959C(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_battle_waitFadeThenLoadGraphics_804959C){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Wait for the screen fade to finish, then load the battle graphics.
 * While a fade is running (Z clear), copy memory and reset the battle state.
 * Once the fade is done (Z set), run one battle frame instead.
 * The callees leave r0-r3, r8-r12 and the flags in the guest registers. */
static void wait_fade_then_load_graphics(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                         u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    if (call_IsScreenFadeActive_battle_waitFadeThenLoadGraphics_804959C().z) {
        /* Fade finished: keep the battle running for one frame. */
        call_battle_stepFrame_battle_waitFadeThenLoadGraphics_804959C(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
        return;
    }
    /* Fade still running: load the graphics and reset the battle state. */
    call_copyMemory_8001850_battle_waitFadeThenLoadGraphics_804959C();
    call_battle_resetStateAndSetMainJump_803CCC0();
}

/* 0804959C: bl IsScreenFadeActive; beq -> battle_stepFrame, else copy + reset. */
Next battle_waitFadeThenLoadGraphics_804959C(void) {
    wait_fade_then_load_graphics(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_startFadeAndSetState58_80495B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80496B4_result;
/* register form: generated wrapper: sub_80496B4 has no typed C interface yet */
static inline call_sub_80496B4_result call_sub_80496B4(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_80496B4);
    return (call_sub_80496B4_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_battle_startFadeAndSetState58_80495B4;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_startFadeAndSetState58_80495B4 call_SetScreenFade_battle_startFadeAndSetState58_80495B4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_startFadeAndSetState58_80495B4){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_battle_startFadeAndSetState58_80495B4;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_battle_startFadeAndSetState58_80495B4 call_battle_stepFrame_battle_startFadeAndSetState58_80495B4(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_battle_startFadeAndSetState58_80495B4){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80496B4 returns Z set when no fade is needed. Otherwise start the screen
 * fade, mark the object in r5 with state 0x58, then run one battle frame. */
static void start_fade_and_step_frame(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                      u32 r8, u32 r9, u32 r11, u32 r12)
{
    call_sub_80496B4_result ready = call_sub_80496B4(r2, r4, r5, r6, r7, r8, r9, r11, r12);

    /* Registers passed on to the frame step; they are overwritten if the fade runs. */
    u32 next_r2 = ready.r2;
    u32 next_r3 = ready.r3;
    SubMenu *next_r5 = G(SubMenu, ready.r5);

    if (!ready.z) {
        call_SetScreenFade_result_battle_startFadeAndSetState58_80495B4 fade = call_SetScreenFade_battle_startFadeAndSetState58_80495B4(0xC, 0x10);
        next_r2 = fade.r2;
        next_r3 = fade.r3;
        next_r5 = fade.r5;
        /* Object state byte (offset 1 from the object pointer in r5) = 0x58 */
        next_r5->JumpOffset01 = 0x58;
    }

    call_battle_stepFrame_battle_startFadeAndSetState58_80495B4(next_r2, next_r3, ready.r4, (u32)(uintptr_t)next_r5, ready.r6, ready.r7,
                          ready.r8, ready.r9, ready.r11, ready.r12);
}

Next battle_startFadeAndSetState58_80495B4(void) {
    start_fade_and_step_frame(R2, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sprite_loadTilesDuringFadeOrRun ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sprite_loadTilesDuringFadeOrRun;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sprite_loadTilesDuringFadeOrRun call_IsScreenFadeActive_sprite_loadTilesDuringFadeOrRun(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sprite_loadTilesDuringFadeOrRun){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_sprite_loadTilesDuringFadeOrRun(void) {
    copy_init_data_blocks();
}

u32 set_main_state_1c_with_arg(u32 argument, u32 *state_index_ptr);
/* generated wrapper: t1_setMainState1cWithArg calls its typed function set_main_state_1c_with_arg directly (C values, no guest registers) */
static inline void call_t1_setMainState1cWithArg_sprite_loadTilesDuringFadeOrRun(u32 argument) {
    u32 state_index_ptr;
    set_main_state_1c_with_arg(argument, &state_index_ptr);
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sprite_loadTilesDuringFadeOrRun;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sprite_loadTilesDuringFadeOrRun call_battle_stepFrame_sprite_loadTilesDuringFadeOrRun(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sprite_loadTilesDuringFadeOrRun){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_loadTilesDuringFadeOrRun: while the screen fade is still running, copy the
 * tile data and switch to the state that follows the fade. Otherwise run one battle frame.
 * Result registers and flags are whatever the last callee left behind. */
static void load_tiles_or_run_frame(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7,
                                    u32 r8, u32 r9, u32 r11, u32 r12) {
    /* Z is set when no fade is running: then only the battle frame is stepped. */
    if (call_IsScreenFadeActive_sprite_loadTilesDuringFadeOrRun().z) {
        call_battle_stepFrame_sprite_loadTilesDuringFadeOrRun(r2, r3, r4, r5, r6, r7, r8, r9, r11, r12);
        return;
    }
    call_copyMemory_8001850_sprite_loadTilesDuringFadeOrRun();
    call_t1_setMainState1cWithArg_sprite_loadTilesDuringFadeOrRun(A_game_resetStateAndSetMode_8039570 + 1);
}

/* sprite_loadTilesDuringFadeOrRun (080495CE): no results of its own; the callee's registers and flags stand. */
Next sprite_loadTilesDuringFadeOrRun(void) {
    load_tiles_or_run_frame(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_startFadeAndSetState60_80495EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80496B4_result_battle_startFadeAndSetState60_80495EC;
/* register form: generated wrapper: sub_80496B4 has no typed C interface yet */
static inline call_sub_80496B4_result_battle_startFadeAndSetState60_80495EC call_sub_80496B4_battle_startFadeAndSetState60_80495EC(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_80496B4);
    return (call_sub_80496B4_result_battle_startFadeAndSetState60_80495EC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_battle_startFadeAndSetState60_80495EC;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_startFadeAndSetState60_80495EC call_SetScreenFade_battle_startFadeAndSetState60_80495EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_startFadeAndSetState60_80495EC){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_battle_startFadeAndSetState60_80495EC;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_battle_startFadeAndSetState60_80495EC call_battle_stepFrame_battle_startFadeAndSetState60_80495EC(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_battle_startFadeAndSetState60_80495EC){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_startFadeAndSetState60: if sub_80496B4 reports Z clear, fade the screen out
 * (SetScreenFade(0xC, 0x10)) and set the state byte at r5+1 to 0x60. Then run one battle frame. */
static void battle_startFadeAndSetState60(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                          u32 r8, u32 r9, u32 r11, u32 r12) {
    call_sub_80496B4_result_battle_startFadeAndSetState60_80495EC check =
        call_sub_80496B4_battle_startFadeAndSetState60_80495EC(r2, r4, r5, r6, r7, r8, r9, r11, r12);

    /* Values the next call takes: the callee's results, unless the fade ran. */
    u32 frame_r2 = check.r2;
    u32 frame_r3 = check.r3;
    SubMenu *frame_r5 = G(SubMenu, check.r5);

    if (!check.z) {
        call_SetScreenFade_result_battle_startFadeAndSetState60_80495EC fade = call_SetScreenFade_battle_startFadeAndSetState60_80495EC(0xC, 0x10);
        frame_r2 = fade.r2;
        frame_r3 = fade.r3;
        frame_r5 = fade.r5;
        frame_r5->JumpOffset01 = 0x60;
    }

    call_battle_stepFrame_battle_startFadeAndSetState60_80495EC(frame_r2, frame_r3, check.r4, (u32)(uintptr_t)frame_r5, check.r6, check.r7,
                          check.r8, check.r9, check.r11, check.r12);
}

/* sub_80495EC: r2 r4 r5 r6 r7 r8 r9 r11 r12 -> (flags and registers left by battle_stepFrame) */
Next battle_startFadeAndSetState60_80495EC(void) {
    battle_startFadeAndSetState60(R2, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_8049606 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_8049606;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_8049606 call_IsScreenFadeActive_sub_8049606(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_8049606){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_8049606;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_8049606 call_battle_stepFrame_sub_8049606(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_8049606){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fade-aware battle frame step (sub_8049606). If a screen fade is active, writes
 * the fade record at the buffer r5 points to (4 at [r5], 0 at [r5+1]), then runs
 * one battle frame. battle_stepFrame's results and flags are left in the registers
 * by its wrapper, so nothing is returned here. */
static void step_battle_frame_with_fade_sub_8049606(u32 r2, u32 r3, u32 r4, Rec_step_battle_frame_with_fade_sub_8049606_r5 *r5, u32 r6, u32 r7,
                                        u32 r8, u32 r9, u32 r11, u32 r12) {
    if (!call_IsScreenFadeActive_sub_8049606().z) {   /* IsScreenFadeActive: Z clear when a fade is active */
        r5->unk_00 = 4;
        r5->unk_01 = 0;
    }
    call_battle_stepFrame_sub_8049606(r2, r3, r4, (u32)(uintptr_t)r5, r6, r7, r8, r9, r11, r12);
}

/* sub_8049606(r2..r12, lr): the adapter passes the guest registers through unchanged. */
Next sub_8049606(void) {
    step_battle_frame_with_fade_sub_8049606(R2, R3, R4, G(Rec_step_battle_frame_with_fade_sub_8049606_r5, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_804961C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80496B4_result_sub_804961C;
/* register form: generated wrapper: sub_80496B4 has no typed C interface yet */
static inline call_sub_80496B4_result_sub_804961C call_sub_80496B4_sub_804961C(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_80496B4);
    return (call_sub_80496B4_result_sub_804961C){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_sub_804961C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_804961C call_SetScreenFade_sub_804961C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_804961C){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_804961C;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_804961C call_battle_stepFrame_sub_804961C(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_804961C){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_804961C: run sub_80496B4 as a check. If its Z flag is clear, start the
 * screen fade (SetScreenFade(12, 16)) and set the fade byte at [r5 + 1] to 0x68.
 * Then advance one battle frame in every case. */
static void battle_frame_with_fade_check_sub_804961C(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                         u32 r8, u32 r9, u32 r11, u32 r12) {
    call_sub_80496B4_result_sub_804961C check = call_sub_80496B4_sub_804961C(r2, r4, r5, r6, r7, r8, r9, r11, r12);

    /* Registers the frame step receives. The fade call overwrites r2, r3 and r5. */
    u32 stepR2 = check.r2;
    u32 stepR3 = check.r3;
    u32 stepR5 = check.r5;

    if (!check.z) {
        call_SetScreenFade_result_sub_804961C fade = call_SetScreenFade_sub_804961C(12, 16);
        /* The byte store uses r5 as left by SetScreenFade. */
        fade.r5->JumpOffset01 = 0x68;
        stepR2 = fade.r2;
        stepR3 = fade.r3;
        stepR5 = (u32)(uintptr_t)fade.r5;
    }

    call_battle_stepFrame_sub_804961C(stepR2, stepR3, check.r4, stepR5, check.r6, check.r7,
                          check.r8, check.r9, check.r11, check.r12);
}

/* sub_804961C: r2, r4-r9, r11, r12 in; flags and r0-r3 come from battle_stepFrame. */
Next sub_804961C(void) {
    battle_frame_with_fade_check_sub_804961C(R2, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_8049636 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_8049636;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_8049636 call_IsScreenFadeActive_sub_8049636(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_8049636){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_stepFrame_result_sub_8049636;
/* register form: generated wrapper: battle_stepFrame has no typed C interface yet */
static inline call_battle_stepFrame_result_sub_8049636 call_battle_stepFrame_sub_8049636(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_stepFrame);
    return (call_battle_stepFrame_result_sub_8049636){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frame step gated on screen fade: while a fade is running, flag the fade state
 * in the byte pair at r5 (4, then 0), then run one battle frame. The fade check
 * takes the Z flag; the original branches past the stores when Z is set. */
static void fade_gated_frame_step(u32 r2, u32 r4, Rec_fade_gated_frame_step_r5 *r5, u32 r6, u32 r7,
                                  u32 r8, u32 r9, u32 r11, u32 r12) {
    call_IsScreenFadeActive_result_sub_8049636 fade = call_IsScreenFadeActive_sub_8049636();

    if (!fade.z) {
        r5->unk_00 = 4;
        r5->unk_01 = 0;
    }

    /* battle_stepFrame reads r3 as left by IsScreenFadeActive */
    call_battle_stepFrame_sub_8049636(r2, fade.r3, r4, (u32)(uintptr_t)r5, r6, r7, r8, r9, r11, r12);
}

/* sub_8049636: thin adapter. Results and flags are left by the battle_stepFrame wrapper. */
Next sub_8049636(void) {
    fade_gated_frame_step(R2, R4, G(Rec_fade_gated_frame_step_r5, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_stepLinkStateAndCheckDone_804964C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; Rec_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C_r5 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C call_dispatch_803C620_rfu_stepLinkStateAndCheckDone_804964C(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C){ R0, R1, R2, R3, G(Rec_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C_r5, R5), R6, R7, R8, R9, R10, R11, R12 };
}

void set_rfu_state_ended(void);
/* generated wrapper: rfu_setStateEnded calls its typed function set_rfu_state_ended directly (C values, no guest registers) */
static inline void call_rfu_setStateEnded_rfu_stepLinkStateAndCheckDone_804964C(void) {
    set_rfu_state_ended();
}

/* register form: generated wrapper: sub_8147F98 has no typed C interface yet */
static inline void call_sub_8147F98_rfu_stepLinkStateAndCheckDone_804964C(void) {
    GUEST_CALL(sub_8147F98);
}

/* Step the RFU link state machine once. The step is done when dispatch returns
 * a nonzero state with r1 clear. Then mark the RFU state ended, store the
 * per-state byte from the table at dword_804967C into the link struct at
 * [r5 + 1], and run the post-step hook. Otherwise run only the hook.
 * Callers see no result; the original's r0 return value is clobbered. */
static void rfu_step_link_state_and_check_done(u32 a2, u32 a4, u32 a5, u32 a6,
                                               u32 a8, u32 a9, u32 a11, u32 a12) {
    call_dispatch_803C620_result_rfu_stepLinkStateAndCheckDone_804964C step =
        call_dispatch_803C620_rfu_stepLinkStateAndCheckDone_804964C(a2, a4, a5, a6, a8, a9, a11, a12);

    u32 link_state = step.r0;
    bool step_done = (step.r1 == 0) && (step.r0 != 0);

    if (!step_done) {
        call_sub_8147F98_rfu_stepLinkStateAndCheckDone_804964C();
        return;
    }

    call_rfu_setStateEnded_rfu_stepLinkStateAndCheckDone_804964C();

    /* r5 is whatever dispatch left in it, as the original uses it here. */
    u8 next_byte = dword_804967C[link_state];
    step.r5->unk_01 = next_byte;
    call_sub_8147F98_rfu_stepLinkStateAndCheckDone_804964C();
}

Next rfu_stepLinkStateAndCheckDone_804964C(void) {
    rfu_step_link_state_and_check_done(R2, R4, R5, R6, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_dispatchRequest ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; Rec_dispatch_803C620_result_rfu_dispatchRequest_r5 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_dispatch_803C620_result_rfu_dispatchRequest;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_rfu_dispatchRequest call_dispatch_803C620_rfu_dispatchRequest(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_rfu_dispatchRequest){ R0, R1, R3, G(Rec_dispatch_803C620_result_rfu_dispatchRequest_r5, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_rfu_setStateEnded_result_rfu_dispatchRequest;
/* register form: generated wrapper: rfu_setStateEnded has no typed C interface yet */
static inline call_rfu_setStateEnded_result_rfu_dispatchRequest call_rfu_setStateEnded_rfu_dispatchRequest(void) {
    GUEST_CALL(rfu_setStateEnded);
    return (call_rfu_setStateEnded_result_rfu_dispatchRequest){ R1, R2 };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_tickConnectionState_8148224_result;
/* register form: generated wrapper: rfu_tickConnectionState_8148224 has no typed C interface yet */
static inline call_rfu_tickConnectionState_8148224_result call_rfu_tickConnectionState_8148224(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_tickConnectionState_8148224);
    return (call_rfu_tickConnectionState_8148224_result){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Jump into a handler whose guest code address was read from the dispatch table.
 * The handler is reached only through this helper, so its register effects are
 * not modelled here: the code after it uses the values the dispatch call returned. */
static void call_dispatch_handler(u32 handler_addr) {
    /* register form: indirect call through a code address (mov lr, pc; bx rN) */
    GUEST_CALL_ADDR(handler_addr);
}

/* Handle one RFU request. The dispatch returns a request code (r0) and a
 * failure flag (r1). On success the request's table entry supplies a status
 * byte, written to the request block at +1, and a handler to run. Returns 1 if
 * the request was handled, else 0. In both cases the connection state is ticked. */
static u32 rfu_dispatch_request(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_dispatch_803C620_result_rfu_dispatchRequest d = call_dispatch_803C620_rfu_dispatchRequest(r2, r4, r5, r6, r8, r9, r11, r12);

    /* Failure: a set flag or a zero request skips dispatching. */
    if (d.r1 != 0 || d.r0 == 0) {
        call_rfu_tickConnectionState_8148224(d.r0, (u32)(uintptr_t)d.r5, d.r6, d.r7, d.r8, d.r9, d.r11, d.r12);
        return 0;
    }

    call_rfu_setStateEnded_rfu_dispatchRequest();

    /* Each table entry is 8 bytes: { status byte, handler code address }. */
    {
        u32 slot = d.r0 << 3;
        Rec_rfu_dispatch_request_entry *entry = G(Rec_rfu_dispatch_request_entry, A_dword_80496EC + slot);

        d.r5->unk_01 = entry->unk_00;
        call_dispatch_handler(entry->unk_04);

        call_rfu_tickConnectionState_8148224(slot, (u32)(uintptr_t)d.r5, d.r6, d.r7, d.r8, d.r9, d.r11, d.r12);
    }
    return 1;
}

/* rfu_dispatchRequest: 08049680-080496B4 THUMB, bn6f asm03_2.s:5842 */
Next rfu_dispatchRequest(void) {
    /* push {r4-r7,lr} / pop {r4-r7,pc}: the callee-saved registers come back unchanged. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = rfu_dispatch_request(R2, R4, R5, R6, R8, R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80496B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; Rec_dispatch_803C620_result_sub_80496B4_r5 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_dispatch_803C620_result_sub_80496B4;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_sub_80496B4 call_dispatch_803C620_sub_80496B4(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_sub_80496B4){ R0, R1, R2, R3, G(Rec_dispatch_803C620_result_sub_80496B4_r5, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; bool z, n; } call_test0x200bc50_0x5_813D60C_result;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_tickConnectionState_8148224_result_sub_80496B4;
/* register form: generated wrapper: rfu_tickConnectionState_8148224 has no typed C interface yet */
static inline call_rfu_tickConnectionState_8148224_result_sub_80496B4 call_rfu_tickConnectionState_8148224_sub_80496B4(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_tickConnectionState_8148224);
    return (call_rfu_tickConnectionState_8148224_result_sub_80496B4){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_80496B4: 080496B4-08049704 THUMB, bn6f asm03_2.s:5871.
 * Connection-state step. Asks dispatch_803C620 for a state. If dispatch reports busy, or the
 * state is not 1 and the test fails, the RFU connection state is ticked and the step returns 0.
 * State 1 stores a flag byte, runs its table handler, then ticks. Otherwise the step claims
 * the frame and returns 1. r4..r7 are preserved: they are passed in and returned unchanged. */

/* Table of {flag byte, handler code address} pairs, 8 bytes per state. */
#define CONN_STATE_TABLE A_dword_80496EC

/* Result of the step: the return value in r0, plus the preserved r4..r7. */
typedef struct {
    u32 r0;
    u32 r4, r5, r6; Rec_read_u16_le_at_offset_0B_base *r7;
} conn_step_result;

/* register form: the handler is reached through a code address read from the table
 * (mov lr, pc; bx r0), which no wrapper covers. Sets r0..r4 as the original has them. */
static void call_table_handler_sub_80496B4(u32 handler, u32 r1, u32 r2, u32 table_entry, u32 r4) {
    R0 = handler;
    R1 = r1;
    R2 = r2;
    R3 = table_entry;
    R4 = r4;
    GUEST_CALL_ADDR(handler);
}

/* Tick the RFU connection state with the registers left by dispatch.
 * r4 is the state (or state << 3 after the state-1 handler). */
static void tick_connection_state_sub_80496B4(u32 r4, call_dispatch_803C620_result_sub_80496B4 d) {
    call_rfu_tickConnectionState_8148224_sub_80496B4(r4, (u32)(uintptr_t)d.r5, d.r6, d.r7, d.r8, d.r9, d.r11, d.r12);
}

/* State 1: store the table's flag byte into the dispatch block, then run its handler.
 * The handler's effect on r4..r12 is not modeled here: the tick afterwards uses the
 * values dispatch returned. */
static void run_state1_handler(u32 state, call_dispatch_803C620_result_sub_80496B4 d) {
    Rec_dword_80496EC *entry = G(Rec_dword_80496EC, CONN_STATE_TABLE + (state << 3));
    d.r5->unk_01 = entry->unk_00;
    call_table_handler_sub_80496B4(entry->unk_04, d.r1, d.r2, (u32)(uintptr_t)entry, state << 3);
}

static conn_step_result connection_state_step(u32 r2, u32 r4, u32 r5, u32 r6, Rec_read_u16_le_at_offset_0B_base *r7,
                                              u32 r8, u32 r9, u32 r11, u32 r12) {
    call_dispatch_803C620_result_sub_80496B4 d = call_dispatch_803C620_sub_80496B4(r2, r4, r5, r6, r8, r9, r11, r12);
    u32 state = d.r0;
    conn_step_result result = { 0, r4, r5, r6, r7 };   /* r0 = 0 unless the frame is claimed */

    if (d.r1 != 0) {
        /* dispatch reports busy: tick and finish */
        tick_connection_state_sub_80496B4(state, d);
    } else if (state == 1) {
        run_state1_handler(state, d);
        tick_connection_state_sub_80496B4(state << 3, d);
    } else if (!call_test0x200bc50_0x5_813D60C().z) {
        /* test failed: tick and finish */
        tick_connection_state_sub_80496B4(state, d);
    } else {
        /* test passed: the frame is claimed without a tick */
        result.r0 = 1;
    }
    return result;
}

Next sub_80496B4(void) {
    conn_step_result res = connection_state_step(R2, R4, R5, R6, G(Rec_read_u16_le_at_offset_0B_base, R7), R8, R9, R11, R12);
    R0 = res.r0;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = (u32)(uintptr_t)res.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8049704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_803C620_result_sub_8049704;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_sub_8049704 call_dispatch_803C620_sub_8049704(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_sub_8049704){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_test0x200bc50_0x5_813D60C_result_sub_8049704;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result_sub_8049704 call_test0x200bc50_0x5_813D60C_sub_8049704(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result_sub_8049704){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_rfu_tickConnectionState_8148224_result_sub_8049704;
/* register form: generated wrapper: rfu_tickConnectionState_8148224 has no typed C interface yet */
static inline call_rfu_tickConnectionState_8148224_result_sub_8049704 call_rfu_tickConnectionState_8148224_sub_8049704(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_tickConnectionState_8148224);
    return (call_rfu_tickConnectionState_8148224_result_sub_8049704){ R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tick the RFU connection state unless the link test reports it idle.
 * Returns 1 if the test reports idle (Z set), else ticks the connection state and returns 0.
 * The original pushes and pops r4-r7, so the adapter restores them after the calls. */
static u32 tick_rfu_connection(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    call_dispatch_803C620_result_sub_8049704 d = call_dispatch_803C620_sub_8049704(r2, r4, r5, r6, r8, r9, r11, r12);

    if (call_test0x200bc50_0x5_813D60C_sub_8049704().z)
        return 1;

    /* The dispatch call may change r4-r9, r11 and r12, so pass the values it returned. */
    call_rfu_tickConnectionState_8148224_sub_8049704(d.r4, d.r5, d.r6, d.r7, d.r8, d.r9, d.r11, d.r12);
    return 0;
}

/* sub_8049704: returns r0 = 1 if idle, else 0. Restores r4-r7 as the original does. */
Next sub_8049704(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R0 = tick_rfu_connection(R2, R4, R5, R6, R8, R9, R11, R12);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchStateHandler_804971C ── */
/* chatbox_dispatchStateHandler_804971C: chatbox state dispatch.
 *
 * r5 points to the chatbox work area; the byte at offset 1 is the current
 * state, used as a raw byte offset into the thumb handler jump table at
 * off_8049730. The original loads the selected handler address and does
 * `mov lr, pc; bx r0`, so the callee is entered with r0 = its own address
 * and r1 = the state byte, while r2 and r4-r12 pass through untouched.
 * The push/pop of r4-r7 need not be reproduced: the callee preserves them
 * per the ABI, so r4-r7 simply flow through to the caller, and the
 * handler's results (r3, r8-r12, c, v) are what this function leaves
 * behind in the guest registers for its caller.
 */

/* Call the selected chatbox state handler through its code address.
 * Register form: indirect call through a jump-table address (the original's
 * `mov lr, pc; bx r0`), which no generated wrapper covers. The callee is
 * entered with r0 = handler address and r1 = state byte, matching the
 * original dispatch; its register and flag results stay in the guest state. */
static void call_chatbox_state_handler(u32 handler, u32 state) {
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Read the chatbox state and tail-jump to that state's handler. */
static void chatbox_dispatch(Rec_chatbox_dispatch_ctx *ctx) {
    u32 state   = ctx->unk_01;
    u32 handler = off_8049730[state / sizeof(*off_8049730)];
    call_chatbox_state_handler(handler, state);
}

Next chatbox_dispatchStateHandler_804971C(void) {
    chatbox_dispatch(G(Rec_chatbox_dispatch_ctx, R5));
    RETURN_TO_CALLER();
}

/* ── sceneEnter_8049770 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sub_8049770(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void clear_render_info(u32 toolkit);
/* generated wrapper: renderInfo_8001788 calls its typed function clear_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788(void) {
    clear_render_info(A_eToolkit);
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0(void) {
    clear_render_mosaic_size(&eToolkit);
}

typedef struct { u32 r3; } call_toolkit_applyOverlayPalette_80015FC_result;
/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline call_toolkit_applyOverlayPalette_80015FC_result call_toolkit_applyOverlayPalette_80015FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
    return (call_toolkit_applyOverlayPalette_80015FC_result){ R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_resetEStructRecords_8046664_result;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result call_battle_resetEStructRecords_8046664(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r5; } call_copyData_8049A18_result;
u32 copy_init_data(Toolkit *toolkit, u32 saved_r5);
/* register form: generated wrapper: copyData_8049A18 runs its typed function copy_init_data directly (the adapter's statements, no GUEST_CALL) */
static inline call_copyData_8049A18_result call_copyData_8049A18(void) {
    R5 = copy_init_data(G(Toolkit, R10), R5);
    return (call_copyData_8049A18_result){ R5 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_sub_8049770;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8049770 call_SetScreenFade_sub_8049770(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8049770){ G(SubMenu, R5) };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_803BEC0_result;
void build_text_records(void);
/* register form: generated wrapper: chatbox_buildTextRecordTable_803BEC0 runs its typed function build_text_records directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_803BEC0_result call_sub_803BEC0(void) {
    build_text_records();
    return (call_sub_803BEC0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; } call_sub_8049CBC_result;
void fill_block_status(u32 block);
/* register form: generated wrapper: sub_8049CBC runs its typed function fill_block_status directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8049CBC_result call_sub_8049CBC(u32 r5) {
    R5 = r5;
    fill_block_status(R5);
    return (call_sub_8049CBC_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_803A740_result;
void call_entries_4_to_9(u32 arg1, u32 arg2, u32 arg3);
/* register form: generated wrapper: sub_803A740 runs its typed function call_entries_4_to_9 directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_803A740_result call_sub_803A740(u32 r1, u32 r2, u32 r3) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    call_entries_4_to_9(R1, R2, R3);
    return (call_sub_803A740_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r5; } call_sub_803A752_result;
/* register form: generated wrapper: sub_803A752 has no typed C interface yet */
static inline call_sub_803A752_result call_sub_803A752(void) {
    GUEST_CALL(sub_803A752);
    return (call_sub_803A752_result){ R5 };
}

typedef struct { u32 r5; } call_sub_803A764_result;
/* register form: generated wrapper: battle_loadBackgroundTileRange_803A764 has no typed C interface yet */
static inline call_sub_803A764_result call_sub_803A764(void) {
    GUEST_CALL(battle_loadBackgroundTileRange_803A764);
    return (call_sub_803A764_result){ R5 };
}

typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; bool c, v; } call_sub_803BE30_result;
/* register form: generated wrapper: battle_runSpriteAnimsAndQueueGfx_803BE30 has no typed C interface yet */
static inline call_sub_803BE30_result call_sub_803BE30(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_runSpriteAnimsAndQueueGfx_803BE30);
    return (call_sub_803BE30_result){ R1, R2, R3, R5, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r5; } call_chatbox_8040818_result_sub_8049770;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_sub_8049770 call_chatbox_8040818_sub_8049770(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_sub_8049770){ R1, R2, R5 };
}

/* Battle screen setup, the body of sceneEnter_8049770. `state` is r5 (the battle state struct).
 * Each callee that returns r5 may hand back a different pointer, so every later store
 * uses the most recent value. The caller's r5 is restored by the original's pop, so the
 * adapter does not return it. Flags c/v and the other registers come from the last
 * callee, as in the original, so this function sets no flags itself. */
static void run_battle_screen_setup(u32 state) {
    call_SetRenderInfoLCDControl_sub_8049770(0x1F40);
    call_renderInfo_8001788();
    call_renderInfo_80017A0();
    call_toolkit_applyOverlayPalette_80015FC(0x13);

    state = call_battle_resetEStructRecords_8046664().r5;
    state = call_copyData_8049A18().r5;
    state = (u32)(uintptr_t)call_SetScreenFade_sub_8049770(8, 0x10).r5;

    /* Clear the five state flags. */
    ST8(state + 0x08, 0);
    ST8(state + 0x12, 0);
    ST8(state + 0x1C, 0);
    ST8(state + 0x1D, 0);
    ST8(state + 0x13, 0);

    state = call_sub_803BEC0().r5;

    /* sub_8049CBC's r1-r3 results are the inputs to sub_803A740. */
    call_sub_8049CBC_result cbc = call_sub_8049CBC(state);
    state = cbc.r5;
    state = call_sub_803A740(cbc.r1, cbc.r2, cbc.r3).r5;
    state = call_sub_803A752().r5;
    state = call_sub_803A764().r5;

    state = call_sub_803BE30(0).r5;
    state = call_sub_803BE30(1).r5;
    state = call_chatbox_8040818_sub_8049770().r5;

    /* Mark the setup as done (state byte +1 = 4). */
    ST8(state + 0x01, 4);
}

/* sceneEnter_8049770: battle screen setup entry point. Thin adapter. */
Next sceneEnter_8049770(void) {
    run_battle_screen_setup(R5);
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutThenInitModule_80497D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsScreenFadeActive_result_sub_80497D0;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_80497D0 call_IsScreenFadeActive_sub_80497D0(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_80497D0){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_803BB2C_result;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_sub_803BB2C_result call_sub_803BB2C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_sub_803BB2C_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void store_object_field_28(u32 object, u32 value);
/* generated wrapper: battleObject_setUseCounter_803BB7C calls its typed function store_object_field_28 directly (C values, no guest registers) */
static inline void call_sub_803BB7C(u32 value, u32 object) {
    store_object_field_28(object, value);
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_sub_80497D0(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* Body of battle_fadeOutThenInitModule_80497D0. If a screen fade is running, play the fade-out
 * sequence on the module (chatbox_dispatchNetworkScript_803BB2C with 0x14, then battleObject_setUseCounter_803BB7C with 0xF)
 * and set the module's state byte at +1 to 8. Then always run
 * battle_moduleInit on the module. chatbox_dispatchNetworkScript_803BB2C may change the module pointer
 * it receives, so later steps use the value it returns. */
static void fade_out_then_init(u32 r4_arg, u32 module) {
    if (!call_IsScreenFadeActive_sub_80497D0().z) {
        call_sub_803BB2C_result seq = call_sub_803BB2C(0x14, r4_arg, module);
        module = seq.r5;
        call_sub_803BB7C(0xF, module);
        ST8(module + 1, 8);
    }
    call_battle_moduleInit_803A820_sub_80497D0(module);
}

/* battle_fadeOutThenInitModule_80497D0: r4 and r5 in, r10 passed through. Flags and r3/r8-r12 are
 * left by the final battle_moduleInit call. */
Next battle_fadeOutThenInitModule_80497D0(void) {
    fade_out_then_init(R4, R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_gatedSubstateStep_80497EE ── */
/* Chatbox bit of the event flag word (eFlags2009F38) that gates the object step. */
#define CHATBOX_EVENT_MASK 0x80

/* Index the object takes when the chatbox gate fires. The state ID has no name yet. */
#define CHATBOX_GATED_OBJECT_INDEX 0x0C

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Flags; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_80497EE;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_80497EE call_chatbox_mask_eFlags2009F38_sub_80497EE(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_80497EE){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_sub_803BB80_result;
/* register form: generated wrapper: object_consumeUseCounter_803BB80 has no typed C interface yet */
static inline call_sub_803BB80_result call_sub_803BB80(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(object_consumeUseCounter_803BB80);
    return (call_sub_803BB80_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* ModuleState is the object pointer the module init leaves in its object register. */
typedef struct {
    u32 ModuleState;
    u32 Result0, Result1, Result2, Result3, Result8, Result9, Result10, Result11, Result12;
    bool z, n, c, v;
} call_battle_moduleInit_803A820_result_sub_80497EE;
/* register form: generated wrapper: battle_moduleInit_803A820 has no typed C interface yet */
static inline call_battle_moduleInit_803A820_result_sub_80497EE call_battle_moduleInit_803A820_sub_80497EE(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(battle_moduleInit_803A820);
    return (call_battle_moduleInit_803A820_result_sub_80497EE){
        R5, R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()
    };
}

/* Runs the chatbox-gated step, then the battle module init.
 * If the chatbox bit reads zero and object_consumeUseCounter_803BB80 reports nonzero,
 * the object's Index byte is set to CHATBOX_GATED_OBJECT_INDEX. battle_moduleInit always runs.
 * Returns the object pointer left by battle_moduleInit. */
static u32 chatbox_gated_init(u32 object_addr, BattleObject *obj) {
    if (call_chatbox_mask_eFlags2009F38_sub_80497EE(CHATBOX_EVENT_MASK).z) {
        if (!call_sub_803BB80(object_addr).z)
            obj->Index = CHATBOX_GATED_OBJECT_INDEX;
    }
    return call_battle_moduleInit_803A820_sub_80497EE(object_addr).ModuleState;
}

/* chatbox_gatedSubstateStep_80497EE(r5 = object pointer) -> R5 as left by battle_moduleInit;
 * c, v, r3, r8-r12 are left by battle_moduleInit. */
Next chatbox_gatedSubstateStep_80497EE(void) {
    R5 = chatbox_gated_init(R5, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8049808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; bool z, n, v; } call_submenu_chipSelectCursorMove_result;
/* register form: generated wrapper: submenu_chipSelectCursorMove has no typed C interface yet */
static inline call_submenu_chipSelectCursorMove_result call_submenu_chipSelectCursorMove(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_chipSelectCursorMove);
    return (call_submenu_chipSelectCursorMove_result){ R0, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_803A7B8_result;
/* register form: generated wrapper: sub_803A7B8 has no typed C interface yet */
static inline call_sub_803A7B8_result call_sub_803A7B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803A7B8);
    return (call_sub_803A7B8_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_803BC7C_result;
/* register form: generated wrapper: submenu_drawOverlayFrameTiles_803BC7C has no typed C interface yet */
static inline call_sub_803BC7C_result call_sub_803BC7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_drawOverlayFrameTiles_803BC7C);
    return (call_sub_803BC7C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls a menu handler through its code address (the original's mov lr, pc; bx rN).
 * The handler sees r0 = its address and r1 = the table base, as the original leaves them. */
static void call_menu_handler(u32 handler, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_base;
    GUEST_CALL_ADDR(handler);
}

/* Runs the chip-select submenu. If it picked an entry (Z clear), runs that entry's
 * handler from the table, then the two follow-up steps. The table index is the
 * submenu's r0 scaled to word size; entry 0 is unused. */
static void run_chip_select_menu(u32 r2, u32 r5) {
    call_submenu_chipSelectCursorMove_result menu =
        call_submenu_chipSelectCursorMove(0, r2, r5);

    if (!menu.z) {
        u32 handler = LD32(A_dword_804982C + (menu.r0 << 2));
        call_menu_handler(handler, A_dword_804982C);
    }

    call_sub_803A7B8_result step = call_sub_803A7B8(menu.r5);
    call_sub_803BC7C(0, step.r5);
}

/* sub_8049808: thin adapter. Flags, r3 and r8-r12 are left by the last wrapper calls. */
Next sub_8049808(void) {
    run_chip_select_menu(R2, R5);
    RETURN_TO_CALLER();
}

/* ── battle_waitChatboxThenInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_battle_waitChatboxThenInit;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_battle_waitChatboxThenInit call_chatbox_mask_eFlags2009F38_battle_waitChatboxThenInit(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_battle_waitChatboxThenInit){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_battle_waitChatboxThenInit;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_battle_waitChatboxThenInit call_chatbox_GetState_8045F4C_battle_waitChatboxThenInit(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_battle_waitChatboxThenInit){ R0 };
}

typedef struct { u32 r5; } call_SetScreenFade_result_battle_waitChatboxThenInit;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_waitChatboxThenInit call_SetScreenFade_battle_waitChatboxThenInit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_waitChatboxThenInit){ R5 };
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_waitChatboxThenInit(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* battle_waitChatboxThenInit: wait for the battle chatbox to close, then start the battle module.
 * While the chatbox is still shown, do nothing. Once it is closed, either set the state byte to 0x14
 * (after a screen fade) or to 0x0C (when the chatbox state is non-zero). The module init always runs last. */
static void battle_wait_chatbox_then_init(u32 moduleState) {
    if (call_chatbox_mask_eFlags2009F38_battle_waitChatboxThenInit(0x80).z) {     /* chatbox flag 0x80 is clear */
        if (call_chatbox_GetState_8045F4C_battle_waitChatboxThenInit().r0 != 0) {
            ST8(moduleState + 1, 0x0C);
        } else {
            call_SetScreenFade_battle_waitChatboxThenInit(0x0C, 0x10);
            ST8(moduleState + 1, 0x14);
        }
    }
    call_battle_moduleInit_803A820_battle_waitChatboxThenInit(moduleState);       /* its flags and registers are the final result */
}

/* battle_waitChatboxThenInit(r5 = module state) */
Next battle_waitChatboxThenInit(void) {
    battle_wait_chatbox_then_init(R5);
    RETURN_TO_CALLER();
}

/* ── init_battleModule ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsScreenFadeActive_result_init_battleModule;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_init_battleModule call_IsScreenFadeActive_init_battleModule(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_init_battleModule){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void fill_block_status(u32 block);
/* generated wrapper: sub_8049CBC calls its typed function fill_block_status directly (C values, no guest registers) */
static inline void call_sub_8049CBC_init_battleModule(u32 block) {
    fill_block_status(block);
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_moduleInit_803A820_result_init_battleModule;
/* register form: generated wrapper: battle_moduleInit_803A820 has no typed C interface yet */
static inline call_battle_moduleInit_803A820_result_init_battleModule call_battle_moduleInit_803A820_init_battleModule(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_moduleInit_803A820);
    return (call_battle_moduleInit_803A820_result_init_battleModule){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* init_battleModule (0x0804986E): if no screen fade is running, reset the
 * battle module state at statePtr to mode 4 with flag 0, then run the
 * battle module init. The state is left in place for the caller's flags
 * and registers from battle_moduleInit_803A820. */
static void init_battle_module_state(u32 statePtr) {
    /* IsScreenFadeActive: Z set when no fade is active */
    if (!call_IsScreenFadeActive_init_battleModule().z) {
        call_sub_8049CBC_init_battleModule(statePtr);
        ST8(statePtr, 4);       /* state byte 0 = 4 */
        ST8(statePtr + 1, 0);   /* state byte 1 = 0 */
    }
    /* Its results (r0-r3, r8-r12, nz/c/v) stay as the callee left them. */
    call_battle_moduleInit_803A820_init_battleModule(statePtr);
}

/* init_battleModule: r5 = state pointer. Results come from battle_moduleInit_803A820. */
Next init_battleModule(void) {
    init_battle_module_state(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_inputHandler_8049888 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_chatbox_inputHandler_8049888;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_inputHandler_8049888 call_chatbox_mask_eFlags2009F38_chatbox_inputHandler_8049888(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_inputHandler_8049888){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_chatbox_inputHandler_8049888;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_chatbox_inputHandler_8049888 call_chatbox_GetState_8045F4C_chatbox_inputHandler_8049888(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_chatbox_inputHandler_8049888){ R0 };
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_chatbox_inputHandler_8049888(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* chatbox_inputHandler_8049888: 08049888-080498AA THUMB, bn6f asm03_2.s:6054
 * Sets the chatbox input mode byte at +1 from the game state, then runs the
 * battle module update. The callee leaves c, v and r3/r8-r12 as they are. */
static void chatbox_update_input(u32 chatbox) {
    /* Flag 0x80 gates the state check: only read the chatbox state when it is set. */
    if (call_chatbox_mask_eFlags2009F38_chatbox_inputHandler_8049888(0x80).z) {
        u32 state = call_chatbox_GetState_8045F4C_chatbox_inputHandler_8049888().r0;
        if (state != 0)
            ST8(chatbox + 1, 0x0C);
        else
            ST8(chatbox + 1, 0x20);
    }
    call_battle_moduleInit_803A820_chatbox_inputHandler_8049888(chatbox);
}

/* chatbox_inputHandler_8049888(r5 = chatbox, r10 = battle state) */
Next chatbox_inputHandler_8049888(void) {
    chatbox_update_input(R5);
    RETURN_TO_CALLER();
}

/* ── battle_preInitSetupState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result_battle_preInitSetupState;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_battle_preInitSetupState call_chatbox_mask_eFlags2009F38_battle_preInitSetupState(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_battle_preInitSetupState){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6; } call_chatbox_reclaimFreeListTail_803C0BE_result;
/* register form: generated wrapper: chatbox_reclaimFreeListTail_803C0BE has no typed C interface yet */
static inline call_chatbox_reclaimFreeListTail_803C0BE_result call_chatbox_reclaimFreeListTail_803C0BE(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_reclaimFreeListTail_803C0BE);
    return (call_chatbox_reclaimFreeListTail_803C0BE_result){ R4, R5, R6 };
}

typedef struct { u32 r0, r5; } call_list_countEntriesToEndMarker_803C132_result;
/* register form: generated wrapper: list_countEntriesToEndMarker_803C132 has no typed C interface yet */
static inline call_list_countEntriesToEndMarker_803C132_result call_list_countEntriesToEndMarker_803C132(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(list_countEntriesToEndMarker_803C132);
    return (call_list_countEntriesToEndMarker_803C132_result){ R0, R5 };
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_preInitSetupState(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* Pre-init battle state: when chatbox flag 0x80 is set, clear the state's
 * byte at +0x13, reclaim the free-list tail, and store the count of entries
 * in the list's end-marker chain at +0x10. Then always run battle module init.
 * Flags and r0-r3/r8-r12 come from the last callee, as in the original. */
static void battle_pre_init_setup(u8 *state) {
    if (call_chatbox_mask_eFlags2009F38_battle_preInitSetupState(0x80).z) {
        state[19] = 0;

        call_chatbox_reclaimFreeListTail_803C0BE_result reclaimed =
            call_chatbox_reclaimFreeListTail_803C0BE(0x10, 0x30, (u32)(uintptr_t)state);
        state = G(u8, reclaimed.r5);

        call_list_countEntriesToEndMarker_803C132_result counted =
            call_list_countEntriesToEndMarker_803C132(0x10, 0x30, (u32)(uintptr_t)state);
        state = G(u8, counted.r5);
        state[16] = counted.r0;
        state[1] = 0xC;
    }

    call_battle_moduleInit_803A820_battle_preInitSetupState((u32)(uintptr_t)state);
}

/* battle_preInitSetupState: 080498AA-080498D4 THUMB */
Next battle_preInitSetupState(void) {
    battle_pre_init_setup(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_workInit_80498D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_moduleInit_803A820_result;
/* register form: generated wrapper: battle_moduleInit_803A820 has no typed C interface yet */
static inline call_battle_moduleInit_803A820_result call_battle_moduleInit_803A820(Rec_init_battle_work_area_work *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_moduleInit_803A820);
    return (call_battle_moduleInit_803A820_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_workInit_80498D4: reset a battle work structure before the battle module takes it over.
 * Clears the byte at +8, stores the init-state marker 0x24 at +1, then hands the
 * structure to battle_moduleInit_803A820, which fills in the rest.
 * Inputs:  r5 = structure pointer (r10 is passed through untouched).
 * Outputs: whatever battle_moduleInit_803A820 leaves behind: r3, r8-r12, C, V. */

/* Body of battle_workInit_80498D4. Returns the module initializer's register results and flags. */
static call_battle_moduleInit_803A820_result init_battle_work_area(Rec_init_battle_work_area_work *work)
{
    work->unk_08 = 0;      /* clear the state byte at +8 */
    work->unk_01 = 0x24;   /* store the 0x24 init marker at +1 */
    return call_battle_moduleInit_803A820(work);
}

Next battle_workInit_80498D4(void) {
    call_battle_moduleInit_803A820_result res = init_battle_work_area(G(Rec_init_battle_work_area_work, R5));
    R3 = res.r3, R8 = res.r8, R9 = res.r9, R10 = res.r10, R11 = res.r11, R12 = res.r12;

    /* Reproduce the initializer's C/V flags with one ADDS: pick operands whose
     * carry and signed overflow match the pair (res.c, res.v):
     *   c=0,v=0 -> 0x00000000 + 0x00000000   (C=0, V=0)
     *   c=1,v=0 -> 0x7FFFFFFF + 0x80000001   (C=1, V=0)
     *   c=0,v=1 -> 0x7FFFFFFF + 0x7FFFFFFF   (C=0, V=1)
     *   c=1,v=1 -> 0xBFFFFFFF + 0xBFFFFFFF   (C=1, V=1) */
    u32 c = res.c, v = res.v;
    u32 addend_a = 0x7FFFFFFF * (c + v) - 0x3FFFFFFF * (c * v);
    u32 addend_b = 0x80000001 * c + 0x7FFFFFFF * v - 0x40000001 * (c * v);
    SET_FLAGS_ADD(addend_a, addend_b);
    RETURN_TO_CALLER();
}

/* ── battle_initModuleWaitChatboxFlag_80498E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_moduleInit_803A820_result_sub_80498E4;
/* register form: generated wrapper: battle_moduleInit_803A820 has no typed C interface yet */
static inline call_battle_moduleInit_803A820_result_sub_80498E4 call_battle_moduleInit_803A820_sub_80498E4(Rec_init_battle_module_modulePtr *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_moduleInit_803A820);
    return (call_battle_moduleInit_803A820_result_sub_80498E4){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_initModuleWaitChatboxFlag_80498E4: battle module init hook.
 *
 * If bit 0x80 of the chatbox eFlags word (eFlags2009F38) is clear, mark the
 * module struct at [r5+1] with the "waiting for chatbox" byte 0x28, then run
 * the shared battle module initializer, which produces all the outputs
 * (r3, r8-r12, c, v) that callers of this routine see. */
static void init_battle_module(Rec_init_battle_module_modulePtr *modulePtr) {
    /* chatbox_mask_eFlags2009F38: Z set when the tested bit is clear */
    call_chatbox_mask_eFlags2009F38_result mask =
        call_chatbox_mask_eFlags2009F38(0x80);

    if (mask.z) {                       /* bit 0x80 not set: store the marker */
        modulePtr->unk_01 = 0x28;
    }

    /* Shared initializer; leaves r3, r8-r12 and c/v as its callers expect. */
    call_battle_moduleInit_803A820_sub_80498E4(modulePtr);
}

Next battle_initModuleWaitChatboxFlag_80498E4(void) {
    init_battle_module(G(Rec_init_battle_module_modulePtr, R5));
    RETURN_TO_CALLER();
}

/* ── chipSelect_runStateStepOnce_80498F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; bool z, n, v; } call_submenu_chipSelectCursorMove_result_sub_80498F8;
/* register form: generated wrapper: submenu_chipSelectCursorMove has no typed C interface yet */
static inline call_submenu_chipSelectCursorMove_result_sub_80498F8 call_submenu_chipSelectCursorMove_sub_80498F8(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_chipSelectCursorMove);
    return (call_submenu_chipSelectCursorMove_result_sub_80498F8){ R0, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_sub_803A7EC_result;
/* register form: generated wrapper: sub_803A7EC has no typed C interface yet */
static inline call_sub_803A7EC_result call_sub_803A7EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_803A7EC);
    return (call_sub_803A7EC_result){ R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_803BC7C_result_sub_80498F8;
/* register form: generated wrapper: submenu_drawOverlayFrameTiles_803BC7C has no typed C interface yet */
static inline call_sub_803BC7C_result_sub_80498F8 call_sub_803BC7C_sub_80498F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_drawOverlayFrameTiles_803BC7C);
    return (call_sub_803BC7C_result_sub_80498F8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for a CMP whose C and V flags match the given values.
 * CMP lhs, rhs sets C = (lhs >= rhs, unsigned) and V = signed overflow of lhs - rhs. */
struct cmp_operands {
    u32 lhs;
    u32 rhs;
};

static struct cmp_operands cmp_operands_for_cv(bool c, bool v) {
    struct cmp_operands ops;
    if (c) {
        ops.lhs = v ? 0x80000000u : 1u;
        ops.rhs = v ? 1u : 0u;
    } else {
        ops.lhs = v ? 0x7FFFFFFFu : 0u;
        ops.rhs = v ? 0xFFFFFFFFu : 1u;
    }
    return ops;
}

/* Call a handler through its code address from the dispatch table.
 * The handler address goes in r0 and the table base in r1, as the original does. */
static void call_table_handler(u32 handler, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_base;
    GUEST_CALL_ADDR(handler);
}

/* Cursor move, optional table handler, then the tail calls.
 * Returns the flags that the last call (submenu_drawOverlayFrameTiles_803BC7C) leaves in C and V. */
static struct cmp_operands chip_select_cursor_exit(u32 cursor_r2, u32 cursor_r5) {
    call_submenu_chipSelectCursorMove_result_sub_80498F8 cursor =
        call_submenu_chipSelectCursorMove_sub_80498F8(0, cursor_r2, cursor_r5);

    if (!cursor.z) {
        /* Table entry is indexed by the value returned in r0 (4 bytes per entry). */
        u32 handler = LD32(A_dword_804991C + (cursor.r0 << 2));
        call_table_handler(handler, A_dword_804991C);
    }

    call_sub_803A7EC_result tail = call_sub_803A7EC(cursor.r5);
    call_sub_803BC7C_result_sub_80498F8 finish = call_sub_803BC7C_sub_80498F8(0, tail.r5);
    return cmp_operands_for_cv(finish.c, finish.v);
}

/* chipSelect_runStateStepOnce_80498F8: 080498F8-08049934 THUMB */
Next chipSelect_runStateStepOnce_80498F8(void) {
    struct cmp_operands ops = chip_select_cursor_exit(R2, R5);
    SET_FLAGS_CMP(ops.lhs, ops.rhs);
    RETURN_TO_CALLER();
}

/* ── battle_setupStartTransition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_battle_setupStartTransition;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_battle_setupStartTransition call_chatbox_mask_eFlags2009F38_battle_setupStartTransition(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_battle_setupStartTransition){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_battle_setupStartTransition;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_battle_setupStartTransition call_chatbox_GetState_8045F4C_battle_setupStartTransition(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_battle_setupStartTransition){ R0 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_battle_setupStartTransition;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_setupStartTransition call_SetScreenFade_battle_setupStartTransition(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_setupStartTransition){ G(SubMenu, R5) };
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_setupStartTransition(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* battle_setupStartTransition: when the chatbox mask flag 0x80 is set, pick the next
 * transition state for the battle object at r5, starting the screen fade if needed.
 * Then run battle_moduleInit_803A820 on the same object. The final callee's results
 * stay in the output registers, so this function returns nothing. */
static void battle_setupStartTransition_body(u32 battle_obj) {
    /* bne skips the whole block when Z is clear */
    if (call_chatbox_mask_eFlags2009F38_battle_setupStartTransition(0x80).z) {
        u8 phase = LD8(battle_obj + 3);

        if (phase == 1) {
            ST8(battle_obj + 1, 0x0C);
        } else if (call_chatbox_GetState_8045F4C_battle_setupStartTransition().r0 == 0) {
            /* SetScreenFade returns the r5 it leaves behind, so use that value
             * for the store, as the original does. */
            SubMenu *obj = call_SetScreenFade_battle_setupStartTransition(0x0C, 0x10).r5;
            obj->JumpOffset01 = 0x30;
        } else {
            ST8(battle_obj + 1, 0x28);
        }
    }

    call_battle_moduleInit_803A820_battle_setupStartTransition(battle_obj);
}

Next battle_setupStartTransition(void) {
    battle_setupStartTransition_body(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beginSetup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_IsScreenFadeActive_result_battle_beginSetup;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_beginSetup call_IsScreenFadeActive_battle_beginSetup(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_beginSetup){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void fill_block_status(u32 block);
/* generated wrapper: sub_8049CBC calls its typed function fill_block_status directly (C values, no guest registers) */
static inline void call_sub_8049CBC_battle_beginSetup(u32 block) {
    fill_block_status(block);
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_beginSetup(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* battle_beginSetup (0x0804996A): if no screen fade is running, reset the
 * battle-state header at r5 (sub_8049CBC, then state = 4 and substate = 0),
 * then run battle module init with r5 and the toolkit.
 * The original's last call is battle_moduleInit_803A820, so the flags and
 * r0-r3, r8-r12 it leaves behind are the ones the caller sees. */
static void battle_beginSetup_body(u32 r5) {
    /* beq loc_804997E: skip the reset when Z is set */
    if (!call_IsScreenFadeActive_battle_beginSetup().z) {
        call_sub_8049CBC_battle_beginSetup(r5);
        ST8(r5, 4);         /* battle state = 4 */
        ST8(r5 + 1, 0);     /* battle substate = 0 */
    }
    call_battle_moduleInit_803A820_battle_beginSetup(r5);
}

/* 0804996A: push {r4-r7,lr} ... pop {r4-r7,pc} (the typed function's wrapper calls leave
 * the callee's registers and flags in place; the push/pop is not reproduced) */
Next battle_beginSetup(void) {
    battle_beginSetup_body(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_stepState_8049984 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * They stay for now: these callees have no typed C interface yet, and the flags
 * and results of the battle init call reach the caller through its wrapper. */

typedef struct { u32 masked_flags; bool z, n; } call_chatbox_mask_eFlags2009F38_result_chatbox_stepState_8049984;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chatbox_stepState_8049984 call_chatbox_mask_eFlags2009F38_chatbox_stepState_8049984(u32 flag_mask) {
    R0 = flag_mask;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chatbox_stepState_8049984){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 text_state; } call_chatbox_GetState_8045F4C_result_chatbox_stepState_8049984;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_chatbox_stepState_8049984 call_chatbox_GetState_8045F4C_chatbox_stepState_8049984(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_chatbox_stepState_8049984){ R0 };
}

typedef struct { u32 fade_state; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 fade_id, u32 fade_params) {
    R0 = fade_id;
    R1 = fade_params;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R5 };
}

typedef struct { u32 init_word0, init_word1, init_word2, init_word3, init_word4, init_word5, init_word6, init_word7, init_word8; bool z, n, c, v; } call_battle_moduleInit_803A820_result_chatbox_stepState_8049984;
/* register form: generated wrapper: battle_moduleInit_803A820 has no typed C interface yet */
static inline call_battle_moduleInit_803A820_result_chatbox_stepState_8049984 call_battle_moduleInit_803A820_chatbox_stepState_8049984(u32 module_state) {
    R5 = module_state;
    GUEST_CALL(battle_moduleInit_803A820);
    return (call_battle_moduleInit_803A820_result_chatbox_stepState_8049984){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox state step (bn6f 08049984). `chatbox` is the chatbox state object and
 * `chatbox_addr` its address as the battle init call expects it.
 * While the chatbox's wait flag is set, nothing happens. Once it clears, the chatbox
 * moves to its next state: a fade-out if the state query returns 0, otherwise a
 * direct transition. The module update always runs last. Returns the chatbox
 * address unchanged. */
#define CHATBOX_WAIT_FLAG         0x80
#define CHATBOX_FADE_MODE         0x0C
#define CHATBOX_FADE_PARAM        0x10
#define CHATBOX_STATE_READY       0x28
#define CHATBOX_STATE_FADED       0x3C

static u32 chatbox_step_state(Chatbox *chatbox, u32 chatbox_addr) {
    /* Z set means the wait flag is clear, so the chatbox may advance. */
    if (call_chatbox_mask_eFlags2009F38_chatbox_stepState_8049984(CHATBOX_WAIT_FLAG).z) {
        if (call_chatbox_GetState_8045F4C_chatbox_stepState_8049984().text_state != 0) {
            chatbox->TextScriptIdx = CHATBOX_STATE_READY;
        } else {
            call_SetScreenFade(CHATBOX_FADE_MODE, CHATBOX_FADE_PARAM);
            chatbox->TextScriptIdx = CHATBOX_STATE_FADED;
        }
    }
    call_battle_moduleInit_803A820_chatbox_stepState_8049984(chatbox_addr);
    return chatbox_addr;
}

Next chatbox_stepState_8049984(void) {
    R5 = chatbox_step_state(G(Chatbox, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_setupBegin ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result_battle_setupBegin;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_battle_setupBegin call_chatbox_mask_eFlags2009F38_battle_setupBegin(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_battle_setupBegin){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6; } call_chatbox_reclaimFreeListTail_803C0BE_result_battle_setupBegin;
/* register form: generated wrapper: chatbox_reclaimFreeListTail_803C0BE has no typed C interface yet */
static inline call_chatbox_reclaimFreeListTail_803C0BE_result_battle_setupBegin call_chatbox_reclaimFreeListTail_803C0BE_battle_setupBegin(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chatbox_reclaimFreeListTail_803C0BE);
    return (call_chatbox_reclaimFreeListTail_803C0BE_result_battle_setupBegin){ R4, R5, R6 };
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_battle_setupBegin(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* battle_setupBegin: 080499AE-080499CE THUMB, bn6f asm03_2.s:6318.
 * If chatbox flag 0x80 is clear, clears the byte at +0x13, reclaims the chatbox
 * free-list tail, and sets the byte at +1 to 0x28 (on the reclaimed object).
 * Then always initialises the battle module. */
static void battle_setupBegin_body(u8 *r5) {
    if (call_chatbox_mask_eFlags2009F38_battle_setupBegin(0x80).z) {
        r5[19] = 0;
        r5 = G(u8, call_chatbox_reclaimFreeListTail_803C0BE_battle_setupBegin(0x11, 0x90, (u32)(uintptr_t)r5).r5);
        r5[1] = 0x28;
    }
    call_battle_moduleInit_803A820_battle_setupBegin((u32)(uintptr_t)r5);
}

Next battle_setupBegin(void) {
    battle_setupBegin_body(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_closeFadeHandler_80499CE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n; } call_sub_8049D42_result;
u32 load_status_byte(void);
/* register form: generated wrapper: chatbox_readStateFlagByte_8049D42 runs its typed function load_status_byte directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8049D42_result call_sub_8049D42(void) {
    R0 = load_status_byte();
    SET_FLAGS_NZ(R0);
    return (call_sub_8049D42_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void store_random_seed(void);
/* generated wrapper: storeNextRngSeed_8049D70 calls its typed function store_random_seed directly (C values, no guest registers) */
static inline void call_sub_8049D70(void) {
    store_random_seed();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_sub_8049D4A_result;
void copy_palette_slices_to_buffer(void);
/* register form: generated wrapper: sub_8049D4A runs its typed function copy_palette_slices_to_buffer directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8049D4A_result call_sub_8049D4A(void) {
    copy_palette_slices_to_buffer();
    return (call_sub_8049D4A_result){ R2, R3, R4, R5, R6, R7 };
}

u32 set_flag_byte_2001802(void);
/* generated wrapper: sub_8049D3A calls its typed function set_flag_byte_2001802 directly (C values, no guest registers) */
static inline u32 call_sub_8049D3A(void) {
    return set_flag_byte_2001802();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_save_writeAndVerifyEWRAMToSRAM_803F79E_result;
/* register form: generated wrapper: save_writeAndVerifyEWRAMToSRAM_803F79E has no typed C interface yet */
static inline call_save_writeAndVerifyEWRAMToSRAM_803F79E_result call_save_writeAndVerifyEWRAMToSRAM_803F79E(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(save_writeAndVerifyEWRAMToSRAM_803F79E);
    return (call_save_writeAndVerifyEWRAMToSRAM_803F79E_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_chatbox_closeFadeHandler_80499CE(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_chatbox_closeFadeHandler_80499CE(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_chatbox_closeFadeHandler_80499CE(void) {
    copy_init_data_blocks();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

typedef struct { u32 r5; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_resetAndInitScene_result;
void reset_and_init_scene(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12);
/* register form: generated wrapper: battle_resetAndInitScene runs its typed function reset_and_init_scene directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_resetAndInitScene_result call_battle_resetAndInitScene(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    reset_and_init_scene(R4, R5, R6, R7, R9, R11, R12);
    return (call_battle_resetAndInitScene_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_module_init(SubMenu *module_state);
/* generated wrapper: battle_moduleInit_803A820 calls its typed function battle_module_init directly (C values, no guest registers) */
static inline void call_battle_moduleInit_803A820_chatbox_closeFadeHandler_80499CE(u32 module_state) {
    battle_module_init(G(SubMenu, module_state));
}

/* chatbox_closeFadeHandler_80499CE: 080499CE-08049A18 THUMB, bn6f asm03_2.s:6268
 * If the screen fade is not running, close the chatbox: record its state, save,
 * reset the screen and reinitialize the scene. Otherwise only run
 * battle_moduleInit_803A820. */
static void chatbox_closeFadeHandler(u32 chatbox, u32 r8_in, u32 r9_in, u32 r11_in, u32 r12_in) {
    if (call_IsScreenFadeActive().z) {
        call_battle_moduleInit_803A820_chatbox_closeFadeHandler_80499CE(chatbox);
        return;
    }

    /* Closed flag is 0 when chatbox_readStateFlagByte_8049D42 sets Z, otherwise 1 */
    u8 closed_flag = call_sub_8049D42().z ? 0 : 1;
    ST8(chatbox + 4, closed_flag);

    call_sub_8049D70();
    call_sub_8049D4A_result d4a = call_sub_8049D4A();
    u32 d3a = call_sub_8049D3A();

    call_save_writeAndVerifyEWRAMToSRAM_803F79E_result sram =
        call_save_writeAndVerifyEWRAMToSRAM_803F79E(d3a, d4a.r2, d4a.r3, d4a.r4,
                                                    d4a.r5, d4a.r6, d4a.r7,
                                                    r8_in, r9_in, r11_in, r12_in);

    call_zeroFillVRAM_chatbox_closeFadeHandler_80499CE();
    call_ZeroFillGFX30025c0_chatbox_closeFadeHandler_80499CE();
    call_copyMemory_8001850_chatbox_closeFadeHandler_80499CE();
    call_SetRenderInfoLCDControl(0x40);

    /* chatbox_8040818 returns the new r5, which the final call takes as its input */
    call_chatbox_8040818_result chatbox_state = call_chatbox_8040818();
    call_battle_resetAndInitScene(sram.r4, chatbox_state.r5, sram.r6, sram.r7,
                                  sram.r9, sram.r11, sram.r12);
}

/* Thin adapter: runs the typed chain, then restores the preserved registers r4-r7.
 * The callee wrappers leave their own values in r4-r7; the original's pop restores
 * the entry values. */
Next chatbox_closeFadeHandler_80499CE(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    chatbox_closeFadeHandler(entry_r5, R8, R9, R11, R12);
    /* register form: restores the preserved r4-r7 that the callee wrappers overwrite; the original pops them from the stack */
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── copyData_8049A18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit_addr);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

typedef struct { u32 r4, r5, r6, r7; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2; } call_sub_803B91C_result;
/* register form: generated wrapper: toolkit_blitBgTileTableEntry_803B91C has no typed C interface yet */
static inline call_sub_803B91C_result call_sub_803B91C(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_blitBgTileTableEntry_803B91C);
    return (call_sub_803B91C_result){ R2 };
}

/* copyData_8049A18: 08049A18-08049AAC THUMB, bn6f asm03_2.s:6303
 *
 * Clears VRAM and GFX state, copies the init-ref table through
 * decompAndCopyData, then shifts four render-info u16 fields and
 * calls toolkit_blitBgTileTableEntry_803B91C with 3.
 *
 * The original's push/pop of r4-r7 is not reproduced: the callee
 * wrappers only run in their own frames, and this function touches
 * no register except r5, which it returns unchanged. */

/* Shrink the four render-info u16 fields, leaving the rest of the struct alone. */
static void shrink_render_info(RenderInfo *render_info_addr) {
    RenderInfo *render_info = render_info_addr;
    render_info->BGScrollY2 = render_info->BGScrollY2 - 4;
    render_info->BG1ScrollXAlt = render_info->BG1ScrollXAlt - 2;
    render_info->BG3ScrollY = render_info->BG3ScrollY - 2;
    render_info->BG2ScrollX = render_info->BG2ScrollX - 4;
}

/* Returns saved_r5 unchanged (the original restores it with pop). */
u32 copy_init_data(Toolkit *toolkit, u32 saved_r5) {
    call_zeroFillVRAM();
    call_ZeroFillGFX30025c0();
    call_copyMemory_8001850();

    /* Decompress and copy the init-ref table into VRAM, palette and buffers. */
    call_decompAndCopyData(A_initRefs_8049A54);

    RenderInfo *render_info = toolkit->RenderInfoPtr;
    shrink_render_info(render_info);

    call_sub_803B91C(3);
    return saved_r5;
}

/* copyData_8049A18: r10 = toolkit, r5 preserved -> r5 */
Next copyData_8049A18(void) {
    R5 = copy_init_data(G(Toolkit, R10), R5);
    RETURN_TO_CALLER();
}

/* ── copyData_8049AAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_8049AAC(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_8049AAC(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_8049AAC(void) {
    copy_init_data_blocks();
}

typedef struct { u32 r4, r5, r6, r7; } call_decompAndCopyData_result_copyData_8049AAC;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_copyData_8049AAC call_decompAndCopyData_copyData_8049AAC(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_copyData_8049AAC){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; Rec_init_copy_data_object *r5; bool c, v; } call_toolkit_blitBgTileTableEntry_803B91C_result;
/* register form: generated wrapper: toolkit_blitBgTileTableEntry_803B91C has no typed C interface yet */
static inline call_toolkit_blitBgTileTableEntry_803B91C_result call_toolkit_blitBgTileTableEntry_803B91C(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_blitBgTileTableEntry_803B91C);
    return (call_toolkit_blitBgTileTableEntry_803B91C_result){ R1, R2, R3, G(Rec_init_copy_data_object, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* copyData_8049AAC: one-time display setup. Clears VRAM and the GFX buffer,
 * copies the init data, decompresses the tile/palette table at byte_8049AD8,
 * blits two BG tile-table entries, then clears the state byte at offset 0x18
 * of the object whose pointer the last blit leaves in r5. */
static void init_copy_data(void) {
    call_zeroFillVRAM_copyData_8049AAC();
    call_ZeroFillGFX30025c0_copyData_8049AAC();
    call_copyMemory_8001850_copyData_8049AAC();
    call_decompAndCopyData_copyData_8049AAC(A_byte_8049AD8);

    call_toolkit_blitBgTileTableEntry_803B91C(4);
    call_toolkit_blitBgTileTableEntry_803B91C_result blit5 =
        call_toolkit_blitBgTileTableEntry_803B91C(5);

    /* The original stores through r5 as the second blit left it. */
    Rec_init_copy_data_object *object = blit5.r5;
    object->unk_18 = 0;
}

/* copyData_8049AAC: no arguments. r5 is restored to its entry value on return,
 * as the original's pop does. */
Next copyData_8049AAC(void) {
    Rec_copy_init_data_obj *entry_r5 = G(Rec_copy_init_data_obj, R5);
    init_copy_data();
    R5 = (u32)(uintptr_t)entry_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_queueSlotIcons ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_t1_testFlagBit_result;
/* register form: generated wrapper: t1_testFlagBit has no typed C interface yet */
static inline call_t1_testFlagBit_result call_t1_testFlagBit(u32 r0) {
    R0 = r0;
    GUEST_CALL(t1_testFlagBit);
    return (call_t1_testFlagBit_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_ow_checkJackInFlag_result;
/* register form: generated wrapper: ow_checkJackInFlag has no typed C interface yet */
static inline call_ow_checkJackInFlag_result call_ow_checkJackInFlag(void) {
    GUEST_CALL(ow_checkJackInFlag);
    return (call_ow_checkJackInFlag_result){ R0 };
}

typedef struct { u32 r1; } call_rfu_lookupSlotDataPointers_803C440_result;
/* register form: generated wrapper: rfu_lookupSlotDataPointers_803C440 has no typed C interface yet */
static inline call_rfu_lookupSlotDataPointers_803C440_result call_rfu_lookupSlotDataPointers_803C440(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_lookupSlotDataPointers_803C440);
    return (call_rfu_lookupSlotDataPointers_803C440_result){ R1 };
}

/* register form: generated wrapper: sub_8146738 has no typed C interface yet */
static inline u32 call_sub_8146738(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_8146738);
    return R0;
}

/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline void call_CopyWords_submenu_queueSlotIcons(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_submenu_queueSlotIcons;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_submenu_queueSlotIcons call_sprite_queueOamEntryThunk_802FE28_submenu_queueSlotIcons(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_submenu_queueSlotIcons){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_submenu_queueSlotIcons;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_submenu_queueSlotIcons call_QueueEightWordAlignedGFXTransfer_submenu_queueSlotIcons(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_submenu_queueSlotIcons){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4; } call_sub_8132A50_result;
/* register form: generated wrapper: sub_8132A50 has no typed C interface yet */
static inline call_sub_8132A50_result call_sub_8132A50(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_8132A50);
    return (call_sub_8132A50_result){ R0, R1, R2, R3, R4 };
}

/* Queue one slot's icon graphics and OAM entry if the slot is in use and has jacked in.
 * Slots are 0..3. */
static void queue_slot_icon(u32 slot) {
    u32 slotBit = 1u << slot;
    if (call_t1_testFlagBit(slotBit).z)
        return;                                         /* slot not in use */
    if ((s32)slot >= (s32)call_ow_checkJackInFlag().r0)
        return;                                         /* not yet jacked in */

    u32 slotData = call_rfu_lookupSlotDataPointers_803C440(slot).r1;
    u32 info = call_sub_8146738(slotData);
    u32 iconIndex = info & 0xF;                         /* selects icon palette and tile */
    u32 iconRow = info >> 4;                            /* selects the text-script row */

    /* Copy this icon's palette into the slot's transfer buffer. */
    u32 paletteSrc = off_8049C84[iconIndex];
    u32 paletteDst = off_8049C70[slot];
    call_CopyWords_submenu_queueSlotIcons(paletteSrc, paletteDst, 0x20);

    /* Queue the slot's OAM entry: base tile plus palette bank. */
    u32 paletteBank = (u32)dword_8049C68[slot] << 12;
    u32 tile = 0xB30 + (u32)byte_8049C58[iconIndex];
    u32 oamAttr = tile | paletteBank;
    call_sprite_queueOamEntryThunk_802FE28_submenu_queueSlotIcons(0x40110020 + slot * 32, oamAttr, 2, 0);

    /* Queue the text-row graphics and the slot's icon transfer. */
    call_QueueEightWordAlignedGFXTransfer_submenu_queueSlotIcons(A_eTextScript202BA04 + (iconRow << 9),
                                          0x6016E00 + (slot << 9), 0x200);
    call_sub_8132A50(0xA6, 0x13 + slot * 32, 1, 0x370 + slot * 16);
}

/* Run queue_slot_icon for each of the four slots. */
void queue_all_slot_icons(void) {
    for (u32 slot = 0; slot < 4; slot++)
        queue_slot_icon(slot);
}

/* submenu_queueSlotIcons: no arguments. The loop always ends with cmp r4, #4 (r4 == 4),
 * so the final flags are those of 4 - 4. Other output registers are left by the callees. */
Next submenu_queueSlotIcons(void) {
    queue_all_slot_icons();
    SET_FLAGS_CMP(4, 4);
    RETURN_TO_CALLER();
}

/* ── sub_8049CBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_CopyBytes_result_sub_8049CBC;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_sub_8049CBC call_CopyBytes_sub_8049CBC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_sub_8049CBC){ R2 };
}

typedef struct { u32 r0, r3, r5; bool c, v; } call_sub_803C132_result;
/* register form: generated wrapper: list_countEntriesToEndMarker_803C132 has no typed C interface yet */
static inline call_sub_803C132_result call_sub_803C132(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(list_countEntriesToEndMarker_803C132);
    return (call_sub_803C132_result){ R0, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copy two 0x20-byte blocks from the shared work RAM buffer into the
 * block at `block`, then store a status byte for each of two sub-blocks
 * (at +0x10 and +0x11). Each status comes from list_countEntriesToEndMarker_803C132.
 * The second status call takes the block pointer that the first call
 * left in r5, and each store uses the r5 that its own call returned. */
void fill_block_status(u32 block) {
    u32 shared_buf = A_word_2001800;

    call_CopyBytes_sub_8049CBC(shared_buf + 0x08, block + 0x30, 0x20);
    call_CopyBytes_sub_8049CBC(shared_buf + 0x28, block + 0x90, 0x20);

    call_sub_803C132_result first = call_sub_803C132(0x10, 0x30, block);
    ST8(first.r5 + 0x10, first.r0);

    call_sub_803C132_result second = call_sub_803C132(0x11, 0x90, first.r5);
    ST8(second.r5 + 0x11, second.r0);
}

/* sub_8049CBC: 08049CBC-08049CF8 THUMB, bn6f asm03_2.s:6577
 *   inputs:  r5 lr
 *   outputs: c v r1 r2 r3 r5   (left by the last callee, list_countEntriesToEndMarker_803C132)
 *   clobbers: nz r0 lr
 *   preserved: r4 r5 r6 r7 */
Next sub_8049CBC(void) {
    fill_block_status(R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_initTextLineBuffer_8049CF8 ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_words(u32 dst, u32 byte_count) {
    zero_fill_by_word(dst, byte_count);
}

/* register form: calls HalfwordFill outside this file, which has no typed C interface yet */
static void fill_halfwords(u32 dst, u32 count, u32 value) {
    R0 = dst;
    R1 = count;
    R2 = value;
    GUEST_CALL(HalfwordFill);
}

/* Register state the original leaves behind: r2/r3 still hold the fill value
 * setup from the last HalfwordFill call (HalfwordFill preserves them), and
 * r4-r7 are untouched. */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
} ExitRegs;

/* Clear the 0x48-byte work buffer at word_2001800, then lay down blank
 * background tiles (0xE5E5 halfwords) in its two 0x20-entry lines and set
 * each line's trailing attribute byte to 0xE6. */
static ExitRegs init_work_buffer(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    u32 work = A_word_2001800;

    call_zero_fill_words(work, 0x48);

    fill_halfwords(work + 8, 0x20, 0xE5E5);
    ST8(work + 0x18, 0xE6);   /* byte_2001818 */

    fill_halfwords(work + 0x28, 0x20, 0xE5E5);
    ST8(work + 0x3C, 0xE6);   /* byte_200183C */

    /* The original still carries the last fill's argument values in r2/r3. */
    {
        ExitRegs out = { 0xE5E5, 0xE5 << 8, r4, r5, r6, r7 };
        return out;
    }
}

/* chatbox_initTextLineBuffer_8049CF8: r2/r3 exit as the last fill setup left them; r4-r7 preserved. */
Next chatbox_initTextLineBuffer_8049CF8(void) {
    ExitRegs out = init_work_buffer(R2, R3, R4, R5, R6, R7);
    R2 = out.r2;
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── sub_8049D3A ── */
/* Set the flag byte at byte_2001802 to 1 (the enable flag, two bytes past word_2001800).
 * Returns the value written, which the caller reads back as the result. */
u32 set_flag_byte_2001802(void) {
    byte_2001802 = 1; /* Enable flag byte of the word_2001800 block */
    return 1;
}

/* sub_8049D3A(lr = return address) -> r1 = 1 */
Next sub_8049D3A(void) {
    R1 = set_flag_byte_2001802();
    RETURN_TO_CALLER();
}

/* ── chatbox_readStateFlagByte_8049D42 ── */
/* Reads the chatbox state flag byte (offset 2 of the word at 0x2001800). */
u32 load_status_byte(void) {
    return byte_2001802; /* State flag byte */
}

/* chatbox_readStateFlagByte_8049D42() -> state flag byte; the N/Z flags are set from it (tst) */
Next chatbox_readStateFlagByte_8049D42(void) {
    R0 = load_status_byte();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8049D4A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 remaining_count;   /* CopyBytes r2 on return */
    u32 end_address;       /* CopyBytes r3 on return */
} call_CopyBytes_result_sub_8049D4A;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_sub_8049D4A call_CopyBytes_sub_8049D4A(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_sub_8049D4A){ R2, R3 };
}

/* Byte sizes and offsets of the two palette slices in the animation source and buffer. */
enum {
    PALETTE_SLICE_BYTES      = 0x20,  /* one tile block copied per call */
    SLICE_A_SOURCE_OFFSET    = 0x70,  /* first slice inside the compressed source table */
    SLICE_A_BUFFER_OFFSET    = 0x08,  /* first slice inside the staging buffer */
    SLICE_B_SOURCE_OFFSET    = 0xD0,  /* second slice inside the compressed source table */
    SLICE_B_BUFFER_OFFSET    = 0x28,  /* second slice inside the staging buffer */
};

/* Copy two 32-byte palette slices from the source table into the staging buffer:
 * source +0x70 -> buffer +0x08, then source +0xD0 -> buffer +0x28. */
void copy_palette_slices_to_buffer(void) {
    call_CopyBytes_sub_8049D4A(A_eS200A290 + SLICE_A_SOURCE_OFFSET,
                               A_word_2001800 + SLICE_A_BUFFER_OFFSET,
                               PALETTE_SLICE_BYTES);
    call_CopyBytes_sub_8049D4A(A_eS200A290 + SLICE_B_SOURCE_OFFSET,
                               A_word_2001800 + SLICE_B_BUFFER_OFFSET,
                               PALETTE_SLICE_BYTES);
}

/* sub_8049D4A: no register inputs beyond lr; outputs r2/r3 are left by the second CopyBytes call. */
Next sub_8049D4A(void) {
    copy_palette_slices_to_buffer();
    RETURN_TO_CALLER();
}

/* ── storeNextRngSeed_8049D70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_sub_8049D70(void) {
    return advance_rng_GetRNG().result;
}

/* Advance the RNG and save the low half of the new value as the stored seed. */
void store_random_seed(void) {
    u32 new_seed = call_GetRNG_sub_8049D70();
    word_2001800 = new_seed;
}

/* storeNextRngSeed_8049D70(void) */
Next storeNextRngSeed_8049D70(void) {
    store_random_seed();
    RETURN_TO_CALLER();
}

/* ── sub_8049D7C ── */
/* Reads the 16-bit value at word_2001800. ldrh zero-extends it into r0. */
u16 read_word_2001800_halfword(void) {
    return word_2001800;
}

/* sub_8049D7C(lr) -> r0 */
Next sub_8049D7C(void) {
    R0 = read_word_2001800_halfword();
    RETURN_TO_CALLER();
}

/* ── getWorkBufTriplePtrs ── */
/* getWorkBufTriplePtrs: returns three pointers into the work buffer at 0x02001800.
 * Original returns r0 = base + 8, r1 = base + 0x28, r2 = base. */

WorkBufTriplePtrs get_work_buf_triple_ptrs(void) {
    u32 base = A_word_2001800;
    WorkBufTriplePtrs ptrs;
    ptrs.buf_a = base + 8;
    ptrs.buf_b = base + 0x28;
    ptrs.buf_c = base;
    return ptrs;
}

/* getWorkBufTriplePtrs(void) -> r0, r1, r2 (flags untouched; r3 is clobbered) */
Next getWorkBufTriplePtrs(void) {
    WorkBufTriplePtrs ptrs = get_work_buf_triple_ptrs();
    R0 = ptrs.buf_a;
    R1 = ptrs.buf_b;
    R2 = ptrs.buf_c;
    RETURN_TO_CALLER();
}

/* ── chatbox_expandWordTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_text_records(void);
/* generated wrapper: chatbox_buildTextRecordTable_803BEC0 calls its typed function build_text_records directly (C values, no guest registers) */
static inline void call_chatbox_buildTextRecordTable_803BEC0(void) {
    build_text_records();
}

/* Expand the word table by rebuilding the text record table.
 * Takes no arguments and produces no result. The original's push/pop
 * keeps r4-r7 intact, so the typed function leaves them alone. */
static void expand_word_table(void) {
    call_chatbox_buildTextRecordTable_803BEC0();
}

/* chatbox_expandWordTable: no inputs, no output registers to write. */
Next chatbox_expandWordTable(void) {
    expand_word_table();
    RETURN_TO_CALLER();
}

/* ── sub_8049DA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5; } call_sub_803C1BC_result_sub_8049DA0;
/* register form: generated wrapper: sub_803C1BC has no typed C interface yet */
static inline call_sub_803C1BC_result_sub_8049DA0 call_sub_803C1BC_sub_8049DA0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_803C1BC);
    return (call_sub_803C1BC_result_sub_8049DA0){ R5 };
}

/* sub_8049DA0(r0 = a, r1 = b) -> r5
 * Calls sub_803C1BC twice: first with (a, buffer at unk_2001808, 8), then with
 * (b, buffer at unk_2001828, 10). The first call's result is discarded; the second
 * call's r5 is the result. */
static u32 process_two_buffers(u32 a, u32 b) {
    call_sub_803C1BC_sub_8049DA0(a, A_unk_2001808, 8);
    return call_sub_803C1BC_sub_8049DA0(b, A_unk_2001828, 0xA).r5;
}

/* sub_8049DA0(r0 = a, r1 = b) -> r5 (r6, r7 unchanged by this wrapper) */
Next sub_8049DA0(void) {
    R5 = process_two_buffers(R0, R1);
    RETURN_TO_CALLER();
}

/* ── chatbox_convertTwoByteStringsToCharCodes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void convert_byte_string_to_char_codes(u32 src, u32 dst, u32 count, u32 fill_value);
/* generated wrapper: convertByteStringToCharCodes calls its typed function convert_byte_string_to_char_codes directly (C values, no guest registers) */
static inline void call_convertByteStringToCharCodes(u32 src, u32 dst, u32 count, u32 fill_value) {
    convert_byte_string_to_char_codes(src, dst, count, fill_value);
}

/* Converts two byte strings to char codes. The first string's arguments (r0, r1) use
 * length 8, and the second's (r2, r3) use length 0xA. Both calls use a max count of 0x20.
 * The original restores r4-r7 from the stack, so no results are returned. */
static void convert_two_byte_strings(u32 first_r0, u32 first_r1, u32 second_r2, u32 second_r3) {
    call_convertByteStringToCharCodes(first_r0, first_r1, 8, 0x20);
    call_convertByteStringToCharCodes(second_r2, second_r3, 0xA, 0x20);
}

/* chatbox_convertTwoByteStringsToCharCodes(r0..r3 = two string argument pairs) */
Next chatbox_convertTwoByteStringsToCharCodes(void) {
    convert_two_byte_strings(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sub_8049DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_8049DDC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

#define WORK_BLOCK_SIZE 0x1B0
#define MAIN_STATE_4C   0x4C

/* Clear the work block at eS200A290, switch the main jumptable to state 0x4C
 * and set the block's first three halfword fields. */
static void start_main_state_4c(u32 fieldValue) {
    call_ZeroFillByWord_sub_8049DDC(A_eS200A290, WORK_BLOCK_SIZE);

    ST8(LD32(A_eToolkit + oToolkit_MainJumptableIndexPtr), MAIN_STATE_4C);

    ST16(A_word_200A2B2, fieldValue);   /* block + 0x22 */
    ST16(A_word_200A2B4, 8);            /* block + 0x24 */
    ST16(A_word_200A2B6, 1);            /* block + 0x26 */
}

/* sub_8049DDC(r0 = value for the work block's +0x22 field)
 * r5 is left as it was on entry. */
Next sub_8049DDC(void) {
    start_main_state_4c(R0);
    RETURN_TO_CALLER();
}

/* ── cb_8049E04 ── */
/* cb_8049E04: phase-step dispatcher for the E-Reader battle screens.
 *
 * eS200A290 holds the current phase byte. This callback indexes the jump
 * table at off_8049E18 with it and calls the matching handler
 * (chatbox_initNewScreen_8049E28 / submenu_resetVideoDuringFade / chatbox_dispatchSubstateStep_8049E84), passing the
 * phase byte in r1 and a pointer to the phase byte in r5. The handler also
 * sees the dispatcher's own table entry in r0, exactly as the original's
 * "ldr r0,[table,phase]; mov lr,pc; bx r0" leaves the register file.
 * r4-r7 are callee-saved and restored by the trailing pop {r4-r7,pc};
 * r8-r12 end as the handler left them. */

/* r8-r12 as the handler leaves them (r4-r7 come back unchanged). */
struct cb_8049E04_tail {
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
};

/* register form: indirect call through the phase jump table. The handler
 * runs on the live guest register file: r0 = its own table entry (thumb bit
 * set), r1 = phase byte, r5 = &phase byte, with r2/r4/r10 and every other
 * register passed through untouched. Afterwards r4-r7 are put back the way
 * the original's pop {r4-r7,pc} does, and r8-r12 are collected as results. */
static struct cb_8049E04_tail call_phase_handler_cb_8049E04(u32 handler, u32 phase,
                                                 u32 r2in, u32 r4in, u32 r5in,
                                                 u32 r6in, u32 r7in, u32 r10in) {
    R0 = handler;
    R1 = phase;
    R2 = r2in;
    R4 = r4in;
    R5 = A_eS200A290;
    R10 = r10in;
    GUEST_CALL_ADDR(handler);

    /* pop {r4-r7,pc}: the saved low registers come back unchanged. */
    R4 = r4in;
    R5 = r5in;
    R6 = r6in;
    R7 = r7in;

    struct cb_8049E04_tail out;
    out.r8 = R8;
    out.r9 = R9;
    out.r10 = R10;
    out.r11 = R11;
    out.r12 = R12;
    return out;
}

/* Typed body: pick the handler for the current phase and run it. */
static struct cb_8049E04_tail cb_8049E04_body(u32 r2in, u32 r4in, u32 r5in,
                                              u32 r6in, u32 r7in, u32 r10in) {
    u32 phase = eS200A290;
    u32 handler = off_8049E18[phase / sizeof(*off_8049E18)];
    return call_phase_handler_cb_8049E04(handler, phase, r2in, r4in, r5in, r6in, r7in, r10in);
}

Next cb_8049E04(void) {
    struct cb_8049E04_tail out = cb_8049E04_body(R2, R4, R5, R6, R7, R10);
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── chatbox_initNewScreen_8049E28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_chatbox_initNewScreen_8049E28(void) {
    hide_chatbox_visible(&eToolkit);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_chatbox_initNewScreen_8049E28(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

void reset_frame_render_info(void);
/* generated wrapper: renderInfo_8001788 calls its typed function reset_frame_render_info directly (C values, no guest registers) */
static inline void call_renderInfo_8001788_chatbox_initNewScreen_8049E28(void) {
    reset_frame_render_info();
}

void clear_render_mosaic_size(Toolkit *toolkit);
/* generated wrapper: renderInfo_80017A0 calls its typed function clear_render_mosaic_size directly (C values, no guest registers) */
static inline void call_renderInfo_80017A0_chatbox_initNewScreen_8049E28(void) {
    clear_render_mosaic_size(G(Toolkit, A_eToolkit));
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_chatbox_initNewScreen_8049E28(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

u32 reset_all_graphics_state_resetAllGraphicsState_8005F40(void);
/* generated wrapper: resetAllGraphicsState_8005F40 calls its typed function reset_all_graphics_state_resetAllGraphicsState_8005F40 directly (C values, no guest registers) */
static inline void call_resetAllGraphicsState_8005F40_chatbox_initNewScreen_8049E28(void) {
    reset_all_graphics_state_resetAllGraphicsState_8005F40();
}

typedef struct { u32 r5; } call_chatbox_buildTextRecordTable_803BEC0_result_chatbox_initNewScreen_8049E28;
/* register form: generated wrapper: chatbox_buildTextRecordTable_803BEC0 has no typed C interface yet */
static inline call_chatbox_buildTextRecordTable_803BEC0_result_chatbox_initNewScreen_8049E28 call_chatbox_buildTextRecordTable_803BEC0_chatbox_initNewScreen_8049E28(void) {
    GUEST_CALL(chatbox_buildTextRecordTable_803BEC0);
    return (call_chatbox_buildTextRecordTable_803BEC0_result_chatbox_initNewScreen_8049E28){ R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_sprite_loadTilesAndPlaySfx_804A14C_result_chatbox_initNewScreen_8049E28;
/* register form: generated wrapper: sprite_loadTilesAndPlaySfx_804A14C has no typed C interface yet */
static inline call_sprite_loadTilesAndPlaySfx_804A14C_result_chatbox_initNewScreen_8049E28 call_sprite_loadTilesAndPlaySfx_804A14C_chatbox_initNewScreen_8049E28(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadTilesAndPlaySfx_804A14C);
    return (call_sprite_loadTilesAndPlaySfx_804A14C_result_chatbox_initNewScreen_8049E28){ R1, R2, R3, R5 };
}

enum {
    NEW_SCREEN_LCD_CONTROL = 0x40,
    NEW_SCREEN_OVERLAY_PALETTE = 0x11,
    NEW_SCREEN_CHATBOX_STATE = 8,
};

/* Set up the chatbox for a new screen: reset the display and graphics, rebuild the
 * text record table and load the sprite tiles, then restart the chatbox state. */
static void init_chatbox_new_screen(void) {
    call_chatbox_8040818_chatbox_initNewScreen_8049E28();

    call_SetRenderInfoLCDControl_chatbox_initNewScreen_8049E28(NEW_SCREEN_LCD_CONTROL);
    call_renderInfo_8001788_chatbox_initNewScreen_8049E28();
    call_renderInfo_80017A0_chatbox_initNewScreen_8049E28();
    call_toolkit_applyOverlayPalette_80015FC_chatbox_initNewScreen_8049E28(NEW_SCREEN_OVERLAY_PALETTE);
    call_resetAllGraphicsState_8005F40_chatbox_initNewScreen_8049E28();

    /* Both calls hand back the chatbox pointer (r5); the second one takes the first's. */
    u32 table_owner = call_chatbox_buildTextRecordTable_803BEC0_chatbox_initNewScreen_8049E28().r5;
    u32 chatbox = call_sprite_loadTilesAndPlaySfx_804A14C_chatbox_initNewScreen_8049E28(table_owner).r5;

    ST8(chatbox, NEW_SCREEN_CHATBOX_STATE);
    ST8(chatbox + 1, 0); /* sub-state */
}

/* chatbox_initNewScreen_8049E28() */
Next chatbox_initNewScreen_8049E28(void) {
    /* The callees change r4-r7; the caller gets its own values back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_chatbox_new_screen();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_resetVideoDuringFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_submenu_resetVideoDuringFade(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_submenu_resetVideoDuringFade(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_submenu_resetVideoDuringFade(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_submenu_resetVideoDuringFade(void) {
    copy_init_data_blocks();
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_submenu_resetVideoDuringFade(void) {
    hide_chatbox_visible(&eToolkit);
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_submenu_resetVideoDuringFade(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

bool restore_submenu_snapshot(void);
/* generated wrapper: submenu_restoreSnapshot calls its typed function restore_submenu_snapshot directly (C values, no guest registers) */
static inline void call_submenu_restoreSnapshot(void) {
    restore_submenu_snapshot();
}

/* DISPCNT value for the reset: 1D OBJ tile mapping only, with no layers enabled. */
#define RESET_LCD_CONTROL 0x40

/* Clear the submenu's video state and restore the saved snapshot.
 * Does nothing if IsScreenFadeActive returns with Z set.
 * The result registers and flags are whatever the last callee left behind. */
static void reset_video_during_fade(void) {
    if (call_IsScreenFadeActive_submenu_resetVideoDuringFade())
        return;

    /* wipe VRAM and the graphics buffers */
    call_zeroFillVRAM_submenu_resetVideoDuringFade();
    call_ZeroFillGFX30025c0_submenu_resetVideoDuringFade();
    call_copyMemory_8001850_submenu_resetVideoDuringFade();
    call_chatbox_8040818_submenu_resetVideoDuringFade();

    call_SetRenderInfoLCDControl_submenu_resetVideoDuringFade(RESET_LCD_CONTROL);
    call_submenu_restoreSnapshot();
}

/* submenu_resetVideoDuringFade() */
Next submenu_resetVideoDuringFade(void) {
    reset_video_during_fade();
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchSubstateStep_8049E84 ── */
/* Run one substate handler. The handlers return nothing of their own to the dispatcher. */
/* register form: a handler reached through the table may change r4-r7, which the
 * original saves and restores around the call, so callers get them back unchanged. */
static void run_substate_handler_chatbox_dispatchSubstateStep_8049E84(u32 handler, u32 table_offset) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler & ~1u);   /* drop the Thumb bit */

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run the current step of the chatbox / scene / fade sequence.
 * The byte at state+1 is the substate, stored as a byte offset into the
 * handler table (0, 4, 8, ...). */
static void dispatch_chatbox_substate(u32 state) {
    u32 table_offset = LD8(state + 1);
    u32 handler = LD32(A_off_8049E98 + table_offset);

    run_substate_handler_chatbox_dispatchSubstateStep_8049E84(handler, table_offset);
}

/* chatbox_dispatchSubstateStep_8049E84(r5 = state); r2, r4 and r10 pass through to the handler */
Next chatbox_dispatchSubstateStep_8049E84(void) {
    dispatch_chatbox_substate(R5);
    RETURN_TO_CALLER();
}

/* ── battle_initOverlayScene_8049EBC ── */
/* battle_initOverlayScene_8049EBC: scene initializer / fade-in setup.
 * Inputs: r5 = state struct pointer, r10 = preserved across the call, lr = return address.
 * Outputs: r8/r9/r11/r12 untouched (preserved); r10 preserved; ends with state->field_1 = 4. */
Next battle_initOverlayScene_8049EBC(void) {
    Rec_battle_initOverlayScene_8049EBC_state *state = G(Rec_battle_initOverlayScene_8049EBC_state, R5);

    /* Configure LCD for the upcoming transition. */
    R0 = 0x1F40;
    GUEST_CALL(SetRenderInfoLCDControl);

    GUEST_CALL(renderInfo_8001788);
    GUEST_CALL(renderInfo_80017A0);

    /* 0x13 = palette slot count or bg layer id for the fade prep. */
    R0 = 0x13;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);

    GUEST_CALL(battle_resetEStructRecords_8046664);
    GUEST_CALL(copyData_804A0AC);

    /* SetScreenFade(speed=8, target=0x10) -- a two-tone screen fade in. */
    R0 = 8;
    R1 = 0x10;
    GUEST_CALL(SetScreenFade);

    /* Zero out a batch of state flags / counters. */
    ST8((u32)(uintptr_t)state + 8, 0);
    ST8((u32)(uintptr_t)state + 0x1C, 0);
    ST8((u32)(uintptr_t)state + 0x1D, 0);
    ST8((u32)(uintptr_t)state + 0x13, 0);
    ST8((u32)(uintptr_t)state + 0x12, 0);

    GUEST_CALL(chatbox_buildTextRecordTable_803BEC0);
    GUEST_CALL(sprite_loadTilesAndPlaySfx_804A14C);
    GUEST_CALL(sub_803A740);
    GUEST_CALL(sub_803A752);
    GUEST_CALL(sub_8049F20);

    /* Run the per-frame setup hooks twice (idx 0 then idx 1). */
    R0 = 0;
    GUEST_CALL(battle_runSpriteAnimsAndQueueGfx_803BE30);
    R0 = 1;
    GUEST_CALL(battle_runSpriteAnimsAndQueueGfx_803BE30);

    GUEST_CALL(chatbox_8040818);

    /* Mark the next scene state (0x04 = "ready / transitioned in"). */
    ST8((u32)(uintptr_t)state + 1, 4);

    RETURN_TO_CALLER();
}

/* ── sub_8049F20 ── */
/* sub_8049F20(r10 = ?, lr):
 * Call battle_loadBackgroundTileBlockByIndex_803B674 with the args 0x29, 0x2A and 0x2B (then terminate).
 * Preserved: r4 r5 r6 r7. Output: r5 (battle_loadBackgroundTileBlockByIndex_803B674's R5 is observed by callers). */
Next sub_8049F20(void) {
    for (u32 arg = 0x29; (s32)arg <= 0x2C; arg++) {
        R0 = arg;
        GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    }
    RETURN_TO_CALLER();
}

/* ── screenFadeUpdateTick_8049F32 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_screenFadeUpdateTick_8049F32(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_dispatchNetworkScript_803BB2C_result_screenFadeUpdateTick_8049F32;
/* register form: generated wrapper: chatbox_dispatchNetworkScript_803BB2C has no typed C interface yet */
static inline call_chatbox_dispatchNetworkScript_803BB2C_result_screenFadeUpdateTick_8049F32 call_chatbox_dispatchNetworkScript_803BB2C_screenFadeUpdateTick_8049F32(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_dispatchNetworkScript_803BB2C);
    return (call_chatbox_dispatchNetworkScript_803BB2C_result_screenFadeUpdateTick_8049F32){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void store_object_field_28(u32 object, u32 value);
/* generated wrapper: battleObject_setUseCounter_803BB7C calls its typed function store_object_field_28 directly (C values, no guest registers) */
static inline void call_battleObject_setUseCounter_803BB7C_screenFadeUpdateTick_8049F32(u32 value, u32 object) {
    store_object_field_28(object, value);
}

void setup_background_tile_block(u32 r5);
/* generated wrapper: sub_8049F70 calls its typed function setup_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_8049F70_screenFadeUpdateTick_8049F32(u32 r5) {
    setup_background_tile_block(r5);
}

/* While IsScreenFadeActive leaves Z clear, run network script 0x14, set use counter 0xF
 * and move the controlling state to step 8. Then always continue with sub_8049F70.
 * `state` is the r5 work struct; byte 1 holds its current step. */
static void screen_fade_update_tick(u32 script_r4, u32 state) {
    if (!call_IsScreenFadeActive_screenFadeUpdateTick_8049F32()) {
        /* The script dispatcher can hand back a different r5; later steps use that one. */
        state = call_chatbox_dispatchNetworkScript_803BB2C_screenFadeUpdateTick_8049F32(0x14, script_r4, state).r5;
        call_battleObject_setUseCounter_803BB7C_screenFadeUpdateTick_8049F32(0xF, state);
        ST8(state + 1, 8);
    }

    call_sub_8049F70_screenFadeUpdateTick_8049F32(state);
}

/* screenFadeUpdateTick_8049F32(r4, r5 = state struct); r8-r12 are left as sub_8049F70 sets them */
Next screenFadeUpdateTick_8049F32(void) {
    /* r4-r7 are preserved for the caller, though the script dispatcher may change them */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    screen_fade_update_tick(saved_r4, saved_r5);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_8049F50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
sub_803BA64_result copy_chatbox_script_standard_frame(u32 r5_in);
typedef struct { u32 value; u32 value2; u32 value3; } call_sub_803BA64_result;
/* generated wrapper: sub_803BA64 calls its typed function copy_chatbox_script_standard_frame directly (C values, no guest registers) */
static inline call_sub_803BA64_result call_sub_803BA64(u32 r5_in) {
    sub_803BA64_result result = copy_chatbox_script_standard_frame(r5_in);
    return (call_sub_803BA64_result){ result.r2, result.r3, result.r5 };
}

typedef struct { u32 r1, r5; } call_sub_803BAE2_result;
/* register form: generated wrapper: sub_803BAE2 has no typed C interface yet */
static inline call_sub_803BAE2_result call_sub_803BAE2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_803BAE2);
    return (call_sub_803BAE2_result){ R1, R5 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_sub_803B522_result;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result call_sub_803B522(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5; } call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F50;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F50 call_battle_loadBackgroundTileBlockByIndex_803B674_sub_8049F50(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F50){ R4, R5 };
}

typedef struct { u32 r0; } call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_result;
/* register form: generated wrapper: battleObject_stepAndDrawTileBlockAtRow_803A8B4 has no typed C interface yet */
static inline call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_result call_battleObject_stepAndDrawTileBlockAtRow_803A8B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stepAndDrawTileBlockAtRow_803A8B4);
    return (call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_result){ R0 };
}

/* Run the battle background setup steps in order, then load tile block 0x28 and do
 * its first step-and-draw. Each step hands its registers on to the next one. */
static void load_battle_background(u32 r5) {
    call_sub_803BA64_result first = call_sub_803BA64(r5);
    call_sub_803BAE2_result second = call_sub_803BAE2(0, first.value3);

    call_sub_803B522(0x0A, second.r1, first.value, first.value2);

    call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F50 block =
        call_battle_loadBackgroundTileBlockByIndex_803B674_sub_8049F50(0x28);
    call_battleObject_stepAndDrawTileBlockAtRow_803A8B4(1, block.r5);
}

/* sub_8049F50(r5, r10) -> r0 (left by the last callee); r4 and r5 are kept */
Next sub_8049F50(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    load_battle_background(saved_r5);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_8049F70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
sub_803BA64_result copy_chatbox_script_standard_frame(u32 r5_in);
typedef struct { u32 value; u32 value2; u32 value3; } call_sub_803BA64_result_sub_8049F70;
/* generated wrapper: sub_803BA64 calls its typed function copy_chatbox_script_standard_frame directly (C values, no guest registers) */
static inline call_sub_803BA64_result_sub_8049F70 call_sub_803BA64_sub_8049F70(u32 r5_in) {
    sub_803BA64_result result = copy_chatbox_script_standard_frame(r5_in);
    return (call_sub_803BA64_result_sub_8049F70){ result.r1, result.r2, result.r3 };
}

typedef struct { u32 r4, r5, r8, r9, r10, r11, r12; } call_sub_803B522_result_sub_8049F70;
/* register form: generated wrapper: sub_803B522 has no typed C interface yet */
static inline call_sub_803B522_result_sub_8049F70 call_sub_803B522_sub_8049F70(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803B522);
    return (call_sub_803B522_result_sub_8049F70){ R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5; } call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F70;
/* register form: generated wrapper: battle_loadBackgroundTileBlockByIndex_803B674 has no typed C interface yet */
static inline call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F70 call_battle_loadBackgroundTileBlockByIndex_803B674_sub_8049F70(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadBackgroundTileBlockByIndex_803B674);
    return (call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F70){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_result_sub_8049F70;
/* register form: generated wrapper: battleObject_stepAndDrawTileBlockAtRow_803A8B4 has no typed C interface yet */
static inline call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_result_sub_8049F70 call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_sub_8049F70(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_stepAndDrawTileBlockAtRow_803A8B4);
    return (call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_result_sub_8049F70){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SETUP_803B522_ARG = 0xA,
    SETUP_TILE_BLOCK_INDEX = 0x28,
    SETUP_TILE_BLOCK_ROW = 1
};

/* Set up a battle background: run the two preparation routines, load background
 * tile block 0x28, then step and draw it at row 1. */
void setup_background_tile_block(u32 r5) {
    call_sub_803BA64_result_sub_8049F70 prepared = call_sub_803BA64_sub_8049F70(r5);
    call_sub_803B522_sub_8049F70(SETUP_803B522_ARG, prepared.value, prepared.value2, prepared.value3);

    /* the loader hands back the r5 that the draw step works on */
    call_battle_loadBackgroundTileBlockByIndex_803B674_result_sub_8049F70 loaded =
        call_battle_loadBackgroundTileBlockByIndex_803B674_sub_8049F70(SETUP_TILE_BLOCK_INDEX);
    call_battleObject_stepAndDrawTileBlockAtRow_803A8B4_sub_8049F70(SETUP_TILE_BLOCK_ROW, loaded.r5);
}

/* sub_8049F70(r5) */
Next sub_8049F70(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    setup_background_tile_block(saved_r5);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_8049F8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8049F8A(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

DecResult decrement_use_counter(u32 *counter_addr);
/* generated wrapper: object_consumeUseCounter_803BB80 calls its typed function decrement_use_counter directly (C values, no guest registers) */
static inline bool call_object_consumeUseCounter_803BB80_sub_8049F8A(u32 r5) {
    DecResult result = decrement_use_counter(G(u32, r5 + 0x28));
    return result.result == 0;
}

void setup_background_tile_block(u32 r5);
/* generated wrapper: sub_8049F70 calls its typed function setup_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_8049F70_sub_8049F8A(u32 r5) {
    setup_background_tile_block(r5);
}

/* If chatbox flag 0x80 is not set and consuming a use from the object's use
 * counter gives a non-zero result, write 0x0C to byte 1 of the struct at r5.
 * sub_8049F70 then runs in every case; it leaves r8-r12 as this function's
 * outputs. */
static void consume_use_then_run_8049F70(u32 self) {
    if (call_chatbox_mask_eFlags2009F38_sub_8049F8A(0x80)) {
        if (!call_object_consumeUseCounter_803BB80_sub_8049F8A(self))
            ST8(self + 1, 0x0C);
    }
    call_sub_8049F70_sub_8049F8A(self);
}

/* sub_8049F8A(r5 = object) */
Next sub_8049F8A(void) {
    consume_use_then_run_8049F70(R5);
    RETURN_TO_CALLER();
}

/* ── battleObj_dispatchSubstateAndRefresh_8049FA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r10; bool z, n, v; } call_submenu_chipSelectCursorMove_result_battleObj_dispatchSubstateAndRefresh_8049FA4;
/* register form: generated wrapper: submenu_chipSelectCursorMove has no typed C interface yet */
static inline call_submenu_chipSelectCursorMove_result_battleObj_dispatchSubstateAndRefresh_8049FA4 call_submenu_chipSelectCursorMove_battleObj_dispatchSubstateAndRefresh_8049FA4(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_chipSelectCursorMove);
    return (call_submenu_chipSelectCursorMove_result_battleObj_dispatchSubstateAndRefresh_8049FA4){ R0, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r5, r8, r9, r10, r11, r12; } call_sub_8049F50_result;
/* register form: generated wrapper: sub_8049F50 has no typed C interface yet */
static inline call_sub_8049F50_result call_sub_8049F50(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8049F50);
    return (call_sub_8049F50_result){ R0, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_submenu_drawOverlayFrameTiles_803BC7C_result;
/* register form: generated wrapper: submenu_drawOverlayFrameTiles_803BC7C has no typed C interface yet */
static inline call_submenu_drawOverlayFrameTiles_803BC7C_result call_submenu_drawOverlayFrameTiles_803BC7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(submenu_drawOverlayFrameTiles_803BC7C);
    return (call_submenu_drawOverlayFrameTiles_803BC7C_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run one submenu substate handler through its code address.
 * r0 holds the handler address and r1 the table base, as at the original `bx r0`. */
static u32 run_substate_handler(u32 handler, u32 table) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Per-frame submenu update: handle the chip-select cursor input, run the handler
 * for the resulting action (if any), then refresh the submenu and its overlay frame. */
static void update_chip_select_submenu(u32 r2, u32 menu_state) {
    call_submenu_chipSelectCursorMove_result_battleObj_dispatchSubstateAndRefresh_8049FA4 cursor =
        call_submenu_chipSelectCursorMove_battleObj_dispatchSubstateAndRefresh_8049FA4(1, r2, menu_state);

    if (!cursor.z) {
        /* cursor.r0 is the action id; entry 0 of the table is unused */
        u32 handler = LD32(A_dword_8049FC8 + (cursor.r0 << 2));
        run_substate_handler(handler, A_dword_8049FC8);
    }

    call_sub_8049F50_result refreshed = call_sub_8049F50(cursor.r5);
    call_submenu_drawOverlayFrameTiles_803BC7C(refreshed.r0, refreshed.r5);
}

/* battleObj_dispatchSubstateAndRefresh_8049FA4(r2, r5 = submenu state)
 * r8-r12 are left as the callees set them. */
Next battleObj_dispatchSubstateAndRefresh_8049FA4(void) {
    update_chip_select_submenu(R2, R5);
    RETURN_TO_CALLER();
}

/* ── t3_waitChatboxThenFadeout ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_t3_waitChatboxThenFadeout(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_t3_waitChatboxThenFadeout;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_t3_waitChatboxThenFadeout call_chatbox_GetState_8045F4C_t3_waitChatboxThenFadeout(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_t3_waitChatboxThenFadeout){ R0 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_t3_waitChatboxThenFadeout;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_t3_waitChatboxThenFadeout call_SetScreenFade_t3_waitChatboxThenFadeout(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_t3_waitChatboxThenFadeout){ G(SubMenu, R5) };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8049F70_result_t3_waitChatboxThenFadeout;
/* register form: generated wrapper: sub_8049F70 has no typed C interface yet */
static inline call_sub_8049F70_result_t3_waitChatboxThenFadeout call_sub_8049F70_t3_waitChatboxThenFadeout(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_8049F70);
    return (call_sub_8049F70_result_t3_waitChatboxThenFadeout){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Macros for the chatbox wait/fade-out state machine. */
#define CHATBOX_FLAG_MASK       0x80   /* event flag checked by chatbox_mask_eFlags2009F38 */
#define FADE_OUT_ARG0           0x0C   /* SetScreenFade arguments for the fade-out */
#define FADE_OUT_ARG1           0x10
#define STATE_CHATBOX_CLOSE     0x0C   /* value written to the state byte at offset 1 */
#define STATE_FADE_DONE         0x14   /* value written after the fade-out starts */

/* Wait while the chatbox flag is set. Once it clears and the chatbox reports
 * idle, start the fade-out and move the state byte on. Otherwise close the chatbox
 * state. Always ends by running sub_8049F70 with the current state pointer. */
static void t3_wait_chatbox_then_fadeout(SubMenu *state_ptr) {
    if (call_chatbox_mask_eFlags2009F38_t3_waitChatboxThenFadeout(CHATBOX_FLAG_MASK)) {
        if (call_chatbox_GetState_8045F4C_t3_waitChatboxThenFadeout().r0 != 0) {
            state_ptr->JumpOffset01 = STATE_CHATBOX_CLOSE;
        } else {
            state_ptr = call_SetScreenFade_t3_waitChatboxThenFadeout(FADE_OUT_ARG0, FADE_OUT_ARG1).r5;
            state_ptr->JumpOffset01 = STATE_FADE_DONE;
        }
    }
    call_sub_8049F70_t3_waitChatboxThenFadeout(state_ptr);
}

/* t3_waitChatboxThenFadeout (0x08049FE0): r5 = state pointer. */
Next t3_waitChatboxThenFadeout(void) {
    u32 entry_r5 = R5;
    t3_wait_chatbox_then_fadeout(G(SubMenu, entry_r5));
    R5 = entry_r5;   /* the original's pop restores r5 */
    RETURN_TO_CALLER();
}

/* ── sub_804A00A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sub_804A00A(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { Rec_update_fade_sprite_state *r5; } call_sprite_loadTilesAndPlaySfx_804A14C_result;
/* register form: generated wrapper: sprite_loadTilesAndPlaySfx_804A14C has no typed C interface yet */
static inline call_sprite_loadTilesAndPlaySfx_804A14C_result call_sprite_loadTilesAndPlaySfx_804A14C(Rec_update_fade_sprite_state *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_loadTilesAndPlaySfx_804A14C);
    return (call_sprite_loadTilesAndPlaySfx_804A14C_result){ G(Rec_update_fade_sprite_state, R5) };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8049F70_result_sub_804A00A;
/* register form: generated wrapper: sub_8049F70 has no typed C interface yet */
static inline call_sub_8049F70_result_sub_804A00A call_sub_8049F70_sub_804A00A(Rec_update_fade_sprite_state *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_8049F70);
    return (call_sub_8049F70_result_sub_804A00A){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fade-aware sprite update: while a screen fade is running, set up the sprite
 * state at `state` (sprite_loadTilesAndPlaySfx_804A14C may replace it), then
 * always run the sub_8049F70 update with the current state pointer.
 * The callee's result registers and flags are left in place for the caller. */
static void update_fade_sprite(Rec_update_fade_sprite_state *state) {
    if (!call_IsScreenFadeActive_sub_804A00A()) {       /* Z clear: a fade is active */
        state = call_sprite_loadTilesAndPlaySfx_804A14C(state).r5;
        state->unk_00 = 4;                        /* state byte 0 = 4 */
        state->unk_01 = 0;                    /* state byte 1 = 0 */
    }
    call_sub_8049F70_sub_804A00A(state);
}

/* sub_804A00A(r5 = sprite state, r10 = toolkit) -> callee's registers and flags */
Next sub_804A00A(void) {
    update_fade_sprite(G(Rec_update_fade_sprite_state, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_stateStep_804A024 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_stateStep_804A024(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_chatbox_stateStep_804A024;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_chatbox_stateStep_804A024 call_chatbox_GetState_8045F4C_chatbox_stateStep_804A024(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_chatbox_stateStep_804A024){ R0 };
}

typedef struct { u32 r5; } call_SetScreenFade_result_chatbox_stateStep_804A024;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_chatbox_stateStep_804A024 call_SetScreenFade_chatbox_stateStep_804A024(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_chatbox_stateStep_804A024){ R5 };
}

void setup_background_tile_block(u32 r5);
/* generated wrapper: sub_8049F70 calls its typed function setup_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_8049F70_chatbox_stateStep_804A024(u32 r5) {
    setup_background_tile_block(r5);
}

/* Byte 1 of the chatbox script state (r5) holds the current step. */
enum {
    CHATBOX_STATE_STEP        = 0x01,
    CHATBOX_STEP_STILL_BUSY   = 0x0C,
    CHATBOX_STEP_FADE_STARTED = 0x20,
    CHATBOX_FLAG_HOLD_STEP    = 0x80
};

/* Advance the chatbox script's step, then run the common chatbox update.
 * While chatbox flag 0x80 is set, the step is left alone. */
static void chatbox_advance_step(u32 chatbox) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_stateStep_804A024(CHATBOX_FLAG_HOLD_STEP)) {
        if (call_chatbox_GetState_8045F4C_chatbox_stateStep_804A024().r0 != 0) {
            ST8(chatbox + CHATBOX_STATE_STEP, CHATBOX_STEP_STILL_BUSY);
        } else {
            /* Chatbox idle: start the screen fade and move on. */
            chatbox = call_SetScreenFade_chatbox_stateStep_804A024(0x0C, 0x10).r5;
            ST8(chatbox + CHATBOX_STATE_STEP, CHATBOX_STEP_FADE_STARTED);
        }
    }

    call_sub_8049F70_chatbox_stateStep_804A024(chatbox);
}

/* chatbox_stateStep_804A024(r5 = chatbox state); r8-r12 are left as sub_8049F70 sets them */
Next chatbox_stateStep_804A024(void) {
    chatbox_advance_step(R5);
    RETURN_TO_CALLER();
}

/* ── e_condInitSceneListSetup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_e_condInitSceneListSetup(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

ChatboxTailResult reclaim_free_list_tail(const u8 *chatbox, u32 count_index, u8 *list, u32 list_address, u32 list_offset);
/* generated wrapper: chatbox_reclaimFreeListTail_803C0BE calls its typed function reclaim_free_list_tail directly (C values, no guest registers) */
static inline u8 *call_chatbox_reclaimFreeListTail_803C0BE_e_condInitSceneListSetup(u32 count_index, u32 list_offset, u8 *chatbox) {
    reclaim_free_list_tail(chatbox, count_index, G(u8, (u32)(uintptr_t)chatbox + list_offset), (u32)(uintptr_t)chatbox + list_offset, list_offset);
    return chatbox;
}

u32 count_entries_to_end_marker(const u8 *entry);
typedef struct { u32 result; u8 *value; } call_list_countEntriesToEndMarker_803C132_result_e_condInitSceneListSetup;
/* generated wrapper: list_countEntriesToEndMarker_803C132 calls its typed function count_entries_to_end_marker directly (C values, no guest registers) */
static inline call_list_countEntriesToEndMarker_803C132_result_e_condInitSceneListSetup call_list_countEntriesToEndMarker_803C132_e_condInitSceneListSetup(u32 unused_r0, u32 r1, u8 *r5) {
    u32 result = count_entries_to_end_marker(G(u8, (u32)(uintptr_t)r5 + r1));
    return (call_list_countEntriesToEndMarker_803C132_result_e_condInitSceneListSetup){ result, r5 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_8049F70_result;
/* register form: generated wrapper: sub_8049F70 has no typed C interface yet */
static inline call_sub_8049F70_result call_sub_8049F70(u8 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_8049F70);
    return (call_sub_8049F70_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Scene-list setup: if the gate flag 0x80 is set, clear the flag byte at +0x13,
 * reclaim the free-list tail, and store the entry count at +0x10 and 0x0C at +1.
 * Then run the shared tail, sub_8049F70. Callees may return an updated list
 * pointer (r5), which the original keeps using for the later stores. */
static void init_scene_list_setup(u8 *list) {
    if (call_chatbox_mask_eFlags2009F38_e_condInitSceneListSetup(0x80)) {
        list[19] = 0;
        list = call_chatbox_reclaimFreeListTail_803C0BE_e_condInitSceneListSetup(0x10, 0x30, list);

        call_list_countEntriesToEndMarker_803C132_result_e_condInitSceneListSetup count =
            call_list_countEntriesToEndMarker_803C132_e_condInitSceneListSetup(0x10, 0x30, list);
        list = count.value;
        list[16] = count.result;
        list[1] = 0x0C;
    }
    /* The tail call's wrapper leaves its r0/r1/flags results in the guest state. */
    call_sub_8049F70(list);
}

/* Thin adapter: r5 = scene-list object. Outputs come from the tail call. */
Next e_condInitSceneListSetup(void) {
    init_scene_list_setup(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── sceneUpdate_804A078 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_sceneUpdate_804A078(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void copy_chip_data_to_queue_slot(u32 index);
/* generated wrapper: battle_copyChipDataToQueueSlot_804A230 calls its typed function copy_chip_data_to_queue_slot directly (C values, no guest registers) */
static inline void call_battle_copyChipDataToQueueSlot_804A230(u32 index) {
    copy_chip_data_to_queue_slot(index);
}

void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_sceneUpdate_804A078(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_sceneUpdate_804A078(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_sceneUpdate_804A078(void) {
    copy_init_data_blocks();
}

u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control);
/* generated wrapper: SetRenderInfoLCDControl calls its typed function set_render_info_lcd_control_SetRenderInfoLCDControl directly (C values, no guest registers) */
static inline void call_SetRenderInfoLCDControl_sceneUpdate_804A078(u32 lcd_control) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)lcd_control);
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818_sceneUpdate_804A078(void) {
    hide_chatbox_visible(&eToolkit);
}

bool restore_submenu_snapshot(void);
/* generated wrapper: submenu_restoreSnapshot calls its typed function restore_submenu_snapshot directly (C values, no guest registers) */
static inline void call_submenu_restoreSnapshot_sceneUpdate_804A078(void) {
    restore_submenu_snapshot();
}

void setup_background_tile_block(u32 r5);
/* generated wrapper: sub_8049F70 calls its typed function setup_background_tile_block directly (C values, no guest registers) */
static inline void call_sub_8049F70_sceneUpdate_804A078(u32 r5) {
    setup_background_tile_block(r5);
}

/* Scene-state field handed to the chip data queue when the scene is torn down. */
#define SCENE_CHIP_DATA_ARG_OFFSET 0x22
/* LCD control value used after teardown: only 1D OBJ tile mapping is enabled. */
#define SCENE_TEARDOWN_LCD_CONTROL 0x40

/* Scene-update hook. While a screen fade is active, run the normal scene
 * handler. Once no fade is active, clear the scene's graphics, reset the LCD
 * and chatbox, and restore the submenu snapshot. */
static void update_scene_804A078(u32 scene_state) {
    /* IsScreenFadeActive: Z set means the teardown branch is not taken. */
    if (call_IsScreenFadeActive_sceneUpdate_804A078()) {
        call_sub_8049F70_sceneUpdate_804A078(scene_state);
        return;
    }

    call_battle_copyChipDataToQueueSlot_804A230(LD16(scene_state + SCENE_CHIP_DATA_ARG_OFFSET));
    call_zeroFillVRAM_sceneUpdate_804A078();
    call_ZeroFillGFX30025c0_sceneUpdate_804A078();
    call_copyMemory_8001850_sceneUpdate_804A078();
    call_SetRenderInfoLCDControl_sceneUpdate_804A078(SCENE_TEARDOWN_LCD_CONTROL);
    call_chatbox_8040818_sceneUpdate_804A078();
    call_submenu_restoreSnapshot_sceneUpdate_804A078();
}

/* sceneUpdate_804A078(r5 = scene state); r8-r12 are left as the callees set them. */
Next sceneUpdate_804A078(void) {
    u32 scene_state = R5;
    update_scene_804A078(scene_state);
    R5 = scene_state; /* chatbox_8040818 changes r5; the original restores it */
    RETURN_TO_CALLER();
}

/* ── copyData_804A0AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_copyData_804A0AC(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_copyData_804A0AC(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_copyData_804A0AC(void) {
    copy_init_data_blocks();
}

typedef struct { u32 r4, r5, r6, r7; } call_decompAndCopyData_result_copyData_804A0AC;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_copyData_804A0AC call_decompAndCopyData_copyData_804A0AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_copyData_804A0AC){ R4, R5, R6, R7 };
}

typedef struct { u32 r2; } call_toolkit_blitBgTileTableEntry_803B91C_result_copyData_804A0AC;
/* register form: generated wrapper: toolkit_blitBgTileTableEntry_803B91C has no typed C interface yet */
static inline call_toolkit_blitBgTileTableEntry_803B91C_result_copyData_804A0AC call_toolkit_blitBgTileTableEntry_803B91C_copyData_804A0AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_blitBgTileTableEntry_803B91C);
    return (call_toolkit_blitBgTileTableEntry_803B91C_result_copyData_804A0AC){ R2 };
}

/* Offsets of the halfwords in RenderInfo that get nudged. They look like the
 * BG1 and BG2 scroll positions, but that is inferred from the layout. */
enum {
    RENDER_BG1_X = 0x14,
    RENDER_BG1_Y = 0x16,
    RENDER_BG2_X = 0x18,
    RENDER_BG2_Y = 0x1A
};

static void subtract_from_halfword(u32 addr, u32 amount) {
    ST16(addr, LD16(addr) - amount);
}

/* Set up this screen's graphics: clear the old ones, load the new set,
 * offset two background layers and draw BG tile table entry 3. */
void load_screen_graphics_copyData_804A0AC(void) {
    call_zeroFillVRAM_copyData_804A0AC();
    call_ZeroFillGFX30025c0_copyData_804A0AC();
    call_copyMemory_8001850_copyData_804A0AC();

    /* Decompress or copy every entry of the graphics list. */
    call_decompAndCopyData_copyData_804A0AC(A_byte_804A0E8);

    u32 render_info = LD32(A_eToolkit + oToolkit_RenderInfoPtr);
    subtract_from_halfword(render_info + RENDER_BG1_Y, 4);
    subtract_from_halfword(render_info + RENDER_BG1_X, 2);
    subtract_from_halfword(render_info + RENDER_BG2_Y, 2);
    subtract_from_halfword(render_info + RENDER_BG2_X, 4);

    call_toolkit_blitBgTileTableEntry_803B91C_copyData_804A0AC(3);
}

/* copyData_804A0AC(r10 = toolkit); r4-r7 are preserved */
Next copyData_804A0AC(void) {
    /* decompAndCopyData changes r4-r7, so they are restored as the original's pop does. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    load_screen_graphics_copyData_804A0AC();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_loadTilesAndPlaySfx_804A14C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_CopyBytes_result_sprite_loadTilesAndPlaySfx_804A14C;
/* register form: generated wrapper: CopyBytes has no typed C interface yet */
static inline call_CopyBytes_result_sprite_loadTilesAndPlaySfx_804A14C call_CopyBytes_sprite_loadTilesAndPlaySfx_804A14C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyBytes);
    return (call_CopyBytes_result_sprite_loadTilesAndPlaySfx_804A14C){ R2 };
}

typedef struct { u32 r0, r3, r5; bool c, v; } call_list_countEntriesToEndMarker_803C132_result_sprite_loadTilesAndPlaySfx_804A14C;
/* register form: generated wrapper: list_countEntriesToEndMarker_803C132 has no typed C interface yet */
static inline call_list_countEntriesToEndMarker_803C132_result_sprite_loadTilesAndPlaySfx_804A14C call_list_countEntriesToEndMarker_803C132_sprite_loadTilesAndPlaySfx_804A14C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(list_countEntriesToEndMarker_803C132);
    return (call_list_countEntriesToEndMarker_803C132_result_sprite_loadTilesAndPlaySfx_804A14C){ R0, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copy the sprite's 0x20-byte block (chosen by the halfword id at +0x22) into the
 * object at +0x30, then store the end-marker entry count for (0x10, 0x30) at +0x10.
 * Returns the object pointer, which the original restores on exit. */
static u32 load_sprite_block_and_count(u32 object) {
    u32 sprite_id = LD16(object + 0x22);
    u32 source = A_unk_2001850 + LD8(A_byte_804A178 + sprite_id);

    call_CopyBytes_sprite_loadTilesAndPlaySfx_804A14C(source, object + 0x30, 0x20);

    /* The count routine also returns r5, and the result is stored relative to it. */
    call_list_countEntriesToEndMarker_803C132_result_sprite_loadTilesAndPlaySfx_804A14C count =
        call_list_countEntriesToEndMarker_803C132_sprite_loadTilesAndPlaySfx_804A14C(0x10, 0x30, object);
    ST8(count.r5 + 0x10, count.r0);

    return object;
}

/* sprite_loadTilesAndPlaySfx_804A14C(r5 = object) -> r1, r2, r3 (left by callees), r5 */
Next sprite_loadTilesAndPlaySfx_804A14C(void) {
    R5 = load_sprite_block_and_count(R5);
    RETURN_TO_CALLER();
}

/* ── textScript_buildFolderNameBuffers_804A17A ── */
/* textScript_buildFolderNameBuffers_804A17A: build the two text-script folder name buffers at unk_2001850.
 *
 * Each buffer is 0x30 bytes (0x20 halfwords of 0xE5E5, then the folder name in
 * wide chars, then a 0xE6 terminator at offset 0x10). The first half of the
 * 0x60-byte block is folder index 0, the second half (at +0x20) is index 1.
 *
 * Inputs/outputs: r4..r7 are preserved by the caller; r2/r3 likewise. Only r0,
 * r1 and flags are touched (all internally to set up the four calls).
 */

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_sub_804A17A(void *dst, u32 num_bytes) {
    zero_fill_by_word((u32)dst, num_bytes);
}

/* register form: calls HalfwordFill outside this file, which has no typed C interface yet */
static void halfword_fill(void *dst, u32 count, u32 halfword_value) {
    R0 = (u32)dst;
    R1 = count;
    R2 = halfword_value;
    GUEST_CALL(HalfwordFill);
}

void copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u32 dest);
/* generated wrapper: textScript_copyFolderNameToWide_804A1FC calls its typed function copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC directly (C values, no guest registers) */
static inline void call_copy_folder_name_to_wide(u32 folder_index, void *dst) {
    copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(folder_index, (u32)dst);
}

static void build_folder_name_buffers_typed(void) {
    u8 *memBlock = unk_2001850;

    /* Clear both buffers. */
    call_zero_fill_by_word_sub_804A17A((void *)(u32)(uintptr_t)memBlock, 0x60);

    /* Buffer 0: fill 0x20 halfwords with 0xE5E5, then copy folder name, then 0xE6. */
    halfword_fill((void *)(u32)(uintptr_t)memBlock, 0x20, 0xE5E5);
    call_copy_folder_name_to_wide(0, (void *)(u32)(uintptr_t)memBlock);
    memBlock[16] = 0xE6;

    /* Buffer 1: same layout, 0x20 bytes further on. */
    halfword_fill(memBlock + 0x20, 0x20, 0xE5E5);
    call_copy_folder_name_to_wide(1, memBlock + 0x20);
    memBlock[48] = 0xE6;
}

Next textScript_buildFolderNameBuffers_804A17A(void) {
    build_folder_name_buffers_typed();
    RETURN_TO_CALLER();
}

/* ── folder_fillNameWindow_804A1D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fill_leftover; } call_HalfwordFill_result;
/* register form: generated wrapper: HalfwordFill has no typed C interface yet */
static inline call_HalfwordFill_result call_HalfwordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(HalfwordFill);
    return (call_HalfwordFill_result){ R2 };
}

void copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u32 dest);
/* generated wrapper: textScript_copyFolderNameToWide_804A1FC calls its typed function copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC directly (C values, no guest registers) */
static inline void call_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u32 dest) {
    copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(folder_index, dest);
}

/* The folder name text window: a buffer with no struct, inside unk_2001850. */
#define FOLDER_NAME_WINDOW (A_unk_2001850 + 0x40)

enum {
    FOLDER_NAME_WINDOW_BYTES = 0x20,
    FOLDER_NAME_WINDOW_BLANK = 0xE5E5,  /* blank text, two bytes at a time */
    FOLDER_NAME_END_MARKER = 0xE6       /* text script end marker */
};

/* Blank the folder name window, write the folder's name into it, then place
 * the end marker at its fixed position within the window. */
void fill_folder_name_window(u32 folderIndex) {
    call_HalfwordFill(FOLDER_NAME_WINDOW, FOLDER_NAME_WINDOW_BYTES, FOLDER_NAME_WINDOW_BLANK);
    call_textScript_copyFolderNameToWide_804A1FC(folderIndex, FOLDER_NAME_WINDOW);

    byte_20018A0 = FOLDER_NAME_END_MARKER;
}

/* folder_fillNameWindow_804A1D0(r0 = folder name) -> r2 r6 as left by the calls (r6 preserved) */
Next folder_fillNameWindow_804A1D0(void) {
    fill_folder_name_window(R0);
    RETURN_TO_CALLER();
}

/* ── textScript_copyFolderNameToWide_804A1FC ── */
/* Copy the folder name selected by folder_index into dest as a wide (16-bit) string.
 * Each source byte becomes one 16-bit slot. The 0xE4 token takes the following byte as
 * a second unit, and 0xE6 ends the string. The original leaves r5 unchanged (it is
 * pushed and popped), so the adapter does not write it. Other tokens above 0xE4 are
 * skipped without consuming source. The original loops forever on them, and this
 * port keeps that behavior. */
void copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(u32 folder_index, u32 dest) {
    u32 src = A_TextScriptFolderNames;
    src += LD16(src + (folder_index << 1));

    for (;;) {
        u8 ch = LD8(src);

        if (ch < 0xE4) {
            ST8(dest, ch);
            src += 1;
        } else if (ch == 0xE4) {
            ST8(dest, ch);
            ST8(dest + 1, LD8(src + 1));
            src += 2;
        } else if (ch == 0xE6) {
            return;
        }

        dest += 2;
    }
}

/* textScript_copyFolderNameToWide_804A1FC(r0 = folder index, r1 = dest) */
Next textScript_copyFolderNameToWide_804A1FC(void) {
    copy_folder_name_to_wide_textScript_copyFolderNameToWide_804A1FC(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_copyChipDataToQueueSlot_804A230 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes_battle_copyChipDataToQueueSlot_804A230(u32 src, u32 dst, u32 count) {
    copy_bytes_backward(G(u8, src), G(u8, dst), count);
}

enum {
    QUEUE_SOURCE_OFFSET = 0x70,  /* start of the block within eS200A290 */
    QUEUE_SLOT_SIZE = 0x20
};

/* Copy the 0x20-byte block at eS200A290 + 0x70 into the slot of unk_2001850
 * selected by `index` (the ROM table holds each slot's byte offset). */
void copy_chip_data_to_queue_slot(u32 index) {
    u32 slot_offset = LD8(A_dword_804A25C + index);
    u32 src = A_eS200A290 + QUEUE_SOURCE_OFFSET;
    u32 dest = A_unk_2001850 + slot_offset;

    call_CopyBytes_battle_copyChipDataToQueueSlot_804A230(src, dest, QUEUE_SLOT_SIZE);
}

/* battle_copyChipDataToQueueSlot_804A230(r0 = slot index) */
Next battle_copyChipDataToQueueSlot_804A230(void) {
    copy_chip_data_to_queue_slot(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_getTextScriptPointerByIndex_804A24C ── */
/* Look up a text-script index in the 0x40-byte table at 0x0804A25C and return
 * the matching address in the text-script pool (EWRAM 0x02001850). */
u32 lookup_table_entry(u32 index) {
    /* ROM lookup table of pool offsets */
    u8 pool_offset = dword_804A25C[index];
    return A_unk_2001850 + pool_offset;
}

/* register form: thin adapter - typed body lives in lookup_table_entry. */
Next chatbox_getTextScriptPointerByIndex_804A24C(void) {
    R0 = lookup_table_entry(R0);
    RETURN_TO_CALLER();
}

/* ── submenu_initSceneChipTrader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_trader_state(Toolkit *toolkit);
/* generated wrapper: submenu_clearTraderState calls its typed function clear_trader_state directly (C values, no guest registers) */
static inline void call_submenu_clearTraderState(void) {
    clear_trader_state(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r2, r4, r6, r7; } call_battle_resetEStructRecords_8046664_result_submenu_initSceneChipTrader;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result_submenu_initSceneChipTrader call_battle_resetEStructRecords_8046664_submenu_initSceneChipTrader(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result_submenu_initSceneChipTrader){ R2, R4, R6, R7 };
}

/* Set up the chip trader scene: clear the trader's state, keep the scene argument,
 * remember the current map as the last one and reset the battle EStruct records. */
void init_scene_chip_trader(u32 trader_arg, Toolkit *toolkit) {
    call_submenu_clearTraderState();

    /* eS200AC80 + 0x30; written after the clear so that it survives it */
    dword_200ACB0 = trader_arg;

    /* the halfword covers both the map group and the map number that follows it */
    GameState *game_state = toolkit->GameStatePtr;
    u16 current_map = game_state->MapId;
    ST16((uintptr_t)game_state + oGameState_LastMapGroup, current_map);

    /* leaves r2, r6 and r7 as this function's outputs */
    call_battle_resetEStructRecords_8046664_submenu_initSceneChipTrader();
}

/* submenu_initSceneChipTrader(r0 = trader argument, r10 = toolkit) */
Next submenu_initSceneChipTrader(void) {
    init_scene_chip_trader(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── submenu_clearTraderState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_submenu_clearTraderState(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size in bytes of the trader state block and of the submenu work area. */
#define TRADER_STATE_SIZE 0x58
#define SUBMENU_WORK_SIZE 0x80

/* Reset the trader's state before use: zero its own state block and the
 * submenu work area that the toolkit points to. */
void clear_trader_state(Toolkit *toolkit) {
    call_ZeroFillByWord_submenu_clearTraderState(A_eS200AC80, TRADER_STATE_SIZE);
    call_ZeroFillByWord_submenu_clearTraderState((uintptr_t)toolkit->SubmenuPtr, SUBMENU_WORK_SIZE);
}

/* submenu_clearTraderState(r10 = toolkit); r5 is left unchanged. */
Next submenu_clearTraderState(void) {
    clear_trader_state(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── ChipTraderControl ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_a, scratch_b, saved_a, saved_b, saved_c, saved_d, saved_e, saved_f, saved_g, saved_h, saved_i; } call_entity_runAllUpdateHandlers_80465BC_result_ChipTraderControl;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_ChipTraderControl call_entity_runAllUpdateHandlers_80465BC_ChipTraderControl(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_ChipTraderControl){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 saved_a, saved_b, saved_c, saved_d, saved_e, saved_f, saved_g, saved_h, saved_i; } call_battle_updateEStructSprites_80465F8_result_ChipTraderControl;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_ChipTraderControl call_battle_updateEStructSprites_80465F8_ChipTraderControl(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_ChipTraderControl){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 object; } call_submenu_initChipTraderFolderNameBackground_result;
/* register form: generated wrapper: submenu_initChipTraderFolderNameBackground has no typed C interface yet */
static inline call_submenu_initChipTraderFolderNameBackground_result call_submenu_initChipTraderFolderNameBackground(void) {
    GUEST_CALL(submenu_initChipTraderFolderNameBackground);
    return (call_submenu_initChipTraderFolderNameBackground_result){ R5 };
}

/* register form: generated wrapper: chipTrader_setupSubmenuSprites_804AFE4 has no typed C interface yet */
static inline void call_sub_804AFE4(u32 object) {
    R5 = object;
    GUEST_CALL(chipTrader_setupSubmenuSprites_804AFE4);
}

typedef struct { u32 rng_value; bool c, v; } call_GetRNG_result_ChipTraderControl;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_ChipTraderControl call_GetRNG_ChipTraderControl(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_ChipTraderControl){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the handler for the current Chip Trader state.
 * The state byte at sSubmenu is already a byte offset into the handler table.
 * Handlers get the submenu work area as their object. */
static void run_chip_trader_state(u32 handler, u32 state, u32 caller_context) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    R2 = caller_context;
    R5 = A_sSubmenu;
    GUEST_CALL_ADDR(handler);
}

/* One frame of the Chip Trader: state logic, then entities, sprites,
 * the folder name background, and one RNG step.
 * Returns the submenu object the sprite setup was run for. */
static u32 update_chip_trader(u32 caller_context) {
    u32 state = sSubmenu.idx_00;
    u32 handler = off_804A33C[state / sizeof(*off_804A33C)]; /* State handler table */

    run_chip_trader_state(handler, state, caller_context);

    call_entity_runAllUpdateHandlers_80465BC_ChipTraderControl();
    call_battle_updateEStructSprites_80465F8_ChipTraderControl();

    u32 background_object = call_submenu_initChipTraderFolderNameBackground().object;
    call_sub_804AFE4(background_object);

    call_GetRNG_ChipTraderControl(); /* result unused: just advances the RNG every frame */
    return background_object;
}

/* register form: the state handler and update routines overwrite r4-r9 and r12,
 * which this function must hand back to its caller unchanged. */
static void update_chip_trader_preserving_regs(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12, saved_lr = LR;

    (void)update_chip_trader(saved_r12);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    LR = saved_lr;
}

Next ChipTraderControl(void) {
    update_chip_trader_preserving_regs();
    RETURN_TO_CALLER();
}

/* ── chipTrader_initChipSelectScreen_804A360 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_sub_804A360(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_sub_804A360(void) {
    zero_fill_bg_tile_id_blocks(&eToolkit);
}

u32 apply_overlay_palette(u32 entry_index);
/* generated wrapper: toolkit_applyOverlayPalette_80015FC calls its typed function apply_overlay_palette directly (C values, no guest registers) */
static inline void call_toolkit_applyOverlayPalette_80015FC_sub_804A360(u32 entry_index) {
    apply_overlay_palette(entry_index);
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_804A360(void) {
    reset_entity_records();
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_804A360(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void remove_folder_chips_from_pack(void);
/* generated wrapper: removeFolderChipsFromPack calls its typed function remove_folder_chips_from_pack directly (C values, no guest registers) */
static inline void call_removeFolderChipsFromPack(void) {
    remove_folder_chips_from_pack();
}

typedef struct { u32 r0, r5; } call_buildChipSearchTable_811FE7C_result;
/* register form: generated wrapper: buildChipSearchTable_811FE7C has no typed C interface yet */
static inline call_buildChipSearchTable_811FE7C_result call_buildChipSearchTable_811FE7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(buildChipSearchTable_811FE7C);
    return (call_buildChipSearchTable_811FE7C_result){ R0, R5 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9; Toolkit *r10; u32 r11, r12; } call_battle_fieldLockDispatch_8120018_result;
/* register form: generated wrapper: battle_fieldLockDispatch_8120018 has no typed C interface yet */
static inline call_battle_fieldLockDispatch_8120018_result call_battle_fieldLockDispatch_8120018(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    return (call_battle_fieldLockDispatch_8120018_result){ R4, R5, R6, R7, R8, R9, G(Toolkit, R10), R11, R12 };
}

typedef struct { u32 r5; } call_sub_804A61C_result;
/* register form: generated wrapper: sub_804A61C has no typed C interface yet */
static inline call_sub_804A61C_result call_sub_804A61C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_804A61C);
    return (call_sub_804A61C_result){ R5 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){ result.index, result.byte };
}

typedef struct { u32 r5; } call_sub_804AF84_result;
/* register form: generated wrapper: chipTrader_spawnLinkedSprites_804AF84 has no typed C interface yet */
static inline call_sub_804AF84_result call_sub_804AF84(u32 r7) {
    R7 = r7;
    GUEST_CALL(chipTrader_spawnLinkedSprites_804AF84);
    return (call_sub_804AF84_result){ R5 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_804A360;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_804A360 call_SetScreenFade_sub_804A360(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_804A360){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHIP_SEARCH_TABLE       A_unk_202A3E0
#define PACK_WORK_BUFFER        A_word_202A020
#define PACK_WORK_BUFFER_SIZE   0x3C0
#define SCREEN_DISPLAY_CONTROL  0x1F40

/* Set up a battle's chip-selection state: clear graphics and work memory, build
 * the chip search table, reset the display registers and start the fade-in.
 * `state` is the controlling state struct; its first byte is the current step. */
static void init_chip_select_screen(SubMenu *state, u32 r8) {
    call_zeroFillVRAM_sub_804A360();
    call_ZeroFill_byte_3001960();
    call_ZeroFillGFX30025c0_sub_804A360();
    call_toolkit_applyOverlayPalette_80015FC_sub_804A360(0x10);
    call_battle_resetEStructRecords_8046664_sub_804A360();
    call_ZeroFillByWord_sub_804A360(PACK_WORK_BUFFER, PACK_WORK_BUFFER_SIZE);
    call_removeFolderChipsFromPack();

    u32 chip_count = call_buildChipSearchTable_811FE7C(CHIP_SEARCH_TABLE, 1).r0;
    state->PieceXOrCount = chip_count;

    /* This call can replace the state pointer and toolkit register. */
    call_battle_fieldLockDispatch_8120018_result dispatch =
        call_battle_fieldLockDispatch_8120018(CHIP_SEARCH_TABLE, chip_count, 5, 4, r8);
    u32 screen_state = dispatch.r5;
    Toolkit *toolkit = dispatch.r10;

    S2001c04 *s2001c04 = G(S2001c04, G(Toolkit, toolkit)->S2001c04_Ptr);
    ST8((uintptr_t)s2001c04 + 2, 5);
    ST8((uintptr_t)s2001c04 + 3, 4);
    call_sub_804A61C(screen_state);

    /* Pack the two returned values into one byte, one per nibble. */
    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8(0, unk_202A3E0);
    u32 packed = anim.index | (anim.byte << 4);
    ST8(screen_state + 0x12, packed);
    ST8(screen_state + 0x13, packed);
    ST8(screen_state + 0x15, packed);

    /* Set the display control and zero the background scroll values. */
    RenderInfo *render_info = G(RenderInfo, G(Toolkit, toolkit)->RenderInfoPtr);
    render_info->LCDControl = SCREEN_DISPLAY_CONTROL;
    render_info->BGScrollXOffset = 0;
    render_info->BGScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    call_sub_804AF84((u32)(uintptr_t)toolkit);
    call_SetScreenFade_sub_804A360(8, 0x10);

    ST8(screen_state, 4);   /* advance to the next step */
}

/* chipTrader_initChipSelectScreen_804A360(r5 = state, r8) */
Next chipTrader_initChipSelectScreen_804A360(void) {
    init_chip_select_screen(G(SubMenu, R5), R8);
    RETURN_TO_CALLER();
}

/* ── menu_processFrameInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_menu_processFrameInput(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

typedef struct { u32 r2, r5, r10; bool z, n; } call_pet_menuCancel_result;
/* register form: generated wrapper: pet_menuCancel has no typed C interface yet */
static inline call_pet_menuCancel_result call_pet_menuCancel(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(pet_menuCancel);
    return (call_pet_menuCancel_result){ R2, R5, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 toggle_submenu_state(SubMenu *menu, u32 r2);
typedef struct { u32 value; u32 menu; bool z; } call_submenu_toggleStateStartOrB_result;
/* generated wrapper: submenu_toggleStateStartOrB calls its typed function toggle_submenu_state directly (C values, no guest registers) */
static inline call_submenu_toggleStateStartOrB_result call_submenu_toggleStateStartOrB(u32 r2, SubMenu *menu) {
    u32 result = toggle_submenu_state(menu, r2);
    return (call_submenu_toggleStateStartOrB_result){ r2, (u32)(uintptr_t)menu, result == 0 };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_menu_processFrameInput(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r5, r10; bool z, n; } call_submenu_confirmSelection_result;
/* register form: generated wrapper: submenu_confirmSelection has no typed C interface yet */
static inline call_submenu_confirmSelection_result call_submenu_confirmSelection(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(submenu_confirmSelection);
    return (call_submenu_confirmSelection_result){ R5, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode, u32 menuOffset, u32 base);
/* generated wrapper: menu_adjustCursorOrValue_811F7F8 calls its typed function adjust_menu_cursor directly (C values, no guest registers) */
static inline void call_menu_adjustCursorOrValue_811F7F8(u32 keys, u32 options, u32 mode, u32 menuOffset, u32 base) {
    adjust_menu_cursor(keys, options, mode, menuOffset, base);
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_drawChipSelectNameAndIconRows_result_menu_processFrameInput;
/* register form: generated wrapper: battle_drawChipSelectNameAndIconRows has no typed C interface yet */
static inline call_battle_drawChipSelectNameAndIconRows_result_menu_processFrameInput call_battle_drawChipSelectNameAndIconRows_menu_processFrameInput(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawChipSelectNameAndIconRows);
    return (call_battle_drawChipSelectNameAndIconRows_result_menu_processFrameInput){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_menuCopyBackgroundTiles_804A7C0_result_menu_processFrameInput;
/* register form: generated wrapper: menuCopyBackgroundTiles_804A7C0 has no typed C interface yet */
static inline call_menuCopyBackgroundTiles_804A7C0_result_menu_processFrameInput call_menuCopyBackgroundTiles_804A7C0_menu_processFrameInput(u32 r5) {
    R5 = r5;
    GUEST_CALL(menuCopyBackgroundTiles_804A7C0);
    return (call_menuCopyBackgroundTiles_804A7C0_result_menu_processFrameInput){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_804A9A0_result_menu_processFrameInput;
/* register form: generated wrapper: sub_804A9A0 has no typed C interface yet */
static inline call_sub_804A9A0_result_menu_processFrameInput call_sub_804A9A0_menu_processFrameInput(SubMenu *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_804A9A0);
    return (call_sub_804A9A0_result_menu_processFrameInput){ R4, R5, R6, R7 };
}

void queue_scroll_knob(u32 context);
/* generated wrapper: menu_queueScrollKnob_804AA58 calls its typed function queue_scroll_knob directly (C values, no guest registers) */
static inline void call_menu_queueScrollKnob_804AA58_menu_processFrameInput(u32 context) {
    queue_scroll_knob(context);
}

/* Fields of the submenu state block (r5) */
enum {
    MENU_STATE_menu_processFrameInput       = 0x00,
    MENU_SUBSTATE    = 0x01,
    MENU_ACTION      = 0x03,
    MENU_CURSOR_FLAG = 0x28  /* halfword; nonzero while there is a cursor/value to adjust */
};

/* Handle cancel, Start/B, Right and confirm for this frame.
 * Returns true if cursor movement should still be processed, false if one of the
 * buttons already took the menu elsewhere. `menu` follows any change the callees
 * make to the state block pointer. */
static bool menu_handleButtons(u32 *menu, u32 r2) {
    ST8(*menu + MENU_ACTION, 0);

    call_pet_menuCancel_result cancel = call_pet_menuCancel(r2, *menu);
    *menu = cancel.r5;
    if (!cancel.z)
        return false;

    call_submenu_toggleStateStartOrB_result toggle =
        call_submenu_toggleStateStartOrB(cancel.r2, G(SubMenu, *menu));
    *menu = toggle.menu;
    if (!toggle.z)
        return false;

    if (!call_IsButtonPressed(JOYPAD_RIGHT)) {
        /* Right: play the sound and switch the menu to state 0x18 */
        call_PlaySoundEffect_menu_processFrameInput(0x9C, toggle.value);
        ST8(*menu + MENU_STATE_menu_processFrameInput, 0x18);
        ST8(*menu + MENU_SUBSTATE, 0);
        return false;
    }

    ST8(*menu + MENU_ACTION, 4);
    *menu = call_submenu_confirmSelection(G(SubMenu, *menu)).r5;
    return true;
}

/* Per-frame input handling and redraw of the menu. Input is ignored while a
 * screen fade is running, but the cursor and the graphics are still updated. */
static void menu_updateInputAndDraw(u32 r2, u32 menu, Toolkit *toolkit) {
    bool moveCursor = true;

    if (!call_IsScreenFadeActive_menu_processFrameInput())
        moveCursor = menu_handleButtons(&menu, r2);

    if (moveCursor && LD16(menu + MENU_CURSOR_FLAG) != 0) {
        Joypad *joypad = toolkit->JoypadPtr;
        u32 heldKeys = joypad->LowSensitivityHeld;
        call_menu_adjustCursorOrValue_811F7F8(heldKeys, 7, 0, 0xA, menu);
    }

    call_battle_drawChipSelectNameAndIconRows_menu_processFrameInput(menu);
    call_menuCopyBackgroundTiles_804A7C0_menu_processFrameInput(menu);
    call_sub_804A9A0_menu_processFrameInput(G(SubMenu, menu));
    call_menu_queueScrollKnob_804AA58_menu_processFrameInput(menu);
}

/* menu_processFrameInput(r2, r5 = menu state, r10 = toolkit) */
Next menu_processFrameInput(void) {
    menu_updateInputAndDraw(R2, R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── e_giveChipStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void draw_chip_select_name_and_icon_rows(SubMenu *state);
/* generated wrapper: battle_drawChipSelectNameAndIconRows calls its typed function draw_chip_select_name_and_icon_rows directly (C values, no guest registers) */
static inline void call_battle_drawChipSelectNameAndIconRows(u32 state) {
    draw_chip_select_name_and_icon_rows(G(SubMenu, state));
}

u32 copy_menu_background_tiles(u32 menu);
/* generated wrapper: menuCopyBackgroundTiles_804A7C0 calls its typed function copy_menu_background_tiles directly (C values, no guest registers) */
static inline void call_menuCopyBackgroundTiles_804A7C0(u32 menu) {
    copy_menu_background_tiles(menu);
}

void sub_804A9A0_run_fixed_layout(SubMenu *context);
/* generated wrapper: sub_804A9A0 calls its typed function sub_804A9A0_run_fixed_layout directly (C values, no guest registers) */
static inline void call_sub_804A9A0(SubMenu *context) {
    sub_804A9A0_run_fixed_layout(context);
}

void queue_scroll_knob(u32 context);
/* generated wrapper: menu_queueScrollKnob_804AA58 calls its typed function queue_scroll_knob directly (C values, no guest registers) */
static inline void call_menu_queueScrollKnob_804AA58_e_giveChipStep(u32 context) {
    queue_scroll_knob(context);
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive_e_giveChipStep(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_e_giveChipStep(void) {
    reset_entity_records();
}

void unlock_player_after_nonnpc_dialogue(void);
/* generated wrapper: owPlayer_unlockPlayerAfterNonNPCDialogue_809E122 calls its typed function unlock_player_after_nonnpc_dialogue directly (C values, no guest registers) */
static inline void call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122(void) {
    unlock_player_after_nonnpc_dialogue();
}

void exit_to_map(Toolkit *toolkit);
/* generated wrapper: next_exitToMap_811F728 calls its typed function exit_to_map directly (C values, no guest registers) */
static inline void call_next_exitToMap_811F728(void) {
    exit_to_map(&eToolkit);
}

pack_all_folder_result add_all_folder_chips_to_pack(void);
/* generated wrapper: pack_addAllFolderChipsToPack calls its typed function add_all_folder_chips_to_pack directly (C values, no guest registers) */
static inline void call_pack_addAllFolderChipsToPack(void) {
    add_all_folder_chips_to_pack();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2(void) {
    init_struct_2001010();
}

void clear_effect_active_flag(void);
/* generated wrapper: scenario_ClearEffectActiveFlag_800399A calls its typed function clear_effect_active_flag directly (C values, no guest registers) */
static inline void call_scenario_ClearEffectActiveFlag_800399A(void) {
    clear_effect_active_flag();
}

u32 ack_new_flag_byte(void);
/* generated wrapper: event_ackNewFlagByte_8003AEA calls its typed function ack_new_flag_byte directly (C values, no guest registers) */
static inline void call_event_ackNewFlagByte_8003AEA(void) {
    ack_new_flag_byte();
}

void take_ordered_chips(SubMenu *state);
/* generated wrapper: req_takeOrderedChips calls its typed function take_ordered_chips directly (C values, no guest registers) */
static inline void call_req_takeOrderedChips(SubMenu *state) {
    take_ordered_chips(state);
}

typedef struct { u32 r0, r1, r4, r5, r6, r7, r8, r9; } call_chipTraderRollReward_result;
/* register form: generated wrapper: chipTraderRollReward has no typed C interface yet */
static inline call_chipTraderRollReward_result call_chipTraderRollReward(void) {
    GUEST_CALL(chipTraderRollReward);
    return (call_chipTraderRollReward_result){ R0, R1, R4, R5, R6, R7, R8, R9 };
}

GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);
typedef struct { u32 entryField; u32 countField; u32 status; } call_GiveChips_result;
/* generated wrapper: GiveChips calls its typed function give_chips_GiveChips directly (C values, no guest registers) */
static inline call_GiveChips_result call_GiveChips(u32 chipIdx, u32 codeLetter, u32 count) {
    GiveChipsResult result = give_chips_GiveChips(chipIdx, codeLetter, count);
    return (call_GiveChips_result){ result.entryField, result.countField, result.status };
}

typedef struct { u32 r2, r3, r8, r9; Toolkit *r10; u32 r11, r12; bool c, v; } call_sub_803F798_result;
/* register form: generated wrapper: sub_803F798 has no typed C interface yet */
static inline call_sub_803F798_result call_sub_803F798(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803F798);
    return (call_sub_803F798_result){ R2, R3, R8, R9, G(Toolkit, R10), R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Value of the menu state's first byte that selects the chip trader exit
 * (take the ordered chips and hand out the rolled reward). */
#define GIVE_CHIP_MENU_CHIP_TRADER 0x10

/* Offsets into eS200AC80, from its labels. */
#define S200AC80_CHIP_ID    (A_word_200AC84 - A_eS200AC80)
#define S200AC80_CHIP_CODE  (S200AC80_CHIP_ID + 2)
#define S200AC80_DWORD_30   (A_dword_200ACB0 - A_eS200AC80)

/* Last step of the "give chip" menu: keep drawing the chip window until the screen
 * fade finishes, then leave the menu. The chip trader path also gives the player
 * the rolled reward chip.
 * r4, r6, r11 and r12 are only handed on to sub_803F798. */
static void give_chip_step(u32 r4, SubMenu *menu, u32 r6, u32 r11, u32 r12) {
    call_battle_drawChipSelectNameAndIconRows((uintptr_t)menu);
    call_menuCopyBackgroundTiles_804A7C0((uintptr_t)menu);
    call_sub_804A9A0(menu);
    call_menu_queueScrollKnob_804AA58_e_giveChipStep((uintptr_t)menu);

    if (call_IsScreenFadeActive_e_giveChipStep())
        return;

    call_battle_resetEStructRecords_8046664_e_giveChipStep();
    call_owPlayer_unlockPlayerAfterNonNPCDialogue_809E122();
    call_next_exitToMap_811F728();
    call_pack_addAllFolderChipsToPack();

    if (menu->idx_00 != GIVE_CHIP_MENU_CHIP_TRADER) {
        /* No reward: clear the chip and reset the scenario effect state. */
        ST32(A_eS200AC80 + S200AC80_DWORD_30, 0);
        ST16(A_eS200AC80 + S200AC80_CHIP_ID, 0);
        ST16(A_eS200AC80 + S200AC80_CHIP_CODE, 0);
        call_scenario_initEffectState_8003962();
        call_zeroFill_8003AB2();
        call_scenario_ClearEffectActiveFlag_800399A();
        call_event_ackNewFlagByte_8003AEA();
        return;
    }

    /* Chip trader: consume the ordered chips and give one copy of the reward. */
    call_req_takeOrderedChips(menu);
    call_chipTraderRollReward_result reward = call_chipTraderRollReward();
    ST16(A_eS200AC80 + S200AC80_CHIP_ID, reward.r0);
    ST16(A_eS200AC80 + S200AC80_CHIP_CODE, reward.r1);
    call_GiveChips_result given = call_GiveChips(reward.r0, reward.r1, 1);

    call_sub_803F798_result after = call_sub_803F798(given.entryField, given.countField, given.status, r4, (uintptr_t)menu, r6,
                                                     A_eS200AC80, reward.r8, reward.r9, r11, r12);

    GameState *game_state = after.r10->GameStatePtr;
    game_state->EnterMapFadeParam1 = 0xC;
}

/* e_giveChipStep(r5 = menu state); r4-r7 are preserved, r10 and r11 are left as the callees leave them */
Next e_giveChipStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    give_chip_step(saved_r4, G(SubMenu, saved_r5), saved_r6, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_startFadeOnIdle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_startFadeOnIdle(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_chatbox_startFadeOnIdle;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_chatbox_startFadeOnIdle call_chatbox_GetState_8045F4C_chatbox_startFadeOnIdle(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_chatbox_startFadeOnIdle){ R0 };
}

u32 spin_menu_cursor(s32 position, SubMenu *menu);
/* generated wrapper: pet_menuSpinCursorStep calls its typed function spin_menu_cursor directly (C values, no guest registers) */
static inline SubMenu *call_pet_menuSpinCursorStep(u32 r0, SubMenu *menu) {
    spin_menu_cursor((s32)r0, menu);
    return menu;
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_chatbox_startFadeOnIdle;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_chatbox_startFadeOnIdle call_SetScreenFade_chatbox_startFadeOnIdle(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_chatbox_startFadeOnIdle){ G(SubMenu, R5) };
}

void queue_scroll_knob(u32 context);
/* generated wrapper: menu_queueScrollKnob_804AA58 calls its typed function queue_scroll_knob directly (C values, no guest registers) */
static inline void call_menu_queueScrollKnob_804AA58(u32 context) {
    queue_scroll_knob(context);
}

/* Fields of the menu control block in r5 */
enum {
    MENU_STATE  = 0x00,   /* u8: current menu state */
    MENU_STEP   = 0x03,   /* u8: step within the state */
    MENU_CURSOR = 0x1E    /* u16: cursor value handed to the cursor spin step */
};

enum {
    MENU_STATE_SPIN_CURSOR = 0x04,
    MENU_STATE_FADE        = 0x10
};

/* Once the chatbox is idle (both flags set), leave the current menu state:
 * either go back to the cursor-spin state or start a screen fade.
 * The scroll knob is queued for drawing either way. */
static void chatbox_start_fade_on_idle(SubMenu *menu) {
    if (!call_chatbox_mask_eFlags2009F38_chatbox_startFadeOnIdle(0x80) && !call_chatbox_mask_eFlags2009F38_chatbox_startFadeOnIdle(0x20)) {
        if (call_chatbox_GetState_8045F4C_chatbox_startFadeOnIdle().r0 != 0) {
            menu->idx_00 = MENU_STATE_SPIN_CURSOR;
            menu->JumpOffset03 = 0;
            menu = call_pet_menuSpinCursorStep(menu->EntryCount, menu);
        } else {
            menu->idx_00 = MENU_STATE_FADE;
            menu = call_SetScreenFade_chatbox_startFadeOnIdle(0xC, 0x10).r5;
        }
    }

    call_menu_queueScrollKnob_804AA58((u32)(uintptr_t)menu);
}

/* chatbox_startFadeOnIdle(r5 = menu control block) */
Next chatbox_startFadeOnIdle(void) {
    chatbox_start_fade_on_idle(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateCursorLoop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r10; bool z, n; } call_submenu_toggleStateStartOrB_result_submenu_updateCursorLoop;
/* register form: generated wrapper: submenu_toggleStateStartOrB has no typed C interface yet */
static inline call_submenu_toggleStateStartOrB_result_submenu_updateCursorLoop call_submenu_toggleStateStartOrB_submenu_updateCursorLoop(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_toggleStateStartOrB);
    return (call_submenu_toggleStateStartOrB_result_submenu_updateCursorLoop){ R2, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_sub_804AE04_result;
/* register form: generated wrapper: sub_804AE04 has no typed C interface yet */
static inline call_sub_804AE04_result call_sub_804AE04(u32 r2, u32 r5, u32 r8) {
    R2 = r2;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(sub_804AE04);
    return (call_sub_804AE04_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result_submenu_updateCursorLoop;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result_submenu_updateCursorLoop call_menu_moveCursorUpDown_811FA22_submenu_updateCursorLoop(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result_submenu_updateCursorLoop){ R0, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r4, r5, r6, r7; } call_ow_copyTiles8x17ToBg_result;
/* register form: generated wrapper: ow_copyTiles8x17ToBg has no typed C interface yet */
static inline call_ow_copyTiles8x17ToBg_result call_ow_copyTiles8x17ToBg(void) {
    GUEST_CALL(ow_copyTiles8x17ToBg);
    return (call_ow_copyTiles8x17ToBg_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battleObject_queueAnimFrame_result;
/* register form: generated wrapper: battleObject_queueAnimFrame has no typed C interface yet */
static inline call_battleObject_queueAnimFrame_result call_battleObject_queueAnimFrame(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_queueAnimFrame);
    return (call_battleObject_queueAnimFrame_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_menu_queueScrollKnob_804AA58_result_submenu_updateCursorLoop;
/* register form: generated wrapper: menu_queueScrollKnob_804AA58 has no typed C interface yet */
static inline call_menu_queueScrollKnob_804AA58_result_submenu_updateCursorLoop call_menu_queueScrollKnob_804AA58_submenu_updateCursorLoop(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_queueScrollKnob_804AA58);
    return (call_menu_queueScrollKnob_804AA58_result_submenu_updateCursorLoop){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_drawChipSelectNameAndIconRows_result;
/* register form: generated wrapper: battle_drawChipSelectNameAndIconRows has no typed C interface yet */
static inline call_battle_drawChipSelectNameAndIconRows_result call_battle_drawChipSelectNameAndIconRows_submenu_updateCursorLoop(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_drawChipSelectNameAndIconRows);
    return (call_battle_drawChipSelectNameAndIconRows_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_menuCopyBackgroundTiles_804A7C0_result;
/* register form: generated wrapper: menuCopyBackgroundTiles_804A7C0 has no typed C interface yet */
static inline call_menuCopyBackgroundTiles_804A7C0_result call_menuCopyBackgroundTiles_804A7C0_submenu_updateCursorLoop(u32 r5) {
    R5 = r5;
    GUEST_CALL(menuCopyBackgroundTiles_804A7C0);
    return (call_menuCopyBackgroundTiles_804A7C0_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* submenu_updateCursorLoop (0804A514): per-frame submenu cursor update.
 * Returns 0, as the original's final mov r0, #0 does. */

/* Cursor up/down from the held D-pad: move the highlighted row and store the new position. */
static void submenu_moveCursorFromInput(call_sub_804AE04_result sub) {
    u32 heldKeys = LD16(LD32(A_eToolkit + oToolkit_JoypadPtr) + oJoypad_LowSensitivityHeld);
    call_menu_moveCursorUpDown_811FA22_result_submenu_updateCursorLoop moved = call_menu_moveCursorUpDown_811FA22_submenu_updateCursorLoop(
        heldKeys, 7, 1, LD16(sub.r5 + 0x34), sub.r4, sub.r5, sub.r6, sub.r7);
    ST16(moved.r5 + 0x34, (u16)moved.r0);
}

/* Common tail: scroll knob, chip-select name/icon rows, background tiles. */
static void submenu_drawTail(u32 menu) {
    call_menu_queueScrollKnob_804AA58_result_submenu_updateCursorLoop knob = call_menu_queueScrollKnob_804AA58_submenu_updateCursorLoop(menu);
    call_battle_drawChipSelectNameAndIconRows_result rows =
        call_battle_drawChipSelectNameAndIconRows_submenu_updateCursorLoop(knob.r5);
    call_menuCopyBackgroundTiles_804A7C0_submenu_updateCursorLoop(rows.r5);
}

/* Refresh the animated cursor frame, then run the common tail. */
static void submenu_refreshAnimAndTail(void) {
    call_ow_copyTiles8x17ToBg_result tiles = call_ow_copyTiles8x17ToBg();
    call_battleObject_queueAnimFrame_result anim = call_battleObject_queueAnimFrame(tiles.r5);
    submenu_drawTail(anim.r5);
}

static u32 submenu_updateCursorStep(u32 r2, u32 menu, u32 r8) {
    call_submenu_toggleStateStartOrB_result_submenu_updateCursorLoop toggle = call_submenu_toggleStateStartOrB_submenu_updateCursorLoop(r2, menu);
    if (!toggle.z) {                 /* submenu not accepting cursor input: draw the tail only */
        submenu_drawTail(toggle.r5);
        return 0;
    }
    call_sub_804AE04_result sub = call_sub_804AE04(toggle.r2, toggle.r5, r8);
    if (sub.z)                       /* not blocked: apply the D-pad cursor movement */
        submenu_moveCursorFromInput(sub);
    submenu_refreshAnimAndTail();
    return 0;
}

Next submenu_updateCursorLoop(void) {
    R0 = submenu_updateCursorStep(R2, R5, R8);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_dispatchAnimState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_menu_queueScrollKnob_804AA58_result;
/* register form: generated wrapper: menu_queueScrollKnob_804AA58 has no typed C interface yet */
static inline call_menu_queueScrollKnob_804AA58_result call_menu_queueScrollKnob_804AA58_object_dispatchAnimState(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_queueScrollKnob_804AA58);
    return (call_menu_queueScrollKnob_804AA58_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_dispatchAnimState (0804A54C): run the animation-state handler selected by the
 * object's anim state byte (object + 1), then queue the object's scroll knob.
 * The handler table is indexed by a raw byte offset, as the original's ldr does.
 * Handler table: A_off_804A564 */

/* register form: the handler is reached through a code address (mov lr, pc; bx rN).
 * It receives r0 = its own address and r1 = the index, with r5 = the object as on entry.
 * It may change r5, which the next call still uses, so r5 is read back after the call. */
static SubMenu *call_anim_handler_object_dispatchAnimState(u32 handler, u32 index) {
    GUEST_CALL_ADDR(handler);
    return G(SubMenu, R5);
}

static void dispatch_anim_state(SubMenu *object) {
    u32 index = object->JumpOffset01;
    u32 handler = off_804A564[index / sizeof(*off_804A564)];
    object = call_anim_handler_object_dispatchAnimState(handler, index);
    /* Its wrapper leaves r0-r7 and the flags as the original does. */
    call_menu_queueScrollKnob_804AA58_object_dispatchAnimState((u32)(uintptr_t)object);
}

/* object_dispatchAnimState(r5 = object) -> leaves the callee's results in place */
Next object_dispatchAnimState(void) {
    dispatch_anim_state(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_setupTripleSpritesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
/* generated wrapper: setFieldsInThreeTableEntries_811980C calls its typed function set_fields_in_three_entries directly (C values, no guest registers) */
static inline void call_setFieldsInThreeTableEntries_811980C_object_setupTripleSpritesFromTable(u32 field_a, u32 field_b, u32 first_index, u32 field_c) {
    set_fields_in_three_entries(field_a, field_b, first_index, field_c);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sprite_setPositionForIdRange3_8119854_result_object_setupTripleSpritesFromTable;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_object_setupTripleSpritesFromTable call_sprite_setPositionForIdRange3_8119854_object_setupTripleSpritesFromTable(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_object_setupTripleSpritesFromTable){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sprite table entries are 0x20 bytes, indexed by two halfword fields of the object. */
#define SPRITE_TABLE_ENTRY_SIZE 0x20u

/* Position arguments for the three-sprite group: x = -40, y = 88. */
#define TRIPLE_SPRITE_X 0xFFFFFFD8u
#define TRIPLE_SPRITE_Y 0x58u

/* Looks up this object's sprite-table entry, configures the three sprite parts it
 * describes, and marks the object as using the triple-sprite layout.
 * Returns 0, which the original leaves in r0. */
static u32 setup_triple_sprites_from_table(Rec_setup_triple_sprites_from_table_obj *obj) {
    /* Entry index is the sum of two halfword fields of the object. */
    u32 index = (u32)obj->unk_2A + (u32)obj->unk_2E;
    u32 entry = A_unk_202A3E0 + SPRITE_TABLE_ENTRY_SIZE * index;

    /* The entry's flags word: bits 7..15 select the tile group, bits 0..6 the variant. */
    u32 flags = LD32(entry + 0x1C);
    u32 tile_group = (flags >> 7) & 0x1FF;
    u32 variant = flags & 0x7F;

    call_setFieldsInThreeTableEntries_811980C_object_setupTripleSpritesFromTable(tile_group, variant, 0, 0);
    call_sprite_setPositionForIdRange3_8119854_object_setupTripleSpritesFromTable(TRIPLE_SPRITE_X, TRIPLE_SPRITE_Y, 0);

    obj->unk_01 = 4;     /* object layout mode = 4 */
    obj->unk_18 = 0; /* clear the halfword at 0x18 */
    return 0;
}

/* Result is 0, so the flags are those of MOVS r0, #0 (Z set, N clear). */
Next object_setupTripleSpritesFromTable(void) {
    R0 = setup_triple_sprites_from_table(G(Rec_setup_triple_sprites_from_table_obj, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_advanceGroupStepClamped ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_setPositionForIdRange3_8119854_result_sprite_advanceGroupStepClamped;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sprite_advanceGroupStepClamped call_sprite_setPositionForIdRange3_8119854_sprite_advanceGroupStepClamped(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sprite_advanceGroupStepClamped){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_advanceGroupStepClamped: 0804A5B4-0804A5D4 THUMB, bn6f asm03_2.s:7943.
 * Advances the sprite's 16-bit step value (at +0x18) by 0x10, clamped to 0x28.
 * When the step overflows the clamp, byte +1 is set to 8 (the group's next
 * phase), then the sprite is repositioned at (step, 0x58, 0) through the
 * position helper. Flags and r0-r7 are left as the position helper returns them. */
static void advance_group_step_clamped(Rec_advance_group_step_clamped_sprite *sprite) {
    s32 step = (u32)(s16)sprite->unk_18 + 0x10;

    if (step > 0x28) {
        sprite->unk_01 = 8;
        step = 0x28;
    }
    sprite->unk_18 = (u16)step;

    (void)call_sprite_setPositionForIdRange3_8119854_sprite_advanceGroupStepClamped((u32)step, 0x58, 0);
}

/* sprite_advanceGroupStepClamped(r5 = sprite) */
Next sprite_advanceGroupStepClamped(void) {
    advance_group_step_clamped(G(Rec_advance_group_step_clamped_sprite, R5));
    RETURN_TO_CALLER();
}

/* ── sub_804A5D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_804A5D4(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_804A5D4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Ports sub_804A5D4 (0804A5D4). If Down, Up, Left or B is held, set the byte at
 * object+1 to 0x0C and play sound effect 0x9E. Otherwise do nothing.
 * The flags left after the call come from the last callee that ran, as in the original. */
static void play_confirm_sound_if_pressed(Rec_play_confirm_sound_if_pressed_object *object, u32 r2) {
    /* IsButtonPressed returns Z set when none of the four buttons is held. */
    if (call_IsButtonPressed_sub_804A5D4(JOYPAD_DOWN | JOYPAD_UP | JOYPAD_LEFT | JOYPAD_B))
        return;

    /* Mark the object as having been confirmed (strb 0x0C to [object, #1]). */
    object->unk_01 = 0x0C;
    call_PlaySoundEffect_sub_804A5D4(0x9E, r2);
}

/* sub_804A5D4(r2, r5, r10, lr) */
Next sub_804A5D4(void) {
    play_confirm_sound_if_pressed(G(Rec_play_confirm_sound_if_pressed_object, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_riseOffscreenAndClear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c);
/* generated wrapper: setFieldsInThreeTableEntries_811980C calls its typed function set_fields_in_three_entries directly (C values, no guest registers) */
static inline void call_setFieldsInThreeTableEntries_811980C_object_riseOffscreenAndClear(u32 field_a, u32 field_b, u32 first_index, u32 field_c) {
    set_fields_in_three_entries(field_a, field_b, first_index, field_c);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_setPositionForIdRange3_8119854_result_object_riseOffscreenAndClear;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_object_riseOffscreenAndClear call_sprite_setPositionForIdRange3_8119854_object_riseOffscreenAndClear(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_object_riseOffscreenAndClear){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Rise an offscreen object by 16 units per frame. Once it reaches the floor
 * limit (-40), clear its three table entries and mark it inactive (state 4).
 * Then place its sprite. Field 0x18 is the object's Y position (signed 16-bit). */
#define OBJ_Y_OFFSET        0x18
#define OBJ_RISE_STEP       0x10
#define OBJ_RISE_LIMIT_Y    (-40)      /* 0xFFFFFFD8 */
#define OBJ_STATE_INACTIVE  4

static void object_riseOffscreenAndClear_body(Rec_object_riseOffscreenAndClear_body_object *object) {
    s32 y = (s32)(s16)object->unk_18 - OBJ_RISE_STEP;

    if (y < OBJ_RISE_LIMIT_Y) {
        /* Reached the limit: clear the table entries and deactivate the object. */
        call_setFieldsInThreeTableEntries_811980C_object_riseOffscreenAndClear(0, 0, 0, 0);
        object->unk_00 = OBJ_STATE_INACTIVE;
        y = OBJ_RISE_LIMIT_Y;
    }

    object->unk_18 = (u16)y;
    call_sprite_setPositionForIdRange3_8119854_object_riseOffscreenAndClear((u32)y, 0x58, 0);
}

Next object_riseOffscreenAndClear(void) {
    object_riseOffscreenAndClear_body(G(Rec_object_riseOffscreenAndClear_body_object, R5));
    RETURN_TO_CALLER();
}

/* ── sub_804A61C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_getKeyedTableEntry_811FB84_result;
/* register form: generated wrapper: getKeyedTableEntry_811FB84 has no typed C interface yet */
static inline call_getKeyedTableEntry_811FB84_result call_getKeyedTableEntry_811FB84(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return (call_getKeyedTableEntry_811FB84_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result_sub_804A61C;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_sub_804A61C call_decompAndCopyData_sub_804A61C(u32 *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_sub_804A61C){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result_sub_804A61C;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_804A61C call_CopyBackgroundTiles_sub_804A61C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_804A61C){ R6, R7 };
}

enum {
    GFX_TABLE_RECORDS     = 4,
    GFX_TABLE_RECORD_SIZE = 0x10,
    INIT_REF_SIZE         = 0xC
};

/* Load the graphics and tilemaps for this screen. r5 is only carried through
 * (the original saves it and restores it), so it is returned unchanged. */
static u32 load_screen_graphics(u32 r5) {
    u32 *ref = eDecompInitRefsBuffer;

    /* Build a decompression list from 4 records of {table key, entry index, two words}.
     * The first word of each list entry is looked up in the keyed table. */
    for (u32 i = 0; i < GFX_TABLE_RECORDS; i++) {
        Rec_off_804A69C *record = G(Rec_off_804A69C, A_off_804A69C + i * GFX_TABLE_RECORD_SIZE);
        u32 key = record->unk_00;
        u32 index = record->unk_04;

        *ref = call_getKeyedTableEntry_811FB84(key, index).r0;
        ref[1] = record->unk_08;
        ref[2] = record->unk_0C;
        ref += 3;
    }
    *ref = 0; /* list terminator */

    call_decompAndCopyData_sub_804A61C(eDecompInitRefsBuffer);
    call_decompAndCopyData_sub_804A61C(initRefs_804A6E4);

    /* CopyBackgroundTiles(x, y, 32x32 tile block, tile ids, width, height) */
    call_CopyBackgroundTiles_sub_804A61C(0, 0, 1, A_unk_2020A20, 30, 20);
    call_CopyBackgroundTiles_sub_804A61C(-30, 2, 1, A_unk_201CA20, 60, 17); /* starts one screen to the left */
    call_CopyBackgroundTiles_sub_804A61C(19, 2, 1, A_unk_2035C8C, 11, 17);

    return r5;
}

Next sub_804A61C(void) {
    /* the callees' arguments and results pass through r4, r6 and r7; the caller keeps them */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = load_screen_graphics(R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── menuCopyBackgroundTiles_804A7C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch; } call_battle_drawChipSelectFighterNames_81200EC_result_menuCopyBackgroundTiles_804A7C0;
/* register form: generated wrapper: battle_drawChipSelectFighterNames_81200EC has no typed C interface yet */
static inline call_battle_drawChipSelectFighterNames_81200EC_result_menuCopyBackgroundTiles_804A7C0 call_battle_drawChipSelectFighterNames_81200EC_menuCopyBackgroundTiles_804A7C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_drawChipSelectFighterNames_81200EC);
    return (call_battle_drawChipSelectFighterNames_81200EC_result_menuCopyBackgroundTiles_804A7C0){ R7 };
}

typedef struct { u32 row, bg_block, tile_map, saved_a, saved_b; bool c, v; } call_CopyBackgroundTiles_result_menuCopyBackgroundTiles_804A7C0;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_menuCopyBackgroundTiles_804A7C0 call_CopyBackgroundTiles_menuCopyBackgroundTiles_804A7C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_menuCopyBackgroundTiles_804A7C0){ R1, R2, R3, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 scratch; } call_battle_loadFolderChipGfx_8120390_result;
/* register form: generated wrapper: battle_loadFolderChipGfx_8120390 has no typed C interface yet */
static inline call_battle_loadFolderChipGfx_8120390_result call_battle_loadFolderChipGfx_8120390(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_loadFolderChipGfx_8120390);
    return (call_battle_loadFolderChipGfx_8120390_result){ R7 };
}

typedef struct { u32 scratch; } call_battle_buildChipFolderOamPack_81203E4_result;
/* register form: generated wrapper: battle_buildChipFolderOamPack_81203E4 has no typed C interface yet */
static inline call_battle_buildChipFolderOamPack_81203E4_result call_battle_buildChipFolderOamPack_81203E4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_buildChipFolderOamPack_81203E4);
    return (call_battle_buildChipFolderOamPack_81203E4_result){ R7 };
}

typedef struct { u32 scratch; } call_battle_loadChipIconSlots_8120458_result_menuCopyBackgroundTiles_804A7C0;
/* register form: generated wrapper: battle_loadChipIconSlots_8120458 has no typed C interface yet */
static inline call_battle_loadChipIconSlots_8120458_result_menuCopyBackgroundTiles_804A7C0 call_battle_loadChipIconSlots_8120458_menuCopyBackgroundTiles_804A7C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_loadChipIconSlots_8120458);
    return (call_battle_loadChipIconSlots_8120458_result_menuCopyBackgroundTiles_804A7C0){ R7 };
}

typedef struct { u32 scratch; } call_battle_fillChipPackEntries_81204C4_result;
/* register form: generated wrapper: battle_fillChipPackEntries_81204C4 has no typed C interface yet */
static inline call_battle_fillChipPackEntries_81204C4_result call_battle_fillChipPackEntries_81204C4(u32 r0, u32 r1, u32 *r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_fillChipPackEntries_81204C4);
    return (call_battle_fillChipPackEntries_81204C4_result){ R7 };
}

typedef struct { u32 scratch; } call_battle_decodePanelTiles_8120618_result;
/* register form: generated wrapper: battle_decodePanelTiles_8120618 has no typed C interface yet */
static inline call_battle_decodePanelTiles_8120618_result call_battle_decodePanelTiles_8120618(u32 r0, BattleObject *r1, u32 *r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = (u32)(uintptr_t)r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_decodePanelTiles_8120618);
    return (call_battle_decodePanelTiles_8120618_result){ R7 };
}

/* The list columns are built as tile maps and then copied to this background tile block,
 * each one 14 tiles tall starting at row 4. */
#define BG_TILE_BLOCK   2
#define PANEL_ROW       4
#define PANEL_HEIGHT    0xE

/* Argument of the list-drawing routines: number of list rows */
#define LIST_ROWS       7

/* Argument of the fighter name drawing routine */
#define FIGHTER_NAME_PALETTE        0xB

/* VRAM destination of the folder chip graphics */
#define FOLDER_CHIP_GFX_VRAM        0x6007600
/* VRAM destination of the chip folder OAM pack graphics */
#define CHIP_FOLDER_PACK_VRAM       0x6006B80

/* Tile map entry: palette number in the top 4 bits, first tile number below */
#define TILE_ENTRY(palette, tile) (((palette) << 12) | (tile))

/* Base tile map entries (palette + first tile) of each list column */
#define CHIP_FOLDER_PACK_TILE_ENTRY TILE_ENTRY(0xA, 0x35C)
#define CHIP_ICON_TILE_ENTRY        TILE_ENTRY(0xB, 0x216)
#define PACK_ENTRY_TILE_ENTRY       TILE_ENTRY(9, 0x34F)
#define LAST_PANEL_TILE_ENTRY       TILE_ENTRY(0xB, 0x200)

/* Panel columns are given as 0x1E (the screen width in tiles) past the visible column */
#define PANEL_COLUMN(x) ((x) - 0x1E)

/* Where each list column is copied (tile map column) and how wide it is (tiles) */
enum {
    FIGHTER_NAMES_COLUMN = 0x21,
    FIGHTER_NAMES_WIDTH = 8,
    FOLDER_CHIP_COLUMN = 0x1F,
    FOLDER_CHIP_WIDTH = 2,
    CHIP_FOLDER_PACK_COLUMN = 0x29,
    CHIP_FOLDER_PACK_WIDTH = 2,
    CHIP_ICON_COLUMN = 0x2B,
    CHIP_ICON_WIDTH = 1,
    PACK_ENTRY_COLUMN = 0x2C,
    PACK_ENTRY_WIDTH = 2,
    LAST_PANEL_COLUMN = 0x2E,
    LAST_PANEL_WIDTH = 2
};

/* Halfword of the menu state passed to every list-drawing routine */
#define MENU_LIST_POSITION(menu) LD16((menu) + 0x2E)

/* Draw each column of the chip list menu and copy it to the background.
 * Returns the row value the last background copy leaves behind. */
u32 copy_menu_background_tiles(u32 menu) {
    call_CopyBackgroundTiles_result_menuCopyBackgroundTiles_804A7C0 copy;

    /* fighter names */
    call_battle_drawChipSelectFighterNames_81200EC_menuCopyBackgroundTiles_804A7C0(
        MENU_LIST_POSITION(menu), A_unk_202A3E0, A_eTileIds20345FC, FIGHTER_NAME_PALETTE, LIST_ROWS);
    call_CopyBackgroundTiles_menuCopyBackgroundTiles_804A7C0(PANEL_COLUMN(FIGHTER_NAMES_COLUMN), PANEL_ROW, BG_TILE_BLOCK,
                             A_eTileIds20345FC, FIGHTER_NAMES_WIDTH, PANEL_HEIGHT);

    /* folder chip graphics */
    call_battle_loadFolderChipGfx_8120390(
        MENU_LIST_POSITION(menu), A_unk_202A3E0, A_eTileIds20346DC, A_byte_804A264,
        FOLDER_CHIP_GFX_VRAM, LIST_ROWS);
    call_CopyBackgroundTiles_menuCopyBackgroundTiles_804A7C0(PANEL_COLUMN(FOLDER_CHIP_COLUMN), PANEL_ROW, BG_TILE_BLOCK,
                             A_eTileIds20346DC, FOLDER_CHIP_WIDTH, PANEL_HEIGHT);

    /* chip folder / pack column */
    call_battle_buildChipFolderOamPack_81203E4(
        MENU_LIST_POSITION(menu), A_unk_202A3E0, A_eTileIds2034714, CHIP_FOLDER_PACK_TILE_ENTRY,
        CHIP_FOLDER_PACK_VRAM, LIST_ROWS);
    call_CopyBackgroundTiles_menuCopyBackgroundTiles_804A7C0(PANEL_COLUMN(CHIP_FOLDER_PACK_COLUMN), PANEL_ROW, BG_TILE_BLOCK,
                             A_eTileIds2034714, CHIP_FOLDER_PACK_WIDTH, PANEL_HEIGHT);

    /* chip icons */
    call_battle_loadChipIconSlots_8120458_menuCopyBackgroundTiles_804A7C0(
        MENU_LIST_POSITION(menu), A_unk_202A3E0, A_eTileIds203474C, CHIP_ICON_TILE_ENTRY,
        LIST_ROWS);
    call_CopyBackgroundTiles_menuCopyBackgroundTiles_804A7C0(PANEL_COLUMN(CHIP_ICON_COLUMN), PANEL_ROW, BG_TILE_BLOCK,
                             A_eTileIds203474C, CHIP_ICON_WIDTH, PANEL_HEIGHT);

    /* pack entries */
    call_battle_fillChipPackEntries_81204C4(
        MENU_LIST_POSITION(menu), A_unk_202A3E0, eTileIds2034768, PACK_ENTRY_TILE_ENTRY,
        LIST_ROWS);
    call_CopyBackgroundTiles_menuCopyBackgroundTiles_804A7C0(PANEL_COLUMN(PACK_ENTRY_COLUMN), PANEL_ROW, BG_TILE_BLOCK,
                             A_eTileIds2034768, PACK_ENTRY_WIDTH, PANEL_HEIGHT);

    /* last panel column */
    call_battle_decodePanelTiles_8120618(
        MENU_LIST_POSITION(menu), G(BattleObject, A_unk_202A3E0), eTileIds20347A0, LAST_PANEL_TILE_ENTRY,
        LIST_ROWS);
    copy = call_CopyBackgroundTiles_menuCopyBackgroundTiles_804A7C0(PANEL_COLUMN(LAST_PANEL_COLUMN), PANEL_ROW, BG_TILE_BLOCK,
                             A_eTileIds20347A0, LAST_PANEL_WIDTH, PANEL_HEIGHT);
    return copy.row;
}

/* menuCopyBackgroundTiles_804A7C0(r5 = menu state)
 * The row output is left as the last copy set it; r4 and r5 are restored. */
Next menuCopyBackgroundTiles_804A7C0(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R1 = copy_menu_background_tiles(R5);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectNameAndIconRows ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_battle_drawChipSelectFighterNames_81200EC_result;
/* register form: generated wrapper: battle_drawChipSelectFighterNames_81200EC has no typed C interface yet */
static inline call_battle_drawChipSelectFighterNames_81200EC_result call_battle_drawChipSelectFighterNames_81200EC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_drawChipSelectFighterNames_81200EC);
    return (call_battle_drawChipSelectFighterNames_81200EC_result){ R7 };
}

typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result_battle_drawChipSelectNameAndIconRows;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_drawChipSelectNameAndIconRows call_CopyBackgroundTiles_battle_drawChipSelectNameAndIconRows(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_drawChipSelectNameAndIconRows){ R6, R7 };
}

typedef struct { u32 r7; } call_battle_loadChipIconSlots_8120458_result;
/* register form: generated wrapper: battle_loadChipIconSlots_8120458 has no typed C interface yet */
static inline call_battle_loadChipIconSlots_8120458_result call_battle_loadChipIconSlots_8120458(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_loadChipIconSlots_8120458);
    return (call_battle_loadChipIconSlots_8120458_result){ R7 };
}

#define CHIP_SELECT_MAX_NAME_ROWS 7

/* Number of fighter name rows to show on the chip select screen, capped at 7. */
static s32 chip_select_name_row_count(void) {
    s32 count = dword_200ACB0;
    if (count > CHIP_SELECT_MAX_NAME_ROWS)
        count = CHIP_SELECT_MAX_NAME_ROWS;
    return count;
}

/* Render the chip select screen's fighter names and chip icon column, then
 * place both tile maps on the background. `state` is the caller's r5 struct;
 * its halfword at +0x24 is handed to both renderers. */
void draw_chip_select_name_and_icon_rows(SubMenu *state) {
    /* Draw the name graphics, one row per fighter. */
    call_battle_drawChipSelectFighterNames_81200EC(
        state->CursorB, A_word_202A020, A_unk_2034458, 0xB,
        chip_select_name_row_count());

    /* Name rows: 8 tiles wide, 2 tiles high per fighter, at (20, 4). */
    call_CopyBackgroundTiles_battle_drawChipSelectNameAndIconRows(20, 4, 2, A_unk_2034458,
                             8, chip_select_name_row_count() << 1);

    /* Load the chip icons. */
    call_battle_loadChipIconSlots_8120458(
        state->CursorB, A_word_202A020, A_unk_20345A8, (0xB << 12) | 0x216,
        7);

    /* Icon column: 1 tile wide, 14 tiles high, at (28, 4). */
    call_CopyBackgroundTiles_battle_drawChipSelectNameAndIconRows(28, 4, 2, A_unk_20345A8, 1, 14);
}

/* battle_drawChipSelectNameAndIconRows(r5 = state); r4-r7 are left as on entry */
Next battle_drawChipSelectNameAndIconRows(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_chip_select_name_and_icon_rows(G(SubMenu, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── req_takeOrderedChips ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

void increment_purchase_count(u32 shopIndex, u32 itemId);
/* generated wrapper: shop_incrementPurchaseCount calls its typed function increment_purchase_count directly (C values, no guest registers) */
static inline void call_shop_incrementPurchaseCount(u32 shopIndex, u32 itemId) {
    increment_purchase_count(shopIndex, itemId);
}

#define ORDER_ENTRY_SIZE      0x20
#define ORDER_ENTRY_KEY       0x00  /* u16: id passed to the purchase counter */
#define ORDER_ENTRY_CHIP      0x1C  /* packed: bits 0-6 chip code, bits 7-15 chip id */
#define ORDER_COUNT_OFFSET    0x1E  /* u16 in the caller's state: number of ordered entries */
#define ORDER_PURCHASE_SHOP   9     /* shop whose purchase counts are updated */

/* Take one of each ordered chip and record the purchase.
 * The first entry is always processed, even if the count is 0. */
void take_ordered_chips(SubMenu *state) {
    u32 entry = A_word_202A020;
    s32 count = state->EntryCount;
    s32 i = 0;

    do {
        u32 chip = LD32(entry + ORDER_ENTRY_CHIP);
        u32 chipId = (chip << 16) >> 23;
        u32 chipCode = chip & 0x7F;

        call_TakeChips(chipId, chipCode, 1);
        call_shop_incrementPurchaseCount(ORDER_PURCHASE_SHOP, LD16(entry + ORDER_ENTRY_KEY));

        entry += ORDER_ENTRY_SIZE;
        i++;
    } while (i < count);
}

/* req_takeOrderedChips(r5 = state holding the order count) */
Next req_takeOrderedChips(void) {
    take_ordered_chips(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── sub_804A9A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_animated_oam(SubMenu *obj, u32 high, u32 base, u32 variantOffset, u32 animOffset, u32 arg3, u32 arg4);
/* generated wrapper: battleObject_queueAnimatedOamStep_804A9F0 calls its typed function queue_animated_oam directly (C values, no guest registers) */
static inline void call_sub_804A9F0(u32 xOffset, u32 paramA, u32 paramB, u32 paramC, u32 layoutTable, SubMenu *context, u32 paramD) {
    queue_animated_oam(context, xOffset, paramA, paramB, paramC, layoutTable, paramD);
}

enum {
    SCREEN_WIDTH_PX = 240,
    TILE_PX = 8,
    /* fixed layout starts 30 tiles in from the right edge (evaluates to 0) */
    FIXED_LAYOUT_X_OFFSET_PX = SCREEN_WIDTH_PX - 30 * TILE_PX,
    /* the four numeric arguments below are known only from their values */
    FIXED_LAYOUT_PARAM_A = 0x20,        /* callee arg 2 */
    FIXED_LAYOUT_PARAM_B = 0x2A,        /* callee arg 3 */
    FIXED_LAYOUT_PARAM_C = 0x13,        /* callee arg 4 */
    FIXED_LAYOUT_PARAM_D = 0x40000000,  /* callee arg 7 */
};

/* Call battleObject_queueAnimatedOamStep_804A9F0 with the fixed layout data at byte_804A29C.
 * `context` is the caller's context, handed through to the callee. The meaning of the
 * numeric arguments is inferred only from their values. */
void sub_804A9A0_run_fixed_layout(SubMenu *context) {
    call_sub_804A9F0(FIXED_LAYOUT_X_OFFSET_PX,
                     FIXED_LAYOUT_PARAM_A,
                     FIXED_LAYOUT_PARAM_B,
                     FIXED_LAYOUT_PARAM_C,
                     A_byte_804A29C,
                     context,
                     FIXED_LAYOUT_PARAM_D);
}

/* sub_804A9A0(context); the saved registers r4-r7 are restored afterwards */
Next sub_804A9A0(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    sub_804A9A0_run_fixed_layout(G(SubMenu, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_804A9C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_animated_oam(SubMenu *obj, u32 high, u32 base, u32 variantOffset, u32 animOffset, u32 arg3, u32 arg4);
/* generated wrapper: battleObject_queueAnimatedOamStep_804A9F0 calls its typed function queue_animated_oam directly (C values, no guest registers) */
static inline void call_battleObject_queueAnimatedOamStep_804A9F0(u32 high, u32 base, u32 variantOffset, u32 animOffset, u32 arg3, SubMenu *obj, u32 arg4) {
    queue_animated_oam(obj, high, base, variantOffset, animOffset, arg3, arg4);
}

/* Queue the animated OAM step for a battle object when its 16-bit field at +0x24 is nonzero.
 * The step uses x = 0xE0 - (0x1E << 3) = -16, y = 0x20, frame/flags 0, sprite table byte_804A2A4.
 * The generated wrapper overwrites r4 and r6 with its arguments, so the adapter restores them. */
static void queue_oam_step_if_active(SubMenu *object) {
    if (object->CursorB == 0)
        return;

    u32 x = 0xE0u - (0x1Eu << 3);
    u32 y = 0x20;
    u32 zero = 0;
    u32 unused = 0x12;
    u32 sprite_table = A_byte_804A2A4;

    call_battleObject_queueAnimatedOamStep_804A9F0(x, y, zero, unused, sprite_table, object, 0);
}

/* sub_804A9C4(r5 = battle object) -> - (r4 and r6 are preserved, as the original pushes and pops them) */
Next sub_804A9C4(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    queue_oam_step_if_active(G(SubMenu, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_queueAnimatedOamStep_804A9F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result call_battleObject_queueOamFromTableRow_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result){ R0, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0 call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_804A9F0(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0){ result.index, result.byte };
}

/* The object's animation byte: frame in the low nibble, ticks left in the high nibble. */
#define ANIM_FRAME_MASK   0xF
#define ANIM_TIMER_SHIFT  4
/* Distance between two variants in the value packed into the low half of r0. */
#define VARIANT_STRIDE    0x10

/* Queue the object's OAM entry for its current animation frame, then count the
 * frame timer down. When the timer runs out, step to the next frame and reload
 * the timer from the animation table.
 *   obj            guest address of the object
 *   high           value for the upper halfword of the queue function's first argument
 *   base           value for its lower halfword, before the variant offset
 *   variantOffset  object field holding the variant number (0 = no variant)
 *   animOffset     object field holding the animation byte
 *   arg3, arg4     passed through to the queue function */
void queue_animated_oam(SubMenu *obj, u32 high, u32 base, u32 variantOffset,
                               u32 animOffset, u32 arg3, u32 arg4) {
    u32 variant = 0;
    if (variantOffset != 0)
        variant = LD16((u32)(uintptr_t)obj + variantOffset);

    u32 packed = (high << 16) | (base + variant * VARIANT_STRIDE);
    u32 anim = LD8((u32)(uintptr_t)obj + animOffset);
    u32 queued = call_battleObject_queueOamFromTableRow_811FAF4(
                     packed, 0x20002, anim & ANIM_FRAME_MASK, arg3, arg4).r0;

    u32 timer = (anim >> ANIM_TIMER_SHIFT) - 1;
    if (timer == 0) {
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_sub_804A9F0 next =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_sub_804A9F0(queued, dword_804A2AC);
        ST8((u32)(uintptr_t)obj + animOffset, next.index);   /* new frame */
        timer = next.byte;                  /* its duration */
    }

    u32 frame = LD8((u32)(uintptr_t)obj + animOffset) & ANIM_FRAME_MASK;
    ST8((u32)(uintptr_t)obj + animOffset, frame | (timer << ANIM_TIMER_SHIFT));
}

/* battleObject_queueAnimatedOamStep_804A9F0(r0 = high half, r1 = base, r2 = variant field offset,
 *             r3 = animation field offset, r4, r6 = queue arguments, r5 = object) */
Next battleObject_queueAnimatedOamStep_804A9F0(void) {
    u32 savedR4 = R4;
    queue_animated_oam(G(SubMenu, R5), R0, R1, R2, R3, savedR4, R6);
    R4 = savedR4;   /* the queue call takes r6 in r4; the caller's r4 is preserved */
    RETURN_TO_CALLER();
}

/* ── menu_queueScrollKnob_804AA58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_queueOamEntryPacked_result;
/* register form: generated wrapper: object_queueOamEntryPacked has no typed C interface yet */
static inline call_object_queueOamEntryPacked_result call_object_queueOamEntryPacked(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_queueOamEntryPacked);
    return (call_object_queueOamEntryPacked_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The original builds this as 0x182 - (0x1E << 3). */
#define SCROLL_KNOB_OAM_ARG0 (0x182 - (0x1E << 3))
#define SCROLL_KNOB_OAM_ARG1 0x1C
#define SCROLL_KNOB_OAM_ARG2 0x28
#define SCROLL_KNOB_OAM_ARG3 0x2E

/* Queue the sprite for the menu's scroll bar knob. `context` is the caller's r5,
 * which the OAM queue routine reads. */
void queue_scroll_knob(u32 context) {
    call_object_queueOamEntryPacked(SCROLL_KNOB_OAM_ARG0, SCROLL_KNOB_OAM_ARG1,
                                    SCROLL_KNOB_OAM_ARG2, SCROLL_KNOB_OAM_ARG3,
                                    context);
}

/* menu_queueScrollKnob_804AA58(r5 = context); r0-r3 and flags are left by the queue call */
Next menu_queueScrollKnob_804AA58(void) {
    queue_scroll_knob(R5);
    RETURN_TO_CALLER();
}

/* ── object_queueOamEntryPacked ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 tileAttr, queueArg, tileBase, subIndex; bool z, n, c, v; } call_object_computeAndQueueOamEntry_811FA98_result_object_queueOamEntryPacked;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result_object_queueOamEntryPacked call_object_computeAndQueueOamEntry_811FA98_object_queueOamEntryPacked(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result_object_queueOamEntryPacked){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fixed arguments this entry point passes to the OAM compute-and-queue routine. */
#define PACKED_OAM_QUEUE_PARAMS 0x20002
#define PACKED_OAM_PIECE_COUNT 7
#define PACKED_OAM_BASE_TILE 0xC24C
#define PACKED_OAM_DURATION 0x64

/* Queue an OAM entry for an object: the first two arguments are packed into one
 * word (high half | low half), and the other two point at the object's halfword
 * fields (tile and sub-index) that are handed to the queue routine. */
static void queue_object_oam_entry_packed(u32 packedHigh, u32 packedLow,
                                          const u16 *tileField, const u16 *subIndexField) {
    u32 packed = (packedHigh << 16) | packedLow;
    u32 tile = *tileField;
    u32 subIndex = *subIndexField;

    call_object_computeAndQueueOamEntry_811FA98_object_queueOamEntryPacked(packed, PACKED_OAM_QUEUE_PARAMS, tile, subIndex,
                                                PACKED_OAM_PIECE_COUNT, PACKED_OAM_BASE_TILE, PACKED_OAM_DURATION);
}

/* object_queueOamEntryPacked(r0 = high half, r1 = low half, r2/r3 = field offsets, r5 = object)
 * r0-r3 and the flags are whatever the queue routine leaves behind.
 * r4, r6 and r7 are returned to the caller unchanged. */
Next object_queueOamEntryPacked(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    queue_object_oam_entry_packed(R0, R1, G(u16, R5 + R2), G(u16, R5 + R3));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── pet_menuCancel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
typedef struct { bool z; bool n; } call_IsButtonPressed_result_pet_menuCancel;
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline call_IsButtonPressed_result_pet_menuCancel call_IsButtonPressed_pet_menuCancel(u32 r0) {
    u32 result = read_pressed_buttons();
    return (call_IsButtonPressed_result_pet_menuCancel){ (r0 & result) == 0, (s32)(r0 & result) < 0 };
}

u32 spin_menu_cursor(s32 position, SubMenu *menu);
typedef struct { bool z; bool n; } call_pet_menuSpinCursorStep_result_pet_menuCancel;
/* generated wrapper: pet_menuSpinCursorStep calls its typed function spin_menu_cursor directly (C values, no guest registers) */
static inline call_pet_menuSpinCursorStep_result_pet_menuCancel call_pet_menuSpinCursorStep_pet_menuCancel(u32 r0, SubMenu *menu) {
    u32 result = spin_menu_cursor((s32)r0, menu);
    return (call_pet_menuSpinCursorStep_result_pet_menuCancel){ result == 0, (s32)result < 0 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_pet_menuCancel;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_menuCancel call_PlaySoundEffect_pet_menuCancel(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_menuCancel){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result_pet_menuCancel;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_pet_menuCancel call_SetScreenFade_pet_menuCancel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_pet_menuCancel){ R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* A value whose N and Z flags match the ones a callee returned. */
static u32 flags_value(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1;
}

/* PET menu: handle the B (cancel) button.
 * menu points to the menu's state block; its first byte is the menu state.
 * While the halfword at +0x1E is nonzero, B only steps the cursor spin along.
 * Otherwise B plays the cancel sound, switches to state 8 and starts the screen fade.
 * sound_r2 is the caller's r2, handed on to PlaySoundEffect.
 * Returns a value carrying the N/Z flags of the last callee, which callers test. */
static u32 pet_menu_cancel(u32 sound_r2, SubMenu *menu) {
    call_IsButtonPressed_result_pet_menuCancel button = call_IsButtonPressed_pet_menuCancel(JOYPAD_B);
    if (button.z)
        return flags_value(button.z, button.n);

    u32 spin = menu->EntryCount;
    if (spin != 0) {
        call_pet_menuSpinCursorStep_result_pet_menuCancel step = call_pet_menuSpinCursorStep_pet_menuCancel(spin, menu);
        return flags_value(step.z, step.n);
    }

    call_PlaySoundEffect_pet_menuCancel(SOUND_UNSELECT_68, sound_r2);
    menu->idx_00 = 8;
    call_SetScreenFade_result_pet_menuCancel fade = call_SetScreenFade_pet_menuCancel(0xC, 0x10);
    return flags_value(fade.z, fade.n);
}

/* pet_menuCancel(r2, r5 = menu state) -> nz; r2/r5 are left as the callees leave them */
Next pet_menuCancel(void) {
    SET_FLAGS_NZ(pet_menu_cancel(R2, G(SubMenu, R5)));
    RETURN_TO_CALLER();
}

/* ── submenu_toggleStateStartOrB ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_toggleStateStartOrB(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { bool z; bool n; } call_PlaySoundEffect_result_submenu_toggleStateStartOrB;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_submenu_toggleStateStartOrB call_PlaySoundEffect_submenu_toggleStateStartOrB(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_submenu_toggleStateStartOrB){ (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0 };
}

enum {
    MENU_STATE_RETURN  = 4,     /* state entered when the submenu is closed */
    MENU_STATE_SUBMENU = 0x14,  /* state while the submenu is open */
};

#define MENU_STATE_OFFSET          0x00
#define MENU_SUBMENU_FIELD_OFFSET  0x34  /* halfword reset when the submenu opens */

/* A value whose N and Z flags match the given pair (Z and N are never both set). */
static u32 value_with_nz(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1;
}

/* Start opens the submenu; Start or B closes it again.
 * Returns a value carrying the N/Z flags the caller branches on:
 * those of the sound call if the state changed, zero otherwise.
 * r2 is only passed through to PlaySoundEffect. */
u32 toggle_submenu_state(SubMenu *menu, u32 r2) {
    if (call_IsButtonPressed_submenu_toggleStateStartOrB(JOYPAD_START)) {
        /* Without Start, only B on an open submenu does anything */
        if (menu->idx_00 != MENU_STATE_SUBMENU)
            return 0;
        if (call_IsButtonPressed_submenu_toggleStateStartOrB(JOYPAD_B))
            return 0;
    }

    if (menu->idx_00 == MENU_STATE_SUBMENU) {
        menu->idx_00 = MENU_STATE_RETURN;
        call_PlaySoundEffect_result_submenu_toggleStateStartOrB sound = call_PlaySoundEffect_submenu_toggleStateStartOrB(SOUND_EXIT_SUBMENU, r2);
        return value_with_nz(sound.z, sound.n);
    }

    menu->idx_00 = MENU_STATE_SUBMENU;
    menu->CursorRow = 0;
    call_PlaySoundEffect_result_submenu_toggleStateStartOrB sound = call_PlaySoundEffect_submenu_toggleStateStartOrB(SOUND_MENU_SELECT, r2);
    return value_with_nz(sound.z, sound.n);
}

/* submenu_toggleStateStartOrB(r5 = menu state struct, r2 = sound argument) -> nz */
Next submenu_toggleStateStartOrB(void) {
    u32 flags = toggle_submenu_state(G(SubMenu, R5), R2);
    SET_FLAGS_NZ(flags);
    RETURN_TO_CALLER();
}

/* ── submenu_confirmSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_submenu_confirmSelection(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

void latch_coordinate_pair(u32 selector, SubMenu *object, u32 dest_offset);
/* generated wrapper: pet_latchCoordinatePair_804AB4C calls its typed function latch_coordinate_pair directly (C values, no guest registers) */
static inline void call_sub_804AB4C_submenu_confirmSelection(u32 selector, u32 dest_offset, SubMenu *object) {
    latch_coordinate_pair(selector, object, dest_offset);
}

typedef struct { u32 r2, r5, r6, r7, r10; } call_submenu_stageEntry_result_submenu_confirmSelection;
/* register form: generated wrapper: submenu_stageEntry has no typed C interface yet */
static inline call_submenu_stageEntry_result_submenu_confirmSelection call_submenu_stageEntry_submenu_confirmSelection(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_stageEntry);
    return (call_submenu_stageEntry_result_submenu_confirmSelection){ R2, R5, R6, R7, R10 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_submenu_confirmSelection(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SUBMENU_CURSOR_BYTE    = 0x03, /* upper six bits hold the highlighted choice */
    SUBMENU_SELECTION      = 0x44, /* chosen entry, counted from 1 */
    SUBMENU_SELECTION_COPY = 0x45
};

/* When A is pressed, record the highlighted submenu entry, stage it and play
 * the confirm sound. Returns 1 if a selection was confirmed, 0 otherwise. */
static u32 confirm_submenu_selection(SubMenu *menu) {
    if (call_IsButtonPressed_submenu_confirmSelection(JOYPAD_A))
        return 0;

    u32 selection = (menu->JumpOffset03 >> 2) + 1;
    menu->FolderSlotA = selection;
    call_sub_804AB4C_submenu_confirmSelection(selection, SUBMENU_SELECTION, menu);

    /* re-read: the call above may have changed the stored selection */
    menu->FolderSlotAPrev = menu->FolderSlotA;

    call_submenu_stageEntry_result_submenu_confirmSelection staged = call_submenu_stageEntry_submenu_confirmSelection((u32)(uintptr_t)menu);
    call_PlaySoundEffect_submenu_confirmSelection(SOUND_MENU_SELECT, staged.r2);
    return 1;
}

/* submenu_confirmSelection(r5 = submenu state) -> Z clear if confirmed */
Next submenu_confirmSelection(void) {
    u32 saved_r4 = R4; /* pet_latchCoordinatePair_804AB4C takes an argument in r4; the caller's value is kept */
    u32 confirmed = confirm_submenu_selection(G(SubMenu, R5));
    R4 = saved_r4;
    SET_FLAGS_NZ(confirmed);
    RETURN_TO_CALLER();
}

/* ── pet_latchCoordinatePair_804AB4C ── */
/* Offsets in the object at r5. */
#define OBJ_ALT_PAIR_FIRST      0x20  /* coordinate pair used when the selector is 1 */
#define OBJ_ALT_PAIR_SECOND     0x24
#define OBJ_PAIR_FIRST          0x2A  /* coordinate pair used otherwise */
#define OBJ_PAIR_SECOND         0x2E
#define OBJ_SAVED_FIRST         0x3C  /* copy of the chosen pair */
#define OBJ_SAVED_SECOND        0x3E
#define OBJ_SAVED_SELECTOR      0x40

#define SELECT_ALT_PAIR 1

/* Latch one of the object's two coordinate pairs, remember which one was
 * selected, and write the pair's sum to the halfword at dest_offset + 2. */
void latch_coordinate_pair(u32 selector, SubMenu *object, u32 dest_offset) {
    u16 first = object->ListRow;
    u16 second = object->ListTop;

    if (selector == SELECT_ALT_PAIR) {
        first = object->CursorA;
        second = object->CursorB;
    }

    object->TransferPosition = selector;
    object->StagedX = first;
    object->StagedY = second;
    ST16((u32)(uintptr_t)object + dest_offset + 2, first + second);
}

/* pet_latchCoordinatePair_804AB4C(r0 = selector, r4 = destination offset, r5 = object) */
Next pet_latchCoordinatePair_804AB4C(void) {
    latch_coordinate_pair(R0, G(SubMenu, R5), R4);
    RETURN_TO_CALLER();
}

/* ── submenu_stageEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r10; } call_PlaySoundEffect_result_submenu_stageEntry;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_stageEntry call_PlaySoundEffect_submenu_stageEntry(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_stageEntry){ R1, R2, R3, R5, R10 };
}

u32 count_matching_entries(u32 id, SubMenu *owner);
/* generated wrapper: submenu_incrementMatchingEntryHits_804AD60 calls its typed function count_matching_entries directly (C values, no guest registers) */
static inline u32 call_submenu_incrementMatchingEntryHits_804AD60(u32 id, SubMenu *owner) {
    return count_matching_entries(id, owner);
}

typedef struct { u32 r2, r3; } call_CopyByEightWords_result_submenu_stageEntry;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_submenu_stageEntry call_CopyByEightWords_submenu_stageEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_submenu_stageEntry){ R2, R3 };
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_submenu_stageEntry(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

typedef struct { u32 r0, r2, r5, r7; } call_stampRecordCounts_result;
/* register form: generated wrapper: stampRecordCounts has no typed C interface yet */
static inline call_stampRecordCounts_result call_stampRecordCounts(u32 r0) {
    R0 = r0;
    GUEST_CALL(stampRecordCounts);
    return (call_stampRecordCounts_result){ R0, R2, R5, R7 };
}

void reset_s2001c04_slots(Toolkit *toolkit_addr);
/* generated wrapper: submenu_resetS2001c04Slots_804ADD0 calls its typed function reset_s2001c04_slots directly (C values, no guest registers) */
static inline void call_sub_804ADD0(void) {
    reset_s2001c04_slots(G(Toolkit, A_eToolkit));
}

void step_two_phase_countdown(SubMenu *obj);
/* generated wrapper: stepTwoPhaseCountdown calls its typed function step_two_phase_countdown directly (C values, no guest registers) */
static inline void call_stepTwoPhaseCountdown(u32 obj) {
    step_two_phase_countdown(G(SubMenu, obj));
}

typedef struct { u32 r2, r5; } call_submenu_copyListWithTerminator_804ADE0_result;
/* register form: generated wrapper: submenu_copyListWithTerminator_804ADE0 has no typed C interface yet */
static inline call_submenu_copyListWithTerminator_804ADE0_result call_submenu_copyListWithTerminator_804ADE0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(submenu_copyListWithTerminator_804ADE0);
    return (call_submenu_copyListWithTerminator_804ADE0_result){ R2, R5 };
}

void clamp_list_scroll(SubMenu *list);
/* generated wrapper: submenu_clampListScrollWindow_804ADB0 calls its typed function clamp_list_scroll directly (C values, no guest registers) */
static inline void call_submenu_clampListScrollWindow_804ADB0(SubMenu *list) {
    clamp_list_scroll(list);
}

void run_chip_trader_script(u32 scriptIdx);
/* generated wrapper: chipTrader_runTextScript_804AF10 calls its typed function run_chip_trader_script directly (C values, no guest registers) */
static inline void call_chipTrader_runTextScript_804AF10(u32 scriptIdx) {
    run_chip_trader_script(scriptIdx);
}

enum {
    ENTRY_SIZE_submenu_stageEntry = 0x20,        /* bytes per list record */

    /* fields of a list record */
    ENTRY_ID_submenu_stageEntry = 0x14,          /* u16: 0 means the slot is empty */
    ENTRY_ID_AND_COUNT = 0x14,/* u32: id in the low half, quantity in the high half */
    ENTRY_COUNT = 0x16,       /* u16: quantity */
    ENTRY_CHECK_ID = 0x1C,    /* u16: passed to submenu_incrementMatchingEntryHits_804AD60 when staging */

    /* fields of the submenu state (r5) */
    MENU_STATE_submenu_stageEntry = 0x00,
    MENU_RECORD_STAMP = 0x17,
    MENU_STAGED_TOTAL = 0x1E,
    MENU_STAGED_OVERFLOW = 0x24, /* staged entries beyond the 7 visible rows */
    MENU_LIST_COUNT = 0x28,
    MENU_LIST_SCROLL = 0x2A,
    MENU_LIST_CURSOR_ROW = 0x2E,
    MENU_REPEAT_TIMER = 0x3C,
    MENU_CURSOR_LIST = 0x44,     /* u8: which list the cursor is in */
    MENU_CURSOR_INDEX = 0x46,    /* u16: entry index in that list */
    MENU_CURSOR_WORD2 = 0x48,

    VISIBLE_ROWS = 7
};

/* Move the whole record under the cursor out of the staging list (word_202A020)
 * and append it to the list at unk_202A3E0. */
static void return_staged_entry(SubMenu *menu, u32 entry, u32 index) {
    if (LD16(entry + ENTRY_ID_submenu_stageEntry) == 0) {
        call_PlaySoundEffect_submenu_stageEntry(SOUND_CANT_JACK_IN, index);
        return;
    }

    if (call_submenu_incrementMatchingEntryHits_804AD60(LD16(entry + ENTRY_CHECK_ID), menu) == 0) {
        u32 count = menu->PieceXOrCount;
        u32 dest = A_unk_202A3E0 + ENTRY_SIZE_submenu_stageEntry * count;

        ST16(entry + ENTRY_COUNT, 1);
        call_CopyByEightWords_submenu_stageEntry(entry, dest, ENTRY_SIZE_submenu_stageEntry);
        menu->PieceXOrCount = (u32)menu->PieceXOrCount + 1;
    }

    call_ZeroFillByEightWords_submenu_stageEntry(entry, ENTRY_SIZE_submenu_stageEntry);
    menu->Unk_17 = call_stampRecordCounts(menu->EntryCount).r0;
    call_sub_804ADD0();
}

/* Take one copy of the record under the cursor and put it in a free slot of the
 * staging list. */
static void stage_one_copy(SubMenu *menu, u32 entry) {
    u32 id_and_count = LD32(entry + ENTRY_ID_AND_COUNT);
    u32 count = id_and_count >> 16;

    if (count == 0) {
        call_PlaySoundEffect_submenu_stageEntry(SOUND_CANT_JACK_IN, id_and_count);
        return;
    }

    /* find the first empty staging slot */
    u32 capacity = eS200AC80.unk_30;
    u32 end = ENTRY_SIZE_submenu_stageEntry * capacity;
    u32 slot = 0;
    while (LD16(A_word_202A020 + slot) != 0) {
        slot += ENTRY_SIZE_submenu_stageEntry;
        if ((s32)slot >= (s32)end) {
            call_PlaySoundEffect_submenu_stageEntry(SOUND_CANT_JACK_IN, end); /* staging list is full */
            return;
        }
    }

    u32 total = (u32)menu->EntryCount + 1;
    menu->EntryCount = total;
    if (total > VISIBLE_ROWS)
        menu->CursorB = total - VISIBLE_ROWS;

    count--;
    if (count == 0) {
        /* last copy: move the record and close the gap it leaves in its list */
        call_CopyByEightWords_submenu_stageEntry(entry, A_word_202A020 + slot, ENTRY_SIZE_submenu_stageEntry);
        menu->Unk_17 = call_stampRecordCounts(menu->EntryCount).r0;

        u32 cursor = (u32)menu->ListRow + (u32)menu->ListTop;
        u32 list_count = (u32)menu->PieceXOrCount - 1;
        menu->PieceXOrCount = list_count;

        u32 entries_after = list_count - cursor;
        if (entries_after == 0)
            call_stepTwoPhaseCountdown((u32)(uintptr_t)menu); /* removed the bottom entry */

        call_submenu_copyListWithTerminator_804ADE0(entry + ENTRY_SIZE_submenu_stageEntry, entry, entries_after);
        call_submenu_clampListScrollWindow_804ADB0(menu);
        call_sub_804ADD0();
    } else {
        /* copies remain: lower the count, then copy the record to the staging slot */
        u32 id = LD32(entry + ENTRY_ID_AND_COUNT) & 0xFFFF;
        ST32(entry + ENTRY_ID_AND_COUNT, (count << 16) | id);
        call_CopyByEightWords_submenu_stageEntry(entry, A_word_202A020 + slot, ENTRY_SIZE_submenu_stageEntry);
        menu->Unk_17 = call_stampRecordCounts(menu->EntryCount).r0;
        call_sub_804ADD0();
    }

    /* staging list reached capacity: advance the submenu */
    s32 limit = eS200AC80.unk_30;
    if (limit <= (s32)menu->EntryCount) {
        call_chipTrader_runTextScript_804AF10(limit == 3 ? 2 : 8);
        menu->idx_00 = 0xC;
    }
}

/* Handle selecting the entry under the cursor, then reset the cursor-move state. */
static void stage_entry(SubMenu *menu) {
    u32 list_base = dword_804ACB0[menu->FolderSlotA];
    u32 index = menu->PairFirst;
    u32 entry = list_base + ENTRY_SIZE_submenu_stageEntry * index;

    if (list_base == A_word_202A020)
        return_staged_entry(menu, entry, index);
    else
        stage_one_copy(menu, entry);

    menu->CodeIndex = 0x7FFF;
    menu->PieceShapePtr = 0;
    menu->TileAttr48 = 0;
}

/* submenu_stageEntry(r5 = submenu state) */
Next submenu_stageEntry(void) {
    stage_entry(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── stampRecordCounts ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByEightWords_result_stampRecordCounts;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result_stampRecordCounts call_ZeroFillByEightWords_stampRecordCounts(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result_stampRecordCounts){ R2, R3 };
}

#define RECORD_SIZE        0x20
#define RECORD_ID          0x00   /* u16: ID that gets tallied (0 = empty record) */
#define RECORD_STAMP       0x14   /* u16 ID in the low half; the tally goes in the high half */

#define TALLY_TABLE_BYTES  0x78
#define TALLY_ENTRY_SIZE   4
#define TALLY_ID           0      /* u16, 0 marks the end of the list */
#define TALLY_COUNT        2      /* u16 */

typedef struct {
    u32 occupied;    /* number of records with a nonzero ID */
    u32 r2_left;     /* what the original leaves in r2 */
} RecordTally;

/* Address of the tally entry holding `id`, or of the first empty entry. */
static u32 find_tally_entry(u32 id) {
    Rec_unk_20343E0 *entry = unk_20343E0;

    for (;;) {
        u32 entry_id = entry->unk_00;
        if (entry_id == 0 || entry_id == id)
            return (u32)(uintptr_t)entry;
        entry += 1;
    }
}

/* Count how many records share each ID, then stamp that total onto the records. */
static RecordTally stamp_record_counts(u32 record_count) {
    u32 end = A_word_202A020 + record_count * RECORD_SIZE;
    u32 record;
    RecordTally result;

    result.occupied = 0;
    result.r2_left = call_ZeroFillByEightWords_stampRecordCounts(A_unk_20343E0, TALLY_TABLE_BYTES).r2;

    /* Pass 1: build the (ID, count) table. At least one record is always visited. */
    record = A_word_202A020;
    do {
        u32 id = LD16(record + RECORD_ID);
        if (id != 0) {
            u32 entry;

            result.occupied++;
            result.r2_left = result.occupied;

            entry = find_tally_entry(id);
            if (LD16(entry + TALLY_ID) != 0) {
                ST16(entry + TALLY_COUNT, LD16(entry + TALLY_COUNT) + 1);
            } else {
                ST16(entry + TALLY_ID, id);
                ST8(entry + TALLY_COUNT, 1);
            }
        }
        record += RECORD_SIZE;
    } while ((s32)record < (s32)end);

    /* Pass 2: put each stamp ID's total in the high half of its word. */
    record = A_word_202A020;
    do {
        u32 id = LD16(record + RECORD_STAMP);
        if (id != 0) {
            u32 total = LD16(find_tally_entry(id) + TALLY_COUNT);
            u32 stamp_id = LD32(record + RECORD_STAMP) & 0xFFFF;

            ST32(record + RECORD_STAMP, (total << 16) | stamp_id);
        }
        record += RECORD_SIZE;
    } while ((s32)record < (s32)end);

    return result;
}

/* stampRecordCounts(r0 = number of records) -> r0 = occupied records */
Next stampRecordCounts(void) {
    RecordTally tally = stamp_record_counts(R0);
    R0 = tally.occupied;
    R2 = tally.r2_left;
    RETURN_TO_CALLER();
}

/* ── submenu_incrementMatchingEntryHits_804AD60 ── */
enum {
    ENTRY_SIZE      = 0x20,
    oEntry_InUse    = 0x14, /* zero marks the end of the list */
    oEntry_HitCount = 0x16,
    oEntry_Id       = 0x1C,
    oOwner_EntryCount = 0x28,
};

/* Bump the counter of every listed entry matching `id`. Returns 1 if any matched, else 0. */
u32 count_matching_entries(u32 id, SubMenu *owner) {
    u32 found = 0;
    u32 count = owner->PieceXOrCount;

    if (count == 0)
        return found;

    u32 entry = A_unk_202A3E0;
    u32 end = entry + count * ENTRY_SIZE;
    do {
        if (LD16(entry + oEntry_InUse) == 0)
            break;
        if (LD16(entry + oEntry_Id) == id) {
            u32 hits = LD16(entry + oEntry_HitCount) + 1;
            ST16(entry + oEntry_HitCount, hits);
            /* Original quirk: the register holding the searched id is reused for the
             * new count, so later entries are compared against that value. */
            id = hits;
            found = 1;
        }
        entry += ENTRY_SIZE;
    } while ((s32)entry < (s32)end);

    return found;
}

/* submenu_incrementMatchingEntryHits_804AD60(r0 = id, r5 = owner of the entry count) -> r0 = 1 if any entry matched */
Next submenu_incrementMatchingEntryHits_804AD60(void) {
    R0 = count_matching_entries(R0, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── stepTwoPhaseCountdown ── */
/* Timer offsets in the object pointed to by r5. */
#define PHASE_TIMER_A 0x2A
#define PHASE_TIMER_B 0x2E

/* Counts down the two-phase timers of an object. Timer A runs first. Once it
 * reaches zero, timer B counts down. Each timer stops at zero, and only one
 * timer is decremented per call. */
void step_two_phase_countdown(SubMenu *obj) {
    u16 timer_a = obj->ListRow;
    if (timer_a != 0) {
        obj->ListRow = timer_a - 1;
        return;
    }

    u16 timer_b = obj->ListTop;
    if (timer_b != 0)
        obj->ListTop = timer_b - 1;
}

/* stepTwoPhaseCountdown: r5 = object pointer. r0-r2 are preserved, so the
 * adapter leaves them alone. */
Next stepTwoPhaseCountdown(void) {
    step_two_phase_countdown(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_clampListScrollWindow_804ADB0 ── */
/* List fields of the menu state in r5 (names inferred from their use here). */
#define LIST_ENTRY_COUNT 0x28 /* u16: number of entries in the list */
#define LIST_CURSOR_ROW  0x2A /* u16: cursor row within the visible window */
#define LIST_SCROLL_POS  0x2E /* u16: index of the top visible entry */

#define LIST_VISIBLE_ROWS 7

/* If the visible window runs past the end of the list, scroll it back so that
 * it ends on the last entry, and move the cursor down by the same amount so it
 * stays on the same entry. Lists shorter than the window are left alone. */
void clamp_list_scroll(SubMenu *list) {
    u32 count = list->PieceXOrCount;
    if (count < LIST_VISIBLE_ROWS)
        return;

    u32 window_end = list->ListTop + LIST_VISIBLE_ROWS;
    if (window_end <= count)
        return;

    u32 overshoot = window_end - count;
    list->ListTop = list->ListTop - overshoot;
    list->ListRow = list->ListRow + overshoot;
}

/* submenu_clampListScrollWindow_804ADB0(r5 = list state) */
Next submenu_clampListScrollWindow_804ADB0(void) {
    clamp_list_scroll(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_resetS2001c04Slots_804ADD0 ── */
/* Reset bytes 0 and 2 of the toolkit's S2001c04 struct to 0xFF
 * (presumably the "empty / none" value). */
void reset_s2001c04_slots(Toolkit *toolkit) {
    S2001c04 *state = toolkit->S2001c04_Ptr;

    ST8(state + 0, 0xFF);
    ST8((uintptr_t)state + 2, 0xFF);
}

/* submenu_resetS2001c04Slots_804ADD0(r10 = toolkit) */
Next submenu_resetS2001c04Slots_804ADD0(void) {
    reset_s2001c04_slots(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── submenu_copyListWithTerminator_804ADE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R2, R3 };
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_804ADE0(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

#define LIST_ENTRY_SIZE 0x20

/* Copy a list of `count` 32-byte entries from src to dest, then clear the entry
 * that follows the last one so the destination list is zero-terminated.
 * With a count of 0 only the terminator is written at dest. */
static void copy_list_with_terminator(u32 src, u32 dest, u32 count) {
    u32 end = dest;

    if (count != 0) {
        call_CopyByEightWords(src, dest, count * LIST_ENTRY_SIZE);
        end += count * LIST_ENTRY_SIZE;
    }

    call_ZeroFillByEightWords_sub_804ADE0(end, LIST_ENTRY_SIZE);
}

/* submenu_copyListWithTerminator_804ADE0(r0 = source list, r1 = destination, r2 = entry count)
 * r2 is left as ZeroFillByEightWords leaves it; r5 is untouched. */
Next submenu_copyListWithTerminator_804ADE0(void) {
    copy_list_with_terminator(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── sub_804AE04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_pressed_buttons(void);
typedef struct { bool z; bool n; } call_IsButtonPressed_result;
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline call_IsButtonPressed_result call_IsButtonPressed_sub_804AE04(u32 r0) {
    u32 result = read_pressed_buttons();
    return (call_IsButtonPressed_result){ (r0 & result) == 0, (s32)(r0 & result) < 0 };
}

typedef struct { u32 r5, r10; } call_PlaySoundEffect_result_sub_804AE04;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_804AE04 call_PlaySoundEffect_sub_804AE04(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_804AE04){ R5, R10 };
}

typedef struct { u32 r8, r9, r10, r11, r12; bool z, n; } call_battle_fieldLockDispatch_8120018_result_sub_804AE04;
/* register form: generated wrapper: battle_fieldLockDispatch_8120018 has no typed C interface yet */
static inline call_battle_fieldLockDispatch_8120018_result_sub_804AE04 call_battle_fieldLockDispatch_8120018_sub_804AE04(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    return (call_battle_fieldLockDispatch_8120018_result_sub_804AE04){ R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* IWRAM byte table (byte_30069A0), indexed by the value at object + 0x34 */
#define SELECTION_VALUE_TABLE IWRAM_ROM(A_byte_30069A0)

/* Offsets in the S2001c04 state block */
enum {
    STATE_SELECTION = 2,
    STATE_VALUE     = 3
};

/* A value with the same N/Z flags as the ones a callee returned. */
static u32 flags_value_sub_804AE04(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1;
}

/* On an A press: play the select sound, record the object's current selection,
 * toggle bit 2 of the state's value byte (reloading it from the table first if
 * the selection changed), then run the field lock dispatch.
 * Returns a value carrying the N/Z flags left by the last callee. */
static u32 confirm_selection_on_a_press(u32 r2, u32 object, u32 r8) {
    call_IsButtonPressed_result button = call_IsButtonPressed_sub_804AE04(JOYPAD_A);
    if (button.z)
        return flags_value_sub_804AE04(button.z, button.n);

    u32 obj = call_PlaySoundEffect_sub_804AE04(SOUND_MENU_SELECT, r2).r5;

    u32 state = LD32(A_eToolkit + oToolkit_S2001c04_Ptr);
    u32 selection = LD16(obj + 0x34);
    u32 previous = LD8(state + STATE_SELECTION);
    ST8(state + STATE_SELECTION, selection);

    u32 value;
    if (selection != previous)
        value = LD8(SELECTION_VALUE_TABLE + selection);
    else
        value = LD8(state + STATE_VALUE);
    value ^= 4;
    ST8(state + STATE_VALUE, value);

    call_battle_fieldLockDispatch_8120018_result_sub_804AE04 dispatch =
        call_battle_fieldLockDispatch_8120018_sub_804AE04(A_unk_202A3E0, LD16(obj + 0x28),
                                              selection, value, r8);
    return flags_value_sub_804AE04(dispatch.z, dispatch.n);
}

/* sub_804AE04(r2, r5 = object, r8) -> nz; r4-r7 are preserved */
Next sub_804AE04(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 flags = confirm_selection_on_a_press(R2, R5, R8);
    SET_FLAGS_NZ(flags);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ow_copyTiles8x17ToBg ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline void call_CopyBackgroundTiles_ow_copyTiles8x17ToBg(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
}

/* ow_copyTiles8x17ToBg: copies the 8x17-tile overworld block from the tile buffer at
 * A_unk_203486C into background 32x32 tile block 0, starting at (j=0x15, i=2).
 * The copy routine overwrites r4 and r5 with its size arguments, so the original's
 * push/pop is reproduced by passing r4 and r5 in and returning them unchanged.
 * r6 and r7 are untouched by the call and need no handling. */
#define OW_BLOCK_J_POS        0x15
#define OW_BLOCK_I_POS        2
#define OW_BLOCK_TILE_BLOCK   0
#define OW_BLOCK_J_SIZE       8
#define OW_BLOCK_I_SIZE       0x11

typedef struct {
    u32 r4;
    u32 r5;
} OwBlockKeptRegs;

static OwBlockKeptRegs copy_overworld_tiles_8x17_to_bg(u32 r4_in, u32 r5_in) {
    call_CopyBackgroundTiles_ow_copyTiles8x17ToBg(OW_BLOCK_J_POS, OW_BLOCK_I_POS, OW_BLOCK_TILE_BLOCK,
                             A_unk_203486C, OW_BLOCK_J_SIZE, OW_BLOCK_I_SIZE);
    OwBlockKeptRegs kept = { r4_in, r5_in };
    return kept;
}

/* ow_copyTiles8x17ToBg: no results; r4 and r5 are restored to their entry values. */
Next ow_copyTiles8x17ToBg(void) {
    OwBlockKeptRegs kept = copy_overworld_tiles_8x17_to_bg(R4, R5);
    R4 = kept.r4;
    R5 = kept.r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_queueAnimFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueAnimFrame;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueAnimFrame call_battleObject_queueOamFromTableRow_811FAF4_battleObject_queueAnimFrame(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueAnimFrame){ R0, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueAnimFrame(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame){ result.index, result.byte };
}

/* Registers r4..r7 that the original restores from its push/pop. */
typedef struct {
    u32 r4, r5, r6, r7;
} SavedRegs_battleObject_queueAnimFrame;

/* Queues the OAM entry for the object's current animation frame. The byte at
 * +0x15 holds the frame counter in its high nibble and a 4-bit field in its
 * low nibble. When the counter is 1, the animation table is advanced and its
 * result becomes the new counter. Otherwise the counter is decremented.
 * The original restores r4-r7 with its pop, so they are returned as passed in. */
static SavedRegs_battleObject_queueAnimFrame queue_anim_frame(Rec_queue_anim_frame_battle_object *battle_object, u32 saved_r4, u32 saved_r6, u32 saved_r7) {
    u8 state = battle_object->unk_15;
    u32 frame_counter = state >> 4;

    u32 attr0 = 0xA40000 | ((u32)battle_object->unk_34 * 0x10 + 0x20);
    call_battleObject_queueOamFromTableRow_811FAF4_result_battleObject_queueAnimFrame queued =
        call_battleObject_queueOamFromTableRow_811FAF4_battleObject_queueAnimFrame(attr0, 2, state & 0x0F,
                                                       A_byte_804A29C, 0x40000000);

    /* The callee may return a different r5, so the state byte is addressed
     * through the returned object pointer, as the original does. */
    u32 queued_object = queued.r5;
    u32 next_counter;

    if (frame_counter == 1) {
        /* Last frame of the sequence: advance the animation table. */
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_battleObject_queueAnimFrame advance =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8_battleObject_queueAnimFrame(queued.r0, dword_804A2AC);
        ST8(queued_object + 0x15, (u8)advance.index);
        next_counter = advance.byte;
    } else {
        next_counter = frame_counter - 1;
    }

    /* Keep the bits selected by 0x15 (the original masks with its offset
     * register, not 0x0F) and replace the high nibble with the new counter. */
    u8 current = LD8(queued_object + 0x15);
    ST8(queued_object + 0x15, (u8)((current & 0x15) | (next_counter << 4)));

    SavedRegs_battleObject_queueAnimFrame out;
    out.r4 = saved_r4;
    out.r5 = (u32)(uintptr_t)battle_object;
    out.r6 = saved_r6;
    out.r7 = saved_r7;
    return out;
}

/* battleObject_queueAnimFrame(r5 = battle object) -> r4-r7 unchanged. */
Next battleObject_queueAnimFrame(void) {
    SavedRegs_battleObject_queueAnimFrame regs = queue_anim_frame(G(Rec_queue_anim_frame_battle_object, R5), R4, R6, R7);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── ow_handleJackInDenied ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5; } call_chipTrader_runTextScript_804AF10_result;
/* register form: generated wrapper: chipTrader_runTextScript_804AF10 has no typed C interface yet */
static inline call_chipTrader_runTextScript_804AF10_result call_chipTrader_runTextScript_804AF10_ow_handleJackInDenied(u32 r0) {
    R0 = r0;
    GUEST_CALL(chipTrader_runTextScript_804AF10);
    return (call_chipTrader_runTextScript_804AF10_result){ R2, R5 };
}

typedef struct { Rec_show_jack_in_denied_object *r5; } call_PlaySoundEffect_result_ow_handleJackInDenied;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_handleJackInDenied call_PlaySoundEffect_ow_handleJackInDenied(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_handleJackInDenied){ G(Rec_show_jack_in_denied_object, R5) };
}

/* Text id for a denied jack-in shown without the chatbox.
 * kind 5, 0 and 1 have their own ids; any other kind uses 5. */
static u32 denied_text_plain(u32 kind) {
    if (kind == 5) return 0xF;
    if (kind == 0) return 3;
    if (kind == 1) return 4;
    return 5;
}

/* Text id for a denied jack-in shown through the chatbox. */
static u32 denied_text_chatbox(u32 kind) {
    if (kind == 5) return 0x10;
    if (kind == 1) return 6;
    return 7;
}

/* Show the denial text, play the "can't jack in" sound, then update the
 * object at r5: byte +3 is copied to +0xD and byte +2 is set to 8. */
static void show_jack_in_denied(bool use_chatbox, u32 chatbox_value, u32 kind) {
    u32 text_id;

    if (use_chatbox) {
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = chatbox_value;
        text_id = denied_text_chatbox(kind);
    } else {
        text_id = denied_text_plain(kind);
    }

    call_chipTrader_runTextScript_804AF10_result text =
        call_chipTrader_runTextScript_804AF10_ow_handleJackInDenied(text_id);
    call_PlaySoundEffect_result_ow_handleJackInDenied sound =
        call_PlaySoundEffect_ow_handleJackInDenied(SOUND_CANT_JACK_IN, text.r2);

    Rec_show_jack_in_denied_object *object = sound.r5;
    object->unk_0D = object->unk_03;
    object->unk_02 = 8;
}

/* ow_handleJackInDenied(r0 = chatbox flag, r1 = chatbox value, r2 = kind) */
Next ow_handleJackInDenied(void) {
    show_jack_in_denied(R0 != 0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── chipTrader_runTextScript_804AF10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_run_and_queue_next(u32 archive, u32 scriptIdx, Toolkit *toolkit);
/* generated wrapper: chatbox_runScript_803FD78 calls its typed function chatbox_run_and_queue_next directly (C values, no guest registers) */
static inline void call_chatbox_runScript_803FD78(u32 archive, u32 scriptIdx) {
    chatbox_run_and_queue_next(archive, scriptIdx, G(Toolkit, A_eToolkit));
}

/* Open the chatbox on the given script of the Chip Trader's text archive.
 * The r2/r5 results that callers use are left in place by chatbox_runScript_803FD78. */
void run_chip_trader_script(u32 scriptIdx) {
    call_chatbox_runScript_803FD78(A_TextScriptChipTrader86C580C, scriptIdx);
}

/* chipTrader_runTextScript_804AF10(r0 = script index) -> r2, r5 (from chatbox_runScript_803FD78) */
Next chipTrader_runTextScript_804AF10(void) {
    run_chip_trader_script(R0);
    RETURN_TO_CALLER();
}

/* ── pet_menuSpinCursorStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void latch_coordinate_pair(u32 selector, SubMenu *object, u32 dest_offset);
/* generated wrapper: pet_latchCoordinatePair_804AB4C calls its typed function latch_coordinate_pair directly (C values, no guest registers) */
static inline void call_sub_804AB4C(u32 selector, u32 dest_offset, SubMenu *object) {
    latch_coordinate_pair(selector, object, dest_offset);
}

typedef struct { u32 r2; SubMenu *r5; u32 r6, r7, r10; } call_submenu_stageEntry_result;
/* register form: generated wrapper: submenu_stageEntry has no typed C interface yet */
static inline call_submenu_stageEntry_result call_submenu_stageEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_stageEntry);
    return (call_submenu_stageEntry_result){ R2, G(SubMenu, R5), R6, R7, R10 };
}

typedef struct { u32 r2, r3, r10; bool z, n, c, v; } call_PlaySoundEffect_result_pet_menuSpinCursorStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_menuSpinCursorStep call_PlaySoundEffect_pet_menuSpinCursorStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_menuSpinCursorStep){ R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* eS200AC80 + 0x30: the value the submenu counter is compared against */
#define oS200AC80_ExitCount 0x30

/* Fields of the menu state pointed to by r5 (offsets as in the original) */
#define MENU_PHASE        0x03   /* byte: its value / 4 + 1 goes to the stage slot */
#define MENU_COUNT        0x1E   /* halfword: counts down once per step */
#define MENU_CURSOR_pet_menuSpinCursorStep       0x20   /* halfword: cursor position, 0..6 */
#define MENU_SCROLL       0x24   /* halfword: scroll offset */
#define MENU_STAGE_SLOT   0x44   /* byte */
#define MENU_STAGE_COPY   0x45   /* byte */

#define CURSOR_VISIBLE_ROWS 7

/* Spin the PET menu cursor by one step, starting from list position `position` (1-based).
 * Positions past the seventh row pin the cursor to the bottom row and scroll the list.
 * Plays the exit-submenu sound unless the counter has reached its target.
 * Returns a value whose N/Z flags are the ones the original leaves behind. */
u32 spin_menu_cursor(s32 position, SubMenu *menu) {
    bool scrolled = position > CURSOR_VISIBLE_ROWS;

    if (scrolled) {
        menu->CursorB = position - CURSOR_VISIBLE_ROWS;
        menu->CursorA = CURSOR_VISIBLE_ROWS - 1;
    } else {
        menu->CursorA = position - 1;
        menu->CursorB = 0;
    }

    u32 stage = (menu->JumpOffset03 >> 2) + 1;
    menu->FolderSlotA = stage;
    call_sub_804AB4C(stage, MENU_STAGE_SLOT, menu);

    menu->FolderSlotAPrev = menu->FolderSlotA;
    call_submenu_stageEntry_result entry = call_submenu_stageEntry((u32)(uintptr_t)menu);
    menu = entry.r5;

    menu->EntryCount = (u32)menu->EntryCount - 1;
    if (scrolled)
        menu->CursorB = (u32)menu->CursorB - 1;

    u32 target = eS200AC80.unk_30 - 1;
    if (target == menu->EntryCount)
        return 0;   /* flags of an equal compare: Z set, N clear */

    call_PlaySoundEffect_result_pet_menuSpinCursorStep sound = call_PlaySoundEffect_pet_menuSpinCursorStep(SOUND_EXIT_SUBMENU, entry.r2);
    if (sound.z)
        return 0;
    return sound.n ? 0x80000000u : 1;
}

/* pet_menuSpinCursorStep(r0 = list position, r5 = menu state) -> nz; r4-r7 are preserved */
Next pet_menuSpinCursorStep(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    u32 flags = spin_menu_cursor((s32)R0, G(SubMenu, r5));
    SET_FLAGS_NZ(flags);
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── chipTrader_spawnLinkedSprites_804AF84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_804AF84;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_804AF84 call_battle_spawnEStructRecordsFromTable_80465A0_sub_804AF84(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_804AF84){ R4, R5, R7 };
}

StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { BattleObject *address; bool z; } call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){ G(BattleObject, result.address), result.flagByte == 0 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

#define LINKED_SPRITE_COUNT 3
#define LINKED_SPRITE_X     ((u32)-0x28)
#define LINKED_SPRITE_Y     0x58

/* Spawn the objects listed in byte_804A2B0, then place each of the three
 * structs at 0x2008450 that exists and link it (+0x14) to the first one.
 * If struct 0 does not exist, the link is whatever the spawner left in r7. */
static void spawn_and_link_sprites(void) {
    u32 link = call_battle_spawnEStructRecordsFromTable_80465A0_sub_804AF84(A_byte_804A2B0).r7;

    for (s32 index = 0; index < LINKED_SPRITE_COUNT; index++) {
        call_getStructFrom2008450_result found = call_getStructFrom2008450(index);
        if (found.z)
            continue;

        u32 object = (u32)(uintptr_t)found.address;
        if (index == 0)
            link = object;

        call_sprite_setCoordinates(LINKED_SPRITE_X, LINKED_SPRITE_Y, G(BattleObject, object));
        ST32(object + 0x14, link);
    }
}

/* chipTrader_spawnLinkedSprites_804AF84() : r4, r5 and r7 are changed by the callees but must come back
 * as they were on entry. */
Next chipTrader_spawnLinkedSprites_804AF84(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    spawn_and_link_sprites();
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_initChipTraderFolderNameBackground ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_folder_name_display_buffer(u32 folderIndex, u16 *bufferBase, u32 paletteBank, u32 rowWidth, u32 rowStride);
/* generated wrapper: chatbox_initFolderNameDisplayBuffer_81202FC calls its typed function init_folder_name_display_buffer directly (C values, no guest registers) */
static inline void call_chatbox_initFolderNameDisplayBuffer_81202FC(u32 folderIndex, u16 *bufferBase, u32 paletteBank, u32 rowWidth, u32 rowStride) {
    init_folder_name_display_buffer(folderIndex, bufferBase, paletteBank, rowWidth, rowStride);
}

typedef struct { u32 r3; } call_CopyBackgroundTiles_result_submenu_initChipTraderFolderNameBackground;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_submenu_initChipTraderFolderNameBackground call_CopyBackgroundTiles_submenu_initChipTraderFolderNameBackground(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_submenu_initChipTraderFolderNameBackground){ R3 };
}

#define FOLDER_NAME_PALETTE_ARG0 10
#define FOLDER_NAME_ARG2         11
#define FOLDER_NAME_ARG3         12
#define NAME_WIDTH_TILES         20
#define NAME_HEIGHT_TILES        2
#define NAME_TILE_X              1
#define NAME_TILE_Y              2
#define NAME_TILE_BLOCK          2

/* Chip Trader screen: render the folder name into its tile buffer and place it on the background. */
static void init_chip_trader_folder_name_background(void) {
    call_chatbox_initFolderNameDisplayBuffer_81202FC(FOLDER_NAME_PALETTE_ARG0, unk_2034814,
                                                     FOLDER_NAME_ARG2, FOLDER_NAME_ARG3,
                                                     NAME_WIDTH_TILES);

    call_CopyBackgroundTiles_submenu_initChipTraderFolderNameBackground(NAME_TILE_X, NAME_TILE_Y, NAME_TILE_BLOCK, A_unk_2034814,
                             NAME_WIDTH_TILES, NAME_HEIGHT_TILES);
}

/* submenu_initChipTraderFolderNameBackground(): r4, r5 and r7 come back as the caller had them */
Next submenu_initChipTraderFolderNameBackground(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    init_chip_trader_folder_name_background();
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipTrader_setupSubmenuSprites_804AFE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetHalfwordsResult set_halfwords_on_three(u32 value_a, u32 value_b, u32 first);
/* generated wrapper: sprite_setStructHalfwordPairOnThree_8117084 calls its typed function set_halfwords_on_three directly (C values, no guest registers) */
static inline void call_sprite_setStructHalfwordPairOnThree_8117084(u32 value_a, u32 value_b, u32 first) {
    set_halfwords_on_three(value_a, value_b, first);
}

typedef struct { u32 r4, r5, r7; } call_sprite_positionSubmenuEntries_8116FDC_result;
/* register form: generated wrapper: sprite_positionSubmenuEntries_8116FDC has no typed C interface yet */
static inline call_sprite_positionSubmenuEntries_8116FDC_result call_sprite_positionSubmenuEntries_8116FDC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_positionSubmenuEntries_8116FDC);
    return (call_sprite_positionSubmenuEntries_8116FDC_result){ R4, R5, R7 };
}

/* Halfword of the calling object (r5) handed to the first sprite call. */
#define OBJECT_SPRITE_VALUE_OFFSET 0x1E

/* Set up the object's sprite halfword pair, then position the submenu entries. */
static void setup_submenu_sprites(SubMenu *object) {
    u32 value = object->EntryCount;
    u32 shared_value = dword_200ACB0; /* eS200AC80 + 0x30 */

    call_sprite_setStructHalfwordPairOnThree_8117084(value, shared_value, 3);
    call_sprite_positionSubmenuEntries_8116FDC(0xCC, 0x1B, 3);
}

/* chipTrader_setupSubmenuSprites_804AFE4(r5 = object) */
Next chipTrader_setupSubmenuSprites_804AFE4(void) {
    setup_submenu_sprites(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── chipTraderRollReward ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipTraderRewardLists select_chip_trader_reward_lists(Toolkit *toolkit);
typedef struct { u32 first; u32 second; } call_selectChipTraderRewardList_804BFF0_result;
/* generated wrapper: selectChipTraderRewardList_804BFF0 calls its typed function select_chip_trader_reward_lists directly (C values, no guest registers) */
static inline call_selectChipTraderRewardList_804BFF0_result call_selectChipTraderRewardList_804BFF0(void) {
    ChipTraderRewardLists result = select_chip_trader_reward_lists(&eToolkit);
    return (call_selectChipTraderRewardList_804BFF0_result){ result.first, result.second };
}

typedef struct { u32 r0, r3, r5; } call_chipTraderWeightedRandomMaybe_804BD7C_result_chipTraderRollReward;
/* register form: generated wrapper: chipTraderWeightedRandomMaybe_804BD7C has no typed C interface yet */
static inline call_chipTraderWeightedRandomMaybe_804BD7C_result_chipTraderRollReward call_chipTraderWeightedRandomMaybe_804BD7C_chipTraderRollReward(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chipTraderWeightedRandomMaybe_804BD7C);
    return (call_chipTraderWeightedRandomMaybe_804BD7C_result_chipTraderRollReward){ R0, R3, R5 };
}

CollectChipsResult collect_flagged_chips(u32 chipList, u32 rarityCounts, Rec_collect_flagged_chips_work *work);
typedef struct { u32 found; u32 listLength; } call_sub_804BDB4_result;
/* generated wrapper: chipTrader_gatherFlaggedChips_804BDB4 calls its typed function collect_flagged_chips directly (C values, no guest registers) */
static inline call_sub_804BDB4_result call_sub_804BDB4(u32 chipList, u32 rarityCounts, Rec_collect_flagged_chips_work *work) {
    CollectChipsResult result = collect_flagged_chips(chipList, rarityCounts, work);
    return (call_sub_804BDB4_result){ result.found, result.listLength };
}

typedef struct { u32 r0, r5, r8, r9; } call_chipTraderGatherUnownedChips_result;
/* register form: generated wrapper: chipTraderGatherUnownedChips has no typed C interface yet */
static inline call_chipTraderGatherUnownedChips_result call_chipTraderGatherUnownedChips(u32 r0, u32 r1, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(chipTraderGatherUnownedChips);
    return (call_chipTraderGatherUnownedChips_result){ R0, R5, R8, R9 };
}

typedef struct { u32 r0, r1, r5, r8; } call_sub_804BE88_result;
/* register form: generated wrapper: chipTrader_pickRandomGroupEntry_804BE88 has no typed C interface yet */
static inline call_sub_804BE88_result call_sub_804BE88(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(chipTrader_pickRandomGroupEntry_804BE88);
    return (call_sub_804BE88_result){ R0, R1, R5, R8 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_chipTraderRollReward_result *call_getChip8021DA8_chipTraderRollReward(u32 which_chip) {
    return G(Rec_getChip8021DA8_chipTraderRollReward_result, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 chip_trader_redraw_chance(u32 chipCountArg, s32 traderArg);
/* generated wrapper: chipTraderRedrawChance_804BEEC calls its typed function chip_trader_redraw_chance directly (C values, no guest registers) */
static inline bool call_chipTraderRedrawChance_804BEEC(u32 chipCountArg, u32 r2) {
    u32 result = chip_trader_redraw_chance(chipCountArg, (s32)r2);
    return result == 0;
}

u32 pick_trader_chip_code(u32 chipId, u32 table, u8 *work);
typedef struct { u32 chipId; u32 result; } call_chipTraderPickCode_result;
/* generated wrapper: chipTraderPickCode calls its typed function pick_trader_chip_code directly (C values, no guest registers) */
static inline call_chipTraderPickCode_result call_chipTraderPickCode(u32 chipId, u32 table, u8 *work) {
    u32 result = pick_trader_chip_code(chipId, table, work);
    return (call_chipTraderPickCode_result){ chipId, result };
}

typedef struct { u32 r0, r1, r8; } call_chipTraderGetRewardFromRedraw_804BF94_result;
/* register form: generated wrapper: chipTraderGetRewardFromRedraw_804BF94 has no typed C interface yet */
static inline call_chipTraderGetRewardFromRedraw_804BF94_result call_chipTraderGetRewardFromRedraw_804BF94(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(chipTraderGetRewardFromRedraw_804BF94);
    return (call_chipTraderGetRewardFromRedraw_804BF94_result){ R0, R1, R8 };
}

/* Chip trader work area (eS200AC80) */
#define CHIP_TRADER_STATE   A_eS200AC80
#define CHIP_TRADER_BUFFER  (A_eS200AC80 + 0x34) /* scratch list of candidate chips */
#define CHIP_DATA_RARITY    5                    /* rarity byte in ChipData */

typedef struct {
    u32 r0, r1; /* the reward, as left by the final reward routine */
} ChipTraderReward;

/* Pick the chip the chip trader hands out. */
static ChipTraderReward roll_chip_trader_reward(void) {
    ChipTraderReward reward;

    /* Reward chip list and rarity weighting for this trader */
    call_selectChipTraderRewardList_804BFF0_result lists = call_selectChipTraderRewardList_804BFF0();
    dword_200ACCC = lists.first;
    dword_200ACD0 = lists.second;

    /* Roll between drawing from the whole list and favouring unowned chips */
    call_chipTraderWeightedRandomMaybe_804BD7C_result_chipTraderRollReward mode =
        call_chipTraderWeightedRandomMaybe_804BD7C_chipTraderRollReward(A_dword_804B008, 2);
    bool gather_unowned = mode.r0 != 0;
    u32 scratch_r3 = mode.r3; /* left by the last draw; the gather routine takes it in */

    /* Alternate between the two methods until one yields candidates */
    for (;;) {
        if (!gather_unowned) {
            call_sub_804BDB4_result draw =
                call_sub_804BDB4(dword_200ACCC, CHIP_TRADER_BUFFER, G(Rec_collect_flagged_chips_work, CHIP_TRADER_STATE));
            if (draw.found != 0)
                break;
            scratch_r3 = draw.listLength;
        }
        if (call_chipTraderGatherUnownedChips(dword_200ACCC, CHIP_TRADER_BUFFER,
                                              scratch_r3, CHIP_TRADER_STATE).r0 != 0)
            break;
        gather_unowned = false;
    }

    /* Roll a rarity tier, then choose a chip for it from the candidates */
    u32 tier = call_chipTraderWeightedRandomMaybe_804BD7C_chipTraderRollReward(dword_200ACD0, 5).r0;
    call_sub_804BE88_result chosen =
        call_sub_804BE88(off_804B018[tier], CHIP_TRADER_BUFFER, CHIP_TRADER_STATE);

    u32 rarity = call_getChip8021DA8_chipTraderRollReward(chosen.r0)->unk_05;

    if (!call_chipTraderRedrawChance_804BEEC(chosen.r0, rarity)) {
        /* Keep the chosen chip and give it a code */
        call_chipTraderPickCode_result coded =
            call_chipTraderPickCode(chosen.r0, dword_200ACCC, G(u8, CHIP_TRADER_STATE));
        reward.r0 = coded.chipId;
        reward.r1 = coded.result;
    } else {
        /* Redraw the reward instead */
        call_chipTraderGetRewardFromRedraw_804BF94_result redrawn =
            call_chipTraderGetRewardFromRedraw_804BF94(dword_200ACCC, CHIP_TRADER_STATE);
        reward.r0 = redrawn.r0;
        reward.r1 = redrawn.r1;
    }
    return reward;
}

/* chipTraderRollReward() -> r0, r1 = reward */
/* register form: r4-r7 are used by the callees and must be handed back as on entry */
Next chipTraderRollReward(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChipTraderReward reward = roll_chip_trader_reward();
    R0 = reward.r0;
    R1 = reward.r1;
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipTraderWeightedRandomMaybe_804BD7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, scratch; } call_GetRNG_result_chipTraderWeightedRandomMaybe_804BD7C;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_chipTraderWeightedRandomMaybe_804BD7C call_GetRNG_chipTraderWeightedRandomMaybe_804BD7C(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_chipTraderWeightedRandomMaybe_804BD7C){ R0, R2 };
}

enum {
    TRADER_RANDOM_MASK = 0x3FF  /* only the low 10 bits of the random value are used */
};

typedef struct {
    u32 index;   /* chosen entry of the weight table */
    u32 weight;  /* that entry's weight */
} WeightedPick;

/* BIOS Div (svc 6): returns the remainder of numerator / denominator. */
static u32 bios_mod_chipTraderWeightedRandomMaybe_804BD7C(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R1;
}

/* Chip Trader: pick a random index from a table of `count` byte weights,
 * each entry being chosen in proportion to its weight. */
static WeightedPick pick_weighted_random(const u8 *weights, u32 count) {
    u32 random = call_GetRNG_chipTraderWeightedRandomMaybe_804BD7C().value & TRADER_RANDOM_MASK;

    /* Add up all the weights, from the last entry down to the first. */
    u32 total = 0;
    s32 i = count - 1;
    do {
        total += weights[i];
    } while (--i >= 0);

    s32 roll = bios_mod_chipTraderWeightedRandomMaybe_804BD7C(random, total);

    /* Take the first entry at which the running sum reaches the roll. */
    WeightedPick pick;
    s32 running = 0;
    pick.index = 0;
    for (;;) {
        pick.weight = weights[pick.index];
        running += pick.weight;
        if (running >= roll)
            break;
        pick.index++;
    }
    return pick;
}

/* chipTraderWeightedRandomMaybe_804BD7C(r0 = weight table, r1 = entry count)
 * -> r0 = chosen index, r3 = its weight */
Next chipTraderWeightedRandomMaybe_804BD7C(void) {
    WeightedPick pick = pick_weighted_random(G(u8, R0), R1);
    R0 = pick.index;
    R3 = pick.weight;
    RETURN_TO_CALLER();
}

/* ── chipTrader_gatherFlaggedChips_804BDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_804BDB4(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_804BDB4(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_sub_804BDB4_result *call_getChip8021DA8_sub_804BDB4(u32 which_chip) {
    return G(Rec_getChip8021DA8_sub_804BDB4_result, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

#define CHIP_FLAG_BASE      0x1E20  /* event flag for chip N is CHIP_FLAG_BASE + N */
#define CHIP_RECORD_SIZE    6       /* source list record; begins with the u16 chip ID */
#define FOUND_ENTRY_SIZE    4       /* { u16 chip; u8 sourceIndex; u8 rarity; } */
#define FOUND_BUFFER_BYTES  0x1000
#define CHIP_DATA_RARITY_sub_804BDB4    5
#define MENU_FOUND_COUNT    0x48    /* offset in the r5 work struct */


/* Walk a 0-terminated chip list and gather the chips whose event flag is set
 * into dword_2035800, tallying how many there are of each rarity. */
CollectChipsResult collect_flagged_chips(u32 chipList, u32 rarityCounts, Rec_collect_flagged_chips_work *work) {
    CollectChipsResult result;
    u32 record = chipList;
    Rec_dword_2035800 *entry = dword_2035800;
    u32 index = 0;
    u32 chip;

    /* eight one-byte rarity counters */
    ST32(rarityCounts, 0);
    ST32(rarityCounts + 4, 0);
    call_ZeroFillByWord_sub_804BDB4(A_dword_2035800, FOUND_BUFFER_BYTES);

    while ((chip = LD16(record)) != 0) {
        if (!call_TestEventFlag_sub_804BDB4(chip + CHIP_FLAG_BASE)) {
            u32 rarity;

            entry->unk_00_u16 = chip;
            entry->unk_02 = index;

            rarity = call_getChip8021DA8_sub_804BDB4(chip)->unk_05;
            ST8(rarityCounts + rarity, LD8(rarityCounts + rarity) + 1);
            entry->unk_03 = rarity;

            entry += 1;
        }
        index++;
        record += CHIP_RECORD_SIZE;
    }

    result.found = ((uintptr_t)entry - A_dword_2035800) / FOUND_ENTRY_SIZE;
    result.listLength = index;
    work->unk_48 = result.found;
    return result;
}

/* chipTrader_gatherFlaggedChips_804BDB4(r0 = chip list, r1 = rarity counters, r5 = work struct)
 * -> r0 = chips found, r3 = list length */
Next chipTrader_gatherFlaggedChips_804BDB4(void) {
    CollectChipsResult result = collect_flagged_chips(R0, R1, G(Rec_collect_flagged_chips_work, R5));
    R0 = result.found;
    R3 = result.listLength;
    RETURN_TO_CALLER();
}

/* ── chipTraderGatherUnownedChips ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByWord_result_chipTraderGatherUnownedChips;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_chipTraderGatherUnownedChips call_ZeroFillByWord_chipTraderGatherUnownedChips(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_chipTraderGatherUnownedChips){ R2, R3 };
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_chipTraderGatherUnownedChips(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_gather_unowned_chips_chip_data *call_getChip8021DA8_chipTraderGatherUnownedChips(u32 which_chip) {
    return G(Rec_gather_unowned_chips_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

#define UNOWNED_CHIP_LIST_SIZE  0x1000
#define TRADER_ENTRY_SIZE       6       /* stride of the source chip list */
#define UNOWNED_ENTRY_SIZE      4       /* u16 chip, u8 source index, u8 group */
#define CHIP_OWNED_FLAGS        0x1E20  /* event flag of chip 0 */
#define CHIP_DATA_GROUP         5       /* ChipData byte used to group the chips */
#define TRADER_UNOWNED_COUNT    0x48

/* Chip Trader: from a zero-terminated list of chips, collect those whose event flag is
 * not set into dword_2035800, and count them per group.
 * Each collected entry records the chip, its position in the source list and its group.
 * Stores the number collected in the trader's state and returns it. */
static u32 gather_unowned_chips(u32 chip_list, u32 group_counts, Rec_gather_unowned_chips_trader *trader) {
    ST32(group_counts, 0);
    ST32(group_counts + 4, 0);

    /* the position counter starts from r3 as the fill leaves it */
    u32 index = call_ZeroFillByWord_chipTraderGatherUnownedChips(A_dword_2035800, UNOWNED_CHIP_LIST_SIZE).r3;

    u32 source = chip_list;
    Rec_dword_2035800 *dest = dword_2035800;
    u32 chip;
    while ((chip = LD16(source)) != 0) {
        if (call_TestEventFlag_chipTraderGatherUnownedChips(chip + CHIP_OWNED_FLAGS)) {   /* flag clear: not owned */
            dest->unk_00_u16 = chip;
            dest->unk_02 = index;

            Rec_gather_unowned_chips_chip_data *chip_data = call_getChip8021DA8_chipTraderGatherUnownedChips(chip);
            u32 group = chip_data->unk_05;
            ST8(group_counts + group, LD8(group_counts + group) + 1);

            dest->unk_03 = group;
            dest += 1;
        }
        index++;
        source += TRADER_ENTRY_SIZE;
    }

    u32 count = ((uintptr_t)dest - A_dword_2035800) / UNOWNED_ENTRY_SIZE;
    trader->unk_48 = count;
    return count;
}

/* chipTraderGatherUnownedChips(r0 = chip list, r1 = per-group counts (8 bytes),
 *                              r3 = first list position, r5 = trader state) -> r0 = count */
Next chipTraderGatherUnownedChips(void) {
    R0 = gather_unowned_chips(R0, R1, G(Rec_gather_unowned_chips_trader, R5));
    RETURN_TO_CALLER();
}

/* ── chipTrader_pickRandomGroupEntry_804BE88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_sub_804BE88(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r0, r2, r3; } call_GetRNG_result_sub_804BE88;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_sub_804BE88 call_GetRNG_sub_804BE88(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_sub_804BE88){ R0, R2, R3 };
}

enum {
    ENTRY_SIZE_sub_804BE88 = 4,             /* u16 value, u8 param, u8 group */
    ENTRY_PARAM = 2,
    ENTRY_GROUP = 3,
    PICK_BUFFER_SIZE = 0x1000,
    OBJ_ENTRY_COUNT = 0x48      /* r5 struct: number of entries in the list */
};

typedef struct {
    u32 value;
    u32 param;
} PickedEntry;

/* BIOS Div (svc 6): returns the remainder, which the BIOS leaves in r1. */
static u32 bios_div_remainder(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R1;
}

/* Return the first group id in the priority list whose enable byte is nonzero. */
static u32 first_enabled_group(u8 *group_list, u8 *group_enabled) {
    u32 i = 0;

    for (;;) {
        u32 group = group_list[i];
        if (group_enabled[group] != 0)
            return group;
        i++;
    }
}

/* Choose a random entry belonging to the first enabled group.
 * The object's entry count is replaced with the number of entries in that group. */
static PickedEntry pick_random_group_entry(u8 *group_list, u8 *group_enabled, Rec_pick_random_group_entry_obj *obj) {
    u32 group = first_enabled_group(group_list, group_enabled);

    call_ZeroFillByWord_sub_804BE88(A_dword_2034800, PICK_BUFFER_SIZE);

    /* Copy the group's entries into the pick buffer. */
    s32 remaining = obj->unk_48;
    u32 matches = 0;
    Rec_dword_2035800 *src = dword_2035800;
    Rec_dword_2034800 *dst = dword_2034800;
    bool more;

    do {
        if (src->unk_03 == group) {
            dst->unk_00 = src->unk_00;
            dst += 1;
            matches++;
        }
        src += 1;
        more = remaining > 1;
        remaining--;
    } while (more);

    obj->unk_48 = matches;

    /* Random index: a 10-bit random number modulo the number of matches. */
    u32 roll = call_GetRNG_sub_804BE88().r0 & 0x3FF;
    u32 index = bios_div_remainder(roll, obj->unk_48);
    Rec_dword_2034800 *entry = G(Rec_dword_2034800, A_dword_2034800 + index * ENTRY_SIZE_sub_804BE88);

    PickedEntry picked;
    picked.value = entry->unk_00_u16;
    picked.param = entry->unk_02;
    return picked;
}

/* chipTrader_pickRandomGroupEntry_804BE88(r0 = group priority list, r1 = group enable bytes, r5 = object)
 * -> r0 = entry value, r1 = entry param */
Next chipTrader_pickRandomGroupEntry_804BE88(void) {
    PickedEntry picked = pick_random_group_entry(G(u8, R0), G(u8, R1), G(Rec_pick_random_group_entry_obj, R5));
    R0 = picked.value;
    R1 = picked.param;
    RETURN_TO_CALLER();
}

/* ── chipTraderRedrawChance_804BEEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipSum compute_chip_count(u32 chip_id, Toolkit *toolkit);
/* generated wrapper: GetTotalChipCount calls its typed function compute_chip_count directly (C values, no guest registers) */
static inline u32 call_GetTotalChipCount(u32 chip_id) {
    return compute_chip_count(chip_id, &eToolkit).count;
}

typedef struct { u32 slot, scratch; } call_chipTraderWeightedRandomMaybe_804BD7C_result_chipTraderRedrawChance_804BEEC;
/* register form: generated wrapper: chipTraderWeightedRandomMaybe_804BD7C has no typed C interface yet */
static inline call_chipTraderWeightedRandomMaybe_804BD7C_result_chipTraderRedrawChance_804BEEC call_chipTraderWeightedRandomMaybe_804BD7C_chipTraderRedrawChance_804BEEC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chipTraderWeightedRandomMaybe_804BD7C);
    return (call_chipTraderWeightedRandomMaybe_804BD7C_result_chipTraderRedrawChance_804BEEC){ R0, R3 };
}

#define REDRAW_MIN_TRADER_ARG 3  /* below this, no roll is made */
#define REDRAW_MAX_CHIP_TIER  4  /* highest entry used in the odds table */
#define REDRAW_OUTCOME_COUNT  2  /* number of weights in each odds table */

/* Decide the chip trader's redraw chance. Returns 1 without rolling if traderArg
 * is below 3. Otherwise it rolls on the odds table picked by the total chip
 * count (capped at 4) and returns 1 for a nonzero roll, 0 for a zero roll. */
u32 chip_trader_redraw_chance(u32 chipCountArg, s32 traderArg) {
    if (traderArg < REDRAW_MIN_TRADER_ARG)
        return 1;

    s32 tier = call_GetTotalChipCount(chipCountArg);
    if (tier >= REDRAW_MAX_CHIP_TIER)
        tier = REDRAW_MAX_CHIP_TIER;

    /* Table of odds table pointers, one word per tier; */
    u32 oddsTable = off_804B048[tier];
    if (call_chipTraderWeightedRandomMaybe_804BD7C_chipTraderRedrawChance_804BEEC(oddsTable, REDRAW_OUTCOME_COUNT).slot != 0)
        return 1;
    return 0;
}

/* chipTraderRedrawChance_804BEEC(r0 = chip count argument, r2 = trader argument) -> Z flag */
Next chipTraderRedrawChance_804BEEC(void) {
    u32 callerR5 = R5;  /* GetTotalChipCount overwrites r5; the caller expects it back */
    R0 = chip_trader_redraw_chance(R0, (s32)R2);
    R5 = callerR5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipTraderPickCode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_GetChipCountOfCode_result;
/* register form: generated wrapper: GetChipCountOfCode has no typed C interface yet */
static inline call_GetChipCountOfCode_result call_GetChipCountOfCode(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetChipCountOfCode);
    return (call_GetChipCountOfCode_result){ R0, R5 };
}

typedef struct { u32 r0, r3, r5; } call_chipTraderWeightedRandomMaybe_804BD7C_result;
/* register form: generated wrapper: chipTraderWeightedRandomMaybe_804BD7C has no typed C interface yet */
static inline call_chipTraderWeightedRandomMaybe_804BD7C_result call_chipTraderWeightedRandomMaybe_804BD7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chipTraderWeightedRandomMaybe_804BD7C);
    return (call_chipTraderWeightedRandomMaybe_804BD7C_result){ R0, R3, R5 };
}

enum {
    TRADER_ENTRY_SIZE_chipTraderPickCode = 6,       /* u16 chip id, then up to 4 code bytes */
    TRADER_ENTRY_FIRST_CODE = 2,
    TRADER_ENTRY_LAST_CODE = 5,
    TRADER_CODE_LIST_END = 0xFF,

    /* offsets of the two candidate lists in the work buffer */
    TRADER_OWNED_CODES = 0x38,
    TRADER_NEW_CODES = 0x40
};

/* Choose the code of a chip handed out by the chip trader.
 * The chip's possible codes are split into those the player already has and
 * those they don't; a new code is preferred 75% of the time, an owned one 25%.
 * If the preferred list is empty, the other one is used. */
u32 pick_trader_chip_code(u32 chipId, u32 table, u8 *work) {
    u32 entry = table;
    u32 ownedCount = 0;
    u32 newCount = 0;

    while (LD16(entry) != chipId)
        entry += TRADER_ENTRY_SIZE_chipTraderPickCode;

    for (u32 i = TRADER_ENTRY_FIRST_CODE; i <= TRADER_ENTRY_LAST_CODE; i++) {
        u32 code = LD8(entry + i);
        if (code == TRADER_CODE_LIST_END)
            break;

        if (call_GetChipCountOfCode(chipId, code).r0 != 0) {
            work[ownedCount + 56] = code;
            ownedCount++;
        } else {
            work[newCount + 64] = code;
            newCount++;
        }
    }

    /* nonzero roll = prefer an owned code */
    bool preferOwned = call_chipTraderWeightedRandomMaybe_804BD7C(A_byte_804B068, 2).r0 != 0;
    bool useOwned = preferOwned ? (ownedCount != 0) : (newCount == 0);

    u32 list = useOwned ? TRADER_OWNED_CODES : TRADER_NEW_CODES;
    u32 count = useOwned ? ownedCount : newCount;
    u32 index = call_chipTraderWeightedRandomMaybe_804BD7C(A_byte_804B06A, count).r0;

    return LD8((u32)(uintptr_t)work + list + index);
}

/* chipTraderPickCode(r0 = chip id, r2 = code table, r5 = work buffer) -> r0 = chip id, r1 = code */
Next chipTraderPickCode(void) {
    u32 chipId = R0;
    R1 = pick_trader_chip_code(chipId, R2, G(u8, R5));
    R0 = chipId;
    RETURN_TO_CALLER();
}

/* ── chipTraderGetRewardFromRedraw_804BF94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_chipTraderGetRewardFromRedraw_804BF94(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

typedef struct { u32 r0, r2, r3; } call_GetRNG_result_chipTraderGetRewardFromRedraw_804BF94;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_chipTraderGetRewardFromRedraw_804BF94 call_GetRNG_chipTraderGetRewardFromRedraw_804BF94(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_chipTraderGetRewardFromRedraw_804BF94){ R0, R2, R3 };
}

/* The redraw list is made of 6-byte records: a u16 chip ID followed by up to four
 * code bytes (0xFF ends the codes early). A chip ID of 0 ends the list. */
#define REDRAW_RECORD_SIZE      6
#define REDRAW_RECORD_CODES     2
#define REDRAW_CODE_END         0xFF

/* The reward pool has one 4-byte entry per chip/code pair: u16 ID, u8 code. */
#define REWARD_POOL             A_dword_2035800
#define REWARD_POOL_BYTES       0x1000
#define REWARD_ENTRY_SIZE       4
#define REWARD_ENTRY_CODE       2

/* Field of the caller's object (r5) that receives the number of pool entries. */
#define TRADER_POOL_COUNT       0x48

typedef struct {
    u32 chip_id;
    u32 code;
} TraderReward;

/* BIOS Div (svc 6): returns the remainder. */
static u32 bios_mod(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R1;
}

/* Expand the redraw list into the reward pool, then draw one entry at random. */
static TraderReward draw_redraw_reward(u32 redraw_list, Rec_draw_redraw_reward_trader *trader) {
    call_ZeroFillByWord_chipTraderGetRewardFromRedraw_804BF94(REWARD_POOL, REWARD_POOL_BYTES);

    u32 record = redraw_list;
    Rec_dword_2035800 *entry = dword_2035800;
    u32 chip_id;
    while ((chip_id = LD16(record)) != 0) {
        for (u32 i = REDRAW_RECORD_CODES; i < REDRAW_RECORD_SIZE; i++) {
            u32 code = LD8(record + i);
            if (code == REDRAW_CODE_END)
                break;
            entry->unk_00_u16 = chip_id;
            entry->unk_02 = code;
            entry += 1;
        }
        record += REDRAW_RECORD_SIZE;
    }

    trader->unk_48 = ((u32)(uintptr_t)entry - REWARD_POOL) / REWARD_ENTRY_SIZE;

    u32 roll = call_GetRNG_chipTraderGetRewardFromRedraw_804BF94().r0 & 0x3FF;
    u32 index = bios_mod(roll, trader->unk_48);
    Rec_dword_2035800 *picked = G(Rec_dword_2035800, REWARD_POOL + index * REWARD_ENTRY_SIZE);

    TraderReward reward;
    reward.chip_id = picked->unk_00_u16;
    reward.code = picked->unk_02;
    return reward;
}

/* chipTraderGetRewardFromRedraw_804BF94(r0 = redraw list, r5 = trader object)
 * -> r0 = chip ID, r1 = chip code (r8 is left as it was) */
Next chipTraderGetRewardFromRedraw_804BF94(void) {
    TraderReward reward = draw_redraw_reward(R0, G(Rec_draw_redraw_reward_trader, R5));
    R0 = reward.chip_id;
    R1 = reward.code;
    RETURN_TO_CALLER();
}

/* ── selectChipTraderRewardList_804BFF0 ── */
#define CHIP_TRADER_ENTRY_SIZE  0xC
#define CHIP_TRADER_TABLE_SIZE  (5 * CHIP_TRADER_ENTRY_SIZE)

/* The two reward list pointers of a chip trader.
 * If the current map has no trader entry, `first` is the key of the last table entry
 * and `second` is the current map id (what the original leaves in r0/r1). */

/* Look up the chip trader reward lists for the current map.
 * Table entries are { (map group << 8) | map number, list pointer, list pointer }. */
ChipTraderRewardLists select_chip_trader_reward_lists(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    u32 map_id = (map_group << 8) | map_number;
    ChipTraderRewardLists result;
    u32 offset;

    for (offset = 0; offset < CHIP_TRADER_TABLE_SIZE; offset += CHIP_TRADER_ENTRY_SIZE) {
        Rec_select_chip_trader_reward_lists_entry *entry = G(Rec_select_chip_trader_reward_lists_entry, A_off_804C01C + offset);
        u32 entry_map_id = entry->unk_00;

        if (entry_map_id == map_id) {
            result.first = entry->unk_04;
            result.second = entry->unk_08;
            return result;
        }
        result.first = entry_map_id;
    }

    result.second = map_id;
    return result;
}

/* selectChipTraderRewardList_804BFF0(r10 = toolkit) -> r0, r1 = reward lists */
Next selectChipTraderRewardList_804BFF0(void) {
    ChipTraderRewardLists lists = select_chip_trader_reward_lists(G(Toolkit, R10));
    R0 = lists.first;
    R1 = lists.second;
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchTable_804C058 ── */
/* Call the guest routine at a Thumb code address (mov lr, pc; bx rN through the
 * dispatch table). Arguments are already in the guest registers, so nothing is
 * set here. */
static void call_guest_routine(u32 address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(address);
}

/* Pick the chatbox step routine from the chatbox's open state and run it.
 * The state is used directly as a byte offset into the handler table. */
static void chatbox_run_state_handler(const Chatbox *chatbox) {
    u32 table_offset = chatbox->OpenState_10;
    u32 handler = off_804C06C[table_offset / sizeof(*off_804C06C)];
    call_guest_routine(handler);
}

/* chatbox_dispatchTable_804C058(r5 = chatbox) -> returns through lr.
 * The handler's results in r2, r8-r12 are left by the callee and are not touched here. */
Next chatbox_dispatchTable_804C058(void) {
    chatbox_run_state_handler(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_clearEventAndRenderFlag_804C074 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; bool c, v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear event flag EVENT_4FE, then clear bit 0x400 in the render-info
 * flags of the toolkit. Returns 0x400, the mask that was cleared. */
#define EVENT_FLAG_RENDER_INFO_PENDING_HIGH_BYTE 4   /* high byte of flag 0x4FE */
#define RENDER_INFO_FLAG_0400 0x400u

static u32 clear_render_info_flag(void) {
    call_ClearEventFlagFromImmediate(EVENT_FLAG_RENDER_INFO_PENDING_HIGH_BYTE,
                                     EVENT_FLAG_RENDER_INFO_PENDING);

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl &= ~RENDER_INFO_FLAG_0400;
    return RENDER_INFO_FLAG_0400;
}

Next chatbox_clearEventAndRenderFlag_804C074(void) {
    R2 = clear_render_info_flag();
    RETURN_TO_CALLER();
}

/* ── battleToolkit_initHud_804C08C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_sub_804C08C;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_804C08C call_QueueEightWordAlignedGFXTransfer_sub_804C08C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_804C08C){ R4, R5, R6, R7 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void restore_saved_settings(Rec_chatbox_setup_chatbox *object, Toolkit *toolkit_addr);
/* generated wrapper: battleToolkit_restoreSavedSettings_804C2D0 calls its typed function restore_saved_settings directly (C values, no guest registers) */
static inline void call_sub_804C2D0(Rec_chatbox_setup_chatbox *object) {
    restore_saved_settings(object, G(Toolkit, A_eToolkit));
}

typedef struct { u32 r5; } call_sub_804C144_result_sub_804C08C;
/* register form: generated wrapper: battle_runScreenFlashEffect_804C144 has no typed C interface yet */
static inline call_sub_804C144_result_sub_804C08C call_sub_804C144_sub_804C08C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_runScreenFlashEffect_804C144);
    return (call_sub_804C144_result_sub_804C08C){ R5 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

ChatboxGateResult chatbox_stepIfGatesOpen(Rec_chatbox_setup_chatbox *naviArg);
/* generated wrapper: chatbox_stepIfGatesOpen_804C11C calls its typed function chatbox_stepIfGatesOpen directly (C values, no guest registers) */
static inline u32 call_chatbox_stepIfGatesOpen_804C11C(Rec_chatbox_setup_chatbox *naviArg) {
    return chatbox_stepIfGatesOpen(naviArg).lastValue;
}

/* Tests one event flag through the bank-4 helper. The Z flag is clear when the flag is set. */
static bool chatbox_event_flag_set(u32 flag) {
    return !call_TestEventFlagFromImmediate(4, flag);
}

/* Sets up the chatbox object (chatbox = r5) using the toolkit (toolkit = r10).
 * Returns the value the chatbox step leaves in r2. */
static u32 chatbox_setup(Rec_chatbox_setup_chatbox *chatbox, Toolkit *toolkit) {
    /* Queue the two graphics transfers. */
    call_QueueEightWordAlignedGFXTransfer_sub_804C08C(A_byte_869D76C, 0x600CC00, 0xC0);
    call_QueueEightWordAlignedGFXTransfer_sub_804C08C(A_battleToolkitPalette_869D74C, A_byte_3001B00, 0x20);

    /* Render info: set +0x08 to 0x1E09, clear +0x16 and +0x14. */
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    ST16((uintptr_t)render_info + 0x08, 0x1E09);
    render_info->BGScrollY2 = 0;
    render_info->BG1ScrollXAlt = 0;

    /* Four setup bytes in the auxiliary buffer. */
    S2009740 *aux = toolkit->Unk2009740_Ptr;
    aux->Unk_00 = 0x44;
    aux->Unk_01 = 0x3B;
    aux->Unk_02 = 0x00;
    aux->Unk_03 = 0x10;

    /* Chatbox object fields. */
    chatbox->unk_14 = 0x0A;
    chatbox->unk_13 = 0;
    chatbox->unk_15 = 0;
    chatbox->unk_16 = 0;
    chatbox->unk_17 = 0;
    chatbox->unk_11 = 0;
    chatbox->unk_18 = 2;

    /* battleToolkit_restoreSavedSettings_804C2D0 runs only when both gate flags are set. */
    if (chatbox_event_flag_set(EVENT_4FB) && chatbox_event_flag_set(EVENT_4FE))
        call_sub_804C2D0(chatbox);

    call_sub_804C144_sub_804C08C((u32)(uintptr_t)chatbox);
    chatbox->unk_10 = 4;
    call_SetEventFlagFromImmediate(4, EVENT_4FE);
    return call_chatbox_stepIfGatesOpen_804C11C(chatbox);
}

Next battleToolkit_initHud_804C08C(void) {
    R2 = chatbox_setup(G(Rec_chatbox_setup_chatbox, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_stepIfGatesOpen_804C11C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PetMenuFlagTest test_pet_menu_flag(u32 mask);
typedef struct { u32 flagValue; bool z; } call_TestPETMenuDataFlag_result;
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return (call_TestPETMenuDataFlag_result){ result.base, result.result == 0 };
}

u32 cutscene_isAtOriginalScriptPos(u32 unused);
typedef struct { u32 scriptPos; bool z; } call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result;
/* generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F40 calls its typed function cutscene_isAtOriginalScriptPos directly (C values, no guest registers) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result call_cutscene_checkOriginalCutsceneScriptPos_8036F40(void) {
    u32 result = cutscene_isAtOriginalScriptPos(A_eToolkit);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result){ result, result == 0 };
}

u32 cutscene_checkOriginalCutsceneScriptPos(Toolkit *toolkit_addr);
typedef struct { u32 scriptPos; bool z; } call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result;
/* generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 calls its typed function cutscene_checkOriginalCutsceneScriptPos directly (C values, no guest registers) */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result call_cutscene_checkOriginalCutsceneScriptPos_8036F58(void) {
    u32 result = cutscene_checkOriginalCutsceneScriptPos(&eToolkit);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result){ result, result == 0 };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_chatbox_stepIfGatesOpen_804C11C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { Rec_chatbox_setup_chatbox *navi; } call_sub_804C144_result;
/* register form: generated wrapper: battle_runScreenFlashEffect_804C144 has no typed C interface yet */
static inline call_sub_804C144_result call_sub_804C144(u32 naviArg) {
    R5 = naviArg;
    GUEST_CALL(battle_runScreenFlashEffect_804C144);
    return (call_sub_804C144_result){ G(Rec_chatbox_setup_chatbox, R5) };
}

u32 copy_navi_sprite_state(Rec_copy_navi_sprite_state_navi *navi, Toolkit *toolkit_addr);
/* generated wrapper: chatbox_copyNaviSpriteState_804C298 calls its typed function copy_navi_sprite_state directly (C values, no guest registers) */
static inline u32 call_chatbox_copyNaviSpriteState_804C298(Rec_copy_navi_sprite_state_navi *navi) {
    return copy_navi_sprite_state(navi, &eToolkit);
}

/* Gate flags for the chatbox step. */
#define CHATBOX_PET_MENU_FLAG  1     /* TestPETMenuDataFlag argument */
#define CHATBOX_MASK_EVENT     0x80  /* chatbox_mask_eFlags2009F38 argument */

/* What the gate step hands back: the value of the last call made, and the navi state. */

/* Runs the chatbox gate checks in order. Each check passes when its wrapper
 * reports Z set; the first failing check ends the call. The navi sprite state
 * is copied only when every gate is open.
 * Returns the value of the last call made and the navi state. The original
 * keeps both on the early-exit paths. */
ChatboxGateResult chatbox_stepIfGatesOpen(Rec_chatbox_setup_chatbox *naviArg) {
    call_TestPETMenuDataFlag_result petMenu =
        call_TestPETMenuDataFlag(CHATBOX_PET_MENU_FLAG);
    if (!petMenu.z)
        return (ChatboxGateResult){ petMenu.flagValue, (u32)(uintptr_t)naviArg };

    call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result cutsceneA =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F40();
    if (!cutsceneA.z)
        return (ChatboxGateResult){ cutsceneA.scriptPos, (u32)(uintptr_t)naviArg };

    call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result cutsceneB =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F58();
    if (!cutsceneB.z)
        return (ChatboxGateResult){ cutsceneB.scriptPos, (u32)(uintptr_t)naviArg };

    /* The mask call does not change the value from cutsceneB, so that value still stands. */
    bool eventMask =
        call_chatbox_mask_eFlags2009F38_chatbox_stepIfGatesOpen_804C11C(CHATBOX_MASK_EVENT);
    if (!eventMask)
        return (ChatboxGateResult){ cutsceneB.scriptPos, (u32)(uintptr_t)naviArg };

    /* The copy uses the navi state that battle_runScreenFlashEffect_804C144 returns,
     * and it leaves that state unchanged. */
    naviArg = call_sub_804C144((u32)(uintptr_t)naviArg).navi;
    u32 copied =
        call_chatbox_copyNaviSpriteState_804C298(G(Rec_copy_navi_sprite_state_navi, naviArg));
    return (ChatboxGateResult){ copied, (u32)(uintptr_t)naviArg };
}

Next chatbox_stepIfGatesOpen_804C11C(void) {
    ChatboxGateResult gate = chatbox_stepIfGatesOpen(G(Rec_chatbox_setup_chatbox, R5));
    R2 = gate.lastValue;
    R5 = gate.naviState;
    RETURN_TO_CALLER();
}

/* ── battle_runScreenFlashEffect_804C144 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void tick_action_timer_tickActionTimer_804C214(u8 *timer_addr, Toolkit *toolkit);
/* generated wrapper: tickActionTimer_804C214 calls its typed function tick_action_timer_tickActionTimer_804C214 directly (C values, no guest registers) */
static inline void call_tickActionTimer_804C214(Rec_chatbox_setup_chatbox *r5) {
    tick_action_timer_tickActionTimer_804C214(G(u8, (u32)(uintptr_t)r5 + 0x18), &eToolkit);
}

void flash_tick_frames(Rec_flash_tick_frames_state_obj *state_obj, Toolkit *toolkit_addr);
/* generated wrapper: battle_flashTickFrames calls its typed function flash_tick_frames directly (C values, no guest registers) */
static inline Rec_flash_tick_frames_state_obj *call_battle_flashTickFrames(Rec_flash_tick_frames_state_obj *state_obj) {
    flash_tick_frames(state_obj, G(Toolkit, A_eToolkit));
    return state_obj;
}

Rec_apply_scroll_offset_obj *apply_scroll_offset(Rec_apply_scroll_offset_obj *obj, Toolkit *toolkit);
/* generated wrapper: applyScrollOffset_804C1D4 calls its typed function apply_scroll_offset directly (C values, no guest registers) */
static inline Rec_apply_scroll_offset_obj *call_applyScrollOffset_804C1D4(Rec_apply_scroll_offset_obj *obj) {
    return apply_scroll_offset(obj, G(Toolkit, A_eToolkit));
}

typedef struct { u32 r1, r2; bool z, n, c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle-field background animation. Keeps the render flag set, runs the
 * timer-driven scroll/tick step, and advances the tile-animation frame when
 * its countdown reaches zero. Returns the object pointer (r5) unchanged. */

#define RENDER_FLAG_ANIM   0x400   /* bit 10 of the render-info flags */
#define RENDER_MODE_IDLE   4       /* render mode written when nothing animates */
#define OBJ_FRAME          0x13    /* u8: index into the tile-set pointer table */
#define OBJ_COUNTDOWN      0x14    /* u8: frames left before the next frame */
#define OBJ_IDLE_FLAG      0x11    /* u8: cleared when nothing animates */
#define COUNTDOWN_RELOAD   10      /* countdown value after a frame change */
#define FRAME_LAST         7       /* frame wraps to 0 after this one */
#define TIMER_HIGH         0x24    /* timer above this triggers the tick helper */

static Rec_chatbox_setup_chatbox *tick_background_animation(Rec_chatbox_setup_chatbox *object, Toolkit *toolkit) {
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    Rec_chatbox_setup_chatbox *current = object;
    u32 timer;
    u32 frame;
    u8 countdown;
    u32 tile_ids;

    /* Set bit 10 of the render flags. */
    render_info->LCDControl = render_info->LCDControl | RENDER_FLAG_ANIM;

    timer = unk_2013960.unk_14;   /* word_2013974: animation timer */

    /* Nothing to animate: switch render mode and clear the idle flag. */
    if (timer == 0) {
        ST8((u32)(uintptr_t)render_info, RENDER_MODE_IDLE);
        object->unk_11 = 0;
        return object;
    }

    if (timer > TIMER_HIGH)
        call_tickActionTimer_804C214(current);
    else
        current = G(Rec_chatbox_setup_chatbox, call_battle_flashTickFrames(G(Rec_flash_tick_frames_state_obj, (u32)(uintptr_t)current)));

    current = G(Rec_chatbox_setup_chatbox, call_applyScrollOffset_804C1D4(G(Rec_apply_scroll_offset_obj, (u32)(uintptr_t)current)));

    /* Count down; on expiry, reload and advance the frame (wrapping). */
    frame = current->unk_13;
    countdown = (u32)current->unk_14 - 1;
    current->unk_14 = countdown;

    if (countdown == 0) {
        current->unk_14 = COUNTDOWN_RELOAD;
        if (frame >= FRAME_LAST)
            frame = 0;
        else
            frame = frame + 1;
        current->unk_13 = frame;
    }

    /* Copy the tile block for the current frame into the background layer. */
    tile_ids = off_804C1B4[frame];
    call_CopyBackgroundTiles(0, 0, 2, tile_ids, 0x20, 0x20);

    return object;
}

Next battle_runScreenFlashEffect_804C144(void) {
    /* register form: call_CopyBackgroundTiles overwrites guest r4 (its 5th
     * argument), but the original restores the caller's r4 on exit with its pop.
     * Only the adapter can read and write the guest register, so it saves r4
     * on entry and restores it here. */
    u32 saved_r4 = R4;
    R5 = (u32)(uintptr_t)tick_background_animation(G(Rec_chatbox_setup_chatbox, R5), G(Toolkit, R10));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── applyScrollOffset_804C1D4 ── */
/* Scroll step tables: the mode index byte at 0x2013965 selects one step from
 * each table. dword_804C208 gives the x step, byte_804C20C the y step.
 * The offsets kept in the object (+0x15, +0x16) are 8-bit and wrap on store,
 * but the full unwrapped sum is added to the BG scroll registers. */
Rec_apply_scroll_offset_obj *apply_scroll_offset(Rec_apply_scroll_offset_obj *obj, Toolkit *toolkit) {
    u32 step_index = byte_2013965;
    u32 step_x = dword_804C208[step_index];
    u32 step_y = byte_804C20C[step_index];

    RenderInfo *render_info = toolkit->RenderInfoPtr;

    /* X: accumulate the object's offset, then scroll BG x by the new total. */
    u32 bg_x = render_info->BG1ScrollXAlt;
    u32 offset_x = obj->unk_15 + step_x;
    obj->unk_15 = offset_x;
    render_info->BG1ScrollXAlt = bg_x + offset_x;

    /* Y: same for the y scroll register. */
    u32 bg_y = render_info->BGScrollY2;
    u32 offset_y = obj->unk_16 + step_y;
    obj->unk_16 = offset_y;
    render_info->BGScrollY2 = bg_y + offset_y;

    return obj;  /* the object pointer is unchanged */
}

/* applyScrollOffset_804C1D4(r5 = object, r10 = toolkit); r5 is returned unchanged. */
Next applyScrollOffset_804C1D4(void) {
    R5 = (u32)(uintptr_t)apply_scroll_offset(G(Rec_apply_scroll_offset_obj, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── tickActionTimer_804C214 ── */
/* tickActionTimer_804C214 (0804C214-0804C244, THUMB, bn6f asm03_2.s:10420)
 *   inputs:  r5 = timer owner (timer byte at +0x18), r10 = toolkit base
 *   outputs: none
 *   clobbers (unused by callers): nz c v r0
 *   preserved: r4
 */

/* Counts down the action timer at timer_addr. When it reaches zero it re-arms
 * to 2 and advances the phase counter in the toolkit's sub-state block. Once
 * the phase counter reaches 0x10 the sub-state moves to state 4. Otherwise the
 * phase counter goes up by one and a pending wait counter goes down by one, if
 * it is non-zero. */
void tick_action_timer_tickActionTimer_804C214(u8 *timer_addr, Toolkit *toolkit) {
    u8 remaining = (u32)*timer_addr - 1;
    *timer_addr = remaining;
    if (remaining != 0)
        return;

    *timer_addr = 2;

    S2009740 *substate = toolkit->Unk2009740_Ptr;
    u8 phase = substate->Unk_02;
    if (phase >= 0x10) {
        substate->Unk_00 = 4;
        return;
    }

    substate->Unk_02 = phase + 1;
    u8 wait = substate->Unk_03;
    if (wait != 0)
        substate->Unk_03 = wait - 1;
}

/* Thin adapter: r5 is the timer owner, r10 the toolkit base. */
Next tickActionTimer_804C214(void) {
    tick_action_timer_tickActionTimer_804C214(G(u8, R5 + 0x18), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_flashTickFrames ── */
/* battle_flashTickFrames(r5 = state object, r10 = toolkit):
 * Drives a palette fade animation tick. When the step counter (state+0x11)
 * is zero and the toolkit counter (toolkit+3) hasn't reached 0x10, it primes
 * the palette slot (BGRA = 0x44, 0x3B, 0x10, 0) and arms a 2-frame duration
 * timer. On each call the timer counts down; when it wraps to zero the timer
 * is reset to 2, the palette's colour index is advanced (if < 0x10), and the
 * ramp byte is decremented (if non-zero). */

void flash_tick_frames(Rec_flash_tick_frames_state_obj *state_obj, Toolkit *toolkit) {
    /* --- Priming path: step counter at state+0x11 is zero --- */
    u8 step = state_obj->unk_11;
    if (step == 0) {
        u8 counter = LD8((u32)(uintptr_t)toolkit + 3);
        if (counter >= 0x10)
            return;                         /* fade complete – skip timer tick */

        S2009740 *palette = toolkit->Unk2009740_Ptr;
        palette->Unk_00 = 0x44;             /* blue   */
        palette->Unk_01 = 0x3B;             /* green  */
        palette->Unk_02 = 0x10;             /* ramp   */
        palette->Unk_03 = 0;                /* colour index */
        state_obj->unk_18 = 2;           /* arm 2-frame duration timer */
        step = step + 1;
        state_obj->unk_11 = step;
    }

    /* --- Tick the duration timer --- */
    u8 timer = (u32)state_obj->unk_18 - 1;
    state_obj->unk_18 = timer;
    if (timer != 0)
        return;

    /* --- Timer expired: advance fade parameters --- */
    state_obj->unk_18 = 2;               /* re-arm timer */
    S2009740 *palette = toolkit->Unk2009740_Ptr;
    u8 col_index = palette->Unk_03;
    if (col_index >= 0x10)
        return;
    col_index = col_index + 1;
    palette->Unk_03 = col_index;

    u8 ramp = palette->Unk_02;
    if (ramp == 0)
        return;
    ramp = ramp - 1;
    palette->Unk_02 = ramp;
}

/* battle_flashTickFrames(r5 = state, r10 = toolkit) -> r5 preserved */
Next battle_flashTickFrames(void) {
    flash_tick_frames(G(Rec_flash_tick_frames_state_obj, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_copyNaviSpriteState_804C298 ── */
/* Copies the navi's sprite state (from the navi record at navi) into the
 * chatbox sprite-state block, using the render info and the unk2009740
 * pointer reached through the toolkit. Returns the unk2009740 pointer,
 * which the original leaves in r2. */
u32 copy_navi_sprite_state(Rec_copy_navi_sprite_state_navi *navi, Toolkit *toolkit) {
    S2000AC0 *dst;
    RenderInfo *renderInfo;
    S2009740 *unk;

    dst = G(S2000AC0, A_unk_2000AC0);

    /* Byte fields of the navi record. */
    dst->Unk_0f = navi->unk_10;
    dst->Unk_11 = navi->unk_11;
    dst->Unk_13 = navi->unk_13;
    dst->Unk_15 = navi->unk_15;
    dst->Unk_16 = navi->unk_17;
    dst->Unk_17 = navi->unk_18;

    /* Halfwords from the render info. */
    renderInfo = toolkit->RenderInfoPtr;
    dst->Unk_1a = renderInfo->BG1ScrollXAlt;
    dst->Unk_1c = renderInfo->BGScrollY2;

    /* Bytes from the unk2009740 block. */
    unk = toolkit->Unk2009740_Ptr;
    dst->Unk_18 = unk->Unk_02;
    dst->Unk_19 = unk->Unk_03;

    return (uintptr_t)unk;
}

/* chatbox_copyNaviSpriteState_804C298(r5 = navi record, r10 = toolkit) -> r2 */
Next chatbox_copyNaviSpriteState_804C298(void) {
    R2 = copy_navi_sprite_state(G(Rec_copy_navi_sprite_state_navi, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battleToolkit_restoreSavedSettings_804C2D0 ── */
/* Restore settings saved in the buffer at 0x2000AC0 into the object, the
 * render info and the toolkit's Unk2009740 struct. The copies keep the
 * original order. */
void restore_saved_settings(Rec_chatbox_setup_chatbox *object, Toolkit *toolkit) {
    object->unk_10 = byte_2000ACF;
    object->unk_11 = byte_2000AD1;
    object->unk_13 = byte_2000AD3;
    object->unk_15 = byte_2000AD5;
    object->unk_17 = byte_2000AD6;
    object->unk_18 = byte_2000AD7;

    RenderInfo *render_info = toolkit->RenderInfoPtr;
    render_info->BG1ScrollXAlt = word_2000ADA;
    render_info->BGScrollY2 = word_2000ADC;

    S2009740 *unk_struct = toolkit->Unk2009740_Ptr;
    unk_struct->Unk_02 = byte_2000AD8;
    unk_struct->Unk_03 = byte_2000AD9;
}

/* battleToolkit_restoreSavedSettings_804C2D0(r5 = object, r10 = toolkit); r5 is left unchanged */
Next battleToolkit_restoreSavedSettings_804C2D0(void) {
    restore_saved_settings(G(Rec_chatbox_setup_chatbox, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sub_804C30C ── */
/* sub_804C30C: 0804C30C-0804C328 THUMB, bn6f asm03_2.s:10717
 * Dispatches to the handler selected by the byte at object+0x10 (the original's r5).
 * The handler is read from the jump table A_off_804C320 by byte offset, as the original's
 * `ldr r0, [r0, r1]` does. Handler 0 is sub_804C348, handler 1 is chatbox_redrawTextWindow. */

/* register form: the handler is reached through a code address (mov lr, pc; bx r0), so R0 = handler
 * and R1 = index are set first, as the original does. The callee's results stay in the guest registers. */
static void call_guest_handler_sub_804C30C(u32 handler, u32 index) {
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_object_handler(Rec_dispatch_object_handler_object *object) {
    u8 index = object->unk_10;              /* handler selector stored in the object */
    u32 handler = off_804C320[index / sizeof(*off_804C320)];  /* jump table lookup by byte offset */
    call_guest_handler_sub_804C30C(handler, index);
}

/* sub_804C30C(r5 = object) -> handler results are left in the registers by the callee */
Next sub_804C30C(void) {
    dispatch_object_handler(G(Rec_dispatch_object_handler_object, R5));
    RETURN_TO_CALLER();
}

/* ── sub_804C328 ── */
#define RENDER_FLAG_800 0x800u          /* bit in the render-info flags word that this routine clears */
#define RENDER_INFO_WORD_0A 0x1F0Bu     /* value written to render-info halfword at +0x0A */
#define TOOLKIT_STATE_VALUE 8u          /* value stored to the toolkit state byte */

/* Clears the 0x800 flag in the render-info flags, sets the render-info word at +0x0A,
 * and writes the toolkit state byte. Returns the render-info pointer. */
static u32 reset_render_info_and_state(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u16 flags = render_info->LCDControl;
    S2009740 *state_ptr = eToolkit.Unk2009740_Ptr;

    render_info->LCDControl = flags & ~RENDER_FLAG_800;
    render_info->DisplayControlBits = RENDER_INFO_WORD_0A;
    state_ptr->Unk_00 = TOOLKIT_STATE_VALUE;
    return (uintptr_t)render_info;
}

/* sub_804C328: r0 = 8 (after the MOVS), r1 = render-info pointer, r2 = 0x800.
 * The original's MOVS leaves C and V unchanged, so only N and Z are set. */
Next sub_804C328(void) {
    R1 = reset_render_info_and_state();
    R2 = RENDER_FLAG_800;
    R0 = TOOLKIT_STATE_VALUE;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_804C348 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_sub_804C348;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_804C348 call_QueueEightWordAlignedGFXTransfer_sub_804C348(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_804C348){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_call_sub_3005EBA_result_sub_804C348;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_sub_804C348 call_call_sub_3005EBA_sub_804C348(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_sub_804C348){ R4, R5, R6, R7 };
}

typedef struct { u32 r4; Rec_t3_loadTextWindowTiles_result_sub_804C348_r5 *r5; u32 r6, r7; } call_t3_loadTextWindowTiles_result_sub_804C348;
/* register form: generated wrapper: t3_loadTextWindowTiles has no typed C interface yet */
static inline call_t3_loadTextWindowTiles_result_sub_804C348 call_t3_loadTextWindowTiles_sub_804C348(void) {
    GUEST_CALL(t3_loadTextWindowTiles);
    return (call_t3_loadTextWindowTiles_result_sub_804C348){ R4, G(Rec_t3_loadTextWindowTiles_result_sub_804C348_r5, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_chatbox_redrawTextWindow_result;
/* register form: generated wrapper: chatbox_redrawTextWindow has no typed C interface yet */
static inline call_chatbox_redrawTextWindow_result call_chatbox_redrawTextWindow(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(chatbox_redrawTextWindow);
    return (call_chatbox_redrawTextWindow_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle flash screen setup. The original pops r4-r7 on return, so the
 * caller's values are passed in and handed back unchanged. */
typedef struct {
    u32 r0, r1, r2, r3;   /* chatbox_redrawTextWindow results */
    u32 r4, r5, r6, r7;   /* caller's values, restored */
} FlashScreenRegs;

static FlashScreenRegs setup_battle_flash_screen(u32 saved_r4, u32 saved_r5,
                                                 u32 saved_r6, u32 saved_r7) {
    /* Queue the flash tile graphics. */
    call_QueueEightWordAlignedGFXTransfer_sub_804C348(A_byte_86A10D0, 0x600CA00, 0x320);

    /* Queue the flash palette. Its r5 is the base for the store below. */
    call_QueueEightWordAlignedGFXTransfer_result_sub_804C348 palette_queue =
        call_QueueEightWordAlignedGFXTransfer_sub_804C348(A_battleScreenFlashPalette_86A10B0,
                                              A_byte_3001B00, 0x20);
    u32 flash_base = palette_queue.r5;

    /* Render info: set the flash window's attribute and clear two counters. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->DisplayControlBits = 0x1F09;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;

    /* Four-byte setup block for the flash effect. */
    S2009740 *flash_block = eToolkit.Unk2009740_Ptr;
    flash_block->Unk_00 = 0x48;
    flash_block->Unk_01 = 0x37;
    flash_block->Unk_02 = 8;
    flash_block->Unk_03 = 0x10;

    ST8(flash_base + 0x13, 2);

    /* Run the flash effect with its fixed parameters. */
    call_call_sub_3005EBA_sub_804C348(0, 0, 3, 0, 0x20, 0x20);

    /* Load the text-window tiles. Its r5 is the base for the next store. */
    call_t3_loadTextWindowTiles_result_sub_804C348 tiles = call_t3_loadTextWindowTiles_sub_804C348();
    tiles.r5->unk_10 = 4;

    /* Redraw the chatbox. This is the last flag-setting step, so its
     * N/Z/C/V are the flags the original leaves. */
    call_chatbox_redrawTextWindow_result chat =
        call_chatbox_redrawTextWindow(tiles.r4, (u32)(uintptr_t)tiles.r5, tiles.r6, tiles.r7);

    FlashScreenRegs out = { chat.r0, chat.r1, chat.r2, chat.r3,
                            saved_r4, saved_r5, saved_r6, saved_r7 };
    return out;
}

/* Battle flash setup (entry point). Returns chatbox_redrawTextWindow's r0..r3,
 * and restores r4-r7 to the caller's values as the original's pop does. */
Next sub_804C348(void) {
    FlashScreenRegs out = setup_battle_flash_screen(R4, R5, R6, R7);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3;
    R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_redrawTextWindow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_t3_loadTextWindowTiles_result;
/* register form: generated wrapper: t3_loadTextWindowTiles has no typed C interface yet */
static inline call_t3_loadTextWindowTiles_result call_t3_loadTextWindowTiles(void) {
    GUEST_CALL(t3_loadTextWindowTiles);
    return (call_t3_loadTextWindowTiles_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_redrawTextWindow: 0804C3BC-0804C3C4 THUMB, bn6f asm03_2.s:10819.
 * Reloads the text window tiles, then returns to the caller. The original
 * saves r4-r7 and lr on entry and pops them at the end; the typed code does
 * not use the guest stack, so that push/pop is not reproduced here. */

/* Head work: reload the text window tiles. The callee's result registers
 * and flags are left in place for the caller. */
static void redraw_text_window(void) {
    call_t3_loadTextWindowTiles();
}

/* Shared tail, entered at locret_804C3C2 after the call returns. Nothing is
 * left to do in typed code; the adapter only pops the saved frame. */
static void text_window_tail(void) {
}

/* Entry point: redraw the text window and return to the caller. */
Next chatbox_redrawTextWindow(void) {
    redraw_text_window();
    RETURN_TO_CALLER();
}

/* Entry point after the bl: finish the frame and return to the pushed lr. */
Next locret_804C3C2(void) {
    text_window_tail();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── t3_loadTextWindowTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result_t3_loadTextWindowTiles;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_t3_loadTextWindowTiles call_CopyBackgroundTiles_t3_loadTextWindowTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_t3_loadTextWindowTiles){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set the text-window flag bit (0x800) in the render info, then copy the
 * text-window tile block from TextWindowTileIds into the background tiles. */
static void load_text_window_tiles(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = render_info->LCDControl | 0x800;

    /* CopyBackgroundTiles(j = 12, i = 0, which_tile_block_32x32 = 3,
     *                     tile_ids = TextWindowTileIds, j_size = 6, i_size = 12) */
    call_CopyBackgroundTiles_t3_loadTextWindowTiles(12, 0, 3, A_TextWindowTileIds, 6, 12);
}

/* t3_loadTextWindowTiles: no register inputs or outputs of its own.
 * The original pushes and pops r4 and r5, so the adapter restores them
 * after the call (the wrapper overwrites them). */
Next t3_loadTextWindowTiles(void) {
    u32 saved_r4 = R4;
    Rec_t3_loadTextWindowTiles_result_sub_804C348_r5 *saved_r5 = G(Rec_t3_loadTextWindowTiles_result_sub_804C348_r5, R5);
    load_text_window_tiles();
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchJumpByActorSlotAndAction_804C404 ── */
/* Tables used by the jump/blink dispatcher (addresses from the disassembly). */
#define SLOT_RECORD_TABLE A_byte_804C3F0 /* one 0x14-byte record per actor slot */
#define SLOT_RECORD_SIZE  0x14
#define HANDLER_TABLE     A_off_804C420  /* one entry per action; indexed by raw byte offset */

/* register form: indirect call through the action-handler table. The original
 * wraps the call in push/pop {r4-r7}, so the handler may clobber those
 * registers even though this function must preserve them, while the handler's
 * results in r2 and r8-r12 stay live and become this function's outputs.
 * The handlers are entered with r0 = their own table entry, r1 = the action
 * selector, r5 = actor block, r7 = the slot's record, r10 = battle context. */
static void call_action_handler(u32 handler, u32 action, u32 actorPtr,
                                u32 record, u32 battleCtxR10)
{
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;

    R0 = handler;
    R1 = action;
    R5 = actorPtr;
    R7 = record;
    R10 = battleCtxR10;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Dispatch one actor's jump/blink update: pick the slot's record and the
 * handler for the actor's current action, then call it. */
static void dispatch_actor_jump(Rec_dispatch_actor_jump_actorPtr *actorPtr, u32 battleCtxR10)
{
    u32 slot    = actorPtr->unk_0C;
    u32 action  = actorPtr->unk_10;
    u32 record  = SLOT_RECORD_TABLE + slot * SLOT_RECORD_SIZE;
    /* The table is indexed by the raw action byte, not by word index. */
    u32 handler = LD32(HANDLER_TABLE + action);

    call_action_handler(handler, action, (uintptr_t)actorPtr, record, battleCtxR10);
}

/* battle_dispatchJumpByActorSlotAndAction_804C404
 * inputs: r5 = actor block, r10 = battle context (lr is only the return
 * address, which RETURN_TO_CALLER() handles). Outputs r2, r8-r12 are whatever
 * the chosen handler leaves behind. */
Next battle_dispatchJumpByActorSlotAndAction_804C404(void) {
    dispatch_actor_jump(G(Rec_dispatch_actor_jump_actorPtr, R5), R10);
    RETURN_TO_CALLER();
}

/* ── clearRenderFlags ── */
/* Mask of render-info bits that clearRenderFlags clears (the original's constant at dword_804C4AC). */
#define RENDER_FLAGS_CLEAR_MASK 0x4800

/* Clears the mask bits in the LCD control halfword (offset 0) of the toolkit's RenderInfo block.
 * Returns the mask so the adapter can set the output. */
static u32 clear_render_flags(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl &= ~RENDER_FLAGS_CLEAR_MASK;
    return RENDER_FLAGS_CLEAR_MASK;
}

/* clearRenderFlags: the toolkit is always A_eToolkit. Outputs the mask in the output register.
 * The saved registers are left untouched by the original; the scratch registers and the flags are clobbered. */
Next clearRenderFlags(void) {
    R2 = clear_render_flags();
    RETURN_TO_CALLER();
}

/* ── battle_render_startBlurEffect_804C43C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R5, R6, R7 };
}

typedef struct { u32 r2, r8, r9; } call_battle_render_setBlurAndAnimUpdate_804C478_result;
/* register form: generated wrapper: battle_render_setBlurAndAnimUpdate_804C478 has no typed C interface yet */
static inline call_battle_render_setBlurAndAnimUpdate_804C478_result call_battle_render_setBlurAndAnimUpdate_804C478(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_render_setBlurAndAnimUpdate_804C478);
    return (call_battle_render_setBlurAndAnimUpdate_804C478_result){ R2, R8, R9 };
}

/* Battle "blur" (afterimage) effect setup, used when a blur/ghost state starts.
 *
 * Original register behavior:
 *   - pushes r4-r7 and pops them at the end, so those registers are preserved;
 *   - r2/r8/r9 on exit are simply whatever battle_render_setBlurAndAnimUpdate
 *     left behind (its own outputs), which callers read after this returns.
 */

/* Does all of the work; r10 (toolkit pointer) is the only input the original
 * actually reads -- r5/r7 are only pushed/popped, never used before being
 * overwritten by the GFX queuer's results. */
static call_battle_render_setBlurAndAnimUpdate_804C478_result setup_battle_blur(Toolkit *toolkit)
{
    /* Queue an 8-word-aligned tile transfer: the effect's GFX at BlurEffectGFX
     * is sent to VRAM at 0x600CB00, 0x4C0 bytes. The queuer leaves the affected
     * object pointer in r5 (and r7) behind, which the rest of the code uses. */
    call_QueueEightWordAlignedGFXTransfer_result gfx =
        call_QueueEightWordAlignedGFXTransfer(A_BlurEffectGFX, 0x600CB00, 0x4C0);

    /* Reset the render info fade counter to its initial value. */
    RenderInfo *renderInfo = toolkit->RenderInfoPtr;
    renderInfo->DisplayControlBits = 0x1F82;

    /* Reset the blur state block: blend amount 0x3F, frame timer 0x17. */
    S200F3A0 *blurState = toolkit->Unk200f3a0_Ptr;
    blurState->Unk_09 = 0x3F;
    blurState->Unk_0a = 0x17;

    /* Mark the object the GFX queuer returned as being in blur state 4. */
    ST8(gfx.r5 + 0x10, 4);

    /* Run the blur/animation update on that same object (r10 still holds the
     * toolkit pointer, unchanged since entry). */
    return call_battle_render_setBlurAndAnimUpdate_804C478(gfx.r5, gfx.r7);
}

/* battle_render_startBlurEffect_804C43C(r5, r7, r10 = toolkit, lr) -> r2 r8 r9 (left by the anim update) */
Next battle_render_startBlurEffect_804C43C(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;  /* push {r4-r7} */
    call_battle_render_setBlurAndAnimUpdate_804C478_result res = setup_battle_blur(G(Toolkit, R10));
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;      /* pop {r4-r7} */
    R2 = res.r2, R8 = res.r8, R9 = res.r9;
    RETURN_TO_CALLER();
}

/* ── battle_render_setBlurAndAnimUpdate_804C478 ── */
/* Bit in the render-info control word that enables the blur/animation
 * redraw path for this frame (dword_804C4AC = 0x4800). */
#define RENDER_INFO_BLUR_FLAG 0x4800

/*
 * Sprite-draw callee loc_80024D8 has no generated wrapper, so drive it
 * directly through the guest registers: r0 = draw-packet address,
 * r1 = palette, r2 = layer, r3 = priority.  Its leftovers in r2/r8/r9
 * are this function's outputs, so nothing here may touch them afterwards.
 */
static void draw_sprite_packet(u32 packet, u32 palette, u32 layer, u32 priority)
{ /* register form: calls loc_80024D8, which has no typed C interface yet (noted by the tool) */
    R0 = packet;
    R1 = palette;
    R2 = layer;
    R3 = priority;
    GUEST_CALL(loc_80024D8);
}

/*
 * Turn on the blur/animation-update flag in the toolkit's render-info
 * control word, then submit one sprite draw: a 12-byte (x, y, z) packet
 * built on the guest stack, plus the sprite's palette, layer and priority.
 * The sprite's z is lowered by the blur object's +0xD byte, shifted into
 * the upper halfword (a fixed-point subpixel offset).
 *
 * blur_obj (r5)  – object whose +0xD byte subtracts from the z position
 * sprite   (r7)  – x/y/z at +0/+4/+8, palette at +0xC, layer +0x10, priority +0x11
 * toolkit  (r10) – toolkit, render-info pointer at oToolkit_RenderInfoPtr
 */
static void battle_render_setBlurAndAnimUpdate(u32 blur_obj, Rec_battle_render_setBlurAndAnimUpdate_sprite *sprite, Toolkit *toolkit)
{
    u16 *render_info;
    u32 x, y, z;
    u32 palette, layer, priority;

    /* Enable the blur + animation-update path in the render info. */
    render_info = G(u16, LD32((u32)(uintptr_t)toolkit + oToolkit_RenderInfoPtr));
    ST16((u32)(uintptr_t)render_info, LD16((u32)(uintptr_t)render_info) | RENDER_INFO_BLUR_FLAG);

    /* Gather the draw position; the blur byte subtracts from the high
     * halfword of z. */
    x = LD32((u32)(uintptr_t)sprite);
    y = LD32((u32)(uintptr_t)sprite + 4);
    z = LD32((u32)(uintptr_t)sprite + 8) - ((u32)LD8(blur_obj + 0xD) << 16);

    palette  = LD32((u32)(uintptr_t)sprite + 0xC);
    layer    = LD8((u32)(uintptr_t)sprite + 0x10);
    priority = LD8((u32)(uintptr_t)sprite + 0x11);

    /* register form: the 12-byte draw packet lives on the guest stack and
     * the callee receives its guest address (SP) as its first argument */
    SP -= 12;
    ST32(SP, x);
    ST32(SP + 4, y);
    ST32(SP + 8, z);
    draw_sprite_packet(SP, palette, layer, priority);
    SP += 12;
}

/* battle_render_setBlurAndAnimUpdate_804C478
 * (r5 = blur object, r7 = sprite, r10 = toolkit)
 * -> r2, r8, r9 are simply what the draw callee left behind. */
Next battle_render_setBlurAndAnimUpdate_804C478(void)
{
    battle_render_setBlurAndAnimUpdate(R5, G(Rec_battle_render_setBlurAndAnimUpdate_sprite, R7), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sub_804C510 ── */
/* Calls the handler selected by the byte at object+0x10 (the original reads that byte
 * as a raw offset into the table, not as a word index). The table at A_off_804C524
 * holds two Thumb routine addresses: sub_804C53C and drawFullscreenBackgroundTiles.
 * Results and the return address are left as the callee sets them. */

/* register form: calls a code address held in r0 (mov lr, pc; bx r0) */
static void call_handler_address(u32 handler) {
    GUEST_CALL_ADDR(handler);
}

static void run_object_handler(Rec_run_object_handler_object_2 *object) {
    u32 index = object->unk_10;
    u32 handler = off_804C524[index / sizeof(*off_804C524)];
    call_handler_address(handler);
}

/* sub_804C510(r5 = object) -> returns to caller; r0-r3 and lr are left by the handler */
Next sub_804C510(void) {
    run_object_handler(G(Rec_run_object_handler_object_2, R5));
    RETURN_TO_CALLER();
}

/* ── sub_804C52C ── */
/* Clear bit 0x800 in the render info flags halfword (toolkit->RenderInfoPtr).
 * Returns the new flags value and the render info pointer, which the original leaves in r0 and r1. */
#define RENDER_FLAG_0800 0x800

typedef struct {
    u32 flags;        /* new halfword value (r0) */
    u32 render_info;  /* render info pointer (r1) */
} RenderFlagResult;

static RenderFlagResult clear_render_flag_0800(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 flags = render_info->LCDControl & ~RENDER_FLAG_0800;
    render_info->LCDControl = flags;
    RenderFlagResult result = { flags, (uintptr_t)render_info };
    return result;
}

/* Clears bit 0x800 of the render info flags. r4-r7 are restored by the original's pop,
 * so the adapter does not write them. r2 keeps the 0x800 mask loaded from the literal pool. */
Next sub_804C52C(void) {
    RenderFlagResult result = clear_render_flag_0800();
    R0 = result.flags;
    R1 = result.render_info;
    R2 = RENDER_FLAG_0800;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_804C53C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_sub_804C53C;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_804C53C call_QueueEightWordAlignedGFXTransfer_sub_804C53C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_804C53C){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4; } call_SetDummyBGScrollCallbacks_result;
/* register form: generated wrapper: SetDummyBGScrollCallbacks has no typed C interface yet */
static inline call_SetDummyBGScrollCallbacks_result call_SetDummyBGScrollCallbacks_sub_804C53C(void) {
    GUEST_CALL(SetDummyBGScrollCallbacks);
    return (call_SetDummyBGScrollCallbacks_result){ R3, R4 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_LoadGFXAnim_result_sub_804C53C;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result_sub_804C53C call_LoadGFXAnim_sub_804C53C(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result_sub_804C53C){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_drawFullscreenBackgroundTiles_result;
/* register form: generated wrapper: drawFullscreenBackgroundTiles has no typed C interface yet */
static inline call_drawFullscreenBackgroundTiles_result call_drawFullscreenBackgroundTiles(u32 r3, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R3 = r3;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(drawFullscreenBackgroundTiles);
    return (call_drawFullscreenBackgroundTiles_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reads a word from a per-variant table. The byte at +0xC of the object selects the entry. */
static u32 variant_word(u32 table, Rec_variant_word_obj *obj)
{
    return LD32(table + (u32)obj->unk_0C);
}

/* Sets up the background tiles for one battle object: queues the tile graphics,
 * sets the render-info halfword, installs the BG scroll callbacks, loads two GFX
 * animations for variant 1, then draws the fullscreen background.
 * Parameters r6..r12 are passed through unchanged to the draw call. The callees
 * return their final register values, so those are tracked after each call. */
static void setup_background_tiles(u32 obj, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12)
{
    call_QueueEightWordAlignedGFXTransfer_result_sub_804C53C q;
    call_SetDummyBGScrollCallbacks_result scroll;
    call_LoadGFXAnim_result_sub_804C53C anim;
    u32 r3;

    /* Queue this variant's tile graphics to VRAM 0x0600CF40. */
    q = call_QueueEightWordAlignedGFXTransfer_sub_804C53C(variant_word(A_off_804C58C, G(Rec_variant_word_obj, obj)),
                                              0x600CF40,
                                              variant_word(A_byte_804C59C, G(Rec_variant_word_obj, obj)));
    obj = q.r5;
    r6 = q.r6;
    r7 = q.r7;

    /* Queue the fixed 0x20-byte block at 0x3001B00. */
    q = call_QueueEightWordAlignedGFXTransfer_sub_804C53C(variant_word(A_off_804C5A8, G(Rec_variant_word_obj, obj)),
                                              A_byte_3001B00,
                                              0x20);
    obj = q.r5;
    r6 = q.r6;
    r7 = q.r7;

    /* Set the halfword at +0xA of the toolkit's render info to 0x1F09. */
    eToolkit.RenderInfoPtr->DisplayControlBits = 0x1F09;

    scroll = call_SetDummyBGScrollCallbacks_sub_804C53C();
    r3 = scroll.r3;

    /* Variant 1 also loads two GFX animation scripts. */
    if (LD8(obj + 0xC) != 0) {
        anim = call_LoadGFXAnim_sub_804C53C(A_dword_804C4B0);
        r3 = anim.r3;
        obj = anim.r5;
        r6 = anim.r6;
        r7 = anim.r7;
        r8 = anim.r8;
        r9 = anim.r9;
        r11 = anim.r11;
        r12 = anim.r12;

        anim = call_LoadGFXAnim_sub_804C53C(A_dword_804C4E0);
        r3 = anim.r3;
        obj = anim.r5;
        r6 = anim.r6;
        r7 = anim.r7;
        r8 = anim.r8;
        r9 = anim.r9;
        r11 = anim.r11;
        r12 = anim.r12;
    }

    /* Mark the object's background as set up (state 4), then draw it. */
    ST8(obj + 0x10, 4);
    call_drawFullscreenBackgroundTiles(r3, obj, r6, r7, r8, r9, r11, r12);
}

/* sub_804C53C(r5 = object, r6..r12 = pass-through) -> flags and registers left by the draw call */
Next sub_804C53C(void) {
    setup_background_tiles(R5, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── drawFullscreenBackgroundTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result_drawFullscreenBackgroundTiles;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_drawFullscreenBackgroundTiles call_CopyBackgroundTiles_drawFullscreenBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_drawFullscreenBackgroundTiles){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draw the fullscreen background tilemap for the selected screen.
 * ctx is the caller's struct; the bytes at +0xC and +0xD pick the table entries.
 * The first handler runs with the render info flags marked dirty (bit 0x800). */

/* register form: the handler is a guest code address taken from a table, so it is called by
 * address with r0 = handler and r1 = table index, as the original sets them. */
static void call_table_handler_drawFullscreenBackgroundTiles(u32 handler, u32 index) {
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

/* register form: the first handler also takes r2 = 0x800 and r4 = render info pointer,
 * which the original sets just before its bx. */
static void call_first_handler(u32 handler, u32 index, u32 render_info) {
    R2 = 0x800;
    R4 = render_info;
    call_table_handler_drawFullscreenBackgroundTiles(handler, index);
}

static void draw_fullscreen_background_tiles(Rec_draw_fullscreen_background_tiles_ctx *ctx) {
    /* Mark the render info flags dirty (bit 0x800). */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = render_info->LCDControl | 0x800;

    /* First handler, selected by the byte at ctx+0xC. */
    u32 index_a = ctx->unk_0C;
    u32 handler_a = off_804C608[index_a / sizeof(*off_804C608)];
    call_first_handler(handler_a, index_a, (u32)(uintptr_t)render_info);

    /* Second handler, selected by the byte at ctx+0xD. */
    u32 index_b = ctx->unk_0D;
    u32 handler_b = off_804C614[index_b / sizeof(*off_804C614)];
    call_table_handler_drawFullscreenBackgroundTiles(handler_b, index_b);

    /* Draw the tilemap chosen by the byte at ctx+0xC into the 32x32 block at (0, 0). */
    u32 index_tiles = ctx->unk_0C;
    u32 tilemap = LD32(A_off_804C5FC + index_tiles);
    call_CopyBackgroundTiles_drawFullscreenBackgroundTiles(0, 0, 3, tilemap, 0x20, 0x20);
}

/* drawFullscreenBackgroundTiles: 0804C5C0-0804C624 THUMB, bn6f asm03_2.s:11093 */
Next drawFullscreenBackgroundTiles(void) {
    /* The original pushes and pops r4 and r5 around its work, so restore them on return. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_fullscreen_background_tiles(G(Rec_draw_fullscreen_background_tiles_ctx, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_804C624 ── */
/* Sine-driven offset and drift step for an animated object.
 * obj (r4): object whose wave offset (+0x18) and counter (+0x1A) are updated.
 * other (r5): object whose tracked value (+0x14) follows obj's +0x16 each frame. */
typedef struct {
    u32 result;      /* r0: final value, stored to obj+0x1A as a halfword */
    u32 minuend;     /* first operand of the final subtraction (for flags) */
    u32 subtrahend;  /* r1: clamped drift, also the second operand */
} SineDriftStep;

static SineDriftStep sine_drift_step(Rec_sine_drift_step_obj *obj, Rec_sine_drift_step_other *other) {
    SineDriftStep s;

    /* Wave offset: sine of the frame counter (bits 1..8 index the table), scaled down by 16. */
    u32 frame = LD16(eToolkit.CurFramePtr);
    s32 wave = (s32)(s16)math_sinTable[((frame & 0x1FE)) / sizeof(*math_sinTable)];
    obj->unk_18 = (u32)(wave >> 4);

    /* Drift: how far the tracked value fell since the last frame, never negative. */
    u32 previous = other->unk_14;
    u32 current = obj->unk_16;
    other->unk_14 = current;
    u32 drift = previous - current;
    if ((s32)drift < 0)
        drift = 0;

    /* Counter: move down by 2 each frame, then by the drift. */
    u32 value = (u32)obj->unk_1A - 2;
    s.minuend = value;
    s.subtrahend = drift;
    s.result = value - drift;
    obj->unk_1A = s.result;
    return s;
}

/* sub_804C624(r4 = obj, r5 = other, r10 = toolkit) -> r0 = result, r1 = drift, r3 = sine table */
Next sub_804C624(void) {
    SineDriftStep step = sine_drift_step(G(Rec_sine_drift_step_obj, R4), G(Rec_sine_drift_step_other, R5));
    R0 = step.result;
    R1 = step.subtrahend;
    R3 = A_math_sinTable;
    SET_FLAGS_CMP(step.minuend, step.subtrahend);
    RETURN_TO_CALLER();
}

/* ── sub_804C658 ── */
/* Shift an object's two 16-bit fields: field +0x1A moves back by 12 and
 * field +0x18 moves forward by 12. Returns the new +0x18 value, unwrapped
 * (the original leaves the sum in r0). */
static u32 shift_object_fields(Rec_shift_object_fields_obj *obj) {
    u16 field_1a = obj->unk_1A;
    obj->unk_1A = field_1a - 0xC;

    u32 field_18 = (u32)obj->unk_18 + 0xC;
    obj->unk_18 = field_18;
    return field_18;
}

/* sub_804C658(r4 = object) -> r0, nz, c, v set by the final add */
Next sub_804C658(void) {
    R0 = shift_object_fields(G(Rec_shift_object_fields_obj, R4));
    SET_FLAGS_ADD(R0 - 0xC, 0xC);   /* the last flag-setting op was add r0, #0xC on the old +0x18 value */
    RETURN_TO_CALLER();
}

/* ── sub_804C668 ── */
/* sub_804C668: a push {r4-r7,lr} immediately followed by pop {r4-r7,pc}.
 * The saved registers are restored unchanged and control returns to the caller,
 * so there is no work to do beyond the return itself. */
static void return_to_saved_context(void) {
    /* Nothing to do: r4-r7 keep their values and the caller's LR is the return address. */
}

/* sub_804C668(lr) -> returns to caller; r4-r7 preserved */
Next sub_804C668(void) {
    return_to_saved_context();
    RETURN_TO_CALLER();
}

/* ── sub_804C66C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_e_queuePacketEntry_result_sub_804C66C;
/* register form: generated wrapper: e_queuePacketEntry has no typed C interface yet */
static inline call_e_queuePacketEntry_result_sub_804C66C call_e_queuePacketEntry_sub_804C66C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(e_queuePacketEntry);
    return (call_e_queuePacketEntry_result_sub_804C66C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Passes the packet-table pointer (off_804C67C) and the caller's r5 to
 * e_queuePacketEntry. The callee leaves its results in r0-r3 and the flags;
 * nothing here changes them, and r4-r7 and lr are restored by the callee path. */
static void queue_packet_table_entry(u32 r5_value) {
    (void)call_e_queuePacketEntry_sub_804C66C(A_off_804C67C, r5_value);
}

/* sub_804C66C(r5, r10) -> forwards to e_queuePacketEntry; results pass through */
Next sub_804C66C(void) {
    queue_packet_table_entry(R5);
    RETURN_TO_CALLER();
}

/* ── e_queueHandshakeAndDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; Rec_e_queuePacketEntry_result_r5 *r5; u32 r6, r7; bool c, v; } call_e_queuePacketEntry_result;
/* register form: generated wrapper: e_queuePacketEntry has no typed C interface yet */
static inline call_e_queuePacketEntry_result call_e_queuePacketEntry(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(e_queuePacketEntry);
    return (call_e_queuePacketEntry_result){ R1, R2, R3, R4, G(Rec_e_queuePacketEntry_result_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_run_eStruct200a6a0_Callback_8002484_result;
/* register form: generated wrapper: run_eStruct200a6a0_Callback_8002484 has no typed C interface yet */
static inline call_run_eStruct200a6a0_Callback_8002484_result call_run_eStruct200a6a0_Callback_8002484(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(run_eStruct200a6a0_Callback_8002484);
    return (call_run_eStruct200a6a0_Callback_8002484_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* e_queueHandshakeAndDispatch (0804C694): queue a handshake packet, then, unless
 * the pending byte at +0xD of the caller's structure is set, run the dispatch callback.
 * r0 is the pending byte when it is set, otherwise the callback's r0.
 * The flags come from the original's last flag-setting instruction: the tst of the
 * pending byte (nonzero, so N=0 and Z=0), or the callback's N and Z.
 * C and V are left by the last wrapper call, as in the original. */

typedef struct {
    u32 r0;
    u32 flag_word;   /* for SET_FLAGS_NZ: bit 31 gives N, zero gives Z */
} handshake_dispatch_result;

/* Builds a value whose SET_FLAGS_NZ gives the requested Z and N. */
static u32 flags_word_from_zn(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1u;
}

static handshake_dispatch_result queue_handshake_and_dispatch(u32 r5) {
    handshake_dispatch_result out;

    /* Queue the handshake packet. The callee changes r4-r7, and the rest of the
     * routine works from those returned values, so use them. */
    call_e_queuePacketEntry_result queued = call_e_queuePacketEntry(A_off_804C6AC, r5);

    /* Pending-dispatch byte in the caller's structure (+0xD). */
    u32 pending = queued.r5->unk_0D;
    if (pending != 0) {
        /* tst of a nonzero byte: N=0, Z=0 */
        out.r0 = pending;
        out.flag_word = pending;
        return out;
    }

    /* Nothing pending: run the dispatch callback with the registers the queue call left. */
    call_run_eStruct200a6a0_Callback_8002484_result cb =
        call_run_eStruct200a6a0_Callback_8002484(queued.r4, queued.r6, queued.r7);
    out.r0 = cb.r0;
    out.flag_word = flags_word_from_zn(cb.z, cb.n);
    return out;
}

/* e_queueHandshakeAndDispatch(r5, r4, r6, r7, r10) -> r0 and flags */
Next e_queueHandshakeAndDispatch(void) {
    handshake_dispatch_result res = queue_handshake_and_dispatch(R5);
    R0 = res.r0;
    SET_FLAGS_NZ(res.flag_word);
    RETURN_TO_CALLER();
}

/* ── e_queuePacketEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_zeroFill_e2009740_result;
/* register form: generated wrapper: zeroFill_e2009740 has no typed C interface yet */
static inline call_zeroFill_e2009740_result call_zeroFill_e2009740_e_queuePacketEntry(void) {
    GUEST_CALL(zeroFill_e2009740);
    return (call_zeroFill_e2009740_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define PACKET_HEADER_0      0x48
#define PACKET_HEADER_1      0x37
#define PACKET_STREAM_LENGTH 0x40

/* Fields of the sender state (r5) */
#define SENDER_TABLE_OFFSET 0x0C  /* u8: byte offset of the current stream in the pointer table */
#define SENDER_PHASE        0x0D  /* u8: cleared when the stream is finished */
#define SENDER_PACKET_INDEX 0x18  /* u32: packets queued so far */

/* Two operands whose ADDS produces a given set of condition flags. */
typedef struct {
    u32 lhs, rhs;
} FlagOperands_e_queuePacketEntry;

typedef struct {
    u32 r0, r1, r2, r3;
    FlagOperands_e_queuePacketEntry flags;
} QueuePacketResult;

/* Operands for SET_FLAGS_ADD that reproduce the flags a callee left behind. */
static FlagOperands_e_queuePacketEntry operands_for_flags_e_queuePacketEntry(bool n, bool z, bool c, bool v) {
    if (z) {
        if (c && v)
            return (FlagOperands_e_queuePacketEntry){ 0x80000000u, 0x80000000u };
        if (c)
            return (FlagOperands_e_queuePacketEntry){ 1, 0xFFFFFFFFu };
        return (FlagOperands_e_queuePacketEntry){ 0, 0 };
    }
    if (n) {
        if (v)
            return (FlagOperands_e_queuePacketEntry){ 0x7FFFFFFFu, 1 };
        if (c)
            return (FlagOperands_e_queuePacketEntry){ 0xFFFFFFFFu, 0xFFFFFFFFu };
        return (FlagOperands_e_queuePacketEntry){ 0xFFFFFFFFu, 0 };
    }
    if (c && v)
        return (FlagOperands_e_queuePacketEntry){ 0x80000000u, 0x80000001u };
    if (c)
        return (FlagOperands_e_queuePacketEntry){ 2, 0xFFFFFFFFu };
    return (FlagOperands_e_queuePacketEntry){ 1, 0 };
}

/* Build the next 4-byte packet: a fixed header followed by two bytes of the
 * current stream. After the last packet, reset the sender and clear the buffer. */
static QueuePacketResult queue_packet_entry(u32 streamTable, Rec_queue_packet_entry_sender *sender) {
    u32 byteOffset = (sender->unk_18 >> 3) << 1;
    u32 tableOffset = sender->unk_0C;
    u32 source = LD32(streamTable + tableOffset) + byteOffset;
    S2009740 *packet = eToolkit.Unk2009740_Ptr;

    packet->Unk_00 = PACKET_HEADER_0;
    packet->Unk_01 = PACKET_HEADER_1;
    packet->Unk_02 = LD8(source);
    packet->Unk_03 = LD8(source + 1);

    u32 count = sender->unk_18 + 1;
    sender->unk_18 = count;

    if ((s32)count < PACKET_STREAM_LENGTH) {
        /* Adding -0x40 gives the same flags as comparing with 0x40. */
        FlagOperands_e_queuePacketEntry compare = { count, (u32)-PACKET_STREAM_LENGTH };
        return (QueuePacketResult){ count, (u32)(uintptr_t)packet, source, tableOffset, compare };
    }

    sender->unk_18 = 0;
    sender->unk_0D = 0;
    call_zeroFill_e2009740_result fill = call_zeroFill_e2009740_e_queuePacketEntry();
    /* The fill preserves r3, so it still holds the table offset. */
    return (QueuePacketResult){ fill.r0, fill.r1, fill.r2, tableOffset,
                                operands_for_flags_e_queuePacketEntry(fill.n, fill.z, fill.c, fill.v) };
}

/* e_queuePacketEntry(r0 = stream pointer table, r5 = sender state) -> r0-r3, flags */
Next e_queuePacketEntry(void) {
    QueuePacketResult result = queue_packet_entry(R0, G(Rec_queue_packet_entry_sender, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flags.lhs, result.flags.rhs);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStepHandler_804C700 ── */
/* Battle-start step dispatcher: the battle object at r5 carries a step counter
 * at offset 0x10, and this routine jumps to the matching handler from the
 * table at off_804C714 (battle_setupBackgroundGfx for step 0,
 * battleObject_initBattleFieldTilesAndSfxTimer_804C770 for step 1),
 * passing it the step number in r1 and its own table entry in r0.
 * Everything the callers see afterwards (r2, r8-r12) is left by the handler. */

/* register form: the handler must run with live guest registers — r0/r1 are
 * its incoming arguments, and its writes to r2/r8-r12 are the caller-visible
 * results of battle_dispatchStepHandler_804C700, so they must land in the real registers. */
static u32 call_step_handler(u32 handler, u32 step) {
    R0 = handler;
    R1 = step;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* r5 = battle object pointer; dispatch on its step byte. */
static void battle_step_dispatch(Rec_battle_step_dispatch_battleObj *battleObj) {
    u32 step = battleObj->unk_10;
    u32 handler = off_804C714[step / sizeof(*off_804C714)];
    call_step_handler(handler, step);
}

Next battle_dispatchStepHandler_804C700(void) {
    battle_step_dispatch(G(Rec_battle_step_dispatch_battleObj, R5));
    RETURN_TO_CALLER();
}

/* ── renderInfoClearFlag11 ── */
/* Clears the 0x800 render flag in the halfword that the render-info block points to.
 * The original leaves r1 = render-info pointer, r0 = new flag halfword, r2 = 0x800.
 * r4 is only borrowed for the toolkit pointer and is restored, so the adapter never writes it. */
#define RENDER_FLAG_11 0x800

typedef struct {
    RenderInfo *info_ptr;
    u32 flags;
} RenderInfoClearResult;

static RenderInfoClearResult clear_render_info_flag11(void) {
    RenderInfoClearResult result;
    result.info_ptr = eToolkit.RenderInfoPtr;
    result.flags = result.info_ptr->LCDControl & ~RENDER_FLAG_11;
    result.info_ptr->LCDControl = result.flags;
    return result;
}

/* renderInfoClearFlag11: r10 = toolkit (implicit). Outputs r0, r1, r2 and the N/Z flags.
 * r4-r7 are preserved and not touched here. */
Next renderInfoClearFlag11(void) {
    RenderInfoClearResult result = clear_render_info_flag11();
    R0 = result.flags;
    R1 = (u32)(uintptr_t)result.info_ptr;
    R2 = RENDER_FLAG_11;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setupBackgroundGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battle_setupBackgroundGfx;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_setupBackgroundGfx call_QueueEightWordAlignedGFXTransfer_battle_setupBackgroundGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_setupBackgroundGfx){ R3, R4, R5, R6, R7 };
}

Rec_sub_804C844_impl_obj *sub_804C844_impl(Rec_sub_804C844_impl_obj *obj);
/* generated wrapper: battle_initBackgroundCountdown_804C844 calls its typed function sub_804C844_impl directly (C values, no guest registers) */
static inline Rec_sub_804C844_impl_obj *call_sub_804C844(Rec_sub_804C844_impl_obj *obj) {
    return sub_804C844_impl(obj);
}

typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result;
/* register form: generated wrapper: battleObject_initBattleFieldTilesAndSfxTimer_804C770 has no typed C interface yet */
static inline call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result call_battleObject_initBattleFieldTilesAndSfxTimer_804C770(Rec_sub_804C844_impl_obj *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_initBattleFieldTilesAndSfxTimer_804C770);
    return (call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result){ R2, R8, R9, R10, R11, R12 };
}

/* battle_setupBackgroundGfx: queue the battle background GFX transfers, program
 * the render-info blend word, advance the battle state one setup step, and
 * initialise the battlefield tiles/SFX timer.
 *
 * r5 = battle state object, r10 = toolkit.
 * Outputs r2 r8 r9 r10 r11 r12 are exactly what
 * battleObject_initBattleFieldTilesAndSfxTimer_804C770 leaves behind, so they
 * are passed straight through from its wrapper. */

static call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result
setup_background_gfx(u32 battleState, Toolkit *toolkit) {
    /* Battle background tiles: 0x80 bytes of ROM GFX into VRAM at 0x0600CF40. */
    call_QueueEightWordAlignedGFXTransfer_battle_setupBackgroundGfx(A_battleBackgroundTileGfx_86A2C00, 0x600CF40, 0x80);

    /* 32-byte companion block (palette data) from ROM into the IWRAM buffer. */
    call_QueueEightWordAlignedGFXTransfer_battle_setupBackgroundGfx(A_battleBackgroundPalette_86A2BE0, A_byte_3001B00, 0x20);

    /* Fixed blend control word into the render info halfword at +0xA. */
    RenderInfo *renderInfo = toolkit->RenderInfoPtr;
    renderInfo->DisplayControlBits = 0x1F09;

    /* Update the battle state, then record setup step 4 in it at +0x10. */
    battleState = (u32)(uintptr_t)call_sub_804C844(G(Rec_sub_804C844_impl_obj, battleState));
    ST8(battleState + 0x10, 4);

    /* Bring up the battlefield tiles and reset the SFX timer; its register
     * results (r2, r8-r12) are this function's outputs. */
    return call_battleObject_initBattleFieldTilesAndSfxTimer_804C770(G(Rec_sub_804C844_impl_obj, battleState));
}

/* battle_setupBackgroundGfx(r5 = battle state, r10 = toolkit)
 *   -> r2 r8 r9 r10 r11 r12 */
Next battle_setupBackgroundGfx(void) {
    call_battleObject_initBattleFieldTilesAndSfxTimer_804C770_result out =
        setup_background_gfx(R5, G(Toolkit, R10));
    R2 = out.r2;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBattleFieldTilesAndSfxTimer_804C770 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10; } call_sub_804C818_result;
/* register form: generated wrapper: object_periodicSoundTimerTick_804C818 has no typed C interface yet */
static inline call_sub_804C818_result call_sub_804C818(Rec_sub_804C844_impl_obj *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_periodicSoundTimerTick_804C818);
    return (call_sub_804C818_result){ R10 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result_battleObject_initBattleFieldTilesAndSfxTimer_804C770;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battleObject_initBattleFieldTilesAndSfxTimer_804C770 call_CopyBackgroundTiles_battleObject_initBattleFieldTilesAndSfxTimer_804C770(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battleObject_initBattleFieldTilesAndSfxTimer_804C770){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 r2, r8, r9, r10, r11, r12;
} BattleFieldInitResult;

/* register form: indirect call through jump table (mov lr, pc; bx r0).
 * No typed wrapper exists for the three possible field-layout targets;
 * they take R0–R5 as arguments and write R8/R9/R11/R12 as side-effects. */
static void dispatch_field_layout(u32 target, u32 type_byte, u32 render_info, u32 battle_obj,
                                  u32 *r8, u32 *r9, u32 *r11, u32 *r12) {
    R0 = target;
    R1 = type_byte;
    R2 = 0x800;
    R4 = render_info;
    R5 = battle_obj;
    GUEST_CALL_ADDR(target);
    *r8  = R8;
    *r9  = R9;
    *r11 = R11;
    *r12 = R12;
}

/* Adjust the render-info tile-mode flag and scroll window, dispatch the per-type
 * stage tile layout through a jump table, compute the next-frame toolkit pointer,
 * and upload the 32x32 background tile block for the active stage. */
static BattleFieldInitResult init_battle_field_tiles(u32 battle_obj, Toolkit *toolkit) {
    /* register form: r4/r5 are preserved by the original (push/pop);
     * GUEST_CALL_ADDR and call_CopyBackgroundTiles_battleObject_initBattleFieldTilesAndSfxTimer_804C770 clobber them. */
    u32 saved_r4 = R4, saved_r5 = R5;

    Rec_init_battle_field_tiles_render_info *render_info = G(Rec_init_battle_field_tiles_render_info, LD32((u32)(uintptr_t)toolkit + oToolkit_RenderInfoPtr));

    /* Enable tile-rendering mode: set bit 11 of the render flags */
    ST16((u32)(uintptr_t)render_info, LD16((u32)(uintptr_t)render_info) | 0x800);

    /* Shift the battle-field scroll window: Y -= 12 px, X += 12 px */
    ST16((u32)(uintptr_t)render_info + 0x1A, LD16((u32)(uintptr_t)render_info + 0x1A) - 0xC);
    ST16((u32)(uintptr_t)render_info + 0x18, LD16((u32)(uintptr_t)render_info + 0x18) + 0xC);

    /* Jump-table dispatch: build the stage-specific tile layout */
    u32 type = LD8(battle_obj + 0xD);
    u32 target = LD32(A_off_804C7B4 + type);
    u32 r8, r9, r11, r12;
    dispatch_field_layout(target, type, (u32)(uintptr_t)render_info, battle_obj, &r8, &r9, &r11, &r12);

    /* Compute the toolkit pointer used on the next render frame */
    u32 new_r10 = call_sub_804C818(G(Rec_sub_804C844_impl_obj, battle_obj)).r10;

    /* Upload the 32x32 tile block (index 3) from the stage tile table */
    call_CopyBackgroundTiles_result_battleObject_initBattleFieldTilesAndSfxTimer_804C770 bg =
        call_CopyBackgroundTiles_battleObject_initBattleFieldTilesAndSfxTimer_804C770(0, 0, 3, A_battleFieldTilemap_86A2C80, 0x20, 0x20);

    /* Restore preserved registers before returning to the caller */
    R4 = saved_r4;
    R5 = saved_r5;

    return (BattleFieldInitResult){ bg.r2, r8, r9, new_r10, r11, r12 };
}

/* battleObject_initBattleFieldTilesAndSfxTimer_804C770(r5 = battle_obj, r10 = toolkit)
 * -> r2, r8, r9, r10, r11, r12 */
Next battleObject_initBattleFieldTilesAndSfxTimer_804C770(void) {
    BattleFieldInitResult res = init_battle_field_tiles(R5, G(Toolkit, R10));
    R2  = res.r2;
    R8  = res.r8;
    R9  = res.r9;
    R10 = res.r10;
    R11 = res.r11;
    R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── stub_doNothing_804C7C4 ── */
/* stub_doNothing_804C7C4 is an empty routine. It saves and restores the
 * callee-saved registers, so it changes nothing and simply returns to its
 * caller. It exists in the ROM only as a placeholder that other code can
 * call. Its one value passes through unchanged. */

static u32 stub_passthrough(u32 passthrough_value) {
    /* Nothing happens; the value is returned exactly as it arrived. */
    return passthrough_value;
}

/* stub_doNothing_804C7C4() -> passthrough value (unchanged) */
Next stub_doNothing_804C7C4(void) {
    R5 = stub_passthrough(R5);
    RETURN_TO_CALLER();
}

/* ── sub_804C7C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_e_queuePacketEntry_result_sub_804C7C8;
/* register form: generated wrapper: e_queuePacketEntry has no typed C interface yet */
static inline call_e_queuePacketEntry_result_sub_804C7C8 call_e_queuePacketEntry_sub_804C7C8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(e_queuePacketEntry);
    return (call_e_queuePacketEntry_result_sub_804C7C8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Passes r5 to e_queuePacketEntry with the table pointer at off_804C7D8 (bn6f asm03_2.s:11418).
 * The callee leaves its results in r0-r3 and the flags, and nothing here changes them. */
static void queue_packet_from_table(u32 packet_arg) {
    call_e_queuePacketEntry_sub_804C7C8(A_off_804C7D8, packet_arg);
}

/* sub_804C7C8: r5 is the argument. r0-r3 and the flags are the results of e_queuePacketEntry. */
Next sub_804C7C8(void) {
    queue_packet_from_table(R5);
    RETURN_TO_CALLER();
}

/* ── sub_804C7EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_e_queuePacketEntry_result_sub_804C7EC;
/* register form: generated wrapper: e_queuePacketEntry has no typed C interface yet */
static inline call_e_queuePacketEntry_result_sub_804C7EC call_e_queuePacketEntry_sub_804C7EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(e_queuePacketEntry);
    return (call_e_queuePacketEntry_result_sub_804C7EC){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_run_eStruct200a6a0_Callback_8002484_result_sub_804C7EC;
/* register form: generated wrapper: run_eStruct200a6a0_Callback_8002484 has no typed C interface yet */
static inline call_run_eStruct200a6a0_Callback_8002484_result_sub_804C7EC call_run_eStruct200a6a0_Callback_8002484_sub_804C7EC(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(run_eStruct200a6a0_Callback_8002484);
    return (call_run_eStruct200a6a0_Callback_8002484_result_sub_804C7EC){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_804C7EC: queue the packet at off_804C804. If the byte at r5+0xD is nonzero, return it.
 * Otherwise run the eStruct200a6a0 callback and return its r0.
 * The original sets N/Z from the byte (tst r0, r0) on the first path and keeps the callee's
 * N/Z on the second. nz_source carries that N/Z pattern for SET_FLAGS_NZ in the adapter:
 *   0x80000000 -> N=1, Z=0;  0 -> N=0, Z=1;  1 -> N=0, Z=0.
 * A logical N/Z set leaves C and V alone, so the callee's C/V stay as the original leaves them. */
typedef struct {
    u32 r0;
    u32 nz_source;
} PacketResult;

static PacketResult queue_packet_then_callback(u32 r4, Rec_queue_packet_entry_sender *r5, u32 r6, u32 r7) {
    PacketResult out;

    call_e_queuePacketEntry_sub_804C7EC(A_off_804C804, (u32)(uintptr_t)r5);

    u32 pending_flag = r5->unk_0D;
    if (pending_flag != 0) {
        /* tst r0, r0 with a nonzero byte: Z=0, N=0 */
        out.r0 = pending_flag;
        out.nz_source = pending_flag;
        return out;
    }

    call_run_eStruct200a6a0_Callback_8002484_result_sub_804C7EC cb =
        call_run_eStruct200a6a0_Callback_8002484_sub_804C7EC(r4, r6, r7);
    out.r0 = cb.r0;
    if (cb.n)
        out.nz_source = 0x80000000u;
    else if (cb.z)
        out.nz_source = 0u;
    else
        out.nz_source = 1u;
    return out;
}

/* sub_804C7EC(r4, r5, r6, r7, r10) -> r0, nz */
Next sub_804C7EC(void) {
    PacketResult result = queue_packet_then_callback(R4, G(Rec_queue_packet_entry_sender, R5), R6, R7);
    R0 = result.r0;
    SET_FLAGS_NZ(result.nz_source);
    RETURN_TO_CALLER();
}

/* ── object_periodicSoundTimerTick_804C818 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
typedef struct { u32 result; u32 shifted; } call_GetRNG_result;
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline call_GetRNG_result call_GetRNG(void) {
    RngStep result = advance_rng_GetRNG();
    return (call_GetRNG_result){ result.result, result.shifted };
}

typedef struct { u32 r10; } call_PlaySoundEffect_result_sub_804C818;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_804C818 call_PlaySoundEffect_sub_804C818(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_804C818){ R10 };
}

/* Countdown tick for an object's action delay at [obj+0x14]. While the timer
 * is still positive (signed) before decrementing, store it minus one and stop.
 * Once it expires, roll a fresh delay of 300..555 frames (GetRNG & 0xFF, plus
 * 0x12C) and, if the sound table entry selected by this object's type byte at
 * [obj+0xE] is non-zero, play that sound effect.
 *
 * Returns the r10 value the original leaves: entry r10 untouched, or the r10
 * PlaySoundEffect produces when it runs. Note that r2 passed to
 * PlaySoundEffect is whatever GetRNG left there, not the value on entry. */
static u32 timer_tick(Rec_sub_804C844_impl_obj *obj_addr, u32 r10_in) {
    Rec_timer_tick_obj *obj = G(Rec_timer_tick_obj, obj_addr);
    s32 timer = (s32)obj->unk_14;
    if (timer > 0) {
        obj->unk_14 = timer - 1;
        return r10_in;
    }

    /* Delay expired: pick a new wait time and maybe play the object's sound. */
    call_GetRNG_result rng = call_GetRNG();
    obj->unk_14 = (rng.result & 0xFF) + 0x12C;

    u32 sound_id = LD16(A_byte_804C858 + (u32)obj->unk_0E);
    if (sound_id != 0)
        return call_PlaySoundEffect_sub_804C818(sound_id, rng.shifted).r10;

    return r10_in;
}

/* object_periodicSoundTimerTick_804C818(r5 = object) -> r10 */
Next object_periodicSoundTimerTick_804C818(void) {
    R10 = timer_tick(G(Rec_sub_804C844_impl_obj, R5), R10);
    RETURN_TO_CALLER();
}

/* ── battle_initBackgroundCountdown_804C844 ── */
/* Starting value for the background countdown field. */
enum { BACKGROUND_COUNTDOWN_START = 0x10 };

/* Starts the background countdown on the given object and returns the object unchanged.
 * (The data words following the routine are tables used by other code.) */
Rec_sub_804C844_impl_obj *sub_804C844_impl(Rec_sub_804C844_impl_obj *obj) {
    obj->unk_14 = BACKGROUND_COUNTDOWN_START;
    return obj;
}

Next battle_initBackgroundCountdown_804C844(void) {
    R5 = (u32)(uintptr_t)sub_804C844_impl(G(Rec_sub_804C844_impl_obj, R5));
    RETURN_TO_CALLER();
}

/* ── bgEffect_tickFullScreenBackground_804CA90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ CARRY_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result){ R0, R1, R2, R3 };
}

#define BG_PARAMS_SIZE          0x28
#define BG_PARAMS_MODE          0x18   /* 1: take the position from the overworld player */
#define BG_PARAMS_X             0x18   /* in the stack copy, overwritten with the player's X */
#define BG_PARAMS_Y             0x1C
#define BG_PARAMS_Z             0x20
#define BG_MODE_FOLLOW_PLAYER   1
#define BG_SAVED_REGS_SIZE      0x14   /* stack space of the original's push {r4-r7,lr} */

/* Run one step handler of the background effect.
 * The handler takes its parameter block in r7. */
static void call_background_handler(u32 handler, u32 tableOffset, u32 params) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = tableOffset;
    R7 = params;
    GUEST_CALL_ADDR(handler);
}

/* Pick the object's background parameter block and run its current step
 * (set up, show, or nothing). A player-following block is first copied to the
 * stack and given the overworld player's position. */
/* register form: the stack copy's guest address is passed to the handler in r7,
 * the handler may change r4-r7, and it may pass the flags through to the caller */
static void update_full_screen_background(Rec_update_full_screen_background_object *object) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    SP -= BG_SAVED_REGS_SIZE + BG_PARAMS_SIZE;

    Rec_byte_804C860 *params = G(Rec_byte_804C860, A_byte_804C860 + LD8((u32)(uintptr_t)object + 0xC) * BG_PARAMS_SIZE);
    u32 mode = LD32((u32)(uintptr_t)params + BG_PARAMS_MODE);

    if (mode == BG_MODE_FOLLOW_PLAYER) {
        call_CopyWords((u32)(uintptr_t)params, SP, BG_PARAMS_SIZE);
        params = G(Rec_byte_804C860, SP);

        call_ReadOWPlayerObjectCoords_result player = call_ReadOWPlayerObjectCoords();
        ST32((u32)(uintptr_t)params + BG_PARAMS_X, player.r0);
        ST32((u32)(uintptr_t)params + BG_PARAMS_Y, player.r1);

        /* the block's Z is an offset from the player's Z */
        u32 zOffset = LD32((u32)(uintptr_t)params + BG_PARAMS_Z);
        ST32((u32)(uintptr_t)params + BG_PARAMS_Z, zOffset + player.r2);
        SET_FLAGS_ADD(zOffset, player.r2);
    } else {
        SET_FLAGS_CMP(mode, BG_MODE_FOLLOW_PLAYER);
    }

    u32 step = LD8((u32)(uintptr_t)object + 0x10);   /* byte offset into the handler table */
    call_background_handler(LD32(A_off_804CAD0 + step), step, (u32)(uintptr_t)params);

    SP += BG_SAVED_REGS_SIZE + BG_PARAMS_SIZE;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* bgEffect_tickFullScreenBackground_804CA90(r5 = background effect object) */
Next bgEffect_tickFullScreenBackground_804CA90(void) {
    update_full_screen_background(G(Rec_update_full_screen_background_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_loadCurrentMap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: zeroFill_e2009740 has no typed C interface yet */
static inline void call_zeroFill_e2009740_ow_loadCurrentMap(void) {
    GUEST_CALL(zeroFill_e2009740);
}

typedef struct {
    u32 map_entry;  /* the byte entry fetched for the map */
    bool c, v;
} call_map_lookupMapIdByGroupAndNumber_8001708_result;
/* register form: generated wrapper: map_lookupMapIdByGroupAndNumber_8001708 has no typed C interface yet */
static inline call_map_lookupMapIdByGroupAndNumber_8001708_result call_map_lookupMapIdByGroupAndNumber_8001708(u32 map_group, u32 map_number) {
    R0 = map_group;
    R1 = map_number;
    GUEST_CALL(map_lookupMapIdByGroupAndNumber_8001708);
    return (call_map_lookupMapIdByGroupAndNumber_8001708_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bits of the DISPCNT shadow (first halfword of RenderInfo) turned off for a map load. */
#define MAP_LOAD_DISPCNT_OFF 0x2800 /* BG3 and window 0 */

/* Run the map setup routine (sub_8006A5C) through its code address, with the render info
 * and the cleared-bits mask as its arguments. Returns the routine's result. */
static u32 call_map_load_routine(u32 target, u32 render_info, u32 mask) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = target;
    R1 = render_info;
    R2 = mask;
    GUEST_CALL_ADDR(target);
    return R0;
}

/* Load the overworld map named by the game state's map group and number.
 * Returns the value the map setup routine leaves as its result. The mask stays
 * as the routine call left it, so the adapter does not write the second output. */
static u32 load_current_map(void) {
    call_zeroFill_e2009740_ow_loadCurrentMap();

    GameState *game_state = eToolkit.GameStatePtr;
    u8 map_group = game_state->MapGroup;
    u8 map_number = game_state->MapNumber;
    call_map_lookupMapIdByGroupAndNumber_8001708(map_group, map_number);

    /* Hide BG3 and window 0 before running the load routine */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u16 dispcnt = render_info->LCDControl;
    render_info->LCDControl = dispcnt & ~MAP_LOAD_DISPCNT_OFF;

    return call_map_load_routine(A_sub_8006A5C + 1, (uintptr_t)render_info, MAP_LOAD_DISPCNT_OFF);
}

/* ow_loadCurrentMap: load the overworld map of the current game state */
Next ow_loadCurrentMap(void) {
    R0 = load_current_map();
    RETURN_TO_CALLER();
}

/* ── t3_setupFullScreenBattleBackground ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_t3_setupFullScreenBattleBackground;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_t3_setupFullScreenBattleBackground call_QueueEightWordAlignedGFXTransfer_t3_setupFullScreenBattleBackground(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_t3_setupFullScreenBattleBackground){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r12; bool z, n, c, v; } call_t3_showFullScreenBackground_result;
/* register form: generated wrapper: t3_showFullScreenBackground has no typed C interface yet */
static inline call_t3_showFullScreenBackground_result call_t3_showFullScreenBackground(u32 r5) {
    R5 = r5;
    GUEST_CALL(t3_showFullScreenBackground);
    return (call_t3_showFullScreenBackground_result){ R0, R1, R2, R3, R8, R9, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Call chatbox_initWindowReqAndEnqueue through its code address, as the original does. */
static void init_chatbox_window(u32 request) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = request;
    R1 = A_chatbox_initWindowReqAndEnqueue + 1;
    GUEST_CALL_ADDR(A_chatbox_initWindowReqAndEnqueue + 1);
}

/* Set up the full-screen battle background: load its tiles and palette, point a background
 * layer at it with no scroll, open the chatbox window and show the picture.
 *   state:       the screen's state block (+0xD palette number, +0x10 next step)
 *   chatbox_arg: passed on to the chatbox window request
 *   toolkit:     the game's toolkit pointer table */
static void setup_full_screen_battle_background(Rec_setup_full_screen_battle_background_state *state, u32 chatbox_arg, Toolkit *toolkit) {
    call_QueueEightWordAlignedGFXTransfer_t3_setupFullScreenBattleBackground(A_byte_86A34C0, 0x600CFE0, 0x20);

    /* one 32-byte palette per background variant */
    u32 palette_index = state->unk_0D;
    call_QueueEightWordAlignedGFXTransfer_t3_setupFullScreenBattleBackground(A_fullScreenBattleBgPalette_86A3480 + (palette_index << 5),
                                          A_byte_3001B00, 0x20);

    RenderInfo *render_info = toolkit->RenderInfoPtr;
    render_info->DisplayControlBits = 0x1F09;   /* background control value */
    render_info->BG3ScrollY = 0;       /* reset the layer's scroll position */
    render_info->BG2ScrollX = 0;

    init_chatbox_window(chatbox_arg);

    state->unk_10 = 4;              /* advance to step 4 */
    call_t3_showFullScreenBackground((u32)(uintptr_t)state);
}

/* t3_setupFullScreenBattleBackground(r5 = state, r7 = chatbox argument, r10 = toolkit).
 * The output registers and flags are those left by t3_showFullScreenBackground. */
Next t3_setupFullScreenBattleBackground(void) {
    setup_full_screen_battle_background(G(Rec_setup_full_screen_battle_background_state, R5), R7, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── t3_showFullScreenBackground ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_CopyBackgroundTiles_result_t3_showFullScreenBackground;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_t3_showFullScreenBackground call_CopyBackgroundTiles_t3_showFullScreenBackground(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_t3_showFullScreenBackground){ R4, R6, R7 };
}

#define DISPCNT_SHOW_BG3_AND_WIN0 0x2800
#define MARKER_ARRIVED_STATE      8

typedef struct {
    u32 r0;       /* value left in r0 */
    u32 nz_value; /* value the N/Z flags reflect on exit */
} FullScreenBgResult;

typedef struct {
    u32 r0;
    bool zero;
} MarkerProjResult;

/* ow_updateMarkerProj, called through its address with the object in r5. */
static MarkerProjResult update_marker_projection(u32 address, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    MarkerProjResult result;

    R0 = address;
    R5 = object;
    GUEST_CALL_ADDR(address);
    result.r0 = R0;
    result.zero = ZERO_FLAG();
    return result;
}

/* Turn on the full-screen background layer and draw its 30x20 tilemap, then update the marker
 * projection. If that reports a non-zero result, advance the object to state 8. */
static FullScreenBgResult show_full_screen_background(Toolkit *toolkit, Rec_setup_full_screen_battle_background_state *object) {
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    render_info->LCDControl = render_info->LCDControl | DISPCNT_SHOW_BG3_AND_WIN0;

    /* x 0, y 0, screen block 3, 30x20 tiles (one full screen) */
    call_CopyBackgroundTiles_t3_showFullScreenBackground(0, 0, 3, A_FullScreenBackgroundTilemap, 30, 20);

    MarkerProjResult marker = update_marker_projection(A_ow_updateMarkerProj + 1, (u32)(uintptr_t)object);
    if (marker.zero)
        return (FullScreenBgResult){ marker.r0, 0 };

    object->unk_10 = MARKER_ARRIVED_STATE;
    return (FullScreenBgResult){ MARKER_ARRIVED_STATE, MARKER_ARRIVED_STATE };
}

/* t3_showFullScreenBackground(r5 = object, r10 = toolkit) -> r0, flags */
Next t3_showFullScreenBackground(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    FullScreenBgResult result = show_full_screen_background(G(Toolkit, R10), G(Rec_setup_full_screen_battle_background_state, R5));
    R0 = result.r0;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── nullsub_804CBA0 ── */
/* Empty hook: does nothing in the original game (it only saves and restores registers). */
static void empty_hook(void) {
}

/* nullsub_804CBA0() -> nothing; r4-r7 are left as the caller had them. */
Next nullsub_804CBA0(void) {
    empty_hook();
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchBeastOutAction_804CBA4 ── */
/* Dispatches a beast-out action through a per-stage handler table.
 * The stage index is the byte at battle object + 0x10, used as a byte offset
 * into the table at A_off_804CBB8. Each entry is a Thumb code address.
 * The handler runs with the battle object still in r5. */
static void call_guest_addr_battleObject_dispatchBeastOutAction_804CBA4(u32 address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(address);
}

static void battleObject_dispatchBeastOutAction(Rec_battleObject_dispatchBeastOutAction_battleObj *battleObj) {
    u32 stage = battleObj->unk_10;
    u32 handler = off_804CBB8[stage / sizeof(*off_804CBB8)];
    call_guest_addr_battleObject_dispatchBeastOutAction_804CBA4(handler);
}

/* battleObject_dispatchBeastOutAction_804CBA4 (0804CBA4): inputs r5, lr; no results */
Next battleObject_dispatchBeastOutAction_804CBA4(void) {
    battleObject_dispatchBeastOutAction(G(Rec_battleObject_dispatchBeastOutAction_battleObj, R5));
    RETURN_TO_CALLER();
}

/* ── clear_renderBlendEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 zero_fill_toolkit_buffer(Toolkit *toolkit_addr);
/* generated wrapper: zeroFill_e2009740 calls its typed function zero_fill_toolkit_buffer directly (C values, no guest registers) */
static inline u32 call_zeroFill_e2009740(void) {
    return zero_fill_toolkit_buffer(&eToolkit);
}

/* LCDControl bit of the render effect flag that this function clears. */
/* DisplayControlBits value that resets the blend state. */
enum {
    RENDER_EFFECT_FLAG = 0x800,
    BLEND_RESET_DISPLAY_BITS = 0x3F0B
};

/* Tears down the active render/blend effect: clears the effect flag in the
 * render info, resets its blend state, then zero-fills the effect scratch
 * struct. Returns the fill's result for the adapter to pass on. */
static u32 clear_blend_effect(void) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl &= ~RENDER_EFFECT_FLAG;
    renderInfo->DisplayControlBits = BLEND_RESET_DISPLAY_BITS;
    /* The fill is reached through its generated wrapper: the typed prototype
     * zero_fill_toolkit_buffer is not declared in the headers yet. */
    return call_zeroFill_e2009740();
}

/* clear_renderBlendEffect: the caller's result is the fill's result in R2. */
Next clear_renderBlendEffect(void) {
    R2 = clear_blend_effect();
    RETURN_TO_CALLER();
}

/* ── beastSp_startTransformSequence ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_beastSp_startTransformSequence;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_beastSp_startTransformSequence call_QueueEightWordAlignedGFXTransfer_beastSp_startTransformSequence(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_beastSp_startTransformSequence){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 install_dummy_bg_scroll_callbacks(void);
/* generated wrapper: SetDummyBGScrollCallbacks calls its typed function install_dummy_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetDummyBGScrollCallbacks(void) {
    install_dummy_bg_scroll_callbacks();
}

typedef struct { u32 r2, r5; } call_t4_loadScreenBackgroundTiles_result;
/* register form: generated wrapper: t4_loadScreenBackgroundTiles has no typed C interface yet */
static inline call_t4_loadScreenBackgroundTiles_result call_t4_loadScreenBackgroundTiles(void) {
    GUEST_CALL(t4_loadScreenBackgroundTiles);
    return (call_t4_loadScreenBackgroundTiles_result){ R2, R5 };
}

typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_beastSp_spawnIndexDispatcher_804CC8E_result;
/* register form: generated wrapper: beastSp_spawnIndexDispatcher_804CC8E has no typed C interface yet */
static inline call_beastSp_spawnIndexDispatcher_804CC8E_result call_beastSp_spawnIndexDispatcher_804CC8E(u32 r5) {
    R5 = r5;
    GUEST_CALL(beastSp_spawnIndexDispatcher_804CC8E);
    return (call_beastSp_spawnIndexDispatcher_804CC8E_result){ R2, R8, R9, R10, R11, R12 };
}

/* beastSp_startTransformSequence: 0804CBDC-0804CC58 THUMB, bn6f asm03_2.s:11592.
 * Queues the transform graphics, sets the render and BG-state registers, runs the
 * per-state handler from the jump table, then spawns the transform sprites.
 * Clobbers only the registers listed in the contract; r4-r7 are restored by the
 * original's push/pop and are not touched here. */

/* Calls one entry of the state-handler table (off_804CC40) through its code address.
 * The handler receives r0 = its table entry and r1 = byte offset of that entry. */
static void call_state_handler_beastSp_startTransformSequence(u32 handler, u32 table_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler);
}

static void start_transform_sequence(u32 object, Toolkit *toolkit) {
    /* Queue the two transform tile blocks into VRAM and OBJ tile memory. */
    call_QueueEightWordAlignedGFXTransfer_beastSp_startTransformSequence(A_beastSpSolidTile_86A39B0, 0x600CFE0, 0x20);
    call_QueueEightWordAlignedGFXTransfer_beastSp_startTransformSequence(A_beastSpTransformTiles, A_byte_3001B00, 0x20);

    /* Set the render-info word and the two Unk2009740 state bytes. */
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    render_info->DisplayControlBits = 0x1F09;

    S2009740 *unk_state = toolkit->Unk2009740_Ptr;
    unk_state->Unk_00 = 0x48;
    unk_state->Unk_01 = 0x37;

    call_SetDummyBGScrollCallbacks();

    /* Pick the state handler by the object's state byte and run it. */
    u32 table_offset = LD8(object + 0xC) << 2;
    u32 handler = off_804CC40[table_offset / sizeof(*off_804CC40)];
    call_state_handler_beastSp_startTransformSequence(handler, table_offset);

    call_t4_loadScreenBackgroundTiles();
    ST8(object + 0x10, 4);

    /* Spawn the transform sprites; its outputs are the routine's final register state. */
    call_beastSp_spawnIndexDispatcher_804CC8E(object);
}

/* Thin adapter: r5 = object, r10 = toolkit. */
Next beastSp_startTransformSequence(void) {
    start_transform_sequence(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── beastSp_stopGfxAnimAndSetState_804CC58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

/* Stop the GFX animation in slot 3, then set two state bytes in the object
 * that the toolkit pointer refers to. */
static void end_gfx_anim_and_set_state(Toolkit *toolkit) {
    call_TerminateGFXAnim(3);
    S2009740 *state = toolkit->Unk2009740_Ptr;
    state->Unk_02 = 0x0C;
    state->Unk_03 = 0x10;
}

/* beastSp_stopGfxAnimAndSetState_804CC58(r10 = toolkit) -> r5 unchanged; no flags. */
Next beastSp_stopGfxAnimAndSetState_804CC58(void) {
    end_gfx_anim_and_set_state(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── toolkit_setUnk2009740StateBytes_804CC6E ── */
/* Writes 0x0C and 0x10 into bytes 2 and 3 of the struct pointed to by the
 * toolkit's Unk2009740 pointer (some two-byte state/counters). Nothing else
 * happens; r5 is passed through because callers expect it preserved. */
static u32 set_unk2009740_state_bytes(u32 saved_r5, Toolkit *toolkit_reg) {
    S2009740 *ptr = toolkit_reg->Unk2009740_Ptr;
    ptr->Unk_02 = 0x0C;
    ptr->Unk_03 = 0x10;
    return saved_r5;
}

/* toolkit_setUnk2009740StateBytes_804CC6E(r10 = toolkit register, lr = return) -> r5 unchanged */
Next toolkit_setUnk2009740StateBytes_804CC6E(void) {
    R5 = set_unk2009740_state_bytes(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sub_804CC7E ── */
/* Store 8 and 0x10 into bytes +2 and +3 of the toolkit's 2009740 object. */
static void set_mode_bytes(Toolkit *toolkit_base, u32 *out) {
    S2009740 *obj = toolkit_base->Unk2009740_Ptr;

    obj->Unk_02 = 8;
    obj->Unk_03 = 0x10;
    (void)out;
}

/* sub_804CC7E(r10 = toolkit, lr = return address) -> r5 unchanged */
Next sub_804CC7E(void) {
    set_mode_bytes(G(Toolkit, R10), &R5);
    RETURN_TO_CALLER();
}

/* ── beastSp_spawnIndexDispatcher_804CC8E ── */
/* the handlers of off_804CCA4 (typed functions, called directly) */
void battle_dispatchBeastOutUpdateOrAnim(void);
void set_cycle_frame_index(Toolkit *toolkit_addr);
/* Selectors of off_804CCA4 (an index; the ROM words, in order: 0x0804ccbd, 0x0804ccbd, 0x0804ccbd, 0x0804ccbd, 0x0804ccc1, 0x0804ccc1). */
enum {
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC = 0,
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_1 = 1,
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_2 = 2,
    RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_3 = 3,
    RUN_T4_SET_CYCLE_FRAME_INDEX = 4,
    RUN_T4_SET_CYCLE_FRAME_INDEX_AT_5 = 5,
};

/* Reads the spawn index (AIState Unk_0c byte) from the beast and runs the
 * matching handler. Handler outputs are left as the callee leaves them. */
static void beast_spawn_dispatch(AIState *beast) {
    u8 spawn_index = beast->Unk_0c;
    switch (spawn_index) {
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC:
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_1:
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_2:
    case RUN_BATTLE_DISPATCH_BEAST_OUT_UPDATE_OR_ANIM_804CCBC_AT_3:
        battle_dispatchBeastOutUpdateOrAnim();
        break;
    case RUN_T4_SET_CYCLE_FRAME_INDEX:
    case RUN_T4_SET_CYCLE_FRAME_INDEX_AT_5:
        set_cycle_frame_index(&eToolkit);
        break;
    default:   /* out of domain: index 6 or more would jump through the code that follows the table (ROM word 0xbdf0b5f0) */
        break;
    }
}

/* beastSp_spawnIndexDispatcher_804CC8E: r5 = beast object.
 * Preserves r4-r7 and returns to the caller. */
Next beastSp_spawnIndexDispatcher_804CC8E(void) {
    beast_spawn_dispatch(G(AIState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBeastOutUpdateOrAnim_804CCBC ── */
/* battle_dispatchBeastOutUpdateOrAnim_804CCBC: 0804CCBC-0804CCC0 THUMB, bn6f asm03_2.s:11724
 * Saves r4-r7 and lr, then restores r4-r7 and returns to lr.
 * Net effect: nothing beyond returning to the caller. r4-r7 are preserved,
 * so the typed body has no work to do. The push/pop pair is not reproduced. */
void battle_dispatchBeastOutUpdateOrAnim(void) {
    /* Nothing to do: the function is a bare return. */
}

/* inputs: lr; outputs: none; preserved: r4 r5 r6 r7 */
Next battle_dispatchBeastOutUpdateOrAnim_804CCBC(void) {
    battle_dispatchBeastOutUpdateOrAnim();
    RETURN_TO_CALLER();
}

/* ── t4_setCycleFrameIndex ── */
/* Set the cycling animation state for the current battle effect:
 * look up a frame index from the low 4 bits of the global frame counter
 * and write it, plus the fixed sub-counter 0x10, into the state struct. */
void set_cycle_frame_index(Toolkit *toolkit) {
    u32 frame_counter = LD16(toolkit->CurFramePtr);
    S2009740 *state = toolkit->Unk2009740_Ptr;

    u8 index = byte_804CCE0[(frame_counter & 0xF)];
    state->Unk_02 = index;
    state->Unk_03 = 0x10;
}

/* t4_setCycleFrameIndex(r10 = toolkit) -> no outputs */
Next t4_setCycleFrameIndex(void) {
    set_cycle_frame_index(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── t4_loadScreenBackgroundTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool v; } call_CopyBackgroundTiles_result_t4_loadScreenBackgroundTiles;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_t4_loadScreenBackgroundTiles call_CopyBackgroundTiles_t4_loadScreenBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_t4_loadScreenBackgroundTiles){ R2, R3, OVERFLOW_FLAG() };
}

/* Enable the 0x800 bit in the render-info control word, clear the two
 * scroll registers at +0x18 and +0x1A, then fill the 30x20 tile block of
 * background layer 3 from beastSpBackgroundTilemap_86A39D0. Returns saved_r5 unchanged. */
static u32 load_screen_background_tiles(Toolkit *toolkit, u32 saved_r5) {
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    u16 control = render_info->LCDControl;

    render_info->LCDControl = control | 0x800;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;

    call_CopyBackgroundTiles_t4_loadScreenBackgroundTiles(0, 0, 3, A_beastSpBackgroundTilemap_86A39D0, 0x1E, 0x14);
    return saved_r5;
}

/* t4_loadScreenBackgroundTiles(r10 = toolkit) -> r2 r5
 * r2 is left by the callee; r5 is passed through unchanged; r4 is preserved. */
Next t4_loadScreenBackgroundTiles(void) {
    /* register form: the CopyBackgroundTiles wrapper overwrites r4 with its j_size argument, so keep the caller's r4 and restore it afterwards */
    u32 caller_r4 = R4;
    R5 = load_screen_background_tiles(G(Toolkit, R10), R5);
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurAnimHandler_804CD20 ── */
/* Note on the last check: it reported no mismatch, only that all 40 snapshots were
 * out of domain, and it gave no reason. This version reproduces the original's stack
 * frame and return address handling, but that may not change the out-of-domain result. */

/* Battle object field: byte offset into the animation handler table
 * (0 = Beast Out/SP background init, 4 = its BG layer 3 render setup). */
#define OBJECT_CUR_ANIM_OFFSET 0x10

/* r4-r7 and the return address */
#define HANDLER_FRAME_SIZE 20

/* register form: the handler is reached through a code address, and must run below
 * the same stack frame as in the original, which restores r4-r7 and the return
 * address from that frame afterwards. */
static void call_anim_handler(u32 handler, u32 table_offset) {
    SP -= HANDLER_FRAME_SIZE;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);

    R0 = handler;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler);

    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP += HANDLER_FRAME_SIZE;
}

/* Run the handler for the object's current animation. */
static void run_cur_anim_handler(Rec_run_cur_anim_handler_object *object) {
    u32 table_offset = object->unk_10;
    u32 handler = off_804CD34[table_offset / sizeof(*off_804CD34)];

    call_anim_handler(handler, table_offset);
}

/* battleObject_runCurAnimHandler_804CD20(r5 = battle object) */
Next battleObject_runCurAnimHandler_804CD20(void) {
    run_cur_anim_handler(G(Rec_run_cur_anim_handler_object, R5));
    RETURN_TO_CALLER();
}

/* ── sub_804CD3C ── */
#define DISPCNT_BG3_ENABLE 0x800  /* BG3 on/off bit of the display control value */
#define BG_CONTROL_VALUE   0x1F0B /* stored at RenderInfo + 0xA */
#define UNK2009740_STATE   8      /* stored in the first byte of Unk2009740 */

/* Turn BG3 off in the pending display settings, set up its background control
 * value (presumably BG3's), and put the Unk2009740 block into state 8.
 * Returns the BG3 enable mask, which the original leaves in r2. */
static u32 hide_bg3_and_set_state(Toolkit *toolkit) {
    RenderInfo *render_info = toolkit->RenderInfoPtr;
    u32 display_control = render_info->LCDControl;

    render_info->LCDControl = display_control & ~DISPCNT_BG3_ENABLE;
    render_info->DisplayControlBits = BG_CONTROL_VALUE;

    toolkit->Unk2009740_Ptr->Unk_00 = UNK2009740_STATE;

    return DISPCNT_BG3_ENABLE;
}

/* sub_804CD3C(r10 = toolkit) -> r2 */
Next sub_804CD3C(void) {
    R2 = hide_bg3_and_set_state(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_initBeastspBackground ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_battle_initBeastspBackground;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_initBeastspBackground call_QueueEightWordAlignedGFXTransfer_battle_initBeastspBackground(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_initBeastspBackground){ R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 install_dummy_bg_scroll_callbacks(void);
/* generated wrapper: SetDummyBGScrollCallbacks calls its typed function install_dummy_bg_scroll_callbacks directly (C values, no guest registers) */
static inline void call_SetDummyBGScrollCallbacks_battle_initBeastspBackground(void) {
    install_dummy_bg_scroll_callbacks();
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_result;
/* register form: generated wrapper: battle_renderBgLayer3TilesAndHandleEvent_804CDD4 has no typed C interface yet */
static inline call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_result call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4(Rec_init_beastsp_background_state *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_renderBgLayer3TilesAndHandleEvent_804CDD4);
    return (call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3; } call_battle_initBeastspBgRenderLayer3_result;
/* register form: generated wrapper: battle_initBeastspBgRenderLayer3 has no typed C interface yet */
static inline call_battle_initBeastspBgRenderLayer3_result call_battle_initBeastspBgRenderLayer3(u32 r4, Rec_init_beastsp_background_state *r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_initBeastspBgRenderLayer3);
    return (call_battle_initBeastspBgRenderLayer3_result){ R2, R3 };
}

#define BEASTSP_BG_TILES_VRAM  0x0600CC00
#define BEASTSP_BG_TILES_SIZE  0xA0
#define BEASTSP_BG_GFX_SIZE    0x20
#define BEASTSP_BG3_CONTROL    0x1F09

/* Set up the Beast Out / SP background on BG layer 3: queue its graphics,
 * configure the layer and reset the background's state at `state`. */
static void init_beastsp_background(Rec_init_beastsp_background_state *state) {
    call_QueueEightWordAlignedGFXTransfer_battle_initBeastspBackground(A_battleBeastspBgTiles_86A3EA0,
                                          BEASTSP_BG_TILES_VRAM,
                                          BEASTSP_BG_TILES_SIZE);
    call_QueueEightWordAlignedGFXTransfer_battle_initBeastspBackground(A_beastspBackgroundGfx,
                                          A_byte_3001B00,
                                          BEASTSP_BG_GFX_SIZE);

    /* BG3 control value, and scroll the layer back to the origin */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->DisplayControlBits = BEASTSP_BG3_CONTROL;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;

    S2009740 *bg_params = eToolkit.Unk2009740_Ptr;
    bg_params->Unk_00 = 0x48;
    bg_params->Unk_01 = 0x37;
    bg_params->Unk_02 = 0x10;
    bg_params->Unk_03 = 0;

    state->unk_13 = 0;
    state->unk_14 = 0;
    state->unk_11 = 0;
    state->unk_15 = 2;

    call_SetDummyBGScrollCallbacks_battle_initBeastspBackground();

    /* draw the layer's tiles; the renderer's r4-r7 feed the next step */
    call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_result tiles =
        call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4(state);
    ST8(tiles.r5 + 0x10, 4);

    /* leaves the r2 output behind for our caller */
    call_battle_initBeastspBgRenderLayer3(tiles.r4, G(Rec_init_beastsp_background_state, tiles.r5), tiles.r6, tiles.r7);
}

/* battle_initBeastspBackground(r5 = background state) -> r2 (left by the last callee) */
Next battle_initBeastspBackground(void) {
    init_beastsp_background(G(Rec_init_beastsp_background_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initBeastspBgRenderLayer3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_result_battle_initBeastspBgRenderLayer3;
/* register form: generated wrapper: battle_renderBgLayer3TilesAndHandleEvent_804CDD4 has no typed C interface yet */
static inline call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_result_battle_initBeastspBgRenderLayer3 call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_battle_initBeastspBgRenderLayer3(Rec_init_beastsp_background_state *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_renderBgLayer3TilesAndHandleEvent_804CDD4);
    return (call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_result_battle_initBeastspBgRenderLayer3){ R2, R3 };
}

/* Shared tail (locret_804CDD2): nothing is left to do but restore the saved registers. */
static void finish_beastsp_bg_layer3_init(void) {
}

/* Set up BG layer 3 for Beast Out SP by drawing its tiles and handling the layer's event.
 * `context` is the caller's r5, passed straight through to the renderer. */
static void init_beastsp_bg_layer3(Rec_init_beastsp_background_state *context) {
    call_battle_renderBgLayer3TilesAndHandleEvent_804CDD4_battle_initBeastspBgRenderLayer3(context);
    finish_beastsp_bg_layer3_init();
}

/* battle_initBeastspBgRenderLayer3(r5 = context) -> r2, r3 as the renderer leaves them;
 * r4-r7 are preserved across the call. */
Next battle_initBeastspBgRenderLayer3(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_beastsp_bg_layer3(G(Rec_init_beastsp_background_state, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* Entry at the final pop: the {r4-r7, lr} frame is already on the guest stack. */
Next locret_804CDD2(void) {
    finish_beastsp_bg_layer3_init();
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battle_renderBgLayer3TilesAndHandleEvent_804CDD4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result_battle_renderBgLayer3TilesAndHandleEvent_804CDD4;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_renderBgLayer3TilesAndHandleEvent_804CDD4 call_TestEventFlagFromImmediate_battle_renderBgLayer3TilesAndHandleEvent_804CDD4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_renderBgLayer3TilesAndHandleEvent_804CDD4){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void step_unk2009740_counters(Rec_step_unk2009740_counters_object *object, Toolkit *toolkit);
/* generated wrapper: battle_stepBgBlendCounters_804CE3C calls its typed function step_unk2009740_counters directly (C values, no guest registers) */
static inline Rec_step_unk2009740_counters_object *call_battle_stepBgBlendCounters_804CE3C(Rec_step_unk2009740_counters_object *object) {
    step_unk2009740_counters(object, G(Toolkit, A_eToolkit));
    return object;
}

void add_drift_to_bg3_scroll(Rec_add_drift_to_bg3_scroll_state *state);
/* generated wrapper: battle_addDriftToBg3Scroll_804CE0C calls its typed function add_drift_to_bg3_scroll directly (C values, no guest registers) */
static inline void call_battle_addDriftToBg3Scroll_804CE0C(Rec_add_drift_to_bg3_scroll_state *state) {
    add_drift_to_bg3_scroll(state);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result_battle_renderBgLayer3TilesAndHandleEvent_804CDD4;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_renderBgLayer3TilesAndHandleEvent_804CDD4 call_CopyBackgroundTiles_battle_renderBgLayer3TilesAndHandleEvent_804CDD4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_renderBgLayer3TilesAndHandleEvent_804CDD4){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* BG3 enable bit in the display control value at the start of the render info */
#define DISPCNT_BG3_ON 0x800

/* Turn on BG layer 3 for the battle background, advance its effects and
 * redraw its 32x32 tile map. */
static void render_battle_bg_layer3(u32 battleState) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->LCDControl = renderInfo->LCDControl | DISPCNT_BG3_ON;

    /* event flag 0xBF0 (passed as high and low byte): run the blend counters */
    if (!call_TestEventFlagFromImmediate_battle_renderBgLayer3TilesAndHandleEvent_804CDD4(0x0B, 0xF0).z)
        battleState = (u32)(uintptr_t)call_battle_stepBgBlendCounters_804CE3C(G(Rec_step_unk2009740_counters_object, battleState));

    call_battle_addDriftToBg3Scroll_804CE0C(G(Rec_add_drift_to_bg3_scroll_state, battleState));

    /* tile (0, 0), screen block 3, 32x32 tiles */
    call_CopyBackgroundTiles_battle_renderBgLayer3TilesAndHandleEvent_804CDD4(0, 0, 3, A_battleBgLayer3TileMap, 32, 32);
}

Next battle_renderBgLayer3TilesAndHandleEvent_804CDD4(void) {
    /* the calls below load r4/r5 with their own arguments; the caller's values are kept */
    u32 savedR4 = R4;
    Rec_init_beastsp_background_state *savedR5 = G(Rec_init_beastsp_background_state, R5);
    render_battle_bg_layer3((u32)(uintptr_t)savedR5);
    R4 = savedR4;
    R5 = (u32)(uintptr_t)savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_addDriftToBg3Scroll_804CE0C ── */
/* NOTE FOR REVIEW: the last check compared nothing (all 40 calls "out of domain"), so this
 * function is still unverified. The likely cause is in the original itself: it reads address 9,
 * in protected BIOS memory, on every call. The check does not report that reason, so this is
 * an inference. The read is kept, because replacing it with a constant would mean guessing the
 * value the BIOS bus returns. It needs a harness that can model this read, or a porter's
 * decision on what value the port should use. */
enum {
    DRIFT_STATE_TOTAL_X = 0x13,  /* accumulated X drift (byte) in the r5 struct */
    DRIFT_STATE_TOTAL_Y = 0x14,  /* accumulated Y drift (byte) in the r5 struct */
    RENDER_INFO_BG3_X = 0x18,    /* BG3 horizontal scroll (halfword) */
    RENDER_INFO_BG3_Y = 0x1A     /* BG3 vertical scroll (halfword) */
};

/* Grow the running drift on each axis and add it to the BG3 scroll position,
 * so the background's scroll speed changes every call as the byte totals grow and wrap. */
void add_drift_to_bg3_scroll(Rec_add_drift_to_bg3_scroll_state *state) {
    u32 driftX = dword_804CE38;
    /* Original behaviour: the X drift value (8) is used as the address base here,
     * so the Y drift comes from BIOS address 9, not from the table. */
    u32 driftY = LD8(driftX + 1);
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;

    u32 scrollX = renderInfo->BG2ScrollX;
    u32 totalX = (u32)state->unk_13 + driftX;
    state->unk_13 = totalX;
    renderInfo->BG2ScrollX = scrollX + totalX;

    u32 scrollY = renderInfo->BG3ScrollY;
    u32 totalY = (u32)state->unk_14 + driftY;
    state->unk_14 = totalY;
    renderInfo->BG3ScrollY = scrollY + totalY;
}

/* battle_addDriftToBg3Scroll_804CE0C(r5 = drift state) */
Next battle_addDriftToBg3Scroll_804CE0C(void) {
    add_drift_to_bg3_scroll(G(Rec_add_drift_to_bg3_scroll_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepBgBlendCounters_804CE3C ── */
/* Reload value of the object's step timer, in calls. */
#define STEP_PERIOD 2
/* The rising counter stops once it reaches this value. */
#define RISING_COUNTER_MAX 0x10

/* Count down the object's step timer (+0x15). Each time it runs out, restart it
 * and step the counters in the Unk2009740 block: +3 goes up toward 0x10, and
 * while it does, +2 goes down toward 0. */
void step_unk2009740_counters(Rec_step_unk2009740_counters_object *object, Toolkit *toolkit) {
    if (--object->unk_15 != 0)
        return;
    object->unk_15 = STEP_PERIOD;

    S2009740 *counters = toolkit->Unk2009740_Ptr;

    u8 rising = counters->Unk_03;
    if (rising >= RISING_COUNTER_MAX)
        return;
    counters->Unk_03 = rising + 1;

    u8 falling = counters->Unk_02;
    if (falling != 0)
        counters->Unk_02 = falling - 1;
}

/* battle_stepBgBlendCounters_804CE3C(r5 = object, r10 = toolkit) */
Next battle_stepBgBlendCounters_804CE3C(void) {
    step_unk2009740_counters(G(Rec_step_unk2009740_counters_object, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}
