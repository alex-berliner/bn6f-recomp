/*
 * engine/background.c
 * Display registers, background tile maps and the background scroll callbacks.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── bg_ClearTilesAndReloadGraphics_80015B4 ── */
/* BG tile ID area of VRAM, and the number of bytes cleared there. */
enum {
    BG_TILE_ID_VRAM_ADDR = 0x0600E000,
    BG_TILE_ID_CLEAR_BYTES = 0x2000,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

/* Clear the BG tile ID area of VRAM, then reload the graphics that depend on it. */
void clear_bg_tiles_and_reload_graphics(void) {
    call_ZeroFillByEightWords(BG_TILE_ID_VRAM_ADDR, BG_TILE_ID_CLEAR_BYTES);
    call_ZeroFillGFX30025c0();
    call_copyMemory_8001850();
}

/* bg_ClearTilesAndReloadGraphics_80015B4(): no arguments, no results, flags untouched. */
Next bg_ClearTilesAndReloadGraphics_80015B4(void) {
    clear_bg_tiles_and_reload_graphics();
    RETURN_TO_CALLER();
}

/* ── copyToVRAMAndClear_iBGTileIdBlocks_Ptr ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

void fill_by_eight_words(u32 dest, u32 size, u32 value);
/* generated wrapper: FillByEightWords calls its typed function fill_by_eight_words directly (C values, no guest registers) */
static inline void call_FillByEightWords(u32 dest, u32 size, u32 value) {
    fill_by_eight_words(dest, size, value);
}

/* Upload the BG tile-ID blocks to VRAM, then reset the buffer to "no tile"
 * entries for the next frame. */
#define BG_TILE_ID_VRAM_DEST  0x600E000u
#define BG_TILE_ID_COPY_SIZE  0x2000u
#define BG_TILE_ID_FILL_SIZE  0x800u
#define BG_TILE_ID_FILL_VALUE 0x02FF02FFu /* two "no tile" (0x2FF) entries */

static void copy_and_clear_bg_tile_blocks(u32 caller_word) {
    /* The buffer pointer is read from the toolkit before each call, as the original does. */
    u32 blocks = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr;
    /* The copy routine takes a word of the caller's that it saves and hands back unchanged. */
    copy_by_eight_words_CopyByEightWords(blocks, BG_TILE_ID_VRAM_DEST, BG_TILE_ID_COPY_SIZE, caller_word);

    blocks = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr;
    call_FillByEightWords(blocks, BG_TILE_ID_FILL_SIZE, BG_TILE_ID_FILL_VALUE);
}

/* copyToVRAMAndClear_iBGTileIdBlocks_Ptr: uses the global toolkit. No outputs. */
Next copyToVRAMAndClear_iBGTileIdBlocks_Ptr(void) {
    u32 caller_word = R3;
    copy_and_clear_bg_tile_blocks(caller_word);
    R3 = caller_word; /* the callees' BIOS copies overwrite it; the caller expects it kept */
    RETURN_TO_CALLER();
}

/* ── toolkit_applyOverlayPalette_80015FC ── */
enum {
    OVERLAY_ENTRY_WORDS = 2, /* one table entry is 8 bytes */
    OVERLAY_AREA_OFFSET = 4  /* position of the write area in the render info */
};

/* Start of the render info, layout as this function uses it. */
typedef struct {
    u8 pad_00[OVERLAY_AREA_OFFSET];
    u32 OverlayEntry[OVERLAY_ENTRY_WORDS];
} OverlayRenderInfo;

/* Copies the 8-byte palette entry entry_index from the ROM table at byte_8001618
 * into the toolkit's render-info write area. Returns the address of that write area. */
u32 apply_overlay_palette(u32 entry_index) {
    const u32 *entry = &byte_8001618[entry_index * OVERLAY_ENTRY_WORDS];
    OverlayRenderInfo *render_info = (OverlayRenderInfo *)eToolkit.RenderInfoPtr;
    u32 word;

    /* copy the two words of the entry, in order */
    for (word = 0; word < OVERLAY_ENTRY_WORDS; word++) {
        render_info->OverlayEntry[word] = entry[word];
    }
    return (uintptr_t)render_info->OverlayEntry;
}

Next toolkit_applyOverlayPalette_80015FC(void) {
    u32 write_area = apply_overlay_palette(R0);
    R2 = write_area;
    R3 = A_eToolkit;
    SET_FLAGS_ADD(write_area - 4, 4);
    RETURN_TO_CALLER();
}

/* ── map_lookupMapIdByGroupAndNumber_8001708 ── */
u32 apply_overlay_palette(u32 entry_index);

/* Look up the map ID for a (group, number) pair and pass it to the overlay palette routine.
 * Groups below INTERNET_MAP_GROUP_START index the real-world table. Higher groups index the
 * internet table, with the start subtracted first. The group is compared as a signed value,
 * and both parameters are used at full 32-bit width. */
void map_lookupMapIdByGroupAndNumber(u32 map_group, u32 map_number) {
    u8 *const *table;
    u32 index;
    u8 *group_row;

    if (map_group >= INTERNET_MAP_GROUP_START) {
        table = off_8033878;
        index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        table = off_803385C;
        index = map_group;
    }

    /* Each table entry is a pointer to that group's array of map IDs. */
    group_row = table[index];

    apply_overlay_palette(group_row[map_number]);
}

/* map_lookupMapIdByGroupAndNumber_8001708(r0 = map group, r1 = map number) -> r3 = toolkit address
 * The output is the value the overlay palette routine leaves behind. */
Next map_lookupMapIdByGroupAndNumber_8001708(void) {
    map_lookupMapIdByGroupAndNumber(R0, R1);
    R3 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── render_flushDisplayRegisters_800172C ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

enum {
    BG_REGISTERS_SIZE = 0x38,    /* bytes of the BG register block, from BG0CNT on */
    WINDOW_REGISTERS_SIZE = 0xC, /* bytes of the window register block, from WIN0H on */
};

/* Cached colour special effects, layout as this function uses it. */
typedef struct {
    u32 BlendControl;          /* written as one word starting at BLDCNT */
    u16 BrightnessCoefficient; /* written to BLDY */
} ColorEffectsRecord;

/* Copy display-registers data from the toolkit's cached tables into hardware I/O. */
u32 render_display_registers(void) {
    /* RenderInfo holds the cached DISPCNT, BG0CTL, mosaic, etc. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    REG_MOSAIC = render_info->MosaicSize;

    /* The cached BG register block follows the mosaic size */
    copy_words_CopyWords((uintptr_t)(&render_info->MosaicSize + 1), (uintptr_t)&REG_BG0CNT, BG_REGISTERS_SIZE);

    /* Window dimensions and controls from the toolkit's window table */
    copy_halfwords_CopyHalfwords((uintptr_t)eToolkit.Unk200f3a0_Ptr, (uintptr_t)&REG_WIN0H, WINDOW_REGISTERS_SIZE);

    /* Colour special effects: blend word, then brightness fade coefficient */
    const ColorEffectsRecord *effects = (const ColorEffectsRecord *)eToolkit.Unk2009740_Ptr;
    *(volatile u32 *)&REG_BLDCNT = effects->BlendControl;
    REG_BLDY = effects->BrightnessCoefficient;

    /* Display control last */
    render_info = eToolkit.RenderInfoPtr;
    REG_DISPCNT = render_info->LCDControl;

    return (uintptr_t)render_info;
}

/* render_flushDisplayRegisters_800172C(r10 = Toolkit) */
Next render_flushDisplayRegisters_800172C(void) {
    u32 saved_r3 = R3;
    render_display_registers();
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── SetRenderInfoLCDControl ── */
/* SetRenderInfoLCDControl: stores the LCD control value into the render info
 * block that the toolkit points to. Returns that render info pointer. */
u32 set_render_info_lcd_control_SetRenderInfoLCDControl(u16 lcd_control) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->LCDControl = lcd_control;
    return (uintptr_t)render_info;
}

Next SetRenderInfoLCDControl(void) {
    set_render_info_lcd_control_SetRenderInfoLCDControl((u16)R0);
    RETURN_TO_CALLER();
}

/* ── GetRenderInfoLCDControl ── */
/* Return the LCD control value recorded for the current frame. */
u16 get_render_info_lcd_control(void) {
    return eToolkit.RenderInfoPtr->LCDControl;
}

/* GetRenderInfoLCDControl() -> r0 = LCD control. */
Next GetRenderInfoLCDControl(void) {
    R0 = get_render_info_lcd_control();
    RETURN_TO_CALLER();
}

/* ── renderInfo_8001788 ── */
/* Reset the render-entry counts and background scroll offsets for the frame. */
void reset_frame_render_info(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    render_info->RenderEntryCountA = 0;
    render_info->RenderEntryCountB = 0;
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG1ScrollXAlt = 0;
    render_info->BGScrollY2 = 0;
    render_info->BG3ScrollY = 0;
    render_info->BG2ScrollX = 0;
}

/* Retain the argument for existing callers outside this part. */
void clear_render_info(void) {
    reset_frame_render_info();
}

/* renderInfo_8001788() -> () */
Next renderInfo_8001788(void) {
    reset_frame_render_info();
    RETURN_TO_CALLER();
}

/* ── renderInfo_80017A0 ── */
/* Clear the mosaic size in the render info block that the toolkit points to.
 * Leaves the rest of the render info untouched. */
void clear_render_mosaic_size(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->MosaicSize = 0;
}

/* renderInfo_80017A0(r10 = toolkit) -> () */
Next renderInfo_80017A0(void) {
    clear_render_mosaic_size();
    RETURN_TO_CALLER();
}

/* ── zeroFillVRAM ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_zeroFillVRAM(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Zero the four VRAM regions, using the word counts the original passes (8-word units). */
#define VRAM_REGION_0 0x06000000u
#define VRAM_REGION_1 0x06004000u
#define VRAM_REGION_2 0x06008000u
#define VRAM_REGION_3 0x0600C000u

#define VRAM_REGION_0_UNITS 0x40
#define VRAM_REGION_1_UNITS 0x40
#define VRAM_REGION_2_UNITS 0x40
#define VRAM_REGION_3_UNITS 0x20

void zero_fill_vram_zeroFillVRAM(void) {
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_0, VRAM_REGION_0_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_1, VRAM_REGION_1_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_2, VRAM_REGION_2_UNITS);
    call_ZeroFillByEightWords_zeroFillVRAM(VRAM_REGION_3, VRAM_REGION_3_UNITS);
}

/* zeroFillVRAM: () -> (); r2/r3 are left as the last ZeroFillByEightWords call returned them. */
Next zeroFillVRAM(void) {
    zero_fill_vram_zeroFillVRAM();
    RETURN_TO_CALLER();
}

/* ── ZeroFill_byte_3001960 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* The palette_3001960 buffer is 4 bytes: 2 halfwords. */
enum { PALETTE_3001960_HALFWORDS = 2 };

/* Zero the 2-unit palette_3001960 buffer by calling ZeroFillByHalfword with count 2. */
void zero_fill_palette_3001960(void) {
    call_ZeroFillByHalfword(A_palette_3001960, PALETTE_3001960_HALFWORDS);
}

/* ZeroFill_byte_3001960: no inputs or outputs; returns to the caller via lr. */
Next ZeroFill_byte_3001960(void) {
    zero_fill_palette_3001960();
    RETURN_TO_CALLER();
}

/* ── main_zeroFill_80017EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Halfwords cleared at each palette target: the two first colors. */
enum { PALETTE_CLEAR_HALFWORDS = 2 };
/* BG palette RAM; its first halfword is the backdrop color. */
enum { BG_PALETTE_RAM_ADDR = 0x5000000 };

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_main_zeroFill_80017EC(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Zero two halfwords of the work palette buffer, then two halfwords at palette RAM
 * (0x05000000, the backdrop color). Each ZeroFillByHalfword call takes (address, count). */
void zero_fill_palette_buffers(void) {
    call_ZeroFillByHalfword_main_zeroFill_80017EC(A_palette_3001960, PALETTE_CLEAR_HALFWORDS);
    call_ZeroFillByHalfword_main_zeroFill_80017EC(BG_PALETTE_RAM_ADDR, PALETTE_CLEAR_HALFWORDS);
}

/* main_zeroFill_80017EC: no inputs used, no outputs, returns to caller. */
Next main_zeroFill_80017EC(void) {
    zero_fill_palette_buffers();
    RETURN_TO_CALLER();
}

/* ── copyPalletesToIWRAM_8001808 ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

/* copyPalletesToIWRAM_8001808 copies the game's palette buffer into BG palette RAM.
 * The name says IWRAM, but the destination is the GBA palette RAM. */
#define PALETTE_RAM_ADDR   0x5000000u
#define PALETTE_COPY_BYTES (0x20u << 4) /* 0x200 bytes: 16 palettes of 16 two-byte colours */

/* stack_word is the value CopyByEightWords saves and restores around its copy. */
static void copy_palettes_to_palette_ram(u32 stack_word) {
    copy_by_eight_words_CopyByEightWords(A_iPalette3001B60, PALETTE_RAM_ADDR, PALETTE_COPY_BYTES, stack_word);
}

Next copyPalletesToIWRAM_8001808(void) {
    copy_palettes_to_palette_ram(R3);
    RETURN_TO_CALLER();
}

/* ── zeroFill_e2009740 ── */
enum {
    SCRATCH_BUFFER_SIZE = 8, /* bytes in the toolkit's scratch struct */
};

void zero_fill_by_word(u32 dest, u32 size);

/* zeroFill_e2009740: clears the 8-byte scratch buffer at toolkit->Unk2009740_Ptr.
 * Returns the toolkit's address, which the original leaves behind for its caller. */
u32 zero_fill_toolkit_buffer(void) {
    S2009740 *buffer = eToolkit.Unk2009740_Ptr;
    zero_fill_by_word((uintptr_t)buffer, SCRATCH_BUFFER_SIZE);
    return (uintptr_t)&eToolkit;
}

Next zeroFill_e2009740(void) {
    R2 = zero_fill_toolkit_buffer();
    SET_FLAGS_ADD(0, 0);
    RETURN_TO_CALLER();
}

/* ── zeroFill_e200F3A0 ── */
void zero_fill_by_word(u32 dest, u32 size);

enum { UNK200F3A0_BLOCK_SIZE = 0xC };

/* Zero the 12-byte block whose pointer is stored in the toolkit's
 * Unk200f3a0 slot. */
void zero_fill_unk200f3a0_block(void) {
    S200F3A0 *block = eToolkit.Unk200f3a0_Ptr;
    zero_fill_by_word((uintptr_t)block, UNK200F3A0_BLOCK_SIZE);
}

/* Entry point: callers also get the toolkit's address back. */
Next zeroFill_e200F3A0(void) {
    zero_fill_unk200f3a0_block();
    R2 = A_eToolkit;
    RETURN_TO_CALLER();
}

/* ── ZeroFillGFX30025c0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_ZeroFillGFX30025c0(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

enum {
    BG_TILE_ID_BLOCKS_SIZE = 0x2000 /* bytes */
};

/* Zero the toolkit's BG tile ID block buffer, resetting the background tilemap data. */
void zero_fill_bg_tile_id_blocks(void) {
    u32 blocks = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr;
    call_ZeroFillByEightWords_ZeroFillGFX30025c0(blocks, BG_TILE_ID_BLOCKS_SIZE);
}

/* ZeroFillGFX30025c0: clears the BG tile ID blocks. */
Next ZeroFillGFX30025c0(void) {
    zero_fill_bg_tile_id_blocks();
    RETURN_TO_CALLER();
}

/* ── copyMemory_8001850 ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

/* Load sizes and destinations for the init data blocks. */
enum {
    COMMON_BG_TILES_VRAM = 0x0600D400, /* VRAM address for the common BG tile graphics */
    COMMON_BG_TILES_BYTES = 0x800,     /* size of the common BG tile graphics block */
    CHATBOX_PALETTE_BYTES = 0x20       /* size of the chatbox palette: 16 colors of 2 bytes */
};

/* Copies two data blocks during init.
 * First, a large block from ROM (initCommonBgTileGfx_86A5520) into VRAM at COMMON_BG_TILES_VRAM.
 * Second, a small block from ROM (chatboxPalette_86BEC80) into IWRAM buffer unk_3001B40.
 * stack_word is the word CopyByEightWords saves and restores around its copy.
 * Returns the size CopyByEightWords hands back after the palette copy. */
u32 load_init_data_blocks(u32 stack_word) {
    CopyByEightWordsResult palette_copy;

    copy_by_eight_words_CopyByEightWords(A_initCommonBgTileGfx_86A5520, COMMON_BG_TILES_VRAM, COMMON_BG_TILES_BYTES,
                                         stack_word);
    palette_copy = copy_by_eight_words_CopyByEightWords(A_chatboxPalette_86BEC80, A_unk_3001B40, CHATBOX_PALETTE_BYTES,
                                                        stack_word);
    return palette_copy.size;
}

/* Loads the common BG tiles and the chatbox palette. */
void copy_init_data_blocks(void) {
    load_init_data_blocks(0);
}

/* copyMemory_8001850() -> r2 = size left by the last copy, r3 unchanged */
Next copyMemory_8001850(void) {
    R2 = load_init_data_blocks(R3);
    RETURN_TO_CALLER();
}

/* ── bgmap_WriteTileIdAtBlock_800187C ── */
/* Results of bgmap_WriteTileIdAtBlock_800187C, returned to the adapter. */

/* Write a tile ID into the BG tile-ID map at (column, row, screen).
 * Each entry is 16 bits: 2 bytes per column, 64 bytes per row, 2048 bytes per screen. */
TileIdWriteResult write_tile_id_at_block(u32 column, u32 row, u32 screen, u32 tile_id) {
    TileIdWriteResult result;
    u16 *map;

    result.screen_offset = screen << 11;
    result.offset = (column << 1) + (row << 6) + result.screen_offset;
    map = eToolkit.iBGTileIdBlocks_Ptr;
    result.map_base = (uintptr_t)map;
    /* the byte offset is always even, so it converts exactly to an entry index */
    result.address = &map[result.offset >> 1];
    *result.address = tile_id;
    return result;
}

/* bgmap_WriteTileIdAtBlock_800187C(column, row, screen, tile ID) with the toolkit at A_eToolkit
 * -> offset, address, screen offset; flags from the final address add. */
Next bgmap_WriteTileIdAtBlock_800187C(void) {
    TileIdWriteResult result = write_tile_id_at_block(R0, R1, R2, R3);
    R2 = result.screen_offset;
    RETURN_TO_CALLER();
}

/* ── bgTileIdBlit_8001890 ── */
/* Copies a block of 16-bit tile IDs from a source buffer into the BG tile-ID map.
 *
 * tileX, tileY and layer select the top-left destination: the map block for the
 * layer, then tileY rows of 32 tiles down and tileX tiles across.
 * Each row copies `width` tile IDs (at least one) from `src`, then the
 * destination moves down one map row. The loop runs `rows` times
 * (at least once). */

enum { MAP_ROW_TILES = 32, MAP_BLOCK_TILES = 32 * MAP_ROW_TILES };

BgCopyResult copy_tile_block(u32 tileX, u32 tileY, u32 layer, u16 *src, u32 width, u32 rows) {
    BgCopyResult res;
    u16 *row_start = eToolkit.iBGTileIdBlocks_Ptr + (layer * MAP_BLOCK_TILES + tileY * MAP_ROW_TILES + tileX);

    u32 rows_left = rows;
    do {
        u16 *dst = row_start;
        s32 col = 0;
        /* Copy one row: do-while, so at least one tile ID is always copied. */
        do {
            *dst++ = *src++;
            col++;
        } while (col < (s32)width);

        row_start += MAP_ROW_TILES;
        rows_left--;
    } while ((s32)rows_left > 0);

    res.col_reset = 0;
    res.src_end = (uintptr_t)src;
    return res;
}

Next bgTileIdBlit_8001890(void) {
    BgCopyResult res = copy_tile_block(R0, R1, R2, G(u16, R3), R4, R5);
    R2 = res.col_reset;
    RETURN_TO_CALLER();
}

/* ── CopyBackgroundTiles ── */
CopyTilesResult copy_background_tiles(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                      u32 height);

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height) {
    return copy_background_tiles(start_col, start_row, block_index, tile_ids_addr, width, height);
}

