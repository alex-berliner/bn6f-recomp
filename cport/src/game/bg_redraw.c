/*
 * bg_redraw.c — full redraw of the 32x32 BG tile-id window from the map's
 * decompressed tilemap (bn6f asm03_0.s, 0x08030808-0x08030902).
 *
 * The BG tile-id blocks hold a 32x32 window on the map (bg_scroll.c keeps
 * it up to date as the camera scrolls). Two full-redraw paths live here:
 *
 *   - redrawBGTileIdsWindowCellByCell_8030808 redraws the window cell by cell: it moves the window
 *     origin (eMapTilesState200be70 +4/+6) to the camera's tile, then for
 *     each window cell asks getMapCellTileIds_80305E4 for the map cell's
 *     two tile ids and hands them to the map's put-tile-ids callback
 *     (+0x18).
 *
 *   - redrawBGTileMapWholeWindow_803086C is the maps' redraw callback (+0x20 in every callback
 *     table): it redraws the same window straight from the tilemap, one
 *     layer at a time through copyTilemapLayerRowsToWindow_8030892 — each on-map row is copied by
 *     bg_writeTileIdRow_80018E0, each off-map row is filled with tile 0 by
 *     fill_background_rect. Only the row (map y) is bounds-checked.
 */
#include "game.h"
#include "runtime.h"

/* ── copyTilemapLayerRowsToWindow_8030892 ── */
BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u16 *src, s32 count);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

enum {
    WINDOW_TILES = 32,  /* the BG tile-id blocks are 32x32 */
    WINDOW_HALF_X = 15, /* cells from the camera cell to the window's left edge */
    WINDOW_HALF_Y = 10  /* cells from the camera cell to the window's top edge */
};

/* Copy one tilemap layer's rows into the window: the 32 rows the window shows when its origin is camera tile
 * (window_x, window_y). Rows off the map are filled with tile 0. Only the row is checked, not the column. */
void copy_layer_rows(u32 layer_data, u32 layer, u32 map_width, u32 map_height, u32 window_x, u32 window_y) {
    u16 *tile_ids = (u16 *)(uintptr_t)layer_data;
    s32 map_x = window_x - WINDOW_HALF_X + (map_width >> 1);

    for (u32 row = 0; row < WINDOW_TILES; row++) {
        s32 map_y = window_y + row - WINDOW_HALF_Y + (map_height >> 1);
        u32 window_row = (window_y + row) & (WINDOW_TILES - 1);

        if (map_y < 0 || map_y >= (s32)map_height) {
            fill_background_rect(0, window_row, layer, 0, WINDOW_TILES, 1);
        } else {
            bg_write_tile_row(window_x & (WINDOW_TILES - 1), window_row, layer, &tile_ids[map_x + map_width * map_y],
                              WINDOW_TILES);
        }
    }
}

/* copyTilemapLayerRowsToWindow_8030892(r0 = layer data, r1 = layer, r2 = map width, r3 = map height,
 * r8 = window x, r9 = window y) */
Next copyTilemapLayerRowsToWindow_8030892(void) {
    copy_layer_rows(R0, R1, R2, R3, R8, R9);
    RETURN_TO_CALLER();
}
