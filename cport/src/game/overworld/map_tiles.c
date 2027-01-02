/*
 * overworld/map_tiles.c
 * Unpacks the map tiles and redraws the tile map as the camera moves.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── initMapTilesState_803037c ── */
/* Tables used to look up a map's data, split by world:
 *  - descriptor tables: [map_group][map_number] -> MapBGDescriptor
 *  - callback tables:   [map_group][map_number] -> 3 function pointers   */

/* Set up eMapTilesState200be70 for the given map: resolve the map's BG
 * descriptor (from the real-world or internet table, depending on the map
 * group) and its three per-map callbacks, then record the tilemap's width and
 * height, the palette and tileset pointers, and the address of the buffer the
 * tilemap will be decompressed into. */
void init_map_tiles_state(u32 map_group, u32 map_number) {
    Rec_init_map_tiles_state_descriptor *const *descriptor_table;
    const MapCallbacks *const *callback_table;

    if (map_group < INTERNET_MAP_GROUP_START) {
        /* Real-world maps: both tables are always present. */
        descriptor_table = realWorldMapBgDescriptors_80329A8;
        callback_table = realWorldMapCallbackTable;
    } else {
        /* Internet maps use their own table set, indexed from 0. */
        descriptor_table = internetMapBgDescriptors_80329C4;
        callback_table = internetMapCallbackTable;
        map_group -= INTERNET_MAP_GROUP_START;
    }

    Rec_init_map_tiles_state_descriptor *descriptor = &descriptor_table[map_group][map_number];
    eMapTilesState200be70.MapBGDescriptorPtr = (uintptr_t)descriptor;

    /* Copy the map's three callbacks into the state, in order. */
    const MapCallbacks *callbacks = &callback_table[map_group][map_number];
    eMapTilesState200be70.PutTileCallback = callbacks->PutTile;
    eMapTilesState200be70.MapLoadCallback = callbacks->MapLoad;
    eMapTilesState200be70.RedrawWindowCallback = callbacks->RedrawWindow;

    Rec_init_map_tiles_state_tilemap *tilemap = descriptor->unk_08;

    eMapTilesState200be70.MapWidth = tilemap->unk_00;
    eMapTilesState200be70.MapHeight = tilemap->unk_01;
    eMapTilesState200be70.PalettePtr = descriptor->unk_04;
    eMapTilesState200be70.TilesetPtr = descriptor->unk_00;
    eMapTilesState200be70.TilemapPtr = (TilemapHeader *)eDecompBuffer2013A00;
}

/* initMapTilesState_803037c(r0 = map_group, r1 = map_number) -> ()
 * r4-r9/r12 are saved and restored by the original, so they end unchanged. */
Next initMapTilesState_803037c(void) {
    init_map_tiles_state(R0, R1);
    RETURN_TO_CALLER();
}

/* ── mapTiles_ResetDimensionsToDefault_80303E8 ── */
/* mapTiles_ResetDimensionsToDefault_80303E8: sets the map width and height
 * in the MapTiles state to the default size of 0x20 tiles. */
#define DEFAULT_MAP_DIMENSION 0x20

void map_tiles_reset_dimensions_to_default(void) {
    eMapTilesState200be70.MapWidth = DEFAULT_MAP_DIMENSION;
    eMapTilesState200be70.MapHeight = DEFAULT_MAP_DIMENSION;
}

/* mapTiles_ResetDimensionsToDefault_80303E8(lr) -> - */
Next mapTiles_ResetDimensionsToDefault_80303E8(void) {
    map_tiles_reset_dimensions_to_default();
    RETURN_TO_CALLER();
}

/* ── t3_setMapTilesSize64 ── */
/* Map tile grid side length in tiles: 64 (64x64 map). */
#define MAP_TILES_SIDE_64 0x40

/* Set the map's tile dimensions to 64x64. */
void set_map_tiles_size_64(void) {
    eMapTilesState200be70.MapWidth = MAP_TILES_SIDE_64;
    eMapTilesState200be70.MapHeight = MAP_TILES_SIDE_64;
}

