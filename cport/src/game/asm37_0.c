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

enum {
    TOOL_STATE_BUFFER_BYTES = 16,
};

/* Reset the tool state: clear its 16-bit value and zero-fill its buffer,
 * both reached through pointers held in the toolkit. */
void toolkit_reset_tool_state(void) {
    u16 *counter_ptr = eToolkit.Unk2004334_Ptr;
    *counter_ptr = 0;

    u8 *buffer_ptr = eToolkit.Unk200431c_Ptr;
    call_ZeroFillByByte_toolkit_resetToolState_813B768(buffer_ptr, TOOL_STATE_BUFFER_BYTES);
}

/* toolkit_resetToolState_813B768: r10 = toolkit pointer, returns to lr. */
Next toolkit_resetToolState_813B768(void) {
    toolkit_reset_tool_state();
    RETURN_TO_CALLER();
}

/* ── battleObject_getByIndex_813B780 ── */
/* Size in bytes of one battle-object descriptor slot. */
enum { BATTLE_OBJECT_SLOT_SIZE = 0x10 };

/* Address of battle object slot `index`: the table holds BATTLE_OBJECT_SLOT_SIZE-byte
 * entries starting at StructArr_813944C. */
u8 *battle_object_slot_address(u32 index) {
    return StructArr_813944C + index * BATTLE_OBJECT_SLOT_SIZE;
}

/* battleObject_getByIndex_813B780(index) -> slot address, with the slot size as the second result */
Next battleObject_getByIndex_813B780(void) {
    R0 = (u32)(uintptr_t)battle_object_slot_address(R0);
    R2 = BATTLE_OBJECT_SLOT_SIZE;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchFromGlobalByte ── */
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);

/* Run the battle object's AI action chosen by the global dispatch byte, using the shared AI work
 * buffer. Returns what the AI dispatcher returns. */
u8 *run_ai_action_from_global_byte(u32 object_index) {
    return run_object_ai_action(object_index, byte_20096D8, unk_2009F00);
}

/* Same dispatch, for callers that take no result from it. */
void dispatch_ai_from_global_byte(u32 battleObject) {
    run_ai_action_from_global_byte(battleObject);
}

Next ai_dispatchFromGlobalByte(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R0 = (u32)(uintptr_t)run_ai_action_from_global_byte(R0);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIDispatchTable_813B7A0 ── */
u8 *battle_object_slot_address(u32 index);
EventFlagByte story_flag_test(u32 flag);
void copy_beast_sp_chip_data(u8 *src, u8 *dest);
void load_mask_column_major(u8 *mask, const u8 *stream);
void copy_grid_7x7_reversed(u8 *dest, const u8 *src);
void rotate_grid_counterclockwise(u8 *dest, const u8 *src);

#define CHIP_DATA_EVENT_FLAG_BASE 0x2660 /* one event flag per object index */

/* how the object's 7x7 grid data is copied into the work buffer */
enum { GRID_COPY_STRAIGHT = 0, GRID_COPY_COLUMNS_LAST_FIRST = 1, GRID_COPY_REVERSED = 2, GRID_COPY_ROTATED_CCW = 3 };

/* one 0x10-byte per-object slot, layout as this function uses it */
typedef struct {
    u8 pad_00[8];
    u8 *Data;        /* used while the object's event flag is clear */
    u8 *FlaggedData; /* used once the object's event flag is set */
} ObjectGridSlot;

/* Copy an object's grid data into the work buffer in the layout chosen by `action`.
 * The object's event flag selects which of its two data sets is used. Returns the buffer. */
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer) {
    ObjectGridSlot *slot = (ObjectGridSlot *)battle_object_slot_address(object_index);
    EventFlagByte flag = story_flag_test(CHIP_DATA_EVENT_FLAG_BASE + object_index);
    u8 *source;

    if (flag.value & flag.mask) {
        source = slot->FlaggedData;
    } else {
        source = slot->Data;
    }

    switch (action) {
    case GRID_COPY_STRAIGHT:
        copy_beast_sp_chip_data(source, buffer);
        break;
    case GRID_COPY_COLUMNS_LAST_FIRST:
        load_mask_column_major(buffer, source);
        break;
    case GRID_COPY_REVERSED:
        copy_grid_7x7_reversed(buffer, source);
        break;
    case GRID_COPY_ROTATED_CCW:
        rotate_grid_counterclockwise(buffer, source);
        break;
    default: /* past the end of the handler table: not used by the game */
        break;
    }
    return buffer;
}

