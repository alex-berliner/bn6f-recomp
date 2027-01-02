/*
 * bg_scroll.c — the overworld BG tile map follows the camera (bn6f asm03_0.s).
 *
 * A map's tile ids live in a decompressed tilemap with two layers (u16
 * entries, MapWidth per row, each layer found through a table at +4 / +8).
 * The BG tile-id blocks hold a 32x32 window of it, wrapping like a GBA BG
 * map. Every frame scrollBGTileMapToCamera_8030580 compares the camera's tile position with the
 * one the window was last drawn for (eMapTilesState200be70 +4/+6) and draws
 * the columns, then the rows, that scrolled into view, one entry at a time
 * through the map's put-tile-ids callback (+0x18). A jump of 5 tiles or more
 * redraws the whole window through the redraw callback (+0x20) instead.
 *
 * Every map's callback table (bn6f data/SpritePointersList.s) holds the same
 * functions there, setBGTileIdsBlocks1And2_8030628 and
 * redrawBGTileMapWholeWindow_803086C, so they are called directly here.
 *
 * Written by Claude through the convert workflow (tools/wf).
 */
#include "game.h"
#include "runtime.h"

/* ── scrollBGTileMapToCamera_8030580 ── */
void draw_left_columns(MapTilesState200be70 *map, s32 x, s32 y, s32 count);
void draw_right_columns(MapTilesState200be70 *map, s32 x, s32 y, s32 count);
void draw_top_rows(MapTilesState200be70 *map, s32 x, s32 y, s32 count);
void draw_bottom_rows(MapTilesState200be70 *map, s32 x, s32 y, s32 count);

enum { PIXELS_TO_TILES_SHIFT = 3 };

/* Bring the BG window up to date with the camera: columns first, then rows. */
static void scroll_window_to_camera(MapTilesState200be70 *map) {
    const Camera *camera = eToolkit.CameraPtr;
    s32 x = (s16)camera->ScrollX >> PIXELS_TO_TILES_SHIFT;
    s32 y = (s16)camera->CameraYInt >> PIXELS_TO_TILES_SHIFT;

    s32 window_x = (s16)map->CameraTileX;
    if (x < window_x) {
        draw_left_columns(map, x, y, window_x - x);
    } else if (x > window_x) {
        draw_right_columns(map, x, y, x - window_x);
    }

    s32 window_y = (s16)map->CameraTileY;
    if (y < window_y) {
        draw_top_rows(map, x, y, window_y - y);
    } else if (y > window_y) {
        draw_bottom_rows(map, x, y, y - window_y);
    }
}