/* CopyBackgroundTiles(j, i, which_tile_block_32x32, tile_ids, j_size, i_size): copies a block of background tiles
 * (iCopyBackgroundTiles, in IWRAM in the original). r6 and r7 come back as they went in. */
Next CopyBackgroundTiles(void) {
    CopyTilesResult copy = copy_background_tile_block(R0, R1, R2, G(u16, R3), R4, R5);
    R1 = copy.row;
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    R4 = copy.end_col;
    R5 = copy.end_row;
    SET_FLAGS_CMP(copy.row, copy.end_row);
    RETURN_TO_CALLER();
}

/* ── call_sub_3005EBA ── */
/* call_sub_3005EBA: 080018D0-080018E0 THUMB, bn6f asm00_0.s:3462.
 * Pure call-through: saves r6, r7 and the return address on the guest stack, calls
 * bg_fillTilemapRect_3005EBA with the caller's registers untouched, then restores r6/r7 and returns
 * to the saved return address. */

/* Fill a rectangle of a background's tilemap with one tile: WIDTH by HEIGHT tiles from (x, y), clipped to 32 by 32. */
FillRectResult fill_tilemap_rect(u32 x0, u32 y0, u32 layer, u32 tile, u32 width, u32 height);

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    return fill_tilemap_rect(x, y, background, tile, width, height).cell;
}