/* battleObject_runAIDispatchTable_813B7A0(r0 = object index, r1 = action) -> r0 */
Next battleObject_runAIDispatchTable_813B7A0(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R0 = (u32)(uintptr_t)run_object_ai_action(R0, R1, G(u8, A_unk_2009F00));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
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
void copy_beast_sp_chip_data(u8 *src, u8 *dest) {
    call_CopyBytes(src, dest, BEAST_SP_CHIP_DATA_BYTES);
}

/* battleObject_copyBeastSpChipData_813B7EC(r7 = src, r4 = dest); r1 is left as CopyBytes leaves it. */
Next battleObject_copyBeastSpChipData_813B7EC(void) {
    copy_beast_sp_chip_data(G(u8, R7), G(u8, R4));
    RETURN_TO_CALLER();
}

/* ── battle_copy7x7ColumnsLastFirst_813B7FC ── */
/* The battle mask is a square grid of bytes, stored one line after another. */
enum { MASK_SIZE = 7 };

/* Loads the 7x7 mask from a byte stream. The stream holds the mask column by
 * column, starting with the last column and going top to bottom within each. */
void load_mask_column_major(u8 *mask, const u8 *stream) {
    for (s32 x = MASK_SIZE - 1; x >= 0; x--) {
        for (u32 y = 0; y < MASK_SIZE; y++) {
            mask[y * MASK_SIZE + x] = *stream++;
        }
    }
}

/* battle_copy7x7ColumnsLastFirst_813B7FC(r4 = dst, r7 = src). r5 and r6 are restored by the original's pop,
 * so the adapter leaves them untouched. */
Next battle_copy7x7ColumnsLastFirst_813B7FC(void) {
    load_mask_column_major(G(u8, R4), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── copy_reverse7x7Grid ── */
#define GRID_SIDE 7

/* Copy a 7x7 byte grid rotated by 180 degrees: the first source byte goes to
 * the last cell of the destination, the last source byte to the first cell. */
void copy_grid_7x7_reversed(u8 *dest, const u8 *src) {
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

/* ── grid_copy7x7RotatedCcw_813B830 ── */
/* Rotate a 7x7 grid 90 degrees counterclockwise. */
void rotate_grid_counterclockwise(u8 *dest, const u8 *src) {
    enum { GRID_SIZE_sub_813B830 = 7 };

    for (u32 col = 0; col < GRID_SIZE_sub_813B830; col++) {
        for (s32 row = GRID_SIZE_sub_813B830 - 1; row >= 0; row--) {
            dest[row * GRID_SIZE_sub_813B830 + col] = *src++;
        }
    }
}

Next grid_copy7x7RotatedCcw_813B830(void) {
    rotate_grid_counterclockwise(G(u8, R4), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── ai_getGridMargins ── */
u8 *run_ai_action_from_global_byte(u32 selector);

/* Count the empty rows and columns bordering the occupied cells.
 * An entirely empty 7x7 grid has a margin of 7 on every side. */
AiGridMargins get_grid_margins(u32 selector) {
    enum { GRID_SIZE_ai_getGridMargins = 7 };
    const u8 *grid = run_ai_action_from_global_byte(selector);
    AiGridMargins margins = {GRID_SIZE_ai_getGridMargins, GRID_SIZE_ai_getGridMargins, GRID_SIZE_ai_getGridMargins,
                             GRID_SIZE_ai_getGridMargins};

    for (u32 y = 0; y < GRID_SIZE_ai_getGridMargins; ++y) {
        for (u32 x = 0; x < GRID_SIZE_ai_getGridMargins; ++x) {
            if (grid[y * GRID_SIZE_ai_getGridMargins + x] == 0) {
                continue;
            }

            u32 right = GRID_SIZE_ai_getGridMargins - 1 - x;
            u32 bottom = GRID_SIZE_ai_getGridMargins - 1 - y;

            if (x < margins.left) {
                margins.left = x;
            }
            if (right < margins.right) {
                margins.right = right;
            }
            if (y < margins.top) {
                margins.top = y;
            }
            if (bottom < margins.bottom) {
                margins.bottom = bottom;
            }
        }
    }

    return margins;
}

Next ai_getGridMargins(void) {
    u32 saved_object = R5;
    AiGridMargins margins = get_grid_margins(R0);
    R0 = margins.left;
    R1 = margins.right;
    R2 = margins.top;
    R3 = margins.bottom;
    R5 = saved_object;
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
void zero_fill_toolkit_buffers(void) {
    u32 big_buffer = (uintptr_t)eToolkit.Unk2004190_Ptr;
    u32 small_buffer = (uintptr_t)eToolkit.Unk200414c_Ptr;

    call_ZeroFillByWord(big_buffer, BIG_WORK_BUFFER_BYTES);
    call_ZeroFillByWord(small_buffer, SMALL_WORK_BUFFER_BYTES);
}

/* zeroFill_813B934: no inputs, no outputs. */
Next zeroFill_813B934(void) {
    zero_fill_toolkit_buffers();
    RETURN_TO_CALLER();
}

/* ── ai_stampAreaPattern ── */
u8 *run_ai_action_from_global_byte(u32 selector);

/* Stamp the nonzero cells of a centered 7x7 pattern onto the AI area grid. */
void stamp_area_pattern(u32 area_id, u32 pattern_id, u32 center_x, u32 center_y) {
    enum { AREA_GRID_SIZE = 7, PATTERN_RADIUS = 3 };

    u8 marker = area_id + 1;
    const u8 *pattern = run_ai_action_from_global_byte(pattern_id);
    u8 *grid = eToolkit.Unk200414c_Ptr;

    for (u32 row = 0; row < AREA_GRID_SIZE; ++row) {
        u32 y = center_y - PATTERN_RADIUS + row;
        if (y >= AREA_GRID_SIZE) {
            continue;
        }

        for (u32 col = 0; col < AREA_GRID_SIZE; ++col) {
            u32 x = center_x - PATTERN_RADIUS + col;
            if (x >= AREA_GRID_SIZE) {
                continue;
            }

            if (pattern[row * AREA_GRID_SIZE + col] != 0) {
                grid[y * AREA_GRID_SIZE + x] = marker;
            }
        }
    }
}

Next ai_stampAreaPattern(void) {
    stamp_area_pattern(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_checkItemFlagFor_813B9B4 ── */
enum {
    ITEM_FLAGS_PER_SLOT = 7 /* bytes of the item-flag table that each slot owns */
};

/* Reads one byte of the battle item-flag table: the entry for flag_index in the
 * given slot's row. The toolkit holds the pointer to the table. */
u8 read_item_flag_byte(u32 flag_index, u32 slot) {

    u8 *table = eToolkit.Unk200414c_Ptr;
    u32 entry_index = flag_index + slot * ITEM_FLAGS_PER_SLOT;
    return table[entry_index];
}

/* battle_checkItemFlagFor_813B9B4(r0 = flag index, r1 = slot) -> r0 = flag byte, r2 = 7
 * Sets N/Z from the byte, as the original's final TST does. */
Next battle_checkItemFlagFor_813B9B4(void) {
    R0 = read_item_flag_byte(R0, R1);
    SET_FLAGS_NZ(R0);
    R2 = ITEM_FLAGS_PER_SLOT;
    RETURN_TO_CALLER();
}

/* ── navicust_clearPartIdFromGrid_813B9C4 ── */
enum { NAVICUST_GRID_SIDE = 7, NAVICUST_GRID_CELLS = NAVICUST_GRID_SIDE * NAVICUST_GRID_SIDE };

/* Remove a part from the NaviCust grid: every cell holding the part's id + 1
 * becomes 0 (free); all other cells keep their values. */
void release_matching_slots(u32 id) {
    u8 *grid = eToolkit.Unk200414c_Ptr;
    u32 cell_value = id + 1;
    u32 cell;

    for (cell = 0; cell < NAVICUST_GRID_CELLS; cell++) {
        if (grid[cell] == cell_value) {
            grid[cell] = 0;
        }
    }
}

/* navicust_clearPartIdFromGrid_813B9C4(r0 = part id); no results, flags not used by callers */
Next navicust_clearPartIdFromGrid_813B9C4(void) {
    release_matching_slots(R0);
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
    u8 *table_base = eToolkit.Unk2004190_Ptr;

    result.entry_stride = UNK2004190_ENTRY_SIZE;
    result.entry_ptr = table_base + index * result.entry_stride;
    return result;
}

/* toolkit_getUnk2004190EntryPtr_813B9FC: entry index in, entry address and entry size out */
Next toolkit_getUnk2004190EntryPtr_813B9FC(void) {
    Unk2004190Lookup lookup = toolkit_unk2004190_entry_ptr(R0);
    R0 = (u32)(uintptr_t)lookup.entry_ptr;
    R2 = lookup.entry_stride;
    RETURN_TO_CALLER();
}

/* ── req_queueAddEntry ── */
/* Request queue: REQ_QUEUE_SLOTS entries; an entry is free when its tag is zero. */
enum { REQ_QUEUE_SLOTS = 0x31 };

/* One queued request (8 bytes), layout as this function uses it. */
typedef struct {
    u16 Tag;
    u8 pad_02[1];
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad_07[1];
} RequestEntry;

/* Writes one request into the first free slot of the toolkit's request queue.
 * Returns the slot index if queued. If the queue is full, returns the tag of the
 * last entry read. */
u32 req_queueAddEntry_body(u32 tag, u32 param_03, u32 param_04, u32 param_05, u32 param_06) {
    RequestEntry *entry = ((RequestEntry *)eToolkit.Unk2004190_Ptr);
    u32 slot;
    u32 entry_tag = 0;

    for (slot = 0; slot < REQ_QUEUE_SLOTS; slot++) {
        entry_tag = entry->Tag;
        if (entry_tag == 0) {
            entry->Tag = tag;
            entry->unk_03 = param_03;
            entry->unk_04 = param_04;
            entry->unk_05 = param_05;
            entry->unk_06 = param_06;
            return slot;
        }
        entry++;
    }
    return entry_tag;
}

/* req_queueAddEntry: r0 = tag, r1..r4 = the bytes stored at +3..+6 of the entry,
 * r10 = toolkit pointer. Returns r0. r5 and r7 are restored by the
 * original's pop, so they are left unchanged. */
Next req_queueAddEntry(void) {
    R0 = req_queueAddEntry_body(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── navicust_clearPartListEntry_813BA48 ── */
/* navicust_clearPartListEntry_813BA48: clear one entry of the NaviCust part list table.
 * The entry's leading halfword and the four bytes at offsets 3 to 6 are zeroed; the bytes at
 * offsets 1, 2 and 7 are left alone. */
void clear_toolkit_slot(u32 slot_index) {
    Rec_clear_toolkit_slot_slot *table = (Rec_clear_toolkit_slot_slot *)eToolkit.Unk2004190_Ptr;
    Rec_clear_toolkit_slot_slot *slot = &table[slot_index];

    slot->unk_00 = 0;
    slot->unk_03 = 0;
    slot->unk_04 = 0;
    slot->unk_05 = 0;
    slot->unk_06 = 0;
}

Next navicust_clearPartListEntry_813BA48(void) {
    clear_toolkit_slot(R0);
    RETURN_TO_CALLER();
}

/* ── textScript_resetBuffers ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

enum {
    TEXT_BUFFER_200414C_SIZE = 0x40,  /* bytes */
    TEXT_BUFFER_2004190_SIZE = 0x188, /* bytes */
};

/* Copy the two work areas the toolkit points to (Unk200414c and Unk2004190)
 * into the text script buffers at eTextScript201BA00 and byte_201BA40. */
void reset_text_script_buffers(void) {
    copy_words_CopyWords((uintptr_t)eToolkit.Unk200414c_Ptr, A_eTextScript201BA00, TEXT_BUFFER_200414C_SIZE);
    copy_words_CopyWords((uintptr_t)eToolkit.Unk2004190_Ptr, A_byte_201BA40, TEXT_BUFFER_2004190_SIZE);
}

/* textScript_resetBuffers() */
Next textScript_resetBuffers(void) {
    u32 saved_r3 = R3;
    reset_text_script_buffers();
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── navicust_copyBuffersToToolkit_813BA80 ── */
/* Byte counts of the two toolkit buffers. */
enum {
    TEXT_SCRIPT_BLOCK_SIZE = 0x40,
    NAVI_CUST_TABLE_SIZE = 0x188,
};

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* Refills the two toolkit-owned buffers: the text script block,
 * then the navi customizer table. Each destination is read from the
 * toolkit just before its copy, as the original does. */
void refill_text_script_buffers(void) {
    copy_words_CopyWords(A_eTextScript201BA00, (uintptr_t)eToolkit.Unk200414c_Ptr, TEXT_SCRIPT_BLOCK_SIZE);
    copy_words_CopyWords(A_byte_201BA40, (uintptr_t)eToolkit.Unk2004190_Ptr, NAVI_CUST_TABLE_SIZE);
}

/* navicust_copyBuffersToToolkit_813BA80: no arguments, no results. */
Next navicust_copyBuffersToToolkit_813BA80(void) {
    u32 kept_value = R3;
    refill_text_script_buffers();
    R3 = kept_value;
    RETURN_TO_CALLER();
}

/* ── toolkit_copy200414cAnd2004190ToBuffers_813BAA8 ── */
/* Byte sizes of the two staging buffers. */
enum { BUFFER_200414C_SIZE = 0x40, BUFFER_2004190_SIZE = 0x188 };

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* Copy the two toolkit staging buffers into their fixed work RAM areas. */
void copy_toolkit_buffers(void) {
    u32 first_src = (uintptr_t)eToolkit.Unk200414c_Ptr;
    copy_words_CopyWords(first_src, A_byte_201BC40, BUFFER_200414C_SIZE);

    u32 second_src = (uintptr_t)eToolkit.Unk2004190_Ptr;
    copy_words_CopyWords(second_src, A_byte_201BC80, BUFFER_2004190_SIZE);
}

/* toolkit_copy200414cAnd2004190ToBuffers_813BAA8(r10 = toolkit) -> (no outputs) */
Next toolkit_copy200414cAnd2004190ToBuffers_813BAA8(void) {
    u32 saved_r3 = R3;
    copy_toolkit_buffers();
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── t4_loadToolkitSceneBuffers ── */
/* Byte counts of the two scene buffer copies. */
enum { SCENE_BUFFER_A_SIZE = 0x40, SCENE_BUFFER_B_SIZE = 0x188 };

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* Copies the two fixed scene work areas into the buffers the toolkit points to. */
void load_toolkit_scene_buffers(void) {
    copy_words_CopyWords(A_byte_201BC40, (uintptr_t)eToolkit.Unk200414c_Ptr, SCENE_BUFFER_A_SIZE);
    copy_words_CopyWords(A_byte_201BC80, (uintptr_t)eToolkit.Unk2004190_Ptr, SCENE_BUFFER_B_SIZE);
}

/* t4_loadToolkitSceneBuffers: no inputs or outputs; r3 is preserved across the copies. */
Next t4_loadToolkitSceneBuffers(void) {
    u32 saved_r3 = R3;
    load_toolkit_scene_buffers();
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── navicust_validatePartPlacement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r5, r7, r8, r9, r10, r11, r12;
    bool z, n;
} call_battle_checkPanelPlacement_813BB00_result;
/* register form: generated wrapper: battle_checkPanelPlacement_813BB00 has no typed C interface yet */
static inline call_battle_checkPanelPlacement_813BB00_result call_battle_checkPanelPlacement_813BB00(u32 r0, u32 r1,
                                                                                                     u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_checkPanelPlacement_813BB00);
    return (call_battle_checkPanelPlacement_813BB00_result){
        R5, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_navicust_checkPieceOverlap_result;
/* register form: generated wrapper: navicust_checkPieceOverlap has no typed C interface yet */
static inline call_navicust_checkPieceOverlap_result call_navicust_checkPieceOverlap(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(navicust_checkPieceOverlap);
    return (call_navicust_checkPieceOverlap_result){R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* navicust_validatePartPlacement: 0813BAEC-0813BB00 THUMB, bn6f asm37_0.s:636
 *
 * Checks that a navicust part fits its panel placement, then that it does not
 * overlap another piece. Returns the original r0 and r2 when the placement check
 * fails; otherwise returns the overlap check's r0 and r2. The other outputs (r5,
 * r7-r12) come from whichever callee ran last and are already in the guest registers.
 */

PartPlacementResult_navicust_validatePartPlacement validate_part_placement(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    PartPlacementResult_navicust_validatePartPlacement result;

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
    call_navicust_checkPieceOverlap_result overlap = call_navicust_checkPieceOverlap(arg0, arg1, arg2, arg3);
    result.r0 = overlap.r0;
    result.r2 = overlap.r2;
    return result;
}

/* navicust_validatePartPlacement(r0, r1, r2, r3, r10) -> r0, r2
 * The flags are clobbered, so no flag output is needed. */
Next navicust_validatePartPlacement(void) {
    PartPlacementResult_navicust_validatePartPlacement result = validate_part_placement(R0, R1, R2, R3);
    R0 = result.r0;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelPlacement_813BB00 ── */
u8 *run_ai_action_from_global_byte(u32 object_index);

enum {
    SHAPE_SIZE = 7,  /* the part shape is SHAPE_SIZE x SHAPE_SIZE cells */
    GRID_WIDTH = 15, /* the placement grid is GRID_WIDTH cells per row */
    GRID_MARGIN = 2, /* offset of the shape's window from the target cell's coordinates */
    GRID_CELL_EMPTY = 0,
    GRID_CELL_THREE = 3 /* the one non-empty cell value that keeps the result set */
};

/* Lay the 7x7 part shape over the 15x15 grid at the target cell.
 * Returns 1 as soon as an occupied shape cell lands on an empty grid cell.
 * Otherwise returns 1 if every occupied shape cell lies on a cell of value 3, else 0. */
static u32 check_part_placement(const u8 *shape, const u8 *grid, u32 column, u32 row) {
    const u8 *window = grid + ((column + GRID_MARGIN) + (row + GRID_MARGIN) * GRID_WIDTH);
    u32 all_on_three = 1;

    for (u32 y = 0; y < SHAPE_SIZE; y++) {
        for (u32 x = 0; x < SHAPE_SIZE; x++) {
            if (shape[x] == 0) {
                continue;
            }
            u8 cell = window[x];
            if (cell == GRID_CELL_EMPTY) {
                return 1;
            }
            if (cell != GRID_CELL_THREE) {
                all_on_three = 0;
            }
        }
        shape += SHAPE_SIZE;
        window += GRID_WIDTH;
    }

    return all_on_three;
}

/* battle_checkPanelPlacement_813BB00(r0 = part id, r1 = grid, r2 = column, r3 = row) -> r0; flags nz.
 * The grid and target cell are read before the dispatch, which changes their registers.
 * The dispatch returns the part's shape. */
Next battle_checkPanelPlacement_813BB00(void) {
    u32 entry_r5 = R5;
    const u8 *grid = G(u8, R1);
    u32 column = R2, row = R3;
    u8 *shape = run_ai_action_from_global_byte(R0);
    R0 = check_part_placement(shape, (u8 *)grid, column, row);
    R5 = entry_r5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_checkPieceOverlap ── */
u8 *run_ai_action_from_global_byte(u32 object_index);

enum {
    BOARD_SIZE_navicust_checkPieceOverlap = 7,  /* the placement grid and a piece footprint are both 7x7 cells */
    PIECE_CENTER_navicust_checkPieceOverlap = 3 /* footprint column/row that sits on the piece's board position */
};

/* Check whether the candidate piece's footprint, centred on (column, row), covers
 * a board cell that is already occupied.
 * On the first overlap: found = 1, with that board cell's byte and its board row.
 * Otherwise: found = 0, with the column and row where the scan ended. */
overlap_result check_piece_overlap(const u8 *footprint_row, u32 column, u32 row) {
    s32 left = column - PIECE_CENTER_navicust_checkPieceOverlap;
    s32 board_y = row - PIECE_CENTER_navicust_checkPieceOverlap;
    const u8 *board_row = eToolkit.Unk200414c_Ptr + (BOARD_SIZE_navicust_checkPieceOverlap * board_y + left);
    s32 board_x = left;

    for (u32 footprint_y = 0; footprint_y < BOARD_SIZE_navicust_checkPieceOverlap; footprint_y++) {
        board_x = left;

        if (board_y >= 0 && board_y < BOARD_SIZE_navicust_checkPieceOverlap) {
            for (u32 footprint_x = 0; footprint_x < BOARD_SIZE_navicust_checkPieceOverlap; footprint_x++, board_x++) {
                if (board_x < 0 || board_x >= BOARD_SIZE_navicust_checkPieceOverlap) {
                    continue;
                }
                if (footprint_row[footprint_x] == 0) {
                    continue;
                }

                u8 occupant = board_row[footprint_x];
                if (occupant != 0) {
                    overlap_result hit = {1, occupant, board_y};
                    return hit;
                }
            }
        }

        footprint_row += BOARD_SIZE_navicust_checkPieceOverlap;
        board_row += BOARD_SIZE_navicust_checkPieceOverlap;
        board_y++;
    }

    overlap_result none = {0, board_x, board_y};
    return none;
}

/* navicust_checkPieceOverlap(r0=piece, r2=col, r3=row) -> r0 r1 r2 nz
 * The dispatcher returns the piece's footprint grid. */
Next navicust_checkPieceOverlap(void) {
    u32 column = R2, row = R3, saved_r5 = R5;
    u8 *footprint = run_ai_action_from_global_byte(R0);
    R5 = saved_r5;
    overlap_result res = check_piece_overlap(footprint, column, row);
    R0 = res.found;
    R1 = res.occupant_or_board_x, R2 = res.board_y;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initState_813BBD4 ── */
enum {
    BUG_COUNTERS_SIZE = 0x10,                          /* one counter per NaviCust bug category */
    NAVICUST_LIST_SIZE_battle_initState_813BBD4 = 0x31 /* one byte per entry of each run list */
};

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

void update_target_panels_all_rows(void);

u32 battle_resetIOPadScratchEntries(u32 passed_through_value);
/* generated wrapper: battle_resetIOPadScratchEntries_813BE8C calls its typed function battle_resetIOPadScratchEntries directly (C values, no guest registers) */
static inline void call_sub_813BE8C(void) {
    battle_resetIOPadScratchEntries(0);
}

void scan_unknown_entries(u8 *id_buf);
/* generated wrapper: battle_naviCustCountDistinctColours_813BEA8 calls its typed function scan_unknown_entries directly (C values, no guest registers) */
static inline void call_sub_813BEA8(void) {
    scan_unknown_entries(G(u8, A_byte_2006D30));
}

void gather_and_count_items(u8 *count_array);
/* generated wrapper: battleItems_countByType_813C584 calls its typed function gather_and_count_items directly (C values, no guest registers) */
static inline void call_sub_813C584(u8 *p) {
    gather_and_count_items(p);
}

/* NaviCust rebuild: zero the bug counters and the run lists, then fill them from the
 * board and the placed programs. */
void init_battle_state_battle_initState_813BBD4(void) {
    u8 *bug_counters = eToolkit.Unk200431c_Ptr;
    call_zero_fill(bug_counters, BUG_COUNTERS_SIZE);
    call_zero_fill(unk_2006CF8, NAVICUST_LIST_SIZE_battle_initState_813BBD4);
    call_zero_fill(unk_2006C88, NAVICUST_LIST_SIZE_battle_initState_813BBD4);
    call_zero_fill(unk_2006CC0, NAVICUST_LIST_SIZE_battle_initState_813BBD4);
    call_sub_813BC1C(bug_counters);  /* command line */
    call_sub_813BC98(bug_counters);  /* off-line programs */
    update_target_panels_all_rows(); /* same-colour neighbours */
    call_sub_813BE8C();
    call_sub_813BEA8();             /* colour count */
    call_sub_813C584(bug_counters); /* border cells */
}

/* battle_initState_813BBD4(r10 -> toolkit_ptr) -> r0..r12 unchanged */
Next battle_initState_813BBD4(void) {
    u32 saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    init_battle_state_battle_initState_813BBD4();
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    RETURN_TO_CALLER();
}

/* ── battle_categorizeRandomIds_813BC1C ── */
enum {
    BOARD_COLUMNS = 7,                                       /* width of the NaviCust board */
    COMMAND_LINE_ROW_battle_categorizeRandomIds_813BC1C = 3, /* board row of the command line */
    NO_PART_SEEN = 0xFF,                                     /* empty entry of the seen list */
    PART_TYPE_PLUS = 1,                                      /* plus part that counts a bug on the command line */
    PART_TYPE_PLUS_NO_BUG = 2                                /* listed with the plus parts, counts no bug */
};

/* Entry of the installed-part array, layout as this function uses it. */
typedef struct {
    u16 PartIndex;
    u8 pad_02[6];
} CustEntryRecord;

/* 0x10-byte part data slot, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Type;
    u8 pad_02[2];
    u8 BugCategory;
    u8 pad_05[11];
} CustPartRecord;

u8 read_item_flag_byte(u32 flag_index, u32 slot);
/* generated wrapper: battle_checkItemFlagFor_813B9B4 calls its typed function read_item_flag_byte directly (C values, no guest registers) */
static inline u32 call_get_random_id(u32 index, u32 count) {
    return read_item_flag_byte(index, count);
}

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);

u8 *battle_object_slot_address(u32 index);

/* Walk the NaviCust command line from right to left and sort each distinct part
 * on it into the plus-part list or the program list, by board column.  Plus
 * parts also add a bug of their category to bug_counts. */
void process_categorized_ids(u8 *bug_counts) {
    u32 seen_ids[BOARD_COLUMNS];
    for (int i = 0; i < BOARD_COLUMNS; i++) {
        seen_ids[i] = NO_PART_SEEN;
    }

    for (int column = BOARD_COLUMNS - 1, slot = 0; column >= 0; column--, slot++) {
        u32 id = call_get_random_id(column, COMMAND_LINE_ROW_battle_categorizeRandomIds_813BC1C);

        /* Skip parts already handled and empty squares */
        bool duplicate = false;
        for (int i = 0; i < BOARD_COLUMNS; i++) {
            if (id == seen_ids[i]) {
                duplicate = true;
                break;
            }
        }
        if (duplicate || id == 0) {
            continue;
        }

        seen_ids[slot] = id;

        /* Look up the installed part; skip if it has no part index */
        const CustEntryRecord *entry = (const CustEntryRecord *)toolkit_unk2004190_entry_ptr(id - 1).entry_ptr;
        u16 part_index = entry->PartIndex;
        if (part_index == 0) {
            continue;
        }

        /* Classify the part by its type */
        const CustPartRecord *part = (const CustPartRecord *)battle_object_slot_address(part_index);
        u8 part_type = part->Type;
        u8 *column_list;

        if (part_type == PART_TYPE_PLUS) {
            bug_counts[part->BugCategory]++;
            column_list = unk_2006CC0;
        } else if (part_type == PART_TYPE_PLUS_NO_BUG) {
            column_list = unk_2006CC0;
        } else {
            column_list = unk_2006CF8;
        }

        column_list[column] = id;
    }
}

/* battle_categorizeRandomIds_813BC1C(r0 = bug counter array) */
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
static inline u8 *call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_813BC98(u32 index) {
    return toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_sub_813B780_sub_813BC98(u32 index) {
    return battle_object_slot_address(index);
}

/* NaviCust slot entry (8 bytes), layout as this function uses it. */
typedef struct {
    u16 ProgramId; /* 0 when the slot is empty */
    u8 pad_02[6];
} NaviCustSlotEntry;

/* NaviCust program descriptor (0x10 bytes), layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Type; /* 0 for a program, otherwise a plus part */
    u8 pad_02[2];
    u8 BugCategory;
    u8 pad_05[0xB];
} NaviCustProgramInfo;

enum {
    COMMAND_LINE_SQUARES = 7, /* columns of the NaviCust command line */
    COMMAND_LINE_ROW = 3,     /* grid row the command line runs through */
    NAVICUST_SLOT_COUNT = 0x31
};

/* One byte per slot: slot + 1 for each plus part found off the command line. */
#define OFF_LINE_PLUS_PARTS unk_2006C88

/* Check the NaviCust slots that are not on the command line.
 *
 * The slots on the command line are collected first (the grid stores slot + 1).
 * Every other occupied slot is then looked up: a program placed off the line
 * counts a bug of its category, while a plus part is listed as running. */
void scan_entries_and_count_ranks(u8 *bug_counts) {
    u32 command_line_slot[COMMAND_LINE_SQUARES];

    for (u32 column = 0; column < COMMAND_LINE_SQUARES; column++) {
        command_line_slot[column] = call_sub_813B9B4(column, COMMAND_LINE_ROW) - 1;
    }

    for (u32 slot = 0; slot < NAVICUST_SLOT_COUNT; slot++) {
        u32 column;
        for (column = 0; column < COMMAND_LINE_SQUARES; column++) {
            if (command_line_slot[column] == slot) {
                break;
            }
        }
        if (column < COMMAND_LINE_SQUARES) {
            continue;
        }

        /* the slot and program lookups provide their addresses only as u32 numbers */
        NaviCustSlotEntry *entry = (NaviCustSlotEntry *)call_toolkit_getUnk2004190EntryPtr_813B9FC_sub_813BC98(slot);
        u32 program_id = entry->ProgramId;
        if (program_id == 0) {
            continue;
        }

        NaviCustProgramInfo *program = (NaviCustProgramInfo *)call_sub_813B780_sub_813BC98(program_id);

        if (program->Type == 0) {
            bug_counts[program->BugCategory]++;
        } else {
            OFF_LINE_PLUS_PARTS[slot] = slot + 1;
        }
    }
}

/* battle_naviCustScanEntriesAndCountRanks_813BC98(r0 = bug counter array) -> (memory only) */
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
u8 *collect_targets_in_region(u32 object, u32 centerX, u32 centerY, u32 regionArg, u32 excludedIndex, u8 *out);

void increment_counters_for_matching_objects(u32 obj_index, u32 caller_entry);
/* generated wrapper: battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38 calls its typed function increment_counters_for_matching_objects directly (C values, no guest registers) */
static inline void call_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(u32 obj_index,
                                                                                          u32 caller_entry) {
    increment_counters_for_matching_objects(obj_index, caller_entry);
}

/* One 8-byte entry of the toolkit's Unk2004190 array: a placed program (layout as this function uses it). */
typedef struct {
    u16 ProgramId; /* 0 = empty entry */
    u8 unk_02;
    u8 Column;
    u8 Row;
    u8 RegionArg;
    u8 pad_06[2];
} PlacedProgramEntry;

void update_target_panels_all_rows(void) {
    enum { PROGRAM_ENTRY_COUNT = 0x31, NEIGHBOUR_LIST_SIZE = 0x31, NEIGHBOUR_DIRECTION_COUNT = 4 };
    /* column and row step: left, right, up, down */
    static const s8 offsets[NEIGHBOUR_DIRECTION_COUNT][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (u32 index = 0; index < PROGRAM_ENTRY_COUNT; ++index) {
        u8 *targets = byte_2006C50;
        call_ZeroFillByByte_battle_updateTargetPanelsAllRows_813BD24(targets, NEIGHBOUR_LIST_SIZE);

        const PlacedProgramEntry *program = (const PlacedProgramEntry *)toolkit_unk2004190_entry_ptr(index).entry_ptr;
        if (program->ProgramId == 0) {
            continue;
        }

        /* Collect the neighbours found with the program moved one cell left, right, up and down. */
        for (u32 i = 0; i < NEIGHBOUR_DIRECTION_COUNT; ++i) {
            u32 column = program->Column + offsets[i][0];
            u32 row = program->Row + offsets[i][1];

            targets = collect_targets_in_region(program->ProgramId, column, row, program->RegionArg, index, targets);
        }

        call_battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(program->ProgramId, index);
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
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);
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
        if (byte_2006C50[i] == id) {
            return true;
        }
    }
    return false;
}

/* Scan the 7x7 window centred on panel (centerX, centerY). A cell is collected when
 * the AI's region pattern covers it, it holds an id other than excludedIndex + 1 that
 * is not in the seen list, and the attack type affinity of its panel is zero.
 * Collected ids are appended as bytes at `out`; returns the new end of that buffer. */
u8 *collect_targets_in_region(u32 actorIndex, u32 centerX, u32 centerY, u32 regionAction, u32 excludedIndex, u8 *out) {
    u32 excludedId = excludedIndex + 1;
    /* the AI action returns the address of its 7x7 region pattern as a number */
    const u8 *patternRow = run_object_ai_action(actorIndex, regionAction, unk_2009F00);

    s32 left = centerX - GRID_HALF;
    s32 y = centerY - GRID_HALF;
    const u8 *grid = eToolkit.Unk200414c_Ptr;
    const u8 *gridRow = grid + y * GRID_SIZE + left;

    for (s32 row = 0; row < GRID_SIZE; row++) {
        if (y >= 0 && y < GRID_SIZE) {
            for (s32 column = 0; column < GRID_SIZE; column++) {
                s32 x = left + column;
                if (x < 0 || x >= GRID_SIZE) {
                    continue;
                }
                if (patternRow[column] == 0) {
                    continue;
                }

                u32 id = gridRow[column];
                if (id == 0 || id == excludedId || is_in_seen_list(id)) {
                    continue;
                }

                if (call_beastAi_getAttackTypeAffinity_813C624(x, y) == 0) {
                    *out++ = id;
                }
            }
        }
        gridRow += GRID_SIZE;
        patternRow += GRID_SIZE;
        y++;
    }
    return out;
}

/* battleObject_collectTargetsInRegion_813BD90(r0 = actor index, r1 = panel x, r2 = panel y,
 * r3 = region action, r6 = excluded index, r8 = output buffer) -> r8 = buffer end */
Next battleObject_collectTargetsInRegion_813BD90(void) {
    u32 saved = R5;
    R8 = (u32)(uintptr_t)collect_targets_in_region(R0, R1, R2, R3, R6, G(u8, R8));
    R5 = saved;
    RETURN_TO_CALLER();
}

/* ── battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);

Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);

enum {
    LOOKUP_SLOT_COUNT = 0x31 /* slots in the byte_2006C50 lookup table */
};

/* 0x10-byte object slot, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 Kind;         /* objects of the same kind are tallied together */
    u8 CounterIndex; /* index into the toolkit's Unk200431c counters */
    u8 pad_05[0xB];
} BattleObjectSlot;

/* 8-byte Unk2004190 entry, layout as this function uses it */
typedef struct {
    u16 ObjectIndex; /* 0 if the entry refers to no object */
    u8 pad_02[6];
} Unk2004190Record;

/* Walk all slots of the byte_2006C50 lookup table (each holds an entry index
 * plus one, or 0 if empty).  For each entry other than the caller's own, look
 * up the object its Unk2004190 record refers to, and if that object is of the
 * same kind as the given one, bump its counter in the Unk200431c array. */
void increment_counters_for_matching_objects(u32 obj_index, u32 caller_entry) {
    const BattleObjectSlot *self_obj = (const BattleObjectSlot *)battle_object_slot_address(obj_index);
    u8 self_kind = self_obj->Kind;

    for (u32 i = 0; i < LOOKUP_SLOT_COUNT; i++) {
        u32 slot = byte_2006C50[i];
        if (slot == 0) {
            continue; /* empty slot */
        }

        u32 entry_index = slot - 1;
        if (entry_index == caller_entry) {
            continue; /* skip our own entry */
        }

        const Unk2004190Record *record = (const Unk2004190Record *)toolkit_unk2004190_entry_ptr(entry_index).entry_ptr;
        if (record->ObjectIndex == 0) {
            continue; /* record has no object reference */
        }

        const BattleObjectSlot *other_obj = (const BattleObjectSlot *)battle_object_slot_address(record->ObjectIndex);
        if (other_obj->Kind != self_kind) {
            continue; /* different kind: not a match */
        }

        eToolkit.Unk200431c_Ptr[other_obj->CounterIndex]++;
    }
}

/* battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38
 *  inputs:  r0 (object index), r6 (caller entry index), r10 (toolkit ptr), lr
 *  outputs: r6 (preserved by push/pop)
 *  clobbers: nz c v r0 r1 r2 lr
 */
Next battleObject_incrementUnk200431cCounterForMatchingObjects_813BE38(void) {
    increment_counters_for_matching_objects(R0, R6);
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

u32 battle_resetIOPadScratchEntries(u32 passed_through_value) {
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
    return (u32)(uintptr_t)toolkit_unk2004190_entry_ptr(index).entry_ptr;
}

u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_sub_813B780_sub_813BEA8(u32 index) {
    return (u32)(uintptr_t)battle_object_slot_address(index);
}

enum {
    NAVICUST_PROGRAM_SLOTS = 0x31, /* placed-program entries, and room in the colour list */
    NO_COLOUR = 0xFF,              /* unused place in the colour list */
    MAX_COLOURS_WITHOUT_BUG = 4,
    FIVE_COLOURS = 5,
    EXTRA_COLOURS_BUG_STEP = 2 /* added to the counter for more than five colours */
};

/* 8-byte placed-program entry, layout as this function uses it */
typedef struct {
    u16 program_index; /* 0 = empty entry */
    u8 pad_02[6];
} NaviCustPlacedProgram;

/* 0x10-byte program info slot, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 colour;
    u8 pad_04[12];
} NaviCustProgramInfo_battle_naviCustCountDistinctColours_813BEA8;

/* NaviCust colour count: list the distinct colours of the placed programs in
 * colour_list. Five colours add 1 to one bug counter, more than five add 2 to
 * another. */
void scan_unknown_entries(u8 *colour_list) {
    call_ByteFill(colour_list, NAVICUST_PROGRAM_SLOTS, NO_COLOUR);

    u32 colour_count = 0;

    for (u32 slot = 0; slot < NAVICUST_PROGRAM_SLOTS; slot++) {
        NaviCustPlacedProgram *program = (NaviCustPlacedProgram *)toolkit_unk2004190_entry_ptr(slot).entry_ptr;

        u16 program_index = program->program_index;
        if (program_index == 0) {
            continue;
        }

        NaviCustProgramInfo_battle_naviCustCountDistinctColours_813BEA8 *info =
            (NaviCustProgramInfo_battle_naviCustCountDistinctColours_813BEA8 *)battle_object_slot_address(
                program_index);
        u8 colour = info->colour;

        bool seen = false;
        for (u32 i = 0; i < NAVICUST_PROGRAM_SLOTS; i++) {
            if (colour_list[i] == colour) {
                seen = true;
                break;
            }
        }
        if (seen) {
            continue;
        }

        colour_list[colour_count] = colour;
        colour_count++;
    }

    if (colour_count > MAX_COLOURS_WITHOUT_BUG) {
        Rec_scan_unknown_entries_tally *bug_counters = (Rec_scan_unknown_entries_tally *)eToolkit.Unk200431c_Ptr;
        if (colour_count == FIVE_COLOURS) {
            bug_counters->unk_0B++;
        } else {
            bug_counters->unk_0C += EXTRA_COLOURS_BUG_STEP;
        }
    }
}

/* battle_naviCustCountDistinctColours_813BEA8(r10 = toolkit) -> r7 (preserved, no change) */
Next battle_naviCustCountDistinctColours_813BEA8(void) {
    scan_unknown_entries(G(u8, A_byte_2006D30));
    RETURN_TO_CALLER();
}

/* ── getUnk200431cTableByteCapped3_813BF0C ── */
enum {
    STAT_LEVEL_MAX = 3 /* highest level reported for a stat slot */
};

/* Look up the table byte at index in the toolkit's Unk200431c table and cap it at STAT_LEVEL_MAX.
 * Returns the capped value (the original computes the minimum unsigned). */
u32 get_unk200431c_byte_capped3(u32 index) {
    u8 *table = eToolkit.Unk200431c_Ptr;
    u32 value = table[index];
    if (value > STAT_LEVEL_MAX) {
        value = STAT_LEVEL_MAX;
    }
    return value;
}

/* getUnk200431cTableByteCapped3_813BF0C(r0 = index, r10 = toolkit) -> r0 */
Next getUnk200431cTableByteCapped3_813BF0C(void) {
    R0 = get_unk200431c_byte_capped3(R0);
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
    if (call_event_flag_1720_is_set()) {
        return 1;
    }
    return 0;
}

Next eventFlag1720IsSet_813BF1C(void) {
    R0 = check_gate_flag();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_checkRowOccupied ── */
u8 *run_ai_action_from_global_byte(u32 object_index);

enum {
    GRID_SIZE_navicust_checkRowOccupied = 7, /* the Navi Customizer board is 7×7 cells, one byte each */
    GRID_CENTRE = 3                          /* index of the middle row and column */
};

/* Check the board for an occupied cell on the centre line, with cell indices
 * shifted by (column, row) relative to the board's centre.  Only cells whose
 * shifted position is still on the board count.  Returns 1 if one is found,
 * 0 otherwise. */
u32 check_row_occupied(const u8 *grid, u32 column, u32 row) {
    s32 firstShiftedColumn = column - GRID_CENTRE;
    s32 shiftedRow = row - GRID_CENTRE;

    for (s32 gridRow = 0; gridRow < GRID_SIZE_navicust_checkRowOccupied; gridRow++) {
        if (shiftedRow >= 0 && shiftedRow < GRID_SIZE_navicust_checkRowOccupied) {
            for (u32 cell = 0; cell < GRID_SIZE_navicust_checkRowOccupied; cell++) {
                s32 shiftedColumn = firstShiftedColumn + cell;
                if (shiftedColumn >= 0 && shiftedColumn < GRID_SIZE_navicust_checkRowOccupied) {
                    if (grid[cell] != 0 && shiftedRow == GRID_CENTRE) {
                        return 1;
                    }
                }
            }
        }

        grid += GRID_SIZE_navicust_checkRowOccupied;
        shiftedRow++;
    }

    return 0;
}

Next navicust_checkRowOccupied(void) {
    u32 column = R1, row = R2, savedR5 = R5;
    u8 *grid = run_ai_action_from_global_byte(R0);
    R5 = savedR5;
    R0 = check_row_occupied(grid, column, row);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── navicust_checkPieceFitsInBoard ── */
u8 *run_ai_action_from_global_byte(u32 object_index);

/* Board is 7x7. A piece's 7x7 shape is centred on (boardX, boardY). Every
 * occupied shape cell that lands on the board must sit inside the inner 4x4
 * area (1..4 on each axis). Cells that fall off the board are ignored.
 * Returns 1 if the piece does NOT fit, 0 if it fits. */
#define BOARD_SIZE       7
#define PIECE_SIZE       7
#define PIECE_CENTER     3
#define INNER_AREA_FIRST 1
#define INNER_AREA_LAST  4

u32 piece_violates_board(const u8 *shape, s32 boardX, s32 boardY) {
    s32 topLeftX = boardX - PIECE_CENTER;
    s32 topLeftY = boardY - PIECE_CENTER;

    for (s32 row = 0; row < PIECE_SIZE; row++) {
        s32 y = topLeftY + row;
        if (y < 0 || y >= BOARD_SIZE) {
            continue;
        }

        for (s32 col = 0; col < PIECE_SIZE; col++) {
            s32 x = topLeftX + col;
            if (x < 0 || x >= BOARD_SIZE) {
                continue;
            }

            if (shape[row * PIECE_SIZE + col] == 0) {
                continue; /* empty cell of the shape */
            }

            bool inInnerArea =
                x >= INNER_AREA_FIRST && x <= INNER_AREA_LAST && y >= INNER_AREA_FIRST && y <= INNER_AREA_LAST;
            if (!inInnerArea) {
                return 1;
            }
        }
    }
    return 0;
}

/* navicust_checkPieceFitsInBoard(r0 = piece index, r1 = board x, r2 = board y) -> r0 */
Next navicust_checkPieceFitsInBoard(void) {
    u32 heldR5 = R5;
    s32 boardX = (s32)R1, boardY = (s32)R2;
    u8 *shape = run_ai_action_from_global_byte(R0);
    R0 = piece_violates_board(shape, boardX, boardY);
    R5 = heldR5;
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

void zero_stat_slot_buffer(void) {
    u8 *buffer = eToolkit.Unk200431c_Ptr;

    call_ZeroFillByByte_pet_zeroStatSlotBuffer(buffer, STAT_SLOT_BUFFER_SIZE);
}

/* pet_zeroStatSlotBuffer() */
Next pet_zeroStatSlotBuffer(void) {
    zero_stat_slot_buffer();
    RETURN_TO_CALLER();
}

/* ── navicust_grantProgramsFromTable ── */
u32 give_navi_cust_programs(u32 lookup_key, u32 lookup_ctx, u32 quantity, u32 ctx9, u32 ctx11, u32 ctx12);

enum {
    FIRST_PROGRAM_KEY = 0x94, /* lookup key of the first program record */
    PROGRAM_KEY_STEP = 4,     /* one program's keys are this far apart */
    PROGRAM_KEY_END = 0x14C,  /* first key past the last program */
    VARIANTS_PER_PROGRAM = 4,
    GRANT_QUANTITY = 9,
};

/* One variant of a NaviCust program; layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 GrantCode; /* 0 if the variant is not granted */
    u8 pad_04[0xC];
} NaviCustProgramVariant;

typedef struct {
    NaviCustProgramVariant Variants[VARIANTS_PER_PROGRAM];
} NaviCustProgramRecord;

/* Gives the player GRANT_QUANTITY of every NaviCust program variant listed in StructArr_813944C.
 * Record 0 is skipped. The three context values are handed on to each grant.
 * Returns the last grant code read: 0 as long as the table's final variant is empty. */
u32 grant_programs_from_table(u32 chatbox, u32 carried_value, u32 carried_scratch) {
    const NaviCustProgramRecord *records = (const NaviCustProgramRecord *)StructArr_813944C;
    u32 program_key = FIRST_PROGRAM_KEY;
    u32 record = 1;
    u32 grant_code = 0;

    do {
        for (u32 variant = 0; variant < VARIANTS_PER_PROGRAM; variant++) {
            grant_code = records[record].Variants[variant].GrantCode;
            if (grant_code != 0) {
                give_navi_cust_programs(program_key, grant_code, GRANT_QUANTITY, chatbox, carried_value,
                                        carried_scratch);
            }
        }
        record++;
        program_key += PROGRAM_KEY_STEP;
    } while (program_key < PROGRAM_KEY_END);

    return grant_code;
}

/* navicust_grantProgramsFromTable: 0813C030-0813C06C THUMB.
 * Restores r4-r7 to their entry values, as the original's pop does, and keeps r8. */
Next navicust_grantProgramsFromTable(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    grant_programs_from_table(R9, R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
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
u8 *battle_object_slot_address(u32 index);
u8 *beast_out_ap_power_table_entry(void);
u8 *beast_out_gate_anim_script_table(void);

enum {
    CROSS_SLOT_COUNT = 0x31,
    COLORS_PER_VARIANT = 7,
    /* table colours that get the light replacement in single-colour slots */
    LIGHT_SOURCE_COLOR_A = 0x4142,
    LIGHT_SOURCE_COLOR_B = 0x51E4,
    /* replacement colours of single-colour slots, per variant */
    LIGHT_COLOR_VARIANT_0 = 0x5A91,
    LIGHT_COLOR_VARIANT_1 = 0x6F15,
    DARK_COLOR_VARIANT_0 = 0x35C3,
    DARK_COLOR_VARIANT_1 = 0x522E
};

/* 8-byte entry of the toolkit's 0x2004190 array, layout as this function uses it */
typedef struct {
    u16 ObjectSlot;
    u8 pad_02[6];
} CrossEntry;

/* 0x10-byte battle object slot, layout as this function uses it */
typedef struct {
    u8 unk_00;
    u8 HasSecondShade;
    u8 pad_02[1];
    u8 ColorIndex;
    u8 pad_04[12];
} CrossObject;

/* Write the beast-out colours of every slot that holds the flagged item. */
void apply_beast_out_cross_changes(u32 item, u32 flag, u32 variant) {
    u32 variantStart = variant * COLORS_PER_VARIANT;
    u32 targetId = call_battle_checkItemFlagFor_813B9B4(item, flag);
    u8 *slotIds = eToolkit.Unk200414c_Ptr;

    for (u32 slot = 0; slot < CROSS_SLOT_COUNT; ++slot) {
        u32 id = slotIds[slot];
        if (id != targetId || id == 0) {
            continue;
        }

        const CrossEntry *entry = (const CrossEntry *)toolkit_unk2004190_entry_ptr(id - 1).entry_ptr;
        const CrossObject *object = (const CrossObject *)battle_object_slot_address(entry->ObjectSlot);
        u32 colorIndex = object->ColorIndex;

        u8 *singleColorSlots = beast_out_ap_power_table_entry();
        bool singleColor = singleColorSlots[slot] != 0;
        u16 color = byte_813C188[variantStart + colorIndex];

        /* Some slots use a single replacement color. */
        if (singleColor) {
            if (color == LIGHT_SOURCE_COLOR_A || color == LIGHT_SOURCE_COLOR_B) {
                color = variant ? LIGHT_COLOR_VARIANT_1 : LIGHT_COLOR_VARIANT_0;
            } else {
                color = variant ? DARK_COLOR_VARIANT_1 : DARK_COLOR_VARIANT_0;
            }
        }

        u8 *gateTable = beast_out_gate_anim_script_table();
        u32 paletteEntry = gateTable[slot];
        if (paletteEntry == 0) {
            continue;
        }

        u16 *dest = &unk_30019E0[paletteEntry];
        *dest = color;

        if (!singleColor) {
            /* Initialize both colors before applying the secondary shade. */
            dest[1] = color;
            if (object->HasSecondShade != 0) {
                dest[1] = byte_813C1A4[variantStart + colorIndex];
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

u8 *battle_object_slot_address(u32 index);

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
enum {
    TILES_PER_ROW = 7,       /* entries per row in each tile table */
    BOARD_CELL_COUNT = 0x31, /* 49 cells */
    TILE_SPECIAL_A = 0x4142,
    TILE_SPECIAL_B = 0x51E4,
    TILE_SPECIAL_ON = 0x6F15,  /* special cell, tile row not 0 */
    TILE_SPECIAL_OFF = 0x5A91, /* special cell, tile row 0 */
    TILE_NORMAL_ON = 0x41AA,   /* other active cell, tile row not 0 */
    TILE_NORMAL_OFF = 0x3968   /* other active cell, tile row 0 */
};

/* Record behind a board cell, layout as this function uses it: the lookup entry starts
 * with a battle object index; the object's slot holds the colour of the placed part. */
typedef union {
    u16 ObjectIndex;
    struct {
        u8 pad_00[1];
        u8 unk_01;
        u8 pad_02[1];
        u8 Color;
    } Part;
} BoardCellRecord;

/* Walks the 49 board cells and writes each cell's tile pair into the tilemap
 * buffer at unk_30019E0 (two 16-bit halves per gate entry).
 * tile_row: selects the row of both tile tables
 * Returns the buffer address used by the last cell. */
u32 draw_board_tilemap(u32 tile_row) {
    u32 row_start = tile_row * TILES_PER_ROW;
    u8 *owner_table = eToolkit.Unk200414c_Ptr;
    u16 *dest = unk_30019E0;

    for (u32 index = 0; index < BOARD_CELL_COUNT; index++) {
        /* Resolve the part placed in this cell and its colour. */
        u32 owner_id = owner_table[index];
        BoardCellRecord *cell = NULL; /* no owner */
        u32 color = 0;
        if (owner_id != 0) {
            cell = (BoardCellRecord *)toolkit_unk2004190_entry_ptr(owner_id - 1).entry_ptr;
            u32 object_id = cell->ObjectIndex;
            if (object_id != 0) {
                cell = (BoardCellRecord *)battle_object_slot_address(object_id);
                color = cell->Part.Color;
            }
        }

        u8 *flag_table = call_battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8();
        bool active = flag_table[index] != 0;
        u32 tile = byte_813C2EC[row_start + color];

        /* Active cells get a value chosen by whether the tile is special and by the row. */
        u32 value = tile;
        if (active) {
            bool special = (tile == TILE_SPECIAL_A || tile == TILE_SPECIAL_B);
            bool row_set = (tile_row != 0);
            if (special) {
                value = row_set ? TILE_SPECIAL_ON : TILE_SPECIAL_OFF;
            } else {
                value = row_set ? TILE_NORMAL_ON : TILE_NORMAL_OFF;
            }
        }

        u8 *gate_table = call_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8();
        u32 gate = gate_table[index];
        dest = &unk_30019E0[gate];

        if (gate != 0) {
            *dest = value;
            if (!active) {
                /* Inactive cells also fill the second half-word, possibly from the alt table. */
                dest[1] = value;
                if (cell != NULL && cell->Part.unk_01 != 0) {
                    dest[1] = byte_813C308[row_start + color];
                }
            }
        }
    }
    return (uintptr_t)dest;
}

/* navicust_drawBoardTilemap(r0 = tile row selector, r10 = toolkit base) -> r2 = last buffer address.
 * r5-r7 are restored by the original on exit, so the adapter leaves them untouched. */
Next navicust_drawBoardTilemap(void) {
    R2 = draw_board_tilemap(R0);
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
void clear_erase_buffer(void) {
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

ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);
/* generated wrapper: ClearEventFlagRange calls its typed function clear_event_flag_range_ClearEventFlagRange directly (C values, no guest registers) */
static inline u32 call_ClearEventFlagRange(u32 flag, u32 count) {
    return clear_event_flag_range_ClearEventFlagRange(flag, count).remaining;
}

SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count);
/* generated wrapper: SetEventFlagRange calls its typed function set_event_flag_range_SetEventFlagRange directly (C values, no guest registers) */
static inline u32 call_SetEventFlagRange(u32 first_flag, u32 count) {
    return set_event_flag_range_SetEventFlagRange(first_flag, count).remaining;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SECRET_CODE_LENGTH = 10,         /* button presses in one code */
    SECRET_CODE_NO_STEP = 0xFF,      /* table entry with no button */
    SECRET_CODE_FIRST_FLAG = 0x2660, /* first event flag toggled by the codes */
    SECRET_CODE_FLAG_COUNT = 4       /* event flags toggled per code */
};

/* Secret-code entry: the player must press the buttons listed for this code
 * slot in order. A wrong press resets progress to 0. A press that matches the
 * next entry advances it, and the tenth correct press toggles the slot's event
 * flags and plays the OK sound. Returns the new progress (0..10). */
u32 check_secret_code(u32 code_slot, u32 progress) {
    u16 pressed = eToolkit.JoypadPtr->Pressed;
    if (pressed == 0) {
        return progress;
    }

    /* Each code has a row of button steps. */
    u32 code_index = code_slot >> 2;
    const u8 *row = &beastSpSecretCodeTable_813B522[code_index * SECRET_CODE_LENGTH];
    if (progress == SECRET_CODE_LENGTH) {
        return progress;
    }

    u8 expected = row[progress];
    if (expected == SECRET_CODE_NO_STEP) {
        return 0;
    }

    /* A step is stored as a byte offset into the button mask table. */
    u16 button_mask = byte_813C3A4[expected / sizeof(u16)];
    if ((pressed & button_mask) == 0) {
        return 0;
    }

    progress++;
    if (progress != SECRET_CODE_LENGTH) {
        return progress;
    }

    /* Full code entered: toggle this code's flag range, then play the OK sound. */
    u32 flag_base = SECRET_CODE_FIRST_FLAG + code_index * SECRET_CODE_FLAG_COUNT;
    u32 flags_remaining;
    if (call_TestEventFlag_beastsp_checkSecretCode(flag_base)) {
        flags_remaining = call_SetEventFlagRange(flag_base, SECRET_CODE_FLAG_COUNT);
    } else {
        flags_remaining = call_ClearEventFlagRange(flag_base, SECRET_CODE_FLAG_COUNT);
    }

    call_PlaySoundEffect(SOUND_OK_8B, flags_remaining);
    return progress;
}

/* beastsp_checkSecretCode(r0 = code slot, r1 = progress, r10 = toolkit) -> r0 */
Next beastsp_checkSecretCode(void) {
    R0 = check_secret_code(R0, R1);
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
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void) {
    /* If no PET navi (GetCurPETNavi returns 0), apply navi stats and check EVENT_163 */
    if (get_cur_pet_navi_reloadCurNaviStatBoosts_813c3ac() == 0) {
        apply_navi_stats_maybe();
        if (event_flag_set_reloadCurNaviStatBoosts_813c3ac(1, 0x63)) { /* EVENT_163 */
            call_sub_8121154();
        }
    }

    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));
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
    reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac();
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── applyNaviStatsMaybe_813C458 ── */
/* Event flag EVENT_170D: bank EVENT_FLAG_BANK_BEAST_OUT, index BEAST_OUT_FLAG_INDEX. */
enum { BEAST_OUT_FLAG_INDEX = 0xD };

void init_battle_state_battle_initState_813BBD4(void);
void save_restore_pet_navi_stats(u32 entry_r4);
void apply_navicust_programs(void);
u32 process_navi_bug_slots(u32 r2);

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

void clear_toolkit_unk2004334_halfword(void);
/* generated wrapper: battle_naviStatsClearHalfword_813C678 calls its typed function clear_toolkit_unk2004334_halfword directly (C values, no guest registers) */
static inline void call_battle_naviStatsClearHalfword_813C678(void) {
    clear_toolkit_unk2004334_halfword();
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

void sync_active_navi_max_hp(void);
/* generated wrapper: pet_syncNaviActiveNaviMaxHP_803CE44 calls its typed function sync_active_navi_max_hp directly (C values, no guest registers) */
static inline void call_pet_syncNaviActiveNaviMaxHP_803CE44(void) {
    sync_active_navi_max_hp();
}

/* Rebuild the NaviCust state, refresh the PET Navi's stats and apply the programs
 * with Navi 0 selected. Returns the Navi that was selected before, to be reselected.
 * The three state values are handed on to the stat refresh. */
static u32 rebuildAndApplyPrograms(u32 refreshStateA) {
    init_battle_state_battle_initState_813BBD4();
    save_restore_pet_navi_stats(refreshStateA);

    /* Remember the current Navi, then deselect it while the programs are applied. */
    u32 naviIndex = call_GetCurPETNavi();
    call_SetCurPETNavi(0);
    call_battle_naviStatsClearHalfword_813C678();

    /* EVENT_170D: flag bank EVENT_FLAG_BANK_BEAST_OUT, index BEAST_OUT_FLAG_INDEX */
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, BEAST_OUT_FLAG_INDEX);

    apply_navicust_programs();
    return naviIndex;
}

/* Apply the NaviCust bugs, reselect the saved Navi and sync its max HP.
 * bugValue is the value the bug dispatch takes and hands back; it is returned. */
static u32 applyBugsAndReselectNavi(u32 bugValue, u32 naviIndex) {
    u32 bugResult = process_navi_bug_slots(bugValue);

    call_SetCurPETNavi(naviIndex);
    call_pet_syncNaviActiveNaviMaxHP_803CE44();

    return bugResult;
}

/* applyNaviStatsMaybe_813C458: rebuild and re-apply the Navi stats. */
Next applyNaviStatsMaybe_813C458(void) {
    u32 savedR4 = R4, savedR5 = R5;
    u32 naviIndex = rebuildAndApplyPrograms(savedR4);
    R5 = savedR5;
    R2 = applyBugsAndReselectNavi(R2, naviIndex);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── checkCurPETNaviStats1FIsOne_813C490 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);

/* Byte offset of the navi stat that this check reads within the current navi's NaviStats. */
enum { CHECKED_NAVI_STAT_OFFSET = 0x1F };

/* Returns 1 if the current PET navi's stat byte at CHECKED_NAVI_STAT_OFFSET is 1, else 0. */
u32 cur_pet_navi_stat_1f_is_one(void) {
    u32 stat_value = find_curpet_navi_stats_byte(0, CHECKED_NAVI_STAT_OFFSET).value;
    if (stat_value == 1) {
        return 1;
    }
    return 0;
}

/* checkCurPETNaviStats1FIsOne_813C490: returns 1 if the stat is 1, else 0. */
Next checkCurPETNaviStats1FIsOne_813C490(void) {
    R0 = cur_pet_navi_stat_1f_is_one();
    RETURN_TO_CALLER();
}

/* ── battle_getBeastOutAPwrAtkHandlerByItemCheck_813C4A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

/* CheckKeyItem id tested before choosing the Beast Out AP/power table entry. */
#define KEY_ITEM_BEAST_OUT_PICK 0x71

/* Looks up the Beast Out AP/power entry for the key item's check result.
 * The key-item check returns a small index; each index selects a word in the
 * table of pointers to the three attack-data blocks. */
u8 *beast_out_ap_power_table_entry(void) {
    u32 key_item_owned = call_CheckKeyItem(KEY_ITEM_BEAST_OUT_PICK);
    u32 table_offset = key_item_owned << 2; /* one 32-bit pointer per index */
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
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_submenu_getBeastOutGateAnimScriptTablePtr_813C4C8(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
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

CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_check_key_item(u32 item_id) {
    return check_key_item_CheckKeyItem(item_id).item_count;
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
static inline u8 *call_get_item_entry_ptr(u32 item_id) {
    return toolkit_unk2004190_entry_ptr(item_id).entry_ptr;
}

u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_resolve_item_object(u32 item_index) {
    return battle_object_slot_address(item_index);
}

enum {
    PROGRAM_LIST_SIZE = 0x31,                       /* bytes in each scratch list of program numbers */
    BOARD_SIZE_battleItems_countByType_813C584 = 7, /* cells per side of the scanned board */
    TABLE_ROW_STRIDE = 15,                          /* cells per row of the board table */
    BOARD_ORIGIN_ROW = 5,                           /* board position inside the board table */
    BOARD_ORIGIN_COLUMN = 5,
    BOARD_KEY_ITEM = 0x71, /* key item that selects the board table */
    CELL_TYPE_BORDER = 3
};

/* Entry of the installed program array, layout as this function uses it. */
typedef struct {
    u16 DataIndex;
    u8 pad_02[6];
} ProgramEntry;

/* Program data slot, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u8 BugCategory;
    u8 pad_05[11];
} ProgramData;

/* Every program with a cell on a border cell of the board counts one bug of its
 * category in bug_counts. */
void gather_and_count_items(u8 *bug_counts) {
    call_zero_fill_sub_813C584(byte_2006D68, PROGRAM_LIST_SIZE);
    call_zero_fill_sub_813C584(byte_2006DA0, PROGRAM_LIST_SIZE);

    /* Collect the program number of each occupied border cell. */
    int found_count = 0;
    for (int row = 0; row < BOARD_SIZE_battleItems_countByType_813C584; row++) {
        for (int col = 0; col < BOARD_SIZE_battleItems_countByType_813C584; col++) {
            u32 key_status = call_check_key_item(BOARD_KEY_ITEM);
            u8 *board_table = call_get_indexed_data_table(key_status);
            u32 cell = (row + BOARD_ORIGIN_ROW) * TABLE_ROW_STRIDE + col + BOARD_ORIGIN_COLUMN;
            if (board_table[cell] == CELL_TYPE_BORDER) {
                u32 program = call_lookup_battle_item(col, row);
                if (program != 0) {
                    byte_2006D68[found_count] = program;
                    found_count++;
                }
            }
        }
    }

    /* List each collected program number once, in ascending order. */
    int unique_count = 0;
    for (int program = 1; program < PROGRAM_LIST_SIZE; program++) {
        for (int i = 0; i < PROGRAM_LIST_SIZE; i++) {
            if (byte_2006D68[i] == program) {
                byte_2006DA0[unique_count] = program;
                unique_count++;
                break;
            }
        }
    }

    /* Count the bug category of each listed program, up to the zero terminator.
     * Both lookups return plain numbers that hold addresses. */
    for (int i = 0; byte_2006DA0[i] != 0; i++) {
        const ProgramEntry *entry = (ProgramEntry *)call_get_item_entry_ptr(byte_2006DA0[i] - 1);
        const ProgramData *data = (ProgramData *)call_resolve_item_object(entry->DataIndex);
        bug_counts[data->BugCategory]++;
    }
}

Next battleItems_countByType_813C584(void) {
    gather_and_count_items(G(u8, R0));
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
void clear_toolkit_unk2004334_halfword(void) {
    u16 *target = eToolkit.Unk2004334_Ptr;
    *target = 0;
}

/* battle_naviStatsClearHalfword_813C678(r10 = toolkit) -> no outputs */
Next battle_naviStatsClearHalfword_813C678(void) {
    clear_toolkit_unk2004334_halfword();
    RETURN_TO_CALLER();
}

/* ── applyNavicustPrograms_813C684 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByByte has no typed C interface yet */
static inline void call_ZeroFillByByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByByte);
}

u8 *work_area_ptr_2006CF8(void);
/* generated wrapper: getWorkAreaPtr_2006CF8_813BD0C calls its typed function work_area_ptr_2006CF8 directly (C values, no guest registers) */
static inline u8 *call_getWorkAreaPtr_2006CF8_813BD0C(void) {
    return work_area_ptr_2006CF8();
}

typedef struct {
    u16 *r0;
    u32 r2;
} call_toolkit_getUnk2004190EntryPtr_813B9FC_result;
/* register form: generated wrapper: toolkit_getUnk2004190EntryPtr_813B9FC has no typed C interface yet */
static inline call_toolkit_getUnk2004190EntryPtr_813B9FC_result call_toolkit_getUnk2004190EntryPtr_813B9FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_getUnk2004190EntryPtr_813B9FC);
    return (call_toolkit_getUnk2004190EntryPtr_813B9FC_result){G(u16, R0), R2};
}

typedef struct {
    u8 *r0;
    u32 r2;
} call_battleObject_getByIndex_813B780_result;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result call_battleObject_getByIndex_813B780(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result){G(u8, R0), R2};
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

u32 store_base_stat_plus_counter(void);
/* generated wrapper: petnavi_setStat42ToStat3EPlusCounter_803CED4 calls its typed function set_stat42_to_stat3e_plus_counter directly (C values, no guest registers) */
static inline void call_petnavi_setStat42ToStat3EPlusCounter_803CED4(u32 *oversized_reg_chip) {
    *oversized_reg_chip = store_base_stat_plus_counter();
}

u32 clear_oversized_reg_chip(u32 untouched);
/* generated wrapper: battle_clearIncompatibleChipSlot_813CEA0 calls its typed function check_chip_vs_navi_stat directly (C values, no guest registers) */
static inline void call_battle_clearIncompatibleChipSlot_813CEA0(u32 *oversized_reg_chip) {
    *oversized_reg_chip = clear_oversized_reg_chip(*oversized_reg_chip);
}

/* applyNavicustPrograms_813C684: 0813C684-0813C808 THUMB, bn6f asm37_0.s:2203
 * Clears the active-kind table, runs the work-area list, the battle program list
 * and the second work-area list, then runs the stat and chip-slot fixups. */

#define ACTIVE_KIND_TABLE  A_byte_2006DD8 /* 8 slots: kind of each program now active */
#define ACTIVE_KIND_SLOTS  8
#define NAVICUST_LIST_SIZE 0x31 /* entries walked by the list passes */

/* Calls the handler at a Thumb code address (the original's mov lr, pc; bx r1).
 * r0 = jump-table offset, r1 = handler, r4 = program ID, r6 = slot, r7 = list base. */
static void invoke_navicust_program(
    u32 handler, u32 program_id, u32 slot,
    u32 base) { /* register form: calls through a guest code address (noted by the tool) */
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
        if (byte_2006DD8[j] == kind) {
            return true;
        }
    }
    return false;
}

/* First pass: walks slots 6..0. Records each active program's kind in the active
 * table, and skips the handler if that kind is already listed in a later slot. */
static void apply_first_pass(u8 *base) {
    for (s32 slot = 6; slot >= 0; slot--) {
        u32 kind = base[slot];
        if (kind == 0) {
            continue;
        }
        u32 program_id = program_id_for_kind(kind);
        if (program_id == 0) {
            continue;
        }
        u8 *object = call_battleObject_getByIndex_813B780(program_id).r0;
        u32 object_kind = *object;
        if (object_kind != 0) {
            byte_2006DD8[slot] = object_kind;
            if (kind_listed_after(object_kind, slot)) {
                continue;
            }
        }
        run_program(program_id, slot, (u32)(uintptr_t)base);
    }
}

/* Second and third passes: run every listed program with a nonzero entry, slots 0..48. */
static void apply_list_pass(u8 *base) {
    for (u32 slot = 0; slot < NAVICUST_LIST_SIZE; slot++) {
        u32 kind = base[slot];
        if (kind == 0) {
            continue;
        }
        u32 program_id = program_id_for_kind(kind);
        if (program_id == 0) {
            continue;
        }
        run_program(program_id, slot, (u32)(uintptr_t)base);
    }
}

/* oversized_reg_chip is set by the last of these calls: set_stat42_to_stat3e_plus_counter, check_chip_vs_navi_stat. */
void apply_navicust_programs_with_oversized_reg_chip(u32 *oversized_reg_chip) {
    call_ZeroFillByByte(ACTIVE_KIND_TABLE, ACTIVE_KIND_SLOTS);
    apply_first_pass(call_getWorkAreaPtr_2006CF8_813BD0C());
    apply_list_pass(call_battle_loadNavicustProgramTable_813BD10());
    apply_list_pass(call_getWorkAreaPtr_2006CC0_813BD14());
    call_petnavi_setStat42ToStat3EPlusCounter_803CED4(oversized_reg_chip);
    call_battle_clearIncompatibleChipSlot_813CEA0(oversized_reg_chip);
}

/* The same for callers that do not need oversized_reg_chip. */
void apply_navicust_programs(void) {
    u32 oversized_reg_chip = 0;
    apply_navicust_programs_with_oversized_reg_chip(&oversized_reg_chip);
}

Next applyNavicustPrograms_813C684(void) {
    /* The original pops r4-r7 on return, so restore their entry values afterwards. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    apply_navicust_programs_with_oversized_reg_chip(&R2);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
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
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_SuperArmor(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Navi stats byte that turns on Super Armor (no flinching when hit). */
enum { NAVI_STAT_SUPER_ARMOR = 0x23 };

/* NaviCust program "SuperArmor": enable Super Armor in the current PET navi's stats. */
NaviStatsSlot apply_super_armor_program(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_SuperArmor(0, NAVI_STAT_SUPER_ARMOR, 1);
}

Next navicust_NCP_SuperArmor(void) {
    NaviStatsSlot result = apply_super_armor_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Custom1 ── */
enum {
    CUSTOM1_STAT = 0xA, /* navi stat raised by the Custom+1 program */
    CUSTOM1_STAT_MAX = 8
};

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Raise the current navi's Custom stat by one, capped at 8. */
static void raise_custom_level_navicust_NCP_Custom1(void) {
    s32 custom = find_curpet_navi_stats_byte(0, CUSTOM1_STAT).value + 1;

    if (custom > CUSTOM1_STAT_MAX) {
        custom = CUSTOM1_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, CUSTOM1_STAT, custom);
}

/* NaviCust "Custom +1" program. */
void apply_custom1_program(void) {
    raise_custom_level_navicust_NCP_Custom1();
}

/* navicust_NCP_Custom1(): also leaves the new Custom stat and the navi's stats record */
Next navicust_NCP_Custom1(void) {
    raise_custom_level_navicust_NCP_Custom1();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Custom2 ── */
enum {
    CUSTOM_LEVEL_STAT = offsetof(NaviStats, CustomLevel), /* which navi stat byte is raised */
    CUSTOM_LEVEL_BONUS = 2,                               /* what this NaviCust program adds to the custom level */
    CUSTOM_LEVEL_MAX = 8                                  /* the raised custom level is capped here */
};

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Raises the selected PET navi's CustomLevel stat by 2, capped at 8. */
static void raise_custom_level(void) {
    u32 level = find_curpet_navi_stats_byte(0, CUSTOM_LEVEL_STAT).value + CUSTOM_LEVEL_BONUS;
    if (level > CUSTOM_LEVEL_MAX) {
        level = CUSTOM_LEVEL_MAX;
    }
    store_cur_pet_navi_stats_byte(0, CUSTOM_LEVEL_STAT, level);
}

void navicust_NCP_Custom2_update(void) {
    raise_custom_level();
}

/* navicust_NCP_Custom2(void) at 0x0813C838: leaves the stored level and the navi's stats record. */
Next navicust_NCP_Custom2(void) {
    raise_custom_level();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_MegFldr1 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    MEG_FOLDER_STAT = 0xB, /* navi stat: number of MegaChips the folder may hold */
    MEG_FOLDER_STAT_MAX = 10
};

/* Raise the current navi's MegaChip folder limit by one, capped at 10. */
static void raise_meg_folder_limit(void) {
    s32 limit = find_curpet_navi_stats_byte(0, MEG_FOLDER_STAT).value + 1;

    if (limit > MEG_FOLDER_STAT_MAX) {
        limit = MEG_FOLDER_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, MEG_FOLDER_STAT, limit);
}

/* NaviCust program MegFldr1. */
void apply_meg_folder_1(void) {
    raise_meg_folder_limit();
}

Next navicust_NCP_MegFldr1(void) {
    raise_meg_folder_limit();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_MegFldr2 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_MEGA_FOLDER_LIMIT = 0x0B, /* stat byte raised by the MegFldr2 program */
    MEGFLDR2_BONUS = 2,
    MEGA_FOLDER_LIMIT_MAX = 10
};

/* NaviCust program MegFldr2: raise the current Navi's Mega Chip folder limit
 * by 2, capped at 10. */
static void raise_mega_folder_limit(void) {
    s32 limit = find_curpet_navi_stats_byte(0, NAVI_STAT_MEGA_FOLDER_LIMIT).value + MEGFLDR2_BONUS;

    if (limit > MEGA_FOLDER_LIMIT_MAX) {
        limit = MEGA_FOLDER_LIMIT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, NAVI_STAT_MEGA_FOLDER_LIMIT, limit);
}

void apply_megfldr2(void) {
    raise_mega_folder_limit();
}

Next navicust_NCP_MegFldr2(void) {
    raise_mega_folder_limit();
    RETURN_TO_CALLER();
}

/* ── navicust_GigFldr1 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviStats byte that the GigFldr1 program raises: the folder's Giga chip limit */
enum { GIGFLDR1_STAT_GIGA_LIMIT = 0xC, GIGFLDR1_GIGA_LIMIT_MAX = 10 };

/* The new Giga chip limit and the navi stats record it was written to. */

/* NaviCust program GigFldr1: allow one more Giga chip in the folder, capped at 10. */
static void apply_gig_folder1(void) {
    s32 limit = find_curpet_navi_stats_byte(0, GIGFLDR1_STAT_GIGA_LIMIT).value + 1;

    if (limit > GIGFLDR1_GIGA_LIMIT_MAX) {
        limit = GIGFLDR1_GIGA_LIMIT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, GIGFLDR1_STAT_GIGA_LIMIT, limit);
}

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
    FSTBARR_STAT_OFFSET = 6,    /* navi stat byte that this program turns on */
    FSTBARR_STAT_ENABLED = 1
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
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    SHIELD_NAVI = 0,              /* navi argument of the stats store */
    SHIELD_NAVI_STAT = 7,         /* navi stat field the Shield program overrides */
    SHIELD_NAVI_STAT_VALUE = 0x3B /* value that selects the Shield ability */
};

/* NaviCust "Shield" program: store the Shield ability in the current PET navi's stats.
 * Returns where the navi's stats record is. */
static NaviStatsSlot apply_shield_program(void) {
    return store_cur_pet_navi_stats_byte(SHIELD_NAVI, SHIELD_NAVI_STAT, SHIELD_NAVI_STAT_VALUE);
}

Next navicust_NCP_Shield(void) {
    NaviStatsSlot slot = apply_shield_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Reflect ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviCust "Reflect" program: arguments of the navi stats write. */
enum {
    REFLECT_NAVI_ARG = 0,     /* navi argument of the stats write */
    REFLECT_STAT_FIELD = 7,   /* navi stat byte the program changes */
    REFLECT_STAT_VALUE = 0x8B /* value that grants Reflect */
};

/* What applying the program hands back to its caller. */

/* Apply the Reflect program to the current PET navi's stats. */
static void apply_reflect_program(void) {
    store_cur_pet_navi_stats_byte(REFLECT_NAVI_ARG, REFLECT_STAT_FIELD, REFLECT_STAT_VALUE);
}

Next navicust_NCP_Reflect(void) {
    apply_reflect_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AntiDmg ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Arguments of the stats write made by the AntiDmg NaviCust program. */
enum { ANTI_DMG_STATS_NAVI_ARG = 0, ANTI_DMG_STATS_FIELD = 0x07, ANTI_DMG_STATS_VALUE = 0x3D };

/* Apply the AntiDmg NaviCust program: set navi stats byte 0x07 of the current PET navi to 0x3D.
 * Returns the address of that navi's stats record. */
static u8 *apply_anti_dmg_program(void) {
    NaviStatsSlot slot =
        store_cur_pet_navi_stats_byte(ANTI_DMG_STATS_NAVI_ARG, ANTI_DMG_STATS_FIELD, ANTI_DMG_STATS_VALUE);
    return slot.entry;
}

/* navicust_NCP_AntiDmg() -> r2 = value written, r3 = navi stats record */
Next navicust_NCP_AntiDmg(void) {
    R3 = (u32)(uintptr_t)apply_anti_dmg_program();
    R2 = ANTI_DMG_STATS_VALUE;
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FlotShoe ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_FlotShoe(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviCust program "FlotShoe": give the current PET navi the Float Shoes ability
 * (its FloatShoes stat byte is set to 1).
 * SetCurPETNaviStatsByte takes the byte's offset inside NaviStats, so the offset
 * comes from the struct member rather than a named constant. */
NaviStatsSlot install_float_shoes(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_FlotShoe(0, __builtin_offsetof(struct NaviStats, FloatShoes), 1);
}

Next navicust_NCP_FlotShoe(void) {
    NaviStatsSlot result = install_float_shoes();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AirShoes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_AirShoes(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviCust program "AirShoes": give the current PET Navi the Air Shoes ability. */
NaviStatsSlot install_air_shoes(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_AirShoes(0, offsetof(NaviStats, AirShoes), 1);
}

/* navicust_NCP_AirShoes(); the callee's results and flags are left as SetCurPETNaviStatsByte returns them */
Next navicust_NCP_AirShoes(void) {
    NaviStatsSlot result = install_air_shoes();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_UnderSht ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_UnderSht(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* set_under_shirt_navi_stat: sets the under-shirt byte in the stat record of the
 * currently selected navi to 1. The callee takes the byte offset of the field
 * within the record, so the offset comes from the struct type. The callee's
 * result registers and flags are left as they are, as in the original. */
NaviStatsSlot set_under_shirt_navi_stat(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_UnderSht(0, offsetof(struct NaviStats, UnderShirt), 1);
}

/* navicust_NCP_UnderSht: thin adapter, returns to the caller. */
Next navicust_NCP_UnderSht(void) {
    NaviStatsSlot result = set_under_shirt_navi_stat();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChpShufl ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_CHIP_SHUFFLE = 0x60, /* offset of the navi stats byte that records the ChpShufl program */
    CHIP_SHUFFLE_ENABLED = 1
};

/* ChpShufl NaviCust program: enable chip shuffle for the current PET navi.
 * Returns the stats slot of the navi that was written. */
static NaviStatsSlot apply_ncp_chip_shuffle(void) {
    /* first argument is 0, as in the original */
    return store_cur_pet_navi_stats_byte(0, NAVI_STAT_CHIP_SHUFFLE, CHIP_SHUFFLE_ENABLED);
}

Next navicust_NCP_ChpShufl(void) {
    NaviStatsSlot slot = apply_ncp_chip_shuffle();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_NumbrOpn ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_NUMBER_OPEN = 0x61, /* Navi stat byte set by the NumbrOpn (Number Open) NaviCust program */
    NUMBER_OPEN_ENABLED = 1,
};

/* Install the NumbrOpn NaviCust program: switch its stat on for the current PET Navi.
 * Returns the address of that Navi's stats record. */
static u8 *apply_numbr_opn(void) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STAT_NUMBER_OPEN, NUMBER_OPEN_ENABLED).entry;
}

/* navicust_NCP_NumbrOpn() -> r2 = the value stored, r3 = the Navi's stats record */
Next navicust_NCP_NumbrOpn(void) {
    R3 = (u32)(uintptr_t)apply_numbr_opn();
    R2 = NUMBER_OPEN_ENABLED;
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SneakRun ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte switched on by the SneakRun NaviCust program. */
enum { NAVI_STAT_SNEAK_RUN = 0x1E, SNEAK_RUN_ENABLED = 1 };

/* What applying the program wrote: the flag value and the stats record of the navi that received it. */

/* NaviCust program "SneakRun": enable its flag in the current PET navi's stats. */
static void apply_sneak_run_program(void) {
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_SNEAK_RUN, SNEAK_RUN_ENABLED);
}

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
    FISH_STAT_OFFSET = 0x27, /* navi stats byte that the Fish program sets */
    FISH_STAT_VALUE = 4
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
    NCP_BATTERY_STAT_OFFSET = 0x27, /* offset of the stat byte in the NaviStats record */
    NCP_BATTERY_STAT_VALUE = 8,     /* new value of that stat byte */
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
    u32 stats = call_GetCurPETNaviStatsByte_navicust_NCP_Collect(0, NAVI_STATS_NCP_FLAGS_OFFSET);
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
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte switched on by the Humor program. */
enum { NCP_HUMOR_STAT_OFFSET = 0x25, NCP_HUMOR_ENABLED = 1 };

/* NaviCust program "Humor": turn on its flag in the current PET Navi's stats. */
static NaviStatsSlot apply_ncp_humor(void) {
    return store_cur_pet_navi_stats_byte(0, NCP_HUMOR_STAT_OFFSET, NCP_HUMOR_ENABLED);
}

/* navicust_NCP_Humor(): leaves the stored value and the address of the Navi's stats record for the caller. */
Next navicust_NCP_Humor(void) {
    NaviStatsSlot slot = apply_ncp_humor();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Poem ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_POEM = 0x5F, /* Navi stat byte set by the Poem NaviCust program */
    NCP_POEM_ENABLED = 1
};

/* NaviCust program "Poem": turn on its flag in the current PET Navi's stats. */
static void apply_ncp_poem(void) {
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_POEM, NCP_POEM_ENABLED);
}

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
    NAVI_STAT_SLIP_RUNNER_FLAG = 0x35 /* byte in the navi stats that enables SlipRunner */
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
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte that the AutoHeal NaviCust program turns on */
enum { NAVI_STAT_AUTO_HEAL = 0x36 };

/* NaviCust program "AutoHeal": enable the AutoHeal ability in the current
 * PET Navi's stats. */
static u8 enable_auto_heal(void) {
    u8 result;

    result = 1;
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_AUTO_HEAL, result);
    return result;
}

Next navicust_NCP_AutoHeal(void) {
    u8 result = enable_auto_heal();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_BustPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r3;
} call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){R0, R3};
}

/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_BustPack(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCurPETNaviStatsByte);
}

/* BustPack: raise each NaviCust stat cap (ATK / DEF / SPD, slots 1-3) by 3,
 * clamped to a maximum of 4.  Operates on the current PET (index 0). */

/* register form: the Get/SetCurPETNaviStatsByte wrappers parameterise only r0
 * (PET index); the stat slot (r1) and new cap value (r2) must already be in
 * the guest register file before each call. */
static void bust_pack(void) {
    for (u32 slot = 1; slot <= 3; slot++) {
        R1 = slot; /* register form: slot for Get */
        u32 stat = call_GetCurPETNaviStatsByte(0).r0;
        s32 value = (s32)(stat + 3);
        if (value > 4) {
            value = 4;
        }
        R1 = slot;       /* register form: slot for Set */
        R2 = (u32)value; /* register form: new cap for Set */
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
NaviStatsSlot apply_super_armor_program(void);
/* generated wrapper: navicust_NCP_SuperArmor calls its typed function apply_super_armor_program directly (C values, no guest registers) */
static inline void call_navicust_NCP_SuperArmor(void) {
    apply_super_armor_program();
}

NaviStatsSlot install_float_shoes(void);
/* generated wrapper: navicust_NCP_FlotShoe calls its typed function install_float_shoes directly (C values, no guest registers) */
static inline void call_navicust_NCP_FlotShoe(void) {
    install_float_shoes();
}

NaviStatsSlot install_air_shoes(void);
/* generated wrapper: navicust_NCP_AirShoes calls its typed function install_air_shoes directly (C values, no guest registers) */
static inline void call_navicust_NCP_AirShoes(void) {
    install_air_shoes();
}

NaviStatsSlot set_under_shirt_navi_stat(void);
/* generated wrapper: navicust_NCP_UnderSht calls its typed function set_under_shirt_navi_stat directly (C values, no guest registers) */
static inline NaviStatsSlot call_navicust_NCP_UnderSht(void) {
    return set_under_shirt_navi_stat();
}

/* Body Pack: a NaviCust program that grants the effects of four others,
 * applied in this order: SuperArmor, FloatShoes, AirShoes and UnderShirt. */
static NaviStatsSlot apply_body_pack(void) {
    call_navicust_NCP_SuperArmor();
    call_navicust_NCP_FlotShoe();
    call_navicust_NCP_AirShoes();
    return call_navicust_NCP_UnderSht();
}

/* navicust_NCP_BodyPack(r10 = toolkit) */
Next navicust_NCP_BodyPack(void) {
    NaviStatsSlot slot = apply_body_pack();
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
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviCust program "BugStop": set byte 0x1F of the current PET navi's stats to 1. */
enum { NAVI_STAT_BUG_STOP = 0x1F };

static u8 apply_bug_stop_program(void) {
    u8 result;

    result = 1;
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_BUG_STOP, result);
    return result;
}

Next navicust_NCP_BugStop(void) {
    u8 result = apply_bug_stop_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Rush ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte 0x0D holds the support-program flags; bit 0 is set by the Rush NaviCust part. */
enum { NCP_STATS_NAVI = 0, NCP_STAT_SUPPORT_FLAGS = 0x0D, NCP_SUPPORT_RUSH = 0x01 };

/* layout as this function uses it: the flags byte it stored and the stats record it went into */

/* NaviCust part "Rush": turn on Rush support in the current PET's navi stats. */
static void enable_rush_support(void) {
    u32 support_flags = find_curpet_navi_stats_byte(NCP_STATS_NAVI, NCP_STAT_SUPPORT_FLAGS).value | NCP_SUPPORT_RUSH;
    store_cur_pet_navi_stats_byte(NCP_STATS_NAVI, NCP_STAT_SUPPORT_FLAGS, support_flags);
}

Next navicust_NCP_Rush(void) {
    enable_rush_support();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Beat ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte that the Beat NaviCust program marks, and Beat's bit in it. */
enum { NAVI_STAT_SUPPORT_PROGRAMS = 0x0D, SUPPORT_PROGRAM_BEAT = 0x02 };

/* NaviCust "Beat" program: set Beat's bit in the current navi's stats,
 * keeping the other bits of that byte. */
static void apply_beat_program(void) {
    u32 programs = find_curpet_navi_stats_byte(0, NAVI_STAT_SUPPORT_PROGRAMS).value | SUPPORT_PROGRAM_BEAT;
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_SUPPORT_PROGRAMS, programs);
}

Next navicust_NCP_Beat(void) {
    apply_beat_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Tango ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Byte of the current navi's stats that holds NaviCust program flags, and Tango's bit in it. */
enum { TANGO_STATS_BYTE = 0x0D, TANGO_STATS_FLAG = 0x04 };

/* What applying the program leaves behind for the caller. */

/* NaviCust program "Tango": turn on its flag in the current PET navi's stats,
 * keeping the other bits of that byte. */
static void apply_tango_program(void) {
    u32 program_flags = find_curpet_navi_stats_byte(0, TANGO_STATS_BYTE).value | TANGO_STATS_FLAG;
    store_cur_pet_navi_stats_byte(0, TANGO_STATS_BYTE, program_flags);
}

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
    if ((s32)next_level > ATTACK_PLUS1_MAX_LEVEL) {
        next_level = ATTACK_PLUS1_MAX_LEVEL;
    }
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

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Speed Plus 1 NCP: raise the current PET navi speed stat byte by one, capped at 4.
 * Navi 0 is the one currently selected on the PET. */
static void apply_speed_plus_one(void) {
    s32 new_speed = find_curpet_navi_stats_byte(0, NAVI_SPEED_STAT_OFFSET).value + 1;
    if (new_speed > NAVI_SPEED_STAT_CAP) {
        new_speed = NAVI_SPEED_STAT_CAP;
    }
    store_cur_pet_navi_stats_byte(0, NAVI_SPEED_STAT_OFFSET, new_speed);
}

/* navicust_NCP_SpeedPlus1: 0813CAF8-0813CB14 THUMB */
Next navicust_NCP_SpeedPlus1(void) {
    apply_speed_plus_one();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChargePlus1 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    CHARGE_STAT_OFFSET = 3, /* navi stats byte raised by the Charge+1 program */
    CHARGE_STAT_MAX = 4
};

/* NaviCust "Charge +1": raise the current PET navi's Charge stat by one, up to 4. */
static void apply_charge_plus_one(void) {
    s32 charge = find_curpet_navi_stats_byte(0, CHARGE_STAT_OFFSET).value + 1;

    if (charge > CHARGE_STAT_MAX) {
        charge = CHARGE_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, CHARGE_STAT_OFFSET, charge);
}

Next navicust_NCP_ChargePlus1(void) {
    apply_charge_plus_one();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AttckMAX ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    ATTCK_MAX_NAVI = 0,        /* navi stats entry 0 (MegaMan) */
    ATTCK_MAX_STAT_ATTACK = 1, /* byte offset of the buster Attack stat */
    ATTCK_MAX_LEVEL = 4        /* highest stored Attack value */
};

/* NaviCust "AttckMAX" program: raise MegaMan's buster Attack to its maximum. */
static void apply_attack_max_program(void) {
    store_cur_pet_navi_stats_byte(ATTCK_MAX_NAVI, ATTCK_MAX_STAT_ATTACK, ATTCK_MAX_LEVEL);
}

Next navicust_NCP_AttckMAX(void) {
    apply_attack_max_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SpeedMAX ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_SPEED = 2, /* byte of the navi's stats that holds the Speed level */
    NAVI_SPEED_MAX = 4   /* the Speed level SpeedMAX gives */
};

/* NaviCust program "SpeedMAX": set the current PET navi's Speed to its maximum.
 * Returns where the stats writer stored it. */
static NaviStatsSlot apply_speed_max(void) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STAT_SPEED, NAVI_SPEED_MAX);
}

Next navicust_NCP_SpeedMAX(void) {
    NaviStatsSlot slot = apply_speed_max();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChargMAX ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviCust "ChargeMAX" program values */
enum {
    CHARGMAX_STAT_ARG0 = 0,   /* navi argument of the PET stats writer, always 0 here */
    CHARGMAX_STAT_CHARGE = 3, /* Navi stat byte: buster Charge level */
    CHARGMAX_CHARGE_LEVEL = 4 /* highest Charge level (zero-based) */
};

/* ChargeMAX program: max out the buster's Charge stat of the current PET Navi.
 * Returns the location of the Navi's stats record. */
static NaviStatsSlot apply_charge_max_program(void) {
    return store_cur_pet_navi_stats_byte(CHARGMAX_STAT_ARG0, CHARGMAX_STAT_CHARGE, CHARGMAX_CHARGE_LEVEL);
}

Next navicust_NCP_ChargMAX(void) {
    NaviStatsSlot slot = apply_charge_max_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus50 ── */
#define HP_PLUS_50_AMOUNT 0x32

/* NaviCust program "HP+50": add 50 to the HP bonus, the first halfword of the
 * stats block the toolkit points to. */
static void apply_hp_plus_50(void) {

    u16 *hpBonus = eToolkit.Unk2004334_Ptr;

    *hpBonus += HP_PLUS_50_AMOUNT;
}

/* navicust_NCP_HPPlus50 */
Next navicust_NCP_HPPlus50(void) {
    apply_hp_plus_50();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus100 ── */
#define HP_PLUS_100_BONUS 100

/* NaviCust "HP+100" program: raise the HP bonus halfword by 100. */
static void add_hp_plus_100(void) {

    u16 *hpBonus = eToolkit.Unk2004334_Ptr;

    *hpBonus += HP_PLUS_100_BONUS;
}

/* navicust_NCP_HPPlus100: no arguments and no results. */
Next navicust_NCP_HPPlus100(void) {
    add_hp_plus_100();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus200 ── */
#define HP_PLUS_200_BONUS 200

/* Add the HP+200 program's bonus to the accumulated HP bonus. */
static u32 apply_hp_plus_200(u16 *bonus) {
    u32 update;

    update = *bonus;
    *bonus = update + HP_PLUS_200_BONUS;
    return update;
}

Next navicust_NCP_HPPlus200(void) {
    /* pointer field Unk2004334_Ptr is still u32 */
    u32 update = apply_hp_plus_200(eToolkit.Unk2004334_Ptr);
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus300 ── */
#define NCP_HP_PLUS_300_BONUS 0x12C

/* NaviCust program "HP+300": add 300 to the accumulated max HP bonus. */
static void add_hp_plus_300(void) {
    u16 *hpBonus = eToolkit.Unk2004334_Ptr;

    *hpBonus += NCP_HP_PLUS_300_BONUS;
}

Next navicust_NCP_HPPlus300(void) {
    add_hp_plus_300();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus400 ── */
/* Navicust program "HP+400": add 400 to the current max-HP bonus.
 * The bonus is the halfword that the toolkit's Unk2004334_Ptr field points to. */
enum {
    MAX_HP_PROGRAM_BONUS = 400 /* max HP granted by this Navicust program */
};

static void ncp_add_hp_plus_400(void) {
    /* The G() stays until the header types this field: it is the only source of the bonus address. */
    u16 *maxHpBonus = eToolkit.Unk2004334_Ptr;

    *maxHpBonus += MAX_HP_PROGRAM_BONUS;
}

/* navicust_NCP_HPPlus400() -> nothing */
Next navicust_NCP_HPPlus400(void) {
    ncp_add_hp_plus_400();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus500 ── */
#define NCP_HPPLUS500_BONUS 500

/* NaviCust program "HP+500": add 500 to the accumulated HP bonus (only the low 16 bits are kept). */
static void apply_hp_plus_500(void) {
    u16 *hp_bonus = eToolkit.Unk2004334_Ptr;

    *hp_bonus += NCP_HPPLUS500_BONUS;
}

/* navicust_NCP_HPPlus500 -> the 500 bonus constant */
Next navicust_NCP_HPPlus500(void) {
    apply_hp_plus_500();
    RETURN_TO_CALLER();
}

/* ── pet_processPETNaviStatSlots_813CBCC ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
u32 cur_pet_navi_stat_1f_is_one(void);
void zero_stat_slot_buffer(void);
u32 get_unk200431c_byte_capped3(u32 index);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
u8 set_curNaviStatsFlag31(void);
NaviStatsSlot set_cur_navi_pet_bug_flag(u8 value);
u32 reset_cur_navi_stats_byte19(void);
NaviStatsSlot reset_cur_navi_round_stats(u32 *clear_arg);
u8 *clear_cur_navi_round_and_battle_flags(void);
u32 set_cur_navi_stats_byte63(void);
NaviStatsSlot clear_cur_navi_stats_byte63(void);
u32 clear_cur_navi_stats_byte63_sub_813CD70(void);
u8 clear_selected_pet_navi_stats(void);
NaviStatsSlot set_cur_navi_stat_flag_on(void);
NaviStatsSlot pet_select_bug_stat_slot_mode1(void);
Sub813CDC0Result sub_813CDC0_body(u32 first_word, u32 second_word);
NaviStatsSlot run_sub_813CDD8_with_defaults(void);
NaviStatsSlot set_navi_stats_byte_0d_to_ff(void);
void increment_navi_stats_byte18(void);
void increment_navi_stats_byte18_by_2(void);
void add_three_to_navi_stats_byte18(void);
u32 sub_813CE4C_typed(void);
u32 sub_813CE56_typed(void);
u32 sub_813CE60_typed(void);
u32 set_cur_navi_stat_1a(void);
u8 *reset_selected_pet_navi_stat(void);

/* EVENT_1720, split into the two arguments of the event flag functions */
#define EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC 0x17
#define EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC 0x20

#define NAVI_BUG_CATEGORY_END 0x10

/* byte offsets into the bug handler table: 16 * category + 4 * level */
enum {
    PROCESSING_BUG_LEVEL1 = 0x14,
    PROCESSING_BUG_LEVEL2 = 0x18,
    PROCESSING_BUG_LEVEL3 = 0x1C,
    FLAG24_BUG_LEVEL1 = 0x24,
    FLAG24_BUG_LEVEL2 = 0x28,
    FLAG24_BUG_LEVEL3 = 0x2C,
    BYTE19_BUG_LEVEL1 = 0x34,
    BYTE19_BUG_LEVEL2 = 0x38,
    BYTE19_BUG_LEVEL3 = 0x3C,
    BYTE63_BUG_LEVEL1 = 0x44,
    BYTE63_BUG_LEVEL2 = 0x48,
    BYTE63_BUG_LEVEL3 = 0x4C,
    FLAG28_BUG_LEVEL1 = 0x54,
    FLAG28_BUG_LEVEL2 = 0x58,
    FLAG28_BUG_LEVEL3 = 0x5C,
    FLAG26_BUG_LEVEL1 = 0x64,
    FLAG26_BUG_LEVEL2 = 0x68,
    FLAG26_BUG_LEVEL3 = 0x6C,
    STAT_PAIR_BUG_LEVEL1 = 0x74,
    STAT_PAIR_BUG_LEVEL2 = 0x78,
    STAT_PAIR_BUG_LEVEL3 = 0x7C,
    BYTE0D_BUG_LEVEL1 = 0x84,
    BYTE0D_BUG_LEVEL2 = 0x88,
    BYTE0D_BUG_LEVEL3 = 0x8C,
    BYTE18_BUG_LEVEL1 = 0x94,
    BYTE18_BUG_LEVEL2 = 0x98,
    BYTE18_BUG_LEVEL3 = 0x9C,
    BYTE62_BUG_LEVEL1 = 0xA4,
    BYTE62_BUG_LEVEL2 = 0xA8,
    BYTE62_BUG_LEVEL3 = 0xAC,
    BYTE1A_BUG_LEVEL1 = 0xB4,
    BYTE1A_BUG_LEVEL2 = 0xB8,
    BYTE1A_BUG_LEVEL3 = 0xBC,
    BYTE1A_RESET_BUG_LEVEL1 = 0xC4,
    BYTE1A_RESET_BUG_LEVEL2 = 0xC8,
    BYTE1A_RESET_BUG_LEVEL3 = 0xCC
};

/* the stat value each of these handlers passes to its stat writer */
enum {
    FLAG24_VALUE = 1,
    BYTE19_LEVEL3_VALUE = 4,
    BYTE63_LEVEL2_VALUE = 3,
    FLAG26_VALUE = 1,
    STAT_PAIR_LEVEL1_VALUE = 1,
    STAT_PAIR_LEVEL3_VALUE = 3,
    BYTE0D_VALUE = 0xFF,
    BYTE18_MARK_VALUE = 3,
    BYTE62_LEVEL1_VALUE = 3,
    BYTE62_LEVEL2_VALUE = 2,
    BYTE62_LEVEL3_VALUE = 1,
    BYTE1A_RESET_VALUE = 0x0A
};

/* Run the bug handler at this table offset. Returns the stat value the handler worked with. */
static u32 run_navi_bug_handler(u32 offset, s32 category) {
    u32 stat_value = 0;

    switch (offset) {
    case PROCESSING_BUG_LEVEL1:
    case PROCESSING_BUG_LEVEL2:
    case PROCESSING_BUG_LEVEL3:
        stat_value = set_curNaviStatsFlag31();
        break;
    case FLAG24_BUG_LEVEL1:
    case FLAG24_BUG_LEVEL2:
    case FLAG24_BUG_LEVEL3:
        set_cur_navi_pet_bug_flag(FLAG24_VALUE);
        stat_value = FLAG24_VALUE;
        break;
    case BYTE19_BUG_LEVEL1:
        stat_value = reset_cur_navi_stats_byte19();
        break;
    case BYTE19_BUG_LEVEL2:
        reset_cur_navi_round_stats(&stat_value);
        break;
    case BYTE19_BUG_LEVEL3:
        clear_cur_navi_round_and_battle_flags();
        stat_value = BYTE19_LEVEL3_VALUE;
        break;
    case BYTE63_BUG_LEVEL1:
        stat_value = set_cur_navi_stats_byte63();
        break;
    case BYTE63_BUG_LEVEL2:
        clear_cur_navi_stats_byte63();
        stat_value = BYTE63_LEVEL2_VALUE;
        break;
    case BYTE63_BUG_LEVEL3:
        stat_value = clear_cur_navi_stats_byte63_sub_813CD70();
        break;
    case FLAG28_BUG_LEVEL1:
    case FLAG28_BUG_LEVEL2:
    case FLAG28_BUG_LEVEL3:
        stat_value = clear_selected_pet_navi_stats();
        break;
    case FLAG26_BUG_LEVEL1:
    case FLAG26_BUG_LEVEL2:
    case FLAG26_BUG_LEVEL3:
        set_cur_navi_stat_flag_on();
        stat_value = FLAG26_VALUE;
        break;
    case STAT_PAIR_BUG_LEVEL1:
        pet_select_bug_stat_slot_mode1();
        stat_value = STAT_PAIR_LEVEL1_VALUE;
        break;
    case STAT_PAIR_BUG_LEVEL2:
        /* the first argument is only handed back, so it has no effect here */
        stat_value = sub_813CDC0_body(0, category).stat_value;
        break;
    case STAT_PAIR_BUG_LEVEL3:
        run_sub_813CDD8_with_defaults();
        stat_value = STAT_PAIR_LEVEL3_VALUE;
        break;
    case BYTE0D_BUG_LEVEL1:
    case BYTE0D_BUG_LEVEL2:
    case BYTE0D_BUG_LEVEL3:
        set_navi_stats_byte_0d_to_ff();
        stat_value = BYTE0D_VALUE;
        break;
    case BYTE18_BUG_LEVEL1:
        increment_navi_stats_byte18();
        stat_value = BYTE18_MARK_VALUE;
        break;
    case BYTE18_BUG_LEVEL2:
        increment_navi_stats_byte18_by_2();
        stat_value = BYTE18_MARK_VALUE;
        break;
    case BYTE18_BUG_LEVEL3:
        add_three_to_navi_stats_byte18();
        stat_value = BYTE18_MARK_VALUE;
        break;
    case BYTE62_BUG_LEVEL1:
        sub_813CE4C_typed();
        stat_value = BYTE62_LEVEL1_VALUE;
        break;
    case BYTE62_BUG_LEVEL2:
        sub_813CE56_typed();
        stat_value = BYTE62_LEVEL2_VALUE;
        break;
    case BYTE62_BUG_LEVEL3:
        sub_813CE60_typed();
        stat_value = BYTE62_LEVEL3_VALUE;
        break;
    case BYTE1A_BUG_LEVEL1:
    case BYTE1A_BUG_LEVEL2:
    case BYTE1A_BUG_LEVEL3:
        stat_value = set_cur_navi_stat_1a();
        break;
    case BYTE1A_RESET_BUG_LEVEL1:
    case BYTE1A_RESET_BUG_LEVEL2:
    case BYTE1A_RESET_BUG_LEVEL3:
        reset_selected_pet_navi_stat();
        stat_value = BYTE1A_RESET_VALUE;
        break;
    default:
        break; /* categories 1-15 with levels 1-3 do not reach any other offset that does work */
    }
    return stat_value;
}

/* Apply the NaviCust bug effects to the current navi: for each bug category with a
 * non-zero level (1-3), run that category and level's handler. EVENT_1720 is cleared
 * first and set again after any handler runs. Returns the last handler's stat value,
 * or the value passed in if no handler ran. */
u32 process_navi_bug_slots(u32 stat_value) {
    story_flag_clear_from_immediate(EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC,
                                    EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC);

    if (cur_pet_navi_stat_1f_is_one() == 1) {
        zero_stat_slot_buffer();
        return stat_value;
    }

    for (s32 category = 1; category < NAVI_BUG_CATEGORY_END; category++) {
        u32 level = get_unk200431c_byte_capped3(category);
        if (level == 0) {
            continue;
        }

        /* the table holds 4 handler pointers (levels 0-3) per category */
        u32 offset = (level << 2) + (category << 4);
        stat_value = run_navi_bug_handler(offset, category);
        story_flag_set_from_immediate(EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC,
                                      EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC);
    }
    return stat_value;
}

Next pet_processPETNaviStatSlots_813CBCC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = process_navi_bug_slots(R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── pet_nullStub_813CCE8 ── */
/*
 * pet_nullStub_813CCE8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CCE8-0813CCEC THUMB, bn6f asm37_0.s:3194). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CCE8_typed) */
static Next L_pet_nullStub_813CCE8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CCE8:;
    /* 0813CCE8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CCEA: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CCE8_typed(void) {
    u32 return_address = LR;
    run(L_pet_nullStub_813CCE8);
    LR = return_address;
}

/*
 * pet_nullStub_813CCE8() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_nullStub_813CCE8(void) {
    sub_813CCE8_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsFlag31 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Byte offset in the current navi's NaviStats record holding the flag this part sets. */
enum { NAVI_STATS_FLAG_BYTE = 0x31 };

/* Set flag byte NAVI_STATS_FLAG_BYTE to 1 on the current PET navi (navi argument 0).
 * Returns the value stored, which the original leaves behind as its output. */
u8 set_curNaviStatsFlag31(void) {
    u8 flag_value = 1;

    store_cur_pet_navi_stats_byte(0, NAVI_STATS_FLAG_BYTE, flag_value);
    return flag_value;
}

/* pet_setCurNaviStatsFlag31(void) -> r2 = the flag value stored */
Next pet_setCurNaviStatsFlag31(void) {
    R2 = set_curNaviStatsFlag31();
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CCFC ── */
/*
 * pet_emptyStub_813CCFC: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CCFC-0813CD00 THUMB, bn6f asm37_0.s:3216). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CCFC_typed) */
static Next L_pet_emptyStub_813CCFC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CCFC:;
    /* 0813CCFC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CCFE: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CCFC_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CCFC);
    LR = return_address;
}

/*
 * pet_emptyStub_813CCFC() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CCFC(void) {
    sub_813CCFC_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsFlag24_813CD00 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    CUR_NAVI_ARG = 0,              /* navi argument used to store into the current PET navi's stats */
    NAVI_STATS_PET_BUG_FLAG = 0x24 /* offset of the stats flag set from the PET bug dispatch */
};

/* Set the PET bug flag in the current PET navi's stats; returns where the stats record is. */
NaviStatsSlot set_cur_navi_pet_bug_flag(u8 value) {
    return store_cur_pet_navi_stats_byte(CUR_NAVI_ARG, NAVI_STATS_PET_BUG_FLAG, value);
}

Next pet_setCurNaviStatsFlag24_813CD00(void) {
    NaviStatsSlot slot = set_cur_navi_pet_bug_flag(1);
    R2 = 1;
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CD10 ── */
/*
 * pet_emptyStub_813CD10: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD10-0813CD14 THUMB, bn6f asm37_0.s:3237). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD10_typed) */
static Next L_pet_emptyStub_813CD10(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD10:;
    /* 0813CD10: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD12: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CD10_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CD10);
    LR = return_address;
}

/*
 * pet_emptyStub_813CD10() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CD10(void) {
    sub_813CD10_typed();
    return DONE;
}

/* ── pet_resetCurNaviStatsByte19 ── */
/* Passed to clear_cur_navi_stats_byte19; the call leaves it in place for the caller. */
enum { CLEAR_BYTE19_PASSTHROUGH_VALUE = 2 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats_for_round(void);

NaviStatsSlot clear_cur_navi_stats_byte19(u32 value);

/* Re-initialize the current navi's per-round stats, then clear stats byte 19.
 * Returns the passthrough value and the address of the navi's stats record. */
u32 reset_cur_navi_stats_byte19(void) {
    init_navi_stats_for_round();
    clear_cur_navi_stats_byte19(CLEAR_BYTE19_PASSTHROUGH_VALUE);
    u32 result = CLEAR_BYTE19_PASSTHROUGH_VALUE;
    return result;
}

Next pet_resetCurNaviStatsByte19(void) {
    u32 result = reset_cur_navi_stats_byte19();
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── pet_initRoundControlAndClearByte19_813CD22 ── */
void init_navi_stats_for_round(void);
NaviStatsSlot clear_cur_navi_stats_byte19(u32 value);

/* Value handed to clear_cur_navi_stats_byte19; callers still see it afterwards. */
#define NAVI_STATS_BYTE19_CLEAR_ARG_sub_813CD22 3

/* Per-round reset of the current navi's stats: set up round control, then
 * clear stats byte 0x19. Returns the current navi's stats slot and, through
 * clear_arg, the value that was handed to the clearing call. */
NaviStatsSlot reset_cur_navi_round_stats(u32 *clear_arg) {
    init_navi_stats_for_round();
    *clear_arg = NAVI_STATS_BYTE19_CLEAR_ARG_sub_813CD22;
    return clear_cur_navi_stats_byte19(*clear_arg);
}

Next pet_initRoundControlAndClearByte19_813CD22(void) {
    u32 clear_arg;
    NaviStatsSlot slot = reset_cur_navi_round_stats(&clear_arg);
    R2 = clear_arg;
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviRoundAndBattleFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats_for_round(void);
/* generated wrapper: pet_initCurNaviStatsRoundControl calls its typed function init_navi_stats_for_round directly (C values, no guest registers) */
static inline void call_pet_initCurNaviStatsRoundControl(void) {
    init_navi_stats_for_round();
}

NaviStatsSlot clear_cur_navi_stats_byte19(u32 value);

/* Value passed to the byte-19 clear. The callee leaves it unchanged. */
enum { NAVI_STATS_BYTE19_CLEAR_ARG = 4 };

/* Reset the current navi's per-round control stats and its battle flags
 * (byte 0x13 of the navi stats) for a new round. Returns the address of the
 * navi's stats record, as found by the byte-19 clear. */
u8 *clear_cur_navi_round_and_battle_flags(void) {
    call_pet_initCurNaviStatsRoundControl();
    NaviStatsSlot slot = clear_cur_navi_stats_byte19(NAVI_STATS_BYTE19_CLEAR_ARG);
    return slot.entry;
}

Next pet_clearCurNaviRoundAndBattleFlags(void) {
    u8 *stats_entry = clear_cur_navi_round_and_battle_flags();
    R2 = NAVI_STATS_BYTE19_CLEAR_ARG;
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
    call_SetCurPETNaviStatsByte_pet_initCurNaviStatsRoundControl(0, NAVI_STATS_ROUND_CONTROL_OFFSET,
                                                                 ROUND_CONTROL_START_VALUE);
}

/* pet_initCurNaviStatsRoundControl() */
Next pet_initCurNaviStatsRoundControl(void) {
    init_navi_stats_for_round();
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviStatsByte19 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum { NAVI_STATS_UNK_13_OFFSET = 0x13 };

/* Set byte 0x13 of the current PET Navi's stats to the value the caller supplies
 * (its low byte), and return where that Navi's stats record is. */
NaviStatsSlot clear_cur_navi_stats_byte19(u32 value) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STATS_UNK_13_OFFSET, value);
}

Next pet_clearCurNaviStatsByte19(void) {
    NaviStatsSlot slot = clear_cur_navi_stats_byte19(R2);
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CD58 ── */
/*
 * pet_noOp_813CD58: Proposed name: pet_bugCategoryNoOpHandler_813CD58. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD58-0813CD5C THUMB, bn6f asm37_0.s:3306). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD58_typed) */
static Next L_pet_noOp_813CD58(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD58:;
    /* 0813CD58: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD5A: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CD58_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CD58);
    LR = return_address;
}

/*
 * pet_noOp_813CD58() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CD58(void) {
    sub_813CD58_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsByte63 ── */
/* Value written into byte 0x63 of the selected PET navi's NaviStats record. */
#define NAVI_STAT_BYTE63_VALUE 4

NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value);

/* Writes NAVI_STAT_BYTE63_VALUE into byte 0x63 of the selected PET navi's NaviStats record
 * (through pet_clearCurNaviStatsByte63) and returns the value written. */
u32 set_cur_navi_stats_byte63(void) {
    clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(NAVI_STAT_BYTE63_VALUE);
    return NAVI_STAT_BYTE63_VALUE;
}

/* pet_setCurNaviStatsByte63(void): leaves the written value as its result */
Next pet_setCurNaviStatsByte63(void) {
    R2 = set_cur_navi_stats_byte63();
    RETURN_TO_CALLER();
}

/* ── pet_callCurNaviStatByte63RoutineWith3_813CD66 ── */
NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value);

/* Level argument that pet_clearCurNaviStatsByte63 takes for this stat clear. */
enum { NAVI_STAT_BYTE63_CLEAR_LEVEL = 3 };

/* Clear byte 0x63 of the current navi's stats at the clear level; returns where that navi's stats record is. */
NaviStatsSlot clear_cur_navi_stats_byte63(void) {
    return clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(NAVI_STAT_BYTE63_CLEAR_LEVEL);
}

/* pet_clearNaviStatByte63AtLevel3: the level and the stats record address are left for the caller */
Next pet_callCurNaviStatByte63RoutineWith3_813CD66(void) {
    NaviStatsSlot slot = clear_cur_navi_stats_byte63();
    R2 = NAVI_STAT_BYTE63_CLEAR_LEVEL;
    RETURN_TO_CALLER();
}

/* ── pet_callCurNaviStatByte63RoutineWith2_813CD70 ── */
NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value);

/* Argument this caller hands to the byte 0x63 clearing routine. */
enum { CLEAR_BYTE63_CALLER_ARG = 2 };

/* Clear byte 0x63 of the current PET navi's stats record. */
u32 clear_cur_navi_stats_byte63_sub_813CD70(void) {
    clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(CLEAR_BYTE63_CALLER_ARG);
    return CLEAR_BYTE63_CALLER_ARG;
}

Next pet_callCurNaviStatByte63RoutineWith2_813CD70(void) {
    u32 result = clear_cur_navi_stats_byte63_sub_813CD70();
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviStatsByte63 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Byte offset of the written field inside a NaviStats record. */
enum { NAVI_STATS_BYTE63_FIELD = 0x63 };

/* Store the given value in byte NAVI_STATS_BYTE63_FIELD of the NaviStats record
 * of the navi currently selected in the PET. Returns where that record is. */
NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STATS_BYTE63_FIELD, value);
}

/* pet_clearCurNaviStatsByte63: passes the value through and leaves the record's address for the caller. */
Next pet_clearCurNaviStatsByte63(void) {
    NaviStatsSlot slot = clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(R2);
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CD88 ── */
/*
 * pet_noOp_813CD88: Proposed name: pet_bugCategoryNoOpHandler_813CD88. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD88-0813CD8C THUMB, bn6f asm37_0.s:3358). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD88_typed) */
static Next L_pet_noOp_813CD88(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD88:;
    /* 0813CD88: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD8A: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CD88_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CD88);
    LR = return_address;
}

/*
 * pet_noOp_813CD88() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CD88(void) {
    sub_813CD88_typed();
    return DONE;
}

/* ── clearSelectedPETNaviStats ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    /* Byte offset within a NaviStats record of the flag that is set when the stats are cleared. */
    NAVI_STATS_CLEARED_OFFSET = 0x28
};

/* Set the cleared flag of the currently selected PET Navi's stats to 1.
 * Returns the flag value that was written. */
u8 clear_selected_pet_navi_stats(void) {
    u8 cleared = 1;

    store_cur_pet_navi_stats_byte(0, NAVI_STATS_CLEARED_OFFSET, cleared);
    return cleared;
}

/* clearSelectedPETNaviStats() -> r2 (the value written to the stats record) */
Next clearSelectedPETNaviStats(void) {
    R2 = clear_selected_pet_navi_stats();
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CD9C ── */
/*
 * pet_noOp_813CD9C: Proposed name: pet_bugCategoryNoOpHandler_813CD9C. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD9C-0813CDA0 THUMB, bn6f asm37_0.s:3380). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD9C_typed) */
static Next L_pet_noOp_813CD9C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD9C:;
    /* 0813CD9C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD9E: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CD9C_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CD9C);
    LR = return_address;
}

/*
 * pet_noOp_813CD9C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CD9C(void) {
    sub_813CD9C_typed();
    return DONE;
}

/* ── pet_setCurNaviStatFlagOn_813CDA0 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STATS_INDEX_sub_813CDA0 = 0, /* navi argument passed to the stats store */
    NAVI_STATS_FLAG_OFFSET = 0x26,    /* offset of the stats byte being turned on */
    NAVI_STATS_FLAG_ON = 1
};

/* Turn on a flag byte in the stats record of the navi selected in the PET.
 * Returns where that record is. */
NaviStatsSlot set_cur_navi_stat_flag_on(void) {
    return store_cur_pet_navi_stats_byte(NAVI_STATS_INDEX_sub_813CDA0, NAVI_STATS_FLAG_OFFSET, NAVI_STATS_FLAG_ON);
}

Next pet_setCurNaviStatFlagOn_813CDA0(void) {
    NaviStatsSlot slot = set_cur_navi_stat_flag_on();
    R2 = NAVI_STATS_FLAG_ON;
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CDB0 ── */
/*
 * pet_noOp_813CDB0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CDB0-0813CDB4 THUMB, bn6f asm37_0.s:3401). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CDB0_typed) */
static Next L_pet_noOp_813CDB0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CDB0:;
    /* 0813CDB0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CDB2: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CDB0_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CDB0);
    LR = return_address;
}

/*
 * pet_noOp_813CDB0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CDB0(void) {
    sub_813CDB0_typed();
    return DONE;
}

/* ── pet_writeNaviStatPair6And1_813CDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline NaviStatsSlot call_pet_writeNaviStatPair_813CDD8(u32 stat_a, u32 stat_b) {
    return set_pet_navi_stat_pair(stat_a, stat_b);
}

enum { PET_BUG_STAT_SLOT = 6 };

/* Select the bug stat slot in mode 1 for the current PET Navi. */
NaviStatsSlot pet_select_bug_stat_slot_mode1(void) {
    return call_pet_writeNaviStatPair_813CDD8(PET_BUG_STAT_SLOT, 1);
}

Next pet_writeNaviStatPair6And1_813CDB4(void) {
    NaviStatsSlot slot = pet_select_bug_stat_slot_mode1();
    R2 = 1; /* the mode it stores */
    RETURN_TO_CALLER();
}

/* ── pet_writeNaviStatPair10And2_813CDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline u32 call_sub_813CDD8(u32 stat_a, u32 stat_b) {
    set_pet_navi_stat_pair(stat_a, stat_b);
    return stat_b;
}

/* Fixed stat values this front end writes into the currently selected PET navi. */
enum {
    FIXED_NAVI_STAT_A = 10,
    FIXED_NAVI_STAT_B = 2,
};

/* pet_writeNaviStatPair10And2_813CDC0: fixed-argument front end for pet_writeNaviStatPair_813CDD8.
 * It calls pet_writeNaviStatPair_813CDD8 with the fixed stat values, passes its result
 * through, and preserves the caller's two saved values: the original pushes them around
 * the call and pops them afterwards, so the caller's values survive the callee. */

/* Run the stat writer with its fixed arguments and report what the caller
 * sees afterwards: the callee's result plus the saved values it popped back. */
Sub813CDC0Result sub_813CDC0_body(u32 caller_a, u32 caller_b) {
    u32 res = call_sub_813CDD8(FIXED_NAVI_STAT_A, FIXED_NAVI_STAT_B);

    Sub813CDC0Result out;
    out.stat_value = res;
    out.caller_a = caller_a;
    out.caller_b = caller_b;
    return out;
}

/* pet_writeNaviStatPair10And2_813CDC0(inputs: lr; outputs: result and the saved values; preserved: the saved values) */
Next pet_writeNaviStatPair10And2_813CDC0(void) {
    Sub813CDC0Result out = sub_813CDC0_body(R4, R6);
    R2 = out.stat_value;
    R4 = out.caller_a;
    R6 = out.caller_b;
    RETURN_TO_CALLER();
}

/* ── pet_writeNaviStatPair13And3_813CDCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline NaviStatsSlot call_sub_813CDD8_sub_813CDCC(u32 stat_a, u32 stat_b) {
    return set_pet_navi_stat_pair(stat_a, stat_b);
}

enum {
    SUB_813CDD8_ARG_R4 = 0xD,
    SUB_813CDD8_ARG_R6 = 3,
};

/* Run pet_writeNaviStatPair_813CDD8 with its fixed parameters (0xD, 3). */
NaviStatsSlot run_sub_813CDD8_with_defaults(void) {
    return call_sub_813CDD8_sub_813CDCC(SUB_813CDD8_ARG_R4, SUB_813CDD8_ARG_R6);
}

Next pet_writeNaviStatPair13And3_813CDCC(void) {
    NaviStatsSlot slot = run_sub_813CDD8_with_defaults();
    R2 = SUB_813CDD8_ARG_R6;
    RETURN_TO_CALLER();
}

/* ── pet_writeNaviStatPair_813CDD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_sub_813CDD8(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Sets two stat bytes of the current PET navi: slot 0x14 from stat_a and slot 0x15 from stat_b. */
#define PET_NAVI_STAT_SLOT_A 0x14
#define PET_NAVI_STAT_SLOT_B 0x15

NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b) {
    call_SetCurPETNaviStatsByte_sub_813CDD8(0, PET_NAVI_STAT_SLOT_A, stat_a);
    NaviStatsSlot result = call_SetCurPETNaviStatsByte_sub_813CDD8(0, PET_NAVI_STAT_SLOT_B, stat_b);
    return result;
}

Next pet_writeNaviStatPair_813CDD8(void) {
    NaviStatsSlot result = set_pet_navi_stat_pair(R4, R6);
    R2 = R6;
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CDF0 ── */
/*
 * pet_emptyStub_813CDF0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CDF0-0813CDF4 THUMB, bn6f asm37_0.s:3460). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CDF0_typed) */
static Next L_pet_emptyStub_813CDF0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CDF0:;
    /* 0813CDF0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CDF2: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CDF0_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CDF0);
    LR = return_address;
}

/*
 * pet_emptyStub_813CDF0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CDF0(void) {
    sub_813CDF0_typed();
    return DONE;
}

/* ── pet_setCurNaviStatByte0DToFF_813CDF4 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    STATS_NAVI_INDEX = 0,     /* navi argument of the stats byte store */
    STATS_BYTE_OFFSET = 0x0D, /* which navi stats byte is written */
    STATS_BYTE_VALUE = 0xFF
};

/* Set navi stats byte 0x0D of the navi selected in the PET to 0xFF.
 * Returns the location of that navi's stats record. */
NaviStatsSlot set_navi_stats_byte_0d_to_ff(void) {
    return store_cur_pet_navi_stats_byte(STATS_NAVI_INDEX, STATS_BYTE_OFFSET, STATS_BYTE_VALUE);
}

Next pet_setCurNaviStatByte0DToFF_813CDF4(void) {
    NaviStatsSlot slot = set_navi_stats_byte_0d_to_ff();
    R2 = STATS_BYTE_VALUE;
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CE04 ── */
/*
 * pet_emptyStub_813CE04: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE04-0813CE08 THUMB, bn6f asm37_0.s:3481). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE04_typed) */
static Next L_pet_emptyStub_813CE04(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE04:;
    /* 0813CE04: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE06: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CE04_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CE04);
    LR = return_address;
}

/*
 * pet_emptyStub_813CE04() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CE04(void) {
    sub_813CE04_typed();
    return DONE;
}

/* ── pet_incrementNaviStatsByte18By1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
enum { NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By1 = 3 };

/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

/* Add 1 to byte 0x18 of the navi stats (the callee also marks field 0x16). */
void increment_navi_stats_byte18(void) {
    call_pet_addNaviStatsByte18AndMarkField16(1);
}

/* pet_incrementNaviStatsByte18By1() -> r2 */
Next pet_incrementNaviStatsByte18By1(void) {
    /* r4 carries the amount to the callee, so the caller's r4-r7 are restored afterwards */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    increment_navi_stats_byte18();
    R2 = NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By1; /* what the call leaves there */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── pet_incrementNaviStatsByte18By2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
enum { NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By2 = 3 };

/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16_pet_incrementNaviStatsByte18By2(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

enum { NAVI_STATS_BYTE18_INCREMENT = 2 };

/* Raise byte 0x18 of the Navi stats by 2 (the callee also marks field 0x16).
 * r0-r3 and the flags are left as the callee sets them. */
void increment_navi_stats_byte18_by_2(void) {
    call_pet_addNaviStatsByte18AndMarkField16_pet_incrementNaviStatsByte18By2(NAVI_STATS_BYTE18_INCREMENT);
}

/* pet_incrementNaviStatsByte18By2() -> r2; r4 preserved */
Next pet_incrementNaviStatsByte18By2(void) {
    u32 saved_r4 = R4; /* the callee takes its amount in r4, which our caller keeps */
    increment_navi_stats_byte18_by_2();
    R2 = NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By2; /* what the call leaves there */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── pet_addThreeToNaviStatByte18_813CE1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
enum { NAVI_STATS_BYTE_MARK_pet_addThreeToNaviStatByte18_813CE1C = 3 };

/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16_sub_813CE1C(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

/* Value handed to pet_addNaviStatsByte18AndMarkField16 (in r4). */
#define NAVI_STATS_BYTE18_ARG 3

/* Apply a fixed 3 to byte 0x18 of the Navi stats and mark the related field.
 * r0-r3 and the flags are left as the callee sets them. */
void add_three_to_navi_stats_byte18(void) {
    call_pet_addNaviStatsByte18AndMarkField16_sub_813CE1C(NAVI_STATS_BYTE18_ARG);
}

/* pet_addThreeToNaviStatByte18_813CE1C() -> r2; r4 is preserved */
Next pet_addThreeToNaviStatByte18_813CE1C(void) {
    u32 saved_r4 = R4; /* the call below uses r4 for its argument */
    add_three_to_navi_stats_byte18();
    R2 = NAVI_STATS_BYTE_MARK_pet_addThreeToNaviStatByte18_813CE1C; /* what the call leaves there */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── pet_addNaviStatsByte18AndMarkField16 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

enum {
    CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16 = 0, /* navi argument of the PET navi stats accessors */
    NAVI_STATS_MARKED_BYTE_OFFSET = 0x16,                      /* stats byte that gets marked after the addition */
    NAVI_STATS_ADDED_BYTE_OFFSET = 0x18,                       /* stats byte the amount is added to */
    NAVI_STATS_BYTE_MARK = 3
};

/* Add `amount` to stats byte 0x18 of the current PET navi, then mark stats byte 0x16 with 3. */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount) {
    u32 value = call_GetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(
        CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16, NAVI_STATS_ADDED_BYTE_OFFSET);

    store_cur_pet_navi_stats_byte(CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16, NAVI_STATS_ADDED_BYTE_OFFSET,
                                  value + amount);
    store_cur_pet_navi_stats_byte(CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16, NAVI_STATS_MARKED_BYTE_OFFSET,
                                  NAVI_STATS_BYTE_MARK);
}

/* pet_addNaviStatsByte18AndMarkField16(r4 = amount) -> r2 = the mark written by the last store */
Next pet_addNaviStatsByte18AndMarkField16(void) {
    add_to_navi_stats_byte18_and_mark_field16(R4);
    R2 = NAVI_STATS_BYTE_MARK;
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CE48 ── */
/*
 * pet_noOp_813CE48: Proposed name: pet_bugCategoryNoOpHandler_813CE48. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE48-0813CE4C THUMB, bn6f asm37_0.s:3543). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE48_typed) */
static Next L_pet_noOp_813CE48(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE48:;
    /* 0813CE48: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE4A: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CE48_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CE48);
    LR = return_address;
}

/*
 * pet_noOp_813CE48() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CE48(void) {
    sub_813CE48_typed();
    return DONE;
}

/* ── pet_call813CE6AWithR2Is3_813CE4C ── */
/*
 * pet_call813CE6AWithR2Is3_813CE4C: Proposed name: pet_applyBugCountTier3_813CE4C. Applies the third-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 3
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE4C-0813CE56 THUMB, bn6f asm37_0.s:3551). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE4C_typed) */
static Next L_pet_call813CE6AWithR2Is3_813CE4C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE4C:;
    /* 0813CE4C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE4E: mov r2, #3 */
    r2 = 3;
    /* 0813CE50: bl pet_setCurNaviStatByte62_813CE6A */
    {
        R2 = r2;
        LR = (u32)0x813CE54 | 1u;
        CALL_LEAF(pet_setCurNaviStatByte62_813CE6A, 0x813CE54);
        lr = LR;
        RET_ASSERT(0x813CE54);
    }
    /* 0813CE54: pop {pc} */
    {
        u32 a = SP;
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
u32 sub_813CE4C_typed(void) {
    u32 return_address = LR;
    run(L_pet_call813CE6AWithR2Is3_813CE4C);
    LR = return_address;
    return R0;
}

/*
 * pet_call813CE6AWithR2Is3_813CE4C() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_call813CE6AWithR2Is3_813CE4C(void) {
    R0 = sub_813CE4C_typed();
    return DONE;
}

/* ── pet_call813CE6AWithR2Is2_813CE56 ── */
/*
 * pet_call813CE6AWithR2Is2_813CE56: Proposed name: pet_applyBugCountTier2_813CE56. Applies the second-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 2
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE56-0813CE60 THUMB, bn6f asm37_0.s:3561). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE56_typed) */
static Next L_pet_call813CE6AWithR2Is2_813CE56(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE56:;
    /* 0813CE56: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE58: mov r2, #2 */
    r2 = 2;
    /* 0813CE5A: bl pet_setCurNaviStatByte62_813CE6A */
    {
        R2 = r2;
        LR = (u32)0x813CE5E | 1u;
        CALL_LEAF(pet_setCurNaviStatByte62_813CE6A, 0x813CE5E);
        lr = LR;
        RET_ASSERT(0x813CE5E);
    }
    /* 0813CE5E: pop {pc} */
    {
        u32 a = SP;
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
u32 sub_813CE56_typed(void) {
    u32 return_address = LR;
    run(L_pet_call813CE6AWithR2Is2_813CE56);
    LR = return_address;
    return R0;
}

/*
 * pet_call813CE6AWithR2Is2_813CE56() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_call813CE6AWithR2Is2_813CE56(void) {
    R0 = sub_813CE56_typed();
    return DONE;
}

/* ── pet_setCurNaviStatByte62To1_813CE60 ── */
/*
 * pet_setCurNaviStatByte62To1_813CE60: Proposed name: pet_applyBugCountTier1_813CE60. Applies the first-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 1
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE60-0813CE6A THUMB, bn6f asm37_0.s:3571). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE60_typed) */
static Next L_pet_setCurNaviStatByte62To1_813CE60(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE60:;
    /* 0813CE60: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE62: mov r2, #1 */
    r2 = 1;
    /* 0813CE64: bl pet_setCurNaviStatByte62_813CE6A */
    {
        R2 = r2;
        LR = (u32)0x813CE68 | 1u;
        CALL_LEAF(pet_setCurNaviStatByte62_813CE6A, 0x813CE68);
        lr = LR;
        RET_ASSERT(0x813CE68);
    }
    /* 0813CE68: pop {pc} */
    {
        u32 a = SP;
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
u32 sub_813CE60_typed(void) {
    u32 return_address = LR;
    run(L_pet_setCurNaviStatByte62To1_813CE60);
    LR = return_address;
    return R0;
}

/*
 * pet_setCurNaviStatByte62To1_813CE60() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatByte62To1_813CE60(void) {
    R0 = sub_813CE60_typed();
    return DONE;
}

/* ── pet_setCurNaviStatByte62_813CE6A ── */
/*
 * pet_setCurNaviStatByte62_813CE6A: Proposed name: pet_setNaviStatByteTo0x62_813CE6A. Writes the fixed value 0x62 into one NaviStats
 * byte of the navi selected in the PET.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE6A-0813CE78 THUMB, bn6f asm37_0.s:3581). Contract: inputs r2 r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE6A_typed) */
static Next L_pet_setCurNaviStatByte62_813CE6A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0813CE6A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE6C: mov r0, #0 */
    r0 = 0;
    /* 0813CE6E: mov r1, #0x62 */
    r1 = 0x62;
    /* 0813CE70: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x813CE74 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CE74);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813CE74);
    }
    /* 0813CE74: pop {pc} */
    {
        u32 a = SP;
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
    run(L_pet_setCurNaviStatByte62_813CE6A);
    LR = return_address;
    return R0;
}

/*
 * pet_setCurNaviStatByte62_813CE6A(r2 = a2) -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatByte62_813CE6A(void) {
    R0 = sub_813CE6A_typed(R2);
    return DONE;
}

/* ── pet_bugHandlerNoOp_813CE78 ── */
/*
 * pet_bugHandlerNoOp_813CE78: Proposed name: pet_bugCategoryNoOpHandler_813CE78. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE78-0813CE7C THUMB, bn6f asm37_0.s:3593). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE78_typed) */
static Next L_pet_bugHandlerNoOp_813CE78(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE78:;
    /* 0813CE78: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE7A: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CE78_typed(void) {
    u32 return_address = LR;
    run(L_pet_bugHandlerNoOp_813CE78);
    LR = return_address;
}

/*
 * pet_bugHandlerNoOp_813CE78() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_bugHandlerNoOp_813CE78(void) {
    sub_813CE78_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsByte1aTo9_813CE7C ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* The byte of the current navi's NaviStats record that this function sets,
 * and the value it writes there. */
enum {
    PATCHED_NAVI_STAT_OFFSET = 0x1A,
    PATCHED_NAVI_STAT_VALUE = 9,
};

/* Set one byte in the current PET navi's stats and return the value written. */
u32 set_cur_navi_stat_1a(void) {
    store_cur_pet_navi_stats_byte(0, PATCHED_NAVI_STAT_OFFSET, PATCHED_NAVI_STAT_VALUE);
    return PATCHED_NAVI_STAT_VALUE;
}

/* pet_setCurNaviStatsByte1aTo9_813CE7C() -> r2 (the value written to the stats byte) */
Next pet_setCurNaviStatsByte1aTo9_813CE7C(void) {
    R2 = set_cur_navi_stat_1a();
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CE8C ── */
/*
 * pet_noOp_813CE8C: Proposed name: pet_bugCategoryNoOpHandler_813CE8C. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE8C-0813CE90 THUMB, bn6f asm37_0.s:3614). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE8C_typed) */
static Next L_pet_noOp_813CE8C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE8C:;
    /* 0813CE8C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE8E: pop {pc} */
    {
        u32 a = SP;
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
void sub_813CE8C_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CE8C);
    LR = return_address;
}

/*
 * pet_noOp_813CE8C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CE8C(void) {
    sub_813CE8C_typed();
    return DONE;
}

/* ── clearSelectedPETNaviStat ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Arguments of the stat reset. The meanings are inferred from how the byte store uses them. */
enum { PET_NAVI_STAT_SELECTOR = 0, PET_NAVI_STAT_OFFSET = 0x1A, PET_NAVI_STAT_RESET_VALUE = 0xA };

/* Reset byte 0x1A of the current PET navi's stats to its cleared value (10, not zero).
 * Returns the address of the navi's stats record. */
u8 *reset_selected_pet_navi_stat(void) {
    NaviStatsSlot slot =
        store_cur_pet_navi_stats_byte(PET_NAVI_STAT_SELECTOR, PET_NAVI_STAT_OFFSET, PET_NAVI_STAT_RESET_VALUE);
    return slot.entry;
}

/* clearSelectedPETNaviStat() -> r2 = value stored, r3 = the navi's stats record */
Next clearSelectedPETNaviStat(void) {
    R3 = (u32)(uintptr_t)reset_selected_pet_navi_stat();
    R2 = PET_NAVI_STAT_RESET_VALUE;
    RETURN_TO_CALLER();
}

/* ── battle_clearIncompatibleChipSlot_813CEA0 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum {
    CURRENT_PET_NAVI = 0,
    STAT_REG_MEMORY = 9, /* largest chip size allowed as Regular chip */
    STAT_EQUIPPED_FOLDER = 0x2D,
    STAT_FOLDER_REG_CHIP = 0x2E, /* one byte per folder: position of its Regular chip */
    NO_REG_CHIP = 0xFF,
    FOLDER_CHIP_COUNT = 30
};

/* layout as this function uses it: one folder of the chip folder table */
typedef struct {
    u16 chips[FOLDER_CHIP_COUNT];
} RegChipFolder;

/* layout as this function uses it: the memory size in a chip data record */
typedef struct {
    u8 pad_00[8];
    u8 memory_size;
} RegChipData;

/*
 * Unset the equipped folder's Regular chip if it is too big for the current
 * PET Navi's Regular Memory.
 * The result is the value the original leaves behind: `untouched` when there is
 * no Regular chip, the chip record size when the chip fits, and the "no chip"
 * marker when it was unset.
 */
u32 clear_oversized_reg_chip(u32 untouched) {
    u32 reg_memory = find_curpet_navi_stats_byte(CURRENT_PET_NAVI, STAT_REG_MEMORY).value;
    u32 folder = find_curpet_navi_stats_byte(CURRENT_PET_NAVI, STAT_EQUIPPED_FOLDER).value;
    u32 reg_chip_stat = folder + STAT_FOLDER_REG_CHIP;
    u32 reg_chip = find_curpet_navi_stats_byte(CURRENT_PET_NAVI, reg_chip_stat).value;

    if (reg_chip == NO_REG_CHIP) {
        return untouched;
    }

    const RegChipFolder *folders = (const RegChipFolder *)eToolkit.S_Chip_2002178_Ptr;

    /* the folder entry packs the chip ID in its low 9 bits */
    Bitfield9Split entry = split9BitsFromBitfield(folders[folder].chips[reg_chip]);
    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(entry.low);
    const RegChipData *chip_data = (const RegChipData *)chip.addr;

    if (chip_data->memory_size <= reg_memory) {
        return chip.stride;
    }

    store_cur_pet_navi_stats_byte(CURRENT_PET_NAVI, reg_chip_stat, NO_REG_CHIP);
    return NO_REG_CHIP;
}

/* Entry for callers that only need the Regular chip check done. */
void check_chip_vs_navi_stat(void) {
    clear_oversized_reg_chip(0);
}

/* battle_clearIncompatibleChipSlot_813CEA0(r4, r5, r6, r7, r10, lr) -> r2 */
Next battle_clearIncompatibleChipSlot_813CEA0(void) {
    R2 = clear_oversized_reg_chip(R2);
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviStatsByte12To3ClearByte13_813CEF8 ── */
/*
 * pet_setCurNaviStatsByte12To3ClearByte13_813CEF8: Proposed name: pet_resetCurNaviStatsBytes_813CEF8. Resets two status bytes of the navi currently
 * selected in the PET, setting byte 0x12 and clearing byte 0x13.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CEF8-0813CF10
 * THUMB, bn6f asm37_0.s:3684). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CEF8_typed) */
static Next L_pet_setCurNaviStatsByte12To3ClearByte13_813CEF8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR;
    /* 0813CEF8: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF08 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF08);
        SYNC_CHECK(0x813CF08, R4);
        lr = LR;
        RET_ASSERT(0x813CF08);
    }
    /* 0813CF08: mov r2, r4 */
    r2 = r4;
    /* 0813CF0A: bl pet_clearCurNaviStatsByte19 */
    {
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF0E | 1u;
        CALL_LEAF(pet_clearCurNaviStatsByte19, 0x813CF0E);
        SYNC_CHECK(0x813CF0E, R4);
        lr = LR;
        RET_ASSERT(0x813CF0E);
    }
    /* 0813CF0E: pop {r4,pc} */
    {
        u32 a = SP;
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
    run(L_pet_setCurNaviStatsByte12To3ClearByte13_813CEF8);
    LR = return_address;
}

/*
 * pet_setCurNaviStatsByte12To3ClearByte13_813CEF8(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatsByte12To3ClearByte13_813CEF8(void) {
    sub_813CEF8_typed(R0, R1);
    return DONE;
}

/* ── pet_writeNaviStatPairFromArgs_813CF10 ── */
/*
 * pet_writeNaviStatPairFromArgs_813CF10: Proposed name: pet_forwardNaviStatPairWrite_813CF10. Forwards two stat bytes unchanged to the
 * PET navi stat writer, so it acts as a thin wrapper around pet_writeNaviStatPair.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF10-0813CF1C
 * THUMB, bn6f asm37_0.s:3700). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF10_typed) */
static Next L_pet_writeNaviStatPairFromArgs_813CF10(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, lr = LR;
    /* 0813CF10: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 0813CF12: mov r4, r0 */
    r4 = r0;
    /* 0813CF14: mov r6, r1 */
    r6 = r1;
    /* 0813CF16: bl pet_writeNaviStatPair_813CDD8 */
    {
        R4 = r4;
        R6 = r6;
        LR = (u32)0x813CF1A | 1u;
        CALL_LEAF(pet_writeNaviStatPair_813CDD8, 0x813CF1A);
        lr = LR;
        RET_ASSERT(0x813CF1A);
    }
    /* 0813CF1A: pop {r4,r6,pc} */
    {
        u32 a = SP;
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
    run(L_pet_writeNaviStatPairFromArgs_813CF10);
    LR = return_address;
}

/*
 * pet_writeNaviStatPairFromArgs_813CF10(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_writeNaviStatPairFromArgs_813CF10(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF1C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF1E: mov r2, r0 */
    r2 = r0;
    /* 0813CF20: mov r0, #0 */
    r0 = 0;
    /* 0813CF22: mov r1, #0x16 */
    r1 = 0x16;
    /* 0813CF24: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF28 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF28);
        lr = LR;
        RET_ASSERT(0x813CF28);
    }
    /* 0813CF28: pop {pc} */
    {
        u32 a = SP;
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

/* ── pet_setCurNaviStatHword54_813CF2C ── */
/*
 * pet_setCurNaviStatHword54_813CF2C: Proposed name: pet_setCurNaviStatHword_813CF2C. Stores a 16-bit value into a fixed stat field of
 * the navi currently selected on the PET.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF2C-0813CF3C
 * THUMB, bn6f asm37_0.s:3725). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF2C_typed) */
static Next L_pet_setCurNaviStatHword54_813CF2C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF2C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF2E: mov r2, r0 */
    r2 = r0;
    /* 0813CF30: mov r0, #0 */
    r0 = 0;
    /* 0813CF32: mov r1, #0x54 */
    r1 = 0x54;
    /* 0813CF34: bl SetCurPETNaviStatsHword */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF38 | 1u;
        CALL_LEAF(SetCurPETNaviStatsHword, 0x813CF38);
        lr = LR;
        RET_ASSERT(0x813CF38);
    }
    /* 0813CF38: pop {pc} */
    {
        u32 a = SP;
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
    run(L_pet_setCurNaviStatHword54_813CF2C);
    LR = return_address;
}

/*
 * pet_setCurNaviStatHword54_813CF2C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatHword54_813CF2C(void) {
    sub_813CF2C_typed(R0);
    return DONE;
}

/* ── pet_setCurNaviStatByte24To1_813CF3C ── */
/*
 * pet_setCurNaviStatByte24To1_813CF3C: Proposed name: pet_setCurNaviStatByte24On_813CF3C. Sets one fixed flag byte in the selected PET
 * navi's stats record to 1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF3C-0813CF4C
 * THUMB, bn6f asm37_0.s:3738). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF3C_typed) */
static Next L_pet_setCurNaviStatByte24To1_813CF3C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF3C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF3E: mov r0, #0 */
    r0 = 0;
    /* 0813CF40: mov r1, #0x24 */
    r1 = 0x24;
    /* 0813CF42: mov r2, #1 */
    r2 = 1;
    /* 0813CF44: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF48 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF48);
        lr = LR;
        RET_ASSERT(0x813CF48);
    }
    /* 0813CF48: pop {pc} */
    {
        u32 a = SP;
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
    run(L_pet_setCurNaviStatByte24To1_813CF3C);
    LR = return_address;
}

/*
 * pet_setCurNaviStatByte24To1_813CF3C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatByte24To1_813CF3C(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 0813CF4C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4) LR = (u32)0x813CF58 | 1u;
        CALL_LEAF(GetCurPETNaviStatsByte, 0x813CF58);
        SYNC_CHECK(0x813CF58, R2, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813CF58);
    }
    /* 0813CF58: mov r3, r0 */
    r3 = r0;
    /* 0813CF5A: mov r0, #0 */
    r0 = 0;
    /* 0813CF5C: mov r1, #0x18 */
    r1 = 0x18;
    /* 0813CF5E: add r2, r3, r4 */
    r2 = r3 + r4;
    /* 0813CF60: cmp r2, #7 */
    if ((s32)r2 <= (s32)7) {
        goto L_0813CF66;
    }
    /* 0813CF62: ble loc_813CF66 */
    /* 0813CF64: mov r2, #7 */
    r2 = 7;
L_0813CF66:;
    /* 0813CF66: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF6A | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF6A);
        SYNC_CHECK(0x813CF6A, R4);
        lr = LR;
        RET_ASSERT(0x813CF6A);
    }
    /* 0813CF6A: pop {r4,pc} */
    {
        u32 a = SP;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 0813CF6C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4) LR = (u32)0x813CF78 | 1u;
        CALL_LEAF(GetCurPETNaviStatsByte, 0x813CF78);
        SYNC_CHECK(0x813CF78, R2, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813CF78);
    }
    /* 0813CF78: mov r3, r0 */
    r3 = r0;
    /* 0813CF7A: mov r0, #0 */
    r0 = 0;
    /* 0813CF7C: mov r1, #0x19 */
    r1 = 0x19;
    /* 0813CF7E: add r2, r3, r4 */
    r2 = r3 + r4;
    /* 0813CF80: cmp r2, #7 */
    if ((s32)r2 <= (s32)7) {
        goto L_0813CF86;
    }
    /* 0813CF82: ble loc_813CF86 */
    /* 0813CF84: mov r2, #7 */
    r2 = 7;
L_0813CF86:;
    /* 0813CF86: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF8A | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF8A);
        SYNC_CHECK(0x813CF8A, R4);
        lr = LR;
        RET_ASSERT(0x813CF8A);
    }
    /* 0813CF8A: pop {r4,pc} */
    {
        u32 a = SP;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF8C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF8E: mov r2, r0 */
    r2 = r0;
    /* 0813CF90: mov r0, #0 */
    r0 = 0;
    /* 0813CF92: mov r1, #0x1a */
    r1 = 0x1A;
    /* 0813CF94: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF98 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF98);
        lr = LR;
        RET_ASSERT(0x813CF98);
    }
    /* 0813CF98: pop {pc} */
    {
        u32 a = SP;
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

enum {
    SECRET_FLAG_BASE = 0x2620,  /* event flags for secret codes start here */
    SECRET_CODE_START_BYTE = 4, /* the code bytes start 4 bytes into an entry */
    SECRET_CODE_LEN = 8,        /* bytes compared per entry */
    SECRET_TABLE_END = 0xFF,    /* first byte of the terminating entry */
    SECRET_NO_VALUE = 0xFF,     /* filler for unused results */
};

/* True if the 8 input bytes, mapped through the translation table, equal the entry's code. */
static bool secret_code_matches(u8 *entry, u8 *input) {
    for (u32 i = 0; i < SECRET_CODE_LEN; i++) {
        u8 expected = entry[SECRET_CODE_START_BYTE + i];
        u8 translated = byte_813D410[input[i]];
        if (expected != translated) {
            return false;
        }
    }
    return true;
}

/* Walks the secret-code table for the input. The first matching entry that has not
 * been entered yet sets its event flag and returns its data. An entry that was already
 * entered returns SECRET_STATUS_ALREADY_ENTERED. No match returns SECRET_STATUS_NOT_FOUND. */
SecretCodeResult check_secret_code_ow_checkSecretCode(u8 *input) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
    /* 0813D48C: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0813D48E: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0813D490: bl bugFrag_getStoredValue_802D15E */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x813D494 | 1u;
        CALL_LEAF(bugFrag_getStoredValue_802D15E, 0x813D494);
        SYNC_CHECK(0x813D494, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x813D494);
    }
    /* 0813D494: mov r2, r0 */
    r2 = r0;
    /* 0813D496: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0813D498: ldr r3, off_813D4F4 // =dword_813D4FC */
    r3 = A_dword_813D4FC;
    /* 0813D49A: ldrb r3, [r3,r0] */
    r3 = LD8(r3 + r0);
    /* 0813D49C: sub r2, r2, r3 */
    {
        u32 a = r2, b = r3;
        r2 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_0813D4A4;
        }
    }
    /* 0813D49E: bge loc_813D4A4 */
    /* 0813D4A0: mov r7, #0 */
    r7 = 0;
    /* 0813D4A2: b loc_813D4CC */
    goto L_0813D4CC;
L_0813D4A4:;
    /* 0813D4A4: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0813D4A6: mov r0, r2 */
    r0 = ADDS(r2, 0);
    nz = r0;
    /* 0813D4A8: bl setWord2006740_802D158 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x813D4AC | 1u;
        CALL_LEAF(setWord2006740_802D158, 0x813D4AC);
        SYNC_CHECK(0x813D4AC, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x813D4AC);
    }
    /* 0813D4AC: pop {r0} */
    {
        u32 a = SP;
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
    {
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x813D4BA | 1u;
        CALL_LEAF(GetRNG, 0x813D4BA);
        SYNC_CHECK(0x813D4BA, R4, R5, R6);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x813D4BA);
    }
    /* 0813D4BA: mov r1, #0xf */
    r1 = 0xF;
    /* 0813D4BC: and r0, r1 */
    r0 = r0 & r1;
    /* 0813D4BE: ldr r1, off_813D4F8 // =byte_813D500 */
    r1 = A_byte_813D500;
    /* 0813D4C0: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0813D4C2: lsl r0, r0, #2 */
    {
        u32 t = (r0 << 2);
        c = ((r0 >> 30) & 1);
        r0 = t;
    }
    nz = r0;
    /* 0813D4C4: ldr r1, off_813D4D0 // =off_813D4D4 */
    r1 = A_off_813D4D4;
    /* 0813D4C6: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0813D4C8: mov lr, pc */
    lr = 0x813D4CC;
    /* 0813D4CA: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R4 = r4;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r4 = R4;
        r5 = R5;
        r6 = R6;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x813D4CC, 0)) {
            RET_MISMATCH(0x813D4CC);
        }
    }
L_0813D4CC:;
    /* 0813D4CC: mov r0, r7 */
    r0 = r7;
    /* 0813D4CE: pop {r4-r7,pc} */
    {
        u32 a = SP;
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
u32 sub_813D48C_typed(u32 a0, u32 a5, u32 a6, u32 a8, u32 a9, u32 a11, u32 a12) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_0813D510:;
    /* 0813D510: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0813D512: bl GetRNG // () -> u32? */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x813D516 | 1u;
        CALL_LEAF(GetRNG, 0x813D516);
        SYNC_CHECK(0x813D516, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D516);
    }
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
    if (r0 == 0xFF) {
        goto L_0813D538;
    }
    /* 0813D528: beq loc_813D538 */
    /* 0813D52A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0813D534;
    }
    /* 0813D52C: bne loc_813D534 */
    /* 0813D52E: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0813D530: cmp r0, r6 */
    if ((s32)r0 > (s32)r6) {
        goto L_0813D538;
    }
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
    {
        u32 a = SP - 16;
        SP = a;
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
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x813D548 | 1u;
        CALL_LEAF(getChip8021DA8, 0x813D548);
        SYNC_CHECK(0x813D548, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D548);
    }
    /* 0813D548: mov r7, r0 */
    r7 = r0;
    /* 0813D54A: bl GetRNG // () -> u32? */
    {
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x813D54E | 1u;
        CALL_LEAF(GetRNG, 0x813D54E);
        SYNC_CHECK(0x813D54E, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D54E);
    }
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
    if (COND_NE) {
        goto L_0813D564;
    }
    /* 0813D55A: add r6, #1 */
    r6 = r6 + 1;
    /* 0813D55C: cmp r6, #0 */
    if ((s32)r6 <= (s32)0) {
        goto L_0813D554;
    }
    /* 0813D55E: ble loc_813D554 */
    /* 0813D560: mov r6, #0 */
    r6 = 0;
    /* 0813D562: b loc_813D554 */
    goto L_0813D554;
L_0813D564:;
    /* 0813D564: pop {r0-r2,r4} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r4 = LD32(a + 12);
        SP = a + 16;
    }
    /* 0813D566: pop {r4-r7,pc} */
    {
        u32 a = SP;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_0813D568:;
    /* 0813D568: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0813D56A: bl GetRNG // () -> u32? */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x813D56E | 1u;
        CALL_LEAF(GetRNG, 0x813D56E);
        SYNC_CHECK(0x813D56E, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D56E);
    }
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
    if (COND_EQ) {
        goto L_0813D590;
    }
    /* 0813D582: cmp r0, #1 */
    if (r0 != 1) {
        goto L_0813D58C;
    }
    /* 0813D584: bne loc_813D58C */
    /* 0813D586: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0813D588: cmp r0, r6 */
    nz = SUBS(r0, r6);
    /* 0813D58A: bgt loc_813D590 */
    if (COND_GT) {
        goto L_0813D590;
    }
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
    {
        u32 a = SP;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_0813D598:;
    /* 0813D598: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0813D59A: bl GetRNG // () -> u32? */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x813D59E | 1u;
        CALL_LEAF(GetRNG, 0x813D59E);
        SYNC_CHECK(0x813D59E, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D59E);
    }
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
    if (COND_EQ) {
        goto L_0813D5C0;
    }
    /* 0813D5B2: cmp r0, #2 */
    if (r0 != 2) {
        goto L_0813D5BC;
    }
    /* 0813D5B4: bne loc_813D5BC */
    /* 0813D5B6: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0813D5B8: cmp r0, r6 */
    nz = SUBS(r0, r6);
    /* 0813D5BA: bgt loc_813D5C0 */
    if (COND_GT) {
        goto L_0813D5C0;
    }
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
    {
        u32 a = SP;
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
call_rfu_handleVBlank_81453D4_result run_rfu_vblank(u32 return_address);

enum {
    /* Thumb return address of the handler call inside rfu_callVBlankHandler_813D5DC */
    VBLANK_CALL_RETURN_ADDRESS = 0x0813D5E3
};

/* Run the RFU (wireless) VBlank handler and hand back the values it leaves for the caller. */
static call_rfu_handleVBlank_81453D4_result run_vblank_handler(void) {
    return run_rfu_vblank(VBLANK_CALL_RETURN_ADDRESS);
}

/* rfu_callVBlankHandler_813D5DC: no arguments. Runs the RFU VBlank handler and returns to the caller,
 * passing on what the handler left behind. */
Next rfu_callVBlankHandler_813D5DC(void) {
    u32 preserved = R4;
    call_rfu_handleVBlank_81453D4_result res = run_vblank_handler();
    R4 = preserved;
    R5 = res.r5, R6 = res.r6, R7 = res.r7;
    R8 = res.r8, R9 = res.r9, R11 = res.r11, R12 = res.r12;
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

/* test0x200bc50_0x5_813D60C (inputs: lr; N/Z set from the flag byte (TST, then Z). */
Next test0x200bc50_0x5_813D60C(void) {
    FlagByteRead read = read_eS200BC50_flag_byte();
    R0 = read.value;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkStatusByte_813D62C ── */
/* eS200BC50, layout as this function uses it: the link status byte sits after five bytes not touched here. */
typedef struct {
    u8 pad_00[5];
    u8 LinkStatus;
} LinkStatusRecord;

/* Record the link status byte in the eS200BC50 block.
 * It is a single byte store; nothing else is read or written. */
void store_byte_200BC55(u8 value) {
    LinkStatusRecord *link = (LinkStatusRecord *)&eS200BC50;

    link->LinkStatus = value;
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
RfuResetResult soft_reset_and_check_id(u32 r2, u32 r3);

/* ID the wireless adapter reports when it is present and responding. */
#define RFU_ADAPTER_ID 0x8001

/* Soft-reset the wireless adapter and read back its ID (in the result's status).
 * The two incoming values are not used here; they are only handed on to the reset routine. */
RfuResetResult reset_rfu_and_read_id(u32 resetArgA, u32 resetArgB) {
    return soft_reset_and_check_id(resetArgA, resetArgB);
}

/* True when the wireless adapter answers a reset with its ID. The two values that the reset only
 * hands back are not looked at. */
bool rfu_adapter_responds(void) {
    return reset_rfu_and_read_id(0, 0).status == RFU_ADAPTER_ID;
}

/* rfu_checkIdMatch() -> flags: Z set if the adapter's ID matches.
 * r2 and r3 are left as the reset routine leaves them. */
Next rfu_checkIdMatch(void) {
    RfuResetResult reset = reset_rfu_and_read_id(R2, R3);
    R2 = reset.r2;
    R3 = reset.r3;
    SET_FLAGS_CMP(reset.status, RFU_ADAPTER_ID);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, lr = LR;
    /* 0813D658: push {r4, lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0813D65A: bl rfu_callSub8146F90WithFixedArgs_8146E78 */
    {
        LR = (u32)0x813D65E | 1u;
        CALL_LEAF(rfu_callSub8146F90WithFixedArgs_8146E78, 0x813D65E);
        r4 = R4;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x813D65E, 0)) {
            RET_MISMATCH(0x813D65E);
        }
    }
    /* 0813D65E: pop {r4, pc} */
    {
        u32 a = SP;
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

/* ── getEntry0PtrAndPackBytes0C0E_813D6DC ── */
/*
 * getEntry0PtrAndPackBytes0C0E_813D6DC: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D6DC-0813D6F4 THUMB, bn6f asm37_0.s:4392). Contract: inputs lr; outputs nz c v r0 r1 r2 r4 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D6DC_typed) */
static Next L_getEntry0PtrAndPackBytes0C0E_813D6DC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR, nz = cpu.nz, c = cpu.c;
L_0813D6DC:;
    /* 0813D6DC: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0813D6DE: mov r0, #0 */
    r0 = 0;
    /* 0813D6E0: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4) LR = (u32)0x813D6E4 | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x813D6E4);
        SYNC_CHECK(0x813D6E4, R2, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D6E4);
    }
    /* 0813D6E4: ldrb r4, [r0,#0xc] */
    r4 = LD8(r0 + 0xC);
    /* 0813D6E6: ldrb r2, [r0,#0xe] */
    r2 = LD8(r0 + 0xE);
    /* 0813D6E8: lsl r2, r2, #8 */
    r2 = (r2 << 8);
    /* 0813D6EA: orr r4, r2 */
    r4 = r4 | r2;
    /* 0813D6EC: lsl r1, r0, #0x10 */
    {
        u32 t = (r0 << 16);
        c = ((r0 >> 16) & 1);
        r1 = t;
    }
    /* 0813D6EE: orr r1, r4 */
    r1 = r1 | r4;
    nz = r1;
    /* 0813D6F0: pop {r4,pc} */
    {
        u32 a = SP;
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
    run(L_getEntry0PtrAndPackBytes0C0E_813D6DC);
    LR = return_address;
    return R0;
}

/*
 * getEntry0PtrAndPackBytes0C0E_813D6DC() -> r0. The other results its contract lists (nz c v r1 r2 r4 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getEntry0PtrAndPackBytes0C0E_813D6DC(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0813D6F4:;
    /* 0813D6F4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813D6F6: mov r0, #0 */
    r0 = 0;
    /* 0813D6F8: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3) LR = (u32)0x813D6FC | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x813D6FC);
        SYNC_CHECK(0x813D6FC, R2, R3);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D6FC);
    }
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
    if (COND_GE) {
        goto L_0813D700;
    }
    /* 0813D70A: mov r3, #0 */
    r3 = 0;
    /* 0813D70C: lsl r3, r3, #0x10 */
    {
        u32 t = (r3 << 16);
        c = ((r3 >> 16) & 1);
        r3 = t;
    }
    /* 0813D70E: orr r1, r3 */
    r1 = r1 | r3;
    nz = r1;
    /* 0813D710: pop {pc} */
    {
        u32 a = SP;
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

/* ── getEntry0PtrAndPackByte11Half14_813D714 ── */
/*
 * getEntry0PtrAndPackByte11Half14_813D714: Proposed name: battle_readPackedTableEntry0_813D714. Reads entry 0 of the IWRAM table and
 * returns a 32-bit value packed from its byte at offset 0x11 (high part) and halfword at offset 0x14 (low
 * part).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D714-0813D750 THUMB, bn6f asm37_0.s:4433). Contract: inputs lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D714_typed) */
static Next L_getEntry0PtrAndPackByte11Half14_813D714(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR, nz = cpu.nz, c = cpu.c;
L_0813D714:;
    /* 0813D714: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813D716: mov r0, #0 */
    r0 = 0;
    /* 0813D718: bl getTableEntryPtr32_802D064 // (a0: bool) -> * ? */
    {
        R0 = r0;
        SYNC_SNAP(R2) LR = (u32)0x813D71C | 1u;
        CALL_LEAF(getTableEntryPtr32_802D064, 0x813D71C);
        SYNC_CHECK(0x813D71C, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D71C);
    }
    /* 0813D71C: ldrh r1, [r0,#0x14] */
    r1 = LD16(r0 + 0x14);
    /* 0813D71E: ldrb r2, [r0,#0x11] */
    r2 = LD8(r0 + 0x11);
    /* 0813D720: lsl r2, r2, #0x10 */
    {
        u32 t = (r2 << 16);
        c = ((r2 >> 16) & 1);
        r2 = t;
    }
    /* 0813D722: orr r1, r2 */
    r1 = r1 | r2;
    nz = r1;
    /* 0813D724: pop {pc} */
    {
        u32 a = SP;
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
    run(L_getEntry0PtrAndPackByte11Half14_813D714);
    LR = return_address;
    return R0;
}

/*
 * getEntry0PtrAndPackByte11Half14_813D714() -> r0. The other results its contract lists (nz c v r1 r2 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getEntry0PtrAndPackByte11Half14_813D714(void) {
    R0 = sub_813D714_typed();
    return DONE;
}

/* ── rfu_clearConnFlag ── */
/* The RFU link state at eS200BC50, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[4];
    u8 ConnFlag;
} RfuLinkState_rfu_clearConnFlag;

/* Clear the RFU connection flag once the wireless slots are torn down.
 * Returns 0, the value that was stored (the adapter sets the flags from it). */
u32 clear_rfu_conn_flag(void) {
    RfuLinkState_rfu_clearConnFlag *link = (RfuLinkState_rfu_clearConnFlag *)&eS200BC50;

    link->ConnFlag = 0;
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

/* ── link_setS200BC50Byte7_813D90C ── */
/* Layout of eS200BC50 as this function uses it: one byte-wide status cell, meaning unknown. */
typedef struct {
    u8 pad_00[7];
    u8 unk_07;
} S200BC50StatusRecord;

/* Store value in the one-byte status/flag cell of eS200BC50 that the callers use. */
void set_byte_200BC57(u8 value) {
    ((S200BC50StatusRecord *)&eS200BC50)->unk_07 = value;
}

/* link_setS200BC50Byte7_813D90C(r0 = value) -> (none); r1 is clobbered, as before. */
Next link_setS200BC50Byte7_813D90C(void) {
    set_byte_200BC57((u8)R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkCommand ── */
/* Layout of eS200BC50 as this function uses it: the link command byte and the
 * status fields that belong to the current command. */
typedef struct {
    u8 Command;
    u8 pad_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 pad_05[5];
    u16 unk_0A;
} RfuLinkCommandState;

/* Result of rfu_setLinkCommand's typed core: the command value left for the
 * caller (0 if it changed) and the previous command byte. */

/* Store a new RFU link command byte. If it differs from the previous one,
 * clear the link status bytes that belong to the old command. */
LinkCommandChange set_link_command(u32 command) {
    RfuLinkCommandState *link = (RfuLinkCommandState *)&eS200BC50;
    LinkCommandChange change;

    change.previous_command = link->Command;
    change.command_left = command;
    link->Command = command;

    if (command != change.previous_command) {
        /* Command changed: reset the status bytes and halfword. */
        link->unk_02 = 0;
        link->unk_03 = 0;
        link->unk_04 = 0;
        link->unk_0A = 0;
        change.command_left = 0;
    }
    return change;
}

/* rfu_setLinkCommand(r0 = command) -> r0, r1, r2, flags.
 * Flags: Z and N are set from the result 0 on the changed path, and from the
 * compare on the unchanged path; C and V always come from the compare of
 * command against the previous command byte. */
Next rfu_setLinkCommand(void) {
    LinkCommandChange change = set_link_command(R0);
    SET_FLAGS_CMP(R0, change.previous_command);
    SET_FLAGS_NZ(0);
    R0 = change.command_left;
    R1 = A_eS200BC50;
    R2 = change.previous_command;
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
#define KEPT_BYTE_PAD_INDEX 6

void zero_fill_keep_byte(void) {
    u32 block = A_eS200BC50;
    u8 kept = eS200BC50.pad_01[KEPT_BYTE_PAD_INDEX]; /* save the byte that must survive */
    call_ZeroFillByWord_zeroFill_813D960(block, ZERO_FILL_BLOCK_BYTES);
    eS200BC50.pad_01[KEPT_BYTE_PAD_INDEX] = kept; /* put it back after the clear */
}

/* zeroFill_813D960(): no computed results; the output is left by the ZeroFillByWord call. */
Next zeroFill_813D960(void) {
    zero_fill_keep_byte();
    RETURN_TO_CALLER();
}

/* ── rfu_setStateEnded ── */
LinkCommandChange set_link_command(u32 command);

/* layout as this function uses it: the link state halfword of the RFU session struct (eS200BC50) */
typedef struct {
    u8 pad_00[6];
    u8 ChosenSlot;
    u8 pad_07;
    u16 LinkState;
} RfuSessionRecord;

enum { RFU_LINK_COMMAND_NONE = 0, RFU_STATE_ENDED = 9, RFU_STATE_AFTER_REQUEST = 0xB };

/* What sub_813D750 does: set the RFU link state that follows a link request. */
void set_rfu_state_after_request(void) {
    ((RfuSessionRecord *)&eS200BC50)->LinkState = RFU_STATE_AFTER_REQUEST;
}

/* What sub_813D5C8 does: store the number of the chosen player slot. */
void set_rfu_chosen_slot(u32 slot) {
    ((RfuSessionRecord *)&eS200BC50)->ChosenSlot = slot;
}

/* Set the RFU link state to "ended" and clear the link command.
 * Returns what clearing the command reports. */
LinkCommandChange end_rfu_link_state(void) {
    ((RfuSessionRecord *)&eS200BC50)->LinkState = RFU_STATE_ENDED;
    return set_link_command(RFU_LINK_COMMAND_NONE);
}

void set_rfu_state_ended(void) {
    end_rfu_link_state();
}

/* rfu_setStateEnded(lr) -> r0 r1 r2 nz c v, as clearing the link command leaves them */
Next rfu_setStateEnded(void) {
    LinkCommandChange change = end_rfu_link_state();
    SET_FLAGS_CMP(RFU_LINK_COMMAND_NONE, change.previous_command);
    SET_FLAGS_NZ(0);
    R0 = change.command_left;
    R1 = A_eS200BC50;
    R2 = change.previous_command;
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkPhase ── */
/* RFU link work struct at eS200BC50, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 Phase; /* wireless-link phase/state ID */
} RfuLinkState;

/* Store the RFU link phase in the link work struct. */
void set_link_phase(u16 phase) {
    ((RfuLinkState *)&eS200BC50)->Phase = phase;
}

/* rfu_setLinkPhase(r0 = phase) */
Next rfu_setLinkPhase(void) {
    set_link_phase((u16)R0);
    RETURN_TO_CALLER();
}

/* ── e_stepState ── */
/*
 * e_stepState: Dispatches via a 2-entry thumb handler table indexed by eS200BC50+1, returns link_getUniStateCode_813D9F4's value
 * (4 = done), otherwise calls e_copyStateIfChanged_8146B70 as a per-step wait.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9AC-0813D9DC THUMB, bn6f asm37_0.s:4905). Contract: inputs v r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr;
 * outputs r0 r4.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_stepState_typed) */
static Next L_e_stepState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR, nz = cpu.nz, c = cpu.c;
    /* 0813D9AC: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0813D9AE: ldr r0, off_813D9CC // =eS200BC50 */
    r0 = A_eS200BC50;
    /* 0813D9B0: ldrb r2, [r0,#0x1] // (byte_200BC51 - 0x200bc50) */
    r2 = LD8(r0 + 1);
    /* 0813D9B2: lsl r2, r2, #2 */
    {
        u32 t = (r2 << 2);
        c = ((r2 >> 30) & 1);
        r2 = t;
    }
    nz = r2;
    /* 0813D9B4: ldr r1, off_813D9D0 // =off_813D9D4 */
    r1 = A_off_813D9D4;
    /* 0813D9B6: ldr r1, [r1,r2] */
    r1 = LD32(r1 + r2);
    /* 0813D9B8: mov lr, pc */
    lr = 0x813D9BC;
    /* 0813D9BA: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = lr;
        cpu.nz = nz;
        cpu.c = c;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r4 = R4;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        if (__builtin_expect(cpu.ret != (u32)0x813D9BC, 0)) {
            RET_MISMATCH(0x813D9BC);
        }
    }
    /* 0813D9BC: bl link_getUniStateCode_813D9F4 */
    {
        SYNC_SNAP(R1, R2) LR = (u32)0x813D9C0 | 1u;
        CALL_LEAF(link_getUniStateCode_813D9F4, 0x813D9C0);
        SYNC_CHECK(0x813D9C0, R1, R2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D9C0);
    }
    /* 0813D9C0: mov r4, r0 */
    r4 = r0;
    /* 0813D9C2: cmp r4, #4 */
    if (r4 == 4) {
        goto L_0813D9CA;
    }
    /* 0813D9C4: beq locret_813D9CA */
    /* 0813D9C6: bl e_copyStateIfChanged_8146B70 */
    {
        R4 = r4;
        LR = (u32)0x813D9CA | 1u;
        CALL_LEAF(e_copyStateIfChanged_8146B70, 0x813D9CA);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813D9CA);
    }
L_0813D9CA:;
    /* 0813D9CA: pop {r4,pc} */
    {
        u32 a = SP;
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

/* ── link_tickStateMachineAndLatchKeys_813D9DC ── */
/*
 * link_tickStateMachineAndLatchKeys_813D9DC: Proposed name: e_runTwoStepCallbacks_813D9DC. Runs two step helpers in sequence as one wrapper
 * call for the e step state machine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9DC-0813D9E8 THUMB, bn6f asm37_0.s:4934). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D9DC_typed) */
static Next L_link_tickStateMachineAndLatchKeys_813D9DC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813D9DC:;
    /* 0813D9DC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813D9DE: bl rfu_linkStateMachineTick_8148884 */
    {
        LR = (u32)0x813D9E2 | 1u;
        CALL_DIRECT(rfu_linkStateMachineTick_8148884);
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x813D9E2, 0)) {
            RET_MISMATCH(0x813D9E2);
        }
    }
    /* 0813D9E2: bl input_copyJoypadHalfwordToStruct2036780_813DAF4 */
    {
        LR = (u32)0x813D9E6 | 1u;
        CALL_LEAF(input_copyJoypadHalfwordToStruct2036780_813DAF4, 0x813D9E6);
        lr = LR;
        RET_ASSERT(0x813D9E6);
    }
    /* 0813D9E6: pop {pc} */
    {
        u32 a = SP;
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
    run(L_link_tickStateMachineAndLatchKeys_813D9DC);
    LR = return_address;
    return R0;
}

/*
 * link_tickStateMachineAndLatchKeys_813D9DC(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next link_tickStateMachineAndLatchKeys_813D9DC(void) {
    R0 = sub_813D9DC_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── link_stepRfuAndCopyJoypad_813D9E8 ── */
/*
 * link_stepRfuAndCopyJoypad_813D9E8: Proposed name: link_tickShutdownAndLatchInput_813D9E8. Runs one step of the link shutdown state
 * machine and then latches the joypad keys.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9E8-0813D9F4 THUMB, bn6f asm37_0.s:4944). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D9E8_typed) */
static Next L_link_stepRfuAndCopyJoypad_813D9E8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813D9E8:;
    /* 0813D9E8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813D9EA: bl rfu_tickLinkStepStates_8148FC0 */
    {
        LR = (u32)0x813D9EE | 1u;
        CALL_DIRECT(rfu_tickLinkStepStates_8148FC0);
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x813D9EE, 0)) {
            RET_MISMATCH(0x813D9EE);
        }
    }
    /* 0813D9EE: bl input_copyJoypadHalfwordToStruct2036780_813DAF4 */
    {
        LR = (u32)0x813D9F2 | 1u;
        CALL_LEAF(input_copyJoypadHalfwordToStruct2036780_813DAF4, 0x813D9F2);
        lr = LR;
        RET_ASSERT(0x813D9F2);
    }
    /* 0813D9F2: pop {pc} */
    {
        u32 a = SP;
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
    run(L_link_stepRfuAndCopyJoypad_813D9E8);
    LR = return_address;
    return R0;
}

/*
 * link_stepRfuAndCopyJoypad_813D9E8(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next link_stepRfuAndCopyJoypad_813D9E8(void) {
    R0 = sub_813D9E8_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── link_getUniStateCode_813D9F4 ── */
/*
 * link_getUniStateCode_813D9F4: Proposed name: e_checkUniConnectionDone_813D9F4. Reports whether the link connection state has
 * reached the ready or finished level, returning 4 when it has and 2 otherwise.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813D9F4-0813DA0C THUMB, bn6f asm37_0.s:4954). Contract: inputs lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813D9F4_typed) */
static Next L_link_getUniStateCode_813D9F4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, lr = LR;
    /* 0813D9F4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813D9F6: mov r4, #2 */
    r4 = 2;
    /* 0813D9F8: ldr r0, off_813DA08 // =uniConnectionState */
    r0 = A_uniConnectionState;
    /* 0813D9FA: ldrb r0, [r0] */
    r0 = LD8(r0);
    /* 0813D9FC: cmp r0, #1 */
    if ((s32)r0 <= (s32)1) {
        goto L_0813DA02;
    }
    /* 0813D9FE: ble loc_813DA02 */
    /* 0813DA00: mov r4, #4 */
    r4 = 4;
L_0813DA02:;
    /* 0813DA02: mov r0, r4 */
    r0 = r4;
    /* 0813DA04: pop {pc} */
    {
        u32 a = SP;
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
    run(L_link_getUniStateCode_813D9F4);
    LR = return_address;
    return R0;
}

/*
 * link_getUniStateCode_813D9F4() -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next link_getUniStateCode_813D9F4(void) {
    R0 = sub_813D9F4_typed();
    return DONE;
}

/* ── e_stepStateOrCopyStruct2036780_813DA0C ── */
/*
 * e_stepStateOrCopyStruct2036780_813DA0C: Proposed name: e_tickOrRestoreStateBuffers_813DA0C. Runs one step of the e state machine when
 * its active flag is set, otherwise copies two saved 16-word buffers back into the e state area.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813DA0C-0813DA84 THUMB, bn6f asm37_0.s:4973). Contract: inputs v r3 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs
 * -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813DA0C_typed) */
static Next L_e_stepStateOrCopyStruct2036780_813DA0C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR;
    /* 0813DA0C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    if ((r0 & r0) == 0) {
        goto L_0813DA22;
    }
    /* 0813DA18: beq loc_813DA22 */
    /* 0813DA1A: bl e_stepState */
    {
        R4 = r4;
        LR = (u32)0x813DA1E | 1u;
        CALL_LEAF(e_stepState, 0x813DA1E);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813DA1E);
    }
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
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813DA2C | 1u;
        CALL_LEAF(CopyWords, 0x813DA2C);
        SYNC_CHECK(0x813DA2C, R4);
        lr = LR;
        RET_ASSERT(0x813DA2C);
    }
    /* 0813DA2C: ldr r0, off_813DB18 // =eStruct2036780 */
    r0 = A_eStruct2036780;
    /* 0813DA2E: ldr r1, off_813DB1C // =unk_2039A00 */
    r1 = A_unk_2039A00;
    /* 0813DA30: mov r2, #0x10 */
    r2 = 0x10;
    /* 0813DA32: bl CopyWords // (src: *const u32, mut_dest: *mut u32, size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813DA36 | 1u;
        CALL_LEAF(CopyWords, 0x813DA36);
        SYNC_CHECK(0x813DA36, R4);
        lr = LR;
        RET_ASSERT(0x813DA36);
    }
L_0813DA36:;
    /* 0813DA36: pop {r4,pc} */
    {
        u32 a = SP;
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
    run(L_e_stepStateOrCopyStruct2036780_813DA0C);
    LR = return_address;
}

/*
 * e_stepStateOrCopyStruct2036780_813DA0C(r3 = a3, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12, flag v = flag_v) ->
 * nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next e_stepStateOrCopyStruct2036780_813DA0C(void) {
    sub_813DA0C_typed(R3, R5, R6, R7, R8, R9, R11, R12, cpu.v);
    return DONE;
}

/* ── rfu_clearLinkPacketQueue ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Size in bytes of the link packet queue buffer that rfu_clearLinkPacketQueue zeroes. */
#define LINK_PACKET_QUEUE_BYTES 0x10

/* Zero the whole link packet queue, one word at a time. */
void clear_link_packet_queue(void) {
    zero_fill_by_word(A_byte_2010290, LINK_PACKET_QUEUE_BYTES);
}

/* rfu_clearLinkPacketQueue(): 0813DA84, bn6f asm37_0.s:5039. No inputs of its own; leaves carry and
 * overflow clear, as the zero fill does. */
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
static void call_state_handler(u32 handler_addr) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R4 = 1;
    R5 = A_eS200BC50;
    GUEST_CALL_ADDR(handler_addr);
    R4 = saved_r4;
    R5 = saved_r5; /* state reaches the handler in r1 */
}

u32 run_start_screen_state_startScreen_runJumpTable_813DA94(void) {
    u32 state = LD8(A_eS200BC50 + 2); /* byte_200BC52: current state */
    if (state == 8) {
        return 1; /* no handler for this state */
    }
    call_state_handler(off_813DAB8[state / sizeof(*off_813DAB8)]);
    return 0;
}

Next startScreen_runJumpTable_813DA94(void) {
    R0 = run_start_screen_state_startScreen_runJumpTable_813DA94();
    RETURN_TO_CALLER();
}

/* ── rfu_tryInitLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void call_boot_routine(void);
/* generated wrapper: crt0_start_800027C calls its typed function call_boot_routine directly (C values, no guest registers) */
static inline void call_crt0_start_800027C(void) {
    call_boot_routine();
}

u32 init_link_session(u32 *interrupt_master_enable_register_address);

void store_byte_200BC55(u8 value);
/* generated wrapper: rfu_setLinkStatusByte_813D62C calls its typed function store_byte_200BC55 directly (C values, no guest registers) */
static inline void call_sub_813D62C(u32 value) {
    store_byte_200BC55((u8)value);
}

enum {
    LINK_STATE_ADVANCE = 4 /* added to the link state byte once a session is up */
};

/* rfu_tryInitLink: 0813DAC0-0813DADC THUMB, bn6f asm37_0.s:4869.
 * Start the RFU and open a link session. If the session came up, advance the
 * link state byte, then set the link status byte to zero. */
void try_init_link(Rec_try_init_link_link_state *link_state) {
    call_crt0_start_800027C();

    /* Filled in by the session setup; nothing here needs it afterwards. */
    u32 interrupt_master_enable_address = 0;
    u32 session_started = init_link_session(&interrupt_master_enable_address);
    if (session_started != 0) {
        link_state->unk_02 += LINK_STATE_ADVANCE;
    }

    call_sub_813D62C(0);
}

/* rfu_tryInitLink: takes the link state; no results of its own. */
Next rfu_tryInitLink(void) {
    try_init_link(G(Rec_try_init_link_link_state, R5));
    RETURN_TO_CALLER();
}

/* ── rfu_setLinkStatusFromIdCheck_813DADC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4;
    Rec_rfu_checkIdMatch_result_r5 *r5;
    u32 r6, r7, r8, r12;
    bool z, n;
} call_rfu_checkIdMatch_result;
/* register form: generated wrapper: rfu_checkIdMatch has no typed C interface yet */
static inline call_rfu_checkIdMatch_result call_rfu_checkIdMatch(u32 r6) {
    R6 = r6;
    GUEST_CALL(rfu_checkIdMatch);
    return (call_rfu_checkIdMatch_result){
        R2, R3, R4, G(Rec_rfu_checkIdMatch_result_r5, R5), R6, R7, R8, R12, ZERO_FLAG(), NEGATIVE_FLAG()};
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
#define RFU_CHECK_ID_VALUE 8 /* r6 value given to rfu_checkIdMatch */

enum {
    RFU_LINK_STATUS_NO_MATCH = 1, /* rfu_checkIdMatch came back with Z set */
    RFU_LINK_STATUS_MATCH = 2,    /* rfu_checkIdMatch came back with Z clear */
};

/* Check the ID, store the resulting r6 value in the link record and set the
 * link status byte according to the result of the check.
 * The caller's r6 is returned unchanged. */
u32 update_rfu_link_status(u32 caller_r6) {
    call_rfu_checkIdMatch_result match = call_rfu_checkIdMatch(RFU_CHECK_ID_VALUE);
    u32 status = match.z ? RFU_LINK_STATUS_NO_MATCH : RFU_LINK_STATUS_MATCH;

    match.r5->unk_02 = match.r6;
    call_rfu_setLinkStatusByte_813D62C(status);

    return caller_r6;
}

/* rfu_setLinkStatusFromIdCheck_813DADC(r5 = link record) -> r6 unchanged; r2 r3 r7 r8 r12 as left by the callees */
Next rfu_setLinkStatusFromIdCheck_813DADC(void) {
    R6 = update_rfu_link_status(R6);
    RETURN_TO_CALLER();
}

/* ── input_copyJoypadHalfwordToStruct2036780_813DAF4 ── */
/*
 * input_copyJoypadHalfwordToStruct2036780_813DAF4: Proposed name: input_latchJoypadKeysToStruct_813DAF4. Copies the current joypad key state into a
 * fixed input struct in memory.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813DAF4-0813DB24 THUMB, bn6f asm37_0.s:5124). Contract: inputs r10 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813DAF4_typed) */
static Next L_input_copyJoypadHalfwordToStruct2036780_813DAF4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR;
    /* 0813DAF4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        u32 a = SP;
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
    run(L_input_copyJoypadHalfwordToStruct2036780_813DAF4);
    LR = return_address;
    return R0;
}

/*
 * input_copyJoypadHalfwordToStruct2036780_813DAF4() -> r0. The other results its contract lists (r1) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next input_copyJoypadHalfwordToStruct2036780_813DAF4(void) {
    R0 = sub_813DAF4_typed();
    return DONE;
}

/* ── e_pickBre5TagBlock ── */
/* e_pickBre5TagBlock: choose which BRE5 tag block to use.
 * The link mode selector decides which of the two eLinkState tag-block pointers is
 * the current one. That block is returned if it carries the BRE5 magic and its key
 * matches the table entry for the given index, otherwise BRE5_NO_BLOCK.
 *
 * The original's first pass over both slots only reads memory and does not
 * affect the result, so it is omitted. */

u32 select_link_mode(void);

#define BRE5_TAG_MAGIC      0x42523545u /* tag word at the start of a BRE5 block */
#define BRE5_FULL_KEY_MASK  0xFFFFFFFFu /* compares the whole key */
#define BRE5_HIGH_BYTE_MASK 0xFF00u     /* compares only the high byte of a key */

enum {
    BRE5_NO_BLOCK = 0xFF /* returned when the current block does not match */
};

/* layout as this function uses it */
typedef struct {
    u32 Magic;
    u16 Key;
} Bre5TagBlock;

/* the two tag-block pointers of eLinkState, layout as this function uses it */
typedef struct {
    u8 pad_00[0x38];
    Bre5TagBlock *TagBlockA;
    Bre5TagBlock *TagBlockB;
} LinkTagBlockSlots;

/* compareMask is only changed when the current block carries the BRE5 magic:
 * it becomes the high-byte mask, or 0 when the whole key is compared. */
static u32 choose_bre5_tag_block(u32 index, u32 matchHighByteOnly, u32 *compareMask) {
    const LinkTagBlockSlots *slots;
    const Bre5TagBlock *block;
    u32 keyMask;
    u32 blockKey;
    u32 tableKey;

    /* The selector is stored as 0 or 1. */
    eStruct200F360 = select_link_mode() != 0;

    slots = (const LinkTagBlockSlots *)&eLinkState;
    block = (eStruct200F360 != 0) ? slots->TagBlockA : slots->TagBlockB;

    if (block->Magic != BRE5_TAG_MAGIC) {
        return BRE5_NO_BLOCK;
    }

    keyMask = BRE5_FULL_KEY_MASK;
    *compareMask = 0;
    blockKey = block->Key;
    tableKey = byte_813DBAC[index];
    if (matchHighByteOnly != 0) {
        keyMask = BRE5_HIGH_BYTE_MASK;
        *compareMask = BRE5_HIGH_BYTE_MASK;
    }

    if ((blockKey & keyMask) != (tableKey & keyMask)) {
        return BRE5_NO_BLOCK;
    }
    return (uintptr_t)block;
}

Next e_pickBre5TagBlock(void) {
    u32 compareMask = R2;
    R0 = choose_bre5_tag_block(R0, R1, &compareMask);
    R2 = compareMask;
    RETURN_TO_CALLER();
}

/* ── battle_writeTagBlock200B1B0_813DBC0 ── */
enum { TAG_BLOCK_SIGNATURE = 0x42523545, TAG_BLOCK_TIMER_FRAMES = 60 };

/* Initialize the tag block at 0x200B1B0 with three values, its signature, and a 60-frame timer. */
void init_record(u16 value8, u16 value6, u16 type_param) {
    dword_200B1B0.unk_08 = value8;
    dword_200B1B0.unk_06 = value6;
    dword_200B1B0.unk_04 = type_param;
    dword_200B1B0.unk_00 = TAG_BLOCK_SIGNATURE;
    dword_200B1B0.unk_0A = TAG_BLOCK_TIMER_FRAMES;
}

Next battle_writeTagBlock200B1B0_813DBC0(void) {
    init_record(R0, R1, R2);
    RETURN_TO_CALLER();
}