Next t3_setMapTilesSize64(void) {
    set_map_tiles_size_64();
    RETURN_TO_CALLER();
}

/* ── sub_80303FC ── */
/* Projects a 16.16 world position (x at +0, y at +4, height term at +8) to a tile
 * of the current map. Returns 0 if that tile is inside the map, 1 if it is outside. */
u32 position_outside_map(Rec_position_outside_map_pos *pos) {
    u32 x = pos->unk_00;
    u32 y = pos->unk_04;
    u32 h = pos->unk_08;

    /* Isometric projection: tile column and row from the 16.16 position. */
    s32 col_world = (s32)(0u - x - y) >> 16;
    s32 col = (s32)(0u - col_world) >> 3;
    s32 row_world = (s32)(((s32)(x - y) >> 1) + h) >> 16;
    s32 row = (s32)(0u - row_world) >> 3;

    /* Shift the origin by half the map size (the map is centred on the origin). */
    s32 width = eMapTilesState200be70.MapWidth;
    s32 height = eMapTilesState200be70.MapHeight;
    col += width >> 1;
    row += height >> 1;

    if (col < 0 || col >= width) {
        return 1;
    }
    if (row < 0 || row >= height) {
        return 1;
    }
    return 0;
}

/* sub_80303FC(r0 = position pointer) -> r0 (0 = inside the map, 1 = outside), NZ from r0 */
Next sub_80303FC(void) {
    R0 = position_outside_map(G(Rec_position_outside_map_pos, R0));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── decompAndCopyMapTiles_8030472 ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
void redraw_window_cells(MapTilesState200be70 *map_state);

enum {
    BG_VRAM_BASE = 0x06000000,
    BG_TILESET_COUNT = 2,
    MAP_PALETTE_HEADER_BYTES = 4,
    MAP_PALETTE_BYTES = 13 << 5 /* 13 palettes of 16 colours */
};

/* One of the two tilesets at the start of a map's tileset data */
typedef struct {
    u32 WordCount;
    u32 CompressedDataOffset; /* from the start of the tileset data */
    u32 VRAMOffset;
} MapBGTileset;

/* A map's tilemap: a header that stays as it is, and the compressed tile ids */
typedef struct {
    u8 Header[12];
    u8 CompressedIds[];
} MapBGTilemap;

/* Decompresses and installs the current overworld map's graphics: the palette, both BG tilesets and the tilemap. Then
 * draws the BG window. The original does that through MapLoadCallback, which is the same function for every map
 * (realWorldMapCallbackTable, internetMapCallbackTable). */
void decomp_and_copy_map_tiles(void) {
    copy_by_eight_words_CopyByEightWords(eMapTilesState200be70.PalettePtr + MAP_PALETTE_HEADER_BYTES, A_palette_3001960,
                                         MAP_PALETTE_BYTES, 0);

    u32 tileset_data = eMapTilesState200be70.TilesetPtr;
    const MapBGTileset *tilesets = (const MapBGTileset *)(uintptr_t)tileset_data;
    for (u32 i = 0; i < BG_TILESET_COUNT; i++) {
        bios_lz77_unpack((const void *)(uintptr_t)(tileset_data + tilesets[i].CompressedDataOffset),
                         A_eDecompBuffer2013A00);
        copy_by_eight_words_CopyByEightWords(A_eDecompBuffer2013A00, BG_VRAM_BASE + tilesets[i].VRAMOffset,
                                             tilesets[i].WordCount * sizeof(u32), 0);
    }

    const Rec_decomp_and_copy_map_tiles_bg_desc *bg_desc =
        (const Rec_decomp_and_copy_map_tiles_bg_desc *)(uintptr_t)eMapTilesState200be70.MapBGDescriptorPtr;
    const MapBGTilemap *tilemap = (const MapBGTilemap *)(uintptr_t)bg_desc->unk_08;
    copy_words_CopyWords((uintptr_t)tilemap, A_eDecompBuffer2013A00, sizeof(tilemap->Header));
    bios_lz77_unpack(tilemap->CompressedIds, A_eDecompBuffer2013A00 + sizeof(tilemap->Header));

    redraw_window_cells(&eMapTilesState200be70);
}

Next decompAndCopyMapTiles_8030472(void) {
    decomp_and_copy_map_tiles();
    RETURN_TO_CALLER();
}

/* ── LoadBGAnimData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
typedef struct {
    u32 value;
    bool c;
    bool v;
} call_QueueEightWordAlignedGFXTransfer_result;
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 src, u32 dest,
                                                                                                 u32 size) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer result = queue_eight_word_transfer(src, dest, size);
    return (call_QueueEightWordAlignedGFXTransfer_result){
        result.count_address_or_queue_word, (u32)result.flag_a + (u32)result.flag_b < (u32)result.flag_a,
        ((~((u32)result.flag_a ^ (u32)result.flag_b) &
          ((u32)result.flag_a ^ ((u32)result.flag_a + (u32)result.flag_b))) >>
         31) != 0};
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
typedef struct {
    u32 src;
    u32 dest;
    u32 size;
    bool z;
    bool n;
    bool c;
} call_CopyByEightWords_result_LoadBGAnimData;
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline call_CopyByEightWords_result_LoadBGAnimData call_CopyByEightWords_LoadBGAnimData(u32 src, u32 dest,
                                                                                               u32 size) {
    CopyByEightWordsResult result = copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
    return (call_CopyByEightWords_result_LoadBGAnimData){
        result.src, result.dest, result.size, result.num_words == 0, (s32)result.num_words < 0, result.carry != 0};
}

#define SIGN_BIT_LoadBGAnimData 0x80000000u
#define ALL_BITS                0xFFFFFFFFu
#define LARGEST_POSITIVE        0x7FFFFFFFu

enum { PALETTE_HEADER_SIZE = 4, TILEMAP_LZ77_OFFSET = 0xC };

/* Final values and flags of LoadBGAnimData. */

/* Pick addition operands that leave exactly this carry and overflow. */
static void set_carry_overflow(BGAnimLoadResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->cv_lhs = SIGN_BIT_LoadBGAnimData;
        result->cv_rhs = SIGN_BIT_LoadBGAnimData;
    } else if (carry) {
        result->cv_lhs = ALL_BITS;
        result->cv_rhs = 1;
    } else if (overflow) {
        result->cv_lhs = LARGEST_POSITIVE;
        result->cv_rhs = 1;
    } else {
        result->cv_lhs = 0;
        result->cv_rhs = 0;
    }
}