/* call_sub_3005EBA(r0 = x, r1 = y, r2 = background, r3 = tile, r4 = width, r5 = height). r4 and r5 are left holding the far
 * corner (x + width, y + height). */
Next call_sub_3005EBA(void) {
    u32 right = R4 + R0, bottom = R5 + R1;
    R2 = fill_background_rect(R0, R1, R2, R3, R4, R5);
    R1 = bottom;
    R4 = right;
    R5 = bottom;
    SET_FLAGS_CMP(bottom, bottom);
    RETURN_TO_CALLER();
}

/* ── bg_writeTileIdRow_80018E0 ── */
/* Result of the tile-row copy: the values the original leaves in its working
 * registers. The saved registers need no handling here. */

enum {
    BG_MAP_TILES = 32,                    /* a BG tile-id map is 32x32 entries */
    BG_MAP_COLUMN_MASK = BG_MAP_TILES - 1 /* wraps a column within its row */
};

/* One 0x800-byte tile-id map block, layout as this function uses it. */
typedef struct {
    u16 tileIds[BG_MAP_TILES][BG_MAP_TILES];
} BgTileIdBlock;

/* Copy a horizontal run of tile ids into one of the game's 32x32 BG tile-id
 * maps (the toolkit's iBGTileIdBlocks array). `layer` picks the map block,
 * `row` the row, `startColumn` the starting column. Columns wrap at 32, so a
 * run longer than a row continues on the same row from its left edge. Always
 * writes at least one tile, matching the original's do-while (a non-positive
 * count decrements once and stops). */
BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u16 *src, s32 count) {
    BgTileIdBlock *blocks = (BgTileIdBlock *)eToolkit.iBGTileIdBlocks_Ptr;
    u16 *dst = blocks[layer].tileIds[row];

    u32 column = startColumn & BG_MAP_COLUMN_MASK;
    do {
        dst[column] = *src++;
        column = (column + 1) & BG_MAP_COLUMN_MASK;
        count--;
    } while (count > 0);

    BgRowWrite out;
    out.endColumn = column;
    out.columnMask = BG_MAP_COLUMN_MASK;
    out.layerOffset = layer << 11;
    out.srcEnd = (uintptr_t)src;
    out.remaining = count;
    return out;
}

/* Thin adapter: reads the guest inputs (start column, row, tile-id block,
 * source tile ids, count), makes one typed call, and writes back the block's
 * byte offset and the end of the source run. */
Next bg_writeTileIdRow_80018E0(void) {
    BgRowWrite out = bg_write_tile_row(R0, R1, R2, G(u16, R3), (s32)R4);
    R2 = out.layerOffset;
    R3 = out.srcEnd;
    RETURN_TO_CALLER();
}

/* ── fillOamTileStripes_8001930 ── */
/* Writes two rows of OAM tile-pair halfwords. The top row starts at dest and the
 * bottom row sits one row stride below it. Tile numbers count up from
 * tile | palette << 12 and wrap at 16 bits. The column counter is not reset
 * between row passes (as in the original), so after the first row each extra
 * pass writes only one group. The row loop repeats while the pre-decrement
 * row count is < 1 (signed), so a zero or negative count keeps writing. */