Next scrollBGTileMapToCamera_8030580(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12; /* the window redraw leaves its position in them */
    scroll_window_to_camera(&eMapTilesState200be70);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── drawBGTileMapLeftColumns_803066E ── */
SetBGTileIdsResult set_bg_tile_ids_blocks_1_and_2(u32 tileId1, u32 tileId2, u32 col, u32 row);
void redraw_whole_window(u32 window_x, u32 window_y, MapTilesState200be70 *map_state);

enum {
    WINDOW_TILES = 32, /* the BG tile-id blocks are 32x32 */
    SCREEN_COLUMNS = 30,
    SCREEN_ROWS = 20,
    SCREEN_HALF_COLUMNS = SCREEN_COLUMNS / 2,
    SCREEN_HALF_ROWS = SCREEN_ROWS / 2,
    REDRAW_DISTANCE = 5 /* the camera jumped this many tiles: redraw everything */
};

typedef struct {
    u32 first, second;
} MapCellTiles; /* a map cell's ids in the tilemap's two layers */

/* The tile ids of map cell (x, y); off the map, those of cell (0, 0). */
static MapCellTiles tile_ids_at(const MapTilesState200be70 *map, s32 x, s32 y) {
    if (x < 0 || x >= map->MapWidth || y < 0 || y >= map->MapHeight) {
        x = y = 0;
    }
    const TilemapHeader *tilemap = map->TilemapPtr;
    const u16 *first = (const u16 *)((const u8 *)tilemap + tilemap->FirstLayerOffset);
    const u16 *second = (const u16 *)((const u8 *)tilemap + tilemap->SecondLayerOffset);
    u32 cell = x + y * map->MapWidth;
    return (MapCellTiles){first[cell], second[cell]};
}

/* Which entries a scroll in one direction brings into view. Positions are
 * camera tiles (pixels >> 3). Along an edge, camera tile (cx, cy) shows map
 * cell (cx + map_dx + MapWidth/2, cy + map_dy + MapHeight/2) in window entry
 * ((cx + window_dx) & 31, (cy + window_dy) & 31). */
typedef struct {
    bool column;    /* a column (the camera moved sideways) or a row (up or down) */
    s32 next_strip; /* where the next strip is when several scrolled into view */
    s32 map_dx, map_dy;
    s32 window_dx, window_dy;
} EdgeShape;

/* (The original adds -32 for the left and top edges: the same window entries.) */
static const EdgeShape EDGE_SHAPES[] = {
    [SCROLL_EDGE_LEFT] =
        {.column = true, .next_strip = +1, .map_dx = -SCREEN_HALF_COLUMNS, .map_dy = -SCREEN_HALF_ROWS, .window_dx = 0},
    [SCROLL_EDGE_RIGHT] = {.column = true,
                           .next_strip = -1,
                           .map_dx = +SCREEN_HALF_COLUMNS,
                           .map_dy = -SCREEN_HALF_ROWS,
                           .window_dx = SCREEN_COLUMNS},
    [SCROLL_EDGE_TOP] = {.column = false,
                         .next_strip = +1,
                         .map_dx = -SCREEN_HALF_COLUMNS,
                         .map_dy = -SCREEN_HALF_ROWS,
                         .window_dy = 0},
    [SCROLL_EDGE_BOTTOM] = {.column = false,
                            .next_strip = -1,
                            .map_dx = -SCREEN_HALF_COLUMNS,
                            .map_dy = +SCREEN_HALF_ROWS,
                            .window_dy = SCREEN_ROWS},
};

/* The camera moved `count` tiles toward `edge` and is now at camera tile (x, y):
 * draw the strips that scrolled into view (at least one, as the original), or
 * redraw the whole window when it moved REDRAW_DISTANCE tiles or more. */
void draw_edge(MapTilesState200be70 *map, s32 x, s32 y, s32 count, ScrollEdge edge) {
    const EdgeShape *shape = &EDGE_SHAPES[edge];

    if (shape->column) {
        map->CameraTileX = x;
    } else {
        map->CameraTileY = y;
    }

    if (count >= REDRAW_DISTANCE) {
        redraw_whole_window(x, y, map);
        return;
    }

    do {
        for (s32 i = 0; i < WINDOW_TILES; i++) {
            s32 cx = shape->column ? x : x + i;
            s32 cy = shape->column ? y + i : y;
            MapCellTiles ids =
                tile_ids_at(map, cx + shape->map_dx + (map->MapWidth >> 1), cy + shape->map_dy + (map->MapHeight >> 1));
            set_bg_tile_ids_blocks_1_and_2(ids.first, ids.second, (cx + shape->window_dx) % (u32)WINDOW_TILES,
                                           (cy + shape->window_dy) % (u32)WINDOW_TILES);
        }
        if (shape->column) {
            x += shape->next_strip;
        } else {
            y += shape->next_strip;
        }
    } while (--count > 0);
}

/* The camera moved left `count` tiles: draw the columns that came into view. */
void draw_left_columns(MapTilesState200be70 *map, s32 x, s32 y, s32 count) {
    draw_edge(map, x, y, count, SCROLL_EDGE_LEFT);
}

/* drawBGTileMapLeftColumns_803066E(r0 = camera tile x, r1 = camera tile y, r2 = tiles moved, r5 = map) */
Next drawBGTileMapLeftColumns_803066E(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_left_columns(G(MapTilesState200be70, R5), R0, R1, R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── drawBGTileMapRightColumns_80306C8 ── */
void draw_edge(MapTilesState200be70 *map, s32 x, s32 y, s32 count, ScrollEdge edge);

/* The camera moved right `count` tiles: draw the columns that came into view. */
void draw_right_columns(MapTilesState200be70 *map, s32 x, s32 y, s32 count) {
    draw_edge(map, x, y, count, SCROLL_EDGE_RIGHT);
}

/* drawBGTileMapRightColumns_80306C8(r0 = camera tile x, r1 = camera tile y, r2 = tiles moved, r5 = map) */
Next drawBGTileMapRightColumns_80306C8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_right_columns(G(MapTilesState200be70, R5), R0, R1, R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── drawBGTileMapTopRows_8030722 ── */
void draw_edge(MapTilesState200be70 *map, s32 x, s32 y, s32 count, ScrollEdge edge);

/* The camera moved up `count` tiles: draw the rows that came into view. */
void draw_top_rows(MapTilesState200be70 *map, s32 x, s32 y, s32 count) {
    draw_edge(map, x, y, count, SCROLL_EDGE_TOP);
}

/* drawBGTileMapTopRows_8030722(r0 = camera tile x, r1 = camera tile y, r2 = tiles moved, r5 = map) */
Next drawBGTileMapTopRows_8030722(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_top_rows(G(MapTilesState200be70, R5), R0, R1, R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── drawBGTileMapBottomRows_803077C ── */
void draw_edge(MapTilesState200be70 *map, s32 x, s32 y, s32 count, ScrollEdge edge);

/* The camera moved down `count` tiles: draw the rows that came into view. */
void draw_bottom_rows(MapTilesState200be70 *map, s32 x, s32 y, s32 count) {
    draw_edge(map, x, y, count, SCROLL_EDGE_BOTTOM);
}

/* drawBGTileMapBottomRows_803077C(r0 = camera tile x, r1 = camera tile y, r2 = tiles moved, r5 = map) */
Next drawBGTileMapBottomRows_803077C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_bottom_rows(G(MapTilesState200be70, R5), R0, R1, R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
