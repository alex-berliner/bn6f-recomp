/*
 * asm38.c: readable functions of bn6f asm38.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── irq_mainHandler_3005B00 ── */
#define IRQ_IE_IF_ADDRESS      0x04000200 /* IE in the low half, IF in the high half */
#define IRQ_IF_ADDRESS         0x04000202
#define IRQ_IME_ADDRESS        0x04000208
#define IRQ_SOUNDCNT_X_ADDRESS 0x04000084

#define IRQ_VCOUNT  0x0004
#define IRQ_GAMEPAK 0x2000

/* interrupts left enabled while a handler runs, so they can nest */
#define NESTABLE_IRQS 0x20C8

#define PSR_N              0x80000000u
#define PSR_Z              0x40000000u
#define PSR_C              0x20000000u
#define PSR_MODE_IRQ_MASKS 0xDF /* mode bits and IRQ/FIQ disables */
#define PSR_SYSTEM_MODE    0x1F /* system mode, interrupts enabled */
#define PSR_IRQ_MODE       0x92 /* IRQ mode, IRQs disabled */

typedef struct {
    u32 spsr;
    u32 ime;
    u32 ie_if;
} InterruptedState;

/* register form: calls the handler through its code address, keeping the
 * interrupted code's system-mode LR on the system stack around the call. */
static void call_interrupt_handler(u32 handler, u32 table_entry, u32 ie_if_left, u32 cpsr, u32 table_offset) {
    R0 = handler;
    R1 = table_entry;
    R2 = ie_if_left;
    R3 = cpsr;
    R12 = table_offset;
    SP -= 4;
    ST32(SP, LR);
    GUEST_CALL_ADDR(handler);
    LR = LD32(SP);
    SP += 4;
}

/* Main interrupt handler: pick the highest-priority pending interrupt,
 * acknowledge it and run its callback in system mode. */
static InterruptedState handle_interrupt(void) {
    /* bit numbers in priority order; the second list is used while the flag
     * at dword_3001D60 is set, which lowers the priority of V-count */
    static const u8 normal_order[14] = {2, 7, 6, 0, 1, 3, 4, 5, 8, 9, 10, 11, 12, 13};
    static const u8 flagged_order[14] = {7, 6, 0, 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13};

    InterruptedState saved;
    saved.ie_if = LD32(IRQ_IE_IF_ADDRESS);
    saved.ime = LD16(IRQ_IME_ADDRESS);
    saved.spsr = cpu_get_spsr();

    ST16(IRQ_IME_ADDRESS, 0);
    u32 pending = saved.ie_if & (saved.ie_if >> 16);
    const u8 *order = LD32(A_dword_3001D60) != 0 ? G(u8, flagged_order) : G(u8, normal_order);

    u32 irq = 0;
    u32 table_offset = 13 * 4; /* also used if nothing is pending */
    for (s32 i = 0; i < 14; i++) {
        u32 bit = 1u << order[i];
        if (pending & bit) {
            irq = bit;
            table_offset = order[i] * 4;
            break;
        }
    }

    /* every handler except V-count (in the normal order) may be interrupted */
    if (!(order == normal_order && irq == IRQ_VCOUNT)) {
        ST16(IRQ_IME_ADDRESS, 1);
    }

    /* cartridge removed: turn the sound off and hang */
    if (irq == IRQ_GAMEPAK) {
        ST8(IRQ_SOUNDCNT_X_ADDRESS, 0);
        for (;;) {
        }
    }

    ST16(IRQ_IF_ADDRESS, irq);
    u32 ie_if_left = saved.ie_if & ~irq;
    ST16(IRQ_IE_IF_ADDRESS, NESTABLE_IRQS & ie_if_left);

    /* switch to system mode, with the flags left by the last priority test */
    u32 cpsr = cpu_get_cpsr();
    cpsr = (cpsr & ~(PSR_MODE_IRQ_MASKS | PSR_N | PSR_Z)) | PSR_SYSTEM_MODE;
    if (irq == 0) {
        cpsr |= PSR_Z;
    }
    if (irq == 0 || irq >= 0x100) {
        cpsr &= ~PSR_C;
    }
    cpu_set_cpsr(cpsr, 9);

    u32 table_entry = A_iInterruptCallbackTable + table_offset;
    call_interrupt_handler(LD32(table_entry), table_entry, ie_if_left, cpsr, table_offset);

    /* back to IRQ mode and restore the interrupted state */
    cpu_set_cpsr((cpu_get_cpsr() & ~PSR_MODE_IRQ_MASKS) | PSR_IRQ_MODE, 9);
    ST16(IRQ_IE_IF_ADDRESS, saved.ie_if);
    ST16(IRQ_IME_ADDRESS, saved.ime);
    cpu_set_spsr(saved.spsr, 9);
    return saved;
}

/* irq_mainHandler_3005B00() -> r0 = SPSR, r1 = IME, r2 = IE/IF, r3 = 0x4000200;
 * r12 and the flags are as the interrupt callback leaves them */
Next irq_mainHandler_3005B00(void) {
    InterruptedState saved = handle_interrupt();
    R0 = saved.spsr;
    R1 = saved.ime;
    R2 = saved.ie_if;
    R3 = IRQ_IE_IF_ADDRESS;
    RETURN_TO_CALLER();
}

/* ── nullsub_38 ── */
/* nullsub_38 (0x03005CD8): empty stub. The original is just `bx lr`, so it does nothing and returns. */
static void nullsub_38_body(void) {
}

/* nullsub_38 (0x03005CD8): no inputs, no outputs. */
Next nullsub_38(void) {
    nullsub_38_body();
    RETURN_TO_CALLER();
}