/* Load one background animation frame: queue its palette, then decompress its
 * tile graphics and tilemap and copy them into place. Both parts are optional.
 * The three incoming values are returned unchanged if there is nothing to load.
 * The result starts with source, destination, size and last value, in that order. */
BGAnimLoadResult load_bg_anim_data_LoadBGAnimData(Rec_load_bg_anim_data_anim *anim, u32 incoming_dest,
                                                  u32 incoming_size, u32 incoming_height) {
    bool carry = false;
    bool overflow = false;

    u32 source = anim->PaletteSrc;
    u32 dest = incoming_dest;
    u32 size = incoming_size;
    u32 last_value = incoming_height;

    if (source != 0) {
        source += PALETTE_HEADER_SIZE;
        dest = anim->PaletteDest;
        size = anim->PaletteSize;
        call_QueueEightWordAlignedGFXTransfer_result queued = call_QueueEightWordAlignedGFXTransfer(source, dest, size);
        last_value = queued.value;
        carry = queued.c;
        overflow = queued.v;
    }

    Rec_load_bg_anim_data_gfx *gfx = anim->GFXSrc;
    if (gfx == 0) {
        BGAnimLoadResult unchanged = {source, dest, size, last_value};
        set_carry_overflow(&unchanged, carry, overflow);
        unchanged.nz_value = 0;
        return unchanged;
    }

    /* Tile graphics: word 0 gives the size, word 1 the offset of the LZ77 data. */
    bios_lz77_unpack((const void *)(uintptr_t)((uintptr_t)gfx + gfx->unk_04), A_eDecompressionBuf2034A00);
    u32 gfx_dest = anim->GFXDest;
    u32 gfx_size = gfx->unk_00 << 2;
    call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, gfx_dest, gfx_size);

    /* Tilemap: width and height bytes, followed further on by the LZ77 data. */
    bios_lz77_unpack((const void *)(uintptr_t)((uintptr_t)anim->TilemapSrc + TILEMAP_LZ77_OFFSET),
                     A_eDecompressionBuf2034A00);
    u32 dest_offset = anim->TilemapDestOffset;
    u32 tilemap_base = (uintptr_t)eToolkit.iBGTileIdBlocks_Ptr;
    u32 tilemap_dest = dest_offset + tilemap_base;
    Rec_load_bg_anim_data_tilemap *tilemap = anim->TilemapSrc;
    u32 width = tilemap->unk_00;
    u32 height = tilemap->unk_01;
    call_CopyByEightWords_result_LoadBGAnimData copied =
        call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, tilemap_dest, (width * height) << 1);

    /* the copy preserves the last value, so the height is left there */
    BGAnimLoadResult loaded = {copied.src, copied.dest, copied.size, height};
    /* Overflow is left over from the addition that formed the tilemap address. */
    overflow = ((~(dest_offset ^ tilemap_base) & (dest_offset ^ tilemap_dest)) >> 31) != 0;
    set_carry_overflow(&loaded, copied.c, overflow);
    loaded.nz_value = copied.z ? 0 : (copied.n ? SIGN_BIT_LoadBGAnimData : 1);
    return loaded;
}

