/*
 * asm27.c: readable functions of bn6f asm27.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── cutscene_loadInitGraphics_80946C4 ── */
CopyListResult process_copy_list(u32 entry, u32 r1, u32 r3);

/* Load the cutscene's startup graphics: decompress or copy every block listed in
 * initRefs_80946D4 (three compressed blocks, the first of which goes to VRAM,
 * and one plain copy). The two incoming values are handed to the copy-list
 * loader, whose result carries what its last entry leaves behind. */
static CopyListResult load_init_graphics_80946C4(u32 incoming_first, u32 incoming_second) {
    return process_copy_list(A_initRefs_80946D4, incoming_first, incoming_second);
}

/* cutscene_loadInitGraphics_80946C4() -> nz (always zero) */
Next cutscene_loadInitGraphics_80946C4(void) {
    CopyListResult copy = load_init_graphics_80946C4(R1, R3);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_restoreTilemapFromSnapshot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void blit_tilemap_block_and_redraw(u32 block);
/* generated wrapper: ow_blitTilemapBlockAndRedraw calls its typed function blit_tilemap_block_and_redraw directly (C values, no guest registers) */
static inline void call_ow_blitTilemapBlockAndRedraw(u32 block) {
    blit_tilemap_block_and_redraw(block);
}

/* Restore the overworld tilemap from its saved snapshot block and redraw it.
 * Always returns 0; callers see the Z flag set from that result. */
static u32 restore_tilemap_from_snapshot(void) {
    call_ow_blitTilemapBlockAndRedraw(A_unk_2025404);
    return 0;
}

/* ow_restoreTilemapFromSnapshot() -> r0 = 0, flags NZ of r0 */
Next ow_restoreTilemapFromSnapshot(void) {
    R0 = restore_tilemap_from_snapshot();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_refreshMapTilemap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void blit_tilemap_block_and_redraw(u32 block);
/* generated wrapper: ow_blitTilemapBlockAndRedraw calls its typed function blit_tilemap_block_and_redraw directly (C values, no guest registers) */
static inline void call_ow_blitTilemapBlockAndRedraw_ow_refreshMapTilemap(u32 block) {
    blit_tilemap_block_and_redraw(block);
}

/* ow_refreshMapTilemap (0x08094714): redraw the overworld map tilemap.
 * Calls ow_blitTilemapBlockAndRedraw on eOverworldMapTilemap and returns 0.
 * The callee's r1, r2, r3, r8, r9, r12, C and V are left as the callee set them,
 * since the Thumb MOVS of 0 only updates N and Z. */
static void refresh_overworld_map_tilemap(void) {
    call_ow_blitTilemapBlockAndRedraw_ow_refreshMapTilemap(A_eOverworldMapTilemap);
}

/* ow_refreshMapTilemap: returns r0 = 0; Z set, N clear. */
Next ow_refreshMapTilemap(void) {
    refresh_overworld_map_tilemap();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_clearAndRedrawTilemap ── */
void zero_fill_by_word(u32 dest, u32 size);
void blit_tilemap_block_and_redraw(u32 block);

enum {
    OVERWORLD_TILEMAP_BYTES = 0x1000
};

/* Clear the overworld tilemap buffer, then redraw it from the tilemap block.
 * Always returns 0. */
static u32 clear_and_redraw_overworld_tilemap(void) {
    zero_fill_by_word(A_eOverworldMapTilemap, OVERWORLD_TILEMAP_BYTES);
    blit_tilemap_block_and_redraw(A_eOverworldMapTilemap);
    return 0;
}

/* ow_clearAndRedrawTilemap(void) -> r0 = 0, flags N/Z from r0 */
Next ow_clearAndRedrawTilemap(void) {
    /* what the zero fill leaves behind: its size argument and clear C/V */
    SET_FLAGS_ADD(0, 0);
    R0 = clear_and_redraw_overworld_tilemap();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_blitTilemapBlockAndRedraw ── */
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

void redraw_tilemap_at_camera_preserving(void);
/* generated wrapper: ow_redrawTilemapAtCamera calls its typed function redraw_tilemap_at_camera_preserving directly (C values, no guest registers) */
static inline void call_ow_redrawTilemapAtCamera(void) {
    redraw_tilemap_at_camera_preserving();
}

/* A 34-row block of tilemap entries. Source rows are packed, 0x64 apart. */
enum {
    BLOCK_ROWS       = 0x22,
    BLOCK_ROW_SIZE   = 0x64,  /* source row pitch, also the count given to CopyHalfwords */
    BLOCK_DEST_ROW   = 0x2B,  /* map row where the block starts */
    BLOCK_DEST_X_OFF = 0x42,  /* byte offset of the starting column (0x21 tiles) */
    TILE_ENTRY_SIZE  = 2      /* bytes per tilemap entry */
};

/* Paste a tilemap block into the current overworld map, then redraw the
 * visible tiles at the camera position. */
void blit_tilemap_block_and_redraw(u32 block) {
    Rec_blit_tilemap_block_and_redraw_map_header *map_header = (Rec_blit_tilemap_block_and_redraw_map_header *)eMapTilesState200be70.TilemapPtr;
    u32 tilemap = (uintptr_t)map_header + map_header->unk_08;
    u32 map_row_size = eMapTilesState200be70.MapWidth * TILE_ENTRY_SIZE;   /* map width is in tiles */
    u32 dest = tilemap + BLOCK_DEST_X_OFF + BLOCK_DEST_ROW * map_row_size;

    for (s32 row = 0; row < BLOCK_ROWS; row++) {
        copy_halfwords_CopyHalfwords(block + row * BLOCK_ROW_SIZE,
                                     dest + row * map_row_size,
                                     BLOCK_ROW_SIZE);
    }

    call_ow_redrawTilemapAtCamera();
}

/* ow_blitTilemapBlockAndRedraw(r0 = source block); the other outputs are left by the last copy and the redraw */
Next ow_blitTilemapBlockAndRedraw(void) {
    u32 block = R0;
    R2 = BLOCK_ROW_SIZE;   /* the size the last copy leaves behind, seen by the redraw */
    blit_tilemap_block_and_redraw(block);
    RETURN_TO_CALLER();
}