/* ── t1_dispatchJumpTable ── */
/* Returns the jump-table byte offset for the current state of eStruct200BC30. */
static u32 get_jump_offset(
    void) { /* register form: calls eStruct200BC30_getJumpOffset00_pushpop, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(eStruct200BC30_getJumpOffset00_pushpop);
    return R0;
}

/* Runs one jump-table handler. It is entered with its own address in r0 and
 * its table offset in r1, as in the original. */
static void run_handler(u32 handler,
                        u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
}

/* The code that directly follows the dispatcher, which it falls through into.
 * r0 still holds the popped return address at that point. */
static void run_following_routine(
    void) { /* register form: calls main_processDmaRequestAndIncFrameCounter_3005CF0, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(main_processDmaRequestAndIncFrameCounter_3005CF0);
}

/* Pick the handler for the current eStruct200BC30 state from iJumpTable3005D10,
 * run it, then continue into main_processDmaRequestAndIncFrameCounter_3005CF0.
 * Returns the caller's return address, which the calls above would otherwise overwrite. */
static u32 dispatch_jump_table(u32 return_address) {
    u32 offset = get_jump_offset();
    u32 handler = LD32(IWRAM_ROM(A_iJumpTable3005D10) + offset);

    run_handler(handler, offset);
    run_following_routine();
    return return_address;
}

/* t1_dispatchJumpTable(lr) -> flags and r4-r12 as left by the called routines */
Next t1_dispatchJumpTable(void) {
    LR = dispatch_jump_table(LR);
    RETURN_TO_CALLER();
}

/* ── main_processDmaRequestAndIncFrameCounter_3005CF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void dma0_process_pending_request(void);
/* generated wrapper: dma0_processPendingRequest calls its typed function dma0_process_pending_request directly (C values, no guest registers) */
static inline void call_dma0_processPendingRequest(void) {
    dma0_process_pending_request();
}

/* Advance the game frame counter once per frame, after the DMA0 queue is processed. */
static u32 advance_frame_counter(void) {
    call_dma0_processPendingRequest();
    u32 previous = gameFrameCounter;
    gameFrameCounter = previous + 1;
    return previous;
}

/* main_processDmaRequestAndIncFrameCounter_3005CF0(lr = return address) -> nz c v (preserved lr) */
Next main_processDmaRequestAndIncFrameCounter_3005CF0(void) {
    u32 previous = advance_frame_counter();
    RETURN_TO_CALLER();
}

/* ── dma0_processPendingRequest ── */
/* The first byte of the DMA0 request block selects idle, cancel or copy. */
enum { DMA0_REQUEST_IDLE = 0, DMA0_REQUEST_CANCEL = 0x80, DMA_ENABLE_BIT = 0x80000000u };

void copy_words_wrapper(u32 src, u32 dest, u32 size);
/* generated wrapper: copyWordsWrapper calls its typed function copy_words_wrapper directly (C values, no guest registers) */
static inline void call_copy_words_via_wrapper(u32 src, u32 dst, u32 ctrl) {
    copy_words_wrapper(src, dst, ctrl);
}

/* Starts or cancels the pending DMA0 request. */
void dma0_process_pending_request(void) {
    u8 kind = byte_20081B0;

    if (kind == DMA0_REQUEST_IDLE) {
        return;
    }

    /* Access the DMA0 count and control registers together as one word. */
    volatile u32 *dmaControl = (volatile u32 *)&REG_DMA0CNT_L;
    *dmaControl &= ~DMA_ENABLE_BIT;

    if (kind == DMA0_REQUEST_CANCEL) {
        byte_20081B0 = DMA0_REQUEST_IDLE;
        return;
    }

    Rec_byte_20081B0 *request = (Rec_byte_20081B0 *)&byte_20081B0;

    /* Program DMA0 with the queued source, destination and transfer settings. */
    REG_DMA0SAD = request->unk_0C;
    REG_DMA0DAD = request->unk_08;
    u8 count = request->unk_01;
    u16 control = request->unk_02;
    *dmaControl = count | (control << 16);

    /* Copy the requested words into the DMA0 source buffer. */
    u32 copySize = request->unk_10;
    u32 source = request->unk_04;
    u32 destination = request->unk_0C;
    call_copy_words_via_wrapper(source, destination, copySize);
}

/* dma0_processPendingRequest: 03005D24-03005D78 THUMB, bn6f asm38.s:196
 *   inputs:  lr
 *   outputs: -
 *   clobbers: nz c v r0 r1 r2 r3 lr
 *   preserved: - */
Next dma0_processPendingRequest(void) {
    dma0_process_pending_request();
    RETURN_TO_CALLER();
}

/* ── sound_vcountCallback ── */
/* Calls the guest code at `address` as a subroutine, like the original's
 * `mov lr, pc; bx r0` pair. Used for the two m4a hooks, which the game
 * reaches through literal-pool pointers rather than direct calls. */
static void call_guest_code(u32 address) {
    GUEST_CALL_ADDR(address); /* register form: call through a code address */
}

/* Per-VCount sound driver update: the m4a VSync hook, then the sound main
 * routine. The original's push/pop of the return address is handled by
 * RETURN_TO_CALLER(), so no stack code is needed here. */
static void sound_vcount_update(void) {
    call_guest_code(A_call_m4aSoundVSync + 1); /* Thumb address of m4aSoundVSync */
    call_guest_code(A_call_m4aSoundMain + 1);  /* Thumb address of m4aSoundMain */
}

/* sound_vcountCallback (0x03005D78): thin adapter, no registers read or written. */
Next sound_vcountCallback(void) {
    sound_vcount_update();
    RETURN_TO_CALLER();
}

/* ── nullsub_24 ── */
/* nullsub_24 (03005D98): an empty stub that does nothing and returns to its caller.
 * The original is just `bx lr`, so nothing is read, written, or returned. */
static void nullsub_24_body(void) {
    /* Intentionally empty. */
}

/* nullsub_24: no inputs, no outputs; returns straight to the caller. */
Next nullsub_24(void) {
    nullsub_24_body();
    RETURN_TO_CALLER();
}

/* ── irq_initCallbackTableAndEnable_3005DA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_flag_with_irqs_masked(void);
/* generated wrapper: irq_clearDword3001D60WithImeOff_3005E18 calls its typed function clear_flag_with_irqs_masked directly (C values, no guest registers) */
static inline void call_sub_3005E18(void) {
    clear_flag_with_irqs_masked();
}

/* Interrupt setup: clears IME, copies the 14 interrupt callback pointers into the
 * RAM callback table, programs IE to 0x2005, and re-enables IME.
 * Returns the end of the filled table and the last copied callback, which the caller keeps. */
#define INTERRUPT_CALLBACK_COUNT 14
#define INTERRUPT_ENABLE_MASK    0x2005

static void setup_interrupt_callbacks(const u32 *default_callbacks) {
    call_sub_3005E18();

    /* Disable interrupts while the callback table is rewritten. */
    REG_IME = 0;

    u32 *dst = iInterruptCallbackTable;
    u32 last = 0;
    for (u32 i = 0; i < INTERRUPT_CALLBACK_COUNT; i++) {
        last = *default_callbacks++;
        *dst++ = last;
    }

    /* Enable the interrupt sources, then turn interrupts back on. */
    REG_IE = INTERRUPT_ENABLE_MASK;
    REG_IME = 1;
}

/* irq_initCallbackTableAndEnable_3005DA0: no arguments. r4-r7 and lr are restored by the original's
 * pop, so they are not written here. */
Next irq_initCallbackTableAndEnable_3005DA0(void) {
    setup_interrupt_callbacks(G(u32, IWRAM_ROM(A_off_3005CA0)));
    RETURN_TO_CALLER();
}

/* ── _SetInterruptCallback ── */
/* _SetInterruptCallback: 03005DD4-03005DEC. Stores a callback in the interrupt
 * callback table with the master interrupt enable temporarily turned off. */
void set_interrupt_callback__SetInterruptCallback(u32 interrupt_idx, u32 callback) {
    u16 saved_ime = REG_IME;

    /* Disable interrupts while the table entry is written. */
    REG_IME = 0;
    /* interrupt_idx is the entry's byte offset in the table. */
    iInterruptCallbackTable[interrupt_idx / sizeof(u32)] = callback;

    /* Restore the previous interrupt enable state. */
    REG_IME = saved_ime;
}

/* _SetInterruptCallback(r0 = interrupt_idx, r1 = callback) -> r2 = table base, r3 = IME register address. r4 is preserved. */
Next _SetInterruptCallback(void) {
    set_interrupt_callback__SetInterruptCallback(R0, R1);
    R2 = A_iInterruptCallbackTable;
    R3 = A_InterruptMasterEnableRegister;
    RETURN_TO_CALLER();
}

/* ── irq_enableBits ── */
/* irq_enableBits: ORs bits into the interrupt enable register (REG_IE). Interrupts are masked (IME =
 * 0) during the write and IME is then restored. */
static void irq_enable_bits(u32 bits) {
    u16 saved_ime = REG_IME; /* remember whether interrupts were enabled */
    REG_IME = 0;             /* mask all interrupts while changing IE */

    u32 enabled_irqs = REG_IE | bits;
    REG_IE = enabled_irqs;

    REG_IME = saved_ime; /* restore the previous IME setting */
}

Next irq_enableBits(void) {
    irq_enable_bits(R0);
    RETURN_TO_CALLER();
}

/* ── start_clearIrqEnableBits ── */
/* Disable interrupts (IME = 0), clear the given bits in the IE register,
 * then restore the previous IME value. Returns the new IE value. */
u32 clear_irq_enable_bits(u32 bits) {
    u16 saved_ime = REG_IME;
    REG_IME = 0;

    u32 ie = REG_IE & ~bits;
    REG_IE = ie;

    REG_IME = saved_ime;
    return ie;
}

/* start_clearIrqEnableBits(r0 = bits to clear)
 * Outputs: r1 = &IE, r2 = new IE value, r3 = &IME, nz from r2.
 * r4 is restored by the original's pop, so it is left untouched. */
Next start_clearIrqEnableBits(void) {
    u32 ie = clear_irq_enable_bits(R0);
    R1 = A_InterruptEnableRegister;
    R2 = ie;
    R3 = A_InterruptMasterEnableRegister;
    RETURN_TO_CALLER();
}

/* ── irq_clearDword3001D60WithImeOff_3005E18 ── */
/* Clears dword_3001D60 with interrupts masked. Saves IME, disables it, writes the
 * flag, then restores the saved IME value. */
void clear_flag_with_irqs_masked(void) {
    u16 saved_ime = REG_IME;
    REG_IME = 0; /* disable all interrupts */
    dword_3001D60 = FALSE;
    REG_IME = saved_ime; /* restore previous IME state */
}

/* irq_clearDword3001D60WithImeOff_3005E18: clears dword_3001D60 with interrupts masked. r4 is
 * preserved. */
Next irq_clearDword3001D60WithImeOff_3005E18(void) {
    clear_flag_with_irqs_masked();
    RETURN_TO_CALLER();
}

/* ── init_installCommIntrHandlers ── */
void set_interrupt_callback__SetInterruptCallback(u32 interrupt_idx, u32 callback);

/* Callback table positions used by the comm system, as _SetInterruptCallback takes them. */
enum { COMM_SIO_INTERRUPT = 0x18, COMM_LINK_STATE_INTERRUPT = 0x1C };

/* init_installCommIntrHandlers: 03005E2C-03005E60 THUMB, bn6f asm38.s:397
 * Saves the interrupt master enable, turns all interrupts off, sets the comm
 * flag, installs the SIO and link-state interrupt callbacks, then restores
 * the master enable. */
void install_comm_interrupt_handlers(void) {
    u16 saved_ime = REG_IME;
    REG_IME = 0;
    dword_3001D60 = TRUE;

    set_interrupt_callback__SetInterruptCallback(COMM_SIO_INTERRUPT, A_libSIO814469C + 1);
    set_interrupt_callback__SetInterruptCallback(COMM_LINK_STATE_INTERRUPT, A_sio_linkStateUpdate + 1);

    REG_IME = saved_ime;
}

Next init_installCommIntrHandlers(void) {
    install_comm_interrupt_handlers();
    RETURN_TO_CALLER();
}

/* ── start_enableInterrupts ── */
/* Enable interrupts by writing 1 to the Interrupt Master Enable register (16-bit store). */
void enable_interrupts(void) {
    const u32 ime_on = 1;
    REG_IME = ime_on;
}

/* r4 is saved and restored by the original, so it is left unchanged. */
Next start_enableInterrupts(void) {
    enable_interrupts();
    RETURN_TO_CALLER();
}

/* ── disableInterrupts ── */
/* Globally disable interrupts by clearing the Interrupt Master Enable register. */
void disable_interrupts(void) {
    REG_IME = 0;
}

Next disableInterrupts(void) {
    disable_interrupts();
    RETURN_TO_CALLER();
}

/* ── iCopyBackgroundTiles ── */
enum { BG_BLOCK_SIDE = 32 }; /* cells per row and per column of a block */

/* Set in a column or row number that lies outside the block. */
#define OUTSIDE_BLOCK_MASK (~(BG_BLOCK_SIDE - 1u))

/* One background tile-id block, layout as this function uses it. */
typedef struct {
    u16 ids[BG_BLOCK_SIDE][BG_BLOCK_SIDE];
} BgTileIdBlock;

/* Copies a rectangle of 16-bit tile ids into the current 32x32 background
 * tile-id block. Cells outside 0..31 on either axis are skipped, but the
 * source pointer still advances past their ids. The source pointer is not
 * reset between rows, so ids are consumed in one continuous sequence. */
CopyTilesResult copy_background_tiles(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                      u32 height) {
    u32 end_col = start_col + width;
    u32 end_row = start_row + height;
    BgTileIdBlock *block = (BgTileIdBlock *)eToolkit.iBGTileIdBlocks_Ptr + block_index;
    u16 *tile_id = tile_ids_addr;
    u32 row = start_row;
    u32 offset = 0; /* byte offset of the last written cell, or the outside mask */
    u32 last = 0;   /* last tile id copied, or the combined position of a skipped cell */

    /* The original uses do-while loops, so the body always runs at least once. */
    do {
        u32 col = start_col;
        do {
            u32 position_bits = col | row;
            last = position_bits;
            /* Write only when both coordinates are inside the block. */
            if ((position_bits & OUTSIDE_BLOCK_MASK) == 0) {
                offset = row * sizeof(block->ids[0]) + col * sizeof(block->ids[0][0]);
                last = *tile_id;
                block->ids[row][col] = last;
            } else {
                offset = OUTSIDE_BLOCK_MASK;
            }
            tile_id++; /* advances for every cell, written or not */
            col++;
        } while ((s32)col < (s32)end_col);
        row++;
    } while ((s32)row < (s32)end_row);

    return (CopyTilesResult){
        .row = row,
        .end_col = end_col,
        .end_row = end_row,
        .block = (uintptr_t)block,
        .offset = offset,
        .tile_ptr = (uintptr_t)tile_id,
        .last = last,
    };
}

/* The original spills r0 to the stack and reloads it; r0 is only needed
 * inside the function, so the typed version passes it as a parameter and
 * does not reproduce that scratch slot. r0 is left untouched. */
Next iCopyBackgroundTiles(void) {
    CopyTilesResult res = copy_background_tiles(R0, R1, R2, G(u16, R3), R4, R5);
    R1 = res.row, R2 = res.offset, R3 = res.tile_ptr, R4 = res.end_col, R5 = res.end_row, R6 = res.block, R7 = res.last;
    /* The last flag-setting instruction is the loop's cmp r1, r5. */
    RETURN_TO_CALLER();
}

/* ── bg_fillTilemapRect_3005EBA ── */
enum {
    TILEMAP_WIDTH = 32,          /* cells per row of a tilemap */
    TILEMAP_LAYER_STRIDE = 0x800 /* bytes from one layer's tilemap to the next */
};

/* Set in a coordinate that lies outside the 32x32 map. */
#define OFF_MAP_BITS (~0x1Fu)

/* Writes `tile` into every cell of a width x height rectangle at (x0, y0) of
 * the 32x32 tilemap on `layer`. Cells outside the 32x32 map are skipped. */
FillRectResult fill_tilemap_rect(u32 x0, u32 y0, u32 layer, u32 tile, u32 width, u32 height) {
    FillRectResult out;
    u16 *tilemap = (u16 *)((u8 *)eToolkit.iBGTileIdBlocks_Ptr + layer * TILEMAP_LAYER_STRIDE);
    u16 *entries = tilemap;
    u32 x_end = x0 + width;
    u32 y_end = y0 + height;
    u32 x, y = y0;
    u32 cell = 0;
    u32 last_column = 0;

    do {
        x = x0;
        do {
            /* On-map test: x and y must both fit in the map. */
            last_column = x | y;
            cell = OFF_MAP_BITS;
            if ((last_column & OFF_MAP_BITS) == 0) {
                last_column = x << 1;
                cell = (y << 6) + last_column; /* 32 entries of 2 bytes per row */
                entries[y * TILEMAP_WIDTH + x] = tile;
            }
            x++;
        } while ((s32)x < (s32)x_end);
        y++;
    } while ((s32)y < (s32)y_end);

    out.y = y;
    out.cell = cell;
    out.x_end = x_end;
    out.y_end = y_end;
    return out;
}

Next bg_fillTilemapRect_3005EBA(void) {
    FillRectResult f = fill_tilemap_rect(R0, R1, R2, R3, R4, R5);
    R1 = f.y;
    R2 = f.cell;
    R4 = f.x_end, R5 = f.y_end;
    SET_FLAGS_CMP(f.y, f.y_end);
    RETURN_TO_CALLER();
}

/* ── palette_combineColorsCarryMask_3005F34 ── */
/* Mixes two values with a bit-sliced sum, masks and shifts the result down to
 * an 11-bit index, offsets it by k, and returns the combined value.
 * The bit meaning of the inputs is not known from this function alone. */
static u32 mix_values(u32 a, u32 b, u32 m, u32 mask, u32 k) {
    /* Bit-sliced sum of a and b, with the carry bits shifted up by one */
    u32 sum = ((a & b) << 1) + ((a ^ b) & m);

    /* Keep the masked low 16 bits, then take bits 5..15 as an 11-bit index */
    u32 index = ((sum & mask) & 0xFFFF) >> 5;

    /* Offset by k and scramble with k again */
    index = (index + k) ^ k;

    /* Subtract the index from the plain sum of a and b, then OR the index in */
    return ((a + b) - index) | index;
}

/* palette_combineColorsCarryMask_3005F34(r0 = a, r1 = b, r2 = m, r3 = mask, r8 = k) -> r0 */
Next palette_combineColorsCarryMask_3005F34(void) {
    R0 = mix_values(R0, R1, R2, R3, R8);
    RETURN_TO_CALLER();
}

/* ── palette_subtractColorsWithCarryMask_3005F56 ── */
/* palette_subtractColorsWithCarryMask_3005F56: 03005F56-03005F78 THUMB, bn6f asm38.s:628
 * r0 = a, r1 = b, r2 = c, r3 = mask, r8 = offset.
 * Returns (b | t) - (a | t), where t is an 11-bit value built from a, b, c, mask and offset.
 * The flags from the final SUBS are not read by callers, so the adapter does not set them. */
static u32 masked_mix_difference(u32 a, u32 b, u32 c, u32 mask, u32 offset) {
    u32 not_b = ~b;

    /* Bits where a is set and b is clear, shifted up one place. */
    u32 shifted = (a & not_b) << 1;

    /* Bits where a and b differ, restricted to c. */
    u32 differ_in_c = (not_b ^ a) & c;

    /* Keep the masked sum's low 16 bits, then take bits 5..15 as an 11-bit index. */
    u32 index = ((shifted + differ_in_c) & mask);
    index = (index << 16) >> 21;

    /* Offset and fold the index into a single value t. */
    u32 t = (index + offset) ^ offset;

    /* OR t into both operands, then return their difference. */
    u32 b_with_t = b | t;
    u32 a_with_t = a | t;
    return b_with_t - a_with_t;
}

/* palette_subtractColorsWithCarryMask_3005F56(r0 = a, r1 = b, r2 = c, r3 = mask, r8 = offset) -> r0 */
Next palette_subtractColorsWithCarryMask_3005F56(void) {
    R0 = masked_mix_difference(R0, R1, R2, R3, R8);
    RETURN_TO_CALLER();
}

/* ── color_lerpTowardWhite ── */
/* BGR555 colours hold three 5-bit channels: red in bits 0-4, green in 5-9, blue in 10-14. */
enum {
    BGR555_CHANNEL_MAX = 31,    /* largest value of one 5-bit channel */
    BGR555_CHANNEL_MASK = 0x1F, /* isolates one 5-bit channel */
};

/* One colour channel of the fade: (31 - c) * factor / 16, computed in 32 bits
 * as the original does (channel shifted up by 12, then multiplied, then >> 16). */
static u32 fade_channel_toward_white(u32 channel5, u32 factor) {
    u32 inverted = BGR555_CHANNEL_MAX - channel5;
    return ((inverted << 12) * factor) >> 16;
}

/* Blend a BGR555 colour toward white. Each 5-bit channel is scaled by its own
 * factor, the scaled channels are repacked into BGR555 positions, and the
 * original colour value is added to the result. */
static u32 color_lerp_toward_white(u32 color, u32 factorR, u32 factorG, u32 factorB) {
    u32 red = color & BGR555_CHANNEL_MASK;
    u32 green = (color >> 5) & BGR555_CHANNEL_MASK;
    u32 blue = (color >> 10) & BGR555_CHANNEL_MASK;

    u32 red_out = fade_channel_toward_white(red, factorR);
    u32 green_out = fade_channel_toward_white(green, factorG);
    u32 blue_out = fade_channel_toward_white(blue, factorB);

    u32 packed = red_out | (green_out << 5) | (blue_out << 10);
    return color + packed;
}

/* color_lerpTowardWhite(r1 = factor, r2 = green factor, r3 = blue factor, r5 = colour) -> r0
 * Also leaves r8 = colour and r12 = red factor (the original's copy of r1). */
Next color_lerpTowardWhite(void) {
    R0 = color_lerp_toward_white(R5, R1, R2, R3);
    R8 = R5;
    R12 = R1;
    RETURN_TO_CALLER();
}

/* ── palette_subtractScaledColor_3005FFA ── */
/* One 5-bit colour channel: red at bit 0, green at bit 5, blue at bit 10 of a BGR555 colour. */
enum {
    CHANNEL_MASK = 0x1F,
    GREEN_SHIFT = 5,
    BLUE_SHIFT = 10,
};

/* Subtract a colour-scaled copy of a 15-bit BGR colour from the colour itself.
 * Each 5-bit channel (red bits 0-4, green 5-9, blue 10-14) is multiplied by its
 * 16.16 fixed-point scale factor and shifted back into place. */
static u32 subtract_scaled_color(u32 color, u32 red_scale, u32 green_scale, u32 blue_scale) {
    u32 red = color & CHANNEL_MASK;
    u32 green = (color >> GREEN_SHIFT) & CHANNEL_MASK;
    u32 blue = (color >> BLUE_SHIFT) & CHANNEL_MASK;

    u32 scaled_red = ((red << 12) * red_scale) >> 16;
    u32 scaled_green = (((green << 12) * green_scale) >> 16) << GREEN_SHIFT;
    u32 scaled_blue = (((blue << 12) * blue_scale) >> 16) << BLUE_SHIFT;

    u32 scaled = scaled_red | scaled_green | scaled_blue;
    return color - scaled;
}

/* palette_subtractScaledColor_3005FFA(r1, r2, r3 = channel scales, r5 = colour) -> r0 = colour - scaled colour, r8 = colour */
Next palette_subtractScaledColor_3005FFA(void) {
    R0 = subtract_scaled_color(R5, R1, R2, R3);
    R8 = R5;
    RETURN_TO_CALLER();
}

/* ── sprite_acquireObjPaletteSlot ── */
void tint_colors(u32 color, bool subtract, u16 *colors, s32 byte_count);

/* What the tint leaves in r3 and r6, which the callers hand on. */
enum { CARRY_BITS_LEFT_BY_TINT = 0x8420, OFFSET_LEFT_BY_TINT = -2 };

ThresholdCompare compare_with_threshold(s32 value);
typedef struct {
    u32 at_or_above;
    bool v;
} call_sub_3006428_result;
/* generated wrapper: sprite_isAtOrAboveByte20098A8_3006428 calls its typed function compare_with_threshold directly (C values, no guest registers) */
static inline call_sub_3006428_result call_sub_3006428(u32 r1) {
    ThresholdCompare result = compare_with_threshold((s32)r1);
    return (call_sub_3006428_result){
        result.at_or_above,
        ((((u32)r1 ^ (u32)result.threshold) & ((u32)r1 ^ ((u32)r1 - (u32)result.threshold))) >> 31) != 0};
}

/* sprite_acquireObjPaletteSlot: 03006108-030061A8, bn6f asm38.s:880
 *
 * Finds the saved palette slot for an object's sprite palette, or saves the palette
 * in a new slot. An object with a colour shader is matched using a shaded copy of
 * its palette. Returns the slot index, or 0xF if the table is full.
 */

#define PALETTE_SLOT_BYTES    32   /* one 16-colour palette: 8 words */
#define PALETTE_SLOT_MAX      15   /* the saved-palette table holds 15 entries */
#define PALETTE_SLOT_FULL     0xF  /* returned when the table is full */
#define PALETTE_LAST_WORD_OFF 0x1C /* palettes are compared and copied from word 7 down to word 0 */
#define PALETTE_LOOP_EXIT     (-4) /* counter value left behind by a downward word loop */
#define OBJ_PALETTE_IN_USE    0x10 /* bit set in the object's byte at +3 */

typedef struct {
    u32 slot;   /* r0: slot index, 0xF if full, or the source palette address */
    u32 count;  /* r4: saved-palette count on exit */
    u32 object; /* r5 and r8 on exit */
    u32 r3;     /* r3 left by the original */
    u32 r6;     /* r6 left by the original's loops */
    bool v;     /* V flag left by the last flag-setting instruction */
} PaletteSlotResult;

typedef struct {
    s32 index; /* matching slot, or the first free slot */
    bool found;
    s32 r6; /* r6 left by the compare loop */
} PaletteScan;

/* Source palette for this object: ((obj+0x1C)->+4 + 4) + obj+0x18 + 32*(obj+4 + obj+5). */
static u32 object_palette_source(ObjectSprite *object) {
    u32 base = LD32((u32)(uintptr_t)object->AnimationSubFramePtr + 4) + 4;
    u32 row = (object->PaletteIndex + object->PaletteRowIndex) * PALETTE_SLOT_BYTES;
    return base + (u32)(uintptr_t)object->AnimationResourcePtr + row;
}

/* Copies one palette, from word 7 down to word 0 as the original does. */
static void copy_palette_words(u32 dst, u32 src) {
    s32 off;
    for (off = PALETTE_LAST_WORD_OFF; off >= 0; off -= 4) {
        ST32(dst + off, LD32(src + off));
    }
}

/* Compares a saved palette with src, from word 7 down to word 0.
 * Returns the offset of the first differing word, or PALETTE_LOOP_EXIT if all match. */
static s32 palette_mismatch_offset(u32 slot, u32 src) {
    s32 off;
    for (off = PALETTE_LAST_WORD_OFF; off >= 0; off -= 4) {
        if (LD32(slot + off) != LD32(src + off)) {
            return off;
        }
    }
    return PALETTE_LOOP_EXIT;
}

/* Index of the first saved palette equal to src. If none matches, index is the
 * first free slot (0 when the table is empty). */
static PaletteScan scan_saved_palettes(u32 src, s32 count, s32 r6_in) {
    PaletteScan scan;
    s32 i;
    scan.found = false;
    scan.r6 = r6_in;
    for (i = 0; i < count; i++) {
        s32 off = palette_mismatch_offset(A_byte_3001550 + i * PALETTE_SLOT_BYTES, src);
        scan.r6 = off;
        if (off < 0) {
            scan.found = true;
            break;
        }
    }
    scan.index = i;
    return scan;
}

static PaletteSlotResult acquire_obj_palette_slot(ObjectSprite *object, u32 r3_in, u32 r6_in) {
    PaletteSlotResult res;
    u32 src = object_palette_source(object);
    ObjectSprite *obj = object;
    u32 r3 = r3_in;
    u32 r6 = r6_in;
    s32 count = dword_200F340;
    u16 shader = object->ColorShader;
    u32 slot = PALETTE_SLOT_FULL;
    bool v = false;

    /* With a colour shader, match and store a shaded copy of the palette. */
    if (shader != 0) {
        copy_palette_words(A_iPallete3001750, src);
        tint_colors(shader, shader >> 15, G(u16, A_iPallete3001750), 0x20);
        src = A_iPallete3001750;
        r3 = CARRY_BITS_LEFT_BY_TINT;
        r6 = OFFSET_LEFT_BY_TINT;
    }

    if (count >= PALETTE_SLOT_MAX) {
        /* Table full: r3 and r6 keep the values from above. */
        slot = PALETTE_SLOT_FULL;
    } else {
        PaletteScan scan = scan_saved_palettes(src, count, r6);
        r6 = scan.r6;

        if (scan.found) {
            slot = scan.index;
            r3 = LD32(src); /* the compare loop's last load: word 0 of the palette */
        } else {
            call_sub_3006428_result room = call_sub_3006428(scan.index);
            r3 = room.at_or_above;

            if (room.at_or_above != 0) {
                /* Pool has room: mark the object as using a palette slot. */
                obj->SpriteFlags2 = obj->SpriteFlags2 | OBJ_PALETTE_IN_USE;
                obj->SpriteRenderDataPtr = 0;
                slot = src;
                v = room.v;
            } else {
                /* Save the palette in the new slot and bump the count. */
                copy_palette_words(A_byte_3001550 + scan.index * PALETTE_SLOT_BYTES, src);
                count = count + 1;
                dword_200F340 = count;
                slot = scan.index;
                r6 = PALETTE_LOOP_EXIT;
            }
        }
    }

    res.slot = slot;
    res.count = count;
    res.object = (u32)(uintptr_t)obj;
    res.r3 = r3;
    res.r6 = r6;
    res.v = v;
    return res;
}

Next sprite_acquireObjPaletteSlot(void) {
    PaletteSlotResult res = acquire_obj_palette_slot(G(ObjectSprite, R5), R3, R6);
    R0 = res.slot;
    R4 = res.count;
    R5 = R8 = res.object;
    R3 = res.r3, R6 = res.r6;
    R7 = A_dword_200F340;
    /* Only V is an output: it is set only on the room path. Operands (0x80000000, 1)
     * overflow; (0, 0) does not. */
    SET_FLAGS_CMP((u32)res.v << 31, (u32)res.v);
    RETURN_TO_CALLER();
}

/* ── sprite_findTableValueByKey_30061A8 ── */
typedef struct {
    u32 value;
    u32 not_found;
} TableLookup;

/* Search the sprite table by key. An empty table preserves the caller's last key. */
static TableLookup find_table_entry(u32 key, u32 last_key) {
    u32 remaining = dword_20093A8;
    Rec_dword_200A890 *entry = dword_200A890;

    while (remaining != 0) {
        last_key = entry->unk_00;
        if (key == last_key) {
            return (TableLookup){.value = entry->unk_04, .not_found = 0};
        }
        --remaining;
        ++entry;
    }

    return (TableLookup){.value = 1, .not_found = 1};
}

Next sprite_findTableValueByKey_30061A8(void) {
    TableLookup result = find_table_entry(R7, R3);
    R0 = result.value;
    SET_FLAGS_NZ(result.not_found);
    RETURN_TO_CALLER();
}

/* ── sprite_pushGfxRequest ── */
/* Append one 8-byte GFX request to the sprite request queue. The queue entry count lives at
 * dword_20093A8 and the entries are the dword_200A890 records, each two words. */
static void push_gfx_request(u32 first_word, u32 second_word) {
    u32 entry_count = dword_20093A8 + 1;
    dword_20093A8 = entry_count;

    u32 entry_index = entry_count - 1;
    dword_200A890[entry_index].unk_00 = first_word;
    dword_200A890[entry_index].unk_04 = second_word;
}

Next sprite_pushGfxRequest(void) {
    push_gfx_request(R7, R6);
    RETURN_TO_CALLER();
}

/* ── sprite_projectWorldToScreen_300631C ── */
s32 check_z_coord_modifiers(u32 object);

enum {
    SPRITE_FLAG_RAW_Z = 0x04,   /* sprite flag bit: use the stored Z for both heights */
    CAMERA_Z_BIAS = 0x00800000, /* added to camera Z before taking whole pixels */
    SCREEN_ORIGIN_X = 0x78,     /* screen X of a point level with the camera */
    SCREEN_ORIGIN_Y = 0x52      /* base of the two screen Y bytes */
};

typedef struct {
    u32 screen_x; /* also stored in the sprite */
    u32 offset_a; /* screen Y byte from the object's Z */
    u32 offset_b; /* screen Y byte from the Z term */
    u32 rel_x;    /* object X minus camera X */
    u32 z_term;   /* Z used for the second screen Y byte */
} SpriteProjection;

/* Whole-pixel part of a signed 16.16 coordinate. */
static u32 to_whole_pixels(u32 value) {
    return (s32)value >> 16;
}

/* Place a sprite on screen from an object's world position (X, Y, Z) relative
 * to the camera's next position. */
static SpriteProjection project_sprite_to_screen(Rec_project_sprite_to_screen_obj_pos *obj_pos,
                                                 Rec_project_sprite_to_screen_sprite *sprite) {
    SpriteProjection out;
    u32 z_term;

    /* The flag means use the stored Z directly; otherwise run the Z modifier. */
    if (sprite->unk_03 & SPRITE_FLAG_RAW_Z) {
        z_term = obj_pos->unk_08;
    } else {
        z_term = check_z_coord_modifiers((uintptr_t)obj_pos) << 16;
    }

    Camera *cam = eToolkit.CameraPtr;
    u32 cam_x = cam->nextX_3c;
    u32 cam_y = cam->nextY_40;
    u32 cam_z = cam->nextZ_44;

    u32 rel_x = obj_pos->unk_00 - cam_x;
    u32 rel_y = obj_pos->unk_04 - cam_y;

    /* Screen X = (rel_x + rel_y) in whole pixels, from the screen origin. */
    out.screen_x = to_whole_pixels(rel_x + rel_y) + SCREEN_ORIGIN_X;
    sprite->unk_0C = out.screen_x;

    /* Half the difference of the relative Y and X terms. */
    u32 half_diff = (s32)(rel_y - rel_x) >> 1;

    /* Halfword from camera Z (biased) plus the half difference. */
    sprite->unk_0A = to_whole_pixels(cam_z + CAMERA_Z_BIAS + half_diff);

    /* Z is read here, after the sprite stores. */
    u32 z_now = obj_pos->unk_08;
    out.offset_a = to_whole_pixels(half_diff - z_now + cam_z) + SCREEN_ORIGIN_Y;
    sprite->unk_0E = out.offset_a;

    out.offset_b = to_whole_pixels(half_diff - z_term + cam_z) + SCREEN_ORIGIN_Y;
    sprite->unk_0F = out.offset_b;

    out.rel_x = rel_x;
    out.z_term = z_term;
    return out;
}

/* sprite_projectWorldToScreen_300631C(r0 = object position ptr, r5 = sprite ptr) -> r1 r6 r7 r8 r9 */
Next sprite_projectWorldToScreen_300631C(void) {
    u32 object = R0, sprite = R5, return_address = LR;
    SpriteProjection p = project_sprite_to_screen(G(Rec_project_sprite_to_screen_obj_pos, object),
                                                  G(Rec_project_sprite_to_screen_sprite, sprite));
    R0 = object, R5 = sprite, LR = return_address;
    R1 = p.screen_x;
    R6 = p.offset_a, R7 = p.offset_b;
    R8 = p.rel_x, R9 = p.z_term;
    RETURN_TO_CALLER();
}

/* ── sprite_projectFromCamera ── */
/* Screen-space origin added to projected X and Y, and sprite flag bits used by the projection. */
#define SPRITE_SCREEN_X_ORIGIN       0x78
#define SPRITE_SCREEN_Y_ORIGIN       0x50
#define LEFTOVER_COUNT_VALUE         4
#define FACING_BITS_MASK             0x30u
#define FACING_MIRROR_FLIP           0x10u
#define FLAG16_KEEP_FACING_ON_MIRROR 0x2
#define FLAG3_FINAL_Y_FOR_BYTE_F     0x20
#define FLAG3_PROJECTED_Y_FROM_FINAL 0x4

/* Projects a sprite's world position into screen space using the camera.
 * Writes the screen X, Y, and depth-adjusted values into the sprite record.
 * Returns the values the original leaves behind. */
typedef struct {
    u32 x;              /* screen X, mirrored if requested, plus the screen X origin */
    u32 leftover_count; /* always LEFTOVER_COUNT_VALUE, left behind by the original's last mov */
    u32 y;              /* final Y after subtracting depth */
    u32 projected_y;    /* screen Y, or final Y when the sprite's projection-from-final flag is set */
} ProjectedSprite;

static ProjectedSprite project_sprite_from_camera(Rec_project_sprite_from_camera_pos *pos,
                                                  Rec_project_sprite_from_camera_sprite *sprite, bool mirrored) {
    Camera *cam = eToolkit.CameraPtr;

    /* Screen X: world X minus camera X (16.16 fixed point, shake included). */
    u32 scroll_x = (s32)(cam->nextX_3c + cam->MirrorShakeCorrectionX) >> 16;
    u32 x = pos->unk_02 - scroll_x;
    if (mirrored) {
        x = 0 - x;
    }

    /* Facing bits of sprite[+0x13] come from sprite[+0x16].
     * A mirrored sprite flips the mirror bit unless the keep-facing flag is set. */
    u32 flags16 = sprite->unk_16;
    u32 facing_bits;
    if (mirrored && (flags16 & FLAG16_KEEP_FACING_ON_MIRROR) == 0) {
        facing_bits = (flags16 ^ FACING_MIRROR_FLIP) & FACING_BITS_MASK;
    } else {
        facing_bits = flags16 & FACING_BITS_MASK;
    }
    sprite->unk_13 = (sprite->unk_13 & ~FACING_BITS_MASK) | facing_bits;

    x += SPRITE_SCREEN_X_ORIGIN;
    sprite->unk_0C = x;

    /* Screen Y: world Y minus camera Y, offset by the screen Y origin. */
    u32 scroll_y = (s32)cam->nextY_40 >> 16;
    u32 screen_y = pos->unk_06 - scroll_y + SPRITE_SCREEN_Y_ORIGIN;
    sprite->unk_0A = screen_y;

    /* Depth: subtracting it from screen Y gives the final Y. */
    u32 scroll_z = (s32)cam->nextZ_44 >> 16;
    u32 depth = pos->unk_0A - scroll_z;
    u32 final_y = screen_y - depth;
    sprite->unk_0E = final_y;
    sprite->unk_0F = screen_y;

    /* sprite[+3] bit 5 selects final Y for the byte at [+0xF]. */
    u32 flags3 = sprite->unk_03;
    if (flags3 & FLAG3_FINAL_Y_FOR_BYTE_F) {
        sprite->unk_0F = final_y;
    }

    /* sprite[+3] bit 2 selects final Y as the projected Y result. */
    u32 projected_y = screen_y;
    if (flags3 & FLAG3_PROJECTED_Y_FROM_FINAL) {
        projected_y = final_y;
    }

    return (ProjectedSprite){.x = x, .leftover_count = LEFTOVER_COUNT_VALUE, .y = final_y, .projected_y = projected_y};
}

/* sprite_projectFromCamera: r0 = position record, r4 = mirror flag, r5 = sprite record
 * -> r1 = screen X, r2 = leftover count, r6 = final Y, r7 = projected Y */
Next sprite_projectFromCamera(void) {
    ProjectedSprite p = project_sprite_from_camera(G(Rec_project_sprite_from_camera_pos, R0),
                                                   G(Rec_project_sprite_from_camera_sprite, R5), R4 != 0);
    R1 = p.x;
    R2 = p.leftover_count;
    R6 = p.y;
    R7 = p.projected_y;
    RETURN_TO_CALLER();
}

/* ── sprite_checkTileIndexInRange ── */
/* Sprite tile-index range check. The table base 0x30 is subtracted from the
 * sprite's 16-bit tile index, then the caller's tile offset is added. The result
 * is compared, as a signed value, against the limit kept in the sprite settings
 * block. */
#define SPRITE_TILE_INDEX_BASE 0x30

typedef struct {
    u32 cmpLhs; /* first operand of the CMP that sets C and V */
    u32 cmpRhs; /* second operand of that CMP */
    u32 result; /* 1 if index >= limit (signed), else 0 */
} TileRangeResult;

static TileRangeResult check_tile_index_in_range(const u16 *spriteTileIndex, u32 tileOffset) {
    TileRangeResult res;
    u32 tileIndex = *spriteTileIndex - SPRITE_TILE_INDEX_BASE + tileOffset;
    u32 limit = byte_20098A8.unk_02;

    res.cmpLhs = tileIndex;
    res.cmpRhs = limit;
    res.result = ((s32)tileIndex >= (s32)limit) ? 1 : 0;
    return res;
}

/* sprite_checkTileIndexInRange(r0 = sprite pointer, r4 = offset) -> r3 */
Next sprite_checkTileIndexInRange(void) {
    TileRangeResult res = check_tile_index_in_range(G(u16, R0), R4);
    SET_FLAGS_CMP(res.cmpLhs, res.cmpRhs); /* C and V come from the CMP */
    SET_FLAGS_NZ(res.result);              /* the final MOV sets only N and Z */
    R3 = res.result;
    RETURN_TO_CALLER();
}

/* ── sprite_isAtOrAboveByte20098A8_3006428 ── */
/* Threshold for sprite_isAtOrAboveByte20098A8_3006428: the byte at 0x020098A8 and the result of comparing
 * a signed value against it. The adapter needs the threshold to set the flags. */

ThresholdCompare compare_with_threshold(s32 value) {
    ThresholdCompare result;
    result.threshold = byte_20098A8.unk_00;
    if (value >= (s32)result.threshold) {
        result.at_or_above = 1;
    } else {
        result.at_or_above = 0;
    }
    return result;
}

/* sprite_isAtOrAboveByte20098A8_3006428(r1 = value) -> r3 = 1 if value >= threshold, else 0 */
Next sprite_isAtOrAboveByte20098A8_3006428(void) {
    ThresholdCompare cmp = compare_with_threshold((s32)R1);
    R3 = cmp.at_or_above;
    RETURN_TO_CALLER();
}

/* ── sprite_transformPieceOffsets ── */
/* sprite_transformPieceOffsets (bn6f): offsets of one sprite piece, optionally
 * transformed by the piece's rotation/scale entry.
 *
 * The byte tables are read through IWRAM_ROM() as the original's code path does.
 * The original's push/pop of its two result temporaries (scratch stack words
 * below SP, never read back by the caller) is not reproduced. */

#define TRANSFORM_FLIP_MASK (3u << 8)     /* any of these bits: transformed path */
#define TRANSFORM_SIDE_BIT  (0x20u << 24) /* added when the object is on side 1 */

enum {
    PIECE_TABLE_COLUMNS = 4,        /* bytes per row of the piece correction tables */
    PIECE_TABLE_ROW_MASK = 0xF,     /* table row bits of piece byte 4 */
    PIECE_TABLE_COLUMN_MASK = 0xF,  /* table column bits of piece byte 3 */
    OBJECT_PIECE_FLIP_X = 0x10,     /* header byte 0x13: mirror horizontally */
    OBJECT_PIECE_FLIP_Y = 0x20,     /* header byte 0x13: mirror vertically */
    OBJECT_ENTRY_INDEX_MASK = 0x3E, /* header byte 0x13: rotation/scale entry number, times two */
    SIDE_1_ENTRY_OFFSET = 0x10,     /* side 1 uses the entries this far further on */
    ANGLE_QUARTER_TURN = 0x40       /* in 256ths of a turn */
};

/* Results: y goes in r0, x in r1; transform and side are r6 and r7 as the caller left them. */
typedef struct {
    s32 y;
    s32 x;
    u32 transform;
    u32 side;
} PieceOffsets;

static s32 wrap_mul(s32 a, s32 b) {
    return a * (u32)b;
}
static s32 wrap_add(s32 a, s32 b) {
    return a + (u32)b;
}

/* Signed byte from a 4-column table: row from piece byte 4 (low nibble),
 * column from piece byte 3 (low nibble). */
static s32 piece_table_s8(const s8 *table, Rec_piece_offsets_plain_piece *piece) {
    u32 row = piece->unk_04 & PIECE_TABLE_ROW_MASK;
    u32 column = piece->unk_03 & PIECE_TABLE_COLUMN_MASK;
    return table[row * PIECE_TABLE_COLUMNS + column];
}

/* Untransformed piece: raw offsets, with the object's two flip flags
 * each mirroring one axis and adding a per-piece correction. */
static PieceOffsets piece_offsets_plain(Rec_piece_offsets_plain_piece *piece, Rec_piece_offsets_plain_object *object,
                                        u32 transform, u32 side) {
    PieceOffsets out;
    u32 object_flags = object->unk_13;
    s32 x = piece->unk_01;
    s32 y = piece->unk_02;

    if (object_flags & OBJECT_PIECE_FLIP_X) {
        x = -x + piece_table_s8(byte_300670C_rom, piece);
    }
    if (object_flags & OBJECT_PIECE_FLIP_Y) {
        y = -y + piece_table_s8(byte_3006718_rom, piece);
    }

    out.x = x;
    out.y = y;
    out.transform = transform;
    out.side = side;
    return out;
}

/* Transformed piece: rotate the piece's offset by the entry's angle and scale them. */
static PieceOffsets piece_offsets_transformed(Rec_piece_offsets_plain_piece *piece,
                                              Rec_piece_offsets_plain_object *object, u32 transform, u32 side) {
    PieceOffsets out;
    u32 entry_index = (object->unk_13 & OBJECT_ENTRY_INDEX_MASK) >> 1;
    S200A6F0 *entry;
    u32 angle;
    s32 scale_x, scale_y, sin_v, cos_v;
    s32 dx, dy, sum_x, sum_y;

    if (side == 1) {
        transform = transform + TRANSFORM_SIDE_BIT; /* original uses ADD, not OR */
        entry_index += SIDE_1_ENTRY_OFFSET;
    } else {
        transform &= ~TRANSFORM_SIDE_BIT;
    }

    entry = &(&word_200A6F0)[entry_index];
    angle = ((entry->RotationAngle + ANGLE_QUARTER_TURN) & 0xFF) << 1; /* byte offset into 16-bit trig tables */
    scale_x = entry->ScreenScaleX;
    scale_y = entry->ScreenScaleY;
    sin_v = (s16)math_sinTable[angle / sizeof(*math_sinTable)];
    cos_v = math_cosTable[angle / sizeof(*math_cosTable)];

    dx = piece->unk_01 - piece_table_s8(byte_30066F4_rom, piece);
    dy = piece->unk_02 - piece_table_s8(byte_3006700_rom, piece);

    sum_x = wrap_add(wrap_mul(wrap_mul(dx, scale_x), sin_v), wrap_mul(wrap_mul(dy, scale_y), cos_v));
    sum_y = wrap_add(wrap_mul(wrap_mul(dx, scale_x), -cos_v), wrap_mul(wrap_mul(dy, scale_y), sin_v));

    out.x = (sum_x >> 12) + piece_table_s8(byte_300670C_rom, piece);
    out.y = (sum_y >> 12) + piece_table_s8(byte_3006718_rom, piece);
    out.transform = transform;
    out.side = side;
    return out;
}

static PieceOffsets transform_piece_offsets(Rec_piece_offsets_plain_piece *piece,
                                            Rec_piece_offsets_plain_object *object, u32 transform, u32 side) {
    if (transform & TRANSFORM_FLIP_MASK) {
        return piece_offsets_transformed(piece, object, transform, side);
    }
    return piece_offsets_plain(piece, object, transform, side);
}

Next sprite_transformPieceOffsets(void) {
    PieceOffsets out =
        transform_piece_offsets(G(Rec_piece_offsets_plain_piece, R2), G(Rec_piece_offsets_plain_object, R5), R6, R7);
    R0 = (u32)out.y;
    R1 = (u32)out.x;
    R6 = out.transform;
    R7 = out.side;
    RETURN_TO_CALLER();
}

/* ── _sprite_loadAnimationData ── */
/* Animation sub-frame data for one sprite, plus the values the adapter needs to reproduce the
 * original's final flags. */

enum { SPRITE_FLAGS2_ALTERNATE_LAYOUT = 0x80 };

#define SIGN_BIT 0x80000000u

/* A table of byte offsets, each relative to a base inside the animation resource
 * (layout as this function uses it). */
typedef struct {
    u32 Offset[1];
} AnimOffsetTable;

/* Palette data of one frame (layout as this function uses it). */
typedef struct {
    u8 pad_00[4];
    u8 RowInHighNibble;
} PaletteEntry;

/* Loads the sub-frame and frame pointers for a sprite, stores the frame duration
 * and attribute flags, and sets the palette row index. Sprites with the
 * alternate-layout bit set in SpriteFlags2 use the other sub-frame layout. */
AnimLoadResult load_animation_frame(ObjectSprite *sprite) {
    AnimLoadResult res;
    AnimOffsetTable *resource = (AnimOffsetTable *)sprite->AnimationResourcePtr;
    Rec_load_animation_frame_subframe *subframe;
    AnimOffsetTable *frame_table;
    Rec_load_animation_frame_frame *frame;

    if ((sprite->SpriteFlags2 & SPRITE_FLAGS2_ALTERNATE_LAYOUT) == 0) {
        /* Normal sprites: the sub-frame is the first entry of the resource. */
        subframe = (Rec_load_animation_frame_subframe *)((u8 *)resource + resource->Offset[0]);
        sprite->AnimationSubFramePtr = (Rec_get_shadow_offset_subframe *)subframe;

        frame_table = (AnimOffsetTable *)((u8 *)resource + subframe->unk_08);
        frame = (Rec_load_animation_frame_frame *)((u8 *)frame_table + frame_table->Offset[sprite->AnimationIndex]);
        sprite->AnimFrameDataPtr = (u8 *)frame;
        sprite->AnimFrameTimer = frame->unk_01;
        sprite->FrameFlags = frame->unk_02;
    } else {
        /* Flagged sprites: the sub-frame is selected by the animation index,
         * and duration and attributes come from the sub-frame header. */
        subframe = (Rec_load_animation_frame_subframe *)((u8 *)resource + resource->Offset[sprite->AnimationIndex]);
        sprite->AnimationSubFramePtr = (Rec_get_shadow_offset_subframe *)subframe;

        frame_table = (AnimOffsetTable *)((u8 *)resource + subframe->unk_08);
        frame = (Rec_load_animation_frame_frame *)((u8 *)frame_table + frame_table->Offset[0]);
        sprite->AnimFrameDataPtr = (u8 *)frame;
        sprite->AnimFrameTimer = subframe->unk_10;
        sprite->FrameFlags = subframe->unk_12;
    }

    /* Common tail: the palette row comes from the palette table entry for this frame. */
    {
        u32 palette_offset = subframe->unk_0C;
        AnimOffsetTable *palette_table = (AnimOffsetTable *)((u8 *)resource + palette_offset);
        u32 table_address = (uintptr_t)palette_table;
        u32 loaded = palette_table->Offset[frame->unk_00];
        PaletteEntry *palette = (PaletteEntry *)((u8 *)palette_table + loaded);
        u32 sum = (uintptr_t)palette;
        u32 palette_byte = palette->RowInHighNibble;
        u32 row = palette_byte >> 4;
        bool carry = ((palette_byte >> 3) & 1) != 0;
        bool overflow = (((loaded ^ sum) & (table_address ^ sum)) >> 31) != 0;
        u32 flag_a;
        u32 flag_b;

        sprite->PaletteRowIndex = row;

        /* Pick add operands whose sum is the row, with the carry and overflow
         * the original leaves behind. Overflow without carry cannot be produced
         * by any add whose result is the row, so that one case keeps carry = 0
         * and V = 0. */
        if (!carry) {
            flag_a = 0;
            flag_b = row;
        } else if (!overflow) {
            flag_a = -1;
            flag_b = row + 1;
        } else {
            flag_a = SIGN_BIT;
            flag_b = SIGN_BIT + row;
        }

        res.palette_offset = palette_offset;
        res.palette_row = row;
        res.sum = sum;
        res.subframe = (uintptr_t)subframe;
        res.flag_a = flag_a;
        res.flag_b = flag_b;
    }
    return res;
}

/* _sprite_loadAnimationData: r5 = sprite -> r0..r3. */
Next _sprite_loadAnimationData(void) {
    AnimLoadResult res = load_animation_frame(G(ObjectSprite, R5));
    R0 = res.palette_offset;
    R1 = res.palette_row;
    R2 = res.sum;
    R3 = res.subframe;
    RETURN_TO_CALLER();
}

/* ── _sprite_update ── */
#define SPRITE_FLAG2_SUB_FRAME 0x80 /* SpriteFlags2 bit 7: play the sub-frame list */
#define FRAME_FLAG_END         0x80 /* frame flag bit 7: end marker, do not advance */
#define FRAME_FLAG_RELOAD      0x40 /* frame flag bit 6: reload the animation data */

enum {
    FRAME_INDEX = 0,        /* AnimFrameDataPtr entry: frame record index */
    FRAME_DURATION = 1,     /* AnimFrameDataPtr entry: ticks to show it */
    FRAME_FLAGS = 2,        /* AnimFrameDataPtr entry: frame flags */
    FRAME_SIZE = 3,         /* bytes per AnimFrameDataPtr entry */
    RECORD_PALETTE_BYTE = 4 /* frame record: palette row in the high nibble */
};

/* AnimationSubFramePtr record, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 FrameListOffset; /* 0x08: offset of the frame list table in the animation resource */
    u8 pad_0C[4];
    u8 Duration; /* 0x10 */
    u8 pad_11[1];
    u8 Flags; /* 0x12 */
    u8 pad_13[1];
} AnimSubFrame;

AnimLoadResult load_animation_frame(ObjectSprite *sprite);

/* The address the given number of bytes into the animation resource or one of its tables. */
static u8 *resource_at(void *base, u32 offset) {
    u8 *bytes = base;
    return bytes + offset;
}

/* The C and V the update leaves: x such that x + x produces them. C is the last bit shifted out of the palette byte, V the
 * signed overflow of the addition that gave the record's address. */
static u32 sprite_update_carry_overflow(const u8 *record, const u32 *table) {
    u32 table_address = (uintptr_t)table;
    u32 record_offset = (uintptr_t)record - table_address;
    u32 overflow = (~(record_offset ^ table_address) & (table_address ^ (uintptr_t)record)) >> 31;
    u32 carry = (record[RECORD_PALETTE_BYTE] >> 3) & 1;
    return carry << 31 | (carry ^ overflow) << 30;
}

/* Tick the sprite's animation, stepping frames as they run out, then pick up the
 * palette row of the frame now showing. Returns the frame table offset, the palette
 * row, the frame record and the last sub-frame record or reload result (else the
 * value passed in). */
SpriteUpdateResult update_sprite_animation(ObjectSprite *sprite, u32 sub_frame_in) {
    u32 last_sub_frame = sub_frame_in;

    /* Count the current frame down; keep advancing while it has run out. */
    for (;;) {
        s32 time_left = sprite->AnimFrameTimer - 1;
        sprite->AnimFrameTimer = time_left;
        if (time_left >= 0) {
            break;
        }

        u32 frame_flags;
        if ((sprite->SpriteFlags2 & SPRITE_FLAG2_SUB_FRAME) == 0) {
            /* Plain frame list: step to the next entry. */
            u8 *frame = sprite->AnimFrameDataPtr;
            frame_flags = frame[FRAME_FLAGS];
            if ((frame_flags & FRAME_FLAG_END) == 0) {
                frame += FRAME_SIZE;
                sprite->AnimFrameDataPtr = frame;
                sprite->AnimFrameTimer = frame[FRAME_DURATION];
                sprite->FrameFlags = frame[FRAME_FLAGS];
                continue;
            }
        } else {
            /* Sub-frame list: step to the next record and point at its frame data. */
            AnimSubFrame *sub_frame = (AnimSubFrame *)sprite->AnimationSubFramePtr;
            last_sub_frame = (uintptr_t)sub_frame;
            frame_flags = sub_frame->Flags;
            if ((frame_flags & FRAME_FLAG_END) == 0) {
                sub_frame++;
                last_sub_frame = (uintptr_t)sub_frame;
                sprite->AnimationSubFramePtr = (Rec_get_shadow_offset_subframe *)sub_frame;
                u32 *frame_lists = (u32 *)resource_at(sprite->AnimationResourcePtr, sub_frame->FrameListOffset);
                sprite->AnimFrameDataPtr = resource_at(frame_lists, frame_lists[0]);
                sprite->AnimFrameTimer = sub_frame->Duration;
                sprite->FrameFlags = sub_frame->Flags;
                continue;
            }
        }

        /* End marker: reload the animation if asked, else hold for one more tick. */
        if (frame_flags & FRAME_FLAG_RELOAD) {
            last_sub_frame = load_animation_frame(sprite).subframe;
        } else {
            sprite->AnimFrameTimer = 1;
        }
    }

    /* Look up the current frame's record and take its palette row (high nibble). */
    u32 index = sprite->AnimFrameDataPtr[FRAME_INDEX];
    u32 table_offset = sprite->AnimationSubFramePtr->unk_0C;
    u32 *table = (u32 *)resource_at(sprite->AnimationResourcePtr, table_offset);
    u8 *record = resource_at(table, table[index]);
    u32 palette_row = record[RECORD_PALETTE_BYTE] >> 4;
    sprite->PaletteRowIndex = palette_row;

    SpriteUpdateResult result = {table_offset, palette_row, (uintptr_t)record, last_sub_frame,
                                 sprite_update_carry_overflow(record, table)};
    return result;
}

/* _sprite_update(r5 = sprite) -> r0, r1, r2, r3, flags */
Next _sprite_update(void) {
    SpriteUpdateResult regs = update_sprite_animation(G(ObjectSprite, R5), R3);
    R0 = regs.sub_frame_offset;
    R1 = regs.palette_row;
    R2 = regs.palette_record;
    R3 = regs.last_sub_frame;
    SET_FLAGS_ADD(regs.carry_overflow, regs.carry_overflow); /* C and V */
    SET_FLAGS_NZ(regs.palette_row);
    RETURN_TO_CALLER();
}

/* ── shellSortByKey ── */
enum {
    ENTRY_WORDS = 8,       /* one sortable entry is 8 words */
    FIRST_PUSH_WORDS = 5,  /* words the routine stacks first, at the top of its frame */
    SECOND_PUSH_WORDS = 4, /* words it stacks next, just below those */
    GAP_GROWTH = 3         /* gap sequence h' = 3h + 1 */
};

/* One record of the array being sorted (layout as this function uses it). */
typedef struct {
    s32 word[ENTRY_WORDS];
} SortEntry;

/* The sort's stack frame (layout as this function uses it). The key word index is not range-checked,
 * so an index past the entry reads the words that follow it here. */
typedef struct {
    SortEntry held; /* the entry being inserted */
    s32 heldKey;    /* its key */
    u32 secondPush[SECOND_PUSH_WORDS];
    u32 firstPush[FIRST_PUSH_WORDS];
} SortFrame;

/* The values the routine preserves on the stack while it sorts. */
typedef struct {
    u32 firstPush[FIRST_PUSH_WORDS];
    u32 secondPush[SECOND_PUSH_WORDS];
} SortSavedWords;

/* Copy one 32-byte entry, word by word. */
static void copy_entry(SortEntry *dst, const SortEntry *src) {
    for (u32 w = 0; w < ENTRY_WORDS; w++) {
        dst->word[w] = src->word[w];
    }
}

/* Fill the saved-word area of the stack frame. */
static void fill_saved_words(SortFrame *frame, const SortSavedWords *saved) {
    for (u32 w = 0; w < FIRST_PUSH_WORDS; w++) {
        frame->firstPush[w] = saved->firstPush[w];
    }
    for (u32 w = 0; w < SECOND_PUSH_WORDS; w++) {
        frame->secondPush[w] = saved->secondPush[w];
    }
}

/* Shell sort of `count` entries, ascending by the signed word at index `keyWord`.
 * Gap sequence 3h+1 (1, 4, 13, ...), largest gap that fits in count first. */
static void shell_sort_by_key(SortEntry *entries, s32 count, u32 keyWord, SortFrame *frame,
                              const SortSavedWords *saved) {
    fill_saved_words(frame, saved);

    s32 gap = 1;
    while (gap <= count) {
        gap = gap * GAP_GROWTH + 1;
    }
    gap /= GAP_GROWTH;

    for (; gap > 0; gap /= GAP_GROWTH) {
        for (s32 i = gap; i < count; i++) {
            /* Take entry i out, then shift larger earlier entries up by one gap. */
            copy_entry(&frame->held, &entries[i]);

            s32 j = i - gap;
            if (j >= 0) {
                frame->heldKey = frame->held.word[keyWord];
                while (j >= 0 && entries[j].word[keyWord] > frame->heldKey) {
                    copy_entry(&entries[j + gap], &entries[j]);
                    j -= gap;
                }
            }

            /* Drop the held entry into its slot. */
            copy_entry(&entries[j + gap], &frame->held);
        }
    }
}

/* Entry: r0 = entry array, r1 = entry count, r2 = key word index.
 * SP is lowered over the sort as in the original: the held entry is on the guest stack, and an interrupt handler
 * pushes below SP. */
Next shellSortByKey(void) {
    SortSavedWords saved = {{R4, R5, R6, R7, LR}, {R8, R9, A_eToolkit, R12}};
    u32 entry_sp = SP;
    SP -= sizeof(SortFrame);
    shell_sort_by_key(G(SortEntry, R0), (s32)R1, R2, G(SortFrame, SP), &saved);
    SP = entry_sp;
    RETURN_TO_CALLER();
}

/* ── sprite_shellSortRecordsByField_3006A5E ── */
enum {
    SORT_RECORD_WORDS = 8, /* 32-byte records */
    SORT_GAP_GROWTH = 3,   /* gaps follow h = 3h + 1 */

    /* Layout of the original's stack frame, in words from its base. */
    SORT_SAVED_FIRST_WORD = 9, /* first of the registers saved on entry */
    SORT_SAVED_WORDS = 9,
    SORT_FRAME_WORDS = 18 /* from the frame base up to the caller's stack */
};

/* layout as this function uses it: a record of signed words, one of which is the sort key */
typedef struct {
    s32 words[SORT_RECORD_WORDS];
} SortRecord;

/* The caller's saved values, in the order they lie in the original's stack frame. */
typedef struct {
    u32 words[SORT_SAVED_WORDS];
} SortSavedRegs;

/* The key of the record being inserted. A key index past the end of the record
 * reads whatever follows it in the original's stack frame, or the caller's stack. */
static s32 held_key(const SortRecord *held, u32 keyIndex, const s32 *callerStack, const SortSavedRegs *saved) {
    if (keyIndex < SORT_RECORD_WORDS) {
        return held->words[keyIndex];
    }
    if (keyIndex >= SORT_SAVED_FIRST_WORD && keyIndex < SORT_FRAME_WORDS) {
        return saved->words[keyIndex - SORT_SAVED_FIRST_WORD];
    }
    /* the frame lies below the caller's stack, so the index may be negative */
    return callerStack[keyIndex - SORT_FRAME_WORDS];
}

/* Shell sort `count` 32-byte records at `records` into descending order of the signed
 * word at index `keyIndex`. Gaps follow 1, 4, 13, 40, ... */
static void shell_sort_records_by_field(SortRecord *records, s32 count, u32 keyIndex, const s32 *callerStack,
                                        SortSavedRegs saved) {
    s32 gap = 1;
    while (gap <= count) {
        gap = gap * SORT_GAP_GROWTH + 1;
    }

    for (gap /= SORT_GAP_GROWTH; gap > 0; gap /= SORT_GAP_GROWTH) {
        for (s32 i = gap; i < count; i++) {
            SortRecord held = records[i]; /* the record being inserted */

            /* shift records with smaller keys up by one gap */
            s32 j = i - gap;
            if (j >= 0) {
                s32 key = held_key(&held, keyIndex, callerStack, &saved);
                do {
                    if (records[j].words[keyIndex] >= key) {
                        break;
                    }
                    records[j + gap] = records[j];
                    j -= gap;
                } while (j >= 0);
            }

            records[j + gap] = held;
        }
    }
}

/* sprite_shellSortRecordsByField_3006A5E(r0 = records, r1 = count, r2 = key word index) */
Next sprite_shellSortRecordsByField_3006A5E(void) {
    shell_sort_records_by_field(G(SortRecord, R0), (s32)R1, R2, G(s32, SP),
                                (SortSavedRegs){{R8, R9, A_eToolkit, R12, R4, R5, R6, R7, LR}});
    RETURN_TO_CALLER();
}

/* ── textGfx_renderScriptToBuffer_3006B94 ── */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 increment_value(u32 value);
TakeOrPadResult chatbox_take_pending_or_pad_rows(u32 value, u32 *dstRow, u32 clearedWord, s32 row, const u32 *srcRow,
                                                 u32 lastPixelWord, u32 rowCount);
u32 skip_tile_descriptor2(u32 descriptor);
TileStep lookup_tile_step(Rec_lookup_tile_step_record *record, const u8 *step_sizes);
ChatboxSkipResult chatbox_skip_rows(u32 scriptCursor, const u32 *srcRow, u32 *dstRow, s32 rowIndex, u32 rowCounter,
                                    u32 lastRowValue);
EntryAdvance advance_entry(const u8 *entry, u32 old_counter);
u32 skip_descriptor_header(u32 descriptor);
EntryAddress resolve_entry_address(Rec_resolve_entry_address_entry *entry);
VariantPtr variant_offset_ptr(Rec_variant_offset_ptr_entry *entry, const u8 *variant_offsets);
ScriptNumberResult chatbox_print_number(Rec_chatbox_print_number_descriptor *descriptor, u32 dst, u32 cursor, u32 slot,
                                        u32 glyphTable, u32 printed);
TileDescriptorSkip skip_tile_descriptor_by_type(Rec_skip_tile_descriptor_by_type_descriptor *descriptor);
u32 skip_three_descriptors(u32 descriptor);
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
    u8 *script;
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
    u8 *command = state->script;
    u32 position = (uintptr_t)command;

    state->left = (uintptr_t)text_script_commands_rom;
    switch (*command) {
    case SCRIPT_SKIP_1:
        position = increment_value(position);
        break;
    case SCRIPT_END: {
        TakeOrPadResult end = chatbox_take_pending_or_pad_rows(position, state->tiles, state->running, state->drawn,
                                                               glyphTiles, state->left, 0);
        position = end.value;
        state->tiles = end.dstRow;
        state->running = end.clearedWord;
        state->column = end.cursor;
        state->drawn = end.row;
        state->left = end.lastPixelWord;
        break;
    }
    case SCRIPT_SKIP_2:
        position = skip_tile_descriptor2(position);
        break;
    case SCRIPT_SKIP_BY_KIND:
        position = lookup_tile_step((Rec_lookup_tile_step_record *)command, byte_3006F84_rom).next;
        break;
    case SCRIPT_NEW_LINE: {
        ChatboxSkipResult line =
            chatbox_skip_rows(position, glyphTiles, state->tiles, state->column, state->drawn, state->left);
        position = line.scriptCursor;
        state->tiles += line.dstAdvance / sizeof(u32);
        state->column = line.rowIndex;
        state->drawn = line.rowCounter;
        break;
    }
    case SCRIPT_SKIP_BY_KIND_RESTART:
        /* the original reads the step size through a wrong address (docs/ORIGINAL_BUGS.md) */
        position += byte_3006C9C_rom[command[1]];
        state->column = 1;
        break;
    case SCRIPT_MOVE_PIXELS: {
        EntryAdvance moved = advance_entry(command, state->running);
        position = (uintptr_t)moved.next_entry;
        state->running = moved.old_counter; /* a move from pixel 0 ends the script */
        state->column = 1;
        break;
    }
    case SCRIPT_SKIP_4:
        position = skip_descriptor_header(position);
        break;
    case SCRIPT_JUMP:
        position = resolve_entry_address((Rec_resolve_entry_address_entry *)command).address;
        break;
    case SCRIPT_SKIP_BY_VARIANT: {
        VariantPtr skipped = variant_offset_ptr((Rec_variant_offset_ptr_entry *)command, byte_3006F58_rom);
        position = skipped.data;
        state->left = skipped.variant;
        break;
    }
    case SCRIPT_NUMBER: {
        ScriptNumberResult number =
            chatbox_print_number((Rec_chatbox_print_number_descriptor *)command, (uintptr_t)state->tiles, state->column,
                                 state->drawn, (uintptr_t)glyphTiles, state->charCount);
        position = number.nextScript;
        state->tiles = (u32 *)(uintptr_t)number.dst;
        state->column = number.cursor;
        state->drawn = number.slot;
        state->charCount = number.printed;
        state->left = number.count_or_last_word;
        break;
    }
    case SCRIPT_SKIP_BY_TYPE: {
        TileDescriptorSkip skipped =
            skip_tile_descriptor_by_type((Rec_skip_tile_descriptor_by_type_descriptor *)command);
        position = skipped.next_address;
        state->left = skipped.type_index;
        break;
    }
    case SCRIPT_SKIP_3:
        position = skip_three_descriptors(position);
        break;
    case SCRIPT_GLYPHS: {
        GlyphCommandResult glyphs =
            run_glyph_command((const GlyphCommand *)command, glyphTiles, state->tiles, state->charCount);
        position = glyphs.next;
        state->tiles += glyphs.glyphs_drawn * GLYPH_WORDS;
        state->column += glyphs.glyphs_drawn;
        state->drawn += glyphs.glyphs_drawn;
        state->charCount = glyphs.glyph_number;
        break;
    }
    case SCRIPT_INSERT_FRAME: /* both kinds of the original's table do the same */
        position = queue_anim_data((Rec_queue_anim_data_anim *)command);
        break;
    default: /* no such command: the original jumps to address 0 (docs/ORIGINAL_BUGS.md) */
        state->running = 0;
        break;
    }
    state->script = (u8 *)(uintptr_t)position;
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
/* sub_3006C38: adds 1 to its argument and returns the result.
 * The original's flags (nz, c, v) are clobbered and no caller reads them. */
u32 increment_value(u32 value) {
    return value + 1;
}

/* sub_3006C38(r0 = value) -> r0 = value + 1 */
Next sub_3006C38(void) {
    R0 = increment_value(R0);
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
static const StreamCommand *skip_stream_command(const StreamCommand *command, u32 *length) {
    *length = STREAM_COMMAND_LENGTHS[command->kind];
    return (const StreamCommand *)((const u8 *)command + *length);
}

/* sub_3006C8E(r0 = command) -> r0 = the next command, r1 = this one's length, r4 = 1 */
Next sub_3006C8E(void) {
    R0 = (u32)(uintptr_t)skip_stream_command(G(StreamCommand, R0), &R1);
    R4 = 1;
    RETURN_TO_CALLER();
}

/* ── sub_3006CA8 ── */
/* A tile grid command entry is a 3-byte record; these index its bytes. */
enum {
    ENTRY_TYPE = 1,       /* 1 = the entry advances the counters */
    ENTRY_STEP_COUNT = 2, /* how far the counters move */
    ENTRY_SIZE = 3
};

/* Entries whose type byte is 1 add their step count to two counters in the
 * toolkit's 200A220 block: counter 3C gains the step count and counter 1C gains
 * four times the step count. The cursor moves past the entry either way. */
EntryAdvance advance_entry(const u8 *entry, u32 old_counter) {
    EntryAdvance result;
    S200A220 *state;
    u32 steps;
    u32 counter_before;

    result.next_entry = &entry[ENTRY_SIZE];
    result.old_counter = old_counter; /* passed through unless a counter is read */

    if (entry[ENTRY_TYPE] != 1) {
        return result;
    }

    steps = entry[ENTRY_STEP_COUNT];
    state = eToolkit.Unk200a220_Ptr;

    state->TextPixelWidth += steps;

    counter_before = state->Unk_1c;
    state->Unk_1c = counter_before + (steps << 2);
    result.old_counter = counter_before;

    return result;
}

/* sub_3006CA8(r0 = entry pointer, r3 = in/out) -> r0 = next entry, r3, r4 = 1 */
Next sub_3006CA8(void) {
    EntryAdvance result = advance_entry(G(u8, R0), R3);
    R0 = (uintptr_t)result.next_entry;
    R3 = result.old_counter;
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
/* Size of the header that precedes a sprite descriptor's data, in bytes. */
enum { DESCRIPTOR_HEADER_SIZE = 4 };

/* Skip the descriptor header: returns the pointer to the data that follows it. */
u32 skip_descriptor_header(u32 descriptor) {
    return descriptor + DESCRIPTOR_HEADER_SIZE;
}

/* sprite_skipDescriptorHeader_3006F20(r0 = descriptor) -> r0 = descriptor + 4 */
Next sprite_skipDescriptorHeader_3006F20(void) {
    R0 = skip_descriptor_header(R0);
    RETURN_TO_CALLER();
}

/* ── getOffsetTableEntryOrInlinePtr_3006F24 ── */
/* A command entry either names a slot in the text archive's table of 16-bit
 * offsets (byte +2), or carries its data inline right after that byte. */
enum {
    NO_TABLE_INDEX = 0xFF, /* the entry has no table slot: its data is inline */
    INLINE_DATA_OFFSET = 3 /* inline data starts just past the index byte */
};

/* Resolve an entry to the absolute address of its data. */
EntryAddress resolve_entry_address(Rec_resolve_entry_address_entry *entry) {
    EntryAddress out;
    u32 index = entry->unk_02;

    if (index == NO_TABLE_INDEX) {
        out.lhs = (uintptr_t)entry;
        out.rhs = INLINE_DATA_OFFSET;
        out.address = out.lhs + out.rhs;
        return out;
    }

    u16 *archive_address = eToolkit.Unk200a220_Ptr->TextArchivePtr;
    const u16 *offset_table = archive_address;
    u32 offset = offset_table[index];

    /* The offset is relative to the start of the table. */
    out.lhs = (uintptr_t)archive_address;
    out.rhs = offset;
    out.address = out.lhs + out.rhs;
    return out;
}

/* getOffsetTableEntryOrInlinePtr_3006F24(r0 = entry pointer, r10 = toolkit) -> r0 = resolved address. */
Next getOffsetTableEntryOrInlinePtr_3006F24(void) {
    EntryAddress resolved = resolve_entry_address(G(Rec_resolve_entry_address_entry, R0));
    R0 = resolved.address;
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptor2_3006F42 ── */
/* Size of one 16-bit tile descriptor, in bytes. */
enum { TILE_DESCRIPTOR_BYTES = 2 };

/* sprite_skipTileDescriptor2_3006F42: step a tile-descriptor pointer past one
 * 16-bit descriptor (2 bytes) and return the advanced pointer. */
u32 skip_tile_descriptor2(u32 descriptor) {
    return descriptor + TILE_DESCRIPTOR_BYTES;
}

Next sprite_skipTileDescriptor2_3006F42(void) {
    R0 = skip_tile_descriptor2(R0);
    RETURN_TO_CALLER();
}

/* ── get_variantOffsetPtr ── */
/* Read the entry's variant number and step the pointer by that variant's offset. */
VariantPtr variant_offset_ptr(Rec_variant_offset_ptr_entry *entry, const u8 *variant_offsets) {
    VariantPtr result;

    result.variant = entry->unk_01;
    result.data = (uintptr_t)entry + variant_offsets[result.variant];
    return result;
}

/* get_variantOffsetPtr(r0 = entry) -> r0 = offset pointer, r7 = variant */
Next get_variantOffsetPtr(void) {
    VariantPtr result = variant_offset_ptr(G(Rec_variant_offset_ptr_entry, R0), byte_3006F58_rom);
    R0 = result.data;
    R7 = result.variant;
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptorByType_3006F5C ── */
/* A tile descriptor starts with 2 bytes; byte 1 is a type index into a 4-entry
 * table of descriptor sizes (2, 2, 3, 3). Returns the address just past this
 * descriptor, the size used for the advance and the type index.
 * The headers have no typed declaration for the size table, so its address is
 * still cast to a pointer here. Declaring byte_3006F6C as a byte table in the
 * headers is needed to remove that cast. */
TileDescriptorSkip skip_tile_descriptor_by_type(Rec_skip_tile_descriptor_by_type_descriptor *descriptor) {
    u32 type_index = descriptor->unk_01;
    const u8 *size_by_type = byte_3006F6C;
    u32 skip_size = size_by_type[type_index];
    TileDescriptorSkip result;
    result.next_address = (uintptr_t)descriptor + skip_size;
    result.type_index = type_index;
    return result;
}

Next sprite_skipTileDescriptorByType_3006F5C(void) {
    TileDescriptorSkip skip = skip_tile_descriptor_by_type(G(Rec_skip_tile_descriptor_by_type_descriptor, R0));
    R0 = skip.next_address;
    R7 = skip.type_index;
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptor3_3006F70 ── */
enum {
    TILE_DESCRIPTOR_BYTES_sprite_skipTileDescriptor3_3006F70 = 3 /* size of the tile descriptor being skipped */
};

/* Skip one tile descriptor: returns the descriptor position advanced past it. */
u32 skip_three_descriptors(u32 descriptor) {
    return descriptor + TILE_DESCRIPTOR_BYTES_sprite_skipTileDescriptor3_3006F70;
}

Next sprite_skipTileDescriptor3_3006F70(void) {
    u32 before = R0;
    R0 = skip_three_descriptors(before);
    RETURN_TO_CALLER();
}

/* ── sprite_lookupTileStepOffset_3006F74 ── */
/* Step past a sprite record: the step size (2 or 4 for the known kinds) is
 * looked up in the step table using the record's second byte. */
TileStep lookup_tile_step(Rec_lookup_tile_step_record *record, const u8 *step_sizes) {
    TileStep step;

    step.kind = record->unk_01;
    step.next = (uintptr_t)record + step_sizes[step.kind];
    return step;
}

/* sprite_lookupTileStepOffset_3006F74(r0 = record) -> r0 = next, r7 = kind */
Next sprite_lookupTileStepOffset_3006F74(void) {
    TileStep step = lookup_tile_step(G(Rec_lookup_tile_step_record, R0), G(u8, IWRAM_ROM(A_byte_3006F84)));
    R0 = step.next;
    R7 = step.kind;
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
enum {
    BOX_TILE_COLUMNS = 4,
    BOX_TILE_ROWS = 8,
    BOX_TILE_ROW_STRIDE = 0x60, /* source bytes between two rows of a column */
    BOX_LAYOUT_ENTRY_SIZE = 8,  /* u32 source pointer, then u8 step[4] */
    BOX_TILES_SIZE = 0xF00
};

#define BOX_TILES_VRAM 0x6015700

typedef struct {
    u32 r0;
    u32 r1;
} MaskFlagsRegs;

typedef struct {
    u32 r0;
    u32 r1;
    u32 r8;
    u32 r9;
    u32 flagsValue; /* value the final N/Z flags reflect */
} DrawBoxResult;

/* QueueEightWordAlignedGFXTransfer(source, destination, size), called through r3. */
static void queue_box_tiles_transfer(
    u32 source, u32 dest, u32 size,
    u32 target) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = source;
    R1 = dest;
    R2 = size;
    R3 = target;
    GUEST_CALL_ADDR(target);
}

/* chatbox_maskFlags_3e(mask) with the chatbox in r5, called through r3. */
static MaskFlagsRegs mask_chatbox_flags(
    u32 mask, u32 chatbox, u32 target) { /* register form: calls through a guest code address (noted by the tool) */
    MaskFlagsRegs regs;
    u32 savedR5 = R5;

    R0 = mask;
    R3 = target;
    R5 = chatbox;
    GUEST_CALL_ADDR(target);
    regs.r0 = R0;
    regs.r1 = R1;
    R5 = savedR5;
    return regs;
}

/* Build the tiles of a custom chatbox (box type 0, 1 or 2) and queue them to VRAM.
 * savedR8/savedR9 come back exchanged: the original restores them in the wrong order. */
static DrawBoxResult draw_custom_box_tiles(u32 boxType, u32 savedR8, u32 savedR9) {
    u32 dest = A_dword_200CDA0;
    u32 layout = LD32(IWRAM_ROM(A_off_300720C) + boxType * 4);
    u32 source;
    Chatbox *chatbox;
    MaskFlagsRegs masked;
    DrawBoxResult result;

    if (boxType == 1) {
        dest += 0x80;
    } else if (boxType != 0) {
        dest += 0x680;
    }

    /* The layout list ends with a null source pointer. */
    while ((source = LD32(layout)) != 0) {
        for (u32 column = 0; column < BOX_TILE_COLUMNS; column++) {
            u32 columnSource = source + column * 4;

            /* Gather one 8-word tile from rows that are 0x60 bytes apart. */
            for (u32 row = 0; row < BOX_TILE_ROWS; row += 2) {
                u32 rowSource = columnSource + (row / 2) * (2 * BOX_TILE_ROW_STRIDE);

                ST32(dest + row * 4, LD32(rowSource));
                ST32(dest + row * 4 + 4, LD32(rowSource + BOX_TILE_ROW_STRIDE));
            }
            dest += LD8(layout + 4 + column);
        }
        layout += BOX_LAYOUT_ENTRY_SIZE;
    }

    queue_box_tiles_transfer(A_dword_200CDA0, BOX_TILES_VRAM, BOX_TILES_SIZE, A_QueueEightWordAlignedGFXTransfer + 1);

    chatbox = eToolkit.ChatboxPtr;
    masked = mask_chatbox_flags(FLAGS_3E_UNK_0400, (uintptr_t)chatbox, A_chatbox_maskFlags_3e + 1);

    result.r0 = masked.r0;
    result.r1 = masked.r1;
    result.r8 = savedR9;
    result.r9 = savedR8;
    result.flagsValue = masked.r0;
    if (masked.r0 != 0) {
        chatbox->DroppedName = 2;
        result.r0 = 2;
        result.r1 = 0x3D;
        result.flagsValue = 0x3D;
    }
    return result;
}

/* chatbox_drawCustomBoxTiles_30070B4(r0 = box type, r8, r9) -> r0, r1, r8, r9, N/Z */
Next chatbox_drawCustomBoxTiles_30070B4(void) {
    DrawBoxResult result = draw_custom_box_tiles(R0, R8, R9);
    R0 = result.r0;
    R1 = result.r1;
    R8 = result.r8;
    R9 = result.r9;
    SET_FLAGS_NZ(result.flagsValue);
    RETURN_TO_CALLER();
}

/* ── battle_processCollisionHit ── */
void convert_panel_on_collision(CollisionData *collision, CollisionData *object);
u32 primary_element_weakness(u32 row_element, u32 column_element);
u32 secondary_element_weakness_multiplier(u32 element, u32 mask, CollisionData *collision_data);
u32 end_hit_state_and_clear_parent(CollisionData *obj, CollisionData *other);
u32 elecOnBubbleMultiplier(CollisionData *objData, CollisionData *attackData);
HeatOnGrassDamage heat_on_grass_self_damage(CollisionData *collision, CollisionData *attack);
u32 battle_time_stop_flag(void);

enum {
    /* Object state flags that limit what can touch an object during time stop or evasion */
    STATE_ACTS_IN_TIME_STOP = 0x1000000,
    STATE_EVADE_A = 0x202,
    STATE_EVADE_B = 0x4,
    STATE_EVADE_C = 0x800000,
    STATE_EVADE_D = 0x20,
    STATE_GUARDING = 0x1,
    STATE_ALREADY_HIT = 0x8,

    /* Collision type flags that get through those states */
    TYPE_HITS_IN_TIME_STOP = 0x10000,
    TYPE_HITS_EVADE_A = 0x4,
    TYPE_HITS_EVADE_B = 0x1008,
    TYPE_HITS_EVADE_C = 0xC003000,  /* accepted when the target is evading */
    TYPE_HITS_OWN_EVADE_C = 0x3000, /* accepted when the hit object is evading */
    TYPE_HITS_EVADE_D = 0x80,

    /* Guard breaking */
    TYPE_STRONG_ATTACK = 0x4000,
    TYPE_BREAKS_GUARD = 0x2,
    TYPE_STRONG_BREAKS_GUARD = 0x1002,

    /* Recording a guarded hit */
    TYPE_NOT_KEPT_ON_GUARD = 0x10,
    TYPES_WITHOUT_FLIP_MARK = 0xC005000,
    COLLISION_FLIP_MARKED = 0x20000,
    SHIFT_LIMIT = 32, /* a shift this large leaves no bit */

    /* These two types never hit each other */
    TYPE_EXCLUSIVE_FIRST = 0x100000,
    TYPE_EXCLUSIVE_SECOND = 0x8000,

    TYPE_COUNTS_HEAL_HIT = 0x100,

    /* Packed stamina damage / counter disable byte */
    STAMINA_DAMAGE_MASK = 0x7F,
    STAMINA_COUNTER_DISABLED = 0x80,
    COLLISION_COUNTER_HIT = 0x40,
    MOOD_COUNTER_HIT = 0x8000,

    /* Value left behind after a fully applied hit */
    FULL_HIT_LEFTOVER = oCollisionData_ExtraElementDamageAccumulator
};

/* State flag that no attack gets through */
#define STATE_UNHITTABLE A__text

/* Collision data, layout as this function uses it: the bug inflicted by the last hit. */
typedef struct {
    u8 pad_00[0xA4];
    u16 InflictedBug;
} CollisionBugRecord;

/* Records a hit stopped by the guard. Always ends the hit.
 * Returns the collision flags it added, which the original leaves behind. */
static u32 mark_hit_result(CollisionData *self, CollisionData *other, u32 other_type) {
    u32 flags = other_type & ~TYPE_NOT_KEPT_ON_GUARD;

    other->FlagsFromCollision |= 1;

    if (!(flags & TYPES_WITHOUT_FLIP_MARK)) {
        /* Set this hit's bit in the hit-flip mask, indexed by the other's flip value */
        u32 shift = other->Flip;
        u32 bit = (shift < SHIFT_LIMIT) ? (1u << shift) : 0;
        self->HitFlipMask |= bit;
        flags |= COLLISION_FLIP_MARKED;
    }

    self->FlagsFromCollision |= flags;
    return flags;
}

/* Applies one collision hit from `other` to `self`.
 * Returns the leftover value that callers read. */
u32 process_collision_hit_battle_processCollisionHit(CollisionData *self, CollisionData *other) {
    u32 self_state = self->ObjectFlags1;
    u32 self_type = self->SelfCollisionTypeFlags;
    u32 other_state, other_type, exit_flags, mult;

    /* During time stop, a hit is ignored unless one of the two objects may act in it */
    if (battle_time_stop_flag() != 0 && !(self_state & STATE_ACTS_IN_TIME_STOP) &&
        !(other->SelfCollisionTypeFlags & TYPE_HITS_IN_TIME_STOP)) {
        return self_type;
    }

    /* Filters on the other object's state flags, checked against our type flags */
    other_state = other->ObjectFlags1;
    if ((other_state & STATE_EVADE_A) && !(self_type & TYPE_HITS_EVADE_A)) {
        return self_type;
    }
    if ((other_state & STATE_EVADE_B) && !(self_type & TYPE_HITS_EVADE_B)) {
        return self_type;
    }
    if ((other_state & STATE_EVADE_C) && !(self_type & TYPE_HITS_EVADE_C)) {
        return self_type;
    }
    if (other_state & STATE_UNHITTABLE) {
        return self_type;
    }
    if ((other_state & STATE_EVADE_D) && !(self_type & TYPE_HITS_EVADE_D)) {
        return self_type;
    }

    /* Filters on our state flags, checked against the other object's type flags.
     * A failed check returns the other's type flags; passing checks keep exit_flags. */
    other_type = other->SelfCollisionTypeFlags;
    exit_flags = self_type;

    if (self_state & STATE_EVADE_A) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_A)) {
            return exit_flags;
        }
    }
    if (self_state & STATE_EVADE_B) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_B)) {
            return exit_flags;
        }
    }
    if (self_state & STATE_EVADE_C) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_OWN_EVADE_C)) {
            return exit_flags;
        }
    }
    if (self_state & STATE_UNHITTABLE) {
        return exit_flags;
    }
    if (self_state & STATE_EVADE_D) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_D)) {
            return exit_flags;
        }
    }

    /* Guarding: record the guarded hit unless the attack breaks the guard */
    if (self_state & STATE_GUARDING) {
        u32 breaking_types = (other_type & TYPE_STRONG_ATTACK) ? TYPE_STRONG_BREAKS_GUARD : TYPE_BREAKS_GUARD;
        if (!(other_type & breaking_types)) {
            return mark_hit_result(self, other, other_type);
        }
    }

    /* Type pairs that never hit each other */
    if (self_type & TYPE_EXCLUSIVE_FIRST) {
        exit_flags = other_type;
        if (other_type & TYPE_EXCLUSIVE_SECOND) {
            return exit_flags;
        }
    }
    exit_flags = self_type;
    if (self_type & TYPE_EXCLUSIVE_SECOND) {
        exit_flags = other_type;
        if (other_type & TYPE_EXCLUSIVE_FIRST) {
            return exit_flags;
        }
    }

    /* Already flagged as hit: nothing more to do */
    if (self_state & STATE_ALREADY_HIT) {
        return exit_flags;
    }

    /* Accumulate the other's flags into ours */
    self->HitByMask |= other->CollisionIndexBit;
    self->FlagsFromCollision |= other_type;
    self->HitSecondaryElements |= other->SecondaryElement;

    if (other->StatusEffectBase != 0) {
        self->StatusEffectFinal = other->StatusEffectBase;
    }

    convert_panel_on_collision(self, other);

    /* Counter-timer and mood bookkeeping */
    {
        u32 stamina = other->StaminaDamageCounterDisabler;
        u32 stamina_damage = stamina & STAMINA_DAMAGE_MASK;
        u32 mood_damage = stamina_damage;

        if (self->CounterTimer != 0 && stamina_damage != 0 && !(stamina & STAMINA_COUNTER_DISABLED)) {
            self->FlagsFromCollision |= COLLISION_COUNTER_HIT;
        }

        if (!(stamina & STAMINA_COUNTER_DISABLED) && stamina_damage != 0) {
            if (self->CounterTimer != 0) {
                self->MoodHitAccumulator = MOOD_COUNTER_HIT;
                mood_damage = 0; /* a counter hit adds no ordinary mood damage */
            } else {
                self->MoodHitAccumulator += stamina_damage;
            }
        }

        self->MoodDamage += mood_damage;
    }

    if (other_type & TYPE_COUNTS_HEAL_HIT) {
        self->CounterHealHits++;
    }

    self->HitModifierFinal |= other->HitModifierBase;

    {
        u32 bug = other->BugToInflict;
        if (bug & 0xFF) {
            ((CollisionBugRecord *)self)->InflictedBug = bug;
        }
    }

    /* Damage multiplier from element weaknesses, the bubble and the hit-state reset */
    mult = 1;
    mult += primary_element_weakness(self->PrimaryElement, other->PrimaryElement);
    mult += secondary_element_weakness_multiplier(self->SecondaryElementWeakness, other->SecondaryElement, other);
    self->WeaknessBonus = mult - 1;

    mult += end_hit_state_and_clear_parent(self, other);
    mult += elecOnBubbleMultiplier(self, other);
    self->ExclamationIndicator = mult - 1;

    /* Panel damage: self damage times the multiplier, indexed by element */
    {
        u32 self_damage = other->SelfDamage;
        u32 element = other->PrimaryElement;

        /* only the low halfword of the electric accumulator is updated */
        if (element == ELEM_ELEC) {
            *(u16 *)&self->ElecElementDamageAccumulator += self_damage;
        }

        (&self->PanelDamage1)[element] += self_damage * mult;
    }

    self->PanelDamage1 += heat_on_grass_self_damage(self, other).damage;

    self->ExtraElementDamageAccumulator += other->ExtraElementDamage;

    return FULL_HIT_LEFTOVER;
}