/* LoadBGAnimData(r0 = BGAnimData pointer, r10 = toolkit) */
Next LoadBGAnimData(void) {
    BGAnimLoadResult result = load_bg_anim_data_LoadBGAnimData(G(Rec_load_bg_anim_data_anim, R0), R1, R2, R3);
    R1 = result.load_word;
    R2 = result.load_address;
    R3 = result.anim_result;
    RETURN_TO_CALLER();
}

/* ── bg_decompressAndQueueTiles ── */
/*
 * bg_decompressAndQueueTiles: Given a BG tileset descriptor, optionally queues a raw GFX block (from
 * descriptor+0x14→descriptor+0x18, size descriptor+0x18), then LZ77-decompresses the sub-struct at +0x8 (+0xC
 * src) into eDecompressionBuf2034A00, and queues width*height*2 bytes from there into
 * iBGTileIdBlocks+descriptor+0xC.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08030540-08030580 THUMB, bn6f asm03_0.s:23442). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is bg_decompressAndQueueTiles_typed) */
static Next L_bg_decompressAndQueueTiles(void) {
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
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz,
        c = cpu.c, v = cpu.v;
    /* 08030540: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08030542: mov r5, r0 */
    r5 = r0;
    /* 08030544: ldr r0, [r5,#0x10] */
    r0 = LD32(r5 + 0x10);
    /* 08030546: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08030554;
    }
    /* 08030548: beq loc_8030554 */
    /* 0803054A: add r0, #4 */
    r0 = r0 + 4;
    /* 0803054C: ldr r1, [r5,#0x14] */
    r1 = LD32(r5 + 0x14);
    /* 0803054E: ldr r2, [r5,#0x18] */
    r2 = LD32(r5 + 0x18);
    /* 08030550: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8030554 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x8030554);
        SYNC_CHECK(0x8030554, R4, R6, R7, R10);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8030554);
    }
L_08030554:;
    /* 08030554: ldr r0, [r5,#8] */
    r0 = LD32(r5 + 8);
    /* 08030556: ldr r1, off_8030578 // =eDecompressionBuf2034A00 */
    r1 = A_eDecompressionBuf2034A00;
    /* 08030558: add r0, #0xc */
    r0 = ADDS(r0, 0xC);
    nz = r0;
    /* 0803055A: bl SWI_LZ77UnCompReadNormalWrite8bit // (src: *const LZ77Compressed<T>, mut_dest: *mut T -> () */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x803055E | 1u;
        CALL_LEAF(SWI_LZ77UnCompReadNormalWrite8bit, 0x803055E);
        SYNC_CHECK(0x803055E, R4, R5, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x803055E);
    }
    /* 0803055E: ldr r0, off_8030578 // =eDecompressionBuf2034A00 */
    r0 = A_eDecompressionBuf2034A00;
    /* 08030560: ldr r1, [r5,#0xc] */
    r1 = LD32(r5 + 0xC);
    /* 08030562: mov r2, r10 */
    r2 = r10;
    /* 08030564: ldr r2, [r2,#oToolkit_iBGTileIdBlocks_Ptr] */
    r2 = LD32(r2 + oToolkit_iBGTileIdBlocks_Ptr);
    /* 08030566: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 08030568: ldr r3, [r5,#8] */
    r3 = LD32(r5 + 8);
    /* 0803056A: ldrb r2, [r3] */
    r2 = LD8(r3);
    /* 0803056C: ldrb r3, [r3,#1] */
    r3 = LD8(r3 + 1);
    /* 0803056E: mul r2, r3 */
    r2 = r2 * r3;
    /* 08030570: lsl r2, r2, #1 */
    r2 = (r2 << 1);
    /* 08030572: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x8030576 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x8030576);
        SYNC_CHECK(0x8030576, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x8030576);
    }
    /* 08030576: pop {r4-r7,pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
void bg_decompressAndQueueTiles_typed(u32 tileset_descriptor_struct) {
    R0 = tileset_descriptor_struct;
    u32 return_address = LR;
    run(L_bg_decompressAndQueueTiles);
    LR = return_address;
}

/*
 * bg_decompressAndQueueTiles(r0 = tileset_descriptor_struct) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next bg_decompressAndQueueTiles(void) {
    bg_decompressAndQueueTiles_typed(R0);
    return DONE;
}

/* ── getMapCellTileIds_80305E4 ── */