void fill_oam_tile_stripes(u16 *dest, u32 tile, u32 palette, u32 pairs, u32 rows) {
    /* Each column is a 2x2 block of consecutive tiles: a pair on top, a pair below. */
    enum {
        TOP_LEFT,
        TOP_RIGHT,
        BOTTOM_LEFT,
        BOTTOM_RIGHT,
        TILES_PER_COLUMN,
        HALFWORDS_PER_COLUMN = 2,
        BYTES_PER_COLUMN = 4
    };
    u16 value = tile | (palette << 12);
    s32 stride = pairs << 2; /* byte offset from top row to bottom row */
    u32 covered = 0;         /* bytes written so far; not reset between row passes */
    bool more_rows;

    do {
        do {
            u16 *bottom = dest + (stride >> 1); /* byte stride as a halfword count */

            dest[0] = value + TOP_LEFT;
            dest[1] = value + TOP_RIGHT;
            bottom[0] = value + BOTTOM_LEFT;
            bottom[1] = value + BOTTOM_RIGHT;
            value += TILES_PER_COLUMN;
            dest += HALFWORDS_PER_COLUMN;
            covered += BYTES_PER_COLUMN;
        } while ((s32)covered < stride);

        more_rows = ((s32)rows < 1);
        rows -= 1;
    } while (more_rows);
}

/* fillOamTileStripes_8001930(r0 = tile, r1 = palette, r2 = pairs, r3 = rows, r4 = dest).
 * The original restores r4 (and r5-r7) from the stack before returning, so r4 is
 * unchanged on return and is not written back. */