/* battle_processCollisionHit: r0 = self collision data, r1 = other's collision data.
 * Returns r3 as the original leaves it. The original keeps r4 to r7 on every
 * return path, so they are put back after the calls. */
Next battle_processCollisionHit(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    u32 entry_r6 = R6, entry_r7 = R7;
    R3 = process_collision_hit_battle_processCollisionHit(G(CollisionData, R0), G(CollisionData, R1));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── getPrimaryElementWeaknessMultipler_3007432 ── */
#define ELEMENT_COUNT 5

/* Look up the primary element weakness multiplier in the 5x5 table
 * (rows and columns are primary elements; 1 marks a weakness, 0 otherwise).
 * The indices are not range-checked, so the table base must be the one the
 * original's literal pool holds. The headers declare no typed global for this
 * table, so its base is still formed from the guest address. */
u32 primary_element_weakness(u32 row_element, u32 column_element) {
    const u8 *table = byte_3007444;
    u32 index = row_element * ELEMENT_COUNT + column_element;
    return table[index];
}

/* getPrimaryElementWeaknessMultipler_3007432(r0 = row element, r1 = column element) -> r0 */
Next getPrimaryElementWeaknessMultipler_3007432(void) {
    R0 = primary_element_weakness(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_collisionElement2ConvertType7Panel_3007460 ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
SetPanelTypeResult set_panel_type__object_setPanelType(u32 x, u32 y, u32 type, u32 r7);

enum {
    FREEZING_HIT_ELEMENT = 2,             /* primary element: aqua */
    FREEZE_TARGET_TYPE_FLAGS = 0xC000000, /* collision types that stand to be frozen */
    FROZEN_FROM_PANEL_TYPE = 7,           /* panel type: ice */
    FROZEN_TO_PANEL_TYPE = 2,             /* panel type: normal */
    PANEL_FREEZE_STATUS_EFFECT = 0x50
};

/* When an aqua hit reaches an object standing on an ice panel, and nothing
 * blocks it, turn the panel back to normal and give the object the freeze
 * status effect. */
void convert_panel_on_collision(CollisionData *collision, CollisionData *object) {
    if (collision->PrimaryElement != FREEZING_HIT_ELEMENT) {
        return;
    }
    if ((object->SelfCollisionTypeFlags & FREEZE_TARGET_TYPE_FLAGS) == 0) {
        return;
    }
    if ((collision->SelfCollisionTypeFlags & FREEZE_TARGET_TYPE_FLAGS) != 0) {
        return;
    }
    if (object->InvulnerabilityTimer != 0) {
        return;
    }
    if (collision->FlagsFromCollision & 1) {
        return;
    }

    /* Look up the panel under the object. */
    PanelData *panel = lookup_panel_data(object->PanelX, object->PanelY).panelData;
    if (panel->Type != FROZEN_FROM_PANEL_TYPE) {
        return;
    }

    /* Change the panel, then mark the object. */
    set_panel_type__object_setPanelType(object->PanelX, object->PanelY, FROZEN_TO_PANEL_TYPE, (uintptr_t)object);
    object->StatusEffectFinal = PANEL_FREEZE_STATUS_EFFECT;
}

/* battle_collisionElement2ConvertType7Panel_3007460(r6 = collision, r7 = object) */
Next battle_collisionElement2ConvertType7Panel_3007460(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    convert_panel_on_collision(G(CollisionData, R6), G(CollisionData, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── applyElecOnBubbleMultipler_30074a2 ── */
/* applyElecOnBubbleMultipler_30074a2: 030074A2-030074BA THUMB, bn6f asm38.s:3798
 *
 * Returns 1 when the object's ObjectFlags1 has bit 31 set and its primary element
 * is Elec, otherwise 0. The original restores r4 from the stack on return, so this
 * port leaves r4 untouched. */

/* Bit 31 of ObjectFlags1: the target carries the flag that the Elec multiplier applies to. */
static const u32 ELEC_MULTIPLIER_TARGET_FLAG = 0x80000000u;

u32 elecOnBubbleMultiplier(CollisionData *objData, CollisionData *attackData) {
    if ((objData->ObjectFlags1 & ELEC_MULTIPLIER_TARGET_FLAG) == 0) {
        return 0;
    }
    if (attackData->PrimaryElement != ELEM_ELEC) {
        return 0;
    }
    return 1;
}

/* applyElecOnBubbleMultipler_30074a2(r6 = object data, r7 = attack data) -> r0 */
Next applyElecOnBubbleMultipler_30074a2(void) {
    R0 = elecOnBubbleMultiplier(G(CollisionData, R6), G(CollisionData, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_endHitStateAndClearParent ── */
/* Hit-state flag bits (values from the literal pool and tst masks). */
#define COLLISION_FLAG_HIT_STATE 0x10000u /* ObjectFlags1: hit state is active */
#define COLLISION_FLAG_COLLIDED  0x2u     /* FlagsFromCollision: collision landed this frame */
#define OTHER_OBJECT_STATE_HIT   0x10u

u32 clear_hit_flags(BattleObject *object);
/* generated wrapper: battleObject_clearHitFlags_801A29A calls its typed function clear_hit_flags directly (C values, no guest registers) */
static inline void call_clearHitFlags_801A29A(BattleObject *parent) {
    clear_hit_flags(parent);
}

/* End the hit state of collision object `obj` against `other`. If the hit state is active
 * and either the collision registered a hit or the other object is in its hit state,
 * clear the hit flags on the parent object. Returns 1 if the hit state was ended, else 0. */
u32 end_hit_state_and_clear_parent(CollisionData *obj, CollisionData *other) {
    if ((obj->ObjectFlags1 & COLLISION_FLAG_HIT_STATE) == 0) {
        return 0;
    }

    bool collided = (obj->FlagsFromCollision & COLLISION_FLAG_COLLIDED) != 0;
    /* Only look at the other object when the collision did not register a hit, as the original does. */
    if (!collided && other->SecondaryElement != OTHER_OBJECT_STATE_HIT) {
        return 0;
    }

    BattleObject *parent = obj->ParentObjectPtr;
    call_clearHitFlags_801A29A(parent);
    return 1;
}

/* battleObject_endHitStateAndClearParent: 030074BA-030074E2 THUMB
 * inputs: r6 (collision object), r7 (other object); outputs: r0 (1 if ended, else 0)
 * r4 and r5 are restored to their entry values, as the original's pop {r4,r5,pc} does. */
Next battleObject_endHitStateAndClearParent(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    R0 = end_hit_state_and_clear_parent(G(CollisionData, R6), G(CollisionData, R7));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── getSecondaryElementWeaknessMultipler_30074e2 ── */
/* Element bit that gives the secondary-element weakness special handling. */
#define SECONDARY_WEAKNESS_ELEMENT 0x80

/* Collision type flag that marks a self-collision object. */
#define SELF_COLLISION_TYPE_FLAG 0x2000

/* Secondary-element weakness multiplier. Returns 1 when the secondary-element
 * weakness applies, else 0.
 *   element | mask != 0 path: any shared element bit means the weakness applies.
 *   otherwise: only the secondary-weakness element counts, and only when the
 *   collision object has the self-collision type flag set. */
u32 secondary_element_weakness_multiplier(u32 element, u32 mask, CollisionData *collision_data) {
    if ((element & mask) != 0) {
        return 1;
    }

    if (element != SECONDARY_WEAKNESS_ELEMENT) {
        return 0;
    }

    u32 collision_type_flags = collision_data->SelfCollisionTypeFlags;
    return (collision_type_flags & SELF_COLLISION_TYPE_FLAG) != 0;
}

/* getSecondaryElementWeaknessMultipler_30074e2(r0 = element, r1 = mask, r7 = collision data) -> r0 */
Next getSecondaryElementWeaknessMultipler_30074e2(void) {
    R0 = secondary_element_weakness_multiplier(R0, R1, G(CollisionData, R7));
    RETURN_TO_CALLER();
}

/* ── _object_removeCollisionData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3;
    bool z, n;
} call_object_testAndClearCollisionIndexBit_result;
/* register form: generated wrapper: object_testAndClearCollisionIndexBit has no typed C interface yet */
static inline call_object_testAndClearCollisionIndexBit_result call_object_testAndClearCollisionIndexBit(u32 r0, u32 r1,
                                                                                                         u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_testAndClearCollisionIndexBit);
    return (call_object_testAndClearCollisionIndexBit_result){R0, R3, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: generated wrapper: _object_updatePanelParameters has no typed C interface yet */
static inline void call__object_updatePanelParameters(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(_object_updatePanelParameters);
}

typedef struct {
    u32 r3, r4, r5, r6, r7;
} call_object_linkCollisionData_result;
/* register form: generated wrapper: object_linkCollisionData has no typed C interface yet */
static inline call_object_linkCollisionData_result call_object_linkCollisionData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_linkCollisionData);
    return (call_object_linkCollisionData_result){R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r7;
} call_object_applyElementPanelRules_3007708_result;
/* register form: generated wrapper: object_applyElementPanelRules_3007708 has no typed C interface yet */
static inline call_object_applyElementPanelRules_3007708_result call_object_applyElementPanelRules_3007708(u32 r0,
                                                                                                           u32 r1,
                                                                                                           u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_applyElementPanelRules_3007708);
    return (call_object_applyElementPanelRules_3007708_result){R0, R3, R4, R5, R6, R7};
}

/* Panel offset lists end with the signed byte 0x7F. */
#define PANEL_LIST_END 0x7F

/* What the function leaves behind: the final r0, the registers the original's
 * push/pop restores (r4-r7), and the flags of the original's last CMP. */
typedef struct {
    u32 r0;
    u32 r4, r5, r6, r7;
    u32 flagLhs; /* final flags are those of CMP flagLhs, flagRhs */
    u32 flagRhs;
} RemoveCollisionExit;

/* object_getFlipDirection(r0 = alliance, r1 = flip) -> r0, called through a code pointer.
 * The pointer is loaded into r2, where the original leaves it. */
static u32 object_getFlipDirection_call(
    u32 alliance, u32 flip) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = alliance;
    R1 = flip;
    R2 = A_object_getFlipDirection + 1;
    GUEST_CALL(object_getFlipDirection);
    return R0;
}

/* object_isValidPanel(r0 = panel X, r1 = panel Y, r2 = collision data), called through a
 * code pointer that is loaded into r3, where the original leaves it.
 * Returns the Z flag, which is set when the panel is NOT valid. */
static bool object_isValidPanel_zero(
    u32 panelX, u32 panelY, u32 collision) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = panelX;
    R1 = panelY;
    R2 = collision;
    R3 = A_object_isValidPanel + 1;
    GUEST_CALL(object_isValidPanel);
    return ZERO_FLAG();
}

/* Region bit 0x80 set: visit every panel of the 6x3 grid (columns 1..6, rows 1..3).
 * entryR4 is passed on to _object_updatePanelParameters unchanged. */
static RemoveCollisionExit clear_grid_panels(u32 entryR4, u32 collision) {
    u32 lastR0 = 0;

    for (u32 row = 1; row <= 3; row++) {
        for (u32 column = 1; column <= 6; column++) {
            call_object_testAndClearCollisionIndexBit_result cleared =
                call_object_testAndClearCollisionIndexBit(column, row, collision);
            lastR0 = cleared.r0;

            /* Only panels whose collision bit was actually cleared get refreshed. */
            if (!cleared.z) {
                call__object_updatePanelParameters(column, row, entryR4, collision, column, row);
                call_object_linkCollisionData(column, row, collision);
                call_object_applyElementPanelRules_3007708_result applied =
                    call_object_applyElementPanelRules_3007708(column, row, collision);
                lastR0 = applied.r0;
            }
        }
    }

    /* The last compare in the original is cmp r7 (= 4), #3. */
    return (RemoveCollisionExit){.r0 = lastR0, .flagLhs = 4, .flagRhs = 3};
}

/* Region bit 0x80 clear: walk the (dx, dy) offset list for this region, relative to the
 * panel that the object occupies, flipped by its facing direction. entryR7 is passed on
 * to _object_updatePanelParameters unchanged. */
static RemoveCollisionExit clear_shape_panels(u32 region, CollisionData *collision_addr, u32 entryR7) {
    CollisionData *collision = collision_addr;
    u32 listPtr = (u32)(uintptr_t)PanelOffsetListsPointerTable[region];
    u32 flip = object_getFlipDirection_call(collision->Alliance, collision->Flip);

    while (LDS8(listPtr) != PANEL_LIST_END) {
        u32 panelX = LDS8(listPtr) * flip + collision->PanelX;
        u32 panelY = LDS8(listPtr + 1) + collision->PanelY;

        /* Skip offsets that fall outside the battlefield. */
        if (!object_isValidPanel_zero(panelX, panelY, (u32)(uintptr_t)collision_addr)) {
            call_object_testAndClearCollisionIndexBit(panelX, panelY, (u32)(uintptr_t)collision_addr);
            call__object_updatePanelParameters(panelX, panelY, listPtr, (u32)(uintptr_t)collision_addr, flip, entryR7);
            call_object_linkCollisionData(panelX, panelY, (u32)(uintptr_t)collision_addr);
            call_object_applyElementPanelRules_3007708(panelX, panelY, (u32)(uintptr_t)collision_addr);
        }
        listPtr += 2;
    }

    /* The loop ends on cmp r0, #0x7F with r0 = 0x7F. */
    return (RemoveCollisionExit){.r0 = PANEL_LIST_END, .flagLhs = PANEL_LIST_END, .flagRhs = PANEL_LIST_END};
}

/* Remove the battle object's collision data from every panel it touches. */
static RemoveCollisionExit remove_collision_data(BattleObject *battleObject, u32 entryR4, u32 entryR6, u32 entryR7) {
    CollisionData *collision = battleObject->CollisionDataPtr;
    u32 region = collision->Region;
    RemoveCollisionExit exit;

    if (region & 0x80) {
        exit = clear_grid_panels(entryR4, (uintptr_t)collision);
    } else {
        exit = clear_shape_panels(region, collision, entryR7);
    }

    /* The original pops r4-r7 back to their entry values before returning. */
    exit.r4 = entryR4;
    exit.r5 = (u32)(uintptr_t)battleObject;
    exit.r6 = entryR6;
    exit.r7 = entryR7;
    return exit;
}

/* _object_removeCollisionData: r5 = battle object; r4, r6, r7 are restored on return. */
Next _object_removeCollisionData(void) {
    RemoveCollisionExit exit = remove_collision_data(G(BattleObject, R5), R4, R6, R7);
    R0 = exit.r0;
    R4 = exit.r4;
    R5 = exit.r5;
    R6 = exit.r6;
    R7 = exit.r7;
    SET_FLAGS_CMP(exit.flagLhs, exit.flagRhs);
    RETURN_TO_CALLER();
}

/* ── object_linkCollisionData ── */
#define PANEL_ROW_SHIFT  3           /* the panel mask table has 8 words per row */
#define FIRST_OBJECT_BIT 0x80000000u /* panel mask bit of the current collision array entry */

u32 check_collision_and_link_pair(CollisionData *collision, CollisionData *otherCollision);

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_is_running(void) {
    BattlePauseQuery result = query_battle_paused();
    return (result.paused == 0);
}

/* Link a collision object with every object on panel (panel_x, panel_y) that it has not
 * been linked with yet. Returns the last pair check's value, the panel table address if
 * no pair was checked, or the passed-in value while paused. */
u32 link_panel_collisions(u32 panel_x, u32 panel_y, CollisionData *collision, u32 paused_value) {
    if (!call_battle_is_running()) {
        return paused_value;
    }

    u32 pair_value = A_unk_2034F60;

    /* One bit per collision object on this panel; bit 31 is the first array entry. */
    u32 panel_mask = unk_2034F60[panel_x + (panel_y << PANEL_ROW_SHIFT)];
    CollisionData *other = eToolkit.CollisionDataPtr;

    while (panel_mask != 0) {
        if (panel_mask & FIRST_OBJECT_BIT) {
            u32 linked = collision->LinkedCollisionIndices;
            u32 other_bit = other->CollisionIndexBit;

            if (!(linked & other_bit)) {
                /* Record the link on both objects. */
                collision->LinkedCollisionIndices = linked | other_bit;
                other->LinkedCollisionIndices |= collision->CollisionIndexBit;

                /* Check the pair from each side. */
                check_collision_and_link_pair(collision, other);
                pair_value = check_collision_and_link_pair(other, collision);
            }
        }
        panel_mask <<= 1;
        other++;
    }
    return pair_value;
}

/* object_linkCollisionData(r0 = panel x, r1 = panel y, r2 = collision data) -> r3 */
Next object_linkCollisionData(void) {
    u32 kept_r5 = R5, entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    R3 = link_panel_collisions(R0, R1, G(CollisionData, R2), R3);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── object_checkCollisionFlagsAndLinkPair ── */
u32 process_collision_hit_battle_processCollisionHit(CollisionData *self, CollisionData *other);
u32 collide_heat_on_grass(CollisionData *self, CollisionData *other);

/* If the attacker's target-type flags overlap the other object's self-type flags,
 * process the hit and then link the two collision structs as a pair.
 * Returns the other object's self-type flags when they don't collide, else the
 * result of the pair-linking routine. */
u32 check_collision_and_link_pair(CollisionData *collision, CollisionData *otherCollision) {
    u32 targetFlags = collision->TargetCollisionTypeFlags;
    u32 otherSelfFlags = otherCollision->SelfCollisionTypeFlags;

    if ((targetFlags & otherSelfFlags) == 0) {
        return otherSelfFlags;
    }

    process_collision_hit_battle_processCollisionHit(collision, otherCollision);
    return collide_heat_on_grass(collision, otherCollision);
}

/* object_checkCollisionFlagsAndLinkPair(r0 = collision data, r1 = other collision data) -> r3 */
Next object_checkCollisionFlagsAndLinkPair(void) {
    u32 kept_r5 = R5, entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    R3 = check_collision_and_link_pair(G(CollisionData, R0), G(CollisionData, R1));
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── applyHeatOnGrassDamage_300766c ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);

enum {
    SELF_DAMAGE_PANEL_GRASS = 6, /* panel type on which a heat hit costs the attacker */
};

/* Heat hitting grass deals its self-damage to the attacker; any other hit deals none.
 * collision: the object's collision data (panel X/Y), attack: the attack's collision data
 * (primary element, self-damage). */
HeatOnGrassDamage heat_on_grass_self_damage(CollisionData *collision, CollisionData *attack) {
    u32 panel_x = collision->PanelX;
    u32 panel_y = collision->PanelY;
    PanelDataLookup lookup = lookup_panel_data(panel_x, panel_y);

    u32 panel_type = lookup.panelData->Type;
    u32 element = attack->PrimaryElement;

    HeatOnGrassDamage result = {0, lookup.checkedIndex};
    if (element == ELEM_HEAT && panel_type == SELF_DAMAGE_PANEL_GRASS) {
        result.damage = attack->SelfDamage;
    }
    return result;
}

/* applyHeatOnGrassDamage_300766c(r0 = collision, r1 = attack) -> r0, r3 */
Next applyHeatOnGrassDamage_300766c(void) {
    HeatOnGrassDamage result = heat_on_grass_self_damage(G(CollisionData, R0), G(CollisionData, R1));
    R0 = result.damage;
    R3 = result.checkedIndex;
    RETURN_TO_CALLER();
}

/* ── battle_applyCollisionHitDamage_3007692 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
HeatOnGrassDamage heat_on_grass_self_damage(CollisionData *collision, CollisionData *attack);
typedef struct {
    u32 damage;
    u32 checkedIndex;
} call_applyHeatOnGrassDamage_300766c_result;
/* generated wrapper: applyHeatOnGrassDamage_300766c calls its typed function heat_on_grass_self_damage directly (C values, no guest registers) */
static inline call_applyHeatOnGrassDamage_300766c_result call_applyHeatOnGrassDamage_300766c(CollisionData *collision,
                                                                                             CollisionData *attack) {
    HeatOnGrassDamage result = heat_on_grass_self_damage(collision, attack);
    return (call_applyHeatOnGrassDamage_300766c_result){result.damage, result.checkedIndex};
}

u32 battle_time_stop_flag(void);

enum {
    /* a hit still lands during time stop if either of these is set */
    TIME_STOP_HIT_OBJECT_FLAG = 0x1000000, /* in the defender's object flags */
    TIME_STOP_HIT_TYPE_FLAG = 0x10000,     /* in the attacker's collision type flags */
    /* an object with the guard flag is only hit by a collision type that pierces it */
    GUARD_OBJECT_FLAG = 0x20,
    PIERCE_GUARD_TYPE_FLAG = 0x80
};

/* Record a hit of `other` on `self`, including the heat-on-grass bonus damage.
 * Hits are skipped while time is stopped unless one of the time-stop flags allows them,
 * and in that case `skippedResult` is returned. A guarded pair returns self's collision
 * type flags; a recorded hit returns the index checked by the heat-on-grass test. */
static u32 apply_collision_hit(CollisionData *self, CollisionData *other, u32 skippedResult) {
    bool timeStopped = battle_time_stop_flag() != 0;
    u32 selfObjectFlags = self->ObjectFlags1;

    if (timeStopped && (selfObjectFlags & TIME_STOP_HIT_OBJECT_FLAG) == 0 &&
        (other->SelfCollisionTypeFlags & TIME_STOP_HIT_TYPE_FLAG) == 0) {
        return skippedResult;
    }

    u32 selfTypeFlags = self->SelfCollisionTypeFlags;

    /* The other side is guarded and self does not pierce. */
    if ((other->ObjectFlags1 & GUARD_OBJECT_FLAG) != 0 && (selfTypeFlags & PIERCE_GUARD_TYPE_FLAG) == 0) {
        return selfTypeFlags;
    }

    /* Self is guarded and the other side does not pierce. */
    if ((selfObjectFlags & GUARD_OBJECT_FLAG) != 0 && (other->SelfCollisionTypeFlags & PIERCE_GUARD_TYPE_FLAG) == 0) {
        return selfTypeFlags;
    }

    /* Merge the collision type flags and the secondary element into self. */
    self->HitByTypeFlags |= other->SelfCollisionTypeFlags;
    self->CollisionSecondaryElements |= other->SecondaryElement;

    /* Add the other side's damage to the slot of its primary element. */
    (&self->PrimaryElementDamages)[other->PrimaryElement] += other->SelfDamage;

    /* The heat-on-grass bonus goes to the first damage slot. */
    call_applyHeatOnGrassDamage_300766c_result heat = call_applyHeatOnGrassDamage_300766c(self, other);
    self->PrimaryElementDamages += heat.damage;
    return heat.checkedIndex;
}

/* Heat-on-grass collision between two collision records.
 * A hit skipped because of time stop reports 0. */
u32 collide_heat_on_grass(CollisionData *self, CollisionData *other) {
    return apply_collision_hit(self, other, 0);
}

/* battle_applyCollisionHitDamage_3007692(r0 = self, r1 = other) -> r3 */
Next battle_applyCollisionHitDamage_3007692(void) {
    R3 = apply_collision_hit(G(CollisionData, R0), G(CollisionData, R1), R3);
    RETURN_TO_CALLER();
}

/* ── object_applyElementPanelRules_3007708 ── */
BattlePauseQuery query_battle_paused(void);
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
u32 change_panel_type(u32 x, u32 y, u32 type, u32 *panel_address_out, u32 *lookup_value_out, u32 *old_type_out);

enum {
    /* collision type flags that exempt the object from the panel rules */
    PANEL_RULE_EXEMPT_TYPE_FLAGS = 0xC000000,
    /* panel type that every rule turns the panel into */
    PANEL_RULE_RESULT_TYPE = 2,
    /* panel types that have a rule, by the element that triggers it */
    PANEL_RULE_HEAT_TARGET = 6,
    PANEL_RULE_AQUA_TARGET = 8,
    PANEL_RULE_WOOD_TARGET_FIRST = 9,
    PANEL_RULE_WOOD_TARGET_LAST = 12,
    /* primary elements other than Heat that trigger a rule */
    PANEL_RULE_ELEMENT_AQUA = 2,
    PANEL_RULE_ELEMENT_WOOD = 4
};

/* Converts the panel at (x, y). The values passed to the panel type change are
 * stored in the results first, so whatever it does not overwrite keeps them. */
static void convert_panel(u32 x, u32 y, u32 *outValue, u32 *outDetail, u32 *outTypeFlags, SetPanelTypeResult *outChange,
                          u32 *old_type_out) {
    *outValue = x;
    *outDetail = y;
    *outTypeFlags = PANEL_RULE_RESULT_TYPE;
    u32 panel_address = 0;
    u32 lookup_value = 0;
    u32 change_panel_type_result =
        change_panel_type(x, y, PANEL_RULE_RESULT_TYPE, &panel_address, &lookup_value, old_type_out);
    *outChange = (SetPanelTypeResult){(*old_type_out), change_panel_type_result};
}

/* Applies the element rules to the panel under (x, y) for the given collision data.
 * Nothing happens while the battle is paused, when there is no panel, or when the
 * collision has the exempting type flags set.
 * old_type_out is set by the last of these calls: lookup_panel_data, set_panel_type__object_setPanelType; it stays as it is when there is none. */
void object_applyElementPanelRules(u32 x, u32 y, CollisionData *collision, u32 *outValue, u32 *outDetail,
                                   u32 *outTypeFlags, SetPanelTypeResult *outChange, u32 *old_type_out) {
    if (query_battle_paused().paused) {
        return;
    }

    PanelDataLookup panel = lookup_panel_data(x, y);
    *old_type_out = panel.checkedIndex;
    /* without a panel change, the checked index of the lookup is what remains */
    *outChange = (SetPanelTypeResult){panel.checkedIndex, 0};
    if (panel.panelData == NULL) {
        *outValue = 0;
        *outDetail = panel.auxValue;
        return;
    }

    u32 typeFlags = collision->SelfCollisionTypeFlags;
    *outDetail = PANEL_RULE_EXEMPT_TYPE_FLAGS;
    *outTypeFlags = typeFlags;
    if (typeFlags & PANEL_RULE_EXEMPT_TYPE_FLAGS) {
        *outValue = (uintptr_t)panel.panelData;
        return;
    }

    u32 panelType = panel.panelData->Type;
    u32 triggerElement;

    if (panelType == PANEL_RULE_HEAT_TARGET) {
        triggerElement = ELEM_HEAT;
    } else if (panelType == PANEL_RULE_AQUA_TARGET) {
        triggerElement = PANEL_RULE_ELEMENT_AQUA;
    } else if (panelType >= PANEL_RULE_WOOD_TARGET_FIRST && panelType <= PANEL_RULE_WOOD_TARGET_LAST) {
        triggerElement = PANEL_RULE_ELEMENT_WOOD;
    } else {
        /* no rule for this panel type */
        *outValue = panelType;
        return;
    }

    u32 element = collision->PrimaryElement;
    if (element != triggerElement) {
        *outValue = element;
        return;
    }
    convert_panel(x, y, outValue, outDetail, outTypeFlags, outChange, old_type_out);
}

/* object_applyElementPanelRules_3007708(r0 = x, r1 = y, r2 = collision) -> r0, r1, r2, r3 */
Next object_applyElementPanelRules_3007708(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SetPanelTypeResult panelChange = {R3, 0};
    object_applyElementPanelRules(R0, R1, G(CollisionData, R2), &R0, &R1, &R2, &panelChange, &R3);
    R3 = panelChange.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionPanels_300777C ── */
/* Region byte of a collision object: bit 7 picks the fixed panel block, the rest indexes a table. */
enum {
    REGION_FIXED_BLOCK = 0x80,
    REGION_INDEX_MASK = 0x7F,
    OFFSET_LIST_END = 0x7F, /* dx value that ends a panel offset list */
    FIRST_PANEL_COLUMN_object_updateCollisionPanels_300777C = 1,
    FIRST_PANEL_ROW_object_updateCollisionPanels_300777C = 1,
    LAST_PANEL_COLUMN_object_updateCollisionPanels_300777C = 6,
    LAST_PANEL_ROW_object_updateCollisionPanels_300777C = 3
};

/* One entry of a region's panel offset list (layout as this function uses it). */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset;

u32 set_panel_collision_bit(u32 panelIndex, u32 column, CollisionData *collisionData);
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY);
u32 flip_direction(u32 a, u32 b);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Region bit 7 clear: walk this region's panel offset list. Each entry is a signed
 * (dx, dy) pair relative to the object's panel; dx is mirrored by the facing direction.
 * The three out values are the walk's working values; the panel parameter update
 * leaves its own behind, so nothing is stored after it. */
static CollisionWalkCompare update_offset_list_panels(CollisionData *object, u32 region, u32 params_row, u32 *row_out,
                                                      u32 *bitmap_out, u32 *filter_out) {
    const PanelOffset *offset = (const PanelOffset *)PanelOffsetListsPointerTable[region];
    u32 direction = flip_direction(object->Alliance, object->Flip);
    CollisionWalkCompare out;

    /* values left if the list is empty */
    *row_out = object->Flip;
    *bitmap_out = A_object_getFlipDirection + 1;
    *filter_out = params_row;

    for (;;) {
        s32 dx = offset->dx;
        if (dx == OFFSET_LIST_END) {
            break;
        }

        s32 dy = offset->dy;
        u32 panel_y_origin = object->PanelY;
        u32 panel_x = dx * direction + object->PanelX;
        u32 panel_y = dy + panel_y_origin;
        PanelOnGrid on_grid = panel_on_grid(panel_x, panel_y);

        *row_out = on_grid.row;
        *bitmap_out = panel_y_origin;
        *filter_out = A_object_isValidPanel + 1;
        if (on_grid.valid != 0) {
            *row_out = panel_y;
            *bitmap_out = set_panel_collision_bit(panel_x, panel_y, object);
            update_panel_parameters__object_updatePanelParameters(panel_x, panel_y);
        }
        offset++;
    }

    out.compared = OFFSET_LIST_END;
    out.limit = OFFSET_LIST_END;
    return out;
}

/* Region bit 7 set: scan the whole grid (columns 1..6, rows 1..3). Each panel that
 * passes the region's flag filter gets its collision bit set. */
static CollisionWalkCompare update_fixed_block_panels(CollisionData *object, u32 region, u32 params_row, u32 *row_out,
                                                      u32 *bitmap_out, u32 *filter_out) {
    const Rec_byte_8019C34 *filter = &byte_8019C34[region & REGION_INDEX_MASK];
    u32 wanted_set = filter->unk_00;
    u32 wanted_clear = filter->unk_04;
    CollisionWalkCompare out;
    s32 column;
    s32 row;

    for (row = FIRST_PANEL_ROW_object_updateCollisionPanels_300777C;
         row <= LAST_PANEL_ROW_object_updateCollisionPanels_300777C; row++) {
        for (column = FIRST_PANEL_COLUMN_object_updateCollisionPanels_300777C;
             column <= LAST_PANEL_COLUMN_object_updateCollisionPanels_300777C; column++) {
            *filter_out = wanted_clear;
            PanelTest test = test_panel_with_checked_index(column, row, wanted_set, wanted_clear, filter_out);

            *row_out = test.check.panel_aux;
            if (test.check.result != 0) {
                *row_out = row;
                *bitmap_out = set_panel_collision_bit(column, row, object);
                /* the parameters are recomputed for (row, params_row), not (column, row) */
                *row_out = params_row;
                update_panel_parameters__object_updatePanelParameters(row, params_row);
            }
        }
    }

    *bitmap_out = wanted_set;
    *filter_out = wanted_clear;
    out.compared = row;
    out.limit = LAST_PANEL_ROW_object_updateCollisionPanels_300777C;
    return out;
}

/* Set the collision bits of the panels covered by this object's collision region. */
CollisionWalkCompare update_collision_panels_object_updateCollisionPanels_300777C(CollisionData *object, u32 params_row,
                                                                                  u32 *row_out, u32 *bitmap_out,
                                                                                  u32 *filter_out) {
    u32 region = object->Region;

    if (region & REGION_FIXED_BLOCK) {
        return update_fixed_block_panels(object, region, params_row, row_out, bitmap_out, filter_out);
    }
    return update_offset_list_panels(object, region, params_row, row_out, bitmap_out, filter_out);
}

Next object_updateCollisionPanels_300777C(void) {
    u32 object = R0;
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    CollisionWalkCompare out =
        update_collision_panels_object_updateCollisionPanels_300777C(G(CollisionData, object), R8, &R1, &R2, &R3);
    R0 = R8 = object;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(out.compared, out.limit);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectCollisionArea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CollisionBitClear test_and_clear_collision_index_bit(u32 column, u32 row, CollisionData *collisionData);
/* generated wrapper: object_testAndClearCollisionIndexBit calls its typed function test_and_clear_collision_index_bit directly (C values, no guest registers) */
static inline void call_object_testAndClearCollisionIndexBit_battle_clearObjectCollisionArea(
    u32 column, u32 row, CollisionData *collisionData) {
    test_and_clear_collision_index_bit(column, row, collisionData);
}

/* One entry of a panel offset list, layout as this function uses it: a covered panel relative to the object. */
typedef struct {
    s8 dx;
    s8 dy;
} CollisionPanelOffset;

/* Entry-list terminator in each PanelOffsetLists table. */
#define PANEL_LIST_END_battle_clearObjectCollisionArea 0x7F

u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_get_alliance_direction(u32 field4) {
    u32 result = alliance_direction_offset(field4);
    return (0u - result);
}

/* Clear the collision bit of every panel the object covers.
 * The offset list for the object's shape holds (dx, dy) pairs ending with 0x7F.
 * dx is mirrored by the object's alliance direction (+1 or -1). */
static void clear_object_collision_area(CollisionData *object) {
    const CollisionPanelOffset *entry = (const CollisionPanelOffset *)PanelOffsetListsPointerTable[object->Region];
    u32 direction = call_get_alliance_direction(object->Alliance);

    for (;;) {
        s32 dx = entry->dx;
        if (dx == PANEL_LIST_END_battle_clearObjectCollisionArea) {
            break;
        }
        s32 dy = entry->dy;

        u32 column = dx * direction + object->PanelX;
        u32 row = dy + object->PanelY;
        call_object_testAndClearCollisionIndexBit_battle_clearObjectCollisionArea(column, row, object);

        entry++;
    }
}

/* battle_clearObjectCollisionArea: frees the collision bits of the panels the object occupies. */
Next battle_clearObjectCollisionArea(void) {
    clear_object_collision_area(G(CollisionData, R0));
    RETURN_TO_CALLER();
}

/* ── object_setPanelCollisionBit ── */
/* Set the collision bit of one panel in the panel collision table.
 * The table has one u32 per cell, indexed by panelIndex + column * 8.
 * Returns the collision index bit that was ORed in (the original leaves it in r2). */
u32 set_panel_collision_bit(u32 panelIndex, u32 column, CollisionData *collisionData) {
    u32 cellIndex = panelIndex + (column << 3);
    u32 *cellAddr = &unk_2034F60[cellIndex];
    u32 cellBits = *cellAddr;
    u32 bit = collisionData->CollisionIndexBit;
    *cellAddr = cellBits | bit;
    return bit;
}

/* object_setPanelCollisionBit(r0 = panel index, r1 = column, r2 = collision data) -> r2 */
Next object_setPanelCollisionBit(void) {
    R2 = set_panel_collision_bit(R0, R1, G(CollisionData, R2));
    RETURN_TO_CALLER();
}

/* ── object_testAndClearCollisionIndexBit ── */
/* Collision index table: 8 words per row, indexed as row * 8 + column (layout inferred from the asm). */

/* Results of clearing one collision index bit, mirroring the registers the original leaves behind. */

/* Clear the collision index bit for the given table cell and report the old state.
 * The flags come from (oldWord & bitMask), i.e. whether the bit was set before. */
CollisionBitClear test_and_clear_collision_index_bit(u32 column, u32 row, CollisionData *collisionData) {
    CollisionBitClear result;
    u32 *wordAddr = &unk_2034F60[(column + (row << 3))];
    u32 oldWord = *wordAddr;
    u32 bitMask = collisionData->CollisionIndexBit;
    u32 newWord = oldWord & ~bitMask;

    *wordAddr = newWord;

    result.oldWord = oldWord;
    result.newWord = newWord;
    result.bitMask = bitMask;
    result.wordAddr = (uintptr_t)wordAddr;
    return result;
}

/* object_testAndClearCollisionIndexBit(r0 = column, r1 = row, r2 = collision data) -> r0..r3, nz */
Next object_testAndClearCollisionIndexBit(void) {
    CollisionBitClear r = test_and_clear_collision_index_bit(R0, R1, G(CollisionData, R2));
    R0 = r.oldWord;
    R1 = r.newWord;
    R2 = r.bitMask;
    R3 = r.wordAddr;
    SET_FLAGS_NZ(r.oldWord & r.bitMask);
    RETURN_TO_CALLER();
}

/* ── object_updateAllPanelParameters ── */
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY);

enum { FIRST_PANEL_COLUMN = 1, FIRST_PANEL_ROW = 1, LAST_PANEL_COLUMN = 7, LAST_PANEL_ROW = 4 };

/* Recompute the parameters of every battle panel, from the last row and column down to the first. */
void update_all_panel_parameters(void) {
    for (u32 row = LAST_PANEL_ROW; row >= FIRST_PANEL_ROW; row--) {
        for (u32 column = LAST_PANEL_COLUMN; column >= FIRST_PANEL_COLUMN; column--) {
            update_panel_parameters__object_updatePanelParameters(column, row);
        }
    }
}

/* object_updateAllPanelParameters(r10) -> no result of its own; what the last panel update leaves stays.
 * Flags come from the final "sub r5, #1" (row 1 - 1 = 0): Z=1, C=1, N=0, V=0. */
Next object_updateAllPanelParameters(void) {
    update_all_panel_parameters();
    RETURN_TO_CALLER();
}

/* ── _object_updatePanelParameters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3;
    bool c, v;
} call__object_getPanelDataOffset_result__object_updatePanelParameters;
/* register form: generated wrapper: _object_getPanelDataOffset has no typed C interface yet */
static inline call__object_getPanelDataOffset_result__object_updatePanelParameters
call__object_getPanelDataOffset__object_updatePanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(_object_getPanelDataOffset);
    return (call__object_getPanelDataOffset_result__object_updatePanelParameters){R0, R3, CARRY_FLAG(),
                                                                                  OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool c, v;
} call_object_orHighCollisionFlagsForMaskedEntities_result;
/* register form: generated wrapper: object_orHighCollisionFlagsForMaskedEntities has no typed C interface yet */
static inline call_object_orHighCollisionFlagsForMaskedEntities_result
call_object_orHighCollisionFlagsForMaskedEntities(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_orHighCollisionFlagsForMaskedEntities);
    return (call_object_orHighCollisionFlagsForMaskedEntities_result){R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: object_orHighCollisionFlagsForMaskedEntities returns r3 but takes no r3 argument, so it
 * may leave r3 untouched on some path; r3 must hold what the original has there at the call. */
static u32 or_entity_collision_flags(u32 panelX, u32 panelY, u32 liveR3) {
    R3 = liveR3;
    return call_object_orHighCollisionFlagsForMaskedEntities(panelX, panelY).r0;
}

/* Add the "reserved" bit and the flags of the entities on the panel, then store the panel's flags.
 * Returns the stored flags. */
static u32 finish_panel_flags(Rec_finish_panel_flags_panel *panel, u32 flags, u32 reserver, u32 panelX, u32 panelY,
                              u32 liveR3) {
    u32 reservedFlag = 0;
    if (reserver != 0) {
        reservedFlag = 0x80;
    }
    flags |= reservedFlag;

    flags |= or_entity_collision_flags(panelX, panelY, liveR3);
    panel->Flags = flags;
    return flags;
}

/* Rebuild a panel's flag word from its type, alliance, reservation and occupants.
 * Returns the new flags, or 0 if there is no panel at (panelX, panelY). */
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY) {
    u32 panel = call__object_getPanelDataOffset__object_updatePanelParameters(panelX, panelY).r0;
    if (panel == 0) {
        return 0;
    }

    u32 type = G(PanelData, panel)->Type;
    G(PanelData, panel)->CachedType = type;
    u32 typeFlags = LD32(IWRAM_ROM(A_word_3007924) + type * 4);

    u32 alliance = G(PanelData, panel)->Alliance;
    G(PanelData, panel)->DisplayAlliance = alliance;

    u32 flags = type | typeFlags | (alliance << 5);
    BattleObject *reserver = G(BattleObject, G(PanelData, panel)->ReserverObjectPtr);
    return finish_panel_flags(G(Rec_finish_panel_flags_panel, panel), flags, (uintptr_t)reserver, panelX, panelY,
                              typeFlags);
}

/* _object_updatePanelParameters(r0 = panel x, r1 = panel y) */
Next _object_updatePanelParameters(void) {
    u32 flags = update_panel_parameters__object_updatePanelParameters(R0, R1);
    SET_FLAGS_NZ(flags);
    RETURN_TO_CALLER();
}

/* Mid-function entry: r0 = panel data, r1 = flags so far, r2 = reserver object, r4/r5 = panel x/y */
Next call_3007904(void) {
    u32 flags = finish_panel_flags(G(Rec_finish_panel_flags_panel, R0), R1, R2, R4, R5, R3);
    SET_FLAGS_NZ(flags);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── _object_getPanelDataOffset ── */
/* _object_getPanelDataOffset: 03007958-03007978 THUMB, bn6f asm38.s:4509. Returns the ePanelData
 * address of the panel at (panelX, panelY), where panelX is in [1,6] and panelY is in [1,3]. Outside
 * that range the result is 0. */
enum {
    PANEL_GRID_COLUMNS = 6, /* valid panelX is 1..6 */
    PANEL_GRID_ROWS = 3     /* valid panelY is 1..3 */
};

PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY) {
    PanelDataLookup out;
    u32 columnIndex = panelX - 1;
    u32 rowIndex = panelY - 1;

    /* Panel x must be in [1,6]: columnIndex < PANEL_GRID_COLUMNS */
    if (columnIndex >= PANEL_GRID_COLUMNS) {
        out.panelData = NULL;
        out.auxValue = panelY; /* unchanged */
        out.checkedIndex = columnIndex;
        out.flagLhs = columnIndex; /* compare against the column limit */
        out.flagRhs = 0u - PANEL_GRID_COLUMNS;
        return out;
    }

    /* Panel y must be in [1,3]: rowIndex < PANEL_GRID_ROWS */
    if (rowIndex >= PANEL_GRID_ROWS) {
        out.panelData = NULL;
        out.auxValue = panelY; /* unchanged */
        out.checkedIndex = rowIndex;
        out.flagLhs = rowIndex; /* compare against the row limit */
        out.flagRhs = 0u - PANEL_GRID_ROWS;
        return out;
    }

    /* the panel table has 8 entries per row, including the off-grid border */
    u32 panelIndex = (panelY << 3) + panelX;

    out.panelData = (PanelData *)ePanelData + panelIndex;
    out.auxValue = A_ePanelData; /* the table base */
    out.checkedIndex = rowIndex;
    out.flagLhs = panelIndex << 5; /* the final add: byte offset of the entry */
    out.flagRhs = A_ePanelData;    /* plus the table base */
    return out;
}

/* _object_getPanelDataOffset(panelX, panelY) -> panel data address or 0;
 * the second result and the checked index are left as the original leaves them;
 * sets N, Z, C, V. */
Next _object_getPanelDataOffset(void) {
    PanelDataLookup lookup = lookup_panel_data(R0, R1);
    R0 = (u32)(uintptr_t)lookup.panelData;
    R1 = lookup.auxValue;
    R3 = lookup.checkedIndex;
    SET_FLAGS_ADD(lookup.flagLhs, lookup.flagRhs);
    /* Z and N come from the result (zero on the failure paths, the final add on success). */
    RETURN_TO_CALLER();
}

/* ── object_orHighCollisionFlagsForMaskedEntities ── */

#define COLLISION_ENTRY_SIZE      0xA8
#define FIRST_ENTITY_BIT          0x80000000u
#define HIGH_COLLISION_FLAGS_MASK 0xFFFF0000u

/* Detect signed overflow in a 32-bit addition. */
bool add_overflows_s32(u32 a, u32 b) {
    u32 sum = a + b;
    return (((a ^ sum) & (b ^ sum)) >> 31) != 0;
}

CollisionFlagsResult or_high_collision_flags_for_masked_entities(u32 maskIndex, u32 slot, u32 previousFlags) {
    u32 slotOffset = slot << 3;
    u32 mask = unk_2034F60[maskIndex + slotOffset];
    CollisionData *entry = eToolkit.CollisionDataPtr;
    u32 combinedFlags = 0;
    u32 lastFlags = previousFlags;
    add_overflows_s32(maskIndex, slotOffset);

    /* The highest mask bit selects the first collision entry. */
    while (mask != 0) {
        bool selected = (mask & FIRST_ENTITY_BIT) != 0;
        mask <<= 1;

        if (selected) {
            lastFlags = entry->SelfCollisionTypeFlags & HIGH_COLLISION_FLAGS_MASK;
            combinedFlags |= lastFlags;
        }

        add_overflows_s32((uintptr_t)entry, COLLISION_ENTRY_SIZE);
        ++entry;
    }

    return (CollisionFlagsResult){
        .combinedFlags = combinedFlags, .nextEntry = entry, .remainingMask = mask, .lastFlags = lastFlags};
}

Next object_orHighCollisionFlagsForMaskedEntities(void) {
    CollisionFlagsResult result = or_high_collision_flags_for_masked_entities(R0, R1, R3);
    R0 = result.combinedFlags;
    R1 = (uintptr_t)result.nextEntry;
    R2 = result.remainingMask;
    R3 = result.lastFlags;
    /* Reproduce signed overflow with carry clear. */
    RETURN_TO_CALLER();
}

/* ── _object_setPanelType ── */
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY);

enum {
    /* Panel types FIRST..LAST (inclusive) restart the panel's type timer. */
    PANEL_TYPE_TIMED_FIRST = 9,
    PANEL_TYPE_TIMED_LAST = 0xC,
    PANEL_TYPE_TIMER_FRAMES = 0x708
};

/* Change the type of the panel at (x, y), unless its current type is 0,
 * then recompute the panel's flags and return them (0 when nothing changed).
 * Only when nothing changes are the three out-values written: the panel data
 * address, the lookup's second value and the old type. After a refresh they
 * are left as the parameter update leaves them. */
u32 change_panel_type(u32 x, u32 y, u32 type, u32 *panel_address_out, u32 *lookup_value_out, u32 *old_type_out) {
    PanelDataLookup lookup = lookup_panel_data(x, y);
    PanelData *panel = lookup.panelData;
    u32 old_type = panel->Type;

    if (old_type == 0) {
        *panel_address_out = (uintptr_t)panel;
        *lookup_value_out = lookup.auxValue;
        *old_type_out = old_type;
        return old_type;
    }

    panel->Type = type;
    if (type >= PANEL_TYPE_TIMED_FIRST && type <= PANEL_TYPE_TIMED_LAST) {
        panel->TypeTimer = PANEL_TYPE_TIMER_FRAMES;
    }

    return update_panel_parameters__object_updatePanelParameters(x, y);
}

/* Entry point for other C code; the object the caller passes along is not needed. */
SetPanelTypeResult set_panel_type__object_setPanelType(u32 x, u32 y, u32 type, u32 object) {
    u32 panel_address = 0;
    u32 lookup_value = 0;
    u32 old_type = 0;
    u32 flags = change_panel_type(x, y, type, &panel_address, &lookup_value, &old_type);
    return (SetPanelTypeResult){old_type, flags};
}

Next _object_setPanelType(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    change_panel_type(R0, R1, R2, &R0, &R1, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