/* Read one tile id from a tilemap layer (rows of u16 ids). */
static u32 layer_tile_id(const TilemapHeader *tilemap, u32 layer_offset, u32 x, u32 row_offset) {
    const u16 *ids = (const u16 *)((const u8 *)tilemap + layer_offset);
    return ids[x + row_offset / sizeof(u16)];
}

/* The tile ids of both layers at map cell (x, y).
 * A position off the map reads cell (0, 0) instead. */
CellTileIds map_cell_tile_ids_at(const MapTilesState200be70 *map_state, s32 x, s32 y) {
    CellTileIds cell;
    const TilemapHeader *tilemap;

    if (x < 0 || x >= map_state->MapWidth || y < 0 || y >= map_state->MapHeight) {
        x = 0;
        y = 0;
    }

    cell.tilemap = map_state->TilemapPtr;
    cell.row_bytes = map_state->MapWidth * sizeof(u16);
    cell.row_offset = y * cell.row_bytes;

    tilemap = cell.tilemap;
    cell.second = layer_tile_id(tilemap, tilemap->SecondLayerOffset, x, cell.row_offset);
    cell.first = layer_tile_id(tilemap, tilemap->FirstLayerOffset, x, cell.row_offset);
    return cell;
}

/* getMapCellTileIds_80305E4(r0 = map x, r1 = map y, r5 = map tiles state)
 * -> r0 = first layer's tile id (also left in r2), r1 = second layer's tile id.
 * r3, r4, r6 and r7 are left as the original's two-layer loop leaves them. */
