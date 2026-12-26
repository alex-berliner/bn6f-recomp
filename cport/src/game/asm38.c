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
#define IRQ_IE_IF_ADDRESS      0x04000200  /* IE in the low half, IF in the high half */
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
#define PSR_MODE_IRQ_MASKS 0xDF  /* mode bits and IRQ/FIQ disables */
#define PSR_SYSTEM_MODE    0x1F  /* system mode, interrupts enabled */
#define PSR_IRQ_MODE       0x92  /* IRQ mode, IRQs disabled */

typedef struct {
    u32 spsr;
    u32 ime;
    u32 ie_if;
} InterruptedState;

/* register form: calls the handler through its code address, keeping the
 * interrupted code's system-mode LR on the system stack around the call. */
static void call_interrupt_handler(u32 handler, u32 table_entry, u32 ie_if_left,
                                   u32 cpsr, u32 table_offset) {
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
    static const u8 normal_order[14]  = { 2, 7, 6, 0, 1, 3, 4, 5, 8, 9, 10, 11, 12, 13 };
    static const u8 flagged_order[14] = { 7, 6, 0, 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13 };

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
    if (!(order == normal_order && irq == IRQ_VCOUNT))
        ST16(IRQ_IME_ADDRESS, 1);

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
    if (irq == 0)
        cpsr |= PSR_Z;
    if (irq == 0 || irq >= 0x100)
        cpsr &= ~PSR_C;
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
static u32 get_jump_offset(void) { /* register form: calls eStruct200BC30_getJumpOffset00_pushpop, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(eStruct200BC30_getJumpOffset00_pushpop);
    return R0;
}

/* Runs one jump-table handler. It is entered with its own address in r0 and
 * its table offset in r1, as in the original. */
static void run_handler(u32 handler, u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
}

/* The code that directly follows the dispatcher, which it falls through into.
 * r0 still holds the popped return address at that point. */
static void run_following_routine(u32 return_address) { /* register form: calls main_processDmaRequestAndIncFrameCounter_3005CF0, which has no typed C interface yet (noted by the tool) */
    R0 = return_address;
    GUEST_CALL(main_processDmaRequestAndIncFrameCounter_3005CF0);
}

/* Pick the handler for the current eStruct200BC30 state from iJumpTable3005D10,
 * run it, then continue into main_processDmaRequestAndIncFrameCounter_3005CF0.
 * Returns the caller's return address, which the calls above would otherwise overwrite. */
static u32 dispatch_jump_table(u32 return_address) {
    u32 offset = get_jump_offset();
    u32 handler = LD32(IWRAM_ROM(A_iJumpTable3005D10) + offset);

    run_handler(handler, offset);
    run_following_routine(return_address);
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

/* Advance the game frame counter once per frame, after the DMA0 queue is processed.
 * Returns the counter value from before the increment, so the adapter can set the flags
 * the original ADDS leaves behind. */
static u32 advance_frame_counter(void) {
    call_dma0_processPendingRequest();
    u32 previous = gameFrameCounter;
    gameFrameCounter = previous + 1;
    return previous;
}

/* main_processDmaRequestAndIncFrameCounter_3005CF0(lr = return address) -> nz c v (preserved lr) */
Next main_processDmaRequestAndIncFrameCounter_3005CF0(void) {
    u32 previous = advance_frame_counter();
    SET_FLAGS_ADD(previous, 1);
    RETURN_TO_CALLER();
}

/* ── dma0_processPendingRequest ── */
/* Request block at byte_20081B0: byte 0 is the request kind (0 = idle, 0x80 = cancel),
 * then the DMA0 control bits, count, source and destination for a queued copy. */
#define DMA0_REQUEST_IDLE    0x00
#define DMA0_REQUEST_CANCEL  0x80
#define DMA_ENABLE_BIT       0x80000000u

void copy_words_wrapper(u32 src, u32 dest, u32 size);
/* generated wrapper: copyWordsWrapper calls its typed function copy_words_wrapper directly (C values, no guest registers) */
static inline void call_copy_words_via_wrapper(u32 src, u32 dst, u32 ctrl) {
    copy_words_wrapper(src, dst, ctrl);
}

/* Starts or cancels the pending DMA0 request. */
void dma0_process_pending_request(void) {
    Rec_byte_20081B0 *request = G(Rec_byte_20081B0, A_byte_20081B0);
    u8 kind = request->unk_00;

    if (kind == DMA0_REQUEST_IDLE)
        return;

    /* Clear the enable bit of the current DMA0 transfer. */
    ST32(A_DMA0SourceAddress + 8,
         LD32(A_DMA0SourceAddress + 8) & ~DMA_ENABLE_BIT);

    if (kind == DMA0_REQUEST_CANCEL) {
        request->unk_00 = 0;
        return;
    }

    /* Program the DMA0 registers from the request block. */
    REG_DMA0SAD = request->unk_0C;
    REG_DMA0DAD = request->unk_08;
    {
        u32 control = request->unk_01 | ((u32)request->unk_02 << 16);
        ST32(A_DMA0SourceAddress + 8, control);
    }

    /* Run the word copy for this request. */
    {
        u32 ctrl = request->unk_10;
        u32 src = request->unk_04;
        u32 dst = request->unk_0C;
        call_copy_words_via_wrapper(src, dst, ctrl);
    }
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

typedef struct {
    u32 table_end;       /* address just past the last callback table entry written */
    u32 last_callback;   /* last callback pointer copied */
} InterruptSetupResult;

static InterruptSetupResult setup_interrupt_callbacks(const u32 *default_callbacks) {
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

    InterruptSetupResult result = { (uintptr_t)dst, last };
    return result;
}

/* irq_initCallbackTableAndEnable_3005DA0: no arguments.
 * Leaves r0 = 1, r1 = 0x2005, r2 = end of callback table, r3 = last copied word.
 * r4-r7 and lr are restored by the original's pop, so they are not written here.
 * Flags: the original's last flag-setting op is MOVS r0,#1 (N=0, Z=0), and the
 * loop's exit CMP r0,#14 left C=1, V=0. CMP 2,1 gives exactly N=0 Z=0 C=1 V=0. */
Next irq_initCallbackTableAndEnable_3005DA0(void) {
    InterruptSetupResult r = setup_interrupt_callbacks(G(u32, IWRAM_ROM(A_off_3005CA0)));
    R0 = 1;
    R1 = INTERRUPT_ENABLE_MASK;
    R2 = r.table_end;
    R3 = r.last_callback;
    SET_FLAGS_CMP(2, 1);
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

/* _SetInterruptCallback(r0 = interrupt_idx, r1 = callback) -> r2 = table base,
 * r3 = IME register address, flags from the last MOV (result 0). r4 is preserved. */
Next _SetInterruptCallback(void) {
    set_interrupt_callback__SetInterruptCallback(R0, R1);
    R2 = A_iInterruptCallbackTable;
    R3 = A_InterruptMasterEnableRegister;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── irq_enableBits ── */
/* irq_enableBits: ORs bits into the interrupt enable register (REG_IE).
 * Interrupts are masked (IME = 0) during the write and IME is then restored.
 * Returns the new IE value, including any bits of the argument above the register's width. */
static u32 irq_enable_bits(u32 bits) {
    u16 saved_ime = REG_IME;    /* remember whether interrupts were enabled */
    REG_IME = 0;                /* mask all interrupts while changing IE */

    u32 enabled_irqs = REG_IE | bits;
    REG_IE = enabled_irqs;

    REG_IME = saved_ime;        /* restore the previous IME setting */
    return enabled_irqs;
}

/* irq_enableBits(r0 = bits) -> r1 = &IE, r2 = new IE value, r3 = &IME, N/Z of r2 */
Next irq_enableBits(void) {
    R2 = irq_enable_bits(R0);
    R1 = A_InterruptEnableRegister;
    R3 = A_InterruptMasterEnableRegister;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── start_clearIrqEnableBits ── */
/* Disable interrupts (IME = 0), clear the given bits in the IE register,
 * then restore the previous IME value. Returns the new IE value. */
static u32 clear_irq_enable_bits(u32 bits) {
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
    SET_FLAGS_NZ(ie);
    RETURN_TO_CALLER();
}

/* ── irq_clearDword3001D60WithImeOff_3005E18 ── */
/* Clears dword_3001D60 with interrupts masked. Saves IME, disables it, writes the
 * flag, then restores the saved IME value. */
void clear_flag_with_irqs_masked(void) {
    u16 saved_ime = REG_IME;
    REG_IME = 0;          /* disable all interrupts */
    dword_3001D60 = FALSE;
    REG_IME = saved_ime;  /* restore previous IME state */
}

/* irq_clearDword3001D60WithImeOff_3005E18: clears dword_3001D60 with interrupts masked.
 * Outputs: r0 = FALSE, r1 = &dword_3001D60, r2 = 0, r3 = &IME, flags from r0 (Z set).
 * r4 is preserved. */
Next irq_clearDword3001D60WithImeOff_3005E18(void) {
    clear_flag_with_irqs_masked();
    R0 = FALSE;
    R1 = A_dword_3001D60;
    R2 = 0;
    R3 = A_InterruptMasterEnableRegister;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── init_installCommIntrHandlers ── */
void set_interrupt_callback__SetInterruptCallback(u32 interrupt_idx, u32 callback);

/* Callback table positions used by the comm system, as _SetInterruptCallback takes them. */
enum {
    COMM_SIO_INTERRUPT = 0x18,
    COMM_LINK_STATE_INTERRUPT = 0x1C
};

/* init_installCommIntrHandlers: 03005E2C-03005E60 THUMB, bn6f asm38.s:397
 * Saves the interrupt master enable, turns all interrupts off, sets the comm
 * flag, installs the SIO and link-state interrupt callbacks, then restores
 * the master enable. */
static void install_comm_interrupt_handlers(void) {
    u16 saved_ime = REG_IME;
    REG_IME = 0;
    dword_3001D60 = TRUE;

    set_interrupt_callback__SetInterruptCallback(COMM_SIO_INTERRUPT, A_libSIO814469C + 1);
    set_interrupt_callback__SetInterruptCallback(COMM_LINK_STATE_INTERRUPT, A_sio_linkStateUpdate + 1);

    REG_IME = saved_ime;
}

Next init_installCommIntrHandlers(void) {
    install_comm_interrupt_handlers();
    R0 = COMM_LINK_STATE_INTERRUPT;
    R1 = A_sio_linkStateUpdate + 1;
    R2 = A_iInterruptCallbackTable;
    R3 = A_InterruptMasterEnableRegister;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── start_enableInterrupts ── */
/* Enable interrupts by writing 1 to the Interrupt Master Enable register (16-bit store).
 * Returns the value written. */
static u32 enable_interrupts(void) {
    const u32 ime_on = 1;
    REG_IME = ime_on;
    return ime_on;
}

/* start_enableInterrupts: 03005E60-03005E6A THUMB
 * Outputs: r2 = 1, r3 = &InterruptMasterEnableRegister, flags from r2 (mov r2, #1).
 * r4 is saved and restored by the original, so it is left unchanged. */
Next start_enableInterrupts(void) {
    R2 = enable_interrupts();
    R3 = A_InterruptMasterEnableRegister;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── disableInterrupts ── */
/* Globally disable interrupts by clearing the Interrupt Master Enable register. */
static void disable_interrupts(void) {
    REG_IME = 0;
}

/* disableInterrupts(void) -> r2 = 0, r3 = IME address, flags from r2 (Z set, N clear) */
Next disableInterrupts(void) {
    disable_interrupts();
    R3 = A_InterruptMasterEnableRegister;
    R2 = 0;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── iCopyBackgroundTiles ── */
enum { BG_BLOCK_SIDE = 32 };   /* cells per row and per column of a block */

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
CopyTilesResult copy_background_tiles(u32 start_col, u32 start_row, u32 block_index,
                                             u16 *tile_ids_addr, u32 width, u32 height) {
    u32 end_col = start_col + width;
    u32 end_row = start_row + height;
    BgTileIdBlock *block = (BgTileIdBlock *)eToolkit.iBGTileIdBlocks_Ptr + block_index;
    u16 *tile_id = tile_ids_addr;
    u32 row = start_row;
    u32 offset = 0;   /* byte offset of the last written cell, or the outside mask */
    u32 last = 0;     /* last tile id copied, or the combined position of a skipped cell */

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
            tile_id++;   /* advances for every cell, written or not */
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
    R1 = res.row, R2 = res.offset, R3 = res.tile_ptr, R4 = res.end_col,
    R5 = res.end_row, R6 = res.block, R7 = res.last;
    /* The last flag-setting instruction is the loop's cmp r1, r5. */
    SET_FLAGS_CMP(R1, R5);
    RETURN_TO_CALLER();
}

/* ── bg_fillTilemapRect_3005EBA ── */
enum {
    TILEMAP_WIDTH = 32,             /* cells per row of a tilemap */
    TILEMAP_LAYER_STRIDE = 0x800    /* bytes from one layer's tilemap to the next */
};

/* Set in a coordinate that lies outside the 32x32 map. */
#define OFF_MAP_BITS (~0x1Fu)

typedef struct {
    u32 y;            /* final row counter */
    u32 cell;         /* last cell byte offset; OFF_MAP_BITS if the last cell was off-map */
    u32 x_end;        /* x0 + width */
    u32 y_end;        /* y0 + height */
    u32 tilemap;      /* tilemap base for this layer */
    u32 last_column;  /* last column byte offset, or the last x|y if that cell was off-map */
} FillRectResult;

/* Writes `tile` into every cell of a width x height rectangle at (x0, y0) of
 * the 32x32 tilemap on `layer`. Cells outside the 32x32 map are skipped. */
static FillRectResult fill_tilemap_rect(u32 x0, u32 y0, u32 layer, u32 tile,
                                        u32 width, u32 height) {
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
                cell = (y << 6) + last_column;   /* 32 entries of 2 bytes per row */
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
    out.tilemap = (uintptr_t)tilemap;
    out.last_column = last_column;
    return out;
}

/* bg_fillTilemapRect_3005EBA(r0 = x0, r1 = y0, r2 = layer, r3 = tile, r4 = width, r5 = height)
 * Outputs: r1 r2 r4 r5 r6 r7, flags from cmp(final y, y_end); r0 is unchanged. */
Next bg_fillTilemapRect_3005EBA(void) {
    FillRectResult f = fill_tilemap_rect(R0, R1, R2, R3, R4, R5);
    R1 = f.y;
    R2 = f.cell;
    R4 = f.x_end, R5 = f.y_end;
    R6 = f.tilemap;
    R7 = f.last_column;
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
    BGR555_CHANNEL_MAX = 31,     /* largest value of one 5-bit channel */
    BGR555_CHANNEL_MASK = 0x1F,  /* isolates one 5-bit channel */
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
    u32 red   = color & BGR555_CHANNEL_MASK;
    u32 green = (color >> 5) & BGR555_CHANNEL_MASK;
    u32 blue  = (color >> 10) & BGR555_CHANNEL_MASK;

    u32 red_out   = fade_channel_toward_white(red, factorR);
    u32 green_out = fade_channel_toward_white(green, factorG);
    u32 blue_out  = fade_channel_toward_white(blue, factorB);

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
    GREEN_SHIFT  = 5,
    BLUE_SHIFT   = 10,
};

/* Subtract a colour-scaled copy of a 15-bit BGR colour from the colour itself.
 * Each 5-bit channel (red bits 0-4, green 5-9, blue 10-14) is multiplied by its
 * 16.16 fixed-point scale factor and shifted back into place. */
static u32 subtract_scaled_color(u32 color, u32 red_scale, u32 green_scale, u32 blue_scale) {
    u32 red   = color & CHANNEL_MASK;
    u32 green = (color >> GREEN_SHIFT) & CHANNEL_MASK;
    u32 blue  = (color >> BLUE_SHIFT) & CHANNEL_MASK;

    u32 scaled_red   = ((red << 12) * red_scale) >> 16;
    u32 scaled_green = (((green << 12) * green_scale) >> 16) << GREEN_SHIFT;
    u32 scaled_blue  = (((blue << 12) * blue_scale) >> 16) << BLUE_SHIFT;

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r9, r10, r11, r12; } call_palette_addOrSubtractColor_result;
/* register form: generated wrapper: palette_addOrSubtractColor has no typed C interface yet */
static inline call_palette_addOrSubtractColor_result call_palette_addOrSubtractColor(u32 r0, u32 r2, u32 r6, u32 r7) {
    R0 = r0;
    R2 = r2;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(palette_addOrSubtractColor);
    return (call_palette_addOrSubtractColor_result){ R3, R5, R6, R9, R10, R11, R12 };
}

ThresholdCompare compare_with_threshold(s32 value);
typedef struct { u32 at_or_above; bool v; } call_sub_3006428_result;
/* generated wrapper: sprite_isAtOrAboveByte20098A8_3006428 calls its typed function compare_with_threshold directly (C values, no guest registers) */
static inline call_sub_3006428_result call_sub_3006428(u32 r1) {
    ThresholdCompare result = compare_with_threshold((s32)r1);
    return (call_sub_3006428_result){ result.at_or_above, ((((u32)r1 ^ (u32)result.threshold) & ((u32)r1 ^ ((u32)r1 - (u32)result.threshold))) >> 31) != 0 };
}

/* sprite_acquireObjPaletteSlot: 03006108-030061A8, bn6f asm38.s:880
 *
 * Finds the saved palette slot for an object's sprite palette, or saves the palette
 * in a new slot. An object with a colour shader is matched using a shaded copy of
 * its palette. Returns the slot index, or 0xF if the table is full.
 */

#define PALETTE_SLOT_BYTES      32    /* one 16-colour palette: 8 words */
#define PALETTE_SLOT_MAX        15    /* the saved-palette table holds 15 entries */
#define PALETTE_SLOT_FULL       0xF   /* returned when the table is full */
#define PALETTE_LAST_WORD_OFF   0x1C  /* palettes are compared and copied from word 7 down to word 0 */
#define PALETTE_LOOP_EXIT       (-4)  /* counter value left behind by a downward word loop */
#define OBJ_PALETTE_IN_USE      0x10  /* bit set in the object's byte at +3 */

typedef struct {
    u32  slot;    /* r0: slot index, 0xF if full, or the source palette address */
    u32  count;   /* r4: saved-palette count on exit */
    u32  object;  /* r5 and r8 on exit */
    u32  r3;      /* r3 left by the original */
    u32  r6;      /* r6 left by the original's loops */
    bool v;       /* V flag left by the last flag-setting instruction */
} PaletteSlotResult;

typedef struct {
    s32  index;   /* matching slot, or the first free slot */
    bool found;
    s32  r6;      /* r6 left by the compare loop */
} PaletteScan;

/* Source palette for this object: ((obj+0x1C)->+4 + 4) + obj+0x18 + 32*(obj+4 + obj+5). */
static u32 object_palette_source(ObjectSprite *object) {
    u32 base = LD32((u32)(uintptr_t)object->AnimationSubFramePtr + 4) + 4;
    u32 row  = (object->PaletteIndex + object->PaletteRowIndex) * PALETTE_SLOT_BYTES;
    return base + (u32)(uintptr_t)object->AnimationResourcePtr + row;
}

/* Copies one palette, from word 7 down to word 0 as the original does. */
static void copy_palette_words(u32 dst, u32 src) {
    s32 off;
    for (off = PALETTE_LAST_WORD_OFF; off >= 0; off -= 4)
        ST32(dst + off, LD32(src + off));
}

/* Compares a saved palette with src, from word 7 down to word 0.
 * Returns the offset of the first differing word, or PALETTE_LOOP_EXIT if all match. */
static s32 palette_mismatch_offset(u32 slot, u32 src) {
    s32 off;
    for (off = PALETTE_LAST_WORD_OFF; off >= 0; off -= 4) {
        if (LD32(slot + off) != LD32(src + off))
            return off;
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
        call_palette_addOrSubtractColor_result shaded =
            call_palette_addOrSubtractColor(shader, (shader >> 15) << 2, 0x20,
                                            A_iPallete3001750);
        src = A_iPallete3001750;
        obj = G(ObjectSprite, shaded.r5);
        r3 = shaded.r3;
        r6 = shaded.r6;
    }

    if (count >= PALETTE_SLOT_MAX) {
        /* Table full: r3 and r6 keep the values from above. */
        slot = PALETTE_SLOT_FULL;
    } else {
        PaletteScan scan = scan_saved_palettes(src, count, r6);
        r6 = scan.r6;

        if (scan.found) {
            slot = scan.index;
            r3 = LD32(src);   /* the compare loop's last load: word 0 of the palette */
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
    u32 last_key;
    u32 not_found;
} TableLookup;

/* Search the sprite table by key. An empty table preserves the caller's last key. */
static TableLookup find_table_entry(u32 key, u32 last_key) {
    u32 remaining = dword_20093A8;
    Rec_dword_200A890 *entry = dword_200A890;

    while (remaining != 0) {
        last_key = entry->unk_00;
        if (key == last_key) {
            return (TableLookup){
                .value = entry->unk_04,
                .last_key = 0,
                .not_found = 0
            };
        }
        --remaining;
        ++entry;
    }

    return (TableLookup){
        .value = 1,
        .last_key = last_key,
        .not_found = 1
    };
}

Next sprite_findTableValueByKey_30061A8(void) {
    TableLookup result = find_table_entry(R7, R3);
    R0 = result.value;
    R3 = result.last_key;
    SET_FLAGS_NZ(result.not_found);
    RETURN_TO_CALLER();
}

/* ── sprite_pushGfxRequest ── */
/* Append one 8-byte GFX request to the sprite request queue.
 * The queue entry count lives at dword_20093A8 and the entries are the
 * dword_200A890 records, each two words. Returns the byte offset of the
 * new entry, which the original leaves in r3. */
static u32 push_gfx_request(u32 first_word, u32 second_word) {
    u32 entry_count = dword_20093A8 + 1;
    dword_20093A8 = entry_count;

    u32 entry_index = entry_count - 1;
    dword_200A890[entry_index].unk_00 = first_word;
    dword_200A890[entry_index].unk_04 = second_word;
    return entry_index << 3;      /* each record is 8 bytes */
}

/* sprite_pushGfxRequest(r6 = second word, r7 = first word) -> r3 = entry offset */
Next sprite_pushGfxRequest(void) {
    R3 = push_gfx_request(R7, R6);
    RETURN_TO_CALLER();
}

/* ── sprite_projectWorldToScreen_300631C ── */
/* Sprite-struct offsets written by sprite_projectWorldToScreen_300631C. */
#define SPRITE_FLAGS_OFFSET     3      /* byte: bit 2 selects the raw-Z path */
#define SPRITE_FLAG_RAW_Z       0x04
#define CAMERA_Z_BIAS           0x00800000   /* 0x80 << 16 */

typedef struct {
    u32 screen_x;   /* r1: stored as halfword at +0xC */
    u32 cam_z;      /* r2: camera Z, left behind by the original */
    u32 offset_a;   /* r6: stored as byte at +0xE */
    u32 offset_b;   /* r7: stored as byte at +0xF */
    u32 rel_x;      /* r8: object X minus camera X */
    u32 z_term;     /* r9: Z term used for offset_b */
} SpriteProjection;

/* Arithmetic (sign-preserving) right shift, as the original's asr. */
static u32 asr(u32 value, int shift) {
    return (s32)value >> shift;
}

/* Call checkZCoordModifiers through its Thumb address (no generated wrapper).
 * register form: the callee takes the object position in r0 and clobbers r0, r5
 * and lr. The original restores r0 and r5 with push/pop around the call, and
 * returns through the saved lr, so this helper restores all three. */
static u32 run_zcoord_modifier(u32 obj_pos) {
    u32 saved_r0 = R0;
    u32 saved_r5 = R5;
    u32 saved_lr = LR;
    R0 = obj_pos;
    GUEST_CALL_ADDR(A_checkZCoordModifiers_8031612 + 1);
    u32 result = R0;
    R0 = saved_r0;
    R5 = saved_r5;
    LR = saved_lr;
    return result;
}

/* Place a sprite on screen from an object's world position (obj_pos: X, Y, Z
 * words at +0, +4, +8) relative to the camera's next position. */
static SpriteProjection project_sprite_to_screen(Rec_project_sprite_to_screen_obj_pos *obj_pos, Rec_project_sprite_to_screen_sprite *sprite) {
    SpriteProjection out;
    u32 z_term;

    /* Flag bit 2 means use the stored Z directly; otherwise run the Z modifier. */
    if (sprite->unk_03 & SPRITE_FLAG_RAW_Z)
        z_term = obj_pos->unk_08;
    else
        z_term = run_zcoord_modifier((uintptr_t)obj_pos) << 16;

    Camera *cam = eToolkit.CameraPtr;
    u32 cam_x = cam->nextX_3c;
    u32 cam_y = cam->nextY_40;
    u32 cam_z = cam->nextZ_44;

    u32 rel_x = obj_pos->unk_00 - cam_x;
    u32 rel_y = obj_pos->unk_04 - cam_y;

    /* Screen X = (rel_x + rel_y) in whole pixels, centred at +0x78. */
    out.screen_x = asr(rel_x + rel_y, 16) + 0x78;
    sprite->unk_0C = out.screen_x;

    /* Half the difference of the relative Y and X terms. */
    u32 half_diff = asr(rel_y - rel_x, 1);

    /* Screen Y from camera Z (biased) plus the half difference. */
    sprite->unk_0A = asr(cam_z + CAMERA_Z_BIAS + half_diff, 16);

    /* Re-read Z here, after the sprite stores, as the original does. */
    u32 z_now = obj_pos->unk_08;
    out.offset_a = asr(half_diff - z_now + cam_z, 16) + 0x52;
    sprite->unk_0E = out.offset_a;

    out.offset_b = asr(half_diff - z_term + cam_z, 16) + 0x52;
    sprite->unk_0F = out.offset_b;

    out.cam_z = cam_z;
    out.rel_x = rel_x;
    out.z_term = z_term;
    return out;
}

/* sprite_projectWorldToScreen_300631C(r0 = object position ptr, r5 = sprite ptr) -> r1 r2 r6 r7 r8 r9 */
Next sprite_projectWorldToScreen_300631C(void) {
    SpriteProjection p = project_sprite_to_screen(G(Rec_project_sprite_to_screen_obj_pos, R0), G(Rec_project_sprite_to_screen_sprite, R5));
    R1 = p.screen_x;
    R2 = p.cam_z;
    R6 = p.offset_a;
    R7 = p.offset_b;
    R8 = p.rel_x;
    R9 = p.z_term;
    RETURN_TO_CALLER();
}

/* ── sprite_projectFromCamera ── */
/* Screen-space origin added to projected X and Y, and sprite flag bits used by the projection. */
#define SPRITE_SCREEN_X_ORIGIN 0x78
#define SPRITE_SCREEN_Y_ORIGIN 0x50
#define LEFTOVER_COUNT_VALUE 4
#define FACING_BITS_MASK 0x30u
#define FACING_MIRROR_FLIP 0x10u
#define FLAG16_KEEP_FACING_ON_MIRROR 0x2
#define FLAG3_FINAL_Y_FOR_BYTE_F 0x20
#define FLAG3_PROJECTED_Y_FROM_FINAL 0x4

/* Projects a sprite's world position into screen space using the camera.
 * Writes the screen X, Y, and depth-adjusted values into the sprite record.
 * Returns the values the original leaves behind. */
typedef struct {
    u32 x;               /* screen X, mirrored if requested, plus the screen X origin */
    u32 leftover_count;  /* always LEFTOVER_COUNT_VALUE, left behind by the original's last mov */
    u32 y;               /* final Y after subtracting depth */
    u32 projected_y;     /* screen Y, or final Y when the sprite's projection-from-final flag is set */
} ProjectedSprite;

static ProjectedSprite project_sprite_from_camera(Rec_project_sprite_from_camera_pos *pos, Rec_project_sprite_from_camera_sprite *sprite, bool mirrored) {
    Camera *cam = eToolkit.CameraPtr;

    /* Screen X: world X minus camera X (16.16 fixed point, shake included). */
    u32 scroll_x = (s32)(cam->nextX_3c + cam->MirrorShakeCorrectionX) >> 16;
    u32 x = pos->unk_02 - scroll_x;
    if (mirrored)
        x = 0 - x;

    /* Facing bits of sprite[+0x13] come from sprite[+0x16].
     * A mirrored sprite flips the mirror bit unless the keep-facing flag is set. */
    u32 flags16 = sprite->unk_16;
    u32 facing_bits;
    if (mirrored && (flags16 & FLAG16_KEEP_FACING_ON_MIRROR) == 0)
        facing_bits = (flags16 ^ FACING_MIRROR_FLIP) & FACING_BITS_MASK;
    else
        facing_bits = flags16 & FACING_BITS_MASK;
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
    if (flags3 & FLAG3_FINAL_Y_FOR_BYTE_F)
        sprite->unk_0F = final_y;

    /* sprite[+3] bit 2 selects final Y as the projected Y result. */
    u32 projected_y = screen_y;
    if (flags3 & FLAG3_PROJECTED_Y_FROM_FINAL)
        projected_y = final_y;

    return (ProjectedSprite){ .x = x, .leftover_count = LEFTOVER_COUNT_VALUE, .y = final_y, .projected_y = projected_y };
}

/* sprite_projectFromCamera: r0 = position record, r4 = mirror flag, r5 = sprite record
 * -> r1 = screen X, r2 = leftover count, r6 = final Y, r7 = projected Y */
Next sprite_projectFromCamera(void) {
    ProjectedSprite p = project_sprite_from_camera(G(Rec_project_sprite_from_camera_pos, R0), G(Rec_project_sprite_from_camera_sprite, R5), R4 != 0);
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
    u32 cmpLhs;   /* first operand of the CMP that sets C and V */
    u32 cmpRhs;   /* second operand of that CMP */
    u32 result;   /* 1 if index >= limit (signed), else 0 */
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
    SET_FLAGS_CMP(res.cmpLhs, res.cmpRhs);  /* C and V come from the CMP */
    SET_FLAGS_NZ(res.result);               /* the final MOV sets only N and Z */
    R3 = res.result;
    RETURN_TO_CALLER();
}

/* ── sprite_isAtOrAboveByte20098A8_3006428 ── */
/* Threshold for sprite_isAtOrAboveByte20098A8_3006428: the byte at 0x020098A8 and the result of comparing
 * a signed value against it. The adapter needs the threshold to set the flags. */

ThresholdCompare compare_with_threshold(s32 value) {
    ThresholdCompare result;
    result.threshold = byte_20098A8.unk_00;
    if (value >= (s32)result.threshold)
        result.at_or_above = 1;
    else
        result.at_or_above = 0;
    return result;
}

/* sprite_isAtOrAboveByte20098A8_3006428(r1 = value) -> r3 = 1 if value >= threshold, else 0; V flag from CMP r1, threshold */
Next sprite_isAtOrAboveByte20098A8_3006428(void) {
    ThresholdCompare cmp = compare_with_threshold((s32)R1);
    R3 = cmp.at_or_above;
    SET_FLAGS_CMP(R1, cmp.threshold);
    RETURN_TO_CALLER();
}

/* ── sprite_transformPieceOffsets ── */
/* sprite_transformPieceOffsets (bn6f): offsets of one sprite piece, optionally
 * transformed by the piece's rotation/scale entry.
 *
 * The byte tables are read through IWRAM_ROM() as the original's code path does.
 * The original's push/pop of its two result temporaries (scratch stack words
 * below SP, never read back by the caller) is not reproduced. */

#define TRANSFORM_FLIP_MASK  (3u << 8)      /* any of these bits: transformed path */
#define TRANSFORM_SIDE_BIT   (0x20u << 24)  /* added when the object is on side 1 */
#define PIECE_ENTRY_SIZE     12

/* Results: y goes in r0, x in r1; transform and side are r6 and r7 as the caller left them. */
typedef struct {
    s32 y;
    s32 x;
    u32 transform;
    u32 side;
} PieceOffsets;

static s32 wrap_mul(s32 a, s32 b) { return a * (u32)b; }
static s32 wrap_add(s32 a, s32 b) { return a + (u32)b; }

/* Signed byte from a 4-column table: row from piece byte 4 (low nibble, 4 bytes
 * per row), column from piece byte 3 (low nibble). */
static s32 piece_table_s8(s8 *table, Rec_piece_offsets_plain_piece *piece) {
    u32 row = (piece->unk_04 & 0xF) << 2;
    u32 column = piece->unk_03 & 0xF;
    return LDS8((u32)(uintptr_t)table + row + column);
}

/* Untransformed piece: raw offsets, with the object's 0x10 and 0x20 flags
 * each mirroring one axis and adding a per-piece correction. */
static PieceOffsets piece_offsets_plain(Rec_piece_offsets_plain_piece *piece, Rec_piece_offsets_plain_object *object, u32 transform, u32 side) {
    PieceOffsets out;
    u32 object_flags = object->unk_13;
    s32 x = piece->unk_01;
    s32 y = piece->unk_02;

    if (object_flags & 0x10)
        x = -x + piece_table_s8(G(s8, IWRAM_ROM(A_byte_300670C)), piece);
    if (object_flags & 0x20)
        y = -y + piece_table_s8(G(s8, IWRAM_ROM(A_byte_3006718)), piece);

    out.x = x;
    out.y = y;
    out.transform = transform;
    out.side = side;
    return out;
}

/* Transformed piece: rotate the piece's offset by the entry's angle and scale them. */
static PieceOffsets piece_offsets_transformed(Rec_piece_offsets_plain_piece *piece, Rec_piece_offsets_plain_object *object, u32 transform, u32 side) {
    PieceOffsets out;
    u32 entry_index = (object->unk_13 & 0x3E) >> 1;
    S200A6F0 *entry;
    u32 angle;
    s32 scale_x, scale_y, sin_v, cos_v;
    s32 dx, dy, sum_x, sum_y;

    if (side == 1) {
        transform = transform + TRANSFORM_SIDE_BIT;   /* original uses ADD, not OR */
        entry_index += 0x10;
    } else {
        transform &= ~TRANSFORM_SIDE_BIT;
    }

    entry = G(S200A6F0, A_word_200A6F0 + entry_index * PIECE_ENTRY_SIZE);
    angle = (((u32)entry->RotationAngle + 0x40) & 0xFF) << 1;   /* byte offset into 16-bit trig tables */
    scale_x = entry->ScreenScaleX;
    scale_y = entry->ScreenScaleY;
    sin_v = (s16)math_sinTable[angle / sizeof(*math_sinTable)];
    cos_v = math_cosTable[angle / sizeof(*math_cosTable)];

    dx = (u32)piece->unk_01 - piece_table_s8(G(s8, IWRAM_ROM(A_byte_30066F4)), piece);
    dy = (u32)piece->unk_02 - piece_table_s8(G(s8, IWRAM_ROM(A_byte_3006700)), piece);

    sum_x = wrap_add(wrap_mul(wrap_mul(dx, scale_x), sin_v),
                     wrap_mul(wrap_mul(dy, scale_y), cos_v));
    sum_y = wrap_add(wrap_mul(wrap_mul(dx, scale_x), -cos_v),
                     wrap_mul(wrap_mul(dy, scale_y), sin_v));

    out.x = (sum_x >> 12) + piece_table_s8(G(s8, IWRAM_ROM(A_byte_300670C)), piece);
    out.y = (sum_y >> 12) + piece_table_s8(G(s8, IWRAM_ROM(A_byte_3006718)), piece);
    out.transform = transform;
    out.side = side;
    return out;
}

static PieceOffsets transform_piece_offsets(Rec_piece_offsets_plain_piece *piece, Rec_piece_offsets_plain_object *object, u32 transform, u32 side) {
    if (transform & TRANSFORM_FLIP_MASK)
        return piece_offsets_transformed(piece, object, transform, side);
    return piece_offsets_plain(piece, object, transform, side);
}

Next sprite_transformPieceOffsets(void) {
    PieceOffsets out = transform_piece_offsets(G(Rec_piece_offsets_plain_piece, R2), G(Rec_piece_offsets_plain_object, R5), R6, R7);
    R0 = (u32)out.y;
    R1 = (u32)out.x;
    R6 = out.transform;
    R7 = out.side;
    RETURN_TO_CALLER();
}

/* ── _sprite_loadAnimationData ── */
/* Animation sub-frame data for one sprite, plus the values the adapter needs
 * to reproduce the original's final flags. The original's last flag-setting
 * instructions are: the shift that extracts the palette row (N, Z from the row;
 * C = bit 3 of the palette byte) and, before it, the palette table add
 * (V = signed overflow of table entry + table address).
 * flag_a/flag_b are operands for SET_FLAGS_ADD whose sum is the palette row and
 * whose carry and overflow match those values. */

enum {
    SPRITE_FLAGS2_ALTERNATE_LAYOUT = 0x80
};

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
        frame = (Rec_load_animation_frame_frame *)((u8 *)frame_table +
                                                   frame_table->Offset[sprite->AnimationIndex]);
        sprite->AnimFrameDataPtr = (u8 *)frame;
        sprite->AnimFrameTimer = frame->unk_01;
        sprite->FrameFlags = frame->unk_02;
    } else {
        /* Flagged sprites: the sub-frame is selected by the animation index,
         * and duration and attributes come from the sub-frame header. */
        subframe = (Rec_load_animation_frame_subframe *)((u8 *)resource +
                                                         resource->Offset[sprite->AnimationIndex]);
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

/* _sprite_loadAnimationData: r5 = sprite -> r0..r3, nz, c, v.
 * The final flags come from SET_FLAGS_ADD(flag_a, flag_b): N and Z from the
 * palette row, C from bit 3 of the palette byte, V from the palette table add. */
Next _sprite_loadAnimationData(void) {
    AnimLoadResult res = load_animation_frame(G(ObjectSprite, R5));
    R0 = res.palette_offset;
    R1 = res.palette_row;
    R2 = res.sum;
    R3 = res.subframe;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── _sprite_update ── */
#define SPRITE_FLAG2_SUB_FRAME 0x80  /* SpriteFlags2 bit 7: play the sub-frame list */
#define FRAME_FLAG_END         0x80  /* frame flag bit 7: end marker, do not advance */
#define FRAME_FLAG_RELOAD      0x40  /* frame flag bit 6: reload the animation data */

enum {
    FRAME_INDEX = 0,            /* AnimFrameDataPtr entry: frame record index */
    FRAME_DURATION = 1,         /* AnimFrameDataPtr entry: ticks to show it */
    FRAME_FLAGS = 2,            /* AnimFrameDataPtr entry: frame flags */
    FRAME_SIZE = 3,             /* bytes per AnimFrameDataPtr entry */
    RECORD_PALETTE_BYTE = 4     /* frame record: palette row in the high nibble */
};

/* AnimationSubFramePtr record, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 FrameListOffset;        /* 0x08: offset of the frame list table in the animation resource */
    u8 pad_0C[4];
    u8 Duration;                /* 0x10 */
    u8 pad_11[1];
    u8 Flags;                   /* 0x12 */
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
        if (time_left >= 0)
            break;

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
        if (frame_flags & FRAME_FLAG_RELOAD)
            last_sub_frame = load_animation_frame(sprite).subframe;
        else
            sprite->AnimFrameTimer = 1;
    }

    /* Look up the current frame's record and take its palette row (high nibble). */
    u32 index = sprite->AnimFrameDataPtr[FRAME_INDEX];
    u32 table_offset = sprite->AnimationSubFramePtr->unk_0C;
    u32 *table = (u32 *)resource_at(sprite->AnimationResourcePtr, table_offset);
    u8 *record = resource_at(table, table[index]);
    u32 palette_row = record[RECORD_PALETTE_BYTE] >> 4;
    sprite->PaletteRowIndex = palette_row;

    SpriteUpdateResult result = { table_offset, palette_row, (uintptr_t)record, last_sub_frame,
                                  sprite_update_carry_overflow(record, table) };
    return result;
}

/* _sprite_update(r5 = sprite) -> r0, r1, r2, r3, flags */
Next _sprite_update(void) {
    SpriteUpdateResult regs = update_sprite_animation(G(ObjectSprite, R5), R3);
    R0 = regs.r0;
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    SET_FLAGS_ADD(regs.carry_overflow, regs.carry_overflow);  /* C and V */
    SET_FLAGS_NZ(regs.r1);
    RETURN_TO_CALLER();
}

/* ── shellSortByKey ── */
#define ENTRY_BYTES   32u   /* one sortable entry is 8 words */
#define KEY_SLOT_OFS  0x20u /* spare word just past the scratch copy of an entry; holds the saved key */
#define SCRATCH_BELOW 72u   /* the original's frame: the scratch buffer is 72 bytes below the entry SP (see push_caller_registers) */

/* Copy one 32-byte entry in guest memory, word by word. */
static void copy_entry(u32 dst, u32 src) {
    for (u32 off = 0; off < ENTRY_BYTES; off += 4)
        ST32(dst + off, LD32(src + off));
}

/* Recreate the original's stack frame, so that a key word index >= 8 reads the same
 * guest bytes the original reads:
 *   sp-20: r4 r5 r6 r7 lr   (push {r4-r7,lr})
 *   sp-36: r8 r9 r10 r12    (push {r4-r7} after copying r8-r10, r12 into r4-r7)
 *   sp-72: 36-byte scratch buffer for the entry being inserted
 * Key word indices are not range-checked, so the scratch buffer lives on the guest stack. */
static void push_caller_registers(u32 entry_sp, u32 callerR4, u32 callerR5, u32 callerR6,
                                  u32 callerR7, u32 callerLR, u32 callerR8,
                                  u32 callerR9, u32 callerR10, u32 callerR12) {
    ST32(entry_sp - 20, callerR4);
    ST32(entry_sp - 16, callerR5);
    ST32(entry_sp - 12, callerR6);
    ST32(entry_sp - 8, callerR7);
    ST32(entry_sp - 4, callerLR);
    ST32(entry_sp - 36, callerR8);
    ST32(entry_sp - 32, callerR9);
    ST32(entry_sp - 28, callerR10);
    ST32(entry_sp - 24, callerR12);
}

/* Shell sort of `count` entries at `base`, ordered by the signed word at `keyWord`.
 * Gap sequence 3h+1 (1, 4, 13, ...), largest gap that fits in count first. */
static void shell_sort_by_key(u32 base, s32 count, u32 keyWord, u32 sp,
                              u32 callerR4, u32 callerR5, u32 callerR6, u32 callerR7,
                              u32 callerLR, u32 callerR8, u32 callerR9,
                              u32 callerR10, u32 callerR12) {
    push_caller_registers(sp + SCRATCH_BELOW, callerR4, callerR5, callerR6, callerR7, callerLR,
                          callerR8, callerR9, callerR10, callerR12);
    u32 scratch = sp;
    u32 keyOffset = keyWord << 2;   /* byte offset of the key word inside an entry */

    s32 gap = 1;
    while (gap <= count)
        gap = gap * 3u + 1u;
    gap /= 3;

    for (; gap > 0; gap /= 3) {
        for (s32 i = gap; i < count; i++) {
            /* Take entry i out, then shift larger earlier entries up by one gap. */
            copy_entry(scratch, base + i * ENTRY_BYTES);

            s32 j = i - gap;
            if (j >= 0) {
                ST32(scratch + KEY_SLOT_OFS, LD32(scratch + keyOffset));
                while (j >= 0 &&
                       (s32)LD32(base + j * ENTRY_BYTES + keyOffset) >
                           (s32)LD32(scratch + KEY_SLOT_OFS)) {
                    copy_entry(base + (j + gap) * ENTRY_BYTES,
                               base + j * ENTRY_BYTES);
                    j -= gap;
                }
            }

            /* Drop the saved entry into its slot. */
            copy_entry(base + (j + gap) * ENTRY_BYTES, scratch);
        }
    }
}

/* Entry: r0 = entry array base, r1 = entry count, r2 = key word index.
 * SP is lowered over the sort as in the original: the scratch entry is on the guest stack, and an interrupt handler
 * pushes below SP. */
Next shellSortByKey(void) {
    SP -= SCRATCH_BELOW;
    shell_sort_by_key(R0, (s32)R1, R2, SP, R4, R5, R6, R7, LR, R8, R9, R10, R12);
    SP += SCRATCH_BELOW;
    RETURN_TO_CALLER();
}

/* ── sprite_shellSortRecordsByField_3006A5E ── */
#define SORT_RECORD_WORDS 8
#define SORT_RECORD_SIZE  (SORT_RECORD_WORDS * 4)

/* Layout of the original's stack frame, measured from its stack pointer. */
#define SORT_FRAME_SIZE   0x48   /* from the frame base up to the caller's stack */
#define SORT_SAVED_OFFSET 0x24   /* first of the registers saved on entry */
#define SORT_SAVED_WORDS  9

/* The caller's registers, in the order they lie in the original's stack frame. */
typedef struct {
    u32 words[SORT_SAVED_WORDS];   /* r8, r9, r10, r12, r4, r5, r6, r7, lr */
} SortSavedRegs;

/* Copy one 32-byte record within guest memory. */
static void copy_record(u32 *dest, u32 *src) {
    for (u32 word = 0; word < SORT_RECORD_WORDS; word++)
        dest[word] = src[word];
}

/* The key of the record being inserted. A key index past the end of the record
 * reads whatever follows it in the original's stack frame, or the caller's stack. */
static s32 held_key(const u32 *held, u32 keyOffset, u32 frameBase, const SortSavedRegs *saved) {
    if (keyOffset < SORT_RECORD_SIZE)
        return held[keyOffset / 4];
    if (keyOffset >= SORT_SAVED_OFFSET && keyOffset < SORT_FRAME_SIZE)
        return saved->words[(keyOffset - SORT_SAVED_OFFSET) / 4];
    return LD32(frameBase + keyOffset);
}

/* Shell sort `count` 32-byte records at `records` into descending order of the signed
 * word at index `keyIndex`. Gaps follow 1, 4, 13, 40, ... */
static void shell_sort_records_by_field(u32 records, s32 count, u32 keyIndex,
                                        u32 stackTop, SortSavedRegs saved) {
    u32 keyOffset = keyIndex * 4;
    u32 frameBase = stackTop - SORT_FRAME_SIZE;

    s32 gap = 1;
    while (gap <= count)
        gap = gap * 3 + 1;

    for (gap /= 3; gap > 0; gap /= 3) {
        for (s32 i = gap; i < count; i++) {
            u32 held[SORT_RECORD_WORDS];   /* the record being inserted */
            for (u32 word = 0; word < SORT_RECORD_WORDS; word++)
                held[word] = LD32(records + i * SORT_RECORD_SIZE + word * 4);

            /* shift records with smaller keys up by one gap */
            s32 j = i - gap;
            if (j >= 0) {
                s32 key = held_key(held, keyOffset, frameBase, &saved);
                do {
                    u32 record = records + j * SORT_RECORD_SIZE;
                    if ((s32)LD32(record + keyOffset) >= key)
                        break;
                    copy_record(G(u32, records + (j + gap) * SORT_RECORD_SIZE), G(u32, record));
                    j -= gap;
                } while (j >= 0);
            }

            u32 *slot = G(u32, records + (j + gap) * SORT_RECORD_SIZE);
            for (u32 word = 0; word < SORT_RECORD_WORDS; word++)
                slot[word] = held[word];
        }
    }
}

/* sprite_shellSortRecordsByField_3006A5E(r0 = records, r1 = count, r2 = key word index) */
Next sprite_shellSortRecordsByField_3006A5E(void) {
    shell_sort_records_by_field(R0, (s32)R1, R2, SP,
                                (SortSavedRegs){{R8, R9, R10, R12, R4, R5, R6, R7, LR}});
    RETURN_TO_CALLER();
}

/* ── textGfx_renderScriptToBuffer_3006B94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6; } call_chatbox_addOffsetToRow_result_textGfx_renderScriptToBuffer_3006B94;
/* register form: generated wrapper: chatbox_addOffsetToRow has no typed C interface yet */
static inline call_chatbox_addOffsetToRow_result_textGfx_renderScriptToBuffer_3006B94 call_chatbox_addOffsetToRow_textGfx_renderScriptToBuffer_3006B94(u32 r1, u32 r2, u32 r4, u32 r5, u32 r6) {
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(chatbox_addOffsetToRow);
    return (call_chatbox_addOffsetToRow_result_textGfx_renderScriptToBuffer_3006B94){ R0, R2, R4, R5, R6 };
}

#define SCRIPT_CHAR_EXTENDED  0xE4  /* two-byte character: 0xE4, n -> glyph 0xE4 + n */
#define SCRIPT_FIRST_COMMAND  0xE5  /* bytes from here up are script commands */

#define TOOLKIT_TEXT_RENDER_PTR 0x38

/* fields of the text render work area */
#define TEXT_RENDER_WIDTH      0x00
#define TEXT_RENDER_AREA       0x01
#define TEXT_RENDER_UNK_30     0x30
#define TEXT_RENDER_UNK_34     0x34
#define TEXT_RENDER_FONT       0x38

/* Interpreter state shared with the script command handlers. */
typedef struct {
    u32 script;      /* r0: next script byte */
    u32 tiles;       /* r2: tile buffer write position */
    u32 running;     /* r3: a command clears this to end the script */
    u32 r4;          /* r4-r6: text position state, also used by chatbox_addOffsetToRow */
    u32 r5;
    u32 r6;
    u32 fontOffset;  /* r8 */
    u32 charCount;   /* r9 */
} ScriptRender;

/* register form: the command handlers take and update the interpreter state in registers.
 * They are entered with r7 = the command table (its ROM address), which stays in r7
 * unless the handler changes it. */
static void run_script_command(ScriptRender *state, u32 handler) {
    R0 = state->script;
    R1 = handler;
    R2 = state->tiles;
    R3 = state->running;
    R4 = state->r4;
    R5 = state->r5;
    R6 = state->r6;
    R7 = IWRAM_ROM(A_off_3006B18);
    R8 = state->fontOffset;
    R9 = state->charCount;
    GUEST_CALL_ADDR(handler);
    state->script = R0;
    state->tiles = R2;
    state->running = R3;
    state->r4 = R4;
    state->r5 = R5;
    state->r6 = R6;
    state->fontOffset = R8;
    state->charCount = R9;
}

/* register form: the exit flags and r1-r3 are the transfer routine's when it runs,
 * otherwise the flags are those of the destination test */
static void queue_rendered_tiles(u32 src, u32 dest, u32 end) {
    R1 = dest;
    SET_FLAGS_CMP(dest, 0);
    if (dest != 0) {
        R0 = src;
        R2 = end - src;
        R3 = A_QueueEightWordAlignedGFXTransfer + 1;
        GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    }
}

/* Draw one glyph and advance to the next tile position. */
static void draw_script_char(ScriptRender *state, u32 glyph) {
    call_chatbox_addOffsetToRow_result_textGfx_renderScriptToBuffer_3006B94 row =
        call_chatbox_addOffsetToRow_textGfx_renderScriptToBuffer_3006B94(glyph, state->tiles, state->r4, state->r5, state->r6);

    state->tiles = row.r2;
    state->r4 = row.r4;
    state->r5 = row.r5;
    state->r6 = row.r6;
    state->charCount++;
}

/* Render a text script into a tile buffer, then queue the tiles for transfer to vramDest
 * (if it is not 0). Returns the number of characters drawn. */
static u32 render_script_to_buffer(u8 *script, u32 buffer, u32 vramDest, u32 width,
                                   u32 height, u32 r6, u32 fontOffset) {
    S200A220 *render = eToolkit.Unk200a220_Ptr;
    ScriptRender state;

    render->Unk_00 = width;
    render->Unk_01 = width * height;
    render->PixelColorBase = LD32(IWRAM_ROM(A_dword_3006B84) + fontOffset);
    render->TextSlotIndex = 0;
    render->InsertDepth = 0;

    state.script = (uintptr_t)script;
    state.tiles = buffer;
    state.running = 1;
    state.r4 = 0;
    state.r5 = 0;
    state.r6 = r6;
    state.fontOffset = fontOffset;
    state.charCount = 0;

    while (state.running != 0) {
        u32 code = LD8(state.script);

        if (code >= SCRIPT_FIRST_COMMAND) {
            u32 handler = LD32(IWRAM_ROM(A_off_3006B18) + (code - SCRIPT_FIRST_COMMAND) * 4);
            run_script_command(&state, handler);
        } else if (code == SCRIPT_CHAR_EXTENDED) {
            draw_script_char(&state, LD8(state.script + 1) + SCRIPT_CHAR_EXTENDED);
            state.script += 2;
        } else {
            draw_script_char(&state, code);
            state.script += 1;
        }
    }

    /* The last step was a command, so r4-r9 are already as the original leaves them. */
    queue_rendered_tiles(buffer, vramDest, state.tiles);
    return state.charCount;
}

/* textGfx_renderScriptToBuffer(r0 = script, r2 = tile buffer, r3 = VRAM dest or 0,
 * r4 = width, r5 = height, r6, r7 = font table offset) -> r0 = characters drawn */
Next textGfx_renderScriptToBuffer_3006B94(void) {
    R0 = render_script_to_buffer(G(u8, R0), R2, R3, R4, R5, R6, R7);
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
static u32 increment_value(u32 value) {
    return value + 1;
}

/* sub_3006C38(r0 = value) -> r0 = value + 1 */
Next sub_3006C38(void) {
    R0 = increment_value(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_takePendingValueOrPadRows_3006C3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7; } call_chatbox_addOffsetToRow_result_sub_3006C3C;
/* register form: generated wrapper: chatbox_addOffsetToRow has no typed C interface yet */
static inline call_chatbox_addOffsetToRow_result_sub_3006C3C call_chatbox_addOffsetToRow_sub_3006C3C(u32 r1, u32 r2, u32 r4, u32 r5, u32 r6) {
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(chatbox_addOffsetToRow);
    return (call_chatbox_addOffsetToRow_result_sub_3006C3C){ R0, R2, R4, R5, R6, R7 };
}

/* Chatbox row skip (chatbox_takePendingValueOrPadRows_3006C3C). Reads the battle state the toolkit points to.
 * If the pending-skip counter (state+0x30) is set, consume one and return the saved
 * value at state+0x2C in r0. Otherwise advance rows with chatbox_addOffsetToRow until
 * the row counter r5 reaches the state's row count (state+1, signed compare).
 * The early-return path leaves r2/r3/r5/r6/r7/r8 unchanged. */
typedef struct {
    u32 r0, r2, r3, r4, r5, r6, r7, r8;
} SkipRowsResult;

static SkipRowsResult chatbox_skip_rows_sub_3006C3C(u32 r0, u32 r2, u32 r3, u32 r5,
                                        u32 r6, u32 r7, u32 r8) {
    /* The disassembly reads the battle state pointer at toolkit+0x38. */
    S200A220 *state = eToolkit.Unk200a220_Ptr;
    u32 pending_skips = state->InsertDepth;
    SkipRowsResult out;

    out.r2 = r2;
    out.r3 = r3;
    out.r4 = (uintptr_t)state;
    out.r5 = r5;
    out.r6 = r6;
    out.r7 = r7;
    out.r8 = r8;

    if (pending_skips != 0) {
        /* Consume one pending skip and report the saved value in r0. */
        state->InsertDepth = pending_skips - 1;
        state->TextSlotIndex = state->TextSlotIndex - 1;
        out.r0 = LD32((uintptr_t)state + 0x2C);
        return out;
    }

    /* Advance rows until the row counter reaches the row count (signed compare). */
    out.r0 = r0;
    out.r8 = state->Unk_01;
    while ((s32)out.r5 < (s32)out.r8) {
        call_chatbox_addOffsetToRow_result_sub_3006C3C step =
            call_chatbox_addOffsetToRow_sub_3006C3C(0, out.r2, out.r4, out.r5, out.r6);
        out.r0 = step.r0;
        out.r2 = step.r2;
        out.r4 = step.r4;
        out.r5 = step.r5;
        out.r6 = step.r6;
        out.r7 = step.r7;
    }
    out.r3 = 0;
    return out;
}

/* chatbox_takePendingValueOrPadRows_3006C3C(r0, r2, r5, r6, r10 = toolkit, lr) -> r0 r2 r3 r4 r5 r6 r7 r8 */
Next chatbox_takePendingValueOrPadRows_3006C3C(void) {
    SkipRowsResult res = chatbox_skip_rows_sub_3006C3C(R0, R2, R3, R5, R6, R7, R8);
    R0 = res.r0, R2 = res.r2, R3 = res.r3, R4 = res.r4,
    R5 = res.r5, R6 = res.r6, R7 = res.r7, R8 = res.r8;
    RETURN_TO_CALLER();
}

/* ── chatbox_skipRows ── */
u32 chatbox_add_offset_to_row(const u32 *srcRow, u32 *dstRow);

/* chatbox_skipRows (03006C72): advance past rows until the row index reaches the
 * chatbox's row count. Each skipped row goes through chatbox_add_offset_to_row,
 * using the first source row. The script cursor moves on by one and the row
 * index restarts at 0. */

enum {
    CHATBOX_ROW_WORDS_chatbox_skipRows = 16,
    CHATBOX_ROW_BYTES = 0x40
};

typedef struct {
    u32 scriptCursor;
    u32 dstAdvance;     /* bytes the output pointer moves forward */
    u32 rowIndex;
    u32 rowCounter;
    u32 lastRowValue;   /* result for the last skipped row */
    u32 rowCount;
} ChatboxSkipResult;

static ChatboxSkipResult chatbox_skip_rows(u32 scriptCursor, const u32 *srcRow, u32 *dstRow,
                                           s32 rowIndex, u32 rowCounter, u32 lastRowValue) {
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

    return (ChatboxSkipResult){ scriptCursor + 1, dstAdvance, 0, rowCounter, lastRowValue, rowCount };
}

/* chatbox_skipRows(r0, r2, r4, r5, r6, r7 unchanged on no-call path) -> r0 r2 r4 r5 r6 r7 r8 */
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

/* ── sub_3006CA8 ── */
/* A tile grid command entry is a 3-byte record; these index its bytes. */
enum {
    ENTRY_TYPE = 1,          /* 1 = the entry advances the counters */
    ENTRY_STEP_COUNT = 2,    /* how far the counters move */
    ENTRY_SIZE = 3
};

/* Result of consuming one command entry. */
typedef struct {
    const u8 *next_entry;    /* the entry after this one */
    u32 old_counter;         /* counter 1C before the update, else the incoming value */
} EntryAdvance;

/* Entries whose type byte is 1 add their step count to two counters in the
 * toolkit's 200A220 block: counter 3C gains the step count and counter 1C gains
 * four times the step count. The cursor moves past the entry either way. */
static EntryAdvance advance_entry(const u8 *entry, u32 old_counter) {
    EntryAdvance result;
    S200A220 *state;
    u32 steps;
    u32 counter_before;

    result.next_entry = &entry[ENTRY_SIZE];
    result.old_counter = old_counter;    /* passed through unless a counter is read */

    if (entry[ENTRY_TYPE] != 1)
        return result;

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
typedef struct { u32 r0, r2, r4, r5, r6, r7; } call_chatbox_addOffsetToRow_result;
/* register form: generated wrapper: chatbox_addOffsetToRow has no typed C interface yet */
static inline call_chatbox_addOffsetToRow_result call_chatbox_addOffsetToRow(u32 r1, u32 r2, u32 r4, u32 r5, u32 r6) {
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(chatbox_addOffsetToRow);
    return (call_chatbox_addOffsetToRow_result){ R0, R2, R4, R5, R6, R7 };
}

/* chatbox_printNumber: prints a BCD-converted number into the chat box, one
 * character per chatbox_addOffsetToRow call, with optional padding. */

/* Cursor state carried between chat-box calls. */
typedef struct {
    u32 r2, r4, r5;   /* chat-box cursor arguments; each call hands back new values */
    u32 r6;           /* constant across the calls */
    u32 r7;           /* r7 as the last trailing-pad call left it */
    u32 printed;      /* r9: characters printed so far */
} PrintState;

typedef struct {
    u32 r0, r2, r4, r5, r7, r8, r9;
} PrintNumberResult;

/* register form: calls a guest helper through its code address. The original
 * restores r3 and r6 from its stack afterwards, so the helper does the same. */
static u32 bcd_convert_guest(u32 value) {
    u32 saved_r3 = R3, saved_r6 = R6;
    R0 = value;
    GUEST_CALL_ADDR(A_memory_bcdConvert + 1);
    R3 = saved_r3;
    R6 = saved_r6;
    return R0;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits_guest(u32 bcd) {
    return count_hex_digits_countHexDigits_8000C5C(bcd);
}

/* ARM LSR by register: only the low byte of the amount counts; 32 or more gives 0. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= 32)
        return 0;
    return value >> amount;
}

/* Draws one character. Updates the cursor state the callee hands back and
 * returns the callee's r7. The callee's r0 is not used: the original does not
 * reload it, so the digit mask and pad character stay as they were. */
static u32 print_char(PrintState *st, u32 offset) {
    call_chatbox_addOffsetToRow_result res =
        call_chatbox_addOffsetToRow(offset, st->r2, st->r4, st->r5, st->r6);
    st->r2 = res.r2;
    st->r4 = res.r4;
    st->r5 = res.r5;
    return res.r7;
}

/* A digit or leading pad character: counted in r9, and r7 becomes the new count. */
static void print_counted_char(PrintState *st, u32 offset) {
    print_char(st, offset);
    st->printed += 1;
    st->r7 = st->printed;
}

static PrintNumberResult chatbox_print_number(Rec_chatbox_print_number_descriptor *descriptor, u32 r2, u32 r4,
                                              u32 r5, u32 r6, u32 r9) {
    PrintState st = { .r2 = r2, .r4 = r4, .r5 = r5, .r6 = r6,
                      .r7 = 0, .printed = r9 };

    /* Fetch the value. Flag bit 0x80 selects a 16-bit value through a table;
     * otherwise a 32-bit value comes from the toolkit's table at +0x38. */
    u32 flags = descriptor->unk_01;
    u32 value;
    if (flags & 0x80) {
        u16 *entry = off_8043C8C[(flags & 0x7F)];
        value = *entry;
    } else {
        S200A220 *battle_table = eToolkit.Unk200a220_Ptr;
        value = LD32((uintptr_t)battle_table + (flags << 2) + 8);
    }

    u32 bcd = bcd_convert_guest(value);
    s32 digit_count = call_count_hex_digits_guest(bcd);

    /* Padding: the descriptor's second byte is the field width. Its high bit
     * puts the padding before the digits; 0x40 on the remainder selects the
     * pad character 1 instead of 0. */
    u32 width_byte = descriptor->unk_02;
    bool pad_before = width_byte >= 0x80;
    s32 pad = (s32)width_byte - digit_count;
    if (pad_before)
        pad -= 0x80;
    u32 pad_char = 0;
    if (pad >= 0x40) {
        pad -= 0x40;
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
    s32 shift = 4 * (digit_count - 1);
    do {
        u32 nibble = lsr_by_reg(bcd, shift) & 0xF;
        print_counted_char(&st, nibble + 1);
        shift -= 4;
    } while (shift >= 0);

    /* Trailing padding (default variant). Not counted in r9. */
    if (!pad_before) {
        while (pad > 0) {
            pad -= 1;
            st.r7 = print_char(&st, pad_char);
        }
    }

    PrintNumberResult out = {
        .r0 = (u32)(uintptr_t)descriptor + 3,
        .r2 = st.r2,
        .r4 = st.r4,
        .r5 = st.r5,
        .r7 = st.r7,
        .r8 = bcd,
        .r9 = st.printed,
    };
    return out;
}

Next chatbox_printNumber(void) {
    PrintNumberResult out = chatbox_print_number(G(Rec_chatbox_print_number_descriptor, R0), R2, R4, R5, R6, R9);
    R0 = out.r0, R2 = out.r2, R4 = out.r4, R5 = out.r5, R7 = out.r7, R8 = out.r8, R9 = out.r9;
    RETURN_TO_CALLER();
}

/* ── copyTableBlockToNextSlot_3006DC8 ── */
/* CopyBytes is reached through a literal-pool pointer (mov lr, pc; bx r3), so no
 * generated wrapper covers it. Arguments: r0 = source, r1 = destination, r2 = byte count.
 * The original pushes r1-r7 on entry and pops them on return, so the helper saves
 * them before the call and writes them back afterwards. At this point they still
 * hold their entry values, because the typed code below never writes guest registers. */
/* register form: calls CopyBytes through its guest code address; no wrapper exists */
static void copy_bytes_at_address(u32 source, u32 destination, u32 length) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = source;
    R1 = destination;
    R2 = length;
    GUEST_CALL_ADDR(A_CopyBytes + 1);

    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Copies a table-selected source block into the next slot of byte_200DD20.
 * Bumps the call counter at block+0x30, looks up {source, length} in the table
 * at byte_8043B54 using the byte at request+2, copies into the slot chosen by
 * the counter at block+0x34, then advances that counter and records the slot
 * and request+3 in the block. Returns the slot address. */
static u32 copy_table_block(Rec_copy_table_block_request *request) {
    S200A220 *block = G(S200A220, A_byte_200A220);

    /* Bump the call counter (block+0x30 == dword_200A250). */
    dword_200A250 = dword_200A250 + 1;

    /* Table entry: 8 bytes per index, {source pointer, byte count}. */
    const Rec_byte_8043B54 *table_entry = &byte_8043B54[request->unk_02];
    u32 source = table_entry->unk_00;
    u32 length = table_entry->unk_04;

    /* Destination slot: 64-byte slots, selected by the counter at block+0x34. */
    u32 slot = A_byte_200DD20 + (block->TextSlotIndex << 6);

    copy_bytes_at_address(source, slot, length);

    /* Advance the slot counter and record the slot and the request position. */
    block->TextSlotIndex = block->TextSlotIndex + 1;
    ST32((uintptr_t)block + 0x28, slot);
    ST32((uintptr_t)block + 0x2C, (uintptr_t)request + 3);

    return slot;
}

/* copyTableBlockToNextSlot_3006DC8(r0 = request) -> r0 = copy slot address. Flags are clobbered; callers do not use them. */
Next copyTableBlockToNextSlot_3006DC8(void) {
    R0 = copy_table_block(G(Rec_copy_table_block_request, R0));
    RETURN_TO_CALLER();
}

/* ── chatbox_applyRowOffsets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6; } call_chatbox_addOffsetToRow_result_chatbox_applyRowOffsets;
/* register form: generated wrapper: chatbox_addOffsetToRow has no typed C interface yet */
static inline call_chatbox_addOffsetToRow_result_chatbox_applyRowOffsets call_chatbox_addOffsetToRow_chatbox_applyRowOffsets(u32 r1, u32 r2, u32 r4, u32 r5, u32 r6) {
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(chatbox_addOffsetToRow);
    return (call_chatbox_addOffsetToRow_result_chatbox_applyRowOffsets){ R2, R4, R5, R6 };
}

/* Toolkit field 0x38 points to a block whose table of per-line data pointers starts at +8. */
#define TOOLKIT_LINE_DATA_PTR 0x38
#define LINE_TABLE_OFFSET     8

/* Registers carried from one row to the next by chatbox_addOffsetToRow. */
typedef struct {
    u32 r2, r4, r5, r6;
} RowCursor;

typedef struct {
    u32 offset;     /* r0: offset for the current row */
    u32 next_data;  /* r1: line data past the value just read */
} RowOffset;

typedef struct {
    u32 data_end;   /* line data pointer after the last row */
    u32 row_number; /* r9, advanced once per row */
} RowOffsetsResult;

/* register form: calls chatbox_8040D5C through its address to decode the next row offset. */
static RowOffset read_row_offset(u32 rows_left, u32 data, u32 skip_zero_flag, u32 row_number,
                                 RowCursor *cursor) {
    u32 saved_r3 = R3;
    u32 saved_r7 = R7;
    RowOffset result;

    R0 = rows_left;
    R1 = data;
    R2 = cursor->r2;
    R3 = A_chatbox_8040D5C + 1;
    R4 = cursor->r4;
    R5 = cursor->r5;
    R6 = cursor->r6;
    R7 = skip_zero_flag;
    R9 = row_number;
    GUEST_CALL_ADDR(A_chatbox_8040D5C + 1);
    result.offset = R0;
    result.next_data = R1;
    cursor->r2 = R2;
    cursor->r4 = R4;
    cursor->r5 = R5;
    cursor->r6 = R6;
    R3 = saved_r3;
    R7 = saved_r7;
    return result;
}

/* Apply the encoded horizontal offset of each row of one chatbox line.
 * header[2] holds the row count in its low nibble, header[3] the 1-based line number. */
static RowOffsetsResult apply_row_offsets(Rec_apply_row_offsets_header *header, RowCursor cursor, u32 row_number) {
    u32 row_info = header->unk_02;
    u32 line = header->unk_03;
    S200A220 *line_data_block = eToolkit.Unk200a220_Ptr;
    u32 data = LD32((uintptr_t)line_data_block + LINE_TABLE_OFFSET + ((line - 1) << 2));
    u32 rows_left = row_info & 0xF;
    u32 skip_zero_flag = 0;
    RowOffsetsResult result;

    /* A row count of 0 means 8 rows, and rows with a zero offset are then left alone. */
    if (rows_left == 0) {
        rows_left = 8;
        skip_zero_flag = 0x10;
    }

    do {
        RowOffset row = read_row_offset(rows_left, data, skip_zero_flag, row_number, &cursor);
        data = row.next_data;

        if (!(skip_zero_flag & 0x10) || row.offset != 0) {
            call_chatbox_addOffsetToRow_result_chatbox_applyRowOffsets moved =
                call_chatbox_addOffsetToRow_chatbox_applyRowOffsets(row.offset, cursor.r2, cursor.r4, cursor.r5, cursor.r6);
            cursor.r2 = moved.r2;
            cursor.r4 = moved.r4;
            cursor.r5 = moved.r5;
            cursor.r6 = moved.r6;
        }

        row_number++;
        rows_left--;
    } while (rows_left != 0);

    result.data_end = data;
    result.row_number = row_number;
    return result;
}

/* chatbox_applyRowOffsets(r0 = header, r2/r4/r5/r6 = row cursor, r9 = row number)
 * -> r0 = header + 4, r1 = end of line data, r9 = row number, flags of header + 4
 * r7 is kept: the row calls may overwrite it, so it is restored here. */
Next chatbox_applyRowOffsets(void) {
    u32 header = R0, saved_r7 = R7;
    RowOffsetsResult result = apply_row_offsets(G(Rec_apply_row_offsets_header, header), (RowCursor){ R2, R4, R5, R6 }, R9);
    R0 = header + 4;
    R1 = result.data_end;
    R7 = saved_r7;
    R9 = result.row_number;
    SET_FLAGS_ADD(header, 4);
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchAnimHandler ── */
/* sprite_dispatchAnimHandler: 03006E7C-03006E98 THUMB, bn6f asm38.s:2898
 *
 * Reads the animation type byte at sprite+1 and calls that type's handler
 * through the table at A_off_3006E90 (one code address per type). The handler
 * gets r0 = sprite. The handler's results and flags are left in the registers
 * as the callee returns them, including r1, which still holds the handler's
 * code address unless the callee changes it. r3 and r7 are restored to their
 * entry values, as the original's pop does. */

#define SPRITE_ANIM_TYPE_OFFSET 1   /* byte at sprite+1 selects the handler */

/* Call a guest handler through its code address with r0 = sprite.
 * The original leaves the handler address in r1 for its bx, so r1 is set
 * the same way here and the callee's final r1 is what remains.
 * Returns r0 from the handler. */
/* register form: calls a code address (mov lr, pc; bx r1) and must leave r1 as the handler address and restore r3 and r7 afterwards */
static u32 call_anim_handler(u32 handler, u32 sprite) {
    u32 saved_r3 = R3;
    u32 saved_r7 = R7;
    R0 = sprite;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R3 = saved_r3;
    R7 = saved_r7;
    return R0;
}

/* Look up the handler for this sprite's animation type and run it. */
static u32 dispatch_sprite_anim(Rec_dispatch_sprite_anim_sprite *sprite) {
    u32 anim_type = sprite->unk_01;
    u32 handler = LD32(IWRAM_ROM(A_off_3006E90) + anim_type * 4);
    return call_anim_handler(handler, (u32)(uintptr_t)sprite);
}

/* sprite_dispatchAnimHandler(r0 = sprite) -> r0 (flags and other registers as the handler leaves them) */
Next sprite_dispatchAnimHandler(void) {
    R0 = dispatch_sprite_anim(G(Rec_dispatch_sprite_anim_sprite, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_queueAnimData ── */
/* Animation data record: byte 1 selects a second frame bank (+2), byte 2 is the frame index.
 * The 0x40-byte frame is copied into the chatbox slot named by the halfword at state+0x34,
 * then that slot index is advanced. Returns the destination slot address (the original's r6 after
 * the copy, which is the value it stores at +0x28 and returns in r0). */

/* CopyBytes(src, dst, count) through its code address; r0 = src, r1 = dst, r2 = count.
 * CopyBytes clobbers r1-r3, which the original preserves by push/pop, so restore them here. */
static void copy_bytes_helper(u32 src, u32 dst, u32 count) { /* register form: calls through a guest code address (noted by the tool) */
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    R0 = src;
    R1 = dst;
    R2 = count;
    GUEST_CALL_ADDR(A_CopyBytes + 1);
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
}

static u32 queue_anim_data(Rec_queue_anim_data_anim *anim) {
    S200A220 *state = G(S200A220, A_byte_200A220);

    /* Count one more queued animation. */
    state->InsertDepth = state->InsertDepth + 1;

    /* Pick the frame: byte 2 is the index, and byte 1 being nonzero selects the second bank. */
    u32 table_index = anim->unk_02;
    if (anim->unk_01 != 0)
        table_index += 2;
    u32 frame_src = LD32(IWRAM_ROM(A_off_3006EEC) + (table_index << 2));

    /* Copy the 64-byte frame into the chatbox slot at the current slot index. */
    u32 slot = LD16((u32)(uintptr_t)state + 0x34);
    u32 dst = A_chatboxTextSlots + (slot << 6);
    copy_bytes_helper(frame_src, dst, 0x40);

    /* Advance the slot index. Only the low byte is written back, as in the original. */
    ST8((u32)(uintptr_t)state + 0x34, (u8)(LD8((u32)(uintptr_t)state + 0x34) + 1));

    /* The original's pop {r0,r6} takes r6 from the saved r1, so the slot address is stored and returned. */
    ST32((u32)(uintptr_t)state + 0x28, dst);
    ST32((u32)(uintptr_t)state + 0x2C, (u32)(uintptr_t)anim + 3);
    return dst;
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
static u32 skip_descriptor_header(u32 descriptor) {
    return descriptor + DESCRIPTOR_HEADER_SIZE;
}

/* sprite_skipDescriptorHeader_3006F20(r0 = descriptor) -> r0 = descriptor + 4 */
Next sprite_skipDescriptorHeader_3006F20(void) {
    R0 = skip_descriptor_header(R0);
    RETURN_TO_CALLER();
}

/* ── getOffsetTableEntryOrInlinePtr_3006F24 ── */
/* Entry layout: byte +2 is an index into a table of 16-bit offsets, found at
 * BattleState+0x40 via the toolkit. Index 0xFF means "no table entry". */
#define TOOLKIT_BATTLE_STATE_PTR    0x38
#define BATTLE_STATE_OFFSET_TABLE   0x40
#define NO_TABLE_INDEX              0xFF

/* The sum the original computes with ADDS, plus its two operands so the
 * adapter can set N, Z, C and V from that same add. */
typedef struct {
    u32 address;
    u32 lhs;
    u32 rhs;
} EntryAddress;

/* Resolve a relative entry pointer to an absolute address. */
static EntryAddress resolve_entry_address(Rec_resolve_entry_address_entry *entry) {
    EntryAddress out;
    u32 index = entry->unk_02;

    if (index == NO_TABLE_INDEX) {
        /* No table entry: the result is the entry plus 3. */
        out.address = (u32)(uintptr_t)entry + 3;
        out.lhs = (u32)(uintptr_t)entry;
        out.rhs = 3;
        return out;
    }

    S200A220 *battle_state = eToolkit.Unk200a220_Ptr;
    Rec_resolve_entry_address_entry *table = G(Rec_resolve_entry_address_entry, battle_state->TextArchivePtr);
    u32 offset = LD16((u32)(uintptr_t)table + (index << 1));

    /* Result is the table base plus the 16-bit offset for this slot. */
    out.address = (u32)(uintptr_t)table + offset;
    out.lhs = (u32)(uintptr_t)table;
    out.rhs = offset;
    return out;
}

/* getOffsetTableEntryOrInlinePtr_3006F24(r0 = entry pointer, r10 = toolkit) -> r0 = resolved address.
 * Flags come from the final ADDS, as in the original. */
Next getOffsetTableEntryOrInlinePtr_3006F24(void) {
    EntryAddress resolved = resolve_entry_address(G(Rec_resolve_entry_address_entry, R0));
    R0 = resolved.address;
    SET_FLAGS_ADD(resolved.lhs, resolved.rhs);
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptor2_3006F42 ── */
/* Size of one 16-bit tile descriptor, in bytes. */
enum { TILE_DESCRIPTOR_BYTES = 2 };

/* sprite_skipTileDescriptor2_3006F42: step a tile-descriptor pointer past one
 * 16-bit descriptor (2 bytes) and return the advanced pointer. */
static u32 skip_tile_descriptor2(u32 descriptor) {
    return descriptor + TILE_DESCRIPTOR_BYTES;
}

Next sprite_skipTileDescriptor2_3006F42(void) {
    R0 = skip_tile_descriptor2(R0);
    RETURN_TO_CALLER();
}

/* ── get_variantOffsetPtr ── */
/* Bytes to skip past an entry's header, indexed by its variant number. */
#define VARIANT_OFFSET_TABLE IWRAM_ROM(A_byte_3006F58)

typedef struct {
    u32 data;    /* entry address advanced by the variant's offset */
    u32 variant; /* variant number read from the entry's second byte */
} VariantPtr;

/* Read the entry's variant number and step the pointer by that variant's offset. */
static VariantPtr variant_offset_ptr(Rec_variant_offset_ptr_entry *entry, const u8 *variant_offsets) {
    VariantPtr result;

    result.variant = entry->unk_01;
    result.data = (uintptr_t)entry + variant_offsets[result.variant];
    return result;
}

/* get_variantOffsetPtr(r0 = entry) -> r0 = offset pointer, r7 = variant */
Next get_variantOffsetPtr(void) {
    VariantPtr result = variant_offset_ptr(G(Rec_variant_offset_ptr_entry, R0), G(u8, VARIANT_OFFSET_TABLE));
    R0 = result.data;
    R7 = result.variant;
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptorByType_3006F5C ── */
/* Tile descriptors are 2 bytes at the start; byte 1 is a type index into a
 * 4-entry table of descriptor sizes. The table is read from the IWRAM copy
 * of the ROM data (IWRAM_ROM), exactly as the original literal pool points
 * to it. Returns the address just past this descriptor, the table entry used
 * for the advance, and the type index. The table is data, not something to write. */
typedef struct {
    u32 next_address;  /* r0: descriptor address advanced past this entry */
    u32 skip_size;     /* r1: table entry used for the advance */
    u32 type_index;    /* r7: descriptor type, byte 1 of the descriptor */
} TileDescriptorSkip;

static TileDescriptorSkip skip_tile_descriptor_by_type(Rec_skip_tile_descriptor_by_type_descriptor *descriptor) {
    u32 type_index = descriptor->unk_01;
    u8 *table = G(u8, IWRAM_ROM(A_byte_3006F6C));
    u32 skip_size = table[type_index];
    TileDescriptorSkip result;
    result.next_address = (u32)(uintptr_t)descriptor + skip_size;
    result.skip_size = skip_size;
    result.type_index = type_index;
    return result;
}

/* sprite_skipTileDescriptorByType_3006F5C(r0 = descriptor) -> r0, r1, r7. */
Next sprite_skipTileDescriptorByType_3006F5C(void) {
    u32 descriptor = R0;
    TileDescriptorSkip skip = skip_tile_descriptor_by_type(G(Rec_skip_tile_descriptor_by_type_descriptor, descriptor));
    R0 = skip.next_address;
    R1 = skip.skip_size;
    R7 = skip.type_index;
    RETURN_TO_CALLER();
}

/* ── sprite_skipTileDescriptor3_3006F70 ── */
enum {
    TILE_DESCRIPTOR_BYTES_sprite_skipTileDescriptor3_3006F70 = 3 /* size of the tile descriptor being skipped */
};

/* Skip one tile descriptor: returns the descriptor position advanced past it. */
static u32 skip_three_descriptors(u32 descriptor) {
    return descriptor + TILE_DESCRIPTOR_BYTES_sprite_skipTileDescriptor3_3006F70;
}

Next sprite_skipTileDescriptor3_3006F70(void) {
    u32 before = R0;
    R0 = skip_three_descriptors(before);
    RETURN_TO_CALLER();
}

/* ── sprite_lookupTileStepOffset_3006F74 ── */
typedef struct {
    u32 next;   /* address of the record advanced by the step for its kind */
    u32 kind;   /* byte 1 of the record; handed back to the caller */
} TileStep;

/* Step past a sprite record: the step size (2 or 4 for the known kinds) is
 * looked up in the step table using the record's second byte. */
static TileStep lookup_tile_step(Rec_lookup_tile_step_record *record, const u8 *step_sizes) {
    TileStep step;

    step.kind = record->unk_01;
    step.next = (uintptr_t)record + step_sizes[step.kind];
    return step;
}

/* sprite_lookupTileStepOffset_3006F74(r0 = record) -> r0 = next, r7 = kind */
Next sprite_lookupTileStepOffset_3006F74(void) {
    TileStep step = lookup_tile_step(G(Rec_lookup_tile_step_record, R0),
                                     G(u8, IWRAM_ROM(A_byte_3006F84)));
    R0 = step.next;
    R7 = step.kind;
    RETURN_TO_CALLER();
}

/* ── chatbox_blitGlyph ── */
enum {
    GLYPH_ROWS = 12,
    GLYPH_BYTES = 0x60,            /* 12 rows of two 4bpp words (16 pixels) */
    GLYPH_ROW_BYTES = 8,
    TEXT_ROW_STRIDE = 0x60,        /* bytes between pixel rows in the text buffer */
    CHATBOX_TEXT_COLOR = 0x1D0     /* u16 index into the colour offset table */
};

/* Register-specified LSL/LSR: only the low byte of the amount counts, and 32 or more gives 0. */
static u32 shift_left(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= 32)
        return 0;
    return value << amount;
}

static u32 shift_right(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= 32)
        return 0;
    return value >> amount;
}

/* Draw glyph `character` into the chatbox text buffer at pixel position `position`
 * (column within a 32-bit word in the low 5 bits), and advance the text cursor. */
static void blit_glyph(u32 character, Chatbox *chatbox, u32 position) {
    u32 *dest = &unk_200BEA0[(position >> 5)];
    u32 shift = position & 31;
    u32 glyph = A_chatboxFontGlyphTiles_86ACD60 + GLYPH_BYTES * character;
    u32 width = byte_8043CA4[character];
    u32 right_trim, color, row;

    chatbox->TileBufferOffset = chatbox->TileBufferOffset + width;
    chatbox->TextDrawBitPos = position + width * 4;

    /* bits of the second glyph word that lie beyond the glyph's width */
    right_trim = 0x40 - width * 4;
    color = LD32(IWRAM_ROM(A_dword_3006B84) + LD16((uintptr_t)chatbox + CHATBOX_TEXT_COLOR) * 4);

    for (row = 0; row < GLYPH_ROWS; row++) {
        u32 left = LD32(glyph) + color;
        u32 right = LD32(glyph + 4) + color;

        right = shift_right(shift_left(right, right_trim), right_trim);

        /* spread the shifted row over three words, merging with the previous glyph in the first */
        u32 first = shift_left(left, shift) | *dest;
        u32 second = shift_right(left, 32 - shift) | shift_left(right, shift);
        u32 third = shift_right(right, 32 - shift);

        *dest = first;
        dest[1] = second;
        dest[2] = third;

        glyph += GLYPH_ROW_BYTES;
        dest += 24;
    }
}

/* chatbox_blitGlyph(r1 = character, r5 = chatbox, r6 = pixel position) */
Next chatbox_blitGlyph(void) {
    blit_glyph(R1, G(Chatbox, R5), R6);
    R0 = TEXT_ROW_STRIDE;          /* left over from the last row advance */
    R2 = R9;                       /* the original leaves its saved copies of r9 and r10 here */
    R3 = A_eToolkit;
    SET_FLAGS_CMP(0, 1);           /* row counter running out: subs 0, #1 */
    RETURN_TO_CALLER();
}

/* ── chatbox_renderLineSubtitleGfx_03007038 ── */
/* Sizes of the subtitle blit. */
enum {
    WORD_BITS = 32,
    BITS_PER_PIXEL_SHIFT = 2,          /* 4 bits per pixel */
    GLYPH_ROW_BITS = 2 * WORD_BITS,    /* a source row is two words */
    SUBTITLE_ROWS = 12,                /* rows per line */
    SUBTITLE_SRC_ROW_WORDS = 2,        /* source words per row */
    SUBTITLE_SRC_LINE_WORDS = SUBTITLE_ROWS * SUBTITLE_SRC_ROW_WORDS,  /* source words per line index */
    SUBTITLE_DST_STRIDE = 0x60,        /* bytes per destination row */
    SUBTITLE_DST_STRIDE_WORDS = SUBTITLE_DST_STRIDE / sizeof(u32)
};

/* The destination words a shifted source row covers. */
enum {
    DST_FIRST_WORD = 0,
    DST_MIDDLE_WORD = 1,
    DST_LAST_WORD = 2
};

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
static void pack_subtitle_line(u32 line_index, u32 x_pixel) {
    u32 *dst = &unk_200BEA0[x_pixel >> 5];             /* word-aligned destination */
    u32 bit_offset = x_pixel & (WORD_BITS - 1);        /* bit position inside that word */
    u32 out_shift = WORD_BITS - bit_offset;            /* bits carried into the next word */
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

/* chatbox_renderLineSubtitleGfx_03007038 (0x03007038): r1 = line index, r6 = x pixel.
 * The loop's last instruction is "mov r0, #0x60", so r0 leaves as the destination stride.
 * The original restores the caller's r9 and r10 (the toolkit) into r2 and r3 on exit, and its
 * final SUBS of the loop counter (0 - 1) leaves N=1, Z=0, C=0, V=0. */
Next chatbox_renderLineSubtitleGfx_03007038(void) {
    pack_subtitle_line(R1, R6);
    R0 = SUBTITLE_DST_STRIDE;
    R2 = R9;
    R3 = A_eToolkit;
    SET_FLAGS_CMP(0, 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_drawCustomBoxTiles_30070B4 ── */
enum {
    BOX_TILE_COLUMNS = 4,
    BOX_TILE_ROWS = 8,
    BOX_TILE_ROW_STRIDE = 0x60,      /* source bytes between two rows of a column */
    BOX_LAYOUT_ENTRY_SIZE = 8,       /* u32 source pointer, then u8 step[4] */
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
    u32 flagsValue;                  /* value the final N/Z flags reflect */
} DrawBoxResult;

/* QueueEightWordAlignedGFXTransfer(source, destination, size), called through r3. */
static void queue_box_tiles_transfer(u32 source, u32 dest, u32 size, u32 target) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = source;
    R1 = dest;
    R2 = size;
    R3 = target;
    GUEST_CALL_ADDR(target);
}

/* chatbox_maskFlags_3e(mask) with the chatbox in r5, called through r3. */
static MaskFlagsRegs mask_chatbox_flags(u32 mask, u32 chatbox, u32 target) { /* register form: calls through a guest code address (noted by the tool) */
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

    if (boxType == 1)
        dest += 0x80;
    else if (boxType != 0)
        dest += 0x680;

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

    queue_box_tiles_transfer(A_dword_200CDA0, BOX_TILES_VRAM, BOX_TILES_SIZE,
                             A_QueueEightWordAlignedGFXTransfer + 1);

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
    TYPE_HITS_EVADE_C = 0xC003000,        /* accepted when the target is evading */
    TYPE_HITS_OWN_EVADE_C = 0x3000,       /* accepted when the hit object is evading */
    TYPE_HITS_EVADE_D = 0x80,

    /* Guard breaking */
    TYPE_STRONG_ATTACK = 0x4000,
    TYPE_BREAKS_GUARD = 0x2,
    TYPE_STRONG_BREAKS_GUARD = 0x1002,

    /* Recording a guarded hit */
    TYPE_NOT_KEPT_ON_GUARD = 0x10,
    TYPES_WITHOUT_FLIP_MARK = 0xC005000,
    COLLISION_FLIP_MARKED = 0x20000,
    SHIFT_LIMIT = 32,                     /* a shift this large leaves no bit */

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
        !(other->SelfCollisionTypeFlags & TYPE_HITS_IN_TIME_STOP))
        return self_type;

    /* Filters on the other object's state flags, checked against our type flags */
    other_state = other->ObjectFlags1;
    if ((other_state & STATE_EVADE_A) && !(self_type & TYPE_HITS_EVADE_A)) return self_type;
    if ((other_state & STATE_EVADE_B) && !(self_type & TYPE_HITS_EVADE_B)) return self_type;
    if ((other_state & STATE_EVADE_C) && !(self_type & TYPE_HITS_EVADE_C)) return self_type;
    if (other_state & STATE_UNHITTABLE) return self_type;
    if ((other_state & STATE_EVADE_D) && !(self_type & TYPE_HITS_EVADE_D)) return self_type;

    /* Filters on our state flags, checked against the other object's type flags.
     * A failed check returns the other's type flags; passing checks keep exit_flags. */
    other_type = other->SelfCollisionTypeFlags;
    exit_flags = self_type;

    if (self_state & STATE_EVADE_A) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_A)) return exit_flags;
    }
    if (self_state & STATE_EVADE_B) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_B)) return exit_flags;
    }
    if (self_state & STATE_EVADE_C) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_OWN_EVADE_C)) return exit_flags;
    }
    if (self_state & STATE_UNHITTABLE) return exit_flags;
    if (self_state & STATE_EVADE_D) {
        exit_flags = other_type;
        if (!(other_type & TYPE_HITS_EVADE_D)) return exit_flags;
    }

    /* Guarding: record the guarded hit unless the attack breaks the guard */
    if (self_state & STATE_GUARDING) {
        u32 breaking_types = (other_type & TYPE_STRONG_ATTACK) ? TYPE_STRONG_BREAKS_GUARD
                                                              : TYPE_BREAKS_GUARD;
        if (!(other_type & breaking_types))
            return mark_hit_result(self, other, other_type);
    }

    /* Type pairs that never hit each other */
    if (self_type & TYPE_EXCLUSIVE_FIRST) {
        exit_flags = other_type;
        if (other_type & TYPE_EXCLUSIVE_SECOND) return exit_flags;
    }
    exit_flags = self_type;
    if (self_type & TYPE_EXCLUSIVE_SECOND) {
        exit_flags = other_type;
        if (other_type & TYPE_EXCLUSIVE_FIRST) return exit_flags;
    }

    /* Already flagged as hit: nothing more to do */
    if (self_state & STATE_ALREADY_HIT) return exit_flags;

    /* Accumulate the other's flags into ours */
    self->HitByMask |= other->CollisionIndexBit;
    self->FlagsFromCollision |= other_type;
    self->HitSecondaryElements |= other->SecondaryElement;

    if (other->StatusEffectBase != 0)
        self->StatusEffectFinal = other->StatusEffectBase;

    convert_panel_on_collision(self, other);

    /* Counter-timer and mood bookkeeping */
    {
        u32 stamina = other->StaminaDamageCounterDisabler;
        u32 stamina_damage = stamina & STAMINA_DAMAGE_MASK;
        u32 mood_damage = stamina_damage;

        if (self->CounterTimer != 0 && stamina_damage != 0 && !(stamina & STAMINA_COUNTER_DISABLED))
            self->FlagsFromCollision |= COLLISION_COUNTER_HIT;

        if (!(stamina & STAMINA_COUNTER_DISABLED) && stamina_damage != 0) {
            if (self->CounterTimer != 0) {
                self->MoodHitAccumulator = MOOD_COUNTER_HIT;
                mood_damage = 0;   /* a counter hit adds no ordinary mood damage */
            } else {
                self->MoodHitAccumulator += stamina_damage;
            }
        }

        self->MoodDamage += mood_damage;
    }

    if (other_type & TYPE_COUNTS_HEAL_HIT)
        self->CounterHealHits++;

    self->HitModifierFinal |= other->HitModifierBase;

    {
        u32 bug = other->BugToInflict;
        if (bug & 0xFF)
            ((CollisionBugRecord *)self)->InflictedBug = bug;
    }

    /* Damage multiplier from element weaknesses, the bubble and the hit-state reset */
    mult = 1;
    mult += primary_element_weakness(self->PrimaryElement, other->PrimaryElement);
    mult += secondary_element_weakness_multiplier(self->SecondaryElementWeakness,
                                                  other->SecondaryElement, other);
    self->WeaknessBonus = mult - 1;

    mult += end_hit_state_and_clear_parent(self, other);
    mult += elecOnBubbleMultiplier(self, other);
    self->ExclamationIndicator = mult - 1;

    /* Panel damage: self damage times the multiplier, indexed by element */
    {
        u32 self_damage = other->SelfDamage;
        u32 element = other->PrimaryElement;

        /* only the low halfword of the electric accumulator is updated */
        if (element == ELEM_ELEC)
            *(u16 *)&self->ElecElementDamageAccumulator += self_damage;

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
 * original's literal pool holds. */
u32 primary_element_weakness(u32 row_element, u32 column_element) {
    u8 *table = G(u8, IWRAM_ROM(A_byte_3007444));
    u32 index = row_element * ELEMENT_COUNT + column_element;
    return table[index];
}

/* getPrimaryElementWeaknessMultipler_3007432(r0 = row element, r1 = column element) -> r0 */
Next getPrimaryElementWeaknessMultipler_3007432(void) {
    R0 = primary_element_weakness(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_collisionElement2ConvertType7Panel_3007460 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; } call__object_getPanelDataOffset_result_sub_3007460;
/* register form: generated wrapper: _object_getPanelDataOffset has no typed C interface yet */
static inline call__object_getPanelDataOffset_result_sub_3007460 call__object_getPanelDataOffset_sub_3007460(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(_object_getPanelDataOffset);
    return (call__object_getPanelDataOffset_result_sub_3007460){ G(PanelData, R0) };
}

typedef struct { u32 r4, r5, r6; Rec__object_setPanelType_result_sub_3007460_r7 *r7; } call__object_setPanelType_result_sub_3007460;
/* register form: generated wrapper: _object_setPanelType has no typed C interface yet */
static inline call__object_setPanelType_result_sub_3007460 call__object_setPanelType_sub_3007460(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(_object_setPanelType);
    return (call__object_setPanelType_result_sub_3007460){ R4, R5, R6, G(Rec__object_setPanelType_result_sub_3007460_r7, R7) };
}

/* Turns a panel into type 2 when a primary-element-2 collision hits an object
 * standing on a type-7 panel, provided no blocking flags are set. On success,
 * writes 0x50 to the object's +0x11 field. */
void convert_panel_on_collision(CollisionData *collision, CollisionData *object) {
    if (collision->PrimaryElement != 2)
        return;
    if ((object->SelfCollisionTypeFlags & 0xC000000) == 0)
        return;
    if ((collision->SelfCollisionTypeFlags & 0xC000000) != 0)
        return;
    if (object->InvulnerabilityTimer != 0)
        return;
    if (collision->FlagsFromCollision & 1)
        return;

    /* Look up the panel under the object (panel column at +0xA, row at +0xB). */
    PanelData *panel = call__object_getPanelDataOffset_sub_3007460(object->PanelX, object->PanelY).r0;
    if (panel->Type != 7)
        return;

    /* Change the panel to type 2, then mark the object. */
    call__object_setPanelType_result_sub_3007460 set =
        call__object_setPanelType_sub_3007460(object->PanelX, object->PanelY, 2, (uintptr_t)object);
    set.r7->unk_11 = 0x50;
}

/* battle_collisionElement2ConvertType7Panel_3007460(r6 = collision, r7 = object) */
Next battle_collisionElement2ConvertType7Panel_3007460(void) {
    convert_panel_on_collision(G(CollisionData, R6), G(CollisionData, R7));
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
    if ((objData->ObjectFlags1 & ELEC_MULTIPLIER_TARGET_FLAG) == 0)
        return 0;
    if (attackData->PrimaryElement != ELEM_ELEC)
        return 0;
    return 1;
}

/* applyElecOnBubbleMultipler_30074a2(r6 = object data, r7 = attack data) -> r0 */
Next applyElecOnBubbleMultipler_30074a2(void) {
    R0 = elecOnBubbleMultiplier(G(CollisionData, R6), G(CollisionData, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_endHitStateAndClearParent ── */
/* Hit-state flag bits (values from the literal pool and tst masks). */
#define COLLISION_FLAG_HIT_STATE     0x10000u  /* ObjectFlags1: hit state is active */
#define COLLISION_FLAG_COLLIDED      0x2u      /* FlagsFromCollision: collision landed this frame */
#define OTHER_OBJECT_STATE_OFFSET    0x19u     /* byte in the other object; 0x10 means "in hit state" */
#define OTHER_OBJECT_STATE_HIT       0x10u

u32 clear_hit_flags(BattleObject *object);
/* generated wrapper: battleObject_clearHitFlags_801A29A calls its typed function clear_hit_flags directly (C values, no guest registers) */
static inline void call_clearHitFlags_801A29A(u32 parent) {
    clear_hit_flags(G(BattleObject, parent));
}

/* End the hit state of collision object `obj` against `other`. If the hit state is active
 * and either the collision registered a hit or the other object is in its hit state,
 * clear the hit flags on the parent object. Returns 1 if the hit state was ended, else 0. */
u32 end_hit_state_and_clear_parent(CollisionData *obj, CollisionData *other) {
    if ((obj->ObjectFlags1 & COLLISION_FLAG_HIT_STATE) == 0)
        return 0;

    bool collided = (obj->FlagsFromCollision & COLLISION_FLAG_COLLIDED) != 0;
    /* Only look at the other object when the collision did not register a hit, as the original does. */
    if (!collided && other->SecondaryElement != OTHER_OBJECT_STATE_HIT)
        return 0;

    BattleObject *parent = obj->ParentObjectPtr;
    call_clearHitFlags_801A29A((uintptr_t)parent);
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
    if ((element & mask) != 0)
        return 1;

    if (element != SECONDARY_WEAKNESS_ELEMENT)
        return 0;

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
typedef struct { u32 r0, r1, r2, r3; bool z, n; } call_object_testAndClearCollisionIndexBit_result;
/* register form: generated wrapper: object_testAndClearCollisionIndexBit has no typed C interface yet */
static inline call_object_testAndClearCollisionIndexBit_result call_object_testAndClearCollisionIndexBit(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_testAndClearCollisionIndexBit);
    return (call_object_testAndClearCollisionIndexBit_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call__object_updatePanelParameters_result;
/* register form: generated wrapper: _object_updatePanelParameters has no typed C interface yet */
static inline call__object_updatePanelParameters_result call__object_updatePanelParameters(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(_object_updatePanelParameters);
    return (call__object_updatePanelParameters_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_object_linkCollisionData_result;
/* register form: generated wrapper: object_linkCollisionData has no typed C interface yet */
static inline call_object_linkCollisionData_result call_object_linkCollisionData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_linkCollisionData);
    return (call_object_linkCollisionData_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_object_applyElementPanelRules_3007708_result;
/* register form: generated wrapper: object_applyElementPanelRules_3007708 has no typed C interface yet */
static inline call_object_applyElementPanelRules_3007708_result call_object_applyElementPanelRules_3007708(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_applyElementPanelRules_3007708);
    return (call_object_applyElementPanelRules_3007708_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* Panel offset lists end with the signed byte 0x7F. */
#define PANEL_LIST_END 0x7F

/* What the function leaves behind: the final r0, the registers the original's
 * push/pop restores (r4-r7), and the flags of the original's last CMP. */
typedef struct {
    u32 r0;
    u32 r4, r5, r6, r7;
    u32 flagLhs;   /* final flags are those of CMP flagLhs, flagRhs */
    u32 flagRhs;
} RemoveCollisionExit;

/* object_getFlipDirection(r0 = alliance, r1 = flip) -> r0, called through a code pointer.
 * The pointer is loaded into r2, where the original leaves it. */
static u32 object_getFlipDirection_call(u32 alliance, u32 flip) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = alliance;
    R1 = flip;
    R2 = A_object_getFlipDirection + 1;
    GUEST_CALL_ADDR(A_object_getFlipDirection + 1);
    return R0;
}

/* object_isValidPanel(r0 = panel X, r1 = panel Y, r2 = collision data), called through a
 * code pointer that is loaded into r3, where the original leaves it.
 * Returns the Z flag, which is set when the panel is NOT valid. */
static bool object_isValidPanel_zero(u32 panelX, u32 panelY, u32 collision) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = panelX;
    R1 = panelY;
    R2 = collision;
    R3 = A_object_isValidPanel + 1;
    GUEST_CALL_ADDR(A_object_isValidPanel + 1);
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
    return (RemoveCollisionExit){ .r0 = lastR0, .flagLhs = 4, .flagRhs = 3 };
}

/* Region bit 0x80 clear: walk the (dx, dy) offset list for this region, relative to the
 * panel that the object occupies, flipped by its facing direction. entryR7 is passed on
 * to _object_updatePanelParameters unchanged. */
static RemoveCollisionExit clear_shape_panels(u32 region, CollisionData *collision_addr, u32 entryR7) {
    CollisionData *collision = collision_addr;
    u32 listPtr = (u32)(uintptr_t)PanelOffsetListsPointerTable[region];
    u32 flip = object_getFlipDirection_call(collision->Alliance,
                                            collision->Flip);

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
    return (RemoveCollisionExit){ .r0 = PANEL_LIST_END,
                                  .flagLhs = PANEL_LIST_END,
                                  .flagRhs = PANEL_LIST_END };
}

/* Remove the battle object's collision data from every panel it touches. */
static RemoveCollisionExit remove_collision_data(BattleObject *battleObject, u32 entryR4,
                                                 u32 entryR6, u32 entryR7) {
    CollisionData *collision = battleObject->CollisionDataPtr;
    u32 region = collision->Region;
    RemoveCollisionExit exit;

    if (region & 0x80)
        exit = clear_grid_panels(entryR4, (uintptr_t)collision);
    else
        exit = clear_shape_panels(region, collision, entryR7);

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5, r6, r7; } call_object_checkCollisionFlagsAndLinkPair_result;
/* register form: generated wrapper: object_checkCollisionFlagsAndLinkPair has no typed C interface yet */
static inline call_object_checkCollisionFlagsAndLinkPair_result call_object_checkCollisionFlagsAndLinkPair(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_checkCollisionFlagsAndLinkPair);
    return (call_object_checkCollisionFlagsAndLinkPair_result){ R3, R5, R6, R7 };
}

#define PANEL_ROW_SHIFT          3     /* the panel mask table has 8 words per row */
#define TOOLKIT_COLLISION_ARRAY  0x30  /* toolkit field: start of the collision data array */
#define COLLISION_INDEX_BIT      0x44  /* this object's own bit in a linked-objects mask */
#define COLLISION_LINKED_FROM    0x68  /* mask of objects that have linked to this one */
#define COLLISION_DATA_SIZE      0xA8

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_is_running(void) {
    BattlePauseQuery result = query_battle_paused();
    return (result.paused == 0);
}

/* Link a collision object with every object on panel (panel_x, panel_y) that it has not
 * been linked with yet. Returns the value the original leaves in r3: the last pair check's
 * r3, the panel table address if no pair was checked, or the incoming r3 while paused. */
static u32 link_panel_collisions(u32 panel_x, u32 panel_y, CollisionData *collision, u32 r3) {
    if (!call_battle_is_running())
        return r3;

    r3 = A_unk_2034F60;

    /* One bit per collision object on this panel; bit 31 is the first array entry. */
    u32 panel_mask = unk_2034F60[(panel_x + (panel_y << PANEL_ROW_SHIFT))];
    u32 other = (uintptr_t)eToolkit.CollisionDataPtr;

    while (panel_mask != 0) {
        if (panel_mask & 0x80000000u) {
            u32 linked = collision->LinkedCollisionIndices;
            u32 other_bit = LD32(other + COLLISION_INDEX_BIT);

            if (!(linked & other_bit)) {
                /* Record the link on both objects. */
                collision->LinkedCollisionIndices = linked | other_bit;
                u32 linked_from = LD32(other + COLLISION_LINKED_FROM);
                u32 own_bit = collision->CollisionIndexBit;
                ST32(other + COLLISION_LINKED_FROM, linked_from | own_bit);

                /* Check the pair from each side. */
                call_object_checkCollisionFlagsAndLinkPair((uintptr_t)collision, other);
                r3 = call_object_checkCollisionFlagsAndLinkPair(other, (uintptr_t)collision).r3;
            }
        }
        panel_mask <<= 1;
        other += COLLISION_DATA_SIZE;
    }
    return r3;
}

/* object_linkCollisionData(r0 = panel x, r1 = panel y, r2 = collision data) -> r3 */
Next object_linkCollisionData(void) {
    R3 = link_panel_collisions(R0, R1, G(CollisionData, R2), R3);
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

    if ((targetFlags & otherSelfFlags) == 0)
        return otherSelfFlags;

    process_collision_hit_battle_processCollisionHit(collision, otherCollision);
    return collide_heat_on_grass(collision, otherCollision);
}

/* object_checkCollisionFlagsAndLinkPair(r0 = collision data, r1 = other collision data) -> r3 */
Next object_checkCollisionFlagsAndLinkPair(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    R3 = check_collision_and_link_pair(G(CollisionData, R0), G(CollisionData, R1));
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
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

    HeatOnGrassDamage result = { 0, lookup.checkedIndex };
    if (element == ELEM_HEAT && panel_type == SELF_DAMAGE_PANEL_GRASS)
        result.damage = attack->SelfDamage;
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
typedef struct { u32 damage; u32 checkedIndex; } call_applyHeatOnGrassDamage_300766c_result;
/* generated wrapper: applyHeatOnGrassDamage_300766c calls its typed function heat_on_grass_self_damage directly (C values, no guest registers) */
static inline call_applyHeatOnGrassDamage_300766c_result call_applyHeatOnGrassDamage_300766c(u32 collision, u32 attack) {
    HeatOnGrassDamage result = heat_on_grass_self_damage(G(CollisionData, collision), G(CollisionData, attack));
    return (call_applyHeatOnGrassDamage_300766c_result){ result.damage, result.checkedIndex };
}

/* Probe the time-stop check. The caller branches on the Z flag the callee leaves behind
 * and, on one early-exit path, returns the r3 value the callee leaves behind.
 * register form: both the flag and the leftover r3 come from the callee, not from a wrapper. */
typedef struct { u32 r3; bool z; } TimeStopProbe;

static TimeStopProbe call_battle_isTimeStop_probe(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(A_battle_isTimeStop + 1);
    TimeStopProbe probe;
    probe.r3 = R3;
    probe.z = ZERO_FLAG();
    return probe;
}

/* Heat-on-grass collision between two collision records (self = r0, other = r1).
 * Collisions are skipped while time is stopped unless the bit masks below allow them.
 * Returns r3 as the original leaves it. */
u32 collide_heat_on_grass(CollisionData *self, CollisionData *other) {
    TimeStopProbe timeStop = call_battle_isTimeStop_probe();
    u32 selfObjectFlags = self->ObjectFlags1;

    /* Early out: no collision when time is running, neither side has the
     * blocking bits, and the other side's type flags are clear. */
    if (!timeStop.z
        && (selfObjectFlags & 0x1000000) == 0
        && (other->SelfCollisionTypeFlags & 0x10000) == 0)
        return timeStop.r3;

    u32 selfTypeFlags = self->SelfCollisionTypeFlags;

    /* Other's 0x3C flag 0x20 blocks unless self carries 0x80. */
    if ((other->ObjectFlags1 & 0x20) != 0 && (selfTypeFlags & 0x80) == 0)
        return selfTypeFlags;

    /* Self's object flag 0x20 blocks unless other's 0x30 field carries 0x80. */
    if ((selfObjectFlags & 0x20) != 0 && (other->SelfCollisionTypeFlags & 0x80) == 0)
        return selfTypeFlags;

    /* Merge the collision type flags and the secondary element into self. */
    u32 collisionFlags = self->HitByTypeFlags
                       | other->SelfCollisionTypeFlags;
    self->HitByTypeFlags = collisionFlags;

    u8 secondaryElement = other->SecondaryElement;
    self->CollisionSecondaryElements = self->CollisionSecondaryElements | secondaryElement;

    /* Add the self-damage into the slot picked by other's primary element (2 bytes per entry). */
    u32 elementSlot = (u32)other->PrimaryElement * 2
                    + oCollisionData_PrimaryElementDamages;
    ST16((uintptr_t)self + elementSlot,
         LD16((uintptr_t)self + elementSlot) + other->SelfDamage);

    /* Apply the grass heat damage and add it to the primary-element damage slot. */
    call_applyHeatOnGrassDamage_300766c_result heat =
        call_applyHeatOnGrassDamage_300766c((uintptr_t)self, (uintptr_t)other);
    self->PrimaryElementDamages = self->PrimaryElementDamages + heat.damage;
    return heat.checkedIndex;
}

/* battle_applyCollisionHitDamage_3007692(r0 = self, r1 = other) -> r3 */
Next battle_applyCollisionHitDamage_3007692(void) {
    R3 = collide_heat_on_grass(G(CollisionData, R0), G(CollisionData, R1));
    RETURN_TO_CALLER();
}

/* ── object_applyElementPanelRules_3007708 ── */
BattlePauseQuery query_battle_paused(void);
PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY);
SetPanelTypeResult set_panel_type__object_setPanelType(u32 x, u32 y, u32 type, u32 r7);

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
static void convert_panel(u32 x, u32 y, u32 *outValue, u32 *outDetail, u32 *outTypeFlags, SetPanelTypeResult *outChange) {
    *outValue = x;
    *outDetail = y;
    *outTypeFlags = PANEL_RULE_RESULT_TYPE;
    *outChange = set_panel_type__object_setPanelType(x, y, PANEL_RULE_RESULT_TYPE, y);
}

/* Applies the element rules to the panel under (x, y) for the given collision data.
 * Nothing happens while the battle is paused, when there is no panel, or when the
 * collision has the exempting type flags set. */
static void object_applyElementPanelRules(u32 x, u32 y, CollisionData *collision, u32 *outValue, u32 *outDetail,
                                          u32 *outTypeFlags, SetPanelTypeResult *outChange) {
    if (query_battle_paused().paused)
        return;

    PanelDataLookup panel = lookup_panel_data(x, y);
    /* without a panel change, the checked index of the lookup is what remains */
    *outChange = (SetPanelTypeResult){ panel.checkedIndex, 0 };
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
    convert_panel(x, y, outValue, outDetail, outTypeFlags, outChange);
}

/* object_applyElementPanelRules_3007708(r0 = x, r1 = y, r2 = collision) -> r0, r1, r2, r3 */
Next object_applyElementPanelRules_3007708(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SetPanelTypeResult panelChange = { R3, 0 };
    object_applyElementPanelRules(R0, R1, G(CollisionData, R2), &R0, &R1, &R2, &panelChange);
    R3 = panelChange.r3;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionPanels_300777C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setPanelCollisionBit_result;
/* register form: generated wrapper: object_setPanelCollisionBit has no typed C interface yet */
static inline call_object_setPanelCollisionBit_result call_object_setPanelCollisionBit(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_setPanelCollisionBit);
    return (call_object_setPanelCollisionBit_result){ R2 };
}

typedef struct { u32 r1, r2, r3, r4; CollisionData *r5; u32 r6, r7; } call__object_updatePanelParameters_result_object_updateCollisionPanels_300777C;
/* register form: generated wrapper: _object_updatePanelParameters has no typed C interface yet */
static inline call__object_updatePanelParameters_result_object_updateCollisionPanels_300777C call__object_updatePanelParameters_object_updateCollisionPanels_300777C(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(_object_updatePanelParameters);
    return (call__object_updatePanelParameters_result_object_updateCollisionPanels_300777C){ R1, R2, R3, R4, G(CollisionData, R5), R6, R7 };
}

/* Operands of the final compare. The adapter sets N Z C V from lhs - rhs. */
typedef struct {
    u32 lhs;
    u32 rhs;
} CompareOperands;

/* Exit state that the adapter writes back to the guest registers. */
typedef struct {
    u32 object;              /* r0 and r8 on exit: the collision data pointer */
    u32 r4, r5, r6, r7;      /* restored to their entry values (pop on exit) */
    u32 flag_lhs, flag_rhs;  /* operands of the final compare */
} CollisionUpdateExit;

/* register form: the original sets r2 to the function pointer and r3 to the
 * entry r8 (mov r3, r8 at entry) before this call, and the callee sees both. */
static u32 guest_getFlipDirection(u32 alliance, u32 flip, u32 entry_r8) {
    R2 = A_object_getFlipDirection + 1;
    R3 = entry_r8;
    R0 = alliance;
    R1 = flip;
    GUEST_CALL_ADDR(A_object_getFlipDirection + 1);
    return R0;
}

/* register form: the original loads PanelY into r2 and the function pointer into r3
 * before object_isValidPanel. Returns the Z flag: Z set means skip this panel. */
static bool guest_isValidPanel_Z(u32 panel_x, u32 panel_y, u32 panel_y_byte) {
    R0 = panel_x;
    R1 = panel_y;
    R2 = panel_y_byte;
    R3 = A_object_isValidPanel + 1;
    GUEST_CALL_ADDR(A_object_isValidPanel + 1);
    return ZERO_FLAG();
}

/* register form: the original keeps the table words in r2/r3 and pushes/pops r4
 * around the call. Returns r0: nonzero means the slot is in use. */
static u32 guest_checkPanelParameters(u32 column, u32 row, u32 table_word0, u32 table_word1) {
    u32 saved_r4 = R4;
    R0 = column;
    R1 = row;
    R2 = table_word0;
    R3 = table_word1;
    R4 = A_object_checkPanelParameters + 1;
    GUEST_CALL_ADDR(A_object_checkPanelParameters + 1);
    R4 = saved_r4;
    return R0;
}

/* register form: the original reloads r2/r3 with the table words (ldr at block
 * start, pop at each iteration end). */
static void guest_setBlockTableRegs(u32 table_word0, u32 table_word1) {
    R2 = table_word0;
    R3 = table_word1;
}

/* Region bit 7 clear: walk this region's panel offset list. Each entry is a signed
 * (dx, dy) byte pair, ended by 0x7F. dx is scaled by the flip direction. */
static CompareOperands update_offset_list_panels(CollisionData *object, u32 entry_r8) {
    CompareOperands last;
    u32 region = object->Region;
    u32 list = (u32)(uintptr_t)PanelOffsetListsPointerTable[region];
    CollisionData *data = object;
    u32 flip = guest_getFlipDirection(data->Alliance,
                                      data->Flip,
                                      entry_r8);

    for (;;) {
        s32 dx = LDS8(list);
        if (dx == 0x7F)
            break;                                  /* end-of-list marker */

        s32 dy = LDS8(list + 1);
        u32 panel_y_byte = data->PanelY;
        u32 panel_x = dx * flip + data->PanelX;
        u32 panel_y = dy + panel_y_byte;

        if (!guest_isValidPanel_Z(panel_x, panel_y, panel_y_byte)) {
            call_object_setPanelCollisionBit(panel_x, panel_y, (u32)(uintptr_t)data);
            call__object_updatePanelParameters_result_object_updateCollisionPanels_300777C upd =
                call__object_updatePanelParameters_object_updateCollisionPanels_300777C(panel_x, panel_y, list, (u32)(uintptr_t)data, flip, panel_x);
            list = upd.r4;
            data = upd.r5;
            flip = upd.r6;
        }
        list += 2;
    }

    last.lhs = 0x7F;                                /* final cmp: 0x7F against 0x7F */
    last.rhs = 0x7F;
    return last;
}

/* Region bit 7 set: check a fixed block of panel slots (columns 1..6, rows 1..3).
 * Each accepted slot gets its collision bit set and its parameters updated. */
static CompareOperands update_fixed_block_panels(CollisionData *object, u32 entry_r4, u32 entry_r8) {
    CompareOperands last;
    CollisionData *data = object;
    u32 region = data->Region;
    const Rec_byte_8019C34 *table = &byte_8019C34[(region & 0x7F)];   /* 8-byte entries */
    u32 word0 = table->unk_00;
    u32 word1 = table->unk_04;
    u32 r4 = entry_r4;
    u32 column;
    u32 row;

    guest_setBlockTableRegs(word0, word1);
    for (row = 1; (s32)row <= 3; row++) {
        for (column = 1; (s32)column <= 6; column++) {
            if (guest_checkPanelParameters(column, row, word0, word1) != 0) {
                call_object_setPanelCollisionBit(column, row, (u32)(uintptr_t)data);
                call__object_updatePanelParameters_result_object_updateCollisionPanels_300777C upd =
                    call__object_updatePanelParameters_object_updateCollisionPanels_300777C(row, entry_r8, r4, (u32)(uintptr_t)data, column, row);
                r4 = upd.r4;
                data = upd.r5;
                column = upd.r6;                    /* loop counters come back from the callee */
                row = upd.r7;
            }
            guest_setBlockTableRegs(word0, word1);  /* iteration end restores r2/r3 */
        }
    }

    last.lhs = row;                                 /* final cmp: row (now 4) against 3 */
    last.rhs = 3;
    return last;
}

/* Typed core. Registers the original restores on exit are passed in and returned. */
static CollisionUpdateExit update_collision_panels(CollisionData *object, u32 entry_r4, u32 entry_r5,
                                                   u32 entry_r6, u32 entry_r7, u32 entry_r8) {
    CollisionUpdateExit out;
    CompareOperands last;
    u32 region = object->Region;

    if (region & 0x80)
        last = update_fixed_block_panels(object, entry_r4, entry_r8);
    else
        last = update_offset_list_panels(object, entry_r8);

    out.object = (u32)(uintptr_t)object;
    out.r4 = entry_r4;
    out.r5 = entry_r5;
    out.r6 = entry_r6;
    out.r7 = entry_r7;
    out.flag_lhs = last.lhs;
    out.flag_rhs = last.rhs;
    return out;
}

Next object_updateCollisionPanels_300777C(void) {
    CollisionUpdateExit out = update_collision_panels(G(CollisionData, R0), R4, R5, R6, R7, R8);
    R0 = R8 = out.object;
    R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    SET_FLAGS_CMP(out.flag_lhs, out.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectCollisionArea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CollisionBitClear test_and_clear_collision_index_bit(u32 column, u32 row, CollisionData *collisionData);
/* generated wrapper: object_testAndClearCollisionIndexBit calls its typed function test_and_clear_collision_index_bit directly (C values, no guest registers) */
static inline void call_object_testAndClearCollisionIndexBit_battle_clearObjectCollisionArea(u32 column, u32 row, CollisionData *collisionData) {
    test_and_clear_collision_index_bit(column, row, collisionData);
}

/* Entry-list terminator in each PanelOffsetLists table. */
#define PANEL_LIST_END_battle_clearObjectCollisionArea 0x7F

u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_get_alliance_direction(u32 field4, u32 field5) {
    u32 result = alliance_direction_offset(field4);
    return (0u - result);
}

/* Clear the collision bit of every panel the object covers.
 * The offset list for the object's shape holds (dx, dy) pairs ending with 0x7F.
 * dx is mirrored by the object's alliance direction (+1 or -1). */
static void clear_object_collision_area(CollisionData *object) {
    u32 offsets = (u32)(uintptr_t)PanelOffsetListsPointerTable[object->Region];
    u32 direction = call_get_alliance_direction(object->Alliance, object->Flip);
    u32 entry = offsets;

    for (;;) {
        s32 dx = LDS8(entry);
        if (dx == PANEL_LIST_END_battle_clearObjectCollisionArea)
            break;
        s32 dy = LDS8(entry + 1);

        u32 column = (u32)dx * direction + (u32)object->PanelX;
        u32 row = (u32)dy + (u32)object->PanelY;
        call_object_testAndClearCollisionIndexBit_battle_clearObjectCollisionArea(column, row, object);

        entry += 2;
    }
}

/* battle_clearObjectCollisionArea: r0 = object -> nothing */
Next battle_clearObjectCollisionArea(void) {
    clear_object_collision_area(G(CollisionData, R0));
    RETURN_TO_CALLER();
}

/* ── object_setPanelCollisionBit ── */
/* Set the collision bit of one panel in the panel collision table.
 * The table has one u32 per cell, indexed by panelIndex + column * 8.
 * Returns the collision index bit that was ORed in (the original leaves it in r2). */
static u32 set_panel_collision_bit(u32 panelIndex, u32 column, CollisionData *collisionData) {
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

enum {
    FIRST_PANEL_COLUMN = 1,
    FIRST_PANEL_ROW = 1,
    LAST_PANEL_COLUMN = 7,
    LAST_PANEL_ROW = 4
};

/* Recompute the parameters of every battle panel, from the last row and column down to the first. */
static void update_all_panel_parameters(void) {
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
    SET_FLAGS_CMP(1, 1);
    RETURN_TO_CALLER();
}

/* ── _object_updatePanelParameters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool c, v; } call__object_getPanelDataOffset_result__object_updatePanelParameters;
/* register form: generated wrapper: _object_getPanelDataOffset has no typed C interface yet */
static inline call__object_getPanelDataOffset_result__object_updatePanelParameters call__object_getPanelDataOffset__object_updatePanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(_object_getPanelDataOffset);
    return (call__object_getPanelDataOffset_result__object_updatePanelParameters){ R0, R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_object_orHighCollisionFlagsForMaskedEntities_result;
/* register form: generated wrapper: object_orHighCollisionFlagsForMaskedEntities has no typed C interface yet */
static inline call_object_orHighCollisionFlagsForMaskedEntities_result call_object_orHighCollisionFlagsForMaskedEntities(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_orHighCollisionFlagsForMaskedEntities);
    return (call_object_orHighCollisionFlagsForMaskedEntities_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: object_orHighCollisionFlagsForMaskedEntities returns r3 but takes no r3 argument, so it
 * may leave r3 untouched on some path; r3 must hold what the original has there at the call. */
static u32 or_entity_collision_flags(u32 panelX, u32 panelY, u32 liveR3) {
    R3 = liveR3;
    return call_object_orHighCollisionFlagsForMaskedEntities(panelX, panelY).r0;
}

/* Add the "reserved" bit and the flags of the entities on the panel, then store the panel's flags.
 * Returns the stored flags. */
static u32 finish_panel_flags(Rec_finish_panel_flags_panel *panel, u32 flags, u32 reserver, u32 panelX, u32 panelY, u32 liveR3) {
    u32 reservedFlag = 0;
    if (reserver != 0)
        reservedFlag = 0x80;
    flags |= reservedFlag;

    flags |= or_entity_collision_flags(panelX, panelY, liveR3);
    panel->Flags = flags;
    return flags;
}

/* Rebuild a panel's flag word from its type, alliance, reservation and occupants.
 * Returns the new flags, or 0 if there is no panel at (panelX, panelY). */
u32 update_panel_parameters__object_updatePanelParameters(u32 panelX, u32 panelY) {
    u32 panel = call__object_getPanelDataOffset__object_updatePanelParameters(panelX, panelY).r0;
    if (panel == 0)
        return 0;

    u32 type = G(PanelData, panel)->Type;
    G(PanelData, panel)->CachedType = type;
    u32 typeFlags = LD32(IWRAM_ROM(A_word_3007924) + type * 4);

    u32 alliance = G(PanelData, panel)->Alliance;
    G(PanelData, panel)->DisplayAlliance = alliance;

    u32 flags = type | typeFlags | (alliance << 5);
    BattleObject *reserver = G(BattleObject, G(PanelData, panel)->ReserverObjectPtr);
    return finish_panel_flags(G(Rec_finish_panel_flags_panel, panel), flags, (uintptr_t)reserver, panelX, panelY, typeFlags);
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
/* _object_getPanelDataOffset: 03007958-03007978 THUMB, bn6f asm38.s:4509
 *
 * Returns the ePanelData address of the panel at (panelX, panelY), where
 * panelX is in [1,6] and panelY is in [1,3]. Outside that range the result is 0.
 *
 * The original sets the flags with CMP. This port expresses the same flags as
 * ADDS of (value, -limit). Those give identical N, Z, C and V, so the adapter
 * can set them with SET_FLAGS_ADD. On the in-range path the last flag-setting
 * instruction is the final ADDS, which is the same operation.
 */
enum {
    PANEL_GRID_COLUMNS = 6,   /* valid panelX is 1..6 */
    PANEL_GRID_ROWS = 3       /* valid panelY is 1..3 */
};


PanelDataLookup lookup_panel_data(u32 panelX, u32 panelY) {
    PanelDataLookup out;
    u32 columnIndex = panelX - 1;
    u32 rowIndex = panelY - 1;

    /* Panel x must be in [1,6]: columnIndex < PANEL_GRID_COLUMNS */
    if (columnIndex >= PANEL_GRID_COLUMNS) {
        out.panelData = NULL;
        out.auxValue = panelY;               /* unchanged */
        out.checkedIndex = columnIndex;
        out.flagLhs = columnIndex;           /* compare against the column limit */
        out.flagRhs = 0u - PANEL_GRID_COLUMNS;
        return out;
    }

    /* Panel y must be in [1,3]: rowIndex < PANEL_GRID_ROWS */
    if (rowIndex >= PANEL_GRID_ROWS) {
        out.panelData = NULL;
        out.auxValue = panelY;               /* unchanged */
        out.checkedIndex = rowIndex;
        out.flagLhs = rowIndex;              /* compare against the row limit */
        out.flagRhs = 0u - PANEL_GRID_ROWS;
        return out;
    }

    /* the panel table has 8 entries per row, including the off-grid border */
    u32 panelIndex = (panelY << 3) + panelX;

    out.panelData = (PanelData *)ePanelData + panelIndex;
    out.auxValue = A_ePanelData;             /* the table base */
    out.checkedIndex = rowIndex;
    out.flagLhs = panelIndex << 5;           /* the final add: byte offset of the entry */
    out.flagRhs = A_ePanelData;              /* plus the table base */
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
    /* Z and N come from the result (zero on the failure paths, the final add on
     * success). SET_FLAGS_NZ leaves C and V as set above. */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_orHighCollisionFlagsForMaskedEntities ── */
typedef struct {
    u32 combinedFlags;
    CollisionData *nextEntry;
    u32 remainingMask;
    u32 lastFlags;
    bool overflow;
} CollisionFlagsResult;

#define COLLISION_ENTRY_SIZE 0xA8
#define FIRST_ENTITY_BIT 0x80000000u
#define HIGH_COLLISION_FLAGS_MASK 0xFFFF0000u

/* Detect signed overflow in a 32-bit addition. */
bool add_overflows_s32(u32 a, u32 b) {
    u32 sum = a + b;
    return (((a ^ sum) & (b ^ sum)) >> 31) != 0;
}

static CollisionFlagsResult or_high_collision_flags_for_masked_entities(
    u32 maskIndex, u32 slot, u32 previousFlags) {
    u32 slotOffset = slot << 3;
    u32 mask = unk_2034F60[maskIndex + slotOffset];
    CollisionData *entry = eToolkit.CollisionDataPtr;
    u32 combinedFlags = 0;
    u32 lastFlags = previousFlags;
    bool overflow = add_overflows_s32(maskIndex, slotOffset);

    /* The highest mask bit selects the first collision entry. */
    while (mask != 0) {
        bool selected = (mask & FIRST_ENTITY_BIT) != 0;
        mask <<= 1;

        if (selected) {
            lastFlags = entry->SelfCollisionTypeFlags & HIGH_COLLISION_FLAGS_MASK;
            combinedFlags |= lastFlags;
        }

        overflow = add_overflows_s32((uintptr_t)entry, COLLISION_ENTRY_SIZE);
        ++entry;
    }

    return (CollisionFlagsResult){
        .combinedFlags = combinedFlags,
        .nextEntry = entry,
        .remainingMask = mask,
        .lastFlags = lastFlags,
        .overflow = overflow
    };
}

Next object_orHighCollisionFlagsForMaskedEntities(void) {
    CollisionFlagsResult result = or_high_collision_flags_for_masked_entities(R0, R1, R3);
    R0 = result.combinedFlags;
    R1 = (uintptr_t)result.nextEntry;
    R2 = result.remainingMask;
    R3 = result.lastFlags;
    /* Reproduce signed overflow with carry clear. */
    SET_FLAGS_ADD((u32)result.overflow << 30, (u32)result.overflow << 30);
    RETURN_TO_CALLER();
}

/* ── _object_setPanelType ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { PanelData *r0; u32 r1; bool c, v; } call__object_getPanelDataOffset_result;
/* register form: generated wrapper: _object_getPanelDataOffset has no typed C interface yet */
static inline call__object_getPanelDataOffset_result call__object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(_object_getPanelDataOffset);
    return (call__object_getPanelDataOffset_result){ G(PanelData, R0), R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call__object_updatePanelParameters_result__object_setPanelType;
/* register form: generated wrapper: _object_updatePanelParameters has no typed C interface yet */
static inline call__object_updatePanelParameters_result__object_setPanelType call__object_updatePanelParameters__object_setPanelType(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(_object_updatePanelParameters);
    return (call__object_updatePanelParameters_result__object_setPanelType){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel types FIRST..LAST (inclusive) restart the panel's status flags. */
#define PANEL_TYPE_STATUS_RESET_FIRST 9
#define PANEL_TYPE_STATUS_RESET_LAST  0xC
#define PANEL_STATUS_RESET_VALUE      0x708


/* Change the type of the panel at (x, y), unless its current type is 0.
 * r7 is only handed on to the panel parameter update. */
SetPanelTypeResult set_panel_type__object_setPanelType(u32 x, u32 y, u32 type, u32 r7) {
    SetPanelTypeResult result;
    PanelData *panel = call__object_getPanelDataOffset(x, y).r0;
    u32 old_type = panel->Type;

    if (old_type == 0) {
        result.r3 = old_type;
        result.flag_value = old_type;
        return result;
    }

    panel->Type = type;
    if (type >= PANEL_TYPE_STATUS_RESET_FIRST && type <= PANEL_TYPE_STATUS_RESET_LAST)
        panel->TypeTimer = PANEL_STATUS_RESET_VALUE;

    call__object_updatePanelParameters_result__object_setPanelType update =
        call__object_updatePanelParameters__object_setPanelType(x, y, x, y, type, r7);
    result.r3 = update.r3;
    result.flag_value = update.z ? 0 : (update.n ? 0x80000000u : 1);
    return result;
}

/* _object_setPanelType(r0 = panel x, r1 = panel y, r2 = new type) -> r3, flags
 * r0, r1, r2, r7, C and V stay as the callees left them; r4-r6 are restored. */
Next _object_setPanelType(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    SetPanelTypeResult result = set_panel_type__object_setPanelType(R0, R1, R2, R7);
    R3 = result.r3;
    SET_FLAGS_NZ(result.flag_value);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
