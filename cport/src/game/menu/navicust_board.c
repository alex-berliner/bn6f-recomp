/*
 * menu/navicust_board.c
 * The logic of the NaviCust board: cells, rules, bugs and the block shapes.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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
u8 *run_ai_action_from_global_byte(u32 object_index);
u32 check_board_placement(const u8 *shape, const u8 *grid, u32 column, u32 row);
overlap_result check_piece_overlap(const u8 *footprint_row, u32 column, u32 row);

/* Check that the part fits the board at this place, and then that it covers no other part.
 * `grid` is the address of the board. If it does not fit, the verdict is the part's id and the
 * detail is the column. */
PartPlacementResult_navicust_validatePartPlacement validate_part_placement(u32 part_id, u32 grid, u32 column, u32 row) {
    const u8 *shape = run_ai_action_from_global_byte(part_id);
    if (check_board_placement(shape, (const u8 *)(uintptr_t)grid, column, row) != 0) {
        return (PartPlacementResult_navicust_validatePartPlacement){part_id, column};
    }

    overlap_result overlap = check_piece_overlap(run_ai_action_from_global_byte(part_id), column, row);
    return (PartPlacementResult_navicust_validatePartPlacement){overlap.found, overlap.board_y};
}

/* navicust_validatePartPlacement(r0 = part id, r1 = board, r2 = column, r3 = row) -> r0, r2 */
Next navicust_validatePartPlacement(void) {
    PartPlacementResult_navicust_validatePartPlacement result = validate_part_placement(R0, R1, R2, R3);
    R0 = result.verdict;
    R2 = result.detail;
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
u32 check_board_placement(const u8 *shape, const u8 *grid, u32 column, u32 row) {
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
    R0 = check_board_placement(shape, (u8 *)grid, column, row);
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
u32 give_navi_cust_programs(u32 lookup_key, u32 lookup_ctx, u32 quantity);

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
                give_navi_cust_programs(program_key, grant_code, GRANT_QUANTITY);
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
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 reload_cur_navi_effects(void);
NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value);
u32 rebuildAndApplyPrograms(u32 *oversizedRegChip);
u32 applyBugsAndReselectNavi(u32 bugValue, u32 naviIndex);

enum {
    FLAG_BANK_RELOAD_EFFECTS = EVENT_163 >> 8,
    FLAG_INDEX_RELOAD_EFFECTS = EVENT_163 & 0xFF,
    FLAG_BANK_PET_NAVI_ACTIVE = EVENT_PET_NAVI_ACTIVE >> 8,
    FLAG_INDEX_PET_NAVI_ACTIVE = EVENT_PET_NAVI_ACTIVE & 0xFF,
    MEGAMAN = 0,
    FIRST_INTERNET_MAP_GROUP = 0x80
};

static bool flag_is_set(EventFlagByte flag) {
    return (flag.value & flag.mask) != 0;
}

/* Reload the current navi's effects and HP.
 * Real world: full heal for MegaMan and the active navi if EVENT_PET_NAVI_ACTIVE is set.
 * Internet: bring the HP of both down to their maximum, never up. */
NaviReloadLeftovers reload_navi_stats(u32 bug_value) {
    NaviReloadLeftovers left = {bug_value, 0};

    if (read_cur_pet_navi().navi == MEGAMAN) {
        u32 oversized_reg_chip;
        u32 navi_index = rebuildAndApplyPrograms(&oversized_reg_chip);
        left.hp_or_bug_value = applyBugsAndReselectNavi(oversized_reg_chip, navi_index);
        if (flag_is_set(story_flag_test_from_immediate(FLAG_BANK_RELOAD_EFFECTS, FLAG_INDEX_RELOAD_EFFECTS))) {
            left.hp_or_bug_value = reload_cur_navi_effects();
        }
    }

    if (eToolkit.GameStatePtr->MapGroup < FIRST_INTERNET_MAP_GROUP) {
        EventFlagByte navi_active =
            story_flag_test_from_immediate(FLAG_BANK_PET_NAVI_ACTIVE, FLAG_INDEX_PET_NAVI_ACTIVE);
        left.address = navi_active.address;
        if (!flag_is_set(navi_active)) {
            return left;
        }

        u32 max_hp = get_cur_pet_navi_stats_hword(MEGAMAN, offsetof(NaviStats, MaxHP)).value;
        set_cur_pet_navi_stats_hword(MEGAMAN, offsetof(NaviStats, CurHP), max_hp);
        max_hp = get_cur_pet_navi_stats_hword(read_cur_pet_navi().navi, offsetof(NaviStats, MaxHP)).value;
        left.address =
            set_cur_pet_navi_stats_hword(read_cur_pet_navi().navi, offsetof(NaviStats, CurHP), max_hp).entry_addr;
        left.hp_or_bug_value = max_hp;
        return left;
    }

    u32 max_hp = get_cur_pet_navi_stats_hword(MEGAMAN, offsetof(NaviStats, MaxHP)).value;
    if (get_cur_pet_navi_stats_hword(MEGAMAN, offsetof(NaviStats, CurHP)).value > max_hp) {
        set_cur_pet_navi_stats_hword(MEGAMAN, offsetof(NaviStats, CurHP), max_hp);
        left.hp_or_bug_value = max_hp;
    }

    max_hp = get_cur_pet_navi_stats_hword(read_cur_pet_navi().navi, offsetof(NaviStats, MaxHP)).value;
    NaviStatHword cur_hp = get_cur_pet_navi_stats_hword(read_cur_pet_navi().navi, offsetof(NaviStats, CurHP));
    left.address = cur_hp.entry_addr;
    if (cur_hp.value > max_hp) {
        left.address =
            set_cur_pet_navi_stats_hword(read_cur_pet_navi().navi, offsetof(NaviStats, CurHP), max_hp).entry_addr;
        left.hp_or_bug_value = max_hp;
    }
    return left;
}

/* reload_navi_stats() for C callers. */
void reload_cur_navi_stat_boosts_reloadCurNaviStatBoosts_813c3ac(void) {
    reload_navi_stats(0);
}

/* reloadCurNaviStatBoosts_813c3ac() -> r2, r3; r4 to r7 come back as they were */
Next reloadCurNaviStatBoosts_813c3ac(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    NaviReloadLeftovers left = reload_navi_stats(R2);
    R2 = left.hp_or_bug_value;
    R3 = left.address;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── applyNaviStatsMaybe_813C458 ── */
/* Event flag EVENT_170D: bank EVENT_FLAG_BANK_BEAST_OUT, index BEAST_OUT_FLAG_INDEX. */
enum { BEAST_OUT_FLAG_INDEX = 0xD };

void init_battle_state_battle_initState_813BBD4(void);
void save_restore_pet_navi_stats(void);
void apply_navicust_programs_with_oversized_reg_chip(u32 *oversized_reg_chip);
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

u32 sync_navi_max_hp(u32 lastHp);
/* generated wrapper: pet_syncNaviActiveNaviMaxHP_803CE44 calls its typed function sync_navi_max_hp directly (C values, no guest registers) */
static inline u32 call_pet_syncNaviActiveNaviMaxHP_803CE44(u32 last_hp) {
    return sync_navi_max_hp(last_hp);
}

/* Rebuild the NaviCust state, refresh the PET Navi's stats and apply the programs
 * with Navi 0 selected. Returns the Navi that was selected before, to be reselected. */
u32 rebuildAndApplyPrograms(u32 *oversizedRegChip) {
    init_battle_state_battle_initState_813BBD4();
    save_restore_pet_navi_stats();

    /* Remember the current Navi, then deselect it while the programs are applied. */
    u32 naviIndex = call_GetCurPETNavi();
    call_SetCurPETNavi(0);
    call_battle_naviStatsClearHalfword_813C678();

    /* EVENT_170D: flag bank EVENT_FLAG_BANK_BEAST_OUT, index BEAST_OUT_FLAG_INDEX */
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, BEAST_OUT_FLAG_INDEX);

    apply_navicust_programs_with_oversized_reg_chip(oversizedRegChip);
    return naviIndex;
}

/* Apply the NaviCust bugs, reselect the saved Navi and sync its max HP.
 * bugValue is the value the bug dispatch takes. Returns the max HP stored last. */
u32 applyBugsAndReselectNavi(u32 bugValue, u32 naviIndex) {
    u32 bugResult = process_navi_bug_slots(bugValue);

    call_SetCurPETNavi(naviIndex);
    return call_pet_syncNaviActiveNaviMaxHP_803CE44(bugResult);
}

/* applyNaviStatsMaybe_813C458: rebuild and re-apply the Navi stats. */
Next applyNaviStatsMaybe_813C458(void) {
    u32 savedR4 = R4, savedR5 = R5;
    u32 oversizedRegChip;
    u32 naviIndex = rebuildAndApplyPrograms(&oversizedRegChip);
    R5 = savedR5;
    R2 = applyBugsAndReselectNavi(oversizedRegChip, naviIndex);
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