Next getMapCellTileIds_80305E4(void) {
    CellTileIds cell = map_cell_tile_ids_at(G(MapTilesState200be70, R5), (s32)R0, (s32)R1);
    R0 = R2 = cell.first, R1 = cell.second;
    R3 = (u32)(uintptr_t)cell.tilemap, R6 = cell.row_offset, R7 = cell.row_bytes;
    R4 = 0;              /* the layer loop's counter, run down */
    SET_FLAGS_CMP(0, 0); /* its last compare */
    RETURN_TO_CALLER();
}

/* ── setBGTileIdsBlocks1And2_8030628 ── */
enum { BG_TILE_ID_ROWS = 32, BG_TILE_ID_COLUMNS = 32, FIRST_WRITTEN_BLOCK = 1, LAST_WRITTEN_BLOCK = 2 };

/* One BG tile id block (a screen of tile ids), layout as this function uses it. */
typedef struct {
    u16 TileIds[BG_TILE_ID_ROWS][BG_TILE_ID_COLUMNS];
} BGTileIdBlock;

/* Write the tile id at (col, row) of BG tile id blocks 1 and 2:
 * tileId1 goes to block 1 and tileId2 to block 2. */
SetBGTileIdsResult set_bg_tile_ids_blocks_1_and_2(u32 tileId1, u32 tileId2, u32 col, u32 row) {
    u32 rowOffset = row << 6; /* 32 u16 entries per row */
    u32 block;

    for (block = FIRST_WRITTEN_BLOCK; block <= LAST_WRITTEN_BLOCK; block++) {

        BGTileIdBlock *blocks = ((BGTileIdBlock *)eToolkit.iBGTileIdBlocks_Ptr);

        blocks[block].TileIds[row][col] = block == FIRST_WRITTEN_BLOCK ? tileId1 : tileId2;
    }

    return (SetBGTileIdsResult){block, rowOffset};
}

/* setBGTileIdsBlocks1And2_8030628(r0 = tileId1, r1 = tileId2, r3 = col, r4 = row) -> r2, r6 */
Next setBGTileIdsBlocks1And2_8030628(void) {
    SetBGTileIdsResult r = set_bg_tile_ids_blocks_1_and_2(R0, R1, R3, R4);
    R2 = r.endBlock;
    R6 = r.rowOffset;
    RETURN_TO_CALLER();
}

/* ── bg_setTileIdInBlock2_8030646 ── */
/*
 * bg_setTileIdInBlock2_8030646: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08030646-0803065A
 * THUMB, bn6f asm03_0.s:23622). Contract: inputs r1 r3 r4 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8030646_typed) */
