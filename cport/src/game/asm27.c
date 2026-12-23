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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Decompress and copy the graphics/data blocks listed in initRefs_80946D4:
 * three compressed blocks (the first goes to VRAM at 0x600C000) and one
 * further entry. Returns 0; callers see the Z flag set from that value.
 * r1-r3 are left as decompAndCopyData leaves them. */
static u32 load_init_graphics_80946C4(void) {
    call_decompAndCopyData(A_initRefs_80946D4);
    return 0;
}

/* cutscene_loadInitGraphics_80946C4() -> nz (always zero) */
Next cutscene_loadInitGraphics_80946C4(void) {
    R0 = load_init_graphics_80946C4();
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_ZeroFillByWord_result_ow_clearAndRedrawTilemap;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_ow_clearAndRedrawTilemap call_ZeroFillByWord_ow_clearAndRedrawTilemap(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_ow_clearAndRedrawTilemap){ R3 };
}

void blit_tilemap_block_and_redraw(u32 block);
/* generated wrapper: ow_blitTilemapBlockAndRedraw calls its typed function blit_tilemap_block_and_redraw directly (C values, no guest registers) */
static inline void call_ow_blitTilemapBlockAndRedraw_ow_clearAndRedrawTilemap(u32 block) {
    blit_tilemap_block_and_redraw(block);
}

/* Clear the overworld tilemap buffer (0x1000 bytes), then redraw it from the tilemap block.
 * Always returns 0 (the original's final `mov r0, #0`). */
static u32 clear_and_redraw_overworld_tilemap(void) {
    call_ZeroFillByWord_ow_clearAndRedrawTilemap(A_eOverworldMapTilemap, 0x1000);
    call_ow_blitTilemapBlockAndRedraw_ow_clearAndRedrawTilemap(A_eOverworldMapTilemap);
    return 0;
}

/* ow_clearAndRedrawTilemap(void) -> r0 = 0, flags N/Z from r0 */
Next ow_clearAndRedrawTilemap(void) {
    R0 = clear_and_redraw_overworld_tilemap();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_blitTilemapBlockAndRedraw ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_CopyHalfwords_result;
/* register form: generated wrapper: CopyHalfwords has no typed C interface yet */
static inline call_CopyHalfwords_result call_CopyHalfwords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyHalfwords);
    return (call_CopyHalfwords_result){ R3 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r12; bool c, v; } call_ow_redrawTilemapAtCamera_result;
/* register form: generated wrapper: ow_redrawTilemapAtCamera has no typed C interface yet */
static inline call_ow_redrawTilemapAtCamera_result call_ow_redrawTilemapAtCamera(void) {
    GUEST_CALL(ow_redrawTilemapAtCamera);
    return (call_ow_redrawTilemapAtCamera_result){ R1, R2, R3, R8, R9, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* A 34-row block of tilemap entries. Source rows are packed, 0x64 apart. */
#define BLOCK_ROWS        0x22
#define BLOCK_ROW_SIZE    0x64   /* source row pitch, also the count given to CopyHalfwords */
#define BLOCK_DEST_ROW    0x2B   /* map row where the block starts */
#define BLOCK_DEST_X_OFF  0x42   /* byte offset of the starting column (0x21 tiles) */

/* Paste a tilemap block into the current overworld map, then redraw the
 * visible tiles at the camera position. */
void blit_tilemap_block_and_redraw(u32 block) {
    Rec_blit_tilemap_block_and_redraw_map_header *map_header = G(Rec_blit_tilemap_block_and_redraw_map_header, eMapTilesState200be70.UnkCallback0C);
    u32 tilemap = (u32)(uintptr_t)map_header + map_header->unk_08;
    u32 map_row_size = (u32)eMapTilesState200be70.MapWidth * 2;   /* map width in tiles, 2 bytes each */
    u32 dest = tilemap + BLOCK_DEST_X_OFF + BLOCK_DEST_ROW * map_row_size;

    for (s32 row = 0; row < BLOCK_ROWS; row++) {
        call_CopyHalfwords(block + row * BLOCK_ROW_SIZE,
                           dest + row * map_row_size,
                           BLOCK_ROW_SIZE);
    }

    call_ow_redrawTilemapAtCamera();
}

/* ow_blitTilemapBlockAndRedraw(r0 = source block); the other outputs are left by the redraw */
Next ow_blitTilemapBlockAndRedraw(void) {
    blit_tilemap_block_and_redraw(R0);
    RETURN_TO_CALLER();
}