Next fillOamTileStripes_8001930(void) {
    fill_oam_tile_stripes(G(u16, R4), R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── SetBGScrollCallbacks ── */
void set_interrupt_callback(u32 interrupt_idx, u32 callback);

/* Interrupt index of HBlank in the interrupt dispatch table, and the two
 * addresses that hooking it hands back to the caller. */
enum { IRQ_SLOT_HBLANK = 4, HBLANK_DISPATCH_SLOT_ADDRESS = 0x3000E70, INTERRUPT_MASTER_ENABLE_ADDRESS = 0x4000208 };

/* Registers the BG scroll callbacks and hooks the HBlank interrupt.
 * If callback0 is zero, nothing is stored or installed, and the HBlank argument
 * and the two extra arguments come back unchanged.
 * Otherwise the first two results are the addresses of the HBlank dispatch slot
 * and of the interrupt master enable register. */

BGScrollResult set_bg_scroll_callbacks(u32 callback0, u32 callback1, u32 hblank_callback, u32 extra_in_a,
                                       u32 extra_in_b) {
    BGScrollResult result = {hblank_callback, extra_in_a, extra_in_b};

    if (callback0 == 0) {
        return result;
    }

    eBGScrollCallbacks.Callback0 = callback0;
    eBGScrollCallbacks.Callback1 = callback1;
    eBGScrollCallbacks.HBlankCallback = hblank_callback;

    set_interrupt_callback(IRQ_SLOT_HBLANK, hblank_callback);
    result.previous_handler = HBLANK_DISPATCH_SLOT_ADDRESS;
    result.extra_a = INTERRUPT_MASTER_ENABLE_ADDRESS;
    return result;
}

Next SetBGScrollCallbacks(void) {
    BGScrollResult regs = set_bg_scroll_callbacks(R0, R1, R2, R3, R4);
    R2 = regs.previous_handler;
    R3 = regs.extra_a;
    R4 = regs.extra_b;
    RETURN_TO_CALLER();
}

/* ── SetDummyBGScrollCallbacks ── */
void set_interrupt_callback(u32 interrupt_idx, u32 callback) __attribute__((weak));

enum { HBLANK_INTERRUPT_SLOT = 4 };

void set_interrupt_callback(u32 interrupt_idx, u32 callback);
/* generated wrapper: SetInterruptCallback calls its typed function set_interrupt_callback directly (C values, no guest registers) */
static inline void call_install_hblank_interrupt(u32 interrupt_idx, u32 callback) {
    set_interrupt_callback(interrupt_idx, callback);
}

/* Disable BG scrolling and install the dummy HBlank handler. */
u32 install_dummy_bg_scroll_callbacks(void) {
    u32 empty_scroll_handler = A_nullsub_39 + 1;
    u32 empty_hblank_handler = A_nullsub_38 + 1;

    eBGScrollCallbacks.Callback0 = empty_scroll_handler;
    eBGScrollCallbacks.Callback1 = empty_scroll_handler;
    eBGScrollCallbacks.HBlankCallback = empty_hblank_handler;

    if (set_interrupt_callback) {
        set_interrupt_callback(HBLANK_INTERRUPT_SLOT, empty_hblank_handler);
    } else {
        call_install_hblank_interrupt(HBLANK_INTERRUPT_SLOT, empty_hblank_handler);
    }

    return empty_hblank_handler;
}

Next SetDummyBGScrollCallbacks(void) {
    install_dummy_bg_scroll_callbacks();
    RETURN_TO_CALLER();
}

/* ── CallBGScrollCallback0 ── */
void nullsub_39_impl(void);

/* Runs the first callback that the map's loader registered. Every map registers the empty one. */
static void invoke_bg_scroll_callback0(void) {
    switch (eBGScrollCallbacks.Callback0) {
    case A_nullsub_39 + 1:
        nullsub_39_impl();
        break;
    default: /* no map registers anything else */
        break;
    }
}

Next CallBGScrollCallback0(void) {
    invoke_bg_scroll_callback0();
    RETURN_TO_CALLER();
}

/* ── CallBGScrollCallback1 ── */
void scroll_bg3_up(void);
void scroll_bg3_diagonal_3to2(void);
void scroll_background_slowly_right(void);
void bg3_fast_left_scroll(void);
void bg1_diagonal_3to2_scroll_step(void);

/* Runs the callback that moves the map's background, as the map's loader registered it. */
static void invoke_bg_scroll_callback1(void) {
    switch (eBGScrollCallbacks.Callback1) {
    case A_BGScrollCB_BG3Diagonal3to2Scroll + 1:
        scroll_bg3_diagonal_3to2();
        break;
    case A_BGScrollCB_BG1Diagonal3to2Scroll + 1:
        bg1_diagonal_3to2_scroll_step();
        break;
    case A_BGScrollCB_BG3FastLeftScroll + 1:
        bg3_fast_left_scroll();
        break;
    case A_BGScrollCB_BG3SlowRightScroll + 1:
        scroll_background_slowly_right();
        break;
    case A_BGScrollCB_BG3UpScroll + 1:
        scroll_bg3_up();
        break;
    default: /* nullsub_36 and nullsub_39: the background stands still */
        break;
    }
}

Next CallBGScrollCallback1(void) {
    invoke_bg_scroll_callback1();
    RETURN_TO_CALLER();
}

/* ── nullsub_35 ── */
/* Empty stub: does nothing. */
static void do_nothing_nullsub_35(void) {
}

/* nullsub_35() */
Next nullsub_35(void) {
    do_nothing_nullsub_35();
    RETURN_TO_CALLER();
}

/* ── nullsub_36 ── */
/* nullsub_36 is an empty stub: the original just returns to the caller without
 * touching any register or memory. It is kept so call sites still link. */
static void nullsub_36_body(void) {
}

Next nullsub_36(void) {
    nullsub_36_body();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1Diagonal3to2Scroll ── */
/* Per-frame steps of the BG1 diagonal scroll: the X counter moves by
 * BG1_DIAGONAL_X_STEP and the Y counter by BG1_DIAGONAL_Y_STEP. */
enum {
    BG1_DIAGONAL_X_STEP = 8,
    BG1_DIAGONAL_Y_STEP = 4,
};

/* Step the BG1 diagonal scroll: X offset and Y scroll each move by one step
 * per frame, and both shared counters are stored back to the counter block.
 * Pixel offsets are the counters divided by 16. The toolkit is always the
 * global eToolkit. */
void bg1_diagonal_3to2_scroll_step(void) {

    u32 x_counter = eBGScrollCBCounters.Counter0 - BG1_DIAGONAL_X_STEP;
    eBGScrollCBCounters.Counter0 = x_counter;

    u32 y_counter = eBGScrollCBCounters.ScrollAccumulatorY - BG1_DIAGONAL_Y_STEP;
    eBGScrollCBCounters.ScrollAccumulatorY = y_counter;

    /* Push the new scroll offsets into the render info block. */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG1ScrollX = x_counter >> 4;
    render_info->BG1ScrollY = y_counter >> 4;
}

/* BGScrollCB_BG1Diagonal3to2Scroll: no inputs or outputs. */
Next BGScrollCB_BG1Diagonal3to2Scroll(void) {
    bg1_diagonal_3to2_scroll_step();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3Diagonal3to2Scroll ── */
/* Per-frame step of the BG3 diagonal scroll counters, in subpixels:
 * counter 0 drives the BG2 X scroll and counter 1 drives the BG3 Y scroll. */
enum {
    BG3_DIAG_COUNTER0_STEP = 8,
    BG3_DIAG_COUNTER1_STEP = 4,
};

/* Advance the BG3 diagonal scroll counters by one step: counter 0 moves 8 units
 * per frame (BG2 X) and counter 1 moves 4 units (BG3 Y). Both scroll values are
 * the counters divided by 16 and written to the render info block. */
void scroll_bg3_diagonal_3to2(void) {

    u32 scroll_x = eBGScrollCBCounters.Counter0 - BG3_DIAG_COUNTER0_STEP;
    eBGScrollCBCounters.Counter0 = scroll_x;

    u32 scroll_y = eBGScrollCBCounters.ScrollAccumulatorY - BG3_DIAG_COUNTER1_STEP;
    eBGScrollCBCounters.ScrollAccumulatorY = scroll_y;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    render_info->BG2ScrollX = scroll_x >> 4;
    render_info->BG3ScrollY = scroll_y >> 4;
}

/* BGScrollCB_BG3Diagonal3to2Scroll: works on the toolkit at A_eToolkit, no outputs */
Next BGScrollCB_BG3Diagonal3to2Scroll(void) {
    scroll_bg3_diagonal_3to2();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1UpScroll ── */
enum { BG1_UP_SCROLL_STEP = 4 };

/* Scroll BG1 upward by a quarter pixel per update. */
static void scroll_bg1_up(void) {
    u32 counter = (eBGScrollCBCounters.Counter0 -= BG1_UP_SCROLL_STEP);
    eToolkit.RenderInfoPtr->BG1ScrollY = counter >> 4;
}

Next BGScrollCB_BG1UpScroll(void) {
    scroll_bg1_up();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3UpScroll ── */
enum { BG3_UP_SCROLL_STEP = 4 };

/* Advance the BG3 scroll counter and apply the vertical scroll offset. */
void scroll_bg3_up(void) {
    u32 counter = eBGScrollCBCounters.Counter0 - BG3_UP_SCROLL_STEP;
    eBGScrollCBCounters.Counter0 = counter;
    eToolkit.RenderInfoPtr->BG3ScrollY = counter >> 4;
}

/* BGScrollCB_BG3UpScroll(r10 = toolkit) -> no register outputs */
Next BGScrollCB_BG3UpScroll(void) {
    scroll_bg3_up();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1DownScroll ── */
enum { BG1_SCROLL_STEP = 4, BG1_SCROLL_FRACTION_BITS = 4 };

/* Scroll BG1 down one pixel every four calls. */
static void scroll_bg1_down(void) {
    u32 counter = (eBGScrollCBCounters.Counter0 += BG1_SCROLL_STEP);
    eToolkit.RenderInfoPtr->BG1ScrollY = counter >> BG1_SCROLL_FRACTION_BITS;
}

Next BGScrollCB_BG1DownScroll(void) {
    scroll_bg1_down();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3DownScroll ── */
enum { BG3_SCROLL_STEP = 4 };

/* Scroll BG3 downward one pixel every four frames. */
static void scroll_bg3_down(void) {
    u32 counter = (eBGScrollCBCounters.Counter0 += BG3_SCROLL_STEP);
    eToolkit.RenderInfoPtr->BG3ScrollY = counter >> 4;
}

Next BGScrollCB_BG3DownScroll(void) {
    scroll_bg3_down();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1SlowRightScroll ── */
/* Scroll BG1 to the right by one pixel every 16 frames. */
static void scroll_bg1_slow_right(void) {
    u32 frame_count = ++eBGScrollCBCounters.Counter0;
    eToolkit.RenderInfoPtr->BG1ScrollX = frame_count >> 4;
}

Next BGScrollCB_BG1SlowRightScroll(void) {
    scroll_bg1_slow_right();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3SlowRightScroll ── */
/* Scroll BG2 to the right by one pixel every 16 frames. */
void scroll_background_slowly_right(void) {
    u32 counter = ++eBGScrollCBCounters.Counter0;
    eToolkit.RenderInfoPtr->BG2ScrollX = counter >> 4;
}

Next BGScrollCB_BG3SlowRightScroll(void) {
    scroll_background_slowly_right();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1FastLeftScroll ── */
enum { BG1_FAST_LEFT_SCROLL_STEP = 8 };

/* Scroll BG1 left by half a pixel per frame. */
static void scroll_bg1_fast_left(void) {
    u32 counter = eBGScrollCBCounters.Counter0 -= BG1_FAST_LEFT_SCROLL_STEP;
    eToolkit.RenderInfoPtr->BG1ScrollX = counter >> 4;
}

Next BGScrollCB_BG1FastLeftScroll(void) {
    scroll_bg1_fast_left();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG3FastLeftScroll ── */
enum { BG3_FAST_LEFT_SCROLL_STEP = 8 };

/* Scroll left by half a pixel each frame. */
void bg3_fast_left_scroll(void) {
    u32 counter = eBGScrollCBCounters.Counter0;
    counter -= BG3_FAST_LEFT_SCROLL_STEP;
    eBGScrollCBCounters.Counter0 = counter;

    eToolkit.RenderInfoPtr->BG2ScrollX = counter >> 4;
}

Next BGScrollCB_BG3FastLeftScroll(void) {
    bg3_fast_left_scroll();
    RETURN_TO_CALLER();
}

/* ── BGScrollCB_BG1AccelToVeryFastDownScroll ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(void);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags();
}

/* BG1 accelerating scroll: while battle state bit 0x10 is set, the per-frame scroll
 * step (16.16 fixed point) drops by 1.0 px per frame, clamped at -4.0 px.
 * The step is subtracted from BG1's vertical scroll, so the background moves down faster. */
#define BG_SCROLL_ACCEL_STEP    (1 << 10)    /* 1/64 px added per frame */
#define BG_SCROLL_MAX_STEP      (-(4 << 16)) /* -4.0 px, the fastest allowed step */
#define BATTLE_STATE_BIT_SCROLL 0x10

static void bg1_accel_to_very_fast_down_scroll(void) {
    /* Only accelerate while the battle state has the scroll bit set. */
    if ((call_battle_getStateUnk5c_800139A() & BATTLE_STATE_BIT_SCROLL) == 0) {
        return;
    }

    /* Step the counter toward the fast-scroll limit. */
    s32 step = eBGScrollCBCounters.Counter0;
    step = step - BG_SCROLL_ACCEL_STEP;
    if (step < BG_SCROLL_MAX_STEP) {
        step = BG_SCROLL_MAX_STEP;
    }
    eBGScrollCBCounters.Counter0 = step;

    /* Apply the integer part of the step to BG1's vertical scroll (16-bit wrap). */
    s32 pixels = step >> 16;
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    u16 scrollY = renderInfo->BG1ScrollY;
    renderInfo->BG1ScrollY = scrollY - pixels;
}

Next BGScrollCB_BG1AccelToVeryFastDownScroll(void) {
    bg1_accel_to_very_fast_down_scroll();
    RETURN_TO_CALLER();
}

/* ── nullsub_39 ── */
/* nullsub_39 does nothing and just returns to the caller. */
void nullsub_39_impl(void) {
}

Next nullsub_39(void) {
    nullsub_39_impl();
    RETURN_TO_CALLER();
}

/* ── zeroFill_e20094C0 ── */
/* Size of the eGFX animation state table in bytes (0x1B0). */
enum { EGFX_ANIM_STATES_BYTES = 0x1B0 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_e20094C0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clear the eGFX animation state table by zero-filling it word by word. */
void clear_egfx_anim_states(void) {
    call_ZeroFillByWord_zeroFill_e20094C0(A_eGFXAnimStates, EGFX_ANIM_STATES_BYTES);
}

/* zeroFill_e20094C0: no inputs or outputs; clears the eGFX animation state table. */
Next zeroFill_e20094C0(void) {
    clear_egfx_anim_states();
    RETURN_TO_CALLER();
}

/* ── getWordFromTable8001AB8_8001B0C ── */
/* Table lookup: returns the word-sized entry at `index` in the table at off_8001AB8. */
static u32 lookup_table_entry(u32 index) {
    return (uintptr_t)off_8001AB8[index];
}

/* getWordFromTable8001AB8_8001B0C(r0 = index) -> r0 = table[index] */
Next getWordFromTable8001AB8_8001B0C(void) {
    R0 = lookup_table_entry(R0);
    RETURN_TO_CALLER();
}