static Next L_bg_setTileIdInBlock2_8030646(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08030646: mov r2, #2 */
    r2 = 2;
    /* 08030648: mov r7, r10 */
    r7 = r10;
    /* 0803064A: ldr r7, [r7,#oToolkit_iBGTileIdBlocks_Ptr] */
    r7 = LD32(r7 + oToolkit_iBGTileIdBlocks_Ptr);
    /* 0803064C: lsl r6, r2, #0xb */
    r6 = (r2 << 11);
    /* 0803064E: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030650: lsl r6, r3, #1 */
    r6 = (r3 << 1);
    /* 08030652: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030654: lsl r6, r4, #6 */
    r6 = (r4 << 6);
    /* 08030656: strh r1, [r7,r6] */
    ST16(r7 + r6, r1);
    /* 08030658: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r3,
 * r4, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8030646_typed(u32 a1, u32 a3, u32 a4) {
    R1 = a1;
    R3 = a3;
    R4 = a4;
    u32 return_address = LR;
    run(L_bg_setTileIdInBlock2_8030646);
    LR = return_address;
}

/*
 * bg_setTileIdInBlock2_8030646(r1 = a1, r3 = a3, r4 = a4) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next bg_setTileIdInBlock2_8030646(void) {
    sub_8030646_typed(R1, R3, R4);
    return DONE;
}

/* ── chatbox_setBgTile ── */
/*
 * chatbox_setBgTile: Stores one halfword tile entry into row/column of BG tilemap block 1 in the toolkit's
 * iBGTileIdBlocks.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0803065A-0803066E
 * THUMB, bn6f asm03_0.s:23640). Contract: inputs r1 r3 r4 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is chatbox_setBgTile_typed) */
static Next L_chatbox_setBgTile(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 0803065A: mov r2, #1 */
    r2 = 1;
    /* 0803065C: mov r7, r10 */
    r7 = r10;
    /* 0803065E: ldr r7, [r7,#oToolkit_iBGTileIdBlocks_Ptr] */
    r7 = LD32(r7 + oToolkit_iBGTileIdBlocks_Ptr);
    /* 08030660: lsl r6, r2, #0xb */
    r6 = (r2 << 11);
    /* 08030662: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030664: lsl r6, r3, #1 */
    r6 = (r3 << 1);
    /* 08030666: add r7, r7, r6 */
    r7 = r7 + r6;
    /* 08030668: lsl r6, r4, #6 */
    r6 = (r4 << 6);
    /* 0803066A: strh r1, [r7,r6] */
    ST16(r7 + r6, r1);
    /* 0803066C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r1, r3,
 * r4, and LR is kept as GUEST_CALL keeps it
 */
static void chatbox_setBgTile_typed(u32 tile_id_halfword, u32 column_index, u32 row_index) {
    R1 = tile_id_halfword;
    R3 = column_index;
    R4 = row_index;
    u32 return_address = LR;
    run(L_chatbox_setBgTile);
    LR = return_address;
}

/*
 * chatbox_setBgTile(r1 = tile_id_halfword, r3 = column_index, r4 = row_index) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next chatbox_setBgTile(void) {
    chatbox_setBgTile_typed(R1, R3, R4);
    return DONE;
}

/* ── ow_redrawTilemapAtCamera ── */
void redraw_whole_window(u32 window_x, u32 window_y, MapTilesState200be70 *map_state);

/* Redraw the overworld BG tilemap for the whole window, centered on the camera.
 * The camera's X/Y (signed 16-bit pixels) are converted to tile units. */
void redraw_tilemap_at_camera(void) {
    Camera *camera = eToolkit.CameraPtr;
    s32 camera_x = (s16)camera->ScrollX;
    s32 camera_y = (s16)camera->CameraYInt;

    redraw_whole_window(camera_x >> 3, camera_y >> 3, &eMapTilesState200be70);
}

/* ow_redrawTilemapAtCamera: the original saves r4 to r7, r8, r9 and r12 around the redraw */
Next ow_redrawTilemapAtCamera(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    redraw_tilemap_at_camera();
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7, R8 = kept_r8, R9 = kept_r9, R12 = kept_r12;
    RETURN_TO_CALLER();
}

/* ── redrawBGTileIdsWindowCellByCell_8030808 ── */
CellTileIds map_cell_tile_ids_at(const MapTilesState200be70 *map_state, s32 x, s32 y);
SetBGTileIdsResult set_bg_tile_ids_blocks_1_and_2(u32 tileId1, u32 tileId2, u32 col, u32 row);

enum {
    WINDOW_TILES = 32,  /* the BG window is 32x32 cells */
    WINDOW_HALF_X = 15, /* cells from the camera cell to the window's left edge */
    WINDOW_HALF_Y = 10, /* cells from the camera cell to the window's top edge */
    PIXELS_PER_TILE_SHIFT = 3
};

/* A camera position in pixels; signed */
typedef struct {
    u8 pad_00[4];
    s16 X;
    s16 Y;
} CameraPixels;

/* Redraw every cell of the BG window around the camera: the load callback of every map.
 * The original draws each cell through map_state->PutTileCallback, which is the same function for
 * every map (realWorldMapCallbackTable, internetMapCallbackTable). */
void redraw_window_cells(MapTilesState200be70 *map_state) {
    const CameraPixels *camera = (const CameraPixels *)eToolkit.CameraPtr;
    s32 camera_cell_x = camera->X >> PIXELS_PER_TILE_SHIFT;
    s32 camera_cell_y = camera->Y >> PIXELS_PER_TILE_SHIFT;

    map_state->CameraTileX = camera_cell_x;
    map_state->CameraTileY = camera_cell_y;

    for (s32 cell_y = camera_cell_y; cell_y < camera_cell_y + WINDOW_TILES; cell_y++) {
        for (s32 cell_x = camera_cell_x; cell_x < camera_cell_x + WINDOW_TILES; cell_x++) {
            CellTileIds cell = map_cell_tile_ids_at(map_state, cell_x - WINDOW_HALF_X + (map_state->MapWidth >> 1),
                                                    cell_y - WINDOW_HALF_Y + (map_state->MapHeight >> 1));
            set_bg_tile_ids_blocks_1_and_2(cell.first, cell.second, cell_x & (WINDOW_TILES - 1),
                                           cell_y & (WINDOW_TILES - 1));
        }
    }
}

/* redrawBGTileIdsWindowCellByCell_8030808(r5 = map tiles state) */
Next redrawBGTileIdsWindowCellByCell_8030808(void) {
    redraw_window_cells(G(MapTilesState200be70, R5));
    RETURN_TO_CALLER();
}

/* ── redrawBGTileMapWholeWindow_803086C ── */
void copy_layer_rows(u32 layer_data, u32 layer, u32 map_width, u32 map_height, u32 window_x, u32 window_y);

/* Start of the map's tilemap header, layout as this function uses it:
 * each layer's tilemap is stored as an offset from the header. */
typedef struct {
    u8 pad_00[4];
    u32 Layer1Offset;
    u32 Layer2Offset;
} TilemapLayerOffsets;

enum {
    MAP_LAYER_1 = 1,
    MAP_LAYER_2 = 2,
};

/* Redraw the whole visible window of both map layers, starting at the window origin. */
void redraw_whole_window(u32 window_x, u32 window_y, MapTilesState200be70 *map_state) {
    const TilemapLayerOffsets *header = (const TilemapLayerOffsets *)map_state->TilemapPtr;

    copy_layer_rows((uintptr_t)header + header->Layer1Offset, MAP_LAYER_1, map_state->MapWidth, map_state->MapHeight,
                    window_x, window_y);

    copy_layer_rows((uintptr_t)header + header->Layer2Offset, MAP_LAYER_2, map_state->MapWidth, map_state->MapHeight,
                    window_x, window_y);
}

/* redrawBGTileMapWholeWindow_803086C(r0 = window x, r1 = window y, r5 = map tiles state) */
Next redrawBGTileMapWholeWindow_803086C(void) {
    const u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    /* the window origin stays in r8/r9 on return */
    R8 = R0;
    R9 = R1;
    redraw_whole_window(R0, R1, G(MapTilesState200be70, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    /* the row copier ends on an equal compare */
    RETURN_TO_CALLER();
}

/* ── nullsub_61 ── */
/* nullsub_61 (080309FC): an empty stub. The original is just "mov pc, lr"
 * and does nothing else, so there is nothing to compute. */
void nullsub_61_body(void) {
}

/* nullsub_61(lr) -> nothing. Returns straight to the caller. */
Next nullsub_61(void) {
    nullsub_61_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_62 ── */
/* nullsub_62 (0x080309FE): an empty placeholder routine. Callers invoke it
 * for its side effects, and there are none. Nothing to compute or write. */
void nullsub_62_body(void) {
}

/* nullsub_62(r14 = return address): returns immediately, no registers changed. */
Next nullsub_62(void) {
    nullsub_62_body();
    RETURN_TO_CALLER();
}
