/*
 * asm37_0.c: readable functions of bn6f asm37_0.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── toolkit_resetToolState_813B768 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_toolkit_resetToolState_813B768(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Clear the toolkit's 16-bit counter and zero-fill its 16-byte buffer.
 * `toolkit` is the toolkit structure pointer (r10 on entry). */
static void toolkit_reset_tool_state(Toolkit *toolkit) {
    u16 *counter_ptr = G(u16, toolkit->Unk2004334_Ptr);
    *counter_ptr = 0;

    u8 *buffer_ptr = G(u8, toolkit->Unk200431c_Ptr);
    call_ZeroFillByByte_toolkit_resetToolState_813B768(buffer_ptr, 0x10);
}

/* toolkit_resetToolState_813B768: r10 = toolkit pointer, returns to lr. */
Next toolkit_resetToolState_813B768(void) {
    toolkit_reset_tool_state(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battleObject_getByIndex_813B780 ── */
/* Size in bytes of one battle-object descriptor slot. */
enum { BATTLE_OBJECT_SLOT_SIZE = 0x10 };

/* Address of battle object slot `index`: the table holds BATTLE_OBJECT_SLOT_SIZE-byte
 * entries starting at StructArr_813944C. */
u32 battle_object_slot_address(u32 index) {
    return A_StructArr_813944C + index * BATTLE_OBJECT_SLOT_SIZE;
}

/* battleObject_getByIndex_813B780(index) -> slot address, with the slot size as the second result */
Next battleObject_getByIndex_813B780(void) {
    R0 = battle_object_slot_address(R0);
    R2 = BATTLE_OBJECT_SLOT_SIZE;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchFromGlobalByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_battleObject_runAIDispatchTable_813B7A0_result_ai_dispatchFromGlobalByte;
/* register form: generated wrapper: battleObject_runAIDispatchTable_813B7A0 has no typed C interface yet */
static inline call_battleObject_runAIDispatchTable_813B7A0_result_ai_dispatchFromGlobalByte call_battleObject_runAIDispatchTable_813B7A0_ai_dispatchFromGlobalByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_runAIDispatchTable_813B7A0);
    return (call_battleObject_runAIDispatchTable_813B7A0_result_ai_dispatchFromGlobalByte){ R0, R8, R9, R10, R11, R12 };
}

/* Run the battle object's AI using the global dispatch index. */
static void dispatch_ai_from_global_byte(u32 battleObject) {
    u8 dispatchIndex = byte_20096D8;
    call_battleObject_runAIDispatchTable_813B7A0_ai_dispatchFromGlobalByte(battleObject, dispatchIndex);
}

Next ai_dispatchFromGlobalByte(void) {
    dispatch_ai_from_global_byte(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIDispatchTable_813B7A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battleObject_getByIndex_813B780_result_battleObject_runAIDispatchTable_813B7A0;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_battleObject_runAIDispatchTable_813B7A0 call_battleObject_getByIndex_813B780_battleObject_runAIDispatchTable_813B7A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_battleObject_runAIDispatchTable_813B7A0){ R0 };
}

typedef struct { u32 r3; bool z, n, v; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

#define CHIP_DATA_EVENT_FLAG_BASE 0x2660 /* one event flag per object index */

/* register form: the table's handlers take their source pointer in r7 and their buffer in r4
 * (read back afterwards), outside the normal argument registers. r4, r6 and r7 are restored
 * because this function preserves them for its caller. */
static u32 run_ai_handler(u32 handler, u32 action, u32 data_offset, u32 source, u32 buffer) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = action << 2;
    R2 = data_offset;
    R4 = buffer;
    R6 = action;
    R7 = source;
    GUEST_CALL_ADDR(handler);

    u32 result = R4;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    return result;
}

/* Run one of the four AI data handlers on an object's data. The object's event flag selects
 * which of its two data pointers (+0x8 or +0xC) is used. Returns the handler's final buffer
 * pointer (it starts at unk_2009F00). */
u32 run_object_ai_action(u32 object_index, u32 action) {
    u32 entry = call_battleObject_getByIndex_813B780_battleObject_runAIDispatchTable_813B7A0(object_index).r0;

    u32 data_offset = 8;
    if (!call_TestEventFlag(CHIP_DATA_EVENT_FLAG_BASE + object_index).z) /* flag set */
        data_offset = 0xC;

    u32 source = LD32(entry + data_offset);
    u32 handler = off_813B7D4[action];
    return run_ai_handler(handler, action, data_offset, source, A_unk_2009F00);
}

/* battleObject_runAIDispatchTable_813B7A0(r0 = object index, r1 = action) -> r0 */
Next battleObject_runAIDispatchTable_813B7A0(void) {
    R0 = run_object_ai_action(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_copyBeastSpChipData_813B7EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

/* Size of the beast SP chip data block copied by this routine, in bytes. */
#define BEAST_SP_CHIP_DATA_BYTES 0x31

/* Copy one beast SP chip data block from src to dest. */
static void copy_beast_sp_chip_data(u8 *src, u8 *dest) {
    call_CopyBytes(src, dest, BEAST_SP_CHIP_DATA_BYTES);
}

/* battleObject_copyBeastSpChipData_813B7EC(r7 = src, r4 = dest); r1 is left as CopyBytes leaves it. */
Next battleObject_copyBeastSpChipData_813B7EC(void) {
    copy_beast_sp_chip_data(G(u8, R7), G(u8, R4));
    RETURN_TO_CALLER();
}

/* ── sub_813B7FC ── */
/* The battle mask is a square grid of bytes, stored one line after another. */
enum {
    MASK_SIZE = 7
};

/* Loads the 7x7 mask from a byte stream. The stream holds the mask column by
 * column, starting with the last column and going top to bottom within each. */
static void load_mask_column_major(u8 *mask, const u8 *stream) {
    for (s32 x = MASK_SIZE - 1; x >= 0; x--) {
        for (u32 y = 0; y < MASK_SIZE; y++) {
            mask[y * MASK_SIZE + x] = *stream++;
        }
    }
}

/* sub_813B7FC(r4 = dst, r7 = src). r5 and r6 are restored by the original's pop,
 * so the adapter leaves them untouched. */
Next sub_813B7FC(void) {
    load_mask_column_major(G(u8, R4), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── copy_reverse7x7Grid ── */
#define GRID_SIDE 7

/* Copy a 7x7 byte grid rotated by 180 degrees: the first source byte goes to
 * the last cell of the destination, the last source byte to the first cell. */
static void copy_grid_7x7_reversed(u8 *dest, const u8 *src) {
    s32 row_start;
    s32 col;

    for (row_start = (GRID_SIDE - 1) * GRID_SIDE; row_start >= 0; row_start -= GRID_SIDE) {
        for (col = GRID_SIDE - 1; col >= 0; col--) {
            dest[row_start + col] = *src;
            src++;
        }
    }
}

/* copy_reverse7x7Grid(r4 = destination grid, r7 = source grid); r5 is left as it was */
Next copy_reverse7x7Grid(void) {
    copy_grid_7x7_reversed(G(u8, R4), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── sub_813B830 ── */
/* Rotate a 7x7 grid 90 degrees counterclockwise. */
static void rotate_grid_counterclockwise(u8 *dest, const u8 *src) {
    enum { GRID_SIZE_sub_813B830 = 7 };

    for (u32 col = 0; col < GRID_SIZE_sub_813B830; col++) {
        for (s32 row = GRID_SIZE_sub_813B830 - 1; row >= 0; row--) {
            dest[row * GRID_SIZE_sub_813B830 + col] = *src++;
        }
    }
}

Next sub_813B830(void) {
    rotate_grid_counterclockwise(G(u8, R4), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── ai_getGridMargins ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_ai_dispatchFromGlobalByte_result_ai_getGridMargins;
/* register form: generated wrapper: ai_dispatchFromGlobalByte has no typed C interface yet */
static inline call_ai_dispatchFromGlobalByte_result_ai_getGridMargins call_ai_dispatchFromGlobalByte_ai_getGridMargins(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_dispatchFromGlobalByte);
    return (call_ai_dispatchFromGlobalByte_result_ai_getGridMargins){ R0, R8, R9, R10, R11, R12 };
}


/* Count the empty rows and columns bordering the occupied cells.
 * An entirely empty 7x7 grid has a margin of 7 on every side. */
AiGridMargins get_grid_margins(u32 selector) {
    enum { GRID_SIZE_ai_getGridMargins = 7 };
    u32 grid = call_ai_dispatchFromGlobalByte_ai_getGridMargins(selector).r0;
    AiGridMargins margins = { GRID_SIZE_ai_getGridMargins, GRID_SIZE_ai_getGridMargins, GRID_SIZE_ai_getGridMargins, GRID_SIZE_ai_getGridMargins };

    for (u32 y = 0; y < GRID_SIZE_ai_getGridMargins; ++y) {
        for (u32 x = 0; x < GRID_SIZE_ai_getGridMargins; ++x) {
            if (LD8(grid + y * GRID_SIZE_ai_getGridMargins + x) == 0)
                continue;

            u32 right = GRID_SIZE_ai_getGridMargins - 1 - x;
            u32 bottom = GRID_SIZE_ai_getGridMargins - 1 - y;

            if (x < margins.left)
                margins.left = x;
            if (right < margins.right)
                margins.right = right;
            if (y < margins.top)
                margins.top = y;
            if (bottom < margins.bottom)
                margins.bottom = bottom;
        }
    }

    return margins;
}

Next ai_getGridMargins(void) {
    AiGridMargins margins = get_grid_margins(R0);
    R0 = margins.left;
    R1 = margins.right;
    R2 = margins.top;
    R3 = margins.bottom;
    RETURN_TO_CALLER();
}

/* ── storeWorkByte_813B920 ── */
/* Store a byte into the work buffer at 0x20096D8.
 * The adapter leaves the buffer address in the scratch register, as the original does. */
void store_work_byte(u32 value) {
    byte_20096D8 = value; /* Work buffer byte */
}

Next storeWorkByte_813B920(void) {
    store_work_byte(R0);
    R1 = A_byte_20096D8;
    RETURN_TO_CALLER();
}

/* ── navicust_getPlacementCursorStep ── */
/* Cursor step for navicust piece placement, stored as one byte in RAM. */
u32 navicust_get_placement_cursor_step(void) {
    return byte_20096D8;
}

/* navicust_getPlacementCursorStep() -> r0 (the original leaves r1 holding the address; clobbered) */
Next navicust_getPlacementCursorStep(void) {
    R0 = navicust_get_placement_cursor_step();
    RETURN_TO_CALLER();
}

/* ── zeroFill_813B934 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Work buffer sizes in bytes, as passed to ZeroFillByWord. */
enum {
    BIG_WORK_BUFFER_BYTES = 0x188,
    SMALL_WORK_BUFFER_BYTES = 0x40,
};

/* Clears the two per-toolkit work buffers: the big block at
 * eToolkit.Unk2004190_Ptr and the small block at eToolkit.Unk200414c_Ptr.
 * Both pointers are read before either fill, as the original does. */
static void zero_fill_toolkit_buffers(void) {
    u32 big_buffer = eToolkit.Unk2004190_Ptr;
    u32 small_buffer = eToolkit.Unk200414c_Ptr;

    call_ZeroFillByWord(big_buffer, BIG_WORK_BUFFER_BYTES);
    call_ZeroFillByWord(small_buffer, SMALL_WORK_BUFFER_BYTES);
}

/* zeroFill_813B934: no inputs, no outputs. */
Next zeroFill_813B934(void) {
    zero_fill_toolkit_buffers();
    RETURN_TO_CALLER();
}

/* ── ai_stampAreaPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_ai_dispatchFromGlobalByte_result_ai_stampAreaPattern;
/* register form: generated wrapper: ai_dispatchFromGlobalByte has no typed C interface yet */
static inline call_ai_dispatchFromGlobalByte_result_ai_stampAreaPattern call_ai_dispatchFromGlobalByte_ai_stampAreaPattern(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_dispatchFromGlobalByte);
    return (call_ai_dispatchFromGlobalByte_result_ai_stampAreaPattern){ R0, R8, R9, R10, R11, R12 };
}

/* Stamp the nonzero cells of a centered 7x7 pattern onto the AI area grid. */
static void stamp_area_pattern(u32 area_id, u32 pattern_id, u32 center_x, u32 center_y) {
    enum { GRID_SIZE_ai_stampAreaPattern = 7, RADIUS = 3 };

    u8 marker = area_id + 1;
    u32 pattern = call_ai_dispatchFromGlobalByte_ai_stampAreaPattern(pattern_id).r0;
    u32 grid = eToolkit.Unk200414c_Ptr;

    for (u32 row = 0; row < GRID_SIZE_ai_stampAreaPattern; ++row) {
        u32 y = center_y - RADIUS + row;
        if (y >= GRID_SIZE_ai_stampAreaPattern)
            continue;

        for (u32 col = 0; col < GRID_SIZE_ai_stampAreaPattern; ++col) {
            u32 x = center_x - RADIUS + col;
            if (x >= GRID_SIZE_ai_stampAreaPattern)
                continue;

            if (LD8(pattern + row * GRID_SIZE_ai_stampAreaPattern + col) != 0) {
                ST8(grid + y * GRID_SIZE_ai_stampAreaPattern + x, marker);
            }
        }
    }
}

Next ai_stampAreaPattern(void) {
    stamp_area_pattern(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_checkItemFlagFor_813B9B4 ── */
/* Reads one byte of the battle item-flag table: the entry at flag_index + slot * 7,
 * where the table pointer lives in the toolkit struct. */
u8 read_item_flag_byte(u32 flag_index, u32 slot) {
    u8 *table = G(u8, eToolkit.Unk200414c_Ptr);
    u32 entry_offset = flag_index + slot * 7;
    return table[entry_offset];
}

/* battle_checkItemFlagFor_813B9B4(r0 = flag index, r1 = slot) -> r0 = flag byte, r2 = 7
 * Sets N/Z from the byte, as the original's final TST does. */
Next battle_checkItemFlagFor_813B9B4(void) {
    R0 = read_item_flag_byte(R0, R1);
    SET_FLAGS_NZ(R0);
    R2 = 7;
    RETURN_TO_CALLER();
}

/* ── navicust_clearPartIdFromGrid_813B9C4 ── */
/* Clear every entry in the 49-byte table at toolkit->Unk200414c that equals id + 1.
 * Matching entries become 0 (free). */
void release_matching_slots(u32 id, Toolkit *toolkit) {
    u8 *table = G(u8, toolkit->Unk200414c_Ptr);
    u32 wanted = id + 1;
    u32 i;

    for (i = 0; i < 0x31; i++) {
        if (table[i] == wanted)
            table[i] = 0;
    }
}

/* navicust_clearPartIdFromGrid_813B9C4(r0 = id, r10 = toolkit); no results, flags not used by callers */
Next navicust_clearPartIdFromGrid_813B9C4(void) {
    release_matching_slots(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── getIndexedDataTable_813B9E0 ── */
/* Look up entry `index` in the table of pointers to the indexed data tables
 * (off_813B9F0). Each entry is a 32-bit pointer. */
u8 *get_indexed_data_table_getIndexedDataTable_813B9E0(u32 index) {
    /* ROM table of pointers to the indexed data tables */
    return off_813B9F0[index];
}

/* getIndexedDataTable_813B9E0(r0 = index) -> r0 = table pointer */
Next getIndexedDataTable_813B9E0(void) {
    R0 = (u32)(uintptr_t)get_indexed_data_table_getIndexedDataTable_813B9E0(R0);
    RETURN_TO_CALLER();
}

/* ── toolkit_getUnk2004190EntryPtr_813B9FC ── */
/* Size in bytes of one entry in the toolkit's Unk2004190 table. */
enum { UNK2004190_ENTRY_SIZE = 8 };

/* Result of the Unk2004190 table lookup: the entry address and the entry size in bytes. */

/* Entry `index` of the toolkit's Unk2004190 table: table base + index * entry size.
 * Returns the entry address and the entry size. */
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index) {
    Unk2004190Lookup result;
    u32 table_base = eToolkit.Unk2004190_Ptr;

    result.entry_stride = UNK2004190_ENTRY_SIZE;
    result.entry_ptr = index * result.entry_stride + table_base;
    return result;
}

/* toolkit_getUnk2004190EntryPtr_813B9FC: entry index in, entry address and entry size out */
Next toolkit_getUnk2004190EntryPtr_813B9FC(void) {
    Unk2004190Lookup lookup = toolkit_unk2004190_entry_ptr(R0);
    R0 = lookup.entry_ptr;
    R2 = lookup.entry_stride;
    RETURN_TO_CALLER();
}

/* ── req_queueAddEntry ── */
/* Request queue: 49 entries of 8 bytes; an entry is free when its first halfword is zero. */
#define REQ_QUEUE_SLOTS      0x31
#define REQ_QUEUE_ENTRY_SIZE 8

/* Writes one request into the first free slot of the queue at toolkit->Unk2004190_Ptr.
 * Returns the slot index if queued. If the queue is full, returns the last halfword
 * read, which the original leaves in r0. */
static u32 req_queueAddEntry_body(Toolkit *toolkit, u32 attr01, u32 attr2,
                                  u32 layer, u32 position, u32 extra) {
    u32 entry = toolkit->Unk2004190_Ptr;
    u32 slot;
    u32 head = 0;

    for (slot = 0; slot < REQ_QUEUE_SLOTS; slot++) {
        head = LD16(entry);
        if (head == 0) {
            ST16(entry, attr01);
            ST8(entry + 3, attr2);
            ST8(entry + 4, layer);
            ST8(entry + 5, position);
            ST8(entry + 6, extra);
            return slot;
        }
        entry += REQ_QUEUE_ENTRY_SIZE;
    }
    return head;
}

/* req_queueAddEntry: r0 = attr01, r1 = attr2, r2 = layer, r3 = position,
 * r4 = extra, r10 = toolkit pointer. Returns r0. r5 and r7 are restored by the
 * original's pop, so they are left unchanged. */
Next req_queueAddEntry(void) {
    R0 = req_queueAddEntry_body(G(Toolkit, R10), R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── navicust_clearPartListEntry_813BA48 ── */
/* navicust_clearPartListEntry_813BA48: clear one 8-byte entry of the toolkit slot table.
 * Entry layout: u16 at +0 and four u8s at +3..+6 are zeroed; +1 and +2 are left alone.
 *   inputs:  r0 = slot index, r10 = toolkit base
 *   outputs: none
 *   clobbers: nz c v r0 r1 r3
 *   preserved: - */
#define TOOLKIT_SLOT_SIZE 8

void clear_toolkit_slot(Toolkit *toolkit, u32 slot_index) {
    Rec_clear_toolkit_slot_slot *table = G(Rec_clear_toolkit_slot_slot, toolkit->Unk2004190_Ptr);
    Rec_clear_toolkit_slot_slot *slot = G(Rec_clear_toolkit_slot_slot, (u32)(uintptr_t)table + slot_index * TOOLKIT_SLOT_SIZE);

    slot->unk_00 = 0;
    slot->unk_03 = 0;
    slot->unk_04 = 0;
    slot->unk_05 = 0;
    slot->unk_06 = 0;
}

Next navicust_clearPartListEntry_813BA48(void) {
    clear_toolkit_slot(G(Toolkit, R10), R0);
    RETURN_TO_CALLER();
}

/* ── textScript_resetBuffers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 control_word, scratch; bool carry; } call_CopyWords_result_textScript_resetBuffers;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_textScript_resetBuffers call_CopyWords_textScript_resetBuffers(u32 source, u32 dest, u32 control) {
    R0 = source;
    R1 = dest;
    R2 = control;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_textScript_resetBuffers){ R2, R3, CARRY_FLAG() };
}

enum {
    TEXT_BUFFER_200414C_SIZE = 0x40,  /* bytes */
    TEXT_BUFFER_2004190_SIZE = 0x188, /* bytes */
};

/* Copy the two work areas the toolkit points to (Unk200414c and Unk2004190)
 * into the text script buffers at eTextScript201BA00 and byte_201BA40. */
void reset_text_script_buffers(void) {
    call_CopyWords_textScript_resetBuffers(eToolkit.Unk200414c_Ptr,
                   A_eTextScript201BA00,
                   TEXT_BUFFER_200414C_SIZE);
    call_CopyWords_textScript_resetBuffers(eToolkit.Unk2004190_Ptr,
                   A_byte_201BA40,
                   TEXT_BUFFER_2004190_SIZE);
}

/* textScript_resetBuffers(r10 = toolkit) */
Next textScript_resetBuffers(void) {
    reset_text_script_buffers();
    RETURN_TO_CALLER();
}

/* ── sub_813BA80 ── */
/* Unit counts for the two toolkit buffers, in the units CopyWords takes. */
enum {
    TEXT_SCRIPT_BLOCK_UNITS = 0x40,
    NAVI_CUST_TABLE_UNITS = 0x188,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 control_out, aux_out; } call_CopyWords_result_sub_813BA80;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_sub_813BA80 call_CopyWords_sub_813BA80(u32 src_addr, u32 dst_addr, u32 control) {
    R0 = src_addr;
    R1 = dst_addr;
    R2 = control;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_sub_813BA80){ R2, R3 };
}

/* Refills the two toolkit-owned buffers: the text script block,
 * then the navi customizer table. Each destination is read from the
 * toolkit just before its copy, as the original does. */
void refill_text_script_buffers(void) {
    u32 text_dest = eToolkit.Unk200414c_Ptr;
    call_CopyWords_sub_813BA80(A_eTextScript201BA00, text_dest, TEXT_SCRIPT_BLOCK_UNITS);

    u32 table_dest = eToolkit.Unk2004190_Ptr;
    call_CopyWords_sub_813BA80(A_byte_201BA40, table_dest, NAVI_CUST_TABLE_UNITS);
}

/* sub_813BA80: no arguments, no results. */
Next sub_813BA80(void) {
    refill_text_script_buffers();
    RETURN_TO_CALLER();
}

/* ── sub_813BAA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R1, R2, R3, CARRY_FLAG() };
}

/* Copy the two toolkit staging buffers into their fixed work RAM areas. */
void copy_toolkit_buffers(Toolkit *toolkit) {
    u32 first_src = toolkit->Unk200414c_Ptr;
    call_CopyWords(first_src, A_byte_201BC40, 0x40);

    u32 second_src = toolkit->Unk2004190_Ptr;
    call_CopyWords(second_src, A_byte_201BC80, 0x188);
}

/* sub_813BAA8(r10 = toolkit) -> (no outputs) */
Next sub_813BAA8(void) {
    copy_toolkit_buffers(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── t4_loadToolkitSceneBuffers ── */
/* Copy lengths for the two toolkit scene buffers. */
enum {
    SCENE_BUFFER_A_COPY_LENGTH = 0x40,   /* first buffer copy size (0x40 words) */
    SCENE_BUFFER_B_COPY_LENGTH = 0x188   /* second buffer copy size (bytes) */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 source_end, control_after, scratch; bool carry; } call_CopyWords_result_t4_loadToolkitSceneBuffers;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_t4_loadToolkitSceneBuffers call_CopyWords_t4_loadToolkitSceneBuffers(u32 dest, u32 source, u32 count) {
    R0 = dest;
    R1 = source;
    R2 = count;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_t4_loadToolkitSceneBuffers){ R1, R2, R3, CARRY_FLAG() };
}

/* Copies the two toolkit scene buffers from the toolkit's saved source pointers
 * into their fixed work areas. */
void load_toolkit_scene_buffers(void) {
    u32 first_source = eToolkit.Unk200414c_Ptr;
    call_CopyWords_t4_loadToolkitSceneBuffers(A_byte_201BC40, first_source, SCENE_BUFFER_A_COPY_LENGTH);

    u32 second_source = eToolkit.Unk2004190_Ptr;
    call_CopyWords_t4_loadToolkitSceneBuffers(A_byte_201BC80, second_source, SCENE_BUFFER_B_COPY_LENGTH);
}

/* t4_loadToolkitSceneBuffers: no inputs or outputs; the original leaves r3 preserved. */
Next t4_loadToolkitSceneBuffers(void) {
    load_toolkit_scene_buffers();
    RETURN_TO_CALLER();
}

/* ── navicust_validatePartPlacement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; bool z, n; } call_battle_checkPanelPlacement_813BB00_result;
/* register form: generated wrapper: battle_checkPanelPlacement_813BB00 has no typed C interface yet */
static inline call_battle_checkPanelPlacement_813BB00_result call_battle_checkPanelPlacement_813BB00(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_checkPanelPlacement_813BB00);
    return (call_battle_checkPanelPlacement_813BB00_result){ R5, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_navicust_checkPieceOverlap_result;
/* register form: generated wrapper: navicust_checkPieceOverlap has no typed C interface yet */
static inline call_navicust_checkPieceOverlap_result call_navicust_checkPieceOverlap(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(navicust_checkPieceOverlap);
    return (call_navicust_checkPieceOverlap_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* navicust_validatePartPlacement: 0813BAEC-0813BB00 THUMB, bn6f asm37_0.s:636
 *
 * Checks that a navicust part fits its panel placement, then that it does not
 * overlap another piece. Returns the original r0 and r2 when the placement check
 * fails; otherwise returns the overlap check's r0 and r2. The other outputs (r5,
 * r7-r12) come from whichever callee ran last and are already in the guest registers.
 */

typedef struct {
    u32 r0;
    u32 r2;
} PartPlacementResult;

static PartPlacementResult validate_part_placement(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    PartPlacementResult result;

    /* Both checks receive the same four arguments. */
    call_battle_checkPanelPlacement_813BB00_result placement =
        call_battle_checkPanelPlacement_813BB00(arg0, arg1, arg2, arg3);

    /* Placement failed: the original leaves r0 and r2 as they were on entry. */
    if (!placement.z) {
        result.r0 = arg0;
        result.r2 = arg2;
        return result;
    }

    /* Placement is valid: the result is the piece overlap check's output. */
    call_navicust_checkPieceOverlap_result overlap =
        call_navicust_checkPieceOverlap(arg0, arg1, arg2, arg3);
    result.r0 = overlap.r0;
    result.r2 = overlap.r2;
    return result;
}

/* navicust_validatePartPlacement(r0, r1, r2, r3, r10) -> r0, r2
 * The flags are clobbered, so no flag output is needed. */
Next navicust_validatePartPlacement(void) {
    PartPlacementResult result = validate_part_placement(R0, R1, R2, R3);
    R0 = result.r0;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelPlacement_813BB00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_sub_813B790_result;
/* register form: generated wrapper: ai_dispatchFromGlobalByte has no typed C interface yet */
static inline call_sub_813B790_result call_sub_813B790(u32 r0, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 saved_r5 = R5;   /* battle_checkPanelPlacement_813BB00 pushes and pops r5 (push {r4-r7,lr}) */
    R0 = r0;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(ai_dispatchFromGlobalByte);
    R5 = saved_r5;
    return (call_sub_813B790_result){ R0, R8, R9, R10, R11, R12 };
}

#define PANEL_SCAN_SIZE 7
#define GRID_STRIDE     0xF
#define TABLE_STRIDE    7
#define WINDOW_OFFSET   2

struct scan_result {
    u32 r0;
    u32 r8;
    u32 r9;
    u32 r11;
    u32 r12;
};

/* Scan a 7×7 window of the 15×15 battle grid centred on the target cell.
 * ai_dispatchFromGlobalByte resolves an occupancy table; each non-zero table entry must
 * sit on a grid cell whose value is 3 (passable).  A zero grid cell aborts
 * the scan immediately ("blocked"), otherwise the all-clear flag is cleared
 * on any mismatch.  Result is 1 when blocked or fully clear, 0 otherwise. */
static struct scan_result scan_panel_window(u32 panel_id, u32 grid_ptr,
                                            u32 row, u32 col,
                                            u32 in_r5, u32 in_r8, u32 in_r9,
                                            u32 in_r11, u32 in_r12) {
    call_sub_813B790_result callee = call_sub_813B790(panel_id, in_r5,
                                                       in_r8, in_r9,
                                                       in_r11, in_r12);

    u32 table = callee.r0;
    u32 grid  = grid_ptr + (row + WINDOW_OFFSET) + (col + WINDOW_OFFSET) * GRID_STRIDE;

    u32 all_clear = 1;
    u32 blocked   = 0;

    for (u32 r = 0; r < PANEL_SCAN_SIZE && !blocked; r++) {
        for (u32 c = 0; c < PANEL_SCAN_SIZE; c++) {
            if (LD8(table + c) == 0)
                continue;
            u32 gv = LD8(grid + c);
            if (gv == 0) {
                blocked = 1;
                break;
            }
            if (gv != 3)
                all_clear = 0;
        }
        table += TABLE_STRIDE;
        grid  += GRID_STRIDE;
    }

    struct scan_result out;
    out.r0  = blocked ? 1u : all_clear;
    out.r8  = callee.r8;
    out.r9  = callee.r9;
    out.r11 = callee.r11;
    out.r12 = callee.r12;
    return out;
}

/* battle_checkPanelPlacement_813BB00(r0=panel_id, r1=grid_ptr, r2=row, r3=col, r5,r8,r9,r10,r11,r12)
 *   -> r0, r8, r9, r10, r11, r12; flags nz */
Next battle_checkPanelPlacement_813BB00(void) {
    struct scan_result res = scan_panel_window(R0, R1, R2, R3, R5, R8, R9, R11, R12);
    R0 = res.r0;
    R8 = res.r8; R9 = res.r9; R11 = res.r11; R12 = res.r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_checkPieceOverlap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9; Toolkit *r10; u32 r11, r12; } call_ai_dispatchFromGlobalByte_result_navicust_checkPieceOverlap;
/* register form: generated wrapper: ai_dispatchFromGlobalByte has no typed C interface yet */
static inline call_ai_dispatchFromGlobalByte_result_navicust_checkPieceOverlap call_ai_dispatchFromGlobalByte_navicust_checkPieceOverlap(u32 r0) {
    u32 saved_r5 = R5;   /* navicust_checkPieceOverlap pushes and pops r5 (push {r4-r7,lr}) */
    R0 = r0;
    GUEST_CALL(ai_dispatchFromGlobalByte);
    R5 = saved_r5;
    return (call_ai_dispatchFromGlobalByte_result_navicust_checkPieceOverlap){ R0, R8, R9, G(Toolkit, R10), R11, R12 };
}

/* Check whether a 7x7 window scan finds a cell where both the ai_dispatch
 * result grid and the toolkit's Unk200414c grid have non-zero bytes.
 * Returns 1 + the toolkit byte in r1 on first hit, or 0 with loop residue.
 * r8-r12 / r10 are left by ai_dispatch (set by the wrapper call). */

typedef struct {
    u32 r0;  /* 1 = overlap found, 0 = none */
    u32 r1;  /* hit byte value, or leftover column counter */
    u32 r2;  /* current row offset in grid-B coordinates */
} overlap_result;

static overlap_result check_piece_overlap(u32 dispatch_arg, u32 col_in, u32 row_in) {
    call_ai_dispatchFromGlobalByte_result_navicust_checkPieceOverlap ai = call_ai_dispatchFromGlobalByte_navicust_checkPieceOverlap(dispatch_arg);

    /* grid A = ai_dispatch result; grid B = toolkit table shifted to (col-3, row-3) */
    u32 ptr_a = ai.r0;
    u32 base_b = ai.r10->Unk200414c_Ptr;
    s32 col_off = col_in - 3;
    s32 row_off = row_in - 3;
    u32 ptr_b = base_b + (7 * row_off + col_off);

    s32 cur_row = row_off;       /* tracks r2: absolute row in grid B */
    s32 cur_col = col_off;       /* tracks r1: absolute col in grid A */
    u32 row_iter = 0;            /* tracks r5: outer loop counter */

    for (;;) {
        /* Assembly reloads r1 = col_off at the top of each outer iteration */
        cur_col = col_off;

        if ((cur_row >= 0) & (cur_row < 7)) {
            for (u32 idx = 0; idx < 7; idx++) {
                if ((cur_col >= 0) & (cur_col < 7)) {
                    if (LD8(ptr_a + idx) != 0) {
                        if (LD8(ptr_b + idx) != 0) {
                            /* overlap hit: r0=1, r1=gridB byte, r2=current row */
                            overlap_result hit = { 1u, LD8(ptr_b + idx), cur_row };
                            return hit;
                        }
                    }
                }
                cur_col++;
            }
        }

        /* advance to next row in both grids */
        ptr_a += 7;
        ptr_b += 7;
        cur_row++;
        row_iter++;

        if (row_iter >= 7) {
            /* no overlap in the entire 7x7 scan */
            overlap_result none = { 0u, cur_col, cur_row };
            return none;
        }
    }
}

/* navicust_checkPieceOverlap(r0=dispatch_arg, r2=col, r3=row, r10=toolkit) -> r0 r1 r2 nz */
Next navicust_checkPieceOverlap(void) {
    overlap_result res = check_piece_overlap(R0, R2, R3);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initState_813BBD4 ── */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill(u8 *addr, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(addr, num_bytes);
}

void process_categorized_ids(u8 *byte_array_ptr);
/* generated wrapper: battle_categorizeRandomIds_813BC1C calls its typed function process_categorized_ids directly (C values, no guest registers) */
static inline void call_sub_813BC1C(u8 *p) {
    process_categorized_ids(p);
}

void scan_entries_and_count_ranks(u8 *rank_array);
/* generated wrapper: battle_naviCustScanEntriesAndCountRanks_813BC98 calls its typed function scan_entries_and_count_ranks directly (C values, no guest registers) */
static inline void call_sub_813BC98(u8 *p) {
    scan_entries_and_count_ranks(p);
}

/* register form: calls battle_updateTargetPanelsAllRows_813BD24 outside this file, which has no typed C interface yet */
static void call_sub_813BD24(void) {
    GUEST_CALL(battle_updateTargetPanelsAllRows_813BD24);
}

/* register form: calls battle_resetIOPadScratchEntries_813BE8C outside this file, which has no typed C interface yet */
static void call_sub_813BE8C(void) {
    GUEST_CALL(battle_resetIOPadScratchEntries_813BE8C);
}

void scan_unknown_entries(Toolkit *toolkit, u8 *id_buf);
/* generated wrapper: battle_naviCustCountDistinctColours_813BEA8 calls its typed function scan_unknown_entries directly (C values, no guest registers) */
static inline void call_sub_813BEA8(void) {
    scan_unknown_entries(&eToolkit, G(u8, A_byte_2006D30));
}

void gather_and_count_items(u8 *count_array);
/* generated wrapper: battleItems_countByType_813C584 calls its typed function gather_and_count_items directly (C values, no guest registers) */
static inline void call_sub_813C584(u8 *p) {
    gather_and_count_items(p);
}

/* Initialize the toolkit's battle-related state: zero several buffers, then run the
 * sub-init routines in sequence on the pointer pulled from the toolkit struct. */
static void init_battle_state(Toolkit *toolkit_ptr) {
    u8 *state_ptr = G(u8, toolkit_ptr->Unk200431c_Ptr);
    call_zero_fill(state_ptr, 0x10);
    call_zero_fill(unk_2006CF8, 0x31);
    call_zero_fill(unk_2006C88, 0x31);
    call_zero_fill(unk_2006CC0, 0x31);
    call_sub_813BC1C(state_ptr);
    call_sub_813BC98(state_ptr);
    call_sub_813BD24();
    call_sub_813BE8C();
    call_sub_813BEA8();
    call_sub_813C584(state_ptr);
}

/* battle_initState_813BBD4(r10 -> toolkit_ptr) -> r0..r12 unchanged */
Next battle_initState_813BBD4(void) {
    init_battle_state(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_categorizeRandomIds_813BC1C ── */
#define ID_SLOTS     7
#define ID_SENTINEL  0xFF

u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline u32 call_get_random_id(u32 index, u32 count) {
    return read_item_flag_byte(index, count);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_get_toolkit_entry_ptr(u32 entry_num) {
    return toolkit_unk2004190_entry_ptr(entry_num).entry_ptr;
}

u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_lookup_object_by_flag(u32 flag) {
    return battle_object_slot_address(flag);
}

/* Categorize seven random IDs into two target arrays, skipping duplicates and
 * zero entries.  byte_array_ptr indexes a per-ID occurrence counter that is
 * incremented for type-1 objects. */
void process_categorized_ids(u8 *byte_array_ptr) {
    u32 seen_ids[ID_SLOTS];
    for (int i = 0; i < ID_SLOTS; i++)
        seen_ids[i] = ID_SENTINEL;

    int slot = 0;
    for (int idx = ID_SLOTS - 1; idx >= 0; idx--) {
        u32 id = call_get_random_id(idx, 3);

        /* Reject duplicates or zero IDs */
        bool duplicate = false;
        for (int i = 0; i < ID_SLOTS; i++) {
            if (id == seen_ids[i]) {
                duplicate = true;
                break;
            }
        }
        if (duplicate || id == 0) {
            slot++;
            continue;
        }

        seen_ids[slot] = id;
        slot++;

        /* Look up the toolkit entry; skip if its flag word is zero */
        u32 entry_ptr = call_get_toolkit_entry_ptr(id - 1);
        u16 flag = LD16(entry_ptr);
        if (flag == 0)
            continue;

        /* Classify the object by its type byte */
        u32 obj_ptr = call_lookup_object_by_flag(flag);
        u8 obj_type = LD8(obj_ptr + 1);
        u8 *target_addr;

        if (obj_type == 1) {
            u8 offset = LD8(obj_ptr + 4);
            byte_array_ptr[offset] = (u32)byte_array_ptr[offset] + 1;
            target_addr = unk_2006CC0;
        } else if (obj_type == 2) {
            target_addr = unk_2006CC0;
        } else {
            target_addr = unk_2006CF8;
        }

        target_addr[idx] = id;
    }
}

/* battle_categorizeRandomIds_813BC1C(r0 = byte_array_ptr) */
Next battle_categorizeRandomIds_813BC1C(void) {
    process_categorized_ids(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── battle_naviCustScanEntriesAndCountRanks_813BC98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline u32 call_sub_813B9B4(u32 flag_index, u32 slot) {
    return read_item_flag_byte(flag_index, slot);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_813BC98(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_sub_813B780_sub_813BC98(u32 index) {
    return battle_object_slot_address(index);
}

/* Marker byte array the game keeps at 0x2006C88; one slot per scanned entry. */
#define MARKER_ARRAY unk_2006C88

/* Scan the 0x31 ally/entry records for the current battle.
 *
 * Seven fixed slots (partners 0..6) reserve their entry ids, taken from
 * battle_checkItemFlagFor_813B9B4(id, 3) - 1, and every scanned id that is reserved is skipped.
 * For each unreserved id the record pointer comes from the toolkit helper; an
 * empty record (first 16-bit word 0) is skipped.  Otherwise battleObject_getByIndex_813B780 maps
 * the record to an item descriptor: a usable item (type byte == 0) bumps the
 * caller's per-index rank counter at [r0 + item index], while any other type
 * marks the entry in the global marker array as (entry + 1).
 *
 * The original's local scratch array lives in its stack frame; it is never
 * passed to a callee, so a plain C array reproduces it.  R5/R7 are restored by
 * the original's pop and therefore leave the call unchanged. */
void scan_entries_and_count_ranks(u8 *rank_array) {
    u32 reserved_id[7];

    for (u32 partner = 0; partner < 7; partner++)
        reserved_id[partner] = call_sub_813B9B4(partner, 3) - 1;

    for (u32 entry = 0; entry < 0x31; entry++) {
        /* Skip ids claimed by the seven fixed partners. */
        u32 t;
        for (t = 0; t < 7; t++)
            if (reserved_id[t] == entry)
                break;
        if (t < 7)
            continue;

        u32 record = call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_813BC98(entry);
        if (LD16(record) == 0)
            continue;                     /* empty record */

        u32 item = call_sub_813B780_sub_813BC98(LD16(record));

        if (LD8(item + 1) == 0) {
            /* Usable item: bump the rank counter for its index. */
            u32 idx = LD8(item + 4);
            rank_array[idx] = (u32)rank_array[idx] + 1;
        } else {
            /* Unusable item: flag this entry in the marker array. */
            MARKER_ARRAY[entry] = entry + 1;
        }
    }
}

/* battle_naviCustScanEntriesAndCountRanks_813BC98(r0 = rank counter array) -> (memory only) */
Next battle_naviCustScanEntriesAndCountRanks_813BC98(void) {
    scan_entries_and_count_ranks(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── getWorkAreaPtr_2006CF8_813BD0C ── */
/* Returns the guest address of the work area at 0x02006CF8 (the original loads it
 * from a literal pool entry and returns it in r7). */
u8 *work_area_ptr_2006CF8(void) {
    return unk_2006CF8;
}

/* getWorkAreaPtr_2006CF8_813BD0C: no arguments; returns the work area pointer in r7. */
Next getWorkAreaPtr_2006CF8_813BD0C(void) {
    R7 = (u32)(uintptr_t)work_area_ptr_2006CF8();
    RETURN_TO_CALLER();
}

/* ── battle_loadNavicustProgramTable_813BD10 ── */
/* Returns the address of the Navicust program table buffer in EWRAM.
 * battle_loadNavicustProgramTable_813BD10 only supplies this pointer in r7; it does not read or write the table. */
u32 navicust_program_table_address(void) {
    return A_unk_2006C88;
}

/* battle_loadNavicustProgramTable_813BD10(lr) -> r7 = table address */
Next battle_loadNavicustProgramTable_813BD10(void) {
    R7 = navicust_program_table_address();
    RETURN_TO_CALLER();
}

/* ── getWorkAreaPtr_2006CC0_813BD14 ── */
/* Returns the address of the work area at 0x02006CC0 (the original loads it as a constant). */
u8 *work_area_address(void) {
    return unk_2006CC0;
}

/* Loads the work area address into r7 and returns to the caller. */
Next getWorkAreaPtr_2006CC0_813BD14(void) {
    R7 = (u32)(uintptr_t)work_area_address();
    RETURN_TO_CALLER();
}

/* ── battle_updateTargetPanelsAllRows_813BD24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_battle_updateTargetPanelsAllRows_813BD24(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_updateTargetPanelsAllRows_813BD24(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

typedef struct { u32 r6, r7; u8 *r8; u32 r9, r10, r11, r12; } call_battleObject_collectTargetsInRegion_813BD90_result;
/* register form: generated wrapper: battleObject_collectTargetsInRegion_813BD90 has no typed C interface yet */
static inline call_battleObject_collectTargetsInRegion_813BD90_result call_battleObject_collectTargetsInRegion_813BD90(u32 r0, u32 r1, u32 r2, u32 r3, u32 r6, u8 *r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R6 = r6;
    R8 = (u32)(uintptr_t)r8;
    GUEST_CALL(battleObject_collectTargetsInRegion_813BD90);
    return (call_battleObject_collectTargetsInRegion_813BD90_result){ R6, R7, G(u8, R8), R9, R10, R11, R12 };
}

void increment_counters_for_matching_objects(u32 obj_index, u32 caller_entry, Toolkit *tool_ptr);
/* generated wrapper: battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38 calls its typed function increment_counters_for_matching_objects directly (C values, no guest registers) */
static inline void call_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(u32 obj_index, u32 caller_entry) {
    increment_counters_for_matching_objects(obj_index, caller_entry, G(Toolkit, A_eToolkit));
}

static void update_target_panels_all_rows(void) {
    enum { ENTRY_COUNT = 0x31 };
    static const s8 offsets[4][2] = {
        { -1,  0 },
        {  1,  0 },
        {  0, -1 },
        {  0,  1 }
    };

    for (u32 index = 0; index < ENTRY_COUNT; ++index) {
        u8 *targets = byte_2006C50;
        call_ZeroFillByByte_battle_updateTargetPanelsAllRows_813BD24(targets, ENTRY_COUNT);

        u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_updateTargetPanelsAllRows_813BD24(index);
        u32 objectId = LD16(entry);
        if (objectId == 0)
            continue;

        /* Collect targets to the left, right, above and below the panel. */
        for (u32 i = 0; i < 4; ++i) {
            u32 x = LD8(entry + 3) + offsets[i][0];
            u32 y = LD8(entry + 4) + offsets[i][1];
            u32 region = LD8(entry + 5);

            targets = call_battleObject_collectTargetsInRegion_813BD90(
                objectId, x, y, region, index, targets).r8;
            objectId = LD16(entry);
        }

        call_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(
            objectId, index);
    }
}

Next battle_updateTargetPanelsAllRows_813BD24(void) {
    u32 savedR6 = R6, savedR7 = R7, savedR8 = R8;
    update_target_panels_all_rows();
    R6 = savedR6;
    R7 = savedR7;
    R8 = savedR8;
    RETURN_TO_CALLER();
}

/* ── battleObject_collectTargetsInRegion_813BD90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r9, r10, r11, r12; } call_battleObject_runAIDispatchTable_813B7A0_result;
/* register form: generated wrapper: battleObject_runAIDispatchTable_813B7A0 has no typed C interface yet */
static inline call_battleObject_runAIDispatchTable_813B7A0_result call_battleObject_runAIDispatchTable_813B7A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_runAIDispatchTable_813B7A0);
    return (call_battleObject_runAIDispatchTable_813B7A0_result){ R0, R9, R10, R11, R12 };
}

u8 attack_type_affinity(u32 row, u32 column);
/* generated wrapper: beastAi_getAttackTypeAffinity_813C624 calls its typed function attack_type_affinity directly (C values, no guest registers) */
static inline u32 call_beastAi_getAttackTypeAffinity_813C624(u32 column, u32 row) {
    return attack_type_affinity(row, column);
}

#define GRID_SIZE        7    /* the search window and the grid are 7x7 */
#define GRID_HALF        3    /* offset from the window's centre to its edge */
#define SEEN_LIST_LENGTH 0x31 /* entries in byte_2006C50 */

/* True if the id is already in the list at byte_2006C50. */
static bool is_in_seen_list(u32 id) {
    for (s32 i = 0; i < SEEN_LIST_LENGTH; i++) {
        if (byte_2006C50[i] == id)
            return true;
    }
    return false;
}

/* Scan the 7x7 window centred on panel (centerX, centerY). A cell is collected when
 * the AI's region pattern covers it, it holds an id other than excludedIndex + 1 that
 * is not in the seen list, and the affinity check on its panel returns zero in r1.
 * Collected ids are appended as bytes at `out`; returns the new end of that buffer. */
static u8 *collect_targets_in_region(u32 object, u32 centerX, u32 centerY, u32 regionArg,
                                     u32 excludedIndex, u32 out, Toolkit *toolkit) {
    u32 excludedId = excludedIndex + 1;
    u32 pattern = call_battleObject_runAIDispatchTable_813B7A0(object, regionArg).r0;

    s32 left = centerX - GRID_HALF;
    s32 y = centerY - GRID_HALF;
    u32 gridRow = toolkit->Unk200414c_Ptr + y * GRID_SIZE + left;

    for (s32 row = 0; row < GRID_SIZE; row++) {
        if (y >= 0 && y < GRID_SIZE) {
            for (s32 column = 0; column < GRID_SIZE; column++) {
                s32 x = left + column;
                if (x < 0 || x >= GRID_SIZE)
                    continue;
                if (LD8(pattern + column) == 0)
                    continue;

                u32 id = LD8(gridRow + column);
                if (id == 0 || id == excludedId || is_in_seen_list(id))
                    continue;

                if (call_beastAi_getAttackTypeAffinity_813C624(x, y) == 0) {
                    ST8(out, id);
                    out++;
                }
            }
        }
        gridRow += GRID_SIZE;
        pattern += GRID_SIZE;
        y++;
    }
    return G(u8, out);
}

/* battleObject_collectTargetsInRegion_813BD90(r0 = object, r1 = panel x, r2 = panel y,
 * r3 = region argument, r6 = excluded index, r8 = output buffer) -> r8 = buffer end */
Next battleObject_collectTargetsInRegion_813BD90(void) {
    R8 = (u32)(uintptr_t)collect_targets_in_region(R0, R1, R2, R3, R6, R8, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(u32 index) {
    return battle_object_slot_address(index);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

#define byte_2006C50_count 0x31

/* Walk all slots of the byte_2006C50 lookup table.  For each non-zero slot
 * that does NOT refer back to the caller's own entry, resolve it through
 * the Unk2004190 toolkit, look up the battle object it references, and if
 * that object's "type" byte (offset 3) matches the one we were given, bump
 * the per-kind counter stored in the Unk200431c array. */
void increment_counters_for_matching_objects(u32 obj_index, u32 caller_entry, Toolkit *tool_ptr) {
    /* Remember the type byte of the object whose callers want the count */
    u32 self_obj_ptr = call_battleObject_getByIndex_813B780_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(obj_index);
    u32 self_type = LD8(self_obj_ptr + 3);

    /* The counter array is reached through the toolkit at a fixed offset */
    u8 *counter_base = G(u8, tool_ptr->Unk200431c_Ptr);

    for (u32 i = 0; i < byte_2006C50_count; i++) {
        u32 slot = byte_2006C50[i];
        if (slot == 0)
            continue;                       /* empty slot */

        u32 entry_idx = slot - 1;
        if (entry_idx == caller_entry)
            continue;                       /* skip our own entry */

        /* Resolve the Unk2004190 record for this entry */
        u32 entry_ptr = call_toolkit_getUnk2004190EntryPtr_813B9FC_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(entry_idx);
        if (LD16(entry_ptr) == 0)
            continue;                       /* record has no object reference */

        /* Look up the battle object stored in the record */
        u32 ref_obj_ptr = call_battleObject_getByIndex_813B780_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(LD16(entry_ptr));
        if (LD8(ref_obj_ptr + 3) != self_type)
            continue;                       /* different kind – not a match */

        /* Match found: increment the per-kind counter */
        u32 counter_idx = LD8(ref_obj_ptr + 4);
        counter_base[counter_idx] = (u32)counter_base[counter_idx] + 1;
    }
}

/* battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38
 *  inputs:  r0 (object index), r6 (caller entry index), r10 (toolkit ptr), lr
 *  outputs: r6 (preserved by push/pop)
 *  clobbers: nz c v r0 r1 r2 lr
 */
Next battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(void) {
    increment_counters_for_matching_objects(R0, R6, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_resetIOPadScratchEntries_813BE8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline void call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_resetIOPadScratchEntries_813BE8C(u32 index) {
    toolkit_unk2004190_entry_ptr(index);
}

/* battle_resetIOPadScratchEntries_813BE8C: 0813BE8C-0813BEA8 THUMB, bn6f asm37_0.s:1199
 *
 * Visits the 0x31 IO pad scratch entries in turn by fetching each entry pointer.
 * The original tests the first halfword of each entry, but both branches of that
 * test continue to the same place, so the test is dropped. Its result is never
 * used either, since the original pops the saved value from the stack before
 * returning, so the value passed through comes back unchanged.
 */
enum {
    IO_PAD_SCRATCH_ENTRY_COUNT = 0x31,
};

static u32 battle_resetIOPadScratchEntries(u32 passed_through_value) {
    for (u32 entry_index = 0; entry_index < IO_PAD_SCRATCH_ENTRY_COUNT; entry_index++) {
        call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_resetIOPadScratchEntries_813BE8C(entry_index);
    }
    return passed_through_value;
}

Next battle_resetIOPadScratchEntries_813BE8C(void) {
    R7 = battle_resetIOPadScratchEntries(R7);
    RETURN_TO_CALLER();
}

/* ── battle_naviCustCountDistinctColours_813BEA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_813BEA8(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_sub_813B780_sub_813BEA8(u32 index) {
    return battle_object_slot_address(index);
}

/* Collect unique entry IDs from the toolkit's unknown-entry table into the
 * byte_2006D30 buffer (max 0x31 slots), then bump a tally byte when more
 * than four distinct IDs are found.  r7 is used internally but saved via
 * push/pop, so callers observe it unchanged. */
void scan_unknown_entries(Toolkit *toolkit, u8 *id_buf) {
    /* Fill the ID buffer with 0xFF (empty sentinel). */
    call_ByteFill(id_buf, 0x31, 0xFF);

    u32 collected = 0;

    for (u32 idx = 0; idx < 0x31; idx++) {
        /* Get entry pointer for this index. */
        u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_813BEA8(idx);

        /* Skip entries with a zero 16-bit flag at offset 0. */
        u16 flag = LD16(entry);
        if (flag == 0)
            continue;

        /* Resolve the entry's info structure and read its ID byte. */
        u32 info = call_sub_813B780_sub_813BEA8(flag);
        u8 id = LD8(info + 3);

        /* Check whether this ID is already in the buffer. */
        bool seen = false;
        for (u32 j = 0; j < 0x31; j++) {
            if (id_buf[j] == id) {
                seen = true;
                break;
            }
        }
        if (seen)
            continue;

        /* Record the new ID. */
        id_buf[collected] = id;
        collected++;
    }

    /* Update the toolkit's tally counters when more than four IDs collected. */
    if (collected > 4) {
        Rec_scan_unknown_entries_tally *tally = G(Rec_scan_unknown_entries_tally, toolkit->Unk200431c_Ptr);
        if (collected == 5)
            tally->unk_0B = (u32)tally->unk_0B + 1;
        else
            tally->unk_0C = (u32)tally->unk_0C + 2;
    }
}

/* battle_naviCustCountDistinctColours_813BEA8(r10 = toolkit) -> r7 (preserved, no change) */
Next battle_naviCustCountDistinctColours_813BEA8(void) {
    scan_unknown_entries(G(Toolkit, R10), G(u8, A_byte_2006D30));
    RETURN_TO_CALLER();
}

/* ── getUnk200431cTableByteCapped3_813BF0C ── */
/* Look up the table byte at index in the toolkit's Unk200431c table and cap it at 3.
 * Returns the capped value (the original computes min(byte, 3) unsigned). */
static u32 get_unk200431c_byte_capped3(u32 index, Toolkit *toolkit) {
    u8 *table = G(u8, toolkit->Unk200431c_Ptr);
    u32 value = table[index];
    if (value > 3)
        value = 3;
    return value;
}

/* getUnk200431cTableByteCapped3_813BF0C(r0 = index, r10 = toolkit) -> r0 */
Next getUnk200431cTableByteCapped3_813BF0C(void) {
    R0 = get_unk200431c_byte_capped3(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── eventFlag1720IsSet_813BF1C ── */
/* event_1720 is the 16-bit flag 0x1720; TestEventFlagFromImmediate takes it split as
 * hi byte in R0 and low byte in R1. */
#define EVENT_1720_HI 0x17
#define EVENT_1720_LO 0x20

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_1720_is_set(void) {
    EventFlagByte result = story_flag_test_from_immediate(EVENT_1720_HI, EVENT_1720_LO);
    return !((result.value & result.mask) == 0);
}

/* Returns 1 when event flag 0x1720 is set, 0 when it is clear.
 * Inputs r4 r5 r6 r7 are preserved across this call (typed function leaves them alone).
 * Outputs: nz v r3 r4 r5 r6 r7 — the caller branches on NZ and consumes r3 as the result,
 * but r3 is left by a callee in the original ("output by callee"), so the adapter simply
 * re-runs that callee path and lets R3 fall out untouched from the helper. The function
 * itself returns the 0/1 value that becomes R0 (and thus sets NZ). */
u32 check_gate_flag(void) {
    if (call_event_flag_1720_is_set())
        return 1;
    return 0;
}

Next eventFlag1720IsSet_813BF1C(void) {
    R0 = check_gate_flag();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_checkRowOccupied ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_ai_dispatchFromGlobalByte_result_navicust_checkRowOccupied;
/* register form: generated wrapper: ai_dispatchFromGlobalByte has no typed C interface yet */
static inline call_ai_dispatchFromGlobalByte_result_navicust_checkRowOccupied call_ai_dispatchFromGlobalByte_navicust_checkRowOccupied(u32 r0) {
    u32 saved_r5 = R5;   /* navicust_checkRowOccupied pushes and pops r5 (push {r4-r7,lr}) */
    R0 = r0;
    GUEST_CALL(ai_dispatchFromGlobalByte);
    R5 = saved_r5;
    return (call_ai_dispatchFromGlobalByte_result_navicust_checkRowOccupied){ R0, R8, R9, R10, R11, R12 };
}

/* Check whether any occupied cell lies in the centre row (offset 3) of a
 * 7×7 window centred on (col, row) within the grid returned by
 * ai_dispatchFromGlobalByte.  Returns 1 if found, 0 otherwise. */
static u32 check_row_occupied(u32 grid_byte, u32 col, u32 row) {
    call_ai_dispatchFromGlobalByte_result_navicust_checkRowOccupied call = call_ai_dispatchFromGlobalByte_navicust_checkRowOccupied(grid_byte);
    u32 grid = call.r0;                 /* pointer to 7×7 byte grid */

    s32 r1 = col - 3;             /* logical column cursor (window-relative) */
    s32 r2 = row - 3;             /* logical row cursor */

    for (s32 outer = 0; outer < 7; outer++) {
        s32 r1_saved = r1;             /* original push {r1} */

        if (r2 >= 0 && r2 < 7) {       /* row within the 7×7 grid */
            u32 r3 = 0;               /* byte offset from start of this row */
            while (r3 < 7) {
                if (r1 >= 0 && r1 < 7) {
                    u8 cell = LD8(grid + r3);
                    if (cell != 0 && r2 == 3)
                        return 1;
                }
                r1++;
                r3++;
            }
        }

        r1 = r1_saved;                 /* original pop {r1} */
        grid += 7;                     /* advance to next grid row */
        r2++;
    }

    return 0;
}

Next navicust_checkRowOccupied(void) {
    R0 = check_row_occupied(R0, R1, R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_checkPieceFitsInBoard ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_ai_dispatchFromGlobalByte_result;
/* register form: generated wrapper: ai_dispatchFromGlobalByte has no typed C interface yet */
static inline call_ai_dispatchFromGlobalByte_result call_ai_dispatchFromGlobalByte(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_dispatchFromGlobalByte);
    return (call_ai_dispatchFromGlobalByte_result){ R0, R8, R9, R10, R11, R12 };
}

/* Board is 7x7. A piece's 7x7 shape is centred on (boardX, boardY). Every
 * occupied shape cell that lands on the board must sit inside the inner 4x4
 * area (1..4 on each axis). Cells that fall off the board are ignored.
 * Returns 1 if the piece does NOT fit, 0 if it fits. */
#define BOARD_SIZE        7
#define PIECE_SIZE        7
#define PIECE_CENTER      3
#define INNER_AREA_FIRST  1
#define INNER_AREA_LAST   4

static u32 piece_violates_board(u32 pieceIndex, s32 boardX, s32 boardY) {
    u32 shape = call_ai_dispatchFromGlobalByte(pieceIndex).r0;
    s32 topLeftX = boardX - PIECE_CENTER;
    s32 topLeftY = boardY - PIECE_CENTER;

    for (s32 row = 0; row < PIECE_SIZE; row++) {
        s32 y = topLeftY + row;
        if (y < 0 || y >= BOARD_SIZE)
            continue;

        for (s32 col = 0; col < PIECE_SIZE; col++) {
            s32 x = topLeftX + col;
            if (x < 0 || x >= BOARD_SIZE)
                continue;

            if (LD8(shape + (row * PIECE_SIZE + col)) == 0)
                continue;   /* empty cell of the shape */

            bool inInnerArea = x >= INNER_AREA_FIRST && x <= INNER_AREA_LAST &&
                               y >= INNER_AREA_FIRST && y <= INNER_AREA_LAST;
            if (!inInnerArea)
                return 1;
        }
    }
    return 0;
}

/* navicust_checkPieceFitsInBoard(r0 = piece index, r1 = board x, r2 = board y) -> r0 */
Next navicust_checkPieceFitsInBoard(void) {
    R0 = piece_violates_board(R0, (s32)R1, (s32)R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_zeroStatSlotBuffer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_pet_zeroStatSlotBuffer(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

enum { STAT_SLOT_BUFFER_SIZE = 0x10 };

/* Clear the PET's stat slot buffer (found through the toolkit).
 * The fill's leftover value is left as the fill leaves it. */
static void zero_stat_slot_buffer(void) {
    u8 *buffer = G(u8, eToolkit.Unk200431c_Ptr);

    call_ZeroFillByByte_pet_zeroStatSlotBuffer(buffer, STAT_SLOT_BUFFER_SIZE);
}

/* pet_zeroStatSlotBuffer() */
Next pet_zeroStatSlotBuffer(void) {
    zero_stat_slot_buffer();
    RETURN_TO_CALLER();
}

/* ── navicust_grantProgramsFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6; u8 *r7; u32 r8, r9, r10, r11, r12; } call_GiveNaviCustPrograms_result;
/* register form: generated wrapper: GiveNaviCustPrograms has no typed C interface yet */
static inline call_GiveNaviCustPrograms_result call_GiveNaviCustPrograms(u32 r0, u32 r1, u32 r2, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveNaviCustPrograms);
    return (call_GiveNaviCustPrograms_result){ R1, R2, R3, R4, R5, R6, G(u8, R7), R8, R9, R10, R11, R12 };
}

/* Grants the programs listed in StructArr_813944C. Records 1..46 sit 0x40 bytes apart,
 * with four slots 0x10 apart starting at +3. Each nonzero slot byte calls
 * GiveNaviCustPrograms(table_id, slot_value, 9). table_id runs 0x94, 0x98, ... while below 0x14C.
 * Returns r1 as the original leaves it: 0 if the last slot was empty, otherwise the callee's r1.
 * r9, r11 and r12 are passed through to each call and carry the callee's values forward. */
static u32 grant_programs_from_table(u32 r9, u32 r11, u32 r12) {
    u32 table_id = 0x94;
    u32 record = 1;
    u32 last_r1 = 0;
    u8 *slot_base;
    call_GiveNaviCustPrograms_result res;

    do {
        slot_base = &StructArr_813944C[0x40 * record + 3];
        for (u32 slot = 0; slot < 0x40; slot += 0x10) {
            last_r1 = slot_base[slot];
            if (last_r1 != 0) {
                res = call_GiveNaviCustPrograms(table_id, last_r1, 9, table_id, (u32)(uintptr_t)slot_base, r9, r11, r12);
                last_r1 = res.r1;
                table_id = res.r5;
                slot_base = res.r7;
                r9 = res.r9;
                r11 = res.r11;
                r12 = res.r12;
            }
        }
        record += 1;
        table_id += 4;
    } while ((s32)table_id < 0x14C);

    return last_r1;
}

/* navicust_grantProgramsFromTable: 0813C030-0813C06C THUMB.
 * Restores r4-r7 to their entry values, as the original's pop does. */
Next navicust_grantProgramsFromTable(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = grant_programs_from_table(R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutApplyCrossChanges_813C06C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline u32 call_battle_checkItemFlagFor_813B9B4(u32 flag_index, u32 slot) {
    return read_item_flag_byte(flag_index, slot);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_beastOutApplyCrossChanges_813C06C(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780_battle_beastOutApplyCrossChanges_813C06C(u32 index) {
    return battle_object_slot_address(index);
}

typedef struct { u8 *r1; u32 r4, r5, r6, r7; } call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8_result;
/* register form: generated wrapper: battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8 has no typed C interface yet */
static inline call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8_result call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8_battle_beastOutApplyCrossChanges_813C06C(void) {
    GUEST_CALL(battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8);
    return (call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8_result){ G(u8, R1), R4, R5, R6, R7 };
}

typedef struct { u8 *r1; u32 r4, r5, r6, r7; } call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8_result;
/* register form: generated wrapper: submenu_getBeastOutGateAnimScriptTablePtr_813C4C8 has no typed C interface yet */
static inline call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8_result call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8_battle_beastOutApplyCrossChanges_813C06C(void) {
    GUEST_CALL(submenu_getBeastOutGateAnimScriptTablePtr_813C4C8);
    return (call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8_result){ G(u8, R1), R4, R5, R6, R7 };
}

void apply_beast_out_cross_changes(u32 item, u32 flag, u32 variant) {
    u32 primaryColors = A_byte_813C188 + variant * 14;
    u32 secondaryColors = A_byte_813C1A4 + variant * 14;
    u32 targetId = call_battle_checkItemFlagFor_813B9B4(item, flag);
    u8 *slotIds = G(u8, eToolkit.Unk200414c_Ptr);

    for (u32 slot = 0; slot < 0x31; ++slot) {
        u32 id = slotIds[slot];
        if (id != targetId || id == 0)
            continue;

        u32 entry = call_toolkit_getUnk2004190EntryPtr_813B9FC_battle_beastOutApplyCrossChanges_813C06C(id - 1);
        u32 object = call_battleObject_getByIndex_813B780_battle_beastOutApplyCrossChanges_813C06C(LD16(entry));
        u32 colorOffset = LD8(object + 3) * 2;

        u8 *handlers = call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8_battle_beastOutApplyCrossChanges_813C06C().r1;
        bool singleColor = handlers[slot] != 0;
        u16 color = LD16(primaryColors + colorOffset);

        /* Some slots use a single replacement color. */
        if (singleColor) {
            if (color == 0x4142 || color == 0x51E4)
                color = variant ? 0x6F15 : 0x5A91;
            else
                color = variant ? 0x522E : 0x35C3;
        }

        u8 *gateTable = call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8_battle_beastOutApplyCrossChanges_813C06C().r1;
        u32 colorIndex = gateTable[slot];
        if (colorIndex == 0)
            continue;

        u16 *dest = &unk_30019E0[colorIndex];
        *dest = color;

        if (!singleColor) {
            /* Initialize both colors before applying the secondary shade. */
            dest[1] = color;
            if (LD8(object + 1) != 0) {
                u16 secondary = LD16(secondaryColors + colorOffset);
                dest[1] = secondary;
            }
        }
    }
}

Next battle_beastOutApplyCrossChanges_813C06C(void) {
    apply_beast_out_cross_changes(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── navicust_drawBoardTilemap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_toolkit_getUnk2004190EntryPtr_813B9FC_navicust_drawBoardTilemap(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780_navicust_drawBoardTilemap(u32 index) {
    return battle_object_slot_address(index);
}

u8 *beast_out_ap_power_table_entry(void);
/* generated wrapper: battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8 calls its typed function beast_out_ap_power_table_entry directly (C values, no guest registers) */
static inline u8 *call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8(void) {
    return beast_out_ap_power_table_entry();
}

u8 *beast_out_gate_anim_script_table(void);
/* generated wrapper: submenu_getBeastOutGateAnimScriptTablePtr_813C4C8 calls its typed function beast_out_gate_anim_script_table directly (C values, no guest registers) */
static inline u8 *call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8(void) {
    return beast_out_gate_anim_script_table();
}

/* Board tilemap constants. */
#define BOARD_ROW_STRIDE        0xE     /* bytes per row in each tile table */
#define BOARD_CELL_COUNT        0x31    /* 49 cells */
#define TILE_SPECIAL_A          0x4142
#define TILE_SPECIAL_B          0x51E4
#define TILE_SPECIAL_ON         0x6F15  /* special cell, arg != 0 */
#define TILE_SPECIAL_OFF        0x5A91  /* special cell, arg == 0 */
#define TILE_NORMAL_ON          0x41AA  /* other active cell, arg != 0 */
#define TILE_NORMAL_OFF         0x3968  /* other active cell, arg == 0 */

/* Walks the 49 board cells and writes each cell's tile pair into the tilemap
 * buffer at unk_30019E0 (4 bytes per gate entry, two 16-bit halves).
 * arg:     board row selector; scales the tile tables by 14 bytes per row
 * toolkit: the r10 base pointer
 * Returns the buffer address used by the last cell (the original leaves it in r2).
 * The original pops r4-r7 on exit, so the caller sees them unchanged. */
u32 draw_board_tilemap(u32 arg, Toolkit *toolkit) {
    u32 tile_table = A_byte_813C2EC + arg * BOARD_ROW_STRIDE;
    u32 alt_table = A_byte_813C308 + arg * BOARD_ROW_STRIDE;
    u8 *owner_table = G(u8, toolkit->Unk200414c_Ptr);
    u16 *dest = unk_30019E0;

    for (u32 index = 0; index < BOARD_CELL_COUNT; index++) {
        /* Resolve the cell's owner. 'cell' is the entry or battle object the
         * original keeps in r7; 'slot' is the byte the original reads from it. */
        u32 owner_id = owner_table[index];
        u32 cell = A_byte_813C2A0;      /* no owner: static zero block */
        u32 slot = 0;
        if (owner_id != 0) {
            cell = call_toolkit_getUnk2004190EntryPtr_813B9FC_navicust_drawBoardTilemap(owner_id - 1);
            u32 object_id = LD16(cell);
            if (object_id != 0) {
                cell = call_battleObject_getByIndex_813B780_navicust_drawBoardTilemap(object_id);
                slot = LD8(cell + 3);
            }
        }
        u32 offset = slot << 1;

        /* Only the flag table (r1) is used from this call. */
        u8 *flag_table = call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8();
        bool active = flag_table[index] != 0;
        u32 tile = LD16(tile_table + offset);

        /* Active cells get a value chosen by whether the tile is special and by arg. */
        u32 value = tile;
        if (active) {
            bool special = (tile == TILE_SPECIAL_A || tile == TILE_SPECIAL_B);
            bool arg_set = (arg != 0);
            if (special)
                value = arg_set ? TILE_SPECIAL_ON : TILE_SPECIAL_OFF;
            else
                value = arg_set ? TILE_NORMAL_ON : TILE_NORMAL_OFF;
        }

        /* Only the gate table (r1) is used from this call. */
        u8 *gate_table = call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8();
        u32 gate = gate_table[index];
        dest = &unk_30019E0[gate];

        if (gate != 0) {
            *dest = value;
            if (!active) {
                /* Inactive cells also fill the second half-word, possibly from the alt table. */
                dest[1] = value;
                if (LD8(cell + 1) != 0)
                    dest[1] = LD16(alt_table + offset);
            }
        }
    }
    return (uintptr_t)dest;
}

/* navicust_drawBoardTilemap(r0 = row selector, r10 = toolkit base) -> r2 = last buffer address.
 * r5-r7 are restored by the original on exit, so the adapter leaves them untouched. */
Next navicust_drawBoardTilemap(void) {
    R2 = draw_board_tilemap(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── eraseMem_ClearBuffer_813C324 ── */
/* Size in bytes of the erase work record at unk_2000090. */
#define ERASE_BUFFER_BYTES 8

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_eraseMem_ClearBuffer_813C324(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Clear the 8-byte buffer at unk_2000090 (zero-fill by byte). */
static void clear_erase_buffer(void) {
    call_ZeroFillByByte_eraseMem_ClearBuffer_813C324(unk_2000090, ERASE_BUFFER_BYTES);
}

/* eraseMem_ClearBuffer_813C324: no inputs or outputs; returns to the caller via lr. */
Next eraseMem_ClearBuffer_813C324(void) {
    clear_erase_buffer();
    RETURN_TO_CALLER();
}

/* ── beastsp_checkSecretCode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_beastsp_checkSecretCode(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_ClearEventFlagRange_result;
/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result call_ClearEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result){ R1, R2, R3, R4, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r5; } call_SetEventFlagRange_result;
/* register form: generated wrapper: SetEventFlagRange has no typed C interface yet */
static inline call_SetEventFlagRange_result call_SetEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(SetEventFlagRange);
    return (call_SetEventFlagRange_result){ R1, R2, R3, R4, R5 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Secret-code entry: the player must press the buttons listed for this code
 * slot in order. A wrong press resets progress to 0. A press that matches the
 * next entry advances it, and the tenth correct press toggles the slot's event
 * flags and plays the OK sound. Returns the new progress (0..10). */
static u32 check_secret_code(u32 code_slot, u32 progress, Toolkit *toolkit) {
    u16 pressed = toolkit->JoypadPtr->Pressed;
    if (pressed == 0)
        return progress;

    /* Each code slot has a row of 10 button steps. */
    const u8 *row = &beastSpSecretCodeTable_813B522[(code_slot >> 2) * 10];
    if (progress == 10)
        return progress;

    u8 expected = row[progress];   /* 0xFF = no entry at this step */
    if (expected == 0xFF)
        return 0;

    u16 button_mask = LD16(A_byte_813C3A4 + expected);
    if ((pressed & button_mask) == 0)
        return 0;

    progress++;
    if (progress != 10)
        return progress;

    /* Full code entered: toggle this slot's flag range, then play the OK sound.
     * PlaySoundEffect leaves the progress value untouched, so it is returned
     * directly rather than read back from the callee. */
    u32 flag_base = 0x2660 + ((code_slot >> 2) << 2);
    u32 range_r2;
    if (call_TestEventFlag_beastsp_checkSecretCode(flag_base))
        range_r2 = call_SetEventFlagRange(flag_base, 4).r2;
    else
        range_r2 = call_ClearEventFlagRange(flag_base, 4).r2;

    call_PlaySoundEffect(SOUND_OK_8B, range_r2);
    return progress;
}

/* beastsp_checkSecretCode(r0 = code slot, r1 = progress, r10 = toolkit) -> r0 */
Next beastsp_checkSecretCode(void) {
    R0 = check_secret_code(R0, R1, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── reloadCurNaviStatBoosts_813c3ac ── */
/* register form: calls GetCurPETNavi outside this file, which has no typed C interface yet */
static u8 get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac(void) {
    GUEST_CALL(GetCurPETNavi);
    return (u8)R0;
}

/* register form: calls applyNaviStatsMaybe_813C458 outside this file, which has no typed C interface yet */
static void apply_navi_stats_maybe(void) {
    GUEST_CALL(applyNaviStatsMaybe_813C458);
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_flag_set_reloadCurNaviStatBoosts_813c3ac(u8 page, u8 offset) {
    R0 = page;
    R1 = offset;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: calls pet_reloadCurNaviEffects outside this file, which has no typed C interface yet */
static void call_sub_8121154(void) {
    GUEST_CALL(pet_reloadCurNaviEffects);
}

/* register form: calls GetCurPETNaviStatsHword outside this file, which has no typed C interface yet */
static u16 get_navi_stat(u8 navi, u8 stat) {
    R0 = navi;
    R1 = stat;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (u16)R0;
}

/* register form: calls SetCurPETNaviStatsHword outside this file, which has no typed C interface yet */
static void set_navi_stat(u8 navi, u8 stat, u16 value) {
    R0 = navi;
    R1 = stat;
    R2 = value;
    GUEST_CALL(SetCurPETNaviStatsHword);
}

/* Reload current navi HP stats.
 * Real world (map_group < 0x80): full-heal slot 0 and active navi if EVENT_PET_NAVI_ACTIVE.
 * Internet (map_group >= 0x80): clamp CurHP to MaxHP for slot 0, then for the active navi.
 */
static void reload_cur_navi_stat_boosts(Toolkit *toolkit) {
    /* If no PET navi (GetCurPETNavi returns 0), apply navi stats and check EVENT_163 */
    if (get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac() == 0) {
        apply_navi_stats_maybe();
        if (event_flag_set_reloadCurNaviStatBoosts_813c3ac(1, 0x63)) { /* EVENT_163 */
            call_sub_8121154();
        }
    }

    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr));
    u8 map_group = LD8((u32)(uintptr_t)game_state + oGameState_MapGroup);

    if ((s32)map_group < (s32)0x80) {
        /* Real world: full heal if EVENT_PET_NAVI_ACTIVE is set */
        if (!event_flag_set_reloadCurNaviStatBoosts_813c3ac(0x17, 0x1D)) { /* EVENT_PET_NAVI_ACTIVE */
            return;
        }

        u16 max_hp = get_navi_stat(0, oNaviStats_MaxHP);
        set_navi_stat(0, oNaviStats_CurHP, max_hp);

        u8 navi = get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac();
        max_hp = get_navi_stat(navi, oNaviStats_MaxHP);
        navi = get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac();
        set_navi_stat(navi, oNaviStats_CurHP, max_hp);
    } else {
        /* Internet: clamp CurHP down to MaxHP (never up) for slot 0 */
        u16 max_hp = get_navi_stat(0, oNaviStats_MaxHP);
        u16 cur_hp = get_navi_stat(0, oNaviStats_CurHP);
        if ((s32)cur_hp > (s32)max_hp) {
            set_navi_stat(0, oNaviStats_CurHP, max_hp);
        }

        /* Then clamp for the active navi */
        u8 navi = get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac();
        max_hp = get_navi_stat(navi, oNaviStats_MaxHP);
        navi = get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac();
        cur_hp = get_navi_stat(navi, oNaviStats_CurHP);

        /* register form: the original's final `cmp r0, r4` / `ble .ret` leaves comparison
         * flags in NZCV that callers branch on; no subsequent GUEST_CALL overwrites them
         * on this path, and a plain C comparison cannot set guest CPU flags. */
        SET_FLAGS_CMP(cur_hp, max_hp);
        if ((s32)cur_hp > (s32)max_hp) {
            navi = get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac();
            set_navi_stat(navi, oNaviStats_CurHP, max_hp);
        }
    }
}

/* reloadCurNaviStatBoosts_813c3ac(r10 = toolkit ptr) -> all registers + flags */
Next reloadCurNaviStatBoosts_813c3ac(void) {
    /* r6 and r7 come back as they were: the original pushes and pops r4-r7, and
     * applyNaviStatsMaybe_813C458 changes r6 and r7 */
    u32 saved_r6 = R6, saved_r7 = R7;
    reload_cur_navi_stat_boosts(G(Toolkit, R10));
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── applyNaviStatsMaybe_813C458 ── */
/* Event flag EVENT_170D: bank EVENT_FLAG_BANK_BEAST_OUT, index BEAST_OUT_FLAG_INDEX. */
enum { BEAST_OUT_FLAG_INDEX = 0xD };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* The rebuild outputs are named A..I in register order (A = first, I = last). */
typedef struct { u32 rebuildA, rebuildB, rebuildC, rebuildD, rebuildE, rebuildF, rebuildG, rebuildH, rebuildI; } call_battle_initState_813BBD4_result;
/* register form: generated wrapper: battle_initState_813BBD4 has no typed C interface yet */
static inline call_battle_initState_813BBD4_result call_battle_initState_813BBD4(void) {
    GUEST_CALL(battle_initState_813BBD4);
    return (call_battle_initState_813BBD4_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 refreshA, refreshB; } call_battle_refreshPETNaviStats_8136C24_result;
/* register form: generated wrapper: battle_refreshPETNaviStats_8136C24 has no typed C interface yet */
static inline call_battle_refreshPETNaviStats_8136C24_result call_battle_refreshPETNaviStats_8136C24(u32 rebuildA, u32 rebuildC, u32 rebuildD) {
    R4 = rebuildA;
    R6 = rebuildC;
    R7 = rebuildD;
    GUEST_CALL(battle_refreshPETNaviStats_8136C24);
    return (call_battle_refreshPETNaviStats_8136C24_result){ R6, R7 };
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

u32 set_cur_pet_navi_SetCurPETNavi(u8 navi);
/* generated wrapper: SetCurPETNavi calls its typed function set_cur_pet_navi_SetCurPETNavi directly (C values, no guest registers) */
static inline void call_SetCurPETNavi(u32 navi) {
    set_cur_pet_navi_SetCurPETNavi((u8)navi);
}

void clear_toolkit_unk2004334_halfword(Toolkit *toolkit);
/* generated wrapper: battle_naviStatsClearHalfword_813C678 calls its typed function clear_toolkit_unk2004334_halfword directly (C values, no guest registers) */
static inline void call_battle_naviStatsClearHalfword_813C678(void) {
    clear_toolkit_unk2004334_halfword(G(Toolkit, A_eToolkit));
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* The outputs A..J are in register order (A = first output after the flags, ...); the caller ignores them. */
typedef struct { u32 outA, outB, outC, outD, outE, outF, outG, outH, outI, outJ; } call_applyNavicustPrograms_813C684_result;
/* register form: generated wrapper: applyNavicustPrograms_813C684 has no typed C interface yet */
static inline call_applyNavicustPrograms_813C684_result call_applyNavicustPrograms_813C684(void) {
    GUEST_CALL(applyNavicustPrograms_813C684);
    return (call_applyNavicustPrograms_813C684_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* outA = first output register, outB = second output register (the Navi index register, left as the last value written), ... */
typedef struct { u32 outA, outB, outC, outD, outE, outF, outG, outH, outI, outJ; } call_pet_processPETNaviStatSlots_813CBCC_result;
/* register form: generated wrapper: pet_processPETNaviStatSlots_813CBCC has no typed C interface yet */
static inline call_pet_processPETNaviStatSlots_813CBCC_result call_pet_processPETNaviStatSlots_813CBCC(void) {
    GUEST_CALL(pet_processPETNaviStatSlots_813CBCC);
    return (call_pet_processPETNaviStatSlots_813CBCC_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void sync_active_navi_max_hp(Toolkit *toolkit_addr);
/* generated wrapper: pet_syncNaviActiveNaviMaxHP_803CE44 calls its typed function sync_active_navi_max_hp directly (C values, no guest registers) */
static inline void call_pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    sync_active_navi_max_hp(G(Toolkit, A_eToolkit));
}

/* Re-apply the Navi stats for the current battle. The Navi index read at the start
 * is selected again at the end, after the Navicust programs and event flag are set.
 * Returns the value the last step left in the object-output slot, which the adapter
 * writes back to the output register. */
static u32 applyNaviStats(void) {
    call_battle_initState_813BBD4_result init = call_battle_initState_813BBD4();
    call_battle_refreshPETNaviStats_8136C24(init.rebuildA, init.rebuildC, init.rebuildD);

    /* Remember the current Navi, then deselect it while the programs are applied. */
    u32 naviIndex = call_GetCurPETNavi();
    call_SetCurPETNavi(0);
    call_battle_naviStatsClearHalfword_813C678();

    /* EVENT_170D: flag bank EVENT_FLAG_BANK_BEAST_OUT, index BEAST_OUT_FLAG_INDEX */
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, BEAST_OUT_FLAG_INDEX);

    /* The Navi index is held in a local across these steps, so reselect the saved index. */
    call_applyNavicustPrograms_813C684();
    call_pet_processPETNaviStatSlots_813CBCC_result slots = call_pet_processPETNaviStatSlots_813CBCC();

    call_SetCurPETNavi(naviIndex);
    call_pet_syncNaviActiveNaviMaxHP_803CE44();

    return slots.outB;
}

/* applyNaviStatsMaybe_813C458: the typed function returns the value the entry leaves in the second output register. */
Next applyNaviStatsMaybe_813C458(void) {
    R4 = applyNaviStats();
    RETURN_TO_CALLER();
}

/* ── checkCurPETNaviStats1FIsOne_813C490 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 stat_value;     /* byte read from the navi stats */
    u32 leftover_scratch; /* value the callee leaves in its scratch register */
} call_GetCurPETNaviStatsByte_result_checkCurPETNaviStats1FIsOne_813C490;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_checkCurPETNaviStats1FIsOne_813C490 call_GetCurPETNaviStatsByte_checkCurPETNaviStats1FIsOne_813C490(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_checkCurPETNaviStats1FIsOne_813C490){ R0, R3 };
}

/* Byte index of the navi stat that this check reads (0x1F of the current navi's NaviStats). */
enum { CHECKED_NAVI_STAT_OFFSET = 0x1F };

/* Returns 1 if the current PET NAVI's stat byte at index CHECKED_NAVI_STAT_OFFSET is 1, else 0. */
static u32 cur_pet_navi_stat_1f_is_one(void) {
    u32 stat_value =
        call_GetCurPETNaviStatsByte_checkCurPETNaviStats1FIsOne_813C490(0, CHECKED_NAVI_STAT_OFFSET).stat_value;
    if (stat_value == 1)
        return 1;
    return 0;
}

/* checkCurPETNaviStats1FIsOne_813C490: returns 1 in r0 if the stat is 1, else 0. */
Next checkCurPETNaviStats1FIsOne_813C490(void) {
    R0 = cur_pet_navi_stat_1f_is_one();
    RETURN_TO_CALLER();
}

/* ── battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

/* CheckKeyItem id tested before choosing the Beast Out AP/power table entry. */
#define KEY_ITEM_BEAST_OUT_PICK 0x71

/* Looks up the Beast Out AP/power entry for the key item's check result.
 * The key-item check returns a small index; each index selects a word in the
 * table of pointers to the three attack-data blocks. */
u8 *beast_out_ap_power_table_entry(void) {
    u32 key_item_owned = call_CheckKeyItem(KEY_ITEM_BEAST_OUT_PICK);
    u32 table_offset = key_item_owned << 2;     /* one 32-bit pointer per index */
    /* ROM table of Beast Out attack-data pointers */
    return pt_813C4BC[table_offset / sizeof(*pt_813C4BC)];
}

/* battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8 () -> handler pointer */
Next battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8(void) {
    R1 = (u32)(uintptr_t)beast_out_ap_power_table_entry();
    RETURN_TO_CALLER();
}

/* ── submenu_getBeastOutGateAnimScriptTablePtr_813C4C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex, &eToolkit).r0;
}

/* Key item 0x71 (the beast-out gate key) selects one of three animation script tables.
 * Returns the pointer to the selected table. */
#define KEY_ITEM_BEAST_OUT_GATE 0x71

u8 *beast_out_gate_anim_script_table(void) {
    u32 variant = call_CheckKeyItem_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8(KEY_ITEM_BEAST_OUT_GATE);
    return off_813C4DC[variant];
}

/* Returns the beast-out gate animation script table pointer. The extra
 * key item results of the CheckKeyItem call are not written here. */
Next submenu_getBeastOutGateAnimScriptTablePtr_813C4C8(void) {
    R1 = (u32)(uintptr_t)beast_out_gate_anim_script_table();
    RETURN_TO_CALLER();
}

/* ── battleItems_countByType_813C584 ── */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_sub_813C584(u8 *addr, u32 size) {
    zero_fill_bytes_ZeroFillByByte(addr, size);
}

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_check_key_item(u32 item_id) {
    return check_key_item_CheckKeyItem(item_id, &eToolkit).r0;
}

u8 *get_indexed_data_table_getIndexedDataTable_813B9E0(u32 index);
/* generated wrapper: getIndexedDataTable_813B9E0 calls its typed function get_indexed_data_table_getIndexedDataTable_813B9E0 directly (C values, no guest registers) */
static inline u8 *call_get_indexed_data_table(u32 index) {
    return get_indexed_data_table_getIndexedDataTable_813B9E0(index);
}

u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline u32 call_lookup_battle_item(u32 col, u32 row) {
    return read_item_flag_byte(col, row);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
/* generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC calls its typed function toolkit_unk2004190_entry_ptr directly (C values, no guest registers) */
static inline u32 call_get_item_entry_ptr(u32 item_id) {
    return toolkit_unk2004190_entry_ptr(item_id).entry_ptr;
}

u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_resolve_item_object(u32 item_index) {
    return battle_object_slot_address(item_index);
}

#define ITEM_BUFFER_SIZE   0x31
#define GRID_DIMENSION     7
#define GRID_ROW_STRIDE    15
#define GRID_BASE_ROW      5
#define GRID_BASE_COL      5
#define KEY_ITEM_ID        0x71
#define SLOT_TYPE_MATCH    3

/*
 * Gather battle-network items from a 7x7 grid, sort them by ID,
 * and increment per-type counts in the caller-supplied array.
 *
 * count_array: pointer to a byte-per-type tally array (r0 on entry).
 */
void gather_and_count_items(u8 *count_array) {
    /* Clear the two scratch buffers */
    call_zero_fill_sub_813C584(byte_2006D68, ITEM_BUFFER_SIZE);
    call_zero_fill_sub_813C584(byte_2006DA0, ITEM_BUFFER_SIZE);

    /*
     * Scan the 7x7 item grid.  Each cell whose type byte equals 3
     * contributes a battle-item entry (if one exists).
     */
    int found_count = 0;
    for (int row = 0; row < GRID_DIMENSION; row++) {
        for (int col = 0; col < GRID_DIMENSION; col++) {
            u32 key_status = call_check_key_item(KEY_ITEM_ID);
            u8 *table      = call_get_indexed_data_table(key_status);
            u32 offset     = (row + GRID_BASE_ROW) * GRID_ROW_STRIDE
                           + (u32)(col + GRID_BASE_COL);
            if (table[offset] == SLOT_TYPE_MATCH) {
                u32 entry = call_lookup_battle_item(col, row);
                if (entry != 0) {
                    byte_2006D68[found_count] = entry;
                    found_count++;
                }
            }
        }
    }

    /*
     * Stable counting-sort: for each possible ID value 1..48,
     * copy the first matching entry from buffer1 into buffer2.
     */
    int sorted_count = 0;
    for (int target = 1; target < ITEM_BUFFER_SIZE; target++) {
        for (int i = 0; i < ITEM_BUFFER_SIZE; i++) {
            if (byte_2006D68[i] == (u8)target) {
                byte_2006DA0[sorted_count] = target;
                sorted_count++;
                break;
            }
        }
    }

    /*
     * Walk the sorted list until the first zero sentinel.  For each item,
     * resolve its object, read the type field (offset 4), and increment
     * count_array[type].
     */
    for (int i = 0; byte_2006DA0[i] != 0; i++) {
        u32 entry_ptr  = call_get_item_entry_ptr((u32)byte_2006DA0[i] - 1);
        u16 item_index = LD16(entry_ptr);
        u32 object     = call_resolve_item_object(item_index);
        u8 type_field  = LD8(object + 4);
        count_array[type_field] = (u32)count_array[type_field] + 1;
    }
}

/* battleItems_countByType_813C584(r0 = count_array) -> r2, r3 */
Next battleItems_countByType_813C584(void) {
    gather_and_count_items(G(u8, R0));
    R2 = A_byte_2006DA0;
    RETURN_TO_CALLER();
}

/* ── beastAi_getAttackTypeAffinity_813C624 ── */
/* Number of columns (bytes) in each row of the affinity table. */
enum { AFFINITY_TABLE_COLUMNS = 7 };

/* Affinity table: 8 rows of 7 bytes, one row per attack type, one byte per column. */
u8 attack_type_affinity(u32 row, u32 column) {
    u32 index = row * AFFINITY_TABLE_COLUMNS + column;
    return byte_813C640[index];
}

/* beastAi_getAttackTypeAffinity_813C624(r1 = column, r2 = row) -> r1 = affinity byte.
 * r0 and r2 are left unchanged (the original pushes and pops them). */
Next beastAi_getAttackTypeAffinity_813C624(void) {
    R1 = attack_type_affinity(R2, R1);
    RETURN_TO_CALLER();
}

/* ── battle_naviStatsClearHalfword_813C678 ── */
/* Clears the halfword that the toolkit's Unk2004334 pointer refers to.
 * The pointer is loaded from the toolkit struct at `toolkit`; nothing is returned. */
void clear_toolkit_unk2004334_halfword(Toolkit *toolkit) {
    u16 *target = G(u16, toolkit->Unk2004334_Ptr);
    *target = 0;
}

/* battle_naviStatsClearHalfword_813C678(r10 = toolkit) -> no outputs */
Next battle_naviStatsClearHalfword_813C678(void) {
    clear_toolkit_unk2004334_halfword(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── applyNavicustPrograms_813C684 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_ZeroFillByByte_result;
/* register form: generated wrapper: ZeroFillByByte has no typed C interface yet */
static inline call_ZeroFillByByte_result call_ZeroFillByByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByByte);
    return (call_ZeroFillByByte_result){ R1, R2 };
}

u8 *work_area_ptr_2006CF8(void);
/* generated wrapper: getWorkAreaPtr_2006CF8_813BD0C calls its typed function work_area_ptr_2006CF8 directly (C values, no guest registers) */
static inline u8 *call_getWorkAreaPtr_2006CF8_813BD0C(void) {
    return work_area_ptr_2006CF8();
}

typedef struct { u16 *r0; u32 r2; } call_toolkit_getUnk2004190EntryPtr_813B9FC_result;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result call_toolkit_getUnk2004190EntryPtr_813B9FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result){ G(u16, R0), R2 };
}

typedef struct { u8 *r0; u32 r2; } call_battleObject_getByIndex_813B780_result;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result call_battleObject_getByIndex_813B780(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result){ G(u8, R0), R2 };
}

u32 navicust_program_table_address(void);
/* generated wrapper: battle_loadNavicustProgramTable_813BD10 calls its typed function navicust_program_table_address directly (C values, no guest registers) */
static inline u8 *call_battle_loadNavicustProgramTable_813BD10(void) {
    return G(u8, navicust_program_table_address());
}

u8 *work_area_address(void);
/* generated wrapper: getWorkAreaPtr_2006CC0_813BD14 calls its typed function work_area_address directly (C values, no guest registers) */
static inline u8 *call_getWorkAreaPtr_2006CC0_813BD14(void) {
    return work_area_address();
}

void set_stat42_to_stat3e_plus_counter(Toolkit *toolkit);
/* generated wrapper: petnavi_setStat42ToStat3EPlusCounter_803CED4 calls its typed function set_stat42_to_stat3e_plus_counter directly (C values, no guest registers) */
static inline void call_petnavi_setStat42ToStat3EPlusCounter_803CED4(void) {
    set_stat42_to_stat3e_plus_counter(G(Toolkit, A_eToolkit));
}

void check_chip_vs_navi_stat(Toolkit *toolkit);
/* generated wrapper: battle_clearIncompatibleChipSlot_813CEA0 calls its typed function check_chip_vs_navi_stat directly (C values, no guest registers) */
static inline void call_battle_clearIncompatibleChipSlot_813CEA0(void) {
    check_chip_vs_navi_stat(G(Toolkit, A_eToolkit));
}

/* applyNavicustPrograms_813C684: 0813C684-0813C808 THUMB, bn6f asm37_0.s:2203
 * Clears the active-kind table, runs the work-area list, the battle program list
 * and the second work-area list, then runs the stat and chip-slot fixups. */

#define ACTIVE_KIND_TABLE   A_byte_2006DD8   /* 8 slots: kind of each program now active */
#define ACTIVE_KIND_SLOTS   8
#define NAVICUST_LIST_SIZE  0x31             /* entries walked by the list passes */

/* Calls the handler at a Thumb code address (the original's mov lr, pc; bx r1).
 * r0 = jump-table offset, r1 = handler, r4 = program ID, r6 = slot, r7 = list base. */
static void invoke_navicust_program(u32 handler, u32 program_id, u32 slot, u32 base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = program_id & ~3u;
    R1 = handler;
    R4 = program_id;
    R6 = slot;
    R7 = base;
    GUEST_CALL_ADDR(handler);
}

/* Program ID for a 1-based kind stored in a list (0 if the entry is empty). */
static u32 program_id_for_kind(u32 kind) {
    u16 *entry = call_toolkit_getUnk2004190EntryPtr_813B9FC(kind - 1).r0;
    return *entry;
}

/* Runs the handler of the program with this ID for the given list slot. */
static void run_program(u32 program_id, u32 slot, u32 base) {
    u32 handler = navicust_jt_NCPs[((program_id & ~3u)) / sizeof(*navicust_jt_NCPs)];
    invoke_navicust_program(handler, program_id, slot, base);
}

/* True if `kind` already appears in the active table after `slot`. */
static bool kind_listed_after(u32 kind, u32 slot) {
    for (u32 j = slot + 1; j < ACTIVE_KIND_SLOTS; j++) {
        if (byte_2006DD8[j] == kind)
            return true;
    }
    return false;
}

/* First pass: walks slots 6..0. Records each active program's kind in the active
 * table, and skips the handler if that kind is already listed in a later slot. */
static void apply_first_pass(u8 *base) {
    for (s32 slot = 6; slot >= 0; slot--) {
        u32 kind = base[slot];
        if (kind == 0)
            continue;
        u32 program_id = program_id_for_kind(kind);
        if (program_id == 0)
            continue;
        u8 *object = call_battleObject_getByIndex_813B780(program_id).r0;
        u32 object_kind = *object;
        if (object_kind != 0) {
            byte_2006DD8[slot] = object_kind;
            if (kind_listed_after(object_kind, slot))
                continue;
        }
        run_program(program_id, slot, (u32)(uintptr_t)base);
    }
}

/* Second and third passes: run every listed program with a nonzero entry, slots 0..48. */
static void apply_list_pass(u8 *base) {
    for (u32 slot = 0; slot < NAVICUST_LIST_SIZE; slot++) {
        u32 kind = base[slot];
        if (kind == 0)
            continue;
        u32 program_id = program_id_for_kind(kind);
        if (program_id == 0)
            continue;
        run_program(program_id, slot, (u32)(uintptr_t)base);
    }
}

static void apply_navicust_programs(void) {
    call_ZeroFillByByte(ACTIVE_KIND_TABLE, ACTIVE_KIND_SLOTS);
    apply_first_pass(call_getWorkAreaPtr_2006CF8_813BD0C());
    apply_list_pass(call_battle_loadNavicustProgramTable_813BD10());
    apply_list_pass(call_getWorkAreaPtr_2006CC0_813BD14());
    call_petnavi_setStat42ToStat3EPlusCounter_803CED4();
    call_battle_clearIncompatibleChipSlot_813CEA0();
}

Next applyNavicustPrograms_813C684(void) {
    /* The original pops r4-r7 on return, so restore their entry values afterwards. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    apply_navicust_programs();
    R4 = entry_r4; R5 = entry_r5; R6 = entry_r6; R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_doNothingProgramHandler_813C808 ── */
/* Empty stub in the original game: does nothing. */
static void do_nothing_813C808(void) {
}

/* navicust_doNothingProgramHandler_813C808() */
Next navicust_doNothingProgramHandler_813C808(void) {
    do_nothing_813C808();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SuperArmor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_SuperArmor;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_SuperArmor call_SetCurPETNaviStatsByte_navicust_NCP_SuperArmor(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_SuperArmor){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte that turns on Super Armor (no flinching when hit). */
enum { NAVI_STAT_SUPER_ARMOR = 0x23 };

/* NaviCust program "SuperArmor": enable Super Armor in the current PET navi's stats. */
void apply_super_armor_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_SuperArmor(0, NAVI_STAT_SUPER_ARMOR, 1);
}

Next navicust_NCP_SuperArmor(void) {
    apply_super_armor_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Custom1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, aux; } call_GetCurPETNaviStatsByte_result_navicust_NCP_Custom1;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_Custom1 call_GetCurPETNaviStatsByte_navicust_NCP_Custom1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_Custom1){ R0, R3 };
}

typedef struct { u32 result_a, result_b, result_c, result_d; bool zero, negative, carry, overflow; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Custom1;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Custom1 call_SetCurPETNaviStatsByte_navicust_NCP_Custom1(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Custom1){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CUSTOM1_STAT = 0xA,       /* navi stat raised by the Custom+1 program */
    CUSTOM1_STAT_MAX = 8
};

/* NaviCust "Custom +1": raise the current navi's Custom stat by one, capped at 8. */
void apply_custom1_program(void) {
    s32 custom = call_GetCurPETNaviStatsByte_navicust_NCP_Custom1(0, CUSTOM1_STAT).value + 1;

    if (custom > CUSTOM1_STAT_MAX)
        custom = CUSTOM1_STAT_MAX;

    call_SetCurPETNaviStatsByte_navicust_NCP_Custom1(0, CUSTOM1_STAT, custom);
}

/* navicust_NCP_Custom1(): the result values and flags are left as SetCurPETNaviStatsByte returns them */
Next navicust_NCP_Custom1(void) {
    apply_custom1_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Custom2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result_navicust_NCP_Custom2;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_Custom2 call_GetCurPETNaviStatsByte_navicust_NCP_Custom2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_Custom2){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Custom2;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Custom2 call_SetCurPETNaviStatsByte_navicust_NCP_Custom2(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Custom2){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Raises NCP custom slot 2 by 2, capped at 8.
 * The Get/Set wrappers leave r0-r3, flags and lr as the callees do, so this writes nothing back. */
void navicust_NCP_Custom2_update(void) {
    u32 current = call_GetCurPETNaviStatsByte_navicust_NCP_Custom2(0, 0xA).r0;
    u32 next = current + 2;
    if ((s32)next > 8)
        next = 8;
    call_SetCurPETNaviStatsByte_navicust_NCP_Custom2(0, 0xA, next);
}

/* navicust_NCP_Custom2(void) at 0x0813C838: no register results; flags and lr come from the last callee. */
Next navicust_NCP_Custom2(void) {
    navicust_NCP_Custom2_update();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_MegFldr1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, scratch; } call_GetCurPETNaviStatsByte_result_navicust_NCP_MegFldr1;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_MegFldr1 call_GetCurPETNaviStatsByte_navicust_NCP_MegFldr1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_MegFldr1){ R0, R3 };
}

typedef struct { u32 arg0, arg1, arg2, scratch; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_MegFldr1;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_MegFldr1 call_SetCurPETNaviStatsByte_navicust_NCP_MegFldr1(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_MegFldr1){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    MEG_FOLDER_STAT = 0xB,    /* navi stat: number of MegaChips the folder may hold */
    MEG_FOLDER_STAT_MAX = 10
};

/* NaviCust program MegFldr1: raise the current navi's MegaChip folder limit by one,
 * capped at 10. */
void apply_meg_folder_1(void) {
    s32 limit = call_GetCurPETNaviStatsByte_navicust_NCP_MegFldr1(0, MEG_FOLDER_STAT).value + 1;

    if (limit > MEG_FOLDER_STAT_MAX)
        limit = MEG_FOLDER_STAT_MAX;

    call_SetCurPETNaviStatsByte_navicust_NCP_MegFldr1(0, MEG_FOLDER_STAT, limit);
}

/* navicust_NCP_MegFldr1(): the result registers and flags are left as SetCurPETNaviStatsByte returns them */
Next navicust_NCP_MegFldr1(void) {
    apply_meg_folder_1();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_MegFldr2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value; u32 extra_output; } call_GetCurPETNaviStatsByte_result_navicust_NCP_MegFldr2;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_MegFldr2 call_GetCurPETNaviStatsByte_navicust_NCP_MegFldr2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_MegFldr2){ R0, R3 };
}

typedef struct { u32 result0, result1, result2, result3; bool zero, negative, carry, overflow; } call_SetCurPETNaviStatsByte_result_navicust_NCP_MegFldr2;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_MegFldr2 call_SetCurPETNaviStatsByte_navicust_NCP_MegFldr2(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_MegFldr2){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    NAVI_STAT_MEGA_FOLDER_LIMIT = 0x0B, /* stat byte raised by the MegFldr2 program */
    MEGFLDR2_BONUS = 2,
    MEGA_FOLDER_LIMIT_MAX = 10
};

/* NaviCust program MegFldr2: raise the current Navi's Mega Chip folder limit
 * by 2, capped at 10. */
void apply_megfldr2(void) {
    s32 limit = call_GetCurPETNaviStatsByte_navicust_NCP_MegFldr2(0, NAVI_STAT_MEGA_FOLDER_LIMIT).value + MEGFLDR2_BONUS;

    if (limit > MEGA_FOLDER_LIMIT_MAX)
        limit = MEGA_FOLDER_LIMIT_MAX;

    call_SetCurPETNaviStatsByte_navicust_NCP_MegFldr2(0, NAVI_STAT_MEGA_FOLDER_LIMIT, limit);
}

/* navicust_NCP_MegFldr2() -> r0-r3 and flags as left by SetCurPETNaviStatsByte */
Next navicust_NCP_MegFldr2(void) {
    apply_megfldr2();
    RETURN_TO_CALLER();
}

/* ── navicust_GigFldr1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 stat_value; u32 aux; } call_GetCurPETNaviStatsByte_result_navicust_GigFldr1;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_GigFldr1 call_GetCurPETNaviStatsByte_navicust_GigFldr1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_GigFldr1){ R0, R3 };
}

typedef struct { u32 out0, out1, out2, out3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_GigFldr1;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_GigFldr1 call_SetCurPETNaviStatsByte_navicust_GigFldr1(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_GigFldr1){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* NaviStats byte that the GigFldr1 program raises: the folder's Giga chip limit */
enum {
    GIGFLDR1_STAT_GIGA_LIMIT = 0xC,
    GIGFLDR1_GIGA_LIMIT_MAX = 10
};

/* NaviCust program GigFldr1: allow one more Giga chip in the folder, capped at 10.
 * The registers and flags left for the caller are those of the final stat write. */
static void apply_gig_folder1(void) {
    s32 limit = call_GetCurPETNaviStatsByte_navicust_GigFldr1(0, GIGFLDR1_STAT_GIGA_LIMIT).stat_value + 1;

    if (limit > GIGFLDR1_GIGA_LIMIT_MAX)
        limit = GIGFLDR1_GIGA_LIMIT_MAX;

    call_SetCurPETNaviStatsByte_navicust_GigFldr1(0, GIGFLDR1_STAT_GIGA_LIMIT, limit);
}

/* navicust_GigFldr1() */
Next navicust_GigFldr1(void) {
    apply_gig_folder1();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FstBarr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_FstBarr(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Arguments to SetCurPETNaviStatsByte for the First Barrier program */
enum {
    FSTBARR_SET_STATS_ARG0 = 0, /* first argument of the stat setter */
    FSTBARR_STAT_OFFSET    = 6, /* navi stat byte that this program turns on */
    FSTBARR_STAT_ENABLED   = 1
};

/* NaviCust "FstBarr" program: flag the current navi as having First Barrier. */
static void apply_first_barrier_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_FstBarr(FSTBARR_SET_STATS_ARG0, FSTBARR_STAT_OFFSET, FSTBARR_STAT_ENABLED);
}

Next navicust_NCP_FstBarr(void) {
    apply_first_barrier_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Shield ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Shield;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Shield call_SetCurPETNaviStatsByte_navicust_NCP_Shield(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Shield){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SHIELD_NAVI = 0,             /* first argument of SetCurPETNaviStatsByte */
    SHIELD_NAVI_STAT = 7,        /* navi stat field the Shield program overrides */
    SHIELD_NAVI_STAT_VALUE = 0x3B /* value that selects the Shield ability */
};

/* NaviCust "Shield" program: store the Shield ability in the current PET navi's stats. */
static void apply_shield_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Shield(SHIELD_NAVI, SHIELD_NAVI_STAT, SHIELD_NAVI_STAT_VALUE);
}

/* navicust_NCP_Shield(): r0-r3 and flags are left as SetCurPETNaviStatsByte returns them. */
Next navicust_NCP_Shield(void) {
    apply_shield_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Reflect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Reflect;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Reflect call_SetCurPETNaviStatsByte_navicust_NCP_Reflect(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Reflect){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* NaviCust "Reflect" program: arguments it passes to SetCurPETNaviStatsByte. */
enum {
    REFLECT_FIRST_ARG  = 0,
    REFLECT_STAT_FIELD = 7,    /* navi stat byte the program changes */
    REFLECT_STAT_VALUE = 0x8B  /* value that grants Reflect */
};

/* Apply the Reflect program to the current PET navi's stats. */
static void apply_reflect_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Reflect(REFLECT_FIRST_ARG, REFLECT_STAT_FIELD, REFLECT_STAT_VALUE);
}

/* navicust_NCP_Reflect() -> r0-r3 and flags as SetCurPETNaviStatsByte leaves them */
Next navicust_NCP_Reflect(void) {
    apply_reflect_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AntiDmg ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_AntiDmg;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_AntiDmg call_SetCurPETNaviStatsByte_navicust_NCP_AntiDmg(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_AntiDmg){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Arguments the AntiDmg NaviCust program passes to SetCurPETNaviStatsByte. */
enum {
    ANTI_DMG_STATS_ARG0  = 0,
    ANTI_DMG_STATS_FIELD = 0x07,
    ANTI_DMG_STATS_VALUE = 0x3D
};

/* Apply the AntiDmg NaviCust program: set navi stats byte 0x07 to 0x3D. */
static void apply_anti_dmg_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_AntiDmg(ANTI_DMG_STATS_ARG0, ANTI_DMG_STATS_FIELD,
                                ANTI_DMG_STATS_VALUE);
}

/* navicust_NCP_AntiDmg() -> r0-r3 and flags as SetCurPETNaviStatsByte leaves them */
Next navicust_NCP_AntiDmg(void) {
    apply_anti_dmg_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FlotShoe ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Field names are assumed from the call sites: `status` is the value the
 * game returns, and the other fields are the wrapper's remaining outputs. */
typedef struct { u32 status, stat_offset, stat_value, scratch; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_FlotShoe;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_FlotShoe call_SetCurPETNaviStatsByte_navicust_NCP_FlotShoe(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_FlotShoe){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* NaviCust program "FlotShoe": give the current PET navi the Float Shoes ability
 * (its FloatShoes stat byte is set to 1).
 * SetCurPETNaviStatsByte takes the byte's offset inside NaviStats, so the offset
 * comes from the struct member rather than a named constant. */
void install_float_shoes(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_FlotShoe(0, __builtin_offsetof(struct NaviStats, FloatShoes), 1);
}

/* navicust_NCP_FlotShoe() -> r0-r3 and flags as SetCurPETNaviStatsByte leaves them */
Next navicust_NCP_FlotShoe(void) {
    install_float_shoes();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AirShoes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* SetCurPETNaviStatsByte's results: the navi record pointer it leaves behind, the byte offset and value it wrote, and a scratch register. Callers here ignore them. */
typedef struct { u32 navi_stats_ptr, stored_offset, stored_value, scratch; bool zero, negative, carry, overflow; } call_SetCurPETNaviStatsByte_result_navicust_NCP_AirShoes;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_AirShoes call_SetCurPETNaviStatsByte_navicust_NCP_AirShoes(u32 navi_select, u32 field_offset, u32 value) {
    R0 = navi_select;
    R1 = field_offset;
    R2 = value;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_AirShoes){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* NaviCust program "AirShoes": give the current PET Navi the Air Shoes ability. */
void install_air_shoes(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_AirShoes(0, offsetof(NaviStats, AirShoes), 1);
}

/* navicust_NCP_AirShoes(); the callee's results and flags are left as SetCurPETNaviStatsByte returns them */
Next navicust_NCP_AirShoes(void) {
    install_air_shoes();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_UnderSht ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, out1, out2, out3; bool zero, negative, carry, overflow; } call_SetCurPETNaviStatsByte_result_navicust_NCP_UnderSht;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_UnderSht call_SetCurPETNaviStatsByte_navicust_NCP_UnderSht(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_UnderSht){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* set_under_shirt_navi_stat: sets the under-shirt byte in the stat record of the
 * currently selected navi to 1. The callee takes the byte offset of the field
 * within the record, so the offset comes from the struct type. The callee's
 * result registers and flags are left as they are, as in the original. */
void set_under_shirt_navi_stat(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_UnderSht(0, offsetof(struct NaviStats, UnderShirt), 1);
}

/* navicust_NCP_UnderSht: thin adapter, returns to the caller. */
Next navicust_NCP_UnderSht(void) {
    set_under_shirt_navi_stat();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChpShufl ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_ChpShufl;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_ChpShufl call_SetCurPETNaviStatsByte_navicust_NCP_ChpShufl(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_ChpShufl){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte that records whether the ChpShufl NaviCust program is installed. */
#define NAVI_STAT_CHIP_SHUFFLE 0x60

/* ChpShufl NaviCust program: enable chip shuffle for the current PET navi. */
static void apply_ncp_chip_shuffle(void) {
    /* first argument is 0, as in the original */
    call_SetCurPETNaviStatsByte_navicust_NCP_ChpShufl(0, NAVI_STAT_CHIP_SHUFFLE, 1);
}

/* navicust_NCP_ChpShufl() -> r0-r3 and flags as left by SetCurPETNaviStatsByte */
Next navicust_NCP_ChpShufl(void) {
    apply_ncp_chip_shuffle();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_NumbrOpn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_NumbrOpn;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_NumbrOpn call_SetCurPETNaviStatsByte_navicust_NCP_NumbrOpn(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_NumbrOpn){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stat byte set by the NumbrOpn (Number Open) NaviCust program. */
#define NAVI_STAT_NUMBER_OPEN 0x61

/* Install the NumbrOpn NaviCust program: switch its stat on for the current PET Navi. */
static void apply_numbr_opn(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_NumbrOpn(0, NAVI_STAT_NUMBER_OPEN, 1);
}

/* navicust_NCP_NumbrOpn() -> r0-r3 and flags as left by SetCurPETNaviStatsByte */
Next navicust_NCP_NumbrOpn(void) {
    apply_numbr_opn();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SneakRun ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_SneakRun;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_SneakRun call_SetCurPETNaviStatsByte_navicust_NCP_SneakRun(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_SneakRun){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte switched on by the SneakRun NaviCust program. */
#define NAVI_STAT_SNEAK_RUN 0x1E

/* NaviCust program "SneakRun": enable its flag in the current PET navi's stats. */
static void apply_sneak_run_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_SneakRun(0, NAVI_STAT_SNEAK_RUN, 1);
}

/* r0-r3 and the flags are left as SetCurPETNaviStatsByte returns them. */
Next navicust_NCP_SneakRun(void) {
    apply_sneak_run_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_OilBody ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_OilBody(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

enum {
    NAVI_STATS_OIL_BODY_BYTE_OFFSET = 0x27, /* NaviStats byte written by the OilBody program */
    NAVI_STATS_OIL_BODY_VALUE = 2,          /* value written into that byte */
};

/* NaviCust program "OilBody": sets byte 0x27 of the current PET Navi's stats to 2. */
static void apply_oil_body(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_OilBody(0, NAVI_STATS_OIL_BODY_BYTE_OFFSET, NAVI_STATS_OIL_BODY_VALUE);
}

Next navicust_NCP_OilBody(void) {
    apply_oil_body();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Fish ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Fish(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

enum {
    FISH_STAT_OFFSET = 0x27,  /* navi stats byte that the Fish program sets */
    FISH_STAT_VALUE  = 4
};

/* NaviCust "Fish" program: set its byte in the current PET navi's stats.
 * The first argument of SetCurPETNaviStatsByte is passed as 0, as in the original. */
static void apply_ncp_fish(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Fish(0, FISH_STAT_OFFSET, FISH_STAT_VALUE);
}

Next navicust_NCP_Fish(void) {
    apply_ncp_fish();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Battery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Byte offset of the navi stat changed by this NaviCust program, and the value it is set to. */
enum {
    NCP_BATTERY_STAT_OFFSET = 0x27,   /* offset of the stat byte in the NaviStats record */
    NCP_BATTERY_STAT_VALUE = 8,       /* new value of that stat byte */
};

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Battery(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Sets the NCP battery navicust stats: the stat byte at NCP_BATTERY_STAT_OFFSET
 * of the currently selected navi is set to NCP_BATTERY_STAT_VALUE. */
static void set_ncp_battery_stats(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Battery(0, NCP_BATTERY_STAT_OFFSET, NCP_BATTERY_STAT_VALUE);
}

/* navicust_NCP_Battery: no inputs or outputs. */
Next navicust_NCP_Battery(void) {
    set_ncp_battery_stats();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Jungle ── */
/* PET navi stat byte this NaviCust program sets, and the value it sets. */
enum {
    NAVI_STAT_JUNGLE_NCP_OFFSET = 0x27,
    NAVI_STAT_JUNGLE_NCP_VALUE = 0x10,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Jungle(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* navicust_NCP_Jungle: sets the jungle NaviCust stat byte of the selected navi
 * to its jungle value, with the first argument 0.
 * Takes no inputs and returns nothing; the original's r0-r3 are clobbered anyway. */
static void set_jungle_ncp_navi_stat(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Jungle(0, NAVI_STAT_JUNGLE_NCP_OFFSET, NAVI_STAT_JUNGLE_NCP_VALUE);
}

/* navicust_NCP_Jungle: no inputs, no outputs. */
Next navicust_NCP_Jungle(void) {
    set_jungle_ncp_navi_stat();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Collect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_navicust_NCP_Collect(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Collect(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Navi-stats record: the byte holding the NCP-collected flag, and the bit that marks it. */
enum {
    NAVI_STATS_NCP_FLAGS_OFFSET = 0x26,
    NAVI_STATS_NCP_COLLECTED_BIT = 0x02,
};

/* navicust_NCP_Collect: set the NCP-collected bit in the PET navi-stats byte, keeping the other bits. */
static void navicust_ncp_collect(void) {
    u32 stats =
        call_GetCurPETNaviStatsByte_navicust_NCP_Collect(0, NAVI_STATS_NCP_FLAGS_OFFSET);
    call_SetCurPETNaviStatsByte_navicust_NCP_Collect(0, NAVI_STATS_NCP_FLAGS_OFFSET,
        NAVI_STATS_NCP_COLLECTED_BIT | stats);
}

/* navicust_NCP_Collect has no register outputs and leaves the flags to its callee. */
Next navicust_NCP_Collect(void) {
    navicust_ncp_collect();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Millions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Millions(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviStats byte index for the NCP Millions flag. */
enum { NAVI_STAT_BYTE_NCP_MILLIONS = 0x33 };

/* Sets NaviStats byte NAVI_STAT_BYTE_NCP_MILLIONS of the navi selected in the PET to 1.
 * Returns nothing; the callee's results are discarded. */
static void set_navicust_ncp_millions(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Millions(0, NAVI_STAT_BYTE_NCP_MILLIONS, 1);
}

/* navicust_NCP_Millions: 0813C9B0, bn6f asm37_0.s:2696 (no register outputs) */
Next navicust_NCP_Millions(void) {
    set_navicust_ncp_millions();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Humor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Humor;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Humor call_SetCurPETNaviStatsByte_navicust_NCP_Humor(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Humor){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte switched on by the Humor program. */
enum {
    NCP_HUMOR_STAT_OFFSET = 0x25,
    NCP_HUMOR_ENABLED = 1
};

/* NaviCust program "Humor": turn on its flag in the current PET Navi's stats. */
static void apply_ncp_humor(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Humor(0, NCP_HUMOR_STAT_OFFSET, NCP_HUMOR_ENABLED);
}

/* navicust_NCP_Humor(): r0-r3 and flags are left as SetCurPETNaviStatsByte returns them. */
Next navicust_NCP_Humor(void) {
    apply_ncp_humor();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Poem ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Poem;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Poem call_SetCurPETNaviStatsByte_navicust_NCP_Poem(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Poem){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stat byte set by the Poem NaviCust program */
#define NAVI_STAT_POEM 0x5F

/* NaviCust program "Poem": turn on its flag in the current PET Navi's stats. */
static void apply_ncp_poem(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Poem(0, NAVI_STAT_POEM, 1);
}

/* navicust_NCP_Poem() -> r0-r3 and flags as left by SetCurPETNaviStatsByte */
Next navicust_NCP_Poem(void) {
    apply_ncp_poem();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SlipRunr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviCust program "SlipRunner": turn the program on in the current PET's
 * stats (SetCurPETNaviStatsByte(0, 0x35, 1)). r10 is untouched and flows
 * through to SetCurPETNaviStatsByte, which reads it as its hidden argument. */
enum {
    NAVI_STAT_SLIP_RUNNER_FLAG = 0x35   /* byte in the navi stats that enables SlipRunner */
};

static void ncp_slip_runr_apply(void) {
    call_SetCurPETNaviStatsByte(0, NAVI_STAT_SLIP_RUNNER_FLAG, 1);
}

/* inputs: r10 lr; outputs: -; clobbers: nz c v r0 r1 r2 r3 lr */
Next navicust_NCP_SlipRunr(void) {
    ncp_slip_runr_apply();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AutoHeal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_AutoHeal;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_AutoHeal call_SetCurPETNaviStatsByte_navicust_NCP_AutoHeal(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_AutoHeal){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte that the AutoHeal NaviCust program turns on */
enum {
    NAVI_STAT_AUTO_HEAL = 0x36
};

/* NaviCust program "AutoHeal": enable the AutoHeal ability in the current
 * PET Navi's stats. Registers and flags are left as the stat setter returns them. */
static void enable_auto_heal(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_AutoHeal(0, NAVI_STAT_AUTO_HEAL, 1);
}

Next navicust_NCP_AutoHeal(void) {
    enable_auto_heal();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_BustPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_BustPack;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_BustPack call_SetCurPETNaviStatsByte_navicust_NCP_BustPack(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_BustPack){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* BustPack: raise each NaviCust stat cap (ATK / DEF / SPD, slots 1-3) by 3,
 * clamped to a maximum of 4.  Operates on the current PET (index 0). */

/* register form: the Get/SetCurPETNaviStatsByte wrappers parameterise only r0
 * (PET index); the stat slot (r1) and new cap value (r2) must already be in
 * the guest register file before each call. */
static void bust_pack(void) {
    for (u32 slot = 1; slot <= 3; slot++) {
        R1 = slot;                                       /* register form: slot for Get */
        u32 stat = call_GetCurPETNaviStatsByte(0).r0;
        s32 value = (s32)(stat + 3);
        if (value > 4)
            value = 4;
        R1 = slot;                                       /* register form: slot for Set */
        R2 = (u32)value;                                 /* register form: new cap for Set */
        call_SetCurPETNaviStatsByte_navicust_NCP_BustPack(0);
    }
}

/* navicust_NCP_BustPack(r10, lr) -> void; clobbers r0-r3, flags, lr */
Next navicust_NCP_BustPack(void) {
    bust_pack();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_BodyPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_super_armor_program(void);
/* generated wrapper: navicust_NCP_SuperArmor calls its typed function apply_super_armor_program directly (C values, no guest registers) */
static inline void call_navicust_NCP_SuperArmor(void) {
    apply_super_armor_program();
}

void install_float_shoes(void);
/* generated wrapper: navicust_NCP_FlotShoe calls its typed function install_float_shoes directly (C values, no guest registers) */
static inline void call_navicust_NCP_FlotShoe(void) {
    install_float_shoes();
}

void install_air_shoes(void);
/* generated wrapper: navicust_NCP_AirShoes calls its typed function install_air_shoes directly (C values, no guest registers) */
static inline void call_navicust_NCP_AirShoes(void) {
    install_air_shoes();
}

void set_under_shirt_navi_stat(void);
/* generated wrapper: navicust_NCP_UnderSht calls its typed function set_under_shirt_navi_stat directly (C values, no guest registers) */
static inline void call_navicust_NCP_UnderSht(void) {
    set_under_shirt_navi_stat();
}

/* Body Pack: a NaviCust program that grants the effects of four others,
 * applied in this order: SuperArmor, FloatShoes, AirShoes and UnderShirt. */
static void apply_body_pack(void) {
    call_navicust_NCP_SuperArmor();
    call_navicust_NCP_FlotShoe();
    call_navicust_NCP_AirShoes();
    call_navicust_NCP_UnderSht();   /* its r0-r3 and flags are what the caller sees */
}

/* navicust_NCP_BodyPack(r10 = toolkit) */
Next navicust_NCP_BodyPack(void) {
    apply_body_pack();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FldrPak1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_meg_folder_1(void);
/* generated wrapper: navicust_NCP_MegFldr1 calls its typed function apply_meg_folder_1 directly (C values, no guest registers) */
static inline void call_navicust_NCP_MegFldr1(void) {
    apply_meg_folder_1();
}

void apply_custom1_program(void);
/* generated wrapper: navicust_NCP_Custom1 calls its typed function apply_custom1_program directly (C values, no guest registers) */
static inline void call_navicust_NCP_Custom1(void) {
    apply_custom1_program();
}

/* NaviCust program "FldrPak1": a bundle that grants the effects of
 * MegFldr1 followed by Custom1. */
static void apply_fldr_pak1(void) {
    call_navicust_NCP_MegFldr1();
    call_navicust_NCP_Custom1();
}

/* navicust_NCP_FldrPak1(r10 = toolkit); r0-r3 and flags are left as Custom1 leaves them */
Next navicust_NCP_FldrPak1(void) {
    apply_fldr_pak1();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FldrPak2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_megfldr2(void);
/* generated wrapper: navicust_NCP_MegFldr2 calls its typed function apply_megfldr2 directly (C values, no guest registers) */
static inline void call_navicust_NCP_MegFldr2(void) {
    apply_megfldr2();
}

void navicust_NCP_Custom2_update(void);
/* generated wrapper: navicust_NCP_Custom2 calls its typed function navicust_NCP_Custom2_update directly (C values, no guest registers) */
static inline void call_navicust_NCP_Custom2(void) {
    navicust_NCP_Custom2_update();
}

/* NaviCust program "FldrPak2": a bundle that applies the MegaFolder 2 effect,
 * then the Custom 2 effect. Registers and flags are left as Custom 2 leaves them. */
static void apply_fldr_pak2(void) {
    call_navicust_NCP_MegFldr2();
    call_navicust_NCP_Custom2();
}

Next navicust_NCP_FldrPak2(void) {
    apply_fldr_pak2();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_BugStop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_BugStop;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_BugStop call_SetCurPETNaviStatsByte_navicust_NCP_BugStop(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_BugStop){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* NaviCust program "BugStop": set byte 0x1F of the current PET navi's stats to 1. */
enum {
    NAVI_STAT_BUG_STOP = 0x1F
};

static void apply_bug_stop_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_BugStop(0, NAVI_STAT_BUG_STOP, 1);
}

/* navicust_NCP_BugStop(): r0-r3 and the flags are left as SetCurPETNaviStatsByte sets them. */
Next navicust_NCP_BugStop(void) {
    apply_bug_stop_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Rush ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 stat_byte; } call_GetCurPETNaviStatsByte_result_navicust_NCP_Rush;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_Rush call_GetCurPETNaviStatsByte_navicust_NCP_Rush(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_Rush){ R0 };
}

typedef struct { u32 result_a, result_b, result_c, result_d; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Rush;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Rush call_SetCurPETNaviStatsByte_navicust_NCP_Rush(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Rush){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte 0x0D holds the support-program flags; bit 0 is set by the Rush NaviCust part. */
enum {
    NCP_STATS_NAVI = 0,
    NCP_STAT_SUPPORT_FLAGS = 0x0D,
    NCP_SUPPORT_RUSH = 0x01
};

/* NaviCust part "Rush": turn on Rush support in the current PET's navi stats. */
static void enable_rush_support(void) {
    u32 support_flags = call_GetCurPETNaviStatsByte_navicust_NCP_Rush(NCP_STATS_NAVI, NCP_STAT_SUPPORT_FLAGS).stat_byte;

    call_SetCurPETNaviStatsByte_navicust_NCP_Rush(NCP_STATS_NAVI, NCP_STAT_SUPPORT_FLAGS,
                                support_flags | NCP_SUPPORT_RUSH);
}

/* navicust_NCP_Rush(): r0-r3 and the flags are left as SetCurPETNaviStatsByte leaves them. */
Next navicust_NCP_Rush(void) {
    enable_rush_support();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Beat ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 programs_byte; } call_GetCurPETNaviStatsByte_result_navicust_NCP_Beat;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_Beat call_GetCurPETNaviStatsByte_navicust_NCP_Beat(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_Beat){ R0 };
}

/* The Set wrapper's result registers and flags; the caller does not use them. */
typedef struct { u32 first, second, third, fourth; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Beat;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Beat call_SetCurPETNaviStatsByte_navicust_NCP_Beat(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Beat){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte that the Beat NaviCust program marks, and Beat's bit in it. */
#define NAVI_STAT_SUPPORT_PROGRAMS 0x0D
#define SUPPORT_PROGRAM_BEAT       0x02

/* NaviCust "Beat" program: set Beat's bit in the current navi's stats,
 * keeping the other bits of that byte. */
static void apply_beat_program(void) {
    u32 programs = call_GetCurPETNaviStatsByte_navicust_NCP_Beat(0, NAVI_STAT_SUPPORT_PROGRAMS).programs_byte;

    call_SetCurPETNaviStatsByte_navicust_NCP_Beat(0, NAVI_STAT_SUPPORT_PROGRAMS,
                                programs | SUPPORT_PROGRAM_BEAT);
}

/* navicust_NCP_Beat(): the result registers and flags are left as SetCurPETNaviStatsByte returns them. */
Next navicust_NCP_Beat(void) {
    apply_beat_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Tango ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 stats_byte; } call_GetCurPETNaviStatsByte_result_navicust_NCP_Tango;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_Tango call_GetCurPETNaviStatsByte_navicust_NCP_Tango(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_Tango){ R0 };
}

typedef struct { u32 leftover_first, leftover_second, leftover_third, leftover_fourth; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_Tango;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_Tango call_SetCurPETNaviStatsByte_navicust_NCP_Tango(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_Tango){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte of the current navi's stats that holds NaviCust program flags, and Tango's bit in it. */
#define TANGO_STATS_BYTE 0x0D
#define TANGO_STATS_FLAG 0x04

/* NaviCust program "Tango": turn on its flag in the current PET navi's stats,
 * keeping the other bits of that byte. */
static void apply_tango_program(void) {
    u32 program_flags = call_GetCurPETNaviStatsByte_navicust_NCP_Tango(0, TANGO_STATS_BYTE).stats_byte;
    call_SetCurPETNaviStatsByte_navicust_NCP_Tango(0, TANGO_STATS_BYTE, program_flags | TANGO_STATS_FLAG);
}

/* navicust_NCP_Tango() -> registers and flags as left by SetCurPETNaviStatsByte */
Next navicust_NCP_Tango(void) {
    apply_tango_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AttackPlus1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Max Attack+1 NCP level: the NCP stops being upgraded at this value. */
enum { ATTACK_PLUS1_MAX_LEVEL = 4 };

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* navicust_NCP_AttackPlus1: raise the stored Attack+1 NCP level by one, capped at the max level.
 * Arguments (0, 1) select the same stat byte for both the read and the write. */
static void raise_attack_plus1_level(void) {
    u32 current_level = call_GetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(0, 1);
    u32 next_level = current_level + 1;
    if ((s32)next_level > ATTACK_PLUS1_MAX_LEVEL)
        next_level = ATTACK_PLUS1_MAX_LEVEL;
    call_SetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(0, 1, next_level);
}

/* navicust_NCP_AttackPlus1 (0813CADC): no register outputs; all of r0-r3 are clobbered. */
Next navicust_NCP_AttackPlus1(void) {
    raise_attack_plus1_level();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SpeedPlus1 ── */
/* NaviStats: the speed stat is byte 2 of the navi record; Speed Plus 1 stops at 4. */
enum {
    NAVI_SPEED_STAT_OFFSET = 2,
    NAVI_SPEED_STAT_CAP = 4,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 value;   /* the byte read from the navi record */
    u32 aux;     /* second result, not yet identified */
} call_GetCurPETNaviStatsByte_result_navicust_NCP_SpeedPlus1;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_SpeedPlus1 call_GetCurPETNaviStatsByte_navicust_NCP_SpeedPlus1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_SpeedPlus1){ R0, R3 };
}

typedef struct {
    u32 slot;          /* navi slot the write applied to */
    u32 field_offset;  /* byte offset within the navi record */
    u32 value;         /* value written */
    u32 aux;           /* second result, not yet identified */
    bool z, n, c, v;
} call_SetCurPETNaviStatsByte_result_navicust_NCP_SpeedPlus1;
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_SpeedPlus1(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Speed Plus 1 NCP: raise the current PET navi speed stat byte by one, capped at 4.
 * Slot 0 is the navi currently selected on the PET. */
static void apply_speed_plus_one(void) {
    u32 current_speed = call_GetCurPETNaviStatsByte_navicust_NCP_SpeedPlus1(0, NAVI_SPEED_STAT_OFFSET).value;
    u32 new_speed = current_speed + 1;
    if ((s32)new_speed > NAVI_SPEED_STAT_CAP)
        new_speed = NAVI_SPEED_STAT_CAP;
    call_SetCurPETNaviStatsByte_navicust_NCP_SpeedPlus1(0, NAVI_SPEED_STAT_OFFSET, new_speed);
}

/* navicust_NCP_SpeedPlus1: 0813CAF8-0813CB14 THUMB */
Next navicust_NCP_SpeedPlus1(void) {
    apply_speed_plus_one();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChargePlus1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, extra; } call_GetCurPETNaviStatsByte_result_navicust_NCP_ChargePlus1;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_navicust_NCP_ChargePlus1 call_GetCurPETNaviStatsByte_navicust_NCP_ChargePlus1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_navicust_NCP_ChargePlus1){ R0, R3 };
}

typedef struct { u32 value, extra1, extra2, extra3; bool zero, negative, carry, overflow; } call_SetCurPETNaviStatsByte_result_navicust_NCP_ChargePlus1;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_ChargePlus1 call_SetCurPETNaviStatsByte_navicust_NCP_ChargePlus1(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_ChargePlus1){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CHARGE_STAT_INDEX = 3,  /* navi stats byte raised by the Charge+1 program */
    CHARGE_STAT_MAX = 4
};

/* NaviCust "Charge +1": raise the current PET navi's Charge stat by one, up to 4.
 * The output registers and flags are whatever the final stat write leaves behind. */
static void apply_charge_plus_one(void) {
    s32 charge = call_GetCurPETNaviStatsByte_navicust_NCP_ChargePlus1(0, CHARGE_STAT_INDEX).value + 1;

    if (charge > CHARGE_STAT_MAX)
        charge = CHARGE_STAT_MAX;

    call_SetCurPETNaviStatsByte_navicust_NCP_ChargePlus1(0, CHARGE_STAT_INDEX, charge);
}

Next navicust_NCP_ChargePlus1(void) {
    apply_charge_plus_one();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AttckMAX ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_AttckMAX;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_AttckMAX call_SetCurPETNaviStatsByte_navicust_NCP_AttckMAX(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_AttckMAX){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    ATTCK_MAX_NAVI = 0,         /* navi stats entry 0 (MegaMan) */
    ATTCK_MAX_STAT_ATTACK = 1,  /* byte offset of the buster Attack stat */
    ATTCK_MAX_LEVEL = 4         /* highest stored Attack value */
};

/* NaviCust "AttckMAX" program: raise MegaMan's buster Attack to its maximum. */
static void apply_attack_max_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_AttckMAX(ATTCK_MAX_NAVI, ATTCK_MAX_STAT_ATTACK, ATTCK_MAX_LEVEL);
}

/* navicust_NCP_AttckMAX(): r0-r3 and flags are left as SetCurPETNaviStatsByte sets them */
Next navicust_NCP_AttckMAX(void) {
    apply_attack_max_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SpeedMAX ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_SpeedMAX;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_SpeedMAX call_SetCurPETNaviStatsByte_navicust_NCP_SpeedMAX(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_SpeedMAX){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte of the navi's stats that holds the Speed level, and the level SpeedMAX gives. */
#define NAVI_STAT_SPEED 2
#define NAVI_SPEED_MAX  4

/* NaviCust program "SpeedMAX": set the current PET navi's Speed to its maximum. */
static void apply_speed_max(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_SpeedMAX(0, NAVI_STAT_SPEED, NAVI_SPEED_MAX);
}

/* navicust_NCP_SpeedMAX() -> r0-r3 and flags as left by SetCurPETNaviStatsByte */
Next navicust_NCP_SpeedMAX(void) {
    apply_speed_max();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChargMAX ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_navicust_NCP_ChargMAX;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_navicust_NCP_ChargMAX call_SetCurPETNaviStatsByte_navicust_NCP_ChargMAX(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_navicust_NCP_ChargMAX){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* NaviCust "ChargeMAX" program values */
enum {
    CHARGMAX_STAT_ARG0 = 0,      /* first argument of SetCurPETNaviStatsByte, always 0 here */
    CHARGMAX_STAT_CHARGE = 3,    /* Navi stat byte: buster Charge level */
    CHARGMAX_CHARGE_LEVEL = 4    /* highest Charge level (zero-based) */
};

/* ChargeMAX program: max out the buster's Charge stat of the current PET Navi. */
static void apply_charge_max_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_ChargMAX(CHARGMAX_STAT_ARG0,
                                CHARGMAX_STAT_CHARGE,
                                CHARGMAX_CHARGE_LEVEL);
}

/* navicust_NCP_ChargMAX(): r0-r3 and flags are left as SetCurPETNaviStatsByte sets them */
Next navicust_NCP_ChargMAX(void) {
    apply_charge_max_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus50 ── */
#define HP_PLUS_50_AMOUNT 0x32

typedef struct {
    u16 *statsAddr;      /* NaviCust stats block that was updated */
    u32 oldHPBonus;     /* HP bonus before this program was applied */
    u32 newHPBonus;     /* untruncated sum; only the low halfword is stored */
} HPPlusResult;

/* NaviCust program "HP+50": add 50 to the HP bonus, the first halfword of the
 * stats block the toolkit points to. */
static HPPlusResult apply_hp_plus_50(void) {
    HPPlusResult result;

    result.statsAddr = G(u16, eToolkit.Unk2004334_Ptr);
    result.oldHPBonus = *result.statsAddr;
    result.newHPBonus = result.oldHPBonus + HP_PLUS_50_AMOUNT;
    *result.statsAddr = result.newHPBonus;
    return result;
}

/* navicust_NCP_HPPlus50: returns the stats block and the new HP bonus; the
 * flags come from the add. */
Next navicust_NCP_HPPlus50(void) {
    HPPlusResult result = apply_hp_plus_50();
    R0 = (u32)(uintptr_t)result.statsAddr;
    R1 = result.newHPBonus;
    SET_FLAGS_ADD(result.oldHPBonus, HP_PLUS_50_AMOUNT);
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus100 ── */
#define HP_PLUS_100_BONUS 100

/* Where the bonus was applied, and the value it held beforehand. */
struct HPBonusResult {
    u16 *bonusAddr;
    u32 oldBonus;
};

/* NaviCust "HP+100" program: raise the HP bonus halfword in the toolkit by 100. */
static struct HPBonusResult add_hp_plus_100(void) {
    struct HPBonusResult result;

    result.bonusAddr = G(u16, eToolkit.Unk2004334_Ptr);
    result.oldBonus = *result.bonusAddr;
    *result.bonusAddr = result.oldBonus + HP_PLUS_100_BONUS;
    return result;
}

/* navicust_NCP_HPPlus100 -> bonus address in the first output, new bonus (untruncated) in the second,
 * flags of the add. */
Next navicust_NCP_HPPlus100(void) {
    struct HPBonusResult result = add_hp_plus_100();
    R0 = (u32)(uintptr_t)result.bonusAddr;
    R1 = result.oldBonus + HP_PLUS_100_BONUS;
    SET_FLAGS_ADD(result.oldBonus, HP_PLUS_100_BONUS);
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus200 ── */
#define HP_PLUS_200_BONUS 200

typedef struct {
    u32 bonusAddr;
    u32 oldBonus;
} HPBonusUpdate;

/* Add the HP+200 program's bonus to the accumulated HP bonus. */
static HPBonusUpdate apply_hp_plus_200(u16 *bonus) {
    HPBonusUpdate update;

    update.bonusAddr = eToolkit.Unk2004334_Ptr;
    update.oldBonus = *bonus;
    *bonus = update.oldBonus + HP_PLUS_200_BONUS;
    return update;
}

Next navicust_NCP_HPPlus200(void) {
    /* pointer field Unk2004334_Ptr is still u32 */
    HPBonusUpdate update = apply_hp_plus_200(G(u16, eToolkit.Unk2004334_Ptr));
    R0 = update.bonusAddr;
    R1 = update.oldBonus + HP_PLUS_200_BONUS;
    SET_FLAGS_ADD(update.oldBonus, HP_PLUS_200_BONUS);
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus300 ── */
#define NCP_HP_PLUS_300_BONUS 0x12C

typedef struct {
    u16 *bonusAddr;   /* where the NaviCust HP bonus halfword lives */
    u32 oldBonus;    /* HP bonus before this program was applied */
} HPBonusUpdate_navicust_NCP_HPPlus300;

/* NaviCust program "HP+300": add 300 to the accumulated max HP bonus. */
static HPBonusUpdate_navicust_NCP_HPPlus300 add_hp_plus_300(void) {
    HPBonusUpdate_navicust_NCP_HPPlus300 update;

    update.bonusAddr = G(u16, eToolkit.Unk2004334_Ptr);
    update.oldBonus = *update.bonusAddr;
    *update.bonusAddr = update.oldBonus + NCP_HP_PLUS_300_BONUS;
    return update;
}

/* navicust_NCP_HPPlus300 (toolkit = A_eToolkit) -> bonus address, new bonus (untruncated),
 * amount added; flags from the addition */
Next navicust_NCP_HPPlus300(void) {
    HPBonusUpdate_navicust_NCP_HPPlus300 update = add_hp_plus_300();
    R0 = (u32)(uintptr_t)update.bonusAddr;
    R1 = update.oldBonus + NCP_HP_PLUS_300_BONUS;
    R2 = NCP_HP_PLUS_300_BONUS;
    SET_FLAGS_ADD(update.oldBonus, NCP_HP_PLUS_300_BONUS);
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus400 ── */
/* Navicust program "HP+400": add 400 to the current max-HP bonus.
 * The bonus lives in the halfword pointed to by the toolkit's Unk2004334 field (offset 0). */
static void ncp_add_hp_plus_400(void)
{
    u16 *bonusPtr = G(u16, eToolkit.Unk2004334_Ptr);
    u16 hpBonus  = *bonusPtr;

    hpBonus += 0x190;               /* +400 HP */
    *bonusPtr = hpBonus;
}

/* navicust_NCP_HPPlus400() -> nothing */
Next navicust_NCP_HPPlus400(void) {
    ncp_add_hp_plus_400();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus500 ── */
#define NCP_HPPLUS500_BONUS 500

typedef struct {
    u16 *statsAddr;   /* block holding the NaviCust HP bonus */
    u32 oldBonus;    /* HP bonus before this program */
    u32 newBonus;    /* untruncated sum; only the low 16 bits are stored */
} HPPlusResult_navicust_NCP_HPPlus500;

/* NaviCust program "HP+500": add 500 to the accumulated HP bonus. */
static HPPlusResult_navicust_NCP_HPPlus500 apply_hp_plus_500(void) {
    HPPlusResult_navicust_NCP_HPPlus500 result;

    result.statsAddr = G(u16, eToolkit.Unk2004334_Ptr);
    result.oldBonus = *result.statsAddr;
    result.newBonus = result.oldBonus + NCP_HPPLUS500_BONUS;
    *result.statsAddr = result.newBonus;
    return result;
}

/* navicust_NCP_HPPlus500 -> stats block, new bonus, the 500 bonus constant, flags from the old bonus + 500 */
Next navicust_NCP_HPPlus500(void) {
    HPPlusResult_navicust_NCP_HPPlus500 result = apply_hp_plus_500();
    R0 = (u32)(uintptr_t)result.statsAddr;
    R1 = result.newBonus;
    R2 = NCP_HPPLUS500_BONUS;
    SET_FLAGS_ADD(result.oldBonus, NCP_HPPLUS500_BONUS);
    RETURN_TO_CALLER();
}

/* ── pet_processPETNaviStatSlots_813CBCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate_pet_processPETNaviStatSlots_813CBCC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R3 };
}

/* register form: generated wrapper: checkCurPETNaviStats1FIsOne_813C490 has no typed C interface yet */
static inline u32 call_checkCurPETNaviStats1FIsOne_813C490(void) {
    GUEST_CALL(checkCurPETNaviStats1FIsOne_813C490);
    return R0;
}

typedef struct { u32 r2; } call_pet_zeroStatSlotBuffer_result;
/* register form: generated wrapper: pet_zeroStatSlotBuffer has no typed C interface yet */
static inline call_pet_zeroStatSlotBuffer_result call_pet_zeroStatSlotBuffer(void) {
    GUEST_CALL(pet_zeroStatSlotBuffer);
    return (call_pet_zeroStatSlotBuffer_result){ R2 };
}

/* register form: generated wrapper: getUnk200431cTableByteCapped3_813BF0C has no typed C interface yet */
static inline u32 call_getUnk200431cTableByteCapped3_813BF0C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getUnk200431cTableByteCapped3_813BF0C);
    return R0;
}

typedef struct { u32 r1, r3; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3 };
}

/* EVENT_1720, split into the two arguments of the event flag functions */
#define EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC 0x17
#define EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC 0x20

#define NAVI_BUG_CATEGORY_END 0x10

typedef struct {
    u32 r2;    /* r2 as the handler left it */
    s32 slot;  /* loop counter (r6) as the handler left it */
} NaviBugHandlerResult;

/* register form: calls a bug handler through its code address. The handler sees the
 * original's registers (r0 = table offset, r1 = handler, r2 = 0, r6 = category), and
 * r4-r7 are restored afterwards, as the original's final pop does. */
static NaviBugHandlerResult call_navi_bug_handler(u32 handler, u32 offset, s32 slot) {
    NaviBugHandlerResult result;
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = offset;
    R1 = handler;
    R2 = 0;
    R6 = (u32)slot;
    GUEST_CALL_ADDR(handler);
    result.r2 = R2;
    result.slot = (s32)R6;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return result;
}

/* Apply the NaviCust bug effects to the current navi: for each bug category with a
 * non-zero level (1-3), run that category and level's handler. EVENT_1720 is cleared
 * first and set again after any handler runs. Returns the value left in r2. */
static u32 process_navi_bug_slots(u32 r2) {
    call_ClearEventFlagFromImmediate_pet_processPETNaviStatSlots_813CBCC(EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC, EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC);

    if (call_checkCurPETNaviStats1FIsOne_813C490() == 1) {
        call_pet_zeroStatSlotBuffer(); /* keeps r2 as it was */
        return r2;
    }

    for (s32 slot = 1; slot < NAVI_BUG_CATEGORY_END; slot++) {
        u32 level = call_getUnk200431cTableByteCapped3_813BF0C((u32)slot);
        if (level == 0)
            continue;

        /* the table holds 4 handler pointers (levels 0-3) per category */
        u32 offset = (level << 2) + ((u32)slot << 4);
        u32 handler = LD32(A_byte_813CC18 + offset);
        r2 = 0;
        if (handler == 0)
            continue;

        NaviBugHandlerResult result = call_navi_bug_handler(handler, offset, slot);
        r2 = result.r2;
        slot = result.slot;
        call_SetEventFlagFromImmediate(EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC, EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC);
    }
    return r2;
}

Next pet_processPETNaviStatSlots_813CBCC(void) {
    R2 = process_navi_bug_slots(R2);
    RETURN_TO_CALLER();
}

/* ── sub_813CCE8 ── */
/*
 * sub_813CCE8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CCE8-0813CCEC THUMB, bn6f asm37_0.s:3194). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CCE8_typed) */
static Next L_sub_813CCE8(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CCE8:;
    /* 0813CCE8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CCEA: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CCE8_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CCE8);
    LR = return_address;
}

/*
 * sub_813CCE8() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CCE8(void) {
    sub_813CCE8_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsFlag31 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 slot_out, offset_out, value_out, extra_out; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_pet_setCurNaviStatsFlag31;

/* Byte offset in the current navi's NaviStats record holding the flag this part sets. */
enum { NAVI_STATS_FLAG_BYTE = 0x31 };

/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_pet_setCurNaviStatsFlag31 call_SetCurPETNaviStatsByte_pet_setCurNaviStatsFlag31(u32 navi_slot, u32 stats_offset, u32 stats_value) {
    R0 = navi_slot;
    R1 = stats_offset;
    R2 = stats_value;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_pet_setCurNaviStatsFlag31){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set flag byte NAVI_STATS_FLAG_BYTE to 1 on the current PET navi (slot 0 = current). */
static void set_curNaviStatsFlag31(void) {
    /* The callee's leftover outputs are not used here. */
    call_SetCurPETNaviStatsByte_pet_setCurNaviStatsFlag31(0, NAVI_STATS_FLAG_BYTE, 1);
}

/* pet_setCurNaviStatsFlag31(void): leaves the output register as SetCurPETNaviStatsByte left it. */
Next pet_setCurNaviStatsFlag31(void) {
    set_curNaviStatsFlag31();
    RETURN_TO_CALLER();
}

/* ── sub_813CCFC ── */
/*
 * sub_813CCFC: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CCFC-0813CD00 THUMB, bn6f asm37_0.s:3216). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CCFC_typed) */
static Next L_sub_813CCFC(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CCFC:;
    /* 0813CCFC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CCFE: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CCFC_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CCFC);
    LR = return_address;
}

/*
 * sub_813CCFC() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CCFC(void) {
    sub_813CCFC_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsFlag24_813CD00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_sub_813CD00;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_sub_813CD00 call_SetCurPETNaviStatsByte_sub_813CD00(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_sub_813CD00){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    NAVI_STATS_INDEX = 0,   /* first argument of SetCurPETNaviStatsByte */
    NAVI_STAT_0x24 = 0x24   /* offset of the stats byte being set */
};

/* Set byte 0x24 of the current PET navi's stats to 1. */
static void set_cur_navi_stat_0x24(void) {
    call_SetCurPETNaviStatsByte_sub_813CD00(NAVI_STATS_INDEX, NAVI_STAT_0x24, 1);
}

/* pet_setCurNaviStatsFlag24_813CD00() -> r0-r3 and flags as SetCurPETNaviStatsByte leaves them */
Next pet_setCurNaviStatsFlag24_813CD00(void) {
    set_cur_navi_stat_0x24();
    RETURN_TO_CALLER();
}

/* ── sub_813CD10 ── */
/*
 * sub_813CD10: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD10-0813CD14 THUMB, bn6f asm37_0.s:3237). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD10_typed) */
static Next L_sub_813CD10(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CD10:;
    /* 0813CD10: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CD12: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CD10_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CD10);
    LR = return_address;
}

/*
 * sub_813CD10() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CD10(void) {
    sub_813CD10_typed();
    return DONE;
}

/* ── pet_resetCurNaviStatsByte19 ── */
/* Passed to pet_clearCurNaviStatsByte19, which hands it back unchanged. */
enum { CLEAR_BYTE19_PASSTHROUGH_VALUE = 2 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats_for_round(void);

/* register form: pet_clearCurNaviStatsByte19 has no typed C interface yet.
 * It takes the passthrough value and returns it unchanged, with the flags it leaves. */
static u32 clear_cur_navi_stats_byte19_pet_resetCurNaviStatsByte19(u32 passthrough_value) {
    R2 = passthrough_value;
    GUEST_CALL(pet_clearCurNaviStatsByte19);
    return R2;
}

/* Re-initialize the current navi's per-round stats, then clear stats byte 19.
 * Returns the passthrough value; the flags are those left by the final clear call. */
static u32 reset_cur_navi_stats_byte19(void) {
    init_navi_stats_for_round();
    return clear_cur_navi_stats_byte19_pet_resetCurNaviStatsByte19(CLEAR_BYTE19_PASSTHROUGH_VALUE);
}

Next pet_resetCurNaviStatsByte19(void) {
    R2 = reset_cur_navi_stats_byte19();
    RETURN_TO_CALLER();
}

/* ── sub_813CD22 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats_for_round(void);
/* generated wrapper: pet_initCurNaviStatsRoundControl calls its typed function init_navi_stats_for_round directly (C values, no guest registers) */
static inline void call_pet_initCurNaviStatsRoundControl_sub_813CD22(void) {
    init_navi_stats_for_round();
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_pet_clearCurNaviStatsByte19_result_sub_813CD22;
/* register form: generated wrapper: pet_clearCurNaviStatsByte19 has no typed C interface yet */
static inline call_pet_clearCurNaviStatsByte19_result_sub_813CD22 call_pet_clearCurNaviStatsByte19_sub_813CD22(u32 r2) {
    R2 = r2;
    GUEST_CALL(pet_clearCurNaviStatsByte19);
    return (call_pet_clearCurNaviStatsByte19_result_sub_813CD22){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Value the original hands to pet_clearCurNaviStatsByte19 in r2. */
#define NAVI_STATS_BYTE19_CLEAR_ARG_sub_813CD22 3

/* Per-round reset of the current navi's stats: set up round control, then
 * clear stats byte 0x19. The registers and flags callers see are the ones
 * left behind by the second call. */
static void reset_cur_navi_round_stats(void) {
    call_pet_initCurNaviStatsRoundControl_sub_813CD22();
    call_pet_clearCurNaviStatsByte19_sub_813CD22(NAVI_STATS_BYTE19_CLEAR_ARG_sub_813CD22);
}

/* sub_813CD22() -> r0-r3 and N/Z/C/V as left by pet_clearCurNaviStatsByte19 */
Next sub_813CD22(void) {
    reset_cur_navi_round_stats();
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviRoundAndBattleFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats_for_round(void);
/* generated wrapper: pet_initCurNaviStatsRoundControl calls its typed function init_navi_stats_for_round directly (C values, no guest registers) */
static inline void call_pet_initCurNaviStatsRoundControl(void) {
    init_navi_stats_for_round();
}

typedef struct { u32 result, aux1, passthrough, aux3; bool zero, negative, carry, overflow; } call_pet_clearCurNaviStatsByte19_result;
/* register form: generated wrapper: pet_clearCurNaviStatsByte19 has no typed C interface yet */
static inline call_pet_clearCurNaviStatsByte19_result call_pet_clearCurNaviStatsByte19(u32 passthrough) {
    R2 = passthrough;
    GUEST_CALL(pet_clearCurNaviStatsByte19);
    return (call_pet_clearCurNaviStatsByte19_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Value passed to the byte-19 clear. The callee leaves it unchanged, so it comes back as the result. */
enum { NAVI_STATS_BYTE19_CLEAR_ARG = 4 };

/* Reset the current navi's per-round control stats and its battle flags
 * (byte 0x19 of the navi stats) for a new round. Returns the value the
 * byte-19 clear passed back. The r0, r1, r3 values and the flags are left
 * by the byte-19 callee through the wrapper and are not touched here. */
static u32 clear_cur_navi_round_and_battle_flags(void) {
    call_pet_initCurNaviStatsRoundControl();
    call_pet_clearCurNaviStatsByte19_result cleared = call_pet_clearCurNaviStatsByte19(NAVI_STATS_BYTE19_CLEAR_ARG);
    return cleared.passthrough;
}

/* pet_clearCurNaviRoundAndBattleFlags() -> r2 is the passthrough value;
 * r0, r1, r3 and the flags are those left by the byte-19 callee. */
Next pet_clearCurNaviRoundAndBattleFlags(void) {
    R2 = clear_cur_navi_round_and_battle_flags();
    RETURN_TO_CALLER();
}

/* ── pet_initCurNaviStatsRoundControl ── */
/* Byte offset of the round-control byte in the navi's NaviStats record. */
/* Value written to that byte when a round starts. */
enum {
    NAVI_STATS_ROUND_CONTROL_OFFSET = 0x12,
    ROUND_CONTROL_START_VALUE = 3,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_pet_initCurNaviStatsRoundControl(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Start of a round: set the current navi's round-control byte to the start value.
 * Navi 0 is the first navi. */
void init_navi_stats_for_round(void) {
    call_SetCurPETNaviStatsByte_pet_initCurNaviStatsRoundControl(0, NAVI_STATS_ROUND_CONTROL_OFFSET, ROUND_CONTROL_START_VALUE);
}

/* pet_initCurNaviStatsRoundControl() */
Next pet_initCurNaviStatsRoundControl(void) {
    init_navi_stats_for_round();
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviStatsByte19 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_pet_clearCurNaviStatsByte19;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_pet_clearCurNaviStatsByte19 call_SetCurPETNaviStatsByte_pet_clearCurNaviStatsByte19(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_pet_clearCurNaviStatsByte19){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define NAVI_STATS_BYTE_19 0x13

/* Zero byte 0x13 of the current PET Navi's stats.
 * r2 is not set here: it is handed to SetCurPETNaviStatsByte as the caller left it.
 * The registers and flags returned to the caller are the ones that call leaves behind. */
static void clear_cur_navi_stats_byte19(u32 passthrough_r2) {
    call_SetCurPETNaviStatsByte_pet_clearCurNaviStatsByte19(0, NAVI_STATS_BYTE_19, passthrough_r2);
}

Next pet_clearCurNaviStatsByte19(void) {
    clear_cur_navi_stats_byte19(R2);
    RETURN_TO_CALLER();
}

/* ── sub_813CD58 ── */
/*
 * sub_813CD58: Proposed name: pet_bugCategoryNoOpHandler_813CD58. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD58-0813CD5C THUMB, bn6f asm37_0.s:3306). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD58_typed) */
static Next L_sub_813CD58(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CD58:;
    /* 0813CD58: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CD5A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CD58_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CD58);
    LR = return_address;
}

/*
 * sub_813CD58() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CD58(void) {
    sub_813CD58_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsByte63 ── */
/* Value written into byte 0x63 of the selected PET navi's NaviStats record. */
#define NAVI_STAT_BYTE63_VALUE 4

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first_out, second_out, value_out, third_out; bool z, n, c, v; } call_pet_clearCurNaviStatsByte63_result_pet_setCurNaviStatsByte63;
/* register form: generated wrapper: pet_clearCurNaviStatsByte63 has no typed C interface yet */
static inline call_pet_clearCurNaviStatsByte63_result_pet_setCurNaviStatsByte63 call_pet_clearCurNaviStatsByte63_pet_setCurNaviStatsByte63(u32 r2) {
    R2 = r2;
    GUEST_CALL(pet_clearCurNaviStatsByte63);
    return (call_pet_clearCurNaviStatsByte63_result_pet_setCurNaviStatsByte63){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Writes NAVI_STAT_BYTE63_VALUE into byte 0x63 of the selected PET navi's NaviStats record
 * (through pet_clearCurNaviStatsByte63) and returns the value the callee leaves behind. */
static u32 set_cur_navi_stats_byte63(void) {
    return call_pet_clearCurNaviStatsByte63_pet_setCurNaviStatsByte63(NAVI_STAT_BYTE63_VALUE).value_out;
}

/* pet_setCurNaviStatsByte63(void): returns the callee's leftover value */
Next pet_setCurNaviStatsByte63(void) {
    R2 = set_cur_navi_stats_byte63();
    RETURN_TO_CALLER();
}

/* ── sub_813CD66 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result, aux1, aux2, aux3;
    bool zero, negative, carry, overflow;
} call_pet_clearCurNaviStatsByte63_result;
/* register form: generated wrapper: pet_clearCurNaviStatsByte63 has no typed C interface yet */
static inline call_pet_clearCurNaviStatsByte63_result call_pet_clearCurNaviStatsByte63(u32 level) {
    R2 = level;
    GUEST_CALL(pet_clearCurNaviStatsByte63);
    return (call_pet_clearCurNaviStatsByte63_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Level argument that pet_clearCurNaviStatsByte63 takes for this stat clear. */
enum { NAVI_STAT_BYTE63_CLEAR_LEVEL = 3 };

/* Clear byte 0x63 of the current navi's stats at the clear level. */
static void clear_cur_navi_stats_byte63(void) {
    call_pet_clearCurNaviStatsByte63(NAVI_STAT_BYTE63_CLEAR_LEVEL);
}

/* pet_clearNaviStatByte63AtLevel3: the callee's results and flags are left as they come back */
Next sub_813CD66(void) {
    clear_cur_navi_stats_byte63();
    RETURN_TO_CALLER();
}

/* ── sub_813CD70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, extra1, extra2, extra3; bool z, n, c, v; } call_pet_clearCurNaviStatsByte63_result_sub_813CD70;
/* register form: generated wrapper: pet_clearCurNaviStatsByte63 has no typed C interface yet */
static inline call_pet_clearCurNaviStatsByte63_result_sub_813CD70 call_pet_clearCurNaviStatsByte63_sub_813CD70(u32 r2) {
    R2 = r2;
    GUEST_CALL(pet_clearCurNaviStatsByte63);
    return (call_pet_clearCurNaviStatsByte63_result_sub_813CD70){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Level argument passed to pet_clearCurNaviStatsByte63 (its level 2 argument). */
enum { CLEAR_BYTE63_LEVEL_ARG = 2 };

/* Clear byte 0x63 of the current Navi's stats, passing CLEAR_BYTE63_LEVEL_ARG to the callee.
 * The callee's results and flags are left as pet_clearCurNaviStatsByte63 returns them. */
static void clear_cur_navi_stats_byte63_sub_813CD70(void) {
    call_pet_clearCurNaviStatsByte63_sub_813CD70(CLEAR_BYTE63_LEVEL_ARG);
}

/* sub_813CD70() */
Next sub_813CD70(void) {
    clear_cur_navi_stats_byte63_sub_813CD70();
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviStatsByte63 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out0, out1, out2, out3; bool zero, negative, carry, overflow; } call_SetCurPETNaviStatsByte_result_pet_clearCurNaviStatsByte63;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_pet_clearCurNaviStatsByte63 call_SetCurPETNaviStatsByte_pet_clearCurNaviStatsByte63(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_pet_clearCurNaviStatsByte63){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offset of the cleared field inside a NaviStats record. */
enum { NAVI_STATS_BYTE63_FIELD = 0x63 };

/* Clear the current PET's navi-stats byte at NAVI_STATS_BYTE63_FIELD by calling
 * SetCurPETNaviStatsByte with sub-index 0. The value is passed through unchanged;
 * the callee's results are left in the guest registers by the wrapper call. */
static void clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value) {
    /* sub-index 0 of the selected navi's NaviStats record */
    call_SetCurPETNaviStatsByte_pet_clearCurNaviStatsByte63(0, NAVI_STATS_BYTE63_FIELD, value);
}

/* pet_clearCurNaviStatsByte63: passes the value through and returns to the caller. */
Next pet_clearCurNaviStatsByte63(void) {
    clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(R2);
    RETURN_TO_CALLER();
}

/* ── sub_813CD88 ── */
/*
 * sub_813CD88: Proposed name: pet_bugCategoryNoOpHandler_813CD88. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD88-0813CD8C THUMB, bn6f asm37_0.s:3358). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD88_typed) */
static Next L_sub_813CD88(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CD88:;
    /* 0813CD88: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CD8A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CD88_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CD88);
    LR = return_address;
}

/*
 * sub_813CD88() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CD88(void) {
    sub_813CD88_typed();
    return DONE;
}

/* ── clearSelectedPETNaviStats ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 index, offset, value, scratch; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_clearSelectedPETNaviStats;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_clearSelectedPETNaviStats call_SetCurPETNaviStatsByte_clearSelectedPETNaviStats(u32 navi_index, u32 stats_offset, u32 stats_value) {
    R0 = navi_index;
    R1 = stats_offset;
    R2 = stats_value;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_clearSelectedPETNaviStats){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offset within a NaviStats record of the flag that is set to 1 when the stats are cleared. */
enum { NAVI_STATS_CLEARED_OFFSET = 0x28 };

/* Set the cleared flag of the currently selected PET Navi's stats to 1.
 * The value register is left as SetCurPETNaviStatsByte returns it. */
static void clear_selected_pet_navi_stats(void) {
    call_SetCurPETNaviStatsByte_clearSelectedPETNaviStats(0, NAVI_STATS_CLEARED_OFFSET, 1);
}

/* clearSelectedPETNaviStats() -> r2 (from the callee) */
Next clearSelectedPETNaviStats(void) {
    clear_selected_pet_navi_stats();
    RETURN_TO_CALLER();
}

/* ── sub_813CD9C ── */
/*
 * sub_813CD9C: Proposed name: pet_bugCategoryNoOpHandler_813CD9C. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD9C-0813CDA0 THUMB, bn6f asm37_0.s:3380). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD9C_typed) */
static Next L_sub_813CD9C(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CD9C:;
    /* 0813CD9C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CD9E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CD9C_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CD9C);
    LR = return_address;
}

/*
 * sub_813CD9C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CD9C(void) {
    sub_813CD9C_typed();
    return DONE;
}

/* ── pet_setCurNaviStatFlagOn_813CDA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_sub_813CDA0;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_sub_813CDA0 call_SetCurPETNaviStatsByte_sub_813CDA0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_sub_813CDA0){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    NAVI_STATS_INDEX_sub_813CDA0 = 0,       /* first navi stats entry */
    NAVI_STATS_BYTE_26 = 0x26   /* offset of the stats byte being turned on */
};

/* Set byte 0x26 of the first navi's stats to 1. */
static void set_navi_stats_byte_26(void) {
    call_SetCurPETNaviStatsByte_sub_813CDA0(NAVI_STATS_INDEX_sub_813CDA0, NAVI_STATS_BYTE_26, 1);
}

/* pet_setCurNaviStatFlagOn_813CDA0() -> r0-r3 and flags as left by SetCurPETNaviStatsByte */
Next pet_setCurNaviStatFlagOn_813CDA0(void) {
    set_navi_stats_byte_26();
    RETURN_TO_CALLER();
}

/* ── sub_813CDB0 ── */
/*
 * sub_813CDB0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CDB0-0813CDB4 THUMB, bn6f asm37_0.s:3401). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CDB0_typed) */
static Next L_sub_813CDB0(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CDB0:;
    /* 0813CDB0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CDB2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CDB0_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CDB0);
    LR = return_address;
}

/*
 * sub_813CDB0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CDB0(void) {
    sub_813CDB0_typed();
    return DONE;
}

/* ── sub_813CDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline void call_pet_writeNaviStatPair_813CDD8(u32 stat_a, u32 stat_b) {
    set_pet_navi_stat_pair(stat_a, stat_b);
}

enum { PET_BUG_STAT_SLOT = 6 };

/* Select the bug stat slot in mode 1 for the current PET Navi. */
static void pet_select_bug_stat_slot_mode1(void) {
    call_pet_writeNaviStatPair_813CDD8(PET_BUG_STAT_SLOT, 1);
}

Next sub_813CDB4(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    pet_select_bug_stat_slot_mode1();
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sub_813CDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value_a, value_b, result, value_c; bool zero, negative, carry, overflow; } call_sub_813CDD8_result;
/* register form: generated wrapper: pet_writeNaviStatPair_813CDD8 has no typed C interface yet */
static inline call_sub_813CDD8_result call_sub_813CDD8(u32 r4, u32 r6) {
    R4 = r4;
    R6 = r6;
    GUEST_CALL(pet_writeNaviStatPair_813CDD8);
    return (call_sub_813CDD8_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fixed stat values this front end writes into the currently selected PET navi. */
enum {
    FIXED_NAVI_STAT_A = 10,
    FIXED_NAVI_STAT_B = 2,
};

/* sub_813CDC0: fixed-argument front end for pet_writeNaviStatPair_813CDD8.
 * It calls pet_writeNaviStatPair_813CDD8 with the fixed stat values, passes its result
 * through, and preserves the caller's two saved values: the original pushes them around
 * the call and pops them afterwards, so the caller's values survive the callee. */

typedef struct {
    u32 callee_result;  /* the result the pet stat writer leaves behind */
    u32 caller_a;       /* caller's first saved value, restored by the pop */
    u32 caller_b;       /* caller's second saved value, restored by the pop */
} Sub813CDC0Result;

/* Run the stat writer with its fixed arguments and report what the caller
 * sees afterwards: the callee's result plus the saved values it popped back. */
static Sub813CDC0Result sub_813CDC0_body(u32 caller_a, u32 caller_b) {
    call_sub_813CDD8_result res = call_sub_813CDD8(FIXED_NAVI_STAT_A, FIXED_NAVI_STAT_B);

    Sub813CDC0Result out;
    out.callee_result = res.result;
    out.caller_a = caller_a;
    out.caller_b = caller_b;
    return out;
}

/* sub_813CDC0(inputs: lr; outputs: result and the saved values; preserved: the saved values) */
Next sub_813CDC0(void) {
    Sub813CDC0Result out = sub_813CDC0_body(R4, R6);
    R2 = out.callee_result;
    R4 = out.caller_a;
    R6 = out.caller_b;
    RETURN_TO_CALLER();
}

/* ── sub_813CDCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline void call_sub_813CDD8_sub_813CDCC(u32 stat_a, u32 stat_b) {
    set_pet_navi_stat_pair(stat_a, stat_b);
}

enum {
    SUB_813CDD8_ARG_R4 = 0xD,
    SUB_813CDD8_ARG_R6 = 3,
};

/* Run pet_writeNaviStatPair_813CDD8 with its fixed parameters (0xD, 3).
 * Its r0-r3 and flags are left in place as this function's results. */
static void run_sub_813CDD8_with_defaults(void) {
    call_sub_813CDD8_sub_813CDCC(SUB_813CDD8_ARG_R4, SUB_813CDD8_ARG_R6);
}

/* sub_813CDCC() -> r0-r3, nz, c, v as left by pet_writeNaviStatPair_813CDD8; r4-r7 preserved */
Next sub_813CDCC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    run_sub_813CDD8_with_defaults();
    R4 = saved_r4;    /* the call's argument registers are callee-saved here */
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── pet_writeNaviStatPair_813CDD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_sub_813CDD8;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_sub_813CDD8 call_SetCurPETNaviStatsByte_sub_813CDD8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_sub_813CDD8){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sets two stat bytes of the current PET navi: slot 0x14 from stat_a and
 * slot 0x15 from stat_b. The wrapper calls leave r0-r3 and the flags as the
 * second call left them, which is what the original returns. */
#define PET_NAVI_STAT_SLOT_A 0x14
#define PET_NAVI_STAT_SLOT_B 0x15

void set_pet_navi_stat_pair(u32 stat_a, u32 stat_b) {
    call_SetCurPETNaviStatsByte_sub_813CDD8(0, PET_NAVI_STAT_SLOT_A, stat_a);
    call_SetCurPETNaviStatsByte_sub_813CDD8(0, PET_NAVI_STAT_SLOT_B, stat_b);
}

/* pet_writeNaviStatPair_813CDD8(r4 = stat_a, r6 = stat_b) -> r0-r3, flags as left by the last call */
Next pet_writeNaviStatPair_813CDD8(void) {
    set_pet_navi_stat_pair(R4, R6);
    RETURN_TO_CALLER();
}

/* ── sub_813CDF0 ── */
/*
 * sub_813CDF0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CDF0-0813CDF4 THUMB, bn6f asm37_0.s:3460). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CDF0_typed) */
static Next L_sub_813CDF0(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CDF0:;
    /* 0813CDF0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CDF2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CDF0_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CDF0);
    LR = return_address;
}

/*
 * sub_813CDF0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CDF0(void) {
    sub_813CDF0_typed();
    return DONE;
}

/* ── sub_813CDF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_sub_813CDF4;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_sub_813CDF4 call_SetCurPETNaviStatsByte_sub_813CDF4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_sub_813CDF4){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    STATS_NAVI_INDEX = 0,       /* first argument of SetCurPETNaviStatsByte */
    STATS_BYTE_OFFSET = 0x0D,   /* which navi stats byte is written */
    STATS_BYTE_VALUE = 0xFF
};

/* Set navi stats byte 0x0D to 0xFF.
 * The result registers and flags are those left by SetCurPETNaviStatsByte. */
static void set_navi_stats_byte_0d_to_ff(void) {
    call_SetCurPETNaviStatsByte_sub_813CDF4(STATS_NAVI_INDEX, STATS_BYTE_OFFSET, STATS_BYTE_VALUE);
}

Next sub_813CDF4(void) {
    set_navi_stats_byte_0d_to_ff();
    RETURN_TO_CALLER();
}

/* ── sub_813CE04 ── */
/*
 * sub_813CE04: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE04-0813CE08 THUMB, bn6f asm37_0.s:3481). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE04_typed) */
static Next L_sub_813CE04(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CE04:;
    /* 0813CE04: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE06: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CE04_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CE04);
    LR = return_address;
}

/*
 * sub_813CE04() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE04(void) {
    sub_813CE04_typed();
    return DONE;
}

/* ── pet_incrementNaviStatsByte18By1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

/* Add 1 to byte 0x18 of the navi stats (the callee also marks field 0x16). */
static void increment_navi_stats_byte18(void) {
    call_pet_addNaviStatsByte18AndMarkField16(1);
}

/* pet_incrementNaviStatsByte18By1() -> r0-r3 and flags as left by the add routine */
Next pet_incrementNaviStatsByte18By1(void) {
    /* r4 carries the amount to the callee, so the caller's r4-r7 are restored afterwards */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    increment_navi_stats_byte18();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── pet_incrementNaviStatsByte18By2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16_pet_incrementNaviStatsByte18By2(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

enum { NAVI_STATS_BYTE18_INCREMENT = 2 };

/* Raise byte 0x18 of the Navi stats by 2 (the callee also marks field 0x16).
 * r0-r3 and the flags are left as the callee sets them. */
static void increment_navi_stats_byte18_by_2(void) {
    call_pet_addNaviStatsByte18AndMarkField16_pet_incrementNaviStatsByte18By2(NAVI_STATS_BYTE18_INCREMENT);
}

/* pet_incrementNaviStatsByte18By2() -> r0-r3, nz c v from the callee; r4 preserved */
Next pet_incrementNaviStatsByte18By2(void) {
    u32 saved_r4 = R4;      /* the callee takes its amount in r4, which our caller keeps */
    increment_navi_stats_byte18_by_2();
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── pet_addThreeToNaviStatByte18_813CE1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16_sub_813CE1C(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

/* Value handed to pet_addNaviStatsByte18AndMarkField16 (in r4). */
#define NAVI_STATS_BYTE18_ARG 3

/* Apply a fixed 3 to byte 0x18 of the Navi stats and mark the related field.
 * r0-r3 and the flags are left as the callee sets them. */
static void add_three_to_navi_stats_byte18(void) {
    call_pet_addNaviStatsByte18AndMarkField16_sub_813CE1C(NAVI_STATS_BYTE18_ARG);
}

/* pet_addThreeToNaviStatByte18_813CE1C() -> r0-r3, flags from the callee; r4 is preserved */
Next pet_addThreeToNaviStatByte18_813CE1C(void) {
    u32 saved_r4 = R4;   /* the call below uses r4 for its argument */
    add_three_to_navi_stats_byte18();
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── pet_addNaviStatsByte18AndMarkField16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, aux; } call_GetCurPETNaviStatsByte_result_pet_addNaviStatsByte18AndMarkField16;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_pet_addNaviStatsByte18AndMarkField16 call_GetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_pet_addNaviStatsByte18AndMarkField16){ R0, R3 };
}

typedef struct { u32 first, second, third, fourth; bool zero, negative, carry, overflow; } call_SetCurPETNaviStatsByte_result_pet_addNaviStatsByte18AndMarkField16;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_pet_addNaviStatsByte18AndMarkField16 call_SetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_pet_addNaviStatsByte18AndMarkField16){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    NAVI_STATS_INDEX_CURRENT = 0, /* r0 argument of the navi stats accessors */
    NAVI_STATS_FIELD_16 = 0x16,
    NAVI_STATS_FIELD_18 = 0x18,
    NAVI_STATS_FIELD_16_MARK = 3
};

/* Add `amount` to stats byte 0x18 of the current PET navi, then mark stats byte 0x16 with 3. */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount) {
    u32 value = call_GetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(NAVI_STATS_INDEX_CURRENT, NAVI_STATS_FIELD_18).value;

    call_SetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(NAVI_STATS_INDEX_CURRENT, NAVI_STATS_FIELD_18, value + amount);
    call_SetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(NAVI_STATS_INDEX_CURRENT, NAVI_STATS_FIELD_16, NAVI_STATS_FIELD_16_MARK);
}

/* pet_addNaviStatsByte18AndMarkField16(r4 = amount); r0-r3 and flags are left as the last setter leaves them */
Next pet_addNaviStatsByte18AndMarkField16(void) {
    add_to_navi_stats_byte18_and_mark_field16(R4);
    RETURN_TO_CALLER();
}

/* ── sub_813CE48 ── */
/*
 * sub_813CE48: Proposed name: pet_bugCategoryNoOpHandler_813CE48. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE48-0813CE4C THUMB, bn6f asm37_0.s:3543). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE48_typed) */
static Next L_sub_813CE48(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CE48:;
    /* 0813CE48: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE4A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CE48_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CE48);
    LR = return_address;
}

/*
 * sub_813CE48() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE48(void) {
    sub_813CE48_typed();
    return DONE;
}

/* ── sub_813CE4C ── */
/*
 * sub_813CE4C: Proposed name: pet_applyBugCountTier3_813CE4C. Applies the third-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 3
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE4C-0813CE56 THUMB, bn6f asm37_0.s:3551). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE4C_typed) */
static Next L_sub_813CE4C(void) {
#define SAVE do { R2 = r2; } while (0)
#define LOAD do { r2 = R2; lr = LR; } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE4C:;
    /* 0813CE4C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE4E: mov r2, #3 */
    r2 = 3;
    /* 0813CE50: bl sub_813CE6A */
    { R2 = r2;  LR = (u32)0x813CE54 | 1u; CALL_LEAF(sub_813CE6A, 0x813CE54);  lr = LR; RET_ASSERT(0x813CE54); }
    /* 0813CE54: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813CE4C_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CE4C);
    LR = return_address;
    return R0;
}

/*
 * sub_813CE4C() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE4C(void) {
    R0 = sub_813CE4C_typed();
    return DONE;
}

/* ── sub_813CE56 ── */
/*
 * sub_813CE56: Proposed name: pet_applyBugCountTier2_813CE56. Applies the second-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 2
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE56-0813CE60 THUMB, bn6f asm37_0.s:3561). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE56_typed) */
static Next L_sub_813CE56(void) {
#define SAVE do { R2 = r2; } while (0)
#define LOAD do { r2 = R2; lr = LR; } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE56:;
    /* 0813CE56: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE58: mov r2, #2 */
    r2 = 2;
    /* 0813CE5A: bl sub_813CE6A */
    { R2 = r2;  LR = (u32)0x813CE5E | 1u; CALL_LEAF(sub_813CE6A, 0x813CE5E);  lr = LR; RET_ASSERT(0x813CE5E); }
    /* 0813CE5E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813CE56_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CE56);
    LR = return_address;
    return R0;
}

/*
 * sub_813CE56() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE56(void) {
    R0 = sub_813CE56_typed();
    return DONE;
}

/* ── sub_813CE60 ── */
/*
 * sub_813CE60: Proposed name: pet_applyBugCountTier1_813CE60. Applies the first-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 1
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE60-0813CE6A THUMB, bn6f asm37_0.s:3571). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE60_typed) */
static Next L_sub_813CE60(void) {
#define SAVE do { R2 = r2; } while (0)
#define LOAD do { r2 = R2; lr = LR; } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE60:;
    /* 0813CE60: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE62: mov r2, #1 */
    r2 = 1;
    /* 0813CE64: bl sub_813CE6A */
    { R2 = r2;  LR = (u32)0x813CE68 | 1u; CALL_LEAF(sub_813CE6A, 0x813CE68);  lr = LR; RET_ASSERT(0x813CE68); }
    /* 0813CE68: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813CE60_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CE60);
    LR = return_address;
    return R0;
}

/*
 * sub_813CE60() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE60(void) {
    R0 = sub_813CE60_typed();
    return DONE;
}

/* ── sub_813CE6A ── */
/*
 * sub_813CE6A: Proposed name: pet_setNaviStatByteTo0x62_813CE6A. Writes the fixed value 0x62 into one NaviStats
 * byte of the navi selected in the PET.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE6A-0813CE78 THUMB, bn6f asm37_0.s:3581). Contract: inputs r2 r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE6A_typed) */
static Next L_sub_813CE6A(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0813CE6A: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE6C: mov r0, #0 */
    r0 = 0;
    /* 0813CE6E: mov r1, #0x62 */
    r1 = 0x62;
    /* 0813CE70: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    { R0 = r0; R1 = r1;  LR = (u32)0x813CE74 | 1u; CALL_LEAF(SetCurPETNaviStatsByte, 0x813CE74);  r0 = R0; lr = LR; RET_ASSERT(0x813CE74); }
    /* 0813CE74: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813CE6A_typed(u32 a2) {
    R2 = a2;
    u32 return_address = LR;
    run(L_sub_813CE6A);
    LR = return_address;
    return R0;
}

/*
 * sub_813CE6A(r2 = a2) -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE6A(void) {
    R0 = sub_813CE6A_typed(R2);
    return DONE;
}

/* ── sub_813CE78 ── */
/*
 * sub_813CE78: Proposed name: pet_bugCategoryNoOpHandler_813CE78. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE78-0813CE7C THUMB, bn6f asm37_0.s:3593). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE78_typed) */
static Next L_sub_813CE78(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CE78:;
    /* 0813CE78: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE7A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CE78_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CE78);
    LR = return_address;
}

/*
 * sub_813CE78() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE78(void) {
    sub_813CE78_typed();
    return DONE;
}

/* ── sub_813CE7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out_a, out_b, out_c, out_d; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_sub_813CE7C;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_sub_813CE7C call_SetCurPETNaviStatsByte_sub_813CE7C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_sub_813CE7C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Arguments for the fixed SetCurPETNaviStatsByte call: the byte value written into
 * the current navi's stats (the symbol name says 0x1A), and the third argument
 * (its meaning is not yet known; it was 9 in the original call). */
enum {
    NAVI_STAT_BYTE_VALUE = 0x1A,
    NAVI_STAT_SETTER_ARG = 9,
};

/* Set a byte in the current PET Navi's stats through SetCurPETNaviStatsByte,
 * with fixed arguments (0, NAVI_STAT_BYTE_VALUE, NAVI_STAT_SETTER_ARG).
 * The output value is left as that routine leaves it. */
static void set_cur_navi_stat_1a(void) {
    call_SetCurPETNaviStatsByte_sub_813CE7C(0, NAVI_STAT_BYTE_VALUE, NAVI_STAT_SETTER_ARG);
}

/* sub_813CE7C() -> r2 (as left by SetCurPETNaviStatsByte) */
Next sub_813CE7C(void) {
    set_cur_navi_stat_1a();
    RETURN_TO_CALLER();
}

/* ── sub_813CE8C ── */
/*
 * sub_813CE8C: Proposed name: pet_bugCategoryNoOpHandler_813CE8C. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE8C-0813CE90 THUMB, bn6f asm37_0.s:3614). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE8C_typed) */
static Next L_sub_813CE8C(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813CE8C:;
    /* 0813CE8C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CE8E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CE8C_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CE8C);
    LR = return_address;
}

/*
 * sub_813CE8C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CE8C(void) {
    sub_813CE8C_typed();
    return DONE;
}

/* ── clearSelectedPETNaviStat ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsByte_result_clearSelectedPETNaviStat;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_clearSelectedPETNaviStat call_SetCurPETNaviStatsByte_clearSelectedPETNaviStat(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_clearSelectedPETNaviStat){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Arguments of the stat reset. The meanings are inferred from SetCurPETNaviStatsByte's use here. */
enum {
    PET_NAVI_STAT_SELECTOR = 0,
    PET_NAVI_STAT_FIELD = 0x1A,
    PET_NAVI_STAT_RESET_VALUE = 0xA
};

/* Reset byte 0x1A of the current PET navi's stats to its cleared value (10, not zero). */
static void reset_selected_pet_navi_stat(void) {
    call_SetCurPETNaviStatsByte_clearSelectedPETNaviStat(PET_NAVI_STAT_SELECTOR, PET_NAVI_STAT_FIELD,
                                PET_NAVI_STAT_RESET_VALUE);
}

/* clearSelectedPETNaviStat() -> r0-r3 and flags as left by SetCurPETNaviStatsByte */
Next clearSelectedPETNaviStat(void) {
    reset_selected_pet_navi_stat();
    RETURN_TO_CALLER();
}

/* ── battle_clearIncompatibleChipSlot_813CEA0 ── */
/* register form: calls GetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static u8 get_pet_navi_stat_sub_813CEA0(u32 a1, u32 a2) {
    R0 = a1; R1 = a2;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (u8)R0;
}

/* register form: calls SetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static void set_pet_navi_stat_sub_813CEA0(u32 a1, u32 a2, u32 a3) {
    R0 = a1; R1 = a2; R2 = a3;
    GUEST_CALL(SetCurPETNaviStatsByte);
}

/* register form: calls split9BitsFromBitfield_8021AE0 then getChip8021DA8;
 * returns chip data pointer in R0, leaves R2 set (high chip-ID part – the output) */
static u32 decode_chip_from_bitfield(u32 bitfield) {
    R0 = bitfield;
    GUEST_CALL(split9BitsFromBitfield_8021AE0);
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/*
 * Inspect the PET Navi's equipped chip slot.  If the chip's element level
 * exceeds the Navi's own stat byte 9, the slot is marked as consumed (0xFF).
 * `toolkit` is the Toolkit struct pointer (R10 at entry).
 */
void check_chip_vs_navi_stat(Toolkit *toolkit) {
    /* stat 9: the Navi's threshold */
    u32 navi_stat = get_pet_navi_stat_sub_813CEA0(0, 9);

    /* stat 0x2D: index of the chip pack currently in use */
    u32 chip_index = get_pet_navi_stat_sub_813CEA0(0, 0x2D);

    /* slot = chip_index + 0x2E */
    u32 slot_index = chip_index + 0x2E;

    /* read the current slot value; 0xFF means already empty */
    u32 slot_val = get_pet_navi_stat_sub_813CEA0(0, slot_index);
    if (slot_val == 0xFF)
        return;

    /* locate the u16 chip-ID entry in the pack's data table */
    u32 chip_table = toolkit->S_Chip_2002178_Ptr;
    u16 *entry_addr = G(u16, (chip_index * 0x3C) + chip_table + (slot_val << 1));
    u16 chip_bitfield = *entry_addr;

    /* split the 18-bit field into two 9-bit halves, fetch chip record */
    u32 chip_ptr = decode_chip_from_bitfield(chip_bitfield);
    u32 element_level = LD8(chip_ptr + 8);

    /* if chip element <= navi stat, no action needed */
    if (element_level <= navi_stat)
        return;

    /* clear the slot so the Navi can't use this chip */
    set_pet_navi_stat_sub_813CEA0(0, slot_index, 0xFF);
}

/* battle_clearIncompatibleChipSlot_813CEA0(r4, r5, r6, r7, r10, lr) -> r2 */
Next battle_clearIncompatibleChipSlot_813CEA0(void) {
    check_chip_vs_navi_stat(G(Toolkit, R10));
    /* R2 is set by decode_chip_from_bitfield's GUEST_CALL; left alone on early exits */
    RETURN_TO_CALLER();
}

/* ── sub_813CEF8 ── */
/*
 * sub_813CEF8: Proposed name: pet_resetCurNaviStatsBytes_813CEF8. Resets two status bytes of the navi currently
 * selected in the PET, setting byte 0x12 and clearing byte 0x13.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CEF8-0813CF10
 * THUMB, bn6f asm37_0.s:3684). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CEF8_typed) */
static Next L_sub_813CEF8(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR;
    /* 0813CEF8: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0813CEFA: mov r4, r0 */
    r4 = r0;
    /* 0813CEFC: mov r2, r1 */
    r2 = r1;
    /* 0813CEFE: mov r0, #0 */
    r0 = 0;
    /* 0813CF00: mov r1, #0x12 */
    r1 = 0x12;
    /* 0813CF02: mov r2, #3 */
    r2 = 3;
    /* 0813CF04: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4) LR = (u32)0x813CF08 | 1u; CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF08); SYNC_CHECK(0x813CF08, R4); lr = LR; RET_ASSERT(0x813CF08); }
    /* 0813CF08: mov r2, r4 */
    r2 = r4;
    /* 0813CF0A: bl pet_clearCurNaviStatsByte19 */
    { R2 = r2; SYNC_SNAP(R4) LR = (u32)0x813CF0E | 1u; CALL_LEAF(pet_clearCurNaviStatsByte19, 0x813CF0E); SYNC_CHECK(0x813CF0E, R4); lr = LR; RET_ASSERT(0x813CF0E); }
    /* 0813CF0E: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CEF8_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_sub_813CEF8);
    LR = return_address;
}

/*
 * sub_813CEF8(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CEF8(void) {
    sub_813CEF8_typed(R0, R1);
    return DONE;
}

/* ── sub_813CF10 ── */
/*
 * sub_813CF10: Proposed name: pet_forwardNaviStatPairWrite_813CF10. Forwards two stat bytes unchanged to the
 * PET navi stat writer, so it acts as a thin wrapper around pet_writeNaviStatPair.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF10-0813CF1C
 * THUMB, bn6f asm37_0.s:3700). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF10_typed) */
static Next L_sub_813CF10(void) {
#define SAVE do { R4 = r4; R6 = r6; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r6 = R6; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, lr = LR;
    /* 0813CF10: push {r4,r6,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, lr);
    }
    /* 0813CF12: mov r4, r0 */
    r4 = r0;
    /* 0813CF14: mov r6, r1 */
    r6 = r1;
    /* 0813CF16: bl pet_writeNaviStatPair_813CDD8 */
    { R4 = r4; R6 = r6;  LR = (u32)0x813CF1A | 1u; CALL_LEAF(pet_writeNaviStatPair_813CDD8, 0x813CF1A);  lr = LR; RET_ASSERT(0x813CF1A); }
    /* 0813CF1A: pop {r4,r6,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r6 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CF10_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_sub_813CF10);
    LR = return_address;
}

/*
 * sub_813CF10(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CF10(void) {
    sub_813CF10_typed(R0, R1);
    return DONE;
}

/* ── pet_setCurNaviStatsByte16 ── */
/*
 * pet_setCurNaviStatsByte16: Writes an 8-bit value at offset 0x16 of the PET's currently selected Navi's stats
 * record.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF1C-0813CF2C
 * THUMB, bn6f asm37_0.s:3712). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is pet_setCurNaviStatsByte16_typed) */
static Next L_pet_setCurNaviStatsByte16(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF1C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CF1E: mov r2, r0 */
    r2 = r0;
    /* 0813CF20: mov r0, #0 */
    r0 = 0;
    /* 0813CF22: mov r1, #0x16 */
    r1 = 0x16;
    /* 0813CF24: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    { R0 = r0; R1 = r1; R2 = r2;  LR = (u32)0x813CF28 | 1u; CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF28);  lr = LR; RET_ASSERT(0x813CF28); }
    /* 0813CF28: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void pet_setCurNaviStatsByte16_typed(u32 byte_value) {
    R0 = byte_value;
    u32 return_address = LR;
    run(L_pet_setCurNaviStatsByte16);
    LR = return_address;
}

/*
 * pet_setCurNaviStatsByte16(r0 = byte_value) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next pet_setCurNaviStatsByte16(void) {
    pet_setCurNaviStatsByte16_typed(R0);
    return DONE;
}

/* ── sub_813CF2C ── */
/*
 * sub_813CF2C: Proposed name: pet_setCurNaviStatHword_813CF2C. Stores a 16-bit value into a fixed stat field of
 * the navi currently selected on the PET.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF2C-0813CF3C
 * THUMB, bn6f asm37_0.s:3725). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF2C_typed) */
static Next L_sub_813CF2C(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF2C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CF2E: mov r2, r0 */
    r2 = r0;
    /* 0813CF30: mov r0, #0 */
    r0 = 0;
    /* 0813CF32: mov r1, #0x54 */
    r1 = 0x54;
    /* 0813CF34: bl SetCurPETNaviStatsHword */
    { R0 = r0; R1 = r1; R2 = r2;  LR = (u32)0x813CF38 | 1u; CALL_LEAF(SetCurPETNaviStatsHword, 0x813CF38);  lr = LR; RET_ASSERT(0x813CF38); }
    /* 0813CF38: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_813CF2C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_813CF2C);
    LR = return_address;
}

/*
 * sub_813CF2C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CF2C(void) {
    sub_813CF2C_typed(R0);
    return DONE;
}

/* ── sub_813CF3C ── */
/*
 * sub_813CF3C: Proposed name: pet_setCurNaviStatByte24On_813CF3C. Sets one fixed flag byte in the selected PET
 * navi's stats record to 1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF3C-0813CF4C
 * THUMB, bn6f asm37_0.s:3738). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF3C_typed) */
static Next L_sub_813CF3C(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF3C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CF3E: mov r0, #0 */
    r0 = 0;
    /* 0813CF40: mov r1, #0x24 */
    r1 = 0x24;
    /* 0813CF42: mov r2, #1 */
    r2 = 1;
    /* 0813CF44: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    { R0 = r0; R1 = r1; R2 = r2;  LR = (u32)0x813CF48 | 1u; CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF48);  lr = LR; RET_ASSERT(0x813CF48); }
    /* 0813CF48: pop {pc} */
    { u32 a = SP;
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
static void sub_813CF3C_typed(void) {
    u32 return_address = LR;
    run(L_sub_813CF3C);
    LR = return_address;
}

/*
 * sub_813CF3C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813CF3C(void) {
    sub_813CF3C_typed();
    return DONE;
}

/* ── pet_addCurNaviStat18 ── */
/*
 * pet_addCurNaviStat18: Adds a signed delta to the PET navi's NaviStats byte at offset 0x18, capping the result
 * at 7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF4C-0813CF6C
 * THUMB, bn6f asm37_0.s:3752). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is pet_addCurNaviStat18_typed) */
static Next L_pet_addCurNaviStat18(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 0813CF4C: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0813CF4E: mov r4, r0 */
    r4 = r0;
    /* 0813CF50: mov r0, #0 */
    r0 = 0;
    /* 0813CF52: mov r1, #0x18 */
    r1 = 0x18;
    /* 0813CF54: bl GetCurPETNaviStatsByte // (int a1, int a2) -> u8 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R2, R4) LR = (u32)0x813CF58 | 1u; CALL_LEAF(GetCurPETNaviStatsByte, 0x813CF58); SYNC_CHECK(0x813CF58, R2, R4); r0 = R0; lr = LR; RET_ASSERT(0x813CF58); }
    /* 0813CF58: mov r3, r0 */
    r3 = r0;
    /* 0813CF5A: mov r0, #0 */
    r0 = 0;
    /* 0813CF5C: mov r1, #0x18 */
    r1 = 0x18;
    /* 0813CF5E: add r2, r3, r4 */
    r2 = r3 + r4;
    /* 0813CF60: cmp r2, #7 */
    if ((s32)r2 <= (s32)7) goto L_0813CF66;
    /* 0813CF62: ble loc_813CF66 */
    /* 0813CF64: mov r2, #7 */
    r2 = 7;
L_0813CF66:;
    /* 0813CF66: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4) LR = (u32)0x813CF6A | 1u; CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF6A); SYNC_CHECK(0x813CF6A, R4); lr = LR; RET_ASSERT(0x813CF6A); }
    /* 0813CF6A: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void pet_addCurNaviStat18_typed(u32 signed_delta) {
    R0 = signed_delta;
    u32 return_address = LR;
    run(L_pet_addCurNaviStat18);
    LR = return_address;
}

/*
 * pet_addCurNaviStat18(r0 = signed_delta) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next pet_addCurNaviStat18(void) {
    pet_addCurNaviStat18_typed(R0);
    return DONE;
}

/* ── pet_addCurNaviStatsByteCapped7 ── */
/*
 * pet_addCurNaviStatsByteCapped7: Adds r0 to a byte field (offset 0x19) of the currently selected PET navi's
 * NaviStats, clamping the result to a maximum of 7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF6C-0813CF8C
 * THUMB, bn6f asm37_0.s:3774). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is pet_addCurNaviStatsByteCapped7_typed) */
static Next L_pet_addCurNaviStatsByteCapped7(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 0813CF6C: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0813CF6E: mov r4, r0 */
    r4 = r0;
    /* 0813CF70: mov r0, #0 */
    r0 = 0;
    /* 0813CF72: mov r1, #0x19 */
    r1 = 0x19;
    /* 0813CF74: bl GetCurPETNaviStatsByte // (int a1, int a2) -> u8 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R2, R4) LR = (u32)0x813CF78 | 1u; CALL_LEAF(GetCurPETNaviStatsByte, 0x813CF78); SYNC_CHECK(0x813CF78, R2, R4); r0 = R0; lr = LR; RET_ASSERT(0x813CF78); }
    /* 0813CF78: mov r3, r0 */
    r3 = r0;
    /* 0813CF7A: mov r0, #0 */
    r0 = 0;
    /* 0813CF7C: mov r1, #0x19 */
    r1 = 0x19;
    /* 0813CF7E: add r2, r3, r4 */
    r2 = r3 + r4;
    /* 0813CF80: cmp r2, #7 */
    if ((s32)r2 <= (s32)7) goto L_0813CF86;
    /* 0813CF82: ble loc_813CF86 */
    /* 0813CF84: mov r2, #7 */
    r2 = 7;
L_0813CF86:;
    /* 0813CF86: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4) LR = (u32)0x813CF8A | 1u; CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF8A); SYNC_CHECK(0x813CF8A, R4); lr = LR; RET_ASSERT(0x813CF8A); }
    /* 0813CF8A: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void pet_addCurNaviStatsByteCapped7_typed(u32 amount) {
    R0 = amount;
    u32 return_address = LR;
    run(L_pet_addCurNaviStatsByteCapped7);
    LR = return_address;
}

/*
 * pet_addCurNaviStatsByteCapped7(r0 = amount) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next pet_addCurNaviStatsByteCapped7(void) {
    pet_addCurNaviStatsByteCapped7_typed(R0);
    return DONE;
}

/* ── petSetCurNaviStatId ── */
/*
 * petSetCurNaviStatId: Writes a supplied stat-record ID into the selected PET Navi's stats.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CF8C-0813D41C THUMB, bn6f asm37_0.s:3796). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is petSetCurNaviStatId_typed) */
static Next L_petSetCurNaviStatId(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF8C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813CF8E: mov r2, r0 */
    r2 = r0;
    /* 0813CF90: mov r0, #0 */
    r0 = 0;
    /* 0813CF92: mov r1, #0x1a */
    r1 = 0x1A;
    /* 0813CF94: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    { R0 = r0; R1 = r1; R2 = r2;  LR = (u32)0x813CF98 | 1u; CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF98);  lr = LR; RET_ASSERT(0x813CF98); }
    /* 0813CF98: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
static void petSetCurNaviStatId_typed(u32 statrecordid) {
    R0 = statrecordid;
    u32 return_address = LR;
    run(L_petSetCurNaviStatId);
    LR = return_address;
}

/*
 * petSetCurNaviStatId(r0 = statrecordid) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next petSetCurNaviStatId(void) {
    petSetCurNaviStatId_typed(R0);
    return DONE;
}

/* ── ow_checkSecretCode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_ow_checkSecretCode(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

/* Lookup outcome, reported back to the caller. */
enum {
    SECRET_STATUS_NOT_FOUND = 0,
    SECRET_STATUS_FOUND = 1,
    SECRET_STATUS_ALREADY_ENTERED = 2,
};

/* Results of the secret-code lookup. */
typedef struct {
    u32 status;      /* SECRET_STATUS_* */
    u32 value_a;     /* table byte 0 of the matched entry */
    u32 value_b;     /* table byte 2 of the matched entry */
    u32 value_c;     /* table byte 1 of the matched entry */
    u32 event_flag;  /* secret-code event flag that was set */
} SecretCodeResult;

enum {
    SECRET_FLAG_BASE = 0x2620,           /* event flags for secret codes start here */
    SECRET_CODE_START_BYTE = 4,          /* the code bytes start 4 bytes into an entry */
    SECRET_CODE_LEN = 8,                 /* bytes compared per entry */
    SECRET_TABLE_END = 0xFF,             /* first byte of the terminating entry */
    SECRET_NO_VALUE = 0xFF,              /* filler for unused results */
};

/* True if the 8 input bytes, mapped through the translation table, equal the entry's code. */
static bool secret_code_matches(u8 *entry, u8 *input) {
    for (u32 i = 0; i < SECRET_CODE_LEN; i++) {
        u8 expected = entry[SECRET_CODE_START_BYTE + i];
        u8 translated = byte_813D410[input[i]];
        if (expected != translated)
            return false;
    }
    return true;
}

/* Walks the secret-code table for the input. The first matching entry that has not
 * been entered yet sets its event flag and returns its data. An entry that was already
 * entered returns SECRET_STATUS_ALREADY_ENTERED. No match returns SECRET_STATUS_NOT_FOUND. */
static SecretCodeResult check_secret_code_ow_checkSecretCode(u8 *input) {
    SecretCodeResult res;
    const Rec_byte_813CF9C *entry = byte_813CF9C;
    u32 index = 0;

    /* Not found: status not found, everything else filler. */
    res.status = SECRET_STATUS_NOT_FOUND;
    res.value_a = SECRET_NO_VALUE;
    res.value_b = SECRET_NO_VALUE;
    res.value_c = SECRET_NO_VALUE;
    res.event_flag = SECRET_NO_VALUE;

    while (entry->unk_00 != SECRET_TABLE_END) {
        if (secret_code_matches((u8 *)entry, input)) {
            u32 flag = SECRET_FLAG_BASE + index;

            if (!call_TestEventFlag_ow_checkSecretCode(flag)) {
                /* Already entered: status already entered, everything else filler. */
                res.status = SECRET_STATUS_ALREADY_ENTERED;
                res.value_a = SECRET_NO_VALUE;
                res.value_b = SECRET_NO_VALUE;
                res.value_c = SECRET_NO_VALUE;
                res.event_flag = SECRET_NO_VALUE;
                return res;
            }

            /* First entry: set its flag and return its data. */
            call_SetEventFlag(flag);
            res.status = SECRET_STATUS_FOUND;
            res.value_a = entry->unk_00;
            res.value_b = entry->unk_02;
            res.value_c = entry->unk_01;
            res.event_flag = flag;
            return res;
        }
        index++;
        entry += 1;
    }
    return res;
}

/* ow_checkSecretCode: input pointer -> results (the original restores the other registers) */
Next ow_checkSecretCode(void) {
    SecretCodeResult res = check_secret_code_ow_checkSecretCode(G(u8, R0));
    R0 = res.status;
    R1 = res.value_a;
    R2 = res.value_b;
    R3 = res.value_c;
    R4 = res.event_flag;
    RETURN_TO_CALLER();
}

/* ── sub_813D48C ── */
/*
 * sub_813D48C: Bug Frag trader tier roll: indexes a table, rolls GetRNG & 0xF and consults byte_813D500 (the
 * tier table, all zero , so no special tier adjustment); costs are dword_813D4FC = {10, 20, 30, 50}.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D48C-0813D510 THUMB, bn6f asm37_0.s:4007). Contract: inputs r0 r5 r6 r8 r9 r10 r11 r12 lr; outputs r0 r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D48C_typed) */
static Next L_sub_813D48C(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; LR = lr; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0813D48C: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0813D48E: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0813D490: bl bugFrag_getStoredValue_802D15E */
    {  SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x813D494 | 1u; CALL_LEAF(bugFrag_getStoredValue_802D15E, 0x813D494); SYNC_CHECK(0x813D494, R2, R3, R4, R5, R6, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x813D494); }
    /* 0813D494: mov r2, r0 */
    r2 = r0;
    /* 0813D496: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0813D498: ldr r3, off_813D4F4 // =dword_813D4FC */
    r3 = A_dword_813D4FC;
    /* 0813D49A: ldrb r3, [r3,r0] */
    r3 = LD8(r3 + r0);
    /* 0813D49C: sub r2, r2, r3 */
    { u32 a = r2, b = r3; r2 = a - b;
      if ((s32)a >= (s32)b) goto L_0813D4A4; }
    /* 0813D49E: bge loc_813D4A4 */
    /* 0813D4A0: mov r7, #0 */
    r7 = 0;
    /* 0813D4A2: b loc_813D4CC */
    goto L_0813D4CC;
L_0813D4A4:;
    /* 0813D4A4: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0813D4A6: mov r0, r2 */
    r0 = ADDS(r2, 0);
    nz = r0;
    /* 0813D4A8: bl sub_802D158 */
    { R0 = r0; SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x813D4AC | 1u; CALL_LEAF(sub_802D158, 0x813D4AC); SYNC_CHECK(0x813D4AC, R2, R3, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x813D4AC); }
    /* 0813D4AC: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0813D4AE: mov r7, #1 */
    r7 = 1;
    /* 0813D4B0: ldr r4, off_813D4E0 // =off_813D4E4 */
    r4 = A_off_813D4E4;
    /* 0813D4B2: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0813D4B4: ldr r4, [r4,r0] */
    r4 = LD32(r4 + r0);
    /* 0813D4B6: bl GetRNG // () -> u32? */
    { R7 = r7; SYNC_SNAP(R4, R5, R6) LR = (u32)0x813D4BA | 1u; CALL_LEAF(GetRNG, 0x813D4BA); SYNC_CHECK(0x813D4BA, R4, R5, R6); r0 = R0; r2 = R2; r3 = R3; lr = LR; v = cpu.v; RET_ASSERT(0x813D4BA); }
    /* 0813D4BA: mov r1, #0xf */
    r1 = 0xF;
    /* 0813D4BC: and r0, r1 */
    r0 = r0 & r1;
    /* 0813D4BE: ldr r1, off_813D4F8 // =byte_813D500 */
    r1 = A_byte_813D500;
    /* 0813D4C0: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0813D4C2: lsl r0, r0, #2 */
    { u32 t = (r0 << 2); c = ((r0 >> 30) & 1); r0 = t; }
    nz = r0;
    /* 0813D4C4: ldr r1, off_813D4D0 // =off_813D4D4 */
    r1 = A_off_813D4D4;
    /* 0813D4C6: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0813D4C8: mov lr, pc */
    lr = 0x813D4CC;
    /* 0813D4CA: bx r1 */
    { u32 x_ = r1; R0 = r0; R1 = r1; R4 = r4; LR = lr; cpu.nz = nz; cpu.c = c;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; if (__builtin_expect(cpu.ret != (u32)0x813D4CC, 0)) {  RET_MISMATCH(0x813D4CC); } }
L_0813D4CC:;
    /* 0813D4CC: mov r0, r7 */
    r0 = r7;
    /* 0813D4CE: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, r6, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D48C_typed(u32 a0, u32 a5, u32 a6, u32 a8, u32 a9, u32 a11, u32 a12) {
    R0 = a0;
    R5 = a5;
    R6 = a6;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_sub_813D48C);
    LR = return_address;
    return R0;
}

/*
 * sub_813D48C(r0 = a0, r5 = a5, r6 = a6, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> r0. The other results its
 * contract lists (r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D48C(void) {
    R0 = sub_813D48C_typed(R0, R5, R6, R8, R9, R11, R12);
    return DONE;
}

/* ── sub_813D510 ── */
/*
 * sub_813D510: Bug Frag trader item roll (first): GetRNG & 0xF picks the item, re-rolled while the table says
 * 0xFF; then a second GetRNG & 3 picks the chip code (added to the item index).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D510-0813D568 THUMB, bn6f asm37_0.s:4072). Contract: inputs r4 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D510_typed) */
static Next L_sub_813D510(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0813D510:;
    /* 0813D510: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0813D512: bl GetRNG // () -> u32? */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x813D516 | 1u; CALL_LEAF(GetRNG, 0x813D516); SYNC_CHECK(0x813D516, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x813D516); }
    /* 0813D516: mov r1, #0xf */
    r1 = 0xF;
    /* 0813D518: and r0, r1 */
    r0 = r0 & r1;
    /* 0813D51A: mov r6, r0 */
    r6 = r0;
    /* 0813D51C: mov r3, #0 */
    r3 = 0;
L_0813D51E:;
    /* 0813D51E: mov r0, #0xc */
    r0 = 0xC;
    /* 0813D520: mul r0, r3 */
    r0 = r0 * r3;
    /* 0813D522: add r5, r4, r0 */
    r5 = r4 + r0;
    /* 0813D524: ldrb r0, [r5] */
    r0 = LD8(r5);
    /* 0813D526: cmp r0, #0xff */
    if (r0 == 0xFF) goto L_0813D538;
    /* 0813D528: beq loc_813D538 */
    /* 0813D52A: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_0813D534;
    /* 0813D52C: bne loc_813D534 */
    /* 0813D52E: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0813D530: cmp r0, r6 */
    if ((s32)r0 > (s32)r6) goto L_0813D538;
    /* 0813D532: bgt loc_813D538 */
L_0813D534:;
    /* 0813D534: add r3, #1 */
    r3 = r3 + 1;
    /* 0813D536: b loc_813D51E */
    goto L_0813D51E;
L_0813D538:;
    /* 0813D538: ldrb r1, [r5] */
    r1 = LD8(r5);
    /* 0813D53A: ldrh r2, [r5,#2] */
    r2 = LD16(r5 + 2);
    /* 0813D53C: push {r0-r2,r4} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r4);
    }
    /* 0813D53E: mov r4, #0 */
    r4 = 0;
    /* 0813D540: mov r6, #0 */
    r6 = 0;
    /* 0813D542: mov r0, r2 */
    r0 = r2;
    /* 0813D544: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    { R0 = r0; SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x813D548 | 1u; CALL_LEAF(getChip8021DA8, 0x813D548); SYNC_CHECK(0x813D548, R3, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x813D548); }
    /* 0813D548: mov r7, r0 */
    r7 = r0;
    /* 0813D54A: bl GetRNG // () -> u32? */
    { R7 = r7; SYNC_SNAP(R4, R5, R6) LR = (u32)0x813D54E | 1u; CALL_LEAF(GetRNG, 0x813D54E); SYNC_CHECK(0x813D54E, R4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x813D54E); }
    /* 0813D54E: mov r1, #3 */
    r1 = 3;
    /* 0813D550: and r0, r1 */
    r0 = r0 & r1;
    /* 0813D552: add r6, r6, r0 */
    r6 = r6 + r0;
L_0813D554:;
    /* 0813D554: ldrb r3, [r7,r6] */
    r3 = LD8(r7 + r6);
    /* 0813D556: cmp r3, #0xff */
    nz = SUBS(r3, 0xFF);
    /* 0813D558: bne loc_813D564 */
    if (COND_NE) goto L_0813D564;
    /* 0813D55A: add r6, #1 */
    r6 = r6 + 1;
    /* 0813D55C: cmp r6, #0 */
    if ((s32)r6 <= (s32)0) goto L_0813D554;
    /* 0813D55E: ble loc_813D554 */
    /* 0813D560: mov r6, #0 */
    r6 = 0;
    /* 0813D562: b loc_813D554 */
    goto L_0813D554;
L_0813D564:;
    /* 0813D564: pop {r0-r2,r4} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      r2 = LD32(a + 8);
      r4 = LD32(a + 12);
      SP = a + 16;
    }
    /* 0813D566: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D510_typed(u32 a4) {
    R4 = a4;
    u32 return_address = LR;
    run(L_sub_813D510);
    LR = return_address;
    return R0;
}

/*
 * sub_813D510(r4 = a4) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D510(void) {
    R0 = sub_813D510_typed(R4);
    return DONE;
}

/* ── sub_813D568 ── */
/*
 * sub_813D568: Bug Frag trader item roll (second): GetRNG & 0xF, re-rolled on 0xFF; variant gate cmp r0,#1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D568-0813D598 THUMB, bn6f asm37_0.s:4125). Contract: inputs r4 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D568_typed) */
static Next L_sub_813D568(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0813D568:;
    /* 0813D568: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0813D56A: bl GetRNG // () -> u32? */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x813D56E | 1u; CALL_LEAF(GetRNG, 0x813D56E); SYNC_CHECK(0x813D56E, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x813D56E); }
    /* 0813D56E: mov r1, #0xf */
    r1 = 0xF;
    /* 0813D570: and r0, r1 */
    r0 = r0 & r1;
    /* 0813D572: mov r6, r0 */
    r6 = r0;
    /* 0813D574: mov r3, #0 */
    r3 = 0;
L_0813D576:;
    /* 0813D576: mov r0, #0xc */
    r0 = 0xC;
    /* 0813D578: mul r0, r3 */
    r0 = r0 * r3;
    /* 0813D57A: add r5, r4, r0 */
    r5 = r4 + r0;
    /* 0813D57C: ldrb r0, [r5] */
    r0 = LD8(r5);
    /* 0813D57E: cmp r0, #0xff */
    nz = SUBS(r0, 0xFF);
    /* 0813D580: beq loc_813D590 */
    if (COND_EQ) goto L_0813D590;
    /* 0813D582: cmp r0, #1 */
    if (r0 != 1) goto L_0813D58C;
    /* 0813D584: bne loc_813D58C */
    /* 0813D586: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0813D588: cmp r0, r6 */
    nz = SUBS(r0, r6);
    /* 0813D58A: bgt loc_813D590 */
    if (COND_GT) goto L_0813D590;
L_0813D58C:;
    /* 0813D58C: add r3, #1 */
    r3 = r3 + 1;
    /* 0813D58E: b loc_813D576 */
    goto L_0813D576;
L_0813D590:;
    /* 0813D590: ldrb r1, [r5] */
    r1 = LD8(r5);
    /* 0813D592: ldrh r2, [r5,#2] */
    r2 = LD16(r5 + 2);
    /* 0813D594: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D568_typed(u32 a4) {
    R4 = a4;
    u32 return_address = LR;
    run(L_sub_813D568);
    LR = return_address;
    return R0;
}

/*
 * sub_813D568(r4 = a4) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D568(void) {
    R0 = sub_813D568_typed(R4);
    return DONE;
}

/* ── sub_813D598 ── */
/*
 * sub_813D598: Bug Frag trader item roll (third): GetRNG & 0xF, re-rolled on 0xFF; variant gate cmp r0,#2.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D598-0813D5C8 THUMB, bn6f asm37_0.s:4157). Contract: inputs r4 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D598_typed) */
static Next L_sub_813D598(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0813D598:;
    /* 0813D598: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0813D59A: bl GetRNG // () -> u32? */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x813D59E | 1u; CALL_LEAF(GetRNG, 0x813D59E); SYNC_CHECK(0x813D59E, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x813D59E); }
    /* 0813D59E: mov r1, #0xf */
    r1 = 0xF;
    /* 0813D5A0: and r0, r1 */
    r0 = r0 & r1;
    /* 0813D5A2: mov r6, r0 */
    r6 = r0;
    /* 0813D5A4: mov r3, #0 */
    r3 = 0;
L_0813D5A6:;
    /* 0813D5A6: mov r0, #0xc */
    r0 = 0xC;
    /* 0813D5A8: mul r0, r3 */
    r0 = r0 * r3;
    /* 0813D5AA: add r5, r4, r0 */
    r5 = r4 + r0;
    /* 0813D5AC: ldrb r0, [r5] */
    r0 = LD8(r5);
    /* 0813D5AE: cmp r0, #0xff */
    nz = SUBS(r0, 0xFF);
    /* 0813D5B0: beq loc_813D5C0 */
    if (COND_EQ) goto L_0813D5C0;
    /* 0813D5B2: cmp r0, #2 */
    if (r0 != 2) goto L_0813D5BC;
    /* 0813D5B4: bne loc_813D5BC */
    /* 0813D5B6: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0813D5B8: cmp r0, r6 */
    nz = SUBS(r0, r6);
    /* 0813D5BA: bgt loc_813D5C0 */
    if (COND_GT) goto L_0813D5C0;
L_0813D5BC:;
    /* 0813D5BC: add r3, #1 */
    r3 = r3 + 1;
    /* 0813D5BE: b loc_813D5A6 */
    goto L_0813D5A6;
L_0813D5C0:;
    /* 0813D5C0: ldrb r1, [r5] */
    r1 = LD8(r5);
    /* 0813D5C2: ldrh r2, [r5,#2] */
    r2 = LD16(r5 + 2);
    /* 0813D5C4: ldrb r3, [r5,#1] */
    r3 = LD8(r5 + 1);
    /* 0813D5C6: pop {r4-r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D598_typed(u32 a4) {
    R4 = a4;
    u32 return_address = LR;
    run(L_sub_813D598);
    LR = return_address;
    return R0;
}

/*
 * sub_813D598(r4 = a4) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D598(void) {
    R0 = sub_813D598_typed(R4);
    return DONE;
}

/* ── rfu_callVBlankHandler_813D5DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_814692C_result;
/* register form: generated wrapper: rfu_vblankTrampoline_814692C has no typed C interface yet */
static inline call_sub_814692C_result call_sub_814692C(void) {
    GUEST_CALL(rfu_vblankTrampoline_814692C);
    return (call_sub_814692C_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Runs rfu_vblankTrampoline_814692C. Its results (r4-r12) stay in the guest registers,
 * so this function only needs to make the call. */
static void run_sub_814692C(void) {
    call_sub_814692C();
}

/* rfu_callVBlankHandler_813D5DC: no arguments. Calls rfu_vblankTrampoline_814692C and returns to the caller,
 * leaving whatever registers rfu_vblankTrampoline_814692C set. */
Next rfu_callVBlankHandler_813D5DC(void) {
    run_sub_814692C();
    RETURN_TO_CALLER();
}

/* ── test0x200bc50_0x5_813D60C ── */
/* Index of the flag byte inside eS200BC50.pad_01. pad_01 starts at block offset 1, so the
 * flag byte at block offset 5 is pad_01[4]. */
enum { S200BC50_FLAG_PAD_INDEX = 4 };

/* Result of reading the flag byte: the value and the block address. */

/* Reads the flag byte of the eS200BC50 block.
 * Callers test it with TST, so the Z flag reports whether the byte is zero. */
FlagByteRead read_eS200BC50_flag_byte(void) {
    FlagByteRead result;
    result.block = A_eS200BC50;
    result.value = eS200BC50.pad_01[S200BC50_FLAG_PAD_INDEX];
    return result;
}

/* test0x200bc50_0x5_813D60C (inputs: lr; outputs: nz r0 r1)
 * Returns the flag byte and the eS200BC50 block address; N/Z set from the flag byte (TST, then Z). */
Next test0x200bc50_0x5_813D60C(void) {
    FlagByteRead read = read_eS200BC50_flag_byte();
    R0 = read.value;
    R1 = read.block;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkStatusByte_813D62C ── */
/* Store the low byte of value at eS200BC50 + 5 (byte_200BC55).
 * The original is a plain strb of r0; nothing else is read or written. */
void store_byte_200BC55(u8 value) {
    ST8(A_eS200BC50 + 5, value);
}

/* rfu_setLinkStatusByte_813D62C(r0 = value) -> nothing; r1 is clobbered and left unused. */
Next rfu_setLinkStatusByte_813D62C(void) {
    store_byte_200BC55((u8)R0);
    RETURN_TO_CALLER();
}

/* ── ow_checkJackInFlag ── */
/* Reads the jack-in flag byte. Returns it zero-extended, so the caller's
 * nz test checks whether the flag is set. */
u32 read_jack_in_flag(void) {
    return byte_2009470;
}

/* ow_checkJackInFlag: outputs r0 = jack-in flag, with N/Z set from it */
Next ow_checkJackInFlag(void) {
    R0 = read_jack_in_flag();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_checkIdMatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r12; } call_rfu_REQBN_softReset_and_checkID_result;
/* register form: generated wrapper: rfu_REQBN_softReset_and_checkID has no typed C interface yet */
static inline call_rfu_REQBN_softReset_and_checkID_result call_rfu_REQBN_softReset_and_checkID(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_REQBN_softReset_and_checkID);
    return (call_rfu_REQBN_softReset_and_checkID_result){ R0, R2, R3, R4, R5, R6, R7, R8, R12 };
}

/* ID the wireless adapter reports when it is present and responding. */
#define RFU_ADAPTER_ID 0x8001

/* Soft-reset the wireless adapter and read back its ID.
 * r6 is not used here; it is only handed on to the reset routine. */
static u32 reset_rfu_and_read_id(u32 r6) {
    return call_rfu_REQBN_softReset_and_checkID(r6).r0;
}

/* rfu_checkIdMatch(r6) -> flags: Z set if the adapter's ID matches.
 * r2-r8 and r12 are left as the reset routine leaves them. */
Next rfu_checkIdMatch(void) {
    u32 adapterId = reset_rfu_and_read_id(R6);
    SET_FLAGS_CMP(adapterId, RFU_ADAPTER_ID);
    RETURN_TO_CALLER();
}

/* ── dead_813D658 ── */
/*
 * dead_813D658
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813D658-0813D66C
 * THUMB, bn6f asm37_0.s:4319). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_813D658_typed) */
static Next L_dead_813D658(void) {
#define SAVE do { R4 = r4; } while (0)
#define LOAD do { r4 = R4; lr = LR; } while (0)
    u32 r4 = R4, lr = LR;
    /* 0813D658: push {r4, lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0813D65A: bl sub_8146E78 */
    {   LR = (u32)0x813D65E | 1u; CALL_LEAF(sub_8146E78, 0x813D65E);  r4 = R4; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x813D65E, 0)) {  RET_MISMATCH(0x813D65E); } }
    /* 0813D65E: pop {r4, pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * r6, r7, r8, r9, r11, r12, and LR is kept as GUEST_CALL keeps it
 */
static void dead_813D658_typed(u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_dead_813D658);
    LR = return_address;
}

/*
 * dead_813D658(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> nothing. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_813D658(void) {
    dead_813D658_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── sub_813D6DC ── */
/*
 * sub_813D6DC: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D6DC-0813D6F4 THUMB, bn6f asm37_0.s:4392). Contract: inputs lr; outputs nz c v r0 r1 r2 r4 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D6DC_typed) */
static Next L_sub_813D6DC(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; cpu.nz = nz; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; lr = LR; nz = cpu.nz; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR, nz = cpu.nz, c = cpu.c;
L_0813D6DC:;
    /* 0813D6DC: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0813D6DE: mov r0, #0 */
    r0 = 0;
    /* 0813D6E0: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    { R0 = r0; SYNC_SNAP(R2, R4) LR = (u32)0x813D6E4 | 1u; CALL_LEAF(getTableEntryPtr32_802D064, 0x813D6E4); SYNC_CHECK(0x813D6E4, R2, R4); r0 = R0; lr = LR; RET_ASSERT(0x813D6E4); }
    /* 0813D6E4: ldrb r4, [r0,#0xc] */
    r4 = LD8(r0 + 0xC);
    /* 0813D6E6: ldrb r2, [r0,#0xe] */
    r2 = LD8(r0 + 0xE);
    /* 0813D6E8: lsl r2, r2, #8 */
    r2 = (r2 << 8);
    /* 0813D6EA: orr r4, r2 */
    r4 = r4 | r2;
    /* 0813D6EC: lsl r1, r0, #0x10 */
    { u32 t = (r0 << 16); c = ((r0 >> 16) & 1); r1 = t; }
    /* 0813D6EE: orr r1, r4 */
    r1 = r1 | r4;
    nz = r1;
    /* 0813D6F0: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D6DC_typed(void) {
    u32 return_address = LR;
    run(L_sub_813D6DC);
    LR = return_address;
    return R0;
}

/*
 * sub_813D6DC() -> r0. The other results its contract lists (nz c v r1 r2 r4 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D6DC(void) {
    R0 = sub_813D6DC_typed();
    return DONE;
}

/* ── get_tableEntryNibbleWord ── */
/*
 * get_tableEntryNibbleWord: Reads four bytes of a 0x20-byte IWRAM table entry and packs them nibble-by-nibble
 * into a 16-bit value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D6F4-0813D714 THUMB, bn6f asm37_0.s:4411). Contract: inputs lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is get_tableEntryNibbleWord_typed) */
static Next L_get_tableEntryNibbleWord(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0813D6F4:;
    /* 0813D6F4: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813D6F6: mov r0, #0 */
    r0 = 0;
    /* 0813D6F8: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    { R0 = r0; SYNC_SNAP(R2, R3) LR = (u32)0x813D6FC | 1u; CALL_LEAF(getTableEntryPtr32_802D064, 0x813D6FC); SYNC_CHECK(0x813D6FC, R2, R3); r0 = R0; lr = LR; RET_ASSERT(0x813D6FC); }
    /* 0813D6FC: mov r2, #3 */
    r2 = 3;
    /* 0813D6FE: mov r1, #0 */
    r1 = 0;
L_0813D700:;
    /* 0813D700: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 0813D702: ldrb r3, [r0,r2] */
    r3 = LD8(r0 + r2);
    /* 0813D704: orr r1, r3 */
    r1 = r1 | r3;
    /* 0813D706: sub r2, #1 */
    r2 = SUBS(r2, 1);
    nz = r2;
    /* 0813D708: bge loc_813D700 */
    if (COND_GE) goto L_0813D700;
    /* 0813D70A: mov r3, #0 */
    r3 = 0;
    /* 0813D70C: lsl r3, r3, #0x10 */
    { u32 t = (r3 << 16); c = ((r3 >> 16) & 1); r3 = t; }
    /* 0813D70E: orr r1, r3 */
    r1 = r1 | r3;
    nz = r1;
    /* 0813D710: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 get_tableEntryNibbleWord_typed(void) {
    u32 return_address = LR;
    run(L_get_tableEntryNibbleWord);
    LR = return_address;
    return R0;
}

/*
 * get_tableEntryNibbleWord() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next get_tableEntryNibbleWord(void) {
    R0 = get_tableEntryNibbleWord_typed();
    return DONE;
}

/* ── sub_813D714 ── */
/*
 * sub_813D714: Proposed name: battle_readPackedTableEntry0_813D714. Reads entry 0 of the IWRAM table and
 * returns a 32-bit value packed from its byte at offset 0x11 (high part) and halfword at offset 0x14 (low
 * part).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D714-0813D750 THUMB, bn6f asm37_0.s:4433). Contract: inputs lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D714_typed) */
static Next L_sub_813D714(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; cpu.nz = nz; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; nz = cpu.nz; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR, nz = cpu.nz, c = cpu.c;
L_0813D714:;
    /* 0813D714: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813D716: mov r0, #0 */
    r0 = 0;
    /* 0813D718: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    { R0 = r0; SYNC_SNAP(R2) LR = (u32)0x813D71C | 1u; CALL_LEAF(getTableEntryPtr32_802D064, 0x813D71C); SYNC_CHECK(0x813D71C, R2); r0 = R0; lr = LR; RET_ASSERT(0x813D71C); }
    /* 0813D71C: ldrh r1, [r0,#0x14] */
    r1 = LD16(r0 + 0x14);
    /* 0813D71E: ldrb r2, [r0,#0x11] */
    r2 = LD8(r0 + 0x11);
    /* 0813D720: lsl r2, r2, #0x10 */
    { u32 t = (r2 << 16); c = ((r2 >> 16) & 1); r2 = t; }
    /* 0813D722: orr r1, r2 */
    r1 = r1 | r2;
    nz = r1;
    /* 0813D724: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D714_typed(void) {
    u32 return_address = LR;
    run(L_sub_813D714);
    LR = return_address;
    return R0;
}

/*
 * sub_813D714() -> r0. The other results its contract lists (nz c v r1 r2 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D714(void) {
    R0 = sub_813D714_typed();
    return DONE;
}

/* ── rfu_clearConnFlag ── */
/* Clear the RFU connection flag: a zero byte at eS200BC50 + 5.
 * Returns 0, which the original leaves in r1 (flags from MOVS r1, #0: N clear, Z set). */
#define RFU_CONN_FLAG_OFFSET 0x5

u32 clear_rfu_conn_flag(void) {
    ST8(A_eS200BC50 + RFU_CONN_FLAG_OFFSET, 0);
    return 0;
}

/* rfu_clearConnFlag(lr) -> r1 = 0, sets nz */
Next rfu_clearConnFlag(void) {
    R1 = clear_rfu_conn_flag();
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── link_RequestDisconnect_813D8C4 ── */
/* Link state value that asks the link layer to tear down the current connection. */
#define LINK_STATE_REQUEST_DISCONNECT 4

/* Request a link disconnect by storing the disconnect value into the link
 * state's request word. eLinkState sits at 0x20099D0, so the word at
 * A_dword_2009A28 is its Unk_58 field (0x58). */
void link_request_disconnect(void) {
    eLinkState.Unk_58 = LINK_STATE_REQUEST_DISCONNECT;
}

/* link_RequestDisconnect_813D8C4: no inputs or outputs, no flags */
Next link_RequestDisconnect_813D8C4(void) {
    link_request_disconnect();
    RETURN_TO_CALLER();
}

/* ── sub_813D90C ── */
/* Store the low byte of value into the byte at 0x0200BC57 (eS200BC50 + 7).
 * Used as a one-byte status/flag cell by the callers. */
static void set_byte_200BC57(u8 value) {
    ST8(A_eS200BC50 + 7, value);
}

/* sub_813D90C(r0 = value) -> (none); r1 is clobbered, as before. */
Next sub_813D90C(void) {
    set_byte_200BC57((u8)R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkCommand ── */
/* Result of rfu_setLinkCommand's typed core: the command value left in r0
 * and the previous command byte, which the adapter moves into r2. */
typedef struct {
    u32 r0;
    u32 previous_command;
} SetLinkCommandResult;

/* Store a new RFU link command byte. If it differs from the previous one,
 * clear the link status bytes that belong to the old command. */
static SetLinkCommandResult set_link_command(u32 command) {
    SetLinkCommandResult res;

    res.previous_command = eS200BC50.Index00;
    res.r0 = command;
    eS200BC50.Index00 = command;

    if (command != res.previous_command) {
        /* Command changed: reset the status bytes and halfword. */
        ST8(A_eS200BC50 + 0x2, 0);
        ST8(A_eS200BC50 + 0x3, 0);
        ST8(A_eS200BC50 + 0x4, 0);
        ST16(A_eS200BC50 + 0xA, 0);
        res.r0 = 0;
    }
    return res;
}

/* rfu_setLinkCommand(r0 = command) -> r0, r1, r2, flags.
 * Flags: Z and N are set from the result 0 on the changed path, and from the
 * compare on the unchanged path; C and V always come from the compare of
 * command against the previous command byte. */
Next rfu_setLinkCommand(void) {
    SetLinkCommandResult res = set_link_command(R0);
    SET_FLAGS_CMP(R0, res.previous_command);
    SET_FLAGS_NZ(0);
    R0 = res.r0;
    R1 = A_eS200BC50;
    R2 = res.previous_command;
    RETURN_TO_CALLER();
}

/* ── zeroFill_813D960 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_813D960(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero the 16-byte block at eS200BC50, but keep the byte at offset 7.
 * The original restores its saved registers from the stack, so both leave unchanged. */
#define ZERO_FILL_BLOCK_BYTES 0x10
/* byte 7 of the block is pad_01[6]: pad_01 starts at offset 1, after Index00 */
#define KEPT_BYTE_PAD_INDEX   6

void zero_fill_keep_byte(void) {
    u32 block = A_eS200BC50;
    u8 kept = eS200BC50.pad_01[KEPT_BYTE_PAD_INDEX];   /* save the byte that must survive */
    call_ZeroFillByWord_zeroFill_813D960(block, ZERO_FILL_BLOCK_BYTES);
    eS200BC50.pad_01[KEPT_BYTE_PAD_INDEX] = kept;      /* put it back after the clear */
}

/* zeroFill_813D960(): no computed results; the output is left by the ZeroFillByWord call. */
Next zeroFill_813D960(void) {
    zero_fill_keep_byte();
    RETURN_TO_CALLER();
}

/* ── rfu_setStateEnded ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_rfu_setLinkCommand_result_rfu_setStateEnded;
/* register form: generated wrapper: rfu_setLinkCommand has no typed C interface yet */
static inline call_rfu_setLinkCommand_result_rfu_setStateEnded call_rfu_setLinkCommand_rfu_setStateEnded(u32 r0) {
    R0 = r0;
    GUEST_CALL(rfu_setLinkCommand);
    return (call_rfu_setLinkCommand_result_rfu_setStateEnded){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* rfu_setStateEnded: sets the RFU link state to "ended" (9) and clears the
 * link command (0). The callee's result registers and flags are left as the
 * wrapper call produced them. */
#define RFU_STATE_ENDED_OFFSET 0x8   /* state halfword within eS200BC50 */
#define RFU_STATE_ENDED        9

void set_rfu_state_ended(void) {
    ST16(A_eS200BC50 + RFU_STATE_ENDED_OFFSET, RFU_STATE_ENDED);
    call_rfu_setLinkCommand_rfu_setStateEnded(0);
}

/* rfu_setStateEnded(lr) -> r0 r1 r2 nz c v, lr restored to the caller */
Next rfu_setStateEnded(void) {
    u32 caller_lr = LR;
    set_rfu_state_ended();
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkPhase ── */
/* Store the RFU link phase (a halfword) in the link-state block at eS200BC50. */
#define RFU_LINK_STATE_PHASE_OFFSET 0x8   /* word_200BC58 - eS200BC50 */

void set_link_phase(u16 phase) {
    ST16(A_eS200BC50 + RFU_LINK_STATE_PHASE_OFFSET, phase);
}

/* rfu_setLinkPhase(r0 = phase) */
Next rfu_setLinkPhase(void) {
    set_link_phase((u16)R0);
    RETURN_TO_CALLER();
}

/* ── e_stepState ── */
/*
 * e_stepState: Dispatches via a 2-entry thumb handler table indexed by eS200BC50+1, returns sub_813D9F4's value
 * (4 = done), otherwise calls sub_8146B70 as a per-step wait.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9AC-0813D9DC THUMB, bn6f asm37_0.s:4905). Contract: inputs v r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr;
 * outputs r0 r4.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_stepState_typed) */
static Next L_e_stepState(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; LR = lr; cpu.nz = nz; cpu.c = c; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; lr = LR; nz = cpu.nz; c = cpu.c; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR, nz = cpu.nz, c = cpu.c;
    /* 0813D9AC: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0813D9AE: ldr r0, off_813D9CC // =eS200BC50 */
    r0 = A_eS200BC50;
    /* 0813D9B0: ldrb r2, [r0,#0x1] // (byte_200BC51 - 0x200bc50) */
    r2 = LD8(r0 + 1);
    /* 0813D9B2: lsl r2, r2, #2 */
    { u32 t = (r2 << 2); c = ((r2 >> 30) & 1); r2 = t; }
    nz = r2;
    /* 0813D9B4: ldr r1, off_813D9D0 // =off_813D9D4 */
    r1 = A_off_813D9D4;
    /* 0813D9B6: ldr r1, [r1,r2] */
    r1 = LD32(r1 + r2);
    /* 0813D9B8: mov lr, pc */
    lr = 0x813D9BC;
    /* 0813D9BA: bx r1 */
    { u32 x_ = r1; R0 = r0; R1 = r1; R2 = r2; LR = lr; cpu.nz = nz; cpu.c = c;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r2 = R2; r4 = R4; lr = LR; nz = cpu.nz; c = cpu.c; if (__builtin_expect(cpu.ret != (u32)0x813D9BC, 0)) {  RET_MISMATCH(0x813D9BC); } }
    /* 0813D9BC: bl sub_813D9F4 */
    {  SYNC_SNAP(R1, R2) LR = (u32)0x813D9C0 | 1u; CALL_LEAF(sub_813D9F4, 0x813D9C0); SYNC_CHECK(0x813D9C0, R1, R2); r0 = R0; lr = LR; RET_ASSERT(0x813D9C0); }
    /* 0813D9C0: mov r4, r0 */
    r4 = r0;
    /* 0813D9C2: cmp r4, #4 */
    if (r4 == 4) goto L_0813D9CA;
    /* 0813D9C4: beq locret_813D9CA */
    /* 0813D9C6: bl e_copyStateIfChanged_8146B70 */
    { R4 = r4;  LR = (u32)0x813D9CA | 1u; CALL_LEAF(e_copyStateIfChanged_8146B70, 0x813D9CA);  r0 = R0; lr = LR; RET_ASSERT(0x813D9CA); }
L_0813D9CA:;
    /* 0813D9CA: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag v, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 e_stepState_typed(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12, u32 flag_v) {
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_e_stepState);
    LR = return_address;
    return R0;
}

/*
 * e_stepState(r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12, flag v =
 * flag_v) -> r0. The other results its contract lists (r4) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next e_stepState(void) {
    R0 = e_stepState_typed(R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.v);
    return DONE;
}

/* ── sub_813D9DC ── */
/*
 * sub_813D9DC: Proposed name: e_runTwoStepCallbacks_813D9DC. Runs two step helpers in sequence as one wrapper
 * call for the e step state machine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9DC-0813D9E8 THUMB, bn6f asm37_0.s:4934). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D9DC_typed) */
static Next L_sub_813D9DC(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813D9DC:;
    /* 0813D9DC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813D9DE: bl rfu_linkStateMachineTick_8148884 */
    {   LR = (u32)0x813D9E2 | 1u; CALL_DIRECT(rfu_linkStateMachineTick_8148884);  lr = LR; if (__builtin_expect(cpu.ret != (u32)0x813D9E2, 0)) {  RET_MISMATCH(0x813D9E2); } }
    /* 0813D9E2: bl sub_813DAF4 */
    {   LR = (u32)0x813D9E6 | 1u; CALL_LEAF(sub_813DAF4, 0x813D9E6);  lr = LR; RET_ASSERT(0x813D9E6); }
    /* 0813D9E6: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D9DC_typed(u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_sub_813D9DC);
    LR = return_address;
    return R0;
}

/*
 * sub_813D9DC(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D9DC(void) {
    R0 = sub_813D9DC_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── sub_813D9E8 ── */
/*
 * sub_813D9E8: Proposed name: link_tickShutdownAndLatchInput_813D9E8. Runs one step of the link shutdown state
 * machine and then latches the joypad keys.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9E8-0813D9F4 THUMB, bn6f asm37_0.s:4944). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D9E8_typed) */
static Next L_sub_813D9E8(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0813D9E8:;
    /* 0813D9E8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813D9EA: bl sub_8148FC0 */
    {   LR = (u32)0x813D9EE | 1u; CALL_DIRECT(sub_8148FC0);  lr = LR; if (__builtin_expect(cpu.ret != (u32)0x813D9EE, 0)) {  RET_MISMATCH(0x813D9EE); } }
    /* 0813D9EE: bl sub_813DAF4 */
    {   LR = (u32)0x813D9F2 | 1u; CALL_LEAF(sub_813DAF4, 0x813D9F2);  lr = LR; RET_ASSERT(0x813D9F2); }
    /* 0813D9F2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D9E8_typed(u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_sub_813D9E8);
    LR = return_address;
    return R0;
}

/*
 * sub_813D9E8(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D9E8(void) {
    R0 = sub_813D9E8_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── sub_813D9F4 ── */
/*
 * sub_813D9F4: Proposed name: e_checkUniConnectionDone_813D9F4. Reports whether the link connection state has
 * reached the ready or finished level, returning 4 when it has and 2 otherwise.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9F4-0813DA0C THUMB, bn6f asm37_0.s:4954). Contract: inputs lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D9F4_typed) */
static Next L_sub_813D9F4(void) {
#define SAVE do { R0 = r0; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r4 = R4, lr = LR;
    /* 0813D9F4: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813D9F6: mov r4, #2 */
    r4 = 2;
    /* 0813D9F8: ldr r0, off_813DA08 // =uniConnectionState */
    r0 = A_uniConnectionState;
    /* 0813D9FA: ldrb r0, [r0] */
    r0 = LD8(r0);
    /* 0813D9FC: cmp r0, #1 */
    if ((s32)r0 <= (s32)1) goto L_0813DA02;
    /* 0813D9FE: ble loc_813DA02 */
    /* 0813DA00: mov r4, #4 */
    r4 = 4;
L_0813DA02:;
    /* 0813DA02: mov r0, r4 */
    r0 = r4;
    /* 0813DA04: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813D9F4_typed(void) {
    u32 return_address = LR;
    run(L_sub_813D9F4);
    LR = return_address;
    return R0;
}

/*
 * sub_813D9F4() -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813D9F4(void) {
    R0 = sub_813D9F4_typed();
    return DONE;
}

/* ── sub_813DA0C ── */
/*
 * sub_813DA0C: Proposed name: e_tickOrRestoreStateBuffers_813DA0C. Runs one step of the e state machine when
 * its active flag is set, otherwise copies two saved 16-word buffers back into the e state area.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813DA0C-0813DA84 THUMB, bn6f asm37_0.s:4973). Contract: inputs v r3 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs
 * -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813DA0C_typed) */
static Next L_sub_813DA0C(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR;
    /* 0813DA0C: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0813DA0E: ldr r4, off_813DB0C // =eStruct203F7D8 */
    r4 = A_eStruct203F7D8;
    /* 0813DA10: mov r0, #2 */
    r0 = 2;
    /* 0813DA12: strb r0, [r4,#0x1] // (eStruct203F7D8+1 - 0x203f7d8) */
    ST8(r4 + (A_eStruct203F7D8 + 1 - 0x203F7D8), r0);
    /* 0813DA14: ldrb r0, [r4] */
    r0 = LD8(r4);
    /* 0813DA16: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_0813DA22;
    /* 0813DA18: beq loc_813DA22 */
    /* 0813DA1A: bl e_stepState */
    { R4 = r4;  LR = (u32)0x813DA1E | 1u; CALL_LEAF(e_stepState, 0x813DA1E);  r0 = R0; lr = LR; RET_ASSERT(0x813DA1E); }
    /* 0813DA1E: strb r0, [r4,#0x1] // (eStruct203F7D8+1 - 0x203f7d8) */
    ST8(r4 + (A_eStruct203F7D8 + 1 - 0x203F7D8), r0);
    /* 0813DA20: b locret_813DA36 */
    goto L_0813DA36;
L_0813DA22:;
    /* 0813DA22: ldr r0, off_813DB10 // =eStruct2036780 */
    r0 = A_eStruct2036780;
    /* 0813DA24: ldr r1, off_813DB14 // =unk_20399F0 */
    r1 = A_unk_20399F0;
    /* 0813DA26: mov r2, #0x10 */
    r2 = 0x10;
    /* 0813DA28: bl CopyWords // (src: *const u32, mut_dest: *mut u32, size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4) LR = (u32)0x813DA2C | 1u; CALL_LEAF(CopyWords, 0x813DA2C); SYNC_CHECK(0x813DA2C, R4); lr = LR; RET_ASSERT(0x813DA2C); }
    /* 0813DA2C: ldr r0, off_813DB18 // =eStruct2036780 */
    r0 = A_eStruct2036780;
    /* 0813DA2E: ldr r1, off_813DB1C // =unk_2039A00 */
    r1 = A_unk_2039A00;
    /* 0813DA30: mov r2, #0x10 */
    r2 = 0x10;
    /* 0813DA32: bl CopyWords // (src: *const u32, mut_dest: *mut u32, size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4) LR = (u32)0x813DA36 | 1u; CALL_LEAF(CopyWords, 0x813DA36); SYNC_CHECK(0x813DA36, R4); lr = LR; RET_ASSERT(0x813DA36); }
L_0813DA36:;
    /* 0813DA36: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r3,
 * r5, r6, r7, r8, r9, r11, r12, flag v, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813DA0C_typed(u32 a3, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12, u32 flag_v) {
    R3 = a3;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_sub_813DA0C);
    LR = return_address;
}

/*
 * sub_813DA0C(r3 = a3, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12, flag v = flag_v) ->
 * nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813DA0C(void) {
    sub_813DA0C_typed(R3, R5, R6, R7, R8, R9, R11, R12, cpu.v);
    return DONE;
}

/* ── rfu_clearLinkPacketQueue ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord_rfu_clearLinkPacketQueue(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size in bytes of the link packet queue buffer that rfu_clearLinkPacketQueue zeroes. */
#define LINK_PACKET_QUEUE_BYTES 0x10

/* Zero the whole link packet queue, one word at a time. */
static void clear_link_packet_queue(void) {
    call_ZeroFillByWord_rfu_clearLinkPacketQueue(A_byte_2010290, LINK_PACKET_QUEUE_BYTES);
}

/* rfu_clearLinkPacketQueue(): 0813DA84, bn6f asm37_0.s:5039. No register inputs or outputs of its own. */
Next rfu_clearLinkPacketQueue(void) {
    clear_link_packet_queue();
    RETURN_TO_CALLER();
}

/* ── startScreen_runJumpTable_813DA94 ── */
/* startScreen_runJumpTable_813DA94: 0813DA94-0813DAC0 THUMB, bn6f asm37_0.s:4839
 *
 * Runs the start-screen state handler selected by the state byte at
 * eS200BC50+2. State 8 means "no handler". Otherwise the handler's code address
 * is read from the table at off_813DAB8 (indexed by the raw state byte, as the
 * original does) and called. Returns 1 if no handler was called, 0 if one was. */

/* register form: the handler is entered with r0 = its code address, r1 = the
 * state byte, r4 = 1 and r5 = eS200BC50, which the original sets before the
 * call. C cannot name those entry registers except through this helper. r4 and
 * r5 are restored afterwards, as the original's pop restores them. */
static void call_state_handler(u32 handler_addr, u32 state) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R4 = 1;
    R5 = A_eS200BC50;
    GUEST_CALL_ADDR(handler_addr);
    R4 = saved_r4;
    R5 = saved_r5;
    (void)state;   /* state reaches the handler in r1 */
}

static u32 run_start_screen_state(void) {
    u32 state = LD8(A_eS200BC50 + 2);   /* byte_200BC52: current state */
    if (state == 8)
        return 1;                        /* no handler for this state */
    call_state_handler(off_813DAB8[state / sizeof(*off_813DAB8)], state);
    return 0;
}

Next startScreen_runJumpTable_813DA94(void) {
    R0 = run_start_screen_state();
    RETURN_TO_CALLER();
}

/* ── rfu_tryInitLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: crt0_start_800027C has no typed C interface yet */
static inline void call_crt0_start_800027C(void) {
    GUEST_CALL(crt0_start_800027C);
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r12; bool c, v; } call_rfu_initLinkSession_result;
/* register form: generated wrapper: rfu_initLinkSession has no typed C interface yet */
static inline call_rfu_initLinkSession_result call_rfu_initLinkSession(void) {
    GUEST_CALL(rfu_initLinkSession);
    return (call_rfu_initLinkSession_result){ R0, R2, R3, R4, R5, R6, R7, R8, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void store_byte_200BC55(u8 value);
/* generated wrapper: rfu_setLinkStatusByte_813D62C calls its typed function store_byte_200BC55 directly (C values, no guest registers) */
static inline void call_sub_813D62C(u32 value) {
    store_byte_200BC55((u8)value);
}

/* rfu_tryInitLink: 0813DAC0-0813DADC THUMB, bn6f asm37_0.s:4869.
 * Start the RFU and open a link session. If the session came up, add 4 to the
 * byte at link_state+2, then close with a zero argument to rfu_setLinkStatusByte_813D62C. */
static void try_init_link(Rec_try_init_link_link_state *link_state) {
    call_crt0_start_800027C();

    call_rfu_initLinkSession_result session = call_rfu_initLinkSession();
    if (session.r0 != 0) {
        u8 counter = link_state->unk_02;
        link_state->unk_02 = counter + 4;
    }

    call_sub_813D62C(0);
}

/* rfu_tryInitLink: inputs r5; no results of its own. The callees leave
 * r2 r3 r6 r7 r8 r12 as the original does. */
Next rfu_tryInitLink(void) {
    try_init_link(G(Rec_try_init_link_link_state, R5));
    RETURN_TO_CALLER();
}

/* ── sub_813DADC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; Rec_rfu_checkIdMatch_result_r5 *r5; u32 r6, r7, r8, r12; bool z, n; } call_rfu_checkIdMatch_result;
/* register form: generated wrapper: rfu_checkIdMatch has no typed C interface yet */
static inline call_rfu_checkIdMatch_result call_rfu_checkIdMatch(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_checkIdMatch);
    return (call_rfu_checkIdMatch_result){ R2, R3, R4, G(Rec_rfu_checkIdMatch_result_r5, R5), R6, R7, R8, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void store_byte_200BC55(u8 value);
/* generated wrapper: rfu_setLinkStatusByte_813D62C calls its typed function store_byte_200BC55 directly (C values, no guest registers) */
static inline void call_rfu_setLinkStatusByte_813D62C(u32 value) {
    store_byte_200BC55((u8)value);
}

/* Check result: the one captured call was out of domain, so nothing was compared. The report
 * shows no compile error or behaviour difference, and it does not say why the call was out of
 * domain. This version is still UNVERIFIED: it needs a capture that the harness can compare.
 * The only code change is that the store address now comes from r5 as rfu_checkIdMatch leaves
 * it, as in the original. */
#define RFU_CHECK_ID_VALUE 8       /* r6 value given to rfu_checkIdMatch */
#define RFU_RECORD_ID_OFFSET 2

enum {
    RFU_LINK_STATUS_NO_MATCH = 1,  /* rfu_checkIdMatch came back with Z set */
    RFU_LINK_STATUS_MATCH = 2,     /* rfu_checkIdMatch came back with Z clear */
};

/* Check the ID, store the resulting r6 value in the link record and set the
 * link status byte according to the result of the check.
 * The caller's r6 is returned unchanged. */
static u32 update_rfu_link_status(u32 caller_r6) {
    call_rfu_checkIdMatch_result match = call_rfu_checkIdMatch(RFU_CHECK_ID_VALUE);
    u32 status = match.z ? RFU_LINK_STATUS_NO_MATCH : RFU_LINK_STATUS_MATCH;

    match.r5->unk_02 = match.r6;
    call_rfu_setLinkStatusByte_813D62C(status);

    return caller_r6;
}

/* sub_813DADC(r5 = link record) -> r6 unchanged; r2 r3 r7 r8 r12 as left by the callees */
Next sub_813DADC(void) {
    R6 = update_rfu_link_status(R6);
    RETURN_TO_CALLER();
}

/* ── sub_813DAF4 ── */
/*
 * sub_813DAF4: Proposed name: input_latchJoypadKeysToStruct_813DAF4. Copies the current joypad key state into a
 * fixed input struct in memory.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813DAF4-0813DB24 THUMB, bn6f asm37_0.s:5124). Contract: inputs r10 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813DAF4_typed) */
static Next L_sub_813DAF4(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR;
    /* 0813DAF4: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0813DAF6: mov r0, r10 */
    r0 = r10;
    /* 0813DAF8: ldr r0, [r0,#oToolkit_JoypadPtr] */
    r0 = LD32(r0 + oToolkit_JoypadPtr);
    /* 0813DAFA: ldrh r1, [r0] */
    r1 = LD16(r0);
    /* 0813DAFC: ldr r0, off_813DB04 // =eStruct2036780 */
    r0 = A_eStruct2036780;
    /* 0813DAFE: strh r1, [r0] */
    ST16(r0, r1);
    /* 0813DB00: strh r1, [r0,#0xa] // (dword_2036788+2 - 0x2036780) */
    ST16(r0 + (A_dword_2036788 + 2 - 0x2036780), r1);
    /* 0813DB02: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813DAF4_typed(void) {
    u32 return_address = LR;
    run(L_sub_813DAF4);
    LR = return_address;
    return R0;
}

/*
 * sub_813DAF4() -> r0. The other results its contract lists (r1) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_813DAF4(void) {
    R0 = sub_813DAF4_typed();
    return DONE;
}

/* ── e_pickBre5TagBlock ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r7; bool z, n; } call_link_getModeSelector_803DD30_result;
/* register form: generated wrapper: link_getModeSelector_803DD30 has no typed C interface yet */
static inline call_link_getModeSelector_803DD30_result call_link_getModeSelector_803DD30(void) {
    GUEST_CALL(link_getModeSelector_803DD30);
    return (call_link_getModeSelector_803DD30_result){ R0, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* e_pickBre5TagBlock: choose which BRE5 tag block to use.
 * r0 = index (shifted left by 2 into r7 before the callee runs), r1 = flag,
 * r2 = kept unchanged when the block tag does not match.
 * Returns the chosen block address (or BRE5_NO_BLOCK) in r0 and r2.
 *
 * The original's first pass over both slots only reads memory and does not
 * affect the result, so it is omitted. Its stack scratch is not reproduced. */

#define BRE5_TAG_MAGIC     0x42523545u  /* tag word at offset 0 of a BRE5 block */
#define BRE5_NO_BLOCK      0xFFu        /* returned when no block matches */
#define LINK_STATE_SLOT_A  0x38u        /* eLinkState+0x38: eCamera.unk_88 */
#define LINK_STATE_SLOT_B  0x3Cu        /* eLinkState+0x3C: eCamera.unk_8C */

typedef struct {
    u32 r0;   /* chosen block address, or BRE5_NO_BLOCK */
    u32 r2;   /* r2 after the call */
} PickResult;

static PickResult pick_bre5_tag_block(u32 flag, u32 r2_in) {
    PickResult out;

    /* The callee reads the table index from r7, which the adapter has set. */
    call_link_getModeSelector_803DD30_result mode = call_link_getModeSelector_803DD30();

    /* Its r7 output is the table offset used below. */
    u32 tableOffset = mode.r7;

    /* Use the callee's r0 when its Z flag is set, otherwise 1. Store it as a byte. */
    u8 selector = mode.z ? mode.r0 : 1;
    eStruct200F360 = selector;

    /* Slot A is current when the selector is nonzero, slot B otherwise. */
    u32 block = (selector != 0)
              ? LD32(A_eLinkState + LINK_STATE_SLOT_A)
              : LD32(A_eLinkState + LINK_STATE_SLOT_B);

    out.r2 = r2_in;
    if (LD32(block) != BRE5_TAG_MAGIC) {
        out.r0 = BRE5_NO_BLOCK;
        return out;
    }

    /* With a nonzero flag, only the high byte of the key is compared.
     * The original leaves r2 as the flag-derived mask on this path. */
    u32 keyMask = (flag != 0) ? 0xFF00u : 0xFFFFFFFFu;
    out.r2 = (flag != 0) ? 0xFF00u : 0u;

    u32 blockKey = LD16(block + 4);
    u32 tableKey = LD32(A_byte_813DBAC + tableOffset);
    out.r0 = ((blockKey & keyMask) == (tableKey & keyMask)) ? block : BRE5_NO_BLOCK;
    return out;
}

Next e_pickBre5TagBlock(void) {
    /* The original shifts the index into r7 before its call, and the callee
     * reads it there. Set it here, then restore the entry value, since the
     * original's pop restores r4-r7. */
    u32 entryR7 = R7;
    R7 = R0 << 2;
    PickResult res = pick_bre5_tag_block(R1, R2);
    R7 = entryR7;
    R0 = res.r0;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── sub_813DBC0 ── */
/* Initialize the record with three values, its signature, and a 60-frame timer. */
static void init_record(u16 value8, u16 value6, u16 value4) {
    const u32 record = A_dword_200B1B0;

    ST16(record + 8, value8);
    ST16(record + 6, value6);
    ST16(record + 4, value4);
    ST32(record, 0x42523545);
    ST16(record + 0xA, 60);
}

Next sub_813DBC0(void) {
    init_record((u16)R0, (u16)R1, (u16)R2);
    RETURN_TO_CALLER();
}
