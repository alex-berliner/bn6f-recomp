/*
 * engine/interrupts.c
 * The interrupt handlers, the DMA request queue and the fast tile copies that run from internal RAM.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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

void setup_interrupt_callbacks(const u32 *default_callbacks) {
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
